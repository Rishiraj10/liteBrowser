//! wallscore FFI - Blake background engine (Rust core).
//!
//! Owns the slideshow/background decisions for the host: which pictures play (the chosen folder
//! / album only), which picture comes next (ring order or shuffle), when the slideshow needs to
//! wake up, and the fit rules for wallpaper layers. Rendering itself stays in the WebView CSS layers,
//! so this core does no drawing, spawns no threads, allocates nothing at rest, and only runs
//! for a few microseconds when a rotation is actually due.
//!
//! Extern "C" ABI, loaded by the host as wallscore.dll (same pattern as shieldscore.dll).

#![allow(non_snake_case)]

use std::ffi::c_int;

/// Built-in gradient backgrounds; always present in the library, in this order.
pub const BUILTINS: [&str; 5] = [
    "builtin:aurora",
    "builtin:violet",
    "builtin:ember",
    "builtin:jade",
    "builtin:rose",
];

pub const MIN_INTERVAL_SECS: i64 = 5;
pub const MAX_INTERVAL_SECS: i64 = 86_400;
pub const DEFAULT_INTERVAL_SECS: i64 = 1800;

/// Splits a pipe-separated token list (library / album), trimming and dropping empty entries.
pub fn tokens(list: &str) -> Vec<String> {
    list.split('|')
        .map(|x| x.trim())
        .filter(|x| !x.is_empty())
        .map(|x| x.to_string())
        .collect()
}

/// Canonical library: built-ins first, then every other token once, in its original order.
pub fn library_tokens(library: &str) -> Vec<String> {
    let mut out: Vec<String> = BUILTINS.iter().map(|s| s.to_string()).collect();
    for t in tokens(library) {
        if !out.contains(&t) {
            out.push(t);
        }
    }
    out
}

/// Slideshow playlist: exactly the pictures of the chosen folder (the album). The library
/// (built-in gradients + imported photos) never leaks into the slideshow, so an empty album
/// yields an empty playlist and the host can show the plain gradient instead.
pub fn playlist_tokens(slideshow: &str, _library: &str) -> Vec<String> {
    tokens(slideshow)
}

/// Index of the picture to show next. Ring order by default; shuffle picks a pseudo-random
/// other entry from the playlist (never the current one when there is a choice).
pub fn next_index(cur: &str, playlist: &[String], shuffle: bool, seed: u32) -> Option<usize> {
    let n = playlist.len();
    if n == 0 {
        return None;
    }
    if n == 1 {
        return Some(0);
    }
    let idx = playlist.iter().position(|t| t == cur);
    if shuffle {
        let mut s = seed ^ 0x9E37_79B9;
        for _ in 0..8 {
            s = s.wrapping_mul(1_664_525).wrapping_add(1_013_904_223);
            let pick = ((s >> 8) as usize) % n;
            if Some(pick) != idx {
                return Some(pick);
            }
        }
        return Some(match idx {
            Some(i) => (i + 1) % n,
            None => 0,
        });
    }
    Some(match idx {
        Some(i) => (i + 1) % n,
        None => 0,
    })
}

/// Milliseconds until the slideshow should next wake the host:
///   -1 = not a slideshow (no timer needed)
///    0 = act now (start the clock, or advance: the interval has elapsed)
///   >0 = schedule the timer for this many milliseconds from now
///
/// The host arms a one-shot timer for exactly this delay, so a 1-hour or 1-day interval costs no
/// per-second wakeups at all.
pub fn next_delay_ms(mode: &str, interval_secs: i64, last: i64, now: i64) -> i64 {
    if mode != "slideshow" {
        return -1;
    }
    let interval = interval_secs.clamp(MIN_INTERVAL_SECS, MAX_INTERVAL_SECS);
    if last <= 0 {
        return 0;
    }
    let elapsed = now - last;
    if elapsed >= interval {
        return 0;
    }
    (interval - elapsed) * 1000
}

/// CSS declarations for a wallpaper layer with the requested fit (mirrors the JS renderer).
pub fn fit_css(fit: &str) -> &'static str {
    match fit {
        "fit" => "background-size:contain;background-repeat:no-repeat;background-position:center;",
        "stretch" => "background-size:100% 100%;background-repeat:no-repeat;background-position:center;",
        "tile" => "background-size:auto;background-repeat:repeat;background-position:left top;",
        "center" => "background-size:auto;background-repeat:no-repeat;background-position:center;",
        _ => "background-size:cover;background-repeat:no-repeat;background-position:center;",
    }
}

/// Flattens a slideshow timer decision plus the picture to show into a single call-free result.
pub struct TickPlan {
    /// Milliseconds until the next wake (-1 when not a slideshow).
    pub delay_ms: i64,
    /// Start the clock now (write `now` as the last-advance time) without rotating.
    pub start_clock: bool,
    /// Rotate to the next picture now.
    pub advance: bool,
}

pub fn plan_tick(mode: &str, interval_secs: i64, last: i64, now: i64, playlist_len: usize) -> Option<TickPlan> {
    let delay = next_delay_ms(mode, interval_secs, last, now);
    if delay < 0 {
        return None;
    }
    if delay > 0 {
        return Some(TickPlan { delay_ms: delay, start_clock: false, advance: false });
    }
    // Due now: the clock needs starting first, or there must be at least two pictures to rotate.
    if last <= 0 {
        return Some(TickPlan { delay_ms: 0, start_clock: true, advance: false });
    }
    if playlist_len < 2 {
        return None;
    }
    Some(TickPlan { delay_ms: 0, start_clock: false, advance: true })
}

// ---------------------------------------------------------------------------
// FFI: UTF-16 in/out. String results return the number of UTF-16 code units written
// (excluding the NUL terminator); when the buffer is too small they return -(needed + 1).
// ---------------------------------------------------------------------------

unsafe fn read_wide(p: *const u16) -> String {
    if p.is_null() {
        return String::new();
    }
    let mut len = 0usize;
    while *p.add(len) != 0 {
        len += 1;
    }
    if len == 0 {
        return String::new();
    }
    String::from_utf16_lossy(std::slice::from_raw_parts(p, len))
}

unsafe fn write_wide(s: &str, out: *mut u16, cap: c_int) -> c_int {
    let buf: Vec<u16> = s.encode_utf16().collect();
    let need = buf.len() as c_int;
    if out.is_null() || cap <= need {
        return -(need + 1);
    }
    std::ptr::copy_nonoverlapping(buf.as_ptr(), out, buf.len());
    *out.add(buf.len()) = 0;
    need
}

#[no_mangle]
pub extern "C" fn wall_abi_version() -> u32 {
    1
}

/// Effective playlist for the slideshow: the album (folder) tokens only; empty when no folder is chosen.
/// `library` is accepted for ABI compatibility and ignored.
#[no_mangle]
pub unsafe extern "C" fn wall_playlist(slideshow: *const u16, library: *const u16, out: *mut u16, cap: c_int) -> c_int {
    let v = playlist_tokens(&read_wide(slideshow), &read_wide(library));
    write_wide(&v.join("|"), out, cap)
}

/// Canonical library string: built-ins first, then imported pictures, duplicates dropped.
#[no_mangle]
pub unsafe extern "C" fn wall_library_normalize(list: *const u16, out: *mut u16, cap: c_int) -> c_int {
    let v = library_tokens(&read_wide(list));
    write_wide(&v.join("|"), out, cap)
}

/// Next picture token in `playlist` after `cur` (ring order, or a random other entry when shuffling).
/// Returns the length written, -1 when the playlist is empty.
#[no_mangle]
pub unsafe extern "C" fn wall_next(cur: *const u16, playlist: *const u16, shuffle: c_int, seed: u32, out: *mut u16, cap: c_int) -> c_int {
    let list = tokens(&read_wide(playlist));
    let Some(i) = next_index(&read_wide(cur), &list, shuffle != 0, seed) else {
        return -1;
    };
    write_wide(&list[i], out, cap)
}

/// Milliseconds until the slideshow should next wake the host (-1 = not a slideshow, 0 = act now).
#[no_mangle]
pub extern "C" fn wall_next_delay_ms(mode: *const u16, interval_secs: i64, last: i64, now: i64) -> i64 {
    let m = unsafe { read_wide(mode) };
    next_delay_ms(&m, interval_secs, last, now)
}

/// CSS declarations for the wallpaper layers with the requested fit.
#[no_mangle]
pub unsafe extern "C" fn wall_fit_css(fit: *const u16, out: *mut u16, cap: c_int) -> c_int {
    let f = read_wide(fit);
    write_wide(fit_css(&f), out, cap)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn library_keeps_builtins_first_and_dedupes() {
        let v = library_tokens("img:b.png|builtin:aurora|img:a.png|img:b.png");
        assert_eq!(v, vec!["builtin:aurora", "builtin:violet", "builtin:ember", "builtin:jade", "builtin:rose", "img:b.png", "img:a.png"]);
    }

    #[test]
    fn playlist_is_album_only() {
        let lib = "img:a.png|img:b.png";
        assert!(playlist_tokens("", lib).is_empty());
        assert!(playlist_tokens("  |  ", lib).is_empty());
        assert_eq!(playlist_tokens("img:a.png|img:c.png", lib), vec!["img:a.png", "img:c.png"]);
    }

    #[test]
    fn next_ring_and_shuffle() {
        let list: Vec<String> = ["a", "b", "c"].iter().map(|s| s.to_string()).collect();
        assert_eq!(next_index("a", &list, false, 1), Some(1));
        assert_eq!(next_index("c", &list, false, 1), Some(0));
        assert_eq!(next_index("missing", &list, false, 1), Some(0));
        assert_eq!(next_index("a", &list[..1], true, 1), Some(0));
        assert!(next_index("", &[], false, 1).is_none());
        for seed in 0..200u32 {
            let i = next_index("b", &list, true, seed).unwrap();
            assert_ne!(i, 1, "shuffle must not repeat the current picture (seed {seed})");
        }
    }

    #[test]
    fn delay_logic() {
        assert_eq!(next_delay_ms("none", 60, 100, 1000), -1);
        assert_eq!(next_delay_ms("picture", 60, 100, 1000), -1);
        assert_eq!(next_delay_ms("slideshow", 60, 0, 1000), 0);
        assert_eq!(next_delay_ms("slideshow", 60, 1000, 1030), 30_000);
        assert_eq!(next_delay_ms("slideshow", 60, 1000, 1060), 0);
        assert_eq!(next_delay_ms("slideshow", 1, 1000, 1000), 5_000);
        assert_eq!(next_delay_ms("slideshow", 999_999, 1000, 1000), MAX_INTERVAL_SECS * 1000);
    }

    #[test]
    fn tick_plan() {
        let none = plan_tick("none", 60, 0, 10, 3);
        assert!(none.is_none());
        let start = plan_tick("slideshow", 60, 0, 10, 3).unwrap();
        assert!(start.start_clock && !start.advance);
        let wait = plan_tick("slideshow", 60, 10, 20, 3).unwrap();
        assert!(!wait.start_clock && !wait.advance && wait.delay_ms == 50_000);
        let go = plan_tick("slideshow", 60, 10, 80, 3).unwrap();
        assert!(go.advance && !go.start_clock);
        assert!(plan_tick("slideshow", 60, 10, 80, 1).is_none());
    }

    #[test]
    fn ffi_roundtrip() {
        let mut buf = [0u16; 256];
        let wide = |s: &str| -> Vec<u16> { s.encode_utf16().chain(std::iter::once(0)).collect() };
        let cur = wide("img:a.png");
        let slide = wide("img:z.png");
        let lib = wide("img:a.png|img:b.png");
        // wall_next works on the playlist it is given (ring order: after img:a.png comes img:b.png).
        let n = unsafe { wall_next(cur.as_ptr(), lib.as_ptr(), 0, 7, buf.as_mut_ptr(), 256) };
        assert!(n > 0);
        let got = String::from_utf16_lossy(&buf[..n as usize]);
        assert_eq!(got, "img:b.png");
        let mut buf2 = [0u16; 256];
        let empty = wide("");
        // Empty album -> empty playlist (never the library / built-ins).
        let pn = unsafe { wall_playlist(empty.as_ptr(), lib.as_ptr(), buf2.as_mut_ptr(), 256) };
        assert_eq!(pn, 0);
        let pn2 = unsafe { wall_playlist(slide.as_ptr(), lib.as_ptr(), buf2.as_mut_ptr(), 256) };
        assert_eq!(String::from_utf16_lossy(&buf2[..pn2 as usize]), "img:z.png");
        let small = unsafe { wall_fit_css(slide.as_ptr(), buf.as_mut_ptr(), 2) };
        assert!(small < 0);
        assert_eq!(wall_abi_version(), 1);
    }
}
