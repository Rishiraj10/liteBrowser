// wall_bridge.h - FFI wrapper over wallscore.dll (Rust background / slideshow engine).
// The host asks the Rust core for every background decision (album playlist, next picture,
// shuffle pick, slideshow wake-up delay, fit rules). If the DLL is missing the bridge falls
// back to identical built-in logic so the browser still works.

#pragma once
#include <windows.h>
#include <string>

class WallBridge {
public:
    WallBridge() = default;
    ~WallBridge();
    WallBridge(const WallBridge&) = delete;
    WallBridge& operator=(const WallBridge&) = delete;

    bool load(const std::wstring& dll_path);
    bool is_loaded() const { return mod_ != nullptr; }

    // Effective slideshow playlist: the album tokens only (empty when no folder is chosen).
    std::wstring playlist(const std::wstring& slideshow, const std::wstring& library) const;
    // Canonical library: built-ins first, then other tokens once, in order.
    std::wstring library_normalize(const std::wstring& list) const;
    // Next picture token after `cur` (ring order, or shuffle). False when the playlist is empty.
    bool next(const std::wstring& cur, const std::wstring& playlist, bool shuffle, unsigned seed, std::wstring* out) const;
    // Milliseconds until the slideshow should next wake the host: -1 = not a slideshow, 0 = act now.
    long long next_delay_ms(const std::wstring& mode, long long interval_secs, long long last, long long now) const;
    // CSS declarations for a wallpaper layer with the requested fit.
    std::wstring fit_css(const std::wstring& fit) const;

private:
    using FnPlaylist = int(__cdecl*)(const wchar_t*, const wchar_t*, wchar_t*, int);
    using FnNormalize = int(__cdecl*)(const wchar_t*, wchar_t*, int);
    using FnNext = int(__cdecl*)(const wchar_t*, const wchar_t*, int, unsigned, wchar_t*, int);
    using FnDelay = long long(__cdecl*)(const wchar_t*, long long, long long, long long);
    using FnFit = int(__cdecl*)(const wchar_t*, wchar_t*, int);

    HMODULE mod_ = nullptr;
    FnPlaylist fn_playlist_ = nullptr;
    FnNormalize fn_normalize_ = nullptr;
    FnNext fn_next_ = nullptr;
    FnDelay fn_delay_ = nullptr;
    FnFit fn_fit_ = nullptr;
};
