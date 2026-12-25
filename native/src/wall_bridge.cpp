// wall_bridge.cpp - FFI wrapper over wallscore.dll (Rust background / slideshow engine).
// Mirrors wallscore/src/lib.rs; the fallbacks below are only used when the DLL cannot load.

#include "wall_bridge.h"
#include <vector>
#include <algorithm>

namespace {

const wchar_t* const kBuiltins[] = {L"builtin:aurora", L"builtin:violet", L"builtin:ember", L"builtin:jade", L"builtin:rose"};
const long long kMinInterval = 5, kMaxInterval = 86400;

std::vector<std::wstring> SplitTokens(const std::wstring& list) {
    std::vector<std::wstring> out;
    size_t a = 0;
    while (a <= list.size()) {
        size_t b = list.find(L'|', a);
        std::wstring tok = list.substr(a, b == std::wstring::npos ? std::wstring::npos : b - a);
        size_t s = tok.find_first_not_of(L" \t\r\n"), e = tok.find_last_not_of(L" \t\r\n");
        if (s != std::wstring::npos) out.push_back(tok.substr(s, e - s + 1));
        if (b == std::wstring::npos) break;
        a = b + 1;
    }
    return out;
}

std::wstring JoinTokens(const std::vector<std::wstring>& v) {
    std::wstring out;
    for (size_t i = 0; i < v.size(); ++i) { if (i) out += L'|'; out += v[i]; }
    return out;
}

std::vector<std::wstring> LibraryTokens(const std::wstring& library) {
    std::vector<std::wstring> out;
    for (const wchar_t* id : kBuiltins) out.push_back(id);
    for (const auto& t : SplitTokens(library)) if (std::find(out.begin(), out.end(), t) == out.end()) out.push_back(t);
    return out;
}

// The slideshow plays the chosen folder (album) only; an empty album stays empty (no library fallback).
std::wstring FallbackPlaylist(const std::wstring& slideshow, const std::wstring& /*library*/) {
    return JoinTokens(SplitTokens(slideshow));
}

std::wstring FallbackNormalize(const std::wstring& list) { return JoinTokens(LibraryTokens(list)); }

bool FallbackNext(const std::wstring& cur, const std::wstring& playlist, bool shuffle, unsigned seed, std::wstring* out) {
    std::vector<std::wstring> toks = SplitTokens(playlist);
    const size_t n = toks.size();
    if (!n) return false;
    auto found = std::find(toks.begin(), toks.end(), cur);
    bool has = found != toks.end();
    size_t idx = has ? (size_t)(found - toks.begin()) : n;
    size_t pick = 0;
    if (n > 1) {
        if (shuffle) {
            unsigned s = seed ^ 0x9E3779B9u;
            pick = (idx + 1) % n;
            for (int i = 0; i < 8; ++i) {
                s = s * 1664525u + 1013904223u;
                size_t c = (size_t)(s >> 8) % n;
                if (!has || c != idx) { pick = c; break; }
            }
        } else {
            pick = has ? (idx + 1) % n : 0;
        }
    }
    if (out) *out = toks[pick];
    return true;
}

long long FallbackDelay(const std::wstring& mode, long long interval, long long last, long long now) {
    if (mode != L"slideshow") return -1;
    if (interval < kMinInterval) interval = kMinInterval;
    if (interval > kMaxInterval) interval = kMaxInterval;
    if (last <= 0) return 0;
    long long elapsed = now - last;
    if (elapsed >= interval) return 0;
    return (interval - elapsed) * 1000;
}

std::wstring FallbackFitCss(const std::wstring& fit) {
    if (fit == L"fit") return L"background-size:contain;background-repeat:no-repeat;background-position:center;";
    if (fit == L"stretch") return L"background-size:100% 100%;background-repeat:no-repeat;background-position:center;";
    if (fit == L"tile") return L"background-size:auto;background-repeat:repeat;background-position:left top;";
    if (fit == L"center") return L"background-size:auto;background-repeat:no-repeat;background-position:center;";
    return L"background-size:cover;background-repeat:no-repeat;background-position:center;";
}

// Calls a wallscore function that writes a UTF-16 string into a caller buffer
// (returns chars written, or -(needed+1) when the buffer is too small).
template <typename Fn, typename... Args>
std::wstring CallText(Fn fn, Args... args) {
    std::vector<wchar_t> buf(4096);
    for (int attempt = 0; attempt < 3 && fn; ++attempt) {
        int n = fn(args..., buf.data(), (int)buf.size());
        if (n >= 0) return std::wstring(buf.data(), (size_t)n);
        buf.resize((size_t)(-n) + 1);
    }
    return std::wstring();
}

}  // namespace

WallBridge::~WallBridge() {
    if (mod_) FreeLibrary(mod_);
}

bool WallBridge::load(const std::wstring& dll_path) {
    if (mod_) return true;
    HMODULE m = LoadLibraryW(dll_path.c_str());
    if (!m) return false;
    auto sym = [&](const char* name) -> FARPROC { return GetProcAddress(m, name); };
    fn_playlist_ = reinterpret_cast<FnPlaylist>(sym("wall_playlist"));
    fn_normalize_ = reinterpret_cast<FnNormalize>(sym("wall_library_normalize"));
    fn_next_ = reinterpret_cast<FnNext>(sym("wall_next"));
    fn_delay_ = reinterpret_cast<FnDelay>(sym("wall_next_delay_ms"));
    fn_fit_ = reinterpret_cast<FnFit>(sym("wall_fit_css"));
    if (!fn_playlist_ || !fn_normalize_ || !fn_next_ || !fn_delay_ || !fn_fit_) {
        FreeLibrary(m);
        fn_playlist_ = nullptr; fn_normalize_ = nullptr; fn_next_ = nullptr; fn_delay_ = nullptr; fn_fit_ = nullptr;
        return false;
    }
    mod_ = m;
    return true;
}

std::wstring WallBridge::playlist(const std::wstring& slideshow, const std::wstring& library) const {
    if (!mod_) return FallbackPlaylist(slideshow, library);
    return CallText(fn_playlist_, slideshow.c_str(), library.c_str());
}

std::wstring WallBridge::library_normalize(const std::wstring& list) const {
    if (!mod_) return FallbackNormalize(list);
    return CallText(fn_normalize_, list.c_str());
}

bool WallBridge::next(const std::wstring& cur, const std::wstring& playlist, bool shuffle, unsigned seed, std::wstring* out) const {
    if (!mod_) return FallbackNext(cur, playlist, shuffle, seed, out);
    wchar_t buf[1024];
    int n = fn_next_(cur.c_str(), playlist.c_str(), shuffle ? 1 : 0, seed, buf, 1024);
    if (n < 0) return false;
    if (out) out->assign(buf, (size_t)n);
    return true;
}

long long WallBridge::next_delay_ms(const std::wstring& mode, long long interval_secs, long long last, long long now) const {
    if (!mod_) return FallbackDelay(mode, interval_secs, last, now);
    return fn_delay_(mode.c_str(), interval_secs, last, now);
}

std::wstring WallBridge::fit_css(const std::wstring& fit) const {
    if (!mod_) return FallbackFitCss(fit);
    return CallText(fn_fit_, fit.c_str());
}
