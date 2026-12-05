// Batch pr-0366 (index 365), Proton SDK: shared/Renderer/SoftSurface.cpp
// (checked against rebuild-asm/text/chunks/1405d0ce0.asm).
//
//  * 0x1405d8700  SoftSurface::GetPointerToPixel (out-of-line copy)
//  * 0x1405d8750  SoftSurface::PreMultiplyAlpha (GetPointerToPixel(0,0) inlined)
//  * 0x1405d8810  SoftSurface::LoadPaletteDataFromBMPMemory (GetColorKeyColor
//                 and CheckDinkColorKey inlined; GCC's SSE loop for the
//                 COLOR_KEY_NONE case is written as the equivalent scalar loop)
//  * 0x1405d9610  SoftSurface::~SoftSurface (deleting destructor, size 0x458)
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_365_types.hpp"

extern "C" {
void sub_140af1fd0(void* p);                             // operator delete[]
void sub_140af1ff0(void* p, std::uint64_t size);         // operator delete(void*, size_t)
std::uint8_t* sub_140008d50();                           // GetApp()
}

namespace proton {

std::uint8_t* SoftSurface_GetPointerToPixel(const SoftSurface365* self, int x, int y)
{
    const std::int32_t type = self->surfaceType;
    if (type == 1) {
        const std::int32_t off =
            (self->height + ~y) * (self->usedPitch + self->pitchOffset) + x;
        return self->pixels + static_cast<std::int64_t>(off);
    }
    if (static_cast<std::uint32_t>(type - 2) > 1u)
        return nullptr;
    return self->pixels + static_cast<std::int64_t>(y * self->usedPitch)
                        + static_cast<std::int64_t>(x * self->bytesPerPixel);
}
GB_HOOK(0x1405d8700, proton::SoftSurface_GetPointerToPixel)

void SoftSurface_PreMultiplyAlpha(SoftSurface365* self)
{
    const std::int32_t type = self->surfaceType;
    const std::int32_t height = self->height;
    std::uint8_t* row;
    if (type == 1) {
        row = self->pixels + static_cast<std::int64_t>(
                  (self->pitchOffset + self->usedPitch) * (height - 1));
    } else {
        row = nullptr;
        if (static_cast<std::uint32_t>(type - 2) <= 1u)
            row = self->pixels;
    }
    if (height <= 0)
        return;
    const std::int32_t width = self->width;
    if (width <= 0)
        return;
    const std::uint64_t stride = static_cast<std::uint64_t>(static_cast<std::uint32_t>(width)) * 4;
    for (std::int32_t y = 0; y != height; ++y) {
        std::uint8_t* end = row + stride;
        for (std::uint8_t* p = row; p != end; p += 4) {
            const std::uint32_t a = p[3];
            p[0] = static_cast<std::uint8_t>((p[0] * a) / 255u);
            p[1] = static_cast<std::uint8_t>((p[1] * a) / 255u);
            p[2] = static_cast<std::uint8_t>((p[2] * a) / 255u);
        }
        row += stride;
    }
}
GB_HOOK(0x1405d8750, proton::SoftSurface_PreMultiplyAlpha)

void SoftSurface_LoadPaletteDataFromBMPMemory(SoftSurface365* self, const std::uint8_t* pPaletteData,
                                              int colors)
{
    const std::int32_t keyType = self->colorKeyType;
    std::uint8_t keyR, keyG, keyB;
    switch (keyType) {
    case 3:
        keyR = 0xff; keyG = 0; keyB = 0xff;
        break;
    case 4:
        keyR = self->customColorKey[0];
        keyG = self->customColorKey[1];
        keyB = self->customColorKey[2];
        break;
    case 2:
        keyR = 0xff; keyG = 0xff; keyB = 0xff;
        break;
    default:
        keyR = 0; keyG = 0; keyB = 0;
        break;
    }
    self->usesAlpha = 0;
    self->paletteColors = colors;
    self->colorKeyPaletteIndex = -1;
    if (self->forceBlackAndWhite != 0) {
        GB_FIELD(std::uint32_t, self->palette[0], 0) = 0xffffffffu;
        GB_FIELD(std::uint32_t, self->palette[255], 0) = 0xff000000u;
    }
    if (colors <= 0)
        return;

    if (keyType == 0) {
        for (std::uint64_t i = 0; i != static_cast<std::uint32_t>(colors); ++i) {
            const std::uint8_t b = pPaletteData[4 * i + 0];
            const std::uint8_t g = pPaletteData[4 * i + 1];
            const std::uint8_t r = pPaletteData[4 * i + 2];
            self->palette[i][3] = 0xff;
            self->palette[i][1] = g;
            self->palette[i][0] = r;
            self->palette[i][2] = b;
        }
        if (self->colorKeyPaletteIndex != -1)
            self->usesAlpha = 1;
        return;
    }

    for (std::uint64_t i = 0; i != static_cast<std::uint32_t>(colors); ++i) {
        const std::uint8_t b = pPaletteData[4 * i + 0];
        const std::uint8_t g = pPaletteData[4 * i + 1];
        const std::uint8_t r = pPaletteData[4 * i + 2];
        self->palette[i][3] = 0xff;
        self->palette[i][1] = g;
        self->palette[i][0] = r;
        self->palette[i][2] = b;
        if (r == keyR && g == keyG && b == keyB) {
            GB_FIELD(std::uint32_t, self->palette[i], 0) = 0;
            if (self->colorKeyPaletteIndex == -1)
                self->colorKeyPaletteIndex = static_cast<std::int32_t>(i);
        }
    }
    if (self->colorKeyPaletteIndex != -1)
        self->usesAlpha = 1;
    // CheckDinkColorKey
    if (colors == 256 && keyType == 2 &&
        GB_FIELD(std::uint32_t, self->palette[255], 0) == 0xfffcfcfcu)
        self->colorKeyPaletteIndex = 255;
}
GB_HOOK(0x1405d8810, proton::SoftSurface_LoadPaletteDataFromBMPMemory)

void SoftSurface_DeletingDtor(SoftSurface365* self)
{
    self->vtable = GB_G(char*, 0x140d07e10) + 0x10;
    if (self->pixels != nullptr) {
        if (*GB_G(std::uint8_t*, 0x140d09940) == 0) {
            sub_140af1fd0(self->pixels);
        } else {
            std::uint8_t* app = sub_140008d50();
            GB_FIELD(std::int32_t, app, 0x84c) -= self->memUsed;
            if (self->pixels != nullptr)
                sub_140af1fd0(self->pixels);
        }
    }
    sub_140af1ff0(self, 0x458);
}
GB_HOOK(0x1405d9610, proton::SoftSurface_DeletingDtor)

}  // namespace proton
