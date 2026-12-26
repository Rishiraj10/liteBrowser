# Blake architecture

Blake is one native executable (`Blake.exe`) plus two small Rust DLLs. The
executable owns the windows, the WebView2 controllers and the browser data; the
DLLs own the two pieces of logic that benefit most from a dedicated engine: ad
blocking (`shieldscore.dll`) and wallpaper slideshows (`wallscore.dll`).

```text
+--------------------------------------------------------------+
|  Blake.exe  (C++17, Win32, no runtime dependencies)          |
|                                                              |
|  app.cpp            windows, tabs, WebView2, IPC, features   |
|  web_ui.h           embedded HTML/CSS/JS pages               |
|  close_ui.h / perm_ui.h / restore_ui.h   native prompt pages |
|  chrome_ext.cpp     Chrome Web Store extensions              |
|  extensions.cpp     userscripts (.user.js)                   |
|  filters.cpp        host / URL filter helpers                |
|  injected.h         page-injected scripts                    |
|  shields_bridge     FFI wrapper  --->  shieldscore.dll (Rust)|
|  wall_bridge        FFI wrapper  --->  wallscore.dll   (Rust)|
|  cloud_sync.cpp     OAuth + Firebase + Google Drive sync     |
+--------------------------------------------------------------+
        |  ICoreWebView2 (COM)                | WinHTTP / Crypto / DPAPI
        v                                     v
   Microsoft Edge WebView2 Runtime       Google / Firebase / Drive
   (one controller per tab)
```

## Process and window model

- **One process.** `Blake.exe` creates all windows and owns a single WebView2
  environment for the normal profile and, when an incognito window is open, a
  second environment with a temporary user-data folder.
- **Chrome layer.** The toolbar, tab strip, address bar, bookmarks bar, menus and
  sidebars are HTML pages rendered in WebView2 controllers laid over or beside the
  content controllers: a top strip, an optional vertical tab sidebar window, and
  popup windows for menus, the Shields panel, the site-controls popup and toasts.
  The content area is one controller per tab.
- **Rounded frame.** When the rounded page frame is enabled, the top layer spans
  the whole window and its window region is cut out around the page rectangle, so
  the wallpaper and glass frame are drawn around the page without intercepting
  clicks meant for it.
- **Single instance.** A named mutex (`Local\LiteBrowser.SingleInstance.v2`)
  keeps one browser process; new launches hand their URL to the running process.
  Window class names keep the `LiteBrowser.*` prefix for the same reason.
- **Tabs.** Every tab is an `ICoreWebView2Controller` + `ICoreWebView2`. Background
  tabs are hidden and suspended. Tab state (URL, title, favicon, back/forward,
  pinned, group, container, mute, hibernation) lives in `app.cpp`.
- **Memory Saver.** When `memory_saver` is on (the default), `StartEnvironment()`
  appends `--renderer-process-limit=1` to the WebView2 browser arguments, so the
  toolbar, New Tab and page WebViews share one renderer process. Hidden tabs are
  hidden with `put_IsVisible(FALSE)` and suspended with `TrySuspend` according to
  `memory_level` (Moderate: low memory priority only; Balanced: 30 s grace period
  then suspend after an audio/video check; Maximum: suspend as soon as hidden, and
  hibernate every non-audio, non-kept tab while the window is minimized, the active
  tab included, resuming it in `Layout()` on restore). A 2 s timer (`kTimerIdle`,
  `OnIdleMemTimer()`) switches every WebView to WebView2's low memory usage target
  level while Blake is minimized, unfocused or has had no input for 30 s, and back
  to normal for the toolbar, sidebar and visible tabs when it is in the foreground
  and in use. Turning Memory Saver off also removes the renderer limit (takes effect
  on the next start because the arguments are fixed when the environment is made).
- **Incognito.** Incognito windows use their own WebView2 environment and a
  temporary user-data folder (`%TEMP%\Blake-Incognito-<pid>`), never read or write
  cloud sync state, and drop their data when the last incognito window closes.
- **Workspace windows.** Each workspace opens in its own process (`Blake.exe --workspace=<id>`, window title `Blake Workspace — <name>`, same `LiteBrowser.MainWindow.V2` class). The Workspaces popup (`#btnWorkspaces`, a borderless icon button after the profile icon: no border ring, same hover/active tint as the other toolbar icons, new window-with-sidebar glyph) creates workspaces and asks the app to launch one; `LaunchWorkspaceWindow` looks for an existing window with that title first (`FindWindowW`), restores it and brings it to the front, so there is one window per workspace. When a workspace is opened from the normal window (`workspace_id_` empty) the normal window is minimized (`SW_MINIMIZE`) and stays open; opening one from another workspace window leaves that window as it is (switching never closes or minimizes the current workspace). A workspace window never touches `session.txt`, closes immediately without a prompt, and opens whatever `workspaces.txt` holds for it, adding one New Tab when the set is empty.
- **Workspace identity and look.** A workspace window carries the `ws-window` body class, shows a `WORKSPACE` pill (`.ws-pill`, styled like the `INCOGNITO` pill, never both — the incognito window hides the workspace pill and the Workspaces button) and its profile avatar shows the workspace initial. Tabs and saved records are matched by a canonical URL key (`WsUrlKey` in `app.cpp`, `WsUrlKeyA` in `cloud_sync.cpp`): trimmed, `#fragment` dropped, scheme and host lowercased, `http` = `https`, default `:80`/`:443`, leading `www.`, and a trailing `/` on non-root paths stripped, empty path = `/`, query kept exact. One page therefore has one record; when two variants of the same key meet, the cleaner URL wins (`WsBetterUrl`: https first, then the case-insensitively smaller string). `ws_opened_keys_` records every key the window has handled, so a URL variant, redirect or closed tab is never re-opened by `WorkspaceOpenMissingTabs`. On start, a `workspaces.txt` that still contains duplicate or URL-variant tab lines is folded and rewritten once in canonical form (`ReadWorkspacesFile` reports it through its `folded` flag).
- **Per-workspace profile and settings (isolated data folder).** Every workspace window is routed to its own data folder: `OnCreate` sets `root_data_dir_ = ResolveAppDataDir()` and then `data_dir_ = root_data_dir_\workspaces\<id>`, so its whole profile lives there — `settings.txt`, `history.txt`, `bookmarks.txt`, `pinned.txt`, `siteperms.txt`, `permdevices.txt`, `downloads.txt`, `containers.txt`, `extensions\` + `extensions-state.txt`, `chrome_extensions\` + `chrome-extensions.txt`, `adblock-extra.txt`, Shields data, `ui\wallpapers\` and its own `WebView2\` user data folder (separate browser process, so cookies, logins, localStorage and cache are its own; for the `LB_WV2_DEBUG_PORT` test hook a workspace derives its port as base + 2 + last-4-hex % 400). The shared root folder keeps only `workspaces.txt`, Blake Cloud Service state (`sync_*.json`), the normal profile and the synced overlay lines `ws.<16 hex workspace id>.<key>` in the root `settings.txt`; every registry and cloud call uses `root_data_dir_` (sync jobs still run in workspace windows against the root folder) and clearing history in a workspace never touches the cloud copy. `LoadSettings` in a workspace starts from the workspace default look (`WsApplyDefaultLook`: dark, `#0C140B`/`#23391B`/`#A3E635`, clear glass, smooth motion, dynamic layout, centred address bar, minimal URL, address progress), reads its own `settings.txt` (ignoring `ws.*` lines), then lays this workspace's overlay lines from the root `settings.txt` on top, so look/settings pulled from Blake Cloud Service apply on the next start; when its own `settings.txt` is missing it saves the defaults and refreshes the overlay. `SaveSettings` writes the full set to the workspace's own `settings.txt` and then calls `PersistWorkspaceSettings`, which mirrors the same keys as `ws.<id>.*` lines into the root `settings.txt` for cloud sync (other workspaces' lines and global keys are preserved). The normal window ignores `ws.*` lines. Deleting a workspace strips its overlay, removes `workspaces\<id>` (`DeleteDirRecursive`, retried while its window closes), the closing workspace process removes its own folder when its workspace is gone, and every non-incognito window sweeps orphan `workspaces\<id>` folders on start (`WsRemoveOrphanDataDirs`). Local workspace files are not encrypted at rest; only the cloud copy is. The Settings page opened inside a workspace runs in workspace-profile mode (`ws-profile` body class, `BuildSettingsPageJson` carries `workspaceId`/`workspaceName`): the profile hero shows a workspace-only subtitle, a rename row (`wsrename` → `RenameWorkspace`, a settings-tab message handled in the `t->is_settings` branch, not `ExecuteMenuAction`) edits the name and window title, the theme target is a single Workspace button (`#thTargetWs`, reset goes to the workspace defaults) and rows marked `data-wshide` (cloud, containers, incognito, bookmarks) are hidden.
- **Switching workspaces.** Workspace windows also open the Workspaces popup (`workspacesEnabled` is `!incognito_`): the popup lists every workspace, marks the window's own workspace `Current · N tabs` (no chevron, title `Current workspace`) and offers `Switch to <name>` for the others. `wsopen` launches or focuses the chosen workspace window and leaves the current one untouched; `wscreate` / `wsclearerr` live in `OnSubmenuMessage` with the popup, while `wsrename` comes from the settings tab.
- **Managing workspaces from Settings.** The Settings page has a Workspaces nav item and section (`data-sec="workspaces"`, `#secWorkspaces`, marked `data-noinc` so `body.incognito [data-noinc]` hides it and `showSection` redirects to appearance in incognito). It is not `data-wshide`, so it is available in normal and workspace-profile Settings. `BuildSettingsPageJson` carries "workspaces" (`WorkspacesSettingsJson`: the canonical list from `workspaces.txt` with saved-tab count and `current` flag, `[]` in incognito) plus "wsError" (`settings_ws_error_`, the last create/delete error shown inline). The section renders the list from that data (`renderWsSettings`): Open sends `wsopen` (the workspace's own row shows a disabled Current button), Delete arms on the first click (`Confirm delete`) and sends `wsdelete` on the second. `wscreate` / `wsdelete` / `wsopen` from the settings tab are handled in the `t->is_settings` branch next to `wsrename`, ignored in incognito. `DeleteWorkspace` removes the W and T records from `workspaces.txt` (cloud sync tombstones it on the next sync), strips `ws.<id>.*` lines from the root `settings.txt`, deletes the workspace's isolated data folder `workspaces\<id>` (retrying while the window closes; anything left behind is swept on the next start), closes any open window of that workspace, and closes the current window if it is that workspace (Shutdown then finds the workspace gone and does not save its tabs back).
- **Containers.** Each container is a named WebView2 profile inside the same
  user-data folder, which isolates cookies and site data from other containers and
  from the default profile. Closing the last tab of a container clears its data.

## Embedded UI

- All HTML/CSS/JS pages are compiled into the executable as string literals
  (`web_ui.h`, `close_ui.h`, `perm_ui.h`, `restore_ui.h`). On first launch and
  after updates the host writes them to `<data>\ui\*.html`; the pages are loaded
  from `file://` URLs into WebView2 controllers.
- The pages are driven by a small JSON state document the host pushes with
  `PostWebMessageAsJson` (theme, layout, settings, tab list, cloud status, Shields
  summary). Pages call back with `send('command', ...)` messages handled by
  `WebMessageReceived` in `app.cpp`.
- **Appearance engine.** Each page embeds the same palette derivation: two
  gradient colours, an accent, glass mode (clear / frosted / solid), brightness and
  light/dark mode produce CSS variables (`--bg`, `--card`, `--accent`, blur, ...).
  Theme state is computed once in the host and broadcast so every window matches.
- **Native prompts.** Permission prompts, the close-confirmation prompt and the
  restore-session prompt are small HTML pages (`perm_ui.h`, `close_ui.h`,
  `restore_ui.h`) rendered in their own borderless popup windows.
- **Source of truth.** `web_ui.h` and the other UI headers are the source; the
  `ui\*.html` copies in the data folder are regenerated on launch and must not be
  edited by hand.

## Shields (`shieldscore.dll`)

The Shields pipeline is split between the WebView2 host and the Rust core:

| Layer | Where | Role |
| --- | --- | --- |
| Settings | `shieldscore/src/settings.rs` | Global and per-site settings, Adblock-Only mode, serialization (`settings.json`) |
| Lists | `shieldscore/src/lists.rs`, `cache.rs`, `store.rs` | Catalog, background download and cache of filter lists, custom lists |
| Engine | `shieldscore/src/engine.rs` | `adblock-rust` engine management and hot-swapping |
| Decision | `shieldscore/src/decision.rs` | Per-request block / allow / redirect decision using party, request type and settings |
| Cosmetic | `shieldscore/src/cosmetic.rs` | Scriptlet and hiding-selector resources |
| FFI | `shieldscore/src/lib.rs` | `extern "C"` API consumed by `shields_bridge.cpp` |
| Host hook | `app.cpp` | `WebResourceRequested` filter, `NavigationStarting` handling, response synthesis |
| Injection | `injected.h`, cosmetic stylesheets | Page scripts: ad pruning, cosmetic hiding, scriptlets, anti-adblock neutralisation |

- `shields_bridge.cpp` loads `shieldscore.dll` from the executable's folder at
  startup and passes the data folder, bundled `catalog.json` and `resources.json`.
  The Rust core stores lists, engine cache and `settings.json` in the data folder
  and posts state updates back to the host through a callback.
- The host registers one `WebResourceRequested` filter for all URLs and asks the
  bridge for a decision per request. Blocked requests are answered with a synthetic
  empty `403` response (so anti-adblock scripts cannot distinguish blocking from a
  server error as easily), redirects and main-frame upgrades are handled by
  cancelling in `NavigationStarting` and re-navigating.
- The Shields panel (`app.cpp`) and Settings > Shields (`web_ui.h`) are views over
  the same core state.
- Known gaps of running Shields on the WebView2 engine are tracked in
  [KNOWN-LIMITS.md](KNOWN-LIMITS.md).

## Extensions and userscripts

- **Chrome extensions** (`chrome_ext.cpp`): the extensions page accepts a Chrome
  Web Store URL or 32-character ID, downloads the CRX from Google's update
  endpoint, unpacks it into `<data>\chrome_extensions\`, and registers the unpacked
  folder with WebView2's extension API. Metadata (name, icons, popup, options,
  permissions) is read from `manifest.json`; pinned extensions get toolbar buttons.
- **Userscripts** (`extensions.cpp`): Tampermonkey-style `.user.js` files in
  `<data>\extensions\`, parsed for `@name`, `@match`, `@include`, `@exclude`,
  `@run-at`, `@enabled`, etc., and injected on document creation by enabled flag.
  No sample script is shipped: a new profile only gets `README.txt`, and an
  untouched copy of the old `example.user.js` sample is deleted on load (copies the
  user edited are kept).

## Blake Cloud Service (`cloud_sync.cpp`)

- **Sign-in:** OAuth 2.0 Authorization Code flow with PKCE over a loopback
  redirect, opened in the user's default browser, exchanged for a Google refresh
  token and then a Firebase session. The Firebase/Google endpoints and keys come
  from `sync_config.json` in the data folder (the user's own project).
- **Threading:** all network and file-format work runs on a cloud worker thread;
  results are applied to the UI thread, which reloads collections from disk when
  records changed.
- **Storage:** per-record files in the hidden Google Drive `appDataFolder`
  (`chg_<device>_<seq>.enc`, `snap_<time>_<device>.enc`, `blake-key.json`) with
  hybrid logical clocks, tombstones and history-clear ranges. Local state lives in
  `sync_meta.json`, sealed tokens and account key in `sync_state.json` (DPAPI).
- **Encryption:** each cloud file is an AES-256-GCM envelope with a fresh nonce.
  The random account key is wrapped with a key derived from the signed-in Google
  account (PBKDF2-HMAC-SHA256) and stored in `blake-key.json`.
- **Workspaces:** workspace metadata and their saved tabs are additive columns (`workspaces`, `wstabs`) in the same schema-1 record files, written by `cloud_sync.cpp` and applied to `workspaces.txt` by `ApplyMerged` (bit 32 in its change mask; the check-and-write runs under the workspaces file mutex and is skipped when the file changed since the sync started, so a tab saved by a workspace window mid-sync is never overwritten — the next sync reconciles the whole union again). A workspace tab's id is derived from the 16-hex workspace id plus the canonical URL key (`WsTabId`), so URL variants fold into one record on merge (`WsFoldTab` keeps the better URL via `WsBetterUrlA`, the newest useful title and the earliest added time). A workspace's saved tab set mirrors the pages open in its window (`App::WorkspaceSyncTabs`): a page whose tab was closed or navigated away is removed from `workspaces.txt` at once, `StampLocal` turns its record into a tombstone that other devices apply by HLC, and opening the page again resurrects the record with a fresh HLC. Per-workspace settings travel in the ordinary settings column as `ws.<id>.<key>` entries; `IsSyncedSettingKey` strips that prefix and then applies the usual device-only exclusions, so they sync under the same rules as global keys.
- **Profiles:** switching accounts while local data exists asks whether to clear,
  merge, or keep both separated; archived profiles live under `<data>\profiles\<uid>\`.
- Full behaviour, setup steps and troubleshooting: [CLOUD_SYNC.md](CLOUD_SYNC.md).

## Wallpapers (`wallscore.dll`)

`wall_bridge.cpp` calls the zero-dependency Rust crate for playlist resolution,
next-picture selection (ring order or shuffle), slideshow wake-up delays and fit
CSS. If `wallscore.dll` is missing the bridge falls back to the same logic in C++
so the browser still runs. The host draws the picture in a layer per WebView
(chrome strip, page, sidebar) so all pieces line up across controllers.

## Permissions and fingerprinting

- Permission prompts (camera, microphone, location, notifications, ...) are
  native-style popups; decisions are remembered per site in `siteperms.txt`.
- Fingerprinting protection and privacy-signal headers (Global Privacy Control,
  Do Not Track) are applied through injected document-start scripts and WebView2
  request headers.

## Data folder

Default `%LOCALAPPDATA%\LiteBrowser` (`LB_DATA_DIR` overrides):

| File / folder | Owner | Contents |
| --- | --- | --- |
| `settings.txt` | host | Core settings of the normal profile (layout, theme, startup, search, downloads, ...); also carries the synced per-workspace overlay lines `ws.<id>.<key>` |
| `bookmarks.txt`, `shortcuts.txt`, `history.txt`, `session.txt`, `pinned.txt`, `siteperms.txt`, `downloads.txt`, `containers.txt` | host | Collections and state |
| `workspaces.txt` | host | Named workspaces (`W<TAB>id<TAB>createdMs<TAB>name`) and their saved tabs (`T<TAB>wsid<TAB>addedMs<TAB>url<TAB>title`), CRLF. Shared by every process: all read-modify-write access runs under the named mutex `Local\Blake.WorkspacesFile.v1` (`cloud::kWsFileMutexName`); writes are atomic. Reads fold the file to one record per workspace and one tab per canonical URL key (`WsUrlKey`); a workspace window that starts from a file with duplicate or URL-variant tab lines rewrites it once in folded, canonically ordered form |
| `ui\*.html` | generated | Pages written from `web_ui.h` on launch |
| `extensions\`, `extensions-state.txt` | host | Userscripts and toggles |
| `chrome_extensions\`, `chrome-extensions.txt` | host | Installed Chrome extensions |
| `workspaces\<id>\` | host | Isolated profile of one workspace: its own `settings.txt`, `history.txt`, `bookmarks.txt`, `pinned.txt`, `siteperms.txt`, `permdevices.txt`, `downloads.txt`, `containers.txt`, `extensions\` + `extensions-state.txt`, `chrome_extensions\` + `chrome-extensions.txt`, `adblock-extra.txt`, Shields data, `ui\wallpapers\` and `WebView2\` (cookies, logins, storage, cache). Deleted with the workspace; folders whose workspace is not in `workspaces.txt` are removed on the next start. Local files are not encrypted at rest; only the cloud copy of workspace tabs and look/settings is |
| `profiles\<uid>\` | cloud | Archived local profiles of other accounts |
| `WebView2\` | WebView2 | Chromium profile (cookies, cache, storage) |
| `engine_cache\`, `raw_lists\`, `catalog.json`, `resources.json`, `shields_lists.json`, `list_state.json`, `settings.json` | shieldscore | Filter lists, engine cache, Shields settings |
| `sync_config.json`, `sync_state.json`, `sync_meta.json`, `sync_pending.json`, `sync_log.txt` | cloud | Blake Cloud Service setup, sealed tokens/key, record store, log |

The folder name `LiteBrowser`, the `lite://` and `litebrowser://` internal URL
schemes, window class names and the single-instance mutex name are kept from
earlier builds so existing profiles, settings and cloud configuration keep
working; all user-visible branding is Blake.

## Installer

`installer\src\setup.cpp` is a small Win32 wizard (banner, options page, progress
page, finish page) and `installer\src\uninstall.cpp` its uninstaller, both
compiled into static single-file executables with no admin manifest
(`asInvoker`). `installer\build_setup.ps1` compiles the uninstaller, embeds it
plus the runtime files from `native\bin` as RCDATA resources `101`–`110`, and
links the wizard around them into `installer\BlakeSetup.exe`.

On install the wizard writes the payload to the chosen folder (default
`%LOCALAPPDATA%\Programs\Blake`), creates `Blake.lnk` on the Desktop and under
Start Menu `Programs`, and writes `HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\Blake`
(`DisplayName`, `DisplayVersion`, `Publisher`, `DisplayIcon`, `InstallLocation`,
`UninstallString`, `QuietUninstallString`, `InstallDate`, `EstimatedSize`,
`NoModify`, `NoRepair`, plus the remembered shortcut choices `ShortcutStart` and
`ShortcutDesktop`, `"1"` or `"0"`) which is what Settings > Apps and Programs and
Features list. The uninstaller (`uninstall.exe`, resource `110`) reads the same payload
table from `common.h`, removes shortcuts, the registry key and the app files,
and optionally deletes `%LOCALAPPDATA%\LiteBrowser` when *Also delete my Blake
profile data* is ticked (`/DELETEDATA` silently). A small hidden `cmd.exe` process
deletes the install folder once the uninstaller exits.

Command line: `BlakeSetup.exe /S [/D=<folder>] [/WAIT=<pid>] [/R] [/U]`,
`uninstall.exe /S [/DELETEDATA]`. The updater switches (`/WAIT`, `/R`, `/U`) are
described under "In-app updates".

## In-app updates

Settings > About has a **Check for updates** card. The host reads its own version
from the `VERSIONINFO` resource built from `native\assets\app.rc`
(`AppVersionString`), compares it numerically with the feed's version (a leading
`v` is ignored; only a newer version is offered) and shows the result in the
card. Nothing is checked in the background.

- **Feed.** By default
  `https://api.github.com/repos/Rishiraj10/liteBrowser/releases/latest`
  (`kUpdateFeedUrl` in `app.cpp`). The parser accepts the GitHub release JSON
  (`tag_name`, the versioned `Blake_Setup_*.exe` asset first, then `BlakeSetup.exe`,
  then any other `.exe` asset,
  and an optional `digest` of the form `sha256:<hex>`), or a plain manifest
  `{"version":"1.2.0","url":"https://.../BlakeSetup.exe","sha256":"<hex>"}`.
  `LB_UPDATE_URL` overrides the feed address (used by the updater test harness).
- **Check and download** run on a worker thread using WinHTTP (redirects are
  followed, proxies come from the system settings, and localhost bypasses the
  proxy so a local test server works). The installer is written to
  `%TEMP%\BlakeUpdate\BlakeSetup-<version>.exe` through a `.part` file. When
  the feed carries a SHA-256 the file is hashed with BCrypt and must match, and
  the first bytes must be `MZ`; a mismatch or failed transfer deletes the
  partial file and shows the reason in the card. Before downloading, the app
  writes and deletes a probe file next to itself and refuses early when the
  install folder is not writable.
- **Install.** The app starts
  `BlakeSetup.exe /S /D="<folder of Blake.exe>" /WAIT=<pid> /R /U` and closes
  via `CloseWindowNow()` (no "Close all tabs?" prompt; the normal shutdown
  saving still runs). `/WAIT=<pid>` waits up to 30 s for that process to exit
  and then for no `Blake.exe` to be running from the folder; `/U` is update
  mode, which replaces the payload and updates the uninstall registry key,
  deletes no shortcut and refreshes the ones that exist. It also recreates a
  missing Start Menu shortcut unless `ShortcutStart` is `"0"` (builds before
  v1.0.10 recorded no preferences, so a missing `ShortcutStart` counts as on and
  the shortcut is created, while a missing desktop shortcut is only refreshed if
  it already exists or `ShortcutDesktop` is `"1"`); `/R` starts `Blake.exe` again
  with `ShellExecuteW`. A normal interactive install ignores `/U`, creates or
  removes the shortcuts according to the checkboxes and stores both choices as
  `ShortcutStart` / `ShortcutDesktop`.
- **Version metadata.** Bump `FILEVERSION` / `PRODUCTVERSION` and the
  `FileVersion` / `ProductVersion` strings in `native\assets\app.rc` together
  with `kAppVersion` in `installer\src\common.h`, then rebuild both
  executables. `installer\release.ps1` refuses to prepare a release when those
  disagree or when `BlakeSetup.exe` is older than any file in `native\bin`.
- **Signing.** `BlakeSetup.exe` is not code-signed; integrity relies on HTTPS,
  the optional published SHA-256 and the feed address itself. SmartScreen may
  warn on first run.

## Build

`native\build.ps1`:

1. Stops any running `Blake.exe`.
2. Compiles the Win32 resource script (`native\assets\app.rc`, icon + manifest).
3. Compiles the eight C++ translation units with w64devkit `g++ -std=c++17 -Os
   -municode -mwindows -static` into `native\bin\Blake.exe`.
4. Builds `shieldscore` and `wallscore` with `cargo build --release` (falling back
   to prebuilt DLLs if cargo is unavailable) and copies the DLLs plus the MinGW
   runtime DLLs they need into `native\bin`.
5. Copies `WebView2Loader.dll`, `catalog.json`, `resources.json` and the default
   wallpaper next to the executable.

Inputs under `native\assets`: `app.ico`, `app.manifest`, `app.rc`,
`shield_catalog.json`, `resources.json`, `umbra_cavern_knight.jpg`.
`native\tools\make_icon.py` regenerates `app.ico` from a source image.

## Testing hooks

- `LB_DATA_DIR` points the browser at a throwaway data folder.
- `LB_WV2_DEBUG_PORT` opens a WebView2 remote-debugging port for automated UI
  checks; `LB_WV2_ARGS` overrides Chromium arguments; `LB_DEV` enables
  development behaviour used by the test scripts.
- `LB_UPDATE_URL` points the in-app updater at a different feed, for example a
  local test server serving a GitHub-style release JSON or a manifest.
- `sync_config.json` accepts optional endpoint overrides (including
  `simulateBrowser`) so the whole cloud flow can be tested against a local mock
  server (see [CLOUD_SYNC.md](CLOUD_SYNC.md), "Optional keys").
