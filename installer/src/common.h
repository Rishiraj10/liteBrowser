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

#include "../../native/src/browser_reg.h"

namespace blake {

const wchar_t kAppName[] = L"Blake";
const wchar_t kAppVersion[] = L"1.0.4";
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

// True when any running Blake.exe lives in the given folder.
inline bool BlakeRunningFrom(const std::wstring& dir) {
    std::wstring exe = dir + L"\\Blake.exe";
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return false;
    bool found = false;
    PROCESSENTRY32W pe = {};
    pe.dwSize = sizeof(pe);
    if (Process32FirstW(snap, &pe)) {
        do {
            if (_wcsicmp(pe.szExeFile, L"Blake.exe") != 0) continue;
            HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pe.th32ProcessID);
            if (!proc) continue;
            wchar_t path[MAX_PATH] = {};
            DWORD len = MAX_PATH;
            if (QueryFullProcessImageNameW(proc, 0, path, &len) && _wcsicmp(path, exe.c_str()) == 0) {
                found = true;
            }
            CloseHandle(proc);
            if (found) break;
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return found;
}

}  // namespace blake
