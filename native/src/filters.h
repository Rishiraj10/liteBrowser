#pragma once

#include <string>
#include <vector>

class AdBlocker {
public:
    AdBlocker();

    // Loads built-in rules and, if it exists, extra rules from extra_file.
    // Rule syntax: "example.com" (block domain + subdomains),
    // "@@example.com" (allowlist), lines starting with # or ! are comments.
    void Load(const std::wstring& extra_file);

    bool IsBlocked(const std::wstring& url) const;

    bool enabled() const { return enabled_; }
    void set_enabled(bool e) { enabled_ = e; }

    size_t rule_count() const { return block_.size() + allow_.size(); }

private:
    void ParseRules(const std::wstring& text);
    static bool MatchesHost(const std::vector<std::wstring>& rules, const std::wstring& host);

    std::vector<std::wstring> block_;
    std::vector<std::wstring> allow_;
    bool enabled_ = true;
};
