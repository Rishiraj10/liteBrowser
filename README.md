# Blake

Blake is a fast, glassy desktop web browser for Windows 10/11 x64. A small native
Win32/C++ shell hosts the **Microsoft Edge WebView2 (Chromium)** engine for page
rendering, while the tab strip, panels, Shields, extensions, cloud sync and tools
are Blake's own UI. The Rust cores (`shieldscore`, `wallscore`) power ad blocking
and wallpaper slideshows.

- **App:** `native\bin\Blake.exe` (about 2 MB, self-contained C++ runtime)
- **Engine:** Microsoft Edge WebView2 Runtime (already present on Windows 11 and
  most up-to-date Windows 10 systems)
- **License:** MIT (see [LICENSE](LICENSE))

## Install

### Installer (recommended)

Double-click `installer\BlakeSetup.exe`. The setup wizard installs Blake to
`%LOCALAPPDATA%\Programs\Blake` (you can pick another folder or browse for one),
creates Desktop and Start Menu shortcuts, and adds Blake to **Settings > Apps**
and **Control Panel > Programs and Features**, so it can be uninstalled like any
other app. No administrator rights are needed. Your profile data in
`%LOCALAPPDATA%\LiteBrowser` is kept when you reinstall or update.

**Default browser:** the installer — and Blake itself on its first normal start —
registers Blake per-user in Windows, so it is listed in **Settings > Apps >
Default apps** and in the "Open with" picker. Choose Blake there and click
**Set default** to open `http` and `https` links, web documents (`.htm`, `.html`,
`.shtml`, `.xht`, `.xhtml`, `.mht`, `.mhtml`, `.svg`, `.webp`) and `.pdf` files
with it. Windows only changes your defaults when you pick them; the installer
does not hijack existing associations. `mailto:`, `tel:`, `sms:`, `irc:` and
`ftp:` links are deliberately left alone, so making Blake the default browser
never breaks e-mail, phone or FTP links. Uninstalling removes the registration
unless it points at another copy of Blake.

Silent install from a terminal:

```powershell
installer\BlakeSetup.exe /S /D=C:\path\to\folder
```

**Updates:** open **Settings > About** and click **Check for updates**. If a newer
release is available, **Install update** downloads `BlakeSetup.exe`, verifies its
SHA-256 when the release publishes one, replaces the app files and restarts
Blake; your profile data is kept and Desktop / Start Menu shortcuts are only
refreshed if they already exist. The default feed is this repository's GitHub
"latest release", so the repository and its releases must be public for end
users to update from inside the app. What the updater does and does not verify
is listed in [docs/KNOWN-LIMITS.md](docs/KNOWN-LIMITS.md).

**Uninstall:** open Settings > Apps (or Control Panel > Programs and Features),
select Blake, and choose Uninstall — or run `uninstall.exe` in the install
folder. It removes the app files, shortcuts and the Apps entry. Tick *Also delete
my Blake profile data* (or pass `/DELETEDATA` in silent mode) to also remove
`%LOCALAPPDATA%\LiteBrowser`. Silent: `uninstall.exe /S [/DELETEDATA]`.

### Run without installing

Keep these files together in one folder and start `Blake.exe`:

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

All of these files are already in `native\bin`.

## Requirements

- Windows 10/11 x64
- Microsoft Edge WebView2 Runtime (Evergreen). The Edge browser is not required.
- To build from source: [w64devkit](https://github.com/skeeto/w64devkit) (g++, windres)
  found under `%LOCALAPPDATA%\w64devkit`, `W64DEVKIT_HOME`, or `PATH`, plus a Rust
  toolchain (`cargo`) when rebuilding the two Rust cores.

## Build from source

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File native\build.ps1
.\native\bin\Blake.exe
```

`native\build.ps1` compiles the C++ host with w64devkit, builds the Rust cores
(`shieldscore`, `wallscore`) with cargo, and copies the runtime files into
`native\bin`. Note that it closes any running `Blake.exe` before replacing it.

| Switch | Effect |
| --- | --- |
| `-Debug` | Debug build with logging |
| `-Clean` | Delete `native\build` and `native\bin` before building |
| `-OutDir <path>` | Write output to a different folder |

Then rebuild the setup wizard so it carries the fresh `native\bin` files:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File installer\build_setup.ps1
```

The WebView2 SDK headers and loader DLL are vendored in
`native\third_party\webview2`.

### Publishing a release

Before building, bump the version in `native\assets\app.rc` (`FILEVERSION`,
`PRODUCTVERSION`, `FileVersion`, `ProductVersion`), `native\assets\app.manifest`,
`kAppVersion` in `installer\src\common.h` and the installer resources
(`installer\src\setup.rc`, `uninstall.rc`, `setup.manifest`, `uninstall.manifest`)
so they all match. After `native\build.ps1` and `installer\build_setup.ps1` have
run:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File installer\release.ps1
```

This checks that `BlakeSetup.exe` is newer than every file in `native\bin` and
that both version numbers agree, prints the installer's SHA-256 and signing
status, and lists the manual GitHub release steps. With the GitHub CLI (`gh`)
installed and signed in, add `-Publish` to create the release and attach
`BlakeSetup.exe` from a clean working tree. Keep the repository public: the
in-app updater reads the GitHub "latest release" feed and private releases
return HTTP 404 to it.

### Development hooks

Normal use needs no environment variables. For testing:

| Variable | Effect |
| --- | --- |
| `LB_DATA_DIR` | Use a different data folder |
| `LB_DEV` | Enable developer behaviour used by the test harness |
| `LB_WV2_DEBUG_PORT` | Open a WebView2 DevTools (CDP) port |
| `LB_WV2_ARGS` | Override the Chromium command-line arguments |
| `LB_UPDATE_URL` | Override the in-app update feed (for example a local test server) |

## Features

**Links and documents**
- Opens web links and local documents handed to it by Windows: `Blake.exe
  "https://…"` starts on that page, `Blake.exe "C:\path\page.html"` (paths with
  spaces included) opens the file, and a link clicked in another app opens as a
  new tab in the running window.

**Tabs and windows**
- Horizontal tabs, a vertical tab sidebar, split view, tab groups, pinned tabs,
  tab hibernation, muting, duplicating, detaching, and reopen closed tab.
- Vertical sidebar glass: when the hover-revealed sidebar is open, the glass
  backdrop always shows the page currently behind it. After switching tabs from
  the sidebar the previous page's picture is dropped at once and the newly
  active page is captured right away, including tabs that were hibernated.
- Containers keep cookies and site data separate so several accounts on one site
  can be signed in side by side.
- Incognito windows use a temporary profile that saves no history.
- Multiple windows share the same profile; session restore on startup.

**Appearance**
- Compact, Dynamic, Classic and Vertical layouts, rounded page frame, frameless
  mode with independently auto-hiding top bar and sidebar.
- Light, dark and match-Windows modes, separate custom colours for normal and
  incognito windows, glass modes (Clear, Frosted, Solid), accent colours, fonts,
  wallpapers and slideshow folders.
- Settings live at `lite://settings`; the New Tab page has shortcut tiles and a
  Customize button.

**Performance**
- Animated GIF wallpapers animate only where the full picture is shown (New Tab); the top
  bar and sidebar draw a still poster frame that Blake writes next to the GIF, instead of
  decoding and repainting the same animation three times.
- On YouTube, when this PC has no hardware AV1 decoder, Blake tells the player that AV1 is
  unavailable, so 1080p/60 playback uses hardware-decoded VP9 instead of software AV1.
  Other sites are not affected, and PCs with hardware AV1 keep using AV1.

**Blake Shields** (Rust core `shieldscore.dll`)
- Ad and tracker blocking with filter lists, regional / language / annoyances
  lists, custom filter list URLs and custom filters, Adblock-Only mode, and a
  per-site Shields panel with live blocked counts.
- HTTPS upgrading, fingerprinting protection, cookie controls, social blocking,
  scriptlet and cosmetic filtering, and a request log.
- See [docs/KNOWN-LIMITS.md](docs/KNOWN-LIMITS.md) for what the WebView2 engine
  cannot provide.

**Privacy and security**
- Per-site permissions (location, camera, microphone, notifications, JavaScript,
  images, pop-ups, autoplay, sensors, clipboard, fonts, MIDI, automatic
  downloads, file editing, local network, storage access).
- Global Privacy Control and Do Not Track signals, certificate manager backed by
  the Windows certificate stores, browsing-data clearing, and import of bookmarks
  from other browsers' exported HTML files.

**Extensions and userscripts**
- Install Chrome extensions from the Chrome Web Store (`lite://extensions`), pin
  them to the toolbar, and toggle them per extension.
- Tampermonkey-compatible `.user.js` userscripts in the data folder's
  `extensions\` directory. No sample script is preinstalled; the Extensions page
  lists your own scripts plus the built-in Blake Ad Shield card.

**Blake Cloud Service** (Google Sign in works out of the box; syncing is optional)
- Sign in with Google to sync settings, appearance, history, bookmarks, pinned
  tabs and site permissions across devices. The cloud copy is encrypted
  automatically. Downloads, extensions, wallpapers, open tabs and passwords never
  leave the device.
- Accounts show the Google name and picture only, never the email address.
- The Blake Cloud Service app identity is built in, so **Sign in** appears on every
  fresh install without any setup. To use your own Firebase / Google project
  instead, drop an optional `sync_config.json` in the data folder; any key in it
  overrides the built-in value.
- Setup guide: [docs/CLOUD_SYNC.md](docs/CLOUD_SYNC.md).

**Built-in tools**
- Page zoom and fullscreen, find in page, print, save page, view page source,
  DevTools, downloads with history, browsing history, bookmark manager, and
  keyboard shortcuts that can be rebound in Settings.
- In-app updates in Settings > About: check, download and install a newer
  release, then restart Blake automatically (limits in
  [docs/KNOWN-LIMITS.md](docs/KNOWN-LIMITS.md)).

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

Fixed keys cannot be rebound: `Ctrl+Tab`, zoom keys, `Esc` and `/` (focus address
bar). Everything else can be changed under Settings > System > Keyboard shortcuts.

## Data folder

Blake keeps your profile in `%LOCALAPPDATA%\LiteBrowser` (override with
`LB_DATA_DIR`). The folder name is kept from earlier builds so existing profiles
and cloud setup continue to work.

| Path | Contents |
| --- | --- |
| `settings.txt`, `bookmarks.txt`, `shortcuts.txt`, `history.txt`, `session.txt`, `pinned.txt`, `siteperms.txt`, `downloads.txt` | Profile data |
| `ui\`, `themes\`, `wallpapers` files, `view-source.html` | Generated UI pages and wallpapers |
| `extensions\` | Userscripts (`*.user.js`) and their state |
| `chrome_extensions\` | Installed Chrome extensions |
| `profiles\` | Saved local profiles of other cloud accounts |
| `WebView2\` | Chromium profile (cookies, cache, site data) |
| `engine_cache\`, `raw_lists\`, `catalog.json`, `resources.json` | Shields filter lists and engine cache |
| `sync_config.json` (optional override), `sync_state.json`, `sync_meta.json`, `sync_log.txt` | Blake Cloud Service configuration and state |

## Privacy and honest limits

- Blake does not collect telemetry or send data anywhere unless you choose to
  sign in to Blake Cloud Service (Google sign-in through the built-in
  Firebase / Google project, or your own project via `sync_config.json`).
- Blake Cloud Service encryption is automatic and the cloud files are unreadable
  without the signed-in Google account's key, but it is **not zero-knowledge**:
  someone with full access to your Google account, or Google itself, could recover
  the key. Local files are not encrypted; the key and tokens on disk are sealed
  with Windows DPAPI. Details are in [docs/CLOUD_SYNC.md](docs/CLOUD_SYNC.md).
- Shields run inside the WebView2 engine, which has gaps compared with a browser
  that ships its own network stack. Every gap is listed in
  [docs/KNOWN-LIMITS.md](docs/KNOWN-LIMITS.md); no control silently does nothing.

## Project layout

| Path | Purpose |
| --- | --- |
| `native\src\app.cpp` | Win32 host: windows, WebView2 tabs, native panels, settings, IPC |
| `native\src\browser_reg.h` | Per-user Windows registration as a browser and handler for web links and documents (shared by the app, installer and uninstaller) |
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
| `shieldscore\` | Rust Shields core (cdylib + rlib), see `shieldscore\src\lib.rs` |
| `wallscore\` | Rust wallpaper engine (slideshow scheduling, playlists, shuffle, fit) |
| `native\build.ps1` | Build script (w64devkit + cargo) |
| `native\assets\` | Icon, manifest, resource script, filter catalog, default wallpaper |
| `native\third_party\webview2\` | Vendored WebView2 SDK header and x64 loader |
| `native\tools\make_icon.py` | Regenerates `native\assets\app.ico` from an image |
| `native\bin\` | Built application and runtime files |
| `installer\` | `BlakeSetup.exe` wizard + uninstaller; sources in `installer\src\`, build script `installer\build_setup.ps1`, release helper `installer\release.ps1` |
| `docs\` | Cloud sync guide, known limits, architecture notes |

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for how the pieces fit together,
and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for third-party software and
licenses.

## License

MIT. See [LICENSE](LICENSE).
