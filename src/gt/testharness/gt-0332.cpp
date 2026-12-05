// Batch gt-0332 (index 331): gt-app functions at 0x140517ed0 .. 0x14051e8f0.
//
// Pre-conversion pass. Translated from text/chunks/140517ed0.asm and the
// ida-full Hex-Rays output. The functions belong to the offline verification
// harness of NativeWorldView (VerifyLuaLaserNative /
// VerifyLuaPlatformRenderingNative; names from the typeinfo objects the
// std::function managers return): lambda managers, the tile-source lambda
// invokers, packet-sending lambdas that throw std::runtime_error when the
// native receive path rejects them, the platform GPU pixel readback and the
// native cloud particle check.
//
// Landing pads are reproduced with RAII guards in the original order.
// The four large functions of the batch (0x140517ed0, 0x14051ce50,
// 0x14051e090, 0x14051e8f0) are left for a dedicated pass.
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_331_types.hpp"

using gt::b331::Fn;
using gt::b331::FnGuard;
using gt::b331::FnManager;
using gt::b331::PacketWithExtra;
using gt::b331::PixelReadback;
using gt::b331::RawString;
using gt::b331::StrGuard;
using gt::b331::U8Vec;
using gt::b331::U8VecGuard;

extern "C" {
// original code
void sub_14009c050(U8Vec* v, const std::uint8_t* first, const std::uint8_t* last);  // vector<u8> range assign
void sub_14016d2e0(U8Vec* v, std::uint64_t n);                         // vector<u8>::_M_default_append
std::int32_t sub_14074fa90(void* a, PacketWithExtra* pkt, void* b, Fn* f1, Fn* f2);
bool sub_14075d7d0(void* a, PacketWithExtra* pkt, void* b, std::int32_t c, Fn* f1, Fn* f2);
std::uint32_t sub_14073eb40(void* p, std::int32_t v);
void* sub_140008d50();                                                 // app
void sub_140512ae0(void* p, std::int32_t a, std::int32_t b);
std::uint64_t sub_140512de0(void* p, void* a2);
void sub_1406da0b0(void* p, std::int32_t a, std::int32_t b);
std::uint64_t sub_1405c51a0(std::uint32_t color, float x, float y, float w, float h);
void* sub_1401d0950(void* p);
std::uint64_t sub_1407a65a0(void* p, std::uint64_t xy);                // packed {float, float} in / out
// lambda managers / invokers referenced by the std::function objects
void sub_140527620();
void sub_1405276b0();
void sub_140527740();
void sub_1405308c0();
}

namespace gt::testharness {

namespace {

template <class T>
inline T& F(const void* base, std::int64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

inline std::int32_t CvtTrunc(float v) { return _mm_cvttss_si32(_mm_set_ss(v)); }

using GlGetIntegervFn = void (*)(std::uint32_t, std::int32_t*);
using GlReadPixelsFn = void (*)(std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint32_t, std::uint32_t,
                                void*);
using GlGetErrorFn = std::uint32_t (*)();

inline void* Ti(std::uint64_t va) { return const_cast<char*>(GB_GP(const char, va)); }

// Packet header shared by the harness senders: data[0] = type,
// data[0x2c] = b2c, data[0x30] = 8, header pointer set, extra empty.
inline void InitPacket(PacketWithExtra* p, std::uint8_t type, std::uint8_t b2c) {
    std::memset(p->data, 0, sizeof(p->data));
    p->data[0] = type;
    p->data[0x2c] = b2c;
    p->data[0x30] = 8;
    p->hdr = p->data;
    p->extra.b = nullptr;
    p->extra.e = nullptr;
    p->extra.c = nullptr;
}

inline void InitFn(Fn* f, FnManager mgr, void* inv) {
    f->storage[0] = nullptr;
    f->storage[1] = nullptr;
    f->mgr = mgr;
    f->inv = inv;
}

// Manager pattern A: functor stored locally, trivially copyable, no copy op.
inline bool ManagerLocalA(void** dst, void* src, int op, std::uint64_t ti) {
    if (op == 0) {
        *dst = Ti(ti);
    } else if (op == 1) {
        *dst = src;
    }
    return false;
}

// Manager pattern B: local functor, op 2 copies the pointer-sized capture.
inline bool ManagerLocalB(void** dst, void** src, int op, std::uint64_t ti) {
    if (op == 0) {
        *dst = Ti(ti);
    } else if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return false;
}

// Tile source lookup: tile (x, y) of the 32x18 world reached through the
// capture; out = {item (fg/bg by flag), width, height}.
inline std::uint32_t TileSourceLookup(void* const* cap, const std::int32_t* px, const std::int32_t* py,
                                      const std::uint8_t* fg, std::uint32_t* out) {
    char* w = static_cast<char*>(cap[0]);
    std::int32_t y = *py;
    std::uint8_t flag = *fg;
    std::int32_t x = *px;
    out[1] = F<std::uint32_t>(w, 0x38);
    out[2] = F<std::uint32_t>(w, 0x3c);
    if ((x | y) < 0 || x > 31 || y > 17) return 0;
    std::uint32_t idx = static_cast<std::uint32_t>(y) * 32u + static_cast<std::uint32_t>(x);
    char* t = F<char*>(w, 0x68) + static_cast<std::uint64_t>(idx) * 0xf8;
    std::uint16_t v = F<std::uint16_t>(t, 0x16);
    if (flag == 0) v = F<std::uint16_t>(t, 0x14);
    out[0] = v;
    return 1;
}

// Index check against a vector of 0x118-byte records at capture+8/+0x10.
inline bool RecordIndexValid(void* const* cap, const std::uint32_t* pidx) {
    std::uint32_t idx = *pidx;
    if (static_cast<std::int32_t>(idx) < 0) return false;
    char* o = static_cast<char*>(cap[0]);
    char* b = F<char*>(o, 0x8);
    std::uint64_t n =
        static_cast<std::uint64_t>(static_cast<std::int64_t>(F<char*>(o, 0x10) - b) >> 3) * 0xaf8af8af8af8af8bull;
    if (static_cast<std::uint64_t>(idx) >= n) return false;
    return reinterpret_cast<std::uint64_t>(b) + static_cast<std::uint64_t>(idx) * 0x118 != 0;
}

}  // namespace

// 0x14051bdc0: manager of VerifyLuaLaserNative()::{lambda(unsigned,bool)}::
// operator()::{lambda()#1}.
bool sub_14051bdc0(void** dst, void* src, int op) { return ManagerLocalA(dst, src, op, 0x140c76880); }

// 0x14051bdf0: invoker of VerifyLuaLaserNative()::{lambda(int,int,bool,
// gt::ClientLuaTileSource&)}.
std::uint32_t sub_14051bdf0(void* const* cap, const std::int32_t* x, const std::int32_t* y, const std::uint8_t* fg,
                            std::uint32_t* out) {
    return TileSourceLookup(cap, x, y, fg, out);
}

// 0x14051be60: manager of VerifyLuaLaserNative()::{lambda(int,int,bool,
// gt::ClientLuaTileSource&)}.
bool sub_14051be60(void** dst, void** src, int op) { return ManagerLocalB(dst, src, op, 0x140c76870); }

// 0x14051bea0: manager of VerifyLuaLaserNative()::{lambda(unsigned)}.
bool sub_14051bea0(void** dst, void** src, int op) { return ManagerLocalB(dst, src, op, 0x140c76860); }

// 0x14051bee0: manager of VerifyLuaLaserNative()::{lambda(string const&)}::
// operator()::{lambda(float,float)}.
bool sub_14051bee0(void** dst, void* src, int op) { return ManagerLocalA(dst, src, op, 0x140c76850); }

// 0x14051bf10: manager of VerifyLuaLaserNative()::{lambda(bool)}.
bool sub_14051bf10(void** dst, void** src, int op) { return ManagerLocalB(dst, src, op, 0x140c76830); }

// 0x14051bf50: manager of VerifyLuaPlatformRenderingNative()::
// {lambda(unsigned,unsigned)}::operator()::{lambda()}.
bool sub_14051bf50(void** dst, void* src, int op) { return ManagerLocalA(dst, src, op, 0x140c76808); }

// 0x14051bf80: manager of VerifyLuaPlatformRenderingNative()::
// {lambda(unsigned)}::operator()::{lambda()}.
bool sub_14051bf80(void** dst, void* src, int op) { return ManagerLocalA(dst, src, op, 0x140c767f8); }

// 0x14051bfb0: manager of VerifyLuaPlatformRenderingNative()::
// {lambda(float)}::operator()::{lambda(float,float)}.
bool sub_14051bfb0(void** dst, void* src, int op) { return ManagerLocalA(dst, src, op, 0x140c767c8); }

// 0x14051bfe0: invoker of VerifyLuaPlatformRenderingNative()::{lambda(int,int,
// bool,gt::ClientLuaTileSource&)}.
std::uint32_t sub_14051bfe0(void* const* cap, const std::int32_t* x, const std::int32_t* y, const std::uint8_t* fg,
                            std::uint32_t* out) {
    return TileSourceLookup(cap, x, y, fg, out);
}

// 0x14051c050: manager of VerifyLuaPlatformRenderingNative()::{lambda(int,int,
// bool,gt::ClientLuaTileSource&)}.
bool sub_14051c050(void** dst, void** src, int op) { return ManagerLocalB(dst, src, op, 0x140c767e8); }

// 0x14051c090: manager of VerifyLuaPlatformRenderingNative()::{lambda(unsigned)#2}.
bool sub_14051c090(void** dst, void** src, int op) { return ManagerLocalB(dst, src, op, 0x140c767d8); }

// 0x14051c0e0 / 0x14051c130: invokers of the lambda(unsigned) checks: index
// within the 0x118-byte record vector.
bool sub_14051c0e0(void* const* cap, const std::uint32_t* idx) { return RecordIndexValid(cap, idx); }
bool sub_14051c130(void* const* cap, const std::uint32_t* idx) { return RecordIndexValid(cap, idx); }

// 0x14051c180: manager of VerifyLuaLaserNative()::{lambda(string const&)}
// (heap-stored 0x38-byte capture).
bool sub_14051c180(void** dst, void** src, int op) {
    if (op == 0) {
        *dst = Ti(0x140c76840);
    } else if (op == 1) {
        *dst = *src;
    } else if (op == 2) {
        void* s = *src;
        void* p = sub_140af2030(0x38);
        std::memcpy(p, s, 0x38);
        *dst = p;
    } else if (op == 3) {
        if (*dst != nullptr) sub_140af1ff0(*dst, 0x38);
    }
    return false;
}

// 0x14051c220: invoker of VerifyLuaLaserNative()::{lambda(string const&)}.
std::uint64_t sub_14051c220(void* const* cap, void* str) { return sub_140512de0(cap[0], str); }

// 0x14051c230: full-screen fill with colour 0x000000ff.
std::uint64_t sub_14051c230() {
    float w = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
    float h = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    return sub_1405c51a0(0xffu, 0.0f, 0.0f, w, h);
}

// 0x14051c270: laser harness step: optional reset, send the type-5 full-tile
// update (data[0x2c] = 4, extra = {0x0e}) and require that it is accepted.
void sub_14051c270(void* const* cap, const std::uint8_t* reset) {
    if (*reset != 0) sub_140512ae0(cap[0], 0, 1);
    void** st = static_cast<void**>(cap[0]);
    PacketWithExtra p;
    InitPacket(&p, 5, 4);
    U8VecGuard gx{&p.extra};
    {
        std::uint64_t tmp = 0xe;
        const std::uint8_t* t = reinterpret_cast<const std::uint8_t*>(&tmp);
        sub_14009c050(&p.extra, t, t + 8);
    }
    bool ok;
    {
        Fn fb;
        InitFn(&fb, nullptr, nullptr);
        FnGuard gb{&fb};
        Fn fa;
        InitFn(&fa, reinterpret_cast<FnManager>(GB_G(void*, 0x140c76890)),  // 0x14051bdc0
               reinterpret_cast<void*>(&sub_140527620));
        FnGuard ga{&fa};
        ok = static_cast<std::uint8_t>(sub_14074fa90(st[0], &p, st[1], &fa, &fb)) != 0;
    }
    if (!ok) gt::b331::ThrowRuntimeErrorC(GB_GP(const char, 0x140c75700));  // "native laser FullTileUpdate rejected"
    sub_1406da0b0(*static_cast<void**>(st[2]), 4, 8);
}

// 0x14051c4b0: if (!ok) throw std::runtime_error(msg).
void sub_14051c4b0(std::uint8_t ok, const RawString* msg) {
    if (ok != 0) return;
    gt::b331::ThrowRuntimeErrorS(msg);
}

// 0x14051c510: platform lambda(unsigned,unsigned): send the type-5 full-tile
// packet (data[0x2c] = a2, extra = {0x66}) and require acceptance.
void sub_14051c510(void* const* cap, std::uint8_t a2) {
    PacketWithExtra p;
    InitPacket(&p, 5, a2);
    U8VecGuard gx{&p.extra};
    {
        std::uint64_t tmp = 0x66;
        const std::uint8_t* t = reinterpret_cast<const std::uint8_t*>(&tmp);
        sub_14009c050(&p.extra, t, t + 8);
    }
    RawString msg;
    gt::b331::StrFromLong(&msg, "Platform102 full tile receive failed", 36);
    StrGuard gs{&msg};
    Fn fb;
    InitFn(&fb, nullptr, nullptr);
    FnGuard gb{&fb};
    Fn fa;
    InitFn(&fa, reinterpret_cast<FnManager>(GB_G(void*, 0x140c768c0)),  // 0x14051bf50
           reinterpret_cast<void*>(&sub_1405276b0));
    FnGuard ga{&fa};
    if (static_cast<std::uint8_t>(sub_14074fa90(cap[1], &p, cap[2], &fa, &fb)) == 0)
        gt::b331::ThrowRuntimeErrorS(&msg);
}

// 0x14051c7a0: platform lambda(unsigned): send a type-8 packet
// (data[0x2c] = a2, u32 at +0x14 = max(1, n >> 1)) through sub_14075d7d0 and
// require acceptance.
void sub_14051c7a0(void* const* cap, std::uint8_t a2) {
    PacketWithExtra p;
    InitPacket(&p, 8, a2);
    U8VecGuard gx{&p.extra};
    std::uint32_t v = sub_14073eb40(*static_cast<void**>(cap[0]), 0x34) >> 1;
    if (v == 0) v = 1;
    F<std::uint32_t>(p.hdr, 0x14) = v;
    RawString msg;
    gt::b331::StrFromLong(&msg, "Platform102 native damage receive failed", 40);
    StrGuard gs{&msg};
    void* a = cap[2];
    std::int32_t c;
    if (F<std::uint8_t>(sub_140008d50(), 0x1e4) != 0)
        c = F<std::int32_t>(sub_140008d50(), 0x1cc);
    else
        c = F<std::int32_t>(sub_140008d50(), 0x1d4);
    Fn fa;
    InitFn(&fa, reinterpret_cast<FnManager>(GB_G(void*, 0x140c768f0)),  // 0x14051bf80
           reinterpret_cast<void*>(&sub_140527740));
    FnGuard ga{&fa};
    Fn fb;
    InitFn(&fb, nullptr, nullptr);
    FnGuard gb{&fb};
    if (!sub_14075d7d0(a, &p, cap[3], c, &fb, &fa)) gt::b331::ThrowRuntimeErrorS(&msg);
}

// 0x14051ca80: read back the platform region (48 px per unit, scaled to the
// GL viewport) around the projected position of `obj` with glReadPixels.
PixelReadback* sub_14051ca80(PixelReadback* out, void* const* obj, float z) {
    std::int32_t vp[4] = {0, 0, 0, 0};
    GB_G(GlGetIntegervFn, 0x140df4e38)(0xba2, vp);  // glGetIntegerv(GL_VIEWPORT)
    void* o = sub_1401d0950(obj[0]);
    float zz = z - GB_G(float, 0x140c768f8);
    std::uint32_t zbits;
    std::memcpy(&zbits, &zz, 4);
    std::uint64_t r = sub_1407a65a0(o, static_cast<std::uint64_t>(zbits) | 0x437a000000000000ull);
    float px;
    float py;
    {
        std::uint32_t lo = static_cast<std::uint32_t>(r);
        std::uint32_t hi = static_cast<std::uint32_t>(r >> 32);
        std::memcpy(&px, &lo, 4);
        std::memcpy(&py, &hi, 4);
    }
    out->pixels.c = nullptr;
    float sx = static_cast<float>(vp[2]) / static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
    float sy = static_cast<float>(vp[3]) / static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    out->pixels.b = nullptr;
    out->pixels.e = nullptr;
    const float* k = GB_GP(const float, 0x140c76950);  // {48, 48}
    out->w = CvtTrunc((F<float>(obj, 0x8) * k[0]) * sx);
    out->h = CvtTrunc((F<float>(obj, 0xc) * k[1]) * sy);
    struct ResultGuard {
        U8Vec* v;
        bool armed;
        ~ResultGuard() {
            if (armed && v->b != nullptr) sub_140af1ff0(v->b, static_cast<std::uint64_t>(v->c - v->b));
        }
    } gv{&out->pixels, true};
    std::int32_t x;
    std::int32_t yb;
    {
        RawString msg;
        gt::b331::StrFromLong(&msg, "platform pixel region outside viewport", 38);
        StrGuard gs{&msg};
        std::int32_t w = out->w;
        if (w <= 0) gt::b331::ThrowRuntimeErrorS(&msg);
        std::int32_t h = out->h;
        if (h <= 0) gt::b331::ThrowRuntimeErrorS(&msg);
        x = vp[0] + CvtTrunc(sx * px);
        if (x < vp[0]) gt::b331::ThrowRuntimeErrorS(&msg);
        std::int32_t top = vp[3] + vp[1] - CvtTrunc(sy * py);
        yb = top;
        if (top - h < vp[1]) gt::b331::ThrowRuntimeErrorS(&msg);
        if (x + w > vp[0] + vp[2]) gt::b331::ThrowRuntimeErrorS(&msg);
        if (top > vp[1] + vp[3]) gt::b331::ThrowRuntimeErrorS(&msg);
    }
    std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(out->w) *
                                                 static_cast<std::int64_t>(out->h))
                      << 2;
    std::uint64_t cur = static_cast<std::uint64_t>(out->pixels.e - out->pixels.b);
    if (cur < n) {
        sub_14016d2e0(&out->pixels, n - cur);
    } else if (n < cur) {
        std::uint8_t* ne = out->pixels.b + n;
        if (out->pixels.e != ne) out->pixels.e = ne;
    }
    GB_G(GlReadPixelsFn, 0x140df4eb0)(x, yb - out->h, out->w, out->h, 0x1908, 0x1401, out->pixels.b);  // glReadPixels
    {
        RawString msg;
        gt::b331::StrFromLong(&msg, "platform GPU readback error", 27);
        StrGuard gs{&msg};
        if (GB_G(GlGetErrorFn, 0x140df4e28)() != 0)  // glGetError
            gt::b331::ThrowRuntimeErrorS(&msg);
    }
    gv.armed = false;
    return out;
}

// 0x14051de70: source harness: send the type-5 full-tile packet
// (data[0x2c] = a2, extra = {a3}), count the check, require acceptance.
void sub_14051de70(void* const* cap, std::uint8_t a2, std::uint8_t a3) {
    PacketWithExtra p;
    InitPacket(&p, 5, a2);
    U8VecGuard gx{&p.extra};
    {
        std::uint8_t tmp[8] = {a3, 0, 0, 0, 0, 0, 0, 0};
        sub_14009c050(&p.extra, tmp, tmp + 8);
    }
    std::int32_t** counter = static_cast<std::int32_t**>(cap[0]);
    Fn fb;
    InitFn(&fb, nullptr, nullptr);
    FnGuard gb{&fb};
    Fn fa;
    InitFn(&fa, reinterpret_cast<FnManager>(GB_G(void*, 0x140c769b0)),  // 0x140527800
           reinterpret_cast<void*>(&sub_1405308c0));
    FnGuard ga{&fa};
    std::int32_t ok = sub_14074fa90(cap[1], &p, cap[2], &fa, &fb);
    **counter += 1;
    if (static_cast<std::uint8_t>(ok) == 0)
        gt::b331::ThrowRuntimeErrorC(GB_GP(const char, 0x140c75790));  // "native source full-tile receipt failed"
}

// 0x14051e710: exactly one native cloud particle (type 1) must exist in the
// 512-entry particle array at +0x1f10 (stride 0x38), moved to (x, y), with
// scale 2.0 and owner 0.  Every check bumps the harness check counter.
void sub_14051e710(void* const* cap, float x, float y) {
    std::int32_t* counter = *static_cast<std::int32_t**>(cap[0]);
    char* base = static_cast<char*>(cap[1]);
    char* first = base + 0x1f10;
    char* last = base + 0x8f10;
    std::int64_t count = 0;
    for (char* q = first; q != last; q += 0x38)
        if (F<std::int32_t>(q, 0) == 1) ++count;
    *counter += 1;
    if (count != 1)
        gt::b331::ThrowRuntimeErrorC(GB_GP(const char, 0x140c757f0));  // "expected one actual native cloud particle"
    for (char* q = first; q != last; q += 0x38) {
        if (F<std::int32_t>(q, 0) != 1) continue;
        std::int32_t c = *counter;
        if (!(x == F<float>(q, 0x4)) || !(y == F<float>(q, 0x8))) {
            *counter = c + 1;
            gt::b331::ThrowRuntimeErrorC(
                GB_GP(const char, 0x140c75820));  // "actual native cloud stayed at original tile coordinates"
        }
        *counter = c + 1;
        if (!(F<float>(q, 0x18) == GB_G(float, 0x140c76a08)) || F<std::int32_t>(q, 0x30) != 0) {
            *counter = c + 2;
            gt::b331::ThrowRuntimeErrorC(GB_GP(const char, 0x140c75858));  // "native cloud scale or owner changed"
        }
        *counter = c + 2;
    }
}

}  // namespace gt::testharness

GB_HOOK(0x14051bdc0, gt::testharness::sub_14051bdc0)
GB_HOOK(0x14051bdf0, gt::testharness::sub_14051bdf0)
GB_HOOK(0x14051be60, gt::testharness::sub_14051be60)
GB_HOOK(0x14051bea0, gt::testharness::sub_14051bea0)
GB_HOOK(0x14051bee0, gt::testharness::sub_14051bee0)
GB_HOOK(0x14051bf10, gt::testharness::sub_14051bf10)
GB_HOOK(0x14051bf50, gt::testharness::sub_14051bf50)
GB_HOOK(0x14051bf80, gt::testharness::sub_14051bf80)
GB_HOOK(0x14051bfb0, gt::testharness::sub_14051bfb0)
GB_HOOK(0x14051bfe0, gt::testharness::sub_14051bfe0)
GB_HOOK(0x14051c050, gt::testharness::sub_14051c050)
GB_HOOK(0x14051c090, gt::testharness::sub_14051c090)
GB_HOOK(0x14051c0e0, gt::testharness::sub_14051c0e0)
GB_HOOK(0x14051c130, gt::testharness::sub_14051c130)
GB_HOOK(0x14051c180, gt::testharness::sub_14051c180)
GB_HOOK(0x14051c220, gt::testharness::sub_14051c220)
GB_HOOK(0x14051c230, gt::testharness::sub_14051c230)
GB_HOOK(0x14051c270, gt::testharness::sub_14051c270)
GB_HOOK(0x14051c4b0, gt::testharness::sub_14051c4b0)
GB_HOOK(0x14051c510, gt::testharness::sub_14051c510)
GB_HOOK(0x14051c7a0, gt::testharness::sub_14051c7a0)
GB_HOOK(0x14051ca80, gt::testharness::sub_14051ca80)
GB_HOOK(0x14051de70, gt::testharness::sub_14051de70)
GB_HOOK(0x14051e710, gt::testharness::sub_14051e710)
