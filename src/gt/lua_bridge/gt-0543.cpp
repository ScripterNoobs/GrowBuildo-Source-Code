// gt-0543 (batch 542) — client Lua scripting: transaction validation, plain
// table field decoders, and std::sort instantiations used by the package code.
//
// 0x140963400 / 0x140967c80  std::__introsort_loop / std::__insertion_sort over
//                            a 0x40-byte {std::string, std::string} record,
//                            ordered by the second string (operator<).
//                            Swap helper of that instantiation: 0x140962a80.
// 0x140965760 / 0x1409687e0  same record type, ordered by the first string.
//                            Swap helper: 0x140962f40.
// 0x140969970 / 0x14096b9d0  std::__introsort_loop / std::__insertion_sort over
//                            std::filesystem::path with std::less (path::compare).
// 0x1409693a0                std::filesystem::path::generic_string() (char),
//                            conversion through _S_str_convert 0x140643810.
// 0x14096c200                validate one transaction data operation.
// 0x14096c350                validate the transaction header.
// 0x14096c580 / 0x14096c750  decode a plain Lua table whose keys must be in an
//                            allowed field list (span / fixed three names).
//
// The sort functions are the libstdc++ (GCC 16) templates the original was
// built from; they are instantiated here with the same element type and
// comparator, so the algorithm (thresholds, median-of-three, heap fallback,
// unguarded insertion) is identical.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>
#include <filesystem>
#include <algorithm>
#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_542_types.hpp"

extern "C" {
[[noreturn]] void sub_140b97920(const gt::lua_bridge::TxStrView* sv);   // "Lua transaction: " + detail
[[noreturn]] void sub_140b979f8(const gt::lua_bridge::TxStrView* sv);   // "Lua transaction decoder: " + detail
[[noreturn]] void sub_140b97bf4();                                       // "actual string required"
[[noreturn]] void sub_140b97c18();                                       // "plain table required"
int sub_140980160(void* L, int idx);                                     // lua_type
int sub_140981060(void* L, int idx);                                     // lua_getmetatable
void sub_14097ff40(void* L);                                             // pop helper (lua_settop(L,-2))
int sub_140983050(void* L, int idx);                                     // lua_next
gt::lua_bridge::LuaTValue* sub_140996e20(void* L, gt::lua_bridge::LuaTValue* level, int status); // luaF_close
void* sub_140643810(void* result, const std::wstring_view* src);         // path::_S_str_convert<char>
wchar_t* sub_140ad68f0(void* self, std::uint64_t* cap, std::uint64_t old_cap); // wstring::_M_create
void sub_140af1ff0(void* p, std::uint64_t size);                          // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a30(const char* what);                       // std::__throw_length_error
}

namespace gt::lua_bridge {

namespace {

// 0x40-byte record: two std::string (GCC __cxx11 layout); no member swap, so
// std::swap uses the generic move-based version (as 0x140962a80 does).
struct StringPairRecord {
    std::string first;    // +0x00
    std::string second;   // +0x20
};
static_assert(offsetof(StringPairRecord, second) == 0x20);
static_assert(sizeof(StringPairRecord) == 0x40);

struct LessBySecond {
    bool operator()(const StringPairRecord& a, const StringPairRecord& b) const {
        return a.second < b.second;
    }
};

struct LessByFirst {
    bool operator()(const StringPairRecord& a, const StringPairRecord& b) const {
        return a.first < b.first;
    }
};

static_assert(sizeof(std::filesystem::path) == 0x28);

// std::wstring storage as manipulated inline by the original.
struct WStrBuf {
    wchar_t*      ptr;     // +0x00
    std::uint64_t len;     // +0x08
    union {
        std::uint64_t cap; // +0x10
        wchar_t local[8];
    };
};
static_assert(sizeof(WStrBuf) == 0x20);

struct WStrBufGuard {
    WStrBuf* s;
    ~WStrBufGuard() {
        if (s->ptr != s->local)
            sub_140af1ff0(s->ptr, 2 * s->cap + 2);
    }
};

inline unsigned PathTypeBits(const std::filesystem::path* p) {
    return static_cast<unsigned>(
        *reinterpret_cast<const std::uintptr_t*>(reinterpret_cast<const char*>(p) + 0x20) & 3);
}

inline std::uint64_t WStrCapacity(const WStrBuf* s) {
    return s->ptr == s->local ? 7 : s->cap;
}

// basic_string<wchar_t>::push_back(L'/') as inlined (grow through _M_create).
inline void WStrPushSlash(WStrBuf* s) {
    const std::uint64_t n = s->len;
    const std::uint64_t nl = n + 1;
    wchar_t* p = s->ptr;
    if (nl > WStrCapacity(s)) {
        std::uint64_t cap = nl;
        wchar_t* np = sub_140ad68f0(s, &cap, WStrCapacity(s));
        std::memcpy(np, s->ptr, 2 * n);
        if (s->ptr != s->local)
            sub_140af1ff0(s->ptr, 2 * s->cap + 2);
        s->ptr = np;
        s->cap = cap;
        p = np;
    }
    p[n] = L'/';
    p[nl] = 0;
    s->len = nl;
}

// basic_string<wchar_t>::append(const wchar_t*, size_t) as inlined.
inline void WStrAppend(WStrBuf* s, const wchar_t* src, std::uint64_t n) {
    const std::uint64_t old = s->len;
    if (0x3FFFFFFFFFFFFFFEull - old < n)
        sub_140b99a30(GB_GP(const char, 0x140cd84f0));
    const std::uint64_t nl = n + old;
    wchar_t* p = s->ptr;
    if (nl <= WStrCapacity(s)) {
        if (n != 0) {
            if (n == 1)
                p[old] = *src;
            else
                std::memcpy(p + old, src, 2 * n);
        }
    } else {
        std::uint64_t cap = nl;
        wchar_t* np = sub_140ad68f0(s, &cap, WStrCapacity(s));
        if (old != 0) {
            if (old == 1)
                np[0] = s->ptr[0];
            else
                std::memcpy(np, s->ptr, 2 * old);
        }
        if (src != nullptr && n != 0) {
            if (n == 1)
                np[old] = *src;
            else
                std::memcpy(np + old, src, 2 * n);
        }
        if (s->ptr != s->local)
            sub_140af1ff0(s->ptr, 2 * s->cap + 2);
        s->ptr = np;
        s->cap = cap;
        p = np;
    }
    p[nl] = 0;
    s->len = nl;
}

// Same character test used for data keys, authorities and idempotency keys:
// ASCII letter, '/'..':' , '_', '.', '-'.
inline bool IsKeyChar(char c) {
    return static_cast<std::uint8_t>((c & 0xDF) - 0x41) <= 0x19u
        || static_cast<std::uint8_t>(c - 0x2F) <= 0x0Bu
        || c == '_' || c == '.' || c == '-';
}

}  // namespace

// 0x140963400
void SortRecordsBySecond_IntroLoop(StringPairRecord* first, StringPairRecord* last, long long depth) {
    std::__introsort_loop(first, last, depth, LessBySecond{});
}

// 0x140965760
void SortRecordsByFirst_IntroLoop(StringPairRecord* first, StringPairRecord* last, long long depth) {
    std::__introsort_loop(first, last, depth, LessByFirst{});
}

// 0x140967c80
void SortRecordsBySecond_Insertion(StringPairRecord* first, StringPairRecord* last) {
    std::__insertion_sort(first, last, LessBySecond{});
}

// 0x1409687e0
void SortRecordsByFirst_Insertion(StringPairRecord* first, StringPairRecord* last) {
    std::__insertion_sort(first, last, LessByFirst{});
}

// 0x140969970
void SortPaths_IntroLoop(std::filesystem::path* first, std::filesystem::path* last, long long depth) {
    std::__introsort_loop(first, last, depth, std::less<std::filesystem::path>{});
}

// 0x14096b9d0
void SortPaths_Insertion(std::filesystem::path* first, std::filesystem::path* last) {
    std::__insertion_sort(first, last, std::less<std::filesystem::path>{});
}

// 0x1409693a0: std::filesystem::path::generic_string() -> std::string
// (hidden result pointer in rcx, path in rdx). Body of the libstdc++ template
// with the final _S_str_convert<char> call left to the original instance.
void* PathGenericString(void* result, const std::filesystem::path* self) {
    WStrBuf str;          // [rsp+0x60] std::wstring, SSO capacity 7
    str.ptr = str.local;
    str.len = 0;
    str.local[0] = 0;
    WStrBufGuard guard{&str};
    // _M_type() == _Type::_Root_dir: low two bits of the _List pointer == 2.
    if ((PathTypeBits(self)) == 2) {
        str.local[0] = L'/';
        str.local[1] = 0;
        str.len = 1;
    } else {
        // __str.reserve(_M_pathname.size())
        std::uint64_t want = self->native().size();
        if (want > 7) {
            wchar_t* np = sub_140ad68f0(&str, &want, 7);
            if (str.len != 0)
                std::memcpy(np, str.ptr, 2 * (str.len + 1));
            else
                np[0] = str.ptr[0];
            if (str.ptr != str.local)
                sub_140af1ff0(str.ptr, 2 * str.cap + 2);
            str.ptr = np;
            str.cap = want;
        }
        bool add_slash = false;
        for (auto& elem : *self) {
            const unsigned et = PathTypeBits(&elem);
            if (et == 2) {
                WStrPushSlash(&str);
                continue;
            }
            if (add_slash)
                WStrPushSlash(&str);
            WStrAppend(&str, elem.native().data(), elem.native().size());
            add_slash = et == 3;
        }
    }
    std::wstring_view view(str.ptr, str.len);
    sub_140643810(result, &view);
    return result;  // guard frees the heap buffer (operator delete(p, 2*cap+2))
}

// 0x14096c200: validate one data operation against the transaction header.
std::uint64_t ValidateDataOp(const LuaTxHeader* tx, const LuaTxDataOp* op) {
    const std::uint64_t key_len = op->key_len;
    if (key_len - 1 > 0x7F) {
        TxStrView sv{16, GB_GP(const char, 0x140cd8517)};  // "invalid data key"
        sub_140b97920(&sv);
    }
    const char* p = op->key;
    const char* end = p + key_len;
    do {
        if (!IsKeyChar(*p)) {
            TxStrView sv{16, GB_GP(const char, 0x140cd8517)};  // "invalid data key"
            sub_140b97920(&sv);
        }
        ++p;
    } while (end != p);

    const std::uint8_t scope = op->scope;
    if (scope == 2) {
        const std::int64_t actor = tx->stable_actor;
        if (actor != 0 && actor == op->target_id)
            return static_cast<std::uint64_t>(actor);
        TxStrView sv{37, GB_GP(const char, 0x140cd8548)};  // "player target must match stable actor"
        sub_140b97920(&sv);
    }
    if (scope < 2) {
        if (scope == 1) {
            if (op->target_id == 0)
                return scope;
            TxStrView sv{30, GB_GP(const char, 0x140cd8528)};  // "package target ID must be zero"
            sub_140b97920(&sv);
        }
        TxStrView sv{18, GB_GP(const char, 0x140cd8588)};  // "invalid data scope"
        sub_140b97920(&sv);
    }
    const std::uint32_t r = static_cast<std::uint32_t>(scope) - 3u;
    if (static_cast<std::uint8_t>(r) > 1u) {
        TxStrView sv{18, GB_GP(const char, 0x140cd8588)};  // "invalid data scope"
        sub_140b97920(&sv);
    }
    if (op->target_id > 0)
        return r;
    TxStrView sv{25, GB_GP(const char, 0x140cd856e)};  // "invalid durable target ID"
    sub_140b97920(&sv);
}

// 0x14096c350: validate authority, qualified package ID, idempotency key and
// stable actor of a transaction header.
const char* ValidateTxHeader(const LuaTxHeader* tx) {
    {
        const std::uint64_t len = tx->authority_len;
        if (len - 1 > 0x7F) {
            TxStrView sv{17, GB_GP(const char, 0x140cd859b)};  // "invalid authority"
            sub_140b97920(&sv);
        }
        const char* p = tx->authority;
        const char* end = p + len;
        do {
            if (!IsKeyChar(*p)) {
                TxStrView sv{17, GB_GP(const char, 0x140cd859b)};
                sub_140b97920(&sv);
            }
            ++p;
        } while (end != p);
    }
    {
        // Qualified package ID: dot-separated segments, each [a-z][a-z0-9_]*,
        // at least one dot, no empty segment.
        const std::uint64_t len = tx->package_id_len;
        if (len - 1 > 0x7F) {
            TxStrView sv{28, GB_GP(const char, 0x140cd85ad)};  // "invalid qualified package ID"
            sub_140b97920(&sv);
        }
        const char* p = tx->package_id;
        const char* end = p + len;
        bool dotted = false;
        for (;;) {
            char c = *p;
            if (c == '.' || static_cast<std::uint8_t>(c - 0x61) > 0x19u) {
                TxStrView sv{28, GB_GP(const char, 0x140cd85ad)};
                sub_140b97920(&sv);
            }
            ++p;
            bool next_segment = false;
            while (!next_segment) {
                if (p == end) {
                    if (!dotted) {
                        TxStrView sv{28, GB_GP(const char, 0x140cd85ad)};
                        sub_140b97920(&sv);
                    }
                    goto package_done;
                }
                c = *p;
                if (c == '.') {
                    ++p;
                    if (p == end) {
                        TxStrView sv{28, GB_GP(const char, 0x140cd85ad)};
                        sub_140b97920(&sv);
                    }
                    dotted = true;
                    next_segment = true;
                } else {
                    if (static_cast<std::uint8_t>(c - 0x61) > 0x19u
                        && static_cast<std::uint8_t>(c - 0x30) > 9u && c != '_') {
                        TxStrView sv{28, GB_GP(const char, 0x140cd85ad)};
                        sub_140b97920(&sv);
                    }
                    ++p;
                }
            }
        }
    package_done:;
    }
    const char* p;
    {
        const std::uint64_t len = tx->idempotency_key_len;
        if (len - 1 > 0x7F) {
            TxStrView sv{23, GB_GP(const char, 0x140cd85ca)};  // "invalid idempotency key"
            sub_140b97920(&sv);
        }
        p = tx->idempotency_key;
        const char* end = p + len;
        do {
            if (!IsKeyChar(*p)) {
                TxStrView sv{23, GB_GP(const char, 0x140cd85ca)};
                sub_140b97920(&sv);
            }
            ++p;
        } while (end != p);
    }
    if (tx->stable_actor < 0) {
        TxStrView sv{36, GB_GP(const char, 0x140cd85e8)};  // "stable actor exceeds signed64 domain"
        sub_140b97920(&sv);
    }
    return p;
}

namespace {

// Common prologue of the table decoders: plain table, no metatable, pushnil.
inline void BeginPlainTable(void* L, int idx) {
    if (sub_140980160(L, idx) != 5)
        sub_140b97c18();
    if (sub_140981060(L, idx) != 0) {
        sub_14097ff40(L);
        TxStrView sv{20, GB_GP(const char, 0x140cd8645)};  // "metatables forbidden"
        sub_140b979f8(&sv);
    }
}

// lua_settop(L, -2) as inlined in the original (pop the value).
inline LuaTValue* PopValue(void* L, LuaTValue* top) {
    LuaTValue* newtop = top - 1;
    if (static_cast<LuaStateView*>(L)->tbclist >= newtop)
        newtop = sub_140996e20(L, newtop, 0);
    return newtop;
}

}  // namespace

// 0x14096c580: every key of the table at idx must be a string naming one of
// the allowed fields; at most `count` keys.
int DecodeTableFieldsSpan(void* L, int idx, const TxFieldSpan* fields) {
    const TxStrView* names = fields->names;
    const std::uint64_t count = fields->count;
    BeginPlainTable(L, idx);
    LuaStateView* S = static_cast<LuaStateView*>(L);
    LuaTValue* top = S->top;
    top->tt = 0;  // setnilvalue
    ++top;
    const TxStrView* names_end = names + count;
    std::uint64_t seen = 0;
    for (;;) {
        S->top = top;
        int r = sub_140983050(L, idx);
        if (r == 0)
            return r;
        ++seen;
        if (count < seen) {
            TxStrView sv{22, GB_GP(const char, 0x140cd865a)};  // "too many object fields"
            sub_140b979f8(&sv);
        }
        LuaTValue* cur = S->top;
        if ((cur[-2].tt & 0xF) != 4)
            sub_140b97bf4();
        LuaTStringView* ts = static_cast<LuaTStringView*>(cur[-2].value);
        std::uint64_t klen = ts->shrlen;
        if (ts->shrlen == 0xFF)
            klen = ts->lnglen;
        if (klen - 1 > 0x1F) {
            TxStrView sv{26, GB_GP(const char, 0x140cd8671)};  // "string byte bound exceeded"
            sub_140b979f8(&sv);
        }
        const TxStrView* it = names;
        for (;;) {
            if (it == names_end) {
                TxStrView sv{20, GB_GP(const char, 0x140cd868c)};  // "unknown object field"
                sub_140b979f8(&sv);
            }
            if (klen == it->len && std::memcmp(ts->contents, it->ptr, klen) == 0)
                break;
            ++it;
        }
        top = PopValue(L, cur);
    }
}

// 0x14096c750: same as above with exactly three allowed names; at most three keys.
int DecodeTableFields3(void* L, int idx, const TxStrView* const* fields) {
    const TxStrView* names = *fields;
    BeginPlainTable(L, idx);
    LuaStateView* S = static_cast<LuaStateView*>(L);
    LuaTValue* top = S->top;
    top->tt = 0;
    ++top;
    std::int64_t left = 4;
    for (;;) {
        S->top = top;
        int r = sub_140983050(L, idx);
        if (r == 0)
            return r;
        if (--left == 0) {
            TxStrView sv{22, GB_GP(const char, 0x140cd865a)};  // "too many object fields"
            sub_140b979f8(&sv);
        }
        LuaTValue* cur = S->top;
        if ((cur[-2].tt & 0xF) != 4)
            sub_140b97bf4();
        LuaTStringView* ts = static_cast<LuaTStringView*>(cur[-2].value);
        std::uint64_t klen = ts->shrlen;
        if (ts->shrlen == 0xFF)
            klen = ts->lnglen;
        const char* key = ts->contents;
        if (klen - 1 > 0x1F) {
            TxStrView sv{26, GB_GP(const char, 0x140cd8671)};  // "string byte bound exceeded"
            sub_140b979f8(&sv);
        }
        if (!((names[0].len == klen && std::memcmp(key, names[0].ptr, klen) == 0)
              || (names[1].len == klen && std::memcmp(key, names[1].ptr, klen) == 0)
              || (names[2].len == klen && std::memcmp(key, names[2].ptr, klen) == 0))) {
            TxStrView sv{20, GB_GP(const char, 0x140cd868c)};  // "unknown object field"
            sub_140b979f8(&sv);
        }
        top = PopValue(L, cur);
    }
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140963400, gt::lua_bridge::SortRecordsBySecond_IntroLoop)
GB_HOOK(0x140965760, gt::lua_bridge::SortRecordsByFirst_IntroLoop)
GB_HOOK(0x140967c80, gt::lua_bridge::SortRecordsBySecond_Insertion)
GB_HOOK(0x1409687e0, gt::lua_bridge::SortRecordsByFirst_Insertion)
GB_HOOK(0x1409693a0, gt::lua_bridge::PathGenericString)
GB_HOOK(0x140969970, gt::lua_bridge::SortPaths_IntroLoop)
GB_HOOK(0x14096b9d0, gt::lua_bridge::SortPaths_Insertion)
GB_HOOK(0x14096c200, gt::lua_bridge::ValidateDataOp)
GB_HOOK(0x14096c350, gt::lua_bridge::ValidateTxHeader)
GB_HOOK(0x14096c580, gt::lua_bridge::DecodeTableFieldsSpan)
GB_HOOK(0x14096c750, gt::lua_bridge::DecodeTableFields3)
