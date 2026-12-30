//! Shields settings model (section 7).
//! Global default + optional per-site override. Resolution: per-site > global > built-in default.
//! Sites keyed by registrable domain, covering subdomains.

use serde::{Deserialize, Serialize};
use std::collections::HashMap;

pub(crate) const SETTINGS_VERSION: u32 = 1;

fn default_true() -> bool { true }

// ---------------------------------------------------------------------------
// Enums
// ---------------------------------------------------------------------------

#[derive(Clone, Copy, Debug, PartialEq, Eq, Default, Serialize, Deserialize)]
pub enum ShieldsState {
    #[default]
    Up,
    Down,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq, Default, Serialize, Deserialize)]
pub enum BlockLevel {
    AllowAll,
    #[default]
    Standard,
    Aggressive,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq, Default, Serialize, Deserialize)]
pub enum CookiePolicy {
    #[default]
    BlockThirdParty,
    BlockAll,
    AllowAll,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq, Default, Serialize, Deserialize)]
pub enum Fingerprinting {
    Allow,
    #[default]
    Standard,
    // Strict is retired and not exposed.
}

#[derive(Clone, Copy, Debug, PartialEq, Eq, Default, Serialize, Deserialize)]
pub enum Scripts {
    #[default]
    Allow,
    Block,
}

/// HTTPS connection upgrading.
/// Standard: upgrade and fall back to HTTP if HTTPS is unavailable.
/// Strict: never fall back to an insecure connection.
/// Disabled: do not upgrade (formerly "Don't upgrade").
#[derive(Clone, Copy, Debug, PartialEq, Eq, Default, Serialize, Deserialize)]
pub enum HttpsUpgrade {
    #[default]
    #[serde(alias = "Upgrade")]
    Standard,
    Strict,
    #[serde(alias = "DontUpgrade")]
    Disabled,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq, Default, Serialize, Deserialize)]
pub enum ForgetMe {
    On,
    #[default]
    Off,
}

// ---------------------------------------------------------------------------
// Custom scriptlets (Developer mode)
// ---------------------------------------------------------------------------

/// A user-supplied JS scriptlet. `name` is stored without the `user-` prefix and
/// without the `.js` extension; the engine resource is `user-<name>.js`.
#[derive(Clone, Debug, Default, Serialize, Deserialize)]
pub struct CustomScriptlet {
    #[serde(default)]
    pub name: String,
    #[serde(default)]
    pub script: String,
}

/// Normalize a user-entered scriptlet name to the canonical stored form
/// (no `user-` prefix, no `.js` suffix, safe ASCII identifier characters only).
pub fn sanitize_scriptlet_name(raw: &str) -> String {
    let mut s = raw.trim();
    if s.len() >= 5 && s.is_char_boundary(5) && s[..5].eq_ignore_ascii_case("user-") {
        s = &s[5..];
    }
    if s.len() >= 3 && s.is_char_boundary(s.len() - 3) && s[s.len() - 3..].eq_ignore_ascii_case(".js") {
        s = &s[..s.len() - 3];
    }
    let mut out = String::new();
    for c in s.chars() {
        if c.is_ascii_alphanumeric() || c == '-' || c == '_' {
            out.push(c);
        } else if !c.is_whitespace() {
            out.push('-');
        }
    }
    let trimmed = out.trim_matches('-').to_string();
    trimmed
}

// ---------------------------------------------------------------------------
// Built-in defaults (section 7 table)
// ---------------------------------------------------------------------------

pub fn builtin_global() -> GlobalSettings {
    GlobalSettings {
        shields: ShieldsState::Up,
        trackers_and_ads: BlockLevel::Standard,
        cookies: CookiePolicy::BlockThirdParty,
        fingerprinting: Fingerprinting::Standard,
        scripts: Scripts::Allow,
        https_upgrade: HttpsUpgrade::Standard,
        forget_me: ForgetMe::Off,
        show_stats_blocked: true,
        store_contact_info: true,
        contact_info: String::new(),
        allow_element_blocking_private: false,
        developer_mode: false,
        adblock_only: false,
        social_facebook: true,
        social_twitter: true,
        social_linkedin: true,
        social_google: true,
        fp_font: true,
        fp_language: true,
        fp_screen: true,
        fp_user_agent: true,
        custom_scriptlets: Vec::new(),
    }
}

// ---------------------------------------------------------------------------
// Site-level overrides (each field optional = inherit)
// ---------------------------------------------------------------------------

#[derive(Clone, Debug, Default, Serialize, Deserialize)]
pub struct SiteSettings {
    pub shields: Option<ShieldsState>,
    pub trackers_and_ads: Option<BlockLevel>,
    pub cookies: Option<CookiePolicy>,
    pub fingerprinting: Option<Fingerprinting>,
    pub scripts: Option<Scripts>,
    pub https_upgrade: Option<HttpsUpgrade>,
    pub forget_me: Option<ForgetMe>,
    // Fingerprinting protection categories (panel sub-view). None = inherit global.
    #[serde(default)]
    pub fp_font: Option<bool>,
    #[serde(default)]
    pub fp_language: Option<bool>,
    #[serde(default)]
    pub fp_screen: Option<bool>,
    #[serde(default)]
    pub fp_user_agent: Option<bool>,
}

impl SiteSettings {
    pub fn empty() -> Self {
        SiteSettings::default()
    }
}

// ---------------------------------------------------------------------------
// Global settings
// ---------------------------------------------------------------------------

#[derive(Clone, Debug, Serialize, Deserialize)]
pub struct GlobalSettings {
    pub shields: ShieldsState,
    pub trackers_and_ads: BlockLevel,
    pub cookies: CookiePolicy,
    pub fingerprinting: Fingerprinting,
    pub scripts: Scripts,
    pub https_upgrade: HttpsUpgrade,
    pub forget_me: ForgetMe,
    // --- Additional Shields preferences (serde defaults keep older settings.json loadable) ---
    /// Show the number of blocked items on the Shields icon.
    #[serde(default = "default_true")]
    pub show_stats_blocked: bool,
    /// Store contact information for future broken site reports.
    #[serde(default = "default_true")]
    pub store_contact_info: bool,
    /// Contact email/identifier stored locally (never uploaded by Blake).
    #[serde(default)]
    pub contact_info: String,
    /// Allow element blocking in private windows (preference only).
    #[serde(default)]
    pub allow_element_blocking_private: bool,
    /// Reveals custom filters and custom scriptlets UI.
    #[serde(default)]
    pub developer_mode: bool,
    /// Adblock-Only mode: retain ad blocking rules, drop privacy protections.
    #[serde(default)]
    pub adblock_only: bool,
    /// Social media blocking: true = allow embedded content/logins.
    #[serde(default = "default_true")]
    pub social_facebook: bool,
    #[serde(default = "default_true")]
    pub social_twitter: bool,
    #[serde(default = "default_true")]
    pub social_linkedin: bool,
    #[serde(default = "default_true")]
    pub social_google: bool,
    /// Fingerprinting protection categories (Font, Language, Screen, User Agent).
    #[serde(default = "default_true")]
    pub fp_font: bool,
    #[serde(default = "default_true")]
    pub fp_language: bool,
    #[serde(default = "default_true")]
    pub fp_screen: bool,
    #[serde(default = "default_true")]
    pub fp_user_agent: bool,
    /// User scriptlets created in Developer mode.
    #[serde(default)]
    pub custom_scriptlets: Vec<CustomScriptlet>,
}

impl Default for GlobalSettings {
    fn default() -> Self {
        builtin_global()
    }
}

// ---------------------------------------------------------------------------
// Persisted store
// ---------------------------------------------------------------------------

#[derive(Clone, Debug, Serialize, Deserialize)]
pub struct SettingsStore {
    pub version: u32,
    pub global: GlobalSettings,
    pub sites: HashMap<String, SiteSettings>,
}

impl Default for SettingsStore {
    fn default() -> Self {
        SettingsStore {
            version: SETTINGS_VERSION,
            global: builtin_global(),
            sites: HashMap::new(),
        }
    }
}

// ---------------------------------------------------------------------------
// Resolution
// ---------------------------------------------------------------------------

#[derive(Clone, Debug)]
pub struct ResolvedSettings {
    pub shields: ShieldsState,
    pub trackers_and_ads: BlockLevel,
    pub cookies: CookiePolicy,
    pub fingerprinting: Fingerprinting,
    pub scripts: Scripts,
    pub https_upgrade: HttpsUpgrade,
    pub forget_me: ForgetMe,
    // Global Shields flags
    pub show_stats_blocked: bool,
    pub adblock_only: bool,
    pub store_contact_info: bool,
    pub contact_info: String,
    pub allow_element_blocking_private: bool,
    pub developer_mode: bool,
    pub social_facebook: bool,
    pub social_twitter: bool,
    pub social_linkedin: bool,
    pub social_google: bool,
    // Fingerprinting protection categories, already gated by fingerprinting == Standard.
    pub fp_font: bool,
    pub fp_language: bool,
    pub fp_screen: bool,
    pub fp_user_agent: bool,
    // Where each value came from, for the panel ("this change affects...").
    pub shields_source: Source,
    pub level_source: Source,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Source {
    Builtin,
    Global,
    Site,
}

pub fn resolve(store: &SettingsStore, site: &str) -> ResolvedSettings {
    let site_over = store.sites.get(site);
    let global = &store.global;

    let shields = site_over
        .and_then(|s| s.shields)
        .unwrap_or(global.shields);
    let shields_source = if site_over.map_or(false, |s| s.shields.is_some()) {
        Source::Site
    } else if global.shields != builtin_global().shields {
        Source::Global
    } else {
        Source::Builtin
    };

    let mut level = site_over
        .and_then(|s| s.trackers_and_ads)
        .unwrap_or(global.trackers_and_ads);
    let level_source = if site_over.map_or(false, |s| s.trackers_and_ads.is_some()) {
        Source::Site
    } else if global.trackers_and_ads != builtin_global().trackers_and_ads {
        Source::Global
    } else {
        Source::Builtin
    };

    let mut cookies = site_over
        .and_then(|s| s.cookies)
        .unwrap_or(global.cookies);
    let mut fingerprinting = site_over
        .and_then(|s| s.fingerprinting)
        .unwrap_or(global.fingerprinting);
    let mut scripts = site_over.and_then(|s| s.scripts).unwrap_or(global.scripts);
    let mut https_upgrade = site_over
        .and_then(|s| s.https_upgrade)
        .unwrap_or(global.https_upgrade);
    let mut forget_me = site_over.and_then(|s| s.forget_me).unwrap_or(global.forget_me);
    let mut fp_font = site_over.and_then(|s| s.fp_font).unwrap_or(global.fp_font);
    let mut fp_language = site_over.and_then(|s| s.fp_language).unwrap_or(global.fp_language);
    let mut fp_screen = site_over.and_then(|s| s.fp_screen).unwrap_or(global.fp_screen);
    let mut fp_user_agent = site_over.and_then(|s| s.fp_user_agent).unwrap_or(global.fp_user_agent);

    // Adblock-Only mode retains core ad blocking rules but removes all privacy
    // protections. It applies globally and overrides both global and per-site
    // privacy preferences. The Shields master switch still applies:
    // ad blocking applies only while Shields are up for the site, so a per-site
    // or global "Down" is preserved here rather than forced up.
    if global.adblock_only {
        if level == BlockLevel::AllowAll {
            level = BlockLevel::Standard;
        }
        fingerprinting = Fingerprinting::Allow;
        cookies = CookiePolicy::AllowAll;
        scripts = Scripts::Allow;
        forget_me = ForgetMe::Off;
        // HTTPS upgrading stays at Standard while Adblock-Only mode is on (the
        // settings UI only shows the fixed "Standard" value); only Strict is dropped.
        https_upgrade = HttpsUpgrade::Standard;
        fp_font = false;
        fp_language = false;
        fp_screen = false;
        fp_user_agent = false;
    }

    let social_allowed = |allowed: bool| allowed || global.adblock_only;
    let allow_element_blocking_private = global.allow_element_blocking_private && !global.adblock_only;
    // Category protections only apply while fingerprinting protection itself is active.
    let fp_on = fingerprinting == Fingerprinting::Standard;

    ResolvedSettings {
        shields,
        trackers_and_ads: level,
        cookies,
        fingerprinting,
        scripts,
        https_upgrade,
        forget_me,
        show_stats_blocked: global.show_stats_blocked,
        adblock_only: global.adblock_only,
        store_contact_info: global.store_contact_info,
        contact_info: global.contact_info.clone(),
        allow_element_blocking_private,
        developer_mode: global.developer_mode,
        social_facebook: social_allowed(global.social_facebook),
        social_twitter: social_allowed(global.social_twitter),
        social_linkedin: social_allowed(global.social_linkedin),
        social_google: social_allowed(global.social_google),
        fp_font: fp_on && fp_font,
        fp_language: fp_on && fp_language,
        fp_screen: fp_on && fp_screen,
        fp_user_agent: fp_on && fp_user_agent,
        shields_source,
        level_source,
    }
}

// "Shields Down" overrides everything (master power button).
pub fn shields_down_for(settings: &ResolvedSettings) -> bool {
    settings.shields == ShieldsState::Down
}

// Whether network filter lists apply for this request party + level.
pub fn lists_apply(level: BlockLevel, is_third_party: bool) -> bool {
    match level {
        BlockLevel::AllowAll => false,
        BlockLevel::Standard => is_third_party,
        BlockLevel::Aggressive => true,
    }
}

// Whether cosmetic/scriptlet protections are active.
pub fn protections_active(state: ShieldsState, level: BlockLevel) -> bool {
    state == ShieldsState::Up && level != BlockLevel::AllowAll
}

/// Build the built-in network filter rules for disabled social-embed toggles.
/// A toggle value of `true` means "allow"; `false` means block.
/// Returns an empty list in Adblock-Only mode (all privacy protections are off).
pub fn social_block_rules(global: &GlobalSettings) -> Vec<&'static str> {
    if global.adblock_only {
        return Vec::new();
    }
    let mut rules = Vec::new();
    if !global.social_facebook {
        rules.push("||facebook.com^$third-party");
        rules.push("||facebook.net^$third-party");
    }
    if !global.social_twitter {
        rules.push("||platform.twitter.com^$third-party");
        rules.push("||syndication.twitter.com^$third-party");
        rules.push("||platform.x.com^$third-party");
        rules.push("||syndication.x.com^$third-party");
    }
    if !global.social_linkedin {
        rules.push("||platform.linkedin.com^$third-party");
    }
    if !global.social_google {
        rules.push("||accounts.google.com^$third-party");
        rules.push("||apis.google.com^$third-party");
    }
    rules
}
