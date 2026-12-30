// Self-contained audio module for Blake: synthesised mechanical keyboard sounds (KeySoundPlayer)
// and a background music player for user-chosen track files (MusicPlayer).
//
// Threading: every method of every class below must be called from the UI thread only.
// No internal threads are created and no synchronisation is performed; the two objects are
// independent of each other, but neither is safe to use from a worker thread.
//
// Dependencies: core Win32 + winmm (link with -lwinmm). No exceptions, no RTTI, no disk
// resources: the key click samples are generated in code at Init() time.
#pragma once

#include <string>

namespace lbaudio {

// Mechanical keyboard click player. Four slightly different click variants are synthesised
// once (48 kHz, 16-bit mono) and preloaded into three waveOut voices so that Play() only
// copies a sample set into an idle voice and queues it (never blocks).
class KeySoundPlayer {
public:
    KeySoundPlayer();
    ~KeySoundPlayer();
    // Build the click samples in memory and open the output voice(s). Safe to call again
    // (re-init). Returns false if no audio device could be opened.
    bool Init();
    void Shutdown();                 // stop voices, close waveOut handles, free buffers
    // 0..100. Regenerates the samples amplitude-scaled (so no global device volume is
    // touched). 0 = silent. Remembered when called before Init().
    void SetVolume(int percent);
    int  Volume() const;
    // Fire one key click; chooses the next of 4 slight variants round-robin. Never blocks;
    // no-op when not initialised or volume is 0.
    void Play();
    bool Ready() const;               // true when a waveOut device was opened
    std::wstring LastError() const;  // last failure description (e.g. waveOutOpen error code), empty when fine
private:
    struct Impl; Impl* impl_;
    KeySoundPlayer(const KeySoundPlayer&) = delete;
    KeySoundPlayer& operator=(const KeySoundPlayer&) = delete;
};

// Background music player on top of MCI (mciSendStringW) with a single fixed alias ("lbmus").
// Only one MusicPlayer should be actively playing at a time (the alias is process-wide).
class MusicPlayer {
public:
    MusicPlayer();
    ~MusicPlayer();                  // Stop() + closes MCI device
    // Open `path` and start playing. loop=true -> repeats forever (MCI "play <alias> repeat").
    // volumePercent 0..100 applied. If something is already playing it is stopped first.
    // Returns false on failure (file missing / MCI open or play failed) and sets LastError().
    // .wav files are opened with MCI type "waveaudio"; because that driver rejects volume and
    // repeat commands, the player transparently retries the file with type "mpegvideo".
    bool Play(const std::wstring& path, bool loop, int volumePercent);
    void Pause();                    // no-op when not playing / already paused
    void Resume();                   // resume only when paused by Pause()
    void Stop();                     // stop + close the MCI device; Play() can be called again
    bool IsPlaying() const;          // open and playing (not paused, not stopped)
    bool IsPaused() const;
    void SetVolume(int percent);     // 0..100; applies immediately when a track is open
    int  Volume() const;
    const std::wstring& TrackPath() const; // current (or last) track path
    std::wstring LastError() const;
private:
    struct Impl; Impl* impl_;
    MusicPlayer(const MusicPlayer&) = delete;
    MusicPlayer& operator=(const MusicPlayer&) = delete;
};

} // namespace lbaudio
