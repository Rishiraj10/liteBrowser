#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <string>
#include <vector>

namespace lb {

struct SearchEngine {
    std::wstring id;
    std::wstring name;
    std::wstring search_prefix; // full URL prefix ending in "?q=" or "&q=" style
    std::wstring form_action;   // start page form action
};

struct LinkItem {
    std::wstring title;
    std::wstring url;
};

const std::vector<SearchEngine>& SearchEngines();
const SearchEngine& FindSearchEngine(const std::wstring& id);

std::wstring Utf8ToWide(const std::string& s);
std::string WideToUtf8(const std::wstring& s);
std::wstring Trim(const std::wstring& s);
std::wstring ToLowerAscii(std::wstring s);
bool IEquals(const std::wstring& a, const std::wstring& b);
bool StartsWithI(const std::wstring& s, const std::wstring& prefix);
bool EndsWithI(const std::wstring& s, const std::wstring& suffix);

std::string HtmlEscape(const std::wstring& text);
std::wstring UrlEncode(const std::wstring& text);
std::wstring ExtractHost(const std::wstring& url);
std::wstring HostLabel(const std::wstring& url);
bool IsHttpUrl(const std::wstring& url);
bool IsWebUrl(const std::wstring& url);
bool IsNavigableUrl(const std::wstring& url);
std::wstring SchemeOf(const std::wstring& url);
std::wstring FileUrlFromPath(const std::wstring& path);

// Turns address-bar input into a URL. Returns empty string to mean "home".
std::wstring NormalizeInput(const std::wstring& input, const SearchEngine& engine);
std::wstring SearchUrl(const SearchEngine& engine, const std::wstring& query);

bool ReadFileUtf8(const std::wstring& path, std::string* out);
bool WriteFileUtf8Atomic(const std::wstring& path, const std::string& data);
bool FileExists(const std::wstring& path);

std::wstring AppDataDir();
std::wstring ExeDir();
std::wstring JoinPath(const std::wstring& a, const std::wstring& b);

std::wstring FormatMb(size_t bytes); // "12.4"
std::wstring TruncateText(const std::wstring& s, size_t max_chars);
std::wstring EscapeMenuLabel(const std::wstring& s);
std::wstring SanitizeLine(const std::wstring& s);

std::wstring FormatCount(unsigned long long n);

// Memory counters for the current process.
size_t PrivateWorkingSetBytes(); // "Working Set - Private" (Task Manager style)
size_t PrivateCommitBytes();     // private committed bytes
size_t WorkingSetBytes();

} // namespace lb
