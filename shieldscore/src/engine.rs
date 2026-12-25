//! Engine management: list compilation, hot swap, serialization cache.
//! Uses the pinned adblock crate 0.13.11 API (verified against its source).

use adblock::{
    engine::Engine,
    lists::{FilterSet, FilterFormat, ParseOptions, RuleTypes},
    request::Request,
    resources::{Resource},
};
use arc_swap::ArcSwap;
use serde::{Deserialize, Serialize};
use std::collections::{HashMap, HashSet};
use std::hash::{Hash, Hasher};
use std::sync::Arc;
use std::time::SystemTime;

use crate::cache;
use std::path::PathBuf;

pub type BlockResult = adblock::blocker::BlockerResult;

/// Built-in tracker/ad rules that complement the downloadable filter lists.
/// These cover additional ad networks, analytics and device-maker telemetry
/// endpoints (Amazon, Google Ads, DoubleClick, Meta, X/Twitter, TikTok, Yahoo,
/// Yandex, Unity Ads, Realme, Xiaomi, Oppo, Huawei and Apple advertising) that
/// are frequently missing from the default EasyList/EasyPrivacy set.
pub const BUILTIN_TRACKER_RULES: &[&str] = &[
    "||analyticsengine.s3.amazonaws.com^",
    "||analytics.s3.amazonaws.com^",
    "||afs.googlesyndication.com^",
    "||m.doubleclick.net^",
    "||mediavisor.doubleclick.net^",
    "||click.googleanalytics.com^",
    "||google-analytics.com^",
    "||an.facebook.com^",
    "||ads-api.twitter.com^",
    "||ads-api.tiktok.com^",
    "||ads.tiktok.com^",
    "||ads-sg.tiktok.com^",
    "||business-api.tiktok.com^",
    "||log.byteoversea.com^",
    "||ads.pinterest.com^",
    "||ads.youtube.com^",
    "||adserver.unityads.unity3d.com^",
    "||udcm.yahoo.com^",
    "||analytics.query.yahoo.com^",
    "||partnerads.ysm.yahoo.com^",
    "||log.fc.yahoo.com^",
    "||gemini.yahoo.com^",
    "||adtech.yahooinc.com^",
    "||appmetrica.yandex.ru^",
    "||adfstat.yandex.ru^",
    "||metrika.yandex.ru^",
    "||offerwall.yandex.net^",
    "||auction.unityads.unity3d.com^",
    "||webview.unityads.unity3d.com^",
    "||config.unityads.unity3d.com^",
    "||iot-eu-logser.realme.com^",
    "||iot-logser.realme.com^",
    "||bdapi-ads.realmemobile.com^",
    "||bdapi-in-ads.realmemobile.com^",
    "||data.mistat.xiaomi.com^",
    "||data.mistat.india.xiaomi.com^",
    "||data.mistat.rus.xiaomi.com^",
    "||tracking.rus.miui.com^",
    "||adsfs.oppomobile.com^",
    "||adx.ads.oppomobile.com^",
    "||ck.ads.oppomobile.com^",
    "||data.ads.oppomobile.com^",
    "||grs.hicloud.com^",
    "||iadsdk.apple.com^",
    "||api-adservices.apple.com^",
    "||books-analytics-events.apple.com^",
    "||weather-analytics-events.apple.com^",
    "||notes-analytics-events.apple.com^",
    // Additional ad networks, mobile ad SDKs, social pixels, consent/CMP,
    // affiliate, A/B testing and live-chat endpoints (third-party only under Standard).
    "||advertising-api-eu.amazon.com^",
    "||ads.microsoft.com^",
    "||c.bing.com^",
    "||applovin.com^",
    "||vungle.com^",
    "||liftoff.io^",
    "||indexexchange.com^",
    "||udc.yahoo.com^",
    "||advertising.yahoo.com^",
    "||advertising.yandex.ru^",
    "||live.chartboost.com^",
    "||init.supersonicads.com^",
    "||api.fyber.com^",
    "||inmobi.com^",
    "||ironsource.mobi^",
    "||outcome-ssp.supersonicads.com^",
    "||s.youtube.com^",
    "||redirector.googlevideo.com^",
    "||pangleglobal.com^",
    "||tagmanager.google.com^",
    "||quantserve.com^",
    "||quantcast.com^",
    "||app.posthog.com^",
    "||eu.posthog.com^",
    "||us.i.posthog.com^",
    "||rudderstack.com^",
    "||snowplowanalytics.com^",
    "||fingerprintjs.com^",
    "||appsflyer.com^",
    "||adjust.com^",
    "||bnc.lt^",
    "||kochava.com^",
    "||juicyads.com^",
    "||connect.facebook.net^",
    "||graph.facebook.com^",
    "||tr.facebook.com^",
    "||graph.instagram.com^",
    "||i.instagram.com^",
    "||sc-analytics.appspot.com^",
    "||snap.licdn.com^",
    "||ads-api.x.com^",
    "||analytics.twitter.com^",
    "||analytics.x.com^",
    "||ads.x.com^",
    "||d.reddit.com^",
    "||mon.byteoversea.com^",
    "||mon.tiktokv.com^",
    "||widgets.pinterest.com^",
    "||pixel.quora.com^",
    "||qevents.quora.com^",
    "||ads.vk.com^",
    "||advertising.apple.com^",
    "||xp.apple.com^",
    "||ads.huawei.com^",
    "||ngfts.lge.com^",
    "||smartclip.com^",
    "||browser.events.data.msn.com^",
    "||device-metrics-us.amazon.com^",
    "||device-metrics-us-2.amazon.com^",
    "||mads-eu.amazon.com^",
    "||ads.roku.com^",
    "||cdn.cookielaw.org^",
    "||cookiebot.com^",
    "||consent.trustarc.com^",
    "||cdn.privacy-mgmt.com^",
    "||app.usercentrics.eu^",
    // `$important` keeps these active despite exception-list `$badfilter` entries and
    // list exceptions (e.g. `@@||v.fwmrm.net/?$xmlhttprequest` in EasyList).
    "||cmp.osano.com^$important",
    "||fundingchoicesmessages.google.com^$important",
    "||s.skimresources.com^",
    "||go.skimresources.com^",
    "||redirector.skimresources.com^",
    "||redirect.viglink.com^",
    "||cdn.viglink.com^",
    "||api.viglink.com^",
    "||cdn.optimizely.com^",
    "||api.optimizely.com^",
    "||cdn.dynamicyield.com^",
    "||st.dynamicyield.com^",
    "||clientstream.launchdarkly.com^",
    "||click.mailchimp.com^",
    "||widget.intercom.io^",
    "||js.driftt.com^",
    "||sdk.iad-01.braze.com^",
    "||cdn.onesignal.com^",
    "||api.onesignal.com^",
    "||static.klaviyo.com^",
    "||a.klaviyo.com^",
    "||dai.google.com^",
    "||g.jwpsrv.com^",
    "||ssl.p.jwpcdn.com^",
    "||prd.jwpltx.com^",
    "||bea4.v.fwmrm.net^$important",
    "||2975c.v.fwmrm.net^$important",
    "||wl.spotify.com^",
    "||ads.tritondigital.com^",
    "||admob.googleapis.com^",
    "||net.rayjump.com^",
    "||q.quora.com^",
    "||redditstatic.com/ads",
    "||kjfhenoqfyfljo.com^$important",
    // Host-wide (including image) coverage for ad/analytics hosts that EasyList
    // only blocks for non-image requests (`$~image`) or omits entirely.
    "||ads.yahoo.com^$important",
    "||ad.mail.ru^$important",
    "||eu.i.posthog.com^$important",
    "||i.posthog.com^$important",
    "||app-measurement.com^$important",
    "||crypto-loot.org^$important",
];

#[derive(Clone, Debug)]
pub struct ListSource {
    pub url: String,
    pub title: String,
    pub fmt: FilterFormat,
    pub permissions: u8, // PermissionMask bits
}

#[derive(Clone, Debug)]
pub struct CatalogEntry {
    pub uuid: String,
    pub title: String,
    pub sources: Vec<ListSource>,
    pub permissions: u8,
    pub default_enabled: bool,
    pub first_party_protections: bool,
    pub supports_windows: bool,
}

#[derive(Clone, Debug, Serialize, Deserialize)]
pub struct CustomList {
    pub name: String,
    pub url: String,
    pub enabled: bool,
    pub content: Option<String>,
    pub error: Option<String>,
}

/// Serialization cache key (section 4 step 6, section 11 persistence).
/// Crate version + hash of all enabled list contents + resources hash + parse options + masks.
#[derive(Clone, Debug, Serialize, Deserialize)]
pub struct EngineCacheKey {
    pub adblock_version: String,
    pub lists_hash: u64,
    pub resources_hash: u64,
}

/// A recent blocked-request log entry for the Shields panel / log page.
#[derive(Clone, Debug, Serialize)]
pub struct BlockedLogEntry {
    pub url: String,
    pub request_type: String,
    pub method: String,
    pub is_third_party: bool,
    pub matched: bool,
    pub important: bool,
    pub redirect: Option<String>,
    pub rewritten_url: Option<String>,
    pub time: u64,
}

pub struct EngineManager {
    pub engine: ArcSwap<Engine>,
    pub resources: Vec<Resource>,
    /// Extra resources generated from user custom scriptlets (Developer mode).
    pub custom_resources: Vec<Resource>,
    /// Built-in network rules for disabled social-media embed toggles.
    pub active_social_rules: Vec<String>,
    pub entries: HashMap<String, CatalogEntry>,
    pub enabled: HashSet<String>, // uuid of enabled catalog entries
    // Downloaded list content keyed by (uuid, source_url). Populated by the list pipeline.
    pub content_map: HashMap<(String, String), String>,
    pub custom_lists: Vec<CustomList>,
    pub custom_rules: String,
    pub last_error: Option<String>,
    pub cache_key: Option<EngineCacheKey>,
    pub data_dir: Option<PathBuf>,
    // Recent blocked-request log (capped at 1000 entries).
    pub blocked_log: Vec<BlockedLogEntry>,
}

impl EngineManager {
    pub fn new() -> Self {
        Self {
            engine: ArcSwap::from_pointee(Engine::default()),
            resources: Vec::new(),
            custom_resources: Vec::new(),
            active_social_rules: Vec::new(),
            entries: HashMap::new(),
            enabled: HashSet::new(),
            content_map: HashMap::new(),
            custom_lists: Vec::new(),
            custom_rules: String::new(),
            last_error: None,
            cache_key: None,
            data_dir: None,
            blocked_log: Vec::new(),
        }
    }

    /// Parse the catalog JSON (adblock-resources filter_lists/list_catalog.json).
    /// Keep only entries that support WINDOWS (empty platforms == all platforms).
    pub fn load_catalog(&mut self, json: &str) -> Result<(), String> {
        let raw: Vec<serde_json::Value> = serde_json::from_str(json).map_err(|e| format!("catalog parse: {}", e))?;
        for v in raw {
            let uuid = v.get("uuid").and_then(|x| x.as_str()).unwrap_or("").to_string();
            if uuid.is_empty() { continue; }
            let title = v.get("title").and_then(|x| x.as_str()).unwrap_or("").to_string();
            let default_enabled = v.get("default_enabled").and_then(|x| x.as_bool()).unwrap_or(false);
            let permissions = v.get("permission_mask").and_then(|x| x.as_u64()).unwrap_or(0) as u8;
            let first_party_protections = v.get("first_party_protections").and_then(|x| x.as_bool()).unwrap_or(false);

            let platforms: Vec<String> = v.get("platforms")
                .and_then(|x| x.as_array())
                .map(|arr| arr.iter().filter_map(|p| p.as_str().map(|s| s.to_string())).collect())
                .unwrap_or_default();
            // Empty platforms means "all platforms".
            let supports_windows = platforms.is_empty() || platforms.contains(&"WINDOWS".to_string());
            if !supports_windows { continue; }

            let mut sources = Vec::new();
            if let Some(arr) = v.get("sources").and_then(|x| x.as_array()) {
                for s in arr {
                    let url = s.get("url").and_then(|x| x.as_str()).unwrap_or("").to_string();
                    if url.is_empty() { continue; }
                    let title = s.get("title").and_then(|x| x.as_str()).unwrap_or("").to_string();
                    let fmt = match s.get("format").and_then(|x| x.as_str()).unwrap_or("Standard") {
                        "Hosts" => FilterFormat::Hosts,
                        _ => FilterFormat::Standard,
                    };
                    let perms = s.get("permission_mask").and_then(|x| x.as_u64()).unwrap_or(permissions as u64) as u8;
                    sources.push(ListSource { url, title, fmt, permissions: perms });
                }
            }
            if sources.is_empty() { continue; }

            let entry = CatalogEntry {
                uuid: uuid.clone(),
                title, sources, permissions, default_enabled,
                first_party_protections, supports_windows,
            };
            if default_enabled {
                self.enabled.insert(uuid.clone());
            }
            self.entries.insert(uuid, entry);
        }
        Ok(())
    }

    pub fn set_enabled(&mut self, uuid: &str, enabled: bool) {
        if enabled { self.enabled.insert(uuid.to_string()); }
        else { self.enabled.remove(uuid); }
    }

    pub fn set_custom_rules(&mut self, rules: String) {
        self.custom_rules = rules;
    }

    pub fn add_custom_list(&mut self, name: String, url: String) {
        if let Some(pos) = self.custom_lists.iter().position(|c| c.url == url) {
            self.custom_lists[pos].name = name;
        } else {
            self.custom_lists.push(CustomList { name, url, enabled: true, content: None, error: None });
        }
    }

    pub fn set_custom_list_content(&mut self, url: &str, content: String, error: Option<String>) {
        if let Some(c) = self.custom_lists.iter_mut().find(|c| c.url == url) {
            c.content = Some(content);
            c.error = error;
        }
    }

    pub fn set_resources(&mut self, resources: Vec<Resource>) {
        self.resources = resources;
    }

    pub fn set_custom_resources(&mut self, resources: Vec<Resource>) {
        self.custom_resources = resources;
    }

    pub fn set_social_rules(&mut self, rules: Vec<String>) {
        self.active_social_rules = rules;
    }

    /// Bundled resources plus user custom scriptlet resources.
    pub fn all_resources_vec(&self) -> Vec<Resource> {
        let mut all = self.resources.clone();
        all.extend(self.custom_resources.iter().cloned());
        all
    }

    pub fn set_list_content(&mut self, uuid: &str, source_url: &str, content: String) {
        self.content_map.insert((uuid.to_string(), source_url.to_string()), content);
    }

    fn list_content_for(&self, entry: &CatalogEntry, src: &ListSource) -> Option<String> {
        self.content_map.get(&(entry.uuid.clone(), src.url.clone())).cloned()
    }

    /// Compute the cache key over enabled list contents + resources hash + parse options + masks.
    pub(crate) fn compute_cache_key(&self) -> EngineCacheKey {
        let mut s = std::collections::hash_map::DefaultHasher::new();
        let mut uuids: Vec<&String> = self.enabled.iter().collect();
        uuids.sort();
        for uuid in uuids {
            uuid.hash(&mut s);
            let entry = match self.entries.get(uuid) {
                Some(e) => e,
                None => continue,
            };
            entry.permissions.hash(&mut s);
            for src in &entry.sources {
                if let Some(c) = self.content_map.get(&(entry.uuid.clone(), src.url.clone())) {
                    c.hash(&mut s);
                } else {
                    src.url.hash(&mut s);
                }
                format!("{:?}", src.fmt).hash(&mut s);
                src.permissions.hash(&mut s);
            }
        }
        for cl in &self.custom_lists {
            if cl.enabled {
                cl.url.hash(&mut s);
                cl.content.hash(&mut s);
            }
        }
        self.custom_rules.hash(&mut s);
        for rule in &self.active_social_rules {
            rule.hash(&mut s);
        }
        for rule in BUILTIN_TRACKER_RULES {
            rule.hash(&mut s);
        }
        for r in &self.resources {
            r.name.hash(&mut s);
        }
        for r in &self.custom_resources {
            r.name.hash(&mut s);
            r.content.hash(&mut s);
        }
        EngineCacheKey {
            adblock_version: "0.13.11".to_string(), // pinned adblock crate version (D02)
            lists_hash: s.finish(),
            resources_hash: 0, // resources bundled with installer; versioned separately
        }
    }

    /// Build one FilterSet from every enabled list + custom rules, compile the Engine,
    /// load resources, and hot-swap it in. The previous engine stays live for in-flight requests.
    pub fn rebuild(&mut self) -> Result<(), String> {
        let mut filter_set = FilterSet::new(false); // debug=false in release

        // Enabled catalog lists.
        for uuid in &self.enabled {
            let entry = match self.entries.get(uuid) {
                Some(e) => e,
                None => continue,
            };
            for src in &entry.sources {
                let content = match self.list_content_for(entry, src) {
                    Some(c) => c,
                    None => continue,
                };
                let perms = if entry.permissions != 0 { entry.permissions } else { src.permissions };
                filter_set.add_filter_list(
                    content,
                    ParseOptions {
                        format: src.fmt,
                        rule_types: RuleTypes::All,
                        permissions: adblock::resources::PermissionMask::from_bits(perms),
                    },
                );
            }
        }

        // Custom lists (empty permission mask -> no trusted scriptlets).
        for cl in &self.custom_lists {
            if !cl.enabled { continue; }
            let content = match &cl.content {
                Some(c) => c,
                None => continue,
            };
            filter_set.add_filter_list(
                content.clone(),
                ParseOptions {
                    format: FilterFormat::Standard,
                    rule_types: RuleTypes::All,
                    permissions: adblock::resources::PermissionMask::from_bits(0),
                },
            );
        }

        // Built-in tracker/ad rules (always active while Shields are up).
        filter_set.add_filter_list(
            BUILTIN_TRACKER_RULES.join("\n"),
            ParseOptions {
                format: FilterFormat::Standard,
                rule_types: RuleTypes::All,
                permissions: adblock::resources::PermissionMask::from_bits(0),
            },
        );

        // Built-in social-embed blocking rules (derived from the "Allow ..." toggles).
        if !self.active_social_rules.is_empty() {
            filter_set.add_filter_list(
                self.active_social_rules.join("\n"),
                ParseOptions {
                    format: FilterFormat::Standard,
                    rule_types: RuleTypes::All,
                    permissions: adblock::resources::PermissionMask::from_bits(0),
                },
            );
        }

        // Custom rules text (site/user cosmetic + network rules).
        if !self.custom_rules.trim().is_empty() {
            filter_set.add_filter_list(
                self.custom_rules.clone(),
                ParseOptions {
                    format: FilterFormat::Standard,
                    rule_types: RuleTypes::All,
                    permissions: adblock::resources::PermissionMask::from_bits(0),
                },
            );
        }

        let mut new_engine = Engine::new_with_filter_set(filter_set);
        // Load resources into the new engine (bundled scriptlets/redirects + custom scriptlets).
        new_engine.use_resources(self.all_resources_vec());

        let key = self.compute_cache_key();
        let serialized = new_engine.serialize();

        // Publish via atomic swap. In-flight requests keep the old engine.
        self.engine.store(Arc::new(new_engine));
        self.cache_key = Some(key.clone());
        self.last_error = None;

        // Persist cache keyed on crate version + content hash.
        if let Some(dir) = &self.data_dir {
            if let Err(e) = cache::write_engine_cache_to(dir, &key, &serialized) {
                // Non-fatal: cache write failure must not block page loads.
                self.last_error = Some(format!("engine cache write: {}", e));
            }
        }
        Ok(())
    }

    /// engine.check_network_request for a built Request.
    pub fn check(&self, request: &Request) -> BlockResult {
        self.engine.load().check_network_request(request)
    }

    pub fn cosmetic_resources(&self, url: &str) -> adblock::cosmetic_filter_cache::UrlSpecificResources {
        self.engine.load().url_cosmetic_resources(url)
    }

    pub fn hidden_class_id_selectors(
        &self,
        classes: &[String],
        ids: &[String],
        exceptions: &HashSet<String>,
    ) -> Vec<String> {
        self.engine.load().hidden_class_id_selectors(
            classes.iter().map(|s| s.as_str()),
            ids.iter().map(|s| s.as_str()),
            exceptions,
        )
    }

    pub fn current_engine(&self) -> Arc<Engine> {
        let guard = self.engine.load();
        Arc::clone(&guard)
    }

    /// Log a blocked-request decision for the Shields panel / log page.
    pub fn log_block(
        &mut self,
        url: &str,
        request_type: &str,
        method: &str,
        is_third_party: bool,
        matched: bool,
        important: bool,
        redirect: Option<String>,
        rewritten_url: Option<String>,
    ) {
        let entry = BlockedLogEntry {
            url: url.to_string(),
            request_type: request_type.to_string(),
            method: method.to_string(),
            is_third_party,
            matched,
            important,
            redirect,
            rewritten_url,
            time: SystemTime::now()
                .duration_since(SystemTime::UNIX_EPOCH)
                .map(|d| d.as_millis() as u64)
                .unwrap_or(0),
        };
        self.blocked_log.push(entry);
        if self.blocked_log.len() > 1000 {
            self.blocked_log.drain(..self.blocked_log.len() - 1000);
        }
    }
}

impl Default for EngineManager {
    fn default() -> Self {
        Self::new()
    }
}
