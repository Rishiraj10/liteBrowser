// shields_bridge.cpp - FFI wrapper over shieldscore.dll (Rust Shields core).

#include "shields_bridge.h"
#include <windows.h>
#include <vector>
#include <cstring>

ShieldsBridge::ShieldsBridge() = default;
ShieldsBridge::~ShieldsBridge() {
    if (mod_) FreeLibrary(mod_);
}

bool ShieldsBridge::load(const std::wstring& dll_path) {
    mod_ = LoadLibraryW(dll_path.c_str());
    if (!mod_) return false;
    return resolve_fn();
}

bool ShieldsBridge::resolve_fn() {
    auto sym = [&](const char* name, void** out) -> bool {
        *out = reinterpret_cast<void*>(GetProcAddress(mod_, name));
        return *out != nullptr;
    };
    bool ok = true;
    ok &= sym("shields_init", (void**)&fn_init_);
    ok &= sym("shields_set_state_callback", (void**)&fn_set_cb_);
    ok &= sym("shields_list_content", (void**)&fn_list_content_);
    ok &= sym("shields_list_set_enabled", (void**)&fn_list_set_enabled_);
    ok &= sym("shields_add_custom_list", (void**)&fn_add_custom_list_);
    ok &= sym("shields_remove_custom_list", (void**)&fn_remove_custom_list_);
    ok &= sym("shields_custom_lists_get", (void**)&fn_custom_lists_get_);
    ok &= sym("shields_custom_scriptlets_get", (void**)&fn_custom_scriptlets_get_);
    ok &= sym("shields_custom_scriptlets_set", (void**)&fn_custom_scriptlets_set_);
    ok &= sym("shields_update_lists", (void**)&fn_update_lists_);
    ok &= sym("shields_set_custom_rules", (void**)&fn_set_custom_rules_);
    ok &= sym("shields_rebuild", (void**)&fn_rebuild_);
    ok &= sym("shields_settings_get", (void**)&fn_settings_get_);
    ok &= sym("shields_settings_set", (void**)&fn_settings_set_);
    ok &= sym("shields_resolve", (void**)&fn_resolve_);
    ok &= sym("shields_set_site_setting", (void**)&fn_set_site_setting_);
    ok &= sym("shields_reset_site", (void**)&fn_reset_site_);
    ok &= sym("shields_reset_all_sites", (void**)&fn_reset_all_sites_);
    ok &= sym("shields_decide", (void**)&fn_decide_);
    ok &= sym("shields_cosmetic_json", (void**)&fn_cosmetic_json_);
    ok &= sym("shields_hidden_selectors", (void**)&fn_hidden_selectors_);
    ok &= sym("shields_cosmetic_active", (void**)&fn_cosmetic_active_);
    ok &= sym("shields_scripts_blocked", (void**)&fn_scripts_blocked_);
    // Rust exports shields_https_upgrade(host,is_localhost,is_ip,is_single_label,is_local_domain);
    // the host needs only host analysis, so bind that symbol here. The old name
    // "shields_https_upgrade_candidate" does not exist in the DLL and made load() fail,
    // which silently disabled the entire Shields core (no engine, no blocking, dead UI).
    {
        FARPROC p = GetProcAddress(mod_, "shields_https_upgrade");
        if (!p) p = GetProcAddress(mod_, "shields_https_upgrade_candidate");
        fn_https_upgrade_candidate_ = reinterpret_cast<int(__cdecl *)(const wchar_t*, int, int, int, int)>(p);
        ok &= (p != nullptr);
    }
    ok &= sym("shields_analyze_host", (void**)&fn_analyze_host_);
    ok &= sym("shields_fingerprinting_active", (void**)&fn_fingerprinting_active_);
    ok &= sym("shields_forget_me", (void**)&fn_forget_me_);
    ok &= sym("shields_cookie_policy", (void**)&fn_cookie_policy_);
    ok &= sym("shields_block_third_party_cookies", (void**)&fn_block_third_party_cookies_);
    ok &= sym("shields_block_all_cookies", (void**)&fn_block_all_cookies_);
    ok &= sym("shields_lists_get", (void**)&fn_lists_get_);
    ok &= sym("shields_custom_rules_get", (void**)&fn_custom_rules_get_);
    ok &= sym("shields_sites_get", (void**)&fn_sites_get_);
    ok &= sym("shields_log_get", (void**)&fn_log_get_);
    ok &= sym("shields_set_global_setting", (void**)&fn_set_global_setting_);
    ok &= sym("shields_reset_all_settings", (void**)&fn_reset_all_settings_);
    ok &= sym("shields_export_settings", (void**)&fn_export_settings_);
    ok &= sym("shields_import_settings", (void**)&fn_import_settings_);
    ok &= sym("shields_delete_site", (void**)&fn_delete_site_);
    ok &= sym("shields_clear_log", (void**)&fn_clear_log_);
    ok &= sym("shields_refresh_lists", (void**)&fn_refresh_lists_);
    ok &= sym("shields_registrable_domain", (void**)&fn_registrable_domain_str_);
    ok &= sym("shields_last_error", (void**)&fn_last_error_);
    ok &= sym("shields_free", (void**)&fn_free_);
    return ok;
}

std::wstring ShieldsBridge::utf8_to_wide(const std::string& s) {
    if (s.empty()) return L"";
    int need = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring out(need, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &out[0], need);
    return out;
}

std::string ShieldsBridge::wide_to_utf8(const std::wstring& s) {
    if (s.empty()) return "";
    int need = WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0, nullptr, nullptr);
    std::string out(need, '\0');
    WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), &out[0], need, nullptr, nullptr);
    return out;
}

std::string ShieldsBridge::to_owned(const char* s) {
    if (!s) return std::string();
    std::string r(s);
    if (fn_free_) fn_free_((char*)s);
    return r;
}

int ShieldsBridge::init(const std::wstring& data_dir,
                        const std::wstring& catalog_json,
                        const std::wstring& resources_json) {
    if (!fn_init_) return -1;
    return fn_init_(data_dir.c_str(), catalog_json.c_str(), resources_json.c_str());
}

void ShieldsBridge::set_state_callback(void(__cdecl *cb)(const wchar_t* json)) {
    if (fn_set_cb_) fn_set_cb_(cb);
}

int ShieldsBridge::list_content(const std::wstring& uuid, const std::wstring& source_url,
                                const std::wstring& content) {
    if (!fn_list_content_) return -1;
    return fn_list_content_(uuid.c_str(), source_url.c_str(), content.c_str());
}

int ShieldsBridge::list_set_enabled(const std::wstring& uuid, bool enabled) {
    if (!fn_list_set_enabled_) return -1;
    return fn_list_set_enabled_(uuid.c_str(), enabled ? 1 : 0);
}

int ShieldsBridge::add_custom_list(const std::wstring& name, const std::wstring& url) {
    if (!fn_add_custom_list_) return -1;
    return fn_add_custom_list_(name.c_str(), url.c_str());
}

int ShieldsBridge::remove_custom_list(const std::wstring& url) {
    if (!fn_remove_custom_list_) return -1;
    return fn_remove_custom_list_(url.c_str());
}

std::string ShieldsBridge::custom_lists_get() {
    if (!fn_custom_lists_get_) return std::string();
    return to_owned(fn_custom_lists_get_());
}

std::string ShieldsBridge::custom_scriptlets_get() {
    if (!fn_custom_scriptlets_get_) return std::string();
    return to_owned(fn_custom_scriptlets_get_());
}

int ShieldsBridge::custom_scriptlets_set(const std::wstring& json) {
    if (!fn_custom_scriptlets_set_) return -1;
    return fn_custom_scriptlets_set_(json.c_str());
}

int ShieldsBridge::update_lists() {
    if (!fn_update_lists_) return -1;
    return fn_update_lists_();
}

int ShieldsBridge::set_custom_rules(const std::wstring& rules) {
    if (!fn_set_custom_rules_) return -1;
    return fn_set_custom_rules_(rules.c_str());
}

int ShieldsBridge::rebuild() {
    if (!fn_rebuild_) return -1;
    return fn_rebuild_();
}

std::string ShieldsBridge::settings_get() {
    if (!fn_settings_get_) return std::string();
    return to_owned(fn_settings_get_());
}

int ShieldsBridge::settings_set(const std::string& json_utf8) {
    if (!fn_settings_set_) return -1;
    return fn_settings_set_(utf8_to_wide(json_utf8).c_str());
}

std::string ShieldsBridge::resolve(const std::wstring& site) {
    if (!fn_resolve_) return std::string();
    return to_owned(fn_resolve_(site.c_str()));
}

int ShieldsBridge::set_site_setting(const std::wstring& site, const std::wstring& field,
                                    const std::wstring& value) {
    if (!fn_set_site_setting_) return -1;
    return fn_set_site_setting_(site.c_str(), field.c_str(), value.c_str());
}

int ShieldsBridge::reset_site(const std::wstring& site) {
    if (!fn_reset_site_) return -1;
    return fn_reset_site_(site.c_str());
}

int ShieldsBridge::reset_all_sites() {
    if (!fn_reset_all_sites_) return -1;
    return fn_reset_all_sites_();
}

bool ShieldsBridge::decide(const std::wstring& url, const std::wstring& source_url,
                           const std::wstring& request_type, const std::wstring& method,
                           const std::wstring& site, ShieldDecision& out) {
    if (!fn_decide_) return false;
    int rc = fn_decide_(url.c_str(), source_url.c_str(), request_type.c_str(),
                        method.c_str(), site.c_str(), &out);
    return rc == 0;
}

std::string ShieldsBridge::cosmetic_json(const std::wstring& url, const std::wstring& site) {
    if (!fn_cosmetic_json_) return std::string();
    return to_owned(fn_cosmetic_json_(url.c_str(), site.c_str()));
}

std::string ShieldsBridge::hidden_selectors(const std::string& classes_json,
                                            const std::string& ids_json,
                                            const std::string& exceptions_json) {
    if (!fn_hidden_selectors_) return std::string();
    return to_owned(fn_hidden_selectors_(utf8_to_wide(classes_json).c_str(),
                                         utf8_to_wide(ids_json).c_str(),
                                         utf8_to_wide(exceptions_json).c_str()));
}

int ShieldsBridge::cosmetic_active(const std::wstring& site) {
    if (!fn_cosmetic_active_) return 0;
    return fn_cosmetic_active_(site.c_str());
}

int ShieldsBridge::scripts_blocked(const std::wstring& site) {
    if (!fn_scripts_blocked_) return 0;
    return fn_scripts_blocked_(site.c_str());
}

int ShieldsBridge::analyze_host(const std::wstring& host) {
    if (!fn_analyze_host_) return 0;
    return fn_analyze_host_(host.c_str());
}

int ShieldsBridge::https_upgrade_candidate(const std::wstring& host) {
    if (!fn_https_upgrade_candidate_) return 0;
    int flags = analyze_host(host);
    return fn_https_upgrade_candidate_(host.c_str(),
                                       (flags & 1) ? 1 : 0, (flags & 2) ? 1 : 0,
                                       (flags & 4) ? 1 : 0, (flags & 8) ? 1 : 0);
}

int ShieldsBridge::fingerprinting_active(const std::wstring& site) {
    if (!fn_fingerprinting_active_) return 0;
    return fn_fingerprinting_active_(site.c_str());
}

int ShieldsBridge::forget_me(const std::wstring& site) {
    if (!fn_forget_me_) return 0;
    return fn_forget_me_(site.c_str());
}

int ShieldsBridge::cookie_policy(const std::wstring& site) {
    if (!fn_cookie_policy_) return 0;
    return fn_cookie_policy_(site.c_str());
}

int ShieldsBridge::block_third_party_cookies(const std::wstring& site) {
    if (!fn_block_third_party_cookies_) return 0;
    return fn_block_third_party_cookies_(site.c_str());
}

int ShieldsBridge::block_all_cookies(const std::wstring& site) {
    if (!fn_block_all_cookies_) return 0;
    return fn_block_all_cookies_(site.c_str());
}

std::string ShieldsBridge::lists_get() {
    if (!fn_lists_get_) return std::string();
    return to_owned(fn_lists_get_());
}

std::string ShieldsBridge::custom_rules_get() {
    if (!fn_custom_rules_get_) return std::string();
    return to_owned(fn_custom_rules_get_());
}

std::string ShieldsBridge::sites_get() {
    if (!fn_sites_get_) return std::string();
    return to_owned(fn_sites_get_());
}

std::string ShieldsBridge::log_get() {
    if (!fn_log_get_) return std::string();
    return to_owned(fn_log_get_());
}

int ShieldsBridge::set_global_setting(const std::wstring& field, const std::wstring& value) {
    if (!fn_set_global_setting_) return -1;
    return fn_set_global_setting_(field.c_str(), value.c_str());
}

int ShieldsBridge::reset_all_settings() {
    if (!fn_reset_all_settings_) return -1;
    return fn_reset_all_settings_();
}

std::string ShieldsBridge::export_settings() {
    if (!fn_export_settings_) return std::string();
    return to_owned(fn_export_settings_());
}

int ShieldsBridge::import_settings(const std::wstring& json) {
    if (!fn_import_settings_) return -1;
    return fn_import_settings_(json.c_str());
}

int ShieldsBridge::delete_site(const std::wstring& site) {
    if (!fn_delete_site_) return -1;
    return fn_delete_site_(site.c_str());
}

int ShieldsBridge::clear_log() {
    if (!fn_clear_log_) return -1;
    return fn_clear_log_();
}

std::wstring ShieldsBridge::registrable_domain(const std::wstring& url) {
    if (!fn_registrable_domain_str_) return std::wstring();
    return utf8_to_wide(to_owned(fn_registrable_domain_str_(url.c_str())));
}

int ShieldsBridge::refresh_lists() {
    if (!fn_refresh_lists_) return -1;
    return fn_refresh_lists_();
}

std::string ShieldsBridge::last_error() {
    if (!fn_last_error_) return std::string();
    return to_owned(fn_last_error_());
}
