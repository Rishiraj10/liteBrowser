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

#include "audio_engine.h"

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
const int    kSampleCount      = 2160;  // 45 ms at 48 kHz
const float  kPeakLevel        = 0.55f; // peak of the unscaled click at 100% volume
const int    kDefaultKeyVolume = 60;
const double kPi               = 3.14159265358979323846;

// One recipe per variant. Each produces a slightly different typewriter key strike:
// a crisp bright "clack" (short noise burst), a light typebar thock and a short metallic ping.
struct VariantRecipe {
    std::uint32_t seed;     // LCG seed for the noise burst
    double clickMs;         // noise burst length in milliseconds (3..5 ms)
    double cutoffHz;        // brightness of the click noise (5..8 kHz)
    double clickLevel;      // amplitude of the filtered noise burst (before normalisation)
    double bodyHz;          // pitch of the light typebar "thock" body
    double bodyLevel;       // amplitude of the body (before normalisation)
    double bodyTauMs;       // body decay time constant in milliseconds
    double pingHz;          // pitch of the metallic typebar/escapement ping
    double pingLevel;       // amplitude of the ping (before normalisation)
    double pingTauMs;       // ping decay time constant in milliseconds
};

const VariantRecipe kRecipes[kVariants] = {
    { 0x1B873593u, 3.2, 5800.0, 1.25, 430.0, 0.26, 5.5, 1720.0, 0.55, 6.0 },
    { 0x2F9E1C4Du, 3.8, 6400.0, 1.35, 468.0, 0.24, 6.0, 1910.0, 0.52, 6.5 },
    { 0x3C6EF372u, 4.2, 7000.0, 1.20, 505.0, 0.28, 6.2, 2100.0, 0.58, 7.0 },
    { 0x4A1D9B27u, 4.6, 7600.0, 1.40, 548.0, 0.22, 5.8, 2320.0, 0.50, 6.2 },
};

// Synthesise the four base click variants as floats with peak kPeakLevel.
void BuildBaseSamples(std::vector<float> (&base)[kVariants]) {
    const int attackSamples = static_cast<int>(std::lround(0.3 * kSampleRate / 1000.0)); // 0.3 ms attack
    const int tailStart = static_cast<int>(kSampleCount * 0.8);                           // last 20% = decay tail
    const int tailLength = kSampleCount - tailStart;
    const double tailDecay = 5.0;
    const double tailNorm = 1.0 - std::exp(-tailDecay);

    for (int v = 0; v < kVariants; ++v) {
        const VariantRecipe& r = kRecipes[v];
        std::vector<float>& buf = base[v];
        buf.assign(kSampleCount, 0.0f);

        std::uint32_t rng = r.seed;
        auto nextNoise = [&rng]() -> double {
            rng = rng * 1664525u + 1013904223u;                                // deterministic LCG
            return static_cast<double>((rng >> 8) & 0xFFFFu) / 32767.5 - 1.0;  // white noise in [-1, 1)
        };

        const int burstSamples = static_cast<int>(r.clickMs * kSampleRate / 1000.0);
        const double lpAlpha = 1.0 - std::exp(-2.0 * kPi * r.cutoffHz / kSampleRate);
        const double lowAlpha = 1.0 - std::exp(-2.0 * kPi * 900.0 / kSampleRate);
        const double bodyTauSec = r.bodyTauMs / 1000.0;
        const double pingTauSec = r.pingTauMs / 1000.0;
        double lp = 0.0, lpLow = 0.0;

        for (int n = 0; n < kSampleCount; ++n) {
            const double t = static_cast<double>(n) / kSampleRate;
            double s = 0.0;

            // (a) typewriter clack: bright noise burst (low rumble subtracted) with a fast decay,
            // tapered to zero over the end of the burst so it never cuts off abruptly.
            if (n < burstSamples) {
                const double noise = nextNoise();
                lp += lpAlpha * (noise - lp);
                lpLow += lowAlpha * (lp - lpLow);
                const double u = static_cast<double>(n) / static_cast<double>(burstSamples); // 0..1
                const double env = std::exp(-u / 0.30) * (1.0 - u) * (1.0 - u);
                s += r.clickLevel * (lp - 0.55 * lpLow) * env;
            }

            // (b) light typebar thock: shorter, higher damped sine than a mechanical key.
            s += r.bodyLevel * std::exp(-t / bodyTauSec) * std::sin(2.0 * kPi * r.bodyHz * t);

            // (c) bright metallic typebar/escapement ping with a fast attack and short decay.
            const double pingAttack = 1.0 - std::exp(-t / 0.0005);
            s += r.pingLevel * pingAttack * std::exp(-t / pingTauSec) * std::sin(2.0 * kPi * r.pingHz * t);

            buf[n] = static_cast<float>(s);
        }

        // (d) overall exponential decay tail that lands exactly on zero at the end of the buffer.
        for (int n = tailStart; n < kSampleCount; ++n) {
            const double u = static_cast<double>(n - tailStart + 1) / static_cast<double>(tailLength); // (0..1]
            const double g = (std::exp(-tailDecay * u) - std::exp(-tailDecay)) / tailNorm;
            buf[n] *= static_cast<float>(g);
        }

        // (c) very short linear attack ramp to avoid a start pop.
        for (int n = 0; n < attackSamples && n < kSampleCount; ++n) {
            buf[n] *= static_cast<float>(static_cast<double>(n + 1) / static_cast<double>(attackSamples));
        }

        // (e) peak normalisation to kPeakLevel.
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
// MusicPlayer (MCI)
// =============================================================================================

namespace {

const wchar_t* const kMusicAlias = L"lbmus";
const int kDefaultMusicVolume = 70;

std::wstring MciErrorText(MMRESULT mr) {
    wchar_t buf[MAXERRORLENGTH + 1] = {};
    if (mciGetErrorStringW(static_cast<MCIDEVICEID>(mr), buf, MAXERRORLENGTH)) return std::wstring(buf);
    return L"MCI error code " + std::to_wstring(static_cast<unsigned long>(mr));
}

MMRESULT MciSend(const std::wstring& command) {
    return mciSendStringW(command.c_str(), nullptr, 0, nullptr);
}

std::wstring Alias() { return std::wstring(kMusicAlias); }

bool IsWavPath(const std::wstring& path) {
    const std::size_t dot = path.find_last_of(L'.');
    if (dot == std::wstring::npos) return false;
    // Ignore a dot that belongs to a directory component rather than to the file name.
    const std::size_t slash = path.find_last_of(L"\\/");
    if (slash != std::wstring::npos && dot < slash) return false;
    std::wstring ext = path.substr(dot);
    for (std::size_t i = 0; i < ext.size(); ++i) {
        const wchar_t c = ext[i];
        if (c >= L'A' && c <= L'Z') ext[i] = static_cast<wchar_t>(c - L'A' + L'a');
    }
    return ext == L".wav";
}

} // namespace

struct MusicPlayer::Impl {
    enum State { Closed, Playing, Paused };
    State state = Closed;
    int volume = kDefaultMusicVolume;
    std::wstring trackPath;
    std::wstring lastError;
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
    if (!impl_) return false;
    Impl& d = *impl_;
    Stop(); // stop and close whatever is open; Play() may always be called again
    d.lastError.clear();
    d.trackPath = path;
    d.volume = ClampPercent(volumePercent);

    if (path.empty()) {
        d.lastError = L"No track file specified";
        return false;
    }
    const DWORD attrs = GetFileAttributesW(path.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        d.lastError = L"Track file not found: " + path;
        return false;
    }
    if (attrs & FILE_ATTRIBUTE_DIRECTORY) {
        d.lastError = L"Track path is a folder, not a file: " + path;
        return false;
    }
    if (path.find(L'"') != std::wstring::npos) {
        d.lastError = L"Track path contains a double quote and cannot be passed to MCI: " + path;
        return false;
    }

    const std::wstring alias = Alias();

    // Device type per spec: .wav opens as waveaudio, everything else as mpegvideo. However the
    // waveaudio MCI driver supports neither "setaudio ... volume" nor "play ... repeat" (both
    // are rejected with an MCI error), so when either command is rejected the player closes
    // that device and retries the same file as mpegvideo (DirectShow, which plays WAV too).
    const bool wav = IsWavPath(path);
    std::wstring candidates[2];
    candidates[0] = wav ? L"waveaudio" : L"mpegvideo";
    candidates[1] = L"mpegvideo";
    const int candidateCount = wav ? 2 : 1;

    for (int c = 0; c < candidateCount; ++c) {
        const std::wstring& type = candidates[c];
        const bool lastCandidate = (c == candidateCount - 1);

        // --- open (long paths are retried in 8.3 short form, since MCI command strings are
        //     length-limited; the original failure is kept if that does not help)
        auto buildOpen = [&alias, &type](const std::wstring& p) {
            return L"open \"" + p + L"\" type " + type + L" alias " + alias;
        };
        MMRESULT mr = MciSend(buildOpen(path));
        if (mr != MMSYSERR_NOERROR) {
            const DWORD need = GetShortPathNameW(path.c_str(), nullptr, 0);
            if (need > 1) {
                std::vector<wchar_t> shortBuf(static_cast<std::size_t>(need) + 1, L'\0');
                const DWORD got = GetShortPathNameW(path.c_str(), shortBuf.data(), need);
                if (got > 0 && got < need) {
                    const std::wstring shortPath(shortBuf.data(), got);
                    if (shortPath != path && MciSend(buildOpen(shortPath)) == MMSYSERR_NOERROR) mr = MMSYSERR_NOERROR;
                }
            }
        }
        if (mr != MMSYSERR_NOERROR) {
            d.lastError = L"MCI open failed: " + MciErrorText(mr);
            d.state = Impl::Closed;
            if (lastCandidate) return false;
            continue;
        }
        d.state = Impl::Playing; // the device is open from here on, so it must be torn down on failure

        // --- volume, applied before playback so the first note already has the right level
        bool retryWithOtherType = false;
        mr = MciSend(L"setaudio " + alias + L" volume to " + std::to_wstring(d.volume * 10));
        if (mr != MMSYSERR_NOERROR) {
            d.lastError = L"MCI setaudio volume failed: " + MciErrorText(mr);
            // The waveaudio driver cannot set volume: prefer mpegvideo, which can.
            if (!lastCandidate) retryWithOtherType = true;
        }

        // --- play
        if (!retryWithOtherType) {
            std::wstring command = L"play " + alias;
            if (loop) command += L" repeat";
            mr = MciSend(command);
            if (mr == MMSYSERR_NOERROR) {
                d.lastError.clear(); // cleared on success (also drops a tolerated setaudio mismatch)
                return true;
            }
            d.lastError = L"MCI play failed: " + MciErrorText(mr);
            // The waveaudio driver cannot "play ... repeat": prefer mpegvideo for looping.
            if (!lastCandidate) retryWithOtherType = true;
        }

        MciSend(L"stop " + alias);
        MciSend(L"close " + alias);
        d.state = Impl::Closed;
        if (!retryWithOtherType) return false;
    }
    return false;
}

void MusicPlayer::Pause() {
    if (!impl_) return;
    Impl& d = *impl_;
    if (d.state != Impl::Playing) return;
    const MMRESULT mr = MciSend(L"pause " + Alias());
    if (mr != MMSYSERR_NOERROR) {
        d.lastError = L"MCI pause failed: " + MciErrorText(mr);
        return;
    }
    d.state = Impl::Paused;
    d.lastError.clear();
}

void MusicPlayer::Resume() {
    if (!impl_) return;
    Impl& d = *impl_;
    if (d.state != Impl::Paused) return;
    const MMRESULT mr = MciSend(L"resume " + Alias());
    if (mr != MMSYSERR_NOERROR) {
        d.lastError = L"MCI resume failed: " + MciErrorText(mr);
        return;
    }
    d.state = Impl::Playing;
    d.lastError.clear();
}

void MusicPlayer::Stop() {
    if (!impl_) return;
    Impl& d = *impl_;
    if (d.state == Impl::Closed) return; // nothing open; TrackPath and LastError are left alone
    const std::wstring alias = Alias();
    const MMRESULT stopResult = MciSend(L"stop " + alias);
    const MMRESULT closeResult = MciSend(L"close " + alias);
    d.state = Impl::Closed;
    if (stopResult != MMSYSERR_NOERROR || closeResult != MMSYSERR_NOERROR) {
        d.lastError = L"MCI stop/close failed: " + MciErrorText(stopResult != MMSYSERR_NOERROR ? stopResult : closeResult);
        return;
    }
    d.lastError.clear();
}

bool MusicPlayer::IsPlaying() const {
    return impl_ && impl_->state == Impl::Playing;
}

bool MusicPlayer::IsPaused() const {
    return impl_ && impl_->state == Impl::Paused;
}

void MusicPlayer::SetVolume(int percent) {
    if (!impl_) return;
    Impl& d = *impl_;
    d.volume = ClampPercent(percent);
    if (d.state == Impl::Closed) return; // stored; applied when a track is opened
    const MMRESULT mr = MciSend(L"setaudio " + Alias() + L" volume to " + std::to_wstring(d.volume * 10));
    if (mr != MMSYSERR_NOERROR) {
        d.lastError = L"MCI setaudio volume failed: " + MciErrorText(mr);
        return;
    }
    d.lastError.clear();
}

int MusicPlayer::Volume() const {
    return impl_ ? impl_->volume : 0;
}

const std::wstring& MusicPlayer::TrackPath() const {
    static const std::wstring kEmpty;
    return impl_ ? impl_->trackPath : kEmpty;
}

std::wstring MusicPlayer::LastError() const {
    return impl_ ? impl_->lastError : std::wstring();
}

} // namespace lbaudio
