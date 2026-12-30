// theme_palette.cpp - wallpaper palette builder (WIC thumbnail + deterministic k-means).
// Self-contained C++17: no exceptions, no RTTI, no iostream.

#include "theme_palette.h"

#include <objbase.h>
#include <wincodec.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <string>
#include <vector>

namespace lbtheme {
namespace {

constexpr int kClusterCount = 6;
constexpr int kLloydIterations = 8;
constexpr double kMinChroma = 0.12;
constexpr int kThumbSize = 48;
constexpr int kThumbStride = kThumbSize * 4;

struct Rgb {
    double r = 0.0;
    double g = 0.0;
    double b = 0.0;
};

struct Hsl {
    double h = 0.0;
    double s = 0.0;
    double l = 0.0;
};

struct Cluster {
    Rgb rgb;
    double weight = 0.0;
};

double ClampD(double v, double lo, double hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

// Rounds to the nearest byte; also maps NaN/negative values to 0.
double RoundByte(double v) {
    if (!(v > 0.0)) return 0.0;
    if (v >= 255.0) return 255.0;
    return std::floor(v + 0.5);
}

Rgb ToRgb(COLORREF c) {
    const unsigned int v = static_cast<unsigned int>(c);
    return Rgb{static_cast<double>(v & 0xFFu),
               static_cast<double>((v >> 8) & 0xFFu),
               static_cast<double>((v >> 16) & 0xFFu)};
}

COLORREF MakeColor(const Rgb& c) {
    return RGB(static_cast<int>(RoundByte(c.r)),
               static_cast<int>(RoundByte(c.g)),
               static_cast<int>(RoundByte(c.b)));
}

// mix(a, b, t) = a * (1 - t) + b * t per channel, rounded.
Rgb MixRgb(const Rgb& a, const Rgb& b, double t) {
    t = ClampD(t, 0.0, 1.0);
    return Rgb{RoundByte(a.r + (b.r - a.r) * t),
               RoundByte(a.g + (b.g - a.g) * t),
               RoundByte(a.b + (b.b - a.b) * t)};
}

Hsl RgbToHsl(const Rgb& c) {
    const double r = ClampD(c.r, 0.0, 255.0) / 255.0;
    const double g = ClampD(c.g, 0.0, 255.0) / 255.0;
    const double b = ClampD(c.b, 0.0, 255.0) / 255.0;
    const double mx = std::max(r, std::max(g, b));
    const double mn = std::min(r, std::min(g, b));
    Hsl o;
    o.l = (mx + mn) / 2.0;
    const double d = mx - mn;
    if (d > 0.0) {
        o.s = o.l > 0.5 ? d / (2.0 - mx - mn) : d / (mx + mn);
        if (mx == r) o.h = (g - b) / d + (g < b ? 6.0 : 0.0);
        else if (mx == g) o.h = (b - r) / d + 2.0;
        else o.h = (r - g) / d + 4.0;
        o.h *= 60.0;
        if (o.h < 0.0) o.h += 360.0;
        if (o.h >= 360.0) o.h -= 360.0;
    }
    return o;
}

Rgb HslToRgb(double h, double s, double l) {
    h = std::fmod(std::fmod(h, 360.0) + 360.0, 360.0);
    s = ClampD(s, 0.0, 1.0);
    l = ClampD(l, 0.0, 1.0);
    const double c = (1.0 - std::fabs(2.0 * l - 1.0)) * s;
    const double x = c * (1.0 - std::fabs(std::fmod(h / 60.0, 2.0) - 1.0));
    const double m = l - c / 2.0;
    double r = 0.0, g = 0.0, b = 0.0;
    if (h < 60.0) { r = c; g = x; }
    else if (h < 120.0) { r = x; g = c; }
    else if (h < 180.0) { g = c; b = x; }
    else if (h < 240.0) { g = x; b = c; }
    else if (h < 300.0) { r = x; b = c; }
    else { r = c; b = x; }
    return Rgb{RoundByte((r + m) * 255.0),
               RoundByte((g + m) * 255.0),
               RoundByte((b + m) * 255.0)};
}

double LinearizeChannel(double v255) {
    const double v = ClampD(v255, 0.0, 255.0) / 255.0;
    return v <= 0.03928 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4);
}

double RelativeLuminance(const Rgb& c) {
    return 0.2126 * LinearizeChannel(c.r) +
           0.7152 * LinearizeChannel(c.g) +
           0.0722 * LinearizeChannel(c.b);
}

double ContrastRgb(const Rgb& a, const Rgb& b) {
    const double la = RelativeLuminance(a);
    const double lb = RelativeLuminance(b);
    return (std::max(la, lb) + 0.05) / (std::min(la, lb) + 0.05);
}

double Dist2(const Rgb& a, const Rgb& b) {
    const double dr = a.r - b.r;
    const double dg = a.g - b.g;
    const double db = a.b - b.b;
    return dr * dr + dg * dg + db * db;
}

template <typename T>
void ComRelease(T*& p) {
    if (p) {
        p->Release();
        p = nullptr;
    }
}

// Derive the single theme from weighted colour clusters (weights need not be normalised).
Palette BuildFromClusters(const std::vector<Cluster>& clusters) {
    double weightSum = 0.0;
    Rgb average;
    for (const Cluster& c : clusters) {
        if (!(c.weight > 0.0)) continue;
        weightSum += c.weight;
        average.r += c.rgb.r * c.weight;
        average.g += c.rgb.g * c.weight;
        average.b += c.rgb.b * c.weight;
    }
    if (!(weightSum > 0.0)) return Default();
    average.r /= weightSum;
    average.g /= weightSum;
    average.b /= weightSum;

    // c1: weighted-average hue, quiet saturation, dark lightness.
    const Hsl base = RgbToHsl(average);
    const Hsl c1Hsl{base.h, ClampD(base.s, 0.0, 0.35), ClampD(base.l, 0.07, 0.15)};
    const COLORREF c1 = MakeColor(HslToRgb(c1Hsl.h, c1Hsl.s, c1Hsl.l));

    // c2: same hue, slightly lighter and a little less saturated.
    const Hsl c2Hsl{c1Hsl.h, ClampD(c1Hsl.s * 0.85, 0.0, 1.0), ClampD(c1Hsl.l + 0.05, 0.0, 0.22)};
    const COLORREF c2 = MakeColor(HslToRgb(c2Hsl.h, c2Hsl.s, c2Hsl.l));

    // surface: midpoint of c1/c2, then darkened a touch. surface2: surface lightened +0.05.
    const Hsl surfMix = RgbToHsl(MixRgb(ToRgb(c1), ToRgb(c2), 0.5));
    const COLORREF surface = MakeColor(HslToRgb(surfMix.h, surfMix.s, std::max(0.06, surfMix.l - 0.02)));
    const Hsl surf2Base = RgbToHsl(ToRgb(surface));
    const COLORREF surface2 = MakeColor(HslToRgb(surf2Base.h, surf2Base.s, ClampD(surf2Base.l + 0.05, 0.0, 1.0)));

    // accent: best (chroma, weight) cluster, or a c1-hue accent for greyscale pictures.
    double maxSat = 0.0;
    for (const Cluster& c : clusters) {
        if (!(c.weight > 0.0)) continue;
        maxSat = std::max(maxSat, RgbToHsl(c.rgb).s);
    }
    bool greyscale = maxSat < kMinChroma;
    Hsl accentHsl;
    if (!greyscale) {
        bool found = false;
        double bestScore = -1.0;
        Hsl bestHsl;
        for (const Cluster& c : clusters) {
            if (!(c.weight > 0.0)) continue;
            const Hsl hc = RgbToHsl(c.rgb);
            if (hc.s < kMinChroma) continue;
            const double score = (hc.s + 0.15) * std::sqrt(c.weight / weightSum);
            if (!found || score > bestScore) {
                found = true;
                bestScore = score;
                bestHsl = hc;
            }
        }
        if (found) accentHsl = bestHsl;
        else greyscale = true;
    }
    if (greyscale) accentHsl = Hsl{c1Hsl.h, 0.55, 0.60};
    accentHsl.s = ClampD(std::max(accentHsl.s, 0.55), 0.0, 1.0);
    accentHsl.l = ClampD(accentHsl.l, 0.52, 0.66);
    const COLORREF accent = EnsureContrast(MakeColor(HslToRgb(accentHsl.h, accentHsl.s, accentHsl.l)), surface, 4.5, true);

    // Text: near-white tinted with the final accent's hue, then contrast-checked.
    const Hsl accentFinal = RgbToHsl(ToRgb(accent));
    const COLORREF text = EnsureContrast(MakeColor(HslToRgb(accentFinal.h, 0.08, 0.94)), surface, 7.0, true);
    const COLORREF muted = EnsureContrast(MakeColor(MixRgb(ToRgb(text), ToRgb(surface), 0.28)), surface, 4.5, true);
    const COLORREF border = MakeColor(MixRgb(ToRgb(surface), ToRgb(text), 0.16));
    const COLORREF highlight = MakeColor(MixRgb(ToRgb(accent), Rgb{255.0, 255.0, 255.0}, 0.12));

    Palette p;
    p.valid = true;
    p.c1 = c1;
    p.c2 = c2;
    p.accent = accent;
    p.surface = surface;
    p.surface2 = surface2;
    p.text = text;
    p.muted = muted;
    p.border = border;
    p.highlight = highlight;
    return p;
}

// Decode one picture to a <= 48x48 aspect-preserving BGRA thumbnail.
// Returns false on any WIC failure; the caller falls back to Default().
bool WicThumbnail(const std::wstring& path, unsigned char* out, int* outWidth, int* outHeight) {
    if (!out || !outWidth || !outHeight || path.empty()) return false;

    IWICImagingFactory* factory = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    IWICFormatConverter* converter = nullptr;
    bool ok = false;

    HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                  IID_IWICImagingFactory, reinterpret_cast<void**>(&factory));
    if (SUCCEEDED(hr) && factory) {
        hr = factory->CreateDecoderFromFilename(path.c_str(), nullptr, static_cast<DWORD>(GENERIC_READ),
                                                WICDecodeMetadataCacheOnLoad, &decoder);
        if (SUCCEEDED(hr) && decoder) hr = decoder->GetFrame(0, &frame);
        if (SUCCEEDED(hr) && frame) {
            UINT sw = 0, sh = 0;
            hr = frame->GetSize(&sw, &sh);
            if (SUCCEEDED(hr) && sw > 0 && sh > 0) {
                const unsigned long long maxDim = static_cast<unsigned long long>(sw > sh ? sw : sh);
                UINT tw = static_cast<UINT>((static_cast<unsigned long long>(sw) * static_cast<unsigned long long>(kThumbSize) + maxDim / 2ULL) / maxDim);
                UINT th = static_cast<UINT>((static_cast<unsigned long long>(sh) * static_cast<unsigned long long>(kThumbSize) + maxDim / 2ULL) / maxDim);
                if (tw < 1u) tw = 1u;
                if (tw > static_cast<UINT>(kThumbSize)) tw = static_cast<UINT>(kThumbSize);
                if (th < 1u) th = 1u;
                if (th > static_cast<UINT>(kThumbSize)) th = static_cast<UINT>(kThumbSize);

                hr = factory->CreateBitmapScaler(&scaler);
                if (SUCCEEDED(hr) && scaler) {
                    hr = scaler->Initialize(frame, tw, th, WICBitmapInterpolationModeFant);
                }
                if (SUCCEEDED(hr)) hr = factory->CreateFormatConverter(&converter);
                if (SUCCEEDED(hr) && converter) {
                    hr = converter->Initialize(scaler, GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone,
                                               nullptr, 0.0, WICBitmapPaletteTypeCustom);
                }
                if (SUCCEEDED(hr) && converter) {
                    hr = converter->CopyPixels(nullptr, static_cast<UINT>(kThumbStride),
                                               static_cast<UINT>(kThumbStride * kThumbSize), out);
                    if (SUCCEEDED(hr)) {
                        *outWidth = static_cast<int>(tw);
                        *outHeight = static_cast<int>(th);
                        ok = true;
                    }
                }
            }
        }
    }

    ComRelease(converter);
    ComRelease(scaler);
    ComRelease(frame);
    ComRelease(decoder);
    ComRelease(factory);
    return ok;
}

} // namespace

COLORREF EnsureContrast(COLORREF fg, COLORREF bg, double ratio, bool preferLighter) {
    const Rgb foreground = ToRgb(fg);
    const Rgb background = ToRgb(bg);
    const Rgb target = preferLighter ? Rgb{255.0, 255.0, 255.0} : Rgb{0.0, 0.0, 0.0};

    COLORREF best = fg;
    double bestRatio = ContrastRgb(foreground, background);
    if (bestRatio >= ratio) return best;

    // Blend the ORIGINAL fg toward white/black in 0.02 steps, through t = 1.0.
    for (int i = 1; i <= 50; ++i) {
        const double t = static_cast<double>(i) * 0.02;
        const Rgb candidate = MixRgb(foreground, target, t > 1.0 ? 1.0 : t);
        const double candidateRatio = ContrastRgb(candidate, background);
        const COLORREF candidateColor = MakeColor(candidate);
        if (candidateRatio > bestRatio) {
            bestRatio = candidateRatio;
            best = candidateColor;
        }
        if (candidateRatio >= ratio) return candidateColor;
    }
    return best;
}

double ContrastRatio(COLORREF a, COLORREF b) {
    return ContrastRgb(ToRgb(a), ToRgb(b));
}

std::string HexOf(COLORREF c) {
    static const char kDigits[] = "0123456789ABCDEF";
    const unsigned int v = static_cast<unsigned int>(c);
    std::string out("#000000");
    out[1] = kDigits[(v >> 4) & 0xFu];
    out[2] = kDigits[v & 0xFu];
    out[3] = kDigits[(v >> 12) & 0xFu];
    out[4] = kDigits[(v >> 8) & 0xFu];
    out[5] = kDigits[(v >> 20) & 0xFu];
    out[6] = kDigits[(v >> 16) & 0xFu];
    return out;
}

std::string Palette::ToJson() const {
    std::string out;
    out.reserve(200);
    out += "{\"valid\":";
    out += valid ? "true" : "false";
    out += ",\"c1\":\"";
    out += HexOf(c1);
    out += "\",\"c2\":\"";
    out += HexOf(c2);
    out += "\",\"accent\":\"";
    out += HexOf(accent);
    out += "\",\"surface\":\"";
    out += HexOf(surface);
    out += "\",\"surface2\":\"";
    out += HexOf(surface2);
    out += "\",\"text\":\"";
    out += HexOf(text);
    out += "\",\"muted\":\"";
    out += HexOf(muted);
    out += "\",\"border\":\"";
    out += HexOf(border);
    out += "\",\"highlight\":\"";
    out += HexOf(highlight);
    out += "\"}";
    return out;
}

Palette Default() {
    Palette p;
    p.valid = false;
    p.c1 = RGB(0x14, 0x13, 0x1A);       // #14131A
    p.c2 = RGB(0x1D, 0x1B, 0x26);       // #1D1B26
    p.accent = RGB(0xFF, 0xB6, 0x94);   // #FFB694
    p.surface = RGB(0x1F, 0x1E, 0x27);  // #1F1E27
    p.surface2 = RGB(0x2A, 0x28, 0x33); // #2A2833
    p.text = RGB(0xF2, 0xEE, 0xEB);     // #F2EEEB
    p.muted = RGB(0xBD, 0xB4, 0xAE);    // #BDB4AE
    p.border = RGB(0x35, 0x32, 0x3F);   // #35323F
    p.highlight = RGB(0xFF, 0xC9, 0xAD); // #FFC9AD
    return p;
}

Palette FromSolidColor(COLORREF rgb) {
    std::vector<Cluster> clusters;
    clusters.push_back(Cluster{ToRgb(rgb), 1.0});
    return BuildFromClusters(clusters);
}

Palette FromPixels(const unsigned char* bgra, int w, int h, int strideBytes) {
    if (!bgra || w <= 0 || h <= 0) return Default();
    if (w > (std::numeric_limits<int>::max)() / 4) return Default();
    const int packedStride = w * 4;
    if (strideBytes < packedStride) return Default();

    const size_t totalPixels = static_cast<size_t>(w) * static_cast<size_t>(h);
    std::vector<Rgb> pixels;
    pixels.reserve(totalPixels);
    for (int y = 0; y < h; ++y) {
        const unsigned char* row = bgra + static_cast<size_t>(y) * static_cast<size_t>(strideBytes);
        for (int x = 0; x < w; ++x) {
            const unsigned char* p = row + static_cast<size_t>(x) * 4u;
            if (p[3] < 128u) continue; // ignore transparent pixels
            pixels.push_back(Rgb{static_cast<double>(p[2]), static_cast<double>(p[1]), static_cast<double>(p[0])});
        }
    }
    if (pixels.empty()) return Default();

    const size_t n = pixels.size();

    // Deterministic farthest-point seeding from the first opaque pixel.
    std::vector<Rgb> centers;
    centers.reserve(static_cast<size_t>(kClusterCount));
    centers.push_back(pixels[0]);
    while (static_cast<int>(centers.size()) < kClusterCount) {
        size_t farthest = 0;
        double farthestDist = -1.0;
        for (size_t i = 0; i < n; ++i) {
            double nearest = (std::numeric_limits<double>::max)();
            for (size_t j = 0; j < centers.size(); ++j) {
                const double d = Dist2(pixels[i], centers[j]);
                if (d < nearest) nearest = d;
            }
            if (nearest > farthestDist) {
                farthestDist = nearest;
                farthest = i;
            }
        }
        if (farthestDist <= 1e-9) break; // every pixel already equals a seed
        centers.push_back(pixels[farthest]);
    }

    const size_t k = centers.size();
    std::vector<Rgb> sums(k);
    std::vector<size_t> counts(k);

    // Lloyd iterations in RGB with squared-distance assignment.
    for (int iter = 0; iter < kLloydIterations; ++iter) {
        std::fill(counts.begin(), counts.end(), static_cast<size_t>(0));
        std::fill(sums.begin(), sums.end(), Rgb{});
        for (size_t i = 0; i < n; ++i) {
            size_t best = 0;
            double bestDist = Dist2(pixels[i], centers[0]);
            for (size_t j = 1; j < k; ++j) {
                const double d = Dist2(pixels[i], centers[j]);
                if (d < bestDist) {
                    bestDist = d;
                    best = j;
                }
            }
            counts[best] += 1u;
            sums[best].r += pixels[i].r;
            sums[best].g += pixels[i].g;
            sums[best].b += pixels[i].b;
        }
        for (size_t j = 0; j < k; ++j) {
            if (counts[j] == 0u) continue;
            const double inv = 1.0 / static_cast<double>(counts[j]);
            centers[j] = Rgb{sums[j].r * inv, sums[j].g * inv, sums[j].b * inv};
        }
    }

    // Final assignment with the converged centers so means and weights agree.
    std::fill(counts.begin(), counts.end(), static_cast<size_t>(0));
    std::fill(sums.begin(), sums.end(), Rgb{});
    for (size_t i = 0; i < n; ++i) {
        size_t best = 0;
        double bestDist = Dist2(pixels[i], centers[0]);
        for (size_t j = 1; j < k; ++j) {
            const double d = Dist2(pixels[i], centers[j]);
            if (d < bestDist) {
                bestDist = d;
                best = j;
            }
        }
        counts[best] += 1u;
        sums[best].r += pixels[i].r;
        sums[best].g += pixels[i].g;
        sums[best].b += pixels[i].b;
    }

    std::vector<Cluster> clusters;
    clusters.reserve(k);
    for (size_t j = 0; j < k; ++j) {
        if (counts[j] == 0u) continue;
        const double inv = 1.0 / static_cast<double>(counts[j]);
        clusters.push_back(Cluster{Rgb{sums[j].r * inv, sums[j].g * inv, sums[j].b * inv},
                                   static_cast<double>(counts[j]) / static_cast<double>(n)});
    }
    if (clusters.empty()) return Default();
    return BuildFromClusters(clusters);
}

Palette FromImageFile(const std::wstring& path) {
    unsigned char pixels[kThumbSize * kThumbStride];
    int tw = 0, th = 0;
    if (!WicThumbnail(path, pixels, &tw, &th)) return Default();
    return FromPixels(pixels, tw, th, kThumbStride);
}

bool HighContrastActive() {
    HIGHCONTRASTW hc{};
    hc.cbSize = static_cast<UINT>(sizeof(hc));
    if (!SystemParametersInfoW(SPI_GETHIGHCONTRAST, static_cast<UINT>(sizeof(hc)), &hc, 0)) return false;
    return (hc.dwFlags & HCF_HIGHCONTRASTON) != 0;
}

} // namespace lbtheme
