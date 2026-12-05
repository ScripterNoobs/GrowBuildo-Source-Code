// Batch gt-0459 (index 458): gt-app functions at 0x140798720..0x14079c0a6
// (asm chunk 140793350.asm).  Pre-conversion pass.
//
// Translated from the disassembly (text/chunks/140793350.asm) with the
// ida-full Hex-Rays output as a hint.  Contents:
//   * std::function call-through helpers that throw std::invalid_argument
//     ("Specialized renderer ... unavailable", "NPC ... owner unavailable")
//     when the target is empty (messages are the original literals),
//   * deleting destructors / destructors of renderer helper objects (sized
//     operator delete, libstdc++ string/vector disposal),
//   * two id -> field lookups with a std::function override,
//   * two copy-constructors of a 0x158-byte settings record,
//   * std::vector<T>::_M_realloc_append instantiations (T = 8, 16, 28, 36
//     bytes, std::shared_ptr<T>),
//   * the HUD layout float computation at 0x14079a5d0,
//   * range-checked element accessors and a saturating float->int helper.
// Not converted in this pass (see the batch manifest): 0x140799140,
// 0x14079a370, 0x14079a8e0, 0x14079b0c0, 0x14079b6c0, 0x14079b970,
// 0x14079bc10; 0x14079bbd0 is already converted by the pilot.
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_458_types.hpp"

extern "C" {
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                  // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                   // ~invalid_argument
void sub_140aa9330(void* self, const char* msg);                  // std exception ctor (const char*), typeinfo slot 0x140d06a60
void sub_140aa9490(void* self);                                   // its destructor
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
}

namespace gt::world {
namespace {

using u8 = unsigned char;
using b458::VectorHeader;

// std::function _M_invoker called through a tail jump: every incoming
// argument register is forwarded unchanged (rcx = the std::function).
using TailInvoker = std::uint64_t (*)(void*, std::uint64_t, std::uint64_t, std::uint64_t);

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowAa9330(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa9330(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

[[noreturn]] void ThrowRealloc() {
    sub_140b99a30(GB_GP(const char, 0x140cad8eb));  // "vector::_M_realloc_append"
}

// std::__cxx11::string::_M_dispose for a string at obj+off (SSO buffer at +0x10).
inline void DisposeString(u8* obj, std::uint64_t off) {
    u8* p = GB_FIELD(u8*, obj, off);
    if (p != obj + off + 0x10) sub_140af1ff0(p, GB_FIELD(std::uint64_t, obj, off + 0x10) + 1);
}

// std::vector storage release for a vector at obj+off.
inline void DisposeVector(u8* obj, std::uint64_t off) {
    u8* p = GB_FIELD(u8*, obj, off);
    if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(GB_FIELD(u8*, obj, off + 0x10) - p));
}

inline void Copy16(u8* dst, const u8* src) {
    u8 t[16];
    std::memcpy(t, src, 16);
    std::memcpy(dst, t, 16);
}

inline void Zero16(u8* dst) { std::memset(dst, 0, 16); }

inline std::int32_t Cvtt(float v) { return _mm_cvttss_si32(_mm_set_ss(v)); }

}  // namespace

// 0x140798720: call a std::function, "Specialized renderer app owner unavailable" when empty.
std::uint64_t sub_140798720(u8* fn, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4) {
    if (GB_FIELD(void*, fn, 0x10) != nullptr) return GB_FIELD(TailInvoker, fn, 0x18)(fn, a2, a3, a4);
    ThrowInvalidArgument(GB_GP(const char, 0x140cad858));
}

// 0x140798780: std::function<.. (int, int, int)> at +0x80.
std::uint64_t sub_140798780(u8* self, std::int32_t a2, std::int32_t a3, std::int32_t a4) {
    if (GB_FIELD(void*, self, 0x90) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cad888));  // "Specialized renderer surface setup unavailable"
    std::int32_t v2 = a2;
    std::int32_t v3 = a3;
    std::int32_t v4 = a4;
    using Inv = std::uint64_t (*)(void*, std::int32_t*, std::int32_t*, std::int32_t*);
    return GB_FIELD(Inv, self, 0x98)(self + 0x80, &v2, &v3, &v4);
}

// 0x140798810: std::function<.. (int, bool)> at +0xa0, called with false.
std::uint64_t sub_140798810(u8* self, std::int32_t a2) {
    if (GB_FIELD(void*, self, 0xb0) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cad8b8));  // "Specialized renderer surface smoothing unavailable"
    std::int32_t v2 = a2;
    u8 flag = 0;
    using Inv = std::uint64_t (*)(void*, std::int32_t*, u8*);
    return GB_FIELD(Inv, self, 0xb8)(self + 0xa0, &v2, &flag);
}

// 0x1407988a0: (*self)->+0x28.
std::uint32_t sub_1407988a0(u8** self) { return GB_FIELD(std::uint32_t, *self, 0x28); }

// 0x1407988b0 / 0x1407989b0: deleting destructor tail of a 0x140-byte object.
void sub_1407988b0(void* p) { sub_140af1ff0(p, 0x140); }
void sub_1407989b0(void* p) { sub_140af1ff0(p, 0x140); }

// 0x1407988c0: destructor body (strings at +0x120/+0x100/+0x60/+0x40/+0x20,
// vectors at +0xe0/+0x80).
void sub_1407988c0(u8* self) {
    DisposeString(self, 0x120);
    DisposeString(self, 0x100);
    DisposeVector(self, 0xe0);
    DisposeVector(self, 0x80);
    DisposeString(self, 0x60);
    DisposeString(self, 0x40);
    DisposeString(self, 0x20);
}

// 0x1407989c0 / 0x140798a30 / 0x140798a40 / 0x140798ab0: deleting destructor tail of a 0xf8-byte object.
void sub_1407989c0(void* p) { sub_140af1ff0(p, 0xf8); }
void sub_140798a30(void* p) { sub_140af1ff0(p, 0xf8); }
void sub_140798a40(void* p) { sub_140af1ff0(p, 0xf8); }
void sub_140798ab0(void* p) { sub_140af1ff0(p, 0xf8); }

// 0x1407989d0 / 0x140798a50: destructor body (vectors at +0xe0 and +0xc8).
void sub_1407989d0(u8* self) {
    DisposeVector(self, 0xe0);
    DisposeVector(self, 0xc8);
}
void sub_140798a50(u8* self) {
    DisposeVector(self, 0xe0);
    DisposeVector(self, 0xc8);
}

// 0x140798ac0: std::vector<8-byte T>::push_back(const T&).
std::uint64_t sub_140798ac0(VectorHeader* v, const std::uint64_t* val) {
    u8* end = v->end;
    u8* cap = v->cap;
    if (end != cap) {
        std::uint64_t x = *val;
        std::memcpy(end, &x, 8);
        v->end = end + 8;
        return x;
    }
    u8* begin = v->begin;
    std::int64_t bytes = end - begin;
    std::int64_t n = bytes >> 3;
    if (n == 0x0fffffffffffffffLL) ThrowRealloc();
    std::uint64_t len = static_cast<std::uint64_t>(n) + (n != 0 ? static_cast<std::uint64_t>(n) : 1u);
    if (len > 0x0fffffffffffffffULL) len = 0x0fffffffffffffffULL;
    std::uint64_t alloc = len * 8;
    u8* nb = static_cast<u8*>(sub_140af2030(alloc));
    std::uint64_t x = *val;
    std::memcpy(nb + bytes, &x, 8);
    if (bytes != 0) nb = static_cast<u8*>(std::memcpy(nb, begin, static_cast<std::uint64_t>(bytes)));
    u8* ne = nb + bytes + 8;
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(cap - begin));
    v->end = ne;
    v->begin = nb;
    v->cap = nb + alloc;
    return reinterpret_cast<std::uint64_t>(nb + alloc);
}

// 0x140798c00: 32-bit value by id, std::function<int(int)> at +0x10 overrides.
std::uint64_t sub_140798c00(u8* self, std::uint32_t id) {
    if (GB_FIELD(void*, self, 0x20) != nullptr) {
        std::uint32_t v = id;
        using Inv = std::uint64_t (*)(void*, std::uint32_t*);
        return GB_FIELD(Inv, self, 0x28)(self + 0x10, &v);
    }
    if (id == 0x130) return GB_FIELD(std::uint32_t, self, 0x84);
    if (id > 0x130) {
        if (id == 0x134) return GB_FIELD(std::uint32_t, self, 0x70);
        return GB_FIELD(std::uint32_t, self, 0x80);
    }
    if (id == 0xe4) return GB_FIELD(std::uint32_t, self, 0x7c);
    if (id == 0x12c) return GB_FIELD(std::uint32_t, GB_FIELD(u8*, self, 0), 0x90);
    if (id == 0xa4) return GB_FIELD(std::uint32_t, self, 0x74);
    return GB_FIELD(std::uint32_t, self, 0x78);
}

// 0x140798ca0: 8-bit flag by id, std::function<bool(int)> at +0x30 overrides.
std::uint64_t sub_140798ca0(u8* self, std::uint32_t id) {
    if (GB_FIELD(void*, self, 0x40) != nullptr) {
        std::uint32_t v = id;
        using Inv = std::uint64_t (*)(void*, std::uint32_t*);
        return GB_FIELD(Inv, self, 0x48)(self + 0x30, &v);
    }
    if (id == 0xbb) return self[0x8c];
    if (id > 0xbb) {
        if (id == 0x139) return self[0x8f];
        if (id == 0x1b9) return self[0x88];
        return self[0x89];
    }
    if (id == 0xb9) return self[0x8d];
    if (id == 0xba) return self[0x8b];
    if (id == 0xb8) return self[0x8e];
    return self[0x8a];
}

// 0x140798d80: copy-construct a 0x158-byte record from a 0xd8-byte source.
std::uint32_t sub_140798d80(u8* d, const u8* s) {
    static constexpr std::uint32_t kInit60[4] = {0u, 0u, 0u, 0xffffffffu};  // 0x140caf6c0
    u8 xa0[16], x10[16], x20[16], x30[16], x40[16], x00[16], x50[16], x70[16], x80[16], x90[16];
    std::memcpy(xa0, s + 0xa0, 16);
    std::memcpy(x10, s + 0x10, 16);
    std::memcpy(x20, s + 0x20, 16);
    std::memcpy(x30, s + 0x30, 16);
    std::memcpy(x40, s + 0x40, 16);
    std::uint32_t b0 = GB_FIELD(std::uint32_t, s, 0xb0);
    std::memcpy(x00, s + 0x00, 16);
    std::memcpy(x50, s + 0x50, 16);
    std::memcpy(x70, s + 0x70, 16);
    std::memcpy(x80, s + 0x80, 16);
    std::memcpy(x90, s + 0x90, 16);
    std::memcpy(d + 0xa0, xa0, 16);
    std::memcpy(d + 0x00, x00, 16);
    std::memcpy(d + 0x10, x10, 16);
    std::memcpy(d + 0x70, x70, 16);
    GB_FIELD(std::uint32_t, d, 0xb0) = b0;
    std::memcpy(d + 0x20, x20, 16);
    std::memcpy(d + 0x30, x30, 16);
    std::memcpy(d + 0x40, x40, 16);
    std::memcpy(d + 0x60, kInit60, 16);
    Zero16(d + 0xb8);
    Zero16(d + 0xc8);
    Zero16(d + 0xd8);
    GB_FIELD(std::uint64_t, d, 0x00) = 0x51c904;
    GB_FIELD(std::uint32_t, d, 0x08) = 0;
    GB_FIELD(std::uint32_t, d, 0x74) = 0;
    GB_FIELD(std::uint32_t, d, 0x14) = 0;
    d[0x70] = 0;
    std::memcpy(d + 0x50, x50, 16);
    std::memcpy(d + 0x80, x80, 16);
    std::memcpy(d + 0x90, x90, 16);
    Zero16(d + 0xe8);
    GB_FIELD(std::uint32_t, d, 0x108) = 0;
    Zero16(d + 0xf8);
    GB_FIELD(std::uint64_t, d, 0x150) = 0;
    Zero16(d + 0x110);
    Zero16(d + 0x120);
    Zero16(d + 0x130);
    Zero16(d + 0x140);
    u8 xb4[16], xc4[16];
    std::memcpy(xb4, s + 0xb4, 16);
    std::memcpy(xc4, s + 0xc4, 16);
    std::uint32_t d4 = GB_FIELD(std::uint32_t, s, 0xd4);
    std::memcpy(d + 0xe8, xb4, 16);
    GB_FIELD(std::uint32_t, d, 0x108) = d4;
    std::memcpy(d + 0xf8, xc4, 16);
    return d4;
}

// 0x140798f10: copy-construct the 0xb8-byte head of the record; `reset`
// additionally applies the default block.
std::uint32_t sub_140798f10(u8* d, const u8* s, std::uint8_t reset) {
    static constexpr std::uint32_t kInit60[4] = {0u, 0u, 0u, 0xffffffffu};  // 0x140caf6c0
    std::uint32_t b0 = GB_FIELD(std::uint32_t, s, 0xb0);
    Copy16(d + 0x00, s + 0x00);
    u8 t[16];
    std::memcpy(t, s + 0x10, 16);
    GB_FIELD(std::uint32_t, d, 0xb0) = b0;
    std::memcpy(d + 0x10, t, 16);
    Copy16(d + 0x20, s + 0x20);
    Copy16(d + 0x30, s + 0x30);
    Copy16(d + 0x40, s + 0x40);
    Copy16(d + 0x50, s + 0x50);
    Copy16(d + 0x70, s + 0x70);
    std::memcpy(t, s + 0x80, 16);
    d[0x70] = 0;
    std::memcpy(d + 0x80, t, 16);
    Copy16(d + 0x90, s + 0x90);
    std::memcpy(t, s + 0xa0, 16);
    GB_FIELD(std::uint64_t, d, 0x00) = 0x51c904;
    std::memcpy(d + 0xa0, t, 16);
    GB_FIELD(std::uint32_t, d, 0x08) = 0;
    GB_FIELD(std::uint32_t, d, 0x74) = 0;
    GB_FIELD(std::uint32_t, d, 0x14) = 0;
    std::memcpy(d + 0x60, kInit60, 16);
    Zero16(d + 0xb8);
    Zero16(d + 0xc8);
    Zero16(d + 0xd8);
    if (reset == 0) return b0;
    Zero16(d + 0x88);
    GB_FIELD(std::uint16_t, d, 0x00) = 0xd240;
    GB_FIELD(std::uint32_t, d, 0xac) = 0xc8;
    d[0xb0] = 0;
    GB_FIELD(std::uint64_t, d, 0xa4) = 0xffffffffffffffffULL;
    Zero16(d + 0x78);
    Zero16(d + 0x94);
    return 0xffffd240u;
}

// 0x140799010: std::vector<std::shared_ptr<T>>::_M_realloc_append(const shared_ptr&).
void sub_140799010(VectorHeader* v, const u8* val) {
    u8* end = v->end;
    u8* begin = v->begin;
    std::int64_t bytes = end - begin;
    std::int64_t n = bytes >> 4;
    if (n == 0x07ffffffffffffffLL) ThrowRealloc();
    std::uint64_t len = static_cast<std::uint64_t>(n) + (n != 0 ? static_cast<std::uint64_t>(n) : 1u);
    if (len > 0x07ffffffffffffffULL) len = 0x07ffffffffffffffULL;
    len <<= 4;
    u8* nb = static_cast<u8*>(sub_140af2030(len));
    u8 t[16];
    std::memcpy(t, val, 16);
    std::memcpy(nb + bytes, t, 16);
    u8* ctrl;
    std::memcpy(&ctrl, t + 8, 8);
    if (ctrl != nullptr) {
        std::int32_t old = __atomic_fetch_add(reinterpret_cast<std::int32_t*>(ctrl + 8), 1, __ATOMIC_SEQ_CST);
        if (old == 0x7fffffff) __builtin_trap();
    }
    u8* ne;
    if (begin == end) {
        ne = nb + 16;
        if (begin == nullptr) goto store;
    } else {
        std::uint64_t cnt = ((reinterpret_cast<std::uint64_t>(end) - 16 - reinterpret_cast<std::uint64_t>(begin)) >> 4) + 1;
        std::uint64_t off = 0;
        for (std::uint64_t i = 0; i < cnt; ++i) {
            Copy16(nb + off, begin + off);
            off += 16;
        }
        ne = nb + (end - begin) + 16;
    }
    sub_140af1ff0(begin, static_cast<std::uint64_t>(v->cap - begin));
store:
    v->begin = nb;
    v->end = ne;
    v->cap = nb + len;
}

// 0x14079a5d0: HUD layout rectangle computation from (width, height, extra).
u8* sub_14079a5d0(u8* o, std::int32_t width, std::int32_t height, float extra) {
    float x0 = static_cast<float>(width);
    float x2 = static_cast<float>(height);
    float x10 = 10.0f;
    float x12 = 0.0009765625f;
    float x8 = 0.87f * x0;
    float x13 = -0.3f * x2;
    float x7 = x8;
    float x1 = static_cast<float>(Cvtt(x0 * x10)) * x12;
    float x4 = 2.4f * x1;
    GB_FIELD(float, o, 0x00) = x1;
    GB_FIELD(float, o, 0x04) = x4;
    std::int32_t e = Cvtt(5.0f * x0);
    x4 = 5.0f * x2;
    float x11 = static_cast<float>(e) / 480.0f;
    float x5 = x11 + x11;
    x11 = x11 + 1.0f;
    e = Cvtt(x4);
    x4 = -2.0f * x1;
    GB_FIELD(float, o, 0x10) = x11;
    x5 = x5 + x10;
    x11 = 12.0f * x0;
    float x9 = static_cast<float>(e);
    x7 = x7 - x5;
    x9 = x9 / 320.0f;
    float x6 = x9 + x9;
    x9 = x9 + 4.0f;
    x4 = x4 + x2;
    e = Cvtt(x11);
    GB_FIELD(float, o, 0x14) = x9;
    x9 = 0.26f * x2;
    x4 = x4 + x13;
    x11 = static_cast<float>(e);
    x4 = x4 - x6;
    x2 = x2 - x9;
    GB_FIELD(float, o, 0x3c) = x9;
    x11 = x11 * x12;
    x6 = x6 + x4;
    GB_FIELD(float, o, 0x24) = x2;
    x12 = x11;
    x8 = x8 - x11;
    x1 = x1 + x11;
    x12 = x12 + x11;
    x2 = x2 - x11;
    x13 = x8;
    GB_FIELD(float, o, 0x20) = x1;
    x1 = x1 - x11;
    float x14 = x12;
    GB_FIELD(float, o, 0x34) = x2;
    x14 = x14 + x10;
    GB_FIELD(float, o, 0x44) = x2;
    x2 = x2 + x9;
    GB_FIELD(float, o, 0x30) = x1;
    x1 = x1 + x8;
    GB_FIELD(float, o, 0x38) = x8;
    x13 = x13 - x14;
    x1 = x1 + x10;
    GB_FIELD(float, o, 0x28) = x13;
    x13 = x9;
    x13 = x13 - x12;
    x12 = x12 + x8;
    GB_FIELD(float, o, 0x40) = x1;
    GB_FIELD(float, o, 0x50) = x1;
    x11 = x12;
    GB_FIELD(float, o, 0x2c) = x13;
    x11 = x11 + x10;
    x0 = x0 - x11;
    x11 = 0.6f * x0;
    GB_FIELD(float, o, 0x48) = x0;
    GB_FIELD(float, o, 0x4c) = x11;
    GB_FIELD(float, o, 0x54) = x2;
    float x3 = extra + 16.0f;
    x1 = 0.46f;
    GB_FIELD(float, o, 0x58) = x0;
    x0 = x0 * 0.5f;
    x4 = x4 - 5.0f;
    x1 = x1 * x11;
    GB_FIELD(float, o, 0x5c) = x11;
    x3 = (x3 < x7) ? x3 : x7;  // minss xmm3, xmm7
    GB_FIELD(float, o, 0x64) = x6;
    x11 = x11 * 0.4f;
    GB_FIELD(float, o, 0x6c) = x4;
    x5 = x5 + x3;
    GB_FIELD(float, o, 0x70) = x0;
    x3 = x3 - 2.0f;
    GB_FIELD(float, o, 0x78) = x0;
    x0 = 21.0f;
    GB_FIELD(float, o, 0x7c) = x11;
    GB_FIELD(float, o, 0x74) = x1;
    GB_FIELD(float, o, 0x60) = x5;
    GB_FIELD(float, o, 0x68) = x3;
    GB_FIELD(float, o, 0x08) = x5;
    GB_FIELD(float, o, 0x0c) = x0;
    GB_FIELD(float, o, 0x18) = x3;
    GB_FIELD(float, o, 0x1c) = x0;
    return o;
}

// 0x14079add0: std::vector<28-byte T>::push_back(const T&).
void sub_14079add0(VectorHeader* v, const u8* val) {
    u8* end = v->end;
    u8* cap = v->cap;
    if (end != cap) {
        Copy16(end, val);
        Copy16(end + 0xc, val + 0xc);
        v->end = end + 0x1c;
        return;
    }
    u8* begin = v->begin;
    std::int64_t bytes = end - begin;
    std::int64_t n = (bytes >> 2) * static_cast<std::int64_t>(0x6db6db6db6db6db7ULL);
    if (n == 0x492492492492492LL) ThrowRealloc();
    std::uint64_t len = static_cast<std::uint64_t>(n) + (n != 0 ? static_cast<std::uint64_t>(n) : 1u);
    if (len > 0x492492492492492ULL) len = 0x492492492492492ULL;
    std::uint64_t alloc = len * 0x1c;
    u8* nb = static_cast<u8*>(sub_140af2030(alloc));
    Copy16(nb + bytes, val);
    Copy16(nb + bytes + 0xc, val + 0xc);
    u8* ne;
    if (end == begin) {
        ne = nb + 0x1c;
    } else {
        u8* src = begin;
        u8* dst = nb;
        do {
            u8 t[16];
            std::memcpy(t, src, 16);
            src += 0x1c;
            dst += 0x1c;
            std::memcpy(dst - 0x1c, t, 16);
            std::memcpy(t, src - 0x10, 16);
            std::memcpy(dst - 0x10, t, 16);
        } while (end != src);
        std::uint64_t k = ((reinterpret_cast<std::uint64_t>(end) - 0x1c - reinterpret_cast<std::uint64_t>(begin)) >> 2) *
                          0x2db6db6db6db6db7ULL;
        k &= 0x3fffffffffffffffULL;
        ne = nb + (k + 1) * 0x1c + 0x1c;
    }
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(cap - begin));
    v->begin = nb;
    v->end = ne;
    v->cap = nb + alloc;
}

// 0x14079af60: std::vector<16-byte trivially copyable T>::push_back(const T&).
std::uint64_t sub_14079af60(VectorHeader* v, const u8* val) {
    u8* end = v->end;
    u8* cap = v->cap;
    if (end != cap) {
        Copy16(end, val);
        v->end = end + 0x10;
        return reinterpret_cast<std::uint64_t>(end + 0x10);
    }
    u8* begin = v->begin;
    std::int64_t bytes = end - begin;
    std::int64_t n = bytes >> 4;
    if (n == 0x07ffffffffffffffLL) ThrowRealloc();
    std::uint64_t len = static_cast<std::uint64_t>(n) + (n != 0 ? static_cast<std::uint64_t>(n) : 1u);
    if (len > 0x07ffffffffffffffULL) len = 0x07ffffffffffffffULL;
    std::uint64_t alloc = len << 4;
    u8* nb = static_cast<u8*>(sub_140af2030(alloc));
    Copy16(nb + bytes, val);
    u8* dst = nb;
    if (cap != begin) {
        u8* stop = nb + bytes;
        u8* src = begin;
        do {
            u8 t[16];
            std::memcpy(t, src, 16);
            dst += 0x10;
            src += 0x10;
            std::memcpy(dst - 0x10, t, 16);
        } while (dst != stop);
    }
    u8* ne = dst + 0x10;
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(cap - begin));
    v->end = ne;
    v->begin = nb;
    v->cap = nb + alloc;
    return reinterpret_cast<std::uint64_t>(nb + alloc);
}

// 0x14079b410: std::vector<36-byte T>::push_back(const T&).
void sub_14079b410(VectorHeader* v, const u8* val) {
    u8* end = v->end;
    u8* cap = v->cap;
    if (end != cap) {
        Copy16(end, val);
        Copy16(end + 0x10, val + 0x10);
        GB_FIELD(std::uint32_t, end, 0x20) = GB_FIELD(std::uint32_t, val, 0x20);
        v->end = end + 0x24;
        return;
    }
    u8* begin = v->begin;
    std::int64_t bytes = end - begin;
    std::uint64_t n = static_cast<std::uint64_t>(bytes >> 2) * 0x8e38e38e38e38e39ULL;
    if (n == 0x38e38e38e38e38eULL) ThrowRealloc();
    std::uint64_t len = n + (n != 0 ? n : 1u);
    if (len > 0x38e38e38e38e38eULL) len = 0x38e38e38e38e38eULL;
    std::uint64_t alloc = len * 0x24;
    u8* nb = static_cast<u8*>(sub_140af2030(alloc));
    Copy16(nb + bytes, val);
    Copy16(nb + bytes + 0x10, val + 0x10);
    GB_FIELD(std::uint32_t, nb + bytes, 0x20) = GB_FIELD(std::uint32_t, val, 0x20);
    u8* ne;
    if (end == begin) {
        ne = nb + 0x24;
    } else {
        u8* src = begin;
        u8* dst = nb;
        do {
            u8 t[16];
            std::memcpy(t, src, 16);
            std::uint32_t w = GB_FIELD(std::uint32_t, src, 0x20);
            src += 0x24;
            dst += 0x24;
            std::memcpy(dst - 0x24, t, 16);
            std::memcpy(t, src - 0x14, 16);
            GB_FIELD(std::uint32_t, dst, -4) = w;
            std::memcpy(dst - 0x14, t, 16);
        } while (end != src);
        std::uint64_t k = ((reinterpret_cast<std::uint64_t>(end) - 0x24 - reinterpret_cast<std::uint64_t>(begin)) >> 2) *
                          0x0e38e38e38e38e39ULL;
        k &= 0x3fffffffffffffffULL;
        ne = nb + (k * 9 + 9) * 4 + 0x24;
    }
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(cap - begin));
    v->begin = nb;
    v->end = ne;
    v->cap = nb + alloc;
}

// 0x14079b5f0: std::function::operator() (bad_function_call when empty).
std::uint64_t sub_14079b5f0(u8* fn, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4) {
    if (GB_FIELD(void*, fn, 0x10) == nullptr) sub_140b99cb0();
    return GB_FIELD(TailInvoker, fn, 0x18)(fn, a2, a3, a4);
}

// 0x14079b610: lambda predicate; capture[0] = owner with a std::function at +0x20.
std::uint32_t sub_14079b610(u8** cap) {
    u8* o = cap[0];
    if (GB_FIELD(void*, o, 0x30) == nullptr) return 0;
    using Inv = u8* (*)(void*);
    u8* r = GB_FIELD(Inv, o, 0x38)(o + 0x20);
    if (r == nullptr || (r[0x1a] & 0x40) == 0) return 0;
    u8* d = cap[0];
    if (d[0x40] == 0) {
        if (d[0x41] == 0) return 1;
    }
    return static_cast<std::uint32_t>(d[0x42]) ^ 1u;
}

// 0x14079b660: lambda body: set two flags and call two std::functions.
std::uint64_t sub_14079b660(u8** cap) {
    u8** first = reinterpret_cast<u8**>(cap[0]);
    u8* fnobj = first[1];
    u8* flags = first[0];
    flags[2] = 1;
    if (GB_FIELD(void*, fnobj, 0x78) == nullptr) sub_140b99cb0();
    using Inv0 = std::uint64_t (*)(void*);
    GB_FIELD(Inv0, fnobj, 0x80)(fnobj + 0x68);
    cap[1][3] = 1;
    u8* second = cap[2];
    if (GB_FIELD(void*, second, 0x98) == nullptr) sub_140b99cb0();
    return GB_FIELD(Inv0, second, 0xa0)(second + 0x88);
}

// 0x14079be10: NPC callback record (44 bytes) by index with range check.
u8* sub_14079be10(VectorHeader* v, std::uint64_t index) {
    u8* begin = v->begin;
    std::uint64_t n = static_cast<std::uint64_t>((v->end - begin) >> 2) * 0x2e8ba2e8ba2e8ba3ULL;
    if (index >= n) ThrowInvalidArgument(GB_GP(const char, 0x140cadc80));  // "NPC callback removed current record storage"
    return begin + index * 0x2c;
}

// 0x14079bea0: NPC camera owner from the std::function at +0x68.
u8* sub_14079bea0(u8* self) {
    if (GB_FIELD(void*, self, 0x78) != nullptr) {
        using Inv = u8* (*)(void*);
        u8* r = GB_FIELD(Inv, self, 0x80)(self + 0x68);
        if (r != nullptr) return r;
    }
    ThrowInvalidArgument(GB_GP(const char, 0x140cadcac));  // "NPC camera owner unavailable"
}

// 0x14079bf10: NPC clock owner std::function call-through.
std::uint64_t sub_14079bf10(u8* fn, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4) {
    if (GB_FIELD(void*, fn, 0x10) != nullptr) return GB_FIELD(TailInvoker, fn, 0x18)(fn, a2, a3, a4);
    ThrowInvalidArgument(GB_GP(const char, 0x140cadcc9));  // "NPC clock owner unavailable"
}

// 0x14079bf70: tile coordinate (x byte, y byte) -> centre point (x*32+16, y*32+16), packed in rax.
std::uint64_t sub_14079bf70(void* /*unused*/, std::uint32_t xy) {
    float x = static_cast<float>(static_cast<std::int32_t>(xy & 0xffu));
    float y = static_cast<float>(static_cast<std::int32_t>((xy >> 8) & 0xffu));
    x = x * 32.0f;
    y = y * 32.0f;
    x = x + 16.0f;
    y = y + 16.0f;
    std::uint32_t bx, by;
    std::memcpy(&bx, &x, 4);
    std::memcpy(&by, &y, 4);
    return static_cast<std::uint64_t>(bx) | (static_cast<std::uint64_t>(by) << 32);
}

// 0x14079bfb0: WorldTileMap element (248 bytes) at (x, y) in a width x height grid.
u8* sub_14079bfb0(std::uint32_t width, std::uint32_t height, VectorHeader* tiles, std::uint32_t x, std::uint32_t y) {
    if (static_cast<std::int32_t>(x | y) < 0) return nullptr;
    if (static_cast<std::int32_t>(width | height) < 0) return nullptr;
    if (static_cast<std::int64_t>(x) >= static_cast<std::int64_t>(width)) return nullptr;
    if (height <= y) return nullptr;
    std::uint64_t idx = static_cast<std::uint64_t>(width) * static_cast<std::uint64_t>(y) + x;
    if (tiles != nullptr && idx <= 0x2aaaaaaULL) {
        u8* begin = tiles->begin;
        std::uint64_t n = static_cast<std::uint64_t>((tiles->end - begin) >> 3) * 0xef7bdef7bdef7bdfULL;
        if (idx < n) return begin + idx * 0xf8;
    }
    ThrowAa9330(GB_GP(const char, 0x140cadce8));  // "WorldTileMap selected pointer outside owned storage"
}

// 0x14079c080: saturating float -> int32 (NaN -> INT32_MIN like cvttss2si).
std::int32_t sub_14079c080(float v) {
    if (v >= 2147483648.0f) return 0x7fffffff;
    if (-2147483648.0f >= v) return static_cast<std::int32_t>(0x80000000u);
    return Cvtt(v);
}

}  // namespace gt::world

GB_HOOK(0x140798720, gt::world::sub_140798720)
GB_HOOK(0x140798780, gt::world::sub_140798780)
GB_HOOK(0x140798810, gt::world::sub_140798810)
GB_HOOK(0x1407988a0, gt::world::sub_1407988a0)
GB_HOOK(0x1407988b0, gt::world::sub_1407988b0)
GB_HOOK(0x1407988c0, gt::world::sub_1407988c0)
GB_HOOK(0x1407989b0, gt::world::sub_1407989b0)
GB_HOOK(0x1407989c0, gt::world::sub_1407989c0)
GB_HOOK(0x1407989d0, gt::world::sub_1407989d0)
GB_HOOK(0x140798a30, gt::world::sub_140798a30)
GB_HOOK(0x140798a40, gt::world::sub_140798a40)
GB_HOOK(0x140798a50, gt::world::sub_140798a50)
GB_HOOK(0x140798ab0, gt::world::sub_140798ab0)
GB_HOOK(0x140798ac0, gt::world::sub_140798ac0)
GB_HOOK(0x140798c00, gt::world::sub_140798c00)
GB_HOOK(0x140798ca0, gt::world::sub_140798ca0)
GB_HOOK(0x140798d80, gt::world::sub_140798d80)
GB_HOOK(0x140798f10, gt::world::sub_140798f10)
GB_HOOK(0x140799010, gt::world::sub_140799010)
GB_HOOK(0x14079a5d0, gt::world::sub_14079a5d0)
GB_HOOK(0x14079add0, gt::world::sub_14079add0)
GB_HOOK(0x14079af60, gt::world::sub_14079af60)
GB_HOOK(0x14079b410, gt::world::sub_14079b410)
GB_HOOK(0x14079b5f0, gt::world::sub_14079b5f0)
GB_HOOK(0x14079b610, gt::world::sub_14079b610)
GB_HOOK(0x14079b660, gt::world::sub_14079b660)
GB_HOOK(0x14079be10, gt::world::sub_14079be10)
GB_HOOK(0x14079bea0, gt::world::sub_14079bea0)
GB_HOOK(0x14079bf10, gt::world::sub_14079bf10)
GB_HOOK(0x14079bf70, gt::world::sub_14079bf70)
GB_HOOK(0x14079bfb0, gt::world::sub_14079bfb0)
GB_HOOK(0x14079c080, gt::world::sub_14079c080)
