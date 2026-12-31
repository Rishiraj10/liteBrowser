// Self-contained audio module for Blake: synthesised typewriter key sounds and
// MCI-based background music playback. See audio_engine.h for the threading contract
// (UI thread only) and the public interface.
//
// No exceptions, no RTTI, no iostream, no disk resources. Only core Win32 + winmm.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <mferror.h>
#include <audioclient.h>
#include <mmdeviceapi.h>
#include <propvarutil.h>

#include "audio_engine.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

namespace lbaudio {

namespace {

// ---------------------------------------------------------------------------------------------
// Key click synthesis
// ---------------------------------------------------------------------------------------------

const int    kSampleRate       = 48000;
const int    kBitsPerSample    = 16;
const int    kVoices           = 3;     // waveOut handles ("voices") opened per KeySoundPlayer
const int    kVariants         = 4;     // click variants played round-robin
const int    kSampleCount      = 4608;  // 96 ms at 48 kHz (room for the mechanical tail)
const float  kPeakLevel        = 0.55f; // peak of the unscaled click at 100% volume
const int    kDefaultKeyVolume = 60;
const double kPi               = 3.14159265358979323846;

// One recipe per variant. A manual typewriter key strike is not a click and not a beep: it is a
// hard wide-band "smack" (the type slug hitting the platen through the ribbon), a short inharmonic
// metallic rattle of the typebar and type guide, a wooden low thump from the frame, and a soft
// paper/carriage hiss. The layers below model those parts; their balance is what makes it read
// as a heavy mechanical "clack" instead of a thin tick with a bell-like ping.
struct VariantRecipe {
    std::uint32_t seed;
    double snapHz;        // corner of the initial high-passed strike snap
    double snapMs;        // decay time constant of the snap
    double snapLevel;
    double clackHz;       // centre of the main resonant clack (type slug + platen)
    double clackMs;       // decay time constant of the clack excitation
    double clackQ;        // sharpness of the clack resonance
    double clackLevel;
    double ringLoHz;      // three inharmonic metal partials of the typebar / type guide
    double ringMidHz;
    double ringHiHz;
    double ringMs;        // decay time constant of the metal ring
    double ringLevel;
    double thumpHz;       // low wooden frame / platen thump
    double thumpMs;
    double thumpLevel;
    double airLevel;      // paper + carriage hiss after the strike
    double airMs;
};

const VariantRecipe kRecipes[kVariants] = {
    { 0x1B873593u, 1700.0, 1.10, 1.15, 2320.0, 3.2, 2.6, 1.00, 1160.0, 2730.0, 3910.0, 8.0, 0.50, 142.0, 12.0, 0.72, 0.16, 17.0 },
    { 0x2F9E1C4Du, 2000.0, 0.95, 1.20, 2640.0, 2.9, 2.8, 1.00, 1280.0, 2990.0, 4230.0, 7.2, 0.46, 158.0, 11.0, 0.68, 0.15, 16.0 },
    { 0x3C6EF372u, 2300.0, 0.85, 1.10, 2080.0, 3.6, 2.4, 1.05, 1070.0, 2510.0, 3650.0, 9.0, 0.52, 132.0, 13.0, 0.76, 0.17, 18.0 },
    { 0x4A1D9B27u, 1850.0, 1.20, 1.18, 2870.0, 2.7, 3.0, 0.95, 1370.0, 3140.0, 4470.0, 6.8, 0.44, 172.0, 10.5, 0.66, 0.14, 15.0 },
};

// Synthesise the four base click variants as floats with peak kPeakLevel.
void BuildBaseSamples(std::vector<float> (&base)[kVariants]) {
    const int attackSamples = static_cast<int>(std::lround(0.15 * kSampleRate / 1000.0)); // 0.15 ms anti-pop ramp
    const int tailStart = static_cast<int>(kSampleCount * 0.78);                          // last 22% = decay to zero
    const int tailLength = kSampleCount - tailStart;
    const double tailDecay = 6.0;
    const double tailNorm = 1.0 - std::exp(-tailDecay);
    const double sr = static_cast<double>(kSampleRate);

    for (int v = 0; v < kVariants; ++v) {
        const VariantRecipe& r = kRecipes[v];
        std::vector<float>& buf = base[v];
        buf.assign(kSampleCount, 0.0f);
        std::vector<double> layer(kSampleCount, 0.0);

        std::uint32_t rng = r.seed;
        auto nextNoise = [&rng]() -> double {
            rng = rng * 1664525u + 1013904223u;                                // deterministic LCG
            return static_cast<double>((rng >> 8) & 0xFFFFu) / 32767.5 - 1.0;  // white noise in [-1, 1)
        };
        // Each layer is peak-normalised on its own and then mixed at its recipe level, so the
        // recipe values are a real mix balance instead of being dominated by the loudest part.
        auto addLayer = [&](double level) {
            double pk = 0.0;
            for (int n = 0; n < kSampleCount; ++n) { double a = std::fabs(layer[n]); if (a > pk) pk = a; }
            if (pk < 1e-12) return;
            const double g = level / pk;
            for (int n = 0; n < kSampleCount; ++n) buf[n] += static_cast<float>(layer[n] * g);
        };

        // (a) Strike snap: high-passed noise with a sub-millisecond attack and ~1 ms decay; the
        // hard, bright edge of the type slug hitting the platen.
        {
            double lp = 0.0;
            const double lpAlpha = 1.0 - std::exp(-2.0 * kPi * r.snapHz / sr);
            const double tau = r.snapMs / 1000.0;
            const double gate = r.snapMs * 6.0 / 1000.0;
            for (int n = 0; n < kSampleCount; ++n) {
                const double t = n / sr;
                const double noise = nextNoise();
                lp += lpAlpha * (noise - lp);
                layer[n] = t < gate ? (noise - lp) * std::exp(-t / tau) : 0.0;
            }
            addLayer(r.snapLevel);
        }

        // (b) Main resonant clack: noise-driven 2-pole band-pass around clackHz (type slug, platen
        // rubber and type guide ringing together). This is the "clack" the ear locks onto.
        {
            std::fill(layer.begin(), layer.end(), 0.0);
            const double w0 = 2.0 * kPi * r.clackHz / sr;
            const double alpha = std::sin(w0) / (2.0 * r.clackQ);
            const double a0 = 1.0 + alpha;
            const double b0 = alpha / a0, b2 = -alpha / a0;
            const double a1 = -2.0 * std::cos(w0) / a0, a2 = (1.0 - alpha) / a0;
            const double tau = r.clackMs / 1000.0;
            double x1 = 0.0, x2 = 0.0, y1 = 0.0, y2 = 0.0;
            for (int n = 0; n < kSampleCount; ++n) {
                const double t = n / sr;
                const double x = nextNoise() * std::exp(-t / tau) * (1.0 - std::exp(-t / 0.00012));
                const double y = b0 * x + b2 * x2 - a1 * y1 - a2 * y2;
                x2 = x1; x1 = x; y2 = y1; y1 = y;
                layer[n] = y;
            }
            addLayer(r.clackLevel);
        }

        // (c) Inharmonic metal ring: the typebar, type guide and segment rattling after impact.
        // Three unrelated partials (not a musical fifth/octave) keep it metallic and rattly
        // rather than bell-like; a slow amplitude flutter adds the mechanical "brrr".
        {
            std::fill(layer.begin(), layer.end(), 0.0);
            const double tau = r.ringMs / 1000.0;
            const double ph0 = std::fmod(r.seed * 0.000137, 1.0) * 2.0 * kPi;
            const double ph1 = std::fmod(r.seed * 0.000271, 1.0) * 2.0 * kPi;
            const double ph2 = std::fmod(r.seed * 0.000433, 1.0) * 2.0 * kPi;
            for (int n = 0; n < kSampleCount; ++n) {
                const double t = n / sr;
                const double env = (1.0 - std::exp(-t / 0.0004)) * std::exp(-t / tau);
                const double flutter = 1.0 + 0.22 * std::sin(2.0 * kPi * 63.0 * t + ph0);
                layer[n] = env * flutter * (
                    1.00 * std::sin(2.0 * kPi * r.ringLoHz * t + ph0) +
                    0.62 * std::sin(2.0 * kPi * r.ringMidHz * t + ph1) +
                    0.40 * std::sin(2.0 * kPi * r.ringHiHz * t + ph2));
            }
            addLayer(r.ringLevel);
        }

        // (d) Low frame thump: the heavy wooden knock of the key lever bottoming out. The pitch
        // falls slightly as the platen gives, which reads as weight rather than a bass tone.
        {
            std::fill(layer.begin(), layer.end(), 0.0);
            const double tau = r.thumpMs / 1000.0;
            const double glide = 0.55 * tau;
            for (int n = 0; n < kSampleCount; ++n) {
                const double t = n / sr;
                const double phase = 2.0 * kPi * r.thumpHz * (t + glide * (1.0 - std::exp(-t / tau)));
                const double env = (1.0 - std::exp(-t / 0.0009)) * std::exp(-t / tau);
                layer[n] = env * (std::sin(phase) + 0.18 * std::sin(2.0 * phase));
            }
            addLayer(r.thumpLevel);
        }

        // (e) Paper / carriage air: a soft high-passed hiss right after impact so the strike is not
        // sterile, like the platen and paper absorbing the hit.
        {
            std::fill(layer.begin(), layer.end(), 0.0);
            double lp = 0.0;
            const double lpAlpha = 1.0 - std::exp(-2.0 * kPi * 1100.0 / sr);
            const double tau = r.airMs / 1000.0;
            for (int n = 0; n < kSampleCount; ++n) {
                const double t = n / sr;
                const double noise = nextNoise();
                lp += lpAlpha * (noise - lp);
                layer[n] = (noise - lp) * (1.0 - std::exp(-t / 0.0015)) * std::exp(-t / tau);
            }
            addLayer(r.airLevel);
        }

        // (f) overall exponential decay tail that lands exactly on zero at the end of the buffer.
        for (int n = tailStart; n < kSampleCount; ++n) {
            const double u = static_cast<double>(n - tailStart + 1) / static_cast<double>(tailLength); // (0..1]
            const double g = (std::exp(-tailDecay * u) - std::exp(-tailDecay)) / tailNorm;
            buf[n] *= static_cast<float>(g);
        }

        // (g) very short linear attack ramp to avoid a start pop.
        for (int n = 0; n < attackSamples && n < kSampleCount; ++n) {
            buf[n] *= static_cast<float>(static_cast<double>(n + 1) / static_cast<double>(attackSamples));
        }

        // (h) peak normalisation to kPeakLevel.
        double peak = 0.0;
        for (int n = 0; n < kSampleCount; ++n) {
            const double a = std::fabs(static_cast<double>(buf[n]));
            if (a > peak) peak = a;
        }
        if (peak > 1e-9) {
            const double scale = kPeakLevel / peak;
            for (int n = 0; n < kSampleCount; ++n) buf[n] = static_cast<float>(buf[n] * scale);
        }
    }
}

// Scale a base variant to 16-bit PCM for the given volume (0..100).
void ScaleVariant(const std::vector<float>& base, int volumePercent, std::vector<short>& out) {
    out.resize(base.size());
    const float gain = static_cast<float>(volumePercent) / 100.0f * 32767.0f;
    for (std::size_t i = 0; i < base.size(); ++i) {
        float v = base[i] * gain;
        if (v > 32767.0f) v = 32767.0f;
        if (v < -32767.0f) v = -32767.0f;
        out[i] = static_cast<short>(std::lround(v));
    }
}

int ClampPercent(int percent) {
    if (percent < 0) return 0;
    if (percent > 100) return 100;
    return percent;
}

} // namespace

// =============================================================================================
// KeySoundPlayer
// =============================================================================================

// One waveOut output voice: its own device handle, WAVEHDR and sample buffer. Stored in a
// fixed-size array inside Impl so the WAVEHDR addresses stay valid for as long as the handle.
struct KeyVoice {
    HWAVEOUT h = nullptr;
    WAVEHDR hdr = {};
    std::vector<short> data; // samples this header currently points at
    int variant = 0;         // variant last copied into data
};

struct KeySoundPlayer::Impl {
    bool ready = false;
    int volume = kDefaultKeyVolume;
    int openVoices = 0;   // number of handles actually opened (always a prefix of voices[])
    int nextVoice = 0;    // round-robin voice cursor
    int nextVariant = 0;  // round-robin variant cursor
    std::wstring lastError;
    std::vector<float> base[kVariants];   // unscaled float variants, synthesised once
    std::vector<short> scaled[kVariants]; // volume-scaled 16-bit variants
    KeyVoice voices[kVoices];

    // Copy a scaled variant into a voice's sample buffer. The caller guarantees waveOut is not
    // reading the buffer at this moment.
    void FillVoice(KeyVoice& voice, int variant) {
        if (voice.data.size() != static_cast<std::size_t>(kSampleCount)) voice.data.assign(kSampleCount, 0);
        std::memcpy(voice.data.data(), scaled[variant].data(), static_cast<std::size_t>(kSampleCount) * sizeof(short));
        voice.variant = variant;
    }

    // Rebuild the scaled variants for the current volume and refresh every idle voice buffer.
    // Voices still being read by waveOut are left untouched; Play() refills them after reset.
    void ApplyVolume() {
        for (int v = 0; v < kVariants; ++v) ScaleVariant(base[v], volume, scaled[v]);
        for (int i = 0; i < openVoices; ++i) {
            KeyVoice& voice = voices[i];
            if (voice.hdr.dwFlags & WHDR_INQUEUE) continue;
            FillVoice(voice, voice.variant);
        }
    }
};

namespace {

std::wstring WaveOutError(const wchar_t* what, MMRESULT mr) {
    return std::wstring(what) + L" failed: " + std::to_wstring(static_cast<unsigned long>(mr));
}

} // namespace

KeySoundPlayer::KeySoundPlayer() : impl_(new Impl()) {}

KeySoundPlayer::~KeySoundPlayer() {
    Shutdown();
    delete impl_;
    impl_ = nullptr;
}

bool KeySoundPlayer::Init() {
    if (!impl_) return false;
    Impl& d = *impl_;
    if (d.ready) return true; // already initialised

    // Build the float variants (regenerating on a retry after a failed Init is harmless).
    BuildBaseSamples(d.base);

    // Allocate one sample buffer per voice. ApplyVolume() fills them with scaled samples below.
    for (int i = 0; i < kVoices; ++i) {
        KeyVoice& voice = d.voices[i];
        voice.h = nullptr;
        voice.data.assign(kSampleCount, 0);
        voice.variant = i % kVariants;
        voice.hdr = WAVEHDR{};
        voice.hdr.lpData = reinterpret_cast<LPSTR>(voice.data.data());
        voice.hdr.dwBufferLength = static_cast<DWORD>(kSampleCount * sizeof(short));
    }
    d.openVoices = 0;
    d.nextVoice = 0;
    d.nextVariant = 0;
    d.lastError.clear();

    WAVEFORMATEX wfx = {};
    wfx.wFormatTag = WAVE_FORMAT_PCM;
    wfx.nChannels = 1;
    wfx.nSamplesPerSec = kSampleRate;
    wfx.wBitsPerSample = kBitsPerSample;
    wfx.nBlockAlign = static_cast<WORD>(wfx.nChannels * wfx.wBitsPerSample / 8);
    wfx.nAvgBytesPerSec = wfx.nSamplesPerSec * wfx.nBlockAlign;
    wfx.cbSize = 0;

    for (int i = 0; i < kVoices; ++i) {
        HWAVEOUT h = nullptr;
        const MMRESULT mr = waveOutOpen(&h, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
        if (mr != MMSYSERR_NOERROR) {
            if (i == 0) {
                // No output device at all: report the code and leave the player uninitialised.
                d.lastError = WaveOutError(L"waveOutOpen", mr);
                for (int j = 0; j < kVoices; ++j) {
                    d.voices[j].data.clear();
                    d.voices[j].data.shrink_to_fit();
                    d.voices[j].hdr = WAVEHDR{};
                }
                d.openVoices = 0;
                return false;
            }
            break; // at least one voice works: carry on with the voices we have
        }
        d.voices[i].h = h;
        ++d.openVoices;
    }

    d.ready = true;
    d.ApplyVolume(); // uses the volume remembered from before Init (default 60)
    return true;
}

void KeySoundPlayer::Shutdown() {
    if (!impl_) return;
    Impl& d = *impl_;
    for (int i = 0; i < kVoices; ++i) {
        KeyVoice& voice = d.voices[i];
        if (voice.h) {
            if (voice.hdr.dwFlags & (WHDR_PREPARED | WHDR_INQUEUE)) {
                waveOutReset(voice.h);
                if (voice.hdr.dwFlags & WHDR_PREPARED) {
                    waveOutUnprepareHeader(voice.h, &voice.hdr, sizeof(WAVEHDR));
                }
            }
            waveOutClose(voice.h);
            voice.h = nullptr;
        }
        voice.data.clear();
        voice.data.shrink_to_fit();
        voice.hdr = WAVEHDR{};
    }
    d.openVoices = 0;
    d.nextVoice = 0;
    d.nextVariant = 0;
    d.ready = false;
}

void KeySoundPlayer::SetVolume(int percent) {
    if (!impl_) return;
    impl_->volume = ClampPercent(percent);
    if (impl_->ready) impl_->ApplyVolume();
}

int KeySoundPlayer::Volume() const {
    return impl_ ? impl_->volume : 0;
}

void KeySoundPlayer::Play() {
    if (!impl_) return;
    Impl& d = *impl_;
    if (!d.ready || d.openVoices <= 0 || d.volume <= 0) return;

    const int voiceIndex = d.nextVoice;
    d.nextVoice = (voiceIndex + 1) % d.openVoices;
    const int variant = d.nextVariant;
    d.nextVariant = (variant + 1) % kVariants;

    KeyVoice& voice = d.voices[voiceIndex];
    WAVEHDR& hdr = voice.hdr;

    // Recycle the voice: if it is still prepared from an earlier click, stop it and unprepare.
    if (hdr.dwFlags & (WHDR_PREPARED | WHDR_INQUEUE)) {
        waveOutReset(voice.h);
        const MMRESULT mr = waveOutUnprepareHeader(voice.h, &hdr, sizeof(WAVEHDR));
        if (mr != MMSYSERR_NOERROR) {
            d.lastError = WaveOutError(L"waveOutUnprepareHeader", mr);
            return;
        }
        hdr.dwFlags = 0;
    }

    // Always refill the buffer: the variant and/or the volume may have changed since last use.
    d.FillVoice(voice, variant);
    hdr.lpData = reinterpret_cast<LPSTR>(voice.data.data());
    hdr.dwBufferLength = static_cast<DWORD>(kSampleCount * sizeof(short));
    hdr.dwBytesRecorded = 0;
    hdr.dwUser = 0;
    hdr.dwFlags = 0;
    hdr.dwLoops = 0;
    hdr.lpNext = nullptr;
    hdr.reserved = 0;

    MMRESULT mr = waveOutPrepareHeader(voice.h, &hdr, sizeof(WAVEHDR));
    if (mr != MMSYSERR_NOERROR) {
        d.lastError = WaveOutError(L"waveOutPrepareHeader", mr);
        return;
    }
    mr = waveOutWrite(voice.h, &hdr, sizeof(WAVEHDR));
    if (mr != MMSYSERR_NOERROR) {
        d.lastError = WaveOutError(L"waveOutWrite", mr);
        waveOutUnprepareHeader(voice.h, &hdr, sizeof(WAVEHDR));
        return;
    }
    d.lastError.clear();
}

bool KeySoundPlayer::Ready() const {
    return impl_ && impl_->ready;
}

std::wstring KeySoundPlayer::LastError() const {
    return impl_ ? impl_->lastError : std::wstring();
}

// =============================================================================================
// MusicPlayer (Media Foundation source reader -> WASAPI shared-mode renderer)
// =============================================================================================
// The old MCI ("mpegvideo") backend could not open YouTube's AAC/DASH .m4a files at all and gave
// the host no reliable way to tell "still opening" from "finished". Media Foundation's source
// reader decodes mp3/wav/wma/m4a(AAC) to PCM and WASAPI plays it, so local and cached online tracks
// share one code path with real position/length/seek support.

namespace {

const GUID kClsidMMDeviceEnumerator = {0xbcde0395, 0xe52f, 0x467c, {0x8e, 0x3d, 0xc4, 0x57, 0x92, 0x91, 0x69, 0x2e}};
const GUID kIidIMMDeviceEnumerator  = {0xa95664d2, 0x9614, 0x4f35, {0xa7, 0x46, 0xde, 0x8d, 0xb6, 0x36, 0x17, 0xe6}};
const GUID kIidIAudioClient         = {0x1cb9ad4c, 0xdbfa, 0x4c32, {0xb1, 0x78, 0xc2, 0xf5, 0x68, 0xa7, 0x03, 0xb2}};
const GUID kIidIAudioRenderClient   = {0xf294acfc, 0x3146, 0x4483, {0xa7, 0xbf, 0xad, 0xdc, 0xa7, 0xc2, 0x60, 0xe2}};
const GUID kIidISimpleAudioVolume   = {0x87ce5498, 0x68d6, 0x44e5, {0x92, 0x15, 0x6d, 0xa4, 0x7e, 0xf8, 0x83, 0xda}};

const int kDefaultMusicVolume = 70;
const UINT32 kMusicSampleRate = 48000;
const UINT16 kMusicChannels = 2;
const UINT16 kMusicBits = 16;
const UINT32 kMusicBlockAlign = kMusicChannels * kMusicBits / 8;
const UINT32 kMusicAvgBytes = kMusicSampleRate * kMusicBlockAlign;
const REFERENCE_TIME kMusicBufferHns = 10000000; // 1 s render buffer gives the host timer plenty of slack

// Shared-mode WASAPI flags (values from audioclient.h; spelled out so old SDK headers still compile).
const DWORD kStreamAutoConvert = 0x80000000u; // AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM
const DWORD kStreamSrcQuality  = 0x08000000u; // AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY

bool EnsureMfStarted() {
    static bool started = false;
    static bool failed = false;
    if (started) return true;
    if (failed) return false;
    if (FAILED(MFStartup(MF_VERSION, MFSTARTUP_LITE))) { failed = true; return false; }
    started = true;
    return true;
}

std::wstring HrText(HRESULT hr) {
    wchar_t b[32] = {};
    wsprintfW(b, L"0x%08X", static_cast<unsigned>(hr));
    return std::wstring(b);
}

} // namespace

struct MusicPlayer::Impl {
    enum State { Closed, Playing, Paused };
    State state = Closed;
    int volume = kDefaultMusicVolume;
    std::wstring trackPath;
    std::wstring lastError;

    IMFSourceReader* reader = nullptr;
    IAudioClient* audio = nullptr;
    IAudioRenderClient* render = nullptr;
    ISimpleAudioVolume* simpleVol = nullptr;
    UINT32 bufferFrames = 0;
    UINT32 samplesPerSec = kMusicSampleRate;
    UINT32 blockAlign = kMusicBlockAlign;

    std::vector<BYTE> pending;         // decoded PCM not yet copied into the render buffer
    size_t pendingOffset = 0;          // bytes already consumed from pending (multiple of blockAlign)
    bool eof = false;                  // the source reader signalled end of stream
    bool ended = false;                // end of stream and the render buffer has drained
    long long lengthMs = 0;
    long long baseMs = 0;              // media time of the first frame written after start/seek
    unsigned long long framesFed = 0;  // frames written to the render buffer since then

    void ReleaseDevices() {
        if (render) { render->Release(); render = nullptr; }
        if (simpleVol) { simpleVol->Release(); simpleVol = nullptr; }
        if (audio) { audio->Release(); audio = nullptr; }
        if (reader) { reader->Release(); reader = nullptr; }
        pending.clear();
        pending.shrink_to_fit();
        pendingOffset = 0;
        bufferFrames = 0;
        eof = false;
        lengthMs = 0;
        baseMs = 0;
        framesFed = 0;
    }
};

MusicPlayer::MusicPlayer() : impl_(new Impl()) {}

MusicPlayer::~MusicPlayer() {
    if (impl_) {
        Stop();
        delete impl_;
        impl_ = nullptr;
    }
}

bool MusicPlayer::Play(const std::wstring& path, bool loop, int volumePercent) {
    (void)loop; // looping is driven by the host (repeat/shuffle/online queue), not by the device
    if (!impl_) return false;
    Impl& d = *impl_;
    Stop(); // stop and close whatever is open; Play() may always be called again
    d.lastError.clear();
    d.trackPath = path;
    d.volume = ClampPercent(volumePercent);

    if (path.empty()) { d.lastError = L"No track file specified"; return false; }
    const DWORD attrs = GetFileAttributesW(path.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES) { d.lastError = L"Track file not found: " + path; return false; }
    if (attrs & FILE_ATTRIBUTE_DIRECTORY) { d.lastError = L"Track path is a folder, not a file: " + path; return false; }
    if (!EnsureMfStarted()) { d.lastError = L"Media Foundation could not be started"; return false; }

    IMFSourceReader* reader = nullptr;
    HRESULT hr = MFCreateSourceReaderFromURL(path.c_str(), nullptr, &reader);
    if (FAILED(hr) || !reader) {
        d.lastError = L"Media Foundation cannot open this file (it may be damaged or an unsupported format): " + HrText(hr);
        return false;
    }
    reader->SetStreamSelection(static_cast<DWORD>(MF_SOURCE_READER_ALL_STREAMS), FALSE);
    reader->SetStreamSelection(static_cast<DWORD>(MF_SOURCE_READER_FIRST_AUDIO_STREAM), TRUE);

    // Ask the source reader for plain 48 kHz stereo 16-bit PCM; it inserts the right decoder and
    // resampler for the file (mp3, AAC/m4a, wav, wma, ...).
    IMFMediaType* outType = nullptr;
    hr = MFCreateMediaType(&outType);
    if (SUCCEEDED(hr) && outType) {
        outType->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
        outType->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
        outType->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS, kMusicChannels);
        outType->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, kMusicSampleRate);
        outType->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, kMusicBits);
        outType->SetUINT32(MF_MT_AUDIO_BLOCK_ALIGNMENT, kMusicBlockAlign);
        outType->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND, kMusicAvgBytes);
        hr = reader->SetCurrentMediaType(static_cast<DWORD>(MF_SOURCE_READER_FIRST_AUDIO_STREAM), nullptr, outType);
        outType->Release();
    }
    if (FAILED(hr)) {
        reader->Release();
        d.lastError = L"This file has no playable audio track: " + HrText(hr);
        return false;
    }

    // Format actually chosen (normally exactly what was requested).
    d.samplesPerSec = kMusicSampleRate;
    d.blockAlign = kMusicBlockAlign;
    IMFMediaType* curType = nullptr;
    if (SUCCEEDED(reader->GetCurrentMediaType(static_cast<DWORD>(MF_SOURCE_READER_FIRST_AUDIO_STREAM), &curType)) && curType) {
        UINT32 v = 0;
        if (SUCCEEDED(curType->GetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, &v)) && v) d.samplesPerSec = v;
        if (SUCCEEDED(curType->GetUINT32(MF_MT_AUDIO_BLOCK_ALIGNMENT, &v)) && v) d.blockAlign = v;
        curType->Release();
    }

    // Track length from the container (milliseconds; 0 when unknown). The media source reports the
    // whole-file duration; asking for the audio-stream sentinel here fails on MP3/M4A files.
    auto readDuration = [&](DWORD streamIndex) -> long long {
        PROPVARIANT pv;
        PropVariantInit(&pv);
        long long ms = 0;
        if (SUCCEEDED(reader->GetPresentationAttribute(streamIndex, MF_PD_DURATION, &pv))) {
            if (pv.vt == VT_UI8) ms = static_cast<long long>(pv.uhVal.QuadPart / 10000);
            else if (pv.vt == VT_I8) ms = static_cast<long long>(pv.hVal.QuadPart / 10000);
        }
        PropVariantClear(&pv);
        return ms;
    };
    d.lengthMs = readDuration(static_cast<DWORD>(MF_SOURCE_READER_MEDIASOURCE));
    if (d.lengthMs <= 0) d.lengthMs = readDuration(static_cast<DWORD>(MF_SOURCE_READER_FIRST_AUDIO_STREAM));
    if (d.lengthMs < 0) d.lengthMs = 0;
    d.reader = reader;

    // Default audio output, shared mode. AUTOCONVERTPCM lets the engine accept our PCM format and
    // convert it to the device's mix format, so any output device works.
    IMMDeviceEnumerator* en = nullptr;
    hr = CoCreateInstance(kClsidMMDeviceEnumerator, nullptr, CLSCTX_ALL, kIidIMMDeviceEnumerator, reinterpret_cast<void**>(&en));
    if (FAILED(hr) || !en) {
        d.ReleaseDevices();
        d.lastError = L"No audio output device is available: " + HrText(hr);
        return false;
    }
    IMMDevice* dev = nullptr;
    hr = en->GetDefaultAudioEndpoint(eRender, eConsole, &dev);
    en->Release();
    if (FAILED(hr) || !dev) {
        d.ReleaseDevices();
        d.lastError = L"No audio output device is available: " + HrText(hr);
        return false;
    }
    IAudioClient* ac = nullptr;
    hr = dev->Activate(kIidIAudioClient, CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&ac));
    dev->Release();
    if (FAILED(hr) || !ac) {
        d.ReleaseDevices();
        d.lastError = L"Cannot open the audio output device: " + HrText(hr);
        return false;
    }
    WAVEFORMATEX wf{};
    wf.wFormatTag = WAVE_FORMAT_PCM;
    wf.nChannels = kMusicChannels;
    wf.nSamplesPerSec = d.samplesPerSec;
    wf.wBitsPerSample = kMusicBits;
    wf.nBlockAlign = static_cast<WORD>(d.blockAlign);
    wf.nAvgBytesPerSec = d.samplesPerSec * d.blockAlign;
    wf.cbSize = 0;
    hr = ac->Initialize(AUDCLNT_SHAREMODE_SHARED, kStreamAutoConvert | kStreamSrcQuality, kMusicBufferHns, 0, &wf, nullptr);
    if (FAILED(hr)) {
        ac->Release();
        d.ReleaseDevices();
        d.lastError = L"Cannot start audio output: " + HrText(hr);
        return false;
    }
    UINT32 frames = 0;
    hr = ac->GetBufferSize(&frames);
    IAudioRenderClient* rc = nullptr;
    if (SUCCEEDED(hr)) hr = ac->GetService(kIidIAudioRenderClient, reinterpret_cast<void**>(&rc));
    ISimpleAudioVolume* sv = nullptr;
    if (SUCCEEDED(hr)) ac->GetService(kIidISimpleAudioVolume, reinterpret_cast<void**>(&sv));
    if (FAILED(hr) || !rc || frames == 0) {
        if (rc) rc->Release();
        if (sv) sv->Release();
        ac->Release();
        d.ReleaseDevices();
        d.lastError = L"Cannot prepare audio output: " + HrText(hr);
        return false;
    }
    d.audio = ac;
    d.bufferFrames = frames;
    d.render = rc;
    d.simpleVol = sv;
    // Volume is applied in software to the PCM samples (PumpImpl_), which works on every output
    // device and never depends on the per-session mixer; keep the session itself at unity.
    if (d.simpleVol) d.simpleVol->SetMasterVolume(1.0f, nullptr);
    d.state = Impl::Playing; // open from here on: it must be torn down on failure

    // Fill the render buffer and start the device.
    PumpImpl_();
    if (d.eof && d.pendingOffset >= d.pending.size() && d.framesFed == 0) {
        // An "audio" file with zero decodable samples.
        d.lastError = L"This file contains no playable audio";
        Stop();
        return false;
    }
    hr = d.audio->Start();
    if (FAILED(hr)) {
        d.lastError = L"Cannot start audio playback: " + HrText(hr);
        Stop();
        return false;
    }
    return true;
}

void MusicPlayer::Pause() {
    if (!impl_) return;
    Impl& d = *impl_;
    if (d.state != Impl::Playing) return;
    d.audio->Stop();
    d.state = Impl::Paused;
    d.lastError.clear();
}

void MusicPlayer::Resume() {
    if (!impl_) return;
    Impl& d = *impl_;
    if (d.state != Impl::Paused) return;
    if (d.ended || d.eof) {
        // Playback had reached the end: start the track again from the top.
        SeekToMs(0, true);
        return;
    }
    const HRESULT hr = d.audio->Start();
    if (FAILED(hr)) { d.lastError = L"Cannot resume audio playback: " + HrText(hr); return; }
    d.state = Impl::Playing;
    d.lastError.clear();
}

void MusicPlayer::Stop() {
    if (!impl_) return;
    Impl& d = *impl_;
    if (d.state == Impl::Closed) return; // nothing open; TrackPath and LastError are left alone
    if (d.audio) d.audio->Stop();
    if (d.audio) d.audio->Reset();
    d.ReleaseDevices();
    d.state = Impl::Closed;
    d.ended = false;
    d.lastError.clear();
}

bool MusicPlayer::IsPlaying() const { return impl_ && impl_->state == Impl::Playing; }
bool MusicPlayer::IsPaused() const { return impl_ && impl_->state == Impl::Paused; }
bool MusicPlayer::IsOpen() const { return impl_ && impl_->state != Impl::Closed; }

void MusicPlayer::SetVolume(int percent) {
    if (!impl_) return;
    Impl& d = *impl_;
    const int prev = d.volume;
    d.volume = ClampPercent(percent);
    if (d.volume == prev) return;
    // Muting or unmuting should be heard right away: drop the already-queued audio (up to the 1 s
    // render buffer) and refill it at the new gain.
    if (d.state == Impl::Playing && d.audio && d.render && ((prev == 0) != (d.volume == 0))) {
        d.audio->Stop();
        d.audio->Reset();
        PumpImpl_();
        d.audio->Start();
    }
}

int MusicPlayer::Volume() const { return impl_ ? impl_->volume : 0; }

bool MusicPlayer::SeekToMs(int ms, bool keepPlaying) {
    if (!impl_) return false;
    Impl& d = *impl_;
    if (d.state == Impl::Closed || !d.reader || !d.audio) return false;
    if (ms < 0) ms = 0;
    if (d.lengthMs > 0 && ms > d.lengthMs) ms = static_cast<int>(d.lengthMs);
    const bool wasPlaying = keepPlaying || d.state == Impl::Playing;

    d.audio->Stop();
    d.audio->Reset();
    d.pending.clear();
    d.pendingOffset = 0;
    d.eof = false;
    d.ended = false;

    PROPVARIANT pv;
    PropVariantInit(&pv);
    pv.vt = VT_I8;
    pv.hVal.QuadPart = static_cast<LONGLONG>(ms) * 10000;
    const HRESULT hr = d.reader->SetCurrentPosition(GUID_NULL, pv);
    PropVariantClear(&pv);
    if (FAILED(hr)) { d.lastError = L"Cannot seek in this track: " + HrText(hr); return false; }

    d.baseMs = ms;
    d.framesFed = 0;
    d.state = Impl::Playing; // PumpImpl_ works for Playing; Paused is applied below when needed
    PumpImpl_();
    if (!wasPlaying) {
        d.state = Impl::Paused;
    } else {
        const HRESULT h2 = d.audio->Start();
        if (FAILED(h2)) { d.lastError = L"Cannot restart audio after seeking: " + HrText(h2); return false; }
    }
    d.lastError.clear();
    return true;
}

int MusicPlayer::PositionMs() const {
    if (!impl_) return -1;
    const Impl& d = *impl_;
    if (d.state == Impl::Closed || !d.audio) return -1;
    UINT32 padding = 0;
    if (FAILED(d.audio->GetCurrentPadding(&padding))) return static_cast<int>(d.baseMs);
    long long played = static_cast<long long>(d.framesFed) - static_cast<long long>(padding);
    if (played < 0) played = 0;
    long long pos = d.baseMs + played * 1000 / static_cast<long long>(d.samplesPerSec);
    if (d.lengthMs > 0 && pos > d.lengthMs) pos = d.lengthMs;
    return static_cast<int>(pos);
}

int MusicPlayer::LengthMs() const {
    if (!impl_ || impl_->state == Impl::Closed) return -1;
    return static_cast<int>(impl_->lengthMs);
}

bool MusicPlayer::Pump() {
    if (!impl_) return false;
    Impl& d = *impl_;
    if (d.state != Impl::Playing) return true; // paused/closed: still "open" for the host
    PumpImpl_();
    return !d.ended;
}

bool MusicPlayer::Ended() const { return impl_ && impl_->ended; }

void MusicPlayer::PumpImpl_() {
    Impl& d = *impl_;
    if (!d.audio || !d.render || !d.reader) return;
    UINT32 padding = 0;
    if (FAILED(d.audio->GetCurrentPadding(&padding))) return;
    if (padding > d.bufferFrames) padding = d.bufferFrames;
    UINT32 freeFrames = d.bufferFrames - padding;
    // Keep at least a small reserve before pulling another decoded sample so a sample larger than
    // the free space can always be copied whole (pending handles the rare oversized one).
    const UINT32 kChunkFrames = 512;
    while (freeFrames >= kChunkFrames) {
        // Copy what is left of the pending decoded block first.
        const size_t pendingBytes = d.pending.size() - d.pendingOffset;
        if (pendingBytes >= d.blockAlign) {
            UINT32 have = static_cast<UINT32>(pendingBytes / d.blockAlign);
            UINT32 n = have < freeFrames ? have : freeFrames;
            BYTE* dst = nullptr;
            if (FAILED(d.render->GetBuffer(n, &dst)) || !dst) break;
            const size_t copyBytes = static_cast<size_t>(n) * d.blockAlign;
            if (d.volume >= 100) {
                memcpy(dst, d.pending.data() + d.pendingOffset, copyBytes);
            } else if (d.volume <= 0) {
                memset(dst, 0, copyBytes);
            } else {
                // Software gain: scale every 16-bit sample by volume/100 (16-bit PCM is what the
                // source reader was asked for; the low byte of a scaled sample is rounded in).
                const short* src = reinterpret_cast<const short*>(d.pending.data() + d.pendingOffset);
                short* out = reinterpret_cast<short*>(dst);
                const size_t count = copyBytes / sizeof(short);
                const int gain = d.volume;
                for (size_t i = 0; i < count; ++i) out[i] = static_cast<short>((static_cast<int>(src[i]) * gain) / 100);
            }
            if (FAILED(d.render->ReleaseBuffer(n, 0))) break;
            d.pendingOffset += static_cast<size_t>(n) * d.blockAlign;
            if (d.pendingOffset >= d.pending.size()) { d.pending.clear(); d.pendingOffset = 0; }
            d.framesFed += n;
            freeFrames -= n;
            continue;
        }
        d.pending.clear();
        d.pendingOffset = 0;
        if (d.eof) break;

        // Pull the next decoded sample.
        DWORD flags = 0;
        LONGLONG ts = 0;
        IMFSample* sample = nullptr;
        const HRESULT hr = d.reader->ReadSample(static_cast<DWORD>(MF_SOURCE_READER_FIRST_AUDIO_STREAM), 0, nullptr, &flags, &ts, &sample);
        if (FAILED(hr)) { d.eof = true; if (sample) sample->Release(); break; }
        if (flags & MF_SOURCE_READERF_ENDOFSTREAM) d.eof = true;
        if (!sample) {
            if (d.eof) break;
            continue; // stream tick / format change without data: keep going
        }
        IMFMediaBuffer* buf = nullptr;
        if (SUCCEEDED(sample->ConvertToContiguousBuffer(&buf)) && buf) {
            BYTE* data = nullptr;
            DWORD len = 0;
            if (SUCCEEDED(buf->Lock(&data, nullptr, &len)) && data && len > 0) {
                const size_t usable = static_cast<size_t>(len) - (static_cast<size_t>(len) % d.blockAlign);
                if (usable > 0) {
                    d.pending.assign(data, data + usable);
                    d.pendingOffset = 0;
                }
                buf->Unlock();
            }
            buf->Release();
        }
        sample->Release();
        if (d.pending.empty() && d.eof) break;
    }

    // Finished when the stream ended, nothing is pending and the device has played everything.
    if (d.eof && d.pendingOffset >= d.pending.size()) {
        UINT32 pad = 0;
        if (SUCCEEDED(d.audio->GetCurrentPadding(&pad)) && pad == 0) {
            d.audio->Stop();
            d.ended = true;
        }
    }
}

const std::wstring& MusicPlayer::TrackPath() const {
    static const std::wstring kEmpty;
    return impl_ ? impl_->trackPath : kEmpty;
}

std::wstring MusicPlayer::LastError() const {
    return impl_ ? impl_->lastError : std::wstring();
}

} // namespace lbaudio
