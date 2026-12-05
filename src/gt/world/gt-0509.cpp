// gt-0509 (batch index 508): world / tiles / rendering helpers - background
// objects (names "Background_*"), a 0x250-byte element vector (copy/push_back),
// fade-out drawing passes and small destructors.
//
// Pre-conversion pass: the small and medium functions are translated here;
// the large/JUMPOUT-heavy ones are listed as skipped (deferred) in the manifest.
//
// Recurring shapes (observed, not named by RTTI):
//   * renderer object at +0x08 with vtable slots
//       +0x80 void (self, Rect4f* rect, uint32 color)   - fill rect
//       +0x90 Rect4f* (Rect4f* out, self)                 - struct return (hidden ptr in rcx)
//       +0x98 int32 (self)
//       +0xa8 uint64 (self)                               - two packed int32
//   * std::function objects: functor at +0, manager at +0x10, invoker at +0x18.
//   * libstdc++ _Sp_counted_base: use count (int32) at +8, weak count at +0xc,
//     vtable slot +0x10 _M_dispose, +0x18 _M_destroy; sub_140077ce0 is the
//     out-of-line _M_release_last_use path.
// Constants read from the original image: 0x140cc9300 = 0.1f, 0x140cc9140 = 255.0f,
// 0x140cc9144 = 2147483648.0f, 0x140cc9148 = -2147483648.0f, 0x140cc914c = -1000.0f,
// 0x140cc91e0 = 1.25f, 0x140cc91e4 = 0.0009765625f, 0x140cc91f0 = {32.0f, 32.0f}.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {
struct Rect4f {
    float v[4];
};
}  // namespace gt::world

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void sub_140077ce0(void* ctrl);  // _Sp_counted_base::_M_release_last_use
void sub_140809320(void* self);
void sub_140809420(void* self);
std::uint64_t sub_140890460(void* a1, std::uint32_t a2, std::uint32_t a3, std::uint32_t a4,
                            std::uint32_t a5, std::uint32_t a6, std::uint32_t a7, std::uint64_t a8);
void sub_140892030(void* self);
std::uint64_t sub_140893410(void* vec, const void* value);
void sub_140895030(void* elem, void* renderer, void* arg);
std::uint64_t sub_1405c4590(std::uint32_t a1, std::uint32_t a2, float a3);
void sub_1408cb820(void* self, std::uint32_t v);
void sub_1408d4900(void* self);
}

namespace gt::world {

namespace {

using Fn0 = void (*)(void*);
using FnSz = void (*)(void*, std::uint64_t*);
using FnIIF = void (*)(void*, std::uint32_t*, std::uint32_t*, float*);

inline void SpAddRefCopy(char* ctrl) {
    // lock xadd [ctrl+8], 1 ; overflow of the use count traps (ud2)
    if (__atomic_fetch_add(reinterpret_cast<std::int32_t*>(ctrl + 8), 1, __ATOMIC_ACQ_REL) ==
        0x7fffffff)
        __builtin_trap();
}

inline void SpRelease(char* ctrl) {
    if (__atomic_load_n(reinterpret_cast<std::uint64_t*>(ctrl + 8), __ATOMIC_RELAXED) ==
        0x100000001ull) {
        GB_FIELD(std::uint64_t, ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(ctrl + 8), 1,
                                  __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

// Saturating float -> int32 conversion minus 0x100 (as emitted by the original).
inline std::uint32_t AlphaColor(float v) {
    if (v != v) return 0xffffff00u;
    if (v >= 2147483648.0f) return 0x7ffffeffu;
    if (-2147483648.0f >= v) return 0x7fffff00u;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(v) - 0x100);
}

// Shared fade step of 0x140892380 / 0x140895a50 (after the 0.1 check).
inline void FadeStep(char* self) {
    float v = GB_FIELD(float, self, 0x18) * 255.0f;
    if (v != v) return;
    if (!(v >= 2147483648.0f)) {
        if (-2147483648.0f >= v) return;
        if (static_cast<std::int32_t>(v) <= 0) return;
    }
    Rect4f t2;
    void* r = GB_FIELD(void*, self, 8);
    GB_VCALL(void(Rect4f*, void*), r, 0x90)(&t2, r);
    float v2 = 255.0f * GB_FIELD(float, self, 0x18);
    r = GB_FIELD(void*, self, 8);
    Rect4f t3 = t2;
    auto fill = GB_VCALL(void(void*, Rect4f*, std::uint32_t), r, 0x80);
    fill(r, &t3, AlphaColor(v2));
    r = GB_FIELD(void*, self, 8);
    std::int32_t n = GB_VCALL(std::int32_t(void*), r, 0x98)(r);
    GB_FIELD(float, self, 0x18) = static_cast<float>(n) / -1000.0f + GB_FIELD(float, self, 0x18);
}

// Element copy used by 0x1408928c0 / 0x1408937c0 (element size 0x250).
inline std::uint64_t CopyElem250(char* d, const char* s) {
    GB_FIELD(std::uint64_t, d, 0x248) = GB_FIELD(std::uint64_t, s, 0x248);
    char* r = static_cast<char*>(std::memcpy(d, s, 0x13c));
    for (int off = 0x140; off <= 0x220; off += 0x10) std::memcpy(r + off, s + off, 16);
    std::memcpy(r + 0x229, s + 0x229, 16);
    GB_FIELD(std::uint64_t, r, 0x23c) = GB_FIELD(std::uint64_t, s, 0x23c);
    std::uint8_t b = GB_FIELD(std::uint8_t, s, 0x244);
    GB_FIELD(std::uint8_t, r, 0x244) = b;
    return b;
}

}  // namespace

// Thin adapter: dereferences its pointer arguments and tail-calls 0x140890460.
std::uint64_t sub_140891c10(std::uint64_t* a1, void* a2, std::uint32_t* a3, std::uint32_t* a4,
                            std::uint32_t* a5, std::uint32_t* a6, std::uint32_t* a7,
                            std::uint32_t* a8) {
    return sub_140890460(a2, *a3, *a4, *a5, *a6, *a7, *a8, *a1);
}

// Releases a vector buffer (with an optional deallocation callback) while a
// shared_ptr copy of the owner at +0x188 is held.
void sub_140892030(void** self) {
    char* rbx = static_cast<char*>(self[0]);
    char* buf = GB_FIELD(char*, rbx, 0x198);
    std::uint64_t cap =
        static_cast<std::uint64_t>(GB_FIELD(char*, rbx, 0x1a8) - buf);
    std::uint64_t sp_ptr;
    char* ctrl;
    char* cb = static_cast<char*>(self[1]);
    if (cap != 0 && GB_FIELD(void*, cb, 0x98) != nullptr) {
        GB_FIELD(Fn0, cb, 0xa0)(cb + 0x88);
        rbx = static_cast<char*>(self[0]);
        sp_ptr = GB_FIELD(std::uint64_t, rbx, 0x188);
        ctrl = GB_FIELD(char*, rbx, 0x190);
        if (ctrl != nullptr) {
            SpAddRefCopy(ctrl);
            rbx = static_cast<char*>(self[0]);
        }
        buf = GB_FIELD(char*, rbx, 0x198);
        cap = static_cast<std::uint64_t>(GB_FIELD(char*, rbx, 0x1a8) - buf);
    } else {
        sp_ptr = GB_FIELD(std::uint64_t, rbx, 0x188);
        ctrl = GB_FIELD(char*, rbx, 0x190);
        if (ctrl != nullptr) {
            SpAddRefCopy(ctrl);
            rbx = static_cast<char*>(self[0]);
            buf = GB_FIELD(char*, rbx, 0x198);
            cap = static_cast<std::uint64_t>(GB_FIELD(char*, rbx, 0x1a8) - buf);
        }
    }
    if (buf != nullptr) {
        char* owner = GB_FIELD(char*, rbx, 0x188);
        if (GB_FIELD(void*, owner, 0x38) != nullptr) {
            std::uint64_t n = cap;
            GB_FIELD(FnSz, owner, 0x40)(owner + 0x28, &n);
        }
        sub_140af1ff0(buf, cap);
    }
    char* old = GB_FIELD(char*, rbx, 0x190);
    if (old != nullptr) SpRelease(old);
    char* o = static_cast<char*>(self[0]);
    GB_FIELD(std::uint64_t, o, 0x188) = sp_ptr;
    GB_FIELD(char*, o, 0x190) = ctrl;
    if (ctrl == nullptr) {
        GB_FIELD(std::uint64_t, o, 0x1a8) = 0;
        GB_FIELD(std::uint64_t, o, 0x198) = 0;
        GB_FIELD(std::uint64_t, o, 0x1a0) = 0;
        return;
    }
    SpAddRefCopy(ctrl);
    GB_FIELD(std::uint64_t, o, 0x1a8) = 0;
    GB_FIELD(std::uint64_t, o, 0x198) = 0;
    GB_FIELD(std::uint64_t, o, 0x1a0) = 0;
    SpRelease(ctrl);
}

// Destructor body: owned objects at +0x20/+0x18/+0x10/+0x08 deleted through
// their vtable slot +8; +0x08 is devirtualised for sub_140809420.
void sub_140892270(char* self) {
    GB_FIELD(std::uint32_t, GB_FIELD(char*, self, 0), 0) = 0x51c218;
    if (GB_FIELD(std::uint8_t, self, 0x38) != 0) ::sub_140892030(self + 0x28);
    void* p = GB_FIELD(void*, self, 0x20);
    if (p != nullptr) GB_VCALL(void(void*), p, 8)(p);
    p = GB_FIELD(void*, self, 0x18);
    if (p != nullptr) GB_VCALL(void(void*), p, 8)(p);
    p = GB_FIELD(void*, self, 0x10);
    if (p != nullptr) GB_VCALL(void(void*), p, 8)(p);
    p = GB_FIELD(void*, self, 0x08);
    if (p != nullptr) {
        auto fn = GB_VCALL(void(void*), p, 8);
        if (fn == &sub_140809420) {
            sub_140809320(p);
            sub_140af1ff0(p, 0x48);
        } else {
            fn(p);
        }
    }
}

// Invokes the std::function<void(int&,int&,float&)>-like callback at +0xf0
// (if set) and forwards to sub_1405c4590.
std::uint64_t sub_140892310(std::uint32_t a1, std::uint32_t a2, float a3, char* self) {
    if (GB_FIELD(void*, self, 0x100) != nullptr) {
        std::uint32_t x = a1;
        std::uint32_t y = a2;
        float f = a3;
        GB_FIELD(FnIIF, self, 0x108)(
            self + 0xf0, &x, &y, &f);
    }
    return sub_1405c4590(a1, a2, a3);
}

// Draw pass: fill rect with 0xf2d760ff, then fade overlay while +0x18 > 0.
void sub_140892380(char* self, void* /*a2*/, float a3) {
    Rect4f t1;
    void* r = GB_FIELD(void*, self, 8);
    GB_VCALL(void(Rect4f*, void*), r, 0x90)(&t1, r);
    r = GB_FIELD(void*, self, 8);
    GB_VCALL(void(void*, Rect4f*, std::uint32_t), r, 0x80)(r, &t1, 0xf2d760ffu);
    if (0.1f >= a3) return;
    FadeStep(self);
}

const char* sub_1408924c0() { return GB_GP(const char, 0x140cc8700); }  // "Background_Autumn"

// Placement-initialises a 0x248(+8)-byte background state.
std::uint64_t sub_1408924d0(void* mem) {
    char* p = static_cast<char*>(std::memset(mem, 0, 0x248));
    GB_FIELD(std::uint64_t, p, 0x248) = 0;
    GB_FIELD(std::uint8_t, p, 0x244) = 1;
    GB_FIELD(std::uint64_t, p, 0x180) = 0x100000001ull;
    GB_FIELD(std::uint32_t, p, 0x1ac) = 1;
    GB_FIELD(std::uint64_t, p, 0x224) = 0x1ffffffffull;
    for (int i = 0; i < 16; ++i) GB_FIELD(float, p, 0xac + 4 * i) = 1.0f;
    return 0x1ffffffffull;
}

const char* sub_140892560() { return GB_GP(const char, 0x140cc8712); }  // "Background_BalloonWarz"
const char* sub_140892570() { return GB_GP(const char, 0x140cc8729); }  // "Background_Blank"
// 0x140892580: single `ret` (nullsub), not hooked: only 2 bytes before the next function.
void nullsub_140892580() {}
const char* sub_140892590() { return GB_GP(const char, 0x140cc873a); }  // "Background_City"

// Destructor body (vptr 0x140cc9130): optional release call through +0x18.
void sub_1408925a0(char* self) {
    GB_FIELD(void*, self, 0) = GB_GP(char, 0x140cc9130);
    if (GB_FIELD(std::uint8_t, self, 0x30) != 0) {
        void* o = GB_FIELD(void*, self, 0x18);
        GB_VCALL(void(void*, void*, std::uint32_t), o, 0x38)(o, GB_FIELD(void*, self, 0x20),
                                                              GB_FIELD(std::uint8_t, self, 0x28));
    }
}

const char* sub_1408925e0() { return GB_GP(const char, 0x140cc874a); }  // "Background_Customizable"

// Copy of a 0x250-byte element.
std::uint64_t sub_1408928c0(char* d, const char* s) { return CopyElem250(d, s); }

// Deleting destructor (vptr from .refptr 0x140d08010 + 0x10), size 0x40.
void sub_140893120(char* self) {
    GB_FIELD(char*, self, 0) = GB_G(char*, 0x140d08010) + 0x10;
    void* o = GB_FIELD(void*, self, 8);
    GB_VCALL(void(void*, std::uint32_t), o, 0x28)(o, GB_FIELD(std::uint32_t, self, 0x10));
    sub_140af1ff0(self, 0x40);
}

// Deleting destructor of the 0x140cc9130 object, size 0x38.
void sub_1408933c0(char* self) {
    GB_FIELD(void*, self, 0) = GB_GP(char, 0x140cc9130);
    if (GB_FIELD(std::uint8_t, self, 0x30) != 0) {
        void* o = GB_FIELD(void*, self, 0x18);
        GB_VCALL(void(void*, void*, std::uint32_t), o, 0x38)(o, GB_FIELD(void*, self, 0x20),
                                                              GB_FIELD(std::uint8_t, self, 0x28));
    }
    sub_140af1ff0(self, 0x38);
}

// std::vector<Elem250>::push_back(const Elem250&).
std::uint64_t sub_1408937c0(char* vec, const char* value) {
    char* p = GB_FIELD(char*, vec, 8);
    if (p == GB_FIELD(char*, vec, 0x10)) return sub_140893410(vec, value);
    char* e = static_cast<char*>(std::memset(p, 0, 0x248));
    GB_FIELD(std::uint64_t, e, 0x248) = 0;
    std::uint64_t b = CopyElem250(e, value);
    GB_FIELD(char*, vec, 8) += 0x250;
    return b;
}

// Draw all elements of the vector at +0x130.
void sub_140895820(char* self, void* a2, float a3) {
    if (0.1f >= a3) return;
    char* it = GB_FIELD(char*, self, 0x130);
    char* end = GB_FIELD(char*, self, 0x138);
    while (it != end) {
        void* r = GB_FIELD(void*, self, 8);
        char* cur = it;
        it += 0x250;
        sub_140895030(cur, r, a2);
    }
}

// Draw pass: fill rect with colour +0x148, both element vectors, then fade.
void sub_140895a50(char* self, void* a2, float a3) {
    Rect4f t1;
    void* r = GB_FIELD(void*, self, 8);
    GB_VCALL(void(Rect4f*, void*), r, 0x90)(&t1, r);
    r = GB_FIELD(void*, self, 8);
    GB_VCALL(void(void*, Rect4f*, std::uint32_t), r, 0x80)(r, &t1,
                                                          GB_FIELD(std::uint32_t, self, 0x148));
    if (0.1f >= a3) return;
    char* it = GB_FIELD(char*, self, 0x100);
    char* end = GB_FIELD(char*, self, 0x108);
    while (it != end) {
        void* rr = GB_FIELD(void*, self, 8);
        char* cur = it;
        it += 0x250;
        sub_140895030(cur, rr, a2);
    }
    it = GB_FIELD(char*, self, 0x118);
    end = GB_FIELD(char*, self, 0x120);
    while (it != end) {
        void* rr = GB_FIELD(void*, self, 8);
        char* cur = it;
        it += 0x250;
        sub_140895030(cur, rr, a2);
    }
    FadeStep(self);
}

void sub_140895e80(char* self, std::uint8_t a2) {
    void* r = GB_FIELD(void*, self, 8);
    std::uint32_t mode;
    Rect4f t;
    if (a2 != 0) {
        std::uint64_t v = GB_VCALL(std::uint64_t(void*), r, 0xa8)(r);
        GB_FIELD(std::uint64_t, self, 0x2c) = 0;
        mode = 50;
        float x = static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(v))) * 32.0f;
        float y = static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(v >> 32))) * 32.0f;
        GB_FIELD(float, self, 0x34) = x;
        GB_FIELD(float, self, 0x38) = y;
    } else {
        GB_VCALL(void(Rect4f*, void*), r, 0x90)(&t, r);
        float w = t.v[3] * 1.25f;
        GB_FIELD(float, self, 0x2c) = t.v[0];
        GB_FIELD(float, self, 0x30) = t.v[1];
        GB_FIELD(float, self, 0x34) = t.v[2];
        GB_FIELD(float, self, 0x38) = w;
        mode = 20;
    }
    sub_1408cb820(GB_FIELD(void*, self, 0x60), mode);
    r = GB_FIELD(void*, self, 8);
    GB_VCALL(void(Rect4f*, void*), r, 0x90)(&t, r);
    if (GB_FIELD(std::uint8_t, self, 0x14) != 0) {
        float d = (t.v[2] - t.v[0]) * 0.0009765625f;
        GB_FIELD(float, self, 0x24) = d;
        GB_FIELD(float, self, 0x28) = d;
    }
}

void sub_140895f70(char* self) {
    char* o = GB_FIELD(char*, self, 0x60);
    if (GB_FIELD(void*, o, 0x48) != GB_FIELD(void*, o, 0x40) && GB_FIELD(std::uint32_t, o, 0x38) != 0)
        sub_1408d4900(o);
}

// Destructor body (vptr from .refptr 0x140d08010 + 0x10).
void sub_140896ce0(char* self) {
    std::uint32_t v = GB_FIELD(std::uint32_t, self, 0x10);
    GB_FIELD(char*, self, 0) = GB_G(char*, 0x140d08010) + 0x10;
    void* o = GB_FIELD(void*, self, 8);
    GB_VCALL(void(void*, std::uint32_t), o, 0x28)(o, v);
}

}  // namespace gt::world

GB_HOOK(0x140891c10, gt::world::sub_140891c10)
GB_HOOK(0x140892030, gt::world::sub_140892030)
GB_HOOK(0x140892270, gt::world::sub_140892270)
GB_HOOK(0x140892310, gt::world::sub_140892310)
GB_HOOK(0x140892380, gt::world::sub_140892380)
GB_HOOK(0x1408924c0, gt::world::sub_1408924c0)
GB_HOOK(0x1408924d0, gt::world::sub_1408924d0)
GB_HOOK(0x140892560, gt::world::sub_140892560)
GB_HOOK(0x140892570, gt::world::sub_140892570)
GB_HOOK(0x140892590, gt::world::sub_140892590)
GB_HOOK(0x1408925a0, gt::world::sub_1408925a0)
GB_HOOK(0x1408925e0, gt::world::sub_1408925e0)
GB_HOOK(0x1408928c0, gt::world::sub_1408928c0)
GB_HOOK(0x140893120, gt::world::sub_140893120)
GB_HOOK(0x1408933c0, gt::world::sub_1408933c0)
GB_HOOK(0x1408937c0, gt::world::sub_1408937c0)
GB_HOOK(0x140895820, gt::world::sub_140895820)
GB_HOOK(0x140895a50, gt::world::sub_140895a50)
GB_HOOK(0x140895e80, gt::world::sub_140895e80)
GB_HOOK(0x140895f70, gt::world::sub_140895f70)
GB_HOOK(0x140896ce0, gt::world::sub_140896ce0)
