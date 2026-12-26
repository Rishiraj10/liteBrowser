<div align="center">
  <img src="docs/media/banner.jpg" alt="Blake - a fast, glassy, native web browser for Windows" width="100%">
</div>

<div align="center">

[![release](https://img.shields.io/github/v/release/Rishiraj10/liteBrowser?style=flat-square&label=release)](https://github.com/Rishiraj10/liteBrowser/releases/latest)
[![ci](https://img.shields.io/github/actions/workflow/status/Rishiraj10/liteBrowser/ci.yml?branch=main&style=flat-square&label=ci)](https://github.com/Rishiraj10/liteBrowser/actions)
[![downloads](https://img.shields.io/github/downloads/Rishiraj10/liteBrowser/total?style=flat-square&label=downloads)](https://github.com/Rishiraj10/liteBrowser/releases)
[![license](https://img.shields.io/github/license/Rishiraj10/liteBrowser?style=flat-square&label=license)](LICENSE)

**A fast, glassy, native web browser for Windows.**

Blake is a small Win32/C++ host around the Chromium-based Microsoft Edge WebView2 engine. Tabs, Shields, workspaces, extensions, cloud sync and the built-in tools are Blake's own UI and Rust code.

[Download](https://github.com/Rishiraj10/liteBrowser/releases/latest) · [Screenshots](#screenshots) · [Changelog](CHANGELOG.md) · [Build from source](#build-from-source) · [Documentation](#documentation)

</div>

---

## About

A desktop browser for Windows. A C++/Win32 host draws the windows, tabs, menus, Settings pages and popups, and hosts Microsoft Edge WebView2 for page rendering. Two Rust libraries do the heavier lifting: `shieldscore.dll` for ad and tracker blocking and `wallscore.dll` for wallpaper slideshows.

- **Frosted glass.** The toolbar, menus, Settings and sidebar draw real backdrop blur over your gradient or picture wallpaper. Each window profile can pick Solid, Frosted or Clear glass.
- **Workspaces.** A named workspace is its own profile with its own look and saved tabs, in its own window. Tab sets and look are reconciled across devices as a set union.
- **Blake Shields.** Filter-list ad and tracker blocking, HTTPS upgrading, fingerprinting protection, cookie controls, scriptlets and cosmetic filtering, with a per-site panel and live blocked counts.
- **Optional cloud sync.** Sign in with Google to sync settings, appearance, history, bookmarks, pinned tabs, site permissions and workspace tab sets. The cloud copy is encrypted; passwords and ordinary open tabs never leave the device.
- **No telemetry.**

---

## Screenshots

<table>
  <tr>
    <td width="50%"><a href="docs/media/appearance.jpg"><img src="docs/media/appearance.jpg" alt="Settings > Appearance with Frosted glass selected, Smooth motion, and a picture wallpaper from the library"></a><br><sub><b>Settings › Appearance</b> — layouts, theme, glass, accents, motion, wallpapers and slideshow folders.</sub></td>
    <td width="50%"><a href="docs/media/shields.jpg"><img src="docs/media/shields.jpg" alt="Settings > Shields showing blocking, HTTPS upgrading, fingerprinting protection and cookie controls"></a><br><sub><b>Settings › Shields</b> — filter lists, HTTPS upgrading, fingerprint protection, cookie control and a per-site panel.</sub></td>
  </tr>
  <tr>
    <td width="50%"><a href="docs/media/workspace.jpg"><img src="docs/media/workspace.jpg" alt="A workspace window with the WORKSPACE pill, forest-green accent and frosted glass"></a><br><sub><b>Workspace window</b> — its own profile, accent and look, with the <code>WORKSPACE</code> pill in the address bar.</sub></td>
    <td width="50%"><a href="docs/media/workspaces-popup.jpg"><img src="docs/media/workspaces-popup.jpg" alt="The Workspaces popup listing workspaces with Open buttons and an Add box"></a><br><sub><b>Workspaces popup</b> — create a named workspace with <code>+</code> and open or switch to its window.</sub></td>
  </tr>
  <tr>
    <td width="50%"><a href="docs/media/workspaces-settings.jpg"><img src="docs/media/workspaces-settings.jpg" alt="Settings > Workspaces listing Aurora Labs, Night Shift and Research with their saved-tab counts"></a><br><sub><b>Settings › Workspaces</b> — create, open, rename and delete workspaces. Incognito windows have no workspace features.</sub></td>
    <td width="50%"><a href="docs/media/menu.jpg"><img src="docs/media/menu.jpg" alt="The main menu open over the wallpaper with Ad shield, New tab, History, Downloads, Bookmarks, Extensions, Zoom and more"></a><br><sub><b>Main menu</b> — History, Downloads, Bookmarks, Extensions, Zoom and the rest, with shortcuts beside each entry.</sub></td>
  </tr>
  <tr>
    <td width="50%"><a href="docs/media/incognito.jpg"><img src="docs/media/incognito.jpg" alt="An incognito window with the INCOGNITO pill in the address bar"></a><br><sub><b>Incognito window</b> — a temporary profile that saves no history, with its own colours and the <code>INCOGNITO</code> pill.</sub></td>
    <td width="50%"><a href="docs/media/vertical.jpg"><img src="docs/media/vertical.jpg" alt="Vertical layout with the hover-revealed tab sidebar over the wallpaper"></a><br><sub><b>Vertical layout</b> — tabs in a hover-revealed glass sidebar that shows the page currently behind it.</sub></td>
  </tr>
  <tr>
    <td width="50%"><a href="docs/media/light.jpg"><img src="docs/media/light.jpg" alt="Light theme with frosted glass over the same picture wallpaper"></a><br><sub><b>Light theme</b> — light, dark or match Windows, with separate colours and glass for normal and incognito windows.</sub></td>
    <td width="50%"><a href="docs/media/about.jpg"><img src="docs/media/about.jpg" alt="Settings > About showing the app version and Check for updates"></a><br><sub><b>Settings › About</b> — check, download and install a newer release, then restart Blake automatically.</sub></td>
  </tr>
</table>

<sub>Screenshots come from the Blake build in this repository: 3840×2160, frosted glass, custom picture wallpaper. Click one to open the full-size JPEG.</sub>

---

## Install

### Installer (recommended)

Download `Blake_Setup_vX.Y.Z.exe` from the [latest release](https://github.com/Rishiraj10/liteBrowser/releases/latest) and run it. The setup wizard installs Blake to `%LOCALAPPDATA%\Programs\Blake` (you can pick another folder or browse for one), creates Desktop and Start Menu shortcuts, and adds Blake to **Settings › Apps** and **Control Panel › Programs and Features**, so it can be uninstalled like any other app. No administrator rights are needed. Your profile data in `%LOCALAPPDATA%\LiteBrowser` is kept when you reinstall or update.

Silent install from a terminal:

```powershell
Blake_Setup_v1.0.12.exe /S /D=C:\path\to\folder
```

### Default browser

The installer — and Blake itself on its first normal start — registers Blake per-user in Windows, so it appears in **Settings › Apps › Default apps** and in the **Open with** picker. Choose Blake there and click **Set default** to open `http` and `https` links, web documents (`.htm`, `.html`, `.shtml`, `.xht`, `.xhtml`, `.mht`, `.mhtml`, `.svg`, `.webp`) and `.pdf` files with it. Windows only changes your defaults when you pick them; the installer never hijacks existing associations. `mailto:`, `tel:`, `sms:`, `irc:` and `ftp:` links are deliberately left alone. Uninstalling removes the registration unless it points at another copy of Blake.

### Updates

Open **Settings › About** and click **Check for updates**. If a newer release is available, **Install update** downloads the release installer (`Blake_Setup_<tag>.exe`), verifies its SHA-256 when the release publishes one, replaces the app files and restarts Blake. Your profile data is kept. Existing Desktop / Start Menu shortcuts are refreshed, a missing Start Menu shortcut is recreated, and the shortcut choices you made in the wizard are remembered. The default feed is this repository's GitHub "latest release", so the repository and its releases must be public for end users to update from inside the app. What the updater does and does not verify is listed in [docs/KNOWN-LIMITS.md](docs/KNOWN-LIMITS.md).

### Uninstall

Open **Settings › Apps** (or **Control Panel › Programs and Features**), select Blake and choose **Uninstall** — or run `uninstall.exe` in the install folder. It removes the app files, shortcuts and the Apps entry. Tick *Also delete my Blake profile data* (or pass `/DELETEDATA` in silent mode) to also remove `%LOCALAPPDATA%\LiteBrowser`. Silent: `uninstall.exe /S [/DELETEDATA]`.

### Run without installing

Keep these files together in one folder and start `Blake.exe` (all of them are already in `native\bin`):

| File | Purpose |
| --- | --- |
| `Blake.exe` | The browser |
| `WebView2Loader.dll` | WebView2 loader (from the WebView2 SDK) |
| `shieldscore.dll` | Shields core (filter engine, settings, decisions) |
| `wallscore.dll` | Wallpaper / slideshow engine |
| `libgcc_s_seh-1.dll`, `libwinpthread-1.dll` | MinGW runtime needed by `shieldscore.dll` |
| `catalog.json` | Shields filter-list catalog |
| `resources.json` | Shields scriptlet and redirect resources |
| `umbra_cavern_knight.jpg` | Default wallpaper |

---

## Requirements

- **Windows 10/11 x64**
- **Microsoft Edge WebView2 Runtime** (Evergreen). The Edge browser is not required.
- **To build from source:** [w64devkit](https://github.com/skeeto/w64devkit) (`g++`, `windres`) under `%LOCALAPPDATA%\w64devkit`, `W64DEVKIT_HOME` or `PATH`, plus a Rust toolchain (`cargo`) when rebuilding the two Rust cores.

---

## Build from source

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File native\build.ps1
.\native\bin\Blake.exe
```

`native\build.ps1` compiles the C++ host with w64devkit, builds the Rust cores (`shieldscore`, `wallscore`) with cargo, and copies the runtime files into `native\bin`. **Note:** it closes any running `Blake.exe` before replacing it.

| Switch | Effect |
| --- | --- |
| `-Debug` | Debug build with logging |
| `-Clean` | Delete `native\build` and `native\bin` before building |
| `-OutDir <path>` | Write output to a different folder |

Then rebuild the setup wizard so it carries the fresh `native\bin` files:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File installer\build_setup.ps1
```

The WebView2 SDK headers and loader DLL are vendored in `native\third_party\webview2`.

### Publishing a release

Blake's version lives in several places: `kAppVersion` in `installer\src\common.h`, the numeric `FILEVERSION` / `PRODUCTVERSION` tuples and text `FileVersion` / `ProductVersion` strings in `native\assets\app.rc`, `installer\src\setup.rc` and `installer\src\uninstall.rc`, and the `Blake` assembly version in `app.manifest`, `setup.manifest` and `uninstall.manifest`. Use the bump script so they cannot drift apart:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\bump-version.ps1 -Version 1.0.12
```

Then build and verify:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File native\build.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File installer\build_setup.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\check-version.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\verify-install.ps1
```

- `tools\check-version.ps1` checks every source site, the fixed and string versions of `Blake.exe` and `BlakeSetup.exe`, and the `Blake.exe` and `uninstall.exe` payloads embedded in the installer. Add `-Tag v1.0.12` to also check that a release tag matches the build; `-SkipBinaries` checks sources only.
- `tools\verify-install.ps1` silent-installs into a throw-away folder, verifies every file, registry value and shortcut, checks that a locked `Blake.exe` makes the installer fail with exit code 4 without touching the old exe, tests an in-place `/U` upgrade, and restores your own Blake registration and shortcuts afterwards.

**To publish, just commit and push to `main`.** The **Auto Release** workflow (`.github\workflows\auto-release.yml`) runs on every push to `main`:

1. Takes the newest `vX.Y.Z` tag and bumps the patch part (`v1.0.11` becomes `v1.0.12`).
2. Runs `tools\bump-version.ps1 -Version 1.0.12`, commits the bump as `chore(release): v1.0.12 [skip release]` and pushes it to `main`.
3. Creates and pushes the annotated tag `v1.0.12`.
4. Calls the **Release** workflow (`.github\workflows\release.yml`) for that tag: builds Blake and the installer on `windows-latest`, runs `check-version.ps1 -Tag`, `verify-install.ps1` and `release.ps1`, and creates the GitHub release with a single installer asset, `Blake_Setup_<tag>.exe`. If `docs\release-notes\<tag>.md` exists it becomes the release body (`@@SIZE@@` and `@@SHA@@` are replaced with the installer's size and SHA-256); otherwise GitHub generates the notes. A tag that does not match the built version fails before anything is published.

Notes on automatic releases:

- Put `[skip release]` in a commit message (title or body) to push without releasing; avoid the marker in normal commit bodies, because the whole message is checked.
- Pushes made with the workflow's own token do not start other workflows, which is why Auto Release calls Release directly; each push produces at most one release.
- Re-running a failed Auto Release run never bumps twice: when `main` is already at the release commit it only retries publishing that tag (or does nothing when the release already exists).
- To release a `minor` or `major` bump instead of `patch`, start **Auto Release** from the Actions tab by hand and pick the version part.
- If you bumped the version yourself (`bump-version.ps1` + commit), the next push to `main` tags and releases exactly that version instead of bumping again.
- You can still tag by hand (`git tag -a v1.0.12 -m "Blake v1.0.12"` then `git push origin v1.0.12`); the Release workflow runs on `v*` tags too and can be started from the Actions tab with an existing tag.
- The `chore(release)` commit changes version strings only; the binaries committed in the repository stay at the version they were last built at, since CI builds fresh ones from source for every release.

The **CI** workflow (`.github\workflows\ci.yml`) runs on every push to `main`, pull request and manual dispatch: it installs MinGW-w64 (MSYS2) and the Rust `stable-x86_64-pc-windows-gnu` toolchain, builds Blake and the installer, runs both verification scripts and uploads `native\bin` and `BlakeSetup.exe` as a build artifact. All three workflows can be started from the repository's **Actions** tab.

### Development hooks

Normal use needs no environment variables. For testing:

| Variable | Effect |
| --- | --- |
| `LB_DATA_DIR` | Use a different data folder |
| `LB_DEV` | Enable developer behaviour used by the test harness |
| `LB_WV2_DEBUG_PORT` | Open a WebView2 DevTools (CDP) port |
| `LB_WV2_ARGS` | Override the Chromium command-line arguments |
| `LB_UPDATE_URL` | Override the in-app update feed (for example a local test server) |

---

## Features

### Tabs and windows
- Horizontal tabs, a vertical tab sidebar, split view, tab groups, pinned tabs, tab hibernation, muting, duplicating, detaching, and reopen closed tab.
- **Vertical sidebar glass** — when the hover-revealed sidebar is open, the glass backdrop shows the page currently behind it; switching tabs from the sidebar captures the newly active page right away, including hibernated tabs.
- **Containers** keep cookies and site data separate so several accounts on one site can be signed in side by side.
- **Incognito windows** use a temporary profile that saves no history, with their own colours and glass.
- Multiple windows share the same profile; session restore on startup.
- Links and documents handed over by Windows: `Blake.exe "https://…"` starts on that page, `Blake.exe "C:\path\page.html"` opens the file, and a link clicked in another app opens as a new tab in the running window.

### Workspaces
- The small borderless workspace icon beside the profile icon opens the **Workspaces** popup. Create named workspaces with `+`, then pick one to open its own window. Opening a workspace from a normal window minimises that window (it stays open); opening another workspace from a workspace window leaves the current one open. Workspace windows leave the normal session alone and close without a prompt.
- A workspace window shows a `WORKSPACE` pill in the address bar and has the Workspaces popup too, with its own workspace marked `Current` and `Switch to …` on the others.
- **Each workspace is fully isolated** from the normal profile and from every other workspace. Its settings, appearance, history, bookmarks, pinned tabs, site permissions, downloads list, extensions, wallpapers, saved tabs and WebView2 data (cookies, logins, localStorage, cache) live in `workspaces\<id>` inside the data folder. Only `workspaces.txt`, Blake Cloud Service state and the synced `ws.<id>.*` look/settings lines stay in the shared data folder. Local workspace files are not encrypted at rest; the cloud copy of workspace tabs and look/settings is encrypted like the rest of Blake Cloud Service.
- **Each workspace has its own profile and look.** The first time it opens it gets the workspace default look (dark, Forest green accent, clear glass, smooth motion, dynamic layout, centred address bar, minimal URL, address progress); any appearance or settings change inside the workspace — including the theme on Settings › Profiles — stays in that workspace only. Settings › Profiles inside a workspace window also lets you rename it; the new name shows in the window title and the popup.
- **Settings › Workspaces** (shown in normal and workspace windows) lists every workspace with its saved-tab count, creates new ones from the name box, opens or switches to one with Open, and deletes one with Delete (click again to confirm). Deleting removes the workspace, its saved tabs, its per-workspace settings and its `workspaces\<id>` data folder, and closes that workspace's window if open. Incognito windows have no workspace features at all.
- Workspace tabs are saved as pages are opened and removed as tabs are closed or navigated away. Pages are matched by a canonical URL (case of scheme and host, `http`/`https`, `www.`, default ports, trailing slash and `#fragment` do not matter), so one page is stored once and older duplicate lines fold into a single tab.
- With Blake Cloud Service, workspace tabs and per-workspace settings reconcile across devices: URL variants and exact duplicates collapse to one record (the cleaner URL wins), a tab closed in the workspace is removed on the other devices on the next sync, and an open workspace window wins when it closes. See [docs/CLOUD_SYNC.md](docs/CLOUD_SYNC.md).

### Appearance
- **Compact, Dynamic, Classic and Vertical** layouts, rounded page frame, frameless mode with independently auto-hiding top bar and sidebar.
- Light, dark and match-Windows modes, separate custom colours for normal and incognito windows, **glass modes (Solid, Frosted, Clear)**, accent colours, fonts, wallpapers and slideshow folders.
- Settings live at `lite://settings`; the New Tab page has shortcut tiles and a Customize button.

### Performance
- Animated GIF wallpapers animate only where the full picture is shown (New Tab); the top bar and sidebar draw a still poster frame written next to the GIF instead of decoding and repainting the same animation three times.
- On YouTube, when the PC has no hardware AV1 decoder, Blake tells the player that AV1 is unavailable so 1080p/60 playback uses hardware-decoded VP9 instead of software AV1. Other sites are not affected, and PCs with hardware AV1 keep using AV1.

### Blake Shields — Rust core `shieldscore.dll`
- Ad and tracker blocking with filter lists, regional / language / annoyances lists, custom filter list URLs and custom filters, Adblock-Only mode, and a per-site Shields panel with live blocked counts.
- HTTPS upgrading, fingerprinting protection, cookie controls, social blocking, scriptlet and cosmetic filtering, and a request log.
- What the WebView2 engine cannot provide is listed in [docs/KNOWN-LIMITS.md](docs/KNOWN-LIMITS.md).

### Privacy and security
- Per-site permissions (location, camera, microphone, notifications, JavaScript, images, pop-ups, autoplay, sensors, clipboard, fonts, MIDI, automatic downloads, file editing, local network, storage access).
- Global Privacy Control and Do Not Track signals, certificate manager backed by the Windows certificate stores, browsing-data clearing, and import of bookmarks from other browsers' exported HTML files.

### Extensions and userscripts
- Install Chrome extensions from the Chrome Web Store (`lite://extensions`), pin them to the toolbar, and toggle them per extension.
- Tampermonkey-compatible `.user.js` userscripts in the data folder's `extensions` directory. No sample script is preinstalled; the Extensions page lists your own scripts plus the built-in Blake Ad Shield card.

### Blake Cloud Service
- Sign in with Google to sync settings, appearance, history, bookmarks, pinned tabs, site permissions and the tab sets saved in Workspaces across devices. The cloud copy is encrypted automatically. **Downloads, extensions, wallpapers, ordinary open tabs (outside workspaces) and passwords never leave the device.**
- Accounts show the Google name and picture only, never the email address.
- The Blake Cloud Service app identity is built in, so **Sign in** appears on every fresh install without any setup. To use your own Firebase / Google project instead, drop an optional `sync_config.json` in the data folder; any key in it overrides the built-in value.
- Setup guide: [docs/CLOUD_SYNC.md](docs/CLOUD_SYNC.md).

### Built-in tools
- Page zoom and fullscreen, find in page, print, save page, view page source, DevTools, downloads with history, browsing history, bookmark manager, and keyboard shortcuts that can be rebound in Settings.
- In-app updates in Settings › About: check, download and install a newer release, then restart Blake automatically (limits in [docs/KNOWN-LIMITS.md](docs/KNOWN-LIMITS.md)).

### Default keyboard shortcuts

| Shortcut | Action | Shortcut | Action |
| --- | --- | --- | --- |
| `Ctrl+L` | Focus address bar | `Ctrl+T` | New tab |
| `Ctrl+N` | New window | `Ctrl+Shift+N` | Incognito window |
| `Ctrl+W` | Close tab | `Ctrl+Shift+T` | Reopen closed tab |
| `Ctrl+Tab` | Next tab | `Ctrl+Shift+Tab` | Previous tab |
| `Ctrl+R` | Reload | `Ctrl+Shift+C` | Copy page link |
| `Alt+Left` / `Alt+Right` | Back / forward | `F11` | Fullscreen |
| `Ctrl++` / `Ctrl+-` / `Ctrl+0` | Zoom in / out / reset | `Esc` | Stop loading / close menu |
| `Ctrl+D` | Bookmark page | `Ctrl+Shift+D` | Bookmark all tabs |
| `Ctrl+H` | History | `Ctrl+J` | Downloads |
| `Ctrl+Shift+B` | Bookmarks | `Ctrl+F` | Find in page |
| `Ctrl+P` | Print | `Ctrl+U` | View page source |
| `Ctrl+Shift+I` / `F12` | DevTools | `Ctrl+Shift+Del` | Delete browsing data |
| `Ctrl+Shift+O` | Open settings | `Ctrl+S` | Toggle vertical tab sidebar |

Fixed keys cannot be rebound: `Ctrl+Tab`, zoom keys, `Esc` and `/` (focus address bar). Everything else can be changed under Settings › System › Keyboard shortcuts.

---

## Data folder

Blake keeps your profile in `%LOCALAPPDATA%\LiteBrowser` (override with `LB_DATA_DIR`). The folder name is kept from earlier builds so existing profiles and cloud setup continue to work.

| Path | Contents |
| --- | --- |
| `settings.txt`, `bookmarks.txt`, `shortcuts.txt`, `history.txt`, `session.txt`, `pinned.txt`, `siteperms.txt`, `downloads.txt`, `workspaces.txt` | Normal profile data (`settings.txt` also carries the synced `ws.<id>.<key>` workspace look/settings lines; `workspaces.txt` holds named workspaces and their saved tabs) |
| `workspaces\<id>\` | Isolated profile of one workspace: its own `settings.txt`, `history.txt`, `bookmarks.txt`, `pinned.txt`, `siteperms.txt`, `downloads.txt`, `extensions`, `chrome_extensions`, `ui\wallpapers` and `WebView2` (cookies, logins, storage, cache). Workspace tabs and look/settings sync through the encrypted Blake Cloud Service copy; the local folder is not encrypted and is deleted with the workspace |
| `ui`, `themes`, `wallpapers` files, `view-source.html` | Generated UI pages and wallpapers |
| `extensions` | Userscripts (`*.user.js`) and their state |
| `chrome_extensions` | Installed Chrome extensions |
| `profiles` | Saved local profiles of other cloud accounts |
| `WebView2` | Chromium profile (cookies, cache, site data) |
| `engine_cache`, `raw_lists`, `catalog.json`, `resources.json` | Shields filter lists and engine cache |
| `sync_config.json` (optional override), `sync_state.json`, `sync_meta.json`, `sync_log.txt` | Blake Cloud Service configuration and state |

---

## Privacy and limits

- **No telemetry.** Blake does not send data anywhere unless you choose to sign in to Blake Cloud Service (Google sign-in through the built-in Firebase / Google project, or your own project via `sync_config.json`).
- **Cloud encryption is automatic but not zero-knowledge.** Cloud files are unreadable without the signed-in Google account's key, but someone with full access to your Google account — or Google itself — could recover the key. Local files are not encrypted (including each workspace's own folder; only the cloud copy of workspace tabs and look/settings is encrypted); the key and tokens on disk are sealed with Windows DPAPI. Details are in [docs/CLOUD_SYNC.md](docs/CLOUD_SYNC.md).
- **Shields run inside the WebView2 engine**, which has gaps compared with a browser that ships its own network stack. Every gap is listed in [docs/KNOWN-LIMITS.md](docs/KNOWN-LIMITS.md); no control silently does nothing.
- The installer is **not code-signed**, so Windows SmartScreen may show a warning when downloading.

---

## Documentation

| Document | What it covers |
| --- | --- |
| [CHANGELOG.md](CHANGELOG.md) | Every release, with pictures and links to the detailed notes |
| [docs/release-notes](docs/release-notes) | Per-version release notes used as the GitHub release body |
| [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) | How the Win32 host, chrome layer, page WebViews, Rust cores and installer fit together |
| [docs/CLOUD_SYNC.md](docs/CLOUD_SYNC.md) | Blake Cloud Service: Google sign-in, encryption, sync records and setup |
| [docs/KNOWN-LIMITS.md](docs/KNOWN-LIMITS.md) | What the WebView2 engine and updater cannot do, stated plainly |
| [docs/UX_ANIMATION_PLAN.md](docs/UX_ANIMATION_PLAN.md) | How motion is used: timing budget, tokens, which surfaces animate and which stay still |
| [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) | Third-party software and licenses |

---

## Architecture

```
┌──────────────────────────── Blake.exe (Win32 / C++ host) ────────────────────────────┐
│  Native window, tabs, panels, menus, permissions, downloads, history, settings store │
│                                                                                      │
│  ┌── chrome layer (WebView2, full window) ──┐   ┌── page WebViews (tabs) ─────────┐ │
│  │  toolbar · omnibox · pills · popups      │   │  websites · lite://settings      │ │
│  │  frosted backdrop behind the page frame  │   │  extensions · userscripts        │ │
│  └──────────────────────────────────────────┘   └──────────────────────────────────┘ │
│                                                                                      │
│  cloud_sync.cpp ── Google sign-in · Firebase · encrypted record sync                 │
│  shields_bridge.cpp ── shieldscore.dll (Rust): filter engine, cosmetic rules        │
│  wall_bridge.cpp ── wallscore.dll (Rust): slideshow scheduling, playlists, fit      │
│  chrome_ext.cpp · extensions.cpp · injected.h: extensions, userscripts, page hooks   │
└──────────────────────────────────────────────────────────────────────────────────────┘
```

| Path | Purpose |
| --- | --- |
| `native\src\app.cpp` | Win32 host: windows, WebView2 tabs, native panels, settings, IPC |
| `native\src\browser_reg.h` | Per-user Windows registration as a browser and handler for web links and documents (shared by app, installer and uninstaller) |
| `native\src\web_ui.h` | Embedded UI pages (toolbar, New Tab, Settings, Extensions, menu, sidebar) |
| `native\src\close_ui.h`, `perm_ui.h`, `restore_ui.h` | Embedded HTML for close confirmation, permission prompts, restore prompt |
| `native\src\cloud_sync.cpp/.h` | Blake Cloud Service: Google sign-in, Firebase session, Drive record sync, encryption |
| `native\src\shields_bridge.cpp/.h` | C++ bridge to `shieldscore.dll` |
| `native\src\wall_bridge.cpp/.h` | C++ bridge to `wallscore.dll` |
| `native\src\chrome_ext.cpp/.h` | Chrome extension install and runtime |
| `native\src\extensions.cpp/.h` | Userscript loader, metadata parser, matcher |
| `native\src\injected.h` | Scripts injected into pages (ad blocking, find, fingerprints, permissions) |
| `native\src\filters.cpp/.h` | Host / URL filter helpers |
| `native\src\util.cpp/.h` | UTF-8 / UTF-16, URL and file helpers |
| `shieldscore` | Rust Shields core (cdylib + rlib), see `shieldscore\src\lib.rs` |
| `wallscore` | Rust wallpaper engine (slideshow scheduling, playlists, shuffle, fit) |
| `native\build.ps1` | Build script (w64devkit + cargo) |
| `native\assets` | Icon, manifest, resource script, filter catalog, default wallpaper |
| `native\third_party\webview2` | Vendored WebView2 SDK header and x64 loader |
| `native\tools\make_icon.py` | Regenerates `native\assets\app.ico` from an image |
| `native\bin` | Built application and runtime files |
| `installer` | `BlakeSetup.exe` wizard + uninstaller; sources in `installer\src`, build script `installer\build_setup.ps1`, release helper `installer\release.ps1` |
| `tools` | `bump-version.ps1`, `check-version.ps1`, `verify-install.ps1` |
| `.github\workflows` | `ci.yml`, `auto-release.yml`, `release.yml` |
| `docs` | Architecture, cloud sync, known limits, release notes, screenshots (`docs\media`) |

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for how the pieces fit together.

---

## License

**MIT** — see [LICENSE](LICENSE). Third-party software and licenses are listed in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
