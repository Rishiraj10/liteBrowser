# Known Limits (Shields on WebView2)

Gaps where the WebView2 engine cannot match a browser with its own network stack, the closest approach shipped, and any panel control shown unavailable with a reason. No switch silently does nothing.

## Request interception / blocking
- **Cache hits, speculative loads (prefetch/preconnect), WebSocket handshakes, and requests made before filters were registered** may not be seen by the `WebResourceRequested` hook. Where a browser argument or setting exists to disable the feature it is turned off; otherwise the hole is listed here. Verified: standard subresource (script, image, XHR, fetch) and WebSocket requests are intercepted.
- **WebSocket blocking**: the hook reports WebSocket connections but the existing test harness has not confirmed reliable termination of an already-open WebSocket; listed pending (N1).
- **Blocking looks like a response, not a failure** (Approach A): blocked requests arrive at the page as HTTP 403 instead of a network failure. Anti-adblock scriptlets are run to neutralize detection; if a specific wall cannot be neutralized, the interception layer can be swapped to DevTools `Fetch.failRequest` (option B) without changing the decision function.

## Frame and worker attribution
- The resource hook reports the request and resource context, not the initiating frame. Main-frame vs iframe is inferred from navigation tracking; rare edge cases (nested iframes created before tracking begins) may misattribute party.
- **Worker requests** (shared/service worker) are registered environment-global and attributed to environment-global default settings, counted globally — not per-tab. Their counts do not appear in a specific tab's Shields panel.

## Cosmetic filtering / scriptlets
- **Shadow DOM / closed shadow roots**: elements inside closed shadow roots are not hidden by the inject stylesheet. Coverage reduced; documented.
- **Sandboxed frames without script permission**: no page code runs, so scriptlets do not execute there (nothing to patch).
- **about:blank / srcdoc iframes**: the document-created hook covers them where WebView2 allows; behavior verified on the test set.
- **Generic hiding**: skipped when the page has the `generichide` flag or the level is Allow all / Shields down.

## Network features
- **CNAME uncloaking**: checking the real host behind DNS aliases would need a DNS lookup per request; this would require a DNS lookup per request and stall the UI thread. Not implemented. Rules matching the request host directly still apply.
- **$csp / $replace / response-header editing**: the resource hook cannot rewrite a real server response. `$csp` directives and `$replace` rules are not supported via the hook. (DevTools Fetch response-stage could apply CSP to main-frame documents only if option B is adopted.)
- **Subresource URL rewriting (removeparam / HTTPS upgrade)**: the request URI cannot be changed in flight through the hook. Main-frame removeparam and HTTPS upgrades are handled by cancelling in `NavigationStarting` and re-navigating (no history entry). Subresource removeparam is unsupported.

## Cookie / storage controls
- WebView2 offers a tracking-prevention level, the cookie manager, and DevTools Protocol storage clearing — but **not** Chromium's content settings or partitioned/ephemeral third-party storage. Ephemeral third-party storage has no equivalent here.
- Sweeping cookies after responses arrive has a race window (a script can read a cookie before it is removed); the window is measured and recorded during testing.
- Per-origin storage clearing goes through the DevTools Protocol `storage` domain.

## Fingerprinting
- Strict mode was retired upstream (engine 1.64); only Allow and Standard are built. Patches run at document start in every frame; frames created before the patch runs see original values. Dedicated workers and closed frames are not patched. Patched functions report native code strings and descriptor attributes are kept, but timing-based detection remains possible.

## Private windows
- Private/incognito windows use a separate WebView2 environment + user-data folder; counters, logs, and overrides stay in memory and are dropped on close. Nothing from a private session touches the settings store.

## Memory use
- **The WebView2 runtime sets the floor.** Even with every page suspended and the window minimized, WebView2 keeps its browser process, GPU process, network/storage utilities and crash handler alive. Measured on Windows 11 with runtime 159 and a fresh profile, that floor is roughly 70 MB private working set; `Blake.exe` itself is under 2 MB. Idle memory therefore cannot reach native-browser numbers while Blake is built on WebView2, and Task Manager lists the runtime's processes under the name "WebView2 Manager" regardless of the host application's branding.
- **Memory Saver runs one shared renderer.** With Memory Saver on (the default) Blake passes `--renderer-process-limit=1` to WebView2, so the toolbar, New Tab and page WebViews run in one renderer process instead of one per WebView. That removes about 15-17 MB from an idle New Tab window, but tabs no longer get separate renderer processes: a crash in one page can affect the others (including the toolbar), and isolation between tabs is weaker than with per-WebView renderers. Turning Memory Saver off restores per-WebView renderers after restarting Blake.
- **Levels.** Moderate keeps background tabs alive and only lowers their memory priority. Balanced suspends a hidden tab 30 seconds after you leave it. Maximum (default) suspends hidden tabs as soon as they are hidden (after an audio/video check) and hibernates all tabs that are not playing audio, internal pages or on the keep-active list while the window is minimized; the active tab is resumed on restore. Settings saved by versions before Maximum became the default move from Balanced to Maximum once.
- **Idle trimming.** While Blake is minimized, unfocused or has had no input for 30 seconds, the WebViews are switched to WebView2's low memory usage target level; the toolbar, sidebar and visible tabs return to normal when the window is back in front and in use.
- **Peak memory depends on the pages.** A loaded site's memory belongs to that site. No fixed peak can be guaranteed: with several heavy pages loaded the renderer follows the pages' own footprint.

## In-app updates
- **Needs a public feed.** The default update feed is the GitHub "latest release" API of the project repository. While that repository is private, GitHub answers HTTP 404, so the About card only reports the error; end users also cannot download assets from a private release anonymously. Make the repository public, or host a manifest and installer at a public HTTPS URL and point `kUpdateFeedUrl` (in `native\src\app.cpp`) or `LB_UPDATE_URL` at it.
- **No code signing.** `BlakeSetup.exe` is not signed by a trusted publisher and the updater does not verify an Authenticode signature. When the feed publishes a SHA-256 (`digest` or `sha256`) the download must match it and the partial file is deleted otherwise; without a published hash only the HTTPS transport and the `MZ` header are checked. A compromised feed or hosting server could therefore serve a different installer, and SmartScreen may warn on first run.
- **Install folder must be writable.** The installer replaces files next to the running `Blake.exe`. The default `%LOCALAPPDATA%\Programs\Blake` is writable; for an install under a protected folder (for example `C:\Program Files`) the write probe fails and a new `BlakeSetup.exe` has to be run manually with administrator rights.
- **Network.** `api.github.com` (or the configured feed and download hosts) must be reachable; system proxy settings are used. Checks and downloads only run when you click the buttons.
- **Version numbers only.** The feed version and the installed version are compared numerically (`1.10.0` is newer than `1.9.0`; a leading `v` is ignored) and an equal or older version is never offered, so releases need a numeric tag or manifest `version`.
- **Process exit and waiting.** The app closes all windows right after starting the installer instead of showing the close confirmation; the installer waits at most 30 s for `Blake.exe` to exit and then for no copy to be running from the same folder. If the install cannot complete (for example another copy stays open), the installer exits with an error and Blake is not restarted.
- **Download cache.** The verified installer stays in `%TEMP%\BlakeUpdate\BlakeSetup-<version>.exe` after a successful update (delete the folder to reclaim the space); partial or mismatched downloads are removed.

## Platform
- Windows x64 only (out of scope: other operating systems, a separate Chromium fork, built-in rewards/ads).

## Protected media (DRM)
- **Widevine comes from WebView2's component updater.** Spotify and other DRM sites need the Widevine CDM, which WebView2 installs into the profile on first start and needs a network connection once. Until that download finishes, protected audio and video cannot play; non-DRM media is not affected. If a player was already open, reload the page or restart Blake once.

## Panel controls shown unavailable
Any protection WebView2 cannot provide is rendered in the Shields panel as unavailable with a short reason (e.g. "Worker counts not attributed per tab", "CNAME uncloaking not supported").
