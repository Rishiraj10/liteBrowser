//! Engine serialization cache (section 4 step 6, section 11 persistence).
//! Keyed on adblock crate version + hash of all enabled list contents + resources hash.
//! A mismatch means rebuild, never partial reuse. Last-known-good copy always retained.

use crate::engine::EngineCacheKey;
use serde::Serialize;
use std::fs;
use std::io::Write;
use std::path::Path;
use std::collections::hash_map::DefaultHasher;
use std::hash::{Hash, Hasher};
use std::time::SystemTime;

pub fn cache_dir(data_dir: &Path) -> std::path::PathBuf {
    data_dir.join("engine_cache")
}

fn cache_file(data_dir: &Path, key: &EngineCacheKey) -> std::path::PathBuf {
    let mut s = DefaultHasher::new();
    key.adblock_version.hash(&mut s);
    key.lists_hash.hash(&mut s);
    key.resources_hash.hash(&mut s);
    let hash = s.finish();
    cache_dir(data_dir).join(format!("engine-{:x}.dat", hash))
}

/// Read a cached serialized engine if the key file exists and parses.
pub fn read_engine_cache(data_dir: &Path, key: &EngineCacheKey) -> Option<Vec<u8>> {
    let path = cache_file(data_dir, key);
    if !path.exists() { return None; }
    let bytes = fs::read(&path).ok()?;
    // Validate by attempting a deserialize is done by the caller (Engine::deserialize).
    Some(bytes)
}

/// Atomic write of the serialized engine. Keep last-known-good copy.
pub fn write_engine_cache_to(data_dir: &Path, key: &EngineCacheKey, bytes: &[u8]) -> Result<(), String> {
    let dir = cache_dir(data_dir);
    fs::create_dir_all(&dir).map_err(|e| format!("create cache dir: {}", e))?;
    let path = cache_file(data_dir, key);
    let tmp = path.with_extension("dat.tmp");
    let bak = path.with_extension("dat.bak");
    {
        let mut f = fs::File::create(&tmp).map_err(|e| format!("create cache temp: {}", e))?;
        f.write_all(bytes).map_err(|e| format!("write cache temp: {}", e))?;
        f.flush().map_err(|e| format!("flush cache temp: {}", e))?;
        f.sync_all().map_err(|e| format!("sync cache temp: {}", e))?;
    }
    if path.exists() {
        let _ = fs::copy(&path, &bak);
    }
    fs::rename(&tmp, &path).map_err(|e| format!("rename cache: {}", e))?;
    Ok(())
}

/// Keep only current + previous engine cache; rotate older ones.
pub fn rotate_engine_caches(data_dir: &Path, keep: usize) -> Result<(), String> {
    let dir = cache_dir(data_dir);
    if !dir.exists() { return Ok(()); }
    let mut files: Vec<_> = fs::read_dir(&dir)
        .map_err(|e| format!("read cache dir: {}", e))?
        .filter_map(|e| e.ok())
        .filter(|e| e.path().extension().map_or(false, |ext| ext == "dat"))
        .collect();
    files.sort_by_key(|e| e.metadata().and_then(|m| m.modified()).ok().unwrap_or(SystemTime::UNIX_EPOCH));
    for f in files.iter().rev().skip(keep) {
        let _ = fs::remove_file(f.path());
    }
    Ok(())
}
