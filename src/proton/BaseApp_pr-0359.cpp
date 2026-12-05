// Batch pr-0359 (index 358, 0x1405b7380 .. 0x1405b7593), Proton SDK.
//
// Converted here (checked against rebuild-asm/text/chunks/1405ad850.asm):
//  * 0x1405b7380  BaseApp::InitializeGLDefaults (shared/BaseApp.cpp). The
//                 rt* GL wrappers are inlined: when the GLES-emulation flag
//                 (byte behind refptr 0x140d098c0) is set, the wrapper only
//                 updates the cached GL state block (refptr 0x140d04970) and
//                 skips the real GL call; otherwise it calls OpenGL directly.
//                 `this` is never read. The flag byte is re-read before every
//                 wrapper, exactly like the original.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
__declspec(dllimport) void __stdcall glMatrixMode(unsigned int mode);
__declspec(dllimport) void __stdcall glDepthMask(unsigned char flag);
__declspec(dllimport) void __stdcall glEnable(unsigned int cap);
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);
__declspec(dllimport) void __stdcall glCullFace(unsigned int mode);
__declspec(dllimport) void __stdcall glEnableClientState(unsigned int array);
__declspec(dllimport) void __stdcall glDisableClientState(unsigned int array);
__declspec(dllimport) void __stdcall glDepthFunc(unsigned int func);
__declspec(dllimport) void __stdcall glBlendFunc(unsigned int sfactor, unsigned int dfactor);
__declspec(dllimport) void __stdcall glColor4f(float r, float g, float b, float a);
__declspec(dllimport) void __stdcall glClearColor(float r, float g, float b, float a);
}

namespace proton {

namespace {

// layout: cached GL state block behind refptr 0x140d04970 (byte offsets below)
inline std::uint8_t* GlState() { return GB_G(std::uint8_t*, 0x140d04970); }
inline bool GlesFlag() { return *GB_G(std::uint8_t*, 0x140d098c0) != 0; }

template <typename T>
inline T& At(std::uint8_t* base, std::size_t off) {
    return *reinterpret_cast<T*>(base + off);
}

}  // namespace

void BaseApp_InitializeGLDefaults(void* /*self*/)
{
    // rtMatrixMode(GL_MODELVIEW)
    if (GlesFlag())
        At<std::int32_t>(GlState(), 0x100c) = 0;
    else
        glMatrixMode(0x1700);
    glDepthMask(1);

    // rtEnable(GL_TEXTURE_2D)
    if (GlesFlag())
        At<std::uint8_t>(GlState(), 0x1080) = 1;
    else
        glEnable(0xde1);

    glEnable(0xb44);    // GL_CULL_FACE
    glCullFace(0x405);  // GL_BACK
    glEnable(0xb71);    // GL_DEPTH_TEST

    // rtDisable(GL_ALPHA_TEST): no cached state is written here.
    if (!GlesFlag())
        glDisable(0xbc0);
    glDisable(0xbe2);   // GL_BLEND

    // rtEnableClientState(GL_TEXTURE_COORD_ARRAY)
    if (GlesFlag()) {
        At<std::uint8_t>(GlState(), 0x1038) = 1;
        goto vertex_cached;
    }
    glEnableClientState(0x8078);
    // rtEnableClientState(GL_VERTEX_ARRAY)
    if (GlesFlag()) {
vertex_cached:
        At<std::uint8_t>(GlState(), 0x1020) = 1;
        goto color_cached;
    }
    glEnableClientState(0x8074);
    // rtDisableClientState(GL_COLOR_ARRAY)
    if (GlesFlag()) {
color_cached:
        At<std::uint8_t>(GlState(), 0x1050) = 0;
        goto normal_cached;
    }
    glDisableClientState(0x8076);
    // rtDisableClientState(GL_NORMAL_ARRAY)
    if (GlesFlag()) {
normal_cached:
        At<std::uint8_t>(GlState(), 0x1068) = 0;
        goto lighting_cached;
    }
    glDisableClientState(0x8075);
    // rtDisable(GL_LIGHTING)
    if (GlesFlag()) {
lighting_cached:
        At<std::uint8_t>(GlState(), 0x1094) = 0;
    } else {
        glDisable(0xb50);
    }

    glDepthFunc(0x203);             // GL_LEQUAL
    glBlendFunc(0x302, 0x303);      // GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA

    // rtColor4x(1<<16, ...): cached as four 1.0f (movaps to +0x1010)
    if (GlesFlag()) {
        float* c = &At<float>(GlState(), 0x1010);
        c[0] = 1.0f;
        c[1] = 1.0f;
        c[2] = 1.0f;
        c[3] = 1.0f;
    } else {
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    }
    glClearColor(0.0f, 0.0f, 0.0f, 255.0f);
}

}  // namespace proton

GB_HOOK(0x1405b7380, proton::BaseApp_InitializeGLDefaults)
