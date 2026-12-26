// Shared helpers for Blake Setup and the Blake uninstaller.
#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <shlobj.h>
#include <shlguid.h>
#include <tlhelp32.h>

#include <string>
#include <vector>
#include <cwctype>

#include "../../native/src/browser_reg.h"

namespace blake {

const wchar_t kAppName[] = L"Blake";
const wchar_t kAppVersion[] = L"1.0.14";
const wchar_t kUninstallKey[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Blake";
const wchar_t kDataFolderName[] = L"LiteBrowser";

// RCDATA resource ids embedded in BlakeSetup.exe (see build_setup.ps1).
enum {
    kResBlakeExe = 101,
    kResWebView2Loader = 102,
    kResShieldScore = 103,
    kResWallScore = 104,
    kResLibGcc = 105,
    kResLibWinPthread = 106,
    kResCatalog = 107,
    kResResources = 108,
    kResWallpaper = 109,
    kResUninstall = 110
};

struct PayloadItem {
    int resId;
    const wchar_t* name;
};

inline const PayloadItem* PayloadItems() {
    static const PayloadItem items[] = {
        {kResBlakeExe, L"Blake.exe"},
        {kResWebView2Loader, L"WebView2Loader.dll"},
        {kResShieldScore, L"shieldscore.dll"},
        {kResWallScore, L"wallscore.dll"},
        {kResLibGcc, L"libgcc_s_seh-1.dll"},
        {kResLibWinPthread, L"libwinpthread-1.dll"},
        {kResCatalog, L"catalog.json"},
        {kResResources, L"resources.json"},
        {kResWallpaper, L"umbra_cavern_knight.jpg"},
        {kResUninstall, L"uninstall.exe"},
    };
    return items;
}

inline int PayloadCount() { return 10; }

inline std::wstring DefaultInstallDir() {
    wchar_t buf[MAX_PATH] = {};
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", buf, MAX_PATH);
    std::wstring dir = (n > 0 && n < MAX_PATH) ? buf : L"";
    if (!dir.empty()) dir += L"\\Programs\\" + std::wstring(kAppName);
    return dir;
}

inline std::wstring DataDir() {
    wchar_t buf[MAX_PATH] = {};
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", buf, MAX_PATH);
    std::wstring dir = (n > 0 && n < MAX_PATH) ? buf : L"";
    if (!dir.empty()) dir += L"\\" + std::wstring(kDataFolderName);
    return dir;
}

inline std::wstring DesktopShortcutPath() {
    wchar_t buf[MAX_PATH] = {};
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_DESKTOPDIRECTORY, nullptr, 0, buf))) {
        return std::wstring(buf) + L"\\" + kAppName + L".lnk";
    }
    return L"";
}

inline std::wstring StartMenuShortcutPath() {
    wchar_t buf[MAX_PATH] = {};
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_PROGRAMS, nullptr, 0, buf))) {
        return std::wstring(buf) + L"\\" + kAppName + L".lnk";
    }
    return L"";
}

inline bool FileExists(const std::wstring& path) {
    DWORD a = GetFileAttributesW(path.c_str());
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

inline bool DirExists(const std::wstring& path) {
    DWORD a = GetFileAttributesW(path.c_str());
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

inline bool CreateShortcut(const std::wstring& lnk, const std::wstring& target,
                           const std::wstring& workdir, const std::wstring& desc) {
    if (lnk.empty()) return false;
    IShellLinkW* link = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_IShellLinkW,
                                reinterpret_cast<void**>(&link)))) {
        return false;
    }
    link->SetPath(target.c_str());
    link->SetWorkingDirectory(workdir.c_str());
    link->SetIconLocation(target.c_str(), 0);
    link->SetDescription(desc.c_str());
    bool ok = false;
    IPersistFile* file = nullptr;
    if (SUCCEEDED(link->QueryInterface(IID_IPersistFile, reinterpret_cast<void**>(&file)))) {
        ok = SUCCEEDED(file->Save(lnk.c_str(), TRUE));
        file->Release();
    }
    link->Release();
    return ok;
}

inline bool RegSetString(HKEY root, const wchar_t* subkey, const wchar_t* name, const std::wstring& value) {
    HKEY key = nullptr;
    if (RegCreateKeyExW(root, subkey, 0, nullptr, 0, KEY_SET_VALUE, nullptr, &key, nullptr) != ERROR_SUCCESS) {
        return false;
    }
    LONG r = RegSetValueExW(key, name, 0, REG_SZ, reinterpret_cast<const BYTE*>(value.c_str()),
                            static_cast<DWORD>((value.size() + 1) * sizeof(wchar_t)));
    RegCloseKey(key);
    return r == ERROR_SUCCESS;
}

inline bool RegSetDword(HKEY root, const wchar_t* subkey, const wchar_t* name, DWORD value) {
    HKEY key = nullptr;
    if (RegCreateKeyExW(root, subkey, 0, nullptr, 0, KEY_SET_VALUE, nullptr, &key, nullptr) != ERROR_SUCCESS) {
        return false;
    }
    LONG r = RegSetValueExW(key, name, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&value), sizeof(value));
    RegCloseKey(key);
    return r == ERROR_SUCCESS;
}

inline std::wstring RegGetString(HKEY root, const wchar_t* subkey, const wchar_t* name) {
    HKEY key = nullptr;
    if (RegOpenKeyExW(root, subkey, 0, KEY_QUERY_VALUE, &key) != ERROR_SUCCESS) return L"";
    wchar_t buf[1024] = {};
    DWORD type = 0;
    DWORD size = sizeof(buf);
    std::wstring result;
    if (RegQueryValueExW(key, name, nullptr, &type, reinterpret_cast<BYTE*>(buf), &size) == ERROR_SUCCESS && type == REG_SZ) {
        result = buf;
    }
    RegCloseKey(key);
    return result;
}

// Normalises a path for case-insensitive comparison (full path, lower-case, no long-path prefix).
inline std::wstring NormalizePathForCompare(const std::wstring& p) {
    wchar_t full[MAX_PATH * 4] = {};
    DWORD n = GetFullPathNameW(p.c_str(), MAX_PATH * 4, full, nullptr);
    std::wstring s = (n > 0 && n < MAX_PATH * 4) ? std::wstring(full) : p;
    if (s.size() >= 4 && s[0] == L'\\' && s[1] == L'\\' && s[2] == L'?' && s[3] == L'\\') s.erase(0, 4);
    for (size_t i = 0; i < s.size(); ++i) s[i] = static_cast<wchar_t>(towlower(s[i]));
    return s;
}

struct RunningProc {
    DWORD pid;
    std::wstring path;
};

// Every running Blake.exe process with its full image path.
inline void FindBlakeProcesses(std::vector<RunningProc>& out) {
    out.clear();
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return;
    PROCESSENTRY32W pe = {};
    pe.dwSize = sizeof(pe);
    if (Process32FirstW(snap, &pe)) {
        do {
            if (_wcsicmp(pe.szExeFile, L"Blake.exe") != 0) continue;
            HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pe.th32ProcessID);
            if (!proc) continue;
            wchar_t path[MAX_PATH] = {};
            DWORD len = MAX_PATH;
            if (QueryFullProcessImageNameW(proc, 0, path, &len) && len > 0) {
                RunningProc rp;
                rp.pid = pe.th32ProcessID;
                rp.path = path;
                out.push_back(rp);
            }
            CloseHandle(proc);
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
}

// True when any running Blake.exe lives in the given folder.
inline bool BlakeRunningFrom(const std::wstring& dir) {
    std::wstring exe = NormalizePathForCompare(dir + L"\\Blake.exe");
    std::vector<RunningProc> procs;
    FindBlakeProcesses(procs);
    for (const RunningProc& p : procs) {
        if (NormalizePathForCompare(p.path) == exe) return true;
    }
    return false;
}

// Stops every Blake.exe whose image is inside <dir> (only that folder). Waits up to 5 s.
inline bool TerminateBlakeFrom(const std::wstring& dir) {
    std::wstring exe = NormalizePathForCompare(dir + L"\\Blake.exe");
    std::vector<RunningProc> procs;
    FindBlakeProcesses(procs);
    std::vector<HANDLE> targets;
    for (const RunningProc& p : procs) {
        if (NormalizePathForCompare(p.path) != exe) continue;
        HANDLE h = OpenProcess(PROCESS_TERMINATE | SYNCHRONIZE, FALSE, p.pid);
        if (h) {
            TerminateProcess(h, 1);
            targets.push_back(h);
        }
    }
    if (!targets.empty()) WaitForMultipleObjects(static_cast<DWORD>(targets.size()), targets.data(), TRUE, 5000);
    for (HANDLE h : targets) CloseHandle(h);
    return !BlakeRunningFrom(dir);
}

inline std::wstring TrimWs(const std::wstring& s) {
    size_t a = s.find_first_not_of(L" \t\r\n");
    if (a == std::wstring::npos) return L"";
    size_t b = s.find_last_not_of(L" \t\r\n");
    return s.substr(a, b - a + 1);
}

// Reads a PE file's version: prefers the readable FileVersion string, falls back to the numeric
// VS_FIXEDFILEINFO fields. Returns an empty string when the file has no version resource.
inline std::wstring FileVersionString(const std::wstring& path) {
    DWORD dummy = 0;
    DWORD sz = GetFileVersionInfoSizeW(path.c_str(), &dummy);
    if (!sz) return L"";
    std::vector<unsigned char> buf(sz);
    if (!GetFileVersionInfoW(path.c_str(), 0, sz, buf.data())) return L"";
    const void* trv = nullptr;
    UINT trlen = 0;
    if (VerQueryValueW(buf.data(), L"\\VarFileInfo\\Translation", const_cast<void**>(&trv), &trlen) && trv) {
        const WORD* tr = reinterpret_cast<const WORD*>(trv);
        for (UINT i = 0; i + 4 <= trlen; i += 4) {
            wchar_t sub[64];
            swprintf(sub, 64, L"\\StringFileInfo\\%04x%04x\\FileVersion", tr[i / 2], tr[i / 2 + 1]);
            wchar_t* val = nullptr;
            UINT vlen = 0;
            if (VerQueryValueW(buf.data(), sub, reinterpret_cast<void**>(&val), &vlen) && val && vlen > 0) {
                std::wstring s = TrimWs(std::wstring(val));
                if (!s.empty()) return s;
            }
        }
    }
    wchar_t* val = nullptr;
    UINT vlen = 0;
    if (VerQueryValueW(buf.data(), L"\\StringFileInfo\\040904b0\\FileVersion", reinterpret_cast<void**>(&val), &vlen) && val && vlen > 0) {
        std::wstring s = TrimWs(std::wstring(val));
        if (!s.empty()) return s;
    }
    VS_FIXEDFILEINFO* fi = nullptr;
    UINT flen = 0;
    if (!VerQueryValueW(buf.data(), L"\\", reinterpret_cast<void**>(&fi), &flen) || !fi) return L"";
    return std::to_wstring(HIWORD(fi->dwFileVersionMS)) + L"." + std::to_wstring(LOWORD(fi->dwFileVersionMS)) + L"." +
           std::to_wstring(HIWORD(fi->dwFileVersionLS)) + L"." + std::to_wstring(LOWORD(fi->dwFileVersionLS));
}

// Parses up to 4 numeric parts; missing trailing parts stay 0. False on non-numeric input.
inline bool ParseVersionParts(const std::wstring& s, long out[4]) {
    for (int i = 0; i < 4; ++i) out[i] = 0;
    if (s.empty()) return false;
    int n = 0;
    size_t i = 0;
    while (i < s.size() && n < 4) {
        if (s[i] < L'0' || s[i] > L'9') return false;
        long v = 0;
        while (i < s.size() && s[i] >= L'0' && s[i] <= L'9') {
            if (v < 100000) v = v * 10 + (s[i] - L'0');
            ++i;
        }
        out[n++] = v;
        if (i < s.size()) {
            if (s[i] != L'.') return false;
            ++i;
            if (i >= s.size()) return false;
        }
    }
    return i >= s.size();
}

// True when two dotted numeric versions are the same ("1.0.5" == "1.0.5.0").
inline bool VersionMatches(const std::wstring& a, const std::wstring& b) {
    long pa[4], pb[4];
    if (!ParseVersionParts(a, pa) || !ParseVersionParts(b, pb)) return false;
    for (int i = 0; i < 4; ++i) {
        if (pa[i] != pb[i]) return false;
    }
    return true;
}

}  // namespace blake
