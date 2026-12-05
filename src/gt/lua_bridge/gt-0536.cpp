// Batch gt-0536 (index 535): client Lua scripting - Lua network value codec
// helpers (binary record reader, variant accessors, std::map helpers).
//
// Translated from text/chunks/14093a9a0.asm and the ida-full Hex-Rays output.
// The binary record reader is { const uint8_t* data; uint64 size; uint64 pos }.
// Decode failures throw gt::DecodeError (typeinfo "N2gt11DecodeErrorE",
// refptr 0x140d06850; vtable refptr 0x140d08000 + 0x10, built on top of the
// std::runtime_error(const char*) constructor 0x140abd5c0, dtor 0x14071b880).
// Variant accessors throw std::invalid_argument (0x140ac6080 / typeinfo refptr
// 0x140d06aa0 / dtor 0x140ac61e0).
//
// Functions of this batch that are not in this file are listed as skipped in
// work/manifest/batch_535.json.
#include <climits>
#include <cstdint>
#include <cstring>
#include <string>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_535_types.hpp"

extern "C" {
void* sub_140af2120(std::uint64_t size);                                  // __cxa_allocate_exception
void sub_140af2410(void* ex);                                             // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void (*dtor)(void*));  // __cxa_throw
void sub_140abd5c0(void* self, const char* msg);                          // std::runtime_error(const char*)
void sub_14071b880(void* self);                                           // gt::DecodeError::~DecodeError
void sub_140ac6080(void* self, const char* msg);                          // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                           // ~invalid_argument
void* sub_140aec1b0(void* node);                                          // _Rb_tree_decrement
char* sub_140666100(void* map, const char* key, std::uint64_t len);       // map<string,..>::find(string_view)
[[noreturn]] void sub_140b97760(const gt::lua_bridge::StrView* sv);       // throws invalid_argument("<prefix>: " + sv)
[[noreturn]] void sub_140b97820();                                        // throw stub (range check failure)
[[noreturn]] void sub_140b71110();  // __throw_logic_error("basic_string: construction from null is not valid")
std::uint32_t sub_14093dfc0(gt::lua_bridge::BinReader* r);                // ReadU16 (this file)
void sub_140af1ff0(void* p, std::uint64_t size);                          // operator delete(void*, size_t)
void sub_140aa9170(void* self, const char* msg);                          // std::length_error(const char*)
void sub_140aa92d0(void* self);                                           // ~length_error
void sub_140974d80(void* value, void* schema);                            // validate value against schema limits
void sub_140941810(gt::lua_bridge::ByteVec* out, void* value);            // encode value to bytes
bool sub_140957090(const gt::lua_bridge::StrView* sv);                    // module name check
bool sub_140076850(const void* str, const char* s);                       // std::string == const char*
}

namespace gt::lua_bridge {

namespace {

struct ExFree {
    void* p;
    ~ExFree() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowDecodeError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFree g{ex};
    sub_140abd5c0(ex, msg);
    g.p = nullptr;
    *static_cast<char**>(ex) = GB_G(char*, 0x140d08000) + 0x10;
    sub_140af2760(ex, GB_G(void*, 0x140d06850), &sub_14071b880);
}

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFree g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

// libstdc++ basic_string::compare result (_S_compare clamp).
int CompareKeys(const char* a, std::uint64_t alen, const char* b, std::uint64_t blen) {
    std::uint64_t n = (blen <= alen) ? blen : alen;
    if (n != 0) {
        int r = std::memcmp(a, b, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(alen - blen);
    if (d > INT_MAX) return INT_MAX;
    if (d < INT_MIN) return INT_MIN;
    return static_cast<int>(d);
}

// std::map<std::string, ...>::_M_get_insert_unique_pos(string_view key)
// (two identical instantiations 0x14093caf0 / 0x140943190).
NodePair* GetInsertUniquePosStr(NodePair* out, RbTree* tree, const char* key, std::uint64_t len) {
    RbNode* x = tree->header.parent;
    RbNode* y;
    if (x == nullptr) {
        y = &tree->header;
    } else {
        bool comp;
        do {
            y = x;
            comp = CompareKeys(key, len, y->skey_ptr, y->skey_len) < 0;
            x = comp ? y->left : y->right;
        } while (x != nullptr);
        if (!comp) {
            int r = CompareKeys(y->skey_ptr, y->skey_len, key, len);
            if (r < 0) {
                out->first = nullptr;
                out->second = y;
            } else {
                out->first = y;
                out->second = nullptr;
            }
            return out;
        }
    }
    if (tree->header.left == y) {
        out->first = nullptr;
        out->second = y;
        return out;
    }
    RbNode* j = static_cast<RbNode*>(sub_140aec1b0(y));
    int r = CompareKeys(j->skey_ptr, j->skey_len, key, len);
    if (r < 0) {
        out->first = nullptr;
        out->second = y;
    } else {
        out->first = j;
        out->second = nullptr;
    }
    return out;
}

}  // namespace

// Reads a u16-length-prefixed text (<= 0x800 bytes) and charges it to the
// per-message string budget (<= 0x1000 bytes).
std::string ReadBudgetedText(TextCtx* ctx) {
    BinReader* r = ctx->reader;
    std::uint64_t pos = r->pos;
    if (r->size - pos <= 1) ThrowDecodeError("truncated binary record");
    const std::uint8_t* data = r->data;
    std::uint64_t p2 = pos + 2;
    r->pos = p2;
    std::uint64_t n = *reinterpret_cast<const std::uint16_t*>(data + pos);
    if (n > 0x800) ThrowDecodeError("Lua network text exceeds bound");
    if (r->size - p2 < n) ThrowDecodeError("truncated binary record");
    r->pos = n + p2;
    if (n == 0) {
        std::string s;
        ctx->budget += n;
        return s;
    }
    const char* src = reinterpret_cast<const char*>(data + p2);
    if (src == nullptr) sub_140b71110();
    std::string s(src, n);
    if (0x1000 - ctx->budget < n) ThrowDecodeError("Lua network string budget exceeded");
    ctx->budget += n;
    return s;
}

// std::_Rb_tree<uint64, ...>::_M_get_insert_unique_pos(const uint64&)
NodePair* GetInsertUniquePosU64(NodePair* out, RbTree* tree, std::uint64_t k) {
    RbNode* x = tree->header.parent;
    RbNode* y;
    std::uint64_t key;
    if (x != nullptr) {
        bool comp;
        do {
            y = x;
            key = y->ukey;
            comp = k < key;
            x = comp ? y->left : y->right;
        } while (x != nullptr);
        if (!comp) goto check;
    } else {
        y = &tree->header;
    }
    if (y == tree->header.left) {
        out->second = y;
        out->first = nullptr;
        return out;
    }
    {
        RbNode* j = static_cast<RbNode*>(sub_140aec1b0(y));
        key = j->ukey;
        RbNode* yy = y;
        y = j;
        if (key < k) {
            out->second = yy;
            out->first = nullptr;
        } else {
            out->second = nullptr;
            out->first = y;
        }
        return out;
    }
check:
    if (key < k) {
        out->second = y;
        out->first = nullptr;
    } else {
        out->second = nullptr;
        out->first = y;
    }
    return out;
}

// std::variant reset (index byte at +0x60): alternatives 0/2 own a string at
// +0x10, alternative 1 owns strings at +0x40 and +0x10, 3/4 are trivial.
void LuaFieldVariant_Destroy(char* v) {
    switch (*reinterpret_cast<std::uint8_t*>(v + 0x60)) {
        case 1:
            reinterpret_cast<std::string*>(v + 0x40)->~basic_string();
            [[fallthrough]];
        case 0:
        case 2:
            reinterpret_cast<std::string*>(v + 0x10)->~basic_string();
            break;
        case 3:
        case 4:
            break;
        default:
            __builtin_unreachable();  // jump table has exactly 5 entries, no bound check
    }
}

NodePair* GetInsertUniquePosStr_14093caf0(NodePair* out, RbTree* tree, const char* key,
                                          std::uint64_t len) {
    return GetInsertUniquePosStr(out, tree, key, len);
}

// map<string, Variant>::at(const char*) -> value (node + 0x40)
char* LuaVariantMap_At(void* map, const char* key) {
    char* it;
    {
        std::uint64_t klen = std::strlen(key);
        if (key == nullptr) __builtin_unreachable();  // original has no null check (strlen first)
        std::string tmp(key, klen);
        it = sub_140666100(map, tmp.data(), tmp.size());
    }
    if (it == static_cast<char*>(map) + 8) ThrowInvalidArgument("variant required field is missing");
    return it + 0x40;
}

// Variant (type byte at +0x30) as string: type 4, no NUL or CR characters.
LuaValue* LuaValue_CheckString(LuaValue* v) {
    if (v->type == 4) {
        std::uint64_t n = v->str_len;
        if (n == 0) return v;
        const char* s = v->str_ptr;
        if (std::memchr(s, 0, n) == nullptr) {
            const char* p = static_cast<const char*>(std::memchr(s, 13, n));
            if (p == nullptr || p - s == -1) return v;
        }
    }
    ThrowInvalidArgument("variant string is invalid");
}

// Variant as float: type 3 (double, must fit a finite float) or 2 (int64).
float LuaValue_ToFloat(const LuaValue* v) {
    std::uint8_t t = v->type;
    if (t == 3) {
        double d = v->num;
        double a = __builtin_fabs(d);
        // ucomisd DBL_MAX, |d| ; jc  (also taken on NaN) ; comisd |d|, FLT_MAX ; ja
        if (__builtin_isless(1.7976931348623157e308, a) || __builtin_isunordered(1.7976931348623157e308, a) ||
            a > 3.4028234663852886e38)
            ThrowInvalidArgument("variant number exceeds finite float range");
        return static_cast<float>(d);
    }
    if (t == 2) return static_cast<float>(static_cast<double>(v->i64));
    ThrowInvalidArgument("variant number is invalid");
}

// Reads a u16-length-prefixed text bounded by max_len.
std::string ReadBoundedText(BinReader* r, std::uint64_t max_len) {
    std::uint64_t pos = r->pos;
    if (r->size - pos <= 1) ThrowDecodeError("truncated binary record");
    const std::uint8_t* data = r->data;
    std::uint64_t p2 = pos + 2;
    r->pos = p2;
    std::uint64_t n = *reinterpret_cast<const std::uint16_t*>(data + pos);
    if (max_len < n) ThrowDecodeError("Lua network text exceeds bound");
    if (r->size - p2 < n) ThrowDecodeError("truncated binary record");
    r->pos = n + p2;
    if (n == 0) return std::string();
    const char* src = reinterpret_cast<const char*>(data + p2);
    if (src == nullptr) sub_140b71110();
    return std::string(src, n);
}

std::uint32_t BinReader_ReadU16(BinReader* r) {
    std::uint64_t pos = r->pos;
    if (r->size - pos <= 1) ThrowDecodeError("truncated binary record");
    const std::uint8_t* p = r->data + pos;
    r->pos = pos + 2;
    return *reinterpret_cast<const std::uint16_t*>(p);
}

NodePair* GetInsertUniquePosStr_140943190(NodePair* out, RbTree* tree, const char* key,
                                          std::uint64_t len) {
    return GetInsertUniquePosStr(out, tree, key, len);
}

// Range check of five counters (each must be in 1..limit).
std::uint64_t LuaLimits_Check(const std::uint64_t* v) {
    bool bad = (v[0] - 1 > 0x1f) | (v[1] - 1 > 0xff) | (v[2] - 1 > 0x3ffff);
    bad = bad | (v[3] - 1 > 0x3fffff);
    if (!bad) {
        std::uint64_t r = v[4] - 1;
        if (r <= 0x1ffff) return r;
    }
    sub_140b97820();
}

// Envelope header: 4-byte magic (must equal *expect->magic) at offset 0,
// then u16 version 2.
void LuaEnvelope_ReadHeader(BinReader* r, EnvelopeExpect* expect) {
    const std::uint32_t* magic = expect->magic;
    if (r->size <= 3) ThrowDecodeError("truncated binary record");
    r->pos = 4;
    bool ok;
    {
        const char* src = reinterpret_cast<const char*>(r->data);
        if (src == nullptr) sub_140b71110();
        std::string m(src, 4);
        if (*magic != *reinterpret_cast<const std::uint32_t*>(m.data())) {
            StrView sv{20, "unsupported envelope"};
            sub_140b97760(&sv);
        }
        ok = static_cast<std::uint16_t>(sub_14093dfc0(r)) == 2;
    }
    if (!ok) {
        StrView sv{20, "unsupported envelope"};
        sub_140b97760(&sv);
    }
}

// Encodes a Lua network value (wire size limit 0x2000 bytes).
ByteVec* LuaValue_EncodeWire(ByteVec* out, void* value) {
    alignas(16) std::uint8_t schema[32];
    std::memcpy(schema, GB_GP(const std::uint8_t, 0x140cd7540), 32);
    sub_140974d80(value, schema);
    struct VecGuard {
        ByteVec v;
        ~VecGuard() {
            if (v.begin != nullptr) sub_140af1ff0(v.begin, static_cast<std::uint64_t>(v.cap - v.begin));
        }
    } g{{nullptr, nullptr, nullptr}};
    sub_140941810(&g.v, value);
    if (static_cast<std::int64_t>(g.v.end - g.v.begin) > 0x2000) {
        void* ex = sub_140af2120(16);
        ExFree eg{ex};
        sub_140aa9170(ex, "Lua network value wire limit exceeded");
        eg.p = nullptr;
        sub_140af2760(ex, GB_G(void*, 0x140d06a50), &sub_140aa92d0);
    }
    *out = g.v;
    g.v.begin = nullptr;
    return out;
}

namespace {
[[noreturn]] void Fail(std::uint64_t len, const char* msg) {
    StrView sv{len, msg};
    sub_140b97760(&sv);
}
bool MimeIs(const LuaFileEntry* e, std::uint64_t w0, std::uint32_t tail, int tail_bytes) {
    const std::uint8_t* m = reinterpret_cast<const std::uint8_t*>(e->mime_ptr);
    if (*reinterpret_cast<const std::uint64_t*>(m) != w0) return false;
    if (tail_bytes == 2) return *reinterpret_cast<const std::uint16_t*>(m + 8) == tail;
    return m[8] == tail;
}
}  // namespace

// Validates a Lua bundle file entry: relative path of '/'-separated segments
// (1..0x80 chars of [A-Za-z0-9._-], no "." / ".."), size >= limit_68, and
// a descriptor matching the kind (1 entry, 2 module, 3 asset).
void LuaFileEntry_Validate(LuaFileEntry* e, std::uint64_t size) {
    std::uint64_t len = e->path_len;
    if (len - 1 > 0xff) Fail(25, "invalid file path or size");
    const std::uint64_t mask = 0xfffbffffffffe004ull;
    const char* p = e->path_ptr;
    for (;;) {
        const char* slash = static_cast<const char*>(std::memchr(p, 0x2f, len));
        std::uint64_t idx;
        std::uint64_t seg;
        if (slash == nullptr) {
            seg = len;
            idx = ~0ull;
        } else {
            idx = static_cast<std::uint64_t>(slash - p);
            seg = (idx <= len) ? idx : len;
        }
        if (seg == 0 || seg > 0x80) Fail(25, "invalid file path or size");
        if (seg == 1) {
            if (*p == 0x2e) Fail(25, "invalid file path or size");
        } else if (seg == 2) {
            if (*reinterpret_cast<const std::uint16_t*>(p) == 0x2e2e) Fail(25, "invalid file path or size");
        }
        const char* end = p + seg;
        const char* q = p;
        do {
            std::uint8_t c = static_cast<std::uint8_t>(*q);
            if (static_cast<std::uint8_t>((c & 0xdf) - 0x41) > 0x19) {
                std::uint8_t d = static_cast<std::uint8_t>(c - 0x2d);
                if (d > 0x32 || ((mask >> d) & 1) != 0) Fail(25, "invalid file path or size");
            }
            ++q;
        } while (end != q);
        if (idx == ~0ull) break;
        p += idx + 1;
        len -= idx + 1;
        if (len == 0) Fail(25, "invalid file path or size");
    }
    if (size < e->limit_68) Fail(25, "invalid file path or size");
    std::uint8_t kind = e->kind;
    if (kind == 2) {
        StrView sv{e->name_len, e->name_ptr};
        if (sub_140957090(&sv) && e->mime_len == 10 && MimeIs(e, 0x6c2d782f74786574ull, 0x6175, 2)) return;
        Fail(25, "invalid module descriptor");
    }
    if (kind == 3) {
        if (e->name_len != 0) Fail(24, "invalid asset descriptor");
        if (e->mime_len == 9 && MimeIs(e, 0x6e702f6567616d69ull, 0x67, 1)) return;
        if (sub_140076850(&e->mime_ptr, "image/jpeg")) return;
        if (sub_140076850(&e->mime_ptr, "audio/ogg")) return;
        if (sub_140076850(&e->mime_ptr, "audio/wav")) return;
        if (sub_140076850(&e->mime_ptr, "application/json")) return;
        if (sub_140076850(&e->mime_ptr, "application/octet-stream")) return;
        Fail(24, "invalid asset descriptor");
    }
    if (kind == 1) {
        if (e->name_len == 0 && e->mime_len == 10 && MimeIs(e, 0x6c2d782f74786574ull, 0x6175, 2)) return;
        Fail(24, "invalid entry descriptor");
    }
    Fail(17, "unknown file kind");
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140943090, gt::lua_bridge::LuaValue_EncodeWire)
GB_HOOK(0x140943350, gt::lua_bridge::LuaFileEntry_Validate)
GB_HOOK(0x14093bf90, gt::lua_bridge::ReadBudgetedText)
GB_HOOK(0x14093c1e0, gt::lua_bridge::GetInsertUniquePosU64)
GB_HOOK(0x14093c2a0, gt::lua_bridge::LuaFieldVariant_Destroy)
GB_HOOK(0x14093caf0, gt::lua_bridge::GetInsertUniquePosStr_14093caf0)
GB_HOOK(0x14093cc40, gt::lua_bridge::LuaVariantMap_At)
GB_HOOK(0x14093cdc0, gt::lua_bridge::LuaValue_CheckString)
GB_HOOK(0x14093ce70, gt::lua_bridge::LuaValue_ToFloat)
GB_HOOK(0x14093de20, gt::lua_bridge::ReadBoundedText)
GB_HOOK(0x14093dfc0, gt::lua_bridge::BinReader_ReadU16)
GB_HOOK(0x140943190, gt::lua_bridge::GetInsertUniquePosStr_140943190)
GB_HOOK(0x1409432e0, gt::lua_bridge::LuaLimits_Check)
GB_HOOK(0x140943680, gt::lua_bridge::LuaEnvelope_ReadHeader)
