#include "filters.h"

#include "util.h"

namespace {

// Curated ad, tracker, telemetry and popup domains. Kept deliberately focused
// on advertising/tracking infrastructure so normal site functionality survives.
const wchar_t* kBuiltinRules = LR"FILTERS(
# --- Advertising networks & exchanges ---
doubleclick.net
googlesyndication.com
googleadservices.com
googletagservices.com
googletagmanager.com
google-analytics.com
analytics.google.com
adservice.google.com
admob.com
2mdn.net
app-measurement.com
amazon-adsystem.com
adsrvr.org
adnxs.com
adnxs-simple.com
rubiconproject.com
pubmatic.com
openx.net
casalemedia.com
contextweb.com
sharethrough.com
criteo.com
criteo.net
taboola.com
outbrain.com
outbrainimg.com
revcontent.com
mgid.com
zergnet.com
adroll.com
tribalfusion.com
exponential.com
yieldmo.com
smartadserver.com
adform.net
serving-sys.com
flashtalking.com
spotxchange.com
spotx.tv
teads.tv
districtm.io
indexww.com
sovrn.com
lijit.com
gumgum.com
connatix.com
primis.tech
unrulymedia.com
springserve.com
media.net
bidswitch.net
adsafeprotected.com
moatads.com
advertising.com
adblade.com
ads.yahoo.com
adtechus.com
adap.tv
tremorhub.com
telaria.com
innovid.com
adcolony.com
applovin.com
inmobi.com
mopub.com
startapp.com
tapjoy.com
vungle.com
chartboost.com
unityads.unity3d.com
popads.net
popcash.net
propellerads.com
adcash.com
onclickads.net
clickadu.com
hilltopads.net
juicyads.com
exoclick.com
trafficjunky.com
plugrush.com
trafficstars.com
adsterra.com
clickaine.com
bidvertiser.com
adf.ly
shorte.st
linkbucks.com
content.ad
plista.com
ligatus.com
disqusads.com
nativo.com
# --- Analytics, measurement & tracking pixels ---
scorecardresearch.com
quantserve.com
quantcount.com
comscore.com
chartbeat.com
chartbeat.net
hotjar.com
fullstory.com
mouseflow.com
luckyorange.com
clarity.ms
mixpanel.com
segment.com
segment.io
amplitude.com
heap.io
newrelic.com
nr-data.net
sentry.io
bugsnag.com
optimizely.com
vwo.com
crazyegg.com
clicktale.net
inspectlet.com
statcounter.com
histats.com
matomo.cloud
piwik.pro
omniture.com
2o7.net
omtrdc.net
demdex.net
everesttech.net
adobedtm.com
krxd.net
bluekai.com
exelator.com
tapad.com
bidr.io
agkn.com
adsymptotic.com
liadm.com
pippio.com
rlx1.com
rlcdn.com
liveintent.com
id5-sync.com
crwdcntrl.net
lotame.com
zeotap.com
doubleverify.com
integralads.com
iasds01.com
pixel.facebook.com
an.facebook.com
connect.facebook.net
analytics.tiktok.com
ads.tiktok.com
ads.linkedin.com
px.ads.linkedin.com
ads.pinterest.com
appsflyer.com
adjust.com
branch.io
kochava.com
# --- Optional allowlist examples (uncomment to override) ---
# @@example.com
)FILTERS";

const wchar_t* kBlockPrefixes[] = {L"ads.", L"adservice.", L"tracking.", L"telemetry."};

// Ad/tracker endpoints that live on otherwise normal hosts (notably YouTube's
// pagead and ad-telemetry paths).
const wchar_t* kBlockSubstrings[] = {
    L"youtube.com/pagead/",
    L"youtube.com/api/stats/ads",
    L"youtube.com/api/stats/atr",
    L"youtube.com/api/stats/adbreak",
    L"youtube.com/get_midroll_info",
    L"youtube.com/ptracking",
    L"youtube.com/api/stats/qoe",
    L"/pagead/adview",
    L"/pagead/ads?",
    L"/adsbygoogle.js",
    L"doubleclick.net/",
    L"googlesyndication.com/pagead/",
    L"googleadservices.com/pagead/",
};

} // namespace

AdBlocker::AdBlocker() {
    Load(std::wstring());
}

void AdBlocker::Load(const std::wstring& extra_file) {
    block_.clear();
    allow_.clear();
    ParseRules(kBuiltinRules);
    if (!extra_file.empty()) {
        std::string extra;
        if (lb::ReadFileUtf8(extra_file, &extra)) ParseRules(lb::Utf8ToWide(extra));
    }
}

void AdBlocker::ParseRules(const std::wstring& text) {
    size_t start = 0;
    while (start <= text.size()) {
        size_t nl = text.find(L'\n', start);
        std::wstring line = text.substr(start, nl == std::wstring::npos ? std::wstring::npos : nl - start);
        start = nl == std::wstring::npos ? text.size() + 1 : nl + 1;
        line = lb::Trim(line);
        if (line.empty() || line[0] == L'#' || line[0] == L'!') continue;

        bool is_allow = false;
        if (line.rfind(L"@@", 0) == 0) {
            is_allow = true;
            line = line.substr(2);
        }
        if (line.rfind(L"||", 0) == 0) line = line.substr(2);
        while (!line.empty() && (line.back() == L'^' || line.back() == L'|')) line.pop_back();
        line = lb::Trim(line);
        line = lb::ToLowerAscii(line);
        if (line.empty()) continue;
        // Unsupported ABP syntax is ignored instead of guessed at.
        if (line.find_first_of(L"/*$^?: ") != std::wstring::npos) continue;
        std::vector<std::wstring>& target = is_allow ? allow_ : block_;
        bool exists = false;
        for (const auto& r : target) {
            if (r == line) {
                exists = true;
                break;
            }
        }
        if (!exists) target.push_back(line);
    }
}

bool AdBlocker::MatchesHost(const std::vector<std::wstring>& rules, const std::wstring& host) {
    for (const auto& rule : rules) {
        if (host == rule) return true;
        if (host.size() > rule.size() && host[host.size() - rule.size() - 1] == L'.' &&
            host.compare(host.size() - rule.size(), rule.size(), rule) == 0) {
            return true;
        }
    }
    return false;
}

bool AdBlocker::IsBlocked(const std::wstring& url) const {
    if (!enabled_ || url.empty()) return false;
    std::wstring scheme = lb::SchemeOf(url);
    if (scheme != L"http" && scheme != L"https" && scheme != L"ws" && scheme != L"wss") return false;
    std::wstring host = lb::ExtractHost(url);
    if (host.empty()) return false;
    if (MatchesHost(allow_, host)) return false;
    if (MatchesHost(block_, host)) return true;
    for (const wchar_t* prefix : kBlockPrefixes) {
        if (lb::StartsWithI(host, prefix)) return true;
    }
    const std::wstring lower = lb::ToLowerAscii(url);
    for (const wchar_t* part : kBlockSubstrings) {
        if (lower.find(part) != std::wstring::npos) return true;
    }
    return false;
}
