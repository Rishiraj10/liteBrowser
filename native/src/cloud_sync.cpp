#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <winhttp.h>
#include <bcrypt.h>
#include <wincrypt.h>
#include <shellapi.h>

#include "cloud_sync.h"
#include "util.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#ifndef BCRYPT_SUCCESS
#define BCRYPT_SUCCESS(Status) (((NTSTATUS)(Status)) >= 0)
#endif

namespace cloud {
namespace {

// ---------------------------------------------------------------------------
// Minimal JSON (parse + write). Objects keep insertion order; numbers are integers.
// ---------------------------------------------------------------------------
namespace js {

struct Value {
    enum Type { Null, Bool, Num, Str, Arr, Obj };
    Type type = Null;
    bool b = false;
    long long n = 0;
    std::string s;
    std::vector<Value> arr;
    std::vector<std::pair<std::string, Value>> obj;
};

Value MakeNull() { return Value(); }
Value MakeBool(bool v) { Value x; x.type = Value::Bool; x.b = v; return x; }
Value MakeNum(long long v) { Value x; x.type = Value::Num; x.n = v; return x; }
Value MakeStr(const std::string& v) { Value x; x.type = Value::Str; x.s = v; return x; }
Value MakeArr() { Value x; x.type = Value::Arr; return x; }
Value MakeObj() { Value x; x.type = Value::Obj; return x; }

const Value* Member(const Value& v, const std::string& k) {
    if (v.type != Value::Obj) return nullptr;
    for (const auto& p : v.obj) if (p.first == k) return &p.second;
    return nullptr;
}

void Set(Value& v, const std::string& k, Value val) {
    if (v.type != Value::Obj) v = MakeObj();
    for (auto& p : v.obj) {
        if (p.first == k) { p.second = std::move(val); return; }
    }
    v.obj.emplace_back(k, std::move(val));
}

std::string Str(const Value& v, const std::string& k, const std::string& def = std::string()) {
    const Value* m = Member(v, k);
    return (m && m->type == Value::Str) ? m->s : def;
}

long long Num(const Value& v, const std::string& k, long long def = 0) {
    const Value* m = Member(v, k);
    return (m && m->type == Value::Num) ? m->n : def;
}

bool Bool(const Value& v, const std::string& k, bool def = false) {
    const Value* m = Member(v, k);
    return (m && m->type == Value::Bool) ? m->b : def;
}

class Parser {
public:
    explicit Parser(const std::string& t) : t_(t) {}
    bool ParseRoot(Value* out) {
        SkipWs();
        if (!ParseVal(out, 0)) return false;
        SkipWs();
        return i_ == t_.size();
    }
private:
    const std::string& t_;
    size_t i_ = 0;

    void SkipWs() {
        while (i_ < t_.size() && (t_[i_] == ' ' || t_[i_] == '\t' || t_[i_] == '\n' || t_[i_] == '\r')) ++i_;
    }
    static int HexVal(char c) {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    }
    static void AppendUtf8(std::string* out, unsigned cp) {
        if (cp <= 0x7F) {
            out->push_back((char)cp);
        } else if (cp <= 0x7FF) {
            out->push_back((char)(0xC0 | (cp >> 6)));
            out->push_back((char)(0x80 | (cp & 0x3F)));
        } else if (cp <= 0xFFFF) {
            out->push_back((char)(0xE0 | (cp >> 12)));
            out->push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
            out->push_back((char)(0x80 | (cp & 0x3F)));
        } else {
            out->push_back((char)(0xF0 | (cp >> 18)));
            out->push_back((char)(0x80 | ((cp >> 12) & 0x3F)));
            out->push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
            out->push_back((char)(0x80 | (cp & 0x3F)));
        }
    }
    bool ParseHex4(unsigned* out) {
        if (i_ + 4 > t_.size()) return false;
        unsigned v = 0;
        for (int k = 0; k < 4; ++k) {
            int h = HexVal(t_[i_ + k]);
            if (h < 0) return false;
            v = (v << 4) | (unsigned)h;
        }
        i_ += 4;
        *out = v;
        return true;
    }
    bool ParseStr(std::string* out) {
        if (i_ >= t_.size() || t_[i_] != '"') return false;
        ++i_;
        out->clear();
        while (i_ < t_.size()) {
            unsigned char c = (unsigned char)t_[i_++];
            if (c == '"') return true;
            if (c != '\\') {
                if (c < 0x20) return false;
                out->push_back((char)c);
                continue;
            }
            if (i_ >= t_.size()) return false;
            char e = t_[i_++];
            switch (e) {
                case '"': out->push_back('"'); break;
                case '\\': out->push_back('\\'); break;
                case '/': out->push_back('/'); break;
                case 'b': out->push_back('\b'); break;
                case 'f': out->push_back('\f'); break;
                case 'n': out->push_back('\n'); break;
                case 'r': out->push_back('\r'); break;
                case 't': out->push_back('\t'); break;
                case 'u': {
                    unsigned cp = 0;
                    if (!ParseHex4(&cp)) return false;
                    if (cp >= 0xD800 && cp <= 0xDBFF) {
                        if (i_ + 2 <= t_.size() && t_[i_] == '\\' && t_[i_ + 1] == 'u') {
                            i_ += 2;
                            unsigned lo = 0;
                            if (!ParseHex4(&lo) || lo < 0xDC00 || lo > 0xDFFF) return false;
                            cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                        } else {
                            cp = 0xFFFD;
                        }
                    } else if (cp >= 0xDC00 && cp <= 0xDFFF) {
                        cp = 0xFFFD;
                    }
                    AppendUtf8(out, cp);
                    break;
                }
                default: return false;
            }
        }
        return false;
    }
    bool ParseVal(Value* out, int depth) {
        if (depth > 64 || i_ >= t_.size()) return false;
        char c = t_[i_];
        if (c == '{') {
            ++i_;
            *out = MakeObj();
            SkipWs();
            if (i_ < t_.size() && t_[i_] == '}') { ++i_; return true; }
            while (true) {
                SkipWs();
                std::string key;
                if (!ParseStr(&key)) return false;
                SkipWs();
                if (i_ >= t_.size() || t_[i_] != ':') return false;
                ++i_;
                SkipWs();
                Value child;
                if (!ParseVal(&child, depth + 1)) return false;
                Set(*out, key, std::move(child));
                SkipWs();
                if (i_ >= t_.size()) return false;
                if (t_[i_] == ',') { ++i_; continue; }
                if (t_[i_] == '}') { ++i_; return true; }
                return false;
            }
        }
        if (c == '[') {
            ++i_;
            *out = MakeArr();
            SkipWs();
            if (i_ < t_.size() && t_[i_] == ']') { ++i_; return true; }
            while (true) {
                SkipWs();
                Value child;
                if (!ParseVal(&child, depth + 1)) return false;
                out->arr.push_back(std::move(child));
                SkipWs();
                if (i_ >= t_.size()) return false;
                if (t_[i_] == ',') { ++i_; continue; }
                if (t_[i_] == ']') { ++i_; return true; }
                return false;
            }
        }
        if (c == '"') {
            std::string s;
            if (!ParseStr(&s)) return false;
            *out = MakeStr(s);
            return true;
        }
        if (t_.compare(i_, 4, "true") == 0) { i_ += 4; *out = MakeBool(true); return true; }
        if (t_.compare(i_, 5, "false") == 0) { i_ += 5; *out = MakeBool(false); return true; }
        if (t_.compare(i_, 4, "null") == 0) { i_ += 4; *out = MakeNull(); return true; }
        if (c == '-' || (c >= '0' && c <= '9')) {
            size_t start = i_;
            if (t_[i_] == '-') ++i_;
            if (i_ >= t_.size() || !(t_[i_] >= '0' && t_[i_] <= '9')) return false;
            while (i_ < t_.size() && t_[i_] >= '0' && t_[i_] <= '9') ++i_;
            std::string intpart = t_.substr(start, i_ - start);
            // Skip a fractional / exponent part (not needed by this app, but valid JSON).
            if (i_ < t_.size() && t_[i_] == '.') {
                ++i_;
                while (i_ < t_.size() && t_[i_] >= '0' && t_[i_] <= '9') ++i_;
            }
            if (i_ < t_.size() && (t_[i_] == 'e' || t_[i_] == 'E')) {
                ++i_;
                if (i_ < t_.size() && (t_[i_] == '+' || t_[i_] == '-')) ++i_;
                while (i_ < t_.size() && t_[i_] >= '0' && t_[i_] <= '9') ++i_;
            }
            *out = MakeNum(strtoll(intpart.c_str(), nullptr, 10));
            return true;
        }
        return false;
    }
};

bool Parse(const std::string& text, Value* out) {
    Parser p(text);
    return p.ParseRoot(out);
}

void DumpStr(const std::string& s, std::string* out) {
    out->push_back('"');
    for (unsigned char c : s) {
        switch (c) {
            case '"': *out += "\\\""; break;
            case '\\': *out += "\\\\"; break;
            case '\b': *out += "\\b"; break;
            case '\f': *out += "\\f"; break;
            case '\n': *out += "\\n"; break;
            case '\r': *out += "\\r"; break;
            case '\t': *out += "\\t"; break;
            default:
                if (c < 0x20) {
                    char buf[8];
                    snprintf(buf, sizeof(buf), "\\u%04x", (unsigned)c);
                    *out += buf;
                } else {
                    out->push_back((char)c);
                }
        }
    }
    out->push_back('"');
}

void DumpVal(const Value& v, std::string* out) {
    switch (v.type) {
        case Value::Null: *out += "null"; break;
        case Value::Bool: *out += v.b ? "true" : "false"; break;
        case Value::Num: *out += std::to_string(v.n); break;
        case Value::Str: DumpStr(v.s, out); break;
        case Value::Arr:
            out->push_back('[');
            for (size_t i = 0; i < v.arr.size(); ++i) {
                if (i) out->push_back(',');
                DumpVal(v.arr[i], out);
            }
            out->push_back(']');
            break;
        case Value::Obj:
            out->push_back('{');
            for (size_t i = 0; i < v.obj.size(); ++i) {
                if (i) out->push_back(',');
                DumpStr(v.obj[i].first, out);
                out->push_back(':');
                DumpVal(v.obj[i].second, out);
            }
            out->push_back('}');
            break;
    }
}

std::string Dump(const Value& v) {
    std::string out;
    out.reserve(256);
    DumpVal(v, &out);
    return out;
}

} // namespace js

// ---------------------------------------------------------------------------
// Strings, base64, URL encoding
// ---------------------------------------------------------------------------
std::string TrimA(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) ++a;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) --b;
    return s.substr(a, b - a);
}

std::string LowerA(std::string s) {
    for (char& c : s) if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
    return s;
}

std::string UrlEnc(const std::string& s) {
    static const char* hex = "0123456789ABCDEF";
    std::string out;
    out.reserve(s.size() + 16);
    for (unsigned char c : s) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
            c == '-' || c == '_' || c == '.' || c == '~') {
            out.push_back((char)c);
        } else {
            out.push_back('%');
            out.push_back(hex[(c >> 4) & 0xF]);
            out.push_back(hex[c & 0xF]);
        }
    }
    return out;
}

int HexDigit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

std::string UrlDec(const std::string& s, bool plusSpace) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c == '+' && plusSpace) {
            out.push_back(' ');
        } else if (c == '%' && i + 2 < s.size()) {
            int a = HexDigit(s[i + 1]), b = HexDigit(s[i + 2]);
            if (a >= 0 && b >= 0) {
                out.push_back((char)((a << 4) | b));
                i += 2;
            } else {
                out.push_back(c);
            }
        } else {
            out.push_back(c);
        }
    }
    return out;
}

std::string FormBody(const std::vector<std::pair<std::string, std::string>>& fields) {
    std::string out;
    for (size_t i = 0; i < fields.size(); ++i) {
        if (i) out.push_back('&');
        out += UrlEnc(fields[i].first) + "=" + UrlEnc(fields[i].second);
    }
    return out;
}

std::string B64Raw(const unsigned char* data, size_t n) {
    static const char* tab = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    out.reserve(((n + 2) / 3) * 4);
    size_t i = 0;
    while (i + 3 <= n) {
        unsigned v = ((unsigned)data[i] << 16) | ((unsigned)data[i + 1] << 8) | (unsigned)data[i + 2];
        out.push_back(tab[(v >> 18) & 63]);
        out.push_back(tab[(v >> 12) & 63]);
        out.push_back(tab[(v >> 6) & 63]);
        out.push_back(tab[v & 63]);
        i += 3;
    }
    if (i < n) {
        unsigned v = (unsigned)data[i] << 16;
        if (i + 1 < n) v |= (unsigned)data[i + 1] << 8;
        out.push_back(tab[(v >> 18) & 63]);
        out.push_back(tab[(v >> 12) & 63]);
        out.push_back(i + 1 < n ? tab[(v >> 6) & 63] : '=');
        out.push_back('=');
    }
    return out;
}

std::string B64Url(const std::string& raw) {
    std::string s = B64Raw(reinterpret_cast<const unsigned char*>(raw.data()), raw.size());
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        if (c == '+') out.push_back('-');
        else if (c == '/') out.push_back('_');
        else if (c != '=') out.push_back(c);
    }
    return out;
}

bool B64Decode(const std::string& in, std::string* out) {
    out->clear();
    int val = 0, bits = -8;
    for (char c : in) {
        int d = -1;
        if (c >= 'A' && c <= 'Z') d = c - 'A';
        else if (c >= 'a' && c <= 'z') d = c - 'a' + 26;
        else if (c >= '0' && c <= '9') d = c - '0' + 52;
        else if (c == '+') d = 62;
        else if (c == '/') d = 63;
        else if (c == '=' || c == '\r' || c == '\n' || c == ' ') continue;
        else return false;
        val = (val << 6) | d;
        bits += 6;
        if (bits >= 0) {
            out->push_back((char)((val >> bits) & 0xFF));
            bits -= 8;
        }
    }
    return true;
}

bool B64UrlDecode(const std::string& in, std::string* out) {
    std::string s;
    s.reserve(in.size() + 4);
    for (char c : in) {
        if (c == '-') s.push_back('+');
        else if (c == '_') s.push_back('/');
        else s.push_back(c);
    }
    while (s.size() % 4) s.push_back('=');
    return B64Decode(s, out);
}

// ---------------------------------------------------------------------------
// Crypto: SHA-256, random bytes, DPAPI token sealing
// ---------------------------------------------------------------------------
bool Sha256(const std::string& data, std::string* out) {
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    DWORD objLen = 0, got = 0;
    unsigned char digest[32] = {};
    bool ok = BCRYPT_SUCCESS(BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0));
    if (ok) ok = BCRYPT_SUCCESS(BCryptGetProperty(alg, BCRYPT_OBJECT_LENGTH, reinterpret_cast<PUCHAR>(&objLen), sizeof(objLen), &got, 0));
    std::vector<unsigned char> obj(objLen ? objLen : 1);
    if (ok) ok = BCRYPT_SUCCESS(BCryptCreateHash(alg, &hash, obj.data(), objLen, nullptr, 0, 0));
    if (ok) ok = BCRYPT_SUCCESS(BCryptHashData(hash, reinterpret_cast<PUCHAR>(const_cast<char*>(data.data())), (ULONG)data.size(), 0));
    if (ok) ok = BCRYPT_SUCCESS(BCryptFinishHash(hash, digest, sizeof(digest), 0));
    if (hash) BCryptDestroyHash(hash);
    if (alg) BCryptCloseAlgorithmProvider(alg, 0);
    if (ok) out->assign(reinterpret_cast<const char*>(digest), sizeof(digest));
    return ok;
}

std::string RandomB64Url(size_t nbytes) {
    std::vector<unsigned char> buf(nbytes);
    if (!BCRYPT_SUCCESS(BCryptGenRandom(nullptr, buf.data(), (ULONG)buf.size(), BCRYPT_USE_SYSTEM_PREFERRED_RNG))) return std::string();
    return B64Url(std::string(reinterpret_cast<const char*>(buf.data()), buf.size()));
}

std::string SealSecret(const std::string& plain) {
    if (plain.empty()) return std::string();
    DATA_BLOB in{};
    in.pbData = reinterpret_cast<BYTE*>(const_cast<char*>(plain.data()));
    in.cbData = (DWORD)plain.size();
    DATA_BLOB out{};
    if (!CryptProtectData(&in, L"Blake Cloud Service token", nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out)) return plain;
    std::string enc = "dpapi:" + B64Raw(out.pbData, out.cbData);
    LocalFree(out.pbData);
    return enc;
}

std::string UnsealSecret(const std::string& stored) {
    if (stored.rfind("dpapi:", 0) != 0) return stored;
    std::string raw;
    if (!B64Decode(stored.substr(6), &raw) || raw.empty()) return std::string();
    DATA_BLOB in{};
    in.pbData = reinterpret_cast<BYTE*>(const_cast<char*>(raw.data()));
    in.cbData = (DWORD)raw.size();
    DATA_BLOB out{};
    if (!CryptUnprotectData(&in, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out)) return std::string();
    std::string s(reinterpret_cast<const char*>(out.pbData), out.cbData);
    LocalFree(out.pbData);
    return s;
}

// ---------------------------------------------------------------------------
// Encryption for the Drive copy. The cloud copy is always encrypted with AES-256-GCM using a
// random 256-bit account key that is generated on the first device and then stored, wrapped,
// in the same hidden Google Drive app folder (blake-key.json). Every device that signs in to
// the Google account fetches and unwraps that key on its own, so no passphrase is ever asked.
// Each upload uses a fresh random nonce. Envelope stored in blake-sync.json:
//   {"format":"blake-e2e","v":2,"alg":"aes-256-gcm","kid":b64url,"nonce":b64url,"data":b64url(ct||tag)}
// Key file stored in blake-key.json:
//   {"format":"blake-account-key","v":1,"kdf":"pbkdf2-sha256","iter":N,"salt":b64url,"nonce":b64url,"data":b64url(ct||tag)}
// ---------------------------------------------------------------------------
const char kE2eFormat[] = "blake-e2e";
const long long kE2eV2 = 2;
const size_t kE2eNonceBytes = 12;
const size_t kE2eTagBytes = 16;
// Older passphrase envelopes (v1) are only read to convert an account set up with an older build.
const long long kE2eIterations = 100000;
const long long kE2eMinIterations = 10000;
const long long kE2eMaxIterations = 2000000;
const size_t kE2eSaltBytes = 16;

const char kKeyFileFormat[] = "blake-account-key";
const size_t kKeyBytes = 32;
const size_t kKeyIdBytes = 8;
const size_t kKeySaltBytes = 16;
const long long kKeyIterations = 100000;
const long long kKeyMinIterations = 10000;
const long long kKeyMaxIterations = 2000000;

bool RandomBytes(unsigned char* buf, size_t n) {
    return BCRYPT_SUCCESS(BCryptGenRandom(nullptr, buf, (ULONG)n, BCRYPT_USE_SYSTEM_PREFERRED_RNG));
}

bool Pbkdf2Sha256(const std::string& passphrase, const unsigned char* salt, size_t saltLen, long long iterations,
                  unsigned char key[32]) {
    if (passphrase.empty() || iterations <= 0) return false;
    BCRYPT_ALG_HANDLE alg = nullptr;
    if (!BCRYPT_SUCCESS(BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, BCRYPT_ALG_HANDLE_HMAC_FLAG))) return false;
    NTSTATUS st = BCryptDeriveKeyPBKDF2(alg, reinterpret_cast<PUCHAR>(const_cast<char*>(passphrase.data())), (ULONG)passphrase.size(),
                                        const_cast<PUCHAR>(salt), (ULONG)saltLen, (ULONGLONG)iterations, key, 32, 0);
    BCryptCloseAlgorithmProvider(alg, 0);
    return BCRYPT_SUCCESS(st);
}

// Extra authenticated data: binds the envelope header (format, version, KDF, iterations, salt,
// nonce) to the ciphertext, so tampering with any of them makes decryption fail.
std::string E2eAad(long long iterations, const std::string& saltB64, const std::string& nonceB64) {
    return std::string(kE2eFormat) + ":v1:" + std::to_string(iterations) + ":" + saltB64 + ":" + nonceB64;
}

bool AesGcmCrypt(bool encrypt, const unsigned char key[32], const unsigned char* nonce, size_t nonceLen,
                 const std::string& aad, const std::string& input, const unsigned char* tagIn,
                 std::string* output, unsigned char* tagOut) {
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_KEY_HANDLE hkey = nullptr;
    bool ok = BCRYPT_SUCCESS(BCryptOpenAlgorithmProvider(&alg, BCRYPT_AES_ALGORITHM, nullptr, 0));
    if (ok) ok = BCRYPT_SUCCESS(BCryptSetProperty(alg, BCRYPT_CHAINING_MODE, (PUCHAR)BCRYPT_CHAIN_MODE_GCM, sizeof(BCRYPT_CHAIN_MODE_GCM), 0));
    if (ok) ok = BCRYPT_SUCCESS(BCryptGenerateSymmetricKey(alg, &hkey, nullptr, 0, const_cast<PUCHAR>(key), 32, 0));
    output->assign(input.size(), '\0');
    if (ok) {
        BCRYPT_AUTHENTICATED_CIPHER_MODE_INFO info;
        BCRYPT_INIT_AUTH_MODE_INFO(info);
        info.pbNonce = const_cast<PUCHAR>(nonce);
        info.cbNonce = (ULONG)nonceLen;
        info.pbAuthData = reinterpret_cast<PUCHAR>(const_cast<char*>(aad.data()));
        info.cbAuthData = (ULONG)aad.size();
        if (encrypt) info.pbTag = tagOut;
        else info.pbTag = const_cast<PUCHAR>(tagIn);
        info.cbTag = kE2eTagBytes;
        static unsigned char kDummy[1] = {0};
        PUCHAR in = input.empty() ? kDummy : reinterpret_cast<PUCHAR>(const_cast<char*>(input.data()));
        PUCHAR dst = output->empty() ? kDummy : reinterpret_cast<PUCHAR>(&(*output)[0]);
        ULONG got = 0;
        NTSTATUS st = encrypt ? BCryptEncrypt(hkey, in, (ULONG)input.size(), &info, nullptr, 0, dst, (ULONG)output->size(), &got, 0)
                              : BCryptDecrypt(hkey, in, (ULONG)input.size(), &info, nullptr, 0, dst, (ULONG)output->size(), &got, 0);
        ok = BCRYPT_SUCCESS(st) && got == output->size();
    }
    if (hkey) BCryptDestroyKey(hkey);
    if (alg) BCryptCloseAlgorithmProvider(alg, 0);
    if (!ok) output->clear();
    return ok;
}

bool IsEncryptedDoc(const js::Value& doc) {
    return doc.type == js::Value::Obj && js::Str(doc, "format") == kE2eFormat;
}

long long EnvelopeVersion(const js::Value& env) {
    if (env.type != js::Value::Obj || js::Str(env, "format") != kE2eFormat) return 0;
    return js::Num(env, "v", 0);
}

// The account-bound secret used to wrap the key file: the signed-in Firebase account id plus
// the account's email. Only a client that is signed in to this Google account knows both.
std::string AccountSecret(const std::string& uid, const std::string& email) {
    return uid + "\n" + LowerA(email);
}

// Short fingerprint of a raw account key, stored in the envelope header so a key that does not
// belong to the envelope can be reported as such.
std::string KeyIdOf(const std::string& rawKey) {
    std::string d;
    if (rawKey.size() != kKeyBytes || !Sha256(rawKey, &d) || d.size() < kKeyIdBytes) return std::string();
    return B64Url(d.substr(0, kKeyIdBytes));
}

std::string AccountKeyAad(long long iterations, const std::string& saltB64, const std::string& nonceB64) {
    return std::string(kKeyFileFormat) + ":v1:" + std::to_string(iterations) + ":" + saltB64 + ":" + nonceB64;
}

std::string E2eV2Aad(const std::string& kid, const std::string& nonceB64) {
    return std::string(kE2eFormat) + ":v2:" + kid + ":" + nonceB64;
}

// Encrypts the sync document with the account key (fresh random nonce per upload).
bool EncryptAccountDoc(const std::string& plain, const std::string& rawKey, std::string* envelopeOut, std::string* error) {
    if (rawKey.size() != kKeyBytes) { if (error) *error = "No encryption key is available on this device"; return false; }
    std::string kid = KeyIdOf(rawKey);
    unsigned char nonce[kE2eNonceBytes], tag[kE2eTagBytes];
    if (kid.empty() || !RandomBytes(nonce, sizeof(nonce))) {
        if (error) *error = "Could not generate random bytes for encryption";
        return false;
    }
    std::string nonceB64 = B64Url(std::string(reinterpret_cast<const char*>(nonce), sizeof(nonce)));
    std::string aad = E2eV2Aad(kid, nonceB64);
    std::string ct;
    if (!AesGcmCrypt(true, reinterpret_cast<const unsigned char*>(rawKey.data()), nonce, sizeof(nonce), aad, plain, nullptr, &ct, tag)) {
        if (error) *error = "Could not encrypt the cloud copy";
        return false;
    }
    std::string packed = ct + std::string(reinterpret_cast<const char*>(tag), sizeof(tag));
    js::Value env = js::MakeObj();
    js::Set(env, "format", js::MakeStr(kE2eFormat));
    js::Set(env, "v", js::MakeNum(kE2eV2));
    js::Set(env, "alg", js::MakeStr("aes-256-gcm"));
    js::Set(env, "kid", js::MakeStr(kid));
    js::Set(env, "nonce", js::MakeStr(nonceB64));
    js::Set(env, "data", js::MakeStr(B64Url(packed)));
    *envelopeOut = js::Dump(env);
    return true;
}

// Decrypts a v2 envelope with the raw account key. Returns false with a message on a wrong key,
// tampering or an unsupported envelope shape.
bool DecryptAccountDoc(const js::Value& env, const std::string& rawKey, std::string* plainOut, std::string* error) {
    if (rawKey.size() != kKeyBytes) { if (error) *error = "No encryption key is available on this device"; return false; }
    bool shape = env.type == js::Value::Obj && js::Num(env, "v", 0) == kE2eV2 && js::Str(env, "alg") == "aes-256-gcm";
    std::string kid = shape ? js::Str(env, "kid") : std::string();
    std::string nonceB64 = shape ? js::Str(env, "nonce") : std::string();
    std::string nonce, packed;
    if (!shape || kid.empty() || !B64UrlDecode(nonceB64, &nonce) || nonce.size() != kE2eNonceBytes ||
        !B64UrlDecode(js::Str(env, "data"), &packed) || packed.size() < kE2eTagBytes) {
        if (error) *error = "The cloud copy uses an encryption format this version of Blake cannot read";
        return false;
    }
    if (kid != KeyIdOf(rawKey)) {
        if (error) *error = "The cloud copy is encrypted with a different key than the one stored for this account; local data was left untouched";
        return false;
    }
    std::string ct = packed.substr(0, packed.size() - kE2eTagBytes);
    std::string tag = packed.substr(ct.size());
    std::string aad = E2eV2Aad(kid, nonceB64);
    if (!AesGcmCrypt(false, reinterpret_cast<const unsigned char*>(rawKey.data()), reinterpret_cast<const unsigned char*>(nonce.data()), nonce.size(), aad, ct,
                     reinterpret_cast<const unsigned char*>(tag.data()), plainOut, nullptr)) {
        if (error) *error = "The cloud copy could not be decrypted with this account's key; local data was left untouched";
        return false;
    }
    return true;
}

// Wraps the raw account key into the blake-key.json document stored next to the cloud copy.
bool WrapAccountKey(const std::string& uid, const std::string& email, const std::string& rawKey, std::string* jsonOut, std::string* error) {
    if (rawKey.size() != kKeyBytes) { if (error) *error = "No encryption key is available"; return false; }
    unsigned char salt[kKeySaltBytes], nonce[kE2eNonceBytes], wrapKey[32], tag[kE2eTagBytes];
    if (!RandomBytes(salt, sizeof(salt)) || !RandomBytes(nonce, sizeof(nonce))) {
        if (error) *error = "Could not generate random bytes for encryption";
        return false;
    }
    if (!Pbkdf2Sha256(AccountSecret(uid, email), salt, sizeof(salt), kKeyIterations, wrapKey)) {
        if (error) *error = "Could not derive the account key";
        return false;
    }
    std::string saltB64 = B64Url(std::string(reinterpret_cast<const char*>(salt), sizeof(salt)));
    std::string nonceB64 = B64Url(std::string(reinterpret_cast<const char*>(nonce), sizeof(nonce)));
    std::string aad = AccountKeyAad(kKeyIterations, saltB64, nonceB64);
    js::Value inner = js::MakeObj();
    js::Set(inner, "key", js::MakeStr(B64Url(rawKey)));
    std::string ct;
    bool ok = AesGcmCrypt(true, wrapKey, nonce, sizeof(nonce), aad, js::Dump(inner), nullptr, &ct, tag);
    SecureZeroMemory(wrapKey, sizeof(wrapKey));
    if (!ok) { if (error) *error = "Could not protect the encryption key"; return false; }
    std::string packed = ct + std::string(reinterpret_cast<const char*>(tag), sizeof(tag));
    js::Value f = js::MakeObj();
    js::Set(f, "format", js::MakeStr(kKeyFileFormat));
    js::Set(f, "v", js::MakeNum(1));
    js::Set(f, "kdf", js::MakeStr("pbkdf2-sha256"));
    js::Set(f, "iter", js::MakeNum(kKeyIterations));
    js::Set(f, "salt", js::MakeStr(saltB64));
    js::Set(f, "nonce", js::MakeStr(nonceB64));
    js::Set(f, "data", js::MakeStr(B64Url(packed)));
    *jsonOut = js::Dump(f);
    return true;
}

// Opens blake-key.json for the signed-in account and returns the raw 32-byte key.
bool UnwrapAccountKey(const std::string& uid, const std::string& email, const std::string& fileText, std::string* rawKeyOut, std::string* error) {
    js::Value f;
    if (!js::Parse(fileText, &f) || f.type != js::Value::Obj || js::Str(f, "format") != kKeyFileFormat || js::Num(f, "v", 0) != 1 ||
        js::Str(f, "kdf") != "pbkdf2-sha256") {
        if (error) *error = "The encryption key file in Google Drive has an unexpected format; local data was left untouched";
        return false;
    }
    long long iterations = js::Num(f, "iter", 0);
    std::string saltB64 = js::Str(f, "salt"), nonceB64 = js::Str(f, "nonce"), salt, nonce, packed;
    bool shape = iterations >= kKeyMinIterations && iterations <= kKeyMaxIterations &&
                 B64UrlDecode(saltB64, &salt) && salt.size() == kKeySaltBytes &&
                 B64UrlDecode(nonceB64, &nonce) && nonce.size() == kE2eNonceBytes &&
                 B64UrlDecode(js::Str(f, "data"), &packed) && packed.size() >= kE2eTagBytes;
    if (!shape) {
        if (error) *error = "The encryption key file in Google Drive has an unexpected format; local data was left untouched";
        return false;
    }
    unsigned char wrapKey[32];
    if (!Pbkdf2Sha256(AccountSecret(uid, email), reinterpret_cast<const unsigned char*>(salt.data()), salt.size(), iterations, wrapKey)) {
        if (error) *error = "Could not derive the account key";
        return false;
    }
    std::string ct = packed.substr(0, packed.size() - kE2eTagBytes);
    std::string tag = packed.substr(ct.size());
    std::string aad = AccountKeyAad(iterations, saltB64, nonceB64);
    std::string plain;
    bool ok = AesGcmCrypt(false, wrapKey, reinterpret_cast<const unsigned char*>(nonce.data()), nonce.size(), aad, ct,
                          reinterpret_cast<const unsigned char*>(tag.data()), &plain, nullptr);
    SecureZeroMemory(wrapKey, sizeof(wrapKey));
    if (!ok) {
        if (error) *error = "The encryption key file in Google Drive could not be opened with this account; local data was left untouched";
        return false;
    }
    js::Value inner;
    std::string keyRaw;
    if (!js::Parse(plain, &inner) || !B64UrlDecode(js::Str(inner, "key"), &keyRaw) || keyRaw.size() != kKeyBytes) {
        if (error) *error = "The encryption key file in Google Drive is damaged; local data was left untouched";
        return false;
    }
    *rawKeyOut = keyRaw;
    return true;
}

struct EnvelopeParts {
    long long iterations = 0;
    std::string salt, nonce, saltB64, nonceB64, ct, tag;
};

// Parses and validates an old (v1, passphrase) envelope header and base64 fields (no key needed).
bool ParseEnvelopeV1(const js::Value& env, EnvelopeParts* p) {
    if (env.type != js::Value::Obj) return false;
    if (js::Str(env, "format") != kE2eFormat || js::Num(env, "v", 0) != 1 || js::Str(env, "kdf") != "pbkdf2-sha256") return false;
    p->iterations = js::Num(env, "iter", 0);
    if (p->iterations < kE2eMinIterations || p->iterations > kE2eMaxIterations) return false;
    p->saltB64 = js::Str(env, "salt");
    p->nonceB64 = js::Str(env, "nonce");
    std::string dataB64 = js::Str(env, "data");
    std::string packed;
    if (!B64UrlDecode(p->saltB64, &p->salt) || p->salt.size() != kE2eSaltBytes) return false;
    if (!B64UrlDecode(p->nonceB64, &p->nonce) || p->nonce.size() != kE2eNonceBytes) return false;
    if (!B64UrlDecode(dataB64, &packed) || packed.size() < kE2eTagBytes) return false;
    p->ct = packed.substr(0, packed.size() - kE2eTagBytes);
    p->tag = packed.substr(p->ct.size());
    return true;
}

// Returns true and fills plainOut when the passphrase matches an old v1 envelope's authentication tag.
bool DecryptDocWithPassV1(const EnvelopeParts& p, const std::string& passphrase, std::string* plainOut) {
    if (passphrase.empty()) return false;
    unsigned char key[32];
    if (!Pbkdf2Sha256(passphrase, reinterpret_cast<const unsigned char*>(p.salt.data()), p.salt.size(), p.iterations, key)) return false;
    std::string aad = E2eAad(p.iterations, p.saltB64, p.nonceB64);
    bool ok = AesGcmCrypt(false, key, reinterpret_cast<const unsigned char*>(p.nonce.data()), p.nonce.size(), aad, p.ct,
                          reinterpret_cast<const unsigned char*>(p.tag.data()), plainOut, nullptr);
    SecureZeroMemory(key, sizeof(key));
    return ok;
}

// Decrypts an old v1 (passphrase) envelope, trying the passphrase saved by that older build and
// any previous ones. Only used to convert such an account to the automatic account-key format on
// the device that turned the passphrase on.
bool DecryptEnvelopeLegacy(const js::Value& env, const std::string& encSecret, const std::vector<std::string>& prevSecrets,
                           std::string* plainOut, std::string* error) {
    EnvelopeParts p;
    if (!ParseEnvelopeV1(env, &p)) {
        if (error) *error = "The cloud copy uses an encryption format this version of Blake cannot read";
        return false;
    }
    std::vector<std::string> keys;
    if (!encSecret.empty()) keys.push_back(encSecret);
    for (const auto& k : prevSecrets) if (!k.empty()) keys.push_back(k);
    for (const auto& k : keys) {
        if (DecryptDocWithPassV1(p, k, plainOut)) return true;
    }
    if (error) *error = "The cloud copy is protected with the older passphrase format. Update Blake on the device where you set that passphrase so it can convert the copy to automatic encryption.";
    return false;
}

// ---------------------------------------------------------------------------
// WinHTTP client
// ---------------------------------------------------------------------------
struct HttpResponse {
    int status = 0;
    std::string body;
    std::vector<std::pair<std::string, std::string>> headers; // names lower-case
    std::string error;

    std::string Header(const std::string& name) const {
        std::string n = LowerA(name);
        for (const auto& h : headers) if (h.first == n) return h.second;
        return std::string();
    }
    bool Ok() const { return status >= 200 && status < 300; }
};

bool IsLocalHostName(const std::wstring& h) {
    return _wcsicmp(h.c_str(), L"127.0.0.1") == 0 || _wcsicmp(h.c_str(), L"localhost") == 0;
}

// One WinHTTP session + connection per thread and host, kept open between requests. Opening a
// fresh session for every call forced a new TCP + TLS handshake each time (about a second per
// request on Google's endpoints, so a first sync pulling 30+ change files took half a minute).
struct HttpKeepAlive {
    HINTERNET sess = nullptr;
    HINTERNET conn = nullptr;
    std::wstring host;
    int port = 0;
    bool local = false;
    ~HttpKeepAlive() { Reset(); }
    void Reset() {
        if (conn) { WinHttpCloseHandle(conn); conn = nullptr; }
        if (sess) { WinHttpCloseHandle(sess); sess = nullptr; }
        host.clear();
        port = 0;
    }
};

HttpResponse HttpRequest(const std::string& method, const std::string& url,
                         const std::vector<std::pair<std::string, std::string>>& headers,
                         const std::string& body, int timeoutMs, bool followRedirects) {
    HttpResponse resp;
    std::wstring wurl = lb::Utf8ToWide(url);
    URL_COMPONENTS uc{};
    uc.dwStructSize = sizeof(uc);
    wchar_t host[256] = {};
    wchar_t path[4096] = {};
    wchar_t extra[4096] = {};
    uc.lpszHostName = host;
    uc.dwHostNameLength = 255;
    uc.lpszUrlPath = path;
    uc.dwUrlPathLength = 4095;
    uc.lpszExtraInfo = extra;
    uc.dwExtraInfoLength = 4095;
    if (!WinHttpCrackUrl(wurl.c_str(), (DWORD)wurl.size(), 0, &uc) || uc.dwHostNameLength == 0) {
        resp.error = "Invalid URL";
        return resp;
    }
    std::wstring target = std::wstring(path, uc.dwUrlPathLength) + std::wstring(extra, uc.dwExtraInfoLength);
    if (target.empty()) target = L"/";
    const std::wstring whost(host, uc.dwHostNameLength);
    const int port = (int)uc.nPort;
    const bool local = IsLocalHostName(host);
    std::wstring wmethod(method.begin(), method.end());
    DWORD flags = uc.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0;
    DWORD policy = followRedirects ? WINHTTP_OPTION_REDIRECT_POLICY_ALWAYS : WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
    std::wstring wh;
    for (const auto& h : headers) {
        wh += lb::Utf8ToWide(h.first + ": " + h.second + "\r\n");
    }
    const bool retryOnStale = method == "GET"; // only reads are retried; uploads must never be sent twice
    thread_local HttpKeepAlive ka;
    for (int attempt = 0; attempt < 2; ++attempt) {
        const bool reused = ka.conn != nullptr && ka.host == whost && ka.port == port && ka.local == local;
        if (!reused) {
            ka.Reset();
            ka.sess = WinHttpOpen(L"Blake/1.0", local ? WINHTTP_ACCESS_TYPE_NO_PROXY : WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                  WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
            if (!ka.sess && !local) ka.sess = WinHttpOpen(L"Blake/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
            if (!ka.sess) {
                resp.error = "WinHttpOpen failed (" + std::to_string(GetLastError()) + ")";
                return resp;
            }
            ka.conn = WinHttpConnect(ka.sess, whost.c_str(), uc.nPort, 0);
            if (!ka.conn) {
                resp.error = "WinHttpConnect failed (" + std::to_string(GetLastError()) + ")";
                ka.Reset();
                return resp;
            }
            ka.host = whost;
            ka.port = port;
            ka.local = local;
        }
        WinHttpSetTimeouts(ka.sess, 15000, 15000, timeoutMs, timeoutMs);
        HINTERNET req = WinHttpOpenRequest(ka.conn, wmethod.c_str(), target.c_str(), nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
        if (!req) {
            DWORD err = GetLastError();
            ka.Reset();
            if (reused && retryOnStale) continue;
            resp.error = "WinHttpOpenRequest failed (" + std::to_string(err) + ")";
            return resp;
        }
        WinHttpSetOption(req, WINHTTP_OPTION_REDIRECT_POLICY, &policy, sizeof(policy));

        BOOL ok = TRUE;
        if (!wh.empty()) ok = WinHttpAddRequestHeaders(req, wh.c_str(), (DWORD)-1L, WINHTTP_ADDREQ_FLAG_ADD | WINHTTP_ADDREQ_FLAG_REPLACE);
        if (ok) {
            LPVOID bodyPtr = body.empty() ? WINHTTP_NO_REQUEST_DATA : const_cast<char*>(body.data());
            DWORD bodyLen = (DWORD)body.size();
            ok = WinHttpSendRequest(req, WINHTTP_NO_ADDITIONAL_HEADERS, 0, bodyPtr, bodyLen, bodyLen, 0);
        }
        if (ok) ok = WinHttpReceiveResponse(req, nullptr);
        if (!ok) {
            DWORD err = GetLastError();
            WinHttpCloseHandle(req);
            ka.Reset(); // the pooled connection may have been closed while idle; never reuse it again
            if (reused && retryOnStale) continue; // one retry on a fresh connection
            resp.error = (err == ERROR_WINHTTP_TIMEOUT) ? "Request timed out" : ("Network error (" + std::to_string(err) + ")");
            return resp;
        }
        DWORD status = 0, sz = sizeof(status);
        WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status, &sz, WINHTTP_NO_HEADER_INDEX);
        resp.status = (int)status;

        DWORD hsz = 0;
        WinHttpQueryHeaders(req, WINHTTP_QUERY_RAW_HEADERS_CRLF, WINHTTP_HEADER_NAME_BY_INDEX, nullptr, &hsz, WINHTTP_NO_HEADER_INDEX);
        if (hsz > 0) {
            std::wstring raw(hsz / sizeof(wchar_t) + 1, L'\0');
            if (WinHttpQueryHeaders(req, WINHTTP_QUERY_RAW_HEADERS_CRLF, WINHTTP_HEADER_NAME_BY_INDEX, &raw[0], &hsz, WINHTTP_NO_HEADER_INDEX)) {
                raw.resize(wcslen(raw.c_str()));
                std::string text = lb::WideToUtf8(raw);
                size_t pos = 0;
                bool first = true;
                while (pos < text.size()) {
                    size_t nl = text.find("\r\n", pos);
                    std::string line = text.substr(pos, nl == std::string::npos ? std::string::npos : nl - pos);
                    pos = nl == std::string::npos ? text.size() : nl + 2;
                    if (first) { first = false; continue; } // status line
                    size_t colon = line.find(':');
                    if (colon == std::string::npos) continue;
                    std::string name = LowerA(TrimA(line.substr(0, colon)));
                    std::string val = TrimA(line.substr(colon + 1));
                    if (!name.empty()) resp.headers.emplace_back(name, val);
                }
            }
        }

        for (;;) {
            DWORD avail = 0;
            if (!WinHttpQueryDataAvailable(req, &avail)) break;
            if (avail == 0) break;
            if (resp.body.size() + avail > 64u * 1024u * 1024u) break;
            std::string chunk(avail, '\0');
            DWORD got = 0;
            if (!WinHttpReadData(req, &chunk[0], avail, &got) || got == 0) break;
            chunk.resize(got);
            resp.body += chunk;
        }
        WinHttpCloseHandle(req);
        return resp;
    }
    if (resp.error.empty()) resp.error = "Network error";
    return resp;
}

std::string ErrorFromResponse(const HttpResponse& r) {
    if (!r.error.empty()) return r.error;
    if (!r.body.empty()) {
        js::Value v;
        if (js::Parse(r.body, &v)) {
            const js::Value* e = js::Member(v, "error");
            if (e && e->type == js::Value::Str && !e->s.empty()) return e->s;
            if (e && e->type == js::Value::Obj) {
                std::string msg = js::Str(*e, "message");
                if (!msg.empty()) return msg;
            }
            std::string desc = js::Str(v, "error_description");
            if (!desc.empty()) return desc;
            std::string msg = js::Str(v, "message");
            if (!msg.empty()) return msg;
        }
    }
    return "HTTP " + std::to_string(r.status);
}

HttpResponse PostForm(const std::string& url, const std::vector<std::pair<std::string, std::string>>& fields) {
    return HttpRequest("POST", url, {{"Content-Type", "application/x-www-form-urlencoded"}, {"Accept", "application/json"}}, FormBody(fields), 25000, true);
}

HttpResponse PostJson(const std::string& url, const std::string& json, const std::string& bearer = std::string()) {
    std::vector<std::pair<std::string, std::string>> headers = {{"Content-Type", "application/json"}, {"Accept", "application/json"}};
    if (!bearer.empty()) headers.emplace_back("Authorization", "Bearer " + bearer);
    return HttpRequest("POST", url, headers, json, 25000, true);
}

// ---------------------------------------------------------------------------
// Loopback HTTP listener for the OAuth redirect (127.0.0.1:<ephemeral>)
// ---------------------------------------------------------------------------
struct Loopback {
    SOCKET sock = INVALID_SOCKET;
    int port = 0;
    bool wsa = false;
};

bool LoopbackOpen(Loopback* l) {
    WSADATA wd{};
    if (WSAStartup(MAKEWORD(2, 2), &wd) != 0) return false;
    l->wsa = true;
    l->sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (l->sock == INVALID_SOCKET) { WSACleanup(); l->wsa = false; return false; }
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = 0;
    if (bind(l->sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) != 0 || listen(l->sock, 8) != 0) {
        closesocket(l->sock);
        l->sock = INVALID_SOCKET;
        WSACleanup();
        l->wsa = false;
        return false;
    }
    int len = sizeof(addr);
    if (getsockname(l->sock, reinterpret_cast<sockaddr*>(&addr), &len) != 0) {
        closesocket(l->sock);
        l->sock = INVALID_SOCKET;
        WSACleanup();
        l->wsa = false;
        return false;
    }
    l->port = ntohs(addr.sin_port);
    return true;
}

void LoopbackClose(Loopback* l) {
    if (l->sock != INVALID_SOCKET) { closesocket(l->sock); l->sock = INVALID_SOCKET; }
    if (l->wsa) { WSACleanup(); l->wsa = false; }
}

// Parses a query string (without '?') into key/value pairs.
std::vector<std::pair<std::string, std::string>> ParseQuery(const std::string& q) {
    std::vector<std::pair<std::string, std::string>> out;
    size_t p = 0;
    while (p <= q.size()) {
        size_t amp = q.find('&', p);
        std::string part = q.substr(p, amp == std::string::npos ? std::string::npos : amp - p);
        if (!part.empty()) {
            size_t eq = part.find('=');
            if (eq == std::string::npos) out.emplace_back(UrlDec(part, true), std::string());
            else out.emplace_back(UrlDec(part.substr(0, eq), true), UrlDec(part.substr(eq + 1), true));
        }
        if (amp == std::string::npos) break;
        p = amp + 1;
    }
    return out;
}

std::string QueryParam(const std::vector<std::pair<std::string, std::string>>& q, const std::string& key) {
    for (const auto& kv : q) if (kv.first == key) return kv.second;
    return std::string();
}

std::string QueryOfUrl(const std::string& url) {
    size_t qm = url.find('?');
    if (qm == std::string::npos) return std::string();
    size_t hash = url.find('#', qm);
    return url.substr(qm + 1, hash == std::string::npos ? std::string::npos : hash - qm - 1);
}

// Set from the UI thread by CancelSignIn(); the sign-in worker checks it while waiting for the
// browser redirect (the wait loop below notices within one 250 ms slice) and again after the
// redirect arrived, before the tokens are exchanged and before anything is saved. Once the
// sign-in is being committed the flag is cleared and no longer checked.
std::atomic<bool> gCancelSignIn{false};

// Sign-in progress, read by the UI thread (SignInStage / SignInSyncDone / SignInSyncTotal). Every
// change is announced with kMsgCloudJob (lParam 0) to the window of the running job, so the
// settings page can replace "waiting for the browser" with the real progress right away.
std::atomic<int> gSignInStage{0};
std::atomic<int> gSignInSyncDone{0};
std::atomic<int> gSignInSyncTotal{0};
std::atomic<HWND> gSignInNotify{nullptr};

void PostSignInProgress() {
    HWND h = gSignInNotify.load();
    if (h) PostMessageW(h, kMsgCloudJob, 0, 0);
}

void SetSignInStage(int stage) {
    gSignInStage.store(stage);
    PostSignInProgress();
}

// The redirect (or a test's simulated browser step) produced an authorization code: remember
// that the browser part is over. Cancel clicks from here on are still honoured until CommitSignIn.
void BeginSignInFinishing() { SetSignInStage(kSignInStageFinishing); }

// Waits for the browser to hit the loopback redirect. Returns the "code" value or sets *error.
std::string LoopbackWaitCode(Loopback* l, const std::string& expectedState, int timeoutMs, std::string* error) {
    ULONGLONG deadline = GetTickCount64() + (ULONGLONG)timeoutMs;
    while (GetTickCount64() < deadline) {
        if (gCancelSignIn.load()) {
            if (error) *error = "cancelled";
            return std::string();
        }
        fd_set rd;
        FD_ZERO(&rd);
        FD_SET(l->sock, &rd);
        timeval tv{};
        tv.tv_sec = 0;
        tv.tv_usec = 250000;
        int sel = select(0, &rd, nullptr, nullptr, &tv);
        if (sel <= 0) continue;
        SOCKET c = accept(l->sock, nullptr, nullptr);
        if (c == INVALID_SOCKET) continue;
        std::string req;
        char buf[4096];
        for (int i = 0; i < 8; ++i) {
            int n = recv(c, buf, sizeof(buf), 0);
            if (n <= 0) break;
            req.append(buf, (size_t)n);
            if (req.find("\r\n\r\n") != std::string::npos || req.size() > 16384) break;
        }
        std::string target;
        if (req.compare(0, 4, "GET ") == 0) {
            size_t sp = req.find(' ', 4);
            if (sp != std::string::npos) target = req.substr(4, sp - 4);
        }
        bool found = false;
        std::string code, err;
        if (!target.empty()) {
            auto q = ParseQuery(QueryOfUrl(target));
            err = QueryParam(q, "error");
            code = QueryParam(q, "code");
            std::string state = QueryParam(q, "state");
            if (!expectedState.empty() && !state.empty() && state != expectedState) {
                err = "state_mismatch";
                code.clear();
            }
            found = !code.empty() || !err.empty();
        }
        // Reply with a small page. The connection is closed right after; the browser shows this.
        const char* body = found
            ? "<!doctype html><meta charset='utf-8'><title>Blake</title><body style='font-family:Segoe UI,sans-serif;background:#18181b;color:#eee;display:grid;place-items:center;height:100vh;margin:0'><div style='text-align:center'><h2 style='font-weight:600'>Blake Cloud</h2><p>You can close this tab and return to Blake.</p></div>"
            : "<!doctype html><meta charset='utf-8'><title>Blake</title><body>Waiting for sign-in...</body>";
        std::string resp = "HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=utf-8\r\nConnection: close\r\nContent-Length: " +
                           std::to_string(strlen(body)) + "\r\nCache-Control: no-store\r\n\r\n" + body;
        send(c, resp.data(), (int)resp.size(), 0);
        closesocket(c);
        if (found) {
            if (!err.empty()) {
                if (error) *error = (err == "state_mismatch") ? "Sign-in response did not match this request. Try again." : ("Google sign-in failed: " + err);
                return std::string();
            }
            return code;
        }
    }
    if (error) *error = "Sign-in timed out. Try again.";
    return std::string();
}

// ---------------------------------------------------------------------------
// Config + state files
// ---------------------------------------------------------------------------
// Built-in Blake Cloud Service app identity, used when <dataDir>\sync_config.json is
// missing or leaves fields out. The Firebase Web API key is a public project identifier;
// the Google OAuth "Desktop app" client secret is not treated as confidential by Google
// (it ships inside every installed copy of a desktop app and is extractable). A
// sync_config.json in the data folder still overrides any of these (self-hosted projects,
// mock servers in tests, ...).
const char kDefaultFirebaseApiKey[] = "AIzaSyB3pXAMSr_-qwYjHFeFxXz_WFITGsF4Loo";
const char kDefaultGoogleClientId[] = "836945169407-d9cv5q2su8td99g4lam4ib9u142srtvp.apps.googleusercontent.com";
const char kDefaultGoogleClientSecret[] = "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";

Config LoadConfigFile(const std::wstring& dataDir) {
    Config c;
    c.firebaseApiKey = kDefaultFirebaseApiKey;
    c.googleClientId = kDefaultGoogleClientId;
    c.googleClientSecret = kDefaultGoogleClientSecret;
    auto finish = [&]() {
        c.configured = !c.firebaseApiKey.empty() && !c.googleClientId.empty() && !c.googleClientSecret.empty();
        if (!c.configured) c.loadError = "incomplete";
        return c;
    };
    std::string raw;
    if (!lb::ReadFileUtf8(dataDir + L"\\sync_config.json", &raw)) {
        // No override file: the built-in identity above is the configuration.
        return finish();
    }
    js::Value j;
    if (!js::Parse(raw, &j) || j.type != js::Value::Obj) {
        // A broken override file is reported as before; it is never silently ignored.
        c.firebaseApiKey.clear();
        c.googleClientId.clear();
        c.googleClientSecret.clear();
        c.loadError = "invalid";
        return c;
    }
    auto ov = [&](const char* key, std::string* dst) {
        std::string v = TrimA(js::Str(j, key));
        if (!v.empty()) *dst = v;
    };
    ov("firebaseApiKey", &c.firebaseApiKey);
    ov("googleClientId", &c.googleClientId);
    ov("googleClientSecret", &c.googleClientSecret);
    auto ep = [&](const char* key, std::string* dst) {
        std::string v = TrimA(js::Str(j, key));
        if (!v.empty()) *dst = v;
    };
    ep("authEndpoint", &c.authEndpoint);
    ep("tokenEndpoint", &c.tokenEndpoint);
    ep("revokeEndpoint", &c.revokeEndpoint);
    ep("identityToolkitBase", &c.identityToolkitBase);
    ep("secureTokenBase", &c.secureTokenBase);
    ep("driveApiBase", &c.driveApiBase);
    ep("driveUploadBase", &c.driveUploadBase);
    while (!c.identityToolkitBase.empty() && c.identityToolkitBase.back() == '/') c.identityToolkitBase.pop_back();
    while (!c.secureTokenBase.empty() && c.secureTokenBase.back() == '/') c.secureTokenBase.pop_back();
    while (!c.driveApiBase.empty() && c.driveApiBase.back() == '/') c.driveApiBase.pop_back();
    while (!c.driveUploadBase.empty() && c.driveUploadBase.back() == '/') c.driveUploadBase.pop_back();
    c.simulateBrowser = js::Bool(j, "simulateBrowser", false);
    return finish();
}

// ---------------------------------------------------------------------------
// Collections + three-way merge
// ---------------------------------------------------------------------------
struct HistEntry {
    long long w = 0;
    std::string u, t;
    bool operator==(const HistEntry& o) const { return w == o.w && u == o.u && t == o.t; }
};
struct BmEntry {
    std::string u, n;
    bool operator==(const BmEntry& o) const { return u == o.u && n == o.n; }
};

struct WsInfo {
    std::string id, name;
    long long created = 0;
    bool operator==(const WsInfo& o) const { return id == o.id && name == o.name && created == o.created; }
};
struct WsTab {
    std::string ws, u, t; // workspace id, URL, title
    std::string cid;      // content id: hash of "<ws>|<canonical url key>" (tab records are keyed by it)
    long long w = 0;      // added time (unix ms)
    bool operator==(const WsTab& o) const { return ws == o.ws && u == o.u && t == o.t && cid == o.cid && w == o.w; }
};

bool IsHexId16(const std::string& s) {
    if (s.size() != 16) return false;
    for (char c : s) {
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return false;
    }
    return true;
}

bool IsHttpUrlA(const std::string& u) {
    if (u.empty() || u.size() > 8192) return false;
    for (unsigned char ch : u) if (ch < 0x20 || ch == 0x7f) return false; // no tabs/newlines in a TSV URL
    std::string l = LowerA(u);
    if (l.compare(0, 7, "http://") == 0) return u.size() > 7;
    if (l.compare(0, 8, "https://") == 0) return u.size() > 8;
    return false;
}

// Tabs and line breaks never belong in a TSV field.
std::string SanitizeField(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) out.push_back(c == '\t' || c == '\r' || c == '\n' ? ' ' : c);
    return out;
}

// Canonical identity key of a workspace-tab URL (same rules as WsUrlKey in app.cpp): drops
// "#fragment", lowercases scheme and host, treats http and https as the same page, strips default
// ports (:80/:443), a leading "www." and trailing slashes on non-root paths, and turns an empty
// path into "/". The query string is kept exactly. The record id is derived from this key, so URL
// variants of one page (http vs https, www, trailing slash, fragment) can never become separate
// records and the union of two devices can never hold the same page twice.
std::string WsUrlKeyA(const std::string& url) {
    std::string s = TrimA(url);
    size_t hash = s.find('#');
    if (hash != std::string::npos) s.resize(hash);
    size_t scheme = s.find("://");
    if (scheme == std::string::npos) return s;
    std::string sch = LowerA(s.substr(0, scheme));
    if (sch != "http" && sch != "https") return s;
    size_t auth = scheme + 3;
    size_t end = s.find_first_of("/?", auth);
    std::string hostport = LowerA(s.substr(auth, end == std::string::npos ? std::string::npos : end - auth));
    if (hostport.empty()) return s;
    if (hostport.size() > 4 && hostport.compare(0, 4, "www.") == 0) hostport.erase(0, 4);
    if (hostport.size() > 3 && hostport.compare(hostport.size() - 3, 3, ":80") == 0) hostport.resize(hostport.size() - 3);
    else if (hostport.size() > 4 && hostport.compare(hostport.size() - 4, 4, ":443") == 0) hostport.resize(hostport.size() - 4);
    std::string rest = end == std::string::npos ? std::string("/") : s.substr(end);
    std::string path = rest, query;
    size_t q = rest.find('?');
    if (q != std::string::npos) { path = rest.substr(0, q); query = rest.substr(q); }
    if (path.empty()) path = "/";
    else if (path != "/") { while (path.size() > 1 && path.back() == '/') path.pop_back(); }
    return "https://" + hostport + path + query;
}

bool WsHttpsA(const std::string& url) {
    std::string s = TrimA(url);
    return s.size() >= 8 && LowerA(s.substr(0, 8)) == "https://";
}

// Preferred URL for one canonical key (same rules as WsBetterUrl in app.cpp): https beats http,
// then the case-insensitively smaller string wins (a clean lowercase URL beats an uppercase host
// or an explicit :443), then the raw compare, so every device picks the same variant for a page.
bool WsBetterUrlA(const std::string& a, const std::string& b) {
    bool ah = WsHttpsA(a), bh = WsHttpsA(b);
    if (ah != bh) return ah;
    std::string al = LowerA(a), bl = LowerA(b);
    if (al != bl) return al < bl;
    return a < b;
}

// Stable workspace-tab id: first 16 hex digits of sha256("<workspaceId>|<canonical URL key>").
// It depends only on what the tab is, so the same page saved on two devices (even under URL
// variants) maps to the one record id and the union of both devices can never hold it twice.
std::string WsTabId(const std::string& ws, const std::string& url) {
    std::string dig;
    if (!Sha256(ws + "|" + WsUrlKeyA(url), &dig) || dig.size() < 8) return std::string();
    static const char digits[] = "0123456789abcdef";
    std::string out;
    for (unsigned char c : dig.substr(0, 8)) { out.push_back(digits[c >> 4]); out.push_back(digits[c & 15]); }
    return out;
}

// Placeholder titles ("", "New Tab", or the URL itself) never replace a real saved title.
bool WsTitleUseful(const std::string& t, const std::string& url) {
    if (t.empty() || t == url) return false;
    if (t == "New Tab") return false;
    return true;
}

// Folds one workspace tab into a list, collapsing records that share a content id: the preferred
// URL variant is kept (WsBetterUrlA), a useful title fills an empty one (or replaces the title
// when preferNewTitle is set) and the earliest added time survives. Returns true only when a new
// record was appended.
bool WsFoldTab(std::vector<WsTab>* list, const WsTab& e, bool preferNewTitle) {
    for (auto& x : *list) {
        if (x.cid != e.cid) continue;
        if (x.u != e.u && WsBetterUrlA(e.u, x.u)) {
            x.u = e.u;
            if (!WsTitleUseful(x.t, x.u) && WsTitleUseful(e.t, e.u)) x.t = e.t;
        }
        if (preferNewTitle) { if (WsTitleUseful(e.t, e.u)) x.t = e.t; }
        else if (!WsTitleUseful(x.t, x.u) && WsTitleUseful(e.t, e.u)) x.t = e.t;
        if (e.w > 0 && (x.w <= 0 || e.w < x.w)) x.w = e.w;
        return false;
    }
    list->push_back(e);
    return true;
}

struct Snapshot {
    std::map<std::string, std::string> settings;
    long long histCleared = 0;
    std::vector<HistEntry> history;
    std::vector<BmEntry> bookmarks;
    std::vector<std::string> pinned;
    std::map<std::string, std::string> siteperms;
    std::vector<WsInfo> workspaces;
    std::vector<WsTab> wstabs;
};

js::Value MapToJson(const std::map<std::string, std::string>& m) {
    js::Value o = js::MakeObj();
    for (const auto& kv : m) js::Set(o, kv.first, js::MakeStr(kv.second));
    return o;
}

js::Value SnapshotToJson(const Snapshot& s) {
    js::Value o = js::MakeObj();
    js::Set(o, "settings", MapToJson(s.settings));
    js::Set(o, "historyClearedAt", js::MakeNum(s.histCleared));
    js::Value h = js::MakeArr();
    for (const auto& e : s.history) {
        js::Value x = js::MakeObj();
        js::Set(x, "w", js::MakeNum(e.w));
        js::Set(x, "u", js::MakeStr(e.u));
        js::Set(x, "t", js::MakeStr(e.t));
        h.arr.push_back(std::move(x));
    }
    js::Set(o, "history", std::move(h));
    js::Value b = js::MakeArr();
    for (const auto& e : s.bookmarks) {
        js::Value x = js::MakeObj();
        js::Set(x, "u", js::MakeStr(e.u));
        js::Set(x, "n", js::MakeStr(e.n));
        b.arr.push_back(std::move(x));
    }
    js::Set(o, "bookmarks", std::move(b));
    js::Value p = js::MakeArr();
    for (const auto& e : s.pinned) p.arr.push_back(js::MakeStr(e));
    js::Set(o, "pinned", std::move(p));
    js::Set(o, "siteperms", MapToJson(s.siteperms));
    js::Value w = js::MakeArr();
    for (const auto& e : s.workspaces) {
        js::Value x = js::MakeObj();
        js::Set(x, "id", js::MakeStr(e.id));
        js::Set(x, "n", js::MakeStr(e.name));
        js::Set(x, "w", js::MakeNum(e.created));
        w.arr.push_back(std::move(x));
    }
    js::Set(o, "workspaces", std::move(w));
    js::Value wt = js::MakeArr();
    for (const auto& e : s.wstabs) {
        js::Value x = js::MakeObj();
        js::Set(x, "ws", js::MakeStr(e.ws));
        js::Set(x, "u", js::MakeStr(e.u));
        js::Set(x, "t", js::MakeStr(e.t));
        js::Set(x, "w", js::MakeNum(e.w));
        js::Set(x, "cid", js::MakeStr(e.cid));
        wt.arr.push_back(std::move(x));
    }
    js::Set(o, "wstabs", std::move(wt));
    return o;
}

std::string SnapshotDump(const Snapshot& s) { return js::Dump(SnapshotToJson(s)); }

void ReadMapFromJson(const js::Value& parent, const char* key, std::map<std::string, std::string>* out) {
    out->clear();
    const js::Value* m = js::Member(parent, key);
    if (!m || m->type != js::Value::Obj) return;
    for (const auto& kv : m->obj) {
        if (kv.second.type == js::Value::Str) (*out)[kv.first] = kv.second.s;
    }
}

bool SnapshotFromJson(const js::Value& v, Snapshot* out) {
    if (v.type != js::Value::Obj) return false;
    *out = Snapshot();
    ReadMapFromJson(v, "settings", &out->settings);
    out->histCleared = js::Num(v, "historyClearedAt", 0);
    if (const js::Value* h = js::Member(v, "history")) {
        if (h->type == js::Value::Arr) {
            for (const auto& x : h->arr) {
                if (x.type != js::Value::Obj) continue;
                HistEntry e;
                e.w = js::Num(x, "w", 0);
                e.u = js::Str(x, "u");
                e.t = js::Str(x, "t");
                if (!e.u.empty()) out->history.push_back(std::move(e));
            }
        }
    }
    if (const js::Value* b = js::Member(v, "bookmarks")) {
        if (b->type == js::Value::Arr) {
            for (const auto& x : b->arr) {
                if (x.type != js::Value::Obj) continue;
                BmEntry e;
                e.u = js::Str(x, "u");
                e.n = js::Str(x, "n");
                if (!e.u.empty()) out->bookmarks.push_back(std::move(e));
            }
        }
    }
    if (const js::Value* p = js::Member(v, "pinned")) {
        if (p->type == js::Value::Arr) {
            for (const auto& x : p->arr) if (x.type == js::Value::Str && !x.s.empty()) out->pinned.push_back(x.s);
        }
    }
    ReadMapFromJson(v, "siteperms", &out->siteperms);
    if (const js::Value* w = js::Member(v, "workspaces")) {
        if (w->type == js::Value::Arr) {
            for (const auto& x : w->arr) {
                if (x.type != js::Value::Obj) continue;
                WsInfo e;
                e.id = js::Str(x, "id");
                e.name = js::Str(x, "n");
                e.created = js::Num(x, "w", 0);
                if (!IsHexId16(e.id) || e.created <= 0) continue;
                bool dup = false;
                for (const auto& y : out->workspaces) if (y.id == e.id) { dup = true; break; }
                if (!dup) out->workspaces.push_back(std::move(e));
            }
        }
    }
    if (const js::Value* w = js::Member(v, "wstabs")) {
        if (w->type == js::Value::Arr) {
            for (const auto& x : w->arr) {
                if (x.type != js::Value::Obj) continue;
                WsTab e;
                e.ws = js::Str(x, "ws");
                e.u = js::Str(x, "u");
                e.t = js::Str(x, "t");
                e.w = js::Num(x, "w", 0);
                if (!IsHexId16(e.ws) || !IsHttpUrlA(e.u) || e.w <= 0) continue;
                e.cid = WsTabId(e.ws, e.u);
                if (e.cid.empty()) continue;
                WsFoldTab(&out->wstabs, e, false); // one record per (workspace, page)
            }
        }
    }
    return true;
}

bool IsSyncedSettingKey(const std::string& key) {
    // Per-workspace settings are stored in the settings column as "ws.<16 hex workspace id>.<key>"
    // (theme, colours, layout, ... of that workspace's window) and follow the same per-device
    // exclusions as the global keys.
    std::string k = key;
    if (k.size() > 20 && k.compare(0, 3, "ws.") == 0 && k[19] == '.' && IsHexId16(k.substr(3, 16))) k = k.substr(20);
    if (k.rfind("wallpaper_", 0) == 0) return false; // wallpapers are files on this device
    if (k == "dl_dir") return false;                 // local folder path
    if (k == "key_sounds_custom") return false;      // local file path
    // Background music (local tracks and music downloaded for online playlists) is local-only:
    // it never leaves this machine and is never overwritten by Blake Cloud Service.
    if (k.rfind("bg_music_yt", 0) == 0) return false;   // online playlist queue stays local
    if (k == "pinned_exts") return false;            // refers to extensions installed on this device
    return true;
}

std::vector<std::string> SplitLines(const std::string& raw) {
    std::vector<std::string> lines;
    size_t pos = 0;
    while (pos < raw.size()) {
        size_t nl = raw.find('\n', pos);
        std::string line = raw.substr(pos, nl == std::string::npos ? std::string::npos : nl - pos);
        pos = nl == std::string::npos ? raw.size() : nl + 1;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lines.push_back(std::move(line));
    }
    return lines;
}

Snapshot ReadLocalSnapshot(const std::wstring& dataDir, long long pendingCleared) {
    Snapshot s;
    s.histCleared = pendingCleared;
    std::string raw;

    // settings.txt: key=value lines
    if (lb::ReadFileUtf8(dataDir + L"\\settings.txt", &raw)) {
        for (const auto& line : SplitLines(raw)) {
            size_t eq = line.find('=');
            if (eq == std::string::npos) continue;
            std::string key = line.substr(0, eq);
            if (!IsSyncedSettingKey(key)) continue;
            s.settings[key] = line.substr(eq + 1);
        }
    }
    // history.txt: when<TAB>url<TAB>title
    if (lb::ReadFileUtf8(dataDir + L"\\history.txt", &raw)) {
        for (const auto& line : SplitLines(raw)) {
            if (s.history.size() >= 5000) break;
            size_t t1 = line.find('\t');
            if (t1 == std::string::npos) continue;
            size_t t2 = line.find('\t', t1 + 1);
            if (t2 == std::string::npos) continue;
            HistEntry e;
            e.w = strtoll(line.substr(0, t1).c_str(), nullptr, 10);
            e.u = line.substr(t1 + 1, t2 - t1 - 1);
            e.t = line.substr(t2 + 1);
            if (e.u.empty() || e.w <= 0) continue;
            if (e.t.empty()) e.t = e.u;
            s.history.push_back(std::move(e));
        }
    }
    // bookmarks.txt: name<TAB>url
    if (lb::ReadFileUtf8(dataDir + L"\\bookmarks.txt", &raw)) {
        for (const auto& line : SplitLines(raw)) {
            if (s.bookmarks.size() >= 500) break;
            size_t tab = line.find('\t');
            if (tab == std::string::npos) continue;
            BmEntry e;
            e.n = line.substr(0, tab);
            e.u = line.substr(tab + 1);
            if (e.u.empty()) continue;
            bool dup = false;
            for (const auto& x : s.bookmarks) if (x.u == e.u) { dup = true; break; }
            if (!dup) s.bookmarks.push_back(std::move(e));
        }
    }
    // pinned.txt: one URL per line
    if (lb::ReadFileUtf8(dataDir + L"\\pinned.txt", &raw)) {
        for (const auto& line : SplitLines(raw)) {
            if (line.empty()) continue;
            bool dup = false;
            for (const auto& x : s.pinned) if (x == line) { dup = true; break; }
            if (!dup) s.pinned.push_back(line);
            if (s.pinned.size() >= 64) break;
        }
    }
    // siteperms.txt: host|perm=allow,perm=block
    if (lb::ReadFileUtf8(dataDir + L"\\siteperms.txt", &raw)) {
        for (const auto& line : SplitLines(raw)) {
            size_t bar = line.find('|');
            if (bar == std::string::npos || bar == 0) continue;
            s.siteperms[LowerA(line.substr(0, bar))] = line.substr(bar + 1);
        }
    }
    // workspaces.txt: W<TAB>id<TAB>createdMs<TAB>name and T<TAB>wsid<TAB>addedMs<TAB>url<TAB>title.
    // Both lists come out in the same canonical order Materialize uses (workspaces by created,id;
    // tabs by added,content id), so snapshot comparisons only see real changes.
    if (lb::ReadFileUtf8(dataDir + L"\\workspaces.txt", &raw)) {
        std::set<std::string> wsIds;
        std::vector<std::string> tabLines;
        for (const auto& line : SplitLines(raw)) {
            if (line.size() < 2 || line[1] != '\t') continue;
            if (line[0] == 'W') {
                size_t a = line.find('\t', 2);
                size_t b = a == std::string::npos ? std::string::npos : line.find('\t', a + 1);
                if (a == std::string::npos || b == std::string::npos) continue;
                WsInfo e;
                e.id = line.substr(2, a - 2);
                e.created = strtoll(line.substr(a + 1, b - a - 1).c_str(), nullptr, 10);
                e.name = line.substr(b + 1);
                if (!IsHexId16(e.id) || e.created <= 0 || !wsIds.insert(e.id).second) continue;
                s.workspaces.push_back(std::move(e));
            } else if (line[0] == 'T') {
                tabLines.push_back(line);
            }
        }
        std::sort(s.workspaces.begin(), s.workspaces.end(), [](const WsInfo& a, const WsInfo& b) {
            if (a.created != b.created) return a.created < b.created;
            return a.id < b.id;
        });
        for (const auto& line : tabLines) {
            size_t a = line.find('\t', 2);
            size_t b = a == std::string::npos ? std::string::npos : line.find('\t', a + 1);
            size_t c = b == std::string::npos ? std::string::npos : line.find('\t', b + 1);
            if (c == std::string::npos) continue;
            WsTab e;
            e.ws = line.substr(2, a - 2);
            e.w = strtoll(line.substr(a + 1, b - a - 1).c_str(), nullptr, 10);
            e.u = line.substr(b + 1, c - b - 1);
            e.t = line.substr(c + 1);
            if (!wsIds.count(e.ws) || !IsHttpUrlA(e.u) || e.w <= 0) continue;
            e.cid = WsTabId(e.ws, e.u);
            if (e.cid.empty()) continue;
            WsFoldTab(&s.wstabs, e, false); // duplicates, including URL variants, collapse to one record
        }
        std::sort(s.wstabs.begin(), s.wstabs.end(), [](const WsTab& x, const WsTab& y) {
            if (x.w != y.w) return x.w < y.w;
            if (x.cid != y.cid) return x.cid < y.cid;
            return x.u < y.u;
        });
    }
    return s;
}

long long ReadPendingCleared(const std::wstring& dataDir) {
    std::string raw;
    if (!lb::ReadFileUtf8(dataDir + L"\\cloud_pending.txt", &raw)) return 0;
    return strtoll(TrimA(raw).c_str(), nullptr, 10);
}

// Generic key -> value three-way merge. Remote wins when both sides changed the same key.
std::map<std::string, std::string> MergeMap(const std::map<std::string, std::string>& local,
                                            const std::map<std::string, std::string>& base,
                                            const std::map<std::string, std::string>& remote,
                                            bool hasBase) {
    std::set<std::string> keys;
    for (const auto& kv : local) keys.insert(kv.first);
    for (const auto& kv : remote) keys.insert(kv.first);
    if (hasBase) for (const auto& kv : base) keys.insert(kv.first);
    std::map<std::string, std::string> out;
    for (const auto& k : keys) {
        auto li = local.find(k), ri = remote.find(k), bi = base.find(k);
        bool inL = li != local.end(), inR = ri != remote.end(), inB = hasBase && bi != base.end();
        std::string lv = inL ? li->second : std::string();
        std::string rv = inR ? ri->second : std::string();
        std::string bv = inB ? bi->second : std::string();
        bool keep = false;
        std::string val;
        if (inL && inR) {
            if (lv == rv) { keep = true; val = lv; }
            else if (inB && lv == bv) { keep = true; val = rv; }       // only remote changed
            else if (inB && rv == bv) { keep = true; val = lv; }       // only local changed
            else { keep = true; val = rv; }                             // conflict: remote wins
        } else if (inL && !inR) {
            if (!inB) { keep = true; val = lv; }                        // local addition
            else if (lv != bv) { keep = true; val = lv; }              // local edit vs remote delete: keep the edit
            // else: unchanged here, deleted remotely -> stays deleted
        } else if (!inL && inR) {
            if (!inB) { keep = true; val = rv; }                        // remote addition
            else if (rv != bv) { keep = true; val = rv; }              // remote edit vs local delete: remote wins
            // else: deleted locally, unchanged remotely -> stays deleted
        }
        if (keep) out[k] = val;
    }
    return out;
}

std::vector<HistEntry> MergeHistory(const std::vector<HistEntry>& local, const std::vector<HistEntry>& remote, long long cleared) {
    std::vector<HistEntry> pool;
    auto add = [&](const HistEntry& e) {
        if (e.w <= cleared) return;
        for (const auto& x : pool) if (x.u == e.u && x.w == e.w) return;
        pool.push_back(e);
    };
    for (const auto& e : remote) add(e);
    for (const auto& e : local) add(e);
    std::stable_sort(pool.begin(), pool.end(), [](const HistEntry& a, const HistEntry& b) { return a.w > b.w; });
    if (pool.size() > 400) pool.resize(400);
    return pool;
}

std::vector<BmEntry> MergeBookmarks(const std::vector<BmEntry>& local, const std::vector<BmEntry>& base,
                                    const std::vector<BmEntry>& remote, bool hasBase) {
    std::map<std::string, std::string> lm, bm, rm;
    for (const auto& e : local) lm[e.u] = e.n;
    if (hasBase) for (const auto& e : base) bm[e.u] = e.n;
    for (const auto& e : remote) rm[e.u] = e.n;
    std::map<std::string, std::string> merged = MergeMap(lm, bm, rm, hasBase);
    std::vector<BmEntry> out;
    std::set<std::string> used;
    auto push = [&](const std::string& u) {
        auto it = merged.find(u);
        if (it == merged.end() || used.count(u)) return;
        used.insert(u);
        out.push_back({u, it->second});
    };
    for (const auto& e : remote) push(e.u);
    for (const auto& e : local) push(e.u);
    for (const auto& kv : merged) push(kv.first);
    if (out.size() > 60) out.resize(60);
    return out;
}

std::vector<std::string> MergePinned(const std::vector<std::string>& local, const std::vector<std::string>& base,
                                     const std::vector<std::string>& remote, bool hasBase) {
    std::map<std::string, std::string> lm, bm, rm;
    for (const auto& e : local) lm[e] = "1";
    if (hasBase) for (const auto& e : base) bm[e] = "1";
    for (const auto& e : remote) rm[e] = "1";
    std::map<std::string, std::string> merged = MergeMap(lm, bm, rm, hasBase);
    std::vector<std::string> out;
    std::set<std::string> used;
    auto push = [&](const std::string& u) {
        if (!merged.count(u) || used.count(u)) return;
        used.insert(u);
        out.push_back(u);
    };
    for (const auto& e : remote) push(e);
    for (const auto& e : local) push(e);
    for (const auto& kv : merged) push(kv.first);
    if (out.size() > 16) out.resize(16);
    return out;
}

Snapshot MergeSnapshots(const Snapshot& local, const Snapshot* base, const Snapshot& remote) {
    Snapshot out;
    bool hasBase = base != nullptr;
    static const std::map<std::string, std::string> kEmpty;
    out.settings = MergeMap(local.settings, hasBase ? base->settings : kEmpty, remote.settings, hasBase);
    out.histCleared = std::max(local.histCleared, remote.histCleared);
    out.history = MergeHistory(local.history, remote.history, out.histCleared);
    out.bookmarks = MergeBookmarks(local.bookmarks, hasBase ? base->bookmarks : std::vector<BmEntry>(), remote.bookmarks, hasBase);
    out.pinned = MergePinned(local.pinned, hasBase ? base->pinned : std::vector<std::string>(), remote.pinned, hasBase);
    out.siteperms = MergeMap(local.siteperms, hasBase ? base->siteperms : kEmpty, remote.siteperms, hasBase);
    // Workspaces: union of both sides (helper used for plain snapshot merges, not the record
    // store sync): workspace metadata and tabs are merged by set union so no distinct workspace
    // or tab from either side is lost; identical ids are kept once. Deletions are represented by
    // tombstones in the record store (StampLocal), not in a Snapshot, so this helper cannot
    // express a removal.
    {
        std::set<std::string> ids;
        for (const auto& e : local.workspaces) if (ids.insert(e.id).second) out.workspaces.push_back(e);
        for (const auto& e : remote.workspaces) if (ids.insert(e.id).second) out.workspaces.push_back(e);
        std::sort(out.workspaces.begin(), out.workspaces.end(), [](const WsInfo& a, const WsInfo& b) {
            if (a.created != b.created) return a.created < b.created;
            return a.id < b.id;
        });
        // Tabs are a set keyed by content id: both sides fold into one record per
        // (workspace, canonical page); the preferred URL variant wins and the remote title is
        // taken when it is a real one, so repeated merges always settle on the same result.
        for (const auto& e : local.wstabs) if (WsTabId(e.ws, e.u) == e.cid) WsFoldTab(&out.wstabs, e, false);
        for (const auto& e : remote.wstabs) if (WsTabId(e.ws, e.u) == e.cid) WsFoldTab(&out.wstabs, e, true);
        std::sort(out.wstabs.begin(), out.wstabs.end(), [](const WsTab& a, const WsTab& b) {
            if (a.w != b.w) return a.w < b.w;
            if (a.cid != b.cid) return a.cid < b.cid;
            return a.u < b.u;
        });
    }
    return out;
}

// ---------------------------------------------------------------------------
// Sync state (tokens are DPAPI-sealed on Windows; drive/base bookkeeping)
// ---------------------------------------------------------------------------
struct State {
    std::string email, uid;
    std::string name, photo; // Google account display name and profile picture URL (never the email)
    // The account whose local history and settings are on this PC (kept across sign-out, so the
    // next sign-in with a different account can ask what to do with them).
    std::string lastUid, lastName;
    std::string gAccess, gRefresh, fbId, fbRefresh;
    long long gExpires = 0;
    std::string driveFileId, driveModified;
    long long lastSync = 0;
    std::string lastError;
    bool hasBase = false;
    bool hasBaseCleared = false;
    Snapshot base;
    long long pendingClearedAtSave = 0; // the cleared marker currently stored on disk
    // Automatic account-key encryption. encKey is the raw 32-byte key used to encrypt/decrypt the
    // cloud copy; keyFileId is the Drive id of blake-key.json (the wrapped key). Both are local to
    // this device: encKey is DPAPI-sealed on disk and the key file in Drive is wrapped with the
    // account secret. Cleared on sign out; re-fetched from Drive on the next sign in.
    std::string encKey;
    std::string keyFileId;
    // Legacy (older passphrase builds): kept only so a device that still has a v1 passphrase saved
    // can decrypt the old-format cloud copy and convert it to the account-key format. Never shown.
    std::string encSecret;
    std::vector<std::string> prevEncSecrets;
};

State LoadState(const std::wstring& dataDir) {
    State s;
    std::string raw;
    if (!lb::ReadFileUtf8(dataDir + L"\\sync_state.json", &raw)) return s;
    js::Value v;
    if (!js::Parse(raw, &v) || v.type != js::Value::Obj) return s;
    s.email = js::Str(v, "email");
    s.uid = js::Str(v, "uid");
    s.name = js::Str(v, "name");
    s.photo = js::Str(v, "photo");
    s.lastUid = js::Str(v, "lastUid");
    s.lastName = js::Str(v, "lastName");
    if (s.lastUid.empty()) s.lastUid = s.uid; // state from an older build: the signed-in account is the last account
    s.gAccess = UnsealSecret(js::Str(v, "googleAccess"));
    s.gRefresh = UnsealSecret(js::Str(v, "googleRefresh"));
    s.gExpires = js::Num(v, "googleExpires", 0);
    s.fbId = UnsealSecret(js::Str(v, "firebaseId"));
    s.fbRefresh = UnsealSecret(js::Str(v, "firebaseRefresh"));
    s.driveFileId = js::Str(v, "driveFileId");
    s.driveModified = js::Str(v, "driveModified");
    s.lastSync = js::Num(v, "lastSync", 0);
    s.lastError = js::Str(v, "lastError");
    s.pendingClearedAtSave = js::Num(v, "pendingClearedAt", 0);
    s.encKey = UnsealSecret(js::Str(v, "encKey"));
    if (s.encKey.size() != kKeyBytes) s.encKey.clear();
    s.keyFileId = js::Str(v, "keyFileId");
    s.encSecret = UnsealSecret(js::Str(v, "encSecret"));
    if (const js::Value* ep = js::Member(v, "encPrev")) {
        if (ep->type == js::Value::Arr) {
            for (const auto& x : ep->arr) {
                if (x.type != js::Value::Str) continue;
                std::string p = UnsealSecret(x.s);
                if (!p.empty()) s.prevEncSecrets.push_back(p);
            }
        }
    }
    if (const js::Value* b = js::Member(v, "base")) {
        if (SnapshotFromJson(*b, &s.base)) s.hasBase = true;
    }
    return s;
}

bool SaveState(const std::wstring& dataDir, const State& s) {
    js::Value v = js::MakeObj();
    js::Set(v, "version", js::MakeNum(1));
    js::Set(v, "email", js::MakeStr(s.email));
    js::Set(v, "uid", js::MakeStr(s.uid));
    js::Set(v, "name", js::MakeStr(s.name));
    js::Set(v, "photo", js::MakeStr(s.photo));
    js::Set(v, "lastUid", js::MakeStr(s.lastUid));
    js::Set(v, "lastName", js::MakeStr(s.lastName));
    js::Set(v, "googleAccess", js::MakeStr(SealSecret(s.gAccess)));
    js::Set(v, "googleRefresh", js::MakeStr(SealSecret(s.gRefresh)));
    js::Set(v, "googleExpires", js::MakeNum(s.gExpires));
    js::Set(v, "firebaseId", js::MakeStr(SealSecret(s.fbId)));
    js::Set(v, "firebaseRefresh", js::MakeStr(SealSecret(s.fbRefresh)));
    js::Set(v, "driveFileId", js::MakeStr(s.driveFileId));
    js::Set(v, "driveModified", js::MakeStr(s.driveModified));
    js::Set(v, "lastSync", js::MakeNum(s.lastSync));
    js::Set(v, "lastError", js::MakeStr(s.lastError));
    js::Set(v, "pendingClearedAt", js::MakeNum(s.pendingClearedAtSave));
    js::Set(v, "encKey", js::MakeStr(SealSecret(s.encKey)));
    js::Set(v, "keyFileId", js::MakeStr(s.keyFileId));
    js::Set(v, "encSecret", js::MakeStr(SealSecret(s.encSecret)));
    js::Value encPrev = js::MakeArr();
    for (const auto& p : s.prevEncSecrets) encPrev.arr.push_back(js::MakeStr(SealSecret(p)));
    js::Set(v, "encPrev", std::move(encPrev));
    if (s.hasBase) js::Set(v, "base", SnapshotToJson(s.base));
    return lb::WriteFileUtf8Atomic(dataDir + L"\\sync_state.json", js::Dump(v));
}

bool IsSignedInState(const State& s) { return !s.gRefresh.empty() || (!s.gAccess.empty() && s.gExpires > (long long)time(nullptr)); }

// ---------------------------------------------------------------------------
// Auth helpers
// ---------------------------------------------------------------------------
std::string JwtClaim(const std::string& jwt, const std::string& claim) {
    size_t dot1 = jwt.find('.');
    if (dot1 == std::string::npos) return std::string();
    size_t dot2 = jwt.find('.', dot1 + 1);
    if (dot2 == std::string::npos) return std::string();
    std::string payload;
    if (!B64UrlDecode(jwt.substr(dot1 + 1, dot2 - dot1 - 1), &payload)) return std::string();
    js::Value v;
    if (!js::Parse(payload, &v)) return std::string();
    return js::Str(v, claim);
}

std::string GoogleAuthUrl(const Config& cfg, const std::string& redirectUri, const std::string& challenge, const std::string& state) {
    std::string scope = "openid email profile https://www.googleapis.com/auth/drive.appdata";
    std::string url = cfg.authEndpoint;
    url += (url.find('?') == std::string::npos) ? "?" : "&";
    url += "client_id=" + UrlEnc(cfg.googleClientId);
    url += "&redirect_uri=" + UrlEnc(redirectUri);
    url += "&response_type=code";
    url += "&scope=" + UrlEnc(scope);
    url += "&code_challenge=" + UrlEnc(challenge);
    url += "&code_challenge_method=S256";
    url += "&state=" + UrlEnc(state);
    url += "&access_type=offline";
    url += "&prompt=consent";
    url += "&include_granted_scopes=true";
    return url;
}

// Exchanges a Google refresh token for a fresh access token. Updates s in place.
bool RefreshGoogleAccess(const Config& cfg, State* s, std::string* error) {
    if (s->gRefresh.empty()) { if (error) *error = "Session expired. Sign in again."; return false; }
    HttpResponse r = PostForm(cfg.tokenEndpoint, {
        {"client_id", cfg.googleClientId}, {"client_secret", cfg.googleClientSecret},
        {"refresh_token", s->gRefresh}, {"grant_type", "refresh_token"}});
    if (!r.Ok()) {
        std::string e = ErrorFromResponse(r);
        if (e.find("invalid_grant") != std::string::npos) {
            s->gAccess.clear(); s->gRefresh.clear(); s->gExpires = 0;
        }
        if (error) *error = "Google sign-in expired (" + e + "). Sign in again.";
        return false;
    }
    js::Value v;
    if (!js::Parse(r.body, &v)) { if (error) *error = "Bad token response from Google"; return false; }
    std::string at = js::Str(v, "access_token");
    if (at.empty()) { if (error) *error = "Google did not return an access token"; return false; }
    s->gAccess = at;
    long long expiresIn = js::Num(v, "expires_in", 3600);
    if (expiresIn < 60) expiresIn = 60;
    s->gExpires = (long long)time(nullptr) + expiresIn;
    std::string nr = js::Str(v, "refresh_token");
    if (!nr.empty()) s->gRefresh = nr;
    return true;
}

bool EnsureAccessToken(const Config& cfg, State* s, std::string* error) {
    long long now = (long long)time(nullptr);
    if (!s->gAccess.empty() && s->gExpires > now + 90) return true;
    return RefreshGoogleAccess(cfg, s, error);
}

// ---------------------------------------------------------------------------
// Google Drive (hidden appDataFolder: encrypted record files, the wrapped account key, legacy copy)
// ---------------------------------------------------------------------------
const char kDriveFileName[] = "blake-sync.json";
const char kKeyFileName[] = "blake-key.json";

struct DriveFile {
    bool found = false;
    std::string id;
    std::string modified;
    std::string content;
};

bool DriveList(const Config& cfg, State* s, const std::string& name, std::string* fileId, std::string* modified, std::string* error) {
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (!EnsureAccessToken(cfg, s, error)) return false;
        std::string q = UrlEnc(std::string("name='") + name + "' and trashed=false");
        std::string fields = UrlEnc("files(id,name,modifiedTime,size)");
        std::string url = cfg.driveApiBase + "/drive/v3/files?spaces=appDataFolder&q=" + q + "&fields=" + fields + "&pageSize=10";
        HttpResponse r = HttpRequest("GET", url, {{"Authorization", "Bearer " + s->gAccess}, {"Accept", "application/json"}}, "", 25000, true);
        if (r.status == 401 && attempt == 0) { s->gExpires = 0; continue; }
        if (!r.Ok()) { if (error) *error = "Drive: " + ErrorFromResponse(r); return false; }
        js::Value v;
        if (!js::Parse(r.body, &v)) { if (error) *error = "Drive returned an unreadable file list"; return false; }
        fileId->clear();
        modified->clear();
        const js::Value* files = js::Member(v, "files");
        if (files && files->type == js::Value::Arr && !files->arr.empty()) {
            const js::Value& f = files->arr[0];
            *fileId = js::Str(f, "id");
            *modified = js::Str(f, "modifiedTime");
        }
        return true;
    }
    return false;
}

bool DriveDownload(const Config& cfg, State* s, const std::string& fileId, std::string* content, std::string* error) {
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (!EnsureAccessToken(cfg, s, error)) return false;
        std::string url = cfg.driveApiBase + "/drive/v3/files/" + UrlEnc(fileId) + "?alt=media";
        HttpResponse r = HttpRequest("GET", url, {{"Authorization", "Bearer " + s->gAccess}, {"Accept", "application/json"}}, "", 30000, true);
        if (r.status == 401 && attempt == 0) { s->gExpires = 0; continue; }
        if (!r.Ok()) { if (error) *error = "Drive download failed: " + ErrorFromResponse(r); return false; }
        *content = r.body;
        return true;
    }
    return false;
}

std::string BuildMultipart(const std::string& metadataJson, const std::string& content) {
    const std::string boundary = "blake_sync_boundary_7f3a";
    std::string body;
    body.reserve(metadataJson.size() + content.size() + 256);
    body += "--" + boundary + "\r\nContent-Type: application/json; charset=UTF-8\r\n\r\n" + metadataJson + "\r\n";
    body += "--" + boundary + "\r\nContent-Type: application/json\r\n\r\n" + content + "\r\n";
    body += "--" + boundary + "--\r\n";
    return body;
}

bool DriveUpload(const Config& cfg, State* s, const std::string& name, const std::string& fileId, const std::string& content,
                 std::string* outId, std::string* outModified, std::string* error) {
    bool create = fileId.empty();
    std::string metaName;
    js::DumpStr(name, &metaName);
    std::string metadata = create ? "{\"name\":" + metaName + ",\"parents\":[\"appDataFolder\"],\"appProperties\":{\"app\":\"blake\"}}"
                                  : "{\"name\":" + metaName + ",\"appProperties\":{\"app\":\"blake\"}}";
    std::string body = BuildMultipart(metadata, content);
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (!EnsureAccessToken(cfg, s, error)) return false;
        std::string url = cfg.driveUploadBase + "/upload/drive/v3/files";
        if (!create) url += "/" + UrlEnc(fileId);
        url += "?uploadType=multipart&fields=" + UrlEnc("id,name,modifiedTime");
        std::string method = create ? "POST" : "PATCH";
        std::string contentType = "multipart/related; boundary=blake_sync_boundary_7f3a";
        HttpResponse r = HttpRequest(method, url, {{"Authorization", "Bearer " + s->gAccess}, {"Content-Type", contentType}, {"Accept", "application/json"}}, body, 40000, true);
        if (r.status == 401 && attempt == 0) { s->gExpires = 0; continue; }
        if (!r.Ok()) { if (error) *error = "Drive upload failed: " + ErrorFromResponse(r); return false; }
        js::Value v;
        if (js::Parse(r.body, &v)) {
            std::string id = js::Str(v, "id");
            if (!id.empty()) *outId = id;
            *outModified = js::Str(v, "modifiedTime");
        }
        return true;
    }
    return false;
}

// Makes sure s->encKey holds this account's raw key: uses the local copy when present, otherwise
// downloads blake-key.json from the hidden app folder and unwraps it with the signed-in account.
// Returns false on a transport or unwrap error; a missing key file leaves s->encKey empty and
// s->keyFileId cleared so the caller can decide what to do next.
bool FetchAccountKey(const Config& cfg, State* s, std::string* error) {
    if (s->encKey.size() == kKeyBytes) return true;
    std::string id, modified;
    if (!DriveList(cfg, s, kKeyFileName, &id, &modified, error)) return false;
    s->keyFileId = id;
    if (id.empty()) return true;
    std::string content;
    if (!DriveDownload(cfg, s, id, &content, error)) return false;
    std::string key;
    if (!UnwrapAccountKey(s->uid, s->email, content, &key, error)) return false;
    s->encKey = key;
    return true;
}

// ---------------------------------------------------------------------------
// Per-record sync engine
//
// Local data files (settings.txt, history.txt, bookmarks.txt, pinned.txt, siteperms.txt) stay
// the source of truth for the app. sync_meta.json holds this device's record store: every
// record has a hybrid logical clock (HLC) string "%013lld-%05x-<deviceId>" and an outbox flag
// "x" for local changes that have not been uploaded yet. The cloud copy is a set of encrypted
// files in the hidden Drive app folder:
//   blake-key.json                    wrapped account key (unchanged)
//   chg_<deviceId>_<seq>.enc          only the records changed by that device (one per sync)
//   snap_<hlcMs>_<deviceId>.enc       a full snapshot (all records incl. tombstones and
//                                     history deletion records); written on migration,
//                                     after a history clear and when change files pile up
// Every file is a v2 envelope around {"format":"blake-records","schema":1,"kind":...,"records":{...}}.
// Records merge by highest HLC; deletions are explicit records so they cannot be resurrected.
// ---------------------------------------------------------------------------
const long long kRecordSchema = 1;
const char kRecordsFormat[] = "blake-records";
const char kChgPrefix[] = "chg_";
const char kSnapPrefix[] = "snap_";
const char kEncSuffix[] = ".enc";
const char kHlcZeroDev[] = "000000000000";
const size_t kMaxBookmarks = 60;
const size_t kMaxPinned = 16;
const size_t kMaxHistoryLive = 2000;     // store keeps at most this many visits
const size_t kMaxHistoryLocal = 400;     // what gets written to history.txt (matches the app cap)
const long long kHistoryRetentionSec = 90LL * 86400;
const size_t kCompactAfterChanges = 50;  // more change files than this -> fold into a snapshot

enum RecCol { kColSettings = 0, kColSitePerms = 1, kColBookmarks = 2, kColPinned = 3, kColHistory = 4, kColDels = 5,
              kColWorkspaces = 6, kColWsTabs = 7, kColCount = 8 };
const char* const kColNames[kColCount] = {"settings", "siteperms", "bookmarks", "pinned", "history", "dels", "workspaces", "wstabs"};

// Collections whose local file holds the full list, so a record missing locally is a deletion.
bool IsFullListCol(int c) {
    return c == kColSettings || c == kColSitePerms || c == kColBookmarks || c == kColPinned ||
           c == kColWorkspaces || c == kColWsTabs;
}

struct Rec {
    std::string h;       // HLC of the last change to this record
    bool d = false;      // tombstone
    bool x = false;      // outbox flag: changed locally, not uploaded yet (never written to cloud files)
    bool m = false;      // local file is not confirmed to hold this record yet (ApplyMerged may have skipped it)
    std::string v;       // settings value / site permissions
    std::string u;       // bookmark, pinned tab, history or workspace-tab URL
    std::string n;       // bookmark title / workspace name
    std::string t;       // history or workspace-tab title
    long long w = 0;     // history visit time (unix seconds) / workspace created or tab added (unix ms)
    std::string ws;      // workspace tab: workspace id
    std::string dev;     // history: device that recorded the visit
    std::string target;  // deletion record: history record id (empty = time range [start, end])
    long long start = 0, end = 0;
};

struct Records {
    std::map<std::string, Rec> col[kColCount];
};

struct Meta {
    std::string uid;
    std::string deviceId;
    long long hlcMs = 0;
    long long hlcCounter = 0;
    long long seq = 0;
    std::vector<std::string> applied; // Drive ids of record files already merged into recs
    Records recs;
    // True right after the store was reset (sign-in, sign-out, account switch). The app writes
    // its built-in defaults to the local files after a sign-in wipe; while fresh, those files
    // are not stamped as edits until the cloud has been listed: if the account already holds
    // record files (or a legacy copy) they are applied, and only an empty account receives the
    // local defaults. Cleared by the first sync that gets past the key and download steps.
    bool fresh = false;
};

long long NowMs() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER u;
    u.LowPart = ft.dwLowDateTime;
    u.HighPart = ft.dwHighDateTime;
    return (long long)((u.QuadPart - 116444736000000000ULL) / 10000ULL);
}

std::string PadNum(long long v, int width, int base) {
    static const char digits[] = "0123456789abcdef";
    std::string s;
    unsigned long long u = v < 0 ? 0 : (unsigned long long)v;
    do { s.push_back(digits[u % (unsigned)base]); u /= (unsigned)base; } while (u);
    while ((int)s.size() < width) s.push_back('0');
    std::reverse(s.begin(), s.end());
    return s;
}

std::string HlcFmt(long long ms, long long counter, const std::string& dev) {
    return PadNum(ms, 13, 10) + "-" + PadNum(counter & 0xFFFFF, 5, 16) + "-" + dev;
}

std::string NextHlc(Meta* m) {
    long long now = NowMs();
    if (now > m->hlcMs) { m->hlcMs = now; m->hlcCounter = 0; }
    else {
        m->hlcCounter++;
        if (m->hlcCounter > 0xFFFFF) { m->hlcMs++; m->hlcCounter = 0; }
    }
    return HlcFmt(m->hlcMs, m->hlcCounter, m->deviceId);
}

std::string CurrentHlc(const Meta& m) { return HlcFmt(m.hlcMs, m.hlcCounter, m.deviceId); }

// Moves this device's clock past every HLC it receives, so later local edits always sort newer.
void HlcObserve(Meta* m, const std::string& h) {
    if (h.size() < 19 || h[13] != '-' || h[19] != '-') return;
    long long ms = 0, counter = 0;
    for (int i = 0; i < 13; ++i) { char c = h[i]; if (c < '0' || c > '9') return; ms = ms * 10 + (c - '0'); }
    for (int i = 14; i < 19; ++i) {
        char c = h[i];
        int dv = (c >= '0' && c <= '9') ? c - '0' : (c >= 'a' && c <= 'f') ? c - 'a' + 10 : (c >= 'A' && c <= 'F') ? c - 'A' + 10 : -1;
        if (dv < 0) return;
        counter = counter * 16 + dv;
    }
    if (ms > m->hlcMs) { m->hlcMs = ms; m->hlcCounter = counter; }
    else if (ms == m->hlcMs && counter > m->hlcCounter) m->hlcCounter = counter;
}

std::string HexOf(const std::string& raw) {
    static const char digits[] = "0123456789abcdef";
    std::string s;
    for (unsigned char c : raw) { s.push_back(digits[c >> 4]); s.push_back(digits[c & 15]); }
    return s;
}

std::string RandomHex(size_t nbytes) {
    unsigned char b[64];
    if (nbytes > sizeof(b)) nbytes = sizeof(b);
    if (!RandomBytes(b, nbytes)) return std::string();
    return HexOf(std::string(reinterpret_cast<const char*>(b), nbytes));
}

// Stable history id: first 16 hex digits of sha256("<when>|<url>"). It does not include the
// device, so a visit pulled from another device hashes to the same id here and is never
// re-stamped as a new visit (the record's "dev" field still names the device that made it).
std::string VisitId(long long w, const std::string& url) {
    std::string dig;
    if (!Sha256(std::to_string(w) + "|" + url, &dig) || dig.size() < 8) return std::string();
    return HexOf(dig.substr(0, 8));
}

std::string RandomRecId(const Meta& m) {
    for (int i = 0; i < 8; ++i) {
        std::string id = RandomHex(8);
        if (id.size() == 16 && m.recs.col[kColDels].find(id) == m.recs.col[kColDels].end()) return id;
    }
    return std::string();
}

std::string SafeStamp() {
    time_t now = time(nullptr);
    struct tm tmv{};
    localtime_s(&tmv, &now);
    char ts[40];
    strftime(ts, sizeof(ts), "%Y-%m-%d %H:%M:%S", &tmv);
    return std::string(ts);
}

// Small local sync log (sync_log.txt, kept under ~32 KB by dropping the oldest half).
void SyncLog(const std::wstring& dataDir, const std::string& line) {
    std::string raw;
    lb::ReadFileUtf8(dataDir + L"\\sync_log.txt", &raw);
    if (raw.size() > 32768) {
        size_t cut = raw.size() - 16384;
        size_t nl = raw.find('\n', cut);
        raw.erase(0, nl == std::string::npos ? raw.size() : nl + 1);
    }
    raw += SafeStamp() + " " + line + "\r\n";
    lb::WriteFileUtf8Atomic(dataDir + L"\\sync_log.txt", raw);
}

// ---------------------------------------------------------------------------
// Record (de)serialization
// ---------------------------------------------------------------------------
js::Value RecToJson(const Rec& r, int col, bool cloud) {
    js::Value o = js::MakeObj();
    js::Set(o, "h", js::MakeStr(r.h));
    if (col == kColSettings || col == kColSitePerms) {
        if (r.d) js::Set(o, "d", js::MakeBool(true));
        else js::Set(o, "v", js::MakeStr(r.v));
    } else if (col == kColBookmarks) {
        if (r.d) js::Set(o, "d", js::MakeBool(true));
        else { js::Set(o, "u", js::MakeStr(r.u)); js::Set(o, "n", js::MakeStr(r.n)); }
    } else if (col == kColPinned) {
        if (r.d) js::Set(o, "d", js::MakeBool(true));
        else js::Set(o, "u", js::MakeStr(r.u));
    } else if (col == kColHistory) {
        js::Set(o, "u", js::MakeStr(r.u));
        js::Set(o, "t", js::MakeStr(r.t));
        js::Set(o, "w", js::MakeNum(r.w));
        js::Set(o, "dev", js::MakeStr(r.dev));
    } else if (col == kColWorkspaces) {
        if (r.d) js::Set(o, "d", js::MakeBool(true));
        else { js::Set(o, "n", js::MakeStr(r.n)); js::Set(o, "w", js::MakeNum(r.w)); }
    } else if (col == kColWsTabs) {
        // A page closed (or navigated away from) in its workspace window becomes a tombstone, so
        // the removal reaches every device instead of the tab reappearing on the next sync.
        if (r.d) js::Set(o, "d", js::MakeBool(true));
        else {
            js::Set(o, "ws", js::MakeStr(r.ws));
            js::Set(o, "u", js::MakeStr(r.u));
            js::Set(o, "t", js::MakeStr(r.t));
            js::Set(o, "w", js::MakeNum(r.w));
        }
    } else {
        js::Set(o, "target", js::MakeStr(r.target));
        if (r.target.empty()) {
            js::Set(o, "start", js::MakeNum(r.start));
            js::Set(o, "end", js::MakeNum(r.end));
        }
    }
    if (!cloud && r.x) js::Set(o, "x", js::MakeBool(true));
    if (!cloud && r.m) js::Set(o, "m", js::MakeBool(true));
    return o;
}

Rec RecFromJson(const js::Value& v, int col) {
    Rec r;
    if (v.type != js::Value::Obj) return r;
    r.h = js::Str(v, "h");
    r.d = js::Bool(v, "d", false);
    r.x = js::Bool(v, "x", false);
    r.m = js::Bool(v, "m", false);
    if (col == kColSettings || col == kColSitePerms) {
        r.v = js::Str(v, "v");
    } else if (col == kColBookmarks) {
        r.u = js::Str(v, "u");
        r.n = js::Str(v, "n");
    } else if (col == kColPinned) {
        r.u = js::Str(v, "u");
    } else if (col == kColHistory) {
        r.u = js::Str(v, "u");
        r.t = js::Str(v, "t");
        r.w = js::Num(v, "w", 0);
        r.dev = js::Str(v, "dev");
        if (r.t.empty()) r.t = r.u;
    } else if (col == kColWorkspaces) {
        r.n = js::Str(v, "n");
        r.w = js::Num(v, "w", 0);
    } else if (col == kColWsTabs) {
        r.ws = js::Str(v, "ws");
        r.u = js::Str(v, "u");
        r.t = js::Str(v, "t");
        r.w = js::Num(v, "w", 0);
    } else {
        r.target = js::Str(v, "target");
        r.start = js::Num(v, "start", 0);
        r.end = js::Num(v, "end", 0);
    }
    return r;
}

js::Value RecordsToJson(const Records& recs, bool cloud) {
    js::Value o = js::MakeObj();
    for (int c = 0; c < kColCount; ++c) {
        js::Value m = js::MakeObj();
        for (const auto& kv : recs.col[c]) {
            if (kv.first.empty()) continue;
            js::Set(m, kv.first, RecToJson(kv.second, c, cloud));
        }
        js::Set(o, kColNames[c], std::move(m));
    }
    return o;
}

// Outbox view: only the records changed locally since the last successful upload.
js::Value DirtyRecordsToJson(const Records& recs) {
    js::Value o = js::MakeObj();
    for (int c = 0; c < kColCount; ++c) {
        js::Value m = js::MakeObj();
        for (const auto& kv : recs.col[c]) {
            if (kv.first.empty() || !kv.second.x) continue;
            js::Set(m, kv.first, RecToJson(kv.second, c, true));
        }
        js::Set(o, kColNames[c], std::move(m));
    }
    return o;
}

void RecordsFromJson(const js::Value& v, int col, std::map<std::string, Rec>* out) {
    out->clear();
    if (v.type != js::Value::Obj) return;
    for (const auto& kv : v.obj) {
        if (kv.first.empty() || kv.second.type != js::Value::Obj) continue;
        Rec r = RecFromJson(kv.second, col);
        if (r.h.empty()) continue;
        (*out)[kv.first] = r;
    }
}

void RecordsFromDocJson(const js::Value& doc, Records* out) {
    for (int c = 0; c < kColCount; ++c) out->col[c].clear();
    const js::Value* r = js::Member(doc, "records");
    if (!r || r->type != js::Value::Obj) return;
    for (int c = 0; c < kColCount; ++c) {
        const js::Value* m = js::Member(*r, kColNames[c]);
        if (m) RecordsFromJson(*m, c, &out->col[c]);
    }
}

bool HasDirty(const Records& recs) {
    for (int c = 0; c < kColCount; ++c)
        for (const auto& kv : recs.col[c]) if (kv.second.x) return true;
    return false;
}

void ClearDirty(Records* recs) {
    for (int c = 0; c < kColCount; ++c)
        for (auto& kv : recs->col[c]) kv.second.x = false;
}

// ---------------------------------------------------------------------------
// sync_meta.json: this device's record store + HLC + outbox
// ---------------------------------------------------------------------------
void ResetMeta(Meta* m) {
    m->uid.clear();
    m->hlcMs = 0;
    m->hlcCounter = 0;
    m->seq = 0;
    m->applied.clear();
    m->recs = Records();
    m->fresh = true;
}

Meta LoadMeta(const std::wstring& dataDir) {
    Meta m;
    std::string raw;
    if (!lb::ReadFileUtf8(dataDir + L"\\sync_meta.json", &raw)) return m;
    js::Value v;
    if (!js::Parse(raw, &v) || v.type != js::Value::Obj) return m;
    m.uid = js::Str(v, "uid");
    m.deviceId = js::Str(v, "deviceId");
    m.hlcMs = js::Num(v, "hlcMs", 0);
    m.hlcCounter = js::Num(v, "hlcCounter", 0);
    m.seq = js::Num(v, "seq", 0);
    m.fresh = js::Bool(v, "fresh", false);
    if (const js::Value* a = js::Member(v, "applied")) {
        if (a->type == js::Value::Arr) {
            for (const auto& x : a->arr) if (x.type == js::Value::Str && !x.s.empty()) m.applied.push_back(x.s);
        }
    }
    // Collections live at the top level of sync_meta.json (see SaveMeta), not under "records".
    for (int c = 0; c < kColCount; ++c) {
        if (const js::Value* col = js::Member(v, kColNames[c])) RecordsFromJson(*col, c, &m.recs.col[c]);
    }
    return m;
}

bool SaveMeta(const std::wstring& dataDir, const Meta& m) {
    js::Value v = js::MakeObj();
    js::Set(v, "version", js::MakeNum(1));
    js::Set(v, "uid", js::MakeStr(m.uid));
    js::Set(v, "deviceId", js::MakeStr(m.deviceId));
    js::Set(v, "hlcMs", js::MakeNum(m.hlcMs));
    js::Set(v, "hlcCounter", js::MakeNum(m.hlcCounter));
    js::Set(v, "seq", js::MakeNum(m.seq));
    js::Value ap = js::MakeArr();
    for (const auto& id : m.applied) ap.arr.push_back(js::MakeStr(id));
    js::Set(v, "applied", std::move(ap));
    if (m.fresh) js::Set(v, "fresh", js::MakeBool(true));
    // Collections live at the top level, like inside a cloud file, so RecordsFromDocJson reads them.
    js::Value recs = RecordsToJson(m.recs, false);
    for (auto& p : recs.obj) js::Set(v, p.first, std::move(p.second));
    return lb::WriteFileUtf8Atomic(dataDir + L"\\sync_meta.json", js::Dump(v));
}

// ---------------------------------------------------------------------------
// Drive helpers for the record layout
// ---------------------------------------------------------------------------
struct DriveEntry {
    std::string id, name, modified;
};

bool DriveListAll(const Config& cfg, State* s, std::vector<DriveEntry>* out, std::string* error) {
    out->clear();
    for (int attempt = 0; attempt < 2; ++attempt) {
        std::string pageToken;
        std::vector<DriveEntry> acc;
        bool retry = false;
        for (int page = 0; page < 100; ++page) {
            if (!EnsureAccessToken(cfg, s, error)) return false;
            std::string url = cfg.driveApiBase + "/drive/v3/files?spaces=appDataFolder&q=" + UrlEnc("trashed=false") +
                              "&fields=" + UrlEnc("nextPageToken,files(id,name,modifiedTime,size)") + "&pageSize=1000";
            if (!pageToken.empty()) url += "&pageToken=" + UrlEnc(pageToken);
            HttpResponse r = HttpRequest("GET", url, {{"Authorization", "Bearer " + s->gAccess}, {"Accept", "application/json"}}, "", 25000, true);
            if (r.status == 401 && attempt == 0) { s->gExpires = 0; retry = true; break; }
            if (!r.Ok()) { if (error) *error = "Drive: " + ErrorFromResponse(r); return false; }
            js::Value v;
            if (!js::Parse(r.body, &v)) { if (error) *error = "Drive returned an unreadable file list"; return false; }
            const js::Value* files = js::Member(v, "files");
            if (files && files->type == js::Value::Arr) {
                for (const auto& f : files->arr) {
                    if (f.type != js::Value::Obj) continue;
                    DriveEntry e;
                    e.id = js::Str(f, "id");
                    e.name = js::Str(f, "name");
                    e.modified = js::Str(f, "modifiedTime");
                    if (!e.id.empty() && !e.name.empty()) acc.push_back(std::move(e));
                }
            }
            pageToken = js::Str(v, "nextPageToken");
            if (pageToken.empty()) break;
        }
        if (!retry) { *out = std::move(acc); return true; }
    }
    if (error) *error = "Drive: could not list the app folder";
    return false;
}

// Deletes a Drive file. A file that is already gone (404) counts as deleted.
bool DriveDelete(const Config& cfg, State* s, const std::string& fileId, std::string* error) {
    if (fileId.empty()) return true;
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (!EnsureAccessToken(cfg, s, error)) return false;
        std::string url = cfg.driveApiBase + "/drive/v3/files/" + UrlEnc(fileId);
        HttpResponse r = HttpRequest("DELETE", url, {{"Authorization", "Bearer " + s->gAccess}, {"Accept", "application/json"}}, "", 25000, true);
        if (r.status == 401 && attempt == 0) { s->gExpires = 0; continue; }
        if (r.Ok() || r.status == 404) return true;
        if (error) *error = "Drive delete failed: " + ErrorFromResponse(r);
        return false;
    }
    return false;
}

// Makes sure s->encKey holds this account's raw key: uses the local copy when present, otherwise
// takes blake-key.json from the folder listing and unwraps it with the signed-in account. A
// missing key file is not an error here (s->encKey stays empty, s->keyFileId empty); a damaged
// or tampered file is.
bool EnsureAccountKey(const Config& cfg, State* s, const std::vector<DriveEntry>& files, std::string* error) {
    std::string id;
    for (const auto& f : files) if (f.name == kKeyFileName) { id = f.id; break; }
    s->keyFileId = id;
    if (s->encKey.size() == kKeyBytes) return true;
    if (id.empty()) {
        // No key on this device and no key file in Drive. Record files are always encrypted, so if
        // any exist the cloud copy cannot be read; stop before anything is uploaded or deleted.
        // A folder that only holds a legacy document is left to the legacy migration below.
        for (const auto& f : files) {
            if (f.name.size() > 8 && f.name.compare(f.name.size() - 4, 4, kEncSuffix) == 0 &&
                (f.name.compare(0, 4, kChgPrefix) == 0 || f.name.compare(0, 5, kSnapPrefix) == 0)) {
                *error = "The account key file (blake-key.json) is missing from your Google Drive app folder, so the encrypted cloud copy cannot be read. Local data was left untouched.";
                return false;
            }
        }
        return true;
    }
    std::string content, key;
    if (!DriveDownload(cfg, s, id, &content, error)) return false;
    if (!UnwrapAccountKey(s->uid, s->email, content, &key, error)) return false;
    s->encKey = key;
    return true;
}

// ---------------------------------------------------------------------------
// Merge / stamp / caps / prune / materialize
// ---------------------------------------------------------------------------
long long MaxRangeEnd(const Meta& m) {
    long long mx = 0;
    for (const auto& kv : m.recs.col[kColDels]) {
        const Rec& d = kv.second;
        if (d.target.empty() && d.end > mx) mx = d.end;
    }
    return mx;
}

// Merges a batch of remote records into the store: a remote record replaces the local one only
// when its HLC is newer. Records changed locally and not uploaded yet keep winning when their
// HLC is newer, and are superseded when the remote edit is newer. History deletion records are
// merged first so they also cover visits that arrive in the same batch.
void ApplyRemoteRecords(Meta* m, const Records& remote, long long nowSec) {
    Records& store = m->recs;
    for (const auto& kv : remote.col[kColDels]) {
        const Rec& r = kv.second;
        if (r.h.empty()) continue;
        HlcObserve(m, r.h);
        auto it = store.col[kColDels].find(kv.first);
        if (it == store.col[kColDels].end()) {
            Rec n = r; n.x = false; store.col[kColDels][kv.first] = n;
        } else if (r.h > it->second.h) {
            Rec n = r; n.x = false; it->second = n;
        }
    }
    // Settle stored visits against every deletion record.
    for (const auto& kv : store.col[kColDels]) {
        const Rec& d = kv.second;
        if (d.target.empty()) {
            for (auto it = store.col[kColHistory].begin(); it != store.col[kColHistory].end();) {
                const Rec& h = it->second;
                if (h.w >= d.start && h.w <= d.end && h.h < d.h) it = store.col[kColHistory].erase(it);
                else ++it;
            }
        } else {
            auto it = store.col[kColHistory].find(d.target);
            if (it != store.col[kColHistory].end() && it->second.h < d.h) store.col[kColHistory].erase(it);
        }
    }
    const long long maxEnd = MaxRangeEnd(*m);
    const long long cutoff = nowSec - kHistoryRetentionSec;
    for (const auto& kv : remote.col[kColHistory]) {
        const Rec& r = kv.second;
        if (r.h.empty()) continue;
        HlcObserve(m, r.h);
        if (r.u.empty() || r.w <= 0 || r.w <= maxEnd || r.w < cutoff) continue;
        bool killed = false;
        for (const auto& dk : store.col[kColDels]) {
            const Rec& d = dk.second;
            if (d.h <= r.h) continue;
            if (d.target == kv.first || (d.target.empty() && r.w >= d.start && r.w <= d.end)) { killed = true; break; }
        }
        if (killed) continue;
        auto it = store.col[kColHistory].find(kv.first);
        if (it == store.col[kColHistory].end()) {
            Rec n = r; n.x = false; store.col[kColHistory][kv.first] = n;
        } else if (r.h > it->second.h) {
            Rec n = r; n.x = false; it->second = n;
        }
    }
    for (int c = 0; c < kColCount; ++c) {
        if (c == kColHistory || c == kColDels) continue;
        for (const auto& kv : remote.col[c]) {
            const Rec& r = kv.second;
            if (r.h.empty()) continue;
            HlcObserve(m, r.h);
            auto it = store.col[c].find(kv.first);
            if (it == store.col[c].end()) {
                Rec n = r; n.x = false; store.col[c][kv.first] = n;
            } else if (r.h > it->second.h) {
                Rec n = r; n.x = false; it->second = n;
            }
        }
    }
}

// One live record of the "local file is the full list" collections, compared against the
// local snapshot. Returns false when the record is not (or not yet) present locally.
bool LocalMatches(const Snapshot& local, int col, const std::string& id, const Rec& r) {
    if (col == kColSettings || col == kColSitePerms) {
        const std::map<std::string, std::string>& src = col == kColSettings ? local.settings : local.siteperms;
        auto it = src.find(id);
        return it != src.end() && it->second == r.v;
    }
    if (col == kColBookmarks) {
        for (const auto& e : local.bookmarks) if (e.u == id) return e.n == r.n;
        return false;
    }
    if (col == kColWorkspaces) {
        for (const auto& e : local.workspaces) if (e.id == id) return e.name == r.n && e.created == r.w;
        return false;
    }
    if (col == kColWsTabs) {
        std::string cid = WsTabId(r.ws, r.u);
        if (cid.empty() || cid != id) return false;
        for (const auto& e : local.wstabs) if (e.cid == id) return e.t == r.t;
        return false;
    }
    for (const auto& u : local.pinned) if (u == id) return true;
    return false;
}

// Diffs the local files against the store and turns every local change into an outbox record
// with a fresh HLC. For the four collections whose local file holds the full list, a live record
// that disappeared locally becomes a tombstone. A record flagged m (it holds a merged change the
// local file may not have received yet because an apply was skipped) is never mistaken for a
// local edit or deletion: it is simply re-offered to the next apply.
// History is append-only locally; clearing it creates a single time-range deletion record.
void StampLocal(Meta* m, const Snapshot& local, long long pending, long long nowSec, bool* historyClearedOut) {
    Records& store = m->recs;
    *historyClearedOut = false;

    // Settings and site permissions (key -> value).
    for (int c = kColSettings; c <= kColSitePerms; ++c) {
        const std::map<std::string, std::string>& src = c == kColSettings ? local.settings : local.siteperms;
        auto& col = store.col[c];
        for (const auto& kv : src) {
            auto it = col.find(kv.first);
            if (it == col.end()) {
                Rec r; r.h = NextHlc(m); r.v = kv.second; r.x = true; col[kv.first] = r;
            } else if (it->second.d) {
                Rec& r = it->second; r.h = NextHlc(m); r.d = false; r.v = kv.second; r.x = true; r.m = false;
            } else if (it->second.v != kv.second) {
                if (it->second.m && !it->second.x) continue; // local file has not caught up yet
                Rec& r = it->second; r.h = NextHlc(m); r.v = kv.second; r.x = true; r.m = false;
            }
        }
        for (auto& kv : col) {
            Rec& r = kv.second;
            if (r.d) continue;
            const std::map<std::string, std::string>& src2 = src;
            if (src2.find(kv.first) == src2.end()) {
                if (r.m && !r.x) continue; // merged value never reached the local file; offer it again
                r.h = NextHlc(m); r.d = true; r.v.clear(); r.x = true; r.m = false;
            }
        }
    }

    // Bookmarks (url -> title).
    {
        std::map<std::string, std::string> src;
        for (const auto& e : local.bookmarks) if (src.find(e.u) == src.end()) src[e.u] = e.n;
        auto& col = store.col[kColBookmarks];
        for (const auto& kv : src) {
            auto it = col.find(kv.first);
            if (it == col.end()) {
                Rec r; r.h = NextHlc(m); r.u = kv.first; r.n = kv.second; r.x = true; col[kv.first] = r;
            } else if (it->second.d) {
                Rec& r = it->second; r.h = NextHlc(m); r.d = false; r.u = kv.first; r.n = kv.second; r.x = true; r.m = false;
            } else if (it->second.n != kv.second) {
                if (it->second.m && !it->second.x) continue;
                Rec& r = it->second; r.h = NextHlc(m); r.n = kv.second; r.x = true; r.m = false;
            }
        }
        for (auto& kv : col) {
            Rec& r = kv.second;
            if (r.d) continue;
            if (src.find(kv.first) == src.end()) {
                if (r.m && !r.x) continue;
                r.h = NextHlc(m); r.d = true; r.u.clear(); r.n.clear(); r.x = true; r.m = false;
            }
        }
    }

    // Pinned tabs (url).
    {
        std::set<std::string> src(local.pinned.begin(), local.pinned.end());
        auto& col = store.col[kColPinned];
        for (const auto& u : src) {
            auto it = col.find(u);
            if (it == col.end()) {
                Rec r; r.h = NextHlc(m); r.u = u; r.x = true; col[u] = r;
            } else if (it->second.d) {
                Rec& r = it->second; r.h = NextHlc(m); r.d = false; r.u = u; r.x = true; r.m = false;
            }
        }
        for (auto& kv : col) {
            Rec& r = kv.second;
            if (r.d) continue;
            if (src.find(kv.first) == src.end()) {
                if (r.m && !r.x) continue;
                r.h = NextHlc(m); r.d = true; r.u.clear(); r.x = true; r.m = false;
            }
        }
    }

    // Workspaces (id -> name, created ms). Metadata is LWW by HLC. The local file is the full
    // list, so a workspace that disappeared locally becomes a tombstone. Its tab records are
    // left as they are: they are hidden while the workspace is not live (Materialize), and a
    // workspace window stamps its own tabs' update/delete changes anyway.
    {
        auto& col = store.col[kColWorkspaces];
        std::set<std::string> src;
        for (const auto& e : local.workspaces) {
            src.insert(e.id);
            auto it = col.find(e.id);
            if (it == col.end()) {
                Rec r; r.h = NextHlc(m); r.n = e.name; r.w = e.created; r.x = true; col[e.id] = r;
            } else if (it->second.d) {
                Rec& r = it->second; r.h = NextHlc(m); r.d = false; r.n = e.name; r.w = e.created; r.x = true; r.m = false;
            } else if (it->second.n != e.name || it->second.w != e.created) {
                if (it->second.m && !it->second.x) continue; // local file has not caught up yet
                Rec& r = it->second; r.h = NextHlc(m); r.n = e.name; r.w = e.created; r.x = true; r.m = false;
            }
        }
        for (auto& kv : col) {
            Rec& r = kv.second;
            if (r.d) continue;
            if (!src.count(kv.first)) {
                if (r.m && !r.x) continue;
                r.h = NextHlc(m); r.d = true; r.n.clear(); r.w = 0; r.x = true; r.m = false;
            }
        }
    }

    // Workspace tabs (workspace id + url -> title, added ms): the local file holds the full set of
    // pages open in each workspace window, so it is reconciled like bookmarks. Records are keyed
    // by the content hash of (workspace, url), so a page open on two devices is one record and
    // exact duplicates collapse on their own. A page that is no longer open locally becomes a
    // tombstone (closing a tab removes it everywhere); opening the page again resurrects the
    // record with a fresh HLC, so the newest action always wins.
    {
        auto& col = store.col[kColWsTabs];
        std::set<std::string> src;
        for (const auto& e : local.wstabs) {
            std::string cid = WsTabId(e.ws, e.u);
            if (cid.empty()) continue;
            if (!src.insert(cid).second) continue;
            auto it = col.find(cid);
            if (it == col.end()) {
                Rec r; r.h = NextHlc(m); r.ws = e.ws; r.u = e.u; r.t = e.t; r.w = e.w; r.x = true; col[cid] = r;
            } else if (it->second.d) {
                // The record is a tombstone: either the page was opened again after a local
                // removal (resurrect it), or a removal from another device has not reached the
                // local file yet (flag m, see UpdatePendingApply). In the second case keep the
                // tombstone so the next apply removes the line instead of the page coming back.
                if (it->second.m) continue;
                Rec& r = it->second; r.h = NextHlc(m); r.d = false; r.ws = e.ws; r.u = e.u; r.t = e.t; r.w = e.w; r.x = true; r.m = false;
            } else {
                Rec& r = it->second;
                if (r.u != e.u && WsBetterUrlA(e.u, r.u)) {
                    // Same page saved under another URL variant (e.g. http vs https): move the
                    // record to the preferred variant so both devices converge on one URL.
                    r.h = NextHlc(m); r.ws = e.ws; r.u = e.u; r.x = true; r.m = false;
                    if (WsTitleUseful(e.t, e.u)) r.t = e.t;
                } else if (r.t != e.t) {
                    if (r.m && !r.x) continue;                    // merged title has not reached the local file yet
                    if (!WsTitleUseful(e.t, e.u)) continue;       // placeholder titles never replace a saved one
                    r.h = NextHlc(m); r.ws = e.ws; r.u = e.u; r.t = e.t; r.x = true; r.m = false;
                }
            }
        }
        // Pages that were closed locally: tombstone their records (a merged record that never
        // reached the local file yet is re-offered instead, see bookmarks above).
        for (auto& kv : col) {
            Rec& r = kv.second;
            if (r.d) continue;
            if (src.find(kv.first) == src.end()) {
                if (r.m && !r.x) continue;
                r.h = NextHlc(m); r.d = true; r.ws.clear(); r.u.clear(); r.t.clear(); r.w = 0; r.x = true; r.m = false;
            }
        }
    }

    // History: a pending "history cleared" marker newer than every known range deletion becomes
    // one new range deletion record covering [0, marker].
    long long maxEnd = MaxRangeEnd(*m);
    if (pending > maxEnd) {
        std::string id = RandomRecId(*m);
        if (!id.empty()) {
            Rec d; d.h = NextHlc(m); d.start = 0; d.end = pending; d.x = true;
            store.col[kColDels][id] = d;
            *historyClearedOut = true;
            maxEnd = pending;
        }
    }
    const long long cutoff = nowSec - kHistoryRetentionSec;
    for (const auto& e : local.history) {
        if (e.w <= maxEnd || e.w < cutoff) continue;
        std::string id = VisitId(e.w, e.u);
        if (id.empty()) continue;
        auto it = store.col[kColHistory].find(id);
        if (it == store.col[kColHistory].end()) {
            Rec r; r.h = NextHlc(m); r.u = e.u; r.t = e.t; r.w = e.w; r.dev = m->deviceId; r.x = true;
            store.col[kColHistory][id] = r;
        } else if (!it->second.x && it->second.t != e.t) {
            it->second.t = e.t;
            it->second.h = NextHlc(m);
            it->second.x = true;
        }
    }
}

// After all merges: for the full-list collections, flag every live record whose value the local
// snapshot does not hold (so the next sync knows an apply has not landed yet).
void UpdatePendingApply(Meta* m, const Snapshot& local) {
    for (int c = 0; c < kColCount; ++c) {
        if (!IsFullListCol(c)) continue;
        for (auto& kv : m->recs.col[c]) {
            Rec& r = kv.second;
            if (r.d) {
                // Tombstones are not "pending" for most collections. A workspace-tab tombstone
                // that is still listed in the local file (a removal from another device that has
                // not been applied yet) is flagged m so StampLocal re-offers the removal instead
                // of mistaking the stale line for the page being opened again.
                if (c == kColWsTabs) {
                    bool present = false;
                    for (const auto& e : local.wstabs) if (e.cid == kv.first) { present = true; break; }
                    r.m = present;
                } else {
                    r.m = false;
                }
                continue;
            }
            r.m = !LocalMatches(local, c, kv.first, r);
        }
    }
}

// Imports a legacy single-document snapshot (plaintext or encrypted, old or current format).
// HLCs are derived deterministically from the document's updatedAt so every record has its own
// clock value and later local edits always sort above them.
void ImportLegacy(Meta* m, const Snapshot& snap, long long updatedAtSec, long long nowSec) {
    long long baseMs = updatedAtSec > 0 ? updatedAtSec * 1000 : nowSec * 1000;
    long long idx = 0;
    auto H = [&]() { std::string h = HlcFmt(baseMs, idx, kHlcZeroDev); idx++; HlcObserve(m, h); return h; };
    Records rem;
    for (const auto& kv : snap.settings) { Rec r; r.h = H(); r.v = kv.second; rem.col[kColSettings][kv.first] = r; }
    for (const auto& kv : snap.siteperms) { Rec r; r.h = H(); r.v = kv.second; rem.col[kColSitePerms][kv.first] = r; }
    for (const auto& e : snap.bookmarks) { Rec r; r.h = H(); r.u = e.u; r.n = e.n; rem.col[kColBookmarks][e.u] = r; }
    for (const auto& u : snap.pinned) { Rec r; r.h = H(); r.u = u; rem.col[kColPinned][u] = r; }
    if (snap.histCleared > 0) {
        std::string id = RandomRecId(*m);
        if (!id.empty()) {
            Rec d; d.h = H(); d.start = 0; d.end = snap.histCleared;
            rem.col[kColDels][id] = d;
        }
    }
    for (const auto& e : snap.history) {
        if (e.w <= snap.histCleared) continue;
        std::string id = VisitId(e.w, e.u);
        if (id.empty() || rem.col[kColHistory].count(id)) continue;
        Rec r; r.h = H(); r.u = e.u; r.t = e.t; r.w = e.w; r.dev = m->deviceId;
        rem.col[kColHistory][id] = r;
    }
    ApplyRemoteRecords(m, rem, nowSec);
}

// Keeps the live set within the app's caps deterministically: the oldest records (by HLC) stay,
// newer overflow records become tombstones with a fresh HLC (and are uploaded like any edit).
void CapCollection(Meta* m, int col, size_t cap) {
    auto& c = m->recs.col[col];
    std::vector<std::pair<std::string, std::string>> live;
    for (const auto& kv : c) if (!kv.second.d) live.push_back({kv.second.h, kv.first});
    if (live.size() <= cap) return;
    std::sort(live.begin(), live.end());
    for (size_t i = cap; i < live.size(); ++i) {
        Rec& r = c[live[i].second];
        r.h = NextHlc(m);
        r.d = true;
        r.x = true;
        r.v.clear();
        r.u.clear();
        r.n.clear();
    }
}

void EnforceCaps(Meta* m) {
    CapCollection(m, kColBookmarks, kMaxBookmarks);
    CapCollection(m, kColPinned, kMaxPinned);
}

// Drops stored visits that are deleted by a range deletion, older than the 90-day window, or
// beyond the 2000 newest live visits. Removal here is local housekeeping, not a deletion record.
void PruneHistory(Meta* m, long long nowSec) {
    const long long maxEnd = MaxRangeEnd(*m);
    const long long cutoff = nowSec - kHistoryRetentionSec;
    auto& h = m->recs.col[kColHistory];
    for (auto it = h.begin(); it != h.end();) {
        const Rec& r = it->second;
        if (r.w <= maxEnd || r.w < cutoff) it = h.erase(it);
        else ++it;
    }
    if (h.size() > kMaxHistoryLive) {
        std::vector<std::pair<long long, std::string>> byAge;
        for (const auto& kv : h) byAge.push_back({kv.second.w, kv.first});
        std::sort(byAge.begin(), byAge.end());
        size_t drop = h.size() - kMaxHistoryLive;
        for (size_t i = 0; i < drop; ++i) h.erase(byAge[i].second);
    }
}

// Builds the Snapshot the app sees: live records only, caps applied, history newest first.
Snapshot Materialize(const Meta& m, long long histCleared) {
    Snapshot s;
    s.histCleared = histCleared;
    for (const auto& kv : m.recs.col[kColSettings]) if (!kv.second.d) s.settings[kv.first] = kv.second.v;
    for (const auto& kv : m.recs.col[kColSitePerms]) if (!kv.second.d) s.siteperms[kv.first] = kv.second.v;

    std::vector<std::pair<std::string, std::string>> order;
    for (const auto& kv : m.recs.col[kColBookmarks]) if (!kv.second.d) order.push_back({kv.second.h, kv.first});
    std::sort(order.begin(), order.end());
    for (size_t i = 0; i < order.size() && i < kMaxBookmarks; ++i) {
        const Rec& r = m.recs.col[kColBookmarks].find(order[i].second)->second;
        s.bookmarks.push_back({r.u.empty() ? order[i].second : r.u, r.n});
    }
    order.clear();
    for (const auto& kv : m.recs.col[kColPinned]) if (!kv.second.d) order.push_back({kv.second.h, kv.first});
    std::sort(order.begin(), order.end());
    for (size_t i = 0; i < order.size() && i < kMaxPinned; ++i) {
        const Rec& r = m.recs.col[kColPinned].find(order[i].second)->second;
        s.pinned.push_back(r.u.empty() ? order[i].second : r.u);
    }

    // Workspaces: live metadata only, oldest first (created, id) — the order workspaces.txt uses.
    for (const auto& kv : m.recs.col[kColWorkspaces]) {
        const Rec& r = kv.second;
        if (r.d || !IsHexId16(kv.first) || r.w <= 0) continue;
        s.workspaces.push_back({kv.first, r.n, r.w});
    }
    std::sort(s.workspaces.begin(), s.workspaces.end(), [](const WsInfo& a, const WsInfo& b) {
        if (a.created != b.created) return a.created < b.created;
        return a.id < b.id;
    });
    // Workspace tabs: live records under a live workspace, one per (workspace, canonical page)
    // content id — records are regrouped by the id recomputed from their URL, so legacy records
    // saved under an older URL variant merge into the same tab. The newest HLC supplies the
    // title and added time; the preferred URL variant (https, then smaller string) is used.
    // Ordered by (added, id).
    {
        std::set<std::string> liveWs;
        for (const auto& w : s.workspaces) liveWs.insert(w.id);
        std::map<std::string, const Rec*> best;
        std::map<std::string, std::string> bestUrl;
        for (const auto& kv : m.recs.col[kColWsTabs]) {
            const Rec& r = kv.second;
            if (r.d || !liveWs.count(r.ws) || !IsHttpUrlA(r.u) || r.w <= 0) continue;
            std::string cid = WsTabId(r.ws, r.u);
            if (cid.empty()) continue;
            auto it = best.find(cid);
            if (it == best.end()) {
                best[cid] = &r;
                bestUrl[cid] = r.u;
                continue;
            }
            if (r.h > it->second->h) best[cid] = &r;
            if (WsBetterUrlA(r.u, bestUrl[cid])) bestUrl[cid] = r.u;
        }
        for (const auto& kv : best) s.wstabs.push_back({kv.second->ws, bestUrl[kv.first], kv.second->t, kv.first, kv.second->w});
        std::sort(s.wstabs.begin(), s.wstabs.end(), [](const WsTab& a, const WsTab& b) {
            if (a.w != b.w) return a.w < b.w;
            if (a.cid != b.cid) return a.cid < b.cid;
            return a.u < b.u;
        });
    }

    const long long maxEnd = MaxRangeEnd(m);
    const long long cutoff = (long long)time(nullptr) - kHistoryRetentionSec;
    struct HV { long long w; std::string h, u, t; };
    std::vector<HV> hv;
    for (const auto& kv : m.recs.col[kColHistory]) {
        const Rec& r = kv.second;
        if (r.d || r.u.empty() || r.w <= 0 || r.w <= maxEnd || r.w < cutoff) continue;
        hv.push_back({r.w, r.h, r.u, r.t});
    }
    std::sort(hv.begin(), hv.end(), [](const HV& a, const HV& b) {
        if (a.w != b.w) return a.w > b.w;
        if (a.h != b.h) return a.h > b.h;
        return a.u < b.u;
    });
    if (hv.size() > kMaxHistoryLocal) hv.resize(kMaxHistoryLocal);
    for (const auto& x : hv) s.history.push_back({x.w, x.u, x.t});
    return s;
}

// Parses the decrypted inner document of a change or snapshot file and checks the schema.
// Returns false with a message on malformed data or a format written by a newer Blake.
bool ParseRecordsDoc(const std::string& plain, const std::string& expectKind, Records* recs, std::string* error) {
    js::Value doc;
    if (!js::Parse(plain, &doc) || doc.type != js::Value::Obj || js::Str(doc, "format") != kRecordsFormat) {
        *error = "The cloud copy has an unexpected format; local data was left untouched";
        return false;
    }
    long long schema = js::Num(doc, "schema", 0);
    if (schema > kRecordSchema) {
        *error = "The cloud copy was written by a newer version of Blake (sync format " + std::to_string(schema) +
                 "). Update Blake to sync again; nothing was changed or deleted.";
        return false;
    }
    if (schema < 1 || js::Str(doc, "kind") != expectKind) {
        *error = "The cloud copy has an unexpected format; local data was left untouched";
        return false;
    }
    const js::Value* r = js::Member(doc, "records");
    if (!r || r->type != js::Value::Obj) {
        *error = "The cloud copy has an unexpected format; local data was left untouched";
        return false;
    }
    RecordsFromDocJson(doc, recs);
    return true;
}

// ---------------------------------------------------------------------------
// Job implementations
// ---------------------------------------------------------------------------
bool DoSync(const Config& cfg, const std::wstring& dataDir, State* s, std::string* message, bool* dataChanged,
            std::string* localSnapOut, std::string* mergedSnapOut) {
    *dataChanged = false;
    localSnapOut->clear();
    mergedSnapOut->clear();
    auto fail = [&](const std::string& msg) {
        *message = msg;
        s->lastError = msg;
        SaveState(dataDir, *s);
        SyncLog(dataDir, "sync failed: " + msg);
        return false;
    };
    if (!EnsureAccessToken(cfg, s, message)) return fail(message->empty() ? std::string("Google sign-in expired") : *message);

    const long long nowSec = (long long)time(nullptr);

    // 1) Local collections (plus a pending "history cleared" marker, if any) and this device's
    //    record store. Local changes become outbox records before anything is downloaded, so a
    //    failed sync never loses them.
    long long pending = ReadPendingCleared(dataDir);
    Snapshot local = ReadLocalSnapshot(dataDir, pending);
    *localSnapOut = SnapshotDump(local);

    Meta m = LoadMeta(dataDir);
    if (m.deviceId.size() != 12) {
        std::string d = RandomHex(6);
        if (d.size() != 12) return fail("Could not create a device id");
        m.deviceId = d;
    }
    if (m.uid != s->uid) ResetMeta(&m);
    m.uid = s->uid;
    SyncLog(dataDir, "sync start (device " + m.deviceId + ", uid " + s->uid + ")");

    // A freshly reset store is not stamped yet: the local files may hold the app's built-in
    // defaults written after a sign-in wipe, which must never beat an existing cloud copy.
    bool clearedNow = false;
    const bool wasFresh = m.fresh;
    if (!wasFresh) StampLocal(&m, local, pending, nowSec, &clearedNow);

    // 2) List the hidden app folder and classify the files.
    std::vector<DriveEntry> files;
    if (!DriveListAll(cfg, s, &files, message)) return fail(*message);
    std::vector<DriveEntry> chgFiles, snapFiles;
    DriveEntry keyFile, legacyFile;
    for (const auto& f : files) {
        if (f.name == kKeyFileName) { if (keyFile.id.empty()) keyFile = f; }
        else if (f.name == kDriveFileName) { if (legacyFile.id.empty()) legacyFile = f; }
        else if (f.name.size() > 8 && f.name.compare(0, 4, kChgPrefix) == 0 && f.name.compare(f.name.size() - 4, 4, kEncSuffix) == 0) chgFiles.push_back(f);
        else if (f.name.size() > 9 && f.name.compare(0, 5, kSnapPrefix) == 0 && f.name.compare(f.name.size() - 4, 4, kEncSuffix) == 0) snapFiles.push_back(f);
    }
    SyncLog(dataDir, "cloud: " + std::to_string(chgFiles.size()) + " change file(s), " + std::to_string(snapFiles.size()) + " snapshot(s), legacy " +
                          (legacyFile.id.empty() ? "no" : "yes") + ", key file " + (keyFile.id.empty() ? "no" : "yes"));

    // 3) Account key (auto-generated on first use, fetched and unwrapped on other devices).
    if (!EnsureAccountKey(cfg, s, files, message)) return fail(*message);

    // 4) Legacy single-document migration: only when the folder holds no record-format files yet
    //    and this device has not applied any. The legacy copy is deleted after the snapshot upload.
    bool migratedLegacy = false;
    if (!legacyFile.id.empty() && chgFiles.empty() && snapFiles.empty() && m.applied.empty()) {
        std::string content;
        if (!DriveDownload(cfg, s, legacyFile.id, &content, message)) return fail(*message);
        js::Value doc;
        if (!js::Parse(content, &doc) || doc.type != js::Value::Obj) return fail("The cloud copy is not valid JSON; local data was left untouched");
        if (IsEncryptedDoc(doc)) {
            std::string plain;
            const long long ver = EnvelopeVersion(doc);
            if (ver == kE2eV2) {
                if (s->encKey.size() != kKeyBytes)
                    return fail("The cloud copy is encrypted, but its key file (blake-key.json) was not found in your Google Drive app folder. Local data was left untouched.");
                if (!DecryptAccountDoc(doc, s->encKey, &plain, message)) return fail(*message);
            } else if (ver == 1) {
                if (!DecryptEnvelopeLegacy(doc, s->encSecret, s->prevEncSecrets, &plain, message)) return fail(*message);
            } else {
                return fail("The cloud copy uses an encryption format this version of Blake cannot read; local data was left untouched");
            }
            js::Value pd;
            if (!js::Parse(plain, &pd)) return fail("The encrypted cloud copy could not be read; local data was left untouched");
            doc = pd;
        }
        const js::Value* snap = js::Member(doc, "snapshot");
        if (!snap) snap = &doc;
        Snapshot legacySnap;
        if (!SnapshotFromJson(*snap, &legacySnap)) return fail("The cloud copy has an unexpected format; local data was left untouched");
        long long legacyUpdatedAt = js::Num(doc, "updatedAt", 0);
        if (legacyUpdatedAt <= 0) legacyUpdatedAt = nowSec;
        ImportLegacy(&m, legacySnap, legacyUpdatedAt, nowSec);
        const long long mx = MaxRangeEnd(m);
        if (mx > ReadPendingCleared(dataDir)) lb::WriteFileUtf8Atomic(dataDir + L"\\cloud_pending.txt", std::to_string(mx));
        migratedLegacy = true;
        SyncLog(dataDir, "importing legacy document (updatedAt " + std::to_string(legacyUpdatedAt) + ", history cleared " + std::to_string(legacySnap.histCleared) + ")");
    }

    // Fresh store: stamp the local files only when the account holds no records at all (a
    // brand-new account receives this device's defaults). If record files exist, or a legacy
    // copy was just imported, the cloud copy is the starting point and the local defaults
    // written after the wipe are not edits. The flag is kept on disk until a sync succeeds.
    if (wasFresh) {
        if (chgFiles.empty() && snapFiles.empty() && !migratedLegacy) {
            StampLocal(&m, local, pending, nowSec, &clearedNow);
            SyncLog(dataDir, "fresh record store: account has no records yet, uploading local data");
        } else {
            SyncLog(dataDir, "fresh record store: " + std::to_string(chgFiles.size() + snapFiles.size()) +
                                 " cloud record file(s)" + (migratedLegacy ? " + legacy copy" : "") + ", local defaults not stamped");
        }
        m.fresh = false;
    }

    // 5) Download and merge every change file / snapshot not applied on this device yet. Any
    //    failure (tampered, wrong key, newer format) stops the sync before anything is uploaded
    //    and before compaction could delete anything.
    auto isApplied = [&](const std::string& id) {
        return std::find(m.applied.begin(), m.applied.end(), id) != m.applied.end();
    };
    std::vector<DriveEntry> pendingFiles = chgFiles;
    pendingFiles.insert(pendingFiles.end(), snapFiles.begin(), snapFiles.end());
    std::sort(pendingFiles.begin(), pendingFiles.end(), [](const DriveEntry& a, const DriveEntry& b) { return a.name < b.name; });
    // When this sync is the first one of a sign-in, report how many files are still to be
    // downloaded so the settings page can show real progress instead of a frozen status.
    const bool reportProgress = gSignInNotify.load() != nullptr;
    int progDone = 0;
    std::vector<const DriveEntry*> toPull;
    for (const auto& f : pendingFiles) if (!isApplied(f.id)) toPull.push_back(&f);
    if (reportProgress) {
        gSignInSyncDone.store(0);
        gSignInSyncTotal.store((int)toPull.size());
        if (!toPull.empty()) PostSignInProgress();
    }
    bool appliedAny = false;
    if (!toPull.empty()) {
        // Files are fetched in parallel over pooled connections (each file used to pay for its own
        // TCP + TLS handshake, one after another, so a 40-file first sync took 40 seconds) and
        // are still merged in listing order, a few files ahead of the one being applied.
        struct Fetched {
            bool done = false, ok = false;
            int status = 0;
            std::string content, error;
        };
        const size_t total = toPull.size();
        std::vector<Fetched> fetched(total);
        std::mutex mu;
        std::condition_variable cv;
        size_t nextFetch = 0, nextApply = 0;
        bool stopFetch = false;
        std::string token = s->gAccess;
        const std::string apiBase = cfg.driveApiBase;
        const size_t kAhead = 8;
        std::vector<std::thread> workers;
        const size_t nWorkers = std::min<size_t>(total, 6);
        for (size_t w = 0; w < nWorkers; ++w) {
            workers.emplace_back([&]() {
                for (;;) {
                    size_t idx = 0;
                    std::string tok;
                    {
                        std::unique_lock<std::mutex> lk(mu);
                        cv.wait(lk, [&] { return stopFetch || (nextFetch < total && nextFetch < nextApply + kAhead); });
                        if (stopFetch || nextFetch >= total) return;
                        idx = nextFetch++;
                        tok = token;
                    }
                    Fetched r;
                    const std::string url = apiBase + "/drive/v3/files/" + UrlEnc(toPull[idx]->id) + "?alt=media";
                    HttpResponse hr = HttpRequest("GET", url, {{"Authorization", "Bearer " + tok}, {"Accept", "application/json"}}, "", 30000, true);
                    r.status = hr.status;
                    if (hr.Ok()) {
                        r.ok = true;
                        r.content = std::move(hr.body);
                    } else {
                        r.error = hr.error.empty() ? ("Drive download failed: " + ErrorFromResponse(hr)) : hr.error;
                    }
                    r.done = true;
                    {
                        std::lock_guard<std::mutex> lk(mu);
                        fetched[idx] = std::move(r);
                    }
                    cv.notify_all();
                }
            });
        }
        // Stops and joins the workers however the loop below is left.
        struct JoinWorkers {
            std::mutex& mu;
            std::condition_variable& cv;
            bool& stop;
            std::vector<std::thread>& ws;
            ~JoinWorkers() {
                {
                    std::lock_guard<std::mutex> lk(mu);
                    stop = true;
                }
                cv.notify_all();
                for (auto& t : ws) if (t.joinable()) t.join();
            }
        } joiner{mu, cv, stopFetch, workers};
        for (size_t i = 0; i < total; ++i) {
            const DriveEntry& f = *toPull[i];
            Fetched r;
            {
                std::unique_lock<std::mutex> lk(mu);
                cv.wait(lk, [&] { return fetched[i].done; });
                r = std::move(fetched[i]);
            }
            if (r.status == 401) {
                // Access token ran out while pulling: refresh it, share the new token with the
                // workers and fetch this file again through the regular path.
                s->gExpires = 0;
                std::string content;
                if (!DriveDownload(cfg, s, f.id, &content, message)) return fail(*message);
                r.ok = true;
                r.content = std::move(content);
                {
                    std::lock_guard<std::mutex> lk(mu);
                    token = s->gAccess;
                }
            }
            if (!r.ok) return fail(r.error.empty() ? std::string("Drive download failed") : r.error);
            const std::string expectKind = f.name.compare(0, 5, kSnapPrefix) == 0 ? "snap" : "chg";
            js::Value env;
            if (!js::Parse(r.content, &env) || !IsEncryptedDoc(env)) return fail("The cloud copy has an unexpected format; local data was left untouched");
            std::string plain;
            if (!DecryptAccountDoc(env, s->encKey, &plain, message)) return fail(*message);
            Records rem;
            if (!ParseRecordsDoc(plain, expectKind, &rem, message)) return fail(*message);
            ApplyRemoteRecords(&m, rem, nowSec);
            m.applied.push_back(f.id);
            appliedAny = true;
            SyncLog(dataDir, "applied " + std::string(expectKind) + " " + f.name);
            if (reportProgress) {
                gSignInSyncDone.store(++progDone);
                PostSignInProgress();
            }
            {
                std::lock_guard<std::mutex> lk(mu);
                nextApply = i + 1;
            }
            cv.notify_all();
        }
    }
    // Forget applied ids whose files are gone (deleted by a compaction on another device).
    {
        std::set<std::string> liveIds;
        for (const auto& f : chgFiles) liveIds.insert(f.id);
        for (const auto& f : snapFiles) liveIds.insert(f.id);
        m.applied.erase(std::remove_if(m.applied.begin(), m.applied.end(), [&](const std::string& id) { return liveIds.find(id) == liveIds.end(); }),
                        m.applied.end());
        std::sort(m.applied.begin(), m.applied.end());
        m.applied.erase(std::unique(m.applied.begin(), m.applied.end()), m.applied.end());
    }

    // 6) Housekeeping: caps (deterministic tombstones) and history retention / size limits.
    EnforceCaps(&m);
    PruneHistory(&m, nowSec);
    UpdatePendingApply(&m, local);

    // 7) What the app should show after this sync.
    Snapshot merged = Materialize(m, local.histCleared);
    std::string mergedDump = SnapshotDump(merged);
    const bool changed = mergedDump != SnapshotDump(local);
    const bool dirty = HasDirty(m.recs);

    // 8) Upload. The account key must exist in Drive before any encrypted content file is created.
    if (s->encKey.size() != kKeyBytes) {
        std::string raw(kKeyBytes, '\0');
        if (!RandomBytes(reinterpret_cast<unsigned char*>(&raw[0]), raw.size())) return fail("Could not generate an encryption key");
        s->encKey = raw;
        s->keyFileId.clear();
        if (!SaveState(dataDir, *s)) return fail("Could not save the encryption key state to the data folder");
        SyncLog(dataDir, "generated a new account key");
    }
    auto ensureKeyFile = [&]() -> bool {
        if (!s->keyFileId.empty()) return true;
        // Another device may have created blake-key.json since the folder was listed: adopt its key.
        std::string id, modified;
        if (!DriveList(cfg, s, kKeyFileName, &id, &modified, message)) return false;
        if (!id.empty()) {
            std::string content, key;
            if (!DriveDownload(cfg, s, id, &content, message)) return false;
            if (!UnwrapAccountKey(s->uid, s->email, content, &key, message)) return false;
            s->encKey = key;
            s->keyFileId = id;
            SyncLog(dataDir, "adopted existing key file " + id);
        } else {
            std::string wrapped, newKeyId, keyModified;
            if (!WrapAccountKey(s->uid, s->email, s->encKey, &wrapped, message)) return false;
            if (!DriveUpload(cfg, s, kKeyFileName, std::string(), wrapped, &newKeyId, &keyModified, message)) return false;
            if (newKeyId.empty()) { *message = "Drive did not return a file id for the encryption key"; return false; }
            s->keyFileId = newKeyId;
            SyncLog(dataDir, "uploaded account key file " + newKeyId);
        }
        if (!SaveState(dataDir, *s)) { *message = "Could not save the encryption key state to the data folder"; return false; }
        return true;
    };

    bool uploaded = false;
    // A folder holding several record files under one name (left over from older builds that
    // reused upload names) is folded into a single snapshot right away instead of making every
    // fresh sign-in download every copy again.
    bool dupRecordNames = false;
    {
        std::set<std::string> recNames;
        for (const auto& f : chgFiles) if (!recNames.insert(f.name).second) dupRecordNames = true;
        for (const auto& f : snapFiles) if (!recNames.insert(f.name).second) dupRecordNames = true;
    }
    const bool needCompact = migratedLegacy || clearedNow || chgFiles.size() > kCompactAfterChanges || dupRecordNames;
    if (needCompact) {
        // Full snapshot: every record this device holds (live, tombstones and deletion records).
        if (!ensureKeyFile()) return fail(*message);
        js::Value doc = js::MakeObj();
        js::Set(doc, "format", js::MakeStr(kRecordsFormat));
        js::Set(doc, "schema", js::MakeNum(kRecordSchema));
        js::Set(doc, "kind", js::MakeStr("snap"));
        js::Set(doc, "device", js::MakeStr(m.deviceId));
        js::Set(doc, "hlc", js::MakeStr(CurrentHlc(m)));
        js::Set(doc, "records", RecordsToJson(m.recs, true));
        std::string body;
        if (!EncryptAccountDoc(js::Dump(doc), s->encKey, &body, message)) return fail(*message);
        const std::string snapName = std::string(kSnapPrefix) + PadNum(m.hlcMs, 13, 10) + "_" + m.deviceId + kEncSuffix;
        std::string newId, newModified;
        if (!DriveUpload(cfg, s, snapName, std::string(), body, &newId, &newModified, message)) return fail(*message);
        if (newId.empty()) return fail("Drive did not return a file id for the snapshot");
        SyncLog(dataDir, "uploaded snapshot " + snapName + " (" + newId + "); " + std::to_string(chgFiles.size() + snapFiles.size()) + " old file(s) to clean up");
        ClearDirty(&m.recs);
        // Fold the old files into the snapshot: delete only the change/snapshot files from the
        // listing taken before the upload (never blake-key.json, never the new snapshot, never a
        // file another device created in the meantime).
        for (const auto& f : chgFiles) {
            std::string ign;
            if (f.id == newId) continue;
            if (DriveDelete(cfg, s, f.id, &ign)) SyncLog(dataDir, "deleted " + f.name);
            else SyncLog(dataDir, "could not delete " + f.name + ": " + ign);
        }
        for (const auto& f : snapFiles) {
            std::string ign;
            if (f.id == newId) continue;
            if (DriveDelete(cfg, s, f.id, &ign)) SyncLog(dataDir, "deleted " + f.name);
            else SyncLog(dataDir, "could not delete " + f.name + ": " + ign);
        }
        m.applied.clear();
        m.applied.push_back(newId);
        if (migratedLegacy) {
            std::string ign;
            if (DriveDelete(cfg, s, legacyFile.id, &ign)) SyncLog(dataDir, "deleted legacy copy");
            else SyncLog(dataDir, "could not delete legacy copy: " + ign);
            // The old passphrase / single-document state is no longer needed on this device.
            s->encSecret.clear();
            s->prevEncSecrets.clear();
        }
        uploaded = true;
    } else if (dirty) {
        // One change file holding only the outbox records.
        if (!ensureKeyFile()) return fail(*message);
        js::Value doc = js::MakeObj();
        js::Set(doc, "format", js::MakeStr(kRecordsFormat));
        js::Set(doc, "schema", js::MakeNum(kRecordSchema));
        js::Set(doc, "kind", js::MakeStr("chg"));
        js::Set(doc, "device", js::MakeStr(m.deviceId));
        js::Set(doc, "hlc", js::MakeStr(CurrentHlc(m)));
        js::Set(doc, "records", DirtyRecordsToJson(m.recs));
        std::string body;
        if (!EncryptAccountDoc(js::Dump(doc), s->encKey, &body, message)) return fail(*message);
        // Never reuse a name that is already in the app folder. After a sign-out the local sequence
        // restarts at 0 while the folder still holds this device's earlier change files; creating a
        // second file with the same name made every later sign-in download and apply both copies.
        std::set<std::string> cloudNames;
        for (const auto& f : files) cloudNames.insert(f.name);
        std::string chgName;
        do {
            chgName = std::string(kChgPrefix) + m.deviceId + "_" + PadNum(m.seq, 8, 10) + kEncSuffix;
            if (cloudNames.count(chgName)) m.seq++;
        } while (cloudNames.count(chgName));
        m.seq++;
        // Persist the advanced sequence number before the upload so a lost response can never
        // make the next attempt collide with a file that may already exist in Drive.
        if (!SaveMeta(dataDir, m)) return fail("Could not write the sync state to the data folder");
        std::string newId, newModified;
        if (!DriveUpload(cfg, s, chgName, std::string(), body, &newId, &newModified, message)) return fail(*message);
        if (newId.empty()) return fail("Drive did not return a file id for the change file");
        ClearDirty(&m.recs);
        m.applied.push_back(newId);
        std::sort(m.applied.begin(), m.applied.end());
        m.applied.erase(std::unique(m.applied.begin(), m.applied.end()), m.applied.end());
        SyncLog(dataDir, "uploaded change file " + chgName + " (" + newId + ")");
        uploaded = true;
    }

    // 9) Finish: save the store and the job result.
    s->lastSync = (long long)time(nullptr);
    s->lastError.clear();
    if (!SaveMeta(dataDir, m)) return fail("Synced, but could not write sync_meta.json to the data folder");
    if (!SaveState(dataDir, *s)) return fail("Synced, but could not write sync_state.json to the data folder");
    // The app reloads its in-memory collections whenever dataChanged is set. Besides a real
    // merge, any sync that pushed local records, applied cloud files or imported the legacy
    // copy may have picked up edits this window has not seen yet (another window, or a file
    // written directly), so ask for a reload then too. ApplyMerged writes nothing in that case.
    *dataChanged = changed || uploaded || appliedAny || migratedLegacy;
    if (changed) *mergedSnapOut = mergedDump;
    if (changed || uploaded || appliedAny || migratedLegacy) {
        *message = "Synced";
    } else {
        *message = "Up to date";
    }
    SyncLog(dataDir, std::string("sync ok: ") + (uploaded ? "uploaded, " : "") + (appliedAny ? "merged " + std::to_string(m.applied.size()) + " file(s), " : "") +
                          (changed ? "local data updated" : "local data unchanged"));
    return true;
}

bool DoSignOut(const Config& cfg, const std::wstring& dataDir, State* s, std::string* message) {
    if (!s->gRefresh.empty() || !s->gAccess.empty()) {
        std::string token = !s->gRefresh.empty() ? s->gRefresh : s->gAccess;
        PostForm(cfg.revokeEndpoint, {{"token", token}}); // best effort
    }
    s->gAccess.clear();
    s->gRefresh.clear();
    s->gExpires = 0;
    s->fbId.clear();
    s->fbRefresh.clear();
    s->driveFileId.clear();
    s->driveModified.clear();
    s->lastError.clear();
    // Back to Guest mode. The local files stay on this device as guest data; signing in again
    // later starts from the account's cloud copy instead (see WipeLocalCollections below).
    s->email.clear();
    s->uid.clear();
    s->hasBase = false;
    s->base = Snapshot();
    s->lastSync = 0;
    // The account key is kept only while signed in on this device. The cloud copy (and the wrapped
    // key file) stay in Drive; the next sign-in fetches and unwraps the key again automatically.
    s->encKey.clear();
    s->keyFileId.clear();
    s->encSecret.clear();
    s->prevEncSecrets.clear();
    // The record store belongs to the account: forget its records, clock and applied files, but
    // keep this device's id so the next account sees a stable device name.
    {
        Meta m = LoadMeta(dataDir);
        ResetMeta(&m);
        SaveMeta(dataDir, m);
    }
    SaveState(dataDir, *s);
    SyncLog(dataDir, "signed out; record store reset");
    *message = "Signed out";
    return true;
}

// Guest -> account switch: the local (guest) collections are discarded immediately. Device-only
// settings (wallpapers, downloads folder, pinned extensions) remain in settings.txt.
void WipeLocalCollections(const std::wstring& dataDir) {
    const wchar_t* files[] = {L"history.txt", L"bookmarks.txt", L"pinned.txt", L"siteperms.txt", L"cloud_pending.txt", L"workspaces.txt"};
    for (const wchar_t* f : files) DeleteFileW((dataDir + L"\\" + f).c_str());
    std::string raw;
    if (lb::ReadFileUtf8(dataDir + L"\\settings.txt", &raw)) {
        std::string out;
        for (const auto& line : SplitLines(raw)) {
            size_t eq = line.find('=');
            if (eq == std::string::npos) continue;
            if (!IsSyncedSettingKey(line.substr(0, eq))) out += line + "\r\n";
        }
        lb::WriteFileUtf8Atomic(dataDir + L"\\settings.txt", out);
    }
}

// ---------------------------------------------------------------------------
// Sign-in: Google/Firebase authentication, then committing the account locally.
//
// Signing in is two steps when this PC already holds another account's data:
//   1. DoSignInAuth() signs in with Google and returns the account (name, photo, tokens).
//   2. CommitSignIn() applies the decision - clear / merge / keep separated - stores the
//      session and runs the first sync. Without a conflict it runs straight away; otherwise the
//      tokens wait (DPAPI-sealed) in sync_pending.json until the user picks in the dialog.
// ---------------------------------------------------------------------------
struct PendingSignIn {
    std::string uid, email, name, photo;
    std::string gAccess, gRefresh, fbId, fbRefresh;
    long long gExpires = 0;
};

std::string CleanAccountName(const std::string& raw) {
    size_t a = 0, b = raw.size();
    while (a < b && (unsigned char)raw[a] <= ' ') ++a;
    while (b > a && (unsigned char)raw[b - 1] <= ' ') --b;
    std::string s = raw.substr(a, b - a);
    if (s.size() > 120) {
        size_t cut = 120;
        while (cut > 0 && ((unsigned char)s[cut] & 0xC0) == 0x80) --cut;
        s.resize(cut);
    }
    return s;
}

bool SavePendingSignIn(const std::wstring& dataDir, const PendingSignIn& p) {
    js::Value v = js::MakeObj();
    js::Set(v, "version", js::MakeNum(1));
    js::Set(v, "uid", js::MakeStr(p.uid));
    js::Set(v, "email", js::MakeStr(p.email));
    js::Set(v, "name", js::MakeStr(p.name));
    js::Set(v, "photo", js::MakeStr(p.photo));
    js::Set(v, "googleAccess", js::MakeStr(SealSecret(p.gAccess)));
    js::Set(v, "googleRefresh", js::MakeStr(SealSecret(p.gRefresh)));
    js::Set(v, "googleExpires", js::MakeNum(p.gExpires));
    js::Set(v, "firebaseId", js::MakeStr(SealSecret(p.fbId)));
    js::Set(v, "firebaseRefresh", js::MakeStr(SealSecret(p.fbRefresh)));
    return lb::WriteFileUtf8Atomic(dataDir + L"\\sync_pending.json", js::Dump(v));
}

bool LoadPendingSignIn(const std::wstring& dataDir, PendingSignIn* p) {
    *p = PendingSignIn();
    std::string raw;
    js::Value v;
    if (!lb::ReadFileUtf8(dataDir + L"\\sync_pending.json", &raw)) return false;
    if (!js::Parse(raw, &v) || v.type != js::Value::Obj) return false;
    p->uid = js::Str(v, "uid");
    p->email = js::Str(v, "email");
    p->name = js::Str(v, "name");
    p->photo = js::Str(v, "photo");
    p->gAccess = UnsealSecret(js::Str(v, "googleAccess"));
    p->gRefresh = UnsealSecret(js::Str(v, "googleRefresh"));
    p->gExpires = js::Num(v, "googleExpires", 0);
    p->fbId = UnsealSecret(js::Str(v, "firebaseId"));
    p->fbRefresh = UnsealSecret(js::Str(v, "firebaseRefresh"));
    return !p->uid.empty();
}

void ClearPendingSignInNow(const std::wstring& dataDir) { DeleteFileW((dataDir + L"\\sync_pending.json").c_str()); }

// Per-account local profiles ("Keep both separated"): the active history, settings and record
// store live in the data folder; a profile that is set aside lives in profiles\<uid>\ with a
// small profile.json saying whose it is. Signing back into that account restores it.
const wchar_t* const kProfileFiles[] = {L"settings.txt", L"history.txt", L"bookmarks.txt", L"pinned.txt",
                                        L"siteperms.txt", L"cloud_pending.txt", L"sync_meta.json", L"workspaces.txt"};

std::wstring ProfileDirFor(const std::wstring& dataDir, const std::string& uid) {
    std::wstring safe;
    for (char c : uid) {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-') safe += (wchar_t)c;
        else safe += L'_';
    }
    if (safe.empty()) safe = L"account";
    return dataDir + L"\\profiles\\" + safe;
}

bool HasProfileArchive(const std::wstring& dataDir, const std::string& uid) {
    if (uid.empty()) return false;
    return GetFileAttributesW((ProfileDirFor(dataDir, uid) + L"\\profile.json").c_str()) != INVALID_FILE_ATTRIBUTES;
}

bool ArchiveActiveProfile(const std::wstring& dataDir, const std::string& uid, const std::string& name) {
    if (uid.empty()) return false;
    CreateDirectoryW((dataDir + L"\\profiles").c_str(), nullptr);
    std::wstring dir = ProfileDirFor(dataDir, uid);
    CreateDirectoryW(dir.c_str(), nullptr);
    for (const wchar_t* f : kProfileFiles) {
        std::wstring src = dataDir + L"\\" + f, dst = dir + L"\\" + f;
        if (GetFileAttributesW(src.c_str()) != INVALID_FILE_ATTRIBUTES) MoveFileExW(src.c_str(), dst.c_str(), MOVEFILE_REPLACE_EXISTING);
        else DeleteFileW(dst.c_str());
    }
    js::Value v = js::MakeObj();
    js::Set(v, "version", js::MakeNum(1));
    js::Set(v, "uid", js::MakeStr(uid));
    js::Set(v, "name", js::MakeStr(name));
    js::Set(v, "savedAt", js::MakeNum((long long)time(nullptr)));
    lb::WriteFileUtf8Atomic(dir + L"\\profile.json", js::Dump(v));
    return true;
}

void RemoveActiveProfileFiles(const std::wstring& dataDir) {
    for (const wchar_t* f : kProfileFiles) DeleteFileW((dataDir + L"\\" + f).c_str());
}

bool RestoreProfileArchive(const std::wstring& dataDir, const std::string& uid) {
    if (!HasProfileArchive(dataDir, uid)) return false;
    std::wstring dir = ProfileDirFor(dataDir, uid);
    RemoveActiveProfileFiles(dataDir);
    for (const wchar_t* f : kProfileFiles) {
        std::wstring src = dir + L"\\" + f, dst = dataDir + L"\\" + f;
        if (GetFileAttributesW(src.c_str()) != INVALID_FILE_ATTRIBUTES) MoveFileExW(src.c_str(), dst.c_str(), MOVEFILE_REPLACE_EXISTING);
    }
    DeleteFileW((dir + L"\\profile.json").c_str());
    RemoveDirectoryW(dir.c_str());
    return true;
}

// True when the data folder holds anything another account could clear, merge or keep.
bool LocalDataExists(const std::wstring& dataDir) {
    Snapshot snap = ReadLocalSnapshot(dataDir, 0);
    return !snap.bookmarks.empty() || !snap.history.empty() || !snap.pinned.empty() || !snap.siteperms.empty() || !snap.settings.empty() ||
           !snap.workspaces.empty() || !snap.wstabs.empty();
}

bool DoSignInAuth(const Config& cfg, PendingSignIn* p, std::string* message) {
    Loopback lbk;
    if (!LoopbackOpen(&lbk)) { *message = "Could not open the local sign-in port"; return false; }
    std::string redirectUri = "http://127.0.0.1:" + std::to_string(lbk.port) + "/callback";
    std::string verifier = RandomB64Url(64);
    std::string state = RandomB64Url(24);
    std::string hash;
    if (verifier.empty() || state.empty() || !Sha256(verifier, &hash)) {
        LoopbackClose(&lbk);
        *message = "Could not create a secure sign-in request";
        return false;
    }
    std::string challenge = B64Url(hash);
    std::string authUrl = GoogleAuthUrl(cfg, redirectUri, challenge, state);
    std::string code, err;

    if (cfg.simulateBrowser) {
        // Test-only path: ask the mock authorization endpoint for the redirect target instead of
        // launching the real browser, then read code/state straight from its Location header.
        HttpResponse r = HttpRequest("GET", authUrl, {{"Accept", "text/html"}}, "", 20000, false);
        std::string loc = r.Header("location");
        if ((r.status >= 300 && r.status < 400) && !loc.empty()) {
            auto q = ParseQuery(QueryOfUrl(loc));
            err = QueryParam(q, "error");
            code = QueryParam(q, "code");
            std::string st = QueryParam(q, "state");
            if (st != state) { err = "state_mismatch"; code.clear(); }
        } else {
            err = "mock authorization endpoint did not redirect (HTTP " + std::to_string(r.status) + ")";
        }
        // Cancel pressed while the (test) authorization request was in flight.
        if (gCancelSignIn.load()) { err = "cancelled"; code.clear(); }
        LoopbackClose(&lbk);
    } else {
        std::wstring wauth = lb::Utf8ToWide(authUrl);
        HINSTANCE hi = ShellExecuteW(nullptr, L"open", wauth.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        if (reinterpret_cast<INT_PTR>(hi) <= 32) {
            LoopbackClose(&lbk);
            *message = "Could not open your web browser for Google sign-in";
            return false;
        }
        code = LoopbackWaitCode(&lbk, state, 300000, &err);
        LoopbackClose(&lbk);
    }
    // A Cancel click wins over a code that arrived at the same moment: nothing has been exchanged yet.
    auto cancelled = [&]() {
        if (!gCancelSignIn.load()) return false;
        *message = "Sign-in cancelled.";
        return true;
    };
    if (err == "cancelled" || cancelled()) {
        // The user cancelled while the browser window was still open: nothing was exchanged.
        *message = "Sign-in cancelled.";
        return false;
    }
    if (!err.empty() || code.empty()) {
        if (err == "state_mismatch") err = "Sign-in response did not match this request. Try again.";
        if (err.rfind("Sign-in timed out", 0) == 0) *message = err;
        else *message = "Google sign-in failed: " + (err.empty() ? std::string("no authorization code returned") : err);
        return false;
    }
    // The browser part is done. From here the settings page stops offering Cancel, and the wait for
    // Google is replaced by "Signing you in..."; a click that raced with the redirect is still honoured
    // at the checkpoints below, before anything is saved.
    BeginSignInFinishing();

    // 1) Authorization code -> Google tokens.
    HttpResponse tr = PostForm(cfg.tokenEndpoint, {
        {"code", code}, {"client_id", cfg.googleClientId}, {"client_secret", cfg.googleClientSecret},
        {"redirect_uri", redirectUri}, {"grant_type", "authorization_code"}, {"code_verifier", verifier}});
    if (cancelled()) return false;
    if (!tr.Ok()) { *message = "Google token exchange failed: " + ErrorFromResponse(tr); return false; }
    js::Value tv;
    if (!js::Parse(tr.body, &tv)) { *message = "Google returned an unreadable token response"; return false; }
    std::string access = js::Str(tv, "access_token");
    std::string refresh = js::Str(tv, "refresh_token");
    std::string idToken = js::Str(tv, "id_token");
    long long expiresIn = js::Num(tv, "expires_in", 3600);
    if (access.empty() || idToken.empty()) { *message = "Google did not return the expected tokens"; return false; }
    if (refresh.empty()) { *message = "Google did not return a refresh token. Remove Blake from your Google account's third-party access and try again."; return false; }
    if (cancelled()) return false;

    // 2) Google ID token -> Firebase sign-in (signInWithIdp).
    std::string postBody = "id_token=" + UrlEnc(idToken) + "&providerId=google.com";
    js::Value fbReq = js::MakeObj();
    js::Set(fbReq, "postBody", js::MakeStr(postBody));
    js::Set(fbReq, "requestUri", js::MakeStr("http://localhost"));
    js::Set(fbReq, "returnIdpCredential", js::MakeBool(true));
    js::Set(fbReq, "returnSecureToken", js::MakeBool(true));
    std::string fbUrl = cfg.identityToolkitBase + "/v1/accounts:signInWithIdp?key=" + UrlEnc(cfg.firebaseApiKey);
    HttpResponse fr = PostJson(fbUrl, js::Dump(fbReq));
    if (cancelled()) return false;
    if (!fr.Ok()) { *message = "Firebase sign-in failed: " + ErrorFromResponse(fr); return false; }
    js::Value fv;
    if (!js::Parse(fr.body, &fv)) { *message = "Firebase returned an unreadable sign-in response"; return false; }
    std::string fbId = js::Str(fv, "idToken");
    std::string fbRefresh = js::Str(fv, "refreshToken");
    std::string uid = js::Str(fv, "localId");
    std::string email = js::Str(fv, "email");
    // Display name and profile picture (what the UI shows instead of the email): taken from the
    // Firebase response, or from the Google ID token claims when Firebase leaves them out.
    std::string name = CleanAccountName(js::Str(fv, "displayName"));
    if (name.empty()) name = CleanAccountName(JwtClaim(idToken, "name"));
    std::string photo = js::Str(fv, "photoUrl");
    if (photo.empty()) photo = JwtClaim(idToken, "picture");
    if (photo.size() > 1024 || (photo.rfind("https://", 0) != 0 && photo.rfind("http://", 0) != 0)) photo.clear();
    if (email.empty()) email = JwtClaim(idToken, "email");
    if (uid.empty()) uid = JwtClaim(idToken, "sub");
    if (fbId.empty() || uid.empty()) { *message = "Firebase did not return an account for this Google user"; return false; }
    if (cancelled()) return false; // the freshly issued tokens are simply dropped; nothing was saved

    *p = PendingSignIn();
    p->uid = uid;
    p->email = email;
    p->name = name;
    p->photo = photo;
    p->gAccess = access;
    p->gRefresh = refresh;
    p->gExpires = (long long)time(nullptr) + expiresIn;
    p->fbId = fbId;
    p->fbRefresh = fbRefresh;
    return true;
}

// Makes the signed-in Google account the active account on this PC.
//   mode kChoiceClear    - delete the local history/settings, then load the account's cloud copy
//   mode kChoiceMerge    - keep the local history/settings and merge them into the account
//   mode kChoiceSeparate - save the previous account's data as its own local profile, then give
//                          this account a clean start (restoring its saved profile if it has one)
//   mode -1 (automatic)  - restore this account's saved profile when it has one (saving the
//                          active profile of another account aside first), otherwise Clear
bool CommitSignIn(const Config& cfg, const std::wstring& dataDir, State* s, const PendingSignIn& p, int mode,
                  bool* dataChanged, std::string* localSnapOut, std::string* mergedSnapOut, std::string* message) {
    // The sign-in is being saved now: from here on a late Cancel click is ignored and the job
    // finishes signed in. The caller already honoured every click that arrived before this point.
    gCancelSignIn.store(false);
    gSignInSyncDone.store(0);
    gSignInSyncTotal.store(0);
    SetSignInStage(kSignInStageSyncing);
    ClearPendingSignInNow(dataDir);
    const std::string prevUid = s->lastUid;
    const std::string prevName = s->lastName;
    const bool guestData = !IsSignedInState(*s); // the active local files belong to Guest, not an account
    const bool otherAccount = !guestData && !prevUid.empty() && prevUid != p.uid;
    std::string log = "signed in";
    Meta cur = LoadMeta(dataDir);
    const std::string deviceId = cur.deviceId;
    auto freshMeta = [&]() {
        Meta m = LoadMeta(dataDir);
        ResetMeta(&m);
        if (m.deviceId.empty()) m.deviceId = deviceId;
        return m;
    };
    bool restoring = mode == kChoiceSeparate || (mode < 0 && !guestData && otherAccount && HasProfileArchive(dataDir, p.uid));
    if (restoring && otherAccount) {
        // Keep both: the previous account's history and settings stay on this PC as its own profile.
        ArchiveActiveProfile(dataDir, prevUid, prevName);
        SyncLog(dataDir, "kept the previous account's history and settings aside as its own local profile");
        log += " with a separate profile";
    }
    if (guestData) {
        // Signing in from Guest: everything the guest session stored is erased right now (never
        // archived, never merged). The account then starts from its own saved local profile when
        // it has one, otherwise from its cloud copy (or clean defaults for a new account).
        WipeGuestData(dataDir, false);
        if (HasProfileArchive(dataDir, p.uid)) {
            RestoreProfileArchive(dataDir, p.uid);
            log += " (guest data erased, saved profile restored)";
        } else {
            Meta m = freshMeta();
            SaveMeta(dataDir, m);
            log += " (guest data erased)";
        }
    } else if (restoring) {
        if (HasProfileArchive(dataDir, p.uid)) {
            RestoreProfileArchive(dataDir, p.uid);
            log += " (saved profile restored)";
        } else {
            // Nothing saved for this account yet: it starts clean.
            WipeLocalCollections(dataDir);
            Meta m = freshMeta();
            SaveMeta(dataDir, m);
        }
    } else if (mode == kChoiceMerge) {
        // Keep the local history and settings: the record store starts empty but not "fresh", so
        // the first sync stamps the local collections as this account's records and merges them
        // with whatever the account already has in the cloud.
        Meta m = freshMeta();
        m.uid = p.uid;
        m.fresh = false;
        SaveMeta(dataDir, m);
        log += " (local history and settings merged into the account)";
    } else {
        // Clear: the local history and settings are deleted right now; the account's cloud copy
        // (or clean defaults when the account is new) takes their place in the first sync below.
        WipeLocalCollections(dataDir);
        Meta m = freshMeta();
        SaveMeta(dataDir, m);
        log += " (local history and settings cleared)";
    }
    s->hasBase = false;
    s->base = Snapshot();
    s->driveFileId.clear();
    s->driveModified.clear();
    s->lastSync = 0;
    // A (re-)sign-in never inherits key material from an earlier account or session on this
    // device: the key is fetched from Drive and unwrapped with the account that just signed in.
    s->encKey.clear();
    s->keyFileId.clear();
    s->encSecret.clear();
    s->prevEncSecrets.clear();
    s->email = p.email;
    s->name = p.name;
    s->photo = p.photo;
    s->uid = p.uid;
    s->gAccess = p.gAccess;
    s->gRefresh = p.gRefresh;
    s->gExpires = p.gExpires;
    s->fbId = p.fbId;
    s->fbRefresh = p.fbRefresh;
    s->lastError.clear();
    s->lastUid = p.uid;
    s->lastName = p.name;
    if (!SaveState(dataDir, *s)) { *message = "Could not save the sign-in state to the data folder"; return false; }

    // 3) First sync right away: pull the account's data (or create it) and merge.
    SyncLog(dataDir, log);
    std::string syncMsg;
    bool syncChanged = false;
    std::string ls, ms;
    bool synced = DoSync(cfg, dataDir, s, &syncMsg, &syncChanged, &ls, &ms);
    const std::string who = p.name.empty() ? std::string("your Google account") : p.name;
    if (synced) {
        *dataChanged = syncChanged;
        *localSnapOut = ls;
        *mergedSnapOut = ms;
        *message = "Signed in as " + who;
    } else {
        *message = "Signed in as " + who + " - first sync failed: " + syncMsg;
    }
    return true;
}

bool DoSignIn(const Config& cfg, const std::wstring& dataDir, State* s, std::string* message, bool* dataChanged,
              std::string* localSnapOut, std::string* mergedSnapOut, Job* job) {
    ClearPendingSignInNow(dataDir); // a new sign-in replaces one that was waiting for a choice
    PendingSignIn p;
    if (!DoSignInAuth(cfg, &p, message)) return false;
    if (gCancelSignIn.load()) { *message = "Sign-in cancelled."; return false; } // clicked while the tokens were being checked
    const std::string prevUid = s->lastUid;
    const bool guestMode = !IsSignedInState(*s);
    const bool otherAccount = !guestMode && !prevUid.empty() && prevUid != p.uid;
    // Guest data is never merged into an account: signing in from Guest always erases it (or
    // restores this account's own saved local profile when it has one, see CommitSignIn).
    if (!guestMode && otherAccount && !HasProfileArchive(dataDir, p.uid) && LocalDataExists(dataDir)) {
        // This PC still holds another account's history and settings: ask what should happen to
        // them before anything is changed. The tokens wait (sealed) until the user picks.
        if (!SavePendingSignIn(dataDir, p)) { *message = "Could not save the sign-in state to the data folder"; return false; }
        job->needsChoice = true;
        job->newName = p.name;
        job->newPhoto = p.photo;
        job->prevName = s->lastName;
        *message = "Choose how to continue";
        SyncLog(dataDir, "sign-in is waiting for the user to choose what happens to the previous account's data");
        return true;
    }
    return CommitSignIn(cfg, dataDir, s, p, -1, dataChanged, localSnapOut, mergedSnapOut, message);
}

bool DoSignInChoice(const Config& cfg, const std::wstring& dataDir, State* s, int choice, std::string* message,
                    bool* dataChanged, std::string* localSnapOut, std::string* mergedSnapOut) {
    PendingSignIn p;
    if (!LoadPendingSignIn(dataDir, &p)) {
        *message = "The sign-in expired. Please sign in with Google again.";
        return false;
    }
    int mode = kChoiceClear;
    if (choice == kChoiceMerge) mode = kChoiceMerge;
    else if (choice == kChoiceSeparate) mode = kChoiceSeparate;
    return CommitSignIn(cfg, dataDir, s, p, mode, dataChanged, localSnapOut, mergedSnapOut, message);
}
} // namespace

// ---------------------------------------------------------------------------
// Public API
// ---------------------------------------------------------------------------
static void RemoveTreeNoFollow(const std::wstring& dir) {
    if (dir.empty()) return;
    DWORD attrs = GetFileAttributesW(dir.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES) return;
    if (!(attrs & FILE_ATTRIBUTE_DIRECTORY)) {
        SetFileAttributesW(dir.c_str(), FILE_ATTRIBUTE_NORMAL);
        DeleteFileW(dir.c_str());
        return;
    }
    WIN32_FIND_DATAW fd{};
    HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
            std::wstring full = dir + L"\\" + fd.cFileName;
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) RemoveTreeNoFollow(full);
            else {
                SetFileAttributesW(full.c_str(), FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(full.c_str());
            }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    SetFileAttributesW(dir.c_str(), FILE_ATTRIBUTE_NORMAL);
    for (int attempt = 0; attempt < 6; ++attempt) {
        if (RemoveDirectoryW(dir.c_str())) break;
        Sleep(80);
    }
}

void WipeGuestData(const std::wstring& dataDir, bool includeBrowserProfile) {
    if (dataDir.empty()) return;
    WipeLocalCollections(dataDir);
    const wchar_t* extras[] = {L"session.txt", L"downloads.txt", L"containers.txt"};
    for (const wchar_t* f : extras) DeleteFileW((dataDir + L"\\" + f).c_str());
    if (includeBrowserProfile) {
        // Guest session is completely over: its workspace profiles and the guest browser profile
        // (cookies, local storage, cache) go as well. Account archives in profiles\ stay.
        RemoveTreeNoFollow(dataDir + L"\\workspaces");
        RemoveTreeNoFollow(dataDir + L"\\WebView2");
    }
    SyncLog(dataDir, includeBrowserProfile ? "guest session data erased on exit" : "guest data erased on sign-in");
}

const wchar_t* const kWsFileMutexName = L"Local\\Blake.WorkspacesFile.v1";

// Writes workspaces.txt in the canonical order the reader and Materialize use. Callers hold
// kWsFileMutexName. Names and titles are flattened to a single TSV field (URLs are validated
// without control characters when read, merged and written).
static void WriteWorkspacesFile(const std::wstring& dataDir, const std::vector<WsInfo>& workspaces, const std::vector<WsTab>& tabs) {
    std::string out;
    for (const auto& w : workspaces) {
        if (!IsHexId16(w.id) || w.created <= 0) continue;
        out += "W\t" + w.id + "\t" + std::to_string(w.created) + "\t" + SanitizeField(w.name) + "\r\n";
    }
    for (const auto& t : tabs) {
        if (!IsHexId16(t.ws) || !IsHttpUrlA(t.u) || t.w <= 0) continue;
        out += "T\t" + t.ws + "\t" + std::to_string(t.w) + "\t" + t.u + "\t" + SanitizeField(t.t) + "\r\n";
    }
    lb::WriteFileUtf8Atomic(dataDir + L"\\workspaces.txt", out);
}

Config LoadConfig(const std::wstring& dataDir) { return LoadConfigFile(dataDir); }

Status ReadStatus(const std::wstring& dataDir) {
    State s = LoadState(dataDir);
    Status st;
    st.signedIn = IsSignedInState(s);
    st.email = st.signedIn ? s.email : std::string();
    st.name = st.signedIn ? CleanAccountName(s.name) : std::string();
    st.photo = st.signedIn ? s.photo : std::string();
    st.lastSync = s.lastSync;
    st.lastError = s.lastError;
    // Encryption is on as soon as this device holds the account key (fetched or generated by the
    // first sync after sign-in); signed-out devices hold no key.
    st.encrypted = st.signedIn && !s.encKey.empty();
    return st;
}

void CancelSignIn() { gCancelSignIn.store(true); }
int SignInStage() { return gSignInStage.load(); }
int SignInSyncDone() { return gSignInSyncDone.load(); }
int SignInSyncTotal() { return gSignInSyncTotal.load(); }

void RunJob(Job* job) {
    if (!job) return;
    job->ok = false;
    // Only one cloud job may read/modify the shared sync state at a time, across every window and
    // the detached background sync process. If the owning process exits mid-job the lock is
    // released as abandoned and the next job simply runs again from what is on disk.
    HANDLE job_mutex = CreateMutexW(nullptr, FALSE, L"Local\\BlakeCloudSyncJob");
    bool have_job_lock = false;
    if (job_mutex) {
        DWORD w = WaitForSingleObject(job_mutex, 120000);
        have_job_lock = (w == WAIT_OBJECT_0 || w == WAIT_ABANDONED);
    }
    job->cancelled = false;
    job->dataChanged = false;
    Config cfg = LoadConfigFile(job->dataDir);
    State state = LoadState(job->dataDir);
    std::string message;
    bool dataChanged = false;
    std::string ls, ms;

    if (job_mutex && !have_job_lock) {
        job->message = "Cloud sync is already running";
        job->signedInAfter = IsSignedInState(state);
        job->email = job->signedInAfter ? state.email : std::string();
        CloseHandle(job_mutex);
        return;
    }
    if (job->kind == kJobSignOut) {
        ClearPendingSignInNow(job->dataDir); // a sign-in waiting for a choice is abandoned on sign-out
        // Sync to the cloud while the account is still signed in, so signing out never loses local
        // edits that were not uploaded yet. Local data stays on this PC even if the sync fails.
        bool didSync = false;
        bool syncOk = true;
        std::string syncMsg;
        if (cfg.configured && IsSignedInState(state)) {
            bool syncChanged = false;
            didSync = true;
            syncOk = DoSync(cfg, job->dataDir, &state, &syncMsg, &syncChanged, &ls, &ms);
            if (syncChanged) dataChanged = true;
        }
        job->ok = DoSignOut(cfg, job->dataDir, &state, &message);
        if (!syncOk) {
            message = "Signed out, but the last sync failed: " + (syncMsg.empty() ? std::string("cloud sync failed") : syncMsg);
        } else if (job->ok && didSync) {
            message = "Synced and signed out";
        }
    } else if (!cfg.configured) {
        if (cfg.loadError == "missing") message = "Cloud sync is not set up yet - add sync_config.json to your Blake data folder";
        else if (cfg.loadError == "invalid") message = "sync_config.json is not valid JSON";
        else message = "sync_config.json needs firebaseApiKey, googleClientId and googleClientSecret";
        state.lastError = message;
        SaveState(job->dataDir, state);
    } else if (job->kind == kJobSignIn) {
        gCancelSignIn.store(false); // a cancel request belongs to the sign-in that is running now
        gSignInNotify.store(job->hwnd);
        gSignInSyncDone.store(0);
        gSignInSyncTotal.store(0);
        SetSignInStage(kSignInStageWaiting); // the browser is being opened; the redirect wait is cancellable
        job->ok = DoSignIn(cfg, job->dataDir, &state, &message, &dataChanged, &ls, &ms, job);
        if (!job->ok && message == "Sign-in cancelled.") {
            job->cancelled = true;
        }
        gSignInNotify.store(nullptr);
        gSignInStage.store(0);
        gCancelSignIn.store(false); // a click that came after the sign-in was committed is simply spent
    } else if (job->kind == kJobSignInChoice) {
        gSignInNotify.store(job->hwnd);
        gSignInSyncDone.store(0);
        gSignInSyncTotal.store(0);
        job->ok = DoSignInChoice(cfg, job->dataDir, &state, job->choice, &message, &dataChanged, &ls, &ms);
        gSignInNotify.store(nullptr);
        gSignInStage.store(0);
    } else {
        if (!IsSignedInState(state)) {
            message = "Not signed in";
        } else {
            job->ok = DoSync(cfg, job->dataDir, &state, &message, &dataChanged, &ls, &ms);
        }
    }
    job->message = message;
    job->dataChanged = dataChanged;
    job->localSnapshot = ls;
    job->mergedSnapshot = ms;
    job->signedInAfter = IsSignedInState(state);
    job->email = job->signedInAfter ? state.email : std::string();
    if (have_job_lock) ReleaseMutex(job_mutex);
    if (job_mutex) CloseHandle(job_mutex);
}

unsigned ApplyMerged(const std::wstring& dataDir, const std::string& localSnapshot,
                     const std::string& mergedSnapshot, bool* skipped) {
    if (skipped) *skipped = false;
    js::Value lv, mv;
    Snapshot atStart, merged;
    if (!js::Parse(localSnapshot, &lv) || !js::Parse(mergedSnapshot, &mv)) return 0;
    if (!SnapshotFromJson(lv, &atStart) || !SnapshotFromJson(mv, &merged)) return 0;
    long long pending = ReadPendingCleared(dataDir);
    Snapshot current = ReadLocalSnapshot(dataDir, pending);
    unsigned mask = 0;

    // Settings: rewrite values in place (non-synced local keys such as wallpaper_* stay untouched).
    if (atStart.settings != merged.settings) {
        if (current.settings == atStart.settings) {
            std::string raw, out;
            bool haveRaw = lb::ReadFileUtf8(dataDir + L"\\settings.txt", &raw);
            std::set<std::string> written;
            if (haveRaw) {
                for (const auto& line : SplitLines(raw)) {
                    size_t eq = line.find('=');
                    if (eq == std::string::npos) { out += line + "\r\n"; continue; }
                    std::string key = line.substr(0, eq);
                    if (!IsSyncedSettingKey(key)) { out += line + "\r\n"; continue; }
                    auto it = merged.settings.find(key);
                    if (it == merged.settings.end() || written.count(key)) continue;
                    written.insert(key);
                    out += key + "=" + it->second + "\r\n";
                }
            }
            for (const auto& kv : merged.settings) {
                if (written.count(kv.first)) continue;
                out += kv.first + "=" + kv.second + "\r\n";
            }
            lb::WriteFileUtf8Atomic(dataDir + L"\\settings.txt", out);
            mask |= 1;
        } else if (skipped) {
            *skipped = true;
        }
    }
    // History.
    if (!(atStart.history == merged.history)) {
        if (current.history == atStart.history) {
            std::string out;
            for (const auto& e : merged.history) out += std::to_string(e.w) + "\t" + e.u + "\t" + e.t + "\r\n";
            lb::WriteFileUtf8Atomic(dataDir + L"\\history.txt", out);
            mask |= 2;
        } else if (skipped) {
            *skipped = true;
        }
    }
    // Bookmarks.
    if (!(atStart.bookmarks == merged.bookmarks)) {
        if (current.bookmarks == atStart.bookmarks) {
            std::string out;
            for (const auto& e : merged.bookmarks) out += e.n + "\t" + e.u + "\r\n";
            lb::WriteFileUtf8Atomic(dataDir + L"\\bookmarks.txt", out);
            mask |= 4;
        } else if (skipped) {
            *skipped = true;
        }
    }
    // Pinned tabs.
    if (atStart.pinned != merged.pinned) {
        if (current.pinned == atStart.pinned) {
            std::string out;
            for (const auto& u : merged.pinned) out += u + "\r\n";
            lb::WriteFileUtf8Atomic(dataDir + L"\\pinned.txt", out);
            mask |= 8;
        } else if (skipped) {
            *skipped = true;
        }
    }
    // Site permissions.
    if (atStart.siteperms != merged.siteperms) {
        if (current.siteperms == atStart.siteperms) {
            std::string out;
            for (const auto& kv : merged.siteperms) out += kv.first + "|" + kv.second + "\n";
            lb::WriteFileUtf8Atomic(dataDir + L"\\siteperms.txt", out);
            mask |= 16;
        } else if (skipped) {
            *skipped = true;
        }
    }
    // Workspaces and their saved tabs. workspaces.txt is shared with workspace windows (separate
    // processes) and the app's own union save, so the check and the write both happen under the
    // workspaces file mutex, against the file as it is right now — not the copy read above. When
    // the file changed since the sync started, the merged union is not written: the next sync
    // reads the new tabs, stamps them, and reconciles the whole union again.
    if (!(atStart.workspaces == merged.workspaces) || !(atStart.wstabs == merged.wstabs)) {
        HANDLE wmtx = CreateMutexW(nullptr, FALSE, kWsFileMutexName);
        bool owned = false;
        if (wmtx) {
            DWORD wr = WaitForSingleObject(wmtx, 10000);
            owned = (wr == WAIT_OBJECT_0 || wr == WAIT_ABANDONED);
        }
        if (owned) {
            Snapshot now = ReadLocalSnapshot(dataDir, pending);
            if (now.workspaces == atStart.workspaces && now.wstabs == atStart.wstabs) {
                WriteWorkspacesFile(dataDir, merged.workspaces, merged.wstabs);
                mask |= 32;
            } else if (skipped) {
                *skipped = true;
            }
        } else if (skipped) {
            *skipped = true;
        }
        if (wmtx) {
            if (owned) ReleaseMutex(wmtx);
            CloseHandle(wmtx);
        }
    }
    // If the merged "history cleared" marker moved past what is on disk, keep the marker in step
    // so the next sync does not treat the old clear as new.
    if (pending > merged.histCleared && pending == atStart.histCleared) {
        lb::WriteFileUtf8Atomic(dataDir + L"\\cloud_pending.txt", std::to_string(merged.histCleared));
    }
    // Record sync: once every collection landed in the local files (nothing skipped), the local
    // files now hold every live record of the store, so the "pending apply" flags can be cleared.
    // If something was skipped they stay set, and the retry sync offers those records again
    // instead of mistaking the untouched local file for a local edit or deletion.
    if (!(skipped && *skipped)) {
        Meta m = LoadMeta(dataDir);
        bool any = false;
        for (int c = 0; c < kColCount; ++c) {
            if (!IsFullListCol(c)) continue;
            for (auto& kv : m.recs.col[c]) {
                if (kv.second.m) { kv.second.m = false; any = true; }
            }
        }
        if (any) SaveMeta(dataDir, m);
    }
    return mask;
}

void ClearPendingSignIn(const std::wstring& dataDir) {
    if (dataDir.empty()) return;
    ClearPendingSignInNow(dataDir);
}

void NoteHistoryCleared(const std::wstring& dataDir) {
    long long now = (long long)time(nullptr);
    long long prev = ReadPendingCleared(dataDir);
    if (now <= prev) now = prev + 1;
    lb::WriteFileUtf8Atomic(dataDir + L"\\cloud_pending.txt", std::to_string(now));
}

} // namespace cloud
