// Batch gt-0513 (index 512): gt-app functions at 0x1408a31f0..0x1408ad09a
// (world / tiles / rendering: animated world backgrounds).
//
// Converted here (the remaining, large functions of the batch are listed as
// skipped in work/manifest/batch_512.json):
//   * destructors / deleting destructors of gt::BackgroundMars (0x1408a69c0 /
//     0x1408a6c30), gt::BackgroundNight (0x1408a7bd0 / 0x1408a7cd0),
//     gt::BackgroundNightSnow (0x1408a81b0) and gt::BackgroundPagoda
//     (0x1408a8550 / 0x1408a8640); class names from the RTTI of the vtables
//     they install, the inlined gt::BgBackground base destructor and the
//     devirtualised gt::bga::SurfaceArray deleting destructor (0x14080fb40),
//   * std::vector<28-byte element>::_M_realloc_append (0x1408a8050),
//   * lrand48-based random helpers (0x1408ab370 int range, 0x1408ab3e0 float
//     range; "lrand48" std::function looked up at app+0xd0),
//   * "BaseApp delta" helpers (0x1408ac970, 0x1408aca00),
//   * background name getters (Background_Party / Snow / Spooky / Sunset /
//     Undersea), the std::function manager of
//     gt::BackgroundSnow::Update()::{lambda()#1} (0x1408acaa0),
//   * a background resize/init routine that seeds 200 particles (0x1408abc70),
//     a particle initialiser (0x1408acaf0) and a resize routine (0x1408acd40).
//
// Translated from rebuild-asm/text/chunks/1408a31f0.asm and the ida-full
// Hex-Rays output; float constants read from the original image.
// Speculative-devirtualisation checks (vtable slot == known function ->
// inlined body / direct call) are kept exactly.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);       // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);               // operator new(size_t)
[[noreturn]] void sub_140b99a30(const char* what);     // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                     // std::__throw_bad_function_call

// original code
void* sub_140408070(void* map, const char* key);       // std::function lookup by name
void sub_1408a8050(void* vec, const void* elem);       // vector<T28>::_M_realloc_append (this file)
void sub_1408ab470(void* out, void* owner, std::uint32_t v);
float sub_140897420(void* rng, float lo, float hi);    // random float in [lo, hi)
// speculative devirtualisation targets (compared by address)
void sub_14080fb40();
void sub_140403ac0();
void sub_140403990();
void sub_1403fdd60();
}

namespace gt::world {
namespace {

#define F(T, p, off) GB_FIELD(T, p, off)

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;
using FloatFnPtr = float (*)(float);
using I32Fn = i32 (*)(void*);
using U64Fn = u64 (*)(void*);

template <class Fn>
inline bool SlotIs(void* slot, Fn* fn) {
    return slot == reinterpret_cast<void*>(fn);
}

inline void* VSlot(void* obj, u64 off) {
    return *reinterpret_cast<void**>(*reinterpret_cast<char**>(obj) + off);
}

// member object { Owner* owner; u64 arg; u8 flag; } released through
// owner->vtable[0x38](owner, arg, flag)
inline void ReleaseMember(char* m) {
    void* owner = F(void*, m, 0x0);
    u64 arg = F(u64, m, 0x8);
    u32 flag = F(u8, m, 0x10);
    GB_VCALL(void(void*, u64, u32), owner, 0x38)(owner, arg, flag);
}

// std::vector storage release: delete(begin, cap - begin) when begin != null
inline void FreeVec(char* self, u64 begin_off, u64 cap_off) {
    char* b = F(char*, self, begin_off);
    if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F(char*, self, cap_off) - b));
}

// unique_ptr-like holder { vptr; Allocator* alloc; u32 id; ... } destroyed by
// vtable[1] then alloc->vtable[0x18](alloc, id)
inline void DestroyHolderPlain(void* p) {
    u32 id = F(u32, p, 0x10);
    void* alloc = F(void*, p, 0x8);
    GB_VCALL(void(void*), p, 0x8)(p);
    GB_VCALL(void(void*, u32), alloc, 0x18)(alloc, id);
}

// gt::bga::SurfaceArray deleting destructor (0x14080fb40) as inlined in the
// gt::BackgroundMars destructor.
inline void SurfaceArrayDeletingDtorInline(char* p) {
    F(char*, p, 0x0) = GB_G(char*, 0x140d08250) + 0x10;
    char* e = F(char*, p, 0x20);
    char* b = F(char*, p, 0x18);
    while (e != b) {
        char* ne = e - 8;
        char* q = F(char*, ne, 0x0);
        F(char*, p, 0x20) = ne;
        if (q != nullptr) {
            ReleaseMember(q);
            sub_140af1ff0(q, 0x18);
            e = F(char*, p, 0x20);
            b = F(char*, p, 0x18);
        } else {
            b = F(char*, p, 0x18);
            e = ne;
        }
    }
    if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F(char*, p, 0x28) - b));
    sub_140af1ff0(p, 0x30);
}

inline void DestroyHolderMars(char* p) {
    void* alloc = F(void*, p, 0x8);
    u32 id = F(u32, p, 0x10);
    void* slot = VSlot(p, 0x8);
    if (SlotIs(slot, &sub_14080fb40)) {
        SurfaceArrayDeletingDtorInline(p);
    } else {
        reinterpret_cast<void (*)(void*)>(slot)(p);
    }
    GB_VCALL(void(void*, u32), alloc, 0x18)(alloc, id);
}

// inlined gt::BgBackground::~BgBackground tail
inline u64 BgBackgroundDtorTail(char* self) {
    char* vt = GB_G(char*, 0x140d08010);
    void* owner = F(void*, self, 0x8);
    u32 id = F(u32, self, 0x10);
    F(char*, self, 0x0) = vt + 0x10;
    return GB_VCALL(u64(void*, u32), owner, 0x28)(owner, id);
}

// std::function at map[key]: throws bad_function_call when empty
inline void* LookupFn(void* map, const char* key) {
    char* fn = static_cast<char*>(sub_140408070(map, key));
    if (F(u64, fn, 0x10) == 0) sub_140b99cb0();
    return fn;
}

inline float BitsToFloat(u32 u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

// shared head of the background resize routines (0x1408abc70, 0x1408acd40)
inline void ResizeHead(char* self, bool reset, float scale) {
    if (reset) {
        void* view = F(void*, self, 0x8);
        u64 packed = GB_VCALL(u64(void*), view, 0xa8)(view);
        F(u64, self, 0x2c) = 0;
        i32 ix = static_cast<i32>(static_cast<u32>(packed));
        i32 iy = static_cast<i32>(static_cast<u32>(packed >> 32));
        F(float, self, 0x34) = static_cast<float>(ix) * scale;
        F(float, self, 0x38) = static_cast<float>(iy) * scale;
    }
    float rect[4];
    void* view = F(void*, self, 0x8);
    GB_VCALL(void*(void*, void*), view, 0x90)(rect, view);
    if (F(u8, self, 0x14) != 0) {
        float w = (rect[2] - rect[0]) * 0.0009765625f;
        F(float, self, 0x24) = w;
        F(float, self, 0x28) = w;
    }
}

}  // namespace

// ---- gt::BackgroundMars ---------------------------------------------------

u64 BackgroundMars_Dtor(char* self) {
    char* p = F(char*, self, 0x88);
    F(char*, self, 0x0) = GB_G(char*, 0x140d08090) + 0x10;
    F(char*, self, 0x88) = nullptr;
    if (p != nullptr) DestroyHolderMars(p);
    FreeVec(self, 0x90, 0xa0);
    p = F(char*, self, 0x88);
    if (p != nullptr) DestroyHolderMars(p);
    ReleaseMember(self + 0x70);
    ReleaseMember(self + 0x58);
    ReleaseMember(self + 0x40);
    return BgBackgroundDtorTail(self);
}

void BackgroundMars_DeletingDtor(char* self) {
    BackgroundMars_Dtor(self);
    sub_140af1ff0(self, 0xa8);
}

// ---- gt::BackgroundNight --------------------------------------------------

u64 BackgroundNight_Dtor(char* self) {
    F(char*, self, 0x0) = GB_G(char*, 0x140d080d0) + 0x10;
    char* p = F(char*, self, 0xb8);
    F(char*, self, 0xb8) = nullptr;
    if (p != nullptr) {
        DestroyHolderPlain(p);
        p = F(char*, self, 0xb8);
        if (p != nullptr) DestroyHolderPlain(p);
    }
    FreeVec(self, 0xa0, 0xb0);
    ReleaseMember(self + 0x88);
    ReleaseMember(self + 0x70);
    ReleaseMember(self + 0x58);
    return BgBackgroundDtorTail(self);
}

void BackgroundNight_DeletingDtor(char* self) {
    BackgroundNight_Dtor(self);
    sub_140af1ff0(self, 0xc0);
}

// ---- std::vector<T28>::_M_realloc_append ----------------------------------

void VectorT28_ReallocAppend(char** vec, const char* elem) {
    char* end = vec[1];
    char* begin = vec[0];
    i64 bytes = end - begin;
    u64 n = static_cast<u64>(bytes >> 2) * 0x6db6db6db6db6db7ull;
    if (n == 0x492492492492492ull) sub_140b99a30(GB_GP(const char, 0x140cc98ce));
    u64 add = (n != 0) ? n : 1;
    u64 cap = add + n;
    if (cap > 0x492492492492492ull) cap = 0x492492492492492ull;
    u64 sz = cap * 0x1c;
    char* nb = static_cast<char*>(sub_140af2030(sz));
    std::memcpy(nb + bytes, elem, 16);
    std::memcpy(nb + bytes + 0xc, elem + 0xc, 16);
    char* ne;
    if (begin == end) {
        ne = nb;
    } else {
        char* s = begin;
        char* d = nb;
        do {
            char tmp[16];
            std::memcpy(tmp, s, 16);
            s += 0x1c;
            d += 0x1c;
            std::memcpy(d - 0x1c, tmp, 16);
            std::memcpy(tmp, s - 0x10, 16);
            std::memcpy(d - 0x10, tmp, 16);
        } while (end != s);
        u64 k = (static_cast<u64>((end - 0x1c) - begin) >> 2) * 0x2db6db6db6db6db7ull;
        k &= 0x3fffffffffffffffull;
        ne = nb + (k + 1) * 0x1c;
    }
    ne += 0x1c;
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<u64>(vec[2] - begin));
    vec[0] = nb;
    vec[1] = ne;
    vec[2] = nb + sz;
}

// ---- gt::BackgroundNightSnow ----------------------------------------------

u64 BackgroundNightSnow_Dtor(char* self) {
    F(char*, self, 0x0) = GB_G(char*, 0x140d081b0) + 0x10;
    FreeVec(self, 0x70, 0x80);
    char* p = F(char*, self, 0x58);
    if (p != nullptr) DestroyHolderPlain(p);
    ReleaseMember(self + 0x40);
    return BgBackgroundDtorTail(self);
}

// ---- gt::BackgroundPagoda -------------------------------------------------

u64 BackgroundPagoda_Dtor(char* self) {
    F(char*, self, 0x0) = GB_G(char*, 0x140d08140) + 0x10;
    char* p = F(char*, self, 0xa0);
    F(char*, self, 0xa0) = nullptr;
    if (p != nullptr) {
        DestroyHolderPlain(p);
        p = F(char*, self, 0xa0);
        if (p != nullptr) DestroyHolderPlain(p);
    }
    FreeVec(self, 0x88, 0x98);
    ReleaseMember(self + 0x70);
    ReleaseMember(self + 0x58);
    ReleaseMember(self + 0x40);
    return BgBackgroundDtorTail(self);
}

void BackgroundPagoda_DeletingDtor(char* self) {
    BackgroundPagoda_Dtor(self);
    sub_140af1ff0(self, 0xa8);
}

// ---- random helpers (captures: [0] = app) ---------------------------------

i32 RandIntRange_1408ab370(void** cap, const u32* lo_p, const i32* hi_p) {
    i32 hi = *hi_p;
    u32 lo = *lo_p;
    if (static_cast<u32>(hi) != lo) {
        char* app = static_cast<char*>(cap[0]);
        void* slot = VSlot(app, 0xb0);
        i32 r;
        if (SlotIs(slot, &sub_140403ac0)) {
            void* fn = LookupFn(app + 0xd0, GB_GP(const char, 0x140cc9b83));
            r = F(I32Fn, fn, 0x18)(fn);
        } else {
            r = reinterpret_cast<i32 (*)(void*)>(slot)(app);
        }
        i32 span = static_cast<i32>(static_cast<u32>(hi) - lo);
        if (span != -1) lo += static_cast<u32>(r % span);
    }
    return static_cast<i32>(lo);
}

float RandFloatRange_1408ab3e0(void** cap, const float* lo_p, const float* hi_p) {
    char* app = static_cast<char*>(cap[0]);
    float lo = *lo_p;
    float hi = *hi_p;
    void* slot = VSlot(app, 0xb0);
    i32 r;
    if (SlotIs(slot, &sub_140403ac0)) {
        void* fn = LookupFn(app + 0xd0, GB_GP(const char, 0x140cc9b83));
        r = F(I32Fn, fn, 0x18)(fn);
    } else {
        r = reinterpret_cast<i32 (*)(void*)>(slot)(app);
    }
    float x = static_cast<float>(r) * 0x1p-31f;
    float span = hi - lo;
    x = x * span;
    return x + lo;
}

// ---- 0x1408abc70: resize + seed 200 particles ------------------------------

void ResizeSeedParticles_1408abc70(char* self, bool reset) {
    ResizeHead(self, reset, 32.0f);
    for (i32 i = 200; i != 0; --i) {
        alignas(4) char tmp[0x1c];
        F(u32, tmp, 0x0) = 0;
        F(u32, tmp, 0x14) = 0;
        F(u32, tmp, 0x18) = 0;
        std::memset(tmp + 0x4, 0, 16);
        sub_1408ab470(tmp, F(void*, self, 0x8), F(u32, self, 0x3c));
        char* e = F(char*, self, 0x90);
        if (e == F(char*, self, 0x98)) {
            sub_1408a8050(self + 0x88, tmp);
        } else {
            std::memcpy(e, tmp, 0x1c);
            F(char*, self, 0x90) = e + 0x1c;
        }
    }
}

// ---- "BaseApp delta" helpers ----------------------------------------------

void SetScaleAndDelta_1408ac970(char* self, const float* v_p) {
    float v = *v_p;
    if (v == F(float, self, 0x24) && v == F(float, self, 0x28)) return;
    char* app = F(char*, self, 0x8);
    F(float, self, 0x24) = v;
    F(float, self, 0x28) = v;
    void* slot = VSlot(app, 0x98);
    i32 d;
    if (SlotIs(slot, &sub_140403990)) {
        void* fn = LookupFn(app + 0x70, GB_GP(const char, 0x140cc9c58));
        d = F(I32Fn, fn, 0x18)(fn);
    } else {
        d = reinterpret_cast<i32 (*)(void*)>(slot)(app);
    }
    float t = static_cast<float>(d) / 1000.0f;
    F(float, self, 0x60) = t + t;
}

u64 BaseAppDelta_1408aca00(void** cap) {
    char* app = F(char*, cap[0], 0x8);
    void* slot = VSlot(app, 0x98);
    if (SlotIs(slot, &sub_140403990)) {
        void* fn = LookupFn(app + 0x70, GB_GP(const char, 0x140cc9c58));
        return F(U64Fn, fn, 0x18)(fn);
    }
    return reinterpret_cast<u64 (*)(void*)>(slot)(app);
}

// ---- background names ------------------------------------------------------

const char* BackgroundParty_GetName() { return GB_GP(const char, 0x140cca040); }
const char* BackgroundSnow_GetName() { return GB_GP(const char, 0x140cca051); }
const char* BackgroundSpooky_GetName() { return GB_GP(const char, 0x140cca061); }
const char* BackgroundSunset_GetName() { return GB_GP(const char, 0x140cca073); }
const char* BackgroundUndersea_GetName() { return GB_GP(const char, 0x140cca085); }

// std::function manager of gt::BackgroundSnow::Update()::{lambda()#1}
// (locally stored, pointer-sized functor)
u64 BackgroundSnowUpdateLambdaManager(void** dest, void** src, i32 op) {
    if (op == 0) {
        dest[0] = GB_GP(void, 0x140ccacf0);  // typeinfo of the lambda
    } else if (op == 1) {
        dest[0] = src;
    } else if (op == 2) {
        dest[0] = src[0];
    }
    return 0;
}

// ---- 0x1408acaf0: particle initialiser -------------------------------------

void ParticleInit_1408acaf0(char* out, void* rng, float x, float y, float angle, u32 v8) {
    float s;
    void* slot = VSlot(rng, 0xc0);
    if (SlotIs(slot, &sub_1403fdd60)) {
        s = static_cast<float>(*GB_G(i32*, 0x140d099a0));
    } else {
        s = BitsToFloat(reinterpret_cast<u32 (*)(void*)>(slot)(rng));
    }
    s = s * 0.0009765625f;
    float lo = -5.0f * s;
    float hi = -lo;
    float r0 = sub_140897420(rng, lo, hi);
    if (0.0f > angle) angle = angle + 360.0f;
    F(float, out, 0x0) = r0 + x;
    if (angle >= 360.0f) angle = angle - 360.0f;
    float r1 = sub_140897420(rng, lo, hi);
    float rad = 3.14159274101257324f * angle;
    rad = rad / 180.0f;
    F(float, out, 0x4) = r1 + y;
    F(u32, out, 0x8) = v8;
    float c = (*GB_G(FloatFnPtr*, 0x140d05060))(rad);  // cosf
    float sn = (*GB_G(FloatFnPtr*, 0x140d05070))(rad); // sinf
    float sp = sub_140897420(rng, 5.0f, 10.0f);
    float vx = c * s;
    float vy = sn * s;
    float a = 90.0f + angle;
    float a_lo = a - 30.0f;
    float a_hi = a + 30.0f;
    F(float, out, 0xc) = sp * vx;
    F(float, out, 0x10) = sp * vy;
    F(float, out, 0x14) = sub_140897420(rng, 0.0f, 1.0f);
    float dir = sub_140897420(rng, a_lo, a_hi);
    F(float, out, 0x20) = angle;
    F(float, out, 0x18) = dir;
    if (dir >= 360.0f) F(float, out, 0x18) = dir - 360.0f;
    float k = sub_140897420(rng, 0.5f, 1.0f);
    F(float, out, 0x1c) = s * k;
}

// ---- 0x1408acd40: resize --------------------------------------------------

void Resize_1408acd40(char* self, bool reset) {
    ResizeHead(self, reset, 32.0f);
    F(u32, self, 0x520) = 0;
}

}  // namespace gt::world

GB_HOOK(0x1408a69c0, gt::world::BackgroundMars_Dtor)
GB_HOOK(0x1408a6c30, gt::world::BackgroundMars_DeletingDtor)
GB_HOOK(0x1408a7bd0, gt::world::BackgroundNight_Dtor)
GB_HOOK(0x1408a7cd0, gt::world::BackgroundNight_DeletingDtor)
GB_HOOK(0x1408a8050, gt::world::VectorT28_ReallocAppend)
GB_HOOK(0x1408a81b0, gt::world::BackgroundNightSnow_Dtor)
GB_HOOK(0x1408a8550, gt::world::BackgroundPagoda_Dtor)
GB_HOOK(0x1408a8640, gt::world::BackgroundPagoda_DeletingDtor)
GB_HOOK(0x1408ab370, gt::world::RandIntRange_1408ab370)
GB_HOOK(0x1408ab3e0, gt::world::RandFloatRange_1408ab3e0)
GB_HOOK(0x1408abc70, gt::world::ResizeSeedParticles_1408abc70)
GB_HOOK(0x1408ac970, gt::world::SetScaleAndDelta_1408ac970)
GB_HOOK(0x1408aca00, gt::world::BaseAppDelta_1408aca00)
GB_HOOK(0x1408aca80, gt::world::BackgroundParty_GetName)
GB_HOOK(0x1408aca90, gt::world::BackgroundSnow_GetName)
GB_HOOK(0x1408acaa0, gt::world::BackgroundSnowUpdateLambdaManager)
GB_HOOK(0x1408acae0, gt::world::BackgroundSpooky_GetName)
GB_HOOK(0x1408acaf0, gt::world::ParticleInit_1408acaf0)
GB_HOOK(0x1408acd20, gt::world::BackgroundSunset_GetName)
GB_HOOK(0x1408acd30, gt::world::BackgroundUndersea_GetName)
GB_HOOK(0x1408acd40, gt::world::Resize_1408acd40)
