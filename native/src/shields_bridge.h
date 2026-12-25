// shields_bridge.h - FFI wrapper over shieldscore.dll (Rust Shields core).
// Loads the Rust core at runtime and exposes a thin C++ API used by the WebView2 host.

#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include <memory>

// Mirrors the Rust repr(C) ShieldDecision (lib.rs). u16[1024] == wchar_t[1024] on Windows.
struct ShieldDecision {
    int kind;        // 0=Allow, 1=Block, 2=Redirect, 3=Rewrite
    int matched;
    int exception;
    int important;
    int is_third_party;
    int extra_len;   // UTF-16 code units in `extra`
    wchar_t extra[1024];
};

class ShieldsBridge {
public:
    ShieldsBridge();
    ~ShieldsBridge();

    bool load(const std::wstring& dll_path);
    bool is_loaded() const { return mod_ != nullptr; }

    // Initialize the core: data dir, bundled catalog JSON, bundled resources JSON.
    int init(const std::wstring& data_dir,
             const std::wstring& catalog_json,
             const std::wstring& resources_json);

    void set_state_callback(void(__cdecl *cb)(const wchar_t* json));

    int list_content(const std::wstring& uuid, const std::wstring& source_url,
                     const std::wstring& content);
    int list_set_enabled(const std::wstring& uuid, bool enabled);
    int add_custom_list(const std::wstring& name, const std::wstring& url);
    int remove_custom_list(const std::wstring& url);
    std::string custom_lists_get();
    std::string custom_scriptlets_get();
    int custom_scriptlets_set(const std::wstring& json);
    int update_lists();
    int set_custom_rules(const std::wstring& rules);
    int rebuild();

    std::string settings_get();                                  // JSON (UTF-8), caller owns
    int settings_set(const std::string& json_utf8);
    std::string resolve(const std::wstring& site);               // resolved settings JSON
    int set_site_setting(const std::wstring& site, const std::wstring& field,
                         const std::wstring& value);
    int reset_site(const std::wstring& site);
    int reset_all_sites();

    // Single per-request decision (called from WebResourceRequested hook).
    bool decide(const std::wstring& url, const std::wstring& source_url,
                const std::wstring& request_type, const std::wstring& method,
                const std::wstring& site, ShieldDecision& out);

    std::string cosmetic_json(const std::wstring& url, const std::wstring& site);
    std::wstring registrable_domain(const std::wstring& url); // eTLD+1 via PSL (Rust addr)
    std::string hidden_selectors(const std::string& classes_json,
                                 const std::string& ids_json,
                                 const std::string& exceptions_json);
    int cosmetic_active(const std::wstring& site);

    // Protection decisions (section 9)
    int scripts_blocked(const std::wstring& site);
    int https_upgrade_candidate(const std::wstring& host); // host analysis only (1=upgrade candidate)
    int analyze_host(const std::wstring& host);            // bitmask: 1=localhost,2=IP,4=single-label,8=.local
    int fingerprinting_active(const std::wstring& site);
    int forget_me(const std::wstring& site);
    int cookie_policy(const std::wstring& site);           // 0=BlockThirdParty,1=BlockAll,2=AllowAll
    int block_third_party_cookies(const std::wstring& site);
    int block_all_cookies(const std::wstring& site);

    // Settings pages data
    std::string lists_get();                               // catalog entries JSON
    std::string custom_rules_get();                        // custom rules text
    std::string sites_get();                               // site overrides JSON
    std::string log_get();                                 // blocked-request log JSON
    int set_global_setting(const std::wstring& field, const std::wstring& value);
    int reset_all_settings();
    std::string export_settings();
    int import_settings(const std::wstring& json);
    int delete_site(const std::wstring& site);
    int clear_log();

    int refresh_lists();   // background list/update tick -> rebuild + hot swap
    std::string last_error();

    void free_string(char* s) { if (fn_free_) fn_free_(s); }

private:
    HMODULE mod_ = nullptr;

    // Function pointers
    int(__cdecl *fn_init_)(const wchar_t*, const wchar_t*, const wchar_t*) = nullptr;
    void(__cdecl *fn_set_cb_)(void(__cdecl *)(const wchar_t*)) = nullptr;
    int(__cdecl *fn_list_content_)(const wchar_t*, const wchar_t*, const wchar_t*) = nullptr;
    int(__cdecl *fn_list_set_enabled_)(const wchar_t*, int) = nullptr;
    int(__cdecl *fn_add_custom_list_)(const wchar_t*, const wchar_t*) = nullptr;
    int(__cdecl *fn_remove_custom_list_)(const wchar_t*) = nullptr;
    const char*(__cdecl *fn_custom_lists_get_)(void) = nullptr;
    const char*(__cdecl *fn_custom_scriptlets_get_)(void) = nullptr;
    int(__cdecl *fn_custom_scriptlets_set_)(const wchar_t*) = nullptr;
    int(__cdecl *fn_update_lists_)(void) = nullptr;
    int(__cdecl *fn_set_custom_rules_)(const wchar_t*) = nullptr;
    int(__cdecl *fn_rebuild_)(void) = nullptr;
    const char*(__cdecl *fn_settings_get_)(void) = nullptr;
    int(__cdecl *fn_settings_set_)(const wchar_t*) = nullptr;
    const char*(__cdecl *fn_resolve_)(const wchar_t*) = nullptr;
    int(__cdecl *fn_set_site_setting_)(const wchar_t*, const wchar_t*, const wchar_t*) = nullptr;
    int(__cdecl *fn_reset_site_)(const wchar_t*) = nullptr;
    int(__cdecl *fn_reset_all_sites_)(void) = nullptr;
    int(__cdecl *fn_decide_)(const wchar_t*, const wchar_t*, const wchar_t*,
                             const wchar_t*, const wchar_t*, ShieldDecision*) = nullptr;
    const char*(__cdecl *fn_cosmetic_json_)(const wchar_t*, const wchar_t*) = nullptr;
    const char*(__cdecl *fn_hidden_selectors_)(const wchar_t*, const wchar_t*, const wchar_t*) = nullptr;
    int(__cdecl *fn_cosmetic_active_)(const wchar_t*) = nullptr;
    int(__cdecl *fn_scripts_blocked_)(const wchar_t*) = nullptr;
    int(__cdecl *fn_https_upgrade_candidate_)(const wchar_t*, int, int, int, int) = nullptr;
    int(__cdecl *fn_analyze_host_)(const wchar_t*) = nullptr;
    int(__cdecl *fn_fingerprinting_active_)(const wchar_t*) = nullptr;
    int(__cdecl *fn_forget_me_)(const wchar_t*) = nullptr;
    int(__cdecl *fn_cookie_policy_)(const wchar_t*) = nullptr;
    int(__cdecl *fn_block_third_party_cookies_)(const wchar_t*) = nullptr;
    int(__cdecl *fn_block_all_cookies_)(const wchar_t*) = nullptr;
    const char*(__cdecl *fn_lists_get_)(void) = nullptr;
    const char*(__cdecl *fn_custom_rules_get_)(void) = nullptr;
    const char*(__cdecl *fn_sites_get_)(void) = nullptr;
    const char*(__cdecl *fn_log_get_)(void) = nullptr;
    int(__cdecl *fn_set_global_setting_)(const wchar_t*, const wchar_t*) = nullptr;
    int(__cdecl *fn_reset_all_settings_)(void) = nullptr;
    const char*(__cdecl *fn_export_settings_)(void) = nullptr;
    int(__cdecl *fn_import_settings_)(const wchar_t*) = nullptr;
    int(__cdecl *fn_delete_site_)(const wchar_t*) = nullptr;
    int(__cdecl *fn_clear_log_)(void) = nullptr;
    int(__cdecl *fn_refresh_lists_)(void) = nullptr;
    const char*(__cdecl *fn_registrable_domain_str_)(const wchar_t*) = nullptr;
    const char*(__cdecl *fn_last_error_)(void) = nullptr;
    void(__cdecl *fn_free_)(char*) = nullptr;

    bool resolve_fn();
    static std::wstring utf8_to_wide(const std::string& s);
    static std::string wide_to_utf8(const std::wstring& s);
    std::string to_owned(const char* s); // copies a Rust-allocated CString
};
