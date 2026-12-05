// Batch gt-0491 (index 490): 0x140826a70 .. 0x14082f930 (world / background
// layers, tile metadata helpers, std::function trampolines).
// Translated from the assembly (rebuild-asm/text/chunks/140826a70.asm),
// cross-checked with Hex-Rays.  std::function objects are handled raw:
// +0x10 = _M_manager, +0x18 = _M_invoker (0x20 bytes each).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                      // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                  // std::__throw_out_of_range_fmt
void sub_140aa5ba0(void* exc, const char* what);                        // logic_error(const char*)
void sub_140aa5e20(void* exc);                                          // ~logic_error()
void sub_140ac6080(void* exc, const char* what);                        // runtime_error(const char*)
void sub_140ac61e0(void* exc);                                          // ~runtime_error()
void sub_140aa8fb0(void* exc, const char* what);                        // domain_error(const char*)
void sub_140aa9110(void* exc);                                          // ~domain_error()

// game code
std::uint8_t sub_14073eb40(void* rec, std::uint64_t kind);              // metadata record byte
std::uint32_t sub_14073eba0(void* rec, std::uint64_t kind);             // metadata record value
float sub_14082a070(void* self, void* fn);
void sub_14083cb00(void* node);                                         // _Rb_tree::_M_erase (subtree)
}

namespace gt::world {

namespace {

constexpr std::uint64_t kInv280Over8 = 0xaf8af8af8af8af8bull;  // (x >> 3) * k == x / 0x118

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// operator delete of a fresh allocation when construction throws.
struct NewGuard {
    void* p;
    std::uint64_t size;
    bool armed;
    ~NewGuard() {
        if (armed) sub_140af1ff0(p, size);
    }
};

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

// throw std::runtime_error(msg)   (typeinfo pointer read from 0x140d06aa0)
[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140ac6080(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// throw std::domain_error(msg)   (typeinfo pointer read from 0x140d06a40)
[[noreturn]] void ThrowDomainError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa8fb0(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a40), reinterpret_cast<void*>(&sub_140aa9110));
}

// std::function raw access
inline void RequireFn(const std::uint8_t* fn) {
    if (GB_FIELD(void* const, fn, 0x10) == nullptr) sub_140b99cb0();
}
template <class Sig>
inline Sig* FnInvoker(const std::uint8_t* fn) {
    return reinterpret_cast<Sig*>(GB_FIELD(void* const, fn, 0x18));
}

inline std::uint64_t RecordCount(const std::uint8_t* vec) {
    std::uint8_t* begin = GB_FIELD(std::uint8_t*, vec, 0x8);
    std::uint8_t* end = GB_FIELD(std::uint8_t*, vec, 0x10);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(end - begin) >> 3) * kInv280Over8;
}

// Common head of the background-layer constructors (0x140cc00d0 -> 0x140cc01a0).
inline std::uint32_t InitBackgroundLayer(std::uint8_t* o, void* iface, const char* name,
                                         std::uint64_t name_arg) {
    GB_FIELD(void*, o, 0x0) = GB_GP(void, 0x140cc00d0);
    GB_FIELD(void*, o, 0x8) = iface;
    std::uint32_t id = GB_VCALL(std::uint32_t(void*, const char*, std::uint64_t), iface, 0x10)(
        iface, name, name_arg);
    void* i2 = GB_FIELD(void*, o, 0x8);
    GB_FIELD(std::uint32_t, o, 0x10) = id;
    GB_FIELD(std::uint8_t, o, 0x14) = 0;
    std::memcpy(o + 0x18, GB_GP(const void, 0x140cc03d0), 16);
    float v28[4] = {GB_G(float, 0x140cc03e0), 0.0f, 0.0f, 0.0f};
    GB_FIELD(void*, o, 0x0) = GB_GP(void, 0x140cc01a0);
    GB_FIELD(std::uint32_t, o, 0x38) = 0;
    std::memcpy(o + 0x28, v28, 16);
    GB_VCALL(void(void*, std::uint32_t), i2, 0x20)(i2, id);
    return id;
}

inline void ZeroRange(std::uint8_t* p, std::size_t n) {
    std::memset(p, 0, n);
}

}  // namespace

// 0x1408271c0: tile-variant offset from metadata kinds 0x1c/0x4/0x28/0x6c and
// two std::function callbacks (block passed as fifth argument).
std::uint32_t TileVariantOffset_1408271c0(std::uint32_t base, std::uint8_t* tile, void* rec,
                                          std::uint64_t arg, std::uint8_t* fns) {
    std::uint32_t kind = sub_14073eba0(rec, 0x1c);
    if (kind == 0x2a) {
        return base + ((GB_FIELD(std::uint16_t, tile, 0x1a) >> 6) & 1u);
    }
    if (kind != 4 && kind != 0xa) return base;
    if (sub_14073eba0(rec, 4) == 0xb) return base;
    if (sub_14073eba0(rec, 4) == 0x27) return base;
    std::uint32_t mode = sub_14073eba0(rec, 0x28);
    std::uint32_t zero = 0;
    RequireFn(fns + 0x48);
    std::uint32_t counter = FnInvoker<std::uint32_t(void*, std::uint32_t*)>(fns + 0x48)(fns + 0x48, &zero);
    std::uint32_t divisor = sub_14073eba0(rec, 0x6c);
    if (divisor == 0) ThrowDomainError(GB_GP(const char, 0x140cbe180));
    std::uint32_t odd = (counter / divisor) & 1u;
    if (mode > 9) return base + odd;
    if ((0x398u >> mode) & 1u) {
        std::uint64_t a = arg;
        RequireFn(fns + 0x28);
        std::uint32_t r = FnInvoker<std::uint32_t(void*, std::uint64_t*)>(fns + 0x28)(fns + 0x28, &a);
        return base + (r & (0u - odd));
    }
    if (mode != 5) return base + odd;
    std::uint64_t a = arg;
    RequireFn(fns + 0x28);
    std::uint32_t r = FnInvoker<std::uint32_t(void*, std::uint64_t*)>(fns + 0x28)(fns + 0x28, &a);
    return base + (r & (0u - odd)) * 2u;
}

// 0x140827390: three chained std::function calls of the sound-background clock owner.
std::uint64_t SoundBackgroundClockTick_140827390(std::uint8_t** self) {
    std::uint8_t* fn = GB_FIELD(std::uint8_t*, *self, 0x88);
    if (fn == nullptr) ThrowLogicError(GB_GP(const char, 0x140cbdf20));
    RequireFn(fn);
    FnInvoker<void(void*)>(fn)(fn);
    fn = GB_FIELD(std::uint8_t*, *self, 0x88);
    RequireFn(fn + 0x20);
    std::uint32_t v = FnInvoker<std::uint32_t(void*)>(fn + 0x20)(fn + 0x20);
    fn = GB_FIELD(std::uint8_t*, *self, 0x88);
    RequireFn(fn + 0x40);
    return FnInvoker<std::uint64_t(void*, std::uint32_t*)>(fn + 0x40)(fn + 0x40, &v);
}

// 0x140827450: non-null check of the punch-button owner.
void* RequirePunchButtonOwner_140827450(void* owner) {
    if (owner != nullptr) return owner;
    ThrowRuntimeError(GB_GP(const char, 0x140cbe1a8));
}

// 0x1408274b0: fn[1](fn[0]()) on two adjacent std::function objects.
std::uint64_t ChainFunctions_1408274b0(std::uint8_t* fn) {
    RequireFn(fn);
    std::uint64_t v = FnInvoker<std::uint64_t(void*)>(fn)(fn);
    RequireFn(fn + 0x20);
    return FnInvoker<std::uint64_t(void*, std::uint64_t*)>(fn + 0x20)(fn + 0x20, &v);
}

// 0x1408274f0: draw callback with the owner's position (self[1]+4/+8).
std::uint64_t DrawWithOwnerPos_1408274f0(std::uint8_t** self, std::uint32_t id, float a3, float a4) {
    std::uint8_t* fns = self[0];
    RequireFn(fns + 0x48);
    void* res = FnInvoker<void*(void*)>(fns + 0x48)(fns + 0x48);
    std::uint32_t v44 = id;
    std::uint32_t v40 = 0;
    float v4c = a3;
    float v48 = a4;
    std::uint8_t* pos = self[1];
    float v54 = GB_FIELD(float, pos, 0x4);
    float v50 = GB_FIELD(float, pos, 0x8);
    void* v58 = res;
    fns = self[0];
    RequireFn(fns + 0xc8);
    return FnInvoker<std::uint64_t(void*, void**, float*, float*, float*, float*, std::uint32_t*,
                                   std::uint32_t*)>(fns + 0xc8)(fns + 0xc8, &v58, &v54, &v50, &v4c,
                                                                &v48, &v44, &v40);
}

namespace {
struct SpriteParams75d0 {
    std::uint32_t index;      // +0x00
    std::uint32_t arg2;       // +0x04
    std::uint64_t kind;       // +0x08  0xffffffff00000002
    std::uint32_t layer;      // +0x10
    float rect[4];            // +0x14  a4.x a4.y a3.x a3.y
    std::uint32_t v24;        // +0x24  0x3dcccccd
    std::uint32_t v28;        // +0x28
    std::uint32_t v2c;        // +0x2c
    float alpha;              // +0x30
    std::uint32_t v34;        // +0x34  0x3f800000
    std::uint32_t v38;        // +0x38  0x40a00000
    std::uint16_t v3c;        // +0x3c
};
static_assert(offsetof(SpriteParams75d0, rect) == 0x14);
static_assert(offsetof(SpriteParams75d0, alpha) == 0x30);
static_assert(offsetof(SpriteParams75d0, v3c) == 0x3c);
}  // namespace

// 0x1408275d0: queue a sprite for metadata record `index` (0x118-byte records).
std::uint64_t QueueRecordSprite_1408275d0(std::uint32_t index, std::uint32_t arg2, const float* a3,
                                          const float* a4, std::uint8_t* fns) {
    RequireFn(fns);
    std::uint32_t layer = FnInvoker<std::uint32_t(void*)>(fns)(fns);
    float a3x = a3[0];
    float a3y = a3[1];
    RequireFn(fns + 0x20);
    std::uint8_t* vec = FnInvoker<std::uint8_t*(void*)>(fns + 0x20)(fns + 0x20);
    std::uint8_t* begin = GB_FIELD(std::uint8_t*, vec, 0x8);
    float a4x = a4[0];
    float a4y = a4[1];
    std::uint64_t count = RecordCount(vec);
    std::uint64_t idx = index;
    if (idx >= count) {
        sub_140b99ad0(GB_GP(const char, 0x140cbdfe0), idx, count);
    }
    layer += 0x9c4;
    float alpha = sub_14073eba0(begin + idx * 0x118, 4) == 0x13 ? GB_G(float, 0x140cbf018)
                                                                : GB_G(float, 0x140cbf01c);
    SpriteParams75d0 p;
    p.index = index;
    p.arg2 = arg2;
    p.kind = 0xffffffff00000002ull;
    p.layer = layer;
    p.rect[0] = a4x;
    p.rect[1] = a4y;
    p.rect[2] = a3x;
    p.rect[3] = a3y;
    p.v24 = 0x3dcccccd;
    p.v28 = 0;
    p.v2c = 0;
    p.alpha = alpha;
    p.v34 = 0x3f800000;
    p.v38 = 0x40a00000;
    p.v3c = 0;
    RequireFn(fns + 0x40);
    return FnInvoker<std::uint64_t(void*, SpriteParams75d0*)>(fns + 0x40)(fns + 0x40, &p);
}

// 0x140828520: map a tile id through the variant range table at 0x140cbed40
// (22 entries {base, count, value, ptr}) when metadata kind 0x37 has bit 3.
std::uint32_t MapTileVariant_140828520(std::uint8_t* vec, std::uint32_t id) {
    if (id == 0xffffffffu) return id;
    std::uint8_t* begin = GB_FIELD(std::uint8_t*, vec, 0x8);
    std::uint64_t count = RecordCount(vec);
    if (!(static_cast<std::uint64_t>(id) < count)) return id;
    std::uint8_t flags = sub_14073eb40(begin + static_cast<std::uint64_t>(id) * 0x118, 0x37);
    if ((flags & 8) == 0) return id;
    const std::uint8_t* entry = GB_GP(const std::uint8_t, 0x140cbed40);
    const std::uint8_t* end = entry + 0x210;
    for (;;) {
        if (id - GB_FIELD(const std::uint32_t, entry, 0x0) < GB_FIELD(const std::uint32_t, entry, 0x4)) {
            return GB_FIELD(const std::uint32_t, entry, 0x8) + (id & 1u);
        }
        entry += 0x18;
        if (end == entry) return id;
    }
}

// 0x1408289c0: &records[index] or throw logic_error.
std::uint8_t* TreeMetadataAt_1408289c0(std::uint8_t* vec, std::int32_t index) {
    if (index >= 0) {
        std::uint8_t* begin = GB_FIELD(std::uint8_t*, vec, 0x8);
        std::uint64_t idx = static_cast<std::uint32_t>(index);
        if (idx < RecordCount(vec)) {
            std::uint8_t* rec = begin + idx * 0x118;
            if (rec != nullptr) return rec;
        }
    }
    ThrowLogicError(GB_GP(const char, 0x140cbe230));
}

// 0x14082a220: tree fruit fade step; tail-calls 0x14082a070 while active.
float TreeFruitFade_14082a220(std::uint8_t* self, void* a2, std::uint8_t* fn) {
    if (GB_FIELD(std::uint8_t, self, 0xc0) != 0) {
        std::uint32_t cur = GB_FIELD(std::uint32_t, self, 0xdc);
        RequireFn(fn);
        std::uint32_t limit = FnInvoker<std::uint32_t(void*)>(fn)(fn);
        if (!(cur < limit)) return sub_14082a070(self, a2);
        GB_FIELD(std::uint8_t, self, 0xc0) = 0;
        GB_FIELD(std::uint32_t, self, 0xdc) = 0;
    }
    return GB_G(float, 0x140cbf018);
}

// 0x14082ae00: tree fruit camera via the std::function at +0xe0.
void* TreeFruitCamera_14082ae00(std::uint8_t* self) {
    RequireFn(self + 0xe0);
    void* cam = FnInvoker<void*(void*)>(self + 0xe0)(self + 0xe0);
    if (cam != nullptr) return cam;
    ThrowLogicError(GB_GP(const char, 0x140cbe348));
}

// 0x14082b4d0: fn(arg) or throw logic_error.
void* ActivationFreshLocal_14082b4d0(void* arg, std::uint8_t* fn) {
    RequireFn(fn);
    void* r = FnInvoker<void*(void*, void*)>(fn)(fn, arg);
    if (r != nullptr) return r;
    ThrowLogicError(GB_GP(const char, 0x140cbe380));
}

// 0x14082e310: set both scale components (+0x24/+0x28) when either differs.
void SetUniformScale_14082e310(std::uint8_t* self, const float* value) {
    float x = *value;
    if (x == GB_FIELD(float, self, 0x24) && x == GB_FIELD(float, self, 0x28)) return;
    GB_FIELD(float, self, 0x24) = x;
    GB_FIELD(float, self, 0x28) = x;
}

// 0x14082e330: background fade-out step (alpha at +0x18, renderer at +0x8).
void BackgroundFadeStep_14082e330(std::uint8_t* self) {
    float v = GB_G(float, 0x140cc03c0) * GB_FIELD(float, self, 0x18);
    if (__builtin_isnan(v)) return;
    if (!(v >= GB_G(float, 0x140cc03c4))) {
        if (GB_G(float, 0x140cc03c8) >= v) return;
        if (static_cast<std::int32_t>(v) <= 0) return;
    }
    void* r = GB_FIELD(void*, self, 0x8);
    alignas(16) std::uint8_t tmp[16];
    GB_VCALL(void*(void*, void*), r, 0x90)(tmp, r);
    float w = GB_G(float, 0x140cc03c0) * GB_FIELD(float, self, 0x18);
    r = GB_FIELD(void*, self, 0x8);
    std::uint32_t a;
    if (__builtin_isnan(w)) {
        a = 0xffffff00u;
    } else if (w >= GB_G(float, 0x140cc03c4)) {
        a = 0x7ffffeffu;
    } else if (GB_G(float, 0x140cc03c8) >= w) {
        a = 0x7fffff00u;
    } else {
        a = static_cast<std::uint32_t>(static_cast<std::int32_t>(w)) - 0x100u;
    }
    GB_VCALL(void(void*, void*, std::uint32_t), r, 0x80)(r, tmp, a);
    r = GB_FIELD(void*, self, 0x8);
    float old = GB_FIELD(float, self, 0x18);
    std::int32_t dt = GB_VCALL(std::int32_t(void*), r, 0x98)(r);
    GB_FIELD(float, self, 0x18) = static_cast<float>(dt) / GB_G(float, 0x140cc03cc) + old;
}

// 0x14082e420: background layer base destructor (release texture id at +0x10).
std::uint64_t BackgroundLayerDtor_14082e420(std::uint8_t* self) {
    std::uint32_t id = GB_FIELD(std::uint32_t, self, 0x10);
    GB_FIELD(void*, self, 0x0) = GB_GP(void, 0x140cc01a0);
    void* iface = GB_FIELD(void*, self, 0x8);
    return GB_VCALL(std::uint64_t(void*, std::uint32_t), iface, 0x28)(iface, id);
}

// 0x14082e450: deleting destructor (0x50 bytes).
void BackgroundLayerDeletingDtor_14082e450(std::uint8_t* self) {
    GB_FIELD(void*, self, 0x0) = GB_GP(void, 0x140cc01a0);
    void* iface = GB_FIELD(void*, self, 0x8);
    GB_VCALL(void(void*, std::uint32_t), iface, 0x28)(iface, GB_FIELD(std::uint32_t, self, 0x10));
    sub_140af1ff0(self, 0x50);
}

// 0x14082e490: make "Background_Autumn" layer (0x2a0 bytes, vtable 0x140cc0148).
void** MakeBackgroundAutumn_14082e490(void** out, void* iface) {
    std::uint8_t* o = static_cast<std::uint8_t*>(sub_140af2030(0x2a0));
    NewGuard guard{o, 0x2a0, true};
    InitBackgroundLayer(o, iface, GB_GP(const char, 0x140cbf060), 0x218);
    guard.armed = false;
    ZeroRange(o + 0x40, 0xc0);
    *out = o;
    GB_FIELD(void*, o, 0x0) = GB_GP(void, 0x140cc0148);
    GB_FIELD(std::uint64_t, o, 0x140) = 0;
    GB_FIELD(std::uint32_t, o, 0x148) = 0xffffffffu;
    ZeroRange(o + 0x100, 0x40);
    ZeroRange(o + 0x150, 0x140);
    std::memcpy(o + 0x290, GB_GP(const void, 0x140cc03f0), 16);
    return out;
}

// 0x14082e650: make "Background_BalloonWarz" layer (0x180 bytes, vtable 0x140cc0078).
void** MakeBackgroundBalloonWarz_14082e650(void** out, void* iface) {
    std::uint8_t* o = static_cast<std::uint8_t*>(sub_140af2030(0x180));
    NewGuard guard{o, 0x180, true};
    InitBackgroundLayer(o, iface, GB_GP(const char, 0x140cbf072), 0xf8);
    guard.armed = false;
    ZeroRange(o + 0x40, 0xc0);
    *out = o;
    GB_FIELD(void*, o, 0x0) = GB_GP(void, 0x140cc0078);
    GB_FIELD(std::uint64_t, o, 0x140) = 0;
    GB_FIELD(std::uint32_t, o, 0x148) = 0xffffffffu;
    ZeroRange(o + 0x100, 0x40);
    ZeroRange(o + 0x150, 0x30);
    return out;
}

// 0x14082e790: make "Background_Blank" layer (0x40 bytes, vtable 0x140cc0028).
void** MakeBackgroundBlank_14082e790(void** out, void* iface) {
    std::uint8_t* o = static_cast<std::uint8_t*>(sub_140af2030(0x40));
    NewGuard guard{o, 0x40, true};
    InitBackgroundLayer(o, iface, GB_GP(const char, 0x140cbf089), 0x70);
    guard.armed = false;
    GB_FIELD(std::uint32_t, o, 0x18) = 0x3f800000u;
    GB_FIELD(void*, o, 0x0) = GB_GP(void, 0x140cc0028);
    *out = o;
    return out;
}

// 0x14082e850: make "Background_Blocks" layer (0x50 bytes, vtable 0x140cbffd8).
void** MakeBackgroundBlocks_14082e850(void** out, void* iface) {
    std::uint8_t* o = static_cast<std::uint8_t*>(sub_140af2030(0x50));
    NewGuard guard{o, 0x50, true};
    InitBackgroundLayer(o, iface, GB_GP(const char, 0x140cbf09a), 0x80);
    guard.armed = false;
    GB_FIELD(std::uint64_t, o, 0x44) = 0;
    GB_FIELD(void*, o, 0x0) = GB_GP(void, 0x140cbffd8);
    GB_FIELD(std::uint64_t, o, 0x3c) = 0x3f8000000000000eull;
    GB_FIELD(std::uint64_t, o, 0x24) = 0x3f8000003f800000ull;
    GB_FIELD(std::uint8_t, o, 0x14) = 1;
    GB_FIELD(std::uint32_t, o, 0x18) = 0x3f800000u;
    *out = o;
    return out;
}

// 0x14082e930: make "Background_Customizable" layer (0x180 bytes, vtable 0x140cc00f0).
void** MakeBackgroundCustomizable_14082e930(void** out, void* iface) {
    std::uint8_t* o = static_cast<std::uint8_t*>(sub_140af2030(0x180));
    NewGuard guard{o, 0x180, true};
    InitBackgroundLayer(o, iface, GB_GP(const char, 0x140cbf0ac), 0xf8);
    guard.armed = false;
    GB_FIELD(void*, o, 0x0) = GB_GP(void, 0x140cc00f0);
    ZeroRange(o + 0x40, 0xc0);
    *out = o;
    GB_FIELD(std::uint64_t, o, 0x140) = 0;
    GB_FIELD(std::uint32_t, o, 0x148) = 0xffffffffu;
    ZeroRange(o + 0x100, 0x40);
    ZeroRange(o + 0x150, 0x30);
    return out;
}

// 0x14082ea70: destroy the global map<std::string, std::function<...>> rooted at
// 0x140df1130 (node 0x60 bytes: key string +0x20, std::function +0x40).
void DestroyGlobalFunctionMap_14082ea70() {
    std::uint8_t* node = GB_G(std::uint8_t*, 0x140df1130);
    while (node != nullptr) {
        sub_14083cb00(GB_FIELD(void*, node, 0x18));
        using Manager = void (*)(void*, void*, std::int32_t);
        Manager manager = GB_FIELD(Manager, node, 0x50);
        std::uint8_t* next = GB_FIELD(std::uint8_t*, node, 0x10);
        if (manager != nullptr) manager(node + 0x40, node + 0x40, 3);
        char* str = GB_FIELD(char*, node, 0x20);
        if (str != reinterpret_cast<char*>(node + 0x30)) {
            sub_140af1ff0(str, GB_FIELD(std::uint64_t, node, 0x30) + 1);
        }
        sub_140af1ff0(node, 0x60);
        node = next;
    }
}

}  // namespace gt::world

GB_HOOK(0x1408271c0, gt::world::TileVariantOffset_1408271c0)
GB_HOOK(0x140827390, gt::world::SoundBackgroundClockTick_140827390)
GB_HOOK(0x140827450, gt::world::RequirePunchButtonOwner_140827450)
GB_HOOK(0x1408274b0, gt::world::ChainFunctions_1408274b0)
GB_HOOK(0x1408274f0, gt::world::DrawWithOwnerPos_1408274f0)
GB_HOOK(0x1408275d0, gt::world::QueueRecordSprite_1408275d0)
GB_HOOK(0x140828520, gt::world::MapTileVariant_140828520)
GB_HOOK(0x1408289c0, gt::world::TreeMetadataAt_1408289c0)
GB_HOOK(0x14082a220, gt::world::TreeFruitFade_14082a220)
GB_HOOK(0x14082ae00, gt::world::TreeFruitCamera_14082ae00)
GB_HOOK(0x14082b4d0, gt::world::ActivationFreshLocal_14082b4d0)
GB_HOOK(0x14082e310, gt::world::SetUniformScale_14082e310)
GB_HOOK(0x14082e330, gt::world::BackgroundFadeStep_14082e330)
GB_HOOK(0x14082e420, gt::world::BackgroundLayerDtor_14082e420)
GB_HOOK(0x14082e450, gt::world::BackgroundLayerDeletingDtor_14082e450)
GB_HOOK(0x14082e490, gt::world::MakeBackgroundAutumn_14082e490)
GB_HOOK(0x14082e650, gt::world::MakeBackgroundBalloonWarz_14082e650)
GB_HOOK(0x14082e790, gt::world::MakeBackgroundBlank_14082e790)
GB_HOOK(0x14082e850, gt::world::MakeBackgroundBlocks_14082e850)
GB_HOOK(0x14082e930, gt::world::MakeBackgroundCustomizable_14082e930)
GB_HOOK(0x14082ea70, gt::world::DestroyGlobalFunctionMap_14082ea70)
