// gt-0539 (batch 538) — client Lua scripting: source/transfer validators.
//
// Converted: long-bracket close scanner, transfer descriptor validation,
// path / dotted-version / module-name validators, random token fill
// (BCryptGenRandom), a std::map node eraser and a 0x74-byte record equality.
// The 28 KB / 4 KB / 3 KB bodies of this batch stay original (see manifest).
//
// Error reporting is reproduced exactly: __cxa_allocate_exception(16),
// construct std::invalid_argument / std::runtime_error from the original
// literal, __cxa_throw with the original typeinfo/destructor; the landing pad
// frees the exception if the constructor throws (guard below).
#include <cstddef>
#include <cstdint>
#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_535_types.hpp"  // gt::lua_bridge::StrView (batch_559 still pending)
#include "../../include_pending/batch_538_types.hpp"

extern "C" {
void* sub_140af2120(std::uint64_t size);                                   // __cxa_allocate_exception
void sub_140af2410(void* e);                                               // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void (*dtor)(void*));   // __cxa_throw
void sub_140ac6080(void* e, const char* what);                             // std::invalid_argument(const char*)
void sub_140ac61e0(void* e);                                               // std::invalid_argument::~invalid_argument
void sub_140abd5c0(void* e, const char* what);                             // std::runtime_error(const char*)
void sub_140abd840(void* e);                                               // std::runtime_error::~runtime_error
void sub_140af1ff0(void* p, std::uint64_t size);                           // operator delete(void*, size_t)
void sub_1409464a0(void* block);                                           // validates the copied 0x74-byte block
[[noreturn]] void sub_140b97760(const gt::lua_bridge::StrView* sv);        // throws "<prefix>: <detail>"
void* memchr(const void* s, int c, std::size_t n);                         // CRT import (thunk 0x1409e1460)
std::int32_t BCryptGenRandom(void* alg, void* buf, std::uint32_t len,
                             std::uint32_t flags);                         // bcrypt import (thunk 0x1409c3b18)
}

namespace gt::lua_bridge {

namespace {

struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj) sub_140af2410(obj);
    }
};

// Inlined at every throw site in the original.
[[noreturn]] void ThrowInvalidArgument(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExceptionAllocGuard g{e};
        sub_140ac6080(e, what);
        g.obj = nullptr;
    }
    // typeinfo for std::invalid_argument, loaded through the pointer at 0x140d06aa0
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExceptionAllocGuard g{e};
        sub_140abd5c0(e, what);
        g.obj = nullptr;
    }
    // typeinfo for std::runtime_error, loaded through the pointer at 0x140d06a80
    sub_140af2760(e, GB_G(void*, 0x140d06a80), &sub_140abd840);
}

inline std::uint64_t Load64(const std::uint8_t* p) {
    std::uint64_t v;
    __builtin_memcpy(&v, p, 8);
    return v;
}
inline std::uint32_t Load32(const std::uint8_t* p) {
    std::uint32_t v;
    __builtin_memcpy(&v, p, 4);
    return v;
}

// Failure-code charset: [a-z0-9_.-], compared on the signed byte as the original.
inline bool IsFailureCodeChar(std::uint8_t c) {
    const std::int8_t s = static_cast<std::int8_t>(c);
    if (s > 0x5f) return static_cast<std::uint8_t>(c - 0x61) <= 0x19;
    if (s <= 0x2c) return false;
    return (0x4000000001ffbull >> (static_cast<std::uint32_t>(c) - 0x2d)) & 1;
}

}  // namespace

// 0x140954700: find the end of a Lua long bracket "]=*]" with `level` '='
// characters, scanning from pos + level + 2. Returns the index after the
// closing bracket; throws if the source ends first.
std::uint64_t FindLongBracketEnd(const StrView* src, std::uint64_t pos, std::uint64_t level) {
    const std::uint64_t n = src->len;
    const char* p = src->ptr;
    std::uint64_t i = level + pos + 2;
    if (i >= n) goto unclosed;
    for (;;) {
        std::uint64_t j = i + 1;
        if (p[i] != ']') {
            if (j >= n) goto unclosed;
            i = j;
            continue;
        }
        if (j >= n) goto unclosed;
        while (p[j] == '=') {
            ++j;
            if (j >= n) goto unclosed;
        }
        if (j >= n) goto unclosed;
        if (p[j] == ']' && j - i - 1 == level) return j + 1;
        i = j;
    }
unclosed:
    ThrowInvalidArgument(GB_GP(const char, 0x140cd7580));  // "Lua source has an unclosed long string or comment"
}

// 0x1409547c0: validate a Lua transfer descriptor against transfer limits.
void ValidateTransfer(const LuaTransferDescriptor* d, const LuaTransferLimits* lim) {
    if (lim->limit_00 - 1 > 0x1f || lim->limit_08 - 1 > 0xff || lim->limit_10 - 1 > 0x3ffff ||
        lim->limit_18 - 1 > 0x3fffff || lim->limit_20 - 1 > 0x1ffff)
        ThrowInvalidArgument(GB_GP(const char, 0x140cd75b2));  // "invalid Lua transfer limits"

    struct alignas(16) Block {
        std::uint8_t b[0x74];
    } copy;
    __builtin_memcpy(copy.b, d->block_04, 0x74);
    sub_1409464a0(&copy);

    const std::uint8_t kind = d->kind;
    if (kind > 5) {
        if (kind != 6) ThrowInvalidArgument(GB_GP(const char, 0x140cd766a));  // "unknown Lua transfer kind"
        const std::uint64_t len = d->failure_code_len;
        if (len == 0 || len > 0x80)
            ThrowInvalidArgument(GB_GP(const char, 0x140cd7648));  // "invalid Lua transfer failure code"
        const std::uint8_t* c = d->failure_code;
        const std::uint8_t* end = c + len;
        for (; c != end; ++c) {
            if (!IsFailureCodeChar(*c))
                ThrowInvalidArgument(GB_GP(const char, 0x140cd7648));
        }
        return;
    }
    if (kind > 3) return;
    if (kind == 1) {
        const std::uint32_t sz = d->manifest_size;
        if (sz != 0 && lim->limit_20 >= sz) return;
        ThrowInvalidArgument(GB_GP(const char, 0x140cd75d0));  // "invalid Lua offer manifest size"
    }
    if (static_cast<std::uint8_t>(kind - 2) > 1)
        ThrowInvalidArgument(GB_GP(const char, 0x140cd766a));  // "unknown Lua transfer kind"

    std::uint64_t cap;
    const std::uint32_t index = d->index;
    if (index == 0xffffffffu) {
        cap = lim->limit_20;
    } else {
        cap = lim->limit_10;
        if (static_cast<std::uint64_t>(index) >= lim->limit_08)
            ThrowInvalidArgument(GB_GP(const char, 0x140cd75f0));  // "Lua transfer index/offset outside limits"
    }
    const std::uint64_t off = d->offset;
    if (cap < off) ThrowInvalidArgument(GB_GP(const char, 0x140cd75f0));
    if (kind != 3) return;
    const std::uint8_t* b = d->chunk_begin;
    const std::uint8_t* e = d->chunk_end;
    if (b != e) {
        const std::int64_t size = e - b;
        if (size <= 0x4000 && cap - off >= static_cast<std::uint64_t>(size)) return;
    }
    ThrowInvalidArgument(GB_GP(const char, 0x140cd7620));  // "Lua transfer chunk outside limits"
}

// 0x140954c50: '/'-separated relative path check: 1..256 bytes, every
// component 1..128 bytes of [A-Za-z0-9_.-], not "." or "..".
bool IsValidRelativePath(const StrView* path) {
    std::uint64_t n = path->len;
    const std::uint8_t* p = reinterpret_cast<const std::uint8_t*>(path->ptr);
    if (n - 1 > 0xff) return false;
    for (;;) {
        const void* slash = memchr(p, 0x2f, n);
        std::uint64_t seg;
        std::uint64_t off;
        if (slash) {
            off = static_cast<std::uint64_t>(static_cast<const std::uint8_t*>(slash) - p);
            seg = (n <= off) ? n : off;
            if (seg == 0) return false;
        } else {
            seg = n;
            off = ~0ull;
        }
        if (seg == 1) {
            if (p[0] == '.') return false;
        } else if (seg == 2) {
            std::uint16_t w;
            __builtin_memcpy(&w, p, 2);
            if (w == 0x2e2e) return false;
        } else if (seg > 0x80) {
            return false;
        }
        const std::uint8_t* end = p + seg;
        for (const std::uint8_t* q = p;;) {
            const std::uint8_t c = *q;
            if (static_cast<std::uint8_t>((c & 0xdf) - 0x41) > 0x19) {
                const std::uint8_t bit = static_cast<std::uint8_t>(c - 0x2d);
                if (bit > 0x32) return false;
                if ((0xfffbffffffffe004ull >> bit) & 1) return false;
            }
            if (end == ++q) break;
        }
        if (off == ~0ull) return true;
        p += off + 1;
        n -= off + 1;
        if (n == 0) return false;
    }
}

// 0x140954d70: exactly three '.'-separated unsigned 32-bit decimal fields,
// no leading zeros, total length 1..32.
bool IsValidDottedVersion(const StrView* s) {
    std::uint64_t n = s->len;
    const std::uint8_t* p = reinterpret_cast<const std::uint8_t*>(s->ptr);
    if (n - 1 > 0x1f) return false;
    int fields_left = 3;
    for (;;) {
        const void* dot = memchr(p, 0x2e, n);
        std::uint64_t seg;
        std::uint64_t off;
        if (dot) {
            off = static_cast<std::uint64_t>(static_cast<const std::uint8_t*>(dot) - p);
            seg = (off <= n) ? off : n;
            if (seg == 0) return false;
        } else {
            seg = n;
            off = ~0ull;
        }
        if (seg != 1 && p[0] == '0') return false;
        const std::uint8_t* end = p + seg;
        const std::uint8_t* q = p;
        while (q != end && static_cast<std::uint8_t>(*q - 0x30) <= 9) ++q;
        if (q != end) return false;
        // std::from_chars<unsigned int> (base 10): first 8 digits unchecked,
        // then mul/add with overflow checks (result itself is not used).
        std::uint32_t value = 0;
        int budget = 32;
        for (const std::uint8_t* r = p;;) {
            const std::uint8_t digit = static_cast<std::uint8_t>(*r - 0x30);
            if (digit > 9) {
                if (r == p || end != r) return false;
                break;
            }
            budget -= 4;
            if (budget >= 0) {
                value = value * 10 + digit;
            } else {
                const std::uint64_t wide = static_cast<std::uint64_t>(value) * 10u;
                if (wide >> 32) return false;
                const std::uint32_t lo = static_cast<std::uint32_t>(wide);
                const std::uint32_t sum = lo + digit;
                if (sum < lo) return false;
                value = sum;
            }
            if (end == ++r) break;
        }
        (void)value;
        if (--fields_left == 0) return off == ~0ull;
        if (off == ~0ull) return false;
        p += off + 1;
        n -= off + 1;
        if (n == 0) return false;
    }
}

// 0x140954f70: fill a buffer {ptr, len} with BCryptGenRandom
// (BCRYPT_USE_SYSTEM_PREFERRED_RNG); 1..256 bytes.
std::int32_t FillRandomToken(const std::uint64_t* buf /* {ptr, len} */) {
    const std::uint64_t len = buf[1];
    void* ptr = reinterpret_cast<void*>(buf[0]);
    if (len - 1 > 0xff) {
        StrView sv{47, GB_GP(const char, 0x140cd7688)};  // "random token length must be 1 through 256 bytes"
        sub_140b97760(&sv);
    }
    const std::int32_t status = BCryptGenRandom(nullptr, ptr, static_cast<std::uint32_t>(len), 2);
    if (status < 0)
        ThrowRuntimeError(GB_GP(const char, 0x140cd76b8));  // "Lua release: random token generation failed"
    return status;
}

// 0x140955010: std::_Rb_tree<...>::_M_erase for 0x38-byte nodes.
void RbTreeErase38(RbNode38* x) {
    while (x) {
        RbTreeErase38(x->right);
        RbNode38* y = x->left;
        sub_140af1ff0(x, 0x38);
        x = y;
    }
}

// 0x1409551c0: equality of two 0x74-byte records.
bool Record74Equal(const std::uint8_t* a, const std::uint8_t* b) {
    for (int o = 0; o < 0x50; o += 0x10) {
        if (((Load64(a + o) ^ Load64(b + o)) | (Load64(a + o + 8) ^ Load64(b + o + 8))) != 0) return false;
    }
    if (Load32(a + 0x50) != Load32(b + 0x50)) return false;
    if (((Load64(a + 0x54) ^ Load64(b + 0x54)) | (Load64(a + 0x5c) ^ Load64(b + 0x5c))) != 0) return false;
    return ((Load64(a + 0x64) ^ Load64(b + 0x64)) | (Load64(a + 0x6c) ^ Load64(b + 0x6c))) == 0;
}

// 0x140957090: dotted module name: 1..128 bytes, segments [a-z][a-z0-9_]*.
bool IsValidModuleName(const StrView* s) {
    const std::uint64_t n = s->len;
    const char* p = s->ptr;
    if (n - 1 > 0x7f) return false;
    const char* end = p + n;
    char c = *p;
    if (c == '.') return false;
    for (;;) {
        // p points at the first byte (c) of a segment
        if (static_cast<std::uint8_t>(c - 0x61) > 0x19) return false;
        const char* q = p + 1;
        if (end == q) return true;
        char d = *q;
        if (d == '.') {
            p += 2;
            if (end == p) return false;
            c = *p;
            if (c == '.') return false;
            continue;
        }
        for (;;) {
            if (!(static_cast<std::uint8_t>(d - 0x61) <= 0x19 || static_cast<std::uint8_t>(d - 0x30) <= 9 ||
                  d == '_'))
                return false;
            ++q;
            if (end == q) return true;
            d = *q;
            if (d == '.') break;
        }
        p = q + 1;
        if (end == p) return false;
        c = *p;
        if (c == '.') return false;
    }
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140954700, gt::lua_bridge::FindLongBracketEnd)
GB_HOOK(0x1409547c0, gt::lua_bridge::ValidateTransfer)
GB_HOOK(0x140954c50, gt::lua_bridge::IsValidRelativePath)
GB_HOOK(0x140954d70, gt::lua_bridge::IsValidDottedVersion)
GB_HOOK(0x140954f70, gt::lua_bridge::FillRandomToken)
GB_HOOK(0x140955010, gt::lua_bridge::RbTreeErase38)
GB_HOOK(0x1409551c0, gt::lua_bridge::Record74Equal)
GB_HOOK(0x140957090, gt::lua_bridge::IsValidModuleName)
