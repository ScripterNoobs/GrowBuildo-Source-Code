// Batch gt-0506 (index 505): 0x1408811f0 .. 0x1408812b0.
//
// 0x1408811f0 (subsystem "audio"): stores two floats (+0x20/+0x24) and an int
//   (+0x28) into the target, then queries a "human music timing owner" made of
//   three std::function objects and stores convert(now()) + 1500 at +0x2c.
//   Missing functions throw std::invalid_argument("Human music timing owner
//   unavailable"); an empty std::function at call time ends in
//   std::__throw_bad_function_call (0x140b99cb0) exactly like the original.
//   Callers: 0x1407ef268, 0x1408e160c (args: rcx, xmm1, xmm2, r9d, [rsp+0x20]).
//
// 0x1408812b0 (subsystem "world"): per-frame update of a build/hand-spot
//   record. All fields are read/written through the bounds-checked hand-spot
//   accessors 0x1407ca770 (read u32 bits) / 0x1407ca810 (write u32 bits); the
//   storage is *(self+0x1200) or self. Translated from the disassembly
//   (Hex-Rays dropped most arguments of 0x14077abe0 and the float bit casts).
//   Context `ctx` (rdx): +0x80 std::function<particle-owner*()> ("Build particle
//   owner"), +0xa8 random generator used by 0x14075f560 (float range),
//   +0x108 std::function<actor*(uint32&)> ("Build facing actor").
#include <bit>
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_505_types.hpp"

extern "C" {
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* e, const char* what);                   // std::invalid_argument(const char*)
void sub_140ac61e0(void* e);                                     // ~invalid_argument
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call

std::uint32_t sub_1407ca770(void* rec, std::uint32_t off);              // hand-spot field read (u32 bits)
void sub_1407ca810(void* rec, std::uint32_t off, std::uint32_t bits);  // hand-spot field write
float sub_14075f560(void* rng, float lo, float hi);                     // random float in range
void sub_1405c0f30(float* value, float target, float step);
void* sub_14077abe0(void* owner, std::int32_t id, float x, float y, std::int32_t a5, float a6,
                    std::int32_t a7, std::int32_t a8, void* rng, void* a10);
float atan2f(float y, float x);  // original CRT import thunk 0x1409e14d0
}

namespace gt::world {
namespace {

using gt::batch505::MusicTimingFns;
using gt::batch505::RawFn;
using ActorFn = std::uint8_t* (*)(void*, std::uint32_t*);  // ctx+0x108 std::function invoker
using OwnerFn = void* (*)(void*);                          // ctx+0x80 std::function invoker

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// __cxa_allocate_exception + std::invalid_argument(msg) + __cxa_throw with the
// typeinfo loaded from the slot at 0x140d06aa0; the exception object is freed
// if the constructor throws (original landing pad).
[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

inline std::uint8_t* Storage(std::uint8_t* rec) {
    std::uint8_t* p = GB_FIELD(std::uint8_t*, rec, 0x1200);
    return p != nullptr ? p : rec;
}
inline float RdF(std::uint8_t* rec, std::uint32_t off) { return std::bit_cast<float>(sub_1407ca770(rec, off)); }
inline void WrF(std::uint8_t* rec, std::uint32_t off, float v) {
    sub_1407ca810(rec, off, std::bit_cast<std::uint32_t>(v));
}
inline bool IsKind6f4(std::uint8_t* rec) { return (sub_1407ca770(rec, 0) & 0xffff0000u) == 0x6f40000u; }

[[noreturn]] void ThrowParticleOwner() { ThrowInvalidArgument(GB_GP(const char, 0x140cc74e8)); }

}  // namespace

// 0x1408811f0
std::uint32_t sub_1408811f0(std::uint8_t* self, float a, float b, std::int32_t c, MusicTimingFns* fns) {
    GB_FIELD(std::int32_t, self, 0x28) = c;
    GB_FIELD(float, self, 0x20) = a;
    GB_FIELD(float, self, 0x24) = b;
    if (fns->begin.manager == nullptr || fns->now.manager == nullptr || fns->convert.manager == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cc7068));  // "Human music timing owner unavailable"
    reinterpret_cast<void (*)(RawFn*)>(fns->begin.invoker)(&fns->begin);
    if (fns->now.manager == nullptr) sub_140b99cb0();
    std::int32_t t = reinterpret_cast<std::int32_t (*)(RawFn*)>(fns->now.invoker)(&fns->now);
    if (fns->convert.manager == nullptr) sub_140b99cb0();
    std::uint32_t r =
        reinterpret_cast<std::uint32_t (*)(RawFn*, std::int32_t*)>(fns->convert.invoker)(&fns->convert, &t) + 1500u;
    GB_FIELD(std::uint32_t, self, 0x2c) = r;
    return r;
}

// 0x1408812b0
void sub_1408812b0(std::uint8_t* self, std::uint8_t* ctx) {
    float a_e90 = RdF(self, 0xe90);
    float a_ddc = RdF(self, 0xddc);
    std::uint8_t* p = Storage(self);
    float y7;
    if (p[0xe24] == 9 || p[0xea1] != 0) {
        y7 = a_ddc - 7.0f;
    } else {
        bool up = a_ddc > a_e90;
        p[0xe10] = up;
        float dfc = RdF(self, 0xdfc);
        y7 = a_ddc - 7.0f;
        float off = (a_e90 < a_ddc) ? 14.0f : 0.0f;
        WrF(self, 0xe98, dfc + (off + y7));
        float t = RdF(self, 0xde0) - 12.0f;
        WrF(self, 0xe9c, RdF(self, 0xe00) + t);
        std::uint32_t id = sub_1407ca770(self, 0x111c);
        if (id != 0) {
            if (GB_FIELD(void*, ctx, 0x118) == nullptr)
                ThrowInvalidArgument(GB_GP(const char, 0x140cc74c8));  // "Build facing actor unavailable"
            std::uint32_t key = id;
            std::uint8_t* actor =
                GB_FIELD(ActorFn, ctx, 0x120)(ctx + 0x108, &key);
            actor[0x85] = up;
        }
        p = Storage(self);
    }

    float off2 = static_cast<float>(static_cast<std::int32_t>(-static_cast<std::uint32_t>(p[0xe10]) & 0xeu));
    float e14 = RdF(self, 0xde0) - 14.0f;
    bool kind = IsKind6f4(self);
    float base_x = off2 + y7;
    float tx = a_e90;
    float ty;
    if (!kind || (Storage(self)[0xdd6] & 1) != 0) {
        void* rng = ctx + 0xa8;
        tx = sub_14075f560(rng, a_e90 - 16.0f, a_e90 + 16.0f);
        float v = RdF(self, 0xe94);
        ty = sub_14075f560(rng, v - 16.0f, v + 16.0f);
    } else {
        ty = RdF(self, 0xe94);
    }
    float dx = tx - base_x;
    float dy = ty - e14;
    float ang = atan2f(dy, dx) * 180.0f;
    ang = ang / 3.14159f - 90.0f;
    if (IsKind6f4(self)) {
        std::uint8_t* q = Storage(self);
        if ((q[0xdd6] & 1) == 0) {
            if (q[0xe10] != 0) ang = -ang;
            ang = ang + 45.0f;
        }
    }
    while (0.0f > ang) ang = ang + 360.0f;
    while (ang >= 360.0f) ang = ang - 360.0f;
    float d2 = dy * dy + dx * dx;

    std::uint32_t e58 = sub_1407ca770(self, 0xe58);
    float dt = RdF(self, 0xea8);
    sub_1405c0f30(reinterpret_cast<float*>(&e58), 0.0f, dt * 300.0f);
    sub_1407ca810(self, 0xe58, e58);
    float s = __builtin_sqrtf(d2) / 48.0f;
    float speed = (0.01f > s) ? 0.01f : s;
    float e94 = RdF(self, 0xe94);
    std::uint8_t dir = (e14 > e94) ? 1 : 2;
    Storage(self)[0xe60] = dir;
    WrF(self, 0xe54, ang);
    WrF(self, 0xe34, speed);
    sub_1407ca810(self, 0xe30, 0x3f800000u);  // 1.0f

    if (!IsKind6f4(self) || (Storage(self)[0xdd6] & 1) != 0) {
        void* rng = ctx + 0xa8;
        WrF(self, 0xe48, sub_14075f560(rng, -2.0f, 1.0f));
        WrF(self, 0xe50, sub_14075f560(rng, -2.0f, 1.0f));
    } else {
        sub_1407ca810(self, 0xe48, 0);
        sub_1407ca810(self, 0xe50, 0);
    }
    {
        float cur = RdF(self, 0xe44);
        float step = RdF(self, 0xea8) * 100.0f;
        float tgt = RdF(self, 0xe48);
        float nv;
        if (cur > tgt) {
            float c = cur - step;
            nv = (tgt > c) ? tgt : c;
        } else {
            float c = cur + step;
            nv = (tgt < c) ? tgt : c;
        }
        WrF(self, 0xe44, nv);
    }
    {
        float cur = RdF(self, 0xe4c);
        float step = 100.0f * RdF(self, 0xea8);
        float tgt = RdF(self, 0xe50);
        float nv;
        if (cur > tgt) {
            float c = cur - step;
            nv = (tgt > c) ? tgt : c;
        } else {
            float c = cur + step;
            nv = (tgt < c) ? tgt : c;
        }
        WrF(self, 0xe4c, nv);
    }

    float acc = RdF(self, 0xea8);
    float sum = RdF(self, 0xe2c) + acc;
    float v = (0.2f < sum) ? 0.2f : sum;
    WrF(self, 0xe2c, v);
    if (v >= 0.05f) {
        for (;;) {
            std::uint8_t* q = Storage(self);
            if (q[0xe11] != 0) {
                v = v - 0.05f;
            } else {
                bool plain = true;
                if ((GB_FIELD(std::uint32_t, q, 0) & 0xffff0000u) == 0x6f40000u) plain = (q[0xdd6] & 1) != 0;
                if (GB_FIELD(void*, ctx, 0x90) == nullptr) ThrowParticleOwner();
                void* owner = GB_FIELD(OwnerFn, ctx, 0x98)(ctx + 0x80);
                void* rng = ctx + 0xa8;
                if (plain) {
                    sub_14077abe0(owner, 1, tx, ty, 0, 1.0f, 0, 0, rng, nullptr);
                } else {
                    float px = RdF(self, 0xe90);
                    float py = RdF(self, 0xe94);
                    sub_14077abe0(owner, 0x58, px, py, 0, 1.0f, 0, 0, rng, nullptr);
                    WrF(self, 0xe2c, RdF(self, 0xe2c) - 0.05f);
                }
                // both paths re-read the field (0x1408817a4)
                v = RdF(self, 0xe2c) - 0.05f;
            }
            std::uint32_t bits = std::bit_cast<std::uint32_t>(v);
            Storage(self)[0xe2c] = static_cast<std::uint8_t>(bits);
            Storage(self)[0xe2d] = static_cast<std::uint8_t>(bits >> 8);
            Storage(self)[0xe2e] = static_cast<std::uint8_t>(bits >> 16);
            Storage(self)[0xe2f] = static_cast<std::uint8_t>(bits >> 24);
            if (!(v >= 0.05f)) {
                acc = RdF(self, 0xea8);
                break;
            }
        }
    }
    float tot = acc + RdF(self, 0xe68);
    WrF(self, 0xe68, tot);
    if (tot > 0.5f) Storage(self)[0xe24] = 0;
}

}  // namespace gt::world

GB_HOOK(0x1408811f0, gt::world::sub_1408811f0)
GB_HOOK(0x1408812b0, gt::world::sub_1408812b0)
