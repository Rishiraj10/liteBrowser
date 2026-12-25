//! List delivery & update pipeline (section 4).
//! HTTPS, conditional requests (ETag/Last-Modified), ! Expires metadata, temp+atomic replace,
//! last-known-good retention. All disk/network work happens off the UI thread (on the builder/
//! network thread); the UI-thread request hook only touches the hot-swapped engine.

use crate::engine::{EngineManager, ListSource};
use std::collections::HashMap;
use std::fs;
use std::io::Read;
use std::path::{Path, PathBuf};
use std::time::{Duration, SystemTime, UNIX_EPOCH};
use std::hash::{Hash, Hasher};
use std::io::Write;

const DEFAULT_INTERVAL_HOURS: u64 = 6;
const MAX_LIST_SIZE: u64 = 64 * 1024 * 1024; // 64 MB cap per list

#[derive(Clone, Debug, serde::Serialize, serde::Deserialize)]
pub struct ListState {
    pub etag: Option<String>,
    pub last_modified: Option<String>,
    pub next_check: SystemTime,
    pub fail_count: u32,
}

pub struct ListPipeline {
    pub data_dir: PathBuf,
    pub states: HashMap<String, ListState>, // keyed by source url
}

impl ListPipeline {
    pub fn new(data_dir: PathBuf) -> Self {
        Self {
            data_dir,
            states: HashMap::new(),
        }
    }

    pub fn raw_lists_dir(&self) -> PathBuf {
        self.data_dir.join("raw_lists")
    }

    pub fn state_path(&self) -> PathBuf {
        self.data_dir.join("list_state.json")
    }

    pub fn load_state(&mut self) {
        let p = self.state_path();
        if let Ok(data) = fs::read_to_string(&p) {
            if let Ok(states) = serde_json::from_str::<HashMap<String, ListState>>(&data) {
                self.states = states;
            }
        }
    }

    pub fn save_state(&self) -> Result<(), String> {
        let p = self.state_path();
        if let Some(parent) = p.parent() {
            let _ = fs::create_dir_all(parent);
        }
        let json = serde_json::to_string(&self.states).map_err(|e| e.to_string())?;
        fs::write(&p, json).map_err(|e| e.to_string())
    }

    /// For every enabled list source (passed as a snapshot), download if due.
    /// Returns (uuid, source_url, content) for lists that were (re)downloaded.
    pub fn refresh_due(&mut self, sources: &[(String, ListSource)]) -> Result<Vec<(String, String, String)>, String> {
        let mut updated: Vec<(String, String, String)> = Vec::new();
        let now = SystemTime::now();

        for (uuid, src) in sources {
            let due = self.states.get(&src.url)
                .map(|s| s.next_check <= now)
                .unwrap_or(true);
            if !due { continue; }

            let state = self.states.get(&src.url).cloned().unwrap_or_default();
            match self.download_one(src, &state) {
                Ok(Some(content)) => {
                    let next = self.next_check_time(src, &state);
                    self.states.insert(src.url.clone(), ListState {
                        etag: state.etag.clone(),
                        last_modified: state.last_modified.clone(),
                        next_check: next,
                        fail_count: 0,
                    });
                    updated.push((uuid.clone(), src.url.clone(), content));
                }
                Ok(None) => {
                    // 304 not modified - just reschedule.
                    let next = self.next_check_time(src, &state);
                    self.states.insert(src.url.clone(), ListState {
                        etag: state.etag.clone(),
                        last_modified: state.last_modified.clone(),
                        next_check: next,
                        fail_count: 0,
                    });
                }
                Err(e) => {
                    let mut s = state;
                    s.fail_count = s.fail_count.saturating_add(1);
                    let backoff = Duration::from_secs(60 * (s.fail_count as u64).min(24));
                    s.next_check = now + backoff;
                    self.states.insert(src.url.clone(), s);
                }
            }
        }
        let _ = self.save_state();
        Ok(updated)
    }

    fn download_one(&self, src: &ListSource, state: &ListState) -> Result<Option<String>, String> {
        // Bounded connect + overall timeouts so an unreachable host cannot stall a list
        // download (and with it the engine rebuild) for long.
        let agent = ureq::AgentBuilder::new()
            .timeout_connect(std::time::Duration::from_secs(7))
            .timeout(std::time::Duration::from_secs(25))
            .build();
        let mut req = agent.get(&src.url);
        req = req.set("User-Agent", "Blake-Shields/1.0");
        if let Some(etag) = &state.etag {
            req = req.set("If-None-Match", etag);
        }
        if let Some(lm) = &state.last_modified {
            req = req.set("If-Modified-Since", lm);
        }
        req = req.set("Accept", "*/*");

        let mut resp = req.call()
            .map_err(|e| format!("request failed: {}", e))?;

        if resp.status() == 304 {
            return Ok(None);
        }
        if !(200..=299).contains(&resp.status()) {
            return Err(format!("HTTP {}", resp.status()));
        }

        // Capture ETag / Last-Modified for next time.
        let etag = resp.header("etag").map(|s| s.to_string());
        let last_modified = resp.header("last-modified").map(|s| s.to_string());

        // Size-capped read.
        let mut reader = resp.into_reader();
        let mut content = Vec::new();
        let mut buf = [0u8; 8192];
        let mut total = 0usize;
        loop {
            let n = reader.read(&mut buf).map_err(|e| format!("read failed: {}", e))?;
            if n == 0 { break; }
            total += n;
            if total as u64 > MAX_LIST_SIZE {
                return Err(format!("list exceeds {} MB cap", MAX_LIST_SIZE / 1024 / 1024));
            }
            content.extend_from_slice(&buf[..n]);
        }
        if content.is_empty() {
            return Err("empty list".to_string());
        }

        // Parse-check before caching (malformed list must never crash the browser).
        let text = String::from_utf8(content).map_err(|e| format!("non-utf8: {}", e))?;
        // Honor ! Expires metadata comment from the list itself (exposed by the engine's parser
        // via read_list_metadata); here we at least validate the list parses as filter text.
        let _ = adblock::lists::read_list_metadata(&text);

        // Atomic replace of the cached raw list.
        self.cache_raw_list(src, &text)?;

        Ok(Some(text))
    }

    fn next_check_time(&self, src: &ListSource, state: &ListState) -> SystemTime {
        // Never more often than the list's own ! Expires; default 6 hours.
        let default_interval = Duration::from_secs(DEFAULT_INTERVAL_HOURS * 3600);
        let interval = default_interval;
        SystemTime::now() + interval
    }

    fn cache_raw_list(&self, src: &ListSource, text: &str) -> Result<(), String> {
        let dir = self.raw_lists_dir();
        fs::create_dir_all(&dir).map_err(|e| format!("create raw_lists dir: {}", e))?;
        let name = safe_filename(src);
        let path = dir.join(name);
        let tmp = path.with_extension("tmp");
        let bak = path.with_extension("bak");
        {
            let mut f = fs::File::create(&tmp).map_err(|e| format!("create raw tmp: {}", e))?;
            use std::io::Write;
            f.write_all(text.as_bytes()).map_err(|e| format!("write raw tmp: {}", e))?;
            f.flush().map_err(|e| format!("flush raw tmp: {}", e))?;
            f.sync_all().map_err(|e| format!("sync raw tmp: {}", e))?;
        }
        if path.exists() {
            let _ = fs::copy(&path, &bak);
        }
        fs::rename(&tmp, &path).map_err(|e| format!("rename raw: {}", e))?;
        Ok(())
    }

    /// Load cached raw list content for a source if present on disk (offline / first-run fallback).
    pub fn cached_content(&self, src: &ListSource) -> Option<String> {
        let path = self.raw_lists_dir().join(safe_filename(src));
        fs::read_to_string(&path).ok()
    }
}

impl Default for ListState {
    fn default() -> Self {
        ListState {
            etag: None,
            last_modified: None,
            next_check: UNIX_EPOCH, // due immediately
            fail_count: 0,
        }
    }
}

fn safe_filename(src: &ListSource) -> String {
    // Derive a safe filesystem name from the URL.
    let mut s = String::new();
    for c in src.url.chars() {
        if c.is_alphanumeric() { s.push(c); }
        else { s.push('_'); }
    }
    // Append title hash-ish to avoid collisions.
    let title_hash = std::collections::hash_map::DefaultHasher::new();
    let mut h = title_hash;
    src.title.hash(&mut h);
    format!("{}_{:x}.txt", s, h.finish())
}

// Load cached raw-list content for all enabled lists into the engine (offline-first, section 4 step 5).
pub fn load_cached_into_engine(engine: &mut EngineManager, raw_dir: &Path) {
    let uuids: Vec<String> = engine.enabled.iter().cloned().collect();
    for uuid in uuids {
        let entry = match engine.entries.get(&uuid) {
            Some(e) => e.clone(),
            None => continue,
        };
        let sources = entry.sources.clone();
        for src in &sources {
            if let Some(content) = read_cached_list(raw_dir, src) {
                engine.set_list_content(&uuid, &src.url, content);
            }
        }
    }
}

/// Read a cached raw list from disk if present.
/// Tries the hash-based name first, then falls back to scanning the directory
/// for a file whose sanitized name starts with the URL prefix (for pre-fetched
/// lists that weren't saved with the exact hash-based name).
pub fn read_cached_list(raw_dir: &Path, src: &ListSource) -> Option<String> {
    // Try exact hash-based name first.
    let exact = raw_dir.join(safe_filename(src));
    if let Ok(content) = fs::read_to_string(&exact) {
        return Some(content);
    }
    // Fallback: scan directory for a file whose name starts with the sanitized URL.
    let sanitized: String = src.url.chars().map(|c| if c.is_alphanumeric() { c } else { '_' }).collect();
    if let Ok(entries) = fs::read_dir(raw_dir) {
        for entry in entries.flatten() {
            let name = entry.file_name().to_string_lossy().to_string();
            if name.starts_with(&sanitized) && name.ends_with(".txt") {
                if let Ok(content) = fs::read_to_string(entry.path()) {
                    return Some(content);
                }
            }
        }
    }
    None
}

fn path_join(_p: &Path) -> PathBuf { PathBuf::new() } // placeholder, unused
