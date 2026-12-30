#include "extensions.h"

#include "util.h"

#include <windows.h>

#include <algorithm>
#include <cwctype>

namespace lb {

namespace {

std::wstring TrimWs(const std::wstring& s) {
    size_t a = 0, b = s.size();
    while (a < b && iswspace(s[a])) ++a;
    while (b > a && iswspace(s[b - 1])) --b;
    return s.substr(a, b - a);
}

std::wstring Lower(const std::wstring& s) {
    return ToLowerAscii(s);
}

bool StartsWith(const std::wstring& s, const wchar_t* prefix) {
    size_t n = wcslen(prefix);
    return s.size() >= n && _wcsnicmp(s.c_str(), prefix, n) == 0;
}

std::wstring BaseName(const std::wstring& file) {
    std::wstring s = file;
    if (StartsWith(Lower(s), L".user.js")) return s.substr(0, s.size() - 8);
    size_t dot = s.rfind(L'.');
    if (dot != std::wstring::npos && dot > 0) s.resize(dot);
    return s;
}

std::wstring JsQuote(const std::wstring& s) {
    std::wstring o = L"\"";
    for (wchar_t c : s) {
        switch (c) {
            case L'"': o += L"\\\""; break;
            case L'\\': o += L"\\\\"; break;
            case L'\n': o += L"\\n"; break;
            case L'\r': o += L"\\r"; break;
            case L'\t': o += L"\\t"; break;
            case 0x2028: o += L"\\u2028"; break;
            case 0x2029: o += L"\\u2029"; break;
            default: o += c; break;
        }
    }
    o += L"\"";
    return o;
}

std::wstring JsArray(const std::vector<std::wstring>& items) {
    std::wstring out = L"[";
    for (size_t i = 0; i < items.size(); ++i) {
        if (i) out += L",";
        out += JsQuote(items[i]);
    }
    out += L"]";
    return out;
}

// Tries to pull metadata out of a userscript header block.
void ParseMeta(const std::wstring& text, UserScript* s) {
    std::wstring lower = Lower(text);
    size_t start = lower.find(L"==userscript==");
    if (start != std::wstring::npos) {
        start = lower.find(L'\n', start);
        if (start == std::wstring::npos) return;
        ++start;
    } else {
        start = lower.find(L"==liteextension==");
        if (start == std::wstring::npos) return;
        start = lower.find(L'\n', start);
        if (start == std::wstring::npos) return;
        ++start;
    }
    size_t end = lower.find(L"==/userscript==", start);
    if (end == std::wstring::npos) end = lower.find(L"==/liteextension==", start);
    if (end == std::wstring::npos) end = text.size();

    bool saw_meta = false;
    size_t pos = start;
    while (pos < end) {
        size_t nl = text.find(L'\n', pos);
        if (nl == std::wstring::npos || nl > end) nl = end;
        std::wstring line = TrimWs(text.substr(pos, nl - pos));
        pos = nl + 1;
        // Strip comment decorations: //, /*, *, */
        bool changed = true;
        while (changed) {
            changed = false;
            if (line.rfind(L"//", 0) == 0) { line = TrimWs(line.substr(2)); changed = true; }
            if (line.rfind(L"/*", 0) == 0) { line = TrimWs(line.substr(2)); changed = true; }
            if (line.rfind(L"*/", 0) == 0) { line = TrimWs(line.substr(2)); changed = true; }
            if (!line.empty() && line[0] == L'*' && (line.size() == 1 || line[1] == L' ' || line[1] == L'\t')) {
                line = TrimWs(line.substr(1));
                changed = true;
            }
        }
        if (line.empty() || line[0] != L'@') continue;
        size_t sp = line.find_first_of(L" \t");
        if (sp == std::wstring::npos) continue;
        std::wstring key = Lower(line.substr(1, sp - 1));
        std::wstring val = TrimWs(line.substr(sp + 1));
        if (val.empty()) continue;
        saw_meta = true;
        if (key == L"name") s->name = val;
        else if (key == L"version") s->version = val;
        else if (key == L"description") s->description = val;
        else if (key == L"match" || key == L"include") s->matches.push_back(val);
        else if (key == L"exclude") s->excludes.push_back(val);
        else if (key == L"run-at") {
            std::wstring v = Lower(val);
            if (v.find(L"document-end") != std::wstring::npos || v.find(L"document-idle") != std::wstring::npos) {
                s->run_at = L"document-end";
            } else {
                s->run_at = L"document-start";
            }
        } else if (key == L"enabled") {
            std::wstring v = Lower(val);
            if (v == L"false" || v == L"0" || v == L"no" || v == L"off") s->enabled = false;
            else s->enabled = true;
        }
    }
    (void)saw_meta;
    if (s->matches.empty()) s->matches.push_back(L"*://*/*");
}

bool WriteUtf8(const std::wstring& path, const std::string& data) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD wrote = 0;
    BOOL ok = WriteFile(h, data.data(), (DWORD)data.size(), &wrote, nullptr);
    CloseHandle(h);
    return ok && wrote == data.size();
}

const wchar_t* kExtPrologue = LR"JSEXT((function () {
  try {
    var u = String(location.href);
    if (!/^https?:\/\//i.test(u)) return;
    function m(p) {
      return new RegExp('^' + String(p).replace(/[.+?^${}()|[\]\\]/g, '\\$&').replace(/\*/g, '.*') + '$', 'i').test(u);
    }
    var inc = )JSEXT";

const wchar_t* kExtMidA = LR"JSEXT(;
    var exc = )JSEXT";

const wchar_t* kExtMidB = LR"JSEXT(;
    var ok = false;
    for (var i = 0; i < inc.length; i++) { if (m(inc[i])) { ok = true; break; } }
    if (!ok) return;
    for (var j = 0; j < exc.length; j++) { if (m(exc[j])) return; }
    var __lbRun = function () {
      try {
)JSEXT";

const wchar_t* kExtEndStart = LR"JSEXT(
      } catch (e) {
        try { console.error('[Blake extension error: )JSEXT";

const wchar_t* kExtMidEnd = LR"JSEXT(]', e); } catch (_) {}
      }
    };
)JSEXT";

const wchar_t* kExtTail = LR"JSEXT(
  } catch (e) {
    try { console.error('[Blake extension load error]', e); } catch (_) {}
  }
})();)JSEXT";

// Sample userscript written into every new profile by older builds. New builds
// no longer create it; RemoveLegacySample() deletes an untouched copy on load.
std::string LegacySampleScript() {
    return
        "// ==UserScript==\r\n"
        "// @name        Example: page badge\r\n"
        "// @version     1.0\r\n"
        "// @description Adds a tiny badge to pages (sample, disabled by default)\r\n"
        "// @match       *://*/*\r\n"
        "// @run-at      document-end\r\n"
        "// @enabled     false\r\n"
        "// ==/UserScript==\r\n"
        "(function () {\r\n"
        "  var el = document.createElement('div');\r\n"
        "  el.textContent = 'Lite extension active';\r\n"
        "  el.style.cssText = 'position:fixed;right:12px;bottom:12px;z-index:2147483646;padding:6px 10px;border-radius:9px;background:rgba(25,27,36,.86);color:#eef0f6;font:12px Segoe UI,system-ui,sans-serif;border:1px solid rgba(255,255,255,.14);pointer-events:none;box-shadow:0 8px 24px rgba(0,0,0,.35)';document.documentElement.appendChild(el);\r\n"
        "})();\r\n";
}

} // namespace

void ExtensionManager::SeedDirectory() const {
    const std::string readme =
        "Blake extensions (userscripts)\r\n"
        "==============================\r\n\r\n"
        "Drop .user.js files into this folder, then use Reload in the browser panel.\r\n"
        "Supported metadata (Tampermonkey-compatible):\r\n"
        "  // ==UserScript==\r\n"
        "  // @name         My script\r\n"
        "  // @version      1.0\r\n"
        "  // @description  What it does\r\n"
        "  // @match        https://example.com/*\r\n"
        "  // @exclude      https://example.com/private/*\r\n"
        "  // @run-at       document-start | document-end\r\n"
        "  // @enabled      true | false\r\n"
        "  // ==/UserScript==\r\n\r\n"
        "Rules:\r\n"
        "- Scripts run on http/https pages whose URL matches @match (wildcards * allowed).\r\n"
        "- Scripts without metadata run on all http/https pages at document-start.\r\n"
        "- No Chrome extension APIs: this is plain page JavaScript plus DOM access.\r\n"
        "- Toggle scripts in the browser panel; changes apply on the next page load.\r\n";
    WriteUtf8(dir_ + L"\\README.txt", readme);
}

void ExtensionManager::RemoveLegacySample() const {
    const std::wstring sample_file = dir_ + L"\\example.user.js";
    std::string raw;
    // Only an unmodified copy of the old sample is removed; a file the user edited stays.
    if (!ReadFileUtf8(sample_file, &raw) || raw != LegacySampleScript()) return;
    if (!DeleteFileW(sample_file.c_str())) return;
    std::string state;
    if (!ReadFileUtf8(state_file_, &state)) return;
    std::string kept;
    size_t pos = 0;
    while (pos < state.size()) {
        size_t nl = state.find('\n', pos);
        std::string line = state.substr(pos, nl == std::string::npos ? std::string::npos : nl - pos);
        pos = nl == std::string::npos ? state.size() : nl + 1;
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) line.pop_back();
        if (line.size() >= 2 && (line[0] == '0' || line[0] == '1') && (line[1] == '\t' || line[1] == ' ' || line[1] == '=')) {
            std::string file = line.substr(2);
            while (!file.empty() && (file.front() == ' ' || file.front() == '\t')) file.erase(file.begin());
            if (Lower(Utf8ToWide(file)) == L"example.user.js") continue;
        }
        if (!line.empty()) {
            kept += line;
            kept += "\r\n";
        }
    }
    WriteUtf8(state_file_, kept);
}

void ExtensionManager::LoadState() {
    state_order_.clear();
    state_values_.clear();
    std::string data;
    if (!ReadFileUtf8(state_file_, &data)) return;
    std::wstring text = Utf8ToWide(data);
    size_t pos = 0;
    while (pos < text.size()) {
        size_t nl = text.find(L'\n', pos);
        std::wstring line = text.substr(pos, nl == std::wstring::npos ? std::wstring::npos : nl - pos);
        pos = nl == std::wstring::npos ? text.size() : nl + 1;
        line = TrimWs(line);
        if (line.size() < 3) continue;
        wchar_t flag = line[0];
        if ((flag == L'0' || flag == L'1') && (line[1] == L'\t' || line[1] == L' ' || line[1] == L'=')) {
            std::wstring file = TrimWs(line.substr(2));
            if (file.empty()) continue;
            bool en = flag == L'1';
            bool found = false;
            for (size_t i = 0; i < state_order_.size(); ++i) {
                if (_wcsicmp(state_order_[i].c_str(), file.c_str()) == 0) { state_values_[i] = en; found = true; break; }
            }
            if (!found) { state_order_.push_back(file); state_values_.push_back(en); }
        }
    }
}

void ExtensionManager::SaveState() const {
    std::string out;
    for (size_t i = 0; i < state_order_.size(); ++i) {
        out += state_values_[i] ? "1\t" : "0\t";
        std::string f = WideToUtf8(state_order_[i]);
        out += f;
        out += "\r\n";
    }
    WriteUtf8(state_file_, out);
}

bool ExtensionManager::FindState(const std::wstring& file, bool* enabled) const {
    for (size_t i = 0; i < state_order_.size(); ++i) {
        if (_wcsicmp(state_order_[i].c_str(), file.c_str()) == 0) {
            if (enabled) *enabled = state_values_[i];
            return true;
        }
    }
    return false;
}

void ExtensionManager::SetState(const std::wstring& file, bool enabled) {
    for (size_t i = 0; i < state_order_.size(); ++i) {
        if (_wcsicmp(state_order_[i].c_str(), file.c_str()) == 0) { state_values_[i] = enabled; return; }
    }
    state_order_.push_back(file);
    state_values_.push_back(enabled);
}

void ExtensionManager::Load(const std::wstring& data_dir) {
    dir_ = data_dir + L"\\extensions";
    state_file_ = data_dir + L"\\extensions-state.txt";
    bool existed = GetFileAttributesW(dir_.c_str()) != INVALID_FILE_ATTRIBUTES;
    CreateDirectoryW(dir_.c_str(), nullptr);
    if (!existed) SeedDirectory();
    RemoveLegacySample();
    LoadState();
    scripts_.clear();

    WIN32_FIND_DATAW fd{};
    HANDLE h = FindFirstFileW((dir_ + L"\\*.js").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            std::wstring file = fd.cFileName;
            std::string raw;
            if (!ReadFileUtf8(dir_ + L"\\" + file, &raw)) continue;
            std::wstring code = Utf8ToWide(raw);
            if (!code.empty() && code[0] == 0xFEFF) code.erase(0, 1);
            UserScript s;
            s.file = file;
            s.code = code;
            s.name = BaseName(file);
            ParseMeta(code, &s);
            if (s.matches.empty()) s.matches.push_back(L"*://*/*");
            bool en = s.enabled;
            bool have = FindState(file, &en);
            (void)have;
            s.enabled = en;
            scripts_.push_back(std::move(s));
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    std::sort(scripts_.begin(), scripts_.end(), [](const UserScript& a, const UserScript& b) {
        return _wcsicmp(a.name.c_str(), b.name.c_str()) < 0;
    });
    // Persist the resolved state of everything we found so it is stable
    // across reloads and metadata edits.
    for (const auto& s : scripts_) SetState(s.file, s.enabled);
    SaveState();
}

bool ExtensionManager::Toggle(const std::wstring& file, bool enabled) {
    for (auto& s : scripts_) {
        if (s.file == file) {
            s.enabled = enabled;
            SetState(file, enabled);
            SaveState();
            return enabled;
        }
    }
    return false;
}

std::vector<InjectionScript> ExtensionManager::BuildInjectionScripts() const {
    std::vector<InjectionScript> out;
    for (const auto& s : scripts_) {
        if (!s.enabled) continue;
        std::wstring js;
        js += kExtPrologue;
        js += JsArray(s.matches);
        js += kExtMidA;
        js += JsArray(s.excludes);
        js += kExtMidB;
        js += s.code;
        js += L"\n";
        js += kExtEndStart;
        js += s.name;
        js += kExtMidEnd;
        if (s.run_at == L"document-end") {
            js += L"    if (document.readyState === 'loading') { document.addEventListener('DOMContentLoaded', __lbRun, { once: true }); } else { __lbRun(); }\n";
        } else {
            js += L"    __lbRun();\n";
        }
        js += L"    //# sourceURL=lite-extension/";
        js += s.file;
        js += L"\n";
        js += kExtTail;
        out.push_back({s.file, std::move(js)});
    }
    return out;
}

} // namespace lb
