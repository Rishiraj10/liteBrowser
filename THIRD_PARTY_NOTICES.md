# Third-Party Notices

Blake Shields (`shieldscore`) incorporates the following third-party software
and data. The Blake host shell and `wallscore` are MIT-licensed (see
[LICENSE](LICENSE)). The components listed below keep their own licenses.

## Engine and filter data

| Component | Source | Version | License | Notes |
|-----------|--------|---------|---------|-------|
| adblock-rust (engine) | github.com/brave/adblock-rust | 0.13.11 (pinned) | MPL-2.0 | Filter parsing and matching, compiled into `shieldscore.dll`. |
| adblock-resources (catalog, scriptlets, resources) | github.com/brave/adblock-resources | pinned with adblock-rust | MPL-2.0 | `catalog.json` and `resources.json` (scriptlets and redirect resources). |
| adblock-lists (unbreak lists) | github.com/brave/adblock-lists | pinned with adblock-rust | MPL-2.0 | Referenced by the bundled filter catalog. |

The filter lists themselves (EasyList, EasyPrivacy, uBlock Origin filters and
others) are downloaded from their upstream publishers at runtime and are
governed by each list's own license and copyright comments. No filter lists are
bundled with the app.

## Rust dependencies (`shieldscore` crate)

| Crate | Version | License |
|-------|---------|---------|
| adblock | 0.13.11 | MPL-2.0 |
| base64 | 0.22 | MIT / Apache-2.0 |
| addr | 0.15 | MIT |
| arc-swap | 1.8 | MIT / Apache-2.0 |
| serde | 1 | MIT / Apache-2.0 |
| serde_json | 1 | MIT / Apache-2.0 |
| ureq | 2 | MIT / Apache-2.0 |

Exact resolved versions are pinned in `shieldscore/Cargo.lock`, and the license
text of each crate is in its package under the Cargo registry cache.

`wallscore` has no third-party crate dependencies.

## Platform

Microsoft Edge WebView2 Runtime (Chromium) is a system component and is not
shipped with Blake. `WebView2Loader.dll` is redistributed from the Microsoft
WebView2 SDK under Microsoft's license terms. The files in `native/third_party/webview2`
come from that SDK.

## MPL-2.0 obligations

The MPL-2.0 components above are file-level copyleft. If you distribute a
`shieldscore.dll` built from them, you must make the source of those components
(including any changes you made to them) available, keep their license and
copyright notices, and state how the source can be obtained. The MIT-licensed
Blake host code is not affected by this.

## Disclaimer

This notice is provided for information only and is not legal advice.
