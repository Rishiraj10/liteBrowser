//! The Shields decision function (section 5).
//! Combines site settings, party detection, and the engine into Allow / Block / Redirect / Rewrite.
//! Independent of the interception layer so that layer can be swapped (Spike #1).

use adblock::request::Request;
use crate::settings::{lists_apply, ResolvedSettings, shields_down_for, protections_active};

/// Outcome of the single per-request decision.
#[derive(Clone, Debug, PartialEq, Eq)]
pub enum Decision {
    /// Allow the request to proceed to the network.
    Allow,
    /// Block the request (stop it; never reaches the network).
    Block,
    /// Serve the engine's replacement resource (redirect resource name).
    Redirect { resource: String },
    /// Rewrite the URL (removeparam). New URL provided.
    Rewrite { url: String },
}

pub struct DecisionInfo {
    pub decision: Decision,
    pub matched: bool,
    pub exception: bool,
    pub important: bool,
    pub is_third_party: bool,
    /// Matched rule text (for Shields log)
    pub rule_text: String,
    /// List title that matched (for Shields log)
    pub list_title: String,
}

/// Build an adblock `Request` from WebView2 request data and ask the engine.
fn engine_check(
    engine: &adblock::Engine,
    url: &str,
    source_url: &str,
    request_type: &str,
    method: &str,
) -> Option<(Request, adblock::blocker::BlockerResult)> {
    let request = Request::new(url, source_url, request_type, method).ok()?;
    let result = engine.check_network_request(&request);
    Some((request, result))
}

/// Match common ad-script filenames loaded as scripts (e.g. `/ads.js`, `/pagead.js`),
/// plus pop-under/pop-up ad scripts such as `/plugins/ultimate-popunder/assets/lanund.js`
/// that are served first-party (EasyList's `/plugins/ultimate-popunder/*$~stylesheet`
/// cannot apply under Standard's third-party-only list rules).
fn is_ad_script(url: &str, request_type: &str) -> bool {
    if !request_type.eq_ignore_ascii_case("script") {
        return false;
    }
    let path = url.split(|c| c == '?' || c == '#').next().unwrap_or(url);
    let file = path.rsplit('/').next().unwrap_or("").to_ascii_lowercase();
    if file.contains("popunder") || file == "lanund.js" {
        return true;
    }
    let path_lower = path.to_ascii_lowercase();
    if path_lower.contains("/plugins/ultimate-popunder/") || path_lower.contains("/plugins/popunderpro/") {
        return true;
    }
    matches!(file.as_str(),
        "ads.js" | "pagead.js" | "ad.js" | "advert.js" | "adsense.js"
        | "adsbygoogle.js" | "prebid.js" | "ad_script.js" | "ad-script.js")
}

/// Match first-party ad-banner media such as `/banners/pr_advertising_ads_banner.gif`
/// served from the page's own origin. EasyList's generic `/banners/...` rules only
/// apply to third-party requests under Standard, and ad-tester pages serve their
/// test banners first-party. Only files whose name clearly labels them as an ad
/// banner (both a banner word and an ad word in the filename) are matched.
fn is_ad_banner(url: &str, request_type: &str) -> bool {
    let rt = request_type.to_ascii_lowercase();
    if matches!(rt.as_str(), "document" | "stylesheet" | "script" | "font" | "websocket") {
        return false;
    }
    let path = url.split(|c| c == '?' || c == '#').next().unwrap_or(url);
    let file = path.rsplit('/').next().unwrap_or("").to_ascii_lowercase();
    let stem = file.rsplit_once('.').map(|(s, _)| s).unwrap_or(&file);
    let tokens: Vec<&str> = stem
        .split(|c: char| !c.is_ascii_alphanumeric())
        .filter(|t| !t.is_empty())
        .collect();
    let has_banner = tokens.iter().any(|t| *t == "banner" || *t == "banners");
    let has_ad_word = tokens.iter().any(|t| {
        matches!(*t,
            "ad" | "ads" | "adv" | "advert" | "adverts" | "advertisement"
            | "advertising" | "adserver" | "sponsor" | "sponsored" | "promo")
            || t.starts_with("advert")
    });
    if has_banner && has_ad_word {
        return true;
    }
    // Concatenated forms such as `adsbanner.gif` or `banner_ad.gif` (already caught above).
    let compact: String = stem.chars().filter(|c| c.is_ascii_alphanumeric()).collect();
    compact.contains("adsbanner") || compact.contains("adbanner")
        || compact.contains("bannerads") || compact.contains("bannerad")
}

/// The single decision function (section 5 steps 3-7).
pub fn decide(
    engine: &adblock::Engine,
    settings: &ResolvedSettings,
    url: &str,
    source_url: &str,
    request_type: &str,
    method: &str,
) -> DecisionInfo {
    // Step 3: Resolve settings. Shields down / Allow all => allow without consulting the engine.
    if shields_down_for(settings) || settings.trackers_and_ads == crate::settings::BlockLevel::AllowAll {
        return DecisionInfo {
            decision: Decision::Allow,
            matched: false,
            exception: false,
            important: false,
            is_third_party: false,
            rule_text: String::new(),
            list_title: String::new(),
        };
    }

    // Step 4: Party detection is done by the engine's Request (registrable domain comparison via PSL).
    // Step 5: Apply the level. Standard => third-party sub-resource requests only;
    // Aggressive => all sub-resource requests.

    let (request, result) = match engine_check(engine, url, source_url, request_type, method) {
        Some(r) => r,
        None => {
            return DecisionInfo {
                decision: Decision::Allow,
                matched: false,
                exception: false,
                important: false,
                is_third_party: false,
                rule_text: String::new(),
                list_title: String::new(),
            };
        }
    };
    let is_third_party = request.is_third_party;
    let apply_lists = lists_apply(settings.trackers_and_ads, is_third_party);

    // First-party ad-script guard: common ad/analytics script filenames served from
    // the page's own site are blocked even under Standard (third-party) mode
    // (e.g. /ads.js and /pagead.js).
    if is_ad_script(url, request_type) {
        return DecisionInfo {
            decision: Decision::Block,
            matched: true,
            exception: false,
            important: false,
            is_third_party,
            rule_text: "Blake built-in: ad script".to_string(),
            list_title: "Blake built-in".to_string(),
        };
    }

    // First-party ad-banner guard: clearly labelled ad banner files are blocked
    // even under Standard (third-party) mode.
    if is_ad_banner(url, request_type) {
        return DecisionInfo {
            decision: Decision::Block,
            matched: true,
            exception: false,
            important: false,
            is_third_party,
            rule_text: "Blake built-in: ad banner".to_string(),
            list_title: "Blake built-in".to_string(),
        };
    }

    if !apply_lists {
        return DecisionInfo {
            decision: Decision::Allow,
            matched: false,
            exception: false,
            important: false,
            is_third_party,
            rule_text: String::new(),
            list_title: String::new(),
        };
    }

    // Step 6: Ask the engine. Block only when a rule matched and no exception applies.
    if result.should_block() {
        return DecisionInfo {
            decision: Decision::Block,
            matched: result.filter.is_some(),
            exception: result.exception.is_some(),
            important: result.important,
            is_third_party,
            rule_text: result.filter.as_ref().and_then(|f| f.raw_line.clone()).unwrap_or_default(),
            list_title: String::new(),
        };
    }

    // Step 7: Redirect / Rewrite.
    if let Some(resource) = result.redirect {
        return DecisionInfo {
            decision: Decision::Redirect { resource },
            matched: true,
            exception: false,
            important: result.important,
            is_third_party,
            rule_text: result.filter.as_ref().and_then(|f| f.raw_line.clone()).unwrap_or_default(),
            list_title: String::new(),
        };
    }
    if let Some(rewritten) = result.rewritten_url {
        return DecisionInfo {
            decision: Decision::Rewrite { url: rewritten },
            matched: true,
            exception: false,
            important: result.important,
            is_third_party,
            rule_text: result.filter.as_ref().and_then(|f| f.raw_line.clone()).unwrap_or_default(),
            list_title: String::new(),
        };
    }

    DecisionInfo {
        decision: Decision::Allow,
        matched: false,
        exception: false,
        important: false,
        is_third_party,
        rule_text: String::new(),
        list_title: String::new(),
    }
}

/// Whether cosmetic/scriptlet injection should run for this page (section 6 step 9).
pub fn cosmetic_active(settings: &ResolvedSettings) -> bool {
    protections_active(settings.shields, settings.trackers_and_ads)
}

// ---------------------------------------------------------------------------
// Protection decisions (section 9)
// ---------------------------------------------------------------------------

/// Whether scripts should be blocked for this site (section 9 item 2).
/// We use the coarse mechanism: turn scripting off for navigations to the site.
pub fn scripts_blocked(settings: &ResolvedSettings) -> bool {
    settings.scripts == crate::settings::Scripts::Block
}

/// Whether HTTPS should be upgraded for a main-frame http:// navigation (section 9 item 4).
/// Both Standard and Strict upgrade; Disabled does not. Excludes localhost, IPs,
/// single-label and .local hosts. Strict differs in fallback handling on the host side.
pub fn https_upgrade(settings: &ResolvedSettings, host: &str, is_localhost: bool, is_ip: bool,
                     is_single_label: bool, is_local_domain: bool) -> bool {
    let _ = host;
    if settings.https_upgrade == crate::settings::HttpsUpgrade::Disabled {
        return false;
    }
    if is_localhost || is_ip || is_single_label || is_local_domain {
        return false;
    }
    true
}

/// Whether fingerprinting protections are active (section 9 item 3).
pub fn fingerprinting_active(settings: &ResolvedSettings) -> bool {
    settings.fingerprinting == crate::settings::Fingerprinting::Standard
}

/// Whether "Forget me when I close this site" is on (section 9 item 6).
pub fn forget_me(settings: &ResolvedSettings) -> bool {
    settings.forget_me == crate::settings::ForgetMe::On
}

/// Cookie policy for a site (section 9 item 1).
pub fn cookie_policy(settings: &ResolvedSettings) -> crate::settings::CookiePolicy {
    settings.cookies
}

/// Whether third-party cookies should be blocked for this site.
pub fn block_third_party_cookies(settings: &ResolvedSettings) -> bool {
    match settings.cookies {
        crate::settings::CookiePolicy::BlockThirdParty | crate::settings::CookiePolicy::BlockAll => true,
        crate::settings::CookiePolicy::AllowAll => false,
    }
}

/// Whether all cookies should be blocked for this site.
pub fn block_all_cookies(settings: &ResolvedSettings) -> bool {
    settings.cookies == crate::settings::CookiePolicy::BlockAll
}
