// browser_reg.h - per-user Windows registration of Blake as a browser and web-document handler.
//
// Windows only offers an app in Settings > Apps > Default apps (and in the "Open with" / "Choose a
// default" pickers for link and file types) when the app registers itself:
//   HKCU\Software\Clients\StartMenuInternet\Blake   the browser client (Capabilities + open command)
//   HKCU\Software\RegisteredApplications            "Blake" -> ...\Blake\Capabilities
//   HKCU\Software\Classes\BlakeHTML / BlakePDF      the ProgIDs used for the URL/file associations
// Everything is per-user (HKCU): no administrator rights are needed and nothing is shared between
// accounts. Shared by the installer, the uninstaller and Blake.exe (self-registration on start).
#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <winreg.h>
#include <shlobj.h>  // SHChangeNotify + SHCNE_ASSOCCHANGED (pulls in shellapi.h)
#include <string>

namespace lbreg {

inline const wchar_t kClientKey[] = L"Software\\Clients\\StartMenuInternet\\Blake";
inline const wchar_t kCapabilitiesKey[] = L"Software\\Clients\\StartMenuInternet\\Blake\\Capabilities";
inline const wchar_t kRegisteredAppsKey[] = L"Software\\RegisteredApplications";
inline const wchar_t kHtmlProgId[] = L"BlakeHTML";
inline const wchar_t kPdfProgId[] = L"BlakePDF";
inline const wchar_t kDescription[] = L"Blake is a fast, lightweight web browser.";

// Link and document types offered to Windows. The file list matches what Chromium-based browsers
// (Chrome, Brave, Edge, Helium) register, plus .mht. Link types are limited to the web protocols
// Blake can actually open: mailto, tel, sms, irc, ftp and the like stay with the apps that handle
// them, so making Blake the default browser never breaks e-mail or phone links.
struct Association {
    const wchar_t* type;
    const wchar_t* progId;
};

inline const Association kUrlAssociations[] = {
    {L"http", kHtmlProgId},
    {L"https", kHtmlProgId},
};

inline const Association kFileAssociations[] = {
    {L".htm", kHtmlProgId},
    {L".html", kHtmlProgId},
    {L".shtml", kHtmlProgId},
    {L".xht", kHtmlProgId},
    {L".xhtml", kHtmlProgId},
    {L".mht", kHtmlProgId},
    {L".mhtml", kHtmlProgId},
    {L".svg", kHtmlProgId},
    {L".webp", kHtmlProgId},
    {L".pdf", kPdfProgId},
};

inline bool SetString(HKEY root, const std::wstring& key, const wchar_t* name, const std::wstring& value) {
    HKEY h = nullptr;
    if (RegCreateKeyExW(root, key.c_str(), 0, nullptr, 0, KEY_SET_VALUE, nullptr, &h, nullptr) != ERROR_SUCCESS) {
        return false;
    }
    LONG r = RegSetValueExW(h, name, 0, REG_SZ, reinterpret_cast<const BYTE*>(value.c_str()),
                            static_cast<DWORD>((value.size() + 1) * sizeof(wchar_t)));
    RegCloseKey(h);
    return r == ERROR_SUCCESS;
}

inline std::wstring GetString(HKEY root, const std::wstring& key, const wchar_t* name) {
    HKEY h = nullptr;
    if (RegOpenKeyExW(root, key.c_str(), 0, KEY_QUERY_VALUE, &h) != ERROR_SUCCESS) return L"";
    wchar_t buf[1024] = {};
    DWORD type = 0;
    DWORD size = sizeof(buf);
    std::wstring out;
    if (RegQueryValueExW(h, name, nullptr, &type, reinterpret_cast<BYTE*>(buf), &size) == ERROR_SUCCESS &&
        type == REG_SZ) {
        out = buf;
    }
    RegCloseKey(h);
    return out;
}

inline bool DeleteValue(HKEY root, const wchar_t* key, const wchar_t* name) {
    HKEY h = nullptr;
    if (RegOpenKeyExW(root, key, 0, KEY_SET_VALUE, &h) != ERROR_SUCCESS) return true;  // nothing to remove
    LONG r = RegDeleteValueW(h, name);
    RegCloseKey(h);
    return r == ERROR_SUCCESS || r == ERROR_FILE_NOT_FOUND;
}

// Executable path of a shell command: "\"C:\...\Blake.exe\" \"%1\"" -> "C:\...\Blake.exe".
inline std::wstring CommandExe(const std::wstring& command) {
    size_t i = 0;
    while (i < command.size() && (command[i] == L' ' || command[i] == L'\t')) ++i;
    if (i >= command.size()) return L"";
    if (command[i] == L'"') {
        size_t e = command.find(L'"', i + 1);
        return e == std::wstring::npos ? command.substr(i + 1) : command.substr(i + 1, e - i - 1);
    }
    size_t e = command.find_first_of(L" \t,");
    return e == std::wstring::npos ? command.substr(i) : command.substr(i, e - i);
}

inline bool SamePath(const std::wstring& a, const std::wstring& b) {
    return !a.empty() && _wcsicmp(a.c_str(), b.c_str()) == 0;
}

inline std::wstring Quote(const std::wstring& s) { return L"\"" + s + L"\""; }

// Writes the per-user registration so Windows lists Blake in Default apps. Idempotent; returns false
// only when a registry write failed (the values that did get written are still valid).
inline bool RegisterBrowser(const std::wstring& exe) {
    if (exe.empty()) return false;
    const HKEY root = HKEY_CURRENT_USER;
    const std::wstring client(kClientKey);
    const std::wstring caps(kCapabilitiesKey);
    const std::wstring icon = exe + L",0";
    bool ok = true;

    // Browser client (Settings > Default apps shows StartMenuInternet clients with Capabilities).
    ok = SetString(root, client, nullptr, L"Blake") && ok;
    ok = SetString(root, client + L"\\DefaultIcon", nullptr, icon) && ok;
    ok = SetString(root, client + L"\\shell\\open\\command", nullptr, Quote(exe)) && ok;
    ok = SetString(root, caps, L"ApplicationName", L"Blake") && ok;
    ok = SetString(root, caps, L"ApplicationDescription", kDescription) && ok;
    ok = SetString(root, caps, L"ApplicationIcon", icon) && ok;
    ok = SetString(root, caps + L"\\StartMenu", L"StartMenuInternet", L"Blake") && ok;

    for (const Association& a : kUrlAssociations) {
        ok = SetString(root, caps + L"\\URLAssociations", a.type, a.progId) && ok;
    }
    for (const Association& a : kFileAssociations) {
        ok = SetString(root, caps + L"\\FileAssociations", a.type, a.progId) && ok;
    }

    ok = SetString(root, kRegisteredAppsKey, L"Blake", caps) && ok;

    // ProgIDs: what Windows actually launches for an association. Both run "Blake.exe" "<target>".
    const Association progIds[] = {
        {kHtmlProgId, L"Blake HTML Document"},
        {kPdfProgId, L"Blake PDF Document"},
    };
    for (const Association& p : progIds) {
        const std::wstring cls = std::wstring(L"Software\\Classes\\") + p.type;
        ok = SetString(root, cls, nullptr, p.progId) && ok;
        ok = SetString(root, cls, L"AppUserModelId", L"Blake") && ok;
        ok = SetString(root, cls, L"ApplicationName", L"Blake") && ok;
        ok = SetString(root, cls, L"ApplicationDescription", kDescription) && ok;
        ok = SetString(root, cls, L"ApplicationCompany", L"Blake") && ok;
        ok = SetString(root, cls, L"ApplicationIcon", icon) && ok;
        ok = SetString(root, cls + L"\\DefaultIcon", nullptr, icon) && ok;
        ok = SetString(root, cls + L"\\shell\\open\\command", nullptr, Quote(exe) + L" \"%1\"") && ok;
    }

    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
    return ok;
}

// Removes the per-user registration, but only the parts that belong to exe: uninstalling one copy
// of Blake must not remove the registration of another copy installed somewhere else.
inline bool UnregisterBrowser(const std::wstring& exe) {
    const HKEY root = HKEY_CURRENT_USER;
    const std::wstring client(kClientKey);
    bool ok = true;

    std::wstring client_cmd = GetString(root, client + L"\\shell\\open\\command", nullptr);
    if (client_cmd.empty() || SamePath(CommandExe(client_cmd), exe)) {
        LONG r = RegDeleteTreeW(root, client.c_str());
        ok = (r == ERROR_SUCCESS || r == ERROR_FILE_NOT_FOUND) && ok;
        std::wstring caps(kCapabilitiesKey);
        if (GetString(root, kRegisteredAppsKey, L"Blake") == caps) {
            ok = DeleteValue(root, kRegisteredAppsKey, L"Blake") && ok;
        }
    }

    const wchar_t* progIds[] = {kHtmlProgId, kPdfProgId};
    for (const wchar_t* progId : progIds) {
        const std::wstring cls = std::wstring(L"Software\\Classes\\") + progId;
        std::wstring cmd = GetString(root, cls + L"\\shell\\open\\command", nullptr);
        if (cmd.empty() || SamePath(CommandExe(cmd), exe)) {
            LONG r = RegDeleteTreeW(root, cls.c_str());
            ok = (r == ERROR_SUCCESS || r == ERROR_FILE_NOT_FOUND) && ok;
        }
    }

    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
    return ok;
}

// Called by Blake.exe when it starts. Registers Blake if no registration exists yet, and refreshes
// the registration when it already points at this executable. Never takes an existing registration
// away from another copy of Blake (e.g. the installed one when a portable copy is started).
inline bool EnsureRegistered(const std::wstring& exe) {
    if (exe.empty()) return false;
    std::wstring cmd = GetString(HKEY_CURRENT_USER, std::wstring(kClientKey) + L"\\shell\\open\\command", nullptr);
    std::wstring apps = GetString(HKEY_CURRENT_USER, kRegisteredAppsKey, L"Blake");
    if (cmd.empty() && apps.empty()) return RegisterBrowser(exe);
    if (SamePath(CommandExe(cmd), exe)) return RegisterBrowser(exe);
    return true;
}

}  // namespace lbreg
