// Batch gt-0470 (index 469): 0x1407c71b0 .. 0x1407cbb80.
// NaN-propagating float add, the std::function manager of the
// WorldRenderer::DrawSilkwormTile lambda, std::function "service unavailable"
// guards, item-cache acceptance / login flow (0x1407c78e0), pet field
// byte accessors (data at +0x8 or the mirror pointer at +0x238, 0x22c bytes),
// pet copy, avatar renderer resource field switch, hand-spot field accessors
// (mirror pointer at +0x1200).
// Translated from the assembly (rebuild-asm/text/chunks/1407c0ce0.asm,
// out/cache/text.dis), cross-checked with Hex-Rays.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

using gt::enet::RawStdFunction;
using gt::enet::RawString;

namespace gt::avatar::b469 {
struct Vec2 {
    float x;
    float y;
};
static_assert(sizeof(Vec2) == 8);
}  // namespace gt::avatar::b469

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                      // std::__throw_bad_function_call
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void sub_140075c40(void* str, const char* s, void* alloc);              // string(const char*, const allocator&)
void sub_140ad2440(void* dst, const void* src);                         // string::_M_assign
void sub_140acf650(void* str);                                          // string::_M_dispose()
void sub_140ac6080(void* exc, const char* what);                        // invalid_argument(const char*)
void sub_140ac61e0(void* exc);                                          // ~invalid_argument()
void sub_140aa5ba0(void* exc, const char* what);                        // logic_error(const char*)
void sub_140aa5e20(void* exc);                                          // ~logic_error()

// game code
RawStdFunction* sub_1407c7350(RawStdFunction* f);
void* sub_1407a1710(void* owner, std::int32_t id, void* key);
std::uint32_t sub_14073eba0(void* elem, std::int32_t field);
void sub_1407a6a30(std::int32_t a1, std::uint32_t a2, std::uint32_t a3, gt::avatar::b469::Vec2 pos,
                   gt::avatar::b469::Vec2 scale, std::int32_t a6, std::uint32_t a7, std::int32_t a8,
                   std::uint64_t a9, std::int32_t a10, void* a11);
std::uint32_t sub_1407c8080(void* self, std::uint32_t off);
void sub_1407c81a0(void* self, std::uint32_t off, std::uint32_t v);
std::uint32_t sub_1407c7fe0(void* self, std::uint32_t off);
void sub_1407c7e80(void* self, std::uint32_t off, std::uint32_t v);
}

namespace gt::avatar {

namespace {

using b469::Vec2;

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// throw <invalid_argument, typeinfo pointer read from 0x140d06aa0>(msg)
[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140ac6080(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// throw std::logic_error(msg)   (typeinfo pointer read from 0x140d06a10)
[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa5ba0(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// "Pet field bounds"
[[noreturn]] void ThrowPetBounds() { ThrowInvalidArgument(GB_GP(const char, 0x140cb3a33)); }
// "Hand-spot field bounds"
[[noreturn]] void ThrowHandSpotBounds() { ThrowInvalidArgument(GB_GP(const char, 0x140cb3fec)); }

// std::string whose landing pad runs _M_dispose; the normal path disposes
// inline (operator delete(p, capacity + 1) when not using the SSO buffer).
struct StrGuard {
    RawString* s;
    bool live;
    ~StrGuard() {
        if (live) sub_140acf650(s);
    }
    void Dispose() {
        live = false;
        if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
    }
};

inline void RequireCallable(const RawStdFunction* f) {
    if (f->manager == nullptr) sub_140b99cb0();
}

template <class Sig>
inline Sig* Invoker(const RawStdFunction* f) {
    return reinterpret_cast<Sig*>(f->invoker);
}

// Pet field storage: the object at +0x238 when set, otherwise +0x8.
inline std::uint8_t* PetData(void* o) {
    std::uint8_t* p = GB_FIELD(std::uint8_t*, o, 0x238);
    return p != nullptr ? p : static_cast<std::uint8_t*>(o) + 8;
}

// Hand-spot storage: the object at +0x1200 when set, otherwise the object.
inline std::uint8_t* HandSpot(void* o) {
    std::uint8_t* p = GB_FIELD(std::uint8_t*, o, 0x1200);
    return p != nullptr ? p : static_cast<std::uint8_t*>(o);
}

inline std::uint32_t Le32(const std::uint8_t* d, std::uint32_t off) {
    return static_cast<std::uint32_t>(d[off]) | static_cast<std::uint32_t>(d[off + 1]) << 8 |
           static_cast<std::uint32_t>(d[off + 2]) << 16 | static_cast<std::uint32_t>(d[off + 3]) << 24;
}

inline std::uint32_t FloatBits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}

inline float BitsFloat(std::uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

// Inlined read (src mirror resolved once) + write (dst mirror re-resolved
// per byte) of one 4-byte pet field, as in 0x1407c8d20.
inline void CopyPetField4(void* src, void* dst, std::uint32_t off) {
    if (off + 4 > 0x22c) ThrowPetBounds();
    std::uint32_t v = Le32(PetData(src), off);
    PetData(dst)[off] = static_cast<std::uint8_t>(v);
    PetData(dst)[off + 1] = static_cast<std::uint8_t>(v >> 8);
    PetData(dst)[off + 2] = static_cast<std::uint8_t>(v >> 16);
    PetData(dst)[off + 3] = static_cast<std::uint8_t>(v >> 24);
}

}  // namespace

// 0x1407c71b0: a + b with explicit NaN propagation (signalling NaNs are
// quietened, a NaN operand wins, inf + -inf yields the constant at
// 0x140cb4ae4).
float sub_1407c71b0(float a, float b) {
    const std::uint32_t A = FloatBits(a);
    const std::uint32_t B = FloatBits(b);
    if ((~A & 0x7f800000u) == 0) {
        if ((A & 0x7fffffu) != 0) {
            // a is NaN
            if ((A & 0x400000u) == 0) return BitsFloat(A | 0x400000u);
            if ((~B & 0x7f800000u) != 0) return a;
            if ((B & 0x7fffffu) == 0) return a;
            if ((B & 0x400000u) == 0) return BitsFloat(B | 0x400000u);
            return a;
        }
        // a is inf
        if ((~B & 0x7f800000u) == 0) {
            if ((B & 0x7fffffu) != 0) {
                if ((B & 0x400000u) == 0) return BitsFloat(B | 0x400000u);
                return b;
            }
        } else if ((B & 0x7fffffffu) != 0x7f800000u) {
            return a + b;
        }
        if (A == B) return a + b;
        return GB_G(float, 0x140cb4ae4);
    }
    if ((~B & 0x7f800000u) == 0) {
        if ((B & 0x7fffffu) != 0) {
            if ((B & 0x400000u) != 0) return b;
            return BitsFloat(B | 0x400000u);
        }
        // b is inf, a is finite
        if ((A & 0x7fffffffu) != 0x7f800000u) return a + b;
        if (A == B) return a + b;
        return GB_G(float, 0x140cb4ae4);
    }
    return a + b;
}

// 0x1407c72a0: std::function manager of the locally stored
// WorldRenderer::DrawSilkwormTile(...)::{lambda()#1}.
bool sub_1407c72a0(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140cb49e8);  // typeinfo for the lambda
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}

// 0x1407c72e0: lambda invoker: call the std::functions at +0x60 and +0x80 of
// the captured object, pass the latter's int result to the one at +0xa0.
std::uint64_t sub_1407c72e0(std::uint8_t** closure) {
    std::uint8_t* o = *closure;
    auto* f60 = reinterpret_cast<RawStdFunction*>(o + 0x60);
    RequireCallable(f60);
    Invoker<void(void*)>(f60)(f60);
    o = *closure;
    auto* f80 = reinterpret_cast<RawStdFunction*>(o + 0x80);
    RequireCallable(f80);
    std::int32_t v = Invoker<std::int32_t(void*)>(f80)(f80);
    o = *closure;
    auto* fa0 = reinterpret_cast<RawStdFunction*>(o + 0xa0);
    RequireCallable(fa0);
    return Invoker<std::uint64_t(void*, std::int32_t*)>(fa0)(fa0, &v);
}

// 0x1407c7350: return the std::function, throw std::logic_error
// "Item cache acceptance service unavailable" when it is empty.
RawStdFunction* sub_1407c7350(RawStdFunction* f) {
    if (f->manager == nullptr) ThrowLogicError(GB_GP(const char, 0x140cb38e0));
    return f;
}

namespace {
inline void PetObjectDestroyBody(std::uint8_t* self) {
    PetData(self)[0] = 0x30;
    PetData(self)[1] = 0xc1;
    PetData(self)[2] = 0x51;
    PetData(self)[3] = 0x00;
    auto* s = reinterpret_cast<RawString*>(self + 0x248);
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}
}  // namespace

// 0x1407c73b0: deleting destructor (object size 0x268).
void sub_1407c73b0(std::uint8_t* self) {
    PetObjectDestroyBody(self);
    sub_140af1ff0(self, 0x268);
}

// 0x1407c7440: look up native character object 0x148e and pass it through the
// pointer bridge std::function at +0x508 of the captured character.
std::uint64_t sub_1407c7440(std::uint8_t** closure) {
    std::uint8_t* x = *reinterpret_cast<std::uint8_t**>(closure[0]);
    auto* f48 = reinterpret_cast<RawStdFunction*>(x + 0x48);
    if (f48->manager == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cb3910));  // "Original clothing cache owner unavailable"
    void* owner = Invoker<void*(void*)>(f48)(f48);
    void* obj = sub_1407a1710(owner, 0x148e, closure[1] + 0x68);
    if (obj == nullptr) return 0;
    std::uint8_t* c = closure[1];
    auto* f508 = reinterpret_cast<RawStdFunction*>(c + 0x508);
    if (f508->manager == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cb3940));  // "Native character object pointer bridge unavailable"
    void* arg = obj;
    return Invoker<std::uint64_t(void*, void**)>(f508)(f508, &arg);
}

namespace {
inline std::uint32_t ItemSlotField(std::uint8_t** closure, std::uint32_t owner_msg, std::uint32_t storage_msg) {
    std::uint8_t* x = closure[0];
    auto* f20 = reinterpret_cast<RawStdFunction*>(x + 0x20);
    RequireCallable(f20);
    std::uint8_t* vec = Invoker<std::uint8_t*(void*)>(f20)(f20);
    if (vec == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140000000ull + owner_msg));
    std::uint8_t* c = closure[1];
    std::uint8_t* m = GB_FIELD(std::uint8_t*, c, 0x238);
    std::uint32_t id = m != nullptr ? GB_FIELD(std::uint16_t, m, 0x3c) : GB_FIELD(std::uint16_t, c, 0x44);
    std::uint64_t idx = static_cast<std::uint32_t>(id + 1);
    std::uint8_t* begin = GB_FIELD(std::uint8_t*, vec, 0x8);
    std::uint8_t* end = GB_FIELD(std::uint8_t*, vec, 0x10);
    std::uint64_t count =
        static_cast<std::uint64_t>(static_cast<std::int64_t>(end - begin) >> 3) * 0xaf8af8af8af8af8bull;
    if (idx >= count) ThrowInvalidArgument(GB_GP(const char, 0x140000000ull + storage_msg));
    return sub_14073eba0(begin + idx * 0x118, 0x48);
}
}  // namespace

// 0x1407c7520: field 0x48 of the attachment item (id at +0x3c + 1).
std::uint32_t sub_1407c7520(std::uint8_t** closure) {
    // "Attachment item owner unavailable" / "Attachment item storage unavailable"
    return ItemSlotField(closure, 0xcb3978, 0xcb39a0);
}

// 0x1407c7620: field 0x48 of the pet item (id at +0x3c + 1).
std::uint32_t sub_1407c7620(std::uint8_t** closure) {
    // "Pet item owner unavailable" / "Pet item storage unavailable"
    return ItemSlotField(closure, 0xcb39c4, 0xcb39df);
}

// 0x1407c7720: local lambda: position = float pair at +0xe3c of the resolved
// avatar (mirror at +0x1200) * scale + origin [+ offset * scale], then draw.
void sub_1407c7720(void** closure, std::uint32_t a2, std::uint32_t a3, std::uint32_t a4, float ox, float oy,
                   std::uint8_t add_offset) {
    std::uint8_t* x = static_cast<std::uint8_t*>(closure[0]);
    auto* fe0 = reinterpret_cast<RawStdFunction*>(x + 0xe0);
    RequireCallable(fe0);
    Invoker<void(void*)>(fe0)(fe0);
    void** p = static_cast<void**>(closure[1]);
    auto* f = static_cast<RawStdFunction*>(p[0]);
    std::int32_t key = GB_FIELD(std::int32_t, p[1], 0x3c);
    RequireCallable(f);
    std::uint8_t* av = Invoker<std::uint8_t*(void*, std::int32_t*)>(f)(f, &key);
    std::uint8_t* r = static_cast<std::uint8_t*>(closure[2]);
    Vec2 scale;
    std::memcpy(&scale, r + 0x54, 8);
    std::uint8_t* m = GB_FIELD(std::uint8_t*, av, 0x1200);
    if (m != nullptr) av = m;
    const float px = BitsFloat(Le32(av, 0xe3c));
    const float py = BitsFloat(Le32(av, 0xe40));
    const float fx = *static_cast<float*>(closure[3]);
    const float fy = *static_cast<float*>(closure[4]);
    Vec2 pos;
    pos.x = px * scale.x + fx;
    pos.y = py * scale.y + fy;
    if (add_offset != 0) {
        pos.x = pos.x + ox * scale.x;
        pos.y = pos.y + oy * scale.y;
    }
    std::int32_t k = *static_cast<std::int32_t*>(closure[5]);
    void* fn = static_cast<std::uint8_t*>(closure[0]) + 0xe0;
    sub_1407a6a30(GB_FIELD(std::int32_t, r, 0x6c), a2, a3, pos, scale, 2, a4, 0, 0, k, fn);
}

// 0x1407c78e0: item cache acceptance / login step: report "Processing
// connection...", store host strings, then either send "action|enter_game\n"
// or check the items.dat state and send "action|refresh_item_data\n".
void sub_1407c78e0(std::int32_t expected, const RawString* s1, const RawString* s2, RawString* out,
                   std::uint8_t* cb) {
    auto F = [cb](std::uint32_t off) { return reinterpret_cast<RawStdFunction*>(cb + off); };
    if (F(0x00)->manager == nullptr) ThrowLogicError(GB_GP(const char, 0x140cb38e0));
    RawString s70;
    s70.p = s70.buf;
    {
        std::uint64_t len = 0x18;
        char* q = sub_140ad2550(&s70, &len, 0);
        s70.p = q;
        s70.cap = len;
        std::memcpy(q, "Processing connection...", 0x18);
        s70.p[len] = 0;
        s70.n = len;
    }
    StrGuard g70{&s70, true};
    RequireCallable(F(0x00));
    Invoker<void(void*, RawString*)>(F(0x00))(F(0x00), &s70);
    g70.Dispose();
    sub_140ad2440(out, s1);
    sub_140ad2440(reinterpret_cast<std::uint8_t*>(out) + 0x20, s2);
    if (F(0x20)->manager == nullptr) ThrowLogicError(GB_GP(const char, 0x140cb38e0));
    std::int32_t state = Invoker<std::int32_t(void*)>(F(0x20))(F(0x20));
    if (state > 1) {
        char alloc;
        sub_140075c40(&s70, GB_GP(const char, 0x140cb39fc), &alloc);  // "action|enter_game\n"
        g70.live = true;
        RawStdFunction* f140 = sub_1407c7350(F(0x140));
        RequireCallable(f140);
        std::int32_t net = Invoker<std::int32_t(void*)>(f140)(f140);
        RawStdFunction* f160 = sub_1407c7350(F(0x160));
        std::int32_t kind = 2;
        std::int32_t peer = net;
        RequireCallable(f160);
        Invoker<void(void*, std::int32_t*, RawString*, std::int32_t*)>(f160)(f160, &kind, &s70, &peer);
        g70.Dispose();
        return;
    }
    RawStdFunction* f40 = sub_1407c7350(F(0x40));
    {
        char alloc;
        sub_140075c40(&s70, GB_GP(const char, 0x140cb3a0f), &alloc);  // "items.dat"
    }
    g70.live = true;
    RequireCallable(f40);
    RawString s50;
    Invoker<void(RawString*, void*, RawString*)>(f40)(&s50, f40, &s70);
    StrGuard g50{&s50, true};
    g70.Dispose();
    RawStdFunction* f60 = sub_1407c7350(F(0x60));
    RequireCallable(f60);
    std::uint64_t info = Invoker<std::uint64_t(void*, RawString*)>(f60)(f60, &s50);
    const std::uint32_t hash = static_cast<std::uint32_t>(info);
    std::int32_t r = 0;
    if (hash != 0) {
        RawStdFunction* f80 = sub_1407c7350(F(0x80));
        std::uint32_t lo = hash;
        std::uint32_t hi = static_cast<std::uint32_t>(info >> 32);
        RequireCallable(f80);
        r = Invoker<std::int32_t(void*, std::uint32_t*, std::uint32_t*)>(f80)(f80, &lo, &hi);
    }
    if (expected == r) {
        RawStdFunction* fa0 = sub_1407c7350(F(0xa0));
        std::uint32_t h = hash;
        std::uint8_t yes = 1;
        RequireCallable(fa0);
        Invoker<void(void*, std::uint32_t*, std::uint8_t*)>(fa0)(fa0, &h, &yes);
        RawStdFunction* fc0 = sub_1407c7350(F(0xc0));
        RequireCallable(fc0);
        Invoker<void(void*)>(fc0)(fc0);
    } else {
        {
            char alloc;
            sub_140075c40(&s70, GB_GP(const char, 0x140cb3a19), &alloc);  // "action|refresh_item_data\n"
        }
        g70.live = true;
        RawStdFunction* f140 = sub_1407c7350(F(0x140));
        RequireCallable(f140);
        std::int32_t net = Invoker<std::int32_t(void*)>(f140)(f140);
        RawStdFunction* f160 = sub_1407c7350(F(0x160));
        std::int32_t kind = 2;
        std::int32_t peer = net;
        RequireCallable(f160);
        Invoker<void(void*, std::int32_t*, RawString*, std::int32_t*)>(f160)(f160, &kind, &s70, &peer);
        g70.Dispose();
        RawStdFunction* fe0 = sub_1407c7350(F(0xe0));
        RequireCallable(fe0);
        Invoker<void(void*)>(fe0)(fe0);
        RawStdFunction* f100 = sub_1407c7350(F(0x100));
        RequireCallable(f100);
        Invoker<void(void*)>(f100)(f100);
        RawStdFunction* f120 = sub_1407c7350(F(0x120));
        std::uint8_t b3a = 1;
        std::uint8_t b39 = 1;
        std::int32_t i44 = 0;
        std::int32_t i40 = 0;
        std::uint8_t b38 = 1;
        RequireCallable(f120);
        Invoker<void(void*, std::uint8_t*, std::uint8_t*, std::int32_t*, std::int32_t*, std::uint8_t*)>(f120)(
            f120, &b3a, &b39, &i44, &i40, &b38);
    }
    if (hash != 0) {
        RawStdFunction* f180 = sub_1407c7350(F(0x180));
        std::uint32_t h = hash;
        RequireCallable(f180);
        Invoker<void(void*, std::uint32_t*)>(f180)(f180, &h);
    }
    g50.Dispose();
}

// 0x1407c7e00: destructor body (no delete) of the pet field object.
void sub_1407c7e00(std::uint8_t* self) { PetObjectDestroyBody(self); }

// 0x1407c7e80: store a 32-bit pet field (little endian).
void sub_1407c7e80(void* self, std::uint32_t off, std::uint32_t v) {
    if (off + 4 > 0x22c) ThrowPetBounds();
    PetData(self)[off] = static_cast<std::uint8_t>(v);
    PetData(self)[off + 1] = static_cast<std::uint8_t>(v >> 8);
    PetData(self)[off + 2] = static_cast<std::uint8_t>(v >> 16);
    PetData(self)[off + 3] = static_cast<std::uint8_t>(v >> 24);
}

// 0x1407c7f50: store a 16-bit pet field.
void sub_1407c7f50(void* self, std::uint32_t off, std::uint32_t v) {
    if (off + 2 > 0x22c) ThrowPetBounds();
    PetData(self)[off] = static_cast<std::uint8_t>(v);
    PetData(self)[off + 1] = static_cast<std::uint8_t>(v >> 8);
}

// 0x1407c7fe0: load a 32-bit pet field.
std::uint32_t sub_1407c7fe0(void* self, std::uint32_t off) {
    if (off + 4 > 0x22c) ThrowPetBounds();
    return Le32(PetData(self), off);
}

// 0x1407c8080: load an 8-bit pet field.
std::uint32_t sub_1407c8080(void* self, std::uint32_t off) {
    if (off + 1 > 0x22c) ThrowPetBounds();
    return PetData(self)[off];
}

// 0x1407c8100: load a 16-bit pet field.
std::uint32_t sub_1407c8100(void* self, std::uint32_t off) {
    if (off + 2 > 0x22c) ThrowPetBounds();
    const std::uint8_t* d = PetData(self);
    return static_cast<std::uint32_t>(d[off]) | static_cast<std::uint32_t>(d[off + 1]) << 8;
}

// 0x1407c81a0: store an 8-bit pet field.
void sub_1407c81a0(void* self, std::uint32_t off, std::uint32_t v) {
    if (off + 1 > 0x22c) ThrowPetBounds();
    PetData(self)[off] = static_cast<std::uint8_t>(v);
}

// 0x1407c8d20: copy the pet fields of src into dst (field offset tables at
// 0x140cb4ac0 and 0x140cb4a84, string at +0x248, 0x190 bytes at +0x9c).
void sub_1407c8d20(std::uint8_t* src, std::uint8_t* dst) {
    if (dst == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cb3a48));  // "Original pet copy destination unavailable"
    {
        const std::uint32_t* t = GB_GP(const std::uint32_t, 0x140cb4ac0);
        const std::uint32_t* const end = t + 9;
        std::uint32_t off = 4;
        for (;;) {
            CopyPetField4(src, dst, off);
            ++t;
            if (t == end) break;
            off = *t;
        }
    }
    sub_1407c81a0(dst, 0x34, sub_1407c8080(src, 0x34));
    sub_1407c7e80(dst, 0x38, sub_1407c7fe0(src, 0x38));
    {
        std::uint32_t v = sub_1407c7fe0(src, 0x3c);
        PetData(dst)[0x3c] = static_cast<std::uint8_t>(v);
        PetData(dst)[0x3d] = static_cast<std::uint8_t>(v >> 8);
        sub_1407c81a0(dst, 0x3e, v >> 16);
    }
    sub_1407c7e80(dst, 0x40, sub_1407c7fe0(src, 0x40));
    GB_FIELD(std::uint64_t, dst, 0x240) = GB_FIELD(std::uint64_t, src, 0x240);
    {
        const std::uint32_t* t = GB_GP(const std::uint32_t, 0x140cb4a84);
        const std::uint32_t* const end = t + 14;
        std::uint32_t off = 0x44;
        for (;;) {
            CopyPetField4(src, dst, off);
            if (t == end) break;
            off = *t;
            ++t;
        }
    }
    sub_140ad2440(dst + 0x248, src + 0x248);
    sub_1407c7e80(dst, 0x90, 0);
    sub_1407c7e80(dst, 0x94, sub_1407c7fe0(src, 0x94));
    sub_1407c7e80(dst, 0x98, sub_1407c7fe0(src, 0x98));
    sub_1407c7e80(dst, 0x5c, sub_1407c7fe0(src, 0x5c));
    if (dst != src) {
        std::uint8_t* d = PetData(dst) + 0x9c;
        std::uint8_t* s = PetData(src) + 0x9c;
        std::memmove(d, s, 0x190);
    }
}

// 0x1407ca250: address of the avatar renderer resource field for id 60..136.
std::int32_t* sub_1407ca250(std::uint8_t* self, std::int32_t id) {
    switch (static_cast<std::uint32_t>(id - 60)) {
        case 0: return reinterpret_cast<std::int32_t*>(self + 0x64);
        case 4: return reinterpret_cast<std::int32_t*>(self + 0x68);
        case 8: return reinterpret_cast<std::int32_t*>(self + 0x5c);
        case 12: return reinterpret_cast<std::int32_t*>(self + 0x6c);
        case 20: return reinterpret_cast<std::int32_t*>(self + 0x70);
        case 24: return reinterpret_cast<std::int32_t*>(self + 0x74);
        case 28: return reinterpret_cast<std::int32_t*>(self + 0x78);
        case 32: return reinterpret_cast<std::int32_t*>(self + 0x7c);
        case 36: return reinterpret_cast<std::int32_t*>(self + 0x80);
        case 44: return reinterpret_cast<std::int32_t*>(self + 0x84);
        case 48: return reinterpret_cast<std::int32_t*>(self + 0x88);
        case 52: return reinterpret_cast<std::int32_t*>(self + 0x8c);
        case 56: return reinterpret_cast<std::int32_t*>(self + 0x90);
        case 60: return reinterpret_cast<std::int32_t*>(self + 0x94);
        case 64: return reinterpret_cast<std::int32_t*>(self + 0x60);
        case 68: return reinterpret_cast<std::int32_t*>(self + 0x98);
        case 72: return reinterpret_cast<std::int32_t*>(self + 0x9c);
        case 76: return reinterpret_cast<std::int32_t*>(self + 0xa0);
        default:
            // "Unbound avatar renderer resource field"
            ThrowInvalidArgument(GB_GP(const char, 0x140cb3c60));
    }
}

// 0x1407ca770: load a 32-bit hand-spot field.
std::uint32_t sub_1407ca770(void* self, std::uint32_t off) {
    if (off > 0x11fc) ThrowHandSpotBounds();
    return Le32(HandSpot(self), off);
}

// 0x1407ca810: store a 32-bit hand-spot field.
void* sub_1407ca810(void* self, std::uint32_t off, std::uint32_t v) {
    if (off > 0x11fc) ThrowHandSpotBounds();
    HandSpot(self)[off] = static_cast<std::uint8_t>(v);
    HandSpot(self)[off + 1] = static_cast<std::uint8_t>(v >> 8);
    HandSpot(self)[off + 2] = static_cast<std::uint8_t>(v >> 16);
    HandSpot(self)[off + 3] = static_cast<std::uint8_t>(v >> 24);
    return self;
}

// 0x1407cbb30: hand-spot field +0x1150, or 0 when bit 0 of +0xdd6 is set.
std::uint32_t sub_1407cbb30(void* self) {
    const std::uint8_t* d = HandSpot(self);
    if ((d[0xdd6] & 1) != 0) return 0;
    return Le32(d, 0x1150);
}

}  // namespace gt::avatar

GB_HOOK(0x1407c71b0, gt::avatar::sub_1407c71b0)
GB_HOOK(0x1407c72a0, gt::avatar::sub_1407c72a0)
GB_HOOK(0x1407c72e0, gt::avatar::sub_1407c72e0)
GB_HOOK(0x1407c7350, gt::avatar::sub_1407c7350)
GB_HOOK(0x1407c73b0, gt::avatar::sub_1407c73b0)
GB_HOOK(0x1407c7440, gt::avatar::sub_1407c7440)
GB_HOOK(0x1407c7520, gt::avatar::sub_1407c7520)
GB_HOOK(0x1407c7620, gt::avatar::sub_1407c7620)
GB_HOOK(0x1407c7720, gt::avatar::sub_1407c7720)
GB_HOOK(0x1407c78e0, gt::avatar::sub_1407c78e0)
GB_HOOK(0x1407c7e00, gt::avatar::sub_1407c7e00)
GB_HOOK(0x1407c7e80, gt::avatar::sub_1407c7e80)
GB_HOOK(0x1407c7f50, gt::avatar::sub_1407c7f50)
GB_HOOK(0x1407c7fe0, gt::avatar::sub_1407c7fe0)
GB_HOOK(0x1407c8080, gt::avatar::sub_1407c8080)
GB_HOOK(0x1407c8100, gt::avatar::sub_1407c8100)
GB_HOOK(0x1407c81a0, gt::avatar::sub_1407c81a0)
GB_HOOK(0x1407c8d20, gt::avatar::sub_1407c8d20)
GB_HOOK(0x1407ca250, gt::avatar::sub_1407ca250)
GB_HOOK(0x1407ca770, gt::avatar::sub_1407ca770)
GB_HOOK(0x1407ca810, gt::avatar::sub_1407ca810)
GB_HOOK(0x1407cbb30, gt::avatar::sub_1407cbb30)
