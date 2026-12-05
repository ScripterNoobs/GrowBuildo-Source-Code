// gt-0446 (batch 445) — world / tiles / rendering.
//
// Functions around the world object's std::map<int, Entity> (header at
// self+0x148, root at self+0x150; node: left +0x10, right +0x18, int key
// +0x20, value from +0x28): packet-driven entity state setters, a tile-plane
// autotile selector, a 48-byte record vector (emplace_back +
// _M_realloc_append) and two movement-state interpolation helpers.
//
// Translated from Hex-Rays and checked against the disassembly
// (rebuild-asm/text/chunks/14074cad0.asm). Float range checks follow the
// original ucomiss/comiss branches exactly (NaN takes the "reject" path where
// the original's carry flag does). Exception paths (std::runtime_error /
// logic_error via __cxa_allocate_exception + ctor + __cxa_throw, with the
// __cxa_free_exception cleanup pad around the ctor) call the original runtime.
//
// Not converted here (see manifest): 0x1407542d0, 0x1407556e0 (std::function
// copies with many EH cleanup pads), 0x1407562e0 (4.6 KB, 15 args, lambdas)
// and 0x140757530 (2.6 KB, shared_ptr/list rebuild).
#include <cstddef>
#include <cstdint>
#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_445_types.hpp"

extern "C" {
std::uint32_t sub_14073e870(const void* p);                     // u32 field getter
void sub_14073e880(void* p, std::uint32_t v);                   // u32 field setter
std::uint32_t sub_14073e890(const void* p);                     // flags getter
std::uint32_t sub_14073eba0(const void* item, int what);
void sub_140087ce0(void* dst, const void* src);                 // vector assign
void* sub_14075f120(void* out, void* src);                      // builds a 0x58-byte state object
void* sub_140af2030(std::size_t n);                             // operator new
void sub_140af1ff0(void* p, std::size_t n);                     // operator delete(void*, size_t)
void* sub_140af2120(std::size_t n);                             // __cxa_allocate_exception
void sub_140af2410(void* e);                                    // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void (*dtor)(void*));  // __cxa_throw
void sub_140ac6080(void* e, const char* msg);                   // std::runtime_error(const char*)
void sub_140ac61e0(void* e);                                    // ~runtime_error
void sub_140aa9330(void* e, const char* msg);                   // std::logic_error-family(const char*)
void sub_140aa9490(void* e);                                    // its destructor
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);          // __throw_out_of_range_fmt
[[noreturn]] void sub_140b99cb0();                              // __throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);              // __throw_length_error
}

namespace gt::world {

namespace {

using b445::RawFunction;
using b445::Rec48;
using b445::Rec48Vec;

template <class T>
inline T Ld(const void* p) {
    T v;
    __builtin_memcpy(&v, p, sizeof(T));
    return v;
}
template <class T>
inline void St(void* p, T v) {
    __builtin_memcpy(p, &v, sizeof(T));
}
inline std::uint8_t* P(void* p, std::ptrdiff_t off) { return static_cast<std::uint8_t*>(p) + off; }
inline const std::uint8_t* P(const void* p, std::ptrdiff_t off) {
    return static_cast<const std::uint8_t*>(p) + off;
}
inline float AsF(std::uint32_t u) {
    float f;
    __builtin_memcpy(&f, &u, 4);
    return f;
}
inline std::uint32_t AsU(float f) {
    std::uint32_t u;
    __builtin_memcpy(&u, &f, 4);
    return u;
}

constexpr float kFltMax = __FLT_MAX__;  // 0x140ca4ed0

// Copy of a 0x38-byte block: all loads first, then the stores (+0, +0x30,
// +0x10, +0x20) as the original.
inline void Copy38(void* dst, const void* src) {
    std::uint64_t q[7];
    __builtin_memcpy(q, src, 0x38);
    St<std::uint64_t>(P(dst, 0x00), q[0]);
    St<std::uint64_t>(P(dst, 0x08), q[1]);
    St<std::uint64_t>(P(dst, 0x30), q[6]);
    St<std::uint64_t>(P(dst, 0x10), q[2]);
    St<std::uint64_t>(P(dst, 0x18), q[3]);
    St<std::uint64_t>(P(dst, 0x20), q[4]);
    St<std::uint64_t>(P(dst, 0x28), q[5]);
}

// std::map<int, ...>::find on the map at self+0x148 (lower_bound + key check).
inline std::uint8_t* EntityFind(void* self, int key) {
    std::uint8_t* header = P(self, 0x148);
    std::uint8_t* node = Ld<std::uint8_t*>(P(self, 0x150));
    std::uint8_t* best = header;
    while (node != nullptr) {
        if (key <= Ld<int>(node + 0x20)) {
            best = node;
            node = Ld<std::uint8_t*>(node + 0x10);
        } else {
            node = Ld<std::uint8_t*>(node + 0x18);
        }
    }
    if (best == header || key < Ld<int>(best + 0x20)) return nullptr;
    return best;
}

// Frees the exception object if the exception constructor throws (the
// original's cleanup pad around the ctor call).
struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

[[noreturn]] inline void ThrowRuntimeError(const char* msg) {
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e, true};
        sub_140ac6080(e, msg);
        g.armed = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

[[noreturn]] inline void ThrowLogicError(const char* msg) {
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e, true};
        sub_140aa9330(e, msg);
        g.armed = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), &sub_140aa9490);
}

// Float → u16 conversion with the original's rejection rules.
inline bool ToU16(float v, std::uint16_t& out) {
    if (!(__builtin_fabsf(v) <= kFltMax)) return false;  // ucomiss + jc (NaN rejects)
    if (0.0f > v) return false;
    if (v > 65535.0f) return false;
    out = static_cast<std::uint16_t>(static_cast<int>(v));
    return true;
}

// Inline SSE2 floorf sequence of the original (cvttss2si / cmpnless / sign or).
inline float FloorOrig(float v) {
    if (__builtin_fabsf(v) < 8388608.0f) {
        float t = static_cast<float>(static_cast<int>(v));
        if (!(t <= v)) t = t - 1.0f;
        std::uint32_t r = AsU(t) | (AsU(v) & 0x80000000u);
        return AsF(r);
    }
    return v;
}

}  // namespace

// 0x140753cd0: entity packet type 5 with three 3x4-float vectors → nine u16
// values at node+0x34..+0x45, value at node+0x30, flag node+0xf4.
std::int32_t sub_140753cd0(void* self, int key, const std::uint8_t* pkt) {
    std::uint8_t* node = EntityFind(self, key);
    if (node == nullptr) return 0;
    if (Ld<int>(pkt + 0xe0) != 5) return 0;
    if (Ld<int>(pkt + 0x38) != 4) return 0;
    std::uint16_t w[8];
    std::uint16_t last;
    if (!ToU16(Ld<float>(pkt + 0x60), w[0])) return 0;
    if (!ToU16(Ld<float>(pkt + 0x64), w[1])) return 0;
    if (!ToU16(Ld<float>(pkt + 0x68), w[2])) return 0;
    if (Ld<int>(pkt + 0x70) != 4) return 0;
    if (!ToU16(Ld<float>(pkt + 0x98), w[3])) return 0;
    if (!ToU16(Ld<float>(pkt + 0x9c), w[4])) return 0;
    if (!ToU16(Ld<float>(pkt + 0xa0), w[5])) return 0;
    if (Ld<int>(pkt + 0xa8) != 4) return 0;
    if (!ToU16(Ld<float>(pkt + 0xd0), w[6])) return 0;
    if (!ToU16(Ld<float>(pkt + 0xd4), w[7])) return 0;
    if (!ToU16(Ld<float>(pkt + 0xd8), last)) return 0;
    __builtin_memcpy(node + 0x34, w, 16);
    St<std::uint16_t>(node + 0x44, last);
    std::int32_t v = Ld<std::int32_t>(pkt + 0x108);
    St<std::uint8_t>(node + 0xf4, 1);
    St<std::int32_t>(node + 0x30, v);
    return 1;
}

// 0x140753fa0: entity packet type 3 → position (node+0x50) if inside the
// world (width self+0x38, height self+0x3c, 32 px tiles); clears node+0x100.
// Returns rax as the original leaves it (0 or the raw 8 position bytes).
std::uint64_t sub_140753fa0(void* self, int key, const std::uint8_t* pkt) {
    if (Ld<std::uint8_t*>(P(self, 0x150)) == nullptr) return 0;
    std::uint8_t* node = EntityFind(self, key);
    if (node == nullptr) return 0;
    if (Ld<int>(pkt + 0x38) != 3) return 0;
    float x = Ld<float>(pkt + 0x60);
    if (!(__builtin_fabsf(x) <= kFltMax)) return 0;
    float y = Ld<float>(pkt + 0x64);
    std::uint64_t raw = Ld<std::uint64_t>(pkt + 0x60);
    if (!(__builtin_fabsf(y) <= kFltMax)) return raw;
    if (0.0f > x) return raw;
    if (0.0f > y) return raw;
    if (x > static_cast<float>(Ld<std::uint32_t>(P(self, 0x38))) * 32.0f) return raw;
    if (y > static_cast<float>(Ld<std::uint32_t>(P(self, 0x3c))) * 32.0f) return raw;
    St<std::uint64_t>(node + 0x50, raw);
    St<std::uint64_t>(node + 0x100, 0);
    return raw;
}

// 0x140754090: entity packet type 5 → state node+0x310 (0..2).
std::uint64_t sub_140754090(void* self, int key, const std::uint8_t* pkt) {
    std::uint8_t* node = EntityFind(self, key);
    if (node == nullptr) return 0;
    if (Ld<int>(pkt + 0x38) != 5) return 0;
    std::uint32_t v = Ld<std::uint32_t>(pkt + 0x60);
    if (v > 2) return v;
    if (Ld<int>(node + 0x310) == 2 && v == 0) {
        St<std::int32_t>(node + 0x348, Ld<std::int32_t>(node + 0x348) + 1);
        St<std::uint8_t>(node + 0x31c, 0);
        if (Ld<std::uint8_t>(node + 0xa0) != 0)
            St<std::uint32_t>(node + 0x2f4, Ld<std::uint32_t>(node + 0x2f4) | 0x2800u);
    }
    St<std::uint32_t>(node + 0x310, v);
    return v;
}

// 0x140754140: records the floored centre of the entity rectangle at
// node+0x34c, bumps node+0x344, sets node+0x31c.
std::int32_t sub_140754140(void* self, int key) {
    std::uint8_t* node = EntityFind(self, key);
    if (node == nullptr) return 0;
    float cx = Ld<float>(node + 0x58) * 0.5f + Ld<float>(node + 0x50);
    cx = FloorOrig(cx);
    float cy = 0.5f * Ld<float>(node + 0x5c) + Ld<float>(node + 0x54);
    cy = FloorOrig(cy);
    std::uint8_t b = Ld<std::uint8_t>(node + 0xa0);
    St<std::int32_t>(node + 0x344, Ld<std::int32_t>(node + 0x344) + 1);
    St<std::uint8_t>(node + 0x31c, 1);
    St<float>(node + 0x34c, cx);
    St<float>(node + 0x350, cy);
    if (b == 0) return 1;
    int c = Ld<int>(node + 0x340);
    if (c > 0) St<int>(node + 0x340, c - 1);
    St<std::uint32_t>(node + 0x2f4, Ld<std::uint32_t>(node + 0x2f4) | 0x904u);
    return b;
}

// 0x140754c20: copies a 0x38-byte transform from the packet (key at +4) into
// node+0xbc..+0xf3 when its floats are finite.
std::uint32_t sub_140754c20(void* self, const std::uint8_t* pkt, std::uint32_t flag) {
    if (Ld<std::uint8_t*>(P(self, 0x150)) == nullptr) return 0;
    const std::uint8_t* d = Ld<const std::uint8_t*>(pkt + 0x38);
    int key = Ld<int>(d + 4);
    std::uint8_t* node = EntityFind(self, key);
    if (node == nullptr) return 0;
    if (!(__builtin_fabsf(Ld<float>(d + 0x10)) <= kFltMax)) return 0;
    if (!(__builtin_fabsf(Ld<float>(d + 0x18)) <= kFltMax)) return 0;
    if (!(__builtin_fabsf(Ld<float>(d + 0x1c)) <= kFltMax)) return 0;
    if (!(__builtin_fabsf(Ld<float>(d + 0x20)) <= kFltMax)) return 0;
    if (!(__builtin_fabsf(Ld<float>(d + 0x24)) <= kFltMax)) return 0;
    std::uint64_t q[7];
    __builtin_memcpy(q, d, 0x38);
    St<std::uint64_t>(node + 0xec, q[6]);
    __builtin_memcpy(node + 0xbc, q, 0x30);
    const std::uint8_t* d2 = Ld<const std::uint8_t*>(pkt + 0x38);
    std::int32_t v = Ld<std::int32_t>(d2 + 0x14);
    St<std::uint8_t>(node + 0xf5, 1);
    St<std::int32_t>(node + 0xb8, v);
    if (static_cast<std::uint8_t>(flag) == 0) return 1;
    std::uint8_t b = Ld<std::uint8_t>(node + 0xa0);
    if (b == 0) return flag;
    St<std::int32_t>(P(self, 0x198), static_cast<std::int32_t>(d2[3]) - 128);
    St<std::int32_t>(P(self, 0x194), static_cast<std::int32_t>(d2[2]) - 128);
    return b;
}

// 0x140754dc0 / 0x140754de0: tile index → pixel coordinate (+2 border, 32 px).
float sub_140754dc0(int v) { return static_cast<float>(v + 2) * 32.0f; }
float sub_140754de0(int v) { return static_cast<float>(v + 2) * 32.0f; }

// 0x140754e00: first entity id from the vector self+0x170 whose rectangle
// (node+0x50 pos, node+0x58 size) contains (x, y).
std::uint32_t sub_140754e00(void* self, float x, float y, int* out) {
    const int* it = Ld<const int*>(P(self, 0x170));
    const int* end = Ld<const int*>(P(self, 0x178));
    if (it == end) return 0;
    if (Ld<std::uint8_t*>(P(self, 0x150)) == nullptr) return 0;
    for (; it != end; ++it) {
        int key = *it;
        std::uint8_t* node = EntityFind(self, key);
        if (node == nullptr) continue;
        float x0 = Ld<float>(node + 0x50);
        float sx = Ld<float>(node + 0x58) + x0;
        float mnx = sx < x0 ? sx : x0;
        if (!(x >= mnx)) continue;
        float mxx = sx > x0 ? sx : x0;
        if (!(mxx >= x)) continue;
        float y0 = Ld<float>(node + 0x54);
        float sy = Ld<float>(node + 0x5c) + y0;
        float mny = sy < y0 ? sy : y0;
        if (!(y >= mny)) continue;
        float mxy = sy > y0 ? sy : y0;
        if (!(mxy >= y)) continue;
        *out = key;
        return 1;
    }
    return 0;
}

// 0x140754f10: item (id at item+0x14) classification through the Steam
// metadata owner reached via the std::function at owner+0xb0.
bool sub_140754f10(const std::uint8_t* item, std::uint8_t* owner) {
    using Getter = std::uint8_t* (*)(void*);
    auto lookup = [&](int& id_out) -> std::uint32_t {
        if (Ld<void*>(owner + 0xc0) == nullptr) sub_140b99cb0();
        std::uint8_t* r = Ld<Getter>(owner + 0xc8)(owner + 0xb0);
        std::uint8_t* meta = Ld<std::uint8_t*>(r + 8);
        if (meta == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140ca3f88));
        std::uint8_t* b = Ld<std::uint8_t*>(meta + 8);
        std::uint8_t* e = Ld<std::uint8_t*>(meta + 0x10);
        std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(e - b) >> 3) *
                          0xaf8af8af8af8af8bull;
        std::uint64_t idx = Ld<std::uint16_t>(item + 0x14);
        if (idx >= n) sub_140b99ad0(GB_GP(const char, 0x140ca3fb0), idx, n);
        id_out = static_cast<int>(idx);
        return sub_14073eba0(b + idx * 0x118, 4);
    };
    int id = 0;
    if (lookup(id) == 0x45) return true;
    if (lookup(id) == 0x46) return true;
    std::uint32_t r = lookup(id);
    std::uint16_t w = static_cast<std::uint16_t>(id);
    if (w > 0xebc) return r == 0x47;
    if (w > 0xe8b) {
        if ((0x1400000000001ull >> static_cast<unsigned>(w - 0xe8c)) & 1) return true;
        return r == 0x47;
    }
    if (w == 0xdaa || w == 0xe08 || w == 0xcd6) return true;
    return r == 0x47;
}

// 0x140755160: bounds-checked read of the u32 vector at self+0x70.
std::uint32_t sub_140755160(void* self, int idx) {
    if (idx >= 0) {
        const std::uint8_t* b = Ld<const std::uint8_t*>(P(self, 0x70));
        const std::uint8_t* e = Ld<const std::uint8_t*>(P(self, 0x78));
        std::uint64_t i = static_cast<std::uint32_t>(idx);
        if (i < static_cast<std::uint64_t>(static_cast<std::int64_t>(e - b) >> 2))
            return Ld<std::uint32_t>(b + i * 4);
    }
    ThrowLogicError(GB_GP(const char, 0x140ca4000));
}

// 0x1407551e0: tile flag query.
std::uint32_t sub_1407551e0(const std::uint8_t* t) {
    int k = Ld<int>(t + 0xc8);
    if (k == 9) return (Ld<std::uint16_t>(t + 0x1a) >> 6) & 1;
    if (k == 4) return ((Ld<std::uint8_t>(t + 0x1a) >> 6) & 1) ^ 1;
    return Ld<std::uint8_t>(t + 0xcc);
}

// 0x140755220: initialises a 0x58-byte packet object (type byte 3, self
// pointer at +0x38, empty vector at +0x40) from the avatar.
std::uint8_t* sub_140755220(std::uint8_t* d, const std::uint8_t* src, int a3, int a4, int a5) {
    St<std::uint64_t>(d + 0x00, 0);
    St<std::uint64_t>(d + 0x08, 0);
    St<std::uint64_t>(d + 0x30, 0);
    St<std::uint8_t>(d + 0x00, 3);
    St<std::uint64_t>(d + 0x10, 0);
    St<std::uint64_t>(d + 0x18, 0);
    St<std::uint64_t>(d + 0x20, 0);
    St<std::uint64_t>(d + 0x28, 0);
    St<std::uint8_t*>(d + 0x38, d);
    St<std::uint64_t>(d + 0x40, 0);
    St<std::uint64_t>(d + 0x48, 0);
    St<std::uint64_t>(d + 0x50, 0);
    St<std::uint8_t>(d + 0x0c, static_cast<std::uint8_t>(Ld<std::uint8_t>(src + 0x2c8) << 4));
    St<std::int32_t>(d + 0x14, a5);
    St<std::int32_t>(d + 0x18, Ld<std::int32_t>(src + 0x28));
    std::int32_t v = Ld<std::int32_t>(src + 0x2c);
    St<std::int32_t>(d + 0x2c, a3);
    St<std::int32_t>(d + 0x1c, v);
    St<std::int32_t>(d + 0x30, a4);
    return d;
}

// 0x140755290: std::vector<Rec48>::_M_realloc_append(const Rec48&).
void sub_140755290(Rec48Vec* v, const Rec48* x) {
    std::uint8_t* end = reinterpret_cast<std::uint8_t*>(v->end);
    std::uint8_t* beg = reinterpret_cast<std::uint8_t*>(v->begin);
    std::int64_t bytes = end - beg;
    std::uint64_t n = static_cast<std::uint64_t>(bytes >> 4) * 0xaaaaaaaaaaaaaaabull;
    constexpr std::uint64_t kMax = 0x2aaaaaaaaaaaaaaull;
    if (n == kMax) sub_140b99a30(GB_GP(const char, 0x140ca4026));
    std::uint64_t grow = n != 0 ? n : 1;
    std::uint64_t cap = grow + n;
    if (cap > kMax) cap = kMax;
    std::uint64_t cap_bytes = cap * 48;
    std::uint8_t* nb = static_cast<std::uint8_t*>(sub_140af2030(cap_bytes));
    __builtin_memcpy(nb + bytes, x, 0x30);
    std::uint8_t* new_end;
    if (beg == end) {
        new_end = nb + 0x30;
    } else {
        std::uint8_t* s = beg;
        std::uint8_t* t = nb;
        do {
            __builtin_memcpy(t, s, 0x30);
            s += 0x30;
            t += 0x30;
        } while (end != s);
        std::uint64_t k = (static_cast<std::uint64_t>((end - 0x30) - beg) >> 4) * 0x0aaaaaaaaaaaaaabull;
        k &= 0x0fffffffffffffffull;
        new_end = nb + ((k * 3 + 3) << 4) + 0x30;
    }
    if (beg != nullptr)
        sub_140af1ff0(beg, static_cast<std::size_t>(reinterpret_cast<std::uint8_t*>(v->cap) - beg));
    v->begin = reinterpret_cast<Rec48*>(nb);
    v->end = reinterpret_cast<Rec48*>(new_end);
    v->cap = reinterpret_cast<Rec48*>(nb + cap_bytes);
}

// 0x140755400: emplace_back of a Rec48 built from the arguments.
void sub_140755400(const float* x, const float* y, const float* z, Rec48Vec* vec, int a5, int a6,
                   int a7, float a8, int a9) {
    Rec48 r;
    __builtin_memset(&r, 0, sizeof r);
    r.x = *x;
    r.y = *y;
    r.a5 = a5;
    r.a6 = a6;
    r.a7 = a7;
    r.a8 = a8;
    r.nonneg_24 = static_cast<std::uint8_t>(a5 >= 0);
    r.z = *z;
    r.flag_2c = 0;
    r.a9 = a9;
    r.flag_1c = 0;
    r.one_20 = 1;
    Rec48* e = vec->end;
    if (e == vec->cap) {
        sub_140755290(vec, &r);
        return;
    }
    __builtin_memcpy(e, &r, sizeof r);
    vec->end = e + 1;
}

// 0x1407554d0: packed {remainder, quotient} of a sub-tile linear index.
std::uint64_t sub_1407554d0(std::uint32_t a1, int a2, int a3, std::uint32_t a4) {
    std::uint32_t rem = 0;
    std::uint64_t quo = 0;
    if (a4 != 0) {
        std::uint32_t lo = static_cast<std::uint32_t>(a2) + (a1 & 7u);
        std::uint32_t num = ((a1 >> 3) + static_cast<std::uint32_t>(a3)) * a4 + lo;
        rem = num % a4;
        quo = num / a4;
    }
    return (quo << 32) | rem;
}

// 0x140755500: neighbour mask (8 bytes) → autotile frame index.
std::uint32_t sub_140755500(const std::uint8_t* a) {
    std::uint8_t v1 = a[2];
    std::uint32_t v2 = a[3];
    std::uint8_t v3 = a[4];
    std::uint8_t v4 = a[5];
    std::uint32_t v5 = a[6];
    std::uint32_t result;
    if (a[0] != 0) {
        std::uint8_t v7 = a[7];
        if (v1 != 0) {
            std::uint8_t v9 = a[1];
            if (v3 != 0) {
                if (v5 != 0) {
                    std::uint32_t v12 = v7 == 0 ? 0xffffffffu : 0u;
                    if (v9 != 0) {
                        if (v2 != 0) return v4 != 0 ? (v12 & 0xeu) : (v12 & 4u) + 13;
                        std::uint32_t v13 = v12 & 7u;
                        return v4 != 0 ? v13 + 15 : v13 + 19;
                    }
                    if (v2 != 0) {
                        std::uint32_t v14 = v12 & 4u;
                        return v4 != 0 ? v14 + 16 : v14 + 21;
                    }
                    return v4 != 0 ? (v12 & 5u) + 18 : (v12 & 3u) + 24;
                }
                if (v9 != 0) return v2 == 0 ? 37 : 1;
                return 39 - v2;
            }
            std::uint32_t v10 = v9 == 0 ? 0xffffffffu : 0u;
            if (v5 != 0) return v7 != 0 ? (v10 & 0x1du) + 3 : (v10 & 2u) + 31;
            return (v10 & 0x28u) + 5;
        }
        if (v3 != 0) {
            result = 28;
            if (v5 != 0) {
                std::uint32_t v8 = v7 == 0 ? 0xffffffffu : 0u;
                return v4 != 0 ? (v8 & 0x27u) + 2 : (v8 & 2u) + 40;
            }
        } else {
            result = 29;
            if (v5 != 0) return v7 == 0 ? 43 : 7;
        }
    } else if (v1 != 0) {
        if (v3 != 0) {
            std::uint32_t v11 = v2 == 0 ? 0xffffffffu : 0u;
            if (v5 != 0) return v4 != 0 ? (v11 & 0x1fu) + 4 : (v11 & 2u) + 34;
            return (v11 & 0x28u) + 6;
        }
        return 10 - v5;
    } else if (v3 != 0) {
        result = 30;
        if (v5 != 0) return v4 == 0 ? 44 : 8;
    } else {
        return 12 - v5;
    }
    return result;
}

// 0x140755ca0: float field setter: into the raw buffer at self+0xe0 when
// present, else into the named member for the given offset.
void sub_140755ca0(std::uint8_t* self, std::uint32_t off, float val) {
    std::uint8_t* buf = Ld<std::uint8_t*>(self + 0xe0);
    if (buf != nullptr) {
        std::uint32_t u = AsU(val);
        std::uint64_t o = off;
        buf[o] = static_cast<std::uint8_t>(u);
        buf[o + 1] = static_cast<std::uint8_t>(u >> 8);
        buf[o + 3] = static_cast<std::uint8_t>(u >> 24);
        buf[o + 2] = static_cast<std::uint8_t>(u >> 16);
        return;
    }
    std::uint8_t* dst;
    if (off == 0xcc) {
        dst = self + 0x90;
    } else if (off > 0xcc) {
        if (off == 0x10c) dst = self + 0xd0;
        else if (off == 0x110) dst = self + 0xd4;
        else dst = self + 0xcc;
    } else if (off == 0xbc) {
        dst = self + 0x88;
    } else if (off > 0xbc) {
        dst = self + 0xc8;
    } else if (off == 8) {
        dst = self + 0x7c;
    } else if (off == 0xa0) {
        dst = self;
    } else {
        dst = self + 0x78;
    }
    St<float>(dst, val);
}

// 0x140755d50: builds the interpolated movement state (sret, 0x58 bytes:
// 0x38 data, self pointer +0x38, vector +0x40) between `from` (a3) and `to`
// (a4) at fraction t, or snaps to `to` and stores the BaseApp tick when the
// step is too large.
std::uint8_t* sub_140755d50(std::uint8_t* out, std::uint8_t* self, std::uint8_t* from,
                            std::uint8_t* to, float t, RawFunction* tick_fn,
                            RawFunction* pre_fn, RawFunction* axis_fn) {
    const std::uint8_t* fa = Ld<const std::uint8_t*>(from + 0x38);
    const std::uint8_t* ta = Ld<const std::uint8_t*>(to + 0x38);
    float dx = Ld<float>(fa + 0x18) - Ld<float>(ta + 0x18);
    float dy = Ld<float>(fa + 0x1c) - Ld<float>(ta + 0x1c);
    float d2;
    if (pre_fn->manager != nullptr) {
        reinterpret_cast<void (*)(void*)>(pre_fn->invoker)(pre_fn);
        d2 = dy * dy + dx * dx;
    } else {
        d2 = dy * dy + dx * dx;
    }
    St<std::uint8_t*>(out + 0x38, out);
    St<std::uint64_t>(out + 0x30, 0);
    St<std::uint64_t>(out + 0x40, 0);
    St<std::uint64_t>(out + 0x48, 0);
    St<std::uint64_t>(out + 0x50, 0);
    __builtin_memset(out, 0, 0x30);

    // Cleanup pad of the original: destroys out's vector (+0x40) on unwind.
    struct OutGuard {
        std::uint8_t* o;
        bool armed;
        ~OutGuard() {
            if (!armed) return;
            void* p = Ld<void*>(o + 0x40);
            if (p != nullptr)
                sub_140af1ff0(p, static_cast<std::size_t>(Ld<std::uint8_t*>(o + 0x50) -
                                                          static_cast<std::uint8_t*>(p)));
        }
    } guard{out, true};

    if (!(t > 1.2f) && !(__builtin_sqrtf(d2) > 100.0f)) {
        if (from != out) Copy38(out, Ld<const void*>(from + 0x38));
        std::uint8_t* r12 = Ld<std::uint8_t*>(from + 0x38);
        float x6 = AsF(sub_14073e870(r12 + 0x18));
        std::uint8_t* rbp = Ld<std::uint8_t*>(to + 0x38);
        float x2 = AsF(sub_14073e870(rbp + 0x18));
        float x7, x1;
        std::uint8_t* r8;
        if (axis_fn->manager != nullptr) {
            int k0 = 0;
            reinterpret_cast<void (*)(void*, int*)>(axis_fn->invoker)(axis_fn, &k0);
            x6 = x6 - (x6 - x2) * t;
            r12 = Ld<std::uint8_t*>(from + 0x38);
            x7 = AsF(sub_14073e870(r12 + 0x1c));
            rbp = Ld<std::uint8_t*>(to + 0x38);
            x1 = AsF(sub_14073e870(rbp + 0x1c));
            if (axis_fn->manager != nullptr) {
                int k1 = 1;
                reinterpret_cast<void (*)(void*, int*)>(axis_fn->invoker)(axis_fn, &k1);
                rbp = Ld<std::uint8_t*>(to + 0x38);
                r12 = Ld<std::uint8_t*>(from + 0x38);
                r8 = Ld<std::uint8_t*>(out + 0x38);
            } else {
                r8 = Ld<std::uint8_t*>(out + 0x38);
            }
        } else {
            x6 = x6 - t * (x6 - x2);
            x7 = AsF(sub_14073e870(r12 + 0x1c));
            x1 = AsF(sub_14073e870(rbp + 0x1c));
            r8 = out;
        }
        float y4 = x7 - (x7 - x1) * t;
        std::uint32_t esi = AsU(y4);
        std::uint32_t edi = sub_14073e870(rbp + 0x20);
        std::uint32_t r12d = sub_14073e870(r12 + 0x24);
        sub_14073e880(r8 + 0x18, AsU(x6));
        sub_14073e880(Ld<std::uint8_t*>(out + 0x38) + 0x1c, esi);
        sub_14073e880(Ld<std::uint8_t*>(out + 0x38) + 0x20, edi);
        sub_14073e880(Ld<std::uint8_t*>(out + 0x38) + 0x24, r12d);
    } else {
        if (to != self + 0x120) Copy38(Ld<void*>(self + 0x158), Ld<const void*>(to + 0x38));
        if (tick_fn->manager == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140ca4088));
        St<std::int32_t>(self + 0x1d0,
                         reinterpret_cast<std::int32_t (*)(void*)>(tick_fn->invoker)(tick_fn));
        if (to != out) Copy38(Ld<void*>(out + 0x38), Ld<const void*>(to + 0x38));
    }
    guard.armed = false;
    return out;
}

// 0x140756110: starts a movement step from state a3 at tick a4.
void sub_140756110(std::uint8_t* self, std::uint8_t* avatar, std::uint8_t* st, std::int32_t tick) {
    if (st != self + 0xc8) Copy38(Ld<void*>(self + 0x100), Ld<const void*>(st + 0x38));
    std::uint64_t b = Ld<std::uint64_t>(self + 0x108);
    if (Ld<std::uint64_t>(self + 0x110) != b) St<std::uint64_t>(self + 0x110, b);
    St<std::int32_t>(self + 0x1d0, tick);
    St<std::int32_t>(self + 0x1d4, tick);
    St<std::uint16_t>(self + 0x1d8, 1);
    if ((sub_14073e890(st) & 4) != 0) {
        Copy38(Ld<void*>(self + 0x158), Ld<const void*>(self + 0x100));
        sub_140087ce0(self + 0x160, self + 0x108);
        std::uint8_t* d = Ld<std::uint8_t*>(st + 0x38);
        St<std::uint32_t>(avatar + 0x28, sub_14073e870(d + 0x18));
        St<std::uint32_t>(avatar + 0x2c, sub_14073e870(d + 0x1c));
        return;
    }
    alignas(16) std::uint8_t tmp[0x58];
    sub_14075f120(tmp, avatar);
    const std::uint8_t* td = Ld<const std::uint8_t*>(tmp + 0x38);
    St<std::uint32_t>(Ld<std::uint8_t*>(self + 0x158) + 0x14, Ld<std::uint32_t>(td + 0x14));
    td = Ld<const std::uint8_t*>(tmp + 0x38);
    St<std::uint32_t>(Ld<std::uint8_t*>(self + 0x158) + 0x18, Ld<std::uint32_t>(td + 0x18));
    td = Ld<const std::uint8_t*>(tmp + 0x38);
    St<std::uint32_t>(Ld<std::uint8_t*>(self + 0x158) + 0x1c, Ld<std::uint32_t>(td + 0x1c));
    td = Ld<const std::uint8_t*>(tmp + 0x38);
    St<std::uint32_t>(Ld<std::uint8_t*>(self + 0x158) + 0x20, Ld<std::uint32_t>(td + 0x20));
    td = Ld<const std::uint8_t*>(tmp + 0x38);
    St<std::uint32_t>(Ld<std::uint8_t*>(self + 0x158) + 0x24, Ld<std::uint32_t>(td + 0x24));
    std::uint32_t fl = sub_14073e890(st);
    St<std::uint32_t>(Ld<std::uint8_t*>(self + 0x158) + 0xc, fl);
    std::uint32_t v = sub_14073e870(Ld<std::uint8_t*>(st + 0x38) + 0x2c);
    sub_14073e880(Ld<std::uint8_t*>(self + 0x158) + 0x2c, v);
    v = sub_14073e870(Ld<std::uint8_t*>(st + 0x38) + 0x30);
    sub_14073e880(Ld<std::uint8_t*>(self + 0x158) + 0x30, v);
    void* vp = Ld<void*>(tmp + 0x40);
    if (vp != nullptr)
        sub_140af1ff0(vp, static_cast<std::size_t>(Ld<std::uint8_t*>(tmp + 0x50) -
                                                   static_cast<std::uint8_t*>(vp)));
}

}  // namespace gt::world

GB_HOOK(0x140753cd0, gt::world::sub_140753cd0)
GB_HOOK(0x140753fa0, gt::world::sub_140753fa0)
GB_HOOK(0x140754090, gt::world::sub_140754090)
GB_HOOK(0x140754140, gt::world::sub_140754140)
GB_HOOK(0x140754c20, gt::world::sub_140754c20)
GB_HOOK(0x140754dc0, gt::world::sub_140754dc0)
GB_HOOK(0x140754de0, gt::world::sub_140754de0)
GB_HOOK(0x140754e00, gt::world::sub_140754e00)
GB_HOOK(0x140754f10, gt::world::sub_140754f10)
GB_HOOK(0x140755160, gt::world::sub_140755160)
GB_HOOK(0x1407551e0, gt::world::sub_1407551e0)
GB_HOOK(0x140755220, gt::world::sub_140755220)
GB_HOOK(0x140755290, gt::world::sub_140755290)
GB_HOOK(0x140755400, gt::world::sub_140755400)
GB_HOOK(0x1407554d0, gt::world::sub_1407554d0)
GB_HOOK(0x140755500, gt::world::sub_140755500)
GB_HOOK(0x140755ca0, gt::world::sub_140755ca0)
GB_HOOK(0x140755d50, gt::world::sub_140755d50)
GB_HOOK(0x140756110, gt::world::sub_140756110)
