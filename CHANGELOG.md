# Changelog

<div align="center">
  <img src="docs/media/banner.jpg" alt="Blake - a fast, glassy, native web browser for Windows" width="100%">
</div>

All notable changes to **Blake** are recorded here. Versions follow [Semantic Versioning](https://semver.org/). Every release is published as `Blake_Setup_vX.Y.Z.exe` on the [Releases](https://github.com/Rishiraj10/liteBrowser/releases) page; detailed per-version notes live in [`docs/release-notes`](docs/release-notes).

| Release | Date | Summary |
| --- | --- | --- |
| [v1.0.15](#v1015--2026-12-26) | 2026-12-26 | Downloads settle at 100% and audio keeps playing through hibernation |
| [v1.0.14](#v1014--2026-12-26) | 2026-12-26 | Redesigned glass UI, chrome motion, Shields crash and protected-media fixes |
| [v1.0.13](#v1013--2026-12-26) | 2026-12-26 | UI motion plan: timing budget, tokens and which surfaces animate |
| [v1.0.12](#v1012--2026-12-26) | 2026-12-26 | Frameless auto-hide bar overlays the page instead of moving it |
| [v1.0.11](#v1011--2026-12-26) | 2026-12-26 | Per-workspace profiles and look; saved tabs stop multiplying |
| [v1.0.10](#v1010--2026-12-26) | 2026-12-26 | In-app updates recreate a missing Start Menu shortcut |
| [v1.0.9](#v109--2026-12-26) | 2026-12-26 | Workspace Mode windows and union cloud sync |
| [v1.0.8](#v108--2026-12-26) | 2026-12-26 | One versioned installer asset per release |
| [v1.0.7](#v107--2026-12-26) | 2026-12-26 | Vertical hover sidebar recovers after fullscreen |
| [v1.0.6](#v106--2026-12-26) | 2026-12-26 | Automated CI builds and releases on every push |
| [v1.0.5](#v105--2026-12-25) | 2026-12-25 | Version reporting fix and installer hardening |
| [v1.0.0 – v1.0.4](#v100--v104--2026-12-25) | 2026-12-25 | First public releases |

---

## [v1.0.15] - 2026-12-26

### Fixed
- **Downloads could stay stuck at 100% as "In progress" forever.** For downloads started by clicking a link on a page, the WebView2 runtime saves the file but can fail to report that the download finished. Blake now re-checks the download state while a download is active and settles it from the file on disk once the file has reached its expected size and holds there. History, the downloads popup ("Complete"), the "Downloaded: ..." notice and the frameless peek follow the same path as before. Slow downloads still finish only when the server is done.

### Changed
- **Tabs that are playing audio or video are no longer suspended or hibernated.** Memory Saver (every level), Hibernate and "Hibernate other tabs" leave any tab that is playing sound running in the background with the low memory target instead of freezing it. Forced Hibernate shows "Tabs playing audio are not hibernated" and leaves playback alone. If playback starts while a suspension is in flight, the tab is resumed so the sound is never cut. When playback stops, Memory Saver resumes its normal schedule for that tab after the usual delay.
- **Pinned tabs keep their existing behaviour.** A pinned tab that is playing audio or video gets the same protection and keeps playing while hidden; a pinned tab with nothing playing suspends and hibernates exactly as before.

### Under the hood
- `SuspendTab` and the `media_check` result keep a tab active with the low memory target while `playing_audio` is set; `OnTabAudioChanged` cancels or re-arms suspension; `OnTabSuspended` resumes a tab if audio started during the suspend call.
- A download watchdog timer (`kTimerDlWatch`, 800 ms) re-reads the download state and the file size on disk; `MarkDownloadDone` settles the row once.

Full notes: [v1.0.15 release notes](docs/release-notes/v1.0.15.md)

---

## [v1.0.14] - 2026-12-26

### Added
- **Stage 1 motion for the browser chrome**: tab open and close, toolbar press, bookmark star pop, download ring and tick, menu and submenu entrance, sidebar slide and toast slide. All inside the 300 ms budget, following the smooth / fast option, off with reduced motion.

### Changed
- **New visual layer** on the browser bar, bookmarks bar, main menu, right-click submenu, vertical-tabs sidebar, Settings, Extensions, dialogs, drawers and form controls: pill address bar with an accent focus ring, rounded accent-tinted tabs, themed scrollbars. Layout, options, IDs and toolbar button sizes are unchanged. Follows dark, light, system, accent colour, glass, compact density and the vertical layout.
- **Shields panel and sub-pages follow the app theme colours** when the Shields engine is loaded.

### Fixed
- **Tab close crash with Shields active.** Closing a tab read the tab's site after the tab object had been freed. The site name is now copied before the tab is released.
- **Spotify songs and other DRM audio failed while ads played.** `--disable-component-update` kept WebView2 from installing the Widevine CDM. The flag is removed; the component updater installs Widevine on first start.

### Under the hood
- `/*LB_DESIGN_V1*/` CSS layer in `web_ui.h` and updated `lbSkin` literals in `web_ui.h` and `app.cpp`; `SettingsFileLock` serialises settings writes.
- `CloseTab` keeps `closed_site` for the Shields forget-me check after `tabs_.erase`.
- WebView2 browser arguments no longer pass `--disable-component-update`.

Full notes: [v1.0.14 release notes](docs/release-notes/v1.0.14.md)

---

## [v1.0.13] — 2026-12-26

### Added
- **[docs/UX_ANIMATION_PLAN.md](docs/UX_ANIMATION_PLAN.md)**: the motion plan the UI work follows. 300 ms ceiling, 100 ms feedback target, `--dur-fast` / `--ease-out` / `--ease-in` tokens on top of the existing animation option, a `prefers-reduced-motion` block for every page, each principle mapped to a surface, four of the ten high-craft transitions picked (theme wipe, download odometer, download tick, tab close collapse), and the parts that stay still. No app behaviour changed in this release; Stage 1 (browser chrome) is next.

## [v1.0.12] — 2026-12-26

### Fixed
- **The toolbar no longer moves or resizes the page.** In frameless mode with the auto-hide top bar, revealing the toolbar used to shove the page down and hiding it pulled the page back. The toolbar now overlays the top strip of the page; page content stays where it is.
- **No dark band on reveal.** The strip behind the toolbar is painted with the same wallpaper/backdrop as the page before the toolbar draws, so the bare dark window layer is not exposed.
- **No dark strip on hide.** With no mid-hover page resize, the stale sliver that briefly showed along the bottom edge is gone.
- Also applies in incognito and workspace windows.

### Under the hood
- `PageTopPx()` keeps the page top constant when the auto-hide bar toggles; the revealed toolbar is carried by the chrome layer over the page.
- `FrameHoleJson()` raises the chrome backdrop clip to the full toolbar height while the bar is hidden. The native cut-out (`FrameHoleRect()`) is unchanged.

<a href="docs/media/hero.jpg"><img src="docs/media/hero.jpg" alt="Blake showing the frosted glass toolbar over a pixel-art night skyline wallpaper" width="100%"></a>

Full notes: [v1.0.12 release notes](docs/release-notes/v1.0.12.md)

---

## [v1.0.11] — 2026-12-26

### Added
- **`WORKSPACE` pill** in the address bar of workspace windows, styled like the `INCOGNITO` pill.
- **Per-workspace profile and look.** First open applies the workspace default (dark, Forest accent, clear glass, smooth motion, dynamic layout, centred address bar, minimal URL, address progress). Appearance and settings changes made inside a workspace stay in that workspace.
- **Workspaces page in Settings.** Lists every workspace with its saved-tab count, creates new ones, opens/switches, renames, and deletes (with confirmation). Incognito windows have no workspace features.
- **Workspace switching without closing the current one.** Opening a workspace from a normal window still minimises it; switching from a workspace window leaves the current workspace open.
- Rename from Settings › Profiles inside a workspace window; the new name appears in the window title and popup.

### Changed
- **Each workspace is fully isolated**: settings, appearance, history, bookmarks, pinned tabs, site permissions, downloads list, extensions, wallpapers, saved tabs and WebView2 data (cookies, logins, localStorage, cache) live in `workspaces\<id>` inside the data folder. Only `workspaces.txt`, cloud sync state and the synced `ws.<id>.*` lines stay shared.
- **Saved tabs stop multiplying.** Pages are canonicalised and deduplicated, a tab closed or navigated away is removed from the saved set immediately, and cloud sync reconciles tab sets as a union across devices.

<a href="docs/media/workspace.jpg"><img src="docs/media/workspace.jpg" alt="A workspace window with the WORKSPACE pill, forest-green accent and frosted glass over the wallpaper" width="49%"></a> <a href="docs/media/workspaces-settings.jpg"><img src="docs/media/workspaces-settings.jpg" alt="Settings > Workspaces listing three workspaces" width="49%"></a>

Full notes: [v1.0.11 release notes](docs/release-notes/v1.0.11.md)

---

## [v1.0.10] — 2026-12-26

### Fixed
- **Start Menu shortcut is recreated by in-app updates.** Update mode (`/U`) now creates a missing Start Menu shortcut instead of only refreshing ones that already exist.
- **Shortcut choices are remembered.** The setup wizard records the Desktop / Start Menu checkboxes under its uninstall key, and updates honour them.
- More installer test coverage for preferences, shortcut recreation and update-mode behaviour.

Full notes: [v1.0.10 release notes](docs/release-notes/v1.0.10.md)

---

## [v1.0.9] — 2026-12-26

### Added
- **Workspace Mode.** Named workspaces, each with its own saved tab set in a dedicated window titled `Blake Workspace — <name>`, created and opened from the Workspaces popup.
- **Cloud sync as a set union** in two additive encrypted record columns (`workspaces` and `wstabs`).

<a href="docs/media/workspaces-popup.jpg"><img src="docs/media/workspaces-popup.jpg" alt="The Workspaces popup opened from the toolbar" width="70%"></a>

Full notes: [v1.0.9 release notes](docs/release-notes/v1.0.9.md)

---

## [v1.0.8] — 2026-12-26

### Fixed
- **One installer asset per release**, published as `Blake_Setup_vX.Y.Z.exe`. The in-app updater prefers this versioned asset and falls back to older asset names.

Full notes: [v1.0.8 release notes](docs/release-notes/v1.0.8.md)

---

## [v1.0.7] — 2026-12-26

### Fixed
- **Vertical hover sidebar no longer gets stuck after exiting YouTube fullscreen.** The reveal timer keeps running while the sidebar should be visible, and the edge-hover timer now self-heals if the sidebar is wanted but hidden or still transparent.

<a href="docs/media/vertical.jpg"><img src="docs/media/vertical.jpg" alt="Vertical layout with the hover-revealed tab sidebar over the wallpaper" width="70%"></a>

Full notes: [v1.0.7 release notes](docs/release-notes/v1.0.7.md)

---

## [v1.0.6] — 2026-12-26

### Added
- **Automated releases.** The **Auto Release** workflow bumps the patch version from the newest tag, commits it, tags it, and calls the **Release** workflow, which builds, verifies and publishes the GitHub release on `windows-latest`.
- **CI workflow** building Blake and the installer, running the version and sandboxed-install checks, and uploading build artifacts.

---

## [v1.0.5] — 2026-12-25

### Fixed
- **Version reporting** (1.0.4 still reported 1.0.3.0): `bump-version.ps1` now updates every version site and `check-version.ps1` verifies sources, binaries and installer payloads.
- **Install and update hardening**: locked-file handling, in-place `/U` upgrade and sandboxed install verification (`verify-install.ps1`).
- **Build targets Windows 10** (`WINVER 0x0A00`) for MSYS2 builds.

Full notes: [v1.0.5 release notes](docs/release-notes/v1.0.5.md)

---

## [v1.0.0] – [v1.0.4] — 2026-12-25

### Added
- **v1.0.0** — first public release: Win32/C++ shell hosting Microsoft Edge WebView2, horizontal and vertical tabs, split view, tab groups, pinning, hibernation, containers, incognito, Blake Shields (Rust filter engine), extensions and userscripts, themes, wallpapers, cloud sync, built-in tools.
- **v1.0.1** — built-in Google sign-in defaults for Blake Cloud Service.
- **v1.0.2** — per-user default-browser and document-handler registration; sidebar glass backdrop fix.
- **v1.0.3** — sidebar glass drops the previous page at once and captures the newly active page immediately.
- **v1.0.4** — YouTube plays hardware-decoded VP9 on PCs without an AV1 decoder; animated GIF wallpapers use a still poster frame in the top bar and sidebar.
