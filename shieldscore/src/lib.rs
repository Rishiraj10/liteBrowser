//! shieldscore FFI API - the typed message channel between the C++ WebView2 host and the Rust core.
//! Extern "C" ABI, loaded by the host as shieldscore.dll.

#![allow(non_snake_case)]

use std::ffi::{c_char, c_int, CString};
use std::sync::{Arc, Mutex, OnceLock, RwLock};
use std::path::PathBuf;

use addr::parse_domain_name;

use crate::cosmetic::{cosmetic_resources_json, hidden_class_id_selectors_json};
use crate::decision::{decide, Decision, DecisionInfo, cosmetic_active, scripts_blocked,
    fingerprinting_active, forget_me,
    block_third_party_cookies, block_all_cookies};
use crate::engine::EngineManager;
use crate::lists::ListPipeline;
use crate::settings::{
    resolve, sanitize_scriptlet_name, shields_down_for, social_block_rules, CustomScriptlet,
    SiteSettings, SettingsStore,
};
use base64::Engine as _;
use crate::store::Store;

mod cache;
mod cosmetic;
mod decision;
mod engine;
mod lists;
mod settings;
mod store;

static CORE: OnceLock<RwLock<Core>> = OnceLock::new();

pub struct Core {
    pub engine: EngineManager,
    pub settings: SettingsStore,
    pub data_dir: PathBuf,
    pub state_callback: Option<extern "C" fn(*const u16)>, // UTF-16 JSON
}

fn core() -> &'static RwLock<Core> {
    CORE.get_or_init(|| RwLock::new(Core {
        engine: EngineManager::new(),
        settings: SettingsStore::default(),
        data_dir: PathBuf::new(),
        state_callback: None,
    }))
}

/// The list pipeline lives in its own lock, separate from the core, because its work is
/// network I/O. Downloads never hold the core lock, so page loads and settings reads keep
/// running while a list is being fetched.
static PIPELINE: OnceLock<Mutex<ListPipeline>> = OnceLock::new();

fn pipeline() -> &'static Mutex<ListPipeline> {
    PIPELINE.get_or_init(|| Mutex::new(ListPipeline::new(PathBuf::new())))
}

fn push_state() {
    if let Ok(c) = core().read() {
        if let Some(cb) = c.state_callback {
            // Snapshot the resolved state for the "current site" is not known here;
            // push the full store so the panel can re-resolve per site.
            if let Ok(json) = serde_json::to_string(&c.settings) {
                if let Some(ptr) = to_wide_ptr(&json) {
                    unsafe { cb(ptr.as_ptr()); }
                    drop_wide_ptr(ptr);
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Wide-string helpers (host is C++/Win32, UTF-16)
// ---------------------------------------------------------------------------

// UTF-16 with surrogate pair support
fn from_wide_full(ptr: *const u16) -> String {
    if ptr.is_null() { return String::new(); }
    let mut len = 0usize;
    unsafe { while *ptr.add(len) != 0 { len += 1; } }
    let slice = unsafe { std::slice::from_raw_parts(ptr, len) };
    let mut out = String::with_capacity(len);
    let mut i = 0;
    while i < slice.len() {
        let cu = slice[i];
        if (0xD800..=0xDBFF).contains(&cu) && i + 1 < slice.len() {
            let low = slice[i + 1];
            if (0xDC00..=0xDFFF).contains(&low) {
                let cp = 0x10000 + (((cu - 0xD800) as u32) << 10) + ((low - 0xDC00) as u32);
                out.push(char::from_u32(cp).unwrap_or('\u{FFFD}'));
                i += 2;
                continue;
            }
        }
        out.push(char::from_u32(cu as u32).unwrap_or('\u{FFFD}'));
        i += 1;
    }
    out
}

fn to_wide_ptr(s: &str) -> Option<Vec<u16>> {
    let mut v: Vec<u16> = s.encode_utf16().collect();
    v.push(0);
    Some(v)
}

fn drop_wide_ptr(_v: Vec<u16>) {}

// ---------------------------------------------------------------------------
// FFI entry points
// ---------------------------------------------------------------------------

/// Initialize the core: data dir, bundled catalog JSON, bundled resources JSON.
/// Called once by the host at startup (before the first navigation).
#[unsafe(no_mangle)]
pub extern "C" fn shields_init(
    data_dir: *const u16,
    catalog_json: *const u16,
    resources_json: *const u16,
) -> c_int {
    let data_dir = from_wide_full(data_dir);
    // Tolerate a UTF-8 BOM (and surrounding whitespace) in the bundled JSON documents;
    // serde_json rejects a leading BOM, which would otherwise fail initialization (-2/-3).
    let strip_bom = |s: String| -> String {
        let s = s.trim_start_matches('\u{feff}');
        s.trim_start().to_string()
    };
    let catalog = strip_bom(from_wide_full(catalog_json));
    let resources = strip_bom(from_wide_full(resources_json));

    let mut core = match core().write() {
        Ok(c) => c,
        Err(_) => return -1,
    };
    core.data_dir = PathBuf::from(&data_dir);
    core.engine.data_dir = Some(PathBuf::from(&data_dir));

    // Load catalog.
    if let Err(e) = core.engine.load_catalog(&catalog) {
        core.engine.last_error = Some(format!("catalog: {}", e));
        return -2;
    }

    // Restore persisted user list preferences (list on/off overrides, custom rules, custom lists).
    load_lists_prefs(&mut core);

    // Restore persisted settings (global defaults + per-site overrides). Without this every
    // restart silently discarded the user's panel/settings changes.
    if let Ok(store) = Store::new(PathBuf::from(&data_dir).join("settings.json")).load() {
        core.settings = store;
    }

    // Load bundled resources (scriptlets + redirect resources) into the engine.
    let resources: Vec<adblock::resources::Resource> =
        if !resources.is_empty() {
            match serde_json::from_str(&resources) {
                Ok(r) => r,
                Err(e) => {
                    core.engine.last_error = Some(format!("resources parse: {}", e));
                    return -3;
                }
            }
        } else {
            Vec::new()
        };
    core.engine.set_resources(resources);

    // Derive engine state from settings: social-embed blocking rules + custom scriptlet
    // resources. Must run before the cache lookup so the cache key reflects them.
    sync_settings_derived(&mut core);

    // List pipeline: point at the data dir, load persisted update state, and hydrate the
    // engine with any cached raw-list content (offline-first, section 4 step 5).
    // Hydrate enabled custom lists from the offline list cache, if present.
    let custom_urls: Vec<(String, String)> = core.engine.custom_lists.iter()
        .filter(|c| c.enabled && c.content.is_none())
        .map(|c| (c.url.clone(), c.name.clone())).collect();
    let raw_dir = {
        let mut p = match pipeline().lock() { Ok(p) => p, Err(_) => return -2 };
        p.data_dir = PathBuf::from(&data_dir);
        p.load_state();
        for (url, name) in &custom_urls {
            let src = crate::engine::ListSource {
                url: url.clone(), title: name.clone(),
                fmt: adblock::lists::FilterFormat::Standard, permissions: 0,
            };
            if let Some(content) = p.cached_content(&src) {
                core.engine.set_custom_list_content(url, content, None);
            }
        }
        p.raw_lists_dir()
    };
    lists::load_cached_into_engine(&mut core.engine, &raw_dir);

    // Try the serialized engine cache first (fast startup); otherwise compile the cached /
    // bundled lists on this thread and hot-swap the result in.
    let cache_ok = try_load_cached_engine(&mut core);
    if !cache_ok {
        if let Err(e) = core.engine.rebuild() {
            core.engine.last_error = Some(format!("initial build: {}", e));
            return -4;
        }
    }

    drop(core);
    push_state();
    0
}

fn try_load_cached_engine(core: &mut Core) -> bool {
    // Build the key from current enabled lists to validate the cache.
    // If no cache or mismatch, rebuild from bundled content (handled by caller/rebuild).
    let key = core.engine.compute_cache_key();
    if let Some(bytes) = cache::read_engine_cache(&core.data_dir, &key) {
        let mut engine = adblock::Engine::default();
        engine.use_resources(core.engine.all_resources_vec());
        match engine.deserialize(&bytes) {
            Ok(()) => {
                core.engine.engine.store(std::sync::Arc::new(engine));
                core.engine.cache_key = Some(key);
                return true;
            }
            Err(e) => {
                core.engine.last_error = Some(format!("cache deserialize: {}", e));
            }
        }
    }
    false
}

// ---------------------------------------------------------------------------
// Persisted list preferences (on/off overrides, custom rules, custom lists)
// ---------------------------------------------------------------------------

#[derive(serde::Serialize, serde::Deserialize, Default)]
struct ListsPrefs {
    #[serde(default)]
    enabled: Vec<String>,
    #[serde(default)]
    disabled: Vec<String>,
    #[serde(default)]
    custom_rules: String,
    #[serde(default)]
    custom_lists: Vec<crate::engine::CustomList>,
}

/// Recompute engine inputs derived from settings (social blocking rules and
/// custom scriptlet resources). Returns true when either changed.
fn sync_settings_derived(c: &mut Core) -> bool {
    let rules: Vec<String> = social_block_rules(&c.settings.global)
        .into_iter()
        .map(|s| s.to_string())
        .collect();

    let mut resources: Vec<adblock::resources::Resource> = Vec::new();
    for item in &c.settings.global.custom_scriptlets {
        let name = sanitize_scriptlet_name(&item.name);
        if name.is_empty() || item.script.is_empty() { continue; }
        let res_name = format!("user-{}.js", name);
        if resources.iter().any(|r| r.name == res_name) { continue; }
        resources.push(adblock::resources::Resource {
            name: res_name,
            aliases: Vec::new(),
            kind: adblock::resources::ResourceType::Mime(
                adblock::resources::MimeType::ApplicationJavascript,
            ),
            content: base64::engine::general_purpose::STANDARD.encode(item.script.as_bytes()),
            dependencies: Vec::new(),
            permission: adblock::resources::PermissionMask::default(),
        });
    }

    let old_rules = std::mem::take(&mut c.engine.active_social_rules);
    let old_res: Vec<(String, String)> = c.engine.custom_resources.iter()
        .map(|r| (r.name.clone(), r.content.clone())).collect();
    let new_res: Vec<(String, String)> = resources.iter()
        .map(|r| (r.name.clone(), r.content.clone())).collect();
    let changed = old_rules != rules || old_res != new_res;
    c.engine.set_social_rules(rules);
    c.engine.set_custom_resources(resources);
    changed
}

fn load_lists_prefs(c: &mut Core) {
    let path = c.data_dir.join("shields_lists.json");
    let text = match std::fs::read_to_string(&path) { Ok(t) => t, Err(_) => return };
    let prefs: ListsPrefs = match serde_json::from_str(&text) { Ok(p) => p, Err(_) => return };
    for uuid in prefs.enabled {
        if c.engine.entries.contains_key(&uuid) { c.engine.set_enabled(&uuid, true); }
    }
    for uuid in prefs.disabled {
        if c.engine.entries.contains_key(&uuid) { c.engine.set_enabled(&uuid, false); }
    }
    c.engine.custom_rules = prefs.custom_rules;
    c.engine.custom_lists = prefs.custom_lists;
}

fn save_lists_prefs(c: &Core) {
    let path = c.data_dir.join("shields_lists.json");
    if c.data_dir.as_os_str().is_empty() { return; }
    let mut prefs = ListsPrefs { custom_rules: c.engine.custom_rules.clone(), ..Default::default() };
    for (uuid, entry) in &c.engine.entries {
        let on = c.engine.enabled.contains(uuid);
        if on && !entry.default_enabled { prefs.enabled.push(uuid.clone()); }
        if !on && entry.default_enabled { prefs.disabled.push(uuid.clone()); }
    }
    prefs.custom_lists = c.engine.custom_lists.iter().map(|cl| crate::engine::CustomList {
        name: cl.name.clone(), url: cl.url.clone(), enabled: cl.enabled,
        content: None, error: cl.error.clone(),
    }).collect();
    if let Ok(json) = serde_json::to_string_pretty(&prefs) {
        let _ = std::fs::write(&path, json);
    }
}

/// Download any due sources. `sources` is (uuid, ListSource). Runs on the pipeline only:
/// the core lock is NOT held, so the browser stays responsive during network I/O.
/// Returns (updated, error); updated items are (uuid, source_url, content).
fn fetch_sources(sources: &[(String, crate::engine::ListSource)]) -> (Vec<(String, String, String)>, Option<String>) {
    if sources.is_empty() { return (Vec::new(), None); }
    let mut p = match pipeline().lock() {
        Ok(p) => p,
        Err(_) => return (Vec::new(), Some("list pipeline is busy".to_string())),
    };
    match p.refresh_due(sources) {
        Ok(u) => (u, None),
        Err(e) => (Vec::new(), Some(e)),
    }
}

/// Apply downloaded content to the engine's content maps (caller holds the core write lock).
fn apply_downloads(c: &mut Core, updated: Vec<(String, String, String)>) {
    for (uuid, url, content) in updated {
        if c.engine.entries.contains_key(&uuid) {
            c.engine.set_list_content(&uuid, &url, content);
        } else {
            c.engine.set_custom_list_content(&url, content, None);
        }
    }
}

/// Offline raw-list cache directory.
fn raw_lists_dir() -> PathBuf {
    match pipeline().lock() {
        Ok(p) => p.raw_lists_dir(),
        Err(_) => PathBuf::new(),
    }
}

/// Set the state-change callback. Rust calls it (UTF-16 JSON) whenever settings or
/// block counts change, so the host can push to the panel WebView.
#[unsafe(no_mangle)]
pub extern "C" fn shields_set_state_callback(cb: extern "C" fn(*const u16)) {
    if let Ok(mut c) = core().write() {
        c.state_callback = Some(cb);
    }
}

/// Record that a list's downloaded content is available (called by the list pipeline).
#[unsafe(no_mangle)]
pub extern "C" fn shields_list_content(
    uuid: *const u16,
    source_url: *const u16,
    content: *const u16,
) -> c_int {
    let uuid = from_wide_full(uuid);
    let source_url = from_wide_full(source_url);
    let content = from_wide_full(content);
    if let Ok(mut c) = core().write() {
        c.engine.set_list_content(&uuid, &source_url, content);
        0
    } else {
        -1
    }
}

/// Enable/disable a catalog list by uuid, then rebuild + hot-swap.
#[unsafe(no_mangle)]
pub extern "C" fn shields_list_set_enabled(uuid: *const u16, enabled: c_int) -> c_int {
    let uuid = from_wide_full(uuid);
    let on = enabled != 0;
    // Phase 1 (short core lock): record the toggle and work out which sources need fetching.
    // A newly enabled list has no compiled content yet: fetch it so the toggle takes effect
    // immediately instead of waiting for the next refresh tick.
    let missing: Vec<(String, crate::engine::ListSource)> = if let Ok(mut c) = core().write() {
        c.engine.set_enabled(&uuid, on);
        if on {
            if let Some(entry) = c.engine.entries.get(&uuid).cloned() {
                entry.sources.iter()
                    .filter(|s| !c.engine.content_map.contains_key(&(uuid.clone(), s.url.clone())))
                    .map(|s| (uuid.clone(), s.clone()))
                    .collect()
            } else { Vec::new() }
        } else { Vec::new() }
    } else { return -1 };
    // Phase 2 (no core lock): download. The UI thread is free while this runs.
    let (updated, err) = fetch_sources(&missing);
    let raw_dir = raw_lists_dir();
    // Phase 3 (short core lock): apply content, fall back to cached raw lists, rebuild.
    let rc = if let Ok(mut c) = core().write() {
        if let Some(e) = err { c.engine.last_error = Some(e); }
        apply_downloads(&mut c, updated);
        // Retry cached content for sources that failed to download.
        for (u, src) in &missing {
            if !c.engine.content_map.contains_key(&(u.clone(), src.url.clone())) {
                if let Some(content) = lists::read_cached_list(&raw_dir, src) {
                    c.engine.set_list_content(u, &src.url, content);
                }
            }
        }
        let res = match c.engine.rebuild() {
            Ok(()) => 0,
            Err(e) => { c.engine.last_error = Some(e); -1 }
        };
        save_lists_prefs(&c);
        res
    } else { -1 };
    if rc == 0 { push_state(); }
    rc
}

/// Add / replace a user custom list by URL.
#[unsafe(no_mangle)]
pub extern "C" fn shields_add_custom_list(name: *const u16, url: *const u16) -> c_int {
    let name = from_wide_full(name);
    let url = from_wide_full(url);
    if url.trim().is_empty() { return -2; }
    // Phase 1: store the list entry so it shows up right away.
    if let Ok(mut c) = core().write() {
        c.engine.add_custom_list(name.clone(), url.clone());
    } else { return -1; }
    // Phase 2 (no core lock): fetch the custom list right away; without this the URL was
    // only stored and never used.
    let src = crate::engine::ListSource {
        url: url.clone(), title: name.clone(),
        fmt: adblock::lists::FilterFormat::Standard, permissions: 0,
    };
    let (updated, _err) = fetch_sources(&[(url.clone(), src.clone())]);
    let raw_dir = raw_lists_dir();
    // Phase 3: apply the content (or the offline cache), then rebuild.
    let rc = if let Ok(mut c) = core().write() {
        apply_downloads(&mut c, updated);
        if let Some(cl) = c.engine.custom_lists.iter_mut().find(|cl| cl.url == url) {
            if cl.content.is_none() {
                if let Some(content) = lists::read_cached_list(&raw_dir, &src) {
                    cl.content = Some(content);
                    cl.error = None;
                } else {
                    cl.error = Some("Could not download this list".to_string());
                }
            }
        }
        match c.engine.rebuild() {
            Ok(()) => { save_lists_prefs(&c); 0 }
            Err(e) => { c.engine.last_error = Some(e); -1 }
        }
    } else { -1 };
    if rc == 0 { push_state(); }
    rc
}

/// Remove a user-added custom filter list by URL, then rebuild.
#[unsafe(no_mangle)]
pub extern "C" fn shields_remove_custom_list(url: *const u16) -> c_int {
    let url = from_wide_full(url);
    let rc = if let Ok(mut c) = core().write() {
        let before = c.engine.custom_lists.len();
        c.engine.custom_lists.retain(|cl| cl.url != url);
        if c.engine.custom_lists.len() == before { return -2; }
        match c.engine.rebuild() {
            Ok(()) => { save_lists_prefs(&c); 0 }
            Err(e) => { c.engine.last_error = Some(e); -1 }
        }
    } else { -1 };
    if rc == 0 { push_state(); }
    rc
}

/// Get user-added custom lists (metadata only, not downloaded content) as JSON.
#[unsafe(no_mangle)]
pub extern "C" fn shields_custom_lists_get() -> *mut c_char {
    let c = match core().read() { Ok(c) => c, Err(_) => return std::ptr::null_mut() };
    let lists: Vec<serde_json::Value> = c.engine.custom_lists.iter().map(|cl| {
        serde_json::json!({
            "name": cl.name,
            "url": cl.url,
            "enabled": cl.enabled,
            "has_content": cl.content.is_some(),
            "error": cl.error.clone().unwrap_or_default(),
        })
    }).collect();
    drop(c);
    to_c_string(serde_json::to_string(&lists).unwrap_or_else(|_| "[]".to_string()))
}

/// Get custom scriptlets as JSON: [{name, script, resource}].
#[unsafe(no_mangle)]
pub extern "C" fn shields_custom_scriptlets_get() -> *mut c_char {
    let c = match core().read() { Ok(c) => c, Err(_) => return std::ptr::null_mut() };
    let items: Vec<serde_json::Value> = c.settings.global.custom_scriptlets.iter().map(|s| {
        let name = sanitize_scriptlet_name(&s.name);
        serde_json::json!({
            "name": name,
            "script": s.script,
            "resource": format!("user-{}.js", name),
        })
    }).collect();
    drop(c);
    to_c_string(serde_json::to_string(&items).unwrap_or_else(|_| "[]".to_string()))
}

/// Replace the user custom scriptlet list from JSON ([{name, script}] or {scriptlets:[...]}).
/// Names are normalized (no `user-` prefix / `.js` suffix); engine resources are rebuilt.
#[unsafe(no_mangle)]
pub extern "C" fn shields_custom_scriptlets_set(json: *const u16) -> c_int {
    let text = from_wide_full(json);
    let value: serde_json::Value = match serde_json::from_str(&text) {
        Ok(v) => v,
        Err(_) => return -1,
    };
    let list_val = match value.get("scriptlets") {
        Some(v) => v.clone(),
        None => value,
    };
    let raw: Vec<CustomScriptlet> = match serde_json::from_value(list_val) {
        Ok(v) => v,
        Err(_) => return -1,
    };
    let mut cleaned: Vec<CustomScriptlet> = Vec::new();
    for item in raw {
        let name = sanitize_scriptlet_name(&item.name);
        let script = item.script;
        if name.is_empty() || script.trim().is_empty() { return -2; }
        if name.chars().count() > 64 || script.len() > 200_000 { return -2; }
        if let Some(pos) = cleaned.iter().position(|c| c.name.eq_ignore_ascii_case(&name)) {
            cleaned[pos] = CustomScriptlet { name, script };
        } else {
            cleaned.push(CustomScriptlet { name, script });
        }
    }
    let path = core().read().ok().map(|c| c.data_dir.join("settings.json"));
    let path = match path { Some(p) => p, None => return -2 };
    {
        let mut c = match core().write() { Ok(c) => c, Err(_) => return -3 };
        c.settings.global.custom_scriptlets = cleaned;
        sync_settings_derived(&mut c);
        if let Err(e) = c.engine.rebuild() {
            c.engine.last_error = Some(e);
            return -4;
        }
        let store = c.settings.clone();
        drop(c);
        if Store::new(&path).save(&store).is_err() { return -5; }
    }
    push_state();
    0
}

/// Force-refresh every enabled list now (catalog + custom) and rebuild the engine.
/// Used by the "Update lists" button; ignores the normal update schedule.
#[unsafe(no_mangle)]
pub extern "C" fn shields_update_lists() -> c_int {
    let sources = {
        let c = match core().read() { Ok(c) => c, Err(_) => return -1 };
        let mut out: Vec<(String, crate::engine::ListSource)> = Vec::new();
        for uuid in &c.engine.enabled {
            if let Some(entry) = c.engine.entries.get(uuid) {
                for src in &entry.sources {
                    out.push((uuid.clone(), src.clone()));
                }
            }
        }
        for cl in &c.engine.custom_lists {
            if cl.enabled && !cl.url.trim().is_empty() {
                out.push((format!("custom:{}", cl.url), crate::engine::ListSource {
                    url: cl.url.clone(), title: cl.name.clone(),
                    fmt: adblock::lists::FilterFormat::Standard, permissions: 0,
                }));
            }
        }
        out
    };
    // Phase 1: force every source to be due again (pipeline lock only).
    if let Ok(mut p) = pipeline().lock() {
        for st in p.states.values_mut() {
            st.next_check = std::time::UNIX_EPOCH;
            st.fail_count = 0;
        }
    }
    // Phase 2 (no core lock): download. The caller's UI thread is free while this runs.
    let (updated, err) = fetch_sources(&sources);
    let raw_dir = raw_lists_dir();
    // Phase 3: apply, fall back to cached raw lists for sources that could not be fetched, rebuild.
    let rc = if let Ok(mut c) = core().write() {
        if let Some(e) = err { c.engine.last_error = Some(e); }
        apply_downloads(&mut c, updated);
        for (uuid, src) in &sources {
            if c.engine.entries.contains_key(uuid) {
                if !c.engine.content_map.contains_key(&(uuid.clone(), src.url.clone())) {
                    if let Some(content) = lists::read_cached_list(&raw_dir, src) {
                        c.engine.set_list_content(uuid, &src.url, content);
                    }
                }
            } else if let Some(cl) = c.engine.custom_lists.iter_mut().find(|cl| cl.url == src.url) {
                if cl.content.is_none() {
                    if let Some(content) = lists::read_cached_list(&raw_dir, src) {
                        cl.content = Some(content);
                        cl.error = None;
                    } else {
                        cl.error = Some("Could not download this list".to_string());
                    }
                }
            }
        }
        match c.engine.rebuild() {
            Ok(()) => 0,
            Err(e) => { c.engine.last_error = Some(e); -1 }
        }
    } else { -1 };
    if rc == 0 { push_state(); }
    rc
}

/// Set custom rules text (site/user cosmetic + network rules), then rebuild.
#[unsafe(no_mangle)]
pub extern "C" fn shields_set_custom_rules(rules: *const u16) -> c_int {
    let rules = from_wide_full(rules);
    if let Ok(mut c) = core().write() {
        c.engine.set_custom_rules(rules);
        let res = match c.engine.rebuild() {
            Ok(()) => { save_lists_prefs(&c); 0 }
            Err(e) => { c.engine.last_error = Some(e); -1 }
        };
        drop(c);
        if res == 0 { push_state(); }
        res
    } else {
        -1
    }
}

/// Force a full engine rebuild + hot swap (background list update).
#[unsafe(no_mangle)]
pub extern "C" fn shields_rebuild() -> c_int {
    if let Ok(mut c) = core().write() {
        match c.engine.rebuild() {
            Ok(()) => { push_state(); 0 }
            Err(e) => { c.engine.last_error = Some(e); -1 }
        }
    } else {
        -1
    }
}

/// Background list/update tick: download any due lists, then rebuild + hot-swap the engine.
/// Safe to call periodically (e.g. every 6 hours) from a non-UI thread; it never blocks page loads.
#[unsafe(no_mangle)]
pub extern "C" fn shields_refresh_lists() -> c_int {
    // Snapshot enabled sources without holding engine borrows across the download phase.
    // Includes enabled custom lists (uuid = "custom:" + url) so user-added lists download too.
    let sources = {
        let c = match core().read() { Ok(c) => c, Err(_) => return -1 };
        let mut out: Vec<(String, crate::engine::ListSource)> = Vec::new();
        for uuid in &c.engine.enabled {
            let entry = match c.engine.entries.get(uuid) {
                Some(e) => e,
                None => continue,
            };
            for src in &entry.sources {
                out.push((uuid.clone(), src.clone()));
            }
        }
        for cl in &c.engine.custom_lists {
            if cl.enabled && cl.content.is_none() && !cl.url.trim().is_empty() {
                out.push((format!("custom:{}", cl.url), crate::engine::ListSource {
                    url: cl.url.clone(), title: cl.name.clone(),
                    fmt: adblock::lists::FilterFormat::Standard, permissions: 0,
                }));
            }
        }
        out
    };
    if sources.is_empty() { return 0; }

    // Phase 1 (short read lock): how many protected items are still missing content?
    let missing_before = {
        let c = match core().read() { Ok(c) => c, Err(_) => return -1 };
        c.engine.custom_lists.iter().filter(|cl| cl.enabled && cl.content.is_none()).count()
            + c.engine.enabled.iter().filter(|u| {
                c.engine.entries.get(*u).map_or(false, |e| e.sources.iter().any(|s| !c.engine.content_map.contains_key(&((*u).clone(), s.url.clone()))))
            }).count()
    };
    // Phase 2 (no core lock): download on the pipeline.
    let (updated, err) = fetch_sources(&sources);
    // Phase 3 (short write lock): apply and rebuild only if something changed.
    let rc = if let Ok(mut c) = core().write() {
        if let Some(e) = err { c.engine.last_error = Some(e); }
        apply_downloads(&mut c, updated);
        let missing_after = c.engine.custom_lists.iter().filter(|cl| cl.enabled && cl.content.is_none()).count()
            + c.engine.enabled.iter().filter(|u| {
                c.engine.entries.get(*u).map_or(false, |e| e.sources.iter().any(|s| !c.engine.content_map.contains_key(&((*u).clone(), s.url.clone()))))
            }).count();
        if missing_after != missing_before {
            match c.engine.rebuild() {
                Ok(()) => 0,
                Err(e) => { c.engine.last_error = Some(e); -1 }
            }
        } else { 0 }
    } else { -1 };
    if rc == 0 { push_state(); }
    rc
}

/// Get the full settings store as JSON (global + per-site overrides).
#[unsafe(no_mangle)]
pub extern "C" fn shields_settings_get() -> *mut c_char {
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return std::ptr::null_mut(),
    };
    match serde_json::to_string(&c.settings) {
        Ok(json) => to_c_string(json),
        Err(_) => std::ptr::null_mut(),
    }
}

/// Replace the entire settings store, persist atomically, re-resolve.
#[unsafe(no_mangle)]
pub extern "C" fn shields_settings_set(json: *const u16) -> c_int {
    let text = from_wide_full(json);
    let mut store: SettingsStore = match serde_json::from_str(&text) {
        Ok(s) => s,
        Err(_) => return -1,
    };
    store.version = crate::settings::SETTINGS_VERSION; // force current
    let path = core().read().ok().map(|c| c.data_dir.join("settings.json"));
    let path = match path { Some(p) => p, None => return -2 };
    let store_clone = store.clone();
    {
        let mut c = match core().write() { Ok(c) => c, Err(_) => return -3 };
        c.settings = store;
        sync_settings_derived(&mut c);
        if let Err(e) = c.engine.rebuild() {
            c.engine.last_error = Some(e);
        }
    }
    let store_ref = core().read().ok().and_then(|c| Some(c.settings.clone())).unwrap_or_default();
    Store::new(&path).save(&store_ref).ok();
    drop(store_clone);
    push_state();
    0
}

/// Resolve effective settings for a site (registrable domain) as JSON.
#[unsafe(no_mangle)]
pub extern "C" fn shields_resolve(site: *const u16) -> *mut c_char {
    let site = from_wide_full(site);
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return std::ptr::null_mut(),
    };
    let resolved = resolve(&c.settings, &site);
    // Serialize a panel-friendly view.
    let out = serde_json::json!({
        "site": site,
        "shields": resolved.shields,
        "trackers_and_ads": resolved.trackers_and_ads,
        "cookies": resolved.cookies,
        "fingerprinting": resolved.fingerprinting,
        "scripts": resolved.scripts,
        "https_upgrade": resolved.https_upgrade,
        "forget_me": resolved.forget_me,
        "show_stats_blocked": resolved.show_stats_blocked,
        "adblock_only": resolved.adblock_only,
        "store_contact_info": resolved.store_contact_info,
        "contact_info": resolved.contact_info,
        "allow_element_blocking_private": resolved.allow_element_blocking_private,
        "developer_mode": resolved.developer_mode,
        "social_facebook": resolved.social_facebook,
        "social_twitter": resolved.social_twitter,
        "social_linkedin": resolved.social_linkedin,
        "social_google": resolved.social_google,
        "fp_font": resolved.fp_font,
        "fp_language": resolved.fp_language,
        "fp_screen": resolved.fp_screen,
        "fp_user_agent": resolved.fp_user_agent,
        "shields_source": format!("{:?}", resolved.shields_source),
        "level_source": format!("{:?}", resolved.level_source),
    });
    drop(c);
    match serde_json::to_string(&out) {
        Ok(json) => to_c_string(json),
        Err(_) => std::ptr::null_mut(),
    }
}

/// Set a single per-site setting field, persist, rebuild if needed.
#[unsafe(no_mangle)]
pub extern "C" fn shields_set_site_setting(
    site: *const u16,
    field: *const u16,
    value: *const u16,
) -> c_int {
    let site = from_wide_full(site);
    let field = from_wide_full(field);
    let value = from_wide_full(value);
    let path = core().read().ok().map(|c| c.data_dir.join("settings.json"));
    let path = match path { Some(p) => p, None => return -2 };
    {
        let mut c = match core().write() { Ok(c) => c, Err(_) => return -3 };
        let entry = c.settings.sites.entry(site.clone()).or_insert_with(SiteSettings::empty);
        match field.as_str() {
            "shields" => entry.shields = parse_shields(&value),
            "trackers_and_ads" => entry.trackers_and_ads = parse_level(&value),
            "cookies" => entry.cookies = parse_cookie(&value),
            "fingerprinting" => entry.fingerprinting = parse_fp(&value),
            "scripts" => entry.scripts = parse_scripts(&value),
            "https_upgrade" => entry.https_upgrade = parse_https(&value),
            "forget_me" => entry.forget_me = parse_forget(&value),
            "fp_font" => entry.fp_font = parse_bool(&value),
            "fp_language" => entry.fp_language = parse_bool(&value),
            "fp_screen" => entry.fp_screen = parse_bool(&value),
            "fp_user_agent" => entry.fp_user_agent = parse_bool(&value),
            _ => return -4,
        }
        // Persist.
        let store = c.settings.clone();
        drop(c);
        if let Err(_e) = Store::new(&path).save(&store) {
            return -5;
        }
    }
    // Rebuild engine if network-relevant setting changed (level/shields affect blocking).
    if field == "shields" || field == "trackers_and_ads" {
        if let Ok(mut c) = core().write() {
            let _ = c.engine.rebuild();
        }
    }
    push_state();
    0
}

/// Reset a site to defaults (remove its override).
#[unsafe(no_mangle)]
pub extern "C" fn shields_reset_site(site: *const u16) -> c_int {
    let site = from_wide_full(site);
    let path = core().read().ok().map(|c| c.data_dir.join("settings.json"));
    let path = match path { Some(p) => p, None => return -2 };
    {
        let mut c = match core().write() { Ok(c) => c, Err(_) => return -3 };
        c.settings.sites.remove(&site);
        let store = c.settings.clone();
        drop(c);
        if let Err(_e) = Store::new(&path).save(&store) {
            return -5;
        }
    }
    push_state();
    0
}

/// Reset all site overrides.
#[unsafe(no_mangle)]
pub extern "C" fn shields_reset_all_sites() -> c_int {
    let path = core().read().ok().map(|c| c.data_dir.join("settings.json"));
    let path = match path { Some(p) => p, None => return -2 };
    {
        let mut c = match core().write() { Ok(c) => c, Err(_) => return -3 };
        c.settings.sites.clear();
        let store = c.settings.clone();
        drop(c);
        if let Err(_e) = Store::new(&path).save(&store) {
            return -5;
        }
    }
    push_state();
    0
}

// ---------------------------------------------------------------------------
// The single per-request decision (section 5). Called from the host's WebResourceRequested hook.
// ---------------------------------------------------------------------------

#[repr(C)]
pub struct ShieldDecision {
    pub kind: c_int,        // 0=Allow,1=Block,2=Redirect,3=Rewrite
    pub matched: c_int,
    pub exception: c_int,
    pub important: c_int,
    pub is_third_party: c_int,
    pub extra_len: c_int,   // UTF-16 code units in `extra`
    pub extra: [u16; 1024], // redirect resource name or rewritten URL
}

fn decision_kind(d: &Decision) -> c_int {
    match d {
        Decision::Allow => 0,
        Decision::Block => 1,
        Decision::Redirect { .. } => 2,
        Decision::Rewrite { .. } => 3,
    }
}

fn fill_extra(buf: &mut [u16; 1024], s: &str) -> c_int {
    let units: Vec<u16> = s.encode_utf16().collect();
    let n = units.len().min(buf.len());
    buf[..n].copy_from_slice(&units[..n]);
    n as c_int
}

/// Synchronous decision for one network request. Host supplies URL, source page URL,
/// engine request-type string, HTTP method, and the site's registrable domain.
#[unsafe(no_mangle)]
pub extern "C" fn shields_decide(
    url: *const u16,
    source_url: *const u16,
    request_type: *const u16,
    method: *const u16,
    site: *const u16,
    out: *mut ShieldDecision,
) -> c_int {
    if out.is_null() { return -1; }
    let url = from_wide_full(url);
    let source_url = from_wide_full(source_url);
    let rtype = from_wide_full(request_type);
    let method = from_wide_full(method);
    let site = from_wide_full(site);

    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return -2,
    };
    let resolved = resolve(&c.settings, &site);
    let engine = c.engine.current_engine();
    drop(c);

    let info = decide(&engine, &resolved, &url, &source_url, &rtype, &method);

    // Record blocked / redirected / rewritten requests for the Shields log page.
    // Only non-Allow decisions take the write lock, so the hot path stays lock-free for reads.
    match &info.decision {
        Decision::Block | Decision::Redirect { .. } | Decision::Rewrite { .. } => {
            let redirect = match &info.decision { Decision::Redirect { resource } => Some(resource.clone()), _ => None };
            let rewritten = match &info.decision { Decision::Rewrite { url } => Some(url.clone()), _ => None };
            if let Ok(mut c) = core().write() {
                c.engine.log_block(&url, &rtype, &method, info.is_third_party, info.matched,
                                   info.important, redirect, rewritten);
            }
        }
        Decision::Allow => {}
    }

    unsafe {
        (*out).kind = decision_kind(&info.decision);
        (*out).matched = info.matched as c_int;
        (*out).exception = info.exception as c_int;
        (*out).important = info.important as c_int;
        (*out).is_third_party = info.is_third_party as c_int;
        match &info.decision {
            Decision::Redirect { resource } => (*out).extra_len = fill_extra(&mut (*out).extra, resource),
            Decision::Rewrite { url } => (*out).extra_len = fill_extra(&mut (*out).extra, url),
            _ => (*out).extra_len = 0,
        }
    }
    0
}

/// Per-page cosmetic resources as JSON (called on each navigation).
#[unsafe(no_mangle)]
pub extern "C" fn shields_cosmetic_json(url: *const u16, site: *const u16) -> *mut c_char {
    let url = from_wide_full(url);
    let site = from_wide_full(site);
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return std::ptr::null_mut(),
    };
    let resolved = resolve(&c.settings, &site);
    let json = cosmetic_resources_json(&c.engine, &url, &resolved);
    drop(c);
    to_c_string(json)
}

/// Extra generic-hide selectors for classes/ids observed on the page (JSON arrays).
#[unsafe(no_mangle)]
pub extern "C" fn shields_hidden_selectors(
    classes_json: *const u16,
    ids_json: *const u16,
    exceptions_json: *const u16,
) -> *mut c_char {
    let classes: Vec<String> = parse_json_array(classes_json);
    let ids: Vec<String> = parse_json_array(ids_json);
    let exceptions: Vec<String> = parse_json_array(exceptions_json);
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return std::ptr::null_mut(),
    };
    let json = hidden_class_id_selectors_json(&c.engine, &classes, &ids, &exceptions);
    drop(c);
    to_c_string(json)
}

/// Whether cosmetic/scriptlet injection is active for a site.
#[unsafe(no_mangle)]
pub extern "C" fn shields_cosmetic_active(site: *const u16) -> c_int {
    let site = from_wide_full(site);
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return 0,
    };
    let resolved = resolve(&c.settings, &site);
    drop(c);
    if cosmetic_active(&resolved) { 1 } else { 0 }
}

/// Whether scripts should be blocked for this site.
#[unsafe(no_mangle)]
pub extern "C" fn shields_scripts_blocked(site: *const u16) -> c_int {
    let site = from_wide_full(site);
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return 0,
    };
    let resolved = resolve(&c.settings, &site);
    drop(c);
    if scripts_blocked(&resolved) { 1 } else { 0 }
}

/// Whether HTTPS should be upgraded for a main-frame http:// navigation.
#[unsafe(no_mangle)]
pub extern "C" fn shields_https_upgrade(host: *const u16, is_localhost: c_int, is_ip: c_int,
                                         is_single_label: c_int, is_local_domain: c_int) -> c_int {
    let host = from_wide_full(host);
    // We don't need settings here for the host analysis part; but we do need site settings
    // for the https_upgrade preference. However, host analysis is done by the host.
    // For now, return based on host analysis only; the host checks the site setting separately.
    let _ = host;
    if is_localhost != 0 || is_ip != 0 || is_single_label != 0 || is_local_domain != 0 {
        return 0;
    }
    1 // candidate for upgrade; host checks site setting
}

/// Whether fingerprinting protections are active for this site.
#[unsafe(no_mangle)]
pub extern "C" fn shields_fingerprinting_active(site: *const u16) -> c_int {
    let site = from_wide_full(site);
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return 0,
    };
    let resolved = resolve(&c.settings, &site);
    drop(c);
    if fingerprinting_active(&resolved) { 1 } else { 0 }
}

/// Whether "Forget me when I close this site" is on.
#[unsafe(no_mangle)]
pub extern "C" fn shields_forget_me(site: *const u16) -> c_int {
    let site = from_wide_full(site);
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return 0,
    };
    let resolved = resolve(&c.settings, &site);
    drop(c);
    if forget_me(&resolved) { 1 } else { 0 }
}

/// Cookie policy for a site: 0=BlockThirdParty, 1=BlockAll, 2=AllowAll.
#[unsafe(no_mangle)]
pub extern "C" fn shields_cookie_policy(site: *const u16) -> c_int {
    let site = from_wide_full(site);
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return 0,
    };
    let resolved = resolve(&c.settings, &site);
    drop(c);
    match resolved.cookies {
        crate::settings::CookiePolicy::BlockThirdParty => 0,
        crate::settings::CookiePolicy::BlockAll => 1,
        crate::settings::CookiePolicy::AllowAll => 2,
    }
}

/// Whether third-party cookies should be blocked for this site.
#[unsafe(no_mangle)]
pub extern "C" fn shields_block_third_party_cookies(site: *const u16) -> c_int {
    let site = from_wide_full(site);
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return 0,
    };
    let resolved = resolve(&c.settings, &site);
    drop(c);
    if block_third_party_cookies(&resolved) { 1 } else { 0 }
}

/// Whether all cookies should be blocked for this site.
#[unsafe(no_mangle)]
pub extern "C" fn shields_block_all_cookies(site: *const u16) -> c_int {
    let site = from_wide_full(site);
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return 0,
    };
    let resolved = resolve(&c.settings, &site);
    drop(c);
    if block_all_cookies(&resolved) { 1 } else { 0 }
}

/// Analyze a hostname for HTTPS-upgrade exclusions (section 9 item 4).
/// Returns a bitmask: 1=localhost, 2=IP address, 4=single-label, 8=.local domain.
#[unsafe(no_mangle)]
pub extern "C" fn shields_analyze_host(host: *const u16) -> c_int {
    let host = from_wide_full(host);
    let mut flags: c_int = 0;
    let hl = host.to_ascii_lowercase();
    // localhost
    if hl == "localhost" || hl.ends_with(".localhost") {
        flags |= 1;
    }
    // .local domain
    if hl == ".local" || hl.ends_with(".local") {
        flags |= 8;
    }
    // IP address (v4 dotted or v6)
    if is_ip_address(&hl) {
        flags |= 2;
    }
    // single-label (no dots)
    if !hl.contains('.') {
        flags |= 4;
    }
    flags
}

fn is_ip_address(s: &str) -> bool {
    // IPv4: four octets
    let parts: Vec<&str> = s.split('.').collect();
    if parts.len() == 4 {
        let mut ok = true;
        for p in &parts {
            if let Ok(n) = p.parse::<u8>() {
                let _ = n;
            } else {
                ok = false;
            }
        }
        if ok { return true; }
    }
    // IPv6: contains ':'
    if s.contains(':') {
        return true;
    }
    false
}

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

fn to_c_string(s: String) -> *mut c_char {
    match CString::new(s) {
        Ok(c) => c.into_raw(),
        Err(_) => std::ptr::null_mut(),
    }
}

/// Free a string allocated by this DLL. Must be called by the host.
#[unsafe(no_mangle)]
pub extern "C" fn shields_free(s: *mut c_char) {
    if !s.is_null() {
        unsafe { let _ = CString::from_raw(s); }
    }
}

fn parse_json_array(ptr: *const u16) -> Vec<String> {
    let text = from_wide_full(ptr);
    if text.trim().is_empty() { return Vec::new(); }
    serde_json::from_str(&text).unwrap_or_else(|_| Vec::new())
}

fn parse_shields(v: &str) -> Option<crate::settings::ShieldsState> {
    match v { "Up" => Some(crate::settings::ShieldsState::Up), "Down" => Some(crate::settings::ShieldsState::Down), _ => None }
}
fn parse_level(v: &str) -> Option<crate::settings::BlockLevel> {
    match v { "AllowAll" => Some(crate::settings::BlockLevel::AllowAll), "Standard" => Some(crate::settings::BlockLevel::Standard), "Aggressive" => Some(crate::settings::BlockLevel::Aggressive), _ => None }
}
fn parse_cookie(v: &str) -> Option<crate::settings::CookiePolicy> {
    match v { "BlockThirdParty" => Some(crate::settings::CookiePolicy::BlockThirdParty), "BlockAll" => Some(crate::settings::CookiePolicy::BlockAll), "AllowAll" => Some(crate::settings::CookiePolicy::AllowAll), _ => None }
}
fn parse_fp(v: &str) -> Option<crate::settings::Fingerprinting> {
    match v { "Allow" => Some(crate::settings::Fingerprinting::Allow), "Standard" => Some(crate::settings::Fingerprinting::Standard), _ => None }
}
fn parse_scripts(v: &str) -> Option<crate::settings::Scripts> {
    match v { "Allow" => Some(crate::settings::Scripts::Allow), "Block" => Some(crate::settings::Scripts::Block), _ => None }
}
fn parse_https(v: &str) -> Option<crate::settings::HttpsUpgrade> {
    match v {
        "Standard" | "Upgrade" => Some(crate::settings::HttpsUpgrade::Standard),
        "Strict" => Some(crate::settings::HttpsUpgrade::Strict),
        "Disabled" | "DontUpgrade" => Some(crate::settings::HttpsUpgrade::Disabled),
        _ => None,
    }
}
fn parse_bool(v: &str) -> Option<bool> {
    match v.trim().to_ascii_lowercase().as_str() {
        "true" | "1" | "on" | "yes" => Some(true),
        "false" | "0" | "off" | "no" => Some(false),
        _ => None,
    }
}
fn parse_forget(v: &str) -> Option<crate::settings::ForgetMe> {
    match v { "On" => Some(crate::settings::ForgetMe::On), "Off" => Some(crate::settings::ForgetMe::Off), _ => None }
}

// Re-export last_error accessor for diagnostics.
#[unsafe(no_mangle)]
pub extern "C" fn shields_last_error() -> *mut c_char {
    let c = match core().read() { Ok(c) => c, Err(_) => return std::ptr::null_mut() };
    let e = c.engine.last_error.clone().unwrap_or_default();
    drop(c);
    to_c_string(e)
}

/// Extract the registrable domain (eTLD+1) of a URL, for use as the per-site key.
/// Returns the host unchanged if it cannot be parsed (e.g. IP addresses, localhost).
#[unsafe(no_mangle)]
pub extern "C" fn shields_registrable_domain(url: *const u16) -> *mut c_char {
    let url = from_wide_full(url);
    let host = extract_hostname(&url);
    let domain = parse_domain_name(host)
        .ok()
        .and_then(|n| n.root().map(|s| s.to_string()))
        .unwrap_or_else(|| host.to_string());
    to_c_string(domain)
}

/// Strip scheme/path/query/port from a URL, leaving the host (possibly with port removed).
fn extract_hostname(url: &str) -> &str {
    let rest = url.split("://").nth(1).unwrap_or(url);
    let rest = rest.split('/').next().unwrap_or(rest);
    let rest = rest.split('?').next().unwrap_or(rest);
    let rest = rest.split('#').next().unwrap_or(rest);
    rest.split(':').next().unwrap_or(rest)
}

/// Set a global setting field (not per-site).
#[unsafe(no_mangle)]
pub extern "C" fn shields_set_global_setting(field: *const u16, value: *const u16) -> c_int {
    let field = from_wide_full(field);
    let value = from_wide_full(value);
    let path = core().read().ok().map(|c| c.data_dir.join("settings.json"));
    let path = match path { Some(p) => p, None => return -2 };
    {
        let mut c = match core().write() { Ok(c) => c, Err(_) => return -3 };
        match field.as_str() {
            "shields" => c.settings.global.shields = parse_shields(&value).unwrap_or(c.settings.global.shields),
            "trackers_and_ads" => c.settings.global.trackers_and_ads = parse_level(&value).unwrap_or(c.settings.global.trackers_and_ads),
            "cookies" => c.settings.global.cookies = parse_cookie(&value).unwrap_or(c.settings.global.cookies),
            "fingerprinting" => c.settings.global.fingerprinting = parse_fp(&value).unwrap_or(c.settings.global.fingerprinting),
            "scripts" => c.settings.global.scripts = parse_scripts(&value).unwrap_or(c.settings.global.scripts),
            "https_upgrade" => c.settings.global.https_upgrade = parse_https(&value).unwrap_or(c.settings.global.https_upgrade),
            "forget_me" => c.settings.global.forget_me = parse_forget(&value).unwrap_or(c.settings.global.forget_me),
            "show_stats_blocked" => c.settings.global.show_stats_blocked = parse_bool(&value).unwrap_or(c.settings.global.show_stats_blocked),
            "store_contact_info" => c.settings.global.store_contact_info = parse_bool(&value).unwrap_or(c.settings.global.store_contact_info),
            "contact_info" => {
                let mut v = value.trim().to_string();
                if v.chars().count() > 512 { v = v.chars().take(512).collect(); }
                c.settings.global.contact_info = v;
            }
            "allow_element_blocking_private" => c.settings.global.allow_element_blocking_private = parse_bool(&value).unwrap_or(c.settings.global.allow_element_blocking_private),
            "developer_mode" => c.settings.global.developer_mode = parse_bool(&value).unwrap_or(c.settings.global.developer_mode),
            "adblock_only" => c.settings.global.adblock_only = parse_bool(&value).unwrap_or(c.settings.global.adblock_only),
            "social_facebook" => c.settings.global.social_facebook = parse_bool(&value).unwrap_or(c.settings.global.social_facebook),
            "social_twitter" => c.settings.global.social_twitter = parse_bool(&value).unwrap_or(c.settings.global.social_twitter),
            "social_linkedin" => c.settings.global.social_linkedin = parse_bool(&value).unwrap_or(c.settings.global.social_linkedin),
            "social_google" => c.settings.global.social_google = parse_bool(&value).unwrap_or(c.settings.global.social_google),
            "fp_font" => c.settings.global.fp_font = parse_bool(&value).unwrap_or(c.settings.global.fp_font),
            "fp_language" => c.settings.global.fp_language = parse_bool(&value).unwrap_or(c.settings.global.fp_language),
            "fp_screen" => c.settings.global.fp_screen = parse_bool(&value).unwrap_or(c.settings.global.fp_screen),
            "fp_user_agent" => c.settings.global.fp_user_agent = parse_bool(&value).unwrap_or(c.settings.global.fp_user_agent),
            _ => return -4,
        }
        let derived_changed = sync_settings_derived(&mut c);
        if derived_changed || field == "shields" || field == "trackers_and_ads" {
            let _ = c.engine.rebuild();
        }
        let store = c.settings.clone();
        drop(c);
        if let Err(_e) = Store::new(&path).save(&store) {
            return -5;
        }
    }
    push_state();
    0
}

/// Reset all settings to built-in defaults.
#[unsafe(no_mangle)]
pub extern "C" fn shields_reset_all_settings() -> c_int {
    let path = core().read().ok().map(|c| c.data_dir.join("settings.json"));
    let path = match path { Some(p) => p, None => return -2 };
    {
        let mut c = match core().write() { Ok(c) => c, Err(_) => return -3 };
        c.settings = SettingsStore::default();
        sync_settings_derived(&mut c);
        let _ = c.engine.rebuild();
        let store = c.settings.clone();
        drop(c);
        if let Err(_e) = Store::new(&path).save(&store) {
            return -5;
        }
    }
    push_state();
    0
}

/// Export settings as JSON.
#[unsafe(no_mangle)]
pub extern "C" fn shields_export_settings() -> *mut c_char {
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return std::ptr::null_mut(),
    };
    let json = serde_json::to_string(&c.settings).unwrap_or_default();
    drop(c);
    to_c_string(json)
}

/// Import settings from JSON (validate all or nothing).
#[unsafe(no_mangle)]
pub extern "C" fn shields_import_settings(json: *const u16) -> c_int {
    let text = from_wide_full(json);
    let mut store: SettingsStore = match serde_json::from_str(&text) {
        Ok(s) => s,
        Err(_) => return -1,
    };
    store.version = crate::settings::SETTINGS_VERSION;
    let path = core().read().ok().map(|c| c.data_dir.join("settings.json"));
    let path = match path { Some(p) => p, None => return -2 };
    {
        let mut c = match core().write() { Ok(c) => c, Err(_) => return -3 };
        c.settings = store;
        sync_settings_derived(&mut c);
        let _ = c.engine.rebuild();
        let store = c.settings.clone();
        drop(c);
        if let Err(_e) = Store::new(&path).save(&store) {
            return -5;
        }
    }
    push_state();
    0
}

/// Delete a site override.
#[unsafe(no_mangle)]
pub extern "C" fn shields_delete_site(site: *const u16) -> c_int {
    let site = from_wide_full(site);
    let path = core().read().ok().map(|c| c.data_dir.join("settings.json"));
    let path = match path { Some(p) => p, None => return -2 };
    {
        let mut c = match core().write() { Ok(c) => c, Err(_) => return -3 };
        c.settings.sites.remove(&site);
        let store = c.settings.clone();
        drop(c);
        if let Err(_e) = Store::new(&path).save(&store) {
            return -5;
        }
    }
    push_state();
    0
}

/// Clear the blocked-request log.
#[unsafe(no_mangle)]
pub extern "C" fn shields_clear_log() -> c_int {
    let mut c = match core().write() { Ok(c) => c, Err(_) => return -1 };
    c.engine.blocked_log.clear();
    drop(c);
    0
}

/// Get all catalog entries with enabled state and list state (for filter lists page).
#[unsafe(no_mangle)]
pub extern "C" fn shields_lists_get() -> *mut c_char {
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return std::ptr::null_mut(),
    };
    let entries: Vec<serde_json::Value> = c.engine.entries.values().map(|e| {
        serde_json::json!({
            "uuid": e.uuid,
            "title": e.title,
            "enabled": c.engine.enabled.contains(&e.uuid),
            "default_enabled": e.default_enabled,
            "first_party_protections": e.first_party_protections,
            "supports_windows": e.supports_windows,
            "sources": e.sources.iter().map(|s| {
                let content = c.engine.content_map.get(&(e.uuid.clone(), s.url.clone()));
                serde_json::json!({
                    "url": s.url,
                    "title": s.title,
                    "format": match s.fmt { adblock::lists::FilterFormat::Standard => "Standard", adblock::lists::FilterFormat::Hosts => "Hosts" },
                    "permissions": s.permissions,
                    "has_content": content.is_some(),
                })
            }).collect::<Vec<_>>(),
            "error": c.engine.last_error.as_ref().map(|e| e.as_str()).unwrap_or(""),
        })
    }).collect();
    drop(c);
    let json = serde_json::to_string(&entries).unwrap_or_else(|_| "[]".to_string());
    to_c_string(json)
}

/// Get custom rules text.
#[unsafe(no_mangle)]
pub extern "C" fn shields_custom_rules_get() -> *mut c_char {
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return std::ptr::null_mut(),
    };
    let rules = c.engine.custom_rules.clone();
    drop(c);
    to_c_string(rules)
}

/// Get all site overrides (for site overrides page).
#[unsafe(no_mangle)]
pub extern "C" fn shields_sites_get() -> *mut c_char {
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return std::ptr::null_mut(),
    };
    let sites: Vec<serde_json::Value> = c.settings.sites.iter().map(|(site, settings)| {
        serde_json::json!({
            "site": site,
            "shields": settings.shields.map(|s| format!("{:?}", s)),
            "trackers_and_ads": settings.trackers_and_ads.map(|s| format!("{:?}", s)),
            "cookies": settings.cookies.map(|s| format!("{:?}", s)),
            "fingerprinting": settings.fingerprinting.map(|s| format!("{:?}", s)),
            "scripts": settings.scripts.map(|s| format!("{:?}", s)),
            "https_upgrade": settings.https_upgrade.map(|s| format!("{:?}", s)),
            "forget_me": settings.forget_me.map(|s| format!("{:?}", s)),
            "fp_font": settings.fp_font,
            "fp_language": settings.fp_language,
            "fp_screen": settings.fp_screen,
            "fp_user_agent": settings.fp_user_agent,
        })
    }).collect();
    drop(c);
    let json = serde_json::to_string(&sites).unwrap_or_else(|_| "[]".to_string());
    to_c_string(json)
}

/// Get recent blocked-request log (for Shields log page).
#[unsafe(no_mangle)]
pub extern "C" fn shields_log_get() -> *mut c_char {
    let c = match core().read() {
        Ok(c) => c,
        Err(_) => return std::ptr::null_mut(),
    };
    let log: Vec<serde_json::Value> = c.engine.blocked_log.iter().map(|e| {
        serde_json::json!({
            "url": e.url,
            "request_type": e.request_type,
            "method": e.method,
            "is_third_party": e.is_third_party,
            "matched": e.matched,
            "important": e.important,
            "redirect": e.redirect,
            "rewritten_url": e.rewritten_url,
            "time": e.time,
        })
    }).collect();
    drop(c);
    let json = serde_json::to_string(&log).unwrap_or_else(|_| "[]".to_string());
    to_c_string(json)
}

#[cfg(test)]
mod perf_bench {
    use super::*;
    use adblock::lists::FilterFormat;
    use crate::decision::decide;
    use crate::engine::{self, EngineManager};
    use crate::settings::{
        BlockLevel, CookiePolicy, ForgetMe, Fingerprinting, HttpsUpgrade, ResolvedSettings,
        Scripts, ShieldsState,
    };
    use std::sync::Arc;
    use std::time::Instant;

    fn percentile(sorted: &mut Vec<u64>, p: f64) -> u64 {
        sorted.sort_unstable();
        let idx = ((p / 100.0) * (sorted.len() as f64 - 1.0)).round() as usize;
        sorted[idx.min(sorted.len() - 1)]
    }

    fn build_test_engine() -> EngineManager {
        let mut engine = EngineManager::new();
        engine.entries.insert("test-list".to_string(), engine::CatalogEntry {
            uuid: "test-list".to_string(),
            title: "Test Block List".to_string(),
            sources: vec![engine::ListSource {
                url: "http://test/list.txt".to_string(),
                title: "Test Block List".to_string(),
                fmt: FilterFormat::Standard,
                permissions: 0,
            }],
            permissions: 0,
            default_enabled: true,
            first_party_protections: false,
            supports_windows: true,
        });
        engine.enabled.insert("test-list".to_string());
        engine.set_list_content("test-list", "http://test/list.txt",
            "||tracker.example.com^\n||ads.example.com^\n||analytics.example.com^".to_string());
        let _ = engine.rebuild();
        engine
    }

    #[test]
    fn bench_decision_performance() {
        let engine = build_test_engine();
        let engine_arc = Arc::new(engine);

        let requests: Vec<(&str, &str, &str, &str)> = vec![
            ("http://site-a.test/page.html", "http://site-a.test/page.html", "document", "GET"),
            ("http://tracker.example.com/script.js", "http://site-a.test/page.html", "script", "GET"),
            ("http://site-a.test/image.png", "http://site-a.test/page.html", "image", "GET"),
            ("http://ads.example.com/banner.gif", "http://site-a.test/page.html", "image", "GET"),
            ("http://analytics.example.com/track", "http://site-a.test/page.html", "xhr", "POST"),
            ("http://site-a.test/style.css", "http://site-a.test/page.html", "stylesheet", "GET"),
            ("http://tracker.example.com/pixel.png", "http://site-a.test/page.html", "image", "GET"),
            ("http://site-a.test/font.woff2", "http://site-a.test/page.html", "font", "GET"),
            ("http://ads.example.com/video.mp4", "http://site-a.test/page.html", "media", "GET"),
            ("http://site-a.test/api/data", "http://site-a.test/page.html", "fetch", "GET"),
        ];

        let settings = ResolvedSettings {
            shields: ShieldsState::Up,
            trackers_and_ads: BlockLevel::Standard,
            cookies: CookiePolicy::BlockThirdParty,
            fingerprinting: Fingerprinting::Standard,
            scripts: Scripts::Allow,
            https_upgrade: HttpsUpgrade::Standard,
            forget_me: ForgetMe::Off,
            show_stats_blocked: true,
            adblock_only: false,
            store_contact_info: true,
            contact_info: String::new(),
            allow_element_blocking_private: false,
            developer_mode: false,
            social_facebook: true,
            social_twitter: true,
            social_linkedin: true,
            social_google: true,
            fp_font: true,
            fp_language: true,
            fp_screen: true,
            fp_user_agent: true,
            shields_source: settings::Source::Builtin,
            level_source: settings::Source::Builtin,
        };

        // Warm-up
        for _ in 0..100 {
            for (url, source, rtype, method) in &requests {
                let eng = engine_arc.current_engine();
                let _ = decide(eng.as_ref(), &settings, url, source, rtype, method);
            }
        }

        let iterations = 50_000;
        let mut latencies_ns = Vec::with_capacity(iterations * requests.len());

        for _ in 0..iterations {
            for (url, source, rtype, method) in &requests {
                let eng = engine_arc.current_engine();
                let start = Instant::now();
                let _ = decide(eng.as_ref(), &settings, url, source, rtype, method);
                latencies_ns.push(start.elapsed().as_nanos() as u64);
            }
        }

        let total: u64 = latencies_ns.iter().sum();
        let mean_ns = total / latencies_ns.len() as u64;
        let p50 = percentile(&mut latencies_ns.clone(), 50.0);
        let p99 = percentile(&mut latencies_ns.clone(), 99.0);
        let max = latencies_ns.iter().max().copied().unwrap_or(0);

        let report = format!(
            "Shields Decision Performance Benchmark (Section 11)\n\
             Iterations: {} requests x {} rounds = {} total decisions\n\
             Mean:   {} ns ({:.3} µs)\n\
             P50:    {} ns ({:.3} µs)\n\
             P99:    {} ns ({:.3} µs)\n\
             Max:    {} ns ({:.3} µs)\n\
             Target: whole request decision p99 < 1 ms ({} ns) - {}\n\
             Target: engine check median < 50 µs, p99 < 500 µs - {}\n",
            requests.len(), iterations, latencies_ns.len(),
            mean_ns, mean_ns as f64 / 1000.0,
            p50, p50 as f64 / 1000.0,
            p99, p99 as f64 / 1000.0,
            max, max as f64 / 1000.0,
            1_000_000u64, if p99 < 1_000_000 { "MET" } else { "NOT MET" },
            if p50 < 50_000 && p99 < 500_000 { "MET" } else { "NOT MET" },
        );
        
        let _ = std::fs::write("C:\\Temp\\shields_perf_report.txt", &report);
    }
}
