// Batch gt-0449 (index 448): 0x140762e10 .. 0x14076aafc.
// Pet launch-point dispatcher, Particle91 camera-owner accessor and a
// std::function-backed byte generator (world / tiles / rendering).
//
// Translated from rebuild-asm/text/chunks/140762e10.asm and
// out/cache/text.dis, cross-checked with Hex-Rays (which lost the float
// arguments and the stack arguments of 0x140769240).
//
// Deferred (see work/manifest/batch_448.json): 0x140762e10 (25.6 KB render
// state machine, Hex-Rays local allocation failed) and 0x140769700
// (4.9 KB particle descriptor builder, 25 warnings, float/NaN heavy).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_448_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void sub_140ac6080(void* exc, const char* what);                      // std::runtime_error(const char*)
void sub_140ac61e0(void* exc);                                        // ~runtime_error()

// game code
std::uint32_t sub_1407a98f0(void* src);                           // point x (float bits in eax)
std::uint32_t sub_1407a9970(void* src);                           // point y (float bits in eax)
std::uint32_t sub_1407a7e70(void* buffer, std::uint32_t offset);  // float bits in eax
float sub_14075f480(std::uint64_t from_xy, std::uint64_t to_xy);
std::uint64_t sub_14077abe0(void* self, std::uint32_t id, float x, float y, float angle,
                            float dist, std::int32_t z0, std::int32_t z1, std::uint64_t a5,
                            std::uint64_t a7);
std::uint64_t sub_14077bdc0(void* self, std::uint32_t id, float x, float y, float angle,
                            float dist, std::int32_t z0, std::int32_t z1, std::uint64_t a5,
                            std::uint64_t a6, std::uint64_t a7);
std::int32_t sub_14075f4c0(void* gen, std::int32_t lo, std::int32_t hi);
std::int32_t sub_140779ed0(void* functor);  // lambda invoker (address only)
}

namespace gt::world {

namespace {

using b448::FnManager;
using b448::FnRaw;
using b448::PointSource;
using PtrFn = void* (*)(void*);
using I32Fn = std::int32_t (*)(void*);

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140ac6080(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

inline float AsFloat(std::uint32_t bits) { return __builtin_bit_cast(float, bits); }

// bt r64, r64 (index taken modulo 64)
inline bool Bit(std::uint64_t mask, std::uint32_t idx) { return ((mask >> (idx & 63u)) & 1u) != 0; }

// 0x14076927e / 0x14076943c / 0x140769581: target point packed first,
// then launch point; call order target.x, target.y, launch.x, launch.y.
float PackedAngle(PointSource* launch, PointSource* target) {
    std::uint64_t t = sub_1407a98f0(target);
    t |= static_cast<std::uint64_t>(sub_1407a9970(target)) << 32;
    std::uint64_t l = sub_1407a98f0(launch);
    l |= static_cast<std::uint64_t>(sub_1407a9970(launch)) << 32;
    return sub_14075f480(t, l);
}

// 0x1407692c0
float Distance(PointSource* launch, PointSource* target) {
    float xl = AsFloat(sub_1407a98f0(launch));
    float xt = AsFloat(sub_1407a98f0(target));
    float dx = xl - xt;
    float yl = AsFloat(sub_1407a9970(launch));
    float yt = AsFloat(sub_1407a9970(target));
    float dy = yl - yt;
    return __builtin_sqrtf(dx * dx + dy * dy);
}

struct FnTempGuard {
    FnRaw* fn;
    ~FnTempGuard() {
        if (fn->manager != nullptr) fn->manager(fn, fn, 3);
    }
};

}  // namespace

// 0x140769240
std::uint64_t PetLaunchDispatch_140769240(void* self, std::uint32_t id, PointSource* launch,
                                          PointSource* target, std::uint64_t a5,
                                          std::uint64_t a6, std::uint64_t a7) {
    float angle;
    float dist;
    float x;
    float y;
    float* p;
    void* buf;

    if (id == 0xedu || id == 0xbeu) goto full;
    if (id == 0x7au) goto full;
    if ((id | 0x80u) == 0xbcu) goto full;
    if ((id | 1u) == 0xbbu) goto full;
    if (id > 0x8fu) {
        std::uint32_t t = id - 0x9au;
        if (t > 0x1eu) goto check_e9;
        if (Bit(0x50300207ull, t)) goto full;
        goto direct_6f;
    }
    if (id > 0x58u) {
        if (Bit(0x41208004304821ull, id - 0x59u)) goto full;
        goto direct_6f;
    }
    {
        std::uint32_t t = id - 0xau;
        if (t > 0x3au) goto direct_43;
        if (Bit(0x428a40200000801ull, t)) goto full;
    }
check_e9:  // 0x140769570
    if (id == 0xe9u || id == 0x23u) {
        angle = PackedAngle(launch, target);
        dist = 0.0f;
        goto buffer_read;
    }
    dist = 0.0f;
    angle = 0.0f;
    goto direct_read;

full:
    angle = PackedAngle(launch, target);
    dist = Distance(launch, target);

buffer_read:  // 0x140769320
    buf = launch->buffer;
    if (buf == nullptr) goto direct_read;
    x = AsFloat(sub_1407a7e70(buf, launch->offset));
    buf = launch->buffer;
    if (buf == nullptr) {  // 0x14076960c
        p = launch->direct;
        if (p == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140ca5710));
        y = p[1];
        goto dispatch_6f;
    }
    y = AsFloat(sub_1407a7e70(buf, launch->offset + 4u));
    goto dispatch_6f;

direct_read:  // 0x1407694f0
    p = launch->direct;
    if (p == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140ca5710));
    x = p[0];
    y = p[1];
    goto dispatch_6f;

direct_6f:  // 0x14076952a
    p = launch->direct;
    if (p == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140ca5710));
    x = p[0];
    y = p[1];
    dist = 0.0f;
    angle = 0.0f;
    if (id > 0x6fu) goto call_bdc0;
    goto bits_44;

direct_43:  // 0x1407695f0
    p = launch->direct;
    if (p == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140ca5710));
    x = p[0];
    y = p[1];
    dist = 0.0f;
    angle = 0.0f;
    goto dispatch_43;

dispatch_6f:  // 0x14076935f
    if (id > 0x6fu) {
        if (id == 0xe0u) goto call_abe0;
        goto call_bdc0;
    }
dispatch_43:  // 0x140769368
    if (id > 0x43u) goto bits_44;
    if (id > 0x33u) goto call_bdc0;
    if (Bit(0x8000000080003ull, id)) goto call_abe0;
    goto call_bdc0;

bits_44:  // 0x140769550
    if (Bit(0xa02008009c1ull, id - 0x44u)) goto call_abe0;
    goto call_bdc0;

call_abe0:  // 0x14076938e
    return sub_14077abe0(self, id, x, y, angle, dist, 0, 0, a5, a7);
call_bdc0:  // 0x140769494
    return sub_14077bdc0(self, id, x, y, angle, dist, 0, 0, a5, a6, a7);
}

// 0x140769680: owner holds a std::function at +0x70 (manager +0x80,
// invoker +0x88) that yields the Particle91 camera owner.
void* Particle91CameraOwner_140769680(char** owner) {
    char* o = *owner;
    if (o == nullptr || GB_FIELD(void*, o, 0x80) == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140ca5278));
    return GB_FIELD(PtrFn, o, 0x88)(o + 0x70);
}

// 0x14076aa30: value from the generator std::function at +0x90 (manager
// +0xa0, invoker +0xa8) modulo 256 while a temporary lambda functor
// capturing self is alive; otherwise 0x14075f4c0(self + 0x50, 0, 0x100).
std::int32_t NextByte_14076aa30(char* self) {
    if (GB_FIELD(void*, self, 0xa0) == nullptr) return sub_14075f4c0(self + 0x50, 0, 0x100);
    FnRaw tmp;
    tmp.data[0] = self;
    tmp.data[1] = nullptr;
    tmp.manager = GB_G(FnManager, 0x140ca6780);  // &sub_140779ad0
    tmp.invoker = reinterpret_cast<void*>(&sub_140779ed0);
    FnTempGuard guard{&tmp};
    std::int32_t r = GB_FIELD(I32Fn, self, 0xa8)(self + 0x90);
    return r % 256;
}

}  // namespace gt::world

GB_HOOK(0x140769240, gt::world::PetLaunchDispatch_140769240)
GB_HOOK(0x140769680, gt::world::Particle91CameraOwner_140769680)
GB_HOOK(0x14076aa30, gt::world::NextByte_14076aa30)
