// Batch pr-0389 (batch index 388): Proton shared/Entity/OverlayRenderComponent.cpp
//
//   0x1406063e0  OverlayRenderComponent::~OverlayRenderComponent()
//   0x140606550  OverlayRenderComponent::~OverlayRenderComponent() (deleting)
//   0x1406071a0  OverlayRenderComponent::OverlayRenderComponent()
//   0x140607250  OverlayRenderComponent::UpdateSizeVar()
//   0x140607340  OverlayRenderComponent::UpdateFrameSizeVar()
//   0x140607480  OverlayRenderComponent::OnFileNameChanged(Variant*)
//
// Translated from the disassembly.  Layout: m_pScale2d +0xa8, m_pTex +0xc8,
// m_bDeleteSurface +0xf8 (operator delete size 0x120).  SurfaceAnim:
// IsLoaded() inlined as !(texture id +0x18 == NO_TEXTURE_LOADED (2000000000)
// && +0x50 == 0), frame size at +0x7c; SAFE_DELETE devirtualises the
// SurfaceAnim deleting destructor (0x1405cda10, object size 0x88).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_388_types.hpp"

extern "C" {
void sub_1405cd950(void* surf);                                       // SurfaceAnim::~SurfaceAnim body
void* sub_1405d58c0(void* resMgr, const gt::enet::RawString* file, bool addBasePath);  // ResourceManager::GetSurfaceAnim
void sub_1406063e0(void* self);                                       // ~OverlayRenderComponent (original entry)
void sub_140607250(void* self);                                       // UpdateSizeVar (original entry)
void sub_140607340(void* self);                                       // UpdateFrameSizeVar (original entry)
}

namespace proton {

using namespace proton::b388;

namespace {

inline bool TexLoaded(const char* tex) {
    return !(F<std::int32_t>(tex, 0x18) == 2000000000 && F<std::uint64_t>(tex, 0x50) == 0);
}

// if (m_bDeleteSurface) { m_bDeleteSurface = false; SAFE_DELETE(m_pTex); }
inline void DeleteSurfaceIfOwned(char* self) {
    if (F<std::uint8_t>(self, 0xf8) == 0) return;
    char* tex = F<char*>(self, 0xc8);
    F<std::uint8_t>(self, 0xf8) = 0;
    if (tex == nullptr) return;
    void** vt = F<void**>(tex, 0);
    if (vt[1] == GB_GP(void, 0x1405cda10)) {
        F<std::uintptr_t>(tex, 0) = GB_G(std::uintptr_t, 0x140d07e20) + 0x10;
        sub_1405cd950(tex);
        sub_140af1ff0(tex, 0x88);
    } else {
        reinterpret_cast<void (*)(void*)>(vt[1])(tex);
    }
    F<char*>(self, 0xc8) = nullptr;
}

}  // namespace

// 0x1406063e0
void OverlayRenderComponent_dtor(char* self) noexcept
{
    F<const void*>(self, 0) = GB_GP(char, 0x140c901c8);
    RawString s;
    StrLong(&s, "unloadImageAtOnKill", 19);
    Variant388* v = static_cast<Variant388*>(sub_1405cfad0(self + 0x40, &s));
    std::uint32_t unload = *VarU32(v);
    StrFree(&s);
    if (unload != 0) {
        char* tex = F<char*>(self, 0xc8);
        if (tex != nullptr) GB_VCALL(void(void*), tex, 0x38)(tex);  // m_pTex->Kill()
    }
    DeleteSurfaceIfOwned(self);
    sub_1405ed160(self);
}

// 0x140606550
void OverlayRenderComponent_deleting_dtor(char* self)
{
    sub_1406063e0(self);
    sub_140af1ff0(self, 0x120);
}

// 0x1406071a0
void OverlayRenderComponent_ctor(char* self)
{
    sub_1405eb320(self);
    F<char*>(self, 0xc8) = nullptr;
    F<const void*>(self, 0) = GB_GP(char, 0x140c901c8);
    F<std::uint8_t>(self, 0xf8) = 0;
    OnUnwind g{[&] { sub_1405ed160(self); }};
    LStr name;
    StrLit(&name.s, "OverlayRender", 13);
    sub_140ad2440(reinterpret_cast<RawString*>(self + 0x18), &name.s);
    name.release();
    g.disarm();
}

// 0x140607250
void OverlayRenderComponent_UpdateSizeVar(char* self)
{
    char* tex = F<char*>(self, 0xc8);
    if (tex == nullptr || !TexLoaded(tex)) return;
    LStr name;
    StrLit(&name.s, "size2d", 6);
    Variant388* v = static_cast<Variant388*>(sub_1405cfad0(F<char*>(self, 0x38) + 0x78, &name.s));
    char* t = F<char*>(self, 0xc8);
    const float* scale = F<const float*>(self, 0xa8);
    float x = F<float>(t, 0x7c) * scale[0];
    float y = F<float>(t, 0x80) * scale[1];
    v->type = 3;
    F<float>(v->var, 0) = x;
    F<float>(v->var, 4) = y;
    VarFire(v);
    name.release();
}

// 0x140607340
void OverlayRenderComponent_UpdateFrameSizeVar(char* self)
{
    char* tex = F<char*>(self, 0xc8);
    bool loaded = tex != nullptr && TexLoaded(tex);
    LStr name;
    StrLit(&name.s, "frameSize2d", 11);
    Variant388* v = static_cast<Variant388*>(sub_1405cfad0(self + 0x40, &name.s));
    if (loaded) {
        std::uint64_t fs = F<std::uint64_t>(F<char*>(self, 0xc8), 0x7c);
        v->type = 3;
        F<std::uint64_t>(v->var, 0) = fs;
    } else {
        v->type = 3;
        F<std::uint64_t>(v->var, 0) = 0;
    }
    VarFire(v);
    name.release();
}

// 0x140607480
void OverlayRenderComponent_OnFileNameChanged(char* self, Variant388* data)
{
    DeleteSurfaceIfOwned(self);
    std::uint32_t dontAdd;
    {
        LStr name;
        StrLit(&name.s, "dontAddBasePath", 15);
        Variant388* v = static_cast<Variant388*>(sub_1405cfad0(self + 0x40, &name.s));
        dontAdd = *VarU32(v);
        name.release();
    }
    char* app = sub_140008d50();
    F<void*>(self, 0xc8) = sub_1405d58c0(app + 0x810, &data->str, dontAdd == 0);
    sub_140607250(self);
    sub_140607340(self);
}

}  // namespace proton

GB_HOOK(0x1406063e0, proton::OverlayRenderComponent_dtor)
GB_HOOK(0x140606550, proton::OverlayRenderComponent_deleting_dtor)
GB_HOOK(0x1406071a0, proton::OverlayRenderComponent_ctor)
GB_HOOK(0x140607250, proton::OverlayRenderComponent_UpdateSizeVar)
GB_HOOK(0x140607340, proton::OverlayRenderComponent_UpdateFrameSizeVar)
GB_HOOK(0x140607480, proton::OverlayRenderComponent_OnFileNameChanged)
