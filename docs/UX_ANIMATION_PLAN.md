# Blake UI motion plan

Status: working document. Stage 1 shipped in v1.0.14; Stage 2 is next.

Reference: the UX & Animation Principles sheet shared with the project, checked against the sources listed at the end.

Blake is a browser, so the most common things people do in it (switch tabs, type, scroll, hover the toolbar) happen dozens of times an hour. Motion is added only where it explains something: where a surface came from, what changed, where the thing went. Everything else stays still.

## Ground rules

| # | Rule | What it means in Blake |
| --- | --- | --- |
| 1 | Under 300 ms | Every UI animation is 300 ms or less. Feedback on input (press, toggle, hover colour) is 90 to 100 ms. A panel or page change is 160 to 260 ms. |
| 2 | Feedback inside 100 ms | Anything that acknowledges a click starts on the same frame. Loading and download indicators appear at once and never wait for an animation. |
| 3 | Enter softly, leave quickly | Surfaces enter with ease-out and leave with ease-in; leaving is 20 to 40 ms shorter than entering. |
| 4 | No animation between the user and the result | Timers only gate visuals, never the action. Closing a tab still closes the tab; reduced motion removes the wait (see rule 9). |
| 5 | Transform and opacity first | Movement uses `transform` and `opacity` only, the two properties the compositor can animate without repainting. Existing colour transitions (background, border, colour) stay. The one layout change (tab strip reflow) is done with FLIP so neighbours move by `transform`. |
| 6 | Grow from where it came from | Menus, popups and popovers scale or slide from their trigger corner, set with `transform-origin` when they open. |
| 7 | Interruptible | Use CSS transitions and the Web Animations API. A surface that is closing when it is asked to open again simply continues; nothing queues behind a fixed JS tween. |
| 8 | Stagger only on entry, never more than 8 | Stagger applies to things appearing for the first time, 12 to 24 ms per item, capped at 6 to 8 items. Re-renders never stagger. |
| 9 | Respect reduced motion | One `@media (prefers-reduced-motion: reduce)` block per page removes movement, scale and stagger and leaves colour feedback. Native animations (toast slide, sidebar slide) check `SystemParametersInfo(SPI_GETCLIENTAREAANIMATION)`. On Windows, WebView2 maps the Animation effects setting to `prefers-reduced-motion`. |
| 10 | Frequency rule | Tab switching, typing, URL updates, scrolling, window resize, fullscreen and hover colour do not animate. The existing animation option (fast / smooth) stays and behaves as the short version of the same tokens. |

### Tokens

The pages already expose `--dur`, `--dur-med` and `--ease` from the appearance profile (`lbResolveAppearance`: smooth `.26s` / `.16s`, fast `.08s` / `.06s`). The plan keeps those and adds the rest to the same place, so one profile controls everything:

| Token | Value | Used for |
| --- | --- | --- |
| `--dur-fast` | `.09s` | press, hover colour, toggle knob, badge bump |
| `--dur-med` | `.16s` (fast: `.06s`) | pills, rows, card hover, tab reflow |
| `--dur` | `.26s` (fast: `.08s`) | surfaces entering: menu, popup, sidebar, theme wipe |
| `--ease` | smooth `cubic-bezier(.16,.84,.30,1)` (existing) | existing colour and state transitions |
| `--ease-out` | `cubic-bezier(.2,0,0,1)` | anything entering or acknowledging input |
| `--ease-in` | `cubic-bezier(.3,0,1,1)` | anything leaving for good |

Under `prefers-reduced-motion: reduce` the three duration tokens drop to `1ms`, the looping keyframes (`incBlink`, `encBlink`, `dlBob`, `dlShimmer`, `dlSpin`, `scPulse`) become static, and the JS helpers skip FLIP and stagger.

Easing and durations follow Material 3 (standard `cubic-bezier(0.2, 0, 0, 1)`, short 100 to 200 ms, medium 250 to 300 ms) and Fluent motion (fast-out slow-in for entry, 167 to 333 ms). NN/g's 100 to 400 ms range is treated as the ceiling: at 500 ms motion starts to read as a delay.

## Principles mapped to Blake

| Principle | Where it lands | What changes |
| --- | --- | --- |
| Exaggeration | small confirmations | Saved bookmark star pops (`scale` 1 to 1.16 and back), the download tick lands with a ring pulse, the shield badge bumps 1 px when its count changes. Nothing else overshoots. |
| Origin awareness | menus, submenus, popups, new tab, sidebar, toast | Each surface gets its `transform-origin` from the trigger: toolbar menus open from the bottom corner nearest the button, the sidebar slides in from its edge, a new tab grows from the + button, a toast rises from where it sits. |
| Staggering | main menu first open, settings sections, new tab cards | 12 to 16 ms per row in menus and settings (max 6 rows), 24 ms per card on the new tab page (max 8). First open only. |
| Squash and stretch | toolbar and tab press | Only the existing `:active` press (`scale(.93)`), now eased over 90 ms instead of snapping. No squash in the chrome. |
| Rubber banding | not used | The tab strip scroll is native; adding over-scroll would fight it. |
| Doherty threshold | loading bar, download ring, menu open | Indicators are visible on the same frame as the action; menus open in one frame, then their rows settle in 140 ms. |
| Anticipation | hover and press states | Hover colour arrives within 100 ms before the click; the toggle knob moves a beat before the track colour finishes. |
| Fitts's law | hit areas | Tab close and tab mute get a hit area of at least 24 px around an 18 px target. Hit areas are a usability fix that rides along with the motion pass. |
| Slow in, slow out | every transition | `--ease-out` on entry, `--ease-in` on exit; no linear motion except progress and spinner loops. |
| Hick's law | main menu | Not motion: the menu stays as short as it is and nothing new is added to it. |
| Follow-through | menu rows, toast, download done | Rows settle 12 to 16 ms apart after the panel arrives; the download check draws after the ring completes; the done state stays 2.6 s (already true). |
| Arcs | not used | Straight easing reads calmer in a browser frame; curves stay on the tab drag ghost, which already exists. |
| Von Restorff | active tab, download done | Only the active tab changes state colour when tabs are switched; the download button is the only toolbar button with a completion state. |
| Timing | all | See tokens. Nothing over 300 ms. |
| Interruptible motion | menus, popups, sidebar, tabs | CSS transitions and WAAPI only. Tab close runs on the DOM side while the native close is sent once the visual starts; opening the sidebar while it fades out retargets the same transition. |
| Secondary action | save, copy, download | One flourish per action, never two: star pop, copy tick, download tick. |
| Solid drawing | shadow and depth | Only lifted surfaces carry a shadow: the dragged tab ghost, popups and menus. Static surfaces stay flat. |
| Frequency of use | see rule 10 | Tab switching, typing, URL updates, scroll, resize, fullscreen: no motion. |
| Peak-end | download, copy link, save | Actions end on a clear, quiet final state instead of trailing motion. |

## Surfaces: today and planned

### Browser chrome (`kChromeHtml`)

| Surface | Today | Planned |
| --- | --- | --- |
| Tab opening (`renderTabs`) | The tab element is created and appears; the strip widens in steps because the host width is set inline. | The new tab scales in from the + side and fades over `--dur-med` with `--ease-out`. Neighbours get a FLIP `translateX`, so the strip opens smoothly. |
| Tab closing (`tabClose`) | Adds `.closing` (`max-width: 0`, `opacity: 0`) and waits 140 ms, then sends `close`. The tab snaps shut and neighbours jump. | FLIP: neighbours glide to their new positions over `--dur-med`, the closed tab fades and folds toward its own centre (delete collapse). The native close is still sent at once; the 140 ms DOM wait only holds the visual. Reduced motion skips it. |
| Tab switch | No motion; active colour and border 120 ms. | Unchanged. |
| Toolbar buttons (`.ic`, `.wbtn`, `#btnAddrStar`) | Background and colour 100 to 120 ms; the `:active` `scale(.93)` snaps. | Add `transform` to the 90 ms transition so press and release read as a press. |
| Bookmark star (`#btnAddrStar`) | Fills instantly when saved. | `--dur-med` pop on save, colour 90 ms. |
| Loading bars (`#progress`, `#addrProg`) | Slide keyframes while loading, fade out 150 to 200 ms. | Unchanged; add a static bar under reduced motion. |
| Download button (`updateDlIndicator`) | The ring's `stroke-dashoffset` is set directly, so it snaps on each progress tick. `.done` swaps in the tick with scale and opacity 180 ms. | The ring animates `stroke-dashoffset` over 260 ms linear. The done tick draws itself (220 ms `--ease-out`) and the ring fades. Reduced motion: ring snaps, tick is static. |
| Download rows (`kSubmenuHtml`, `.dl-row`) | Indeterminate shimmer only. | The determinate fill uses `scaleX`; a newly added row enters with the submenu stagger. The percent text counts with the odometer (Stage 2). |
| Main menu (`kMenuHtml`, native `ShowMenu`) | The window is shown with `SW_SHOW`; rows are fully drawn. | In-page entrance: rows fade and move 8 px along the open axis over `--dur-med` with `--ease-out`; the first 6 rows stagger 16 ms. `transform-origin` is set from the trigger corner sent in the menu message. Closing stays instant, like Windows menus. |
| Submenu (`kSubmenuHtml`, `ShowSubmenuPopup`) | Appears fully drawn. | Same entrance, 120 ms, 12 px slide from the parent row, stagger 12 ms. |
| Sidebar popup (`kSidebarHtml`, `RevealSidebar`) | Alpha 0 to 255 once the first frame is painted; no movement. | A 12 px slide in from its edge plus the existing fade over `--dur` with `--ease-out`; collapse mirrors it over `--dur-med`. The first-paint reveal timer on the native side is unchanged. |
| Toast (native `ShowToastPopup`) | `ShowWindow` at alpha 244, `ShowWindow(SW_HIDE)` after 2.4 s. | Slide up 8 px and fade in 160 ms; fade out 120 ms before hiding (the native hide gets a short timer first). Reduced motion: instant, as now. |
| Profile and workspace popups | Same as the main menu. | Same entrance as the main menu. |

### New tab page (`kNewTabHtml`)

| Surface | Today | Planned |
| --- | --- | --- |
| Cards and links | Drawn at once on open. | On page load only: cards fade and rise 8 px with a 24 ms stagger, 200 ms `--ease-out`, max 8 items. Never replays when switching back. |
| Hover lift | 100 to 120 ms already. | Unchanged. |

### Settings (`kSettingsHtml` and the in-tab copy)

| Surface | Today | Planned |
| --- | --- | --- |
| Section switch (`.sec.active`) | `lbSecIn` at `--dur` with `--ease`. | `--dur-med` with `--ease-out`; rows stagger 16 ms on the first show of a section, max 6. |
| Toggles (`.sw`) | Background swap only; the knob snaps. | Knob `translateX` over `--dur-med` with `--ease-out`; the track colour follows over `--dur-med`, 20 ms behind (anticipation). |
| Theme switch (dark / light / system) | Everything recolours together through the existing colour transitions. | 260 ms circular reveal from the toggle (`clip-path` circle, or a View Transition when available), only when the animation option is smooth and motion is not reduced. |
| Animation option (fast / smooth) | Sets `--dur` and `--dur-med`. | Kept; fast maps every token to its short value. |

### Extensions page (`kExtensionsHtml`)

| Surface | Today | Planned |
| --- | --- | --- |
| Enable switch | Snaps. | Same knob motion as settings toggles. |
| Card hover | Colour transition exists. | Add `transform: translateY(-1px)` over `--dur-med`; reduced motion keeps colour only. |

### Native window

Resize, maximize, fullscreen and snap get no motion. Those belong to Windows.

## From the 10 high-craft transitions: what Blake takes

| Transition | Taken? | Where and why |
| --- | --- | --- |
| Dark-mode wipe | Yes, Stage 2 | Settings theme switch: the new theme spreads from the toggle (origin awareness). |
| Number odometer | Yes, Stage 2 | Download percent in the downloads list: digits roll instead of swapping. |
| Checkmark draw | Yes, Stage 1 | Download finished tick in the toolbar: the ring completes, then the tick draws. |
| Delete collapse | Yes, Stage 1 | A closed tab folds away and the rest of the strip closes the gap (FLIP). |
| Drag lift | Already exists | Dragged tab ghost. No change. |
| Toast stack | No | Blake shows one toast line at a time; a stack would invent a feature. The single toast gets its slide entrance instead. |
| Swipe actions | No | No touch gesture rows in the desktop UI. |
| Avatar fan-out | No | No stacked avatars anywhere. |
| Carousel depth | No | No carousels. |
| Text decode | No | Scramble text reads as decoration in a browser frame. |

## Stages

### Stage 1: browser chrome
1. `--dur-fast`, `--ease-out`, `--ease-in` tokens and the reduced-motion block in `kChromeHtml`, `kMenuHtml`, `kSubmenuHtml`, `kSidebarHtml`; static fallbacks for the loops.
2. Tabs: opening FLIP, closing FLIP (delete collapse), press easing.
3. Toolbar press easing, bookmark star pop.
4. Download ring `stroke-dashoffset` transition and the tick draw.
5. Menu, submenu and popup row entrance with origin from the trigger; stagger on first open only.
6. Sidebar slide in and out (sidebar page plus the reveal state).
7. Toast slide in and out (native timer plus the in-page transition).
8. Hit areas for tab close and mute (24 px).

Checked in the lab: light and dark, smooth and fast, reduced motion on and off, vertical and classic layouts, dense and compact densities. Screenshots before and after for the release notes.

### Stage 2: pages
New tab stagger; settings knob, section stagger and theme wipe; extensions switch and card lift; download percent odometer. The `kSettingsHtml` copy inside `app.cpp` is kept in sync (the `var anim=s[p+'_anim']` block is duplicated there).

### Stage 3: audit
Measure every transition against the tokens, remove anything not in this document, and update this file with the final table.

## Deliberately not animated
- Tab switching, typing, URL updates, scroll, window resize, fullscreen, snap.
- Hover feedback longer than 100 ms or with movement on toolbar icons.
- Anything that loops forever except the existing progress, spinner, shimmer and incognito indicators.
- Sounds, confetti, bounce loops, parallax.
- Menu closing (instant, matching Windows menus).

## How the work is verified
- Lab build from source, CDP screenshots and timings; reduced motion tested with `Emulation.setEmulatedMedia` (`prefers-reduced-motion: reduce`) and the Windows Animation effects setting.
- Release checks: `run_all.ps1` suites, `check_js.cjs`, `check_enc.ps1`.
- Each stage ships with release notes describing in one line what moves.

## References
- UX & Animation Principles reference sheet shared with the project (19 principles, 20 more, 10 high-craft transitions).
- Page Laubheimer, Executing UX Animations: Duration and Motion Characteristics, NN/g, 2020. https://www.nngroup.com/articles/animation-duration/
- Aurora Harley, Timing Guidelines for Exposing Hidden Content, NN/g, 2015. https://www.nngroup.com/articles/timing-exposing-content/
- Aurora Harley, Animation for Attention and Comprehension, NN/g, 2014. https://www.nngroup.com/articles/animation-usability/
- Material Design 3, Easing and duration. https://m3.material.io/styles/motion/easing-and-duration
- Material Design 3, Motion physics system (spring to curve conversion table). https://m3.material.io/styles/motion/overview/specs
- Microsoft Learn, Motion in Windows. https://learn.microsoft.com/en-us/windows/apps/design/signature-experiences/motion
- Microsoft Learn, Timing and easing. https://learn.microsoft.com/en-us/windows/apps/design/motion/timing-and-easing
- W3C WAI, Understanding SC 2.3.3: Animation from Interactions. https://www.w3.org/WAI/WCAG22/Understanding/animation-from-interactions.html
- MDN, prefers-reduced-motion. https://developer.mozilla.org/en-US/docs/Web/CSS/Reference/At-rules/@media/prefers-reduced-motion
- web.dev, Animations and performance. https://web.dev/articles/animations-and-performance
- web.dev, Stick to compositor-only properties and manage layer count. https://web.dev/articles/stick-to-compositor-only-properties-and-manage-layer-count
- Laia Tremosa, UI Animation: How to Apply Disney's 12 Principles of Animation to UI Design, IxDF, 2022. https://www.interaction-design.org/literature/article/ui-animation-how-to-apply-disney-s-12-principles-of-animation-to-ui-design
- Chromium, ui/gfx/animation/animation_win.cc (Windows reduced motion via SPI_GETCLIENTAREAANIMATION). https://chromium.googlesource.com/chromium/src/+/refs/tags/142.0.7444.60/ui/gfx/animation/animation_win.cc
