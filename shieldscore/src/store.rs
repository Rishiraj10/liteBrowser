//! Persisted settings store: versioned JSON file, atomic writes.

use crate::settings::{builtin_global, SettingsStore, SETTINGS_VERSION};
use std::fs;
use std::io::{Write, Read};
use std::path::Path;

pub struct Store {
    path: std::path::PathBuf,
}

impl Store {
    pub fn new(path: impl Into<std::path::PathBuf>) -> Self {
        Self { path: path.into() }
    }

    pub fn load(&self) -> Result<SettingsStore, String> {
        if !self.path.exists() {
            // First run: built-in defaults.
            return Ok(SettingsStore {
                version: SETTINGS_VERSION,
                global: builtin_global(),
                sites: Default::default(),
            });
        }
        let mut data = String::new();
        fs::File::open(&self.path)
            .map_err(|e| format!("open settings: {}", e))?
            .read_to_string(&mut data)
            .map_err(|e| format!("read settings: {}", e))?;
        let mut store: SettingsStore = serde_json::from_str(&data)
            .map_err(|e| format!("parse settings: {}", e))?;
        // Migration path: bump SETTINGS_VERSION and add forward migrators here.
        if store.version == 0 {
            self.migrate_v0_to_v1(&mut store);
        }
        if store.version != SETTINGS_VERSION {
            return Err(format!("unsupported settings version {}", store.version));
        }
        Ok(store)
    }

    fn migrate_v0_to_v1(&self, store: &mut SettingsStore) {
        store.version = SETTINGS_VERSION;
        // v0 had no per-site map; leave empty (inherit global).
    }

    /// Atomic write: temp file in same dir, flush, replace. Keep last-known-good
    /// copy beside the target.
    pub fn save(&self, store: &SettingsStore) -> Result<(), String> {
        let dir = self.path.parent().unwrap_or(std::path::Path::new("."));
        fs::create_dir_all(dir).map_err(|e| format!("create settings dir: {}", e))?;

        let json = serde_json::to_string_pretty(store).map_err(|e| format!("serialize settings: {}", e))?;

        let tmp = self.path.with_extension("settings.tmp");
        let bak = self.path.with_extension("settings.bak");

        {
            let mut f = fs::File::create(&tmp).map_err(|e| format!("create temp: {}", e))?;
            f.write_all(json.as_bytes()).map_err(|e| format!("write temp: {}", e))?;
            f.flush().map_err(|e| format!("flush temp: {}", e))?;
            // File::sync_all would flush to disk; do it for durability.
            f.sync_all().map_err(|e| format!("sync temp: {}", e))?;
        }

        // Keep last known good.
        if self.path.exists() {
            let _ = fs::copy(&self.path, &bak);
        }
        fs::rename(&tmp, &self.path).map_err(|e| format!("rename settings: {}", e))?;
        Ok(())
    }
}
