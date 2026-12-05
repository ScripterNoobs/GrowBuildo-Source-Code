// Batch gt-0306 (work/batches.json index 305): gt-app functions at
// 0x14047b340..0x140483e6d.  Translated from
// rebuild-asm/text/chunks/14047b340.asm with the ida-full Hex-Rays output as a
// hint only (it lost the double arguments of the chrome painter calls, read
// the viewport-size globals directly although the code loads them through the
// refptr slots 0x140d099a0 / 0x140d099b0, and could not follow the
// exception paths).  Landing pads reproduced from the LSDA call-site tables
// (gb-analysis-scratch/b258/lsda.py).
//
// Names: the std::function managers return the typeinfo of lambdas of
// gt::VerifyCustomStoreNative() / gt::VerifyCustomStorePopupNative(...)
// (typeinfo strings at 0x140c63220..0x140c632e0), so this batch is the custom
// store native self-test.  The functions without RTTI evidence keep sub_ names.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_305_types.hpp"

// catch (const std::exception&): same linkonce replica of
// __cxxabiv1::__class_type_info's vtable as src/gt/testharness/gt-0239.cpp
// (slots point at the ORIGINAL members, original vtable at 0x140d10e70);
// libsupc++ compares type_info by name, so the handler matches the original
// std::exception typeinfo used by the original LSDA.
__asm__(".section .rdata$_ZTVN10__cxxabiv117__class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv117__class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv117__class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c5d0\n"   // typeinfo for __cxxabiv1::__class_type_info
        ".quad gb_image_base + 0xa26bc0\n"   // ~__class_type_info (D1)
        ".quad gb_image_base + 0xa26b90\n"   // ~__class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __do_catch
        ".quad gb_image_base + 0xa29440\n"   // __do_upcast(const __class_type_info*, void**)
        ".quad gb_image_base + 0xa29410\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa294d0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa29550\n"   // __do_find_public_src
        ".text\n");

using gt::inventory::CxxString;
using gt::store::b305::ByteVector;
using gt::store::b305::ChromeParams;
using gt::store::b305::Entry0e0;
using gt::store::b305::Entry0e0Vector;
using gt::store::b305::Result9;
using gt::store::b305::Vec2d;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                               // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                       // operator delete(void*, size_t)
void sub_140acf650(CxxString* s);                                      // basic_string::_M_dispose
void* sub_140af2120(std::uint64_t size);                               // __cxa_allocate_exception
void sub_140af2410(void* exc);                                         // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);   // __cxa_throw
void sub_140abd5c0(void* exc, const char* what);                       // std::runtime_error(const char*)
void sub_140abd840(void* exc);                                         // ~runtime_error
[[noreturn]] void sub_140b99a30(const char* what);                     // std::__throw_length_error
void* memset(void* d, int c, std::uint64_t n);                         // import thunk 0x1409e1248
int memcmp(const void* a, const void* b, std::uint64_t n);             // import thunk 0x1409e1468
double round(double x);                                                // import thunk 0x1409e1560

// original code
void sub_1405e3160();                                                  // GL state reset before drawing
void sub_1405c4ab0();
void sub_14047b340(ChromeParams* p, std::uint32_t top_only);           // chrome painter (this batch)
std::uint32_t sub_1404781c0(double x, double y);                       // read framebuffer pixel
void sub_1404782a0(std::uint32_t* checks, std::uint32_t ok, const char* what);  // counted check
void sub_140305160(const char* fmt, ...);                              // log
void sub_1405c0d60(const char* fmt, ...);                              // error log
void sub_1408f3a30(Entry0e0Vector* out, void* src);
void sub_1403a0ff0(Entry0e0Vector* v);                                 // vector<Entry0e0>::~vector
ByteVector* sub_14047fd40(ByteVector* out);                            // this batch
}

namespace gt::store {

namespace {

// OpenGL entry points through the original IAT slots.
using GlEnum1Fn = void (*)(std::uint32_t);
using GlIsEnabledFn = std::uint8_t (*)(std::uint32_t);
using GlGetIntegervFn = void (*)(std::uint32_t, std::int32_t*);
using GlClearColorFn = void (*)(float, float, float, float);
using GlScissorFn = void (*)(std::int32_t, std::int32_t, std::int32_t, std::int32_t);
using GlReadPixelsFn = void (*)(std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint32_t,
                                std::uint32_t, void*);
using GlGetErrorFn = std::uint32_t (*)();

inline void glClear_(std::uint32_t m) { GB_G(GlEnum1Fn, 0x140df4da0)(m); }
inline void glClearColor_(float r, float g, float b, float a) { GB_G(GlClearColorFn, 0x140df4da8)(r, g, b, a); }
inline void glDisable_(std::uint32_t c) { GB_G(GlEnum1Fn, 0x140df4de8)(c); }
inline void glEnable_(std::uint32_t c) { GB_G(GlEnum1Fn, 0x140df4e08)(c); }
inline std::uint32_t glGetError_() { return GB_G(GlGetErrorFn, 0x140df4e28)(); }
inline void glGetIntegerv_(std::uint32_t n, std::int32_t* v) { GB_G(GlGetIntegervFn, 0x140df4e38)(n, v); }
inline std::uint8_t glIsEnabled_(std::uint32_t c) { return GB_G(GlIsEnabledFn, 0x140df4e58)(c); }
inline void glReadPixels_(std::int32_t x, std::int32_t y, std::int32_t w, std::int32_t h, std::uint32_t f,
                          std::uint32_t t, void* p) {
    GB_G(GlReadPixelsFn, 0x140df4eb0)(x, y, w, h, f, t, p);
}
inline void glScissor_(std::int32_t x, std::int32_t y, std::int32_t w, std::int32_t h) {
    GB_G(GlScissorFn, 0x140df4ec8)(x, y, w, h);
}

// Frees an exception object if its constructor throws (__cxa_free_exception
// landing pad of the original).
struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140abd5c0(exc, what);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

inline void StrInitEmpty(CxxString* s) {
    s->ptr = s->buf;
    s->length = 0;
    s->buf[0] = 0;
}

// Inline ~basic_string (normal path of the original).
inline void StrDestroy(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// Destroys the two strings of a ChromeParams block at scope exit; the
// original disposes them inline on the normal path and via _M_dispose
// (+0xc0 first, then +0xa0) in the landing pad.
struct ChromeParamsGuard {
    ChromeParams* p;
    ~ChromeParamsGuard() {
        StrDestroy(&p->str_c0);
        StrDestroy(&p->str_a0);
    }
};

// Scaled alpha channel: (c & ~0xff) | round((c & 0xff) * a).
inline std::uint32_t ScaleAlpha(std::uint32_t c, double a) {
    double v = static_cast<double>(static_cast<std::uint32_t>(c & 0xff)) * a;
    double rv = round(v);
    __asm__("" : "+x"(rv));  // keep the round() import call + cvttsd2si (no llround fusion)
    std::int64_t r = static_cast<std::int64_t>(rv);
    return (c & 0xffffff00u) | static_cast<std::uint32_t>(r);
}

}  // namespace

// 0x14047c870: paint the store chrome for a rectangle with an alpha factor.
// rect: four doubles copied to +0x08; radius in xmm1; two packed colours; the
// fifth (stack) argument is the opacity, clamped to [0, 1).
void DrawChromeWithOpacity(const double* rect, double radius, std::uint32_t color_top,
                           std::uint32_t color_bottom, double opacity) {
    double a = 1.0;  // 0x140c60870
    ChromeParams p;
    std::memset(p.value_28, 0, sizeof(p.value_28));
    p.value_00 = 0;
    std::memcpy(p.rect, rect, 32);
    p.value_68 = 0;
    p.value_78 = 0;
    p.value_88 = 0;
    p.value_90 = 0;
    p.value_98 = 0;
    StrInitEmpty(&p.str_a0);
    StrInitEmpty(&p.str_c0);
    p.radius = radius;
    ChromeParamsGuard guard{&p};
    if (a > opacity) a = (opacity > 0.0) ? opacity : 0.0;  // maxsd opacity, 0.0
    p.color_top = ScaleAlpha(color_top, a);
    p.color_bottom = ScaleAlpha(color_bottom, a);
    sub_14047b340(&p, 0);
}

namespace {

// Restores the caller's scissor box and GL_SCISSOR_TEST / GL_BLEND state.
struct ChromeStateRestore {
    const std::int32_t* box;
    const std::uint8_t* scissor_on;
    const std::uint8_t* blend_on;
    ~ChromeStateRestore() {
        glScissor_(box[0], box[1], box[2], box[3]);
        if (*scissor_on) glEnable_(0xc11);
        else glDisable_(0xc11);
        if (*blend_on) glEnable_(0xbe2);
        else glDisable_(0xbe2);
    }
};

}  // namespace

// 0x14047d6f0: custom store chrome self-test ("Custom store chrome: %u checks
// PASS ..."); returns 1 on success, 0 when a std::exception was caught.
std::uint32_t VerifyCustomStoreChrome() {
    std::uint32_t checks = 0;
    std::uint8_t scissor_on = glIsEnabled_(0xc11);
    std::int32_t box[4] = {0, 0, 0, 0};
    std::uint8_t blend_on = glIsEnabled_(0xbe2);
    glGetIntegerv_(0xc10, box);
    std::uint32_t result;
    {
        ChromeStateRestore restore{box, &scissor_on, &blend_on};
        try {
            sub_1405e3160();
            glDisable_(0xc11);
            glDisable_(0xbe2);
            glClearColor_(0.0f, 0.0f, 0.0f, 1.0f);
            glClear_(0x4000);
            if (GB_G(std::uint8_t, 0x140b9bd40) != 0) sub_1405c4ab0();

            ChromeParams p;
            std::memcpy(&p.rect[0], GB_GP(const char, 0x140c60ac0), 16);
            p.value_00 = 0;
            std::memcpy(&p.rect[2], GB_GP(const char, 0x140c60ad0), 16);
            p.value_68 = 0;
            p.color_top = 0xffffffffu;
            p.color_bottom = 0xffffffffu;
            p.value_88 = 0;
            p.value_90 = 0;
            p.value_98 = 0;
            StrInitEmpty(&p.str_a0);
            StrInitEmpty(&p.str_c0);
            std::memset(p.value_28, 0, sizeof(p.value_28));
            p.radius = GB_G(double, 0x140c60ae0);  // 13.7 (movq: +0x78 = 0)
            p.value_78 = 0;
            ChromeParamsGuard guard{&p};
            sub_14047b340(&p, 0);

            std::uint32_t px = sub_1404781c0(GB_G(double, 0x140c60af8), GB_G(double, 0x140c60af0));
            sub_1404782a0(&checks, static_cast<std::uint8_t>(px) > 0xfa ? 1u : 0u,
                          GB_GP(const char, 0x140c60148));
            double c40 = GB_G(double, 0x140c60ab0);
            px = sub_1404781c0(c40, c40);
            sub_1404782a0(&checks, static_cast<std::uint8_t>(px) == 0 ? 1u : 0u, GB_GP(const char, 0x140c60178));

            std::uint32_t partial = 0;
            for (std::int32_t yy = 0x28; yy != 0x37; ++yy) {
                double y = static_cast<double>(yy);
                for (std::int32_t xx = 0x28; xx != 0x37; ++xx) {
                    std::uint32_t v = sub_1404781c0(static_cast<double>(xx), y);
                    partial += static_cast<std::uint8_t>(v - 6) < 0xf4 ? 1u : 0u;
                }
            }
            sub_1404782a0(&checks, partial > 2 ? 1u : 0u, GB_GP(const char, 0x140c601b0));
            sub_1404782a0(&checks, glIsEnabled_(0xbe2) == 0 ? 1u : 0u, GB_GP(const char, 0x140c601e8));
            glClear_(0x4000);
            sub_14047b340(&p, 1);

            std::uint32_t ok = 0;
            px = sub_1404781c0(GB_G(double, 0x140c60b08), GB_G(double, 0x140c60b00));
            if (static_cast<std::uint8_t>(px) > 0xfa) {
                px = sub_1404781c0(GB_G(double, 0x140c60b10), GB_G(double, 0x140c60b00));
                ok = static_cast<std::uint8_t>(px) > 0xfa ? 1u : 0u;
            }
            sub_1404782a0(&checks, ok, GB_GP(const char, 0x140c60218));

            std::int32_t vp[4] = {0, 0, 0, 0};
            glGetIntegerv_(0xba2, vp);
            glEnable_(0xc11);
            glScissor_(vp[0] + 3, vp[1] + 7, vp[2] - 12, vp[3] - 14);
            std::int32_t before[4] = {0, 0, 0, 0};
            std::int32_t after[4] = {0, 0, 0, 0};
            glGetIntegerv_(0xc10, before);
            glEnable_(0xbe2);
            p.color_top = 0x80d0f0ffu;
            p.color_bottom = 0x205070ffu;
            sub_14047b340(&p, 0);
            glGetIntegerv_(0xc10, after);
            ok = 0;
            if (glIsEnabled_(0xc11) != 0) ok = memcmp(before, after, 16) == 0 ? 1u : 0u;
            sub_1404782a0(&checks, ok, GB_GP(const char, 0x140c60248));
            sub_1404782a0(&checks, glIsEnabled_(0xbe2) != 0 ? 1u : 0u, GB_GP(const char, 0x140c60278));

            double c100 = GB_G(double, 0x140c60b20);
            std::uint32_t top = sub_1404781c0(c100, GB_G(double, 0x140c60b18));
            std::uint32_t bottom = sub_1404781c0(c100, GB_G(double, 0x140c60b28));
            ok = 0;
            if (static_cast<std::int32_t>(static_cast<std::uint8_t>(top)) >
                static_cast<std::int32_t>(static_cast<std::uint8_t>(bottom)) + 20)
                ok = static_cast<std::int32_t>(static_cast<std::uint8_t>(top >> 16)) >
                             static_cast<std::int32_t>(static_cast<std::uint8_t>(bottom >> 16)) + 20
                         ? 1u
                         : 0u;
            sub_1404782a0(&checks, ok, GB_GP(const char, 0x140c602a8));
            sub_1404782a0(&checks, glGetError_() == 0 ? 1u : 0u, GB_GP(const char, 0x140c602e0));
            sub_140305160(GB_GP(const char, 0x140c60310), checks);
            result = 1;
        } catch (const std::exception& e) {
            sub_1405c0d60(GB_GP(const char, 0x140c60388), checks, e.what());
            result = 0;
        }
    }
    return result;
}

// 0x14047dd70: counted expectation; throws std::runtime_error(what) when ok
// is false.  Counter 0x140defba0.
void Expect(std::uint8_t ok, const char* what) {
    ++GB_G(std::int32_t, 0x140defba0);
    if (ok != 0) return;
    ThrowRuntimeError(what);
}

// 0x14047dde0: reset GL state and clear to the store background colour.
void ClearStoreBackground() {
    sub_1405e3160();
    glDisable_(0xc11);
    glClearColor_(0.08f, 0.19f, 0.24f, 1.0f);  // 0x140c60b38 / b34 / b30 / 0x140c60928
    glClear_(0x4000);
}

// 0x14047de30: read one RGBA pixel at logical (x, y) of the current viewport.
std::uint32_t ReadViewportPixel(double x, double y) {
    sub_1405e3160();
    std::int32_t vp[4] = {0, 0, 0, 0};
    glGetIntegerv_(0xba2, vp);
    std::uint32_t pixel = 0;
    std::int32_t py = vp[1] + vp[3] - 1;
    double fy = static_cast<double>(vp[3]) * y;
    double fx = static_cast<double>(vp[2]) * x;
    double sh = static_cast<double>(static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)));
    py -= static_cast<std::int32_t>(fy / sh);
    double sw = static_cast<double>(static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)));
    std::int32_t px = static_cast<std::int32_t>(fx / sw) + vp[0];
    glReadPixels_(px, py, 1, 1, 0x1908, 0x1401, &pixel);
    return pixel;
}

// 0x14047fc60: byte +0x80 of the first entry with kind 6 and +0x98 == 3 in
// the list built by 0x1408f3a30 from src, or 0.
std::uint32_t FindEntryValue(void* src) {
    Entry0e0Vector v;
    sub_1408f3a30(&v, src);
    Entry0e0* b = v.begin;
    Entry0e0* e = v.end;
    if (e != b) {
        for (Entry0e0* it = b; it != e; ++it) {
            if (it->kind == 6 && it->value_98 == 3) {
                std::uint32_t r = it->value_80;
                sub_1403a0ff0(&v);
                return r;
            }
        }
        for (Entry0e0* it = b; it != e; ++it) {
            StrDestroy(&it->str_c0);
            StrDestroy(&it->str_a0);
        }
    }
    if (v.begin != nullptr)
        sub_140af1ff0(v.begin, static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(v.cap) -
                                                          reinterpret_cast<std::uint8_t*>(v.begin)));
    return 0;
}

namespace {
// Landing pad of 0x14047fd40 around __throw_length_error: frees out->begin.
struct ByteVectorUnwind {
    ByteVector* v;
    ~ByteVectorUnwind() {
        if (v->begin != nullptr)
            sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
    }
};
}  // namespace

// 0x14047fd40: read the whole viewport as RGBA bytes into a new vector.
ByteVector* ReadViewportPixels(ByteVector* out) {
    sub_1405e3160();
    std::int32_t vp[4] = {0, 0, 0, 0};
    glGetIntegerv_(0xba2, vp);
    std::int64_t w = vp[2];
    std::int64_t h = vp[3];
    std::int64_t n = static_cast<std::int64_t>(static_cast<std::uint64_t>(w * h) << 2);
    if (n < 0) {
        ByteVectorUnwind unwind{out};
        sub_140b99a30(GB_GP(const char, 0x140c60400));  // "cannot create std::vector larger than max_size()"
    }
    std::uint8_t* p;
    std::uint8_t* end;
    if (n != 0) {
        p = static_cast<std::uint8_t*>(sub_140af2030(static_cast<std::uint64_t>(n)));
        end = p + n;
        out->begin = p;
        out->cap = end;
        p[0] = 0;
        memset(p + 1, 0, static_cast<std::uint64_t>(n - 1));
    } else {
        out->begin = nullptr;
        p = nullptr;
        end = nullptr;
        out->cap = nullptr;
    }
    out->end = end;
    glReadPixels_(vp[0], vp[1], static_cast<std::int32_t>(w), static_cast<std::int32_t>(h), 0x1908, 0x1401, p);
    return out;
}

// ---- std::function invokers / managers of the VerifyCustomStoreNative lambdas.

// 0x1404837c0: invoker returning the captured 64-bit value (*capture).
std::uint64_t Invoke_LoadQword(void* const* functor) {
    return **reinterpret_cast<std::uint64_t* const*>(functor);
}

// 0x1404837d0: invoker returning !*capture (byte).
std::uint32_t Invoke_NotByte(void* const* functor) {
    return static_cast<std::uint32_t>(**reinterpret_cast<std::uint8_t* const*>(functor)) ^ 1u;
}

// 0x1404837e0: invoker building a 9-byte result from the captured byte.
Result9* Invoke_MakeResult(Result9* out, void* const* functor) {
    std::uint8_t v = **reinterpret_cast<std::uint8_t* const*>(functor);
    out->b0 = 0;
    out->b2 = 0;
    out->d4 = 2;
    out->b8 = 0;
    out->b1 = v;
    return out;
}

namespace {

// _M_manager of an empty lambda stored locally: 0 = type_info, 1 = functor
// pointer, clone/destroy are no-ops.
inline bool ManageEmpty(void** dest, void* src, std::int32_t op, void* tinfo) {
    if (op != 0) {
        if (op == 1) *dest = src;
        return false;
    }
    *dest = tinfo;
    return false;
}

// _M_manager of a locally stored 8-byte lambda.
inline bool ManageLocal8(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) *dest = *src;
    return false;
}

// _M_manager of a heap-stored lambda of Size bytes.
template <std::uint64_t Size>
inline bool ManageHeap(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        void* from = *src;
        void* p = sub_140af2030(Size);
        std::memcpy(p, from, Size);
        *dest = p;
    } else if (op == 3) {
        if (*dest != nullptr) sub_140af1ff0(*dest, Size);
    }
    return false;
}

}  // namespace

// 0x140483800: lambda(std::string const&)#2
bool Manager_StrLambda2(void** dest, void* src, std::int32_t op) {
    return ManageEmpty(dest, src, op, GB_GP(void, 0x140c63280));
}
// 0x140483830: lambda()#2
bool Manager_VoidLambda2(void** dest, void* src, std::int32_t op) {
    return ManageEmpty(dest, src, op, GB_GP(void, 0x140c63290));
}
// 0x140483860: lambda(int)#1
bool Manager_IntLambda1(void** dest, void* src, std::int32_t op) {
    return ManageEmpty(dest, src, op, GB_GP(void, 0x140c632a0));
}
// 0x140483890: lambda(bool)#2
bool Manager_BoolLambda2(void** dest, void* src, std::int32_t op) {
    return ManageEmpty(dest, src, op, GB_GP(void, 0x140c632b0));
}
// 0x1404838c0: lambda(bool)#1
bool Manager_BoolLambda1(void** dest, void* src, std::int32_t op) {
    return ManageEmpty(dest, src, op, GB_GP(void, 0x140c632c0));
}
// 0x1404838f0: lambda(std::string const&)#1
bool Manager_StrLambda1(void** dest, void* src, std::int32_t op) {
    return ManageEmpty(dest, src, op, GB_GP(void, 0x140c632d0));
}

// 0x140483920 / 930 / 940 / 950 / 960 / a70: empty invokers (1-byte `ret`
// entries followed by the next function: too small to patch, NOT HOOKED).
void Invoke_Nop1() {}
void Invoke_Nop2() {}
void Invoke_Nop3() {}
void Invoke_Nop4() {}
void Invoke_Nop5() {}
void Invoke_Nop6() {}

// 0x140483970: lambda()#3
bool Manager_VoidLambda3(void** dest, void** src, std::int32_t op) {
    return ManageLocal8(dest, src, op, GB_GP(void, 0x140c63270));
}
// 0x1404839b0: lambda()#4
bool Manager_VoidLambda4(void** dest, void** src, std::int32_t op) {
    return ManageLocal8(dest, src, op, GB_GP(void, 0x140c63260));
}
// 0x1404839f0: lambda()#5
bool Manager_VoidLambda5(void** dest, void** src, std::int32_t op) {
    return ManageLocal8(dest, src, op, GB_GP(void, 0x140c63250));
}
// 0x140483a30: lambda(ClientLuaStoreLayout const&, unsigned long long,
// std::string const&, unsigned long long)#1, 16 bytes stored locally.
bool Manager_LayoutTextLambda(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c63230);
        return false;
    }
    if (op == 1) {
        *dest = src;
        return false;
    }
    if (op == 2) std::memcpy(dest, src, 16);
    return false;
}

// 0x140483a80: invoker returning the captured byte.
std::uint32_t Invoke_LoadByte(void* const* functor) {
    return **reinterpret_cast<std::uint8_t* const*>(functor);
}

// 0x140483a90: VerifyCustomStorePopupNative(...)::lambda()#1
bool Manager_PopupLambda(void** dest, void** src, std::int32_t op) {
    return ManageLocal8(dest, src, op, GB_GP(void, 0x140c63220));
}

// 0x140483ad0 / 0x140483ae0: sized deleting helpers (operator delete(p, 0x30)).
void Delete30_a(void* p) { sub_140af1ff0(p, 0x30); }
void Delete30_b(void* p) { sub_140af1ff0(p, 0x30); }

namespace {
// Frees the pixel vector at scope exit (normal path and landing pad).
struct ByteVectorGuard {
    ByteVector* v;
    ~ByteVectorGuard() {
        if (v->begin != nullptr)
            sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
    }
};
}  // namespace

// 0x140483af0: least-squares fit over the bright (all channels > 199) pixels
// of the viewport: returns {mean row, slope of row over column}; throws
// "banner draw produces a measurable set of bright pixels" when fewer than
// 21 pixels or a degenerate spread.
Vec2d* FitBrightPixels(Vec2d* out) {
    ByteVector px;
    sub_14047fd40(&px);
    ByteVectorGuard guard{&px};
    std::int32_t vp[4] = {0, 0, 0, 0};
    glGetIntegerv_(0xba2, vp);
    std::int32_t h = vp[3];
    if (h > 0) {
        std::int32_t w = vp[2];
        if (w > 0) {
            double sxy = 0.0, sy = 0.0, sx = 0.0, sxx = 0.0, n = 0.0;
            double one = GB_G(double, 0x140c635d0);
            std::uint8_t* base = px.begin;
            std::uint64_t uw = static_cast<std::uint32_t>(w);
            for (std::int32_t r = 0; r != h; ++r) {
                std::uint8_t* row = base + static_cast<std::int64_t>((h - 1) - r) * static_cast<std::int64_t>(uw) * 4;
                for (std::uint64_t c = 0; c != uw; ++c) {
                    std::uint8_t* q = row + c * 4;
                    bool lo0 = q[0] <= 0xc7;
                    bool lo1 = q[1] <= 0xc7;
                    if (lo0 | lo1) continue;
                    if (q[2] <= 0xc7) continue;
                    n += one;
                    double x = static_cast<double>(static_cast<std::int32_t>(c));
                    double y = static_cast<double>(r);
                    sx += x;
                    double xx = x * x;
                    sy += y;
                    double xy = x * y;
                    sxx += xx;
                    sxy += xy;
                }
            }
            if (n > GB_G(double, 0x140c63340)) {
                double den = sxx * n - sx * sx;
                if (den > 0.0) {
                    double mean = sy / n;
                    double t = sx * sy;
                    ++*GB_G(std::int32_t*, 0x140d04eb0);
                    double slope = (n * sxy - t) / den;
                    out->a = mean;
                    out->b = slope;
                    return out;
                }
            }
        }
    }
    ++*GB_G(std::int32_t*, 0x140d04eb0);
    ThrowRuntimeError(GB_GP(const char, 0x140c60c80));
}

// 0x140483ce0: counted expectation of a second translation unit (counter
// 0x140defc60); throws std::runtime_error(what) when ok is false.
void Expect2(std::uint8_t ok, const char* what) {
    ++GB_G(std::int32_t, 0x140defc60);
    if (ok != 0) return;
    ThrowRuntimeError(what);
}

// 0x140483d50: lambda()#1 (32 bytes, heap-stored).
bool Manager_VoidLambda1(void** dest, void** src, std::int32_t op) {
    return ManageHeap<0x20>(dest, src, op, GB_GP(void, 0x140c632e0));
}

// 0x140483de0: lambda(ClientLuaStoreLayout const&, std::vector<CustomStoreDraw>
// const&)#1 (24 bytes, heap-stored).
bool Manager_LayoutDrawLambda(void** dest, void** src, std::int32_t op) {
    return ManageHeap<0x18>(dest, src, op, GB_GP(void, 0x140c63240));
}

}  // namespace gt::store

GB_HOOK(0x14047c870, gt::store::DrawChromeWithOpacity)
GB_HOOK(0x14047d6f0, gt::store::VerifyCustomStoreChrome)
GB_HOOK(0x14047dd70, gt::store::Expect)
GB_HOOK(0x14047dde0, gt::store::ClearStoreBackground)
GB_HOOK(0x14047de30, gt::store::ReadViewportPixel)
GB_HOOK(0x14047fc60, gt::store::FindEntryValue)
GB_HOOK(0x14047fd40, gt::store::ReadViewportPixels)
GB_HOOK(0x1404837c0, gt::store::Invoke_LoadQword)
GB_HOOK(0x1404837d0, gt::store::Invoke_NotByte)
GB_HOOK(0x1404837e0, gt::store::Invoke_MakeResult)
GB_HOOK(0x140483800, gt::store::Manager_StrLambda2)
GB_HOOK(0x140483830, gt::store::Manager_VoidLambda2)
GB_HOOK(0x140483860, gt::store::Manager_IntLambda1)
GB_HOOK(0x140483890, gt::store::Manager_BoolLambda2)
GB_HOOK(0x1404838c0, gt::store::Manager_BoolLambda1)
GB_HOOK(0x1404838f0, gt::store::Manager_StrLambda1)
GB_HOOK(0x140483970, gt::store::Manager_VoidLambda3)
GB_HOOK(0x1404839b0, gt::store::Manager_VoidLambda4)
GB_HOOK(0x1404839f0, gt::store::Manager_VoidLambda5)
GB_HOOK(0x140483a30, gt::store::Manager_LayoutTextLambda)
GB_HOOK(0x140483a80, gt::store::Invoke_LoadByte)
GB_HOOK(0x140483a90, gt::store::Manager_PopupLambda)
GB_HOOK(0x140483ad0, gt::store::Delete30_a)
GB_HOOK(0x140483ae0, gt::store::Delete30_b)
GB_HOOK(0x140483af0, gt::store::FitBrightPixels)
GB_HOOK(0x140483ce0, gt::store::Expect2)
GB_HOOK(0x140483d50, gt::store::Manager_VoidLambda1)
GB_HOOK(0x140483de0, gt::store::Manager_LayoutDrawLambda)
