// batch pr-0370 (index 369) - Proton SDK Renderer/SoftSurface.cpp (cb6a6d9ea5).
//
//   0x1405dc7f0  SoftSurface::~SoftSurface()  (vtable 0x140bbe6d0 slot 0; Kill()
//                inlined, dead stores of the dying object dropped by the compiler)
//   0x1405dc860  SoftSurface::Kill()
//
// GetBaseApp()->ModMemUsed(-m_memUsed) is inlined as BaseApp+0x84c -= m_memUsed;
// IsBaseAppInitted() reads the bool behind the pointer stored at 0x140d09940.
// SAFE_DELETE_ARRAY uses operator delete[] (0x140af1fd0).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_369_types.hpp"

extern "C" {
void* sub_140008d50();               // GetBaseApp()
void sub_140af1fd0(void* p);         // operator delete[](void*)
}

namespace proton {

namespace {
inline bool IsBaseAppInitted() { return *GB_G(std::uint8_t*, 0x140d09940) != 0; }
inline std::int32_t& BaseAppMemUsed(void* app) { return GB_FIELD(std::int32_t, app, 0x84c); }
}  // namespace

// 0x1405dc7f0
void SoftSurface_Destructor(SoftSurface* self) {
    self->vtable = GB_G(const char*, 0x140d07e10) + 0x10;
    std::uint8_t* px = self->m_pPixels;
    if (px == nullptr) return;
    if (IsBaseAppInitted()) {
        void* app = sub_140008d50();
        BaseAppMemUsed(app) -= self->m_memUsed;
        px = self->m_pPixels;
        if (px == nullptr) return;
    }
    sub_140af1fd0(px);
}

// 0x1405dc860
void SoftSurface_Kill(SoftSurface* self) {
    std::uint8_t* px = self->m_pPixels;
    if (px != nullptr) {
        if (IsBaseAppInitted()) {
            void* app = sub_140008d50();
            px = self->m_pPixels;
            BaseAppMemUsed(app) -= self->m_memUsed;
            self->m_memUsed = 0;
        }
        if (px != nullptr) {
            sub_140af1fd0(px);
            self->m_pPixels = nullptr;
        }
    }
    self->m_surfaceType = 0;   // SURFACE_NONE
    self->m_bUsesAlpha = 0;    // SetUsesAlpha(false)
    self->m_colorKeyType = 0;  // SetColorKeyType(COLOR_KEY_NONE)
    self->m_bModified = 1;
}

}  // namespace proton

GB_HOOK(0x1405dc7f0, proton::SoftSurface_Destructor)
GB_HOOK(0x1405dc860, proton::SoftSurface_Kill)
