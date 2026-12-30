// Blake Uninstaller: removes the installed app files, shortcuts and the uninstall entry.
// Profile data (%LOCALAPPDATA%\LiteBrowser) is kept unless the user ticks the checkbox
// (or passes /DELETEDATA in silent mode).
// Silent mode: uninstall.exe /S [/DELETEDATA]
#include "common.h"
#include "../../native/src/little_reg.h"
#include <shellapi.h>
#include <shlwapi.h>
#include <objbase.h>

#include <string>

using namespace blake;

static HINSTANCE g_inst;
static HWND g_hwnd;
static int g_dpi = 96;
static HFONT g_font, g_fontHead, g_fontBanner, g_fontBannerSmall;
static HBRUSH g_brushBanner, g_brushAccent, g_brushBg;
static std::wstring g_dir;

enum {
    IDC_HEAD = 1001, IDC_INFO = 1002, IDC_CHK_DATA = 1003, IDC_NOTE = 1004
};

static int S(int v) { return MulDiv(v, g_dpi, 96); }

static HFONT MakeFont(int pt, int weight) {
    return CreateFontW(-MulDiv(pt, g_dpi, 72), 0, 0, 0, weight, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                       DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
}

static std::wstring ModuleDir() {
    wchar_t buf[MAX_PATH] = {};
    DWORD n = GetModuleFileNameW(nullptr, buf, MAX_PATH);
    std::wstring s(buf, n);
    size_t p = s.find_last_of(L'\\');
    return p == std::wstring::npos ? s : s.substr(0, p);
}

static void RemoveShortcuts() {
    std::wstring d = DesktopShortcutPath();
    if (!d.empty()) DeleteFileW(d.c_str());
    std::wstring s = StartMenuShortcutPath();
    if (!s.empty()) DeleteFileW(s.c_str());
}

static void RemoveDataDir() {
    std::wstring data = DataDir();
    if (data.empty() || !DirExists(data)) return;
    std::wstring from = data + L'\0';  // double-null terminated
    from.push_back(L'\0');
    SHFILEOPSTRUCTW op = {};
    op.wFunc = FO_DELETE;
    op.pFrom = from.c_str();
    op.fFlags = FOF_SILENT | FOF_NOCONFIRMATION | FOF_NOERRORUI | FOF_NOCONFIRMMKDIR;
    SHFileOperationW(&op);
}

// Deletes the installed files (except this uninstaller) and asks cmd to remove the folder
// after this process exits.
static void RemoveAppFiles(const std::wstring& dir) {
    const PayloadItem* items = PayloadItems();
    for (int i = 0; i < PayloadCount(); ++i) {
        if (items[i].resId == kResUninstall) continue;
        DeleteFileW((dir + L"\\" + items[i].name).c_str());
    }
    SetEnvironmentVariableW(L"BLAKE_DIR", dir.c_str());
    std::wstring cmd = L"cmd.exe /d /c \"ping -n 3 127.0.0.1 >nul & rmdir /s /q \"%BLAKE_DIR%\"\"";
    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi = {};
    if (CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}

static bool DoRemove(bool deleteData) {
    if (BlakeRunningFrom(g_dir)) return false;
    RemoveShortcuts();
    // Removes the Default apps registration only when it points at this copy of Blake.
    lbreg::UnregisterBrowser(g_dir + L"\\Blake.exe");
    lbreg::UnregisterLittleBrowser(g_dir + L"\\Blake.exe");
    SHDeleteKeyW(HKEY_CURRENT_USER, kUninstallKey);
    if (deleteData) RemoveDataDir();
    RemoveAppFiles(g_dir);
    return true;
}

static HWND MakeCtl(const wchar_t* cls, const wchar_t* text, DWORD style, int x, int y, int w, int h, int id, HFONT font) {
    HWND c = CreateWindowExW(0, cls, text, WS_CHILD | style, S(x), S(y), S(w), S(h), g_hwnd,
                             reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), g_inst, nullptr);
    if (c && font) SendMessageW(c, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    return c;
}

static void UninstallClicked() {
    if (BlakeRunningFrom(g_dir)) {
        MessageBoxW(g_hwnd, L"Blake is running.\nClose all Blake windows, then click Uninstall again.",
                    L"Blake Uninstaller", MB_OK | MB_ICONWARNING);
        return;
    }
    bool deleteData = IsDlgButtonChecked(g_hwnd, IDC_CHK_DATA) == BST_CHECKED;
    if (deleteData) {
        std::wstring msg = L"Delete all Blake profile data?\n\n" + DataDir() +
                           L"\n\nSaved passwords, history, bookmarks and settings will be removed. This cannot be undone.";
        if (MessageBoxW(g_hwnd, msg.c_str(), L"Blake Uninstaller", MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) != IDYES) {
            return;
        }
    }
    if (!DoRemove(deleteData)) {
        MessageBoxW(g_hwnd, L"Blake could not be removed. Close all Blake windows and try again.",
                    L"Blake Uninstaller", MB_OK | MB_ICONERROR);
        return;
    }
    MessageBoxW(g_hwnd, L"Blake has been removed from your computer.", L"Blake Uninstaller",
                MB_OK | MB_ICONINFORMATION);
    DestroyWindow(g_hwnd);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        g_hwnd = hwnd;
        g_font = MakeFont(9, FW_NORMAL);
        g_fontHead = MakeFont(14, FW_SEMIBOLD);
        g_fontBanner = MakeFont(24, FW_BOLD);
        g_fontBannerSmall = MakeFont(11, FW_NORMAL);
        g_brushBanner = CreateSolidBrush(RGB(18, 13, 10));
        g_brushAccent = CreateSolidBrush(RGB(125, 183, 255));
        g_brushBg = CreateSolidBrush(GetSysColor(COLOR_BTNFACE));

        MakeCtl(L"STATIC", L"Remove Blake from your computer", WS_VISIBLE, 26, 92, 488, 26, IDC_HEAD, g_fontHead);
        std::wstring info = L"Blake will be removed from:\n" + g_dir;
        MakeCtl(L"STATIC", info.c_str(), WS_VISIBLE, 26, 126, 488, 40, IDC_INFO, g_font);
        MakeCtl(L"BUTTON", L"Also delete my Blake profile data", WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX,
                26, 180, 488, 22, IDC_CHK_DATA, g_font);
        std::wstring note = L"Profile folder: " + DataDir() +
                            L"\nDeleting it removes saved passwords, history, bookmarks and settings.";
        MakeCtl(L"STATIC", note.c_str(), WS_VISIBLE, 44, 204, 470, 40, IDC_NOTE, g_font);
        MakeCtl(L"BUTTON", L"Uninstall", WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON, 400, 270, 100, 30, IDOK, g_font);
        MakeCtl(L"BUTTON", L"Cancel", WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON, 304, 270, 88, 30, IDCANCEL, g_font);
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);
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
        RECT tr2 = {S(240), S(13), rc.right - S(26), S(61)};
        DrawTextW(dc, L"Uninstall", -1, &tr2, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        SelectObject(dc, old);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_CTLCOLORSTATIC: {
        HDC dc = reinterpret_cast<HDC>(wParam);
        HWND child = reinterpret_cast<HWND>(lParam);
        if (GetDlgCtrlID(child) == IDC_NOTE) SetTextColor(dc, RGB(72, 72, 72));
        SetBkColor(dc, GetSysColor(COLOR_BTNFACE));
        return reinterpret_cast<LRESULT>(g_brushBg);
    }
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == IDOK) {
            UninstallClicked();
            return 0;
        }
        if (id == IDCANCEL) {
            DestroyWindow(hwnd);
            return 0;
        }
        return 0;
    }
    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        if (g_font) DeleteObject(g_font);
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

static int RunUninstaller() {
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
    wc.lpszClassName = L"BlakeUninstallWindow";
    if (!RegisterClassExW(&wc)) return 1;

    DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN;
    RECT rc = {0, 0, S(540), S(326)};
    AdjustWindowRectEx(&rc, style, FALSE, 0);
    HWND hwnd = CreateWindowExW(0, wc.lpszClassName, L"Blake Uninstaller", style, 0, 0, rc.right - rc.left,
                                rc.bottom - rc.top, nullptr, nullptr, g_inst, nullptr);
    if (!hwnd) return 1;
    RECT wr;
    GetWindowRect(hwnd, &wr);
    RECT wa;
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
    int x = wa.left + ((wa.right - wa.left) - (wr.right - wr.left)) / 2;
    int y = wa.top + ((wa.bottom - wa.top) - (wr.bottom - wr.top)) / 2;
    SetWindowPos(hwnd, nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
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

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int) {
    g_inst = inst;
    g_dir = ModuleDir();
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

    bool silent = false;
    bool deleteData = false;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    for (int i = 1; i < argc; ++i) {
        if (_wcsicmp(argv[i], L"/S") == 0 || _wcsicmp(argv[i], L"-S") == 0) silent = true;
        if (_wcsicmp(argv[i], L"/DELETEDATA") == 0) deleteData = true;
    }
    if (argv) LocalFree(argv);

    int rc = 0;
    if (silent) {
        rc = DoRemove(deleteData) ? 0 : 3;
    } else {
        rc = RunUninstaller();
    }
    CoUninitialize();
    return rc;
}
