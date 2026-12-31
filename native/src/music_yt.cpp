// YouTube Music playlist + audio stream resolver (WinHTTP + a small JSON reader).
// See music_yt.h. Blocking network I/O: always call from a worker thread.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <winhttp.h>

#include "music_yt.h"
#include "util.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <utility>

namespace ytmusic {

namespace {

const wchar_t* const kVrUserAgent = L"com.google.android.apps.youtube.vr.oculus/1.60.19 (Linux; U; Android 12; GB) gzip";
const wchar_t* const kIosUserAgent = L"com.google.ios.youtube/20.10.4 (iPhone16,2; U; CPU iOS 18_3_2 like Mac OS X;)";
const wchar_t* const kBrowserUserAgent = L"Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/131.0.0.0 Safari/537.36";
const int kMaxPages = 30;
const int kMaxTracks = 500;

// ---------------------------------------------------------------------------------------------
// WinHTTP helpers
// ---------------------------------------------------------------------------------------------

HINTERNET OpenSession(const wchar_t* userAgent) {
#ifdef WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY
    DWORD access = WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY;
#else
    DWORD access = WINHTTP_ACCESS_TYPE_DEFAULT_PROXY;
#endif
    HINTERNET sess = WinHttpOpen(userAgent, access, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (sess) {
        WinHttpSetTimeouts(sess, 15000, 20000, 20000, 60000);
        DWORD redir = WINHTTP_OPTION_REDIRECT_POLICY_ALWAYS;
        WinHttpSetOption(sess, WINHTTP_OPTION_REDIRECT_POLICY, &redir, sizeof(redir));
    }
    return sess;
}

// Opens (and sends nothing yet) a request for the absolute URL. The returned request owns its
// connection handle internally through WinHTTP, so no separate connection handle is kept.
HINTERNET OpenRequestForUrl(HINTERNET sess, const std::wstring& url, const wchar_t* method) {
    if (url.empty()) return nullptr;
    URL_COMPONENTS uc{};
    uc.dwStructSize = sizeof(uc);
    std::vector<wchar_t> host(url.size() + 2, 0), path(url.size() + 2, 0), extra(url.size() + 2, 0);
    uc.lpszHostName = host.data();
    uc.dwHostNameLength = static_cast<DWORD>(host.size());
    uc.lpszUrlPath = path.data();
    uc.dwUrlPathLength = static_cast<DWORD>(path.size());
    uc.lpszExtraInfo = extra.data();
    uc.dwExtraInfoLength = static_cast<DWORD>(extra.size());
    if (!WinHttpCrackUrl(url.c_str(), static_cast<DWORD>(url.size()), 0, &uc)) return nullptr;
    HINTERNET conn = WinHttpConnect(sess, host.data(), uc.nPort, 0);
    if (!conn) return nullptr;
    std::wstring reqPath(path.data(), uc.dwUrlPathLength);
    reqPath.append(extra.data(), uc.dwExtraInfoLength);
    const DWORD flags = (uc.nScheme == INTERNET_SCHEME_HTTPS) ? WINHTTP_FLAG_SECURE : 0;
    HINTERNET req = WinHttpOpenRequest(conn, method, reqPath.c_str(), nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
    WinHttpCloseHandle(conn);
    return req;
}

struct HttpResponse {
    int status = 0;
    std::string body;
    std::wstring error;
};

bool HttpPostJson(const std::wstring& url, const std::string& body, const wchar_t* userAgent, HttpResponse* out) {
    out->status = 0;
    out->body.clear();
    out->error.clear();
    HINTERNET sess = OpenSession(userAgent);
    if (!sess) { out->error = L"Could not initialize WinHTTP"; return false; }
    HINTERNET req = OpenRequestForUrl(sess, url, L"POST");
    if (!req) { WinHttpCloseHandle(sess); out->error = L"Invalid request URL"; return false; }
    const wchar_t* headers = L"Content-Type: application/json\r\nAccept: application/json\r\n";
    BOOL ok = WinHttpSendRequest(req, headers, static_cast<DWORD>(-1), const_cast<char*>(body.data()), static_cast<DWORD>(body.size()), static_cast<DWORD>(body.size()), 0);
    if (ok) ok = WinHttpReceiveResponse(req, nullptr);
    if (!ok) {
        const DWORD e = GetLastError();
        WinHttpCloseHandle(req);
        WinHttpCloseHandle(sess);
        out->error = L"Network request failed (error " + std::to_wstring(e) + L")";
        return false;
    }
    DWORD status = 0, slen = sizeof(status);
    WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status, &slen, WINHTTP_NO_HEADER_INDEX);
    out->status = static_cast<int>(status);
    const size_t kMax = 64u * 1024u * 1024u;
    std::vector<char> buf(65536);
    for (;;) {
        DWORD avail = 0;
        if (!WinHttpQueryDataAvailable(req, &avail)) break;
        if (avail == 0) break;
        const DWORD want = avail > buf.size() ? static_cast<DWORD>(buf.size()) : avail;
        DWORD got = 0;
        if (!WinHttpReadData(req, buf.data(), want, &got) || got == 0) break;
        if (out->body.size() + got > kMax) break;
        out->body.append(buf.data(), got);
    }
    WinHttpCloseHandle(req);
    WinHttpCloseHandle(sess);
    return true;
}

// ---------------------------------------------------------------------------------------------
// Tiny JSON reader (enough for InnerTube responses)
// ---------------------------------------------------------------------------------------------

struct JVal {
    enum Type { Null, Bool, Num, Str, Arr, Obj };
    Type type = Null;
    bool b = false;
    double num = 0;
    std::wstring str;
    std::vector<JVal> arr;
    std::vector<std::pair<std::wstring, JVal>> obj;

    const JVal* get(const wchar_t* key) const {
        if (type != Obj) return nullptr;
        for (const auto& kv : obj) if (kv.first == key) return &kv.second;
        return nullptr;
    }
};

class JParser {
public:
    explicit JParser(const std::wstring& text) : t_(text) {}
    bool Parse(JVal* out) {
        p_ = 0;
        SkipWs();
        if (!Value(out, 0)) return false;
        return true;
    }
private:
    std::wstring t_;   // owned copy: the parser never outlives or depends on a caller's temporary
    size_t p_ = 0;

    void SkipWs() {
        while (p_ < t_.size()) {
            const wchar_t c = t_[p_];
            if (c == L' ' || c == L'\t' || c == L'\n' || c == L'\r') ++p_;
            else break;
        }
    }
    bool Literal(const wchar_t* lit) {
        const size_t n = wcslen(lit);
        if (t_.compare(p_, n, lit) != 0) return false;
        p_ += n;
        return true;
    }
    static void AppendUtf8(std::wstring* out, unsigned long cp) {
        if (cp <= 0xFFFF) { out->push_back(static_cast<wchar_t>(cp)); return; }
        cp -= 0x10000;
        out->push_back(static_cast<wchar_t>(0xD800 + (cp >> 10)));
        out->push_back(static_cast<wchar_t>(0xDC00 + (cp & 0x3FF)));
    }
    bool Str(std::wstring* out) {
        if (p_ >= t_.size() || t_[p_] != L'"') return false;
        ++p_;
        out->clear();
        while (p_ < t_.size()) {
            const wchar_t c = t_[p_++];
            if (c == L'"') return true;
            if (c != L'\\') { out->push_back(c); continue; }
            if (p_ >= t_.size()) return false;
            const wchar_t e = t_[p_++];
            switch (e) {
                case L'"': out->push_back(L'"'); break;
                case L'\\': out->push_back(L'\\'); break;
                case L'/': out->push_back(L'/'); break;
                case L'b': out->push_back(L'\b'); break;
                case L'f': out->push_back(L'\f'); break;
                case L'n': out->push_back(L'\n'); break;
                case L'r': out->push_back(L'\r'); break;
                case L't': out->push_back(L'\t'); break;
                case L'u': {
                    if (p_ + 4 > t_.size()) return false;
                    unsigned long cp = 0;
                    for (int i = 0; i < 4; ++i) {
                        const wchar_t h = t_[p_++];
                        cp <<= 4;
                        if (h >= L'0' && h <= L'9') cp |= static_cast<unsigned long>(h - L'0');
                        else if (h >= L'a' && h <= L'f') cp |= static_cast<unsigned long>(h - L'a' + 10);
                        else if (h >= L'A' && h <= L'F') cp |= static_cast<unsigned long>(h - L'A' + 10);
                        else return false;
                    }
                    if (cp >= 0xD800 && cp <= 0xDBFF && p_ + 6 <= t_.size() && t_[p_] == L'\\' && t_[p_ + 1] == L'u') {
                        p_ += 2;
                        unsigned long lo = 0;
                        for (int i = 0; i < 4; ++i) {
                            const wchar_t h = t_[p_++];
                            lo <<= 4;
                            if (h >= L'0' && h <= L'9') lo |= static_cast<unsigned long>(h - L'0');
                            else if (h >= L'a' && h <= L'f') lo |= static_cast<unsigned long>(h - L'a' + 10);
                            else if (h >= L'A' && h <= L'F') lo |= static_cast<unsigned long>(h - L'A' + 10);
                            else return false;
                        }
                        if (lo >= 0xDC00 && lo <= 0xDFFF) {
                            cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                            AppendUtf8(out, cp);
                            break;
                        }
                    }
                    AppendUtf8(out, cp);
                    break;
                }
                default: return false;
            }
        }
        return false;
    }
    bool Number(JVal* out) {
        const size_t start = p_;
        if (p_ < t_.size() && t_[p_] == L'-') ++p_;
        while (p_ < t_.size()) {
            const wchar_t c = t_[p_];
            if ((c >= L'0' && c <= L'9') || c == L'.' || c == L'e' || c == L'E' || c == L'+' || c == L'-') ++p_;
            else break;
        }
        if (p_ == start) return false;
        const std::wstring numText = t_.substr(start, p_ - start);
        out->type = JVal::Num;
        out->num = wcstod(numText.c_str(), nullptr);
        return true;
    }
    bool Value(JVal* out, int depth) {
        if (depth > 250 || p_ >= t_.size()) return false;
        const wchar_t c = t_[p_];
        if (c == L'"') {
            out->type = JVal::Str;
            return Str(&out->str);
        }
        if (c == L'{') {
            ++p_;
            out->type = JVal::Obj;
            SkipWs();
            if (p_ < t_.size() && t_[p_] == L'}') { ++p_; return true; }
            for (;;) {
                SkipWs();
                std::wstring key;
                if (!Str(&key)) return false;
                SkipWs();
                if (p_ >= t_.size() || t_[p_] != L':') return false;
                ++p_;
                SkipWs();
                JVal child;
                if (!Value(&child, depth + 1)) return false;
                out->obj.emplace_back(std::move(key), std::move(child));
                SkipWs();
                if (p_ >= t_.size()) return false;
                if (t_[p_] == L',') { ++p_; continue; }
                if (t_[p_] == L'}') { ++p_; return true; }
                return false;
            }
        }
        if (c == L'[') {
            ++p_;
            out->type = JVal::Arr;
            SkipWs();
            if (p_ < t_.size() && t_[p_] == L']') { ++p_; return true; }
            for (;;) {
                SkipWs();
                JVal child;
                if (!Value(&child, depth + 1)) return false;
                out->arr.push_back(std::move(child));
                SkipWs();
                if (p_ >= t_.size()) return false;
                if (t_[p_] == L',') { ++p_; continue; }
                if (t_[p_] == L']') { ++p_; return true; }
                return false;
            }
        }
        if (c == L't') { if (!Literal(L"true")) return false; out->type = JVal::Bool; out->b = true; return true; }
        if (c == L'f') { if (!Literal(L"false")) return false; out->type = JVal::Bool; out->b = false; return true; }
        if (c == L'n') { if (!Literal(L"null")) return false; out->type = JVal::Null; return true; }
        return Number(out);
    }
};

std::wstring JsonEscapeW(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size() + 8);
    for (const wchar_t c : s) {
        switch (c) {
            case L'"': out += L"\\\""; break;
            case L'\\': out += L"\\\\"; break;
            case L'\n': out += L"\\n"; break;
            case L'\r': out += L"\\r"; break;
            case L'\t': out += L"\\t"; break;
            default:
                if (c < 0x20) { wchar_t b[8]; wsprintfW(b, L"\\u%04x", static_cast<unsigned>(c)); out += b; }
                else out.push_back(c);
        }
    }
    return out;
}

// ---------------------------------------------------------------------------------------------
// Playlist extraction
// ---------------------------------------------------------------------------------------------

std::wstring RunsText(const JVal* text) {
    if (!text) return std::wstring();
    if (text->type == JVal::Str) return text->str;
    if (text->type != JVal::Obj) return std::wstring();
    const JVal* simple = text->get(L"simpleText");
    if (simple && simple->type == JVal::Str) return simple->str;
    const JVal* runs = text->get(L"runs");
    if (!runs || runs->type != JVal::Arr) return std::wstring();
    std::wstring out;
    for (const auto& r : runs->arr) {
        const JVal* t = r.get(L"text");
        if (t && t->type == JVal::Str) out += t->str;
    }
    return out;
}

// "3:45" or "1:02:03" -> seconds; anything else (a year, a plain count) -> 0.
int ParseClock(const std::wstring& raw) {
    const std::wstring s = lb::Trim(raw);
    if (s.empty() || s.size() > 12) return 0;
    int parts[3] = {0, 0, 0};
    int n = 0, cur = 0;
    bool digit = false;
    for (const wchar_t c : s) {
        if (c >= L'0' && c <= L'9') {
            cur = cur * 10 + static_cast<int>(c - L'0');
            digit = true;
            if (cur > 100000) return 0;
        } else if (c == L':') {
            if (!digit || n >= 2) return 0;
            parts[n++] = cur;
            cur = 0;
            digit = false;
        } else {
            return 0;
        }
    }
    if (!digit) return 0;
    parts[n++] = cur;
    if (n == 1) return 0;
    if (n == 2) return parts[0] * 60 + parts[1];
    return parts[0] * 3600 + parts[1] * 60 + parts[2];
}

bool IsFourDigitYear(const std::wstring& s) {
    if (s.size() != 4) return false;
    for (const wchar_t c : s) if (c < L'0' || c > L'9') return false;
    return true;
}

bool ParseResponsiveItem(const JVal& item, Track* out) {
    std::wstring videoId;
    if (const JVal* pid = item.get(L"playlistItemData")) {
        if (const JVal* v = pid->get(L"videoId")) if (v->type == JVal::Str) videoId = v->str;
    }
    if (videoId.empty()) {
        if (const JVal* nav = item.get(L"navigationEndpoint")) {
            if (const JVal* we = nav->get(L"watchEndpoint")) {
                if (const JVal* v = we->get(L"videoId")) if (v->type == JVal::Str) videoId = v->str;
            }
        }
    }
    if (videoId.empty()) return false;

    std::wstring title, artist;
    int durationSec = 0;
    if (const JVal* flex = item.get(L"flexColumns")) {
        if (flex->type == JVal::Arr && !flex->arr.empty()) {
            if (const JVal* fc = flex->arr[0].get(L"musicResponsiveListItemFlexColumnRenderer")) title = RunsText(fc->get(L"text"));
            if (flex->arr.size() > 1) {
                const JVal* fc = flex->arr[1].get(L"musicResponsiveListItemFlexColumnRenderer");
                const JVal* txt = fc ? fc->get(L"text") : nullptr;
                const JVal* runs = txt ? txt->get(L"runs") : nullptr;
                if (runs && runs->type == JVal::Arr) {
                    std::vector<std::wstring> cand;
                    for (const auto& r : runs->arr) {
                        const JVal* rt = r.get(L"text");
                        if (!rt || rt->type != JVal::Str) continue;
                        const std::wstring s = lb::Trim(rt->str);
                        if (s.empty() || s == L"\u2022" || s == L"&" || s == L"-" || s == L"|") continue;
                        const int secs = ParseClock(s);
                        if (secs > 0) { if (durationSec == 0) durationSec = secs; continue; }
                        if (IsFourDigitYear(s)) continue;
                        if (s.find(L" plays") != std::wstring::npos || s.find(L" views") != std::wstring::npos) continue;
                        if (s == L"Song" || s == L"Video" || s == L"Music video" || s == L"Album" || s == L"Single" || s == L"EP" || s == L"Podcast" || s == L"Episode") continue;
                        cand.push_back(s);
                    }
                    if (!cand.empty()) artist = cand[0];
                }
            }
        }
    }
    if (durationSec == 0) {
        if (const JVal* fixed = item.get(L"fixedColumns")) {
            if (fixed->type == JVal::Arr && !fixed->arr.empty()) {
                if (const JVal* fc = fixed->arr[0].get(L"musicResponsiveListItemFixedColumnRenderer")) {
                    durationSec = ParseClock(RunsText(fc->get(L"text")));
                }
            }
        }
    }
    out->videoId = videoId;
    out->title = title.empty() ? videoId : title;
    out->artist = artist;
    out->durationSec = durationSec;
    return true;
}

struct PlaylistWalk {
    std::vector<Track>* tracks = nullptr;
    std::wstring title;
    bool haveTitle = false;
    std::wstring continuation;
    int added = 0;

    void Walk(const JVal& v, int depth, bool inShelf) {
        if (depth > 220) return;
        if (v.type == JVal::Obj) {
            for (const auto& kv : v.obj) {
                bool childInShelf = inShelf;
                if (kv.first == L"musicPlaylistShelfRenderer" || kv.first == L"musicShelfRenderer") childInShelf = true;
                if (inShelf && kv.first == L"continuationItemRenderer" && continuation.empty()) {
                    const JVal* ep = kv.second.get(L"continuationEndpoint");
                    const JVal* cc = ep ? ep->get(L"continuationCommand") : nullptr;
                    const JVal* tok = cc ? cc->get(L"token") : nullptr;
                    if (tok && tok->type == JVal::Str) continuation = tok->str;
                }
                if (kv.first == L"musicResponsiveListItemRenderer") {
                    Track t;
                    if (ParseResponsiveItem(kv.second, &t)) {
                        bool dup = false;
                        for (const auto& e : *tracks) if (e.videoId == t.videoId) { dup = true; break; }
                        if (!dup) { tracks->push_back(t); ++added; }
                    }
                }
                if (!haveTitle && (kv.first == L"musicDetailHeaderRenderer" || kv.first == L"musicEditablePlaylistDetailHeaderRenderer")) {
                    const JVal* ttl = kv.second.get(L"title");
                    std::wstring s = RunsText(ttl);
                    if (!s.empty()) { title = s; haveTitle = true; }
                }
                Walk(kv.second, depth + 1, childInShelf);
            }
        } else if (v.type == JVal::Arr) {
            for (const auto& e : v.arr) Walk(e, depth + 1, inShelf);
        }
    }
};

std::string BrowseBody(const std::wstring& browseId, const std::wstring& continuation) {
    std::wstring body = L"{\"context\":{\"client\":{\"clientName\":\"WEB_REMIX\",\"clientVersion\":\"1.20241202.01.00\",\"hl\":\"en\",\"gl\":\"US\"}}";
    if (!continuation.empty()) body += L",\"continuation\":\"" + JsonEscapeW(continuation) + L"\"";
    else body += L",\"browseId\":\"" + JsonEscapeW(browseId) + L"\"";
    body += L"}";
    return lb::WideToUtf8(body);
}

} // namespace

std::wstring ExtractPlaylistId(const std::wstring& input) {
    std::wstring s = lb::Trim(input);
    if (s.empty()) return std::wstring();
    // If it looks like a URL (or contains a query string), pull the "list" parameter out of it.
    const bool looksUrl = s.find(L"://") != std::wstring::npos || s.find(L'?') != std::wstring::npos || s.find(L"list=") != std::wstring::npos;
    if (looksUrl) {
        const size_t q = s.find(L'?');
        if (q == std::wstring::npos) return std::wstring();
        size_t pos = q + 1;
        std::wstring list;
        while (pos < s.size()) {
            size_t amp = s.find(L'&', pos);
            if (amp == std::wstring::npos) amp = s.size();
            const std::wstring part = s.substr(pos, amp - pos);
            if (part.compare(0, 5, L"list=") == 0) { list = part.substr(5); break; }
            pos = amp + 1;
        }
        for (const wchar_t stop : {L'#', L'&', L' ', L'\t', L'\r', L'\n'}) {
            const size_t k = list.find(stop);
            if (k != std::wstring::npos) list.resize(k);
        }
        s = list;
        if (s.empty()) return std::wstring();
    }
    if (s.size() > 2 && (s[0] == L'V' || s[0] == L'v') && (s[1] == L'L' || s[1] == L'l')) s = s.substr(2);
    if (s.empty() || s.size() > 128) return std::wstring();
    for (const wchar_t c : s) {
        const bool ok = (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') || (c >= L'0' && c <= L'9') || c == L'-' || c == L'_';
        if (!ok) return std::wstring();
    }
    return s;
}

bool FetchPlaylist(const std::wstring& playlistId, Playlist* out, std::wstring* error) {
    if (out) { out->title.clear(); out->tracks.clear(); }
    if (error) error->clear();
    if (!out || playlistId.empty()) { if (error) *error = L"That is not a YouTube Music playlist link."; return false; }

    std::vector<Track> tracks;
    std::wstring title;
    std::wstring continuation;
    bool first = true;
    const std::wstring url = L"https://music.youtube.com/youtubei/v1/browse?prettyPrint=false";

    for (int page = 0; page < kMaxPages; ++page) {
        HttpResponse resp;
        const std::string body = first ? BrowseBody(L"VL" + playlistId, L"") : BrowseBody(L"", continuation);
        first = false;
        if (!HttpPostJson(url, body, kBrowserUserAgent, &resp)) {
            if (error) *error = resp.error.empty() ? L"Could not reach YouTube Music." : resp.error;
            return false;
        }
        if (resp.status != 200) {
            if (error) *error = L"YouTube Music returned HTTP " + std::to_wstring(resp.status) + L" for this playlist.";
            return false;
        }
        JVal root;
        // Keep the decoded text alive: JParser holds a reference to it while parsing.
        const std::wstring respText = lb::Utf8ToWide(resp.body);
        JParser parser(respText);
        if (!parser.Parse(&root)) {
            if (error) *error = L"YouTube Music sent a response Blake could not read.";
            return false;
        }
        PlaylistWalk walk;
        walk.tracks = &tracks;
        if (!title.empty()) { walk.title = title; walk.haveTitle = true; }
        walk.Walk(root, 0, false);
        if (title.empty() && walk.haveTitle) title = walk.title;
        const int added = walk.added;
        continuation = walk.continuation;
        if (continuation.empty() || added == 0 || static_cast<int>(tracks.size()) >= kMaxTracks) break;
    }

    if (tracks.empty()) { if (error) *error = L"No playable tracks were found in that playlist."; return false; }
    if (static_cast<int>(tracks.size()) > kMaxTracks) tracks.resize(kMaxTracks);
    out->title = title.empty() ? playlistId : title;
    out->tracks = std::move(tracks);
    return true;
}

bool ResolveAudio(const std::wstring& videoId, std::wstring* url, int* durationSec, std::wstring* error) {
    if (url) url->clear();
    if (durationSec) *durationSec = 0;
    if (error) error->clear();
    if (!url || videoId.empty()) { if (error) *error = L"Missing video id."; return false; }

    // Player clients tried in order. The iOS client answers without a bot check for normal tracks
    // and returns direct audio URLs; Android and Android VR are fallbacks for anything else.
    struct PlayerClient { const wchar_t* name; const wchar_t* version; const wchar_t* extra; const wchar_t* ua; };
    static const PlayerClient kClients[] = {
        { L"IOS", L"20.10.4",
          L"\"deviceMake\":\"Apple\",\"deviceModel\":\"iPhone16,2\",\"osName\":\"iPhone\",\"osVersion\":\"18.3.2.22D82\",",
          kIosUserAgent },
        { L"ANDROID", L"20.10.38",
          L"\"androidVersion\":\"14\",\"osName\":\"Android\",\"osVersion\":\"14\",",
          L"com.google.android.youtube/20.10.38 (Linux; U; Android 14; en_US) gzip" },
        { L"ANDROID_VR", L"1.60.19",
          L"\"androidVersion\":\"12\",\"osName\":\"Android\",\"osVersion\":\"12\",\"deviceMake\":\"Oculus\",\"deviceModel\":\"Quest 3\",",
          kVrUserAgent },
    };
    std::wstring firstError;
    for (const PlayerClient& cl : kClients) {
        std::wstring body = L"{\"context\":{\"client\":{\"clientName\":\"" + std::wstring(cl.name) + L"\",\"clientVersion\":\"" + cl.version + L"\","
                            + cl.extra + L"\"hl\":\"en\",\"gl\":\"US\",\"userAgent\":\"" + JsonEscapeW(cl.ua) + L"\"}},"
                            L"\"videoId\":\"" + JsonEscapeW(videoId) + L"\",\"contentCheckOk\":true,\"racyCheckOk\":true}";
        HttpResponse resp;
        if (!HttpPostJson(L"https://www.youtube.com/youtubei/v1/player?prettyPrint=false", lb::WideToUtf8(body), cl.ua, &resp)) {
            if (firstError.empty()) firstError = resp.error.empty() ? L"Could not reach YouTube." : resp.error;
            continue;
        }
        if (resp.status != 200) {
            if (firstError.empty()) firstError = L"YouTube returned HTTP " + std::to_wstring(resp.status) + L" for this track.";
            continue;
        }
        JVal root;
        // Keep the decoded text alive: JParser reads from it while parsing.
        const std::wstring respText = lb::Utf8ToWide(resp.body);
        JParser parser(respText);
        if (!parser.Parse(&root)) { if (firstError.empty()) firstError = L"YouTube sent a response Blake could not read."; continue; }

        if (const JVal* ps = root.get(L"playabilityStatus")) {
            const JVal* st = ps->get(L"status");
            if (st && st->type == JVal::Str && st->str != L"OK") {
                if (firstError.empty()) {
                    const JVal* reason = ps->get(L"reason");
                    firstError = (reason && reason->type == JVal::Str && !reason->str.empty()) ? reason->str : (L"This track is not playable (" + st->str + L").");
                }
                continue;
            }
        }
        const JVal* sd = root.get(L"streamingData");
        if (!sd) { if (firstError.empty()) firstError = L"YouTube offered no audio stream for this track."; continue; }
        const JVal* af = sd->get(L"adaptiveFormats");
        std::wstring best;
        int bestRank = 0;
        if (af && af->type == JVal::Arr) {
            for (const auto& f : af->arr) {
                const JVal* mime = f.get(L"mimeType");
                if (!mime || mime->type != JVal::Str || mime->str.compare(0, 5, L"audio") != 0) continue;
                const JVal* u = f.get(L"url");
                if (!u || u->type != JVal::Str || u->str.empty()) continue;
                const JVal* itagV = f.get(L"itag");
                const int itag = itagV ? static_cast<int>(itagV->num) : 0;
                int rank = 1;
                if (itag == 139) rank = 3;
                if (itag == 140) rank = 4;
                if (rank == 1 && mime->str.find(L"mp4") != std::wstring::npos) rank = 2;
                if (rank > bestRank) { bestRank = rank; best = u->str; if (rank == 4) break; }
            }
        }
        if (best.empty()) { if (firstError.empty()) firstError = L"YouTube offered no playable audio stream for this track."; continue; }
        *url = best;
        if (durationSec) {
            if (const JVal* vd = root.get(L"videoDetails")) {
                if (const JVal* len = vd->get(L"lengthSeconds")) {
                    if (len->type == JVal::Str) *durationSec = _wtoi(len->str.c_str());
                    else if (len->type == JVal::Num) *durationSec = static_cast<int>(len->num);
                }
            }
        }
        return true;
    }
    if (error) *error = firstError.empty() ? L"YouTube offered no playable audio stream for this track." : firstError;
    return false;
}

// Googlevideo refuses byte-range headers on app-client URLs (HTTP 403 for anything past the
// first 1 MB), but it honours its own unsigned "range=start-end" query parameter and returns
// exactly that slice. These helpers build such URLs and read the total size from "clen".
std::wstring RangeSliceUrl(const std::wstring& url, unsigned long long a, unsigned long long b) {
    std::wstring base = url;
    const size_t p = base.find(L"&range=");
    if (p != std::wstring::npos) {
        const size_t q = base.find(L'&', p + 7);
        base.erase(p, q == std::wstring::npos ? std::wstring::npos : q - p);
    }
    return base + L"&range=" + std::to_wstring(a) + L"-" + std::to_wstring(b);
}

unsigned long long ClenFromAudioUrl(const std::wstring& url) {
    const size_t p = url.find(L"&clen=");
    if (p == std::wstring::npos) return 0;
    return _wcstoui64(url.c_str() + p + 6, nullptr, 10);
}

bool DownloadAudio(const std::wstring& url, const std::wstring& destPath, std::wstring* error, const std::atomic<bool>* cancel) {
    if (error) error->clear();
    if (url.empty() || destPath.empty()) { if (error) *error = L"Nothing to download."; return false; }
    const std::wstring partPath = destPath + L".part";
    DeleteFileW(partPath.c_str());
    HINTERNET sess = OpenSession(kIosUserAgent);
    if (!sess) { if (error) *error = L"Could not initialize WinHTTP"; return false; }
    HANDLE hf = CreateFileW(partPath.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hf == INVALID_HANDLE_VALUE) {
        WinHttpCloseHandle(sess);
        if (error) *error = L"Could not create the music cache file";
        return false;
    }
    // Fetch the track in slices chosen through the URL "range" parameter (no Range header).
    const unsigned long long kChunk = 8ull * 1024ull * 1024ull;
    const size_t kMaxBytes = 64u * 1024u * 1024u;
    unsigned long long totalSize = ClenFromAudioUrl(url);
    unsigned long long have = 0;
    bool writeOk = true;
    bool cancelled = false;
    std::wstring failMsg;
    std::vector<char> buf(65536);
    if (totalSize == 0) {
        // No "clen" in the URL: ask for one byte and read the total from Content-Range.
        HINTERNET probe = OpenRequestForUrl(sess, RangeSliceUrl(url, 0, 0), L"GET");
        if (probe && WinHttpSendRequest(probe, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) && WinHttpReceiveResponse(probe, nullptr)) {
            wchar_t cr[128] = {0};
            DWORD crlen = sizeof(cr);
            if (WinHttpQueryHeaders(probe, WINHTTP_QUERY_CONTENT_RANGE, WINHTTP_HEADER_NAME_BY_INDEX, cr, &crlen, WINHTTP_NO_HEADER_INDEX) && crlen) {
                const std::wstring s(cr, wcsnlen(cr, 127));
                const size_t slash = s.rfind(L'/');
                if (slash != std::wstring::npos) totalSize = _wcstoui64(s.c_str() + slash + 1, nullptr, 10);
            }
        }
        if (probe) WinHttpCloseHandle(probe);
        if (totalSize == 0) { writeOk = false; failMsg = L"Audio download did not finish"; }
    }
    while (writeOk && have < totalSize) {
        if (cancel && cancel->load()) { cancelled = true; writeOk = false; break; }
        const unsigned long long end = (have + kChunk - 1 < totalSize - 1) ? have + kChunk - 1 : totalSize - 1;
        HINTERNET req = OpenRequestForUrl(sess, RangeSliceUrl(url, have, end), L"GET");
        if (!req) { writeOk = false; failMsg = L"Invalid audio stream URL"; break; }
        BOOL ok = WinHttpSendRequest(req, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) && WinHttpReceiveResponse(req, nullptr);
        if (!ok) {
            const DWORD e = GetLastError();
            WinHttpCloseHandle(req);
            writeOk = false;
            failMsg = L"Audio download failed (error " + std::to_wstring(e) + L")";
            break;
        }
        DWORD status = 0, slen = sizeof(status);
        WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status, &slen, WINHTTP_NO_HEADER_INDEX);
        if (status != 200 && status != 206) {
            WinHttpCloseHandle(req);
            writeOk = false;
            failMsg = L"Audio download was refused (HTTP " + std::to_wstring(status) + L")";
            break;
        }
        unsigned long long gotChunk = 0;
        for (;;) {
            if (cancel && cancel->load()) { cancelled = true; writeOk = false; break; }
            DWORD avail = 0;
            if (!WinHttpQueryDataAvailable(req, &avail)) { writeOk = false; failMsg = L"Audio download did not finish"; break; }
            if (avail == 0) break;
            const DWORD want = avail > buf.size() ? static_cast<DWORD>(buf.size()) : avail;
            DWORD got = 0;
            if (!WinHttpReadData(req, buf.data(), want, &got) || got == 0) { writeOk = false; failMsg = L"Audio download did not finish"; break; }
            if (have + got > kMaxBytes) { writeOk = false; failMsg = L"The track is too large to cache"; break; }
            DWORD wrote = 0;
            if (!WriteFile(hf, buf.data(), got, &wrote, nullptr) || wrote != got) { writeOk = false; failMsg = L"Could not save the music cache file"; break; }
            have += got;
            gotChunk += got;
        }
        WinHttpCloseHandle(req);
        if (!writeOk) break;
        if (gotChunk == 0) { writeOk = false; failMsg = L"Audio download did not finish"; break; }
    }
    CloseHandle(hf);
    WinHttpCloseHandle(sess);
    if (!writeOk || have < 4096) {
        DeleteFileW(partPath.c_str());
        if (error) *error = cancelled ? L"Download cancelled" : (failMsg.empty() ? L"Audio download did not finish" : failMsg);
        return false;
    }
    if (!MoveFileExW(partPath.c_str(), destPath.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        // Another worker may have completed the same track first: that file is just as good.
        if (GetFileAttributesW(destPath.c_str()) == INVALID_FILE_ATTRIBUTES) {
            DeleteFileW(partPath.c_str());
            if (error) *error = L"Could not save the music cache file";
            return false;
        }
        DeleteFileW(partPath.c_str());
    }
    return true;
}

} // namespace ytmusic
