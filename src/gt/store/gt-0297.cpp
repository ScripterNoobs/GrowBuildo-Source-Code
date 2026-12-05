// Batch gt-0297 (index 296): 0x140447b80 .. 0x140448ff2.
// More std::function plumbing of App::VerifyW6VariantNetwork():
//  * 0x140447b80/ca0/dc0/ee0: heap managers (_M_manager) of lambdas that hold
//    a std::function by value (0x20 bytes): op 2 deep-copies the captured
//    function through its own manager, op 3 destroys and frees it.
//  * 0x140448000: heap manager of the 0x28-byte packet closure (owner,
//    two u32, std::vector<unsigned char>).
//  * 0x140448170 / 0x140448190: void() invokers that hand a byte vector to
//    sub_140433be0 on owner+0xdc00.
//  * the rest: std::function<std::string()> invokers of the verification
//    checks; an empty string means "check passed", otherwise the failure text.
//    sub_140434a10 builds the "no observable effect" result.
// Lambda names come from the typeinfo names (Hex-Rays symbolication).
// Translated from rebuild-asm/text/chunks/140444020.asm lines 4066-5440,
// cross-checked with Hex-Rays.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_296_types.hpp"

using gt::enet::RawStdFunction;
using gt::enet::RawString;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                             // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                     // operator delete(void*, size_t)
void* memcpy(void* dst, const void* src, std::size_t n);              // CRT memcpy (import thunk 0x1409e1470)
char* sub_140ad2550(RawString* self, std::uint64_t* cap, std::uint64_t old);  // basic_string::_M_create
void sub_140acf650(RawString* self);                                 // basic_string::_M_dispose
RawString* sub_140acf670(RawString* self, std::uint64_t pos, std::uint64_t n1,
                         const char* s, std::uint64_t n2);           // basic_string::_M_replace
[[noreturn]] void sub_140b99a80(const char* what);                   // std::__throw_out_of_range
// game code
void sub_140077b60(RawString* s, std::uint64_t len, std::uint64_t value);  // to_string(ulong) writer
RawString* sub_140434a10(RawString* result);     // "expected no observable effect" check result
RawString* sub_140434100(RawString* result, RawString* text);
void sub_140433dd0(gt::store::W6ByteVector* out, void* text, void* items);
void sub_140433be0(void* target, std::uint32_t a, std::uint32_t b, gt::store::W6ByteVector* bytes);
}

namespace gt::store {

namespace {

// Landing pad of the heap clone: destroy the half-built std::function copy
// (manager op 3 when set) and free it, then resume unwinding.
struct HeapFunctionGuard {
    RawStdFunction* f;
    bool armed;
    ~HeapFunctionGuard() {
        if (!armed) return;
        if (f->manager != nullptr) f->manager(f, f, 3);
        sub_140af1ff0(f, 0x20);
    }
};

inline bool HeapFunctionManager(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        auto* from = static_cast<RawStdFunction*>(*src);
        auto* copy = static_cast<RawStdFunction*>(sub_140af2030(0x20));
        copy->manager = nullptr;
        copy->invoker = nullptr;
        copy->storage[0] = 0;
        copy->storage[1] = 0;
        if (from->manager != nullptr) {
            HeapFunctionGuard guard{copy, true};
            from->manager(copy, from, 2);
            guard.armed = false;
            copy->manager = from->manager;
            copy->invoker = from->invoker;
        }
        *dest = copy;
    } else if (op == 3) {
        auto* f = static_cast<RawStdFunction*>(*dest);
        if (f != nullptr) {
            if (f->manager != nullptr) f->manager(f, f, 3);
            sub_140af1ff0(f, 0x20);
        }
    }
    return false;
}

// Landing pad of the packet closure clone: free the 0x28-byte block.
struct ClosureBlockGuard {
    W6PacketClosure* c;
    bool armed;
    ~ClosureBlockGuard() {
        if (armed) sub_140af1ff0(c, 0x28);
    }
};

// Landing pad: free a byte vector buffer captured before the call.
struct ByteBufferGuard {
    std::uint8_t* p;
    std::uint8_t* cap;
    ~ByteBufferGuard() {
        if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(cap - p));
    }
};

// Landing pad / scope end of a local std::string: _M_dispose.
struct LocalStringGuard {
    RawString* s;
    bool armed;
    ~LocalStringGuard() {
        if (armed) sub_140acf650(s);
    }
};

inline RawString* EmptyString(RawString* r) {
    r->buf[0] = 0;
    r->p = r->buf;
    r->n = 0;
    return r;
}

// Inlined basic_string(const char*, n) for n > 15: p = local buffer, then
// _M_create(n, 0), copy, terminate, set length.
inline RawString* LongString(RawString* r, const char* text, std::uint64_t n) {
    r->p = r->buf;
    std::uint64_t cap = n;
    char* p = sub_140ad2550(r, &cap, 0);
    r->p = p;
    r->cap = cap;
    __builtin_memcpy(p, text, n);
    r->p[cap] = 0;
    r->n = cap;
    return r;
}

// Inlined std::map<int, ...>::lower_bound(7771) on the tree whose header is
// at owner+0x148 (root at +0x150, node key at +0x20).  Returns the header
// when nothing is found.
inline std::uint8_t* LowerBound7771(std::uint8_t* header, std::uint8_t* x) {
    std::uint8_t* y = header;
    while (x != nullptr) {
        std::uint8_t* left = GB_FIELD(std::uint8_t*, x, 0x10);
        std::uint8_t* right = GB_FIELD(std::uint8_t*, x, 0x18);
        if (GB_FIELD(std::int32_t, x, 0x20) > 7770) {
            y = x;
            x = left;
        } else {
            x = right;
        }
    }
    return y;
}

}  // namespace

// 0x140447b80: std::function manager of
// App::VerifyW6VariantNetwork(void)::{lambda(int,std::array<gt::WireVariant,6ull> const&)#3}
// (typeinfo 0x140c55710).
bool sub_140447b80(void** dest, void** src, std::int32_t op) {
    return HeapFunctionManager(dest, src, op, GB_GP(void, 0x140c55710));
}

// 0x140447ca0: ... {lambda(int,std::array<gt::WireVariant,6ull> const&)#4} (typeinfo 0x140c55700).
bool sub_140447ca0(void** dest, void** src, std::int32_t op) {
    return HeapFunctionManager(dest, src, op, GB_GP(void, 0x140c55700));
}

// 0x140447dc0: ... {lambda(int)#2} (typeinfo 0x140c556f0).
bool sub_140447dc0(void** dest, void** src, std::int32_t op) {
    return HeapFunctionManager(dest, src, op, GB_GP(void, 0x140c556f0));
}

// 0x140447ee0: ... {lambda(int,std::array<gt::WireVariant,6ull> const&)#5} (typeinfo 0x140c556e0).
bool sub_140447ee0(void** dest, void** src, std::int32_t op) {
    return HeapFunctionManager(dest, src, op, GB_GP(void, 0x140c556e0));
}

// 0x140448000: std::function manager of the heap packet closure
// {lambda(std::string const&,int,int,std::vector<unsigned char>,unsigned int,
// std::string const&,std::function<std::string ()>)#1}::operator()::{lambda()#1}
// (typeinfo 0x140c55c30).
bool sub_140448000(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c55c30);
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        auto* from = static_cast<W6PacketClosure*>(*src);
        auto* copy = static_cast<W6PacketClosure*>(sub_140af2030(0x28));
        std::int64_t n = from->bytes.end - from->bytes.begin;
        GB_FIELD(std::uint64_t, copy, 0x0) = GB_FIELD(std::uint64_t, from, 0x0);
        GB_FIELD(std::uint64_t, copy, 0x8) = GB_FIELD(std::uint64_t, from, 0x8);
        copy->bytes.cap = nullptr;
        copy->bytes.begin = nullptr;
        copy->bytes.end = nullptr;
        std::uint8_t* p;
        if (n != 0) {
            ClosureBlockGuard guard{copy, true};
            p = static_cast<std::uint8_t*>(sub_140af2030(static_cast<std::uint64_t>(n)));
            guard.armed = false;
        } else {
            p = nullptr;
        }
        copy->bytes.begin = p;
        copy->bytes.end = p;
        copy->bytes.cap = p + n;
        std::int64_t len = from->bytes.end - from->bytes.begin;
        if (len > 0) {
            p = static_cast<std::uint8_t*>(memcpy(p, from->bytes.begin,
                                                   static_cast<std::uint64_t>(len))) + len;
        }
        copy->bytes.end = p;
        *dest = copy;
    } else if (op == 3) {
        auto* c = static_cast<W6PacketClosure*>(*dest);
        if (c != nullptr) {
            if (c->bytes.begin != nullptr) {
                sub_140af1ff0(c->bytes.begin,
                              static_cast<std::uint64_t>(c->bytes.cap - c->bytes.begin));
            }
            sub_140af1ff0(c, 0x28);
        }
    }
    return false;
}

// 0x140448170: void() invoker of the packet closure: hand the captured bytes
// to sub_140433be0 on owner+0xdc00.
void sub_140448170(W6PacketClosure** functor) {
    W6PacketClosure* c = *functor;
    sub_140433be0(static_cast<std::uint8_t*>(c->app) + 0xdc00, c->value_8, c->value_c, &c->bytes);
}

// 0x140448190: void() invoker of a heap closure that builds the byte vector
// first: sub_140433dd0(text at +0x10, items at +0x30), then sends it like
// 0x140448170 and frees the temporary buffer.
// layout: closure +0x00 owner, +0x08/+0x0c u32, +0x10 std::string, +0x30 vector
void sub_140448190(std::uint8_t** functor) {
    std::uint8_t* c = *functor;
    std::uint8_t* target = GB_FIELD(std::uint8_t*, c, 0x0) + 0xdc00;
    W6ByteVector tmp;
    sub_140433dd0(&tmp, c + 0x10, c + 0x30);
    ByteBufferGuard guard{tmp.begin, tmp.cap};
    sub_140433be0(target, GB_FIELD(std::uint32_t, c, 0x8), GB_FIELD(std::uint32_t, c, 0xc), &tmp);
}

// 0x140448230 .. 0x1404484b0 (21 copies): std::string() invokers whose
// check result is "no observable effect" (sub_140434a10).
#define GB_W6_NO_EFFECT_INVOKER(name)                     \
    RawString* name(RawString* result, void* /*functor*/) { \
        sub_140434a10(result);                            \
        return result;                                    \
    }
GB_W6_NO_EFFECT_INVOKER(sub_140448230)
GB_W6_NO_EFFECT_INVOKER(sub_140448250)
GB_W6_NO_EFFECT_INVOKER(sub_140448270)
GB_W6_NO_EFFECT_INVOKER(sub_140448290)
GB_W6_NO_EFFECT_INVOKER(sub_1404482b0)
GB_W6_NO_EFFECT_INVOKER(sub_1404482d0)
GB_W6_NO_EFFECT_INVOKER(sub_1404482f0)
GB_W6_NO_EFFECT_INVOKER(sub_140448310)
GB_W6_NO_EFFECT_INVOKER(sub_140448330)
GB_W6_NO_EFFECT_INVOKER(sub_140448350)
GB_W6_NO_EFFECT_INVOKER(sub_140448370)
GB_W6_NO_EFFECT_INVOKER(sub_140448390)
GB_W6_NO_EFFECT_INVOKER(sub_1404483b0)
GB_W6_NO_EFFECT_INVOKER(sub_1404483d0)
GB_W6_NO_EFFECT_INVOKER(sub_1404483f0)
GB_W6_NO_EFFECT_INVOKER(sub_140448410)
GB_W6_NO_EFFECT_INVOKER(sub_140448430)
GB_W6_NO_EFFECT_INVOKER(sub_140448450)
GB_W6_NO_EFFECT_INVOKER(sub_140448470)
GB_W6_NO_EFFECT_INVOKER(sub_140448490)
GB_W6_NO_EFFECT_INVOKER(sub_1404484b0)
#undef GB_W6_NO_EFFECT_INVOKER

// 0x1404484d0 / 0x140448540: u64 at owner+0x168 == 2 -> no-effect result,
// otherwise "roster changed".
RawString* sub_1404484d0(RawString* result, std::uint8_t** functor) {
    if (GB_FIELD(std::uint64_t, *functor, 0x168) == 2) {
        sub_140434a10(result);
        return result;
    }
    result->p = result->buf;
    __builtin_memcpy(result->buf, "roster changed", 15);
    result->n = 14;
    return result;
}
RawString* sub_140448540(RawString* result, std::uint8_t** functor) {
    if (GB_FIELD(std::uint64_t, *functor, 0x168) == 2) {
        sub_140434a10(result);
        return result;
    }
    result->p = result->buf;
    __builtin_memcpy(result->buf, "roster changed", 15);
    result->n = 14;
    return result;
}

// 0x1404485b0: u16 at owner+0x108 non-zero -> "base weather not stored".
RawString* sub_1404485b0(RawString* result, std::uint8_t** functor) {
    bool zero = GB_FIELD(std::uint16_t, *functor, 0x108) == 0;
    result->p = result->buf;
    if (zero) {
        result->buf[0] = 0;
        result->n = 0;
        return result;
    }
    return LongString(result, "base weather not stored", 23);
}

// 0x140448640: owner+0xe5a0 == 0 and owner+0xe5a1 == 1 -> no-effect result.
RawString* sub_140448640(RawString* result, std::uint8_t** functor) {
    std::uint8_t* o = *functor;
    if (GB_FIELD(std::uint8_t, o, 0xe5a0) == 0 && GB_FIELD(std::uint8_t, o, 0xe5a1) == 1) {
        sub_140434a10(result);
        return result;
    }
    return LongString(result, "OnSetBetaSilent(0): expected +a30 = 0 and +0x878 = 1 (0x2409bc)", 63);
}

// 0x1404486e0: roster map (owner+0x148) still contains key 7771 ->
// "remote avatar still in the roster".
RawString* sub_1404486e0(RawString* result, std::uint8_t** functor) {
    std::uint8_t* o = *functor;
    std::uint8_t* root = GB_FIELD(std::uint8_t*, o, 0x150);
    if (root != nullptr) {
        std::uint8_t* header = o + 0x148;
        std::uint8_t* y = LowerBound7771(header, root);
        if (header != y && !(GB_FIELD(std::int32_t, y, 0x20) > 7771)) {
            return LongString(result, "remote avatar still in the roster", 33);
        }
    }
    return EmptyString(result);
}

// 0x1404487d0: closure {owner*, u32* flag}; owner+0x10ea6 clear ->
// "session dropped ...", else *flag == 0 -> reply-watch failure text.
RawString* sub_1404487d0(RawString* result, std::uint8_t** functor) {
    std::uint8_t* c = *functor;
    char* buf = result->buf;
    if (GB_FIELD(std::uint8_t, GB_FIELD(std::uint8_t*, c, 0x0), 0x10ea6) != 0) {
        std::uint32_t v = *GB_FIELD(std::uint32_t*, c, 0x8);
        result->p = buf;
        if (v != 0) {
            result->buf[0] = 0;
            result->n = 0;
            return result;
        }
        return LongString(result, "SendPing did not start the reply watch (GameLogic+0x11c)", 56);
    }
    result->p = buf;
    return LongString(result, "session dropped by a quick foreground return", 44);
}

// 0x140448900: owner+0x10ea6 set -> deadline failure text.
RawString* sub_140448900(RawString* result, std::uint8_t** functor) {
    bool zero = GB_FIELD(std::uint8_t, *functor, 0x10ea6) == 0;
    result->p = result->buf;
    if (zero) {
        result->buf[0] = 0;
        result->n = 0;
        return result;
    }
    return LongString(result, "foreground return after the 20 s deadline did not disconnect", 60);
}

// 0x1404489a0: roster map entry 7771 must exist and its name (std::string at
// node+0x60) must be "W6REMOTE"; map::at throws out_of_range on the second
// lookup (unreachable after the first one succeeded).
RawString* sub_1404489a0(RawString* result, std::uint8_t** functor) {
    std::uint8_t* o = *functor;
    std::uint8_t* root = GB_FIELD(std::uint8_t*, o, 0x150);
    if (root != nullptr) {
        std::uint8_t* header = o + 0x148;
        std::uint8_t* y = LowerBound7771(header, root);
        if (header != y && !(GB_FIELD(std::int32_t, y, 0x20) > 7771)) {
            std::uint8_t* z = LowerBound7771(header, root);
            if (header == z || GB_FIELD(std::int32_t, z, 0x20) > 7771) {
                sub_140b99a80(GB_GP(const char, 0x140c53880));  // "map::at"
            }
            if (GB_FIELD(std::uint64_t, z, 0x68) == 8 &&
                *GB_FIELD(std::uint64_t*, z, 0x60) == 0x45544F4D45523657ull) {  // "W6REMOTE"
                return EmptyString(result);
            }
        }
    }
    return LongString(result, "remote avatar 7771 not in the roster", 36);
}

// 0x140448b10: u64 at owner+0x168 == 2 -> no-effect result, otherwise
// "roster changed: " + std::to_string(value).
RawString* sub_140448b10(RawString* result, std::uint8_t** functor) {
    std::uint64_t value = GB_FIELD(std::uint64_t, *functor, 0x168);
    if (value == 2) {
        sub_140434a10(result);
        return result;
    }
    std::uint32_t len;
    if (value <= 9) {
        len = 1;
    } else {
        std::uint64_t v = value;
        std::uint32_t n = 1;
        for (;;) {
            if (v <= 0x63) { len = n + 1; break; }
            if (v <= 0x3e7) { len = n + 2; break; }
            if (v <= 0x270f) { len = n + 3; break; }
            n += 4;
            if (v <= 0x1869f) { len = n; break; }
            v /= 10000;
        }
    }
    RawString num;
    num.buf[0] = 0;
    num.p = num.buf;
    num.n = 0;
    sub_140077b60(&num, len, value);
    RawString* r;
    {
        LocalStringGuard guard{&num, true};
        r = sub_140acf670(&num, 0, 0, GB_GP(const char, 0x140c53888), 16);  // "roster changed: "
        guard.armed = false;
    }
    // std::string move construction from the _M_replace result.
    result->p = result->buf;
    if (r->p != r->buf) {
        result->p = r->p;
        result->cap = r->cap;
    } else {
        std::uint32_t count = static_cast<std::uint32_t>(r->n + 1);
        __builtin_memcpy(result->buf, r->buf, count);
    }
    result->n = r->n;
    r->p = r->buf;
    r->buf[0] = 0;
    r->n = 0;
    if (num.p != num.buf) sub_140af1ff0(num.p, num.cap + 1);
    return result;
}

// 0x140448e20: sub_140434100(result, "console|W6 dummy console line").
RawString* sub_140448e20(RawString* result, void* /*functor*/) {
    RawString tmp;
    tmp.p = tmp.buf;
    LongString(&tmp, "console|W6 dummy console line", 29);
    {
        LocalStringGuard guard{&tmp, true};
        sub_140434100(result, &tmp);
        guard.armed = false;
    }
    if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, tmp.cap + 1);
    return result;
}

// 0x140448ed0: sub_140434100(result, "overlay|W6 dummy overlay").
RawString* sub_140448ed0(RawString* result, void* /*functor*/) {
    RawString tmp;
    tmp.p = tmp.buf;
    LongString(&tmp, "overlay|W6 dummy overlay", 24);
    {
        LocalStringGuard guard{&tmp, true};
        sub_140434100(result, &tmp);
        guard.armed = false;
    }
    if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, tmp.cap + 1);
    return result;
}

// 0x140448f80: sub_140434100(result, "overlay|").
RawString* sub_140448f80(RawString* result, void* /*functor*/) {
    RawString tmp;
    __builtin_memcpy(tmp.buf, "overlay|", 8);
    tmp.p = tmp.buf;
    tmp.buf[8] = 0;
    tmp.n = 8;
    {
        LocalStringGuard guard{&tmp, true};
        sub_140434100(result, &tmp);
        guard.armed = false;
    }
    if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, tmp.cap + 1);
    return result;
}

}  // namespace gt::store

GB_HOOK(0x140447b80, gt::store::sub_140447b80)
GB_HOOK(0x140447ca0, gt::store::sub_140447ca0)
GB_HOOK(0x140447dc0, gt::store::sub_140447dc0)
GB_HOOK(0x140447ee0, gt::store::sub_140447ee0)
GB_HOOK(0x140448000, gt::store::sub_140448000)
GB_HOOK(0x140448170, gt::store::sub_140448170)
GB_HOOK(0x140448190, gt::store::sub_140448190)
GB_HOOK(0x140448230, gt::store::sub_140448230)
GB_HOOK(0x140448250, gt::store::sub_140448250)
GB_HOOK(0x140448270, gt::store::sub_140448270)
GB_HOOK(0x140448290, gt::store::sub_140448290)
GB_HOOK(0x1404482b0, gt::store::sub_1404482b0)
GB_HOOK(0x1404482d0, gt::store::sub_1404482d0)
GB_HOOK(0x1404482f0, gt::store::sub_1404482f0)
GB_HOOK(0x140448310, gt::store::sub_140448310)
GB_HOOK(0x140448330, gt::store::sub_140448330)
GB_HOOK(0x140448350, gt::store::sub_140448350)
GB_HOOK(0x140448370, gt::store::sub_140448370)
GB_HOOK(0x140448390, gt::store::sub_140448390)
GB_HOOK(0x1404483b0, gt::store::sub_1404483b0)
GB_HOOK(0x1404483d0, gt::store::sub_1404483d0)
GB_HOOK(0x1404483f0, gt::store::sub_1404483f0)
GB_HOOK(0x140448410, gt::store::sub_140448410)
GB_HOOK(0x140448430, gt::store::sub_140448430)
GB_HOOK(0x140448450, gt::store::sub_140448450)
GB_HOOK(0x140448470, gt::store::sub_140448470)
GB_HOOK(0x140448490, gt::store::sub_140448490)
GB_HOOK(0x1404484b0, gt::store::sub_1404484b0)
GB_HOOK(0x1404484d0, gt::store::sub_1404484d0)
GB_HOOK(0x140448540, gt::store::sub_140448540)
GB_HOOK(0x1404485b0, gt::store::sub_1404485b0)
GB_HOOK(0x140448640, gt::store::sub_140448640)
GB_HOOK(0x1404486e0, gt::store::sub_1404486e0)
GB_HOOK(0x1404487d0, gt::store::sub_1404487d0)
GB_HOOK(0x140448900, gt::store::sub_140448900)
GB_HOOK(0x1404489a0, gt::store::sub_1404489a0)
GB_HOOK(0x140448b10, gt::store::sub_140448b10)
GB_HOOK(0x140448e20, gt::store::sub_140448e20)
GB_HOOK(0x140448ed0, gt::store::sub_140448ed0)
GB_HOOK(0x140448f80, gt::store::sub_140448f80)
