// Self-contained audio module for Blake: synthesised typewriter key sounds (KeySoundPlayer)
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

// Typewriter key-sound player. Four slightly different key-strike variants are synthesised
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

// Background music player: Media Foundation source reader (mp3 / wav / wma / m4a AAC) decoded to
// PCM and played through WASAPI shared mode. Supports real position, length and seeking so the
// host can drive repeat/shuffle and the controller UI. One player per process.
class MusicPlayer {
public:
    MusicPlayer();
    ~MusicPlayer();                  // Stop() + releases the audio device
    // Open `path` and start playing; volumePercent 0..100 applied. Anything already open is stopped
    // first. `loop` is accepted for source compatibility and ignored: the host drives looping.
    // Returns false on failure (file missing / cannot decode / no output device) and sets LastError().
    bool Play(const std::wstring& path, bool loop, int volumePercent);
    void Pause();                    // no-op when not playing / already paused
    void Resume();                   // resume only when paused by Pause(); restarts when ended
    void Stop();                     // stop + release the device; Play() can be called again
    bool IsPlaying() const;          // open and playing (not paused, not stopped); check Ended() too
    bool IsPaused() const;
    bool IsOpen() const;             // playing or paused (a track is loaded)
    void SetVolume(int percent);     // 0..100; applies immediately when a track is open
    int  Volume() const;
    // Jump to `ms` in the current track. keepPlaying=true (or a playing player) continues playback
    // from there; otherwise the player is left paused at that position.
    bool SeekToMs(int ms, bool keepPlaying);
    int  PositionMs() const;         // current position in ms (-1 when no track is open)
    int  LengthMs() const;           // track length in ms (-1 when no track is open, 0 when unknown)
    // Feed the render buffer; call periodically (e.g. every 100-250 ms) while open. Returns false
    // once the track has reached its end and all queued audio has been played (Ended() is true).
    bool Pump();
    bool Ended() const;
    const std::wstring& TrackPath() const; // current (or last) track path
    std::wstring LastError() const;
private:
    struct Impl; Impl* impl_;
    void PumpImpl_();
    MusicPlayer(const MusicPlayer&) = delete;
    MusicPlayer& operator=(const MusicPlayer&) = delete;
};

} // namespace lbaudio
