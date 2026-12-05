// Batch pr-0382 (index 381): Proton component methods at 0x1405f8bf0..0x1405f9aff
// (shared/Entity/Button2DComponent.cpp, BlinkComponent.cpp,
// ArcadeInputComponent.cpp), plus the boost::function invokers of the
// boost::bind(&T::f, this, _1) objects these components connect.
// Translated from out/cache/text.dis, cross-checked with Hex-Rays.
//
// Button2DComponent layout (object size 0x128, upstream member order):
//   +0x38 parent Entity*, +0x98 m_alphaSave, +0x9c m_scale2dSave,
//   +0xa4 m_touchPaddingSave (CL_Rectf), +0xb8 m_pOnClickAudioFile,
//   +0xc0 m_pDisabled, +0xc8 m_repeatTimer, +0xd0 m_pRepeatDelayMS,
//   +0xd8 m_pVisualStyle, +0xe0 m_pButtonStyle, +0xe8 m_pFileName,
//   +0xf0 m_pOverFileName, +0xf8 m_pTouchOver, +0x100 m_pAlpha,
//   +0x108 m_pScale2d, +0x110 m_pTouchPadding, +0x118 m_pVisible,
//   +0x120 m_pressed.
// BlinkComponent: +0xa0 m_pBlinkSpeedMS, +0xa8 m_timeOfLastBlink.
// ArcadeInputComponent: see proton::b382::ArcadeInputComponent (pr-0383).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_381_types.hpp"

using b381::BoundMemFn;
using b381::Str;
using b381::Variant;

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);              // operator delete(void*, size_t)
void sub_140acf650(Str* s);                                   // string::_M_dispose
void sub_140075c40(Str* out, const char* s, void* alloc);     // string(const char*, alloc)
void sub_140088ca0(void* sig_impl, void* variant);            // Variant onChanged signal
Variant* sub_1405cfad0(void* db, Str* name);                  // VariantDB::GetVar
void* sub_1405e98f0(void* entity, Str* name);                 // Entity::GetComponentByName
void sub_140627e00(Variant* v, const Str* s);                 // Variant::Set(const string&)
char* sub_140008d50();                                        // GetBaseApp()
float* sub_140001db0(Variant* v);                             // Variant::GetVector2()
void sub_1405ed160(void* comp);                               // EntityComponent::~EntityComponent
void sub_1405f8f70(void* self, void* variant);                // Button2DComponent::UpdateButtonVisuals
}

namespace proton {

namespace {

#define F(T, base, off) GB_FIELD(T, base, off)

struct StrGuard {   // landing pad: string::_M_dispose
    Str* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

inline void Lit(Str* s, const char* lit, std::uint64_t n) {
    s->ptr = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->length = n;
}

inline void Dispose(Str* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

inline void Changed(Variant* v, void* sig) {
    if (sig != nullptr) sub_140088ca0(F(void*, sig, 8), v);
}

// Variant::GetUINT32() as inlined: an unset variant becomes uint32 0.
inline std::uint32_t GetU32(Variant* v) {
    if (v->type == 0) {
        void* sig = v->sig_on_changed;
        v->type = 5;
        F(std::uint32_t, v->var, 0) = 0;
        if (sig == nullptr) return 0;
        sub_140088ca0(F(void*, sig, 8), v);
    }
    return F(std::uint32_t, v->var, 0);
}

// BaseApp::GetTouch(id) as inlined (array at app+0x9b8, stride 40, ids > 11 use entry 11).
inline char* GetTouch(char* app, Variant* idVar) {
    if (idVar->type == 0) {
        void* sig = idVar->sig_on_changed;
        idVar->type = 5;
        F(std::uint32_t, idVar->var, 0) = 0;
        if (sig == nullptr) return F(char*, app, 0x9b8);
        sub_140088ca0(F(void*, sig, 8), idVar);
    }
    std::int64_t id = F(std::int32_t, idVar->var, 0);
    if (static_cast<std::int32_t>(id) <= 11) return F(char*, app, 0x9b8) + id * 40;
    return F(char*, app, 0x9b8) + 0x1b8;
}

// Invoker body shared by the boost::function invokers: call the bound
// pointer-to-member (virtual when bit 0 is set) on obj + adj.
inline void InvokeBound(BoundMemFn* f, void* arg) {
    std::uintptr_t fn = f->ptr;
    char* obj = reinterpret_cast<char*>(f->adj + reinterpret_cast<std::intptr_t>(f->obj));
    if ((fn & 1) != 0) fn = F(std::uintptr_t, F(char*, obj, 0), fn - 1);
    reinterpret_cast<void (*)(char*, void*)>(fn)(obj, arg);
}

// Button2DComponent::buttonNoLongerPressed() tail (after UpdateButtonVisuals).
inline void RestoreVisuals(char* self) {
    std::uint32_t style = *F(std::uint32_t*, self, 0xd8);
    if (style == 1) {
        Str key;
        Lit(&key, "alpha", 5);
        StrGuard g{&key};
        Variant* v = sub_1405cfad0(F(char*, self, 0x38) + 0x78, &key);
        float a = F(float, self, 0x98);
        void* sig = v->sig_on_changed;
        v->type = 1;
        F(float, v->var, 0) = a;
        Changed(v, sig);
        g.armed = false;
        Dispose(&key);
        return;
    }
    if (style != 2) return;
    {
        Str key;
        Lit(&key, "scale2d", 7);
        StrGuard g{&key};
        Variant* v = sub_1405cfad0(F(char*, self, 0x38) + 0x78, &key);
        v->type = 3;
        F(std::uint64_t, v->var, 0) = F(std::uint64_t, self, 0x9c);
        Changed(v, v->sig_on_changed);
        g.armed = false;
        Dispose(&key);
    }
    Str key;
    Lit(&key, "touchPadding", 12);
    StrGuard g{&key};
    Variant* v = sub_1405cfad0(F(char*, self, 0x38) + 0x78, &key);
    std::uint8_t rect[16];
    std::memcpy(rect, self + 0xa4, 16);
    void* sig = v->sig_on_changed;
    v->type = 8;
    std::memcpy(v->var, rect, 16);
    Changed(v, sig);
    g.armed = false;
    Dispose(&key);
}

}  // namespace

// 0x1405f8bf0  ArcadeInputComponent: bound slot (Entity*) clearing m_customSignal (+0xf8)
void ArcadeInput_ClearCustomSignal(char* self, void* /*arg*/)
{
    F(void*, self, 0xf8) = nullptr;
}

// 0x1405f8c00, 0x1405f8c20, 0x1405f8c40, 0x1405f8c60, 0x1405f8cb0, 0x1405f8cd0:
// boost::detail::function::void_function_obj_invoker1<bind_t<void, mf1<...>, ...>>::invoke
void BindInvoker_f8c00(BoundMemFn* f, void* arg) { InvokeBound(f, arg); }
void BindInvoker_f8c20(BoundMemFn* f, void* arg) { InvokeBound(f, arg); }
void BindInvoker_f8c40(BoundMemFn* f, void* arg) { InvokeBound(f, arg); }
void BindInvoker_f8c60(BoundMemFn* f, void* arg) { InvokeBound(f, arg); }
void BindInvoker_f8cb0(BoundMemFn* f, void* arg) { InvokeBound(f, arg); }
void BindInvoker_f8cd0(BoundMemFn* f, void* arg) { InvokeBound(f, arg); }

// 0x1405f8c80  Button2DComponent::OnVisualStyleChanged(Variant*)
void Button2D_OnVisualStyleChanged(char* self, void* /*variant*/)
{
    if (*F(std::uint32_t*, self, 0xd8) != 3) return;
    float* alpha = F(float*, self, 0x100);
    F(float, self, 0x98) = *alpha;
    *alpha = 0.0f;
}

// 0x1405f8cf0  ArcadeInputComponent::OnTrackballModeChanged(Variant*)
void ArcadeInput_OnTrackballModeChanged(char* self, Variant* v)
{
    if (GetU32(v) == 1) F(std::uint64_t, self, 0xf0) = 0;
}

// 0x1405f8d50  BlinkComponent::OnUpdate(VariantList*)
void Blink_OnUpdate(char* self, void* /*vlist*/)
{
    std::uint32_t due = **F(std::uint32_t**, self, 0xa0) + F(std::uint32_t, self, 0xa8);
    std::uint32_t tick;
    if (F(std::uint8_t, sub_140008d50(), 0x1e4) != 0)
        tick = F(std::uint32_t, sub_140008d50(), 0x1cc);
    else
        tick = F(std::uint32_t, sub_140008d50(), 0x1d4);
    if (due >= tick) return;
    {
        Str k1;
        Lit(&k1, "visible", 7);
        StrGuard g1{&k1};
        Variant* dst = sub_1405cfad0(F(char*, self, 0x38) + 0x78, &k1);
        Str k2;
        Lit(&k2, "visible", 7);
        StrGuard g2{&k2};
        Variant* src = sub_1405cfad0(F(char*, self, 0x38) + 0x78, &k2);
        std::uint32_t nv = GetU32(src) == 0 ? 1u : 0u;
        F(std::uint32_t, dst->var, 0) = nv;
        void* sig = dst->sig_on_changed;
        dst->type = 5;
        Changed(dst, sig);
        g2.armed = false;
        Dispose(&k2);
        g1.armed = false;
        Dispose(&k1);
    }
    if (F(std::uint8_t, sub_140008d50(), 0x1e4) != 0)
        tick = F(std::uint32_t, sub_140008d50(), 0x1cc);
    else
        tick = F(std::uint32_t, sub_140008d50(), 0x1d4);
    F(std::uint32_t, self, 0xa8) = tick;
}

// 0x1405f8f20  Button2DFlashHackInit::~Button2DFlashHackInit():
// SAFE_DELETE(g_defaultButtonClickSound)
void Button2DFlashHackInit_Destructor()
{
    Str* s = GB_G(Str*, 0x140df0c60);
    if (s == nullptr) return;
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
    sub_140af1ff0(s, 0x20);
    GB_G(Str*, 0x140df0c60) = nullptr;
}

// 0x1405f8f70  Button2DComponent::UpdateButtonVisuals(Variant*)
void Button2D_UpdateButtonVisuals(char* self, void* /*variant*/)
{
    if (F(Str*, self, 0xe8)->length == 0 && F(Str*, self, 0xf0)->length == 0) return;
    char* comp;
    {
        Str name;
        Lit(&name, "OverlayRender", 13);
        StrGuard g{&name};
        comp = static_cast<char*>(sub_1405e98f0(F(char*, self, 0x38), &name));
        g.armed = false;
        Dispose(&name);
    }
    char* db = comp + 0x40;
    std::uint32_t over = **F(std::uint32_t**, self, 0xf8);
    Str key;
    Lit(&key, "fileName", 8);
    StrGuard g{&key};
    if (over != 0)
        sub_140627e00(sub_1405cfad0(db, &key), F(Str*, self, 0xf0));
    else
        sub_140627e00(sub_1405cfad0(db, &key), F(Str*, self, 0xe8));
    g.armed = false;
    Dispose(&key);
}

// 0x1405f90a0  Button2DComponent::OnOverStart(VariantList*)
void Button2D_OnOverStart(char* self, Variant* vlist)
{
    std::uint32_t style = *F(std::uint32_t*, self, 0xd8);
    if (style == 1) {
        F(float, self, 0x98) = *F(float*, self, 0x100);
    } else if (style == 2) {
        F(std::uint64_t, self, 0x9c) = *F(std::uint64_t*, self, 0x108);
        std::memcpy(self + 0xa4, F(char*, self, 0x110), 16);
    }
    if (*F(std::uint32_t*, self, 0xe0) == 2 && F(std::uint8_t, self, 0x120) == 0) return;
    sub_1405f8f70(self, nullptr);
    char* app = sub_140008d50();
    char* touch = GetTouch(app, &vlist[2]);
    if (F(std::uint8_t, touch, 0) != 0) return;
    if (*F(std::uint32_t*, self, 0xc0) != 0) return;
    if (*F(std::uint32_t*, self, 0x118) == 0) return;
    std::uint32_t repeat = F(std::uint32_t, self, 0xc8);
    if (repeat >= F(std::uint32_t, sub_140008d50(), 0x1cc)) return;
    style = *F(std::uint32_t*, self, 0xd8);
    if (style == 1) {
        char* ent = F(char*, self, 0x38);
        char alloc;
        Str key;
        sub_140075c40(&key, "alpha", &alloc);
        StrGuard g{&key};
        Variant* v = sub_1405cfad0(ent + 0x78, &key);
        float a = 0.5f * F(float, self, 0x98);
        v->type = 1;
        void* sig = v->sig_on_changed;
        F(float, v->var, 0) = a;
        Changed(v, sig);
        g.armed = false;
        sub_140acf650(&key);
        return;
    }
    if (style != 2) return;
    char alloc;
    Str key;
    float ox, oy, sx, sy;
    {
        char* ent = F(char*, self, 0x38);
        sub_140075c40(&key, "size2d", &alloc);
        StrGuard g{&key};
        float* p = sub_140001db0(sub_1405cfad0(ent + 0x78, &key));
        ox = p[0];
        oy = p[1];
        g.armed = false;
        sub_140acf650(&key);
    }
    {
        char* ent = F(char*, self, 0x38);
        sub_140075c40(&key, "scale2d", &alloc);
        StrGuard g{&key};
        Variant* v = sub_1405cfad0(ent + 0x78, &key);
        float s0 = F(float, self, 0x9c) * 0.9f;
        float s1 = F(float, self, 0xa0) * 0.9f;
        v->type = 3;
        void* sig = v->sig_on_changed;
        F(float, v->var, 0) = s0;
        F(float, v->var, 4) = s1;
        Changed(v, sig);
        g.armed = false;
        sub_140acf650(&key);
    }
    {
        char* ent = F(char*, self, 0x38);
        sub_140075c40(&key, "size2d", &alloc);
        StrGuard g{&key};
        float* p = sub_140001db0(sub_1405cfad0(ent + 0x78, &key));
        sx = p[0];
        sy = p[1];
        g.armed = false;
        sub_140acf650(&key);
    }
    float dy = (oy - sy) * 0.5f;
    float dx = (ox - sx) * 0.5f;
    float top = F(float, self, 0xa8) + dy;
    float bottom = dy + F(float, self, 0xb0);
    float left = F(float, self, 0xa4) + dx;
    float right = dx + F(float, self, 0xac);
    char* ent = F(char*, self, 0x38);
    sub_140075c40(&key, "touchPadding", &alloc);
    StrGuard g{&key};
    Variant* v = sub_1405cfad0(ent + 0x78, &key);
    v->type = 8;
    void* sig = v->sig_on_changed;
    F(float, v->var, 0) = left;
    F(float, v->var, 4) = top;
    F(float, v->var, 8) = right;
    F(float, v->var, 12) = bottom;
    Changed(v, sig);
    g.armed = false;
    sub_140acf650(&key);
}

// 0x1405f94a0  Button2DComponent::OnOverMove(VariantList*)
void Button2D_OnOverMove(char* self, Variant* vlist)
{
    char* app = sub_140008d50();
    char* touch = GetTouch(app, &vlist[2]);
    if (F(std::uint8_t, touch, 0) == 0) return;
    if (F(char*, self, 0x38) == F(char*, touch, 0x18)) return;
    F(std::uint8_t, self, 0x120) = 0;
    sub_1405f8f70(self, nullptr);
    RestoreVisuals(self);
}

// 0x1405f9710  Button2DComponent::OnOverEnd(VariantList*)
void Button2D_OnOverEnd(char* self, Variant* vlist)
{
    if (GetU32(&vlist[3]) == 0) F(std::uint8_t, self, 0x120) = 0;
    sub_1405f8f70(self, nullptr);
    RestoreVisuals(self);
}

// 0x1405f9a80  ArcadeInputComponent::~ArcadeInputComponent() (deleting, object size 0x100)
void ArcadeInput_DeletingDestructor(char* self)
{
    F(char*, self, 0) = GB_G(char*, 0x140d07ee0) + 0x10;   // vtable for ArcadeInputComponent
    char* head = self + 0xd0;
    char* node = F(char*, self, 0xd0);
    while (node != head) {
        char* cur = node;
        node = F(char*, cur, 0);
        Str* s = reinterpret_cast<Str*>(cur + 0x10);
        if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
        sub_140af1ff0(cur, 0x40);
    }
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x100);
}

}  // namespace proton

GB_HOOK(0x1405f8bf0, proton::ArcadeInput_ClearCustomSignal)
GB_HOOK(0x1405f8c00, proton::BindInvoker_f8c00)
GB_HOOK(0x1405f8c20, proton::BindInvoker_f8c20)
GB_HOOK(0x1405f8c40, proton::BindInvoker_f8c40)
GB_HOOK(0x1405f8c60, proton::BindInvoker_f8c60)
GB_HOOK(0x1405f8c80, proton::Button2D_OnVisualStyleChanged)
GB_HOOK(0x1405f8cb0, proton::BindInvoker_f8cb0)
GB_HOOK(0x1405f8cd0, proton::BindInvoker_f8cd0)
GB_HOOK(0x1405f8cf0, proton::ArcadeInput_OnTrackballModeChanged)
GB_HOOK(0x1405f8d50, proton::Blink_OnUpdate)
GB_HOOK(0x1405f8f20, proton::Button2DFlashHackInit_Destructor)
GB_HOOK(0x1405f8f70, proton::Button2D_UpdateButtonVisuals)
GB_HOOK(0x1405f90a0, proton::Button2D_OnOverStart)
GB_HOOK(0x1405f94a0, proton::Button2D_OnOverMove)
GB_HOOK(0x1405f9710, proton::Button2D_OnOverEnd)
GB_HOOK(0x1405f9a80, proton::ArcadeInput_DeletingDestructor)
