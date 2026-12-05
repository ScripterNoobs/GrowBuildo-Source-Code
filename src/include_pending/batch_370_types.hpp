// batch_370_types.hpp - layouts for batch pr-0371 (index 370), Proton SDK
// shared/Renderer/SoftSurface.cpp (Blit clone, FlipY, LoadFileFromMemory clone).
// SoftSurface layout observed in the binary (matches SoftSurface.h member order;
// Surface_pr-0364.cpp documents the same offsets for stack SoftSurface objects).
#pragma once
#include <cstddef>
#include <cstdint>

#include <gb/orig.hpp>

namespace b370 {

// glColorBytes: r, g, b, a (Renderer/Surface.h); 4 bytes, alignment 1.
struct ColorBytes {
    std::uint8_t r, g, b, a;
};
static_assert(sizeof(ColorBytes) == 4, "glColorBytes size");

struct SoftSurface {
    void* vptr;                             // +0x000
    std::int32_t surfaceType;               // +0x008 eSurfaceType
    std::int32_t width;                     // +0x00c
    std::int32_t height;                    // +0x010
    std::uint8_t unknown_14[4];
    std::uint8_t* pixels;                   // +0x018 m_pPixels
    std::int32_t bytesPerPixel;             // +0x020
    std::int32_t usedPitch;                 // +0x024
    std::int32_t pitchOffset;               // +0x028
    std::uint8_t usesAlpha;                 // +0x02c bool m_bUsesAlpha
    std::uint8_t unknown_2d[3];
    std::int32_t colorKeyType;              // +0x030 eColorKeyType
    ColorBytes palette[256];                // +0x034 m_palette[C_MAX_PALETTE_SIZE]
    std::int32_t paletteColors;             // +0x434
    std::int32_t colorKeyPaletteIndex;      // +0x438
    std::uint8_t modified;                  // +0x43c bool m_bModified
    std::uint8_t unknown_43d[3];
    std::int32_t memUsed;                   // +0x440
    std::uint8_t autoPremultiplyAlpha;      // +0x444 bool
    std::uint8_t hasPremultipliedAlpha;     // +0x445 bool
    ColorBytes customColorKey;              // +0x446 (unaligned glColorBytes)
    std::uint8_t forceBlackAndWhiteOnBmpPalettes;  // +0x44a bool
    std::uint8_t unknown_44b[1];
    std::int32_t originalWidth;             // +0x44c
    std::int32_t originalHeight;            // +0x450
};
static_assert(offsetof(SoftSurface, surfaceType) == 0x8, "");
static_assert(offsetof(SoftSurface, width) == 0xc, "");
static_assert(offsetof(SoftSurface, height) == 0x10, "");
static_assert(offsetof(SoftSurface, pixels) == 0x18, "");
static_assert(offsetof(SoftSurface, bytesPerPixel) == 0x20, "");
static_assert(offsetof(SoftSurface, usedPitch) == 0x24, "");
static_assert(offsetof(SoftSurface, pitchOffset) == 0x28, "");
static_assert(offsetof(SoftSurface, usesAlpha) == 0x2c, "");
static_assert(offsetof(SoftSurface, colorKeyType) == 0x30, "");
static_assert(offsetof(SoftSurface, palette) == 0x34, "");
static_assert(offsetof(SoftSurface, paletteColors) == 0x434, "");
static_assert(offsetof(SoftSurface, colorKeyPaletteIndex) == 0x438, "");
static_assert(offsetof(SoftSurface, modified) == 0x43c, "");
static_assert(offsetof(SoftSurface, memUsed) == 0x440, "");
static_assert(offsetof(SoftSurface, autoPremultiplyAlpha) == 0x444, "");
static_assert(offsetof(SoftSurface, hasPremultipliedAlpha) == 0x445, "");
static_assert(offsetof(SoftSurface, customColorKey) == 0x446, "");
static_assert(offsetof(SoftSurface, originalWidth) == 0x44c, "");
static_assert(offsetof(SoftSurface, originalHeight) == 0x450, "");

// BaseApp (GetBaseApp() = sub_140008d50): +0x84c m_memUsed (ModMemUsed adds here).
constexpr std::ptrdiff_t kBaseAppMemUsed = 0x84c;

// bitmap.h BMPImageHeader (40 bytes, packed naturally).
struct BMPImageHeader {
    std::uint32_t Size;
    std::uint32_t Width;
    std::uint32_t Height;
    std::uint16_t Planes;
    std::uint16_t BitCount;
    std::uint32_t Compression;
    std::uint32_t ImageSize;
    std::uint32_t XPixels;
    std::uint32_t YPixels;
    std::uint32_t ColorsUsed;
    std::uint32_t ColorsImportant;
};
static_assert(sizeof(BMPImageHeader) == 40, "BMPImageHeader");
static_assert(offsetof(BMPImageHeader, BitCount) == 14, "");
static_assert(offsetof(BMPImageHeader, Compression) == 16, "");
static_assert(offsetof(BMPImageHeader, ColorsUsed) == 32, "");

}  // namespace b370
