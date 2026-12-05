// Batch gt-0474 (index 473): 0x1407e1650 .. 0x1407e3f70.
// Avatar audio/visual state helpers: a std::vector<20-byte> append,
// float/uint getters and setters on a local state block or its +0xe0 owner,
// state copy into a draw descriptor, the "SetVisualState" / avatar audio
// binding forwarders, the text-update list sweep, the screen-device check and
// small rectangle helpers.
// Also: the music volume update (0x1407e1e40), the text-update renderer
// (0x1407e2460, "`w"/"`7" prefixed lines, font measure, avatar anchoring,
// screen clamping, deque pop) and the Particle127 / Particle234 pet frame
// updates (0x1407e3bb0 / 0x1407e3f70).
// Translated from the assembly (rebuild-asm/text/chunks/1407d8360.asm and
// out/cache/text.dis), cross-checked with Hex-Rays.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_473_types.hpp"

using gt::enet::RawStdFunction;
using gt::enet::RawString;

extern "C" {
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a30(const char* what);               // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call
std::uint32_t sub_14073e870(const void* p);                      // *(uint32_t*)p
void sub_14073e880(void* p, std::uint32_t v);                    // *(uint32_t*)p = v
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* ex);                                    // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor); // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                 // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                  // ~invalid_argument
std::uint64_t sub_140792d50(std::uint64_t a, void* b, void* c);
std::uint64_t sub_1407ab350(void* a, void* b, void* c);
void sub_1407e2460(void* a, void* b);
void sub_140ae6750(void* node);                                  // _List_node_base::_M_unhook
void sub_140acf650(void* str);                                   // std::string::_M_dispose (out of line)
void sub_140ad2260(RawString* s, std::uint64_t n);               // std::string::reserve
RawString* sub_140ad2390(RawString* s, const char* p, std::uint64_t n);  // std::string::_M_append
std::uint64_t sub_140a3ac60(const RawString* s, const char* p, std::uint64_t pos, std::uint64_t n);  // string::find
void sub_140aa5ba0(void* self, const char* msg);                 // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                  // ~logic_error
std::uint64_t sub_1407a65a0(void* obj, std::uint64_t xy);        // returns packed float pair
void sub_140378640(void* frame, std::int32_t one, float value);
void sub_1401c61e0();                                            // address only (devirtualization check)
void sub_1407d2cc0(void* q, std::int32_t id, float a, float b, std::uint32_t c, std::uint64_t scale,
                   std::uint64_t extra);
}

namespace gt::audio {

namespace {

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// throw <exception type at *0x140d06aa0>(msg)  (std::invalid_argument)
[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

inline RawStdFunction* FnAt(std::uint8_t* base, std::uint64_t off) {
    return reinterpret_cast<RawStdFunction*>(base + off);
}

inline std::uint32_t FBits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}
inline float BitsF(std::uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

// GCC's inline SSE floorf: if |x| < 2^23: t = (float)(int)x; t -= (t > x) ? 1 : 0;
// result = t | signbit(x).  NaN and large values pass through unchanged.
inline float FloorSse(float x) {
    std::uint32_t xb = FBits(x);
    float ax = BitsF(xb & 0x7fffffffu);
    if (8388608.0f > ax) {
        float t = static_cast<float>(static_cast<std::int32_t>(x));
        std::uint32_t one = (t > x) ? 0x3f800000u : 0u;
        t = t - BitsF(one);
        return BitsF(FBits(t) | (xb & 0x80000000u));
    }
    return x;
}
inline void NeedFn(const RawStdFunction* f) {
    if (f->manager == nullptr) sub_140b99cb0();
}

inline void CopyU32Bytes(std::uint8_t* dst, std::uint32_t v) {
    dst[0] = static_cast<std::uint8_t>(v);
    dst[1] = static_cast<std::uint8_t>(v >> 8);
    dst[2] = static_cast<std::uint8_t>(v >> 16);
    dst[3] = static_cast<std::uint8_t>(v >> 24);
}

using InvVoidInt = void (*)(RawStdFunction*, std::int32_t*);

// Shared flag merge of 0x1407e1890 / 0x1407e1af0 on dst+0xc.
inline void MergeFlags(std::uint8_t* flags, bool b0, bool b1, bool b2, std::uint8_t kind) {
    if (b0) {
        std::uint32_t v = sub_14073e870(flags);
        sub_14073e880(flags, v | 0x10u);
    }
    if (b1) {
        std::uint32_t v = sub_14073e870(flags);
        std::uint32_t d = v & 0xffdfffdfu;
        if (kind == 0x13) d = v | 0x200000u;
        sub_14073e880(flags, d | 0x20u);
    }
    if (b2) {
        std::uint32_t v = sub_14073e870(flags);
        sub_14073e880(flags, v | 0x20000u);
    }
}

}  // namespace

// std::vector<T20>::_M_realloc_append(const T20&) for a 20-byte element.
void sub_1407e1650(std::uint8_t** vec, const std::uint8_t* value) {
    std::uint8_t* old_e = vec[1];
    std::uint8_t* old_b = vec[0];
    std::int64_t bytes = old_e - old_b;
    std::uint64_t n = static_cast<std::uint64_t>(bytes >> 2) * 0xcccccccccccccccdull;
    if (n == 0x666666666666666ull) sub_140b99a30(GB_GP(const char, 0x140cb5aa0));
    std::uint64_t grow = (n != 0) ? n : 1;
    std::uint64_t len = grow + n;
    if (len > 0x666666666666666ull) len = 0x666666666666666ull;
    std::uint64_t size = len * 20;
    std::uint8_t* nb = static_cast<std::uint8_t*>(sub_140af2030(size));
    std::memcpy(nb + bytes, value, 16);
    std::memcpy(nb + bytes + 16, value + 16, 4);
    std::uint8_t* ne;
    if (old_b == old_e) {
        ne = nb;
    } else {
        std::uint8_t* s = old_b;
        std::uint8_t* d = nb;
        do {
            std::uint8_t tmp[16];
            std::uint32_t last;
            std::memcpy(tmp, s, 16);
            std::memcpy(&last, s + 16, 4);
            s += 20;
            d += 20;
            std::memcpy(d - 20, tmp, 16);
            std::memcpy(d - 4, &last, 4);
        } while (old_e != s);
        std::uint64_t k = (static_cast<std::uint64_t>((old_e - 20) - old_b) >> 2) * 0xccccccccccccccdull;
        k &= 0x3fffffffffffffffull;
        ne = nb + (k * 5 + 5) * 4;
    }
    ne += 20;
    if (old_b != nullptr) {
        sub_140af1ff0(old_b, static_cast<std::uint64_t>(vec[2] - old_b));
    }
    vec[0] = nb;
    vec[1] = ne;
    vec[2] = nb + size;
}

namespace {
inline void SetModeHalf(std::uint8_t* self, std::uint32_t mode) {
    std::uint8_t* owner = GB_FIELD(std::uint8_t*, self, 0xe0);
    if (owner != nullptr) {
        if (GB_FIELD(std::uint16_t, owner, 0x1e0) == 0xbea) return;
        if (GB_FIELD(std::uint16_t, owner, 0x1d8) == 0x122c) return;
        GB_FIELD(std::uint32_t, owner, 0xe4) = mode;
        owner = GB_FIELD(std::uint8_t*, self, 0xe0);
        if (owner != nullptr) {
            GB_FIELD(std::uint32_t, owner, 0xe8) = 0x3f000000u;
            return;
        }
    } else {
        if (GB_FIELD(std::uint16_t, self, 0x6c) == 0xbea) return;
        if (GB_FIELD(std::uint16_t, self, 0x64) == 0x122c) return;
        GB_FIELD(std::uint32_t, self, 0x98) = mode;
    }
    GB_FIELD(std::uint32_t, self, 0x9c) = 0x3f000000u;
}
}  // namespace

void sub_1407e17b0(std::uint8_t* self) { SetModeHalf(self, 3); }
void sub_1407e1820(std::uint8_t* self) { SetModeHalf(self, 1); }

void sub_1407e1890(std::uint8_t* src, std::uint8_t* dst, RawStdFunction* cb) {
    float x = GB_FIELD(float, src, 0x78);
    GB_FIELD(float, dst, 0x18) = x;
    x = x + 0.5f;
    if (cb->manager != nullptr) {
        std::int32_t i = 0;
        reinterpret_cast<InvVoidInt>(cb->invoker)(cb, &i);
    }
    x = FloorSse(x);
    float y = GB_FIELD(float, src, 0x7c);
    GB_FIELD(float, dst, 0x18) = x;
    y = y + 0.5f;
    if (cb->manager != nullptr) {
        std::int32_t i = 1;
        reinterpret_cast<InvVoidInt>(cb->invoker)(cb, &i);
    }
    GB_FIELD(float, dst, 0x1c) = FloorSse(y);
    float h1 = GB_FIELD(float, src, 0x94) * 0.5f;
    float h0 = 0.5f * GB_FIELD(float, src, 0x8c);
    GB_FIELD(float, dst, 0x20) = GB_FIELD(float, src, 0x88) - h0;
    GB_FIELD(float, dst, 0x24) = GB_FIELD(float, src, 0x90) - h1;
    MergeFlags(dst + 0xc, GB_FIELD(std::uint8_t, src, 0xa0) != 0, GB_FIELD(std::uint8_t, src, 0xa1) != 0,
               GB_FIELD(std::uint8_t, src, 0xa2) != 0, GB_FIELD(std::uint8_t, src, 0xa3));
    std::uint32_t v = static_cast<std::uint32_t>(dst[0xc]) | GB_FIELD(std::uint32_t, src, 0xa4);
    v |= static_cast<std::uint32_t>(dst[0xd]) << 8;
    v |= static_cast<std::uint32_t>(dst[0xe]) << 16;
    v |= static_cast<std::uint32_t>(dst[0xf]) << 24;
    GB_FIELD(std::uint32_t, dst, 0xc) = v;
    GB_FIELD(std::uint32_t, dst, 0x2c) = GB_FIELD(std::uint32_t, src, 0xa8);
    GB_FIELD(std::uint32_t, dst, 0x30) = GB_FIELD(std::uint32_t, src, 0xac);
    GB_FIELD(std::uint32_t, dst, 0x14) = GB_FIELD(std::uint32_t, src, 0xb0);
    std::memcpy(src + 0xa4, GB_GP(const std::uint8_t, 0x140cb6800), 16);  // {0, -1, -1, 0}
}

void sub_1407e1af0(std::uint8_t* src, std::uint8_t* dst, RawStdFunction* cb) {
    std::uint32_t r0 = sub_14073e870(src + 0x4);
    GB_FIELD(std::uint32_t, dst, 0x18) = r0;
    float x = BitsF(r0) + 0.5f;
    if (cb->manager != nullptr) {
        std::int32_t i = 0;
        reinterpret_cast<InvVoidInt>(cb->invoker)(cb, &i);
    }
    x = FloorSse(x);
    std::uint32_t r1 = sub_14073e870(src + 0x8);
    GB_FIELD(float, dst, 0x18) = x;
    float y = BitsF(r1) + 0.5f;
    if (cb->manager != nullptr) {
        std::int32_t i = 1;
        reinterpret_cast<InvVoidInt>(cb->invoker)(cb, &i);
    }
    GB_FIELD(float, dst, 0x1c) = FloorSse(y);
    float a = BitsF(sub_14073e870(src + 0xc8));
    float b = BitsF(sub_14073e870(src + 0xd8));
    a = a * 0.5f;
    float hb = 0.5f * b;
    float c = BitsF(sub_14073e870(src + 0xbc));
    GB_FIELD(float, dst, 0x20) = c - a;
    float d = BitsF(sub_14073e870(src + 0xcc));
    GB_FIELD(float, dst, 0x24) = d - hb;
    MergeFlags(dst + 0xc, GB_FIELD(std::uint8_t, src, 0x85) != 0, GB_FIELD(std::uint8_t, src, 0xb8) != 0,
               GB_FIELD(std::uint8_t, src, 0xb9) != 0, GB_FIELD(std::uint8_t, src, 0x1054));
    std::uint32_t old = GB_FIELD(std::uint32_t, dst, 0xc);
    GB_FIELD(std::uint32_t, dst, 0xc) = sub_14073e870(src + 0xfc) | old;
    GB_FIELD(std::uint32_t, dst, 0x2c) = sub_14073e870(src + 0xac);
    GB_FIELD(std::uint32_t, dst, 0x30) = sub_14073e870(src + 0xb0);
    GB_FIELD(std::uint32_t, dst, 0x14) = sub_14073e870(src + 0x120);
    GB_FIELD(std::uint32_t, src, 0xfc) = 0;
    GB_FIELD(std::uint64_t, src, 0xac) = 0xffffffffffffffffull;
    GB_FIELD(std::uint32_t, src, 0x120) = 0;
}

float sub_1407e1d90(std::uint8_t* self, std::uint32_t off) {
    std::uint8_t* owner = GB_FIELD(std::uint8_t*, self, 0xe0);
    if (owner != nullptr) return GB_FIELD(float, owner, off);
    if (off == 0xc8) return GB_FIELD(float, self, 0x8c);
    if (off > 0xc8) {
        if (off == 0x178) return GB_FIELD(float, self, 0x28);
        return off == 0x184 ? GB_FIELD(float, self, 0x2c) : GB_FIELD(float, self, 0x94);
    }
    if (off == 0xc) return GB_FIELD(float, self, 0x80);
    if (off == 0x10) return GB_FIELD(float, self, 0x84);
    return off == 0x8 ? GB_FIELD(float, self, 0x7c) : GB_FIELD(float, self, 0x78);
}

void sub_1407e21b0(std::uint8_t* self, const std::uint8_t* src) {
    std::int32_t v = GB_FIELD(std::int32_t, src, 0x30);
    bool not5 = v != 5;
    GB_FIELD(std::int32_t, self, 0xc8) = v;
    bool nz = v != 0;
    GB_FIELD(std::uint8_t, self, 0xcc) = static_cast<std::uint8_t>(not5 & nz);
}

std::uint32_t sub_1407e21d0(std::uint8_t* self, std::uint32_t off) {
    std::uint8_t* owner = GB_FIELD(std::uint8_t*, self, 0xe0);
    if (owner != nullptr) return GB_FIELD(std::uint32_t, owner, off);
    if (off == 0xfc) return GB_FIELD(std::uint32_t, self, 0xa4);
    if (off == 0x13c) return GB_FIELD(std::uint32_t, self, 0xd8);
    return GB_FIELD(std::uint32_t, self, 0x50);
}

// rax holds the +0xe0 owner pointer on return (null on the local path).
std::uint8_t* sub_1407e2220(std::uint8_t* self, std::uint32_t off, std::uint32_t value) {
    std::uint8_t* owner = GB_FIELD(std::uint8_t*, self, 0xe0);
    if (owner != nullptr) {
        CopyU32Bytes(owner + off, value);
        return owner;
    }
    if (off == 0x120) {
        GB_FIELD(std::uint32_t, self, 0xb0) = value;
    } else if (off <= 0x120) {
        if (off == 0xb0) {
            GB_FIELD(std::uint32_t, self, 0xac) = value;
        } else if (off == 0xfc) {
            GB_FIELD(std::uint32_t, self, 0xa4) = value;
        } else {
            GB_FIELD(std::uint32_t, self, 0xa8) = value;
        }
    } else if (off == 0x13c) {
        GB_FIELD(std::uint32_t, self, 0xd8) = value;
    } else {
        GB_FIELD(std::uint32_t, self, 0x4) = value;
    }
    return owner;
}

// SetVisualState local-player lifetime: std::function at +0x50 yields an owner,
// whose +0x10 pointer is returned.
void* sub_1407e22c0(std::uint8_t* self) {
    RawStdFunction* f = FnAt(self, 0x50);
    NeedFn(f);
    std::uint8_t* o = reinterpret_cast<std::uint8_t* (*)(RawStdFunction*)>(f->invoker)(f);
    void* r = GB_FIELD(void*, o, 0x10);
    if (r == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cb5ac0));
    return r;
}

// Tail-jumps to 0x140792d50, so its rax is returned.
std::uint64_t sub_1407e2340(std::uint8_t* self, void* a2, RawStdFunction* a3) {
    if (a3->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cb5af8));
    reinterpret_cast<void (*)(RawStdFunction*)>(a3->invoker)(a3);
    std::uint64_t v;
    std::memcpy(&v, self + 4, 8);
    return sub_140792d50(v, a2, a3);
}

// rax of 0x1407ab350 is left in rax on return.
std::uint64_t sub_1407e23c0(std::uint8_t* self, void* a2, std::uint8_t* a3) {
    RawStdFunction* f = FnAt(a3, 0x478);
    if (f->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cb5af8));
    reinterpret_cast<void (*)(RawStdFunction*)>(f->invoker)(f);
    std::uint64_t v;
    std::memcpy(&v, self + 4, 8);
    return sub_1407ab350(&v, a2, a3);
}


namespace {

// Local std::string temporary; on unwind the original landing pads call the
// out-of-line _M_dispose, on the normal path the dispose is inlined.
struct StrTemp {
    RawString s;
    bool armed;
    ~StrTemp() {
        if (armed) sub_140acf650(&s);
    }
    void DisposeInline() {
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
        armed = false;
    }
};

// Local std::function copy, destroyed (manager op 3) on unwind.
struct FnTemp {
    RawStdFunction f;
    bool armed;
    ~FnTemp() {
        if (armed && f.manager != nullptr) f.manager(&f, &f, 3);
    }
};

using MgrU64 = std::uint64_t (*)(void* dest, const void* src, int op);

}  // namespace

// Music volume update.  rcx = track name (std::string), xmm1 = volume,
// r8 = bindings (std::function array).  rax on return is that of the last
// call on each path (callers tail-jump here).
std::uint64_t sub_1407e1e40(const RawString* name, float vol, std::uint8_t* b) {
    RawStdFunction* f0 = FnAt(b, 0x00);
    if (f0->manager == nullptr) sub_140b99cb0();
    void* key = reinterpret_cast<void* (*)(RawStdFunction*)>(f0->invoker)(f0);
    RawString key_name;
    key_name.p = key_name.buf;
    std::memcpy(key_name.buf, "music_vol", 10);
    key_name.n = 9;
    RawStdFunction* f1 = FnAt(b, 0x20);
    if (f1->manager == nullptr) sub_140b99cb0();
    std::uint8_t* e =
        reinterpret_cast<std::uint8_t* (*)(RawStdFunction*, void*, RawString*)>(f1->invoker)(f1, key, &key_name);
    if (key_name.p != key_name.buf) sub_140af1ff0(key_name.p, key_name.cap + 1);
    float v;
    if (GB_FIELD(std::int32_t, e, 0) == 0) {
        GB_FIELD(std::uint64_t, e, 0) = 1;
        v = 0.0f;
        RawStdFunction* g = FnAt(e, 0x8);
        if (g->manager != nullptr) {
            reinterpret_cast<void (*)(RawStdFunction*)>(g->invoker)(g);
            v = GB_FIELD(float, e, 4);
        }
    } else {
        v = GB_FIELD(float, e, 4);
    }
    float x = vol * v;
    const float one = GB_G(float, 0x140cb6700);  // 1.0f
    x = (one < x) ? one : x;
    RawStdFunction* f2 = FnAt(b, 0x40);
    if (f2->manager == nullptr) sub_140b99cb0();
    std::uint64_t r = reinterpret_cast<std::uint64_t (*)(RawStdFunction*)>(f2->invoker)(f2);
    if (static_cast<std::uint32_t>(r) == 0) {
        x = x * GB_G(float, 0x140cb67c4);  // 0.5f
        RawStdFunction* f3 = FnAt(b, 0x60);
        if (f3->manager != nullptr) reinterpret_cast<void (*)(RawStdFunction*)>(f3->invoker)(f3);
        r = sub_140a3ac60(name, GB_GP(const char, 0x140cb5aba), 0, 5);  // "bass_"
        if (r != ~0ull) x = x * GB_G(float, 0x140cb6810);              // 0.7f
    }
    if (0.0f >= x) return r;

    RawStdFunction* f4 = FnAt(b, 0x80);
    if (f4->manager == nullptr) sub_140b99cb0();
    RawStdFunction* src = reinterpret_cast<RawStdFunction* (*)(RawStdFunction*)>(f4->invoker)(f4);
    FnTemp local;
    std::memset(&local.f, 0, sizeof(local.f));
    local.armed = true;
    if (src->manager != nullptr) {
        src->manager(&local.f, src, 2);
        local.f.manager = src->manager;
        local.f.invoker = src->invoker;
    }
    if (f0->manager == nullptr) sub_140b99cb0();
    void* key2 = reinterpret_cast<void* (*)(RawStdFunction*)>(f0->invoker)(f0);
    RawStdFunction* f5 = FnAt(b, 0xa0);
    if (f5->manager == nullptr) sub_140b99cb0();
    StrTemp s2;
    s2.armed = false;
    reinterpret_cast<void (*)(RawString*, RawStdFunction*, void*, const RawString*)>(f5->invoker)(&s2.s, f5, key2,
                                                                                                 name);
    s2.armed = true;
    std::int32_t i48 = 0, i4c = 0, i50 = 0, i54 = 0;
    if (local.f.manager == nullptr) sub_140b99cb0();
    std::int32_t idx = reinterpret_cast<std::int32_t (*)(RawStdFunction*, RawString*, std::int32_t*, std::int32_t*,
                                                         std::int32_t*, std::int32_t*)>(local.f.invoker)(
        &local.f, &s2.s, &i48, &i4c, &i50, &i54);
    if (f4->manager == nullptr) sub_140b99cb0();
    std::uint8_t* o2 = reinterpret_cast<std::uint8_t* (*)(RawStdFunction*)>(f4->invoker)(f4);
    std::int32_t a58 = idx;
    float f5c = x;
    RawStdFunction* g = FnAt(o2, 0x20);
    if (g->manager == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(RawStdFunction*, std::int32_t*, float*)>(g->invoker)(g, &a58, &f5c);
    s2.DisposeInline();
    local.armed = false;
    if (local.f.manager == nullptr) return 0;
    return reinterpret_cast<MgrU64>(local.f.manager)(&local.f, &local.f, 3);
}

}  // namespace gt::audio

namespace gt::chat {

namespace {

using gt::chat::b473::IntPtrMapNode;
using gt::chat::b473::TextUpdateItem;

// Inlined saturating float -> int32: NaN -> 0, >= 2^31 -> INT_MAX,
// <= -2^31 -> INT_MIN, otherwise truncation (cvttss2si).
inline std::int32_t SatI32(float x) {
    if (x != x) return 0;
    if (x >= 2147483648.0f) return 0x7fffffff;
    if (x <= -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);
    return static_cast<std::int32_t>(x);
}

inline float LoF(std::uint64_t v) {
    float f;
    std::uint32_t u = static_cast<std::uint32_t>(v);
    std::memcpy(&f, &u, 4);
    return f;
}
inline float HiF(std::uint64_t v) {
    float f;
    std::uint32_t u = static_cast<std::uint32_t>(v >> 32);
    std::memcpy(&f, &u, 4);
    return f;
}

inline RawStdFunction* FnAtC(std::uint8_t* base, std::uint64_t off) {
    return reinterpret_cast<RawStdFunction*>(base + off);
}

inline void NeedFnC(const RawStdFunction* f) {
    if (f->manager == nullptr) sub_140b99cb0();
}

// throw <exception type at *0x140d06aa0>(msg)
[[noreturn]] void ThrowRt(const char* msg) {
    void* ex = sub_140af2120(16);
    {
        struct G {
            void* p;
            ~G() {
                if (p != nullptr) sub_140af2410(p);
            }
        } g{ex};
        sub_140ac6080(ex, msg);
        g.p = nullptr;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// std::string temporary: out-of-line dispose on unwind, inline on the normal path.
struct Str {
    RawString s;
    bool armed;
    ~Str() {
        if (armed) sub_140acf650(&s);
    }
    void DisposeInline() {
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
        armed = false;
    }
};

// libstdc++ deque<T (48 bytes)>::size(); start {cur +0x18, first +0x20,
// last +0x28, node +0x30}, finish {cur +0x38, first +0x40, last +0x48, node +0x50}.
inline std::uint64_t DequeSize(std::uint8_t* self) {
    std::int64_t fnode = GB_FIELD(std::int64_t, self, 0x50);
    std::int64_t nodes = (fnode - GB_FIELD(std::int64_t, self, 0x30)) >> 3;
    nodes = nodes - 1 + (static_cast<std::uint64_t>(fnode) < 1 ? 1 : 0);
    std::uint64_t a = static_cast<std::uint64_t>(
                          (GB_FIELD(std::int64_t, self, 0x38) - GB_FIELD(std::int64_t, self, 0x40)) >> 4) *
                      0xaaaaaaaaaaaaaaabull;
    std::uint64_t c = static_cast<std::uint64_t>(
                          (GB_FIELD(std::int64_t, self, 0x28) - GB_FIELD(std::int64_t, self, 0x18)) >> 4) *
                      0xaaaaaaaaaaaaaaabull;
    return a + static_cast<std::uint64_t>(nodes) * 10u + c;
}

}  // namespace

// Text-update list render pass: builds the prefixed text lines, measures them
// with the font binding, anchors the box at the avatar, clamps it to the
// screen and pops expired items.  rdx = bindings (std::function array).
// Returns what the original leaves in rax (0x14024fc3a tail-jumps here).
std::uint64_t sub_1407e2460(std::uint8_t* self, std::uint8_t* b) {
    if (GB_FIELD(std::uint64_t, self, 0x38) == GB_FIELD(std::uint64_t, self, 0x18))
        return GB_FIELD(std::uint64_t, self, 0x18);
    if (FnAtC(b, 0x00)->manager == nullptr || FnAtC(b, 0x20)->manager == nullptr ||
        FnAtC(b, 0x40)->manager == nullptr || FnAtC(b, 0x60)->manager == nullptr ||
        FnAtC(b, 0x80)->manager == nullptr || FnAtC(b, 0xa0)->manager == nullptr ||
        FnAtC(b, 0xc0)->manager == nullptr || FnAtC(b, 0x100)->manager == nullptr ||
        FnAtC(b, 0x120)->manager == nullptr)
        ThrowRt(GB_GP(const char, 0x140cb5b28));  // "Original text-update bindings unavailable"

    using FloatArg = float (*)(RawStdFunction*, const float*);
    using IntNoArg = std::int32_t (*)(RawStdFunction*);
    using PtrNoArg = std::uint8_t* (*)(RawStdFunction*);
    using VoidInt = void (*)(RawStdFunction*, std::int32_t*);

    RawStdFunction* f0 = FnAtC(b, 0x00);
    RawStdFunction* f1 = FnAtC(b, 0x20);
    float arg_w = 400.0f;
    float w = reinterpret_cast<FloatArg>(f0->invoker)(f0, &arg_w);
    float arg_h = 800.0f;
    NeedFnC(f1);
    float h = reinterpret_cast<FloatArg>(f1->invoker)(f1, &arg_h);
    std::int32_t rect[4];  // rsp+0x90: {0, 0, w, h}
    rect[0] = 0;
    rect[1] = 0;
    rect[2] = SatI32(w);
    rect[3] = SatI32(h);

    // text.clear(); bounds words {+0x78 = 0xffffffff, +0x7c = 0}
    GB_FIELD(char*, self, 0x58)[0] = 0;
    GB_FIELD(std::uint64_t, self, 0x78) = 0xffffffffull;
    GB_FIELD(std::uint64_t, self, 0x60) = 0;

    std::uint8_t flag = 0;
    if (DequeSize(self) != 0) {
        const char* app_msg = GB_GP(const char, 0x140cb5b52);  // "basic_string::append"
        std::uint32_t i = 0;
        do {
            std::uint8_t* scur = GB_FIELD(std::uint8_t*, self, 0x18);
            std::int64_t off =
                static_cast<std::int64_t>(
                    static_cast<std::uint64_t>(
                        (reinterpret_cast<std::int64_t>(scur) - GB_FIELD(std::int64_t, self, 0x20)) >> 4) *
                    0xaaaaaaaaaaaaaaabull) +
                static_cast<std::int64_t>(i);
            TextUpdateItem* it;
            if (off >= 0 && off <= 9) {
                it = reinterpret_cast<TextUpdateItem*>(scur + 48 * static_cast<std::uint64_t>(i));
            } else {
                std::int64_t node;
                if (off >= 0)
                    node = static_cast<std::int64_t>(static_cast<std::uint64_t>(off) / 10u);
                else
                    node = static_cast<std::int64_t>(~(~static_cast<std::uint64_t>(off) / 10u));
                std::uint8_t** snode = GB_FIELD(std::uint8_t**, self, 0x30);
                it = reinterpret_cast<TextUpdateItem*>(snode[node] + 48 * (off - node * 10));
            }
            std::int32_t kind = it->kind;
            RawStdFunction* f10 = FnAtC(b, 0x140);
            if (f10->manager != nullptr) {
                std::int32_t a = static_cast<std::int32_t>(i);
                reinterpret_cast<VoidInt>(f10->invoker)(f10, &a);
            }
            const char* prefix = (i & 1) ? GB_GP(const char, 0x140cb5b24)    // "`7"
                                         : GB_GP(const char, 0x140cb5b21);  // "`w"
            std::uint64_t len = it->text.n;
            const char* data = it->text.p;
            Str t;
            t.s.p = t.s.buf;
            t.s.buf[0] = 0;
            t.s.n = 0;
            t.armed = true;
            sub_140ad2260(&t.s, len + 2);
            if (t.s.n - 0x7ffffffffffffffdull <= 1) sub_140b99a30(app_msg);
            sub_140ad2390(&t.s, prefix, 2);
            if (0x7ffffffffffffffeull - t.s.n < len) sub_140b99a30(app_msg);
            sub_140ad2390(&t.s, data, len);
            if (t.s.n - 0x7ffffffffffffffcull <= 2) sub_140b99a30(app_msg);
            RawString* r = sub_140ad2390(&t.s, GB_GP(const char, 0x140cb5b67), 3);  // "``\n"
            // std::string t2(std::move(*r));
            Str t2;
            t2.armed = false;
            t2.s.p = t2.s.buf;
            char* rlocal = r->buf;
            if (r->p == rlocal) {
                std::uint32_t cnt = static_cast<std::uint32_t>(r->n + 1) & 0x3fu;
                for (std::uint32_t k = 0; k < cnt; ++k) t2.s.buf[k] = rlocal[k];
            } else {
                t2.s.p = r->p;
                t2.s.cap = r->cap;
            }
            std::uint64_t n2 = r->n;
            r->n = 0;
            t2.s.n = n2;
            r->buf[0] = 0;
            r->p = rlocal;
            t2.armed = true;
            RawString* text = &GB_FIELD(RawString, self, 0x58);
            if (0x7ffffffffffffffeull - text->n < n2) sub_140b99a30(app_msg);
            sub_140ad2390(text, t2.s.p, n2);
            t2.DisposeInline();
            t.DisposeInline();
            flag |= static_cast<std::uint8_t>(kind == 1);
            std::uint32_t mn = GB_FIELD(std::uint32_t, self, 0x78);
            if (mn > it->min_word) mn = it->min_word;
            GB_FIELD(std::uint32_t, self, 0x78) = mn;
            std::uint32_t mx = GB_FIELD(std::uint32_t, self, 0x7c);
            if (mx < it->max_word) mx = it->max_word;
            ++i;
            GB_FIELD(std::uint32_t, self, 0x7c) = mx;
        } while (static_cast<std::uint64_t>(i) < DequeSize(self));
    }

    std::int32_t zero_a0 = 0;
    float one_8c = 1.0f;
    GB_FIELD(std::uint8_t, self, 0x80) = flag;
    std::uint32_t slot88 = 0x41a4cccdu;  // 20.6f; its low byte is reused as a bool below
    RawStdFunction* f2 = FnAtC(b, 0x40);
    NeedFnC(f2);
    GB_FIELD(float, self, 0x9c) =
        reinterpret_cast<float (*)(RawStdFunction*, std::int32_t*, float*, std::uint32_t*)>(f2->invoker)(
            f2, &zero_a0, &one_8c, &slot88);
    RawStdFunction* f3 = FnAtC(b, 0x60);
    NeedFnC(f3);
    if (reinterpret_cast<IntNoArg>(f3->invoker)(f3) == 1) GB_FIELD(std::uint32_t, self, 0x9c) = 0x3fa00000u;
    RawStdFunction* f4 = FnAtC(b, 0x80);
    RawStdFunction* f5 = FnAtC(b, 0xa0);
    NeedFnC(f4);
    if (reinterpret_cast<IntNoArg>(f4->invoker)(f4) == 0) {
        NeedFnC(f5);
        if (reinterpret_cast<IntNoArg>(f5->invoker)(f5) > 0x8fc) GB_FIELD(std::uint32_t, self, 0x9c) = 0x3fcccccdu;
    }
    NeedFnC(f4);
    if (reinterpret_cast<IntNoArg>(f4->invoker)(f4) == 0) {
        NeedFnC(f5);
        if (reinterpret_cast<IntNoArg>(f5->invoker)(f5) > 0xc1c) GB_FIELD(std::uint32_t, self, 0x9c) = 0x3fe66666u;
    }
    RawStdFunction* f6 = FnAtC(b, 0xc0);
    NeedFnC(f6);
    RawStdFunction* font = reinterpret_cast<RawStdFunction* (*)(RawStdFunction*)>(f6->invoker)(f6);
    if (font->manager == nullptr) ThrowRt(GB_GP(const char, 0x140cb5b70));  // "Original text font binding unavailable"
    float scale_a0 = GB_FIELD(float, self, 0x9c);
    reinterpret_cast<std::uint8_t*>(&slot88)[0] = 1;
    std::uint32_t slot84 = 0;
    std::int32_t neg_c0 = -1;
    std::uint8_t b83 = 1;
    std::int32_t zero_8c = 0;
    std::uint64_t size =
        reinterpret_cast<std::uint64_t (*)(RawStdFunction*, std::int32_t*, RawString*, std::uint32_t*, std::uint32_t*,
                                           std::int32_t*, float*, std::uint8_t*, std::int32_t*)>(font->invoker)(
            font, rect, &GB_FIELD(RawString, self, 0x58), &slot88, &slot84, &neg_c0, &scale_a0, &b83, &zero_8c);
    GB_FIELD(std::uint64_t, self, 0xa0) = size;
    std::int32_t r15 = SatI32(LoF(size));
    std::int32_t ebp = r15 + 1;
    std::int32_t r14 = SatI32(HiF(size));
    std::int32_t edi = r14 + 1;

    if (GB_FIELD(std::int32_t, self, 0) != -1) {
        RawStdFunction* f7 = FnAtC(b, 0xe0);
        if (f7->manager == nullptr)
            ThrowRt(GB_GP(const char, 0x140cb5b98));  // "Original text avatar manager unavailable"
        std::uint8_t* mgr = reinterpret_cast<PtrNoArg>(f7->invoker)(f7);
        std::int32_t key = GB_FIELD(std::int32_t, self, 0);
        RawStdFunction* f11 = FnAtC(b, 0x160);
        if (f11->manager != nullptr) {
            std::int32_t a = key;
            reinterpret_cast<VoidInt>(f11->invoker)(f11, &a);
        }
        IntPtrMapNode* n = GB_FIELD(IntPtrMapNode*, mgr, 0x80);
        if (n != nullptr) {
            IntPtrMapNode* header = reinterpret_cast<IntPtrMapNode*>(mgr + 0x78);
            IntPtrMapNode* lb = header;
            do {
                if (key > n->key) {
                    n = n->right;
                } else {
                    lb = n;
                    n = n->left;
                }
            } while (n != nullptr);
            if (header != lb && !(key < lb->key)) {
                std::uint8_t* av = lb->value;
                if (av != nullptr) {
                    GB_FIELD(float, self, 0x84) =
                        GB_G(float, 0x140cb67c4) * GB_FIELD(float, av, 0x80) + GB_FIELD(float, av, 0x78);
                    GB_FIELD(float, self, 0x88) = 0.0f + GB_FIELD(float, av, 0x7c);
                }
            }
        }
    }

    using Getter = std::uint8_t* (*)(RawStdFunction*);
    RawStdFunction* f8 = FnAtC(b, 0x100);
    NeedFnC(f8);
    std::uint8_t* scr = reinterpret_cast<Getter>(f8->invoker)(f8);
    std::uint64_t pt = sub_1407a65a0(scr, GB_FIELD(std::uint64_t, self, 0x84));
    float arg43 = 43.0f;
    NeedFnC(f1);
    float y = reinterpret_cast<FloatArg>(f1->invoker)(f1, &arg43);
    float margin = static_cast<float>(-15 - SatI32(y));

    std::int32_t edx = r15 + 2;
    std::int32_t r13 = r14 + 2;
    std::int32_t ecx = edx;
    std::int32_t r9 = r13;
    float tx = LoF(pt) - static_cast<float>(edx / 2);
    std::int32_t r10 = SatI32(tx);
    std::int32_t s58 = r10 - 1;
    ebp += r10;
    float ty = (HiF(pt) - static_cast<float>(r13)) + margin;
    std::int32_t q = SatI32(ty);
    std::int32_t s60 = q - 1;
    edi += q;
    r14 = s60;
    r15 = q;
    if (flag != 0) {
        r13 = 20000000;
        edx = 20000000;
        ecx = 20000000;
        r9 = 20000000;
    }
    if (s58 < 0) {
        edx = 1 - r10;
        if (edx > ecx) edx = ecx;
        goto L3015;
    }
    {
        float fe = static_cast<float>(ebp);
        NeedFnC(f8);
        std::uint8_t* o = reinterpret_cast<Getter>(f8->invoker)(f8);
        if (!(fe > GB_FIELD(float, o, 0x20))) {
            edx = 0;
            goto L3015;
        }
        edx = -edx;
        NeedFnC(f8);
        o = reinterpret_cast<Getter>(f8->invoker)(f8);
        std::int32_t lim = SatI32(GB_FIELD(float, o, 0x20)) - ebp;
        if (edx > lim) goto L3015;
        NeedFnC(f8);
        o = reinterpret_cast<Getter>(f8->invoker)(f8);
        edx = SatI32(GB_FIELD(float, o, 0x20)) - ebp;
        if (r14 >= 0) goto L301e;
        goto L2ee0;
    }
L3015:
    if (r14 < 0) goto L2ee0;
L301e : {
    r15 = edi;
    float fe = static_cast<float>(edi);
    NeedFnC(f8);
    std::uint8_t* o = reinterpret_cast<Getter>(f8->invoker)(f8);
    if (!(fe > GB_FIELD(float, o, 0x24))) goto L2efd;
    r14 = -r13;
    NeedFnC(f8);
    o = reinterpret_cast<Getter>(f8->invoker)(f8);
    std::int32_t lim = SatI32(GB_FIELD(float, o, 0x24)) - edi;
    if (r14 > lim) {
        r14 = s60 - r13;
        edi = edi - r13;
        r15 = edi;
        goto L2efd;
    }
    NeedFnC(f8);
    o = reinterpret_cast<Getter>(f8->invoker)(f8);
    r15 = SatI32(GB_FIELD(float, o, 0x24));
    r14 = r15 + (s60 - edi);
    goto L2efd;
}
L2ee0 : {
    std::int32_t m = 1 - r15;
    r15 = r9;
    if (m <= r9) r15 = m;
    r14 = s60 + r15;
    r15 = r15 + edi;
}
L2efd : {
    std::int32_t a = s58;
    GB_FIELD(std::int32_t, self, 0x90) = r14;
    GB_FIELD(std::int32_t, self, 0x98) = r15;
    a = a + edx;
    edx = edx + ebp;
    GB_FIELD(std::int32_t, self, 0x8c) = a;
    GB_FIELD(std::int32_t, self, 0x94) = edx;
}
    // Pop items from the back while their +0x28 word is below binding #9.
    std::uint8_t* cur = GB_FIELD(std::uint8_t*, self, 0x38);
    if (cur == GB_FIELD(std::uint8_t*, self, 0x18)) return reinterpret_cast<std::uint64_t>(cur);
    RawStdFunction* f9 = FnAtC(b, 0x120);
    for (;;) {
        if (GB_FIELD(std::uint8_t*, self, 0x40) == cur) cur = GB_FIELD(std::uint8_t**, self, 0x50)[-1] + 0x1e0;
        std::uint32_t last_max = *reinterpret_cast<std::uint32_t*>(cur - 8);
        NeedFnC(f9);
        std::uint64_t lim = reinterpret_cast<std::uint64_t (*)(RawStdFunction*)>(f9->invoker)(f9);
        if (last_max >= static_cast<std::uint32_t>(lim)) return lim;
        std::uint8_t* c = GB_FIELD(std::uint8_t*, self, 0x38);
        if (c == GB_FIELD(std::uint8_t*, self, 0x18))
            ThrowRt(GB_GP(const char, 0x140cb5bc8));  // "Original text item lifetime unavailable"
        if (c == GB_FIELD(std::uint8_t*, self, 0x40)) {
            sub_140af1ff0(c, 0x1e0);
            std::uint8_t** node = GB_FIELD(std::uint8_t**, self, 0x50) - 1;
            std::uint8_t* nb = *node;
            GB_FIELD(std::uint8_t**, self, 0x50) = node;
            char* sp = GB_FIELD(char*, nb, 0x1b0);
            GB_FIELD(std::uint8_t*, self, 0x40) = nb;
            GB_FIELD(std::uint8_t*, self, 0x48) = nb + 0x1e0;
            GB_FIELD(std::uint8_t*, self, 0x38) = nb + 0x1b0;
            if (sp != reinterpret_cast<char*>(nb + 0x1c0)) sub_140af1ff0(sp, GB_FIELD(std::uint64_t, nb, 0x1c0) + 1);
        } else {
            GB_FIELD(std::uint8_t*, self, 0x38) = c - 0x30;
            char* sp = *reinterpret_cast<char**>(c - 0x30);
            if (sp != reinterpret_cast<char*>(c - 0x20))
                sub_140af1ff0(sp, *reinterpret_cast<std::uint64_t*>(c - 0x20) + 1);
        }
        cur = GB_FIELD(std::uint8_t*, self, 0x38);
        if (cur == GB_FIELD(std::uint8_t*, self, 0x18)) return reinterpret_cast<std::uint64_t>(cur);
    }
}

}  // namespace gt::chat

namespace gt::world {

namespace {
using gt::audio::FnAt;
inline void DisposeAt(std::uint8_t* s) {
    char* p = GB_FIELD(char*, s, 0);
    if (p != reinterpret_cast<char*>(s + 0x10)) sub_140af1ff0(p, GB_FIELD(std::uint64_t, s, 0x10) + 1);
}
}  // namespace

// std::list sweep: run 0x1407e2460 on every element, erase elements whose
// deque (48-byte items, 10 per 0x1e0 node) became empty.
void sub_1407e3600(std::uint8_t* head, void* a2) {
    std::uint8_t* it = GB_FIELD(std::uint8_t*, head, 0);
    while (it != head) {
        std::uint8_t* cur = it;
        sub_1407e2460(cur + 0x10, a2);
        it = GB_FIELD(std::uint8_t*, cur, 0);
        if (GB_FIELD(std::uint8_t*, cur, 0x48) != GB_FIELD(std::uint8_t*, cur, 0x28)) continue;
        GB_FIELD(std::uint64_t, head, 0x10) -= 1;
        sub_140ae6750(cur);
        DisposeAt(cur + 0x68);
        std::uint8_t* fin_cur = GB_FIELD(std::uint8_t*, cur, 0x48);
        std::uint8_t** fin_node = GB_FIELD(std::uint8_t**, cur, 0x60);
        std::uint8_t* fin_first = GB_FIELD(std::uint8_t*, cur, 0x50);
        std::uint8_t* st_cur = GB_FIELD(std::uint8_t*, cur, 0x28);
        std::uint8_t* st_last = GB_FIELD(std::uint8_t*, cur, 0x38);
        std::uint8_t** st_node = GB_FIELD(std::uint8_t**, cur, 0x40);
        std::uint8_t** n = st_node + 1;
        if (n < fin_node) {
            do {
                std::uint8_t* e = *n;
                std::uint8_t* end = e + 0x1e0;
                do {
                    DisposeAt(e);
                    e += 0x30;
                } while (end != e);
                ++n;
            } while (n < fin_node);
        } else if (fin_node == st_node) {
            for (std::uint8_t* e = st_cur; fin_cur != e; e += 0x30) DisposeAt(e);
            goto dealloc;
        }
        for (std::uint8_t* e = st_cur; st_last != e; e += 0x30) DisposeAt(e);
        for (std::uint8_t* e = fin_first; fin_cur != e; e += 0x30) DisposeAt(e);
    dealloc:
        if (GB_FIELD(void*, cur, 0x18) != nullptr) {
            std::uint8_t** last = GB_FIELD(std::uint8_t**, cur, 0x60) + 1;
            for (std::uint8_t** m = GB_FIELD(std::uint8_t**, cur, 0x40); m < last; ++m) sub_140af1ff0(*m, 0x1e0);
            sub_140af1ff0(GB_FIELD(void*, cur, 0x18), GB_FIELD(std::uint64_t, cur, 0x20) * 8);
        }
        sub_140af1ff0(cur, 0xc0);
    }
}

// Screen-device binding check: four std::function<int()> at +0x00, +0x20,
// +0x40, +0x60 (all must be bound, otherwise std::invalid_argument
// "Original screen-device bindings unavailable").  Each later call re-checks
// the binding (std::__throw_bad_function_call).
bool sub_1407e3840(std::uint8_t* self) {
    RawStdFunction* f0 = FnAt(self, 0x00);
    RawStdFunction* f1 = FnAt(self, 0x20);
    RawStdFunction* f2 = FnAt(self, 0x40);
    RawStdFunction* f3 = FnAt(self, 0x60);
    if (f0->manager == nullptr || f1->manager == nullptr || f2->manager == nullptr || f3->manager == nullptr)
        gt::audio::ThrowInvalidArgument(GB_GP(const char, 0x140cb5bf0));
    using Inv = std::int32_t (*)(RawStdFunction*);
    auto call = [](RawStdFunction* f) -> std::int32_t {
        gt::audio::NeedFn(f);
        return reinterpret_cast<Inv>(f->invoker)(f);
    };
    if (reinterpret_cast<Inv>(f0->invoker)(f0) == 0x702) goto A;
    if (call(f0) == 0x704) goto A;
L389f:
    if (call(f0) == 0x438) goto C;
L38bb:
    if (call(f0) == 0x780) goto E;
L38d7:
    if (call(f0) == 0x450) goto G;
L38f3:
    if (call(f0) == 0x780) goto I;
L390f:
    if (call(f1) == 0x438) goto K;
L392c:
    return call(f3) > 0x190;
A:
    if (call(f1) != 0x438) goto L389f;
    return true;
G:
    if (call(f1) != 0x780) goto L38f3;
    return true;
I:
    if (call(f1) != 0x438) goto L390f;
    goto M;
C:
    if (call(f1) == 0x702) return true;
    if (call(f1) != 0x704) goto L38bb;
    return true;
E:
    if (call(f1) != 0x450) goto L38d7;
    return true;
K:
    if (call(f0) != 0x780) goto L392c;
M:
    if (call(f2) != 1) return true;
    goto L392c;
}

namespace {
inline std::uint32_t FBits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}
inline float AbsF(float f) {
    std::uint32_t u = FBits(f) & 0x7fffffffu;
    float r;
    std::memcpy(&r, &u, 4);
    return r;
}
}  // namespace

void sub_1407e3ab0(float* self) {
    self[5] = self[1] / 6.6f;
    self[6] = self[2] / 1.3f;
}

// comiss/jna: NaN counts as "not above", like the original.
bool sub_1407e3ae0(const float* self) {
    float a = self[1] / -6.6f + self[5];
    if (AbsF(a) > 0.1f) return false;
    float b = self[2] / -1.3f + self[6];
    return !(AbsF(b) > 0.1f);
}

bool sub_1407e3b30(const float* self) {
    float a = self[3] / -6.6f + self[7];
    if (AbsF(a) > 0.1f) return false;
    float b = self[4] / -1.3f + self[8];
    return !(AbsF(b) > 0.1f);
}

struct Rect4f {
    float v[4];
};

// gb_rectangle_bounds: {x, y, x + w, y + h} from a rect at +4.
Rect4f* sub_1407e3b80(Rect4f* out, const float* r) {
    float x = r[1];
    float y = r[2];
    float w = r[3];
    float h = r[4];
    w = w + x;
    h = h + y;
    out->v[0] = x;
    out->v[1] = y;
    out->v[2] = w;
    out->v[3] = h;
    return out;
}

namespace {

using gt::chat::b473::IntPtrMapNode;

[[noreturn]] void ThrowLogic(const char* msg) {
    void* ex = sub_140af2120(16);
    {
        struct G {
            void* p;
            ~G() {
                if (p != nullptr) sub_140af2410(p);
            }
        } g{ex};
        sub_140aa5ba0(ex, msg);
        g.p = nullptr;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// std::map<int, T*> lower-bound lookup used by the particle updates; sets
// *found when the key exists and returns the mapped pointer.
inline std::uint8_t* LookupNetObject(std::uint8_t* owner, std::int32_t key, bool* found) {
    IntPtrMapNode* n = GB_FIELD(IntPtrMapNode*, owner, 0x80);
    *found = false;
    if (n == nullptr) return nullptr;
    IntPtrMapNode* header = reinterpret_cast<IntPtrMapNode*>(owner + 0x78);
    IntPtrMapNode* lb = header;
    do {
        if (key <= n->key) {
            lb = n;
            n = n->left;
        } else {
            n = n->right;
        }
    } while (n != nullptr);
    if (header == lb) return nullptr;
    if (key < lb->key) return nullptr;
    *found = true;
    return lb->value;
}

using SretInv = void (*)(std::uint64_t* out, RawStdFunction* f);
using FlagInv = std::uint32_t (*)(RawStdFunction*, std::int32_t*, std::int32_t*);
using BoolInv = std::uint8_t (*)(RawStdFunction*, std::uint32_t*, std::int32_t*);

}  // namespace

// Particle127 pet frame update.  rcx = particle state, rdx = owner bindings.
void sub_1407e3bb0(std::uint8_t* self, std::uint8_t* b) {
    if (!(GB_FIELD(float, self, 0x18) > 0.0f)) return;
    RawStdFunction* fo = FnAt(b, 0xd0);
    if (fo->manager == nullptr)
        gt::audio::ThrowInvalidArgument(GB_GP(const char, 0x140cb5c20));  // "Particle127 net-object owner unavailable"
    std::uint8_t* owner = reinterpret_cast<std::uint8_t* (*)(RawStdFunction*)>(fo->invoker)(fo);
    bool found;
    std::uint8_t* obj = LookupNetObject(owner, GB_FIELD(std::int32_t, self, 0x30), &found);
    if (!found || obj == nullptr) return;
    std::uint8_t* rs = GB_FIELD(std::uint8_t*, b, 0x198);
    if (rs == nullptr || reinterpret_cast<RawStdFunction*>(rs)->manager == nullptr)
        gt::audio::ThrowInvalidArgument(GB_GP(const char, 0x140cb5c50));  // "Particle127 retained actor unavailable"
    RawStdFunction* fa = reinterpret_cast<RawStdFunction*>(rs);
    std::uint64_t a40[3];
    reinterpret_cast<SretInv>(fa->invoker)(a40, fa);
    std::int32_t id = static_cast<std::int32_t>(a40[0]);
    std::uint8_t* p = reinterpret_cast<std::uint8_t*>(a40[1]);
    std::uint8_t* w1130 = p + 0x1130;
    std::uint32_t saved1130 = sub_14073e870(w1130);
    std::uint8_t* w112c = p + 0x112c;
    std::uint32_t saved112c = sub_14073e870(w112c);
    sub_14073e880(w112c, GB_FIELD(std::uint32_t, self, 0x4));
    sub_14073e880(w1130, GB_FIELD(std::uint32_t, self, 0x8));
    RawStdFunction* fr = FnAt(rs, 0x20);
    if (fr->manager == nullptr)
        gt::audio::ThrowInvalidArgument(GB_GP(const char, 0x140cb5c78));  // "Particle127 renderer owner unavailable"
    std::uint64_t a90[3];
    reinterpret_cast<SretInv>(fr->invoker)(a90, fr);
    std::uint8_t* q = reinterpret_cast<std::uint8_t*>(a90[0]);
    std::uint8_t* fh = reinterpret_cast<std::uint8_t*>(a90[1]);
    std::int32_t k58 = id;
    std::int32_t k5c = 0xdd4;
    GB_FIELD(std::int32_t, q, 0x3c) = id;
    RawStdFunction* g = FnAt(fh, 0x8);
    if (g->manager == nullptr) sub_140b99cb0();
    std::uint32_t fl = reinterpret_cast<FlagInv>(g->invoker)(g, &k58, &k5c);
    GB_FIELD(std::uint32_t, q, 0x38) = ((fl >> 20) & 2u) | ((fl >> 22) & 1u);
    if (fr->manager == nullptr) sub_140b99cb0();
    std::uint64_t a70[3];
    reinterpret_cast<SretInv>(fr->invoker)(a70, fr);
    float x = GB_FIELD(float, self, 0x18);
    std::uint8_t* q2 = reinterpret_cast<std::uint8_t*>(a70[0]);
    std::uint8_t* r2 = reinterpret_cast<std::uint8_t*>(a70[1]);
    std::uint32_t nid = GB_FIELD(std::uint32_t, q2, 0x3c);
    std::uint32_t k60 = nid;
    std::int32_t k64 = 0xe09;
    RawStdFunction* t = FnAt(r2, 0x28);
    if (t->manager == nullptr) sub_140b99cb0();
    if (reinterpret_cast<BoolInv>(t->invoker)(t, &k60, &k64) == 0) {
        std::uint32_t k68 = nid;
        std::int32_t k6c = 0xe0a;
        if (t->manager == nullptr) sub_140b99cb0();
        if (reinterpret_cast<BoolInv>(t->invoker)(t, &k68, &k6c) == 0) {
            void* r = GB_FIELD(void*, r2, 0x48);
            if (r == nullptr)
                ThrowLogic(GB_GP(const char, 0x140cb5ca0));  // "Complete PetRenderer::Render owner is required"
            void** vt = *static_cast<void***>(r);
            void* slot = vt[2];
            if (slot != reinterpret_cast<void*>(&sub_1401c61e0)) {
                reinterpret_cast<void (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t, float)>(
                    slot)(r, GB_FIELD(std::uint32_t, r2, 0) + 8u, nid + 0xef0u, nid, 1, x);
            } else {
                void* frame = *GB_FIELD(void**, r, 0x8);
                if (frame == nullptr)
                    ThrowLogic(GB_GP(const char, 0x140cb5cd0));  // "native particle pet frame unavailable"
                sub_140378640(frame, 1, x);
            }
        }
    }
    sub_14073e880(w112c, saved112c);
    sub_14073e880(w1130, saved1130);
}

// Particle234 pet frame update.  rcx = particle state, rdx = owner bindings.
void sub_1407e3f70(std::uint8_t* self, std::uint8_t* b) {
    if (!(GB_FIELD(float, self, 0x18) > 0.0f)) return;
    RawStdFunction* fo = FnAt(b, 0xd0);
    if (fo->manager == nullptr)
        gt::audio::ThrowInvalidArgument(GB_GP(const char, 0x140cb5cf8));  // "Particle234 net-object owner unavailable"
    std::uint8_t* owner = reinterpret_cast<std::uint8_t* (*)(RawStdFunction*)>(fo->invoker)(fo);
    bool found;
    std::uint8_t* obj = LookupNetObject(owner, GB_FIELD(std::int32_t, self, 0x30), &found);
    if (!found || obj == nullptr) return;
    std::uint8_t* rs = GB_FIELD(std::uint8_t*, b, 0x198);
    if (rs == nullptr || reinterpret_cast<RawStdFunction*>(rs)->manager == nullptr)
        gt::audio::ThrowInvalidArgument(GB_GP(const char, 0x140cb5d28));  // "Particle234 retained actor unavailable"
    RawStdFunction* fa = reinterpret_cast<RawStdFunction*>(rs);
    std::uint64_t a50[3];
    reinterpret_cast<SretInv>(fa->invoker)(a50, fa);
    std::int32_t id = static_cast<std::int32_t>(a50[0]);
    std::uint8_t* p = reinterpret_cast<std::uint8_t*>(a50[1]);
    std::uint8_t* w1010 = p + 0x1010;
    std::uint32_t saved1010 = sub_14073e870(w1010);
    std::uint8_t* w100c = p + 0x100c;
    std::uint32_t saved100c = sub_14073e870(w100c);
    sub_14073e880(w100c, GB_FIELD(std::uint32_t, self, 0x4));
    sub_14073e880(w1010, GB_FIELD(std::uint32_t, self, 0x8));
    RawStdFunction* fr = FnAt(rs, 0x20);
    if (fr->manager == nullptr)
        gt::audio::ThrowInvalidArgument(GB_GP(const char, 0x140cb5d50));  // "Particle234 renderer owner unavailable"
    std::uint64_t aa0[3];
    reinterpret_cast<SretInv>(fr->invoker)(aa0, fr);
    std::uint8_t* q = reinterpret_cast<std::uint8_t*>(aa0[0]);
    std::uint8_t* fh = reinterpret_cast<std::uint8_t*>(aa0[1]);
    GB_FIELD(std::int32_t, q, 0x3c) = id;
    std::int32_t k78 = id;
    std::int32_t k80 = 0xdd4;
    RawStdFunction* g = FnAt(fh, 0x8);
    if (g->manager == nullptr) sub_140b99cb0();
    std::uint32_t fl = reinterpret_cast<FlagInv>(g->invoker)(g, &k78, &k80);
    float a = GB_FIELD(float, self, 0x1c);
    GB_FIELD(std::uint32_t, q, 0x38) = ((fl >> 20) & 2u) | ((fl >> 22) & 1u);
    std::uint32_t alpha;
    if (a != a) {
        alpha = 0;
    } else if (0.0f >= a) {
        alpha = 0;
    } else if (a >= GB_G(float, 0x140cb6834)) {  // 4294967296.0f
        alpha = 0xffffffffu;
    } else {
        alpha = static_cast<std::uint32_t>(static_cast<std::int64_t>(a));
    }
    alpha += 0xffu;
    if (fr->manager == nullptr) sub_140b99cb0();
    std::uint64_t a80[3];
    reinterpret_cast<SretInv>(fr->invoker)(a80, fr);
    RawStdFunction* fs = FnAt(rs, 0x60);
    if (fs->manager != nullptr) {
        std::int32_t k74 = id;
        std::uint64_t k78s = 0x3f8000003f800000ull;  // {1.0f, 1.0f}
        std::int32_t k70 = 0;
        std::int32_t k6c = 0;
        std::uint32_t k68 = alpha;
        reinterpret_cast<void (*)(RawStdFunction*, std::int32_t*, std::int32_t*, std::int32_t*, std::uint32_t*,
                                  std::uint64_t*)>(fs->invoker)(fs, &k74, &k70, &k6c, &k68, &k78s);
    } else {
        sub_1407d2cc0(reinterpret_cast<void*>(a80[0]), id, 0.0f, 0.0f, alpha, 0x3f8000003f800000ull, a80[2]);
    }
    sub_14073e880(w100c, saved100c);
    sub_14073e880(w1010, saved1010);
}

}  // namespace gt::world

GB_HOOK(0x1407e1650, gt::audio::sub_1407e1650)
GB_HOOK(0x1407e17b0, gt::audio::sub_1407e17b0)
GB_HOOK(0x1407e1820, gt::audio::sub_1407e1820)
GB_HOOK(0x1407e1890, gt::audio::sub_1407e1890)
GB_HOOK(0x1407e1af0, gt::audio::sub_1407e1af0)
GB_HOOK(0x1407e1d90, gt::audio::sub_1407e1d90)
GB_HOOK(0x1407e1e40, gt::audio::sub_1407e1e40)
GB_HOOK(0x1407e21b0, gt::audio::sub_1407e21b0)
GB_HOOK(0x1407e21d0, gt::audio::sub_1407e21d0)
GB_HOOK(0x1407e2220, gt::audio::sub_1407e2220)
GB_HOOK(0x1407e22c0, gt::audio::sub_1407e22c0)
GB_HOOK(0x1407e2340, gt::audio::sub_1407e2340)
GB_HOOK(0x1407e23c0, gt::audio::sub_1407e23c0)
GB_HOOK(0x1407e2460, gt::chat::sub_1407e2460)
GB_HOOK(0x1407e3600, gt::world::sub_1407e3600)
GB_HOOK(0x1407e3840, gt::world::sub_1407e3840)
GB_HOOK(0x1407e3ab0, gt::world::sub_1407e3ab0)
GB_HOOK(0x1407e3ae0, gt::world::sub_1407e3ae0)
GB_HOOK(0x1407e3b30, gt::world::sub_1407e3b30)
GB_HOOK(0x1407e3b80, gt::world::sub_1407e3b80)
GB_HOOK(0x1407e3bb0, gt::world::sub_1407e3bb0)
GB_HOOK(0x1407e3f70, gt::world::sub_1407e3f70)
