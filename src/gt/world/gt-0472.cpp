// Batch gt-0472 (index 471): gt-app functions 0x1407d7310..0x1407d835b
// (subsystem "world / tiles / rendering").  Three per-item effect emitters
// called from 0x14081bda8 / 0x14081c469 / 0x14081d0fd.  Each one looks at the
// item record (renderer data block, +0x1200 = optional redirect pointer used
// instead of the block when non-null), fetches a target object through a
// std::function and calls sub_14077abe0 with a particle/effect id, two
// positions and the bundle of three std::function objects at ctx+0x28.
//
// Translated from the objdump of out/base.exe (Hex-Rays drops the float
// arguments of these functions and of every sub_14077abe0 call, so the
// disassembly is the reference for argument order and FP order).
//
// Observed layouts (GB_FIELD, no owner header yet):
//   item record:  +0x00 u16 id (0x12d4), +0x06 u16 id (0x8ac / 0x498),
//                 +0x0c u16 id (0x6e2 / 0x1310), +0xdd6 u8 flags (bit 0),
//                 +0xe0d u8, +0xe0f u8, +0xe10 u8 side, +0xe12 u8, +0xe24 u8,
//                 +0x1150 u8 flags (bit 0), +0x1200 redirect pointer.
//                 sub_1407ca770(obj, off) returns the raw dword at +off.
//   ctx (owner):  +0x08 std::function<void*()> (_Any_data +0x08, manager +0x18,
//                 invoker +0x20), +0x28 three-std::function bundle.
//   std::function<float()> / <void()> passed by pointer: manager +0x10,
//                 invoker +0x18.
#include <bit>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140ac6080(void* e, const char* what);                    // std::invalid_argument::invalid_argument(const char*)
void sub_140ac61e0(void* e);                                      // std::invalid_argument::~invalid_argument
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call

// original code
std::uint32_t sub_1407ca770(void* obj, std::uint32_t off);        // raw dword at (redirect ?: obj) + off
std::uint64_t sub_14077abe0(void* self, std::int32_t id, float f0, float f1, float f2, float f3, float f4,
                            std::int32_t b, void* fns3, std::uint64_t zero);
std::int32_t sub_14075f4c0(void* fns3, std::uint32_t a, std::int32_t b);
float sub_14075f560(void* fns3, float a, float b);
float sub_1407a5c00(std::int32_t id, void* fn);
float sub_1407a5c90(void* fn);
}

namespace gt::world {
namespace {

// Releases an allocated exception if its constructor throws (cleanup pad).
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// throw std::invalid_argument(msg) with the original typeinfo/destructor.
[[noreturn]] __attribute__((noinline)) void ThrowInvalidArgument(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140ac6080(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

inline char* Rec(char* self) {
    char* r = GB_FIELD(char*, self, 0x1200);
    return r != nullptr ? r : self;
}

inline float Prop(char* obj, std::uint32_t off) { return std::bit_cast<float>(sub_1407ca770(obj, off)); }

inline float AbsF(float f) { return std::bit_cast<float>(std::bit_cast<std::uint32_t>(f) & 0x7fffffffu); }

// std::function<void*()> at ctx+0x08.
inline bool OwnerEmpty(char* ctx) { return GB_FIELD(void*, ctx, 0x18) == nullptr; }
inline void* OwnerCall(char* ctx) {
    return reinterpret_cast<void* (*)(void*)>(GB_FIELD(void*, ctx, 0x20))(ctx + 0x8);
}

// std::function<float()> / <void()> by pointer.
inline bool FnEmpty(char* fn) { return GB_FIELD(void*, fn, 0x10) == nullptr; }
inline float FnCallF(char* fn) { return reinterpret_cast<float (*)(void*)>(GB_FIELD(void*, fn, 0x18))(fn); }
inline void FnCallV(char* fn) { reinterpret_cast<void (*)(void*)>(GB_FIELD(void*, fn, 0x18))(fn); }

}  // namespace

// 0x1407d7310: paired clothing (record id +0x0c == 0x6e2 or 0x1310).
// Returns *state, or 1 when the 0x1310 effect was emitted.
std::uint32_t sub_1407d7310(char* self, const std::uint32_t* state, float a3, float a4, float a5, char* ctx) {
    std::uint32_t v = *state;
    char* rec = Rec(self);
    std::uint16_t t = GB_FIELD(std::uint16_t, rec, 0xc);
    if (t == 0x6e2) {
        if (GB_FIELD(std::uint8_t, rec, 0xe0d) != 0) return v;
        if ((GB_FIELD(std::uint8_t, rec, 0xdd6) & 1) != 0) return v;
        if (GB_FIELD(std::uint8_t, rec, 0xe0f) == 0) {
            float f = Prop(self, 0xeac);
            if (!(f > 0.0f)) return v;
            if (v != 1) return v;
        } else if (v != 1) {
            return v;
        }
        if (OwnerEmpty(ctx)) ThrowInvalidArgument("Paired clothing world owner unavailable");
        void* target = OwnerCall(ctx);
        float cx = (a3 + a4) * 0.5f;
        float by = a5 - 4.0f;
        std::uint8_t side = GB_FIELD(std::uint8_t, Rec(self), 0xe10);
        float ed0 = Prop(self, 0xed0);
        float x = static_cast<float>(1 - 2 * static_cast<std::int32_t>(side)) * ed0 + cx;
        float y = Prop(self, 0xed4) + by;
        float de4 = Prop(self, 0xde4);
        float de8 = Prop(self, 0xde8);
        sub_14077abe0(target, 0x52, x, y, de4, de8, 0.0f, 0, ctx + 0x28, 0);

        std::uint8_t side2 = GB_FIELD(std::uint8_t, Rec(self), 0xe10);
        if (OwnerEmpty(ctx)) sub_140b99cb0();
        void* target2 = OwnerCall(ctx);
        std::uint8_t side3 = GB_FIELD(std::uint8_t, Rec(self), 0xe10);
        cx = static_cast<float>(((-static_cast<std::int32_t>(side2)) & 0x12) - 9) + cx;
        float ed0b = Prop(self, 0xed0);
        float x2 = static_cast<float>(1 - 2 * static_cast<std::int32_t>(side3)) * ed0b + cx;
        float y2 = Prop(self, 0xed4) + by;
        float de8b = Prop(self, 0xde8);
        float de4b = Prop(self, 0xde4);
        sub_14077abe0(target2, 0x52, x2, y2, de4b, de8b, 0.0f, 0, ctx + 0x28, 0);

        v = *state;
        rec = Rec(self);
        if (GB_FIELD(std::uint16_t, rec, 0xc) != 0x1310) return v;
    } else if (t != 0x1310) {
        return v;
    }

    // record id 0x1310
    if (GB_FIELD(std::uint8_t, rec, 0xe0d) != 0) return v;
    if ((GB_FIELD(std::uint8_t, rec, 0xdd6) & 1) != 0) return v;
    if (GB_FIELD(std::uint8_t, rec, 0xe0f) == 0) {
        float f = Prop(self, 0xeac);
        if (v != 1) return v;
        if (!(f > 0.0f)) return v;
    } else if (v != 1) {
        return v;
    }
    if (OwnerEmpty(ctx)) ThrowInvalidArgument("Paired clothing world owner unavailable");
    std::uint8_t sideA = GB_FIELD(std::uint8_t, Rec(self), 0xe10);
    void* t1 = OwnerCall(ctx);
    float de8 = Prop(self, 0xde8);
    float ed4 = Prop(self, 0xed4);
    float de4 = Prop(self, 0xde4);
    float cx = (a3 + a4) * 0.5f;
    float ed0 = Prop(self, 0xed0);
    float by = a5 - 12.0f;
    std::uint8_t sideB = GB_FIELD(std::uint8_t, Rec(self), 0xe10);
    float off = sideA != 0 ? 10.0f : 9.0f;
    float bx = off + cx;
    float x = static_cast<float>(1 - 2 * static_cast<std::int32_t>(sideB)) * ed0 + bx;
    float y = ed4 + by;
    sub_14077abe0(t1, 0xee, x, y, de4, de8, 1.0f, 0, ctx + 0x28, 0);

    if (OwnerEmpty(ctx)) sub_140b99cb0();
    void* t2 = OwnerCall(ctx);
    bx = bx - 20.0f;
    std::uint8_t sideC = GB_FIELD(std::uint8_t, Rec(self), 0xe10);
    float ed0b = Prop(self, 0xed0);
    float x2 = static_cast<float>(1 - 2 * static_cast<std::int32_t>(sideC)) * ed0b + bx;
    float y2 = Prop(self, 0xed4) + by;
    float de8b = Prop(self, 0xde8);
    float de4b = Prop(self, 0xde4);
    sub_14077abe0(t2, 0xee, x2, y2, de4b, de8b, 1.0f, 0, ctx + 0x28, 0);
    return 1;
}

// 0x1407d79c0: shoes (record id +0x06 == 0x8ac, then 0x498).
void sub_1407d79c0(char* self, std::uint8_t flag, std::int32_t a3, std::int32_t a4, float a5, float a6,
                   const float* a7, char* ctx, char* quality) {
    char* rec = Rec(self);
    std::uint32_t t = GB_FIELD(std::uint16_t, rec, 0x6);
    if (t == 0x8ac) {
        if ((GB_FIELD(std::uint8_t, rec, 0xdd6) & 1) != 0) return;
        if (GB_FIELD(std::uint8_t, rec, 0xe12) != 0) return;
        float de8 = Prop(self, 0xde8);
        float de4 = Prop(self, 0xde4);
        float s = AbsF(de4) + AbsF(de8);
        if (!((s > 0.0f) && (flag & 1) != 0)) {
            if (a3 != 1) return;
        }
        float y = *a7 - 8.0f;
        float x;
        if (GB_FIELD(std::uint8_t, Rec(self), 0xe10) != 0)
            x = a6 + 4.0f;
        else
            x = a5 - 4.0f;
        if (OwnerEmpty(ctx)) ThrowInvalidArgument("Shoes8ac world owner unavailable");
        void* target = OwnerCall(ctx);
        sub_14077abe0(target, 0x14, x, y, 270.0f, 0.0f, 0.0f, 0, ctx + 0x28, 0);
        t = GB_FIELD(std::uint16_t, Rec(self), 0x6);
    }
    if (t != 0x498) return;

    float de8 = Prop(self, 0xde8);
    float de4 = Prop(self, 0xde4);
    float s = AbsF(de4) + AbsF(de8);
    if (!(s > 0.0f)) return;
    if (a4 != 0) return;
    if (FnEmpty(quality)) ThrowInvalidArgument("Shoes498 quality owner unavailable");
    float q = FnCallF(quality);
    if (!(q > 0.1f)) return;
    rec = Rec(self);
    if ((GB_FIELD(std::uint8_t, rec, 0xdd6) & 1) != 0) return;
    if (GB_FIELD(std::uint8_t, rec, 0xe12) != 0) return;
    if ((GB_FIELD(std::uint8_t, rec, 0x1150) & 1) != 0) return;
    float d = a6 - a5;
    float m1 = 0.1f * d;
    float m2 = 0.75f * d;
    float off1 = m1;
    float off2 = m2;
    if (GB_FIELD(std::uint8_t, rec, 0xe10) != 0) off1 = m2;
    char* bundle = ctx + 0x28;

    if (FnEmpty(quality)) sub_140b99cb0();
    q = FnCallF(quality);
    if (q > 0.5f || sub_14075f4c0(bundle, 0, 2) == 0) {
        float x = a5 + off1;
        if (OwnerEmpty(ctx)) ThrowInvalidArgument("Shoes498 first world owner unavailable");
        void* target = OwnerCall(ctx);
        sub_14077abe0(target, 0x2b, x, *a7, 0.0f, -1.0f, 0.0f, 0, bundle, 0);
    }
    if (GB_FIELD(std::uint8_t, Rec(self), 0xe10) != 0) off2 = m1;
    if (FnEmpty(quality)) sub_140b99cb0();
    q = FnCallF(quality);
    if (!(q > 0.5f)) {
        if (sub_14075f4c0(bundle, 0, 2) != 0) return;
    }
    float x = a5 + off2;
    if (OwnerEmpty(ctx)) ThrowInvalidArgument("Shoes498 second world owner unavailable");
    void* target = OwnerCall(ctx);
    sub_14077abe0(target, 0x2b, x, *a7, 0.0f, -1.0f, 0.0f, 0, bundle, 0);
}

// 0x1407d7f20: hat (record id +0x00 == 0x12d4).
void sub_1407d7f20(char* self, std::int32_t a2, const float* a3, char* a4, float* out5, char* ctx, char* tick,
                   char* fn8, std::uint8_t* out9) {
    char* rec = Rec(self);
    if (GB_FIELD(std::uint16_t, rec, 0x0) != 0x12d4) return;
    if (a2 != 0) return;
    if (GB_FIELD(std::uint8_t, rec, 0xe24) == 6) return;
    if (FnEmpty(tick)) ThrowInvalidArgument("Hat231 tick owner unavailable");
    char* bundle = ctx + 0x28;
    float r0 = sub_14075f560(bundle, -2.0f, 2.0f);
    float q0 = sub_1407a5c00(0x708, tick);
    std::uint32_t wbits = sub_1407ca770(a4, 0xde0);
    float v = *a3;
    if (!FnEmpty(fn8)) FnCallV(fn8);
    float w = std::bit_cast<float>(wbits);
    if (8388608.0f > AbsF(w)) {
        // inlined floorf: truncate, step down when above, keep the sign bit.
        float fi = static_cast<float>(static_cast<std::int32_t>(w));
        if (!(fi <= w)) fi = fi - 1.0f;
        w = std::bit_cast<float>(std::bit_cast<std::uint32_t>(fi) | (wbits & 0x80000000u));
    }
    float tv = sub_1407a5c90(tick);
    float y = (w - 34.0f) + (tv + tv);
    float x = (r0 + (v - 9.0f)) + (q0 + q0);
    float r1 = sub_14075f560(bundle, -2.0f, 2.0f);
    *out5 = r1;
    *out9 = 1;
    float q1 = sub_1407a5c00(0x708, tick);

    if (OwnerEmpty(ctx)) ThrowInvalidArgument("Hat231 world owner unavailable");
    void* target = OwnerCall(ctx);
    sub_14077abe0(target, 0xe7, x, y, 0.0f, 1.0f, 0.0f, 0, bundle, 0);

    float x2 = 16.0f + x;
    if (OwnerEmpty(ctx)) sub_140b99cb0();
    target = OwnerCall(ctx);
    sub_14077abe0(target, 0xe7, x2, y, 0.0f, 1.0f, 0.0f, 0, bundle, 0);

    float x3 = ((4.0f + *out5) + (q1 + q1)) * -0.5f + v;
    float y3 = y - 2.0f;
    if (OwnerEmpty(ctx)) sub_140b99cb0();
    target = OwnerCall(ctx);
    sub_14077abe0(target, 0xe7, x3, y3, 0.0f, 1.0f, 0.0f, 0, bundle, 0);

    float x4 = x3 + 8.0f;
    if (OwnerEmpty(ctx)) sub_140b99cb0();
    target = OwnerCall(ctx);
    sub_14077abe0(target, 0xe7, x4, y3, 0.0f, 1.0f, 0.0f, 0, bundle, 0);
}

}  // namespace gt::world

GB_HOOK(0x1407d7310, gt::world::sub_1407d7310)
GB_HOOK(0x1407d79c0, gt::world::sub_1407d79c0)
GB_HOOK(0x1407d7f20, gt::world::sub_1407d7f20)
