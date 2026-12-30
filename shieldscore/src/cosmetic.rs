//! Cosmetic filtering results -> JSON for the page-side injection script.

use crate::engine::EngineManager;
use crate::decision::cosmetic_active;
use crate::settings::ResolvedSettings;
use serde::Serialize;

#[derive(Clone, Debug, Serialize)]
pub struct CosmeticResourcesJson {
    pub hide_selectors: Vec<String>,
    pub procedural_actions: Vec<String>,
    pub injected_script: String,
    pub generichide: bool,
    pub exceptions: Vec<String>,
}

/// Built-in generic cosmetic selectors that complement the filter lists.
/// `.ad_widget` is the dummy ad element used by adblock-detector pages (e.g.
/// canyoublockit.com's Adblock Detector); hiding it keeps the wrapper at zero height.
pub const BUILTIN_COSMETIC_SELECTORS: &[&str] = &[".ad_widget", ".ad-widget"];

/// Serialize the engine's per-URL cosmetic resources for injection.
/// When Shields are down / Allow all, returns empty (no injection - section 6 step 9).
pub fn cosmetic_resources_json(
    engine: &EngineManager,
    url: &str,
    settings: &ResolvedSettings,
) -> String {
    let active = cosmetic_active(settings);
    let resources = engine.cosmetic_resources(url);
    let mut hide_selectors: Vec<String> = if active {
        resources.hide_selectors.into_iter().collect()
    } else {
        Vec::new()
    };
    if active {
        for sel in BUILTIN_COSMETIC_SELECTORS {
            if !hide_selectors.iter().any(|s| s == sel) {
                hide_selectors.push((*sel).to_string());
            }
        }
    }
    let out = CosmeticResourcesJson {
        hide_selectors,
        procedural_actions: if active {
            resources.procedural_actions.into_iter().collect()
        } else {
            Vec::new()
        },
        injected_script: if active {
            resources.injected_script.clone()
        } else {
            String::new()
        },
        generichide: resources.generichide,
        exceptions: resources.exceptions.into_iter().collect(),
    };
    serde_json::to_string(&out).unwrap_or_else(|_| "{}".to_string())
}

/// Look up extra generic-hide selectors for classes/ids observed on the page.
pub fn hidden_class_id_selectors_json(
    engine: &EngineManager,
    classes: &[String],
    ids: &[String],
    exceptions: &[String],
) -> String {
    let exc: std::collections::HashSet<String> = exceptions.iter().cloned().collect();
    let sel = engine.hidden_class_id_selectors(classes, ids, &exc);
    serde_json::to_string(&sel).unwrap_or_else(|_| "[]".to_string())
}
