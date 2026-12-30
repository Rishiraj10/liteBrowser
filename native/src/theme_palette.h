// theme_palette.h - wallpaper palette builder for Blake's wallpaper theme feature.
// Reads one picture, extracts its dominant colours and derives a single dark
// theme (browser interface + page recolouring) with checked WCAG contrast.
// Self-contained C++17: no exceptions, no RTTI, no iostream.

#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <string>

namespace lbtheme {

struct Palette {
    bool valid = false;          // true when derived from an image/colour; false = default/fallback
    COLORREF c1 = 0;             // gradient top colour (window/sidebar background)
    COLORREF c2 = 0;             // gradient bottom colour (slightly lighter/different hue than c1)
    COLORREF accent = 0;         // accent (focus borders, selected items, links) - vivid, contrast >= 4.5 on surface
    COLORREF surface = 0;        // dark surface tint (page backgrounds, cards, Command Bar)
    COLORREF surface2 = 0;       // slightly lighter surface (hover/cards)
    COLORREF text = 0;           // main text on surface, contrast >= 7
    COLORREF muted = 0;          // secondary text on surface, contrast >= 4.5
    COLORREF border = 0;         // subtle border on surface
    COLORREF highlight = 0;      // brighter accent variant for hover/highlight
    std::string ToJson() const;  // compact JSON: {"valid":true,"c1":"#RRGGBB",...}
};

// Built-in dark fallback palette (valid=false): neutral dark greys + warm accent.
Palette Default();

// Theme derived from a single colour (wallpaper solid colour mode / missing wallpaper fallback).
Palette FromSolidColor(COLORREF rgb);

// Decode with WIC, extract dominant colours, derive palette; on ANY failure return Default().
Palette FromImageFile(const std::wstring& path);

// Core algorithm on a 32bpp BGRA top-down buffer; same failure fallback -> Default().
Palette FromPixels(const unsigned char* bgra, int w, int h, int strideBytes);

// WCAG contrast ratio 1..21.
double ContrastRatio(COLORREF a, COLORREF b);

// Returns fg adjusted (lightened or darkened toward white/black) until contrast >= ratio.
COLORREF EnsureContrast(COLORREF fg, COLORREF bg, double ratio, bool preferLighter);

// SystemParametersInfoW(SPI_GETHIGHCONTRAST): true when the Windows high-contrast flag is on.
bool HighContrastActive();

// "#RRGGBB" (COLORREF is 0x00BBGGRR).
std::string HexOf(COLORREF c);

} // namespace lbtheme
