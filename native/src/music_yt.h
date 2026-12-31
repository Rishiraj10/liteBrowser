#pragma once
// YouTube Music playlist + audio stream resolver for the background-music controller.
// Talks to YouTube's public InnerTube endpoints over WinHTTP (browse with the WEB_REMIX web client,
// audio stream URLs via the ANDROID_VR client which hands out direct audio-only URLs without a
// signature cipher). No login, no cookies, no playback of ads: only audio-only formats are used.
//
// Everything here performs blocking network I/O: call from a worker thread, never the UI thread.

#include <atomic>
#include <string>
#include <vector>

namespace ytmusic {

struct Track {
    std::wstring videoId;
    std::wstring title;
    std::wstring artist;
    int durationSec = 0;
};

struct Playlist {
    std::wstring title;
    std::vector<Track> tracks;
};

// Accepts a YouTube Music / YouTube playlist link
//   https://music.youtube.com/playlist?list=PL...
//   https://www.youtube.com/playlist?list=PL...
//   https://music.youtube.com/watch?v=...&list=RD...
// or a bare playlist id (PL..., OLAK5uy_..., RD..., VLPL...). Returns the bare playlist id
// (without the "VL" browse prefix) or an empty string when the input is not a playlist reference.
std::wstring ExtractPlaylistId(const std::wstring& input);

// Fetches the playlist (following continuation pages, up to a sane track/page cap).
bool FetchPlaylist(const std::wstring& playlistId, Playlist* out, std::wstring* error);

// Resolves the best audio-only stream URL for one video (AAC/MP4 preferred: itag 140, then 139,
// then any audio/mp4, then the first audio format). *durationSec is filled from the player response
// when available.
bool ResolveAudio(const std::wstring& videoId, std::wstring* url, int* durationSec, std::wstring* error);

// Downloads a resolved stream URL to destPath (written to destPath + ".part" first, then moved).
// cancel may be null; when it becomes true the download stops and the partial file is removed.
bool DownloadAudio(const std::wstring& url, const std::wstring& destPath, std::wstring* error, const std::atomic<bool>* cancel);

} // namespace ytmusic
