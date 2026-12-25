#pragma once
// Lightweight userscript extensions ("Lite Extensions"): Tampermonkey-style
// .user.js files dropped into <data>/extensions and injected into matching
// http(s) pages at document creation. No Chrome extension APIs - just userscripts.
#include <string>
#include <vector>

namespace lb {

struct UserScript {
    std::wstring file;   // file name inside extensions/
    std::wstring name;
    std::wstring version;
    std::wstring description;
    std::wstring run_at = L"document-start";
    std::vector<std::wstring> matches;
    std::vector<std::wstring> excludes;
    std::wstring code;
    bool enabled = true;
};

struct InjectionScript {
    std::wstring file;
    std::wstring code;
};

class ExtensionManager {
public:
    void Load(const std::wstring& data_dir);
    const std::vector<UserScript>& scripts() const { return scripts_; }
    const std::wstring& dir() const { return dir_; }

    // Returns the new enabled state; persists to <data>/extensions-state.txt.
    bool Toggle(const std::wstring& file, bool enabled);
    // One wrapper script per enabled extension, ready for
    // ICoreWebView2::AddScriptToExecuteOnDocumentCreated, tagged with the file.
    std::vector<InjectionScript> BuildInjectionScripts() const;

private:
    std::wstring dir_;
    std::wstring state_file_;
    std::vector<std::wstring> state_order_;   // file names in state file order
    std::vector<bool> state_values_;
    std::vector<UserScript> scripts_;

    void LoadState();
    void SaveState() const;
    void SeedDirectory() const;
    void RemoveLegacySample() const;
    bool FindState(const std::wstring& file, bool* enabled) const;
    void SetState(const std::wstring& file, bool enabled);
};

} // namespace lb
