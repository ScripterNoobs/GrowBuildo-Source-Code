// Batch gt-0316 (index 315): gt-app functions at 0x1404b5c60..0x1404bff0e.
// Client Lua "native effects" verification code: pixel probes on the GL
// framebuffer (glReadPixels), the particle-scene helpers around 0x1404b5c60,
// an audio-manager std::function invoker and a small particle-model holder
// constructor.  Strings: "Lua effects pixel (%.1f,%.1f) expected %d,%d,%d
// actual %u,%u,%u,%u", "actual native effect pixel mismatch",
// "native particles require a model".
//
// Translated from text/chunks/1404b5c60.asm (authoritative) and the ida-full
// Hex-Rays output.  The large functions of this batch (0x1404b5c60 particle
// scene draw, 0x1404b73a0 PPM screenshot, 0x1404b80c0 and 0x1404bcae0
// verification harness bodies) are not converted here (see manifest).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_315_types.hpp"

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140abd5c0(void* self, const char* what);                 // std::runtime_error(const char*)
void sub_140abd840(void* self);                                   // std::runtime_error::~runtime_error
void sub_140ac6080(void* self, const char* what);                 // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                   // std::invalid_argument::~invalid_argument
void sub_140acf650(void* s);                                      // std::string::~basic_string (out-of-line)
void sub_1400057b0(void* ctrl);                                   // _Sp_counted_base::_M_release (out-of-line)
void sub_140077ce0(void* ctrl);                                   // _Sp_counted_base::_M_release_last_use

// original code
void sub_140305160(const char* fmt, ...);                         // log printf
void sub_1405e3160();                                             // GL state sync before raw GL calls
std::uint64_t sub_1404b5c60(void* scene, void* params);           // native particle scene draw
void sub_1406ab2e0(void* p);
void* sub_14030d300();                                            // AudioManager instance
void sub_140316510(void* am, std::uint64_t id);                   // remove entries by id (vtable +0x30)
void sub_1404b42f0();                                             // nullsub (vtable +0x30 default)
}

namespace gt::lua_bridge {

namespace {

using GlGetIntegervFn = void (*)(std::uint32_t pname, std::int32_t* params);
using GlReadPixelsFn = void (*)(std::int32_t x, std::int32_t y, std::int32_t w, std::int32_t h, std::uint32_t format,
                                std::uint32_t type, void* pixels);
using GlDisableFn = void (*)(std::uint32_t cap);
using GlClearColorFn = void (*)(float r, float g, float b, float a);
using GlClearFn = void (*)(std::uint32_t mask);

// OPENGL32.dll IAT slots of the original
inline void glGetIntegerv_(std::uint32_t n, std::int32_t* v) { GB_G(GlGetIntegervFn, 0x140df4e38)(n, v); }
inline void glReadPixels_(std::int32_t x, std::int32_t y, std::int32_t w, std::int32_t h, std::uint32_t f,
                          std::uint32_t t, void* p) {
    GB_G(GlReadPixelsFn, 0x140df4eb0)(x, y, w, h, f, t, p);
}
inline void glDisable_(std::uint32_t cap) { GB_G(GlDisableFn, 0x140df4de8)(cap); }
inline void glClearColor_(float r, float g, float b, float a) { GB_G(GlClearColorFn, 0x140df4da8)(r, g, b, a); }
inline void glClear_(std::uint32_t mask) { GB_G(GlClearFn, 0x140df4da0)(mask); }

// checks counter of the native effects verification
inline std::int32_t& CheckCount() { return GB_G(std::int32_t, 0x140defd00); }

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// __cxa_allocate_exception + ctor(const char*) + __cxa_throw; the exception
// object is freed when the constructor throws (original landing pads).
[[noreturn]] void ThrowStd(void (*ctor)(void*, const char*), const char* msg, std::uint64_t ti_slot_va,
                           void (*dtor)(void*)) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    ctor(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, ti_slot_va), reinterpret_cast<void*>(dtor));
}

// Inlined libstdc++ _Sp_counted_base::_M_release.
inline void SpRelease(void* ctrl) {
    if (GB_FIELD(std::uint64_t, ctrl, 8) == 0x100000001ull) {
        GB_FIELD(std::uint64_t, ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&GB_FIELD(std::int32_t, ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

inline std::int32_t AbsDiff(std::int32_t d) { return d < 0 ? static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(d)) : d; }

}  // namespace

// 0x1404b7000: draw the particle scene with the default camera
// {84, 84, 1, 1} (constant 0x140c67f90).
std::uint64_t DrawParticleScene84(void* scene) {
    ParticleCameraParams p;
    const float* c = GB_GP(const float, 0x140c67f90);
    p.v[0] = c[0];
    p.v[1] = c[1];
    p.v[2] = c[2];
    p.v[3] = c[3];
    p.q20 = 0;
    p.z10[0] = 0;
    p.z10[1] = 0;
    return sub_1404b5c60(scene, &p);
}

// 0x1404b7040: same with camera {0, 0, 1, 1} (constant 0x140c67fa0).
std::uint64_t DrawParticleScene00(void* scene) {
    ParticleCameraParams p;
    const float* c = GB_GP(const float, 0x140c67fa0);
    p.v[0] = c[0];
    p.v[1] = c[1];
    p.v[2] = c[2];
    p.v[3] = c[3];
    p.q20 = 0;
    p.z10[0] = 0;
    p.z10[1] = 0;
    return sub_1404b5c60(scene, &p);
}

// 0x1404b7080: read one RGBA pixel at a screen position given in logical
// screen units (scaled by viewport / screen size, y flipped).
std::uint32_t ReadScreenPixel(float x, float y) {
    sub_1405e3160();
    std::int32_t vp[4] = {0, 0, 0, 0};
    glGetIntegerv_(0xba2, vp);  // GL_VIEWPORT
    std::uint32_t pixel = 0;
    std::int32_t py = vp[1] + vp[3] - 1;
    std::int32_t sh = *GB_G(std::int32_t*, 0x140d099b0);  // screen height
    float fy = (static_cast<float>(vp[3]) * y) / static_cast<float>(sh);
    py = py - static_cast<std::int32_t>(fy);
    std::int32_t sw = *GB_G(std::int32_t*, 0x140d099a0);  // screen width
    float fx = (static_cast<float>(vp[2]) * x) / static_cast<float>(sw);
    std::int32_t px = static_cast<std::int32_t>(fx) + vp[0];
    glReadPixels_(px, py, 1, 1, 0x1908, 0x1401, &pixel);  // GL_RGBA, GL_UNSIGNED_BYTE
    return pixel;
}

// 0x1404b7160: require the pixel at (x,y) to be within 3 of (r,g,b) per
// channel; counts the check, logs and throws std::runtime_error otherwise.
std::uint32_t ExpectPixelRgb(float x, float y, std::int32_t r, std::int32_t g, std::int32_t b) {
    std::uint32_t px = ReadScreenPixel(x, y);
    std::uint32_t pr = px & 0xff;
    std::uint32_t pg = (px >> 8) & 0xff;
    std::uint32_t pb = (px >> 16) & 0xff;
    if (AbsDiff(static_cast<std::int32_t>(pr) - r) <= 3 && AbsDiff(static_cast<std::int32_t>(pg) - g) <= 3 &&
        AbsDiff(static_cast<std::int32_t>(pb) - b) <= 3) {
        CheckCount() += 1;
        return px;
    }
    std::uint32_t pa = px >> 24;
    // "Lua effects pixel (%.1f,%.1f) expected %d,%d,%d actual %u,%u,%u,%u"
    sub_140305160(GB_GP(const char, 0x140c663b0), static_cast<double>(x), static_cast<double>(y), r, g, b, pr, pg,
                  pb, pa);
    CheckCount() += 1;
    // "actual native effect pixel mismatch"
    ThrowStd(&sub_140abd5c0, GB_GP(const char, 0x140c663f8), 0x140d06a80, &sub_140abd840);
}

// 0x1404b7290: require the red channel within 3 of r and green|blue <= 3
// (logged with expected green/blue 0).
std::uint32_t ExpectPixelRed(float x, float y, std::int32_t r) {
    std::uint32_t px = ReadScreenPixel(x, y);
    std::uint32_t pr = px & 0xff;
    std::uint32_t pg = (px >> 8) & 0xff;
    std::uint32_t hi = px >> 16;
    if (AbsDiff(static_cast<std::int32_t>(pr) - r) <= 3 && static_cast<std::uint8_t>(pg | hi) <= 3) {
        CheckCount() += 1;
        return px;
    }
    std::uint32_t pa = px >> 24;
    std::uint32_t pb = hi & 0xff;
    sub_140305160(GB_GP(const char, 0x140c663b0), static_cast<double>(x), static_cast<double>(y), r, 0, 0, pr, pg,
                  pb, pa);
    CheckCount() += 1;
    ThrowStd(&sub_140abd5c0, GB_GP(const char, 0x140c663f8), 0x140d06a80, &sub_140abd840);
}

// 0x1404b7ca0: clear the colour buffer to the effects background colour.
void ClearEffectsBackground() {
    sub_1405e3160();
    glDisable_(0xc11);  // GL_SCISSOR_TEST
    glClearColor_(GB_G(float, 0x140c67fb8), GB_G(float, 0x140c67fb4), GB_G(float, 0x140c67fb0),
                  GB_G(float, 0x140c67f80));
    glClear_(0x4000);  // GL_COLOR_BUFFER_BIT
}

// 0x1404b7cf0: destroy the 0x98-byte object owned at +0x10 (shared_ptr
// control block at +0x38, member at +0x10 released through 0x1406ab2e0).
void DestroyOwned98(void* holder) {
    char* o = GB_FIELD(char*, holder, 0x10);
    if (o == nullptr) return;
    void* ctrl = GB_FIELD(void*, o, 0x38);
    if (ctrl != nullptr) SpRelease(ctrl);
    sub_1406ab2e0(GB_FIELD(void*, o, 0x10));
    sub_140af1ff0(o, 0x98);
}

// 0x1404b7d80: std::function invoker: AudioManager::vtable[+0x30](id)
// (devirtualized when it is 0x140316510, skipped when it is the nullsub).
void InvokeAudioRemoveById(void* /*functor*/, const std::uint64_t* id_ptr) {
    std::uint64_t id = *id_ptr;
    void* am = sub_14030d300();
    void* fn = GB_FIELD(void*, *static_cast<void**>(am), 0x30);
    if (fn == reinterpret_cast<void*>(&sub_140316510)) {
        // inlined body of 0x140316510 in the original
        sub_140316510(am, id);
        return;
    }
    if (fn == reinterpret_cast<void*>(&sub_1404b42f0)) return;
    reinterpret_cast<void (*)(void*, std::uint64_t)>(fn)(am, id);
}

// 0x1404b7fe0: *out = new ParticleModelHolder(std::move(*model));
// throws std::invalid_argument("native particles require a model") when the
// moved shared_ptr is empty (the new object is destroyed on unwind).
void* MakeParticleModelHolder(ParticleModelHolder** out, ModelSharedPtr* model) {
    auto* h = static_cast<ParticleModelHolder*>(sub_140af2030(0x60));
    void* p = model->ptr;
    void* c = model->ctrl;
    h->unknown_30 = 0;
    h->model.ptr = p;
    h->model.ctrl = c;
    h->zero_10[0] = 0;
    h->zero_10[1] = 0;
    h->zero_10[2] = 0;
    h->zero_10[3] = 0;
    h->flags_38 = 0;
    h->name.p = h->name.buf;
    h->name.buf[0] = 0;
    h->name.len = 0;
    model->ptr = nullptr;
    model->ctrl = nullptr;
    if (p == nullptr) {
        struct HolderGuard {
            ParticleModelHolder* h;
            ~HolderGuard() {
                sub_140acf650(&h->name);
                if (h->model.ctrl != nullptr) sub_1400057b0(h->model.ctrl);
                sub_140af1ff0(h, 0x60);
            }
        } g{h};
        // "native particles require a model"
        ThrowStd(&sub_140ac6080, GB_GP(const char, 0x140c66560), 0x140d06aa0, &sub_140ac61e0);
    }
    *out = h;
    return p;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x1404b7000, gt::lua_bridge::DrawParticleScene84)
GB_HOOK(0x1404b7040, gt::lua_bridge::DrawParticleScene00)
GB_HOOK(0x1404b7080, gt::lua_bridge::ReadScreenPixel)
GB_HOOK(0x1404b7160, gt::lua_bridge::ExpectPixelRgb)
GB_HOOK(0x1404b7290, gt::lua_bridge::ExpectPixelRed)
GB_HOOK(0x1404b7ca0, gt::lua_bridge::ClearEffectsBackground)
GB_HOOK(0x1404b7cf0, gt::lua_bridge::DestroyOwned98)
GB_HOOK(0x1404b7d80, gt::lua_bridge::InvokeAudioRemoveById)
GB_HOOK(0x1404b7fe0, gt::lua_bridge::MakeParticleModelHolder)
