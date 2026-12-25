#include "chrome_ext.h"

#include "util.h"

#include <windows.h>
#include <objbase.h>
#include <winhttp.h>
#include <shlobj.h>
#include <commdlg.h>

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cwctype>

namespace lb {

namespace {

bool IsCwsIdChar(wchar_t c) {
    return (c >= L'a' && c <= L'p') || (c >= L'A' && c <= L'P');
}

bool IsValidCwsId(const std::wstring& s) {
    if (s.size() != 32) return false;
    for (wchar_t c : s) if (!IsCwsIdChar(c)) return false;
    return true;
}

bool DirExists(const std::wstring& p) {
    DWORD a = GetFileAttributesW(p.c_str());
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

void EnsureDirChain(const std::wstring& path) {
    if (path.empty()) return;
    if (DirExists(path)) return;
    std::wstring cur;
    cur.reserve(path.size());
    for (size_t i = 0; i < path.size(); ++i) {
        wchar_t c = path[i];
        cur.push_back(c);
        if (c == L'\\' || c == L'/') {
            if (cur.size() > 3) CreateDirectoryW(cur.c_str(), nullptr);
        }
    }
    CreateDirectoryW(path.c_str(), nullptr);
}

// ---------------------------------------------------------------------------
// Minimal JSON parser (no exceptions / no RTTI) for manifest.json & messages.json
// ---------------------------------------------------------------------------
struct JVal {
    enum Kind { Null, Bool, Num, Str, Arr, Obj };
    Kind kind = Null;
    bool b = false;
    double n = 0;
    std::wstring s;
    std::vector<JVal> arr;
    std::vector<std::pair<std::wstring, JVal>> obj;

    const JVal* get(const wchar_t* key) const {
        if (kind != Obj) return nullptr;
        for (const auto& kv : obj) {
            if (kv.first == key) return &kv.second;
        }
        return nullptr;
    }
    const JVal* get_i(const std::wstring& key) const {
        if (kind != Obj) return nullptr;
        for (const auto& kv : obj) {
            if (IEquals(kv.first, key)) return &kv.second;
        }
        return nullptr;
    }
    std::wstring str(const wchar_t* def = L"") const {
        return kind == Str ? s : std::wstring(def);
    }
};

class JParser {
public:
    explicit JParser(const std::string& src) : p_(src.c_str()), end_(src.c_str() + src.size()) {}

    bool parse(JVal* out) {
        skip_ws();
        // Skip optional UTF-8 BOM.
        if (end_ - p_ >= 3 && (unsigned char)p_[0] == 0xEF && (unsigned char)p_[1] == 0xBB && (unsigned char)p_[2] == 0xBF) {
            p_ += 3;
            skip_ws();
        }
        return parse_val(out, 0);
    }

private:
    const char* p_;
    const char* end_;

    void skip_ws() {
        while (p_ < end_ && (*p_ == ' ' || *p_ == '\t' || *p_ == '\r' || *p_ == '\n')) ++p_;
    }

    static int hex(char c) {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    }

    bool read4(unsigned* out) {
        if (end_ - p_ < 4) return false;
        unsigned v = 0;
        for (int i = 0; i < 4; ++i) {
            int h = hex(p_[i]);
            if (h < 0) return false;
            v = (v << 4) | (unsigned)h;
        }
        p_ += 4;
        *out = v;
        return true;
    }

    static void append_utf8_cp(std::string& dst, unsigned cp) {
        if (cp <= 0x7F) {
            dst.push_back((char)cp);
        } else if (cp <= 0x7FF) {
            dst.push_back((char)(0xC0 | (cp >> 6)));
            dst.push_back((char)(0x80 | (cp & 0x3F)));
        } else if (cp <= 0xFFFF) {
            dst.push_back((char)(0xE0 | (cp >> 12)));
            dst.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
            dst.push_back((char)(0x80 | (cp & 0x3F)));
        } else if (cp <= 0x10FFFF) {
            dst.push_back((char)(0xF0 | (cp >> 18)));
            dst.push_back((char)(0x80 | ((cp >> 12) & 0x3F)));
            dst.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
            dst.push_back((char)(0x80 | (cp & 0x3F)));
        }
    }

    bool parse_string(std::wstring* out) {
        if (p_ >= end_ || *p_ != '"') return false;
        ++p_;
        std::string utf8;
        while (p_ < end_) {
            char c = *p_++;
            if (c == '"') {
                *out = Utf8ToWide(utf8);
                return true;
            }
            if (c == '\\') {
                if (p_ >= end_) return false;
                char e = *p_++;
                switch (e) {
                    case '"': utf8.push_back('"'); break;
                    case '\\': utf8.push_back('\\'); break;
                    case '/': utf8.push_back('/'); break;
                    case 'b': utf8.push_back('\b'); break;
                    case 'f': utf8.push_back('\f'); break;
                    case 'n': utf8.push_back('\n'); break;
                    case 'r': utf8.push_back('\r'); break;
                    case 't': utf8.push_back('\t'); break;
                    case 'u': {
                        unsigned cp = 0;
                        if (!read4(&cp)) return false;
                        if (cp >= 0xD800 && cp <= 0xDBFF && end_ - p_ >= 6 && p_[0] == '\\' && p_[1] == 'u') {
                            const char* saved = p_;
                            p_ += 2;
                            unsigned lo = 0;
                            if (read4(&lo) && lo >= 0xDC00 && lo <= 0xDFFF) {
                                cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                            } else {
                                p_ = saved;
                            }
                        }
                        append_utf8_cp(utf8, cp);
                        break;
                    }
                    default: utf8.push_back(e); break;
                }
            } else {
                utf8.push_back(c);
            }
        }
        return false;
    }

    bool parse_val(JVal* out, int depth) {
        if (depth > 32) return false;
        skip_ws();
        if (p_ >= end_) return false;
        char c = *p_;
        if (c == '"') {
            out->kind = JVal::Str;
            return parse_string(&out->s);
        }
        if (c == '{') {
            ++p_;
            out->kind = JVal::Obj;
            skip_ws();
            if (p_ < end_ && *p_ == '}') { ++p_; return true; }
            while (p_ < end_) {
                skip_ws();
                std::wstring key;
                if (!parse_string(&key)) return false;
                skip_ws();
                if (p_ >= end_ || *p_ != ':') return false;
                ++p_;
                JVal val;
                if (!parse_val(&val, depth + 1)) return false;
                out->obj.push_back({std::move(key), std::move(val)});
                skip_ws();
                if (p_ < end_ && *p_ == ',') { ++p_; continue; }
                if (p_ < end_ && *p_ == '}') { ++p_; return true; }
                return false;
            }
            return false;
        }
        if (c == '[') {
            ++p_;
            out->kind = JVal::Arr;
            skip_ws();
            if (p_ < end_ && *p_ == ']') { ++p_; return true; }
            while (p_ < end_) {
                JVal val;
                if (!parse_val(&val, depth + 1)) return false;
                out->arr.push_back(std::move(val));
                skip_ws();
                if (p_ < end_ && *p_ == ',') { ++p_; continue; }
                if (p_ < end_ && *p_ == ']') { ++p_; return true; }
                return false;
            }
            return false;
        }
        if (end_ - p_ >= 4 && memcmp(p_, "true", 4) == 0) {
            p_ += 4; out->kind = JVal::Bool; out->b = true; return true;
        }
        if (end_ - p_ >= 5 && memcmp(p_, "false", 5) == 0) {
            p_ += 5; out->kind = JVal::Bool; out->b = false; return true;
        }
        if (end_ - p_ >= 4 && memcmp(p_, "null", 4) == 0) {
            p_ += 4; out->kind = JVal::Null; return true;
        }
        // Number
        const char* start = p_;
        if (*p_ == '-') ++p_;
        while (p_ < end_ && ((*p_ >= '0' && *p_ <= '9') || *p_ == '.' || *p_ == 'e' || *p_ == 'E' || *p_ == '+' || *p_ == '-')) {
            ++p_;
        }
        if (p_ == start) return false;
        out->kind = JVal::Num;
        out->n = strtod(std::string(start, p_).c_str(), nullptr);
        return true;
    }
};

std::string Base64EncodeBytes(const std::string& in) {
    static const char kTbl[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    out.reserve(((in.size() + 2) / 3) * 4);
    size_t i = 0;
    while (i < in.size()) {
        uint32_t a = (unsigned char)in[i++];
        uint32_t b = (i < in.size()) ? (unsigned char)in[i++] : 0;
        uint32_t c = (i < in.size()) ? (unsigned char)in[i++] : 0;
        uint32_t t = (a << 16) | (b << 8) | c;
        out.push_back(kTbl[(t >> 18) & 63]);
        out.push_back(kTbl[(t >> 12) & 63]);
        out.push_back(kTbl[(t >> 6) & 63]);
        out.push_back(kTbl[t & 63]);
    }
    size_t mod = in.size() % 3;
    if (mod == 1) { out[out.size() - 1] = '='; out[out.size() - 2] = '='; }
    else if (mod == 2) { out[out.size() - 1] = '='; }
    return out;
}

std::wstring ResolveMsg(const std::wstring& val, const JVal* messages) {
    if (!messages || val.size() < 9) return val;
    if (val.rfind(L"__MSG_", 0) != 0) return val;
    if (val.size() <= 8 || val.substr(val.size() - 2) != L"__") return val;
    std::wstring key = val.substr(6, val.size() - 8);
    const JVal* entry = messages->get_i(key);
    if (!entry) return val;
    const JVal* msg = entry->get(L"message");
    if (msg && msg->kind == JVal::Str && !msg->s.empty()) return msg->s;
    return val;
}

bool LoadLocaleMessages(const std::wstring& folder, const std::wstring& default_locale, JVal* out) {
    std::vector<std::wstring> tries;
    if (!default_locale.empty()) tries.push_back(default_locale);
    tries.push_back(L"en");
    tries.push_back(L"en_US");
    tries.push_back(L"en-US");
    for (const auto& loc : tries) {
        std::wstring path = JoinPath(JoinPath(JoinPath(folder, L"_locales"), loc), L"messages.json");
        std::string raw;
        if (ReadFileUtf8(path, &raw)) {
            JParser p(raw);
            if (p.parse(out) && out->kind == JVal::Obj) return true;
            *out = JVal{};
        }
    }
    // Fall back to first locale subfolder present.
    std::wstring locales_dir = JoinPath(folder, L"_locales");
    WIN32_FIND_DATAW fd{};
    HANDLE h = FindFirstFileW(JoinPath(locales_dir, L"*").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
            std::wstring path = JoinPath(JoinPath(locales_dir, fd.cFileName), L"messages.json");
            std::string raw;
            if (ReadFileUtf8(path, &raw)) {
                JParser p(raw);
                if (p.parse(out) && out->kind == JVal::Obj) { FindClose(h); return true; }
                *out = JVal{};
            }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    return false;
}

std::wstring MimeFromPath(const std::wstring& p) {
    std::wstring lp = ToLowerAscii(p);
    if (EndsWithI(lp, L".svg")) return L"image/svg+xml";
    if (EndsWithI(lp, L".jpg") || EndsWithI(lp, L".jpeg")) return L"image/jpeg";
    if (EndsWithI(lp, L".webp")) return L"image/webp";
    if (EndsWithI(lp, L".gif")) return L"image/gif";
    if (EndsWithI(lp, L".ico")) return L"image/x-icon";
    return L"image/png";
}

std::wstring NormalizeRelPath(std::wstring rel) {
    while (!rel.empty() && (rel.front() == L'/' || rel.front() == L'\\')) rel.erase(rel.begin());
    for (auto& c : rel) if (c == L'\\') c = L'/';
    return rel;
}

std::wstring PickIconPath(const JVal& root) {
    const int kOrder[] = {128, 96, 64, 48, 32, 16};
    const JVal* icons = root.get(L"icons");
    if (icons && icons->kind == JVal::Obj) {
        for (int sz : kOrder) {
            wchar_t key[16] = {};
            swprintf(key, 16, L"%d", sz);
            const JVal* v = icons->get(key);
            if (v && v->kind == JVal::Str && !v->s.empty()) return v->s;
        }
        if (!icons->obj.empty() && icons->obj.front().second.kind == JVal::Str) {
            return icons->obj.front().second.s;
        }
    }
    const JVal* action = root.get(L"action");
    if (!action) action = root.get(L"browser_action");
    if (action && action->kind == JVal::Obj) {
        const JVal* di = action->get(L"default_icon");
        if (di && di->kind == JVal::Str && !di->s.empty()) return di->s;
        if (di && di->kind == JVal::Obj) {
            for (int sz : kOrder) {
                wchar_t key[16] = {};
                swprintf(key, 16, L"%d", sz);
                const JVal* v = di->get(key);
                if (v && v->kind == JVal::Str && !v->s.empty()) return v->s;
            }
        }
    }
    return std::wstring();
}

uint32_t ReadLe32(const unsigned char* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

bool DownloadUrlWinHttp(const std::wstring& url,
                        const std::wstring& user_agent,
                        const std::wstring& out_path,
                        DWORD* out_status,
                        std::wstring* out_error) {
    if (out_status) *out_status = 0;
    URL_COMPONENTS uc{};
    uc.dwStructSize = sizeof(uc);
    wchar_t host[256] = {};
    wchar_t path[2048] = {};
    wchar_t extra[2048] = {};
    uc.lpszHostName = host;
    uc.dwHostNameLength = 256;
    uc.lpszUrlPath = path;
    uc.dwUrlPathLength = 2048;
    uc.lpszExtraInfo = extra;
    uc.dwExtraInfoLength = 2048;
    if (!WinHttpCrackUrl(url.c_str(), (DWORD)url.size(), 0, &uc)) {
        if (out_error) *out_error = L"Invalid Chrome Web Store download URL";
        return false;
    }
    std::wstring req_path = std::wstring(path, uc.dwUrlPathLength) + std::wstring(extra, uc.dwExtraInfoLength);

#ifdef WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY
    DWORD access_type = WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY;
#else
    DWORD access_type = WINHTTP_ACCESS_TYPE_DEFAULT_PROXY;
#endif
    HINTERNET sess = WinHttpOpen(user_agent.c_str(),
                                 access_type,
                                 WINHTTP_NO_PROXY_NAME,
                                 WINHTTP_NO_PROXY_BYPASS, 0);
    if (!sess) {
        if (out_error) *out_error = L"Could not initialize WinHTTP";
        return false;
    }
    WinHttpSetTimeouts(sess, 10000, 15000, 15000, 60000);
#ifdef WINHTTP_OPTION_REDIRECT_POLICY
    DWORD redir = WINHTTP_OPTION_REDIRECT_POLICY_ALWAYS;
    WinHttpSetOption(sess, WINHTTP_OPTION_REDIRECT_POLICY, &redir, sizeof(redir));
#endif

    HINTERNET conn = WinHttpConnect(sess, host, uc.nPort, 0);
    if (!conn) {
        WinHttpCloseHandle(sess);
        if (out_error) *out_error = L"Could not connect to Chrome Web Store";
        return false;
    }

    DWORD flags = (uc.nScheme == INTERNET_SCHEME_HTTPS) ? WINHTTP_FLAG_SECURE : 0;
    HINTERNET req = WinHttpOpenRequest(conn, L"GET", req_path.c_str(), nullptr,
                                       WINHTTP_NO_REFERER,
                                       WINHTTP_DEFAULT_ACCEPT_TYPES,
                                       flags);
    if (!req) {
        WinHttpCloseHandle(conn);
        WinHttpCloseHandle(sess);
        if (out_error) *out_error = L"Could not create download request";
        return false;
    }

    BOOL ok = WinHttpSendRequest(req, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
              WinHttpReceiveResponse(req, nullptr);
    if (!ok) {
        DWORD err = GetLastError();
        WinHttpCloseHandle(req);
        WinHttpCloseHandle(conn);
        WinHttpCloseHandle(sess);
        if (out_error) *out_error = L"Network request failed (error " + std::to_wstring(err) + L")";
        return false;
    }

    DWORD status = 0, slen = sizeof(status);
    WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                        WINHTTP_HEADER_NAME_BY_INDEX, &status, &slen, WINHTTP_NO_HEADER_INDEX);
    if (out_status) *out_status = status;
    if (status != 200) {
        WinHttpCloseHandle(req);
        WinHttpCloseHandle(conn);
        WinHttpCloseHandle(sess);
        if (out_error) {
            if (status == 204 || status == 404) {
                *out_error = L"Extension package unavailable from Chrome Web Store (HTTP " + std::to_wstring(status) + L")";
            } else {
                *out_error = L"Chrome Web Store returned HTTP " + std::to_wstring(status);
            }
        }
        return false;
    }

    HANDLE hf = CreateFileW(out_path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hf == INVALID_HANDLE_VALUE) {
        WinHttpCloseHandle(req);
        WinHttpCloseHandle(conn);
        WinHttpCloseHandle(sess);
        if (out_error) *out_error = L"Could not write extension package file";
        return false;
    }

    const size_t kMaxBytes = 128u * 1024u * 1024u;
    size_t total = 0;
    std::vector<char> buf(65536);
    bool write_ok = true;
    for (;;) {
        DWORD avail = 0;
        if (!WinHttpQueryDataAvailable(req, &avail)) { write_ok = false; break; }
        if (avail == 0) break;
        DWORD want = avail > buf.size() ? (DWORD)buf.size() : avail;
        DWORD got = 0;
        if (!WinHttpReadData(req, buf.data(), want, &got)) { write_ok = false; break; }
        if (got == 0) break;
        if (total + got > kMaxBytes) { write_ok = false; if (out_error) *out_error = L"Extension package exceeds 128 MB limit"; break; }
        DWORD wrote = 0;
        if (!WriteFile(hf, buf.data(), got, &wrote, nullptr) || wrote != got) { write_ok = false; break; }
        total += got;
    }
    CloseHandle(hf);
    WinHttpCloseHandle(req);
    WinHttpCloseHandle(conn);
    WinHttpCloseHandle(sess);

    if (!write_ok || total < 16) {
        DeleteFileW(out_path.c_str());
        if (out_error && out_error->empty()) *out_error = L"Incomplete download from Chrome Web Store";
        return false;
    }
    return true;
}

bool ExtractZipWithTar(const std::wstring& zip_path, const std::wstring& dest_dir, std::wstring* out_error) {
    wchar_t sysdir[MAX_PATH] = {};
    UINT n = GetSystemDirectoryW(sysdir, MAX_PATH);
    std::wstring tar = (n > 0 && n < MAX_PATH) ? (std::wstring(sysdir, n) + L"\\tar.exe") : L"tar.exe";
    std::wstring cmd = L"\"" + tar + L"\" -xf \"" + zip_path + L"\" -C \"" + dest_dir + L"\"";
    std::vector<wchar_t> cmdbuf(cmd.begin(), cmd.end());
    cmdbuf.push_back(L'\0');

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(nullptr, cmdbuf.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        if (out_error) *out_error = L"Could not launch Windows tar.exe to unpack extension";
        return false;
    }
    WaitForSingleObject(pi.hProcess, 60000);
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    if (code != 0) {
        if (out_error) *out_error = L"Failed to extract extension archive (tar exit " + std::to_wstring(code) + L")";
        return false;
    }
    return true;
}

} // namespace

std::wstring ExtractChromeExtId(const std::wstring& input) {
    std::wstring s = Trim(input);
    if (s.empty()) return std::wstring();
    if (IsValidCwsId(s)) return ToLowerAscii(s);

    // Strip query string / hash.
    size_t qpos = s.find_first_of(L"?#");
    if (qpos != std::wstring::npos) s.resize(qpos);
    while (!s.empty() && s.back() == L'/') s.pop_back();

    // Check URL last path segment (works for both chromewebstore.google.com/detail/<slug>/<id>
    // and chrome.google.com/webstore/detail/<slug>/<id> and /detail/<id>).
    size_t slash = s.rfind(L'/');
    if (slash != std::wstring::npos && slash + 1 < s.size()) {
        std::wstring tail = s.substr(slash + 1);
        if (IsValidCwsId(tail)) return ToLowerAscii(tail);
    }

    // Fallback: scan for a standalone 32-char a-p token after "/detail/".
    std::wstring low = ToLowerAscii(s);
    size_t det = low.find(L"/detail/");
    if (det != std::wstring::npos) {
        size_t pos = det + 8;
        while (pos < low.size()) {
            size_t next = low.find(L'/', pos);
            std::wstring seg = (next == std::wstring::npos) ? low.substr(pos) : low.substr(pos, next - pos);
            if (IsValidCwsId(seg)) return seg;
            if (next == std::wstring::npos) break;
            pos = next + 1;
        }
    }
    return std::wstring();
}

bool IsChromeWebStoreUrl(const std::wstring& url) {
    std::wstring host = ToLowerAscii(ExtractHost(url));
    if (host == L"chromewebstore.google.com") return true;
    if (host == L"chrome.google.com") {
        std::wstring low = ToLowerAscii(url);
        return low.find(L"/webstore/") != std::wstring::npos;
    }
    return false;
}

bool ReadChromeExtMeta(const std::wstring& folder, ChromeExtMeta* out) {
    if (!out) return false;
    out->folder = folder;
    std::string raw;
    if (!ReadFileUtf8(JoinPath(folder, L"manifest.json"), &raw)) return false;

    JVal root;
    JParser parser(raw);
    if (!parser.parse(&root) || root.kind != JVal::Obj) return false;

    std::wstring def_loc;
    if (const JVal* dl = root.get(L"default_locale")) def_loc = dl->str();
    JVal messages;
    bool has_msgs = LoadLocaleMessages(folder, def_loc, &messages);
    const JVal* msg_ptr = has_msgs ? &messages : nullptr;

    if (const JVal* nm = root.get(L"name")) out->name = ResolveMsg(nm->str(), msg_ptr);
    if (const JVal* vr = root.get(L"version")) out->version = vr->str();
    if (const JVal* ds = root.get(L"description")) out->description = ResolveMsg(ds->str(), msg_ptr);

    // Popup path (MV3 action / MV2 browser_action / page_action).
    out->popup_path.clear();
    const wchar_t* action_keys[] = {L"action", L"browser_action", L"page_action"};
    for (const wchar_t* ak : action_keys) {
        if (const JVal* act = root.get(ak)) {
            if (const JVal* dp = act->get(L"default_popup")) {
                std::wstring rp = NormalizeRelPath(dp->str());
                if (!rp.empty()) { out->popup_path = rp; break; }
            }
        }
    }

    // Options page path (MV2/MV3).
    out->options_path.clear();
    if (const JVal* oui = root.get(L"options_ui")) {
        if (const JVal* pg = oui->get(L"page")) out->options_path = NormalizeRelPath(pg->str());
    }
    if (out->options_path.empty()) {
        if (const JVal* op = root.get(L"options_page")) out->options_path = NormalizeRelPath(op->str());
    }

    // Best icon as inline base64 data URI (<= 128 KB).
    out->icon_data_uri.clear();
    std::wstring icon_rel = PickIconPath(root);
    if (!icon_rel.empty()) {
        std::wstring win_rel = NormalizeRelPath(icon_rel);
        for (auto& c : win_rel) if (c == L'/') c = L'\\';
        std::string icon_bytes;
        if (ReadFileUtf8(JoinPath(folder, win_rel), &icon_bytes) && !icon_bytes.empty() && icon_bytes.size() <= 131072) {
            out->icon_data_uri = L"data:" + MimeFromPath(win_rel) + L";base64," + Utf8ToWide(Base64EncodeBytes(icon_bytes));
        }
    }

    // Permissions and host permissions (MV2/MV3) for "View web permissions".
    out->permissions.clear();
    out->host_permissions.clear();
    if (const JVal* perms = root.get(L"permissions")) {
        if (perms->kind == JVal::Arr) {
            for (const auto& it : perms->arr) {
                if (it.kind != JVal::Str || it.s.empty()) continue;
                if (it.s.find(L"://") != std::wstring::npos || it.s == L"<all_urls>") {
                    out->host_permissions.push_back(it.s);
                } else {
                    out->permissions.push_back(it.s);
                }
            }
        }
    }
    if (const JVal* hperms = root.get(L"host_permissions")) {
        if (hperms->kind == JVal::Arr) {
            for (const auto& it : hperms->arr) {
                if (it.kind == JVal::Str && !it.s.empty()) out->host_permissions.push_back(it.s);
            }
        }
    }

    return true;
}

bool DownloadCwsCrx(const std::wstring& ext_id,
                    const std::wstring& prod_version,
                    const std::wstring& crx_path,
                    std::wstring* out_error) {
    if (!IsValidCwsId(ext_id)) {
        if (out_error) *out_error = L"Invalid Chrome Web Store extension ID";
        return false;
    }

    std::wstring ver = Trim(prod_version);
    // Keep only digits and dots (WebView2 BrowserVersionString can have suffixes).
    std::wstring clean_ver;
    for (wchar_t c : ver) {
        if ((c >= L'0' && c <= L'9') || c == L'.') clean_ver.push_back(c);
        else break;
    }
    if (clean_ver.empty()) clean_ver = L"134.0.0.0";
    std::wstring major = clean_ver;
    size_t dot = major.find(L'.');
    if (dot != std::wstring::npos) major.resize(dot);
    if (major.empty()) major = L"134";

    std::wstring ua = L"Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/" +
                      major + L".0.0.0 Safari/537.36 Edg/" + major + L".0.0.0";

    std::wstring versions[2] = {clean_ver, L"134.0.0.0"};
    int tries = (clean_ver == L"134.0.0.0") ? 1 : 2;
    for (int i = 0; i < tries; ++i) {
        std::wstring url = L"https://clients2.google.com/service/update2/crx?response=redirect&prodversion=" +
                           versions[i] +
                           L"&acceptformat=crx2,crx3&x=id%3D" + ext_id +
                           L"%26installsource%3Dondemand%26uc";
        DWORD status = 0;
        std::wstring err;
        if (DownloadUrlWinHttp(url, ua, crx_path, &status, &err)) {
            return true;
        }
        if (out_error) *out_error = err;
        // Retry with fallback prodversion only on 204/404.
        if (status != 204 && status != 404) break;
    }
    return false;
}

bool UnpackCrxOrZip(const std::wstring& archive_path,
                    const std::wstring& dest_dir,
                    std::wstring* out_ext_dir,
                    std::wstring* out_error) {
    HANDLE hf = CreateFileW(archive_path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hf == INVALID_HANDLE_VALUE) {
        if (out_error) *out_error = L"Could not open extension archive";
        return false;
    }
    LARGE_INTEGER fsz{};
    if (!GetFileSizeEx(hf, &fsz) || fsz.QuadPart < 16 || fsz.QuadPart > 128LL * 1024 * 1024) {
        CloseHandle(hf);
        if (out_error) *out_error = L"Extension archive is empty or too large";
        return false;
    }

    unsigned char hdr[16] = {};
    DWORD hgot = 0;
    if (!ReadFile(hf, hdr, 16, &hgot, nullptr) || hgot < 16) {
        CloseHandle(hf);
        if (out_error) *out_error = L"Could not read extension archive header";
        return false;
    }

    LARGE_INTEGER zip_offset{};
    if (memcmp(hdr, "Cr24", 4) == 0) {
        uint32_t ver = ReadLe32(hdr + 4);
        if (ver == 3) {
            uint32_t hdr_len = ReadLe32(hdr + 8);
            zip_offset.QuadPart = 12LL + (LONGLONG)hdr_len;
        } else if (ver == 2) {
            uint32_t pub_len = ReadLe32(hdr + 8);
            uint32_t sig_len = ReadLe32(hdr + 12);
            zip_offset.QuadPart = 16LL + (LONGLONG)pub_len + (LONGLONG)sig_len;
        } else {
            CloseHandle(hf);
            if (out_error) *out_error = L"Unsupported CRX format version (" + std::to_wstring(ver) + L")";
            return false;
        }
    } else if (hdr[0] == 'P' && hdr[1] == 'K') {
        zip_offset.QuadPart = 0;
    } else {
        CloseHandle(hf);
        if (out_error) *out_error = L"Downloaded file is not a valid CRX or ZIP extension package";
        return false;
    }

    if (zip_offset.QuadPart >= fsz.QuadPart - 4) {
        CloseHandle(hf);
        if (out_error) *out_error = L"Corrupted CRX header";
        return false;
    }

    if (!SetFilePointerEx(hf, zip_offset, nullptr, FILE_BEGIN)) {
        CloseHandle(hf);
        if (out_error) *out_error = L"Could not seek to ZIP payload inside CRX";
        return false;
    }

    std::wstring zip_path = dest_dir + L".zip";
    DeleteFileW(zip_path.c_str());
    HANDLE ho = CreateFileW(zip_path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (ho == INVALID_HANDLE_VALUE) {
        CloseHandle(hf);
        if (out_error) *out_error = L"Could not create temporary ZIP file";
        return false;
    }

    std::vector<char> buf(65536);
    bool copy_ok = true;
    for (;;) {
        DWORD got = 0;
        if (!ReadFile(hf, buf.data(), (DWORD)buf.size(), &got, nullptr)) { copy_ok = false; break; }
        if (got == 0) break;
        DWORD wrote = 0;
        if (!WriteFile(ho, buf.data(), got, &wrote, nullptr) || wrote != got) { copy_ok = false; break; }
    }
    CloseHandle(ho);
    CloseHandle(hf);
    if (!copy_ok) {
        DeleteFileW(zip_path.c_str());
        if (out_error) *out_error = L"Failed writing temporary ZIP payload";
        return false;
    }

    // Prepare clean destination folder.
    DeleteDirRecursive(dest_dir);
    EnsureDirChain(dest_dir);

    bool ok = ExtractZipWithTar(zip_path, dest_dir, out_error);
    DeleteFileW(zip_path.c_str());
    if (!ok) {
        DeleteDirRecursive(dest_dir);
        return false;
    }

    // Locate manifest.json (root or one nested subfolder).
    std::wstring ext_dir = dest_dir;
    if (!FileExists(JoinPath(ext_dir, L"manifest.json"))) {
        std::wstring found;
        WIN32_FIND_DATAW fd{};
        HANDLE h = FindFirstFileW(JoinPath(dest_dir, L"*").c_str(), &fd);
        if (h != INVALID_HANDLE_VALUE) {
            do {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
                if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
                std::wstring cand = JoinPath(dest_dir, fd.cFileName);
                if (FileExists(JoinPath(cand, L"manifest.json"))) { found = cand; break; }
            } while (FindNextFileW(h, &fd));
            FindClose(h);
        }
        if (found.empty()) {
            DeleteDirRecursive(dest_dir);
            if (out_error) *out_error = L"Archive does not contain a manifest.json";
            return false;
        }
        ext_dir = found;
    }

    // Remove CRX _metadata folder so Chromium loads the unpacked folder cleanly.
    std::wstring meta_dir = JoinPath(ext_dir, L"_metadata");
    if (DirExists(meta_dir)) DeleteDirRecursive(meta_dir);

    if (out_ext_dir) *out_ext_dir = ext_dir;
    return true;
}

bool DeleteDirRecursive(const std::wstring& dir) {
    if (dir.empty() || !DirExists(dir)) return false;
    WIN32_FIND_DATAW fd{};
    HANDLE h = FindFirstFileW(JoinPath(dir, L"*").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
            std::wstring full = JoinPath(dir, fd.cFileName);
            DWORD attrs = fd.dwFileAttributes;
            if (attrs & FILE_ATTRIBUTE_READONLY) {
                SetFileAttributesW(full.c_str(), attrs & ~FILE_ATTRIBUTE_READONLY);
            }
            if (attrs & FILE_ATTRIBUTE_DIRECTORY) {
                DeleteDirRecursive(full);
            } else {
                DeleteFileW(full.c_str());
            }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    return RemoveDirectoryW(dir.c_str()) != FALSE;
}

bool IsPathInsideDir(const std::wstring& path, const std::wstring& parent_dir) {
    if (path.empty() || parent_dir.empty()) return false;
    std::wstring a = ToLowerAscii(path);
    std::wstring b = ToLowerAscii(parent_dir);
    for (auto& c : a) if (c == L'/') c = L'\\';
    for (auto& c : b) if (c == L'/') c = L'\\';
    while (!b.empty() && b.back() == L'\\') b.pop_back();
    if (a.size() <= b.size() + 1) return false;
    return a.compare(0, b.size(), b) == 0 && a[b.size()] == L'\\';
}

std::wstring BrowseForExtFolder(void* hwnd_ptr) {
    HWND hwnd = reinterpret_cast<HWND>(hwnd_ptr);
    wchar_t display[MAX_PATH] = {};
    BROWSEINFOW bi{};
    bi.hwndOwner = hwnd;
    bi.pszDisplayName = display;
    bi.lpszTitle = L"Select an unpacked Chrome extension folder (containing manifest.json)";
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE | BIF_NONEWFOLDERBUTTON;
    PIDLIST_ABSOLUTE pidl = SHBrowseForFolderW(&bi);
    if (!pidl) return std::wstring();
    wchar_t path[MAX_PATH * 2] = {};
    std::wstring out;
    if (SHGetPathFromIDListW(pidl, path)) out = path;
    CoTaskMemFree(pidl);
    return out;
}

std::wstring BrowseForExtPackage(void* hwnd_ptr) {
    HWND hwnd = reinterpret_cast<HWND>(hwnd_ptr);
    wchar_t file[MAX_PATH * 2] = {};
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFilter = L"Chrome Extension Packages (*.crx;*.zip)\0*.crx;*.zip\0CRX Files (*.crx)\0*.crx\0ZIP Files (*.zip)\0*.zip\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH * 2;
    ofn.lpstrTitle = L"Select a Chrome extension package (.crx or .zip)";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (GetOpenFileNameW(&ofn)) return std::wstring(file);
    return std::wstring();
}

std::wstring BrowseForImageFile(void* hwnd_ptr) {
    HWND hwnd = reinterpret_cast<HWND>(hwnd_ptr);
    wchar_t file[MAX_PATH * 2] = {};
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFilter = L"Images (*.jpg;*.jpeg;*.png;*.webp;*.bmp;*.gif)\0*.jpg;*.jpeg;*.png;*.webp;*.bmp;*.gif\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH * 2;
    ofn.lpstrTitle = L"Choose a background picture";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (GetOpenFileNameW(&ofn)) return std::wstring(file);
    return std::wstring();
}

std::wstring BrowseForImageFolder(void* hwnd_ptr) {
    HWND hwnd = reinterpret_cast<HWND>(hwnd_ptr);
    wchar_t display[MAX_PATH] = {};
    BROWSEINFOW bi{};
    bi.hwndOwner = hwnd;
    bi.pszDisplayName = display;
    bi.lpszTitle = L"Choose a picture album folder for the slideshow";
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE | BIF_NONEWFOLDERBUTTON;
    PIDLIST_ABSOLUTE pidl = SHBrowseForFolderW(&bi);
    if (!pidl) return std::wstring();
    wchar_t path[MAX_PATH * 2] = {};
    std::wstring out;
    if (SHGetPathFromIDListW(pidl, path)) out = path;
    CoTaskMemFree(pidl);
    return out;
}

} // namespace lb
