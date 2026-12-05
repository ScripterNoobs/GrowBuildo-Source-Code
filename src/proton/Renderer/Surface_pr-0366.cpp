// Batch pr-0366 (index 365), Proton SDK: shared/Renderer/Surface.cpp and
// SurfaceAnim.cpp members (checked against rebuild-asm/text/chunks/1405d0ce0.asm).
//
//  * 0x1405d74b0  Surface::FillColor (UpdateSurfaceRect inlined; width/height
//                 are m_originalWidth/m_originalHeight).
//  * 0x1405d7590  Surface::InitBlankSurface specialised for a 2x2 texture
//                 (HardKill inlined, x = y = 2 constant-propagated).
//  * 0x1405d8e10  SurfaceAnim::LoadFileFromMemory
//  * 0x1405d8ee0  SurfaceAnim::ReloadImage (Surface::ReloadImage inlined)
//  * 0x1405d95b0  SurfaceAnim::InitBlankSurface
//  * 0x1405d95e0  SurfaceAnim::InitFromSoftSurface
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_365_types.hpp"

extern "C" {
__declspec(dllimport) void __stdcall glBindTexture(unsigned int target, unsigned int texture);
__declspec(dllimport) void __stdcall glTexSubImage2D(unsigned int target, int level, int xoffset,
                                                     int yoffset, int width, int height,
                                                     unsigned int format, unsigned int type,
                                                     const void* pixels);
__declspec(dllimport) void __stdcall glDeleteTextures(int n, const unsigned int* textures);
__declspec(dllimport) void __stdcall glGenTextures(int n, unsigned int* textures);
__declspec(dllimport) void __stdcall glTexImage2D(unsigned int target, int level, int internalformat,
                                                  int width, int height, int border,
                                                  unsigned int format, unsigned int type,
                                                  const void* pixels);

void* sub_140af2000(std::uint64_t size);                 // operator new[]
void sub_140af1fd0(void* p);                             // operator delete[]
void sub_140af1ff0(void* p, std::uint64_t size);         // operator delete(void*, size_t)
std::uint8_t* sub_140008d50();                           // GetApp()
std::uint64_t sub_1405d5dc0(void* self);                 // Surface reload of a lost texture
std::uint64_t sub_1405cdc40(void* self);                 // Surface::SetupSignalsForUnloadingAndLoadingTextures
void sub_1405cdb00(void* self);                          // Surface::SetTextureStates
std::uint64_t sub_1405d4c60(void* self, void* pMem, int inputSize);   // Surface::LoadFileFromMemory
std::uint64_t sub_1405ce0d0(void* self, int x, int y);                // Surface::InitBlankSurface
std::uint64_t sub_1405ce230(void* self, void* pSurf, unsigned int bCreate, int mipLevel); // Surface::InitFromSoftSurface
std::uint64_t sub_1405d57c0(void* self, proton::RawString* fName, std::uint32_t addBasePath); // Surface::LoadFile
char* sub_140ad2550(proton::RawString* s, std::uint64_t* cap, std::uint64_t old);  // basic_string::_M_create
void sub_140acf650(proton::RawString* s);                // basic_string::_M_dispose
}

namespace proton {

namespace {
constexpr std::uint32_t kNoTextureLoaded = 2000000000u;
}

void Surface_FillColor(Surface365* self, std::uint32_t color)
{
    const std::int32_t width = self->originalWidth;
    const std::int32_t height = self->originalHeight;
    const std::int32_t count = width * height;
    std::uint32_t* pBuf = static_cast<std::uint32_t*>(
        sub_140af2000(static_cast<std::uint64_t>(static_cast<std::int64_t>(count * 4))));
    if (count > 0) {
        std::uint32_t* end = pBuf + static_cast<std::uint32_t>(count);
        for (std::uint32_t* p = pBuf; p != end; ++p)
            *p = color;
    }
    if (self->texType != 2) {
        if (self->glTextureID == kNoTextureLoaded && self->textureLoaded.n != 0)
            sub_1405d5dc0(self);
        glBindTexture(0xde1, self->glTextureID);
    }
    glTexSubImage2D(0xde1, 0, 0, self->texHeight - self->originalHeight, width, height,
                    0x1908, 0x1401, pBuf);
    sub_140af1fd0(pBuf);
}
GB_HOOK(0x1405d74b0, proton::Surface_FillColor)

std::uint32_t Surface_InitBlankSurface2x2(Surface365* self)
{
    // HardKill
    if (self->frameBuffer != 0) {
        std::uint32_t fb = self->frameBuffer;
        // glDeleteFramebuffers through the pointer held at 0x140d04940
        using DeleteFbFn = void (*)(int, std::uint32_t*);
        DeleteFbFn fn = *GB_G(DeleteFbFn*, 0x140d04940);
        fn(1, &fb);
        self->frameBuffer = 0;
    }
    if (self->glTextureID != kNoTextureLoaded) {
        glDeleteTextures(1, &self->glTextureID);
        self->glTextureID = kNoTextureLoaded;
        std::uint8_t* app = sub_140008d50();
        GB_FIELD(std::int32_t, app, 0x850) -= self->memUsed;
        self->memUsed = 0;
    }
    const std::int32_t oldTexWidth = self->texWidth;
    self->originalWidth = 0;
    self->originalHeight = 0;
    self->creationMethod = 3;
    if (oldTexWidth == 0)
        sub_1405cdc40(self);
    self->texWidth = 2;
    self->texHeight = 2;
    self->originalWidth = 2;
    self->originalHeight = 2;
    if (self->texType != 2) {
        glGenTextures(1, &self->glTextureID);
        glBindTexture(0xde1, self->glTextureID);
    }
    const std::int32_t w = self->texWidth;
    const std::int32_t h = self->texHeight;
    self->usesAlpha = 1;
    const std::int32_t dataSize = w * h * 4;
    void* pPixelData = sub_140af2000(static_cast<std::uint64_t>(static_cast<std::int64_t>(dataSize)));
    std::memset(pPixelData, 0, static_cast<std::size_t>(static_cast<std::int64_t>(dataSize)));
    glTexImage2D(0xde1, 0, 0x1908, w, h, 0, 0x1908, 0x1401, pPixelData);
    sub_140af1fd0(pPixelData);
    if (self->texType != 2) {
        self->memUsed = dataSize;
        std::uint8_t* app = sub_140008d50();
        GB_FIELD(std::int32_t, app, 0x850) += self->memUsed;
    }
    sub_1405cdb00(self);
    return 1;
}
GB_HOOK(0x1405d7590, proton::Surface_InitBlankSurface2x2)

namespace {
inline void SetFrameSizeFromOriginal(Surface365* self)
{
    // cvtdq2ps of m_originalWidth/m_originalHeight -> m_frameWidth/m_frameHeight
    GB_FIELD(float, self, 0x7c) = static_cast<float>(self->originalWidth);
    GB_FIELD(float, self, 0x80) = static_cast<float>(self->originalHeight);
}
}  // namespace

std::uint64_t SurfaceAnim_LoadFileFromMemory(Surface365* self, void* pMem, int inputSize)
{
    std::uint64_t r = sub_1405d4c60(self, pMem, inputSize);
    if (static_cast<std::uint8_t>(r) != 0)
        SetFrameSizeFromOriginal(self);
    return r;
}
GB_HOOK(0x1405d8e10, proton::SurfaceAnim_LoadFileFromMemory)

void SurfaceAnim_ReloadImage(Surface365* self)
{
    const std::uint64_t len0 = self->textureLoaded.n;
    std::uint64_t saved74;
    std::uint64_t saved7c;
    std::memcpy(&saved74, self->saved_74, 8);       // m_framesX, m_framesY
    std::memcpy(&saved7c, self->saved_74 + 8, 8);   // m_frameWidth, m_frameHeight
    const std::uint8_t addBasePath = self->addBasePath;
    const char* src = self->textureLoaded.p;

    // std::string tmp(m_textureLoaded)
    RawString tmp;
    std::uint64_t len = len0;
    tmp.p = tmp.buf;
    char* dst = tmp.buf;
    if (len <= 0xf) {
        if (len != 0)
            std::memcpy(dst, src, len + 1);
        else
            *dst = *src;
    } else {
        dst = sub_140ad2550(&tmp, &len, 0);
        tmp.p = dst;
        tmp.cap = len;
        if (len == 0)
            *dst = *src;
        else if (len + 1 != 0)
            std::memcpy(dst, src, len + 1);
    }
    tmp.n = len;

    struct Guard {
        RawString* s;
        bool armed;
        ~Guard() { if (armed) sub_140acf650(s); }
    } guard{&tmp, true};
    sub_1405d57c0(self, &tmp, addBasePath);
    guard.armed = false;
    if (tmp.p != tmp.buf)
        sub_140af1ff0(tmp.p, tmp.cap + 1);

    std::memcpy(self->saved_74, &saved74, 8);
    std::memcpy(self->saved_74 + 8, &saved7c, 8);
}
GB_HOOK(0x1405d8ee0, proton::SurfaceAnim_ReloadImage)

std::uint32_t SurfaceAnim_InitBlankSurface(Surface365* self, int x, int y)
{
    sub_1405ce0d0(self, x, y);
    SetFrameSizeFromOriginal(self);
    return 1;
}
GB_HOOK(0x1405d95b0, proton::SurfaceAnim_InitBlankSurface)

std::uint64_t SurfaceAnim_InitFromSoftSurface(Surface365* self, void* pSurf)
{
    std::uint64_t r = sub_1405ce230(self, pSurf, 1, 0);
    if (static_cast<std::uint8_t>(r) != 0)
        SetFrameSizeFromOriginal(self);
    return r;
}
GB_HOOK(0x1405d95e0, proton::SurfaceAnim_InitFromSoftSurface)

}  // namespace proton
