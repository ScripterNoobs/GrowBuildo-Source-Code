// Batch gt-0447 (work/batches.json index 446): 0x140757f60 .. 0x14075faf0.
// Translated from rebuild-asm/text/chunks/140757f60.asm (lines 4099..6330);
// Hex-Rays (ida-full) was used as a hint only.
//
// Converted here (11 of 16):
//  * 0x14075d420 / 0x14075d620: queries over the 0xd0-byte info object that
//    0x14075c3c0 builds for a 0xf8-stride element (id at +0x0c compared with a
//    caller id, then searched in the int32 vector at +0x70);
//  * 0x14075ef80: step an angle in degrees towards a target by at most `step`
//    with 0/360 wrap;
//  * 0x14075f020: float multiply with explicit NaN/Inf handling;
//  * 0x14075f120: builds a request from fields of its source object, calls
//    0x1407e1890 with an empty std::function, copies four values back;
//  * 0x14075f3f0: step a float towards a target by `step` (throws
//    "Original target float storage unavailable" for a null pointer);
//  * 0x14075f480: atan2f(a.y - b.y, a.x - b.x) * 180 / pi;
//  * 0x14075f4c0 / 0x14075f560: random int / float in a range from a source
//    with optional std::function overrides, else the global 48-bit LCG;
//  * 0x14075f610 / 0x14075f7b0: reset and per-frame step of a 0xbc-byte
//    state object.
// The five large functions (0x140757f60, 0x140759ef0, 0x14075c3c0,
// 0x14075d7d0, 0x14075faf0) are not converted in this pass (see manifest).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_446_types.hpp"

using gt::batch446::IdHolder24;
using gt::batch446::MotionStateBC;
using gt::batch446::RandomSource;
using gt::batch446::RequestF120;
using gt::batch446::RequestSourceF120;
using gt::batch446::ResultF120;
using gt::batch446::Tile248;
using gt::batch446::TileInfoD0;
using gt::batch446::TileVectorOwner;
using gt::batch446::Vec2fF480;
using gt::enet::RawStdFunction;
using gt::enet::RawString;

extern "C" {
// runtime
void* sub_140af2120(std::uint64_t size);                                   // __cxa_allocate_exception
void sub_140af2410(void* e);                                               // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140af1ff0(void* p, std::uint64_t size);                           // operator delete(void*, size_t)
void sub_140acf650(RawString* s);                                          // basic_string::_M_dispose
float atan2f(float y, float x);                                            // CRT import thunk 0x1409e14d0

// original code
void sub_140ac6080(void* e, const char* what);                             // runtime_error-like ctor
void sub_140ac61e0(void* e);                                               // its destructor
void sub_14075c3c0(TileInfoD0* out, Tile248* tile);                        // builds the 0xd0 info object
void sub_1407e1890(RequestF120* req, ResultF120* out, RawStdFunction* cb);
}

namespace {

inline void StrFreeInline(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Destroys a string on unwinding (calls the out-of-line _M_dispose).
struct StrGuard {
    RawString* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Destroys a local std::function (manager op 3) on scope exit.
struct FuncGuard {
    RawStdFunction* f;
    ~FuncGuard() {
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
};

// Frees ResultF120's vector storage on unwinding only.
struct ResultVecGuard {
    ResultF120* r;
    bool armed;
    ~ResultVecGuard() {
        if (armed && r->vec_begin_40 != nullptr)
            sub_140af1ff0(r->vec_begin_40,
                          static_cast<std::uint64_t>(r->vec_cap_50 - r->vec_begin_40));
    }
};

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// Inline destruction of the 0xd0 info object as emitted by both callers:
// vector storage, then the strings at +0x50, +0x30, +0x10.
inline void DestroyTileInfo(TileInfoD0* t) {
    std::int32_t* b = t->ids_begin_70;
    if (b != nullptr)
        sub_140af1ff0(b, static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(t->ids_cap_80) -
                                                    reinterpret_cast<std::uintptr_t>(b)));
    StrFreeInline(&t->str_50);
    StrFreeInline(&t->str_30);
    StrFreeInline(&t->str_10);
}

// Global 48-bit LCG (state at *(0x140d04bc0)); returns state >> 17.
inline std::uint64_t LcgNext() {
    std::uint64_t* st = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (0x5deece66dull * *st + 0xb) & 0xffffffffffffull;
    *st = v;
    return v >> 17;
}

template <typename Sig>
inline Sig* Invoker(const RawStdFunction* f) {
    return reinterpret_cast<Sig*>(f->invoker);
}

inline std::uint32_t Bits(float f) { return __builtin_bit_cast(std::uint32_t, f); }
inline float FromBits(std::uint32_t u) { return __builtin_bit_cast(float, u); }

}  // namespace

namespace gt::world {

// 0x14075d420: resolve the element (itself when kind_1c == 3, otherwise the
// owner's element index_18, or owner->index_e8 clamped at 0 when that is 0),
// build its info object and test `id` against it.  Returns 0 when the element
// is missing, 1 when flags_1a bit 0x80 is set or the info id equals `id`, else
// `id` with its low byte replaced by "found in the id vector" (setnz bl).
std::uint32_t sub_14075d420(Tile248* tile, std::uint32_t id, TileVectorOwner* owner) {
    Tile248* t = tile;
    if (tile->kind_1c != 3) {
        std::uint32_t idx = tile->index_18;
        if (static_cast<std::uint16_t>(idx) == 0) {
            std::int32_t v = owner->index_e8;
            if (v < 0) v = 0;
            idx = static_cast<std::uint32_t>(v);
        }
        Tile248* base = owner->tiles_begin_68;
        std::uint64_t count = static_cast<std::uint64_t>(owner->tiles_end_70 - base);
        if (static_cast<std::uint64_t>(idx) >= count) return 0;
        std::uintptr_t p = reinterpret_cast<std::uintptr_t>(base) + static_cast<std::uint64_t>(idx) * 0xf8;
        if (p == 0) return 0;
        t = reinterpret_cast<Tile248*>(p);
        if (t->kind_1c == 0) return 0;
    }
    TileInfoD0 info;
    sub_14075c3c0(&info, t);
    std::uint32_t result;
    if ((t->flags_1a & 0x80) != 0 || static_cast<std::uint32_t>(info.id_0c) == id) {
        result = 1;
    } else {
        std::int32_t* it = info.ids_begin_70;
        std::int32_t* end = info.ids_end_78;
        while (it != end && static_cast<std::uint32_t>(*it) != id) ++it;
        result = (id & 0xffffff00u) | (end != it ? 1u : 0u);
    }
    DestroyTileInfo(&info);
    return result;
}
GB_HOOK(0x14075d420, gt::world::sub_14075d420)

// 0x14075d620: 3 when other->id_24 equals the info id, 1 when it is in the id
// vector, 2 otherwise (also for a null `other`); when value_14 == 0x1382 and
// info flags bit 0x40 is set the result becomes 0x13 / 0x11 / 0x12.
std::uint32_t sub_14075d620(Tile248* tile, const IdHolder24* other) {
    TileInfoD0 info;
    sub_14075c3c0(&info, tile);
    std::uint32_t alt;
    std::uint32_t result;
    if (other == nullptr) {
        alt = 0x12;
        result = 2;
    } else {
        std::int32_t id = other->id_24;
        if (info.id_0c == id) {
            alt = 0x13;
            result = 3;
        } else {
            std::int32_t* it = info.ids_begin_70;
            std::int32_t* end = info.ids_end_78;
            while (it != end && *it != id) ++it;
            if (it != end) {
                alt = 0x11;
                result = 1;
            } else {
                alt = 0x12;
                result = 2;
            }
        }
    }
    if (tile->value_14 == 0x1382 && (info.flags_09 & 0x40) != 0) result = alt;
    DestroyTileInfo(&info);
    return result;
}
GB_HOOK(0x14075d620, gt::world::sub_14075d620)

// 0x14075ef80: move the angle *value (degrees) towards target by
// min(|target - value|, step); across the 180 boundary it goes the other way
// round and wraps into [0, 360).
void sub_14075ef80(float* value, float target, float step) {
    float v = *value;
    float d = __builtin_fabsf(target - v);
    float s = d < step ? d : step;  // minss d, step
    if (180.0f > d) {
        if (target > v)
            *value = v + s;
        else
            *value = v - s;
        return;
    }
    if (v > target) {
        float x = v + s;
        if (x >= 360.0f) {
            do {
                x = x - 360.0f;
            } while (x >= 360.0f);
        }
        *value = x;
        return;
    }
    float x = v - s;
    if (0.0f > x) x = x + 360.0f;
    *value = x;
}
GB_HOOK(0x14075ef80, gt::world::sub_14075ef80)

// 0x14075f020: a * b with explicit special-value handling (signalling NaNs
// are quieted, the first NaN wins, Inf * 0 gives the default quiet NaN at
// 0x140ca5798).
float sub_14075f020(float a, float b) {
    const std::uint32_t kExp = 0x7f800000u;
    const std::uint32_t kMant = 0x7fffffu;
    const std::uint32_t kQuiet = 0x400000u;
    std::uint32_t ua = Bits(a);
    std::uint32_t ub = Bits(b);
    if ((~ua & kExp) == 0) {
        if ((ua & kMant) != 0) {
            if ((ua & kQuiet) == 0) return FromBits(ua | kQuiet);
            // a is a quiet NaN
            if ((~ub & kExp) != 0) return a;
            if ((ub & kMant) == 0) return a;
            if ((ub & kQuiet) == 0) return FromBits(ub | kQuiet);
            return a;
        }
        // a is infinite
        if ((~ub & kExp) != 0) {
            if ((ub & 0x7fffffffu) == 0) return GB_G(float, 0x140ca5798);
            return a * b;
        }
        if ((ub & kMant) == 0) return a * b;
        if ((ub & kQuiet) == 0) return FromBits(ub | kQuiet);
        return b;
    }
    if ((~ub & kExp) == 0) {
        if ((ub & kMant) == 0) {
            std::uint32_t ma = ua & 0x7fffffffu;
            if (ma == 0x7f800000u) return a * b;
            if (ma != 0) return a * b;
            return GB_G(float, 0x140ca5798);
        }
        if ((ub & kQuiet) != 0) return b;
        return FromBits(ub | kQuiet);
    }
    std::uint32_t ma = ua & 0x7fffffffu;
    if (ma == 0x7f800000u) {
        if ((ub & 0x7fffffffu) == 0) return GB_G(float, 0x140ca5798);
        return a * b;
    }
    if ((ub & 0x7fffffffu) == 0x7f800000u) {
        if (ma != 0) return a * b;
        return GB_G(float, 0x140ca5798);
    }
    return a * b;
}
GB_HOOK(0x14075f020, gt::world::sub_14075f020)

// 0x14075f120: build the request from `src`, call 0x1407e1890(req, out,
// empty std::function), copy +0xa4/+0xb0/+0xa8..+0xaf back into `src`.
ResultF120* sub_14075f120(ResultF120* out, RequestSourceF120* src) {
    RequestF120 req;
    RawStdFunction cb;
    req.value_54 = 0;
    for (int i = 0; i < 16; ++i) req.value_64[i] = 0;
    for (int i = 0; i < 16; ++i) req.value_b8[i] = 0;
    for (int i = 0; i < 16; ++i) req.value_c8[i] = 0;
    req.value_78 = src->value_28;
    req.value_88 = src->value_d0;
    req.value_74 = 0;
    req.value_dc = 0;
    req.value_90 = src->value_d4;
    req.value_00 = 0;
    req.str_08.p = req.str_08.buf;
    req.str_08.buf[0] = 0;
    req.str_08.n = 0;
    req.value_28 = 0;
    req.str_30.p = req.str_30.buf;
    req.str_30.buf[0] = 0;
    req.str_30.n = 0;
    req.value_50 = 0;
    req.value_56 = 0;
    req.value_58 = 0;
    for (int i = 0; i < 8; ++i) req.value_5c[i] = 0;
    req.value_80 = 0;
    req.value_8c = 0;
    req.value_94 = 0;
    req.value_98 = 0;
    req.value_d8 = 0;
    req.value_e0 = 0;
    req.flag_a0 = src->flag_2c8;
    req.flag_a1 = src->flag_2c9;
    req.flag_a2 = src->flag_2d8;
    req.flag_a3 = src->flag_2ca;
    std::uint32_t v2cc = src->value_2cc;
    std::uint32_t v33c = src->value_33c;
    std::uint32_t v340 = src->value_340;
    std::uint32_t v2e0 = src->value_2e0;
    cb.storage[0] = 0;
    cb.storage[1] = 0;
    cb.manager = nullptr;
    cb.invoker = nullptr;
    out->value_30 = 0;
    out->self_38 = out;
    out->vec_begin_40 = nullptr;
    out->vec_end_48 = nullptr;
    out->vec_cap_50 = nullptr;
    for (int i = 0; i < 0x30; ++i) out->value_00[i] = 0;
    req.value_a4 = v2cc;
    req.value_a8 = v33c;
    req.value_ac = v340;
    req.value_b0 = v2e0;
    {
        StrGuard g08{&req.str_08, true};
        StrGuard g30{&req.str_30, true};
        {
            ResultVecGuard vg{out, true};
            FuncGuard fg{&cb};
            sub_1407e1890(&req, out, &cb);
            vg.armed = false;
        }
        src->value_2cc = req.value_a4;
        src->value_2e0 = req.value_b0;
        src->value_33c = req.value_a8;
        src->value_340 = req.value_ac;
        g30.armed = false;
        g08.armed = false;
        StrFreeInline(&req.str_30);
        StrFreeInline(&req.str_08);
    }
    return out;
}
GB_HOOK(0x14075f120, gt::world::sub_14075f120)

// 0x14075f3f0: move *value towards target by step without overshooting.
void sub_14075f3f0(float* value, float target, float step) {
    if (value == nullptr) {
        void* e = sub_140af2120(16);
        ExcGuard g{e};
        sub_140ac6080(e, GB_GP(const char, 0x140ca4fa0));  // "Original target float storage unavailable"
        g.e = nullptr;
        sub_140af2760(e, GB_G(void*, 0x140d06aa0), sub_140ac61e0);
    }
    float v = *value;
    if (v > target) {
        float x = v - step;
        *value = x;
        if (target > x) *value = target;
    } else {
        float x = step + v;
        *value = x;
        if (x > target) *value = target;
    }
}
GB_HOOK(0x14075f3f0, gt::world::sub_14075f3f0)

// 0x14075f480: angle in degrees of (a - b).
float sub_14075f480(Vec2fF480 a, Vec2fF480 b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float r = atan2f(dy, dx);
    return r * 180.0f / 3.14159274101257324f;
}
GB_HOOK(0x14075f480, gt::world::sub_14075f480)

// 0x14075f4c0: random int in [lo, hi).
std::int32_t sub_14075f4c0(RandomSource* rs, std::int32_t lo, std::int32_t hi) {
    if (rs->int_range_00.manager != nullptr) {
        std::int32_t a = lo;
        std::int32_t b = hi;
        return Invoker<std::int32_t(const void*, std::int32_t*, std::int32_t*)>(&rs->int_range_00)(
            &rs->int_range_00, &a, &b);
    }
    if (lo == hi) return lo;
    std::int32_t r;
    if (rs->next_40.manager != nullptr)
        r = Invoker<std::int32_t(const void*)>(&rs->next_40)(&rs->next_40);
    else
        r = static_cast<std::int32_t>(LcgNext());
    return r % (hi - lo) + lo;
}
GB_HOOK(0x14075f4c0, gt::world::sub_14075f4c0)

// 0x14075f560: random float in [lo, hi).
float sub_14075f560(RandomSource* rs, float lo, float hi) {
    if (rs->float_range_20.manager != nullptr) {
        float a = lo;
        float b = hi;
        return Invoker<float(const void*, float*, float*)>(&rs->float_range_20)(&rs->float_range_20, &a, &b);
    }
    std::int32_t r;
    if (rs->next_40.manager != nullptr)
        r = Invoker<std::int32_t(const void*)>(&rs->next_40)(&rs->next_40);
    else
        r = static_cast<std::int32_t>(LcgNext());
    float range = hi - lo;
    return static_cast<float>(r) * 4.65661287e-10f * range + lo;
}
GB_HOOK(0x14075f560, gt::world::sub_14075f560)

// 0x14075f610: reset the state (keeps timer_4c), value_48 = random [0, 1).
void sub_14075f610(MotionStateBC* s, RandomSource* rs) {
    float timer = s->timer_4c;
    unsigned char* p = reinterpret_cast<unsigned char*>(s);
    for (std::size_t i = 0; i < sizeof(MotionStateBC); ++i) p[i] = 0;
    s->value_2c = -1;
    s->value_8c = 3.0f;
    s->scale_ac[0] = 1.0f;
    s->scale_ac[1] = 1.0f;
    s->scale_ac[2] = 1.0f;
    s->scale_ac[3] = 1.0f;
    s->timer_4c = timer;
    float v;
    if (rs->float_range_20.manager != nullptr) {
        float a = 0.0f;
        float b = 1.0f;
        v = Invoker<float(const void*, float*, float*)>(&rs->float_range_20)(&rs->float_range_20, &a, &b);
    } else {
        std::int32_t r;
        if (rs->next_40.manager != nullptr)
            r = Invoker<std::int32_t(const void*)>(&rs->next_40)(&rs->next_40);
        else
            r = static_cast<std::int32_t>(LcgNext());
        v = static_cast<float>(r) * 4.65661287e-10f + 0.0f;
    }
    s->flag_51 = 1;
    s->value_48 = v;
}
GB_HOOK(0x14075f610, gt::world::sub_14075f610)

// 0x14075f7b0: per-frame step (dt = ms / 1000).
MotionStateBC* sub_14075f7b0(MotionStateBC* s, std::uint8_t flag, std::uint32_t ms) {
    float dt = static_cast<float>(static_cast<std::uint64_t>(ms)) / 1000.0f;
    float t = s->timer_4c;
    if (t > 0.0f) s->timer_4c = t - dt;
    if (flag != 0) {
        float v = dt * 16.0f;
        s->phase_90 = 0;
        v = v + s->value_8c;
        if (v > 3.9f) {
            s->value_8c = 3.9f;
        } else {
            s->value_8c = v < 0.0f ? 0.0f : v;  // cmpltss / andnps
        }
        goto tail;
    }
    {
        std::uint8_t ph = s->phase_90;
        float v;
        switch (ph) {
            case 0:
                v = dt * -16.0f;
                s->phase_90 = 1;
                v = v + s->value_8c;
                if (v > 3.9f) goto set39;
                ph = 1;
                break;
            case 1:
                v = dt * -16.0f + s->value_8c;
                if (v > 3.9f) goto set39;
                break;
            case 2:
                v = dt * -90.0f + s->value_8c;
                if (v > 3.9f) goto set39;
                break;
            case 3:
                v = dt * 48.0f + s->value_8c;
                if (v > 3.9f) {
                    s->value_8c = 3.9f;
                    s->phase_90 = 1;
                    goto tail;
                }
                break;
            case 4:
                v = 0.0f + s->value_8c;
                s->phase_90 = 1;
                if (v > 3.9f) goto set39;
                ph = 1;
                break;
            case 5:
                v = dt * -24.0f + s->value_8c;
                if (v > 3.9f) goto set39;
                break;
            default:
                v = 0.0f + s->value_8c;
                if (v > 3.9f) goto set39;
                break;
        }
        if (0.0f > v) {
            s->value_8c = 0.0f;
            if (ph == 3) goto tail;
            if (ph == 2) {
                s->phase_90 = 3;
            } else if (ph == 5) {
                s->phase_90 = 4;
            }
            goto tail;
        }
        s->value_8c = v;
        if (ph == 3) {
            if (v >= 3.0f) s->phase_90 = 1;
        } else if (ph == 2) {
            if (0.0f >= v) s->phase_90 = 3;
        } else if (ph == 5) {
            if (0.0f >= v) s->phase_90 = 4;
        }
        goto tail;
    }
set39:
    s->value_8c = 3.9f;
tail: {
    std::uint8_t k = s->kind_74;
    float y = s->value_5c;
    s->value_94 = 0.0f;
    if (static_cast<std::uint8_t>(k - 8) <= 1) {
        s->value_94 = 0.0f - y;
    } else if (k == 12) {
        float a = s->angle_6c;
        if (a >= 180.0f && 330.0f > a) s->value_94 = (330.0f - a) / -25.0f + 0.0f;
    }
    if (-2.0f > y)
        s->value_5c = -2.0f;
    else if (y > 1.0f)
        s->value_5c = 1.0f;
    float z = s->value_64;
    if (-2.0f > z)
        s->value_64 = -2.0f;
    else if (z >= 1.0f)
        s->value_64 = 1.0f;
}
    return s;
}
GB_HOOK(0x14075f7b0, gt::world::sub_14075f7b0)

}  // namespace gt::world
