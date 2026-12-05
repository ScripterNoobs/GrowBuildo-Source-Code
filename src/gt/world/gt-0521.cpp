// Batch gt-0521 (index 520): gt-app functions 0x1408dcc70..0x1408de9f7
// (world / tiles / rendering), translated from the original disassembly
// (out/cache/text.dis, rebuild-asm/text/chunks/1408d2a70.asm) with ida-full
// Hex-Rays as a guide (Hex-Rays mis-typed several float/int returns here:
// 0x1407ca770 returns float bits in eax, cosf/sinf and the std::function
// invokers at ctx+0xb8/+0xd8 return float in xmm0).
//
// Shared observations
//   * The renderer context `ctx` (5th/4th argument of the three "Front"
//     drawers) is a block of std::function objects, each 0x20 bytes:
//     _Any_data at +0, _M_manager at +0x10, _M_invoker at +0x18.  An empty
//     function (manager == nullptr) calls std::__throw_bad_function_call
//     (0x140b99cb0).  Slots used here (functor offset):
//       +0x000 int const& -> tile/object (object+0x1200 overrides when set)
//       +0x0a0 / +0x0c0 float const& -> float   (cos / sin replacement;
//                         when empty the original calls cosf / sinf)
//       +0x0e0 () -> camera*                  +0x148 () -> uint32* (clock)
//       +0x168 () -> uint32                   +0x188 uint32 const& -> uint32
//       +0x1d8 () -> holder (holder+8: retained-record vector)
//       +0x288 () -> item cache               +0x2a8 (uint16 const&, uint8 const&) -> handle
//       +0x2f8 int const& (period)            +0x318 float const& / (int const&, int const&)
//       +0x338 float const&                   +0x358 (color, x0, y0, x1, y1, width) line
//   * Retained records are 0x118 (280) bytes; 0x14073eb40(rec, 0x24/0x25)
//     reads two byte attributes of a record.
//   * The returned 0x2c-byte record is a copy of the input record with the
//     float at +0xc replaced by the drawn angle and the int at +0x10 cleared.
//   * Errors are std::invalid_argument (ctor 0x140ac6080, typeinfo pointer
//     at 0x140d06aa0, dtor 0x140ac61e0) thrown with the original messages.
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" [[noreturn]] void sub_140b99cb0();                                  // std::__throw_bad_function_call
extern "C" [[noreturn]] void sub_140b99ad0(const char* fmt, ...);              // std::__throw_out_of_range_fmt
extern "C" void* sub_140af2120(std::uint64_t size);                            // __cxa_allocate_exception
extern "C" void sub_140af2410(void* exc);                                      // __cxa_free_exception
extern "C" [[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor); // __cxa_throw
extern "C" void sub_140ac6080(void* self, const char* what);                   // std::invalid_argument::invalid_argument(const char*)
extern "C" float cosf(float x);                                                // import thunk 0x1409e14f0
extern "C" float sinf(float x);                                                // import thunk 0x1409e1570
extern "C" std::uint64_t sub_1407ca770(void* obj, std::uint32_t off);           // float bits in eax
extern "C" void sub_1407ca810(void* obj, std::uint32_t off, std::uint32_t bits);
extern "C" std::uint8_t sub_14073eb40(void* rec, std::int32_t attr);
extern "C" std::uint64_t sub_1407958a0(void* cache, std::uint32_t id, std::uint32_t flag);
extern "C" std::uint64_t sub_14035c660(void* ctx, std::uint32_t id);
extern "C" float sub_1407a5d20(std::int32_t period, std::uint32_t clock);
extern "C" std::uint64_t sub_1407a65a0(void* camera, std::uint64_t packed_xy);  // world -> screen (2 floats)
extern "C" std::uint64_t sub_1407a6a30(std::uint64_t handle, std::uint32_t a2, std::uint32_t a3,
                                       std::uint64_t packed_xy, std::uint64_t a5, std::int32_t a6,
                                       std::int32_t a7, float angle, std::uint64_t a9,
                                       std::int32_t a10, void* camera_fn);
extern "C" std::uint64_t sub_1407a6de0(std::uint64_t handle, std::uint32_t a2, std::uint32_t a3,
                                       std::uint64_t packed_xy, std::uint64_t a5, std::int32_t a6,
                                       float angle, std::uint64_t a8, std::int32_t a9,
                                       std::int32_t a10, void* camera_fn);
extern "C" void sub_1403720a0(void* dst, void* src);
extern "C" void sub_140370670(void* dst, void* src);
extern "C" void sub_140379840(void* dst, void* src);
extern "C" void sub_1408e2a00(void* self, float a2, float a3, std::uint32_t a4, float a5,
                              std::int32_t a6, std::int32_t a7, std::int32_t a8, std::int32_t a9,
                              void* a10);
extern "C" void sub_1408e5950(void* self, float a2, float a3, std::uint32_t a4, std::int32_t a5,
                              std::int32_t a6, std::int32_t a7, std::int32_t a8, void* a9);

namespace gt::world {
namespace {

template <class T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

inline char* P(void* base, std::uint64_t off) { return static_cast<char*>(base) + off; }

inline float Bits(std::uint32_t u) { return std::bit_cast<float>(u); }
inline std::uint32_t Bits(float f) { return std::bit_cast<std::uint32_t>(f); }
inline std::uint64_t Pack(float x, float y) {
    return (static_cast<std::uint64_t>(Bits(y)) << 32) | Bits(x);
}
inline float Lo(std::uint64_t v) { return Bits(static_cast<std::uint32_t>(v)); }
inline float Hi(std::uint64_t v) { return Bits(static_cast<std::uint32_t>(v >> 32)); }

constexpr float kPi = std::bit_cast<float>(0x40490fd0u);       // 3.14159f
constexpr float kHalfPi = std::bit_cast<float>(0x3fc90fd0u);   // 1.570795f
constexpr float kThreeHalfPi = std::bit_cast<float>(0x4096cbdcu);  // 4.712385f

// std::function slot helpers: manager at +0x10, invoker at +0x18.
inline bool Has(void* ctx, std::uint64_t fn) { return F<void*>(ctx, fn + 0x10) != nullptr; }
template <class Sig>
inline Sig* Inv(void* ctx, std::uint64_t fn) { return F<Sig*>(ctx, fn + 0x18); }

using ObjFn = void* (void*, std::int32_t*);
using PtrFn = void* (void*);
using FloatFn = float (void*, float*);

// ctx functor +0x00: tile/object for an id; object+0x1200 overrides.
inline char* Resolve(void* obj) {
    char* o = F<char*>(obj, 0x1200);
    return o != nullptr ? o : static_cast<char*>(obj);
}

// Constructs std::invalid_argument(msg) and throws it; the landing pad of
// the original frees the exception object if the constructor throws.
[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* exc = sub_140af2120(16);
    {
        struct FreeGuard {
            void* e;
            ~FreeGuard() { if (e != nullptr) sub_140af2410(e); }
        } guard{exc};
        sub_140ac6080(exc, msg);
        guard.e = nullptr;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), GB_GP(void, 0x140ac61e0));
}

// Copy of the 0x2c-byte record when the object kind is 4 (three
// overlapping 16-byte moves, in the original order).
inline void CopyRecord(void* res, const void* rec) {
    unsigned char t[16];
    std::memcpy(t, rec, 16);
    std::memcpy(res, t, 16);
    std::memcpy(t, static_cast<const char*>(rec) + 0x10, 16);
    std::memcpy(static_cast<char*>(res) + 0x10, t, 16);
    std::memcpy(t, static_cast<const char*>(rec) + 0x1c, 16);
    std::memcpy(static_cast<char*>(res) + 0x1c, t, 16);
}

// Result write of 0x1408dd270 / 0x1408dd830 (8-byte moves).
inline void WriteRecord(void* res, const void* rec, float angle) {
    std::uint64_t q4 = F<std::uint64_t>(const_cast<void*>(rec), 0x4);
    std::uint64_t q1c = F<std::uint64_t>(const_cast<void*>(rec), 0x1c);
    F<std::int32_t>(res, 0x10) = 0;
    std::uint64_t q24 = F<std::uint64_t>(const_cast<void*>(rec), 0x24);
    std::uint64_t q14 = F<std::uint64_t>(const_cast<void*>(rec), 0x14);
    F<float>(res, 0xc) = angle;
    std::int32_t d0 = F<std::int32_t>(const_cast<void*>(rec), 0x0);
    F<std::uint64_t>(res, 0x4) = q4;
    F<std::uint64_t>(res, 0x14) = q14;
    F<std::int32_t>(res, 0x0) = d0;
    F<std::uint64_t>(res, 0x1c) = q1c;
    F<std::uint64_t>(res, 0x24) = q24;
}

// cos/sin through the ctx functors at +0xa0 / +0xc0, else cosf / sinf.
inline float CtxCos(void* ctx, float rad) {
    if (Has(ctx, 0xa0)) {
        float t = rad;
        return Inv<FloatFn>(ctx, 0xa0)(P(ctx, 0xa0), &t);
    }
    return cosf(rad);
}
inline float CtxSin(void* ctx, float rad) {
    if (Has(ctx, 0xc0)) {
        float t = rad;
        return Inv<FloatFn>(ctx, 0xc0)(P(ctx, 0xc0), &t);
    }
    return sinf(rad);
}

// std::function copy assignment dst = src (copy-and-swap: clone into a
// temporary, swap, destroy the old target).
using Manager = bool (*)(void* dest, const void* src, std::int32_t op);
struct FnTmp {
    alignas(16) unsigned char data[16];
    Manager manager;
    void* invoker;
};
inline void FunctionAssign(char* dst, char* src) {
    FnTmp tmp;
    std::memset(tmp.data, 0, sizeof tmp.data);
    tmp.manager = nullptr;
    tmp.invoker = nullptr;
    Manager m = F<Manager>(src, 0x10);
    void* inv;
    if (m != nullptr) {
        m(tmp.data, src, 2);  // __clone_functor
        inv = F<void*>(src, 0x18);
        m = F<Manager>(src, 0x10);
    } else {
        inv = nullptr;
    }
    unsigned char old[16];
    std::memcpy(old, tmp.data, 16);
    std::memcpy(tmp.data, dst, 16);
    Manager om = F<Manager>(dst, 0x10);
    std::memcpy(dst, old, 16);
    tmp.manager = om;
    F<Manager>(dst, 0x10) = m;
    tmp.invoker = F<void*>(dst, 0x18);
    F<void*>(dst, 0x18) = inv;
    if (om != nullptr) om(tmp.data, tmp.data, 3);  // __destroy_functor
}

// Retained record vector: holder+8 begin, +0x10 end.
inline void* RetainedHolder(void* ctx) {
    if (!Has(ctx, 0x1d8)) sub_140b99cb0();
    return F<void*>(Inv<PtrFn>(ctx, 0x1d8)(P(ctx, 0x1d8)), 0x8);
}

}  // namespace

// 0x1408dcc70: draws the front recipe trio item (ids 1570, 1710, 1712) of
// `rec` for `owner` and returns the record with the drawn angle.
void* FrontRecipeTrio_1408dcc70(void* res, void* owner, void* rec, void* ctx) {
    std::int32_t id = F<std::int32_t>(rec, 0x10);
    if (((static_cast<std::uint32_t>(id) - 0x6aeu) & 0xfffffffdu) != 0 && id != 0x622)
        ThrowInvalidArgument(GB_GP(const char, 0x140ccd1c0));  // "Front recipe trio item unavailable"

    std::uint64_t handle;
    if (Has(ctx, 0x2a8)) {
        std::uint16_t key = static_cast<std::uint16_t>(id);
        std::uint8_t flag = 0;
        handle = Inv<std::uint32_t(void*, std::uint16_t*, std::uint8_t*)>(ctx, 0x2a8)(
            P(ctx, 0x2a8), &key, &flag);
    } else {
        if (!Has(ctx, 0x288)) sub_140b99cb0();
        void* cache = Inv<PtrFn>(ctx, 0x288)(P(ctx, 0x288));
        handle = sub_1407958a0(cache, static_cast<std::uint16_t>(id), 0);
    }

    void* holder = RetainedHolder(ctx);
    char* begin = nullptr;
    if (holder != nullptr) begin = F<char*>(holder, 0x8);

    std::int32_t key = F<std::int32_t>(owner, 0x3c);
    if (!Has(ctx, 0x0)) sub_140b99cb0();
    void* obj = Inv<ObjFn>(ctx, 0x0)(ctx, &key);
    char* eff = Resolve(obj);
    std::uint8_t kind = F<std::uint8_t>(eff, 0xe24);
    if (F<std::uint8_t>(eff, 0xea1) != 0 && kind != 0xc) {
        std::uint8_t saved = kind;
        sub_1407ca810(obj, 0xe58, 0x43a50000u);  // 330.0f
        kind = saved;
    }

    float sx = F<float>(owner, 0x54);
    float sy = F<float>(owner, 0x58);
    float base_x, base_y, len;
    std::uint32_t dir;
    if (kind == 8) {
        dir = F<std::uint32_t>(rec, 0x1c);
        float k14 = 14.0f * sx;
        float fd = static_cast<float>(static_cast<std::int64_t>(dir));
        float x = -7.0f * sx + F<float>(rec, 0x4);
        fd = fd * k14;
        x = x + fd;
        float y = -12.0f * sy + F<float>(rec, 0x8);
        base_x = x;
        base_y = y;
        len = 330.0f;
    } else {
        len = F<float>(rec, 0xc);
        std::uint32_t bx = static_cast<std::uint32_t>(sub_1407ca770(obj, 0xe98));
        std::uint32_t by = static_cast<std::uint32_t>(sub_1407ca770(obj, 0xe9c));
        dir = F<std::uint32_t>(rec, 0x1c);
        base_x = Bits(bx);
        base_y = Bits(by);
    }

    float angle = static_cast<float>(static_cast<std::int32_t>(1u - 2u * dir)) * len;
    float a = angle + 90.0f;
    float rad;
    if (0.0f > a) goto l_cf60;
    if (!(a >= 360.0f)) goto l_cec0;
    a = a - 360.0f;
    if (dir == 0) {
        a = a + -90.0f;
        if (!(a >= 360.0f)) goto l_ceec;
        goto l_cfe1;
    }
    a = a + 90.0f;
    if (a >= 360.0f) goto l_cfe1;
l_ce58:
    rad = (a * kPi) / 180.0f;
    goto l_cff8;
l_cec0:
    if (dir == 0) goto l_cee8;
    a = a + 90.0f;
    if (!(a >= 360.0f)) goto l_ce58;
    goto l_cfe1;
l_cee0:
    if (dir != 0) {
        a = a + 90.0f;
        if (!(a >= 360.0f)) goto l_ceec;
        goto l_cfe1;
    }
l_cee8:
    a = a - 90.0f;
l_ceec:
    if (!(0.0f > a)) goto l_ce58;
    rad = ((360.0f + a) * kPi) / 180.0f;
    goto l_cff8;
l_cf60:
    a = a + 360.0f;
    if (!(a >= 360.0f)) goto l_cee0;
    rad = (dir == 0) ? kThreeHalfPi : kHalfPi;
    goto l_cff8;
l_cfe1:
    rad = ((a - 360.0f) * kPi) / 180.0f;
l_cff8:
    float c = CtxCos(ctx, rad);
    sx = sx * 6.0f;
    sy = sy * 6.0f;
    float s = CtxSin(ctx, rad);
    s = s * sy;
    c = c * sx;
    float px = c + base_x;
    float py = s + base_y;

    if (!Has(ctx, 0xe0)) ThrowInvalidArgument(GB_GP(const char, 0x140ccd1e3));  // "Front trio camera unavailable"
    char* camera_fn = P(ctx, 0xe0);
    if (Inv<PtrFn>(ctx, 0xe0)(camera_fn) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140ccd1e3));
    if (holder == nullptr || begin != F<char*>(holder, 0x8))
        ThrowInvalidArgument(GB_GP(const char, 0x140ccd208));  // "Front trio retained record unavailable"
    std::uint64_t count = static_cast<std::uint64_t>((F<char*>(holder, 0x10) - begin) >> 3) *
                          0xaf8af8af8af8af8bull;
    std::uint32_t idx = F<std::uint32_t>(rec, 0x10);
    if (static_cast<std::uint64_t>(idx) >= count)
        ThrowInvalidArgument(GB_GP(const char, 0x140ccd208));

    std::int32_t d1c = F<std::int32_t>(rec, 0x1c);
    std::int32_t d18 = F<std::int32_t>(rec, 0x18);
    char* r = begin + static_cast<std::int64_t>(static_cast<std::int32_t>(idx)) * 0x118;
    std::uint8_t a37 = sub_14073eb40(r, 0x25);
    std::uint8_t a36 = sub_14073eb40(r, 0x24);
    sub_1407a6a30(handle, a36, a37, Pack(px, py), F<std::uint64_t>(rec, 0x24), 5, d18, angle, 0,
                  d1c, camera_fn);

    unsigned char t[16];
    std::memcpy(t, rec, 16);
    std::memcpy(res, t, 16);
    std::memcpy(t, P(rec, 0x10), 16);
    F<float>(res, 0xc) = angle;
    std::memcpy(P(res, 0x10), t, 16);
    std::memcpy(t, P(rec, 0x1c), 16);
    F<std::int32_t>(res, 0x10) = 0;
    std::memcpy(P(res, 0x1c), t, 16);
    return res;
}

// 0x1408dd270: draws item 2890 for `owner` (5th argument is the context).
void* Front2890_1408dd270(void* res, void* owner, void* rec, std::int32_t obj_id, void* ctx) {
    std::int32_t key0 = obj_id;
    if (!Has(ctx, 0x0)) sub_140b99cb0();
    if (F<std::uint8_t>(Resolve(Inv<ObjFn>(ctx, 0x0)(ctx, &key0)), 0xe24) == 4) {
        CopyRecord(res, rec);
        return res;
    }

    std::uint64_t handle;
    if (Has(ctx, 0x2a8)) {
        std::uint8_t flag = 0;
        std::uint16_t key = 0xb4a;
        handle = Inv<std::uint32_t(void*, std::uint16_t*, std::uint8_t*)>(ctx, 0x2a8)(
            P(ctx, 0x2a8), &key, &flag);
    } else {
        if (!Has(ctx, 0x288)) sub_140b99cb0();
        void* cache = Inv<PtrFn>(ctx, 0x288)(P(ctx, 0x288));
        handle = sub_1407958a0(cache, 0xb4a, 0);
    }

    void* holder = RetainedHolder(ctx);
    char* begin = nullptr;
    if (holder != nullptr) begin = F<char*>(holder, 0x8);

    std::int32_t key = F<std::int32_t>(owner, 0x3c);
    if (!Has(ctx, 0x0)) sub_140b99cb0();
    void* obj = Inv<ObjFn>(ctx, 0x0)(ctx, &key);
    std::uint8_t lock = F<std::uint8_t>(Resolve(obj), 0xea1);
    float v9c = Bits(static_cast<std::uint32_t>(sub_1407ca770(obj, 0xe9c)));
    float v98 = Bits(static_cast<std::uint32_t>(sub_1407ca770(obj, 0xe98)));
    float len = F<float>(rec, 0xc);

    float px, py, angle;
    if (lock != 0) {
        sub_1407ca810(obj, 0xe58, 0x43700000u);  // 240.0f
    } else if (F<std::uint8_t>(Resolve(obj), 0xe24) <= 1) {
        if (Has(ctx, 0x2f8)) {
            std::int32_t period = 400;
            Inv<void(void*, std::int32_t*)>(ctx, 0x2f8)(P(ctx, 0x2f8), &period);
        }
        if (!Has(ctx, 0x148)) sub_140b99cb0();
        char* clock_fn = P(ctx, 0x148);
        std::uint32_t* clk = Inv<std::uint32_t*(void*)>(ctx, 0x148)(clock_fn);
        float v = sub_1407a5d20(400, *clk);
        if (Has(ctx, 0x318)) {
            float t = v;
            Inv<void(void*, float*)>(ctx, 0x318)(P(ctx, 0x318), &t);
        }
        float h = (1.0f + v) * 0.5f;
        if (!Has(ctx, 0x148)) sub_140b99cb0();
        clk = Inv<std::uint32_t*(void*)>(ctx, 0x148)(clock_fn);
        std::uint32_t dir = F<std::uint32_t>(rec, 0x1c);
        float x = 6.0f + F<float>(rec, 0x4);
        std::uint32_t q = (*clk * 360u) / 2000u;
        if (dir != 0) x = x - 12.0f;
        float y = F<float>(rec, 0x8);
        y = y - 12.0f;
        y = y + h * 8.0f;
        px = x;
        py = y;
        angle = static_cast<float>(static_cast<std::int32_t>(q));
        goto l_d520;
    }
    {
        std::uint32_t dir = F<std::uint32_t>(rec, 0x1c);
        float sgn = static_cast<float>(static_cast<std::int32_t>(1u - 2u * dir));
        float a = Bits(static_cast<std::uint32_t>(sub_1407ca770(obj, 0xe58))) * sgn + 90.0f;
        if (0.0f > a) a = a + 360.0f;
        if (a >= 360.0f) a = a - 360.0f;
        float rad = (a * kPi) / 180.0f;
        float c = CtxCos(ctx, rad);
        float s = CtxSin(ctx, rad);
        angle = len * sgn;
        float sy = F<float>(owner, 0x58);
        float sx = F<float>(owner, 0x54);
        s = s * 8.0f;
        c = c * 8.0f;
        s = s * sy;
        float t = sy * -3.0f;
        float x = sx * c;
        x = x + v98;
        s = s + t;
        s = s + v9c;
        px = x;
        py = s;
    }
l_d520:
    std::uint64_t pos = Pack(px, py);
    if (!Has(ctx, 0xe0)) ThrowInvalidArgument(GB_GP(const char, 0x140ccd22f));  // "Front2890 camera unavailable"
    char* camera_fn = P(ctx, 0xe0);
    if (Inv<PtrFn>(ctx, 0xe0)(camera_fn) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140ccd22f));
    if (holder == nullptr || begin != F<char*>(holder, 0x8) ||
        static_cast<std::int64_t>(F<char*>(holder, 0x10) - begin) <= 0xc58f0)
        ThrowInvalidArgument(GB_GP(const char, 0x140ccd250));  // "Front2890 retained record unavailable"
    char* r = begin + 0xc58f0;
    std::int32_t d18 = F<std::int32_t>(rec, 0x18);
    std::uint8_t a37 = sub_14073eb40(r, 0x25);
    std::uint8_t a36 = sub_14073eb40(r, 0x24);
    sub_1407a6de0(handle, a36, a37, pos, F<std::uint64_t>(rec, 0x24), d18, angle, 0, 0, 0, camera_fn);
    WriteRecord(res, rec, angle);
    return res;
}

// 0x1408dd830: draws item 4278 for `owner` (5th argument is the context),
// with an optional screen-space line between two projected points.
void* Front4278_1408dd830(void* res, void* owner, void* rec, std::int32_t obj_id, void* ctx) {
    std::int32_t key0 = obj_id;
    if (!Has(ctx, 0x0)) sub_140b99cb0();
    if (F<std::uint8_t>(Resolve(Inv<ObjFn>(ctx, 0x0)(ctx, &key0)), 0xe24) == 4) {
        CopyRecord(res, rec);
        return res;
    }

    std::uint64_t handle = sub_14035c660(ctx, 0x10b6);
    void* holder = RetainedHolder(ctx);
    char* begin = nullptr;
    if (holder != nullptr) begin = F<char*>(holder, 0x8);

    std::int32_t key = F<std::int32_t>(owner, 0x3c);
    if (!Has(ctx, 0x0)) sub_140b99cb0();
    void* obj = Inv<ObjFn>(ctx, 0x0)(ctx, &key);
    std::uint8_t lock = F<std::uint8_t>(Resolve(obj), 0xea1);
    std::uint32_t v98 = static_cast<std::uint32_t>(sub_1407ca770(obj, 0xe98));
    float v9c = Bits(static_cast<std::uint32_t>(sub_1407ca770(obj, 0xe9c)));

    bool flag;
    if (lock != 0) {
        sub_1407ca810(obj, 0xe58, 0x43700000u);  // 240.0f
        flag = false;
    } else {
        char* ov = F<char*>(obj, 0x1200);
        std::int32_t d20 = F<std::int32_t>(rec, 0x20);
        std::uint8_t k;
        if (ov == nullptr) {
            if (d20 != 0) {
                flag = false;
                goto l_d9ac;
            }
            k = F<std::uint8_t>(obj, 0xe24);
        } else {
            if (d20 != 0) {
                flag = false;
                goto l_d9ac;
            }
            k = F<std::uint8_t>(ov, 0xe24);
        }
        flag = (k <= 1) | (k == 8);
    }
l_d9ac:
    std::uint32_t dir = F<std::uint32_t>(rec, 0x1c);
    float sgn = static_cast<float>(static_cast<std::int32_t>(1u - 2u * dir));
    float a = sgn * Bits(static_cast<std::uint32_t>(sub_1407ca770(obj, 0xe58)));
    a = a + 90.0f;
    if (0.0f > a) a = a + 360.0f;
    if (a >= 360.0f) a = a - 360.0f;
    float rad = (a * kPi) / 180.0f;
    float c = CtxCos(ctx, rad);
    float s = CtxSin(ctx, rad);
    float sy = F<float>(owner, 0x58);
    float bx = Bits(v98);
    s = s * 8.0f;
    c = c * 8.0f;
    c = c * F<float>(owner, 0x54);
    s = s * sy;
    sy = sy * -3.0f;
    c = c + bx;
    s = s + sy;
    s = s + v9c;

    std::uint32_t extra;
    std::uint64_t pos;
    float angle;
    if (!flag) {
        angle = F<float>(rec, 0xc);
        extra = 0;
        pos = Pack(c, s);
    } else {
        std::uint64_t p1 = Pack(c, s);
        if (!Has(ctx, 0xe0)) ThrowInvalidArgument(GB_GP(const char, 0x140ccd276));  // "Front4278 camera unavailable"
        char* camera_fn = P(ctx, 0xe0);
        void* cam = Inv<PtrFn>(ctx, 0xe0)(P(ctx, 0xe0));
        if (cam == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140ccd276));
        std::uint64_t s1 = sub_1407a65a0(cam, p1);
        angle = Lo(s1);

        std::int32_t key2 = F<std::int32_t>(owner, 0x3c);
        if (!Has(ctx, 0x0)) sub_140b99cb0();
        char* clock_fn;
        float x2, y2;
        if (F<std::uint8_t>(Resolve(Inv<ObjFn>(ctx, 0x0)(ctx, &key2)), 0xe24) == 8) {
            if (!Has(ctx, 0x148)) sub_140b99cb0();
            clock_fn = P(ctx, 0x148);
            Inv<std::uint32_t*(void*)>(ctx, 0x148)(clock_fn);
            if (!Has(ctx, 0x168)) sub_140b99cb0();
            std::uint32_t w = Inv<std::uint32_t(void*)>(ctx, 0x168)(P(ctx, 0x168));
            if (!Has(ctx, 0x188)) sub_140b99cb0();
            std::uint32_t t = Inv<std::uint32_t(void*, std::uint32_t*)>(ctx, 0x188)(P(ctx, 0x188), &w) +
                              400u;
            if (Has(ctx, 0x318)) {
                std::uint32_t tv = t;
                std::int32_t period = 800;
                Inv<void(void*, std::int32_t*, std::uint32_t*)>(ctx, 0x318)(P(ctx, 0x318), &period, &tv);
            }
            float va = sub_1407a5d20(800, t);
            if (Has(ctx, 0x2f8)) {
                std::int32_t period = 800;
                Inv<void(void*, std::int32_t*)>(ctx, 0x2f8)(P(ctx, 0x2f8), &period);
            }
            if (!Has(ctx, 0x148)) sub_140b99cb0();
            std::uint32_t* clk = Inv<std::uint32_t*(void*)>(ctx, 0x148)(clock_fn);
            float vb = sub_1407a5d20(800, *clk);
            float y = F<float>(rec, 0x8);
            y = y - 12.0f;
            vb = vb * 24.0f;
            float x = va * 24.0f;
            x = x + F<float>(rec, 0x4);
            y = y + vb;
            x2 = x;
            y2 = y;
        } else {
            if (Has(ctx, 0x2f8)) {
                std::int32_t period = 1600;
                Inv<void(void*, std::int32_t*)>(ctx, 0x2f8)(P(ctx, 0x2f8), &period);
            }
            if (!Has(ctx, 0x148)) sub_140b99cb0();
            clock_fn = P(ctx, 0x148);
            std::uint32_t* clk = Inv<std::uint32_t*(void*)>(ctx, 0x148)(clock_fn);
            float va = sub_1407a5d20(1600, *clk);
            if (Has(ctx, 0x2f8)) {
                std::int32_t period = 800;
                Inv<void(void*, std::int32_t*)>(ctx, 0x2f8)(P(ctx, 0x2f8), &period);
            }
            if (!Has(ctx, 0x148)) sub_140b99cb0();
            clk = Inv<std::uint32_t*(void*)>(ctx, 0x148)(clock_fn);
            float vb = sub_1407a5d20(800, *clk);
            if (Has(ctx, 0x338)) {
                float t = vb;
                Inv<void(void*, float*)>(ctx, 0x338)(P(ctx, 0x338), &t);
            }
            vb = vb + 1.0f;
            vb = vb * 0.5f;
            vb = vb * 16.0f;
            float y = F<float>(rec, 0x8);
            y = y - 12.0f;
            float x = 6.0f * va;
            x = x + F<float>(rec, 0x4);
            y = vb + y;
            x2 = x;
            y2 = y;
        }
        pos = Pack(x2, y2);
        if (!Has(ctx, 0xe0)) ThrowInvalidArgument(GB_GP(const char, 0x140ccd276));
        void* cam2 = Inv<PtrFn>(ctx, 0xe0)(camera_fn);
        if (cam2 == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140ccd276));
        std::uint64_t s2 = sub_1407a65a0(cam2, pos);
        std::uint32_t y0 = static_cast<std::uint32_t>(s1 >> 32);
        std::uint32_t color = 0xebebebffu;
        std::uint32_t x1 = static_cast<std::uint32_t>(s2);
        std::uint32_t y1 = static_cast<std::uint32_t>(s2 >> 32);
        std::uint32_t width = 0x40000000u;  // 2.0f
        std::uint32_t x0 = Bits(angle);
        if (!Has(ctx, 0x358)) sub_140b99cb0();
        Inv<void(void*, std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*,
                 std::uint32_t*, std::uint32_t*)>(ctx, 0x358)(P(ctx, 0x358), &color, &x0, &y0, &x1,
                                                            &y1, &width);
        if (!Has(ctx, 0x148)) sub_140b99cb0();
        Inv<std::uint32_t*(void*)>(ctx, 0x148)(clock_fn);
        if (!Has(ctx, 0x168)) sub_140b99cb0();
        std::uint32_t w = Inv<std::uint32_t(void*)>(ctx, 0x168)(P(ctx, 0x168));
        if (!Has(ctx, 0x188)) sub_140b99cb0();
        std::uint32_t t = Inv<std::uint32_t(void*, std::uint32_t*)>(ctx, 0x188)(P(ctx, 0x188), &w);
        extra = (t / 100u) & 1u;
    }

    if (!Has(ctx, 0xe0)) ThrowInvalidArgument(GB_GP(const char, 0x140ccd276));
    char* camera_fn = P(ctx, 0xe0);
    if (Inv<PtrFn>(ctx, 0xe0)(camera_fn) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140ccd276));
    if (holder == nullptr || begin != F<char*>(holder, 0x8) ||
        static_cast<std::int64_t>(F<char*>(holder, 0x10) - begin) <= 0x124710)
        ThrowInvalidArgument(GB_GP(const char, 0x140ccd298));  // "Front4278 retained record unavailable"
    char* r = begin + 0x124710;
    std::int32_t d1c = F<std::int32_t>(rec, 0x1c);
    std::int32_t d18 = F<std::int32_t>(rec, 0x18);
    std::uint8_t a37 = sub_14073eb40(r, 0x25);
    std::uint8_t a36 = sub_14073eb40(r, 0x24);
    sub_1407a6de0(handle, static_cast<std::uint32_t>(a36) + extra, a37, pos,
                  F<std::uint64_t>(rec, 0x24), d18, 0.0f, 0, d1c, 0, camera_fn);
    WriteRecord(res, rec, angle);
    return res;
}

// 0x1408de160: little-endian 16-bit value at byte offset `off` of the object.
std::uint32_t ObjectU16At_1408de160(void* fn, const std::int32_t* id, std::uint32_t off) {
    std::int32_t key = *id;
    if (!Has(fn, 0x0)) sub_140b99cb0();
    char* eff = Resolve(Inv<ObjFn>(fn, 0x0)(fn, &key));
    std::uint32_t hi = F<std::uint8_t>(eff, static_cast<std::uint32_t>(off + 1u));
    std::uint32_t lo = F<std::uint8_t>(eff, off);
    return (hi << 8) | lo;
}

// 0x1408de1b0: object+6 (uint16).
std::uint32_t ObjectU16_6_1408de1b0(void* fn, const std::int32_t* id) {
    std::int32_t key = *id;
    if (!Has(fn, 0x0)) sub_140b99cb0();
    char* eff = Resolve(Inv<ObjFn>(fn, 0x0)(fn, &key));
    return F<std::uint16_t>(eff, 0x6);
}

// 0x1408de1f0: lambda body; copies render state from src (closure +0x18)
// into dst (closure +0x10) and calls 0x1408e2a00.
void Lambda_1408de1f0(void** c) {
    char* self = static_cast<char*>(c[0]);
    void** q = static_cast<void**>(c[1]);
    std::int32_t a40 = F<std::int32_t>(self, 0x40);
    void* fn = q[0];
    std::int32_t key = *static_cast<std::int32_t*>(q[1]);
    if (!Has(fn, 0x0)) sub_140b99cb0();
    void* obj = Inv<ObjFn>(fn, 0x0)(fn, &key);
    char* src = static_cast<char*>(c[3]);
    char* dst = static_cast<char*>(c[2]);
    std::uint16_t v6 = F<std::uint16_t>(Resolve(obj), 0x6);
    std::int32_t a44 = F<std::int32_t>(c[0], 0x44);
    sub_1403720a0(dst + 0x2f8, src);
    sub_140370670(dst + 0x420, src + 0x128);
    FunctionAssign(dst + 0x580, src + 0x288);
    FunctionAssign(dst + 0x5a0, src + 0x2a8);
    sub_140379840(dst + 0x5c0, src + 0x2c8);
    float f28 = *static_cast<float*>(c[5]);
    float f20 = *static_cast<float*>(c[4]);
    std::int32_t b = *static_cast<std::int32_t*>(c[7]) != 0;
    float f30 = *static_cast<float*>(c[6]);
    sub_1408e2a00(c[0], f20, f28, v6, f30, a40, a44, b, 0, static_cast<char*>(c[2]) + 0x2f8);
}

// 0x1408de4a0: lambda body; copies render state from src (closure +0x18)
// into dst (closure +0x10) and calls 0x1408e5950.
void Lambda_1408de4a0(void** c, float a2, std::int32_t a3) {
    void** q = static_cast<void**>(c[0]);
    void* fn = q[0];
    std::int32_t key = *static_cast<std::int32_t*>(q[1]);
    if (!Has(fn, 0x0)) sub_140b99cb0();
    void* obj = Inv<ObjFn>(fn, 0x0)(fn, &key);
    char* src = static_cast<char*>(c[3]);
    char* dst = static_cast<char*>(c[2]);
    std::uint16_t v4 = F<std::uint16_t>(Resolve(obj), 0x4);
    std::int32_t a44 = F<std::int32_t>(c[1], 0x44);
    sub_1403720a0(dst + 0x1050, src);
    sub_140370670(dst + 0x1178, src + 0x128);
    FunctionAssign(dst + 0x12d8, src + 0x288);
    FunctionAssign(dst + 0x12f8, src + 0x2a8);
    sub_140379840(dst + 0x1318, src + 0x2c8);
    float f20 = *static_cast<float*>(c[4]);
    std::int32_t b = *static_cast<std::int32_t*>(c[6]) != 0;
    std::int32_t i28 = *static_cast<std::int32_t*>(c[5]);
    sub_1408e5950(c[1], f20, a2, v4, a44, i28, b, a3, static_cast<char*>(c[2]) + 0x1050);
}

// 0x1408de750: current clothing-lock entry (248-byte elements of the
// vector at world+0x68, index world+0xe8).
void* ClothingLockEntry_1408de750(void** fnp) {
    void* fn = *fnp;
    if (!Has(fn, 0x0)) sub_140b99cb0();
    char* world = F<char*>(Inv<void*(void*)>(fn, 0x0)(fn), 0x8);
    if (world == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140ccd2c0));  // "Original clothing lock world dereference unavailable"
    std::uint32_t idx = F<std::uint32_t>(world, 0xe8);
    if (static_cast<std::int32_t>(idx) < 0)
        ThrowInvalidArgument(GB_GP(const char, 0x140ccd2f8));  // "Original current clothing lock dereference unavailable"
    char* b = F<char*>(world, 0x68);
    std::uint64_t n = static_cast<std::uint64_t>((F<char*>(world, 0x70) - b) >> 3) * 0xef7bdef7bdef7bdfull;
    std::uint64_t i = idx;
    if (i >= n) sub_140b99ad0(GB_GP(const char, 0x140cccff0), i, n);
    char* e = b + i * 248u;
    if (e == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140ccd2f8));
    return e;
}

// 0x1408de840 / 0x1408de8f0 / 0x1408de920 / 0x1408de950: fn(owner+0x3c).
void* ObjectOfOwner_1408de840(void* fn, void* owner) {
    std::int32_t key = F<std::int32_t>(owner, 0x3c);
    if (!Has(fn, 0x0)) sub_140b99cb0();
    return Inv<ObjFn>(fn, 0x0)(fn, &key);
}
void* ObjectOfOwner_1408de8f0(void* fn, void* owner) {
    std::int32_t key = F<std::int32_t>(owner, 0x3c);
    if (!Has(fn, 0x0)) sub_140b99cb0();
    return Inv<ObjFn>(fn, 0x0)(fn, &key);
}
void* ObjectOfOwner_1408de920(void* fn, void* owner) {
    std::int32_t key = F<std::int32_t>(owner, 0x3c);
    if (!Has(fn, 0x0)) sub_140b99cb0();
    return Inv<ObjFn>(fn, 0x0)(fn, &key);
}
void* ObjectOfOwner_1408de950(void* fn, void* owner) {
    std::int32_t key = F<std::int32_t>(owner, 0x3c);
    if (!Has(fn, 0x0)) sub_140b99cb0();
    return Inv<ObjFn>(fn, 0x0)(fn, &key);
}

// 0x1408de870 / 0x1408de980: camera of the context (functor +0xe0).
void* ShoeCamera_1408de870(void* ctx) {
    if (!Has(ctx, 0xe0)) sub_140b99cb0();
    void* cam = Inv<PtrFn>(ctx, 0xe0)(P(ctx, 0xe0));
    if (cam == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140ccd520));  // "Shoe camera unavailable"
    return cam;
}
void* PantsCamera_1408de980(void* ctx) {
    if (!Has(ctx, 0xe0)) sub_140b99cb0();
    void* cam = Inv<PtrFn>(ctx, 0xe0)(P(ctx, 0xe0));
    if (cam == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140ccd538));  // "Pants camera unavailable"
    return cam;
}

}  // namespace gt::world

GB_HOOK(0x1408dcc70, gt::world::FrontRecipeTrio_1408dcc70)
GB_HOOK(0x1408dd270, gt::world::Front2890_1408dd270)
GB_HOOK(0x1408dd830, gt::world::Front4278_1408dd830)
GB_HOOK(0x1408de160, gt::world::ObjectU16At_1408de160)
GB_HOOK(0x1408de1b0, gt::world::ObjectU16_6_1408de1b0)
GB_HOOK(0x1408de1f0, gt::world::Lambda_1408de1f0)
GB_HOOK(0x1408de4a0, gt::world::Lambda_1408de4a0)
GB_HOOK(0x1408de750, gt::world::ClothingLockEntry_1408de750)
GB_HOOK(0x1408de840, gt::world::ObjectOfOwner_1408de840)
GB_HOOK(0x1408de870, gt::world::ShoeCamera_1408de870)
GB_HOOK(0x1408de8f0, gt::world::ObjectOfOwner_1408de8f0)
GB_HOOK(0x1408de920, gt::world::ObjectOfOwner_1408de920)
GB_HOOK(0x1408de950, gt::world::ObjectOfOwner_1408de950)
GB_HOOK(0x1408de980, gt::world::PantsCamera_1408de980)
