#include "util.h"

#include <psapi.h>

#include <cwctype>
#include <cstdio>

namespace lb {

namespace {

bool IsAsciiUnreserved(unsigned char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
           c == '-' || c == '_' || c == '.' || c == '~';
}

bool IsDrivePath(const std::wstring& s) {
    return s.size() >= 3 && iswalpha(s[0]) && s[1] == L':' && (s[2] == L'\\' || s[2] == L'/');
}

std::wstring PercentEncodePath(const std::wstring& path) {
    std::string utf8 = WideToUtf8(path);
    std::wstring out;
    out.reserve(utf8.size() + 16);
    static const wchar_t* hex = L"0123456789ABCDEF";
    for (unsigned char c : utf8) {
        if (IsAsciiUnreserved(c) || c == '/' || c == ':') {
            out.push_back(static_cast<wchar_t>(c));
        } else {
            out.push_back(L'%');
            out.push_back(hex[(c >> 4) & 0xF]);
            out.push_back(hex[c & 0xF]);
        }
    }
    return out;
}

bool IsHostLike(const std::wstring& s, bool* use_http) {
    if (s.empty()) return false;
    for (wchar_t c : s) {
        if (iswspace(c)) return false;
    }
    size_t cut = s.find_first_of(L"/?#");
    std::wstring authority = s.substr(0, cut);
    if (authority.empty()) return false;
    if (authority.find(L'@') != std::wstring::npos) return false;

    std::wstring host;
    if (authority[0] == L'[') {
        size_t end = authority.find(L']');
        if (end == std::wstring::npos) return false;
        host = authority.substr(1, end - 1);
        if (host.find(L':') == std::wstring::npos) return false;
        *use_http = true;
        return true;
    }

    size_t colon = authority.rfind(L':');
    if (colon != std::wstring::npos) {
        if (authority.find(L':') != colon) return false; // bare IPv6 needs brackets
        std::wstring port = authority.substr(colon + 1);
        if (port.empty() || port.size() > 5) return false;
        for (wchar_t c : port) {
            if (!iswdigit(c)) return false;
        }
        host = authority.substr(0, colon);
    } else {
        host = authority;
    }
    host = ToLowerAscii(host);
    if (!host.empty() && host.back() == L'.') host.pop_back();
    if (host.empty() || host.size() > 253) return false;

    std::wstring lower_auth = ToLowerAscii(authority);
    if (lower_auth == L"localhost" || StartsWithI(lower_auth, L"localhost:")) {
        *use_http = true;
        return true;
    }
    if (lower_auth == L"127.0.0.1" || StartsWithI(lower_auth, L"127.0.0.1:")) {
        *use_http = true;
        return true;
    }

    if (host.find(L'.') == std::wstring::npos) return false;
    if (host.front() == L'.' || host.find(L"..") != std::wstring::npos) return false;
    for (wchar_t c : host) {
        if (!(iswalnum(c) || c == L'-' || c == L'.' || c == L'_' || c >= 0x80)) return false;
    }

    bool all_digit_dots = true;
    int dots = 0;
    for (wchar_t c : host) {
        if (c == L'.') {
            ++dots;
        } else if (!iswdigit(c)) {
            all_digit_dots = false;
        }
    }
    if (all_digit_dots) {
        if (dots != 3) return false; // e.g. "3.14" is a search, not a host
        *use_http = true;
        return true;
    }

    size_t lastdot = host.rfind(L'.');
    std::wstring tld = host.substr(lastdot + 1);
    if (tld.size() < 2) return false;
    bool bc = false;
    for (wchar_t c : tld) {
        if (!iswalpha(c)) {
            bc = true;
            break;
        }
    }
    if (bc && !StartsWithI(tld, L"xn--")) return false;
    *use_http = false;
    return true;
}

std::wstring PercentEncodeQuery(const std::wstring& text) {
    std::string utf8 = WideToUtf8(text);
    std::wstring out;
    out.reserve(utf8.size() * 3);
    static const wchar_t* hex = L"0123456789ABCDEF";
    for (unsigned char c : utf8) {
        if (IsAsciiUnreserved(c)) {
            out.push_back(static_cast<wchar_t>(c));
        } else {
            out.push_back(L'%');
            out.push_back(hex[(c >> 4) & 0xF]);
            out.push_back(hex[c & 0xF]);
        }
    }
    return out;
}

} // namespace

const std::vector<SearchEngine>& SearchEngines() {
    static const std::vector<SearchEngine> engines = {
        {L"ddg_lite", L"DuckDuckGo Lite", L"https://lite.duckduckgo.com/lite/?q=",
         L"https://lite.duckduckgo.com/lite/"},
        {L"ddg_html", L"DuckDuckGo HTML", L"https://html.duckduckgo.com/html/?q=",
         L"https://html.duckduckgo.com/html/"},
        {L"bing", L"Bing", L"https://www.bing.com/search?q=", L"https://www.bing.com/search"},
        {L"google", L"Google", L"https://www.google.com/search?q=", L"https://www.google.com/search"},
    };
    return engines;
}

const SearchEngine& FindSearchEngine(const std::wstring& id) {
    for (const auto& e : SearchEngines()) {
        if (e.id == id) return e;
    }
    return SearchEngines().front();
}

std::wstring Utf8ToWide(const std::string& s) {
    if (s.empty()) return std::wstring();
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
    if (n <= 0) return std::wstring();
    std::wstring out(static_cast<size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), &out[0], n);
    return out;
}

std::string WideToUtf8(const std::wstring& s) {
    if (s.empty()) return std::string();
    int n = WideCharToMultiByte(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0, nullptr, nullptr);
    if (n <= 0) return std::string();
    std::string out(static_cast<size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), &out[0], n, nullptr, nullptr);
    return out;
}

std::wstring Trim(const std::wstring& s) {
    size_t a = 0;
    size_t b = s.size();
    while (a < b && iswspace(s[a])) ++a;
    while (b > a && iswspace(s[b - 1])) --b;
    return s.substr(a, b - a);
}

std::wstring ToLowerAscii(std::wstring s) {
    for (auto& c : s) {
        if (c >= L'A' && c <= L'Z') c = static_cast<wchar_t>(c - L'A' + L'a');
    }
    return s;
}

bool IEquals(const std::wstring& a, const std::wstring& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        wchar_t x = a[i];
        wchar_t y = b[i];
        if (x >= L'A' && x <= L'Z') x = static_cast<wchar_t>(x - L'A' + L'a');
        if (y >= L'A' && y <= L'Z') y = static_cast<wchar_t>(y - L'A' + L'a');
        if (x != y) return false;
    }
    return true;
}

bool StartsWithI(const std::wstring& s, const std::wstring& prefix) {
    if (s.size() < prefix.size()) return false;
    return IEquals(s.substr(0, prefix.size()), prefix);
}

bool EndsWithI(const std::wstring& s, const std::wstring& suffix) {
    if (s.size() < suffix.size()) return false;
    return IEquals(s.substr(s.size() - suffix.size()), suffix);
}

std::string HtmlEscape(const std::wstring& text) {
    std::string in = WideToUtf8(text);
    std::string out;
    out.reserve(in.size() + 16);
    for (char c : in) {
        switch (c) {
        case '&': out += "&amp;"; break;
        case '<': out += "&lt;"; break;
        case '>': out += "&gt;"; break;
        case '"': out += "&quot;"; break;
        case '\'': out += "&#39;"; break;
        default: out.push_back(c); break;
        }
    }
    return out;
}

std::wstring UrlEncode(const std::wstring& text) {
    return PercentEncodeQuery(text);
}

std::wstring SchemeOf(const std::wstring& url) {
    size_t sep = url.find(L"://");
    if (sep != std::wstring::npos) return ToLowerAscii(url.substr(0, sep));
    size_t colon = url.find(L':');
    if (colon != std::wstring::npos) return ToLowerAscii(url.substr(0, colon));
    return std::wstring();
}

bool IsHttpUrl(const std::wstring& url) {
    std::wstring s = SchemeOf(url);
    return s == L"http" || s == L"https";
}

bool IsWebUrl(const std::wstring& url) {
    return IsHttpUrl(url);
}

bool IsNavigableUrl(const std::wstring& url) {
    std::wstring s = SchemeOf(url);
    if (s == L"http" || s == L"https" || s == L"file") return true;
    if (s == L"about" && IEquals(url, L"about:blank")) return true;
    return false;
}

std::wstring ExtractHost(const std::wstring& url) {
    size_t sep = url.find(L"://");
    if (sep == std::wstring::npos) return std::wstring();
    std::wstring rest = url.substr(sep + 3);
    size_t cut = rest.find_first_of(L"/?#");
    std::wstring authority = rest.substr(0, cut);
    size_t at = authority.rfind(L'@');
    if (at != std::wstring::npos) authority = authority.substr(at + 1);
    std::wstring host;
    if (!authority.empty() && authority[0] == L'[') {
        size_t end = authority.find(L']');
        if (end != std::wstring::npos) host = authority.substr(1, end - 1);
    } else {
        size_t colon = authority.rfind(L':');
        if (colon != std::wstring::npos) {
            bool digits = true;
            for (size_t i = colon + 1; i < authority.size(); ++i) {
                if (!iswdigit(authority[i])) {
                    digits = false;
                    break;
                }
            }
            host = digits ? authority.substr(0, colon) : authority;
        } else {
            host = authority;
        }
    }
    host = ToLowerAscii(host);
    while (!host.empty() && host.back() == L'.') host.pop_back();
    return host;
}

std::wstring HostLabel(const std::wstring& url) {
    std::wstring h = ExtractHost(url);
    if (StartsWithI(h, L"www.")) h = h.substr(4);
    return h;
}

std::wstring FileUrlFromPath(const std::wstring& path) {
    std::wstring p = path;
    for (auto& c : p) {
        if (c == L'\\') c = L'/';
    }
    if (p.rfind(L"//", 0) == 0) {
        std::wstring rest = p.substr(2);
        size_t slash = rest.find(L'/');
        std::wstring server = slash == std::wstring::npos ? rest : rest.substr(0, slash);
        std::wstring tail = slash == std::wstring::npos ? L"" : rest.substr(slash);
        return L"file://" + server + PercentEncodePath(tail);
    }
    if (p.empty()) return L"file:///";
    if (p[0] != L'/') p.insert(p.begin(), L'/');
    return L"file://" + PercentEncodePath(p);
}

std::wstring SearchUrl(const SearchEngine& engine, const std::wstring& query) {
    return engine.search_prefix + UrlEncode(query);
}

std::wstring NormalizeInput(const std::wstring& raw, const SearchEngine& engine) {
    std::wstring s = Trim(raw);
    if (s.empty()) return std::wstring();

    if (IEquals(s, L"litebrowser://home") || IEquals(s, L"lite://home") ||
        IEquals(s, L"litebrowser://") || IEquals(s, L"about:home")) {
        return std::wstring();
    }

    if (s[0] == L'?') {
        std::wstring q = Trim(s.substr(1));
        if (q.empty()) return std::wstring();
        return SearchUrl(engine, q);
    }

    size_t sep = s.find(L"://");
    if (sep != std::wstring::npos) {
        std::wstring scheme = ToLowerAscii(s.substr(0, sep));
        if (scheme == L"http" || scheme == L"https" || scheme == L"file") return s;
        if (scheme == L"about" && IEquals(s, L"about:blank")) return L"about:blank";
        return SearchUrl(engine, s);
    }
    if (IEquals(s, L"about:blank")) return L"about:blank";

    if (IsDrivePath(s)) return FileUrlFromPath(s);
    if (s.size() >= 2 && s[0] == L'\\' && s[1] == L'\\') return FileUrlFromPath(s);

    bool use_http = false;
    if (IsHostLike(s, &use_http)) {
        return (use_http ? L"http://" : L"https://") + s;
    }
    return SearchUrl(engine, s);
}

bool ReadFileUtf8(const std::wstring& path, std::string* out) {
    if (!out) return false;
    out->clear();
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(h, &size) || size.QuadPart < 0 || size.QuadPart > 8 * 1024 * 1024) {
        CloseHandle(h);
        return false;
    }
    std::string data(static_cast<size_t>(size.QuadPart), '\0');
    size_t done = 0;
    while (done < data.size()) {
        DWORD got = 0;
        if (!ReadFile(h, &data[done], static_cast<DWORD>(data.size() - done), &got, nullptr) || got == 0) break;
        done += got;
    }
    CloseHandle(h);
    data.resize(done);
    *out = std::move(data);
    return true;
}

bool WriteFileUtf8Atomic(const std::wstring& path, const std::string& data) {
    std::wstring tmp = path + L".tmp";
    HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    size_t done = 0;
    bool ok = true;
    while (done < data.size()) {
        DWORD wrote = 0;
        DWORD chunk = static_cast<DWORD>((data.size() - done) > 0x100000 ? 0x100000 : (data.size() - done));
        if (!WriteFile(h, data.data() + done, chunk, &wrote, nullptr) || wrote == 0) {
            ok = false;
            break;
        }
        done += wrote;
    }
    FlushFileBuffers(h);
    CloseHandle(h);
    if (!ok) {
        DeleteFileW(tmp.c_str());
        return false;
    }
    if (!MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(tmp.c_str());
        return false;
    }
    return true;
}

bool FileExists(const std::wstring& path) {
    DWORD a = GetFileAttributesW(path.c_str());
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

std::wstring AppDataDir() {
    wchar_t buf[MAX_PATH * 2] = {};
    DWORD n = GetEnvironmentVariableW(L"APPDATA", buf, static_cast<DWORD>(std::size(buf)));
    std::wstring base;
    if (n > 0 && n < std::size(buf)) {
        base.assign(buf, n);
    } else {
        base = ExeDir();
    }
    std::wstring dir = JoinPath(base, L"LiteBrowser");
    CreateDirectoryW(dir.c_str(), nullptr);
    return dir;
}

std::wstring ExeDir() {
    std::wstring buf(MAX_PATH, L'\0');
    for (;;) {
        DWORD n = GetModuleFileNameW(nullptr, &buf[0], static_cast<DWORD>(buf.size()));
        if (n == 0) return L".";
        if (n < buf.size() - 1 || buf.size() >= 32768) {
            buf.resize(n);
            break;
        }
        buf.resize(buf.size() * 2);
    }
    size_t pos = buf.find_last_of(L"\\/");
    if (pos == std::wstring::npos) return L".";
    return buf.substr(0, pos);
}

std::wstring JoinPath(const std::wstring& a, const std::wstring& b) {
    if (a.empty()) return b;
    if (b.empty()) return a;
    wchar_t last = a.back();
    if (last == L'\\' || last == L'/') return a + b;
    return a + L"\\" + b;
}

std::wstring FormatMb(size_t bytes) {
    double mb = static_cast<double>(bytes) / (1024.0 * 1024.0);
    wchar_t buf[64] = {};
    swprintf(buf, std::size(buf), L"%.1f", mb);
    return buf;
}

std::wstring TruncateText(const std::wstring& s, size_t max_chars) {
    if (s.size() <= max_chars) return s;
    if (max_chars <= 1) return s.substr(0, max_chars);
    return s.substr(0, max_chars - 1) + L"\x2026";
}

std::wstring EscapeMenuLabel(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size() + 8);
    for (wchar_t c : s) {
        if (c == L'\t' || c == L'\r' || c == L'\n') c = L' ';
        if (c == L'&') out.push_back(L'&');
        out.push_back(c);
    }
    return out;
}

std::wstring SanitizeLine(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    bool prev_space = false;
    for (wchar_t c : s) {
        if (c == L'\t' || c == L'\r' || c == L'\n' || c == 0) c = L' ';
        if (c == L' ') {
            if (prev_space) continue;
            prev_space = true;
        } else {
            prev_space = false;
        }
        out.push_back(c);
    }
    return Trim(out);
}

std::wstring FormatCount(unsigned long long n) {
    wchar_t raw[32] = {};
    swprintf(raw, std::size(raw), L"%llu", n);
    std::wstring digits = raw;
    std::wstring out;
    size_t first = digits.size() % 3;
    if (first == 0) first = 3;
    for (size_t i = 0; i < digits.size(); ++i) {
        if (i > 0 && (i - first) % 3 == 0) out.push_back(L',');
        out.push_back(digits[i]);
    }
    return out;
}

size_t PrivateWorkingSetBytes() {
    // QueryWorkingSet needs a buffer sized for every resident page. Grow a
    // reusable buffer lazily; a capped 96 MB process needs roughly 200 KB.
    static std::vector<BYTE> buffer;
    DWORD cap = 192 * 1024;
    for (int attempt = 0; attempt < 8; ++attempt) {
        if (buffer.size() < cap) buffer.resize(cap);
        if (QueryWorkingSet(GetCurrentProcess(), buffer.data(), cap)) {
            const auto* info = reinterpret_cast<const PSAPI_WORKING_SET_INFORMATION*>(buffer.data());
            size_t private_pages = 0;
            size_t total_pages = static_cast<size_t>(info->NumberOfEntries);
            for (size_t i = 0; i < total_pages; ++i) {
                if (!info->WorkingSetInfo[i].Shared) ++private_pages;
            }
            return private_pages * 4096;
        }
        if (GetLastError() != ERROR_BAD_LENGTH) break;
        const auto* info = reinterpret_cast<const PSAPI_WORKING_SET_INFORMATION*>(buffer.data());
        size_t needed = sizeof(PSAPI_WORKING_SET_INFORMATION) +
                        static_cast<size_t>(info->NumberOfEntries) * sizeof(PSAPI_WORKING_SET_BLOCK) + 4096;
        DWORD next = static_cast<DWORD>(needed > cap * 2 ? needed : cap * 2);
        if (next <= cap) break;
        cap = next;
    }
    return 0;
}

size_t PrivateCommitBytes() {
    PROCESS_MEMORY_COUNTERS_EX pmc{};
    pmc.cb = sizeof(pmc);
    if (!GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmc), sizeof(pmc))) {
        return 0;
    }
    return static_cast<size_t>(pmc.PrivateUsage);
}

size_t WorkingSetBytes() {
    PROCESS_MEMORY_COUNTERS_EX pmc{};
    pmc.cb = sizeof(pmc);
    if (!GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmc), sizeof(pmc))) {
        return 0;
    }
    return static_cast<size_t>(pmc.WorkingSetSize);
}

} // namespace lb
