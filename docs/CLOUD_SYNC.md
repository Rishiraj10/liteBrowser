# Blake Cloud Service sync setup

Blake can sync a small set of browser data across devices through **Blake Cloud Service**:
Firebase for the account and Google Drive for storage. The official Blake Cloud Service
app identity is built into the app, so **Sign in** works right after installation with no
setup. Advanced users can point Blake at **their own** Firebase project and Google OAuth
client with an optional `sync_config.json` (sections 1-3).

| Synced | Not synced (stays on this device) |
| --- | --- |
| Settings and appearance (normal + incognito colors, layout, ...) | Wallpapers and their files |
| Browsing history (last 400 entries; "clear history" also clears the cloud copy) | Downloads and the downloads folder |
| Bookmarks (up to 60) | Extensions and pinned extensions |
| Pinned tabs (up to 16; restored when a window opens) | Open tabs / session |
| Per-site permissions | Saved passwords, cookies, site data, containers |

## How accounts work (Guest mode)

- On a fresh install Blake starts in **Guest** mode: no account, everything stored only in
  the local data folder (`%LOCALAPPDATA%\LiteBrowser`).
- In **Settings > Profiles > Blake Cloud Service account** the user presses **Sign in** (a single
  button, also used to create the account on first sign-in). That opens Google in the
  default browser; after approving, a Firebase account is created automatically for that
  Google account (no password to remember, no separate sign-up form).
- **What a sign-in shows, and when Cancel works**: a sign-in goes through three stages,
  each with its own status line in **Settings > Profiles > Blake Cloud Service account**:
  - "Finish signing in with Google in your browser..." - Blake is waiting for Google in
    the browser it opened. During this wait the **Sign in** button is replaced by
    **Cancel**. Cancel stops the wait immediately, leaves Blake in Guest mode with no
    error message, and **Sign in** is ready for another attempt; the tab or window the
    browser opened can simply be closed. The timeout behaves the same way, with a
    "Sign-in timed out" message instead.
  - "Signing you in..." - Google approved the sign-in and Blake is exchanging the code
    and creating the session. The Cancel button is withdrawn here; a Cancel that arrives
    before the session is created is still honoured: Blake shows "Cancelling sign-in...",
    signs nobody in, saves nothing, and returns to Guest mode with no error message, with
    **Sign in** ready again.
  - "Signing you in — syncing your data..." - the session exists and the first sync is
    pulling the account's record files; while files are being applied the count is shown,
    e.g. "Signing you in — syncing your data (3 of 12)...". A Cancel arriving now is
    ignored and the sign-in completes; the status then becomes "Signed in as ...".
- **What Blake shows about the account**: the account's **name and profile picture**, never
  the email address. The picture comes from the Google account (`picture` / `photoUrl`);
  when there is none, or it cannot be loaded, Blake shows the first letter of the name
  (capitalised) on a coloured circle instead. The same picture or letter appears on the
  toolbar profile button and in **Settings > Profiles**, where the account row is a
  compact line (picture and name) with the sync status underneath. The name and picture
  stay visible while an upload, download or sign-in sync is in progress.
  The **Cloud encryption** row shows just the status: a green blinking dot with **On**, or
  a red dot with **Off**.
- **Switching from Guest to an account deletes the guest data on that PC immediately.**
  The window then loads the account's data from the cloud (or clean defaults if the
  account has no cloud copy yet, which is then uploaded). The defaults shown while a
  sign-in sync is failing are never uploaded over an existing account's data. No dialog is
  shown because there is no previous account.
- **Signing in with a different account while this PC holds the previous account's history
  and settings** opens a dialog before anything is changed (the sign-in is paused and its
  tokens wait, DPAPI-sealed, in `sync_pending.json` in the data folder):
  - **Clear previous account's history and settings** - delete them from this PC; the new
    account starts from its own cloud copy (or clean defaults if it is new), as above.
  - **Merge with this account** - keep the local history and settings and combine them
    with the account's cloud copy (newest change wins on the same item, different items
    merge; see "How sync works").
  - **Keep both separated** - save the previous account's history and settings as its own
    local profile on this PC, and give the new account its own profile: clean if it has
    none here, or its saved profile restored.
  - **Cancel** (or Esc, or clicking outside the dialog) abandons the sign-in; nothing on
    disk or in the cloud changes and `sync_pending.json` is removed.
  The dialog is skipped when the new account already has a saved profile on this PC (it
  is restored automatically and the active profile is saved aside first) and when the PC
  holds nothing that could be cleared, merged or kept.
- **Saved local profiles** live in `profiles\<uid>\` in the data folder: `profile.json`
  (whose profile it is: uid, name, saved time) plus that account's `settings.txt`,
  `history.txt`, `bookmarks.txt`, `pinned.txt`, `siteperms.txt`, `cloud_pending.txt` and
  `sync_meta.json`. Signing back into an archived account moves its files back into the
  active data folder and archives the profile that was active before. Only one profile is
  active at a time; the cloud copy always belongs to the signed-in account.
- If Blake is closed while the sign-in dialog is still open, `sync_pending.json` stays in
  the data folder; it is overwritten or removed by the next sign-in or sign-out and never
  signs anyone in by itself.
- **Sign out** returns to Guest mode; the files left on disk become the guest data again.
  Saved profiles under `profiles\` are kept.
- Incognito windows never read, write or sync cloud data.
- Sync is automatic while signed in (no need to press **Sync now**):
  - a change to any synced item is uploaded ~3.5 s after it happens;
  - every window checks the cloud for changes made on other devices about once a minute
    and applies them right away, and also on every launch;
  - a sync that failed (for example offline) is retried after ~15 s.
  - Changes are merged record by record (see "How sync works" below): newest change wins on
    the same item, different items always merge, deletions propagate, history is a union
    minus cleared ranges. **Sync now** only forces an immediate check.

## How sync works (per-record files)

Cloud sync does not keep one shared document. Every synced item is a small record with a
stable id and a hybrid logical clock (HLC, roughly `timestamp-counter-device`, e.g.
`000001798166693681-0002a-3f9c1a0b2d4e`), and each device only uploads what it changed:

- **Files in the hidden Drive app folder**
  - `blake-key.json` - the wrapped account key (see "Cloud encryption").
  - `chg_<deviceId>_<seq>.enc` - one device's change file: only the records it changed in
    that sync (new items, edits, deletions, history visits). Every upload creates a new
    file; existing files are never modified. A file name is never reused: if a device's
    counter starts over (after a sign-out and sign-in) and the name it would use already
    exists in the folder, the next free number is taken instead, so a new change file
    never collides with an older one. If the folder already holds several copies under
    one name (left over from older builds), the next sync folds everything into one
    snapshot and deletes the extra copies.
  - `snap_<time>_<deviceId>.enc` - a full snapshot with every record the device holds.
    Snapshots are written when history is cleared and when more than 50 change files have
    piled up. After a snapshot upload the older `chg_`/`snap_` files from the listing are
    deleted, so the folder folds back to one snapshot. `blake-key.json` is never deleted.
  - `blake-sync.json` - only left over from older builds; it is imported once (see
    "Migration from the single-document copy").
- **File contents** use the same AES-256-GCM v2 envelope as before, with a fresh nonce per
  file. Inside is `{"format":"blake-records","schema":1,"kind":"chg"|"snap","device":
  "...","hlc":"...","records":{...}}`. A file with a newer `schema` than this build knows
  is refused with a message asking to update Blake; nothing is uploaded or deleted.
- **Record ids**: settings and site permissions are keyed by name (`theme_mode`,
  `a.example`); bookmarks by URL; pinned tabs by URL; history visits by a hash of visit time +
  URL (the same visit gets the same id on every device, so pulling it never counts as a new
  visit); deletion records by their own random id.
- **Merging**: every record carries the HLC of its last change and the newer HLC wins.
  Removing a setting, bookmark or pinned tab writes a tombstone (`"d":true`) with a newer
  HLC, so the removal reaches every device and comes back only if a newer edit appears.
  Clearing history writes a deletion record covering every visit up to the clear time, so
  an offline device cannot bring old visits back; visits made after the clear survive.
- **On each device**: the local text files (`settings.txt`, `bookmarks.txt`, ...) stay
  what the app reads and writes. Next to them `sync_meta.json` holds this device's id, the
  record store (all records with their HLCs, as last merged), the ids of the cloud files
  already applied, the upload sequence number and the outbox flag (`x`: changed locally,
  not uploaded yet). `sync_log.txt` is a small rolling log of recent syncs (outcomes, file
  names, errors; never data values).
- **Fresh sign-in**: after signing in (or switching accounts) the record store is marked
  `fresh` in `sync_meta.json`. While it is fresh, local files are not treated as edits
  until the cloud has been checked: if the account already has record files (or a legacy
  copy), those are applied and the built-in defaults written after the sign-in wipe are
  never uploaded, even when the first sync fails and is retried later (for example while
  the key file was unavailable). Only an account with no cloud copy yet receives the local
  defaults. The marker is stored in `sync_meta.json` (`"fresh":true`) until a sync succeeds.
- **One sync**: read local files -> turn local differences into outbox records (for a
  fresh store only after the listing shows the account has no records yet) -> list the app
  folder -> download and merge every `chg_`/`snap_` file not yet applied (downloads share
  kept-alive connections and run several at a time, then are merged in listing order, so a
  first sync pulling dozens of files takes seconds instead of a second per file; a
  tampered, unreadable or newer-format file stops the sync before anything is uploaded or
  deleted) -> apply limits -> upload one change file (or a snapshot when compacting) ->
  save state. If the merged result differs from the local files, or the sync pushed, applied
  or imported records, the window reloads its collections from disk (so edits made in
  another window show up too).
- **Limits**: bookmarks 60 and pinned tabs 16 (extra entries are removed oldest-first with
  a tombstone); history keeps the newest 400 entries locally, at most 2000 in the store,
  and drops visits older than 90 days.
- **Still last-writer-wins**: if two devices edit the same setting (or rename the same
  bookmark) while offline, the edit with the newer HLC is kept; changes to different items
  always merge. History is a union minus cleared ranges.
- **Workspaces and workspace tabs**: a workspace is a record keyed by its 16-hex id
  (`name`, `createdMs`, tombstoned when the workspace is deleted); a workspace tab is a record
  keyed by a content id, the first 8 bytes of SHA-256 of `<workspaceId>|<canonical URL key>`
  (16 hex). Tab records store `ws`, `u` (URL), `t` (title) and `w` (added ms). The canonical
  URL key trims the URL, drops `#fragment`, lowercases scheme and host, treats `http` and
  `https` as the same page, strips default `:80`/`:443` ports and a leading `www.`, turns an
  empty path into `/` and drops a trailing `/` from non-root paths; the query string is kept
  exactly. URL variants of one page therefore get the same id and fold into one record, so
  saved tabs no longer multiply on every sync: when both sides hold the same key the cleaner
  URL wins (https over http, then the case-insensitively smaller string), the newer real title
  is kept (an empty, `New Tab` or bare-URL placeholder never replaces a real one) and the
  earliest added time survives.
  **Removing a tab is a tombstone, like a removed bookmark.** A workspace's saved tab set
  mirrors the pages open in its window: the window saves a page when its tab opens or
  navigates to it, and when a tab is closed (or navigates to another page) the page leaves
  `workspaces.txt` at once and its record becomes a tombstone on the next sync (`d: true`,
  page fields cleared, fresh HLC). Other devices apply the tombstone by HLC (newest action
  wins) and drop the line from their `workspaces.txt`; opening the same page again on any
  device resurrects the record with a fresh HLC, title and added time. A tombstone whose
  removal has not reached a device's local file yet is flagged pending (`m`) and re-offered on
  the next sync instead of being mistaken for the page being opened again. If a page is still
  open in a workspace window on another device, that window's next save (a tab change or
  closing the window) stamps the live record again, so the open window wins and the page
  returns on the next sync. Workspace tabs under a workspace id that is not live are ignored
  when a snapshot is materialised, and an older live record uploaded by an offline device
  loses to a newer tombstone. When a workspace window starts from a `workspaces.txt` that still
  holds duplicate or URL-variant tab lines, it rewrites the file in folded canonical form.
- **Per-workspace settings** are ordinary settings-column entries named
  `ws.<16 hex workspace id>.<key>` (for example `ws.1111222233334444.ui_accent`). They sync
  with the rest of the settings column under the same device-only rules: keys that never sync
  (`wallpaper_*`, `dl_dir`, `pinned_exts`) stay local even with a `ws.<id>.` prefix. In a
  workspace window the authoritative local copy is the workspace's own `settings.txt` inside
  its isolated data folder (`workspaces\<id>`); the root `settings.txt` carries only the
  `ws.<id>.*` mirror that sync reads and writes. On start the workspace loads its own file and
  then lays its `ws.<id>.*` lines from the root file on top, so a look or settings change
  merged from another device arrives on the next start; `SaveSettings` writes the workspace's
  own file and refreshes the overlay. The normal window never reads `ws.*` lines, so it keeps
  its own look and settings. A workspace with no settings yet starts from the workspace
  default look (dark, Forest colours `#0C140B`/`#23391B`/`#A3E635`, clear glass, smooth
  motion, dynamic layout, centred address bar, minimal URL, address progress) and persists
  it. Only the workspace's saved tabs and its look/settings (through this overlay) sync; the
  rest of a workspace's profile — history, bookmarks, pinned tabs, site permissions,
  downloads list, extensions, wallpapers and the WebView2 profile (cookies, logins, storage,
  cache) — is local to the workspace folder, and local workspace files are not encrypted at
  rest (the cloud copy is, like every other cloud file).
  Because `workspaces.txt` can be changed by a workspace window while a sync runs,
  `ApplyMerged` re-reads the file under `Local\Blake.WorkspacesFile.v1`; if it differs from
  the sync-start snapshot the merged write is skipped (the outbox keeps the flags) and the
  next sync picks up both sides.

## Cloud encryption (automatic)

The hidden cloud copy in Google Drive is always encrypted, and no passphrase or setup
step is ever needed:

- **How it works**: the first time a signed-in account uploads anything, Blake generates a
  random 256-bit account key. Every cloud file (each change file and each snapshot) is
  uploaded as its own AES-256-GCM envelope, e.g.
  `{"format":"blake-e2e","v":2,"alg":"aes-256-gcm","kid":"...","nonce":"...","data":"..."}`.
  `data` is the ciphertext (with its 16-byte authentication tag) of the JSON record file.
  Every upload uses a fresh 12-byte random nonce, file names carry no data, and the header
  fields are authenticated, so tampering with any file makes sync refuse it instead of
  applying it.
- **The key follows the account**: the key is stored in the same hidden app folder as
  `blake-key.json`, itself encrypted with a key derived from your signed-in Google account
  (PBKDF2-HMAC-SHA256, 100,000 iterations, random salt). Any device that signs in to the
  same Google account downloads and unwraps it automatically on its first sync and then
  decrypts and encrypts in the background like before. The card in
  **Settings > Profiles > Blake Cloud Service account** shows **Cloud encryption** with a green
  blinking dot and **On** while the account key is held (a red dot and **Off** otherwise;
  the row is hidden while signed out).
- **Key backup**: after the first sync, a DPAPI-sealed copy of the account key is kept in
  `sync_state.json` on each device so sync keeps working across restarts. **Sign out**
  removes it; the next sign-in fetches it from Drive again.
- **What this does and does not protect against**: the Drive files are unreadable without
  the account (the key file cannot be opened without being signed in to this Google
  account). However, unlike a passphrase-based scheme, the key is bound to the Google
  account rather than to a secret only you know - someone with full access to your Google
  account, or Google itself, could recover it. The local files on your PC are not encrypted.
- **If `blake-key.json` is deleted from Drive** a device that receives the account fresh
  (a new device, or after signing out and in) cannot decrypt the record files: sync reports
  the missing key file and uploads or deletes nothing. A device that is still signed in
  keeps the key in its sealed `sync_state.json`; the next time it uploads, it re-creates
  `blake-key.json` in Drive with the same key, which repairs the folder for all devices.
  If no signed-in device is left, delete the `chg_`/`snap_` files in the hidden app folder
  (and `blake-key.json` if present) to start a fresh encrypted copy; local data stays.
- Incognito windows never touch the cloud copy or the key.

## Migration from the single-document copy

Older builds stored everything in one `blake-sync.json` (plaintext in the very first
builds, later a v2 envelope). When the app folder contains only that file and no
`chg_`/`snap_` files, the first sync after signing in imports it: its settings, bookmarks,
pinned tabs, site permissions and history (together with its "history cleared" time)
become records carrying deterministic HLCs derived from the document's `updatedAt`, a
snapshot is uploaded, and then the legacy file is deleted. A v1 passphrase-protected copy
is only readable on the device that still has the passphrase saved; other devices cannot
read it. Once any record file exists, a `blake-sync.json` in the folder is ignored and
left untouched, so nothing is ever imported twice.

## Built-in configuration (nothing to do for normal use)

The app ships with the official Blake Cloud Service identity compiled in: a Firebase Web
API key (a public project identifier) and a Google OAuth **Desktop app** client. Google
does not treat an installed application's client secret as confidential - it is part of
every copy of the app and can be extracted from any desktop binary - so it is not a
user secret. With this built-in configuration:

- A fresh install opens in Guest mode with **Sign in** visible under
  **Settings > Profiles > Blake Cloud Service account**; no `sync_config.json` is needed.
- Sign-in talks to the `blake-001` Firebase project and Google Drive (`appDataFolder`).
- A `sync_config.json` in the data folder still overrides the built-in values (see
  section 3). That is only for running your own project or a test/mock server.

The rest of sections 1-2 is only needed if you want to host your own Firebase / Google
project instead of using the built-in one.

## 1. Firebase project (authentication)

1. Open <https://console.firebase.google.com> and create a project (for example `blake-cloud`).
2. **Build > Authentication > Get started**.
3. **Sign-in method > Add new provider > Google**: enable it, pick a support email, save.
4. **Project settings (gear) > General > Your apps > Web (`</>`)** : register an app
   (nickname only, no hosting needed) and copy the **`apiKey`** shown in the SDK
   configuration (also listed as *Web API Key* in the project settings).

## 2. Google Cloud project (Drive + OAuth client)

Use the Google Cloud project that Firebase created for you (project picker at the top of
<https://console.cloud.google.com>, usually named `blake-cloud` or `Blake Cloud`).

1. **APIs & Services > Library**: enable **Google Drive API**.
2. **APIs & Services > OAuth consent screen**:
   - User type **External**, app name (e.g. `Blake`), support email, developer email.
   - Scopes: `openid`, `email`, `profile` and `https://www.googleapis.com/auth/drive.appdata`.
     (`drive.appdata` is a non-sensitive scope: it only allows a hidden per-app folder
     and cannot read any other file in the user's Drive.)
   - While the app is in **Testing**, only accounts listed under *Audience > Test users*
     can sign in. To let any Google user sign in, publish the app (**Publish app**).
3. **APIs & Services > Credentials > Create credentials > OAuth client ID**:
   - Application type: **Desktop app** (this enables the `http://127.0.0.1:<random port>`
     loopback redirect Blake uses; do not pick "Web application").
   - Copy the **Client ID** and **Client secret**.
4. If Firebase reports an ID-token audience/client error on sign-in, open
   **Firebase Console > Authentication > Sign-in method > Google** and add the Desktop
   client ID to the whitelisted / allowed client IDs there (the exact label varies by
   console version; it may also be listed under *Web SDK configuration > Whichever client
   IDs*). Sign-in with the Desktop client normally works without this step.

## 3. `sync_config.json` (optional override)

`sync_config.json` is **not required**: the built-in configuration above is used when the
file is missing. It exists to override the built-in values, for example to use your own
Firebase / Google project (sections 1-2) or a local mock server for testing.

To override, create a file named `sync_config.json` **in Blake's data folder** (next to
`settings.txt`, normally `%LOCALAPPDATA%\LiteBrowser\sync_config.json`) and restart Blake:

```json
{
  "firebaseApiKey": "AIza...your Web API key...",
  "googleClientId": "1234567890-abc.apps.googleusercontent.com",
  "googleClientSecret": "GOCSPX-..."
}
```

Any non-empty key in the file replaces the built-in value; keys left out keep the
built-in default, so a partial file is fine. A file that is not valid JSON is reported as
an error ("Cloud sync isn't set up yet ...") instead of being ignored - fix or delete it.
Then open **Settings > Profiles > Blake Cloud Service account** and click **Sign in**.

Notes:

- `sync_config.json` is read locally only and is never synced or uploaded. Keep it out of
  version control and do not share it. If you use the built-in Blake Cloud Service
  identity you do not need this file at all.
- Firebase tokens (and the account encryption key, when signed in) are stored in
  `sync_state.json` in the same folder, sealed with Windows DPAPI for the current Windows
  user. `sync_meta.json` (record store, outbox, applied file ids) and `sync_log.txt`
  (rolling sync log) sit next to it; neither contains the encryption key or any password.
- On the cloud side everything lives in hidden files in the user's Drive `appDataFolder`:
  `blake-key.json` (the wrapped account key) and the encrypted record files `chg_*.enc` /
  `snap_*.enc` described above (plus a leftover `blake-sync.json` until it is migrated).
  Nothing appears in the normal Drive UI.

## Optional keys (mainly for testing)

These optional keys in `sync_config.json` override endpoints so the whole flow can be
exercised against a local mock server:

| Key | Default |
| --- | --- |
| `authEndpoint` | `https://accounts.google.com/o/oauth2/v2/auth` |
| `tokenEndpoint` | `https://oauth2.googleapis.com/token` |
| `revokeEndpoint` | `https://oauth2.googleapis.com/revoke` |
| `identityToolkitBase` | `https://identitytoolkit.googleapis.com` |
| `secureTokenBase` | `https://securetoken.googleapis.com` |
| `driveApiBase` | `https://www.googleapis.com` |
| `driveUploadBase` | `https://www.googleapis.com` |
| `simulateBrowser` | `false` (test only: fetch the auth redirect without opening a real browser) |

## Troubleshooting

- **"Cloud sync is not set up yet"** - normally this cannot happen because the built-in
  configuration is always present. It means a `sync_config.json` in the data folder is not
  valid JSON (the message then also says "sync_config.json is not valid JSON") or, in a
  custom build compiled without built-in credentials, that a key is missing. Fix or delete
  the file and restart Blake.
- **"Google sign-in failed: access_denied"** - the Google account is not allowed by the
  OAuth consent screen (add it as a test user or publish the app).
- **"Google did not return a refresh token"** - remove Blake's access at
  <https://myaccount.google.com/permissions> and sign in again (Blake asks for offline
  access with `prompt=consent`, which normally always returns one).
- **"Google sign-in expired (invalid_grant)"** - access was revoked or the client secret
  changed; sign in again.
- **"Firebase sign-in failed: ..."** - check `firebaseApiKey` and that the Google provider
  is enabled in Firebase Authentication.
- **"The account key file (blake-key.json) is missing from your Google Drive app folder,
  so the encrypted cloud copy cannot be read."** - the folder already holds record files
  but the key file was deleted (or never finished uploading). Sync stops without uploading
  or deleting anything; sign in again on a device that still has the key so it re-creates
  `blake-key.json`, or remove the record files from the hidden app folder to start fresh
  (local data stays).
- **"The cloud copy is encrypted, but its key file (blake-key.json) was not found ..."** -
  the same situation for a leftover encrypted single-document copy; restore the key file
  or delete `blake-sync.json` to start fresh (local data stays).
- **"The encryption key file in Google Drive could not be opened with this account"** /
  **"has an unexpected format"** / **"is damaged"** - `blake-key.json` is corrupt, belongs
  to another account or was edited; the cloud copy and local data are left untouched.
- **"The cloud copy is encrypted with a different key ..."** / **"could not be decrypted
  with this account's key"** - a record file does not match the key in `blake-key.json`
  (tampered or replaced); sync stops, nothing is uploaded or deleted and the cloud copy
  stays as it is.
- **"The cloud copy has an unexpected format; local data was left untouched"** - a
  `chg_`/`snap_` file (or the legacy document) is not valid Blake sync data; sync stops
  without changing or deleting anything. Removing the bad file lets the next sync proceed.
- **"The cloud copy was written by a newer version of Blake (sync format N). Update Blake
  to sync again; nothing was changed or deleted."** - another device with a newer Blake
  wrote a record file this build cannot read; update Blake on this device.
- **"The cloud copy uses an encryption format this version of Blake cannot read"** - a
  Drive file was produced by a newer Blake or was corrupted; local data is left untouched.
- **"The cloud copy is protected with the older passphrase format ..."** - the account was
  encrypted by an earlier passphrase-based build on another device; update Blake on the
  device where that passphrase was set so it can convert the copy, or delete
  `blake-sync.json` in the hidden app folder to start fresh (local data stays).
- **Sync reports "Synced" but a change is missing** - check `sync_log.txt` in the data
  folder for the last syncs; a "sync failed" line quotes the exact error above.
