#pragma once

#include <string>
#include <vector>

namespace lb {

struct ChromeExtMeta {
    std::wstring id;          // WebView2 / Chromium extension ID (or CWS ID before registration)
    std::wstring cws_id;      // Original 32-char Chrome Web Store ID (if installed from CWS)
    std::wstring name;
    std::wstring version;
    std::wstring description;
    std::wstring folder;      // Absolute path to unpacked extension directory
    std::wstring popup_path;  // Relative path e.g. "popup.html" (optional)
    std::wstring options_path;// Relative path e.g. "options.html" (optional)
    std::wstring icon_data_uri; // data:image/...;base64,... (optional)
    std::vector<std::wstring> permissions;
    std::vector<std::wstring> host_permissions;
    bool enabled = true;
};

// Validates and extracts a 32-character Chrome Web Store extension ID (a-p)
// from a bare ID or a chromewebstore.google.com / chrome.google.com/webstore URL.
std::wstring ExtractChromeExtId(const std::wstring& input);

// True if the URL is a Chrome Web Store page allowed to trigger installs.
bool IsChromeWebStoreUrl(const std::wstring& url);

// Reads manifest.json (and resolves __MSG_*__ locale strings, icons, popup, options)
// from an unpacked extension directory. Returns true if manifest.json was found.
bool ReadChromeExtMeta(const std::wstring& folder, ChromeExtMeta* out);

// Downloads a CRX package from Google's Chrome Web Store update endpoint to crx_path.
// prod_version should be a dotted Chromium version like L"134.0.0.0".
bool DownloadCwsCrx(const std::wstring& ext_id,
                    const std::wstring& prod_version,
                    const std::wstring& crx_path,
                    std::wstring* out_error);

// Strips CRX2/CRX3 header (or accepts a plain ZIP), extracts into dest_dir using
// Windows tar.exe, removes _metadata if present, locates manifest.json (handling
// a single wrapper subfolder), and returns the final extension folder path.
bool UnpackCrxOrZip(const std::wstring& archive_path,
                    const std::wstring& dest_dir,
                    std::wstring* out_ext_dir,
                    std::wstring* out_error);

// Recursively deletes a directory and its contents.
bool DeleteDirRecursive(const std::wstring& dir);

// Returns true if path is inside parent_dir (case-insensitive prefix check).
bool IsPathInsideDir(const std::wstring& path, const std::wstring& parent_dir);

// Opens a Windows folder picker dialog (for Load unpacked).
std::wstring BrowseForExtFolder(void* hwnd_ptr);

// Opens a Windows file picker dialog for .crx / .zip extension packages.
std::wstring BrowseForExtPackage(void* hwnd_ptr);

// Opens a Windows file picker dialog for a background image.
std::wstring BrowseForImageFile(void* hwnd_ptr);

// Opens a Windows folder picker dialog for a slideshow image album.
std::wstring BrowseForImageFolder(void* hwnd_ptr);

} // namespace lb
