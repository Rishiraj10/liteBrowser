// little_reg.h - per-user Windows registration of Little Blake as a web-link handler.
//
// Windows only lists an app in Settings > Apps > Default apps (and the "Open with" picker) when it
// registers itself. Little Blake registers its own StartMenuInternet client and a single ProgID
// whose open command runs "Blake.exe" --little "%1". Shared by Blake.exe (self-registration on
// start), the installer and the uninstaller. Everything is per-user (HKCU).
#pragma once

#include "browser_reg.h"

namespace lbreg {

inline const wchar_t kLittleClientKey[] = L"Software\\Clients\\StartMenuInternet\\BlakeLittle";
inline const wchar_t kLittleCapabilitiesKey[] = L"Software\\Clients\\StartMenuInternet\\BlakeLittle\\Capabilities";
inline const wchar_t kLittleProgId[] = L"BlakeLittleHTML";
inline const wchar_t kLittleDescription[] = L"Open web links in a small floating window";
inline const wchar_t kLittleRegisteredName[] = L"Blake Little";

// Writes the per-user Little Blake registration. Idempotent; returns false only when a registry
// write failed (the values that did get written are still valid).
inline bool RegisterLittleBrowser(const std::wstring& exe) {
    if (exe.empty()) return false;
    const HKEY root = HKEY_CURRENT_USER;
    const std::wstring client(kLittleClientKey);
    const std::wstring caps(kLittleCapabilitiesKey);
    const std::wstring icon = exe + L",0";
    bool ok = true;

    ok = SetString(root, client, nullptr, L"Blake Little") && ok;
    ok = SetString(root, client + L"\\DefaultIcon", nullptr, icon) && ok;
    ok = SetString(root, client + L"\\shell\\open\\command", nullptr, Quote(exe)) && ok;
    ok = SetString(root, caps, L"ApplicationName", L"Blake Little") && ok;
    ok = SetString(root, caps, L"ApplicationDescription", kLittleDescription) && ok;
    ok = SetString(root, caps, L"ApplicationIcon", icon) && ok;
    ok = SetString(root, caps + L"\\StartMenu", L"StartMenuInternet", L"BlakeLittle") && ok;
    ok = SetString(root, caps + L"\\URLAssociations", L"http", kLittleProgId) && ok;
    ok = SetString(root, caps + L"\\URLAssociations", L"https", kLittleProgId) && ok;

    ok = SetString(root, kRegisteredAppsKey, kLittleRegisteredName, caps) && ok;

    const std::wstring cls = std::wstring(L"Software\\Classes\\") + kLittleProgId;
    ok = SetString(root, cls, nullptr, L"Blake Little Web Link") && ok;
    ok = SetString(root, cls, L"AppUserModelId", L"BlakeLittle") && ok;
    ok = SetString(root, cls, L"ApplicationName", L"Blake Little") && ok;
    ok = SetString(root, cls, L"ApplicationDescription", kLittleDescription) && ok;
    ok = SetString(root, cls, L"ApplicationCompany", L"Blake") && ok;
    ok = SetString(root, cls, L"ApplicationIcon", icon) && ok;
    ok = SetString(root, cls + L"\\DefaultIcon", nullptr, icon) && ok;
    ok = SetString(root, cls + L"\\shell\\open", nullptr, L"Open in Little Blake") && ok;
    ok = SetString(root, cls + L"\\shell\\open\\command", nullptr, Quote(exe) + L" --little \"%1\"") && ok;

    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
    return ok;
}

// Removes the per-user Little Blake registration, but only the parts that belong to exe.
inline bool UnregisterLittleBrowser(const std::wstring& exe) {
    const HKEY root = HKEY_CURRENT_USER;
    const std::wstring client(kLittleClientKey);
    bool ok = true;

    std::wstring cmd = GetString(root, client + L"\\shell\\open\\command", nullptr);
    if (cmd.empty() || SamePath(CommandExe(cmd), exe)) {
        LONG r = RegDeleteTreeW(root, client.c_str());
        ok = (r == ERROR_SUCCESS || r == ERROR_FILE_NOT_FOUND) && ok;
        std::wstring caps(kLittleCapabilitiesKey);
        if (GetString(root, kRegisteredAppsKey, kLittleRegisteredName) == caps) {
            ok = DeleteValue(root, kRegisteredAppsKey, kLittleRegisteredName) && ok;
        }
    }

    const std::wstring cls = std::wstring(L"Software\\Classes\\") + kLittleProgId;
    std::wstring openCmd = GetString(root, cls + L"\\shell\\open\\command", nullptr);
    if (openCmd.empty() || SamePath(CommandExe(openCmd), exe)) {
        LONG r = RegDeleteTreeW(root, cls.c_str());
        ok = (r == ERROR_SUCCESS || r == ERROR_FILE_NOT_FOUND) && ok;
    }

    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
    return ok;
}

// Called by Blake.exe when it starts: registers Little Blake if no registration exists yet, and
// refreshes it when it already points at this executable. Never takes an existing registration
// away from another copy.
inline bool EnsureLittleRegistered(const std::wstring& exe) {
    if (exe.empty()) return false;
    std::wstring cmd = GetString(HKEY_CURRENT_USER, std::wstring(kLittleClientKey) + L"\\shell\\open\\command", nullptr);
    std::wstring apps = GetString(HKEY_CURRENT_USER, kRegisteredAppsKey, kLittleRegisteredName);
    if (cmd.empty() && apps.empty()) return RegisterLittleBrowser(exe);
    if (SamePath(CommandExe(cmd), exe)) return RegisterLittleBrowser(exe);
    return true;
}

}  // namespace lbreg
