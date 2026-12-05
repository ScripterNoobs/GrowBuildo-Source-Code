// Batch gt-0519 (index 518): gt-app functions at 0x1408c6f30..0x1408d2a6b.
//
// Converted here (the remaining, large functions of the batch are listed as
// skipped in work/manifest/batch_518.json):
//   * std::function manager / invokers of avatar clothing lambdas (shoe /
//     back-arm / chest / shoe-wing metadata accessors, 0x1408ca540..0x1408cac6c),
//   * Cloud::Init (0x1408ca6b0; name from its own logic_error strings),
//   * the background cloud layer ("Background_Clouds"): constructor
//     (0x1408cb610), complete / deleting destructors (0x1408cb7d0 /
//     0x1408cac70) and the per-frame cloud sprite loop (0x1408cbb10),
//   * a destructor of an object holding 14 std::function members and a map
//     (0x1408cacc0),
//   * draw forwarders to 0x1407a6a30 (0x1408caec0, 0x1408caf40) and a
//     sin()-based pulse lambda (0x1408cb110).
//
// Translated from the batch chunk disassembly (rebuild-asm/text/chunks/
// 1408c6f30.asm) and the ida-full Hex-Rays output; float constants and
// strings read from the original image.  Speculative-devirtualisation checks
// (vtable slot == known function -> direct call of its clone) are kept.
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // ~logic_error
void sub_140ac6080(void* e, const char* what);                    // std::invalid_argument(const char*)
void sub_140ac61e0(void* e);                                      // ~invalid_argument
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call

// original code
float sub_140897420(void* rng, float lo, float hi);               // random float in [lo, hi)
void sub_1402441c0(void* node);                                   // map _M_erase (subtree)
void sub_14002e8e0(void* p);
std::uint64_t sub_1407a6a30(std::uint32_t a1, std::uint32_t a2, std::uint32_t a3, std::uint64_t a4,
                            std::uint64_t a5, std::uint32_t a6, std::uint32_t a7, float a8, std::uint64_t a9,
                            std::uint32_t a10, void* a11);
// speculative devirtualisation targets (compared by address) and their clones
void sub_1404035f0();
void sub_140401540();
void sub_140403f60();
void sub_140401690();
void sub_140401e50();
void sub_1404033d0(void* self, std::uint64_t id);
void sub_140402360(void* self, std::uint64_t id);
void sub_140404380(void* self, std::uint64_t id, void* a3);
void sub_1404025c0(void* self, std::uint64_t id);
void sub_140402ea0(void* self, std::uint64_t id, float x, float y, std::uint32_t a5, std::uint32_t a6,
                   std::uint64_t scale, std::uint32_t a8, std::uint32_t color, std::uint32_t a10, std::uint64_t a11,
                   std::uint32_t flag);
}

namespace gt::world {
namespace {

#define F(T, p, off) GB_FIELD(T, p, off)

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;

using Manager = u64 (*)(void*, void*, int);

// layout: std::function<...> (libstdc++)
struct RawFn {
    u64 storage[2];  // +0x00
    void* manager;   // +0x10
    void* invoker;   // +0x18
};
static_assert(offsetof(RawFn, manager) == 0x10);
static_assert(offsetof(RawFn, invoker) == 0x18);
static_assert(sizeof(RawFn) == 0x20);

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// __cxa_allocate_exception + ctor(const char*) + __cxa_throw; the exception
// object is freed when the constructor throws (original landing pads).
[[noreturn]] void ThrowStd(void (*ctor)(void*, const char*), const char* msg, u64 ti_slot_va, void (*dtor)(void*)) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    ctor(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, ti_slot_va), reinterpret_cast<void*>(dtor));
}
[[noreturn]] inline void ThrowInvalidArgument(const char* msg) {
    ThrowStd(&sub_140ac6080, msg, 0x140d06aa0, &sub_140ac61e0);
}
[[noreturn]] inline void ThrowLogicError(const char* msg) {
    ThrowStd(&sub_140aa5ba0, msg, 0x140d06a10, &sub_140aa5e20);
}

inline u64 InvokeU32(RawFn* fn, u32* arg) {
    return reinterpret_cast<u64 (*)(void*, u32*)>(fn->invoker)(fn, arg);
}

inline u32 F32Bits(float f) {
    u32 u;
    std::memcpy(&u, &f, 4);
    return u;
}
inline u64 PackVec2(float x, float y) {
    return static_cast<u64>(F32Bits(x)) | (static_cast<u64>(F32Bits(y)) << 32);
}
inline float LoadF32Unaligned(const char* p) {
    float f;
    std::memcpy(&f, p, 4);
    return f;
}

// cvttss2si (64-bit) with the original saturation: NaN / <= 0 -> 0,
// >= 2^32 -> 0xffffffff, else truncation.
inline u32 SatU32(float v) {
    if (v != v) return 0u;
    if (0.0f >= v) return 0u;
    if (v >= 4294967296.0f) return 0xffffffffu;
    return static_cast<u32>(static_cast<std::int64_t>(v));
}

// vtable slot of *obj at byte offset `off`
inline void* Slot(void* obj, u64 off) {
    return F(void*, F(char*, obj, 0), off);
}
inline bool SlotIs(void* slot, void (*fn)()) {
    return slot == reinterpret_cast<void*>(fn);
}

// Base part of the cloud layer destructor: free the vector at +0x40, then
// renderer->vt[0x38](renderer, id, owns).
void CloudLayerBaseDtor(char* self) {
    char* begin = F(char*, self, 0x40);
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<u64>(F(char*, self, 0x50) - begin));
    void* r = F(void*, self, 0x20);
    GB_VCALL(u64(void*, u64, u32), r, 0x38)(r, F(u64, self, 0x28), F(u8, self, 0x30));
}

}  // namespace

// 0x1408ca540: _M_manager of a locally stored, trivially copyable lambda
// (typeinfo 0x140ccc910: BeginAvatarClothingShoePair34ff58 lambda(unsigned)#1).
u64 ShoePairLambdaManager_1408ca540(void** dst, void** src, int op) {
    if (op == 0) {
        *dst = GB_GP(char, 0x140ccc910);
        return 0;
    }
    if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return 0;
}

// 0x1408ca580: fn(obj->+0x3c)
u64 InvokeWithId_1408ca580(RawFn* fn, char* obj) {
    u32 id = F(u32, obj, 0x3c);
    if (fn->manager == nullptr) sub_140b99cb0();
    return InvokeU32(fn, &id);
}

// 0x1408ca5b0: closure {fn, obj}: r = fn(obj->+0x3c); (r->+0x1200 ?: r)->u16 +2
u32 ResolveU16_1408ca5b0(void** closure) {
    RawFn* fn = static_cast<RawFn*>(closure[0]);
    u32 id = F(u32, closure[1], 0x3c);
    if (fn->manager == nullptr) sub_140b99cb0();
    char* r = reinterpret_cast<char*>(InvokeU32(fn, &id));
    char* alt = F(char*, r, 0x1200);
    if (alt == nullptr) alt = r;
    return F(u16, alt, 0x2);
}

// 0x1408ca600: fn(obj->+0x3c) (identical body to 0x1408ca580)
u64 InvokeWithId_1408ca600(RawFn* fn, char* obj) {
    u32 id = F(u32, obj, 0x3c);
    if (fn->manager == nullptr) sub_140b99cb0();
    return InvokeU32(fn, &id);
}

// 0x1408ca630: closure {fn}: fn(*id)->u32 +0x28
u32 Shoe152ActorValue_1408ca630(void** closure, u32* idp) {
    RawFn* fn = static_cast<RawFn*>(closure[0]);
    u32 id = *idp;
    if (fn->manager == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140ccc220));  // "Shoe152 actor owner unavailable"
    return F(u32, reinterpret_cast<char*>(InvokeU32(fn, &id)), 0x28);
}

// 0x1408ca6b0: Cloud::Init(cloud, rng, area, eCloudMoveType, eCloudTintType)
u32 CloudInit_1408ca6b0(char* cloud, void* rng, char* area, i32 move_type, i32 tint_type) {
    F(float, cloud, 0x10) = sub_140897420(rng, 0.1f, 1.0f);
    float t = sub_140897420(rng, 0.0f, 1.0f);
    float a2c = F(float, area, 0x2c);
    float a30 = F(float, area, 0x30);
    float a38 = F(float, area, 0x38);
    float hi = (F(float, area, 0x34) - a2c) / F(float, cloud, 0x10);
    F(u8, cloud, 0x14) = (0.5f > t) ? 1 : 0;
    float u = sub_140897420(rng, 0.0f, hi);
    float s = F(float, cloud, 0x10);
    float hi2 = (a38 - a30) * 0.5f;
    float x = a2c / s;
    hi2 = hi2 / s;
    x = x + u;
    F(float, cloud, 0x0) = x;
    float v = sub_140897420(rng, 0.0f, hi2);
    float y = a30 / F(float, cloud, 0x10);
    F(u32, cloud, 0xc) = 0;
    y = y + v;
    F(float, cloud, 0x4) = y;

    if (move_type == 1) {
        F(u32, cloud, 0x8) = 0;
    } else if (move_type == 0) {
        float w = sub_140897420(rng, -0.05f, -1.0f);
        F(u32, cloud, 0xc) = 0;
        F(float, cloud, 0x8) = w;
    } else {
        // "Cloud::Init: eCloudMoveType outside {0,1} leaves +8 unwritten ..."
        ThrowLogicError(GB_GP(const char, 0x140ccc240));
    }

    u32 color;
    if (tint_type == 1) {
        float sc = F(float, cloud, 0x10);
        u32 g = SatU32(55.0f * sc);
        u32 rb = SatU32(sc * 255.0f);
        color = ((g + 0xc8u) << 8) + rb * 0x1010000u;
        color |= 0xffu;
    } else if (tint_type == 0) {
        float sc = F(float, cloud, 0x10);
        u32 gg = SatU32(40.0f * sc);
        u32 rr = SatU32(13.0f * sc);
        u32 bb = SatU32(sc * 159.0f);
        color = ((gg + 0xd7u) << 16) + ((rr + 0xf2u) << 24) + ((bb + 0x60u) << 8);
        color |= 0xffu;
    } else {
        // "Cloud::Init: eCloudTintType outside {0,1} reuses stale registers ..."
        ThrowLogicError(GB_GP(const char, 0x140ccc298));
    }
    F(u32, cloud, 0x18) = color;
    return color;
}

// 0x1408caac0: &vec[idx] of a 0x118-byte record vector (begin +0x08, end +0x10)
char* BackArmMetadata_1408caac0(char* owner, char* begin, u32 idx) {
    if (owner == nullptr || F(char*, owner, 0x8) != begin ||
        !(static_cast<u64>(idx) <
          static_cast<u64>((F(char*, owner, 0x10) - begin) >> 3) * 0xaf8af8af8af8af8bull))
        ThrowInvalidArgument(GB_GP(const char, 0x140ccc2ef));  // "Back-arm metadata unavailable"
    return begin + static_cast<u64>(idx) * 0x118;
}

// 0x1408cab50: handle {owner, begin, idx} -> &owner.vec[idx]
char* ChestMetadata_1408cab50(char* handle) {
    char* owner = F(char*, handle, 0x0);
    if (owner != nullptr) {
        char* begin = F(char*, handle, 0x8);
        if (begin == F(char*, owner, 0x8)) {
            u64 idx = F(u32, handle, 0x10);
            if (idx < static_cast<u64>((F(char*, owner, 0x10) - begin) >> 3) * 0xaf8af8af8af8af8bull)
                return begin + idx * 0x118;
        }
    }
    ThrowInvalidArgument(GB_GP(const char, 0x140ccc310));  // "Chest metadata storage unavailable"
}

// 0x1408cabe0: like 0x1408caac0
char* ShoeWingMetadata_1408cabe0(char* owner, char* begin, u32 idx) {
    if (owner == nullptr || F(char*, owner, 0x8) != begin ||
        !(static_cast<u64>(idx) <
          static_cast<u64>((F(char*, owner, 0x10) - begin) >> 3) * 0xaf8af8af8af8af8bull))
        ThrowInvalidArgument(GB_GP(const char, 0x140ccc338));  // "Shoe-wing metadata storage unavailable"
    return begin + static_cast<u64>(idx) * 0x118;
}

// 0x1408cac70: cloud layer deleting destructor
void CloudLayerDeletingDtor_1408cac70(char* self) {
    F(char*, self, 0x0) = GB_G(char*, 0x140d08110) + 0x10;
    CloudLayerBaseDtor(self);
    sub_140af1ff0(self, 0x60);
}

// 0x1408cacc0: destructor: 14 std::function members and a map (+0x2c8)
void FnHolderDtor_1408cacc0(char* self) {
    auto destroy = [self](u64 off) {
        Manager m = F(Manager, self, off + 0x10);
        if (m != nullptr) m(self + off, self + off, 3);
    };
    destroy(0x358);
    destroy(0x338);
    destroy(0x318);
    destroy(0x2f8);
    char* node = F(char*, self, 0x2d8);
    while (node != nullptr) {
        sub_1402441c0(F(void*, node, 0x18));
        char* next = F(char*, node, 0x10);
        sub_140af1ff0(node, 0x30);
        node = next;
    }
    destroy(0x2a8);
    destroy(0x288);
    sub_14002e8e0(self + 0x128);
    destroy(0x100);
    destroy(0xe0);
    destroy(0xc0);
    destroy(0xa0);
    destroy(0x80);
    destroy(0x60);
    destroy(0x40);
    destroy(0x20);
    destroy(0x0);
}

// 0x1408caec0: forwarder to 0x1407a6a30
u64 DrawForward_1408caec0(u32* a1, char* a2, u32 a3, u32 a4, u32 a5, float a6, float a7, float a8, float a9,
                          u32 a10, u32 a11, float a12, u64 a13) {
    return sub_1407a6a30(a3, a4, a5, PackVec2(a6, a7), PackVec2(a8, a9), a10, a11, a12, a13, *a1, a2 + 0xe0);
}

// 0x1408caf40: lambda(a2, a3) drawing through 0x1407a6a30
u64 DrawLambda_1408caf40(char** cap, u32 a2, u32 a3) {
    char* o = cap[0];
    if (F(void*, o, 0xf0) == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*)>(F(void*, o, 0xf8))(o + 0xe0);
    char* p = cap[1];
    float v54 = F(float, p, 0x54);
    float v58 = F(float, p, 0x58);
    float x = 8.0f * v54 + *reinterpret_cast<float*>(cap[2]);
    float m = (-16.0f * v54) * *reinterpret_cast<float*>(cap[3]);
    x = x + m;
    float y = -14.0f * v58 + *reinterpret_cast<float*>(cap[4]);
    void** hc = reinterpret_cast<void**>(cap[5]);
    RawFn* fn = static_cast<RawFn*>(hc[0]);
    u32 id = F(u32, hc[1], 0x3c);
    if (fn->manager == nullptr) sub_140b99cb0();
    u64 pos = PackVec2(x, y);
    char* r = reinterpret_cast<char*>(InvokeU32(fn, &id));
    char** c6 = reinterpret_cast<char**>(cap[6]);
    float f7 = *reinterpret_cast<float*>(cap[7]);
    char* alt = F(char*, r, 0x1200);
    if (alt != nullptr) r = alt;
    float sy = LoadF32Unaligned(r + 0xe34) * v58;
    float sx = v54 * LoadF32Unaligned(r + 0xe30);
    u32 first = F(u32, cap[1], 0x70);
    return sub_1407a6a30(first, a2, 0, pos, PackVec2(sx, sy), 5, a3, f7, 0x3f80000000000000ull,
                         *reinterpret_cast<u32*>(c6[0]), c6[1] + 0xe0);
}

// 0x1408cb110: pulse lambda: sin(2*pi*(counter % 400)/400)
float PulseLambda_1408cb110(char** cap) {
    char* a = cap[0];
    if (F(void*, a, 0x358) != nullptr) {
        i32 period = 400;
        reinterpret_cast<void (*)(void*, i32*)>(F(void*, a, 0x360))(a + 0x348, &period);
    }
    char* b = cap[1];
    if (F(void*, b, 0x158) == nullptr) sub_140b99cb0();
    u32* cnt = reinterpret_cast<u32* (*)(void*)>(F(void*, b, 0x160))(b + 0x148);
    u32 rem = *cnt % 400u;
    float f = static_cast<float>(static_cast<i32>(rem)) / 400.0f;
    double d = static_cast<double>(f) * 3.141592653589793;
    d = d + d;
    return static_cast<float>(std::sin(d));
}

// 0x1408cb610: background cloud layer constructor
void CloudLayerCtor_1408cb610(char* self, char* renderer, u64 a3, void* a4, u32 a5) {
    F(char*, self, 0x0) = GB_G(char*, 0x140d08280) + 0x10;
    F(char*, self, 0x8) = renderer;
    u32 h = GB_VCALL(u32(void*, const char*, u32), renderer, 0x10)(renderer, GB_GP(const char, 0x140ccc369), 0x74);
    F(u32, self, 0x2c) = 0xc;
    F(u32, self, 0x10) = h;
    F(u32, self, 0x28) = h;
    F(u32, self, 0x14) = 0;
    F(char*, self, 0x0) = GB_G(char*, 0x140d08110) + 0x10;
    F(char*, self, 0x20) = renderer;
    F(u32, self, 0x18) = a5;
    F(u8, self, 0x30) = 1;
    void* s30 = Slot(renderer, 0x30);
    u64 id = F(u64, self, 0x28);
    if (SlotIs(s30, &sub_1404035f0))
        sub_1404033d0(renderer, id);
    else
        reinterpret_cast<void (*)(void*, u64, u32)>(s30)(renderer, id, 1);

    F(u64, self, 0x50) = 0;
    F(u64, self, 0x58) = a3;
    F(u64, self, 0x40) = 0;
    F(u64, self, 0x48) = 0;
    F(u32, self, 0x38) = 0x32;

    struct Guard {
        char* self;
        bool live;
        ~Guard() {
            if (live) CloudLayerBaseDtor(self);
        }
    } guard{self, true};

    void* r = F(void*, self, 0x20);
    void* s40 = Slot(r, 0x40);
    id = F(u64, self, 0x28);
    if (SlotIs(s40, &sub_140401540))
        sub_140402360(r, id);
    else
        reinterpret_cast<void (*)(void*, u64, u32)>(s40)(r, id, 2);

    r = F(void*, self, 0x20);
    void* s48 = Slot(r, 0x48);
    if (SlotIs(s48, &sub_140403f60))
        sub_140404380(r, F(u64, self, 0x28), a4);
    else
        reinterpret_cast<void (*)(void*, u64, void*, u32)>(s48)(r, F(u64, self, 0x28), a4, 0);

    r = F(void*, self, 0x20);
    void* s58 = Slot(r, 0x58);
    if (SlotIs(s58, &sub_140401690))
        sub_1404025c0(r, F(u64, self, 0x28));
    else
        reinterpret_cast<void (*)(void*, u64, u32, u32)>(s58)(r, F(u64, self, 0x28), 1, 1);
    guard.live = false;
}

// 0x1408cb7d0: cloud layer complete-object destructor
void CloudLayerDtor_1408cb7d0(char* self) {
    F(char*, self, 0x0) = GB_G(char*, 0x140d08110) + 0x10;
    CloudLayerBaseDtor(self);
}

// 0x1408cbb10: draw the cloud sprites whose depth lies in [lo, hi)
void CloudLayerDraw_1408cbb10(char* self, float* pos, float alpha, float lo, float hi) {
    using DrawSlot = void (*)(void*, u64, float, float, u32, u32, u64, u32, u32, u32, u64, u32, u32, u32);
    if (0.4f >= alpha) return;
    if (F(char*, self, 0x40) == F(char*, self, 0x48)) return;
    u32 count = F(u32, self, 0x38);
    if (count == 0) return;
    u64 off = 0;
    u32 i = 0;
    if (alpha > 0.8f) {
        for (;;) {
            char* e = F(char*, self, 0x40) + off;
            float v = F(float, e, 0x10);
            if (!(lo > v)) {
                if (v >= hi) return;
                float ex = F(float, e, 0x0);
                float ey = F(float, e, 0x4);
                char* sc = F(char*, self, 0x58);
                float scx = F(float, sc, 0x24);
                float scy = F(float, sc, 0x28);
                ey = ey * v;
                ex = ex * v;
                float sx = scx * v;
                float sy = scy * v;
                ey = ey - pos[1];
                float c = v * 255.0f;
                ex = ex - pos[0];
                i32 color;
                if (c != c)
                    color = static_cast<i32>(0xffffff00u);
                else if (c >= 2147483648.0f)
                    color = 0x7ffffeff;
                else if (-2147483648.0f >= c)
                    color = 0x7fffff00;
                else
                    color = static_cast<i32>(c) - 0x100;
                void* r = F(void*, self, 0x20);
                F(i32, e, 0x18) = color;
                u32 flag = F(u8, e, 0x14);
                void* s78 = Slot(r, 0x78);
                u64 id = F(u64, self, 0x28);
                if (SlotIs(s78, &sub_140401e50))
                    sub_140402ea0(r, id, ex, ey, 0, 0, PackVec2(sx, sy), 0, static_cast<u32>(color), 0, 0, flag);
                else
                    reinterpret_cast<DrawSlot>(s78)(r, id, ex, ey, 0, 0, PackVec2(sx, sy), 0,
                                                    static_cast<u32>(color), 0, 0, flag, 0, 0);
                count = F(u32, self, 0x38);
            }
            ++i;
            if (i >= count) return;
            off += 0x1c;
        }
    }
    for (;;) {
        char* e = F(char*, self, 0x40) + off;
        float v = F(float, e, 0x10);
        if (!(lo > v)) {
            if (v >= hi) return;
            char* sc = F(char*, self, 0x58);
            void* r = F(void*, self, 0x20);
            float ey = F(float, e, 0x4);
            float ex = F(float, e, 0x0);
            float scx = F(float, sc, 0x24);
            float scy = F(float, sc, 0x28);
            ey = ey * v;
            u32 color = F(u32, e, 0x18);
            u32 flag = F(u8, e, 0x14);
            void* s78 = Slot(r, 0x78);
            ex = ex * v;
            float sx = v * scx;
            float sy = v * scy;
            ey = ey - pos[1];
            ex = ex - pos[0];
            u64 id = F(u64, self, 0x28);
            if (SlotIs(s78, &sub_140401e50))
                sub_140402ea0(r, id, ex, ey, 0, 0, PackVec2(sx, sy), 0, color, 0, 0, flag);
            else
                reinterpret_cast<DrawSlot>(s78)(r, id, ex, ey, 0, 0, PackVec2(sx, sy), 0, color, 0, 0, flag, 0, 0);
            count = F(u32, self, 0x38);
        }
        ++i;
        if (i >= count) return;
        off += 0x1c;
    }
}

#undef F

}  // namespace gt::world

GB_HOOK(0x1408ca540, gt::world::ShoePairLambdaManager_1408ca540)
GB_HOOK(0x1408ca580, gt::world::InvokeWithId_1408ca580)
GB_HOOK(0x1408ca5b0, gt::world::ResolveU16_1408ca5b0)
GB_HOOK(0x1408ca600, gt::world::InvokeWithId_1408ca600)
GB_HOOK(0x1408ca630, gt::world::Shoe152ActorValue_1408ca630)
GB_HOOK(0x1408ca6b0, gt::world::CloudInit_1408ca6b0)
GB_HOOK(0x1408caac0, gt::world::BackArmMetadata_1408caac0)
GB_HOOK(0x1408cab50, gt::world::ChestMetadata_1408cab50)
GB_HOOK(0x1408cabe0, gt::world::ShoeWingMetadata_1408cabe0)
GB_HOOK(0x1408cac70, gt::world::CloudLayerDeletingDtor_1408cac70)
GB_HOOK(0x1408cacc0, gt::world::FnHolderDtor_1408cacc0)
GB_HOOK(0x1408caec0, gt::world::DrawForward_1408caec0)
GB_HOOK(0x1408caf40, gt::world::DrawLambda_1408caf40)
GB_HOOK(0x1408cb110, gt::world::PulseLambda_1408cb110)
GB_HOOK(0x1408cb610, gt::world::CloudLayerCtor_1408cb610)
GB_HOOK(0x1408cb7d0, gt::world::CloudLayerDtor_1408cb7d0)
GB_HOOK(0x1408cbb10, gt::world::CloudLayerDraw_1408cbb10)
