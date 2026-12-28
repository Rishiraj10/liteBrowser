// Blake Cloud Service sync: Firebase Authentication (Google sign-in via OAuth 2.0 loopback + PKCE)
// and Google Drive appDataFolder storage for settings, history, bookmarks, pinned tabs and
// site permissions. The cloud copy is a set of encrypted per-record files (per-device change
// files + snapshots, with HLC clocks, tombstones and deletion records) plus the wrapped account
// key; sync_meta.json on this device holds the record store and outbox. All network and
// file-format logic lives here; app.cpp only drives jobs on a worker thread and applies merged
// collections on the UI thread.
#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <string>

namespace cloud {

const int kJobSync = 0;
const int kJobSignIn = 1;
const int kJobSignOut = 2;
const int kJobSignInChoice = 3; // finish a sign-in that is waiting for the user's choice (job->choice)

// What happens to the history and settings already on this PC when a different Google account
// signs in (job->choice for kJobSignInChoice):
const int kChoiceClear = 0;    // delete them; the account starts from its own cloud copy
const int kChoiceMerge = 1;    // keep them and merge them into the account's cloud copy
const int kChoiceSeparate = 2; // save them aside as the previous account's own local profile

struct Config {
    bool configured = false;     // firebaseApiKey + googleClientId + googleClientSecret present
    std::string loadError;       // "missing" | "invalid" | ""
    std::string firebaseApiKey;
    std::string googleClientId;
    std::string googleClientSecret;
    std::string authEndpoint = "https://accounts.google.com/o/oauth2/v2/auth";
    std::string tokenEndpoint = "https://oauth2.googleapis.com/token";
    std::string revokeEndpoint = "https://oauth2.googleapis.com/revoke";
    std::string identityToolkitBase = "https://identitytoolkit.googleapis.com";
    std::string secureTokenBase = "https://securetoken.googleapis.com";
    std::string driveApiBase = "https://www.googleapis.com";
    std::string driveUploadBase = "https://www.googleapis.com";
    bool simulateBrowser = false; // testing only: follow the auth redirect without opening a browser
};

struct Status {
    bool signedIn = false;
    std::string email;      // internal account key only; never shown in the UI
    std::string name;       // account display name (what the UI shows instead of the email)
    std::string photo;      // profile picture URL from the Google account (may be empty)
    long long lastSync = 0;
    std::string lastError;
    bool encrypted = false; // the cloud copy is encrypted with this account's key (automatic)
};

// Reads <dataDir>\sync_config.json on top of the built-in default config (Cloud Service).
// A missing file is fine: the built-in defaults are used (configured=true). Non-empty fields in
// the file override the defaults. loadError is "invalid" for a broken file, "incomplete" when
// keys are still missing after the overlay.
Config LoadConfig(const std::wstring& dataDir);

// Reads the non-secret parts of <dataDir>\sync_state.json.
Status ReadStatus(const std::wstring& dataDir);

// Message posted to Job::hwnd (WM_APP + 11): lParam is the finished Job* when RunJob is done,
// or 0 for a progress update while a sign-in job is running (see SignInStage below).
const UINT kMsgCloudJob = WM_APP + 11;

// Progress of the running kJobSignIn / kJobSignInChoice job (0 when no sign-in is running):
const int kSignInStageWaiting = 1;   // browser opened; waiting for the Google redirect (cancellable)
const int kSignInStageFinishing = 2; // redirect received; exchanging tokens and signing in (too late to cancel)
const int kSignInStageSyncing = 3;   // sign-in is being saved; first sync is pulling the account's data (too late to cancel)

// One worker-thread job. Filled in by RunJob, then posted back to job->hwnd (kMsgCloudJob).
struct Job {
    HWND hwnd = nullptr;
    std::wstring dataDir;
    int kind = kJobSync;
    int choice = kChoiceClear;        // kChoice* for kJobSignInChoice
    bool ok = false;
    bool cancelled = false;           // a sign-in waiting for the browser was cancelled by the user (nothing changed)
    bool dataChanged = false;         // the window should reload its collections from disk (merged data differs, or this sync pushed/applied/imported records)
    bool signedInAfter = false;
    // A sign-in stopped before changing anything because this PC still holds another account's
    // history and settings: the app asks the user and starts kJobSignInChoice with their choice.
    bool needsChoice = false;
    std::string newName, newPhoto;    // the Google account that just signed in
    std::string prevName;             // display name of the account whose data is on this PC
    std::string message;              // short human status (UTF-8)
    std::string email;
    std::string localSnapshot;        // JSON of the local collections when the job started
    std::string mergedSnapshot;       // JSON of the merged collections (when the merge differs from this device's files)
};

// Worker-thread entry point. Never throws; always fills the result fields.
void RunJob(Job* job);

// Named mutex every process takes around reading-modifying-writing workspaces.txt (the main
// window, the sync worker applying merged data, and workspace windows).
extern const wchar_t* const kWsFileMutexName;

// UI-thread helper: writes the merged collections into dataDir, but only for collections whose
// current on-disk content is still identical to localSnapshot (so edits made while a sync was
// running are never overwritten). Returns a bitmask: 1 settings, 2 history, 4 bookmarks,
// 8 pinned tabs, 16 site permissions, 32 workspaces (named workspaces and their saved tabs); and
// sets *skipped when any collection was left alone.
unsigned ApplyMerged(const std::wstring& dataDir, const std::string& localSnapshot,
                     const std::string& mergedSnapshot, bool* skipped);

// Guest mode: erases everything a signed-out (guest) session stored in dataDir - synced
// collections and synced settings keys (WipeLocalCollections), the session/downloads/container
// files, and, when includeBrowserProfile is true (no window is using it any more), the guest
// workspace profile folders and the guest WebView2 profile (cookies, storage, cache). Account
// profile archives under profiles\ and the cloud sync state are kept. Caller must make sure the
// folder is not in use when includeBrowserProfile is true.
void WipeGuestData(const std::wstring& dataDir, bool includeBrowserProfile);

// Remembers that local history was cleared at or after now (seconds since epoch), so the clear
// is propagated to the cloud on the next sync instead of old entries being merged back in.
void NoteHistoryCleared(const std::wstring& dataDir);

// Drops a sign-in that is waiting for the user's choice (dialog cancelled): the pending tokens
// in sync_pending.json are deleted and nothing on this PC or in the cloud changes.
void ClearPendingSignIn(const std::wstring& dataDir);

// Stops a running sign-in (kJobSignIn) until it is committed: while it waits for the browser the
// loopback listener is released within a moment; after the redirect arrived it is still honoured
// before the Google tokens are exchanged / before anything is saved. In both cases the job ends
// with ok=false, cancelled=true and message "Sign-in cancelled." and nothing on this PC or in the
// cloud changes. Once the sign-in is being saved (kSignInStageSyncing) a cancel request is ignored
// and the job finishes signed in. Safe to call from the UI thread at any time; ignored by jobs
// other than kJobSignIn.
void CancelSignIn();

// Last stage reported for the running sign-in job (one of kSignInStage*), 0 when none is running.
int SignInStage();
// First sync of a sign-in (kSignInStageSyncing): account files downloaded so far / to download.
int SignInSyncDone();
int SignInSyncTotal();

} // namespace cloud
