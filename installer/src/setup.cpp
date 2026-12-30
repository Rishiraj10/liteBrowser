// Blake Setup: a small Win32 install wizard.
// The runtime files are embedded in the executable as RCDATA resources (see build_setup.ps1).
// It copies them to the chosen folder, creates shortcuts and writes an uninstall entry under
// HKCU so Blake shows up in Settings > Apps and Control Panel > Programs and Features.
// Silent mode: BlakeSetup.exe /S [/D=C:\path] [/WAIT=<pid>] [/R] [/U]
//   /WAIT=<pid>  wait for that process to exit (and for Blake to stop running from the folder)
//   /R           start Blake again after a successful install (also on failure, so nothing is lost)
//   /U           update mode (used by the in-app updater): refresh existing shortcuts and recreate a
//                missing Start Menu shortcut unless it was turned off in the wizard
// Silent installs log to %TEMP%\BlakeUpdate\install.log and verify the installed Blake.exe version
// before reporting success.
#include "common.h"
#include "../../native/src/little_reg.h"
#include <commctrl.h>
#include <shellapi.h>
#include <objbase.h>

#include <string>

using namespace blake;

static HINSTANCE g_inst;
static HWND g_hwnd;
static int g_page = 0;  // 0 = options, 1 = installing, 2 = done
static int g_dpi = 96;
static HFONT g_font, g_fontBold, g_fontHead, g_fontBanner, g_fontBannerSmall;
static HBRUSH g_brushBanner, g_brushAccent, g_brushBg;
static std::wstring g_installDir;

enum {
    IDC_HEAD_OPT = 1001, IDC_BODY_OPT = 1002,
    IDC_DIR_LABEL = 1003, IDC_DIR_EDIT = 1004, IDC_BROWSE = 1005,
    IDC_CHK_DESKTOP = 1006, IDC_CHK_START = 1007, IDC_NOTE = 1008,
    IDC_HEAD_PROG = 1010, IDC_STATUS = 1011, IDC_PROGRESS = 1012,
    IDC_HEAD_DONE = 1020, IDC_BODY_DONE = 1021, IDC_CHK_LAUNCH = 1022
};

static int S(int v) { return MulDiv(v, g_dpi, 96); }

static HFONT MakeFont(int pt, int weight) {
    return CreateFontW(-MulDiv(pt, g_dpi, 72), 0, 0, 0, weight, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                       DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
}

static std::wstring Trim(const std::wstring& s) {
    size_t a = s.find_first_not_of(L" \t\r\n");
    if (a == std::wstring::npos) return L"";
    size_t b = s.find_last_not_of(L" \t\r\n");
    return s.substr(a, b - a + 1);
}

static std::wstring Expand(const std::wstring& s) {
    wchar_t buf[1024];
    DWORD n = ExpandEnvironmentStringsW(s.c_str(), buf, 1024);
    if (n == 0 || n > 1024) return s;
    return buf;
}

static std::wstring NormalizeDir(std::wstring s) {
    s = Trim(s);
    s = Expand(s);
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == L'/') s[i] = L'\\';
    }
    while (s.size() > 3 && s.back() == L'\\') s.pop_back();
    return s;
}

static bool IsAbsolute(const std::wstring& s) {
    if (s.size() >= 3 && s[1] == L':' && s[2] == L'\\') return true;
    if (s.size() >= 2 && s[0] == L'\\' && s[1] == L'\\') return true;
    return false;
}

static std::wstring GetControlText(int id) {
    HWND c = GetDlgItem(g_hwnd, id);
    int len = GetWindowTextLengthW(c);
    std::wstring s(static_cast<size_t>(len) + 1, L'\0');
    GetWindowTextW(c, &s[0], len + 1);
    s.resize(static_cast<size_t>(len));
    return s;
}

static bool WriteResourceToFile(int resId, const std::wstring& dst, DWORD& bytesOut) {
    HRSRC res = FindResourceW(g_inst, MAKEINTRESOURCEW(resId), RT_RCDATA);
    if (!res) return false;
    DWORD size = SizeofResource(g_inst, res);
    HGLOBAL loaded = LoadResource(g_inst, res);
    if (!loaded) return false;
    const void* data = LockResource(loaded);
    if (!data && size > 0) return false;
    // Retry briefly: antivirus scanners and a just-exited Blake can hold a file locked for a moment.
    for (int attempt = 0; attempt < 15; ++attempt) {
        HANDLE f = CreateFileW(dst.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (f != INVALID_HANDLE_VALUE) {
            DWORD written = 0;
            BOOL ok = (size == 0) ? TRUE : WriteFile(f, data, size, &written, nullptr);
            CloseHandle(f);
            if (ok && written == size) {
                WIN32_FILE_ATTRIBUTE_DATA fad = {};
                if (GetFileAttributesExW(dst.c_str(), GetFileExInfoStandard, &fad) &&
                    fad.nFileSizeHigh == 0 && fad.nFileSizeLow == size) {
                    bytesOut = written;
                    return true;
                }
            }
        }
        Sleep(200);
    }
    return false;
}

// Copies the embedded payload, creates shortcuts and registers the uninstall entry.
// With updateMode (the in-app updater), existing shortcuts are refreshed and a missing Start Menu
// shortcut is recreated unless the user turned it off; the wizard records both choices as
// ShortcutStart / ShortcutDesktop under the uninstall key so updates keep honouring them.
static bool InstallAll(HWND hwnd, const std::wstring& dir, bool desktop, bool start, bool updateMode, std::wstring& err) {
    int rc = SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
    if (rc != ERROR_SUCCESS && rc != ERROR_ALREADY_EXISTS && rc != ERROR_FILE_EXISTS) {
        err = L"Could not create the folder:\n" + dir;
        return false;
    }
    HWND progress = hwnd ? GetDlgItem(hwnd, IDC_PROGRESS) : nullptr;
    if (progress) {
        SendMessageW(progress, PBM_SETRANGE32, 0, PayloadCount());
        SendMessageW(progress, PBM_SETPOS, 0, 0);
    }
    DWORD total = 0;
    const PayloadItem* items = PayloadItems();
    // Helpers and data first, Blake.exe last: if anything fails half-way the old running exe is
    // still paired with its own files, and a failed copy never leaves a new exe with old helpers.
    int step = 0;
    for (int pass = 0; pass < 2; ++pass) {
        for (int i = 0; i < PayloadCount(); ++i) {
            bool isExe = items[i].resId == kResBlakeExe;
            if ((pass == 0 && isExe) || (pass == 1 && !isExe)) continue;
            std::wstring dst = dir + L"\\" + items[i].name;
            if (hwnd) {
                SetDlgItemTextW(hwnd, IDC_STATUS, (std::wstring(L"Copying ") + items[i].name + L"...").c_str());
                UpdateWindow(hwnd);
            }
            DWORD bytes = 0;
            if (!WriteResourceToFile(items[i].resId, dst, bytes)) {
                err = L"Could not write:\n" + dst +
                      L"\n\nIf Blake is running, close it and click Install again.";
                return false;
            }
            total += bytes;
            ++step;
            if (progress) SendMessageW(progress, PBM_SETPOS, step, 0);
        }
    }

    // Never report success unless the file on disk really is this build.
    {
        std::wstring installedVer = FileVersionString(dir + L"\\Blake.exe");
        if (!VersionMatches(installedVer, kAppVersion)) {
            err = L"The installed Blake.exe reports version " +
                  (installedVer.empty() ? std::wstring(L"(unknown)") : installedVer) + L" instead of " +
                  kAppVersion +
                  L".\n\nSecurity software may have blocked the file, or Blake was still running from this folder.";
            return false;
        }
    }

    std::wstring target = dir + L"\\Blake.exe";
    std::wstring deskLnk = DesktopShortcutPath();
    std::wstring startLnk = StartMenuShortcutPath();
    if (updateMode) {
        // Update mode (in-app updater): never delete a shortcut. Refresh the ones that exist and
        // recreate a missing Start Menu shortcut unless the wizard recorded that it was turned off.
        // Builds before v1.0.10 did not record the choices: a missing Start Menu preference counts
        // as on (the wizard default), a missing Desktop preference keeps the existing state.
        std::wstring startPref = RegGetString(HKEY_CURRENT_USER, kUninstallKey, L"ShortcutStart");
        std::wstring deskPref = RegGetString(HKEY_CURRENT_USER, kUninstallKey, L"ShortcutDesktop");
        bool wantStart = startPref != L"0";
        bool wantDesk = deskPref == L"1";
        bool deskExists = !deskLnk.empty() && FileExists(deskLnk);
        if (!deskLnk.empty() && (wantDesk || deskExists)) {
            CreateShortcut(deskLnk, target, dir, L"Blake");
            if (deskPref.empty()) deskExists = true;
        }
        if (!startLnk.empty() && (wantStart || FileExists(startLnk))) {
            CreateShortcut(startLnk, target, dir, L"Blake");
        }
        if (startPref.empty()) RegSetString(HKEY_CURRENT_USER, kUninstallKey, L"ShortcutStart", wantStart ? L"1" : L"0");
        if (deskPref.empty()) RegSetString(HKEY_CURRENT_USER, kUninstallKey, L"ShortcutDesktop", deskExists ? L"1" : L"0");
    } else {
        if (!deskLnk.empty()) {
            if (desktop) CreateShortcut(deskLnk, target, dir, L"Blake");
            else DeleteFileW(deskLnk.c_str());
        }
        if (!startLnk.empty()) {
            if (start) CreateShortcut(startLnk, target, dir, L"Blake");
            else DeleteFileW(startLnk.c_str());
        }
        RegSetString(HKEY_CURRENT_USER, kUninstallKey, L"ShortcutStart", start ? L"1" : L"0");
        RegSetString(HKEY_CURRENT_USER, kUninstallKey, L"ShortcutDesktop", desktop ? L"1" : L"0");
    }

    SYSTEMTIME st;
    GetLocalTime(&st);
    wchar_t date[16];
    swprintf(date, 16, L"%04d%02d%02d", st.wYear, st.wMonth, st.wDay);
    std::wstring uninstaller = dir + L"\\uninstall.exe";

    RegSetString(HKEY_CURRENT_USER, kUninstallKey, L"DisplayName", L"Blake");
    RegSetString(HKEY_CURRENT_USER, kUninstallKey, L"DisplayVersion", kAppVersion);
    RegSetString(HKEY_CURRENT_USER, kUninstallKey, L"Publisher", L"Blake");
    RegSetString(HKEY_CURRENT_USER, kUninstallKey, L"DisplayIcon", target + L",0");
    RegSetString(HKEY_CURRENT_USER, kUninstallKey, L"InstallLocation", dir);
    RegSetString(HKEY_CURRENT_USER, kUninstallKey, L"UninstallString", L"\"" + uninstaller + L"\"");
    RegSetString(HKEY_CURRENT_USER, kUninstallKey, L"QuietUninstallString", L"\"" + uninstaller + L"\" /S");
    RegSetString(HKEY_CURRENT_USER, kUninstallKey, L"InstallDate", date);
    RegSetDword(HKEY_CURRENT_USER, kUninstallKey, L"NoModify", 1);
    RegSetDword(HKEY_CURRENT_USER, kUninstallKey, L"NoRepair", 1);
    RegSetDword(HKEY_CURRENT_USER, kUninstallKey, L"EstimatedSize", total / 1024);

    // Register Blake (per-user) as a browser and handler for web links and web documents, so it is
    // listed in Settings > Apps > Default apps. Best effort: a registry failure must not fail the install.
    lbreg::RegisterBrowser(target);
    // Also register Little Blake as a separate web-link handler ("Blake.exe" --little "%1").
    lbreg::RegisterLittleBrowser(target);
    return true;
}

static void ShowCtl(int id, bool show) {
    HWND c = GetDlgItem(g_hwnd, id);
    if (c) ShowWindow(c, show ? SW_SHOW : SW_HIDE);
}

static void ShowPage(int page) {
    g_page = page;
    const int optIds[] = {IDC_HEAD_OPT, IDC_BODY_OPT, IDC_DIR_LABEL, IDC_DIR_EDIT, IDC_BROWSE,
                          IDC_CHK_DESKTOP, IDC_CHK_START, IDC_NOTE};
    const int progIds[] = {IDC_HEAD_PROG, IDC_STATUS, IDC_PROGRESS};
    const int doneIds[] = {IDC_HEAD_DONE, IDC_BODY_DONE, IDC_CHK_LAUNCH};
    for (int id : optIds) ShowCtl(id, page == 0);
    for (int id : progIds) ShowCtl(id, page == 1);
    for (int id : doneIds) ShowCtl(id, page == 2);
    ShowCtl(IDOK, page != 1);
    ShowCtl(IDCANCEL, page == 0);
    SetDlgItemTextW(g_hwnd, IDOK, page == 2 ? L"Finish" : L"Install");
    if (page == 2) {
        std::wstring body = L"Blake " + std::wstring(kAppVersion) + L" has been installed on your computer.\n\nInstalled in:\n" + g_installDir;
        SetDlgItemTextW(g_hwnd, IDC_BODY_DONE, body.c_str());
        SendMessageW(GetDlgItem(g_hwnd, IDOK), BM_SETSTYLE, BS_DEFPUSHBUTTON, TRUE);
        SetFocus(GetDlgItem(g_hwnd, IDOK));
    }
    InvalidateRect(g_hwnd, nullptr, FALSE);
    UpdateWindow(g_hwnd);
}

static void BrowseFolder() {
    BROWSEINFOW bi = {};
    bi.hwndOwner = g_hwnd;
    bi.lpszTitle = L"Select the folder to install Blake in";
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE | BIF_USENEWUI;
    PIDLIST_ABSOLUTE pidl = SHBrowseForFolderW(&bi);
    if (!pidl) return;
    wchar_t path[MAX_PATH] = {};
    if (SHGetPathFromIDListW(pidl, path)) {
        std::wstring dir = NormalizeDir(path);
        std::wstring leaf = dir.size() > 6 ? dir.substr(dir.size() - 6) : L"";
        if (_wcsicmp(leaf.c_str(), L"\\Blake") != 0) dir += L"\\Blake";
        SetDlgItemTextW(g_hwnd, IDC_DIR_EDIT, dir.c_str());
    }
    CoTaskMemFree(pidl);
}

static void StartInstall() {
    std::wstring dir = NormalizeDir(GetControlText(IDC_DIR_EDIT));
    if (dir.empty() || !IsAbsolute(dir)) {
        MessageBoxW(g_hwnd, L"Enter a full folder path, for example C:\\Users\\You\\AppData\\Local\\Programs\\Blake.",
                    L"Blake Setup", MB_OK | MB_ICONWARNING);
        SetFocus(GetDlgItem(g_hwnd, IDC_DIR_EDIT));
        return;
    }
    if (BlakeRunningFrom(dir)) {
        MessageBoxW(g_hwnd, L"Blake is running from this folder.\nClose Blake, then click Install again.",
                    L"Blake Setup", MB_OK | MB_ICONWARNING);
        return;
    }
    // A Blake started from another folder owns the single-instance window: launching the new copy
    // would just hand over to it and exit, leaving the old version on screen. Ask to close it first.
    {
        std::wstring targetExe = NormalizePathForCompare(dir + L"\\Blake.exe");
        std::vector<RunningProc> running;
        FindBlakeProcesses(running);
        for (const RunningProc& rp : running) {
            if (NormalizePathForCompare(rp.path) == targetExe) continue;
            std::wstring msg = L"Blake is already running from another folder:\n" + rp.path +
                               L"\n\nClose that Blake first, then click Install again.";
            MessageBoxW(g_hwnd, msg.c_str(), L"Blake Setup", MB_OK | MB_ICONWARNING);
            return;
        }
    }
    bool desktop = IsDlgButtonChecked(g_hwnd, IDC_CHK_DESKTOP) == BST_CHECKED;
    bool start = IsDlgButtonChecked(g_hwnd, IDC_CHK_START) == BST_CHECKED;

    g_installDir = dir;
    ShowPage(1);
    std::wstring err;
    if (!InstallAll(g_hwnd, dir, desktop, start, false, err)) {
        MessageBoxW(g_hwnd, err.c_str(), L"Blake Setup", MB_OK | MB_ICONERROR);
        ShowPage(0);
        return;
    }
    ShowPage(2);
}

static void Finish() {
    bool launch = IsDlgButtonChecked(g_hwnd, IDC_CHK_LAUNCH) == BST_CHECKED;
    std::wstring target = g_installDir + L"\\Blake.exe";
    if (launch && FileExists(target)) {
        ShellExecuteW(nullptr, L"open", target.c_str(), nullptr, g_installDir.c_str(), SW_SHOWNORMAL);
    }
    DestroyWindow(g_hwnd);
}

static HWND MakeCtl(const wchar_t* cls, const wchar_t* text, DWORD style, int x, int y, int w, int h,
                    int id, HFONT font) {
    HWND c = CreateWindowExW(0, cls, text, WS_CHILD | style, S(x), S(y), S(w), S(h), g_hwnd,
                             reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), g_inst, nullptr);
    if (c && font) SendMessageW(c, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    return c;
}

static void CreateControls(HWND hwnd) {
    HINSTANCE inst = g_inst;
    (void)inst;
    MakeCtl(L"STATIC", L"Welcome to Blake Setup", WS_VISIBLE, 28, 90, 540, 28, IDC_HEAD_OPT, g_fontHead);
    MakeCtl(L"STATIC", L"Setup will install Blake, a fast web browser for Windows.\nClick Install to continue, or Cancel to exit.",
            WS_VISIBLE, 28, 124, 544, 44, IDC_BODY_OPT, g_font);
    MakeCtl(L"STATIC", L"Install Blake in:", WS_VISIBLE, 28, 184, 300, 18, IDC_DIR_LABEL, g_font);
    MakeCtl(L"EDIT", L"", WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL, 28, 206, 452, 24, IDC_DIR_EDIT, g_font);
    MakeCtl(L"BUTTON", L"Browse...", WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON, 488, 204, 84, 27, IDC_BROWSE, g_font);
    MakeCtl(L"BUTTON", L"Create a desktop shortcut", WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX, 28, 248, 300, 22, IDC_CHK_DESKTOP, g_font);
    MakeCtl(L"BUTTON", L"Create a Start Menu shortcut", WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX, 28, 274, 300, 22, IDC_CHK_START, g_font);
    std::wstring note = L"Needs the Microsoft Edge WebView2 Runtime (included with Windows 11 and up-to-date Windows 10).";
    if (!RegGetString(HKEY_CURRENT_USER, kUninstallKey, L"InstallLocation").empty()) {
        note = L"Blake is already installed. Installing again replaces the app files and keeps your profile data.";
    }
    MakeCtl(L"STATIC", note.c_str(), WS_VISIBLE, 28, 312, 544, 40, IDC_NOTE, g_font);

    MakeCtl(L"STATIC", L"Installing Blake", 0, 28, 90, 540, 28, IDC_HEAD_PROG, g_fontHead);
    MakeCtl(L"STATIC", L"Preparing...", 0, 28, 150, 544, 20, IDC_STATUS, g_font);
    HWND prog = MakeCtl(L"msctls_progress32", L"", 0, 28, 180, 544, 20, IDC_PROGRESS, nullptr);
    if (prog) SendMessageW(prog, PBM_SETRANGE32, 0, PayloadCount());

    MakeCtl(L"STATIC", L"Blake is installed", 0, 28, 90, 540, 28, IDC_HEAD_DONE, g_fontHead);
    MakeCtl(L"STATIC", L"", 0, 28, 124, 544, 130, IDC_BODY_DONE, g_font);
    MakeCtl(L"BUTTON", L"Launch Blake now", 0 | WS_TABSTOP | BS_AUTOCHECKBOX, 28, 286, 300, 22, IDC_CHK_LAUNCH, g_font);

    MakeCtl(L"BUTTON", L"Install", WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON, 476, 366, 96, 30, IDOK, g_font);
    MakeCtl(L"BUTTON", L"Cancel", WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON, 380, 366, 88, 30, IDCANCEL, g_font);

    CheckDlgButton(hwnd, IDC_CHK_DESKTOP, BST_CHECKED);
    CheckDlgButton(hwnd, IDC_CHK_START, BST_CHECKED);
    CheckDlgButton(hwnd, IDC_CHK_LAUNCH, BST_CHECKED);
    // Upgrade in place: reuse the folder Blake is already installed in when it is a full path.
    std::wstring existing = NormalizeDir(RegGetString(HKEY_CURRENT_USER, kUninstallKey, L"InstallLocation"));
    std::wstring initialDir = DefaultInstallDir();
    if (!existing.empty() && IsAbsolute(existing)) initialDir = existing;
    SetDlgItemTextW(hwnd, IDC_DIR_EDIT, initialDir.c_str());
}

static void PaintBanner(HDC dc) {
    RECT rc;
    GetClientRect(g_hwnd, &rc);
    RECT banner = {0, 0, rc.right, S(74)};
    FillRect(dc, &banner, g_brushBanner);
    RECT accent = {0, S(74), rc.right, S(78)};
    FillRect(dc, &accent, g_brushAccent);
    SetBkMode(dc, TRANSPARENT);
    HFONT old = static_cast<HFONT>(SelectObject(dc, g_fontBanner));
    SetTextColor(dc, RGB(255, 255, 255));
    RECT tr = {S(26), S(13), S(300), S(61)};
    DrawTextW(dc, L"Blake", -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dc, g_fontBannerSmall);
    SetTextColor(dc, RGB(160, 190, 240));
    RECT tr2 = {S(260), S(13), rc.right - S(26), S(61)};
    DrawTextW(dc, g_page == 2 ? L"Installed" : L"Setup", -1, &tr2, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dc, old);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:
        g_hwnd = hwnd;
        g_font = MakeFont(9, FW_NORMAL);
        g_fontBold = MakeFont(9, FW_SEMIBOLD);
        g_fontHead = MakeFont(15, FW_SEMIBOLD);
        g_fontBanner = MakeFont(24, FW_BOLD);
        g_fontBannerSmall = MakeFont(11, FW_NORMAL);
        g_brushBanner = CreateSolidBrush(RGB(18, 13, 10));
        g_brushAccent = CreateSolidBrush(RGB(125, 183, 255));
        g_brushBg = CreateSolidBrush(GetSysColor(COLOR_BTNFACE));
        CreateControls(hwnd);
        g_page = 0;
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        PaintBanner(dc);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_CTLCOLORSTATIC: {
        HDC dc = reinterpret_cast<HDC>(wParam);
        HWND child = reinterpret_cast<HWND>(lParam);
        int id = GetDlgCtrlID(child);
        if (id == IDC_NOTE || id == IDC_STATUS || id == IDC_BODY_OPT || id == IDC_BODY_DONE) {
            SetTextColor(dc, RGB(72, 72, 72));
        }
        SetBkColor(dc, GetSysColor(COLOR_BTNFACE));
        return reinterpret_cast<LRESULT>(g_brushBg);
    }
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == IDC_BROWSE) {
            BrowseFolder();
            return 0;
        }
        if (id == IDOK) {
            if (g_page == 0) StartInstall();
            else if (g_page == 2) Finish();
            return 0;
        }
        if (id == IDCANCEL) {
            if (g_page != 1) DestroyWindow(hwnd);
            return 0;
        }
        return 0;
    }
    case WM_CLOSE:
        if (g_page == 1) return 0;
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        if (g_font) DeleteObject(g_font);
        if (g_fontBold) DeleteObject(g_fontBold);
        if (g_fontHead) DeleteObject(g_fontHead);
        if (g_fontBanner) DeleteObject(g_fontBanner);
        if (g_fontBannerSmall) DeleteObject(g_fontBannerSmall);
        if (g_brushBanner) DeleteObject(g_brushBanner);
        if (g_brushAccent) DeleteObject(g_brushAccent);
        if (g_brushBg) DeleteObject(g_brushBg);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void CenterWindow(HWND hwnd) {
    RECT rc;
    GetWindowRect(hwnd, &rc);
    RECT wa;
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    int x = wa.left + ((wa.right - wa.left) - w) / 2;
    int y = wa.top + ((wa.bottom - wa.top) - h) / 2;
    SetWindowPos(hwnd, nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

static int RunWizard() {
    INITCOMMONCONTROLSEX icc = {sizeof(icc), ICC_PROGRESS_CLASS | ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&icc);

    HDC screen = GetDC(nullptr);
    g_dpi = GetDeviceCaps(screen, LOGPIXELSX);
    ReleaseDC(nullptr, screen);
    if (g_dpi < 96) g_dpi = 96;

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = g_inst;
    wc.hIcon = LoadIconW(g_inst, MAKEINTRESOURCEW(1));
    wc.hIconSm = wc.hIcon;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
    wc.lpszClassName = L"BlakeSetupWindow";
    if (!RegisterClassExW(&wc)) return 1;

    DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN;
    RECT rc = {0, 0, S(600), S(416)};
    AdjustWindowRectEx(&rc, style, FALSE, 0);
    HWND hwnd = CreateWindowExW(0, wc.lpszClassName, L"Blake Setup", style, 0, 0, rc.right - rc.left,
                                rc.bottom - rc.top, nullptr, nullptr, g_inst, nullptr);
    if (!hwnd) return 1;
    CenterWindow(hwnd);
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!IsDialogMessageW(hwnd, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    return 0;
}

// Update hand-off: wait for the old Blake process to exit (at most 30 s), then until no Blake
// runs from the install folder any more (its WebView2 helpers can take a moment to go away).
static void WaitForUpdateTurn(DWORD pid, const std::wstring& dir) {
    if (pid != 0) {
        HANDLE h = OpenProcess(SYNCHRONIZE, FALSE, pid);
        if (h) {
            WaitForSingleObject(h, 30000);
            CloseHandle(h);
        }
    }
    for (int i = 0; i < 50 && BlakeRunningFrom(dir); ++i) Sleep(200);
}

// Silent installs / updates append what happened to %TEMP%\BlakeUpdate\install.log so a failed
// in-app update can be diagnosed after the fact. Logging is best effort and never fails the install.
static std::wstring UpdateLogPath() {
    wchar_t buf[MAX_PATH] = {};
    DWORD n = GetEnvironmentVariableW(L"TEMP", buf, MAX_PATH);
    std::wstring dir = (n > 0 && n < MAX_PATH) ? buf : L"";
    if (dir.empty()) return L"";
    dir += L"\\BlakeUpdate";
    CreateDirectoryW(dir.c_str(), nullptr);
    return dir + L"\\install.log";
}

static void LogLine(const std::wstring& line) {
    static std::wstring path = UpdateLogPath();
    if (path.empty()) return;
    HANDLE f = CreateFileW(path.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                           OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    SYSTEMTIME st;
    GetLocalTime(&st);
    wchar_t ts[40];
    swprintf(ts, 40, L"%04d-%02d-%02d %02d:%02d:%02d ", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    std::wstring s = std::wstring(ts) + line + L"\r\n";
    DWORD written = 0;
    WriteFile(f, s.data(), static_cast<DWORD>(s.size() * sizeof(wchar_t)), &written, nullptr);
    CloseHandle(f);
}

// A failed update must never leave the user with no browser: restart the installed Blake if asked
// and, for the in-app update flow (waitPid != 0), say what went wrong.
static void NotifyUpdateFailure(DWORD waitPid, const std::wstring& dir, bool relaunch, const std::wstring& err) {
    if (relaunch) {
        std::wstring target = dir + L"\\Blake.exe";
        if (FileExists(target)) ShellExecuteW(nullptr, L"open", target.c_str(), nullptr, dir.c_str(), SW_SHOWNORMAL);
    }
    if (waitPid != 0) {
        std::wstring log = UpdateLogPath();
        std::wstring msg = L"Blake could not be updated.\n\n" + err;
        if (!log.empty()) msg += L"\n\nDetails: " + log;
        MessageBoxW(nullptr, msg.c_str(), L"Blake Update", MB_OK | MB_ICONERROR);
    }
}

static int SilentInstall(const std::wstring& dirArg, DWORD waitPid, bool relaunch, bool updateMode) {
    std::wstring dir = dirArg.empty() ? DefaultInstallDir() : NormalizeDir(dirArg);
    if (dir.empty() || !IsAbsolute(dir)) {
        LogLine(L"silent install aborted: invalid install folder");
        NotifyUpdateFailure(waitPid, dir, relaunch, L"The install folder path is invalid.");
        return 2;
    }
    LogLine(L"silent install start: version=" + std::wstring(kAppVersion) + L" dir=" + dir +
            L" waitPid=" + std::to_wstring(waitPid) + L" relaunch=" + (relaunch ? L"1" : L"0") +
            L" update=" + (updateMode ? L"1" : L"0"));
    WaitForUpdateTurn(waitPid, dir);
    if (BlakeRunningFrom(dir)) {
        // The old process did not exit in time. Stop only Blake.exe instances running from this
        // exact folder (never any copy elsewhere), then give their WebView2 helpers a moment.
        LogLine(L"Blake still running from install folder; terminating it");
        if (!TerminateBlakeFrom(dir)) {
            LogLine(L"could not stop Blake from install folder; update aborted (exit 3)");
            NotifyUpdateFailure(waitPid, dir, relaunch,
                                L"Blake is still running from the install folder, so its files could not be replaced.");
            return 3;
        }
        for (int i = 0; i < 25 && BlakeRunningFrom(dir); ++i) Sleep(200);
        if (BlakeRunningFrom(dir)) {
            LogLine(L"Blake restarted from install folder during update; aborted (exit 3)");
            NotifyUpdateFailure(waitPid, dir, relaunch,
                                L"Blake is still running from the install folder, so its files could not be replaced.");
            return 3;
        }
    }
    std::wstring err;
    if (!InstallAll(nullptr, dir, true, true, updateMode, err)) {
        std::wstring oneLine = err;
        for (size_t i = 0; i < oneLine.size(); ++i) {
            if (oneLine[i] == L'\r' || oneLine[i] == L'\n') oneLine[i] = L' ';
        }
        LogLine(L"install failed (exit 4): " + oneLine);
        NotifyUpdateFailure(waitPid, dir, relaunch, err);
        return 4;
    }
    LogLine(L"install ok: Blake.exe reports version " + FileVersionString(dir + L"\\Blake.exe") +
            L"; uninstall entry " + kAppVersion);
    if (relaunch) {
        std::wstring target = dir + L"\\Blake.exe";
        if (FileExists(target)) ShellExecuteW(nullptr, L"open", target.c_str(), nullptr, dir.c_str(), SW_SHOWNORMAL);
    }
    return 0;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int) {
    g_inst = inst;
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

    bool silent = false, relaunch = false, updateMode = false;
    std::wstring dirArg;
    DWORD waitPid = 0;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    for (int i = 1; i < argc; ++i) {
        if (_wcsicmp(argv[i], L"/S") == 0 || _wcsicmp(argv[i], L"-S") == 0) silent = true;
        else if (_wcsnicmp(argv[i], L"/D=", 3) == 0) dirArg = argv[i] + 3;
        else if (_wcsnicmp(argv[i], L"/WAIT=", 6) == 0) waitPid = static_cast<DWORD>(wcstoul(argv[i] + 6, nullptr, 10));
        else if (_wcsicmp(argv[i], L"/R") == 0) relaunch = true;
        else if (_wcsicmp(argv[i], L"/U") == 0) updateMode = true;
    }
    if (argv) LocalFree(argv);

    int rc = silent ? SilentInstall(dirArg, waitPid, relaunch, updateMode) : RunWizard();
    CoUninitialize();
    return rc;
}
