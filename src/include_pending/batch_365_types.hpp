// batch_365_types.hpp - layouts observed by batch pr-0366 (index 365), Proton SDK
// (Renderer/Surface, SurfaceAnim, SoftSurface, Manager/VariantDB).
#pragma once
#include <cstddef>
#include <cstdint>
#include <gt/types_enet.hpp>

namespace proton {

using gt::enet::RawString;

// Surface (shared/Renderer/Surface.h), only the fields this batch touches.
struct Surface365 {
    void* vtable;                    // +0x00
    std::uint8_t unknown_08[0x10];
    std::uint32_t glTextureID;       // +0x18 m_glTextureID (NO_TEXTURE_LOADED = 2000000000)
    std::int32_t texWidth;           // +0x1c m_texWidth
    std::int32_t texHeight;          // +0x20 m_texHeight
    std::int32_t originalWidth;      // +0x24 m_originalWidth
    std::int32_t originalHeight;     // +0x28 m_originalHeight
    std::uint8_t usesAlpha;          // +0x2c m_bUsesAlpha
    std::uint8_t unknown_2d[3];
    std::int32_t texType;            // +0x30 m_texType (2 = no GL texture of its own)
    std::uint8_t unknown_34[8];
    std::uint32_t frameBuffer;       // +0x3c m_frameBuffer
    std::uint8_t unknown_40[4];
    std::int32_t memUsed;            // +0x44 m_memUsed
    RawString textureLoaded;         // +0x48 m_textureLoaded
    std::uint8_t unknown_68[4];
    std::int32_t creationMethod;     // +0x6c m_textureCreationMethod
    std::uint8_t unknown_70[1];
    std::uint8_t addBasePath;        // +0x71 m_bAddBasePath
    std::uint8_t unknown_72[2];
    std::uint8_t saved_74[0x10];     // +0x74 16 bytes preserved across ReloadImage
};
static_assert(offsetof(Surface365, glTextureID) == 0x18);
static_assert(offsetof(Surface365, texWidth) == 0x1c);
static_assert(offsetof(Surface365, texHeight) == 0x20);
static_assert(offsetof(Surface365, originalWidth) == 0x24);
static_assert(offsetof(Surface365, originalHeight) == 0x28);
static_assert(offsetof(Surface365, usesAlpha) == 0x2c);
static_assert(offsetof(Surface365, texType) == 0x30);
static_assert(offsetof(Surface365, frameBuffer) == 0x3c);
static_assert(offsetof(Surface365, memUsed) == 0x44);
static_assert(offsetof(Surface365, textureLoaded) == 0x48);
static_assert(offsetof(Surface365, creationMethod) == 0x6c);
static_assert(offsetof(Surface365, addBasePath) == 0x71);
static_assert(offsetof(Surface365, saved_74) == 0x74);
// layout: SurfaceAnim m_frameWidth +0x7c, m_frameHeight +0x80 (float), overlaps saved_74.

// SoftSurface (shared/Renderer/SoftSurface.h), size 0x458 (deleting dtor).
struct SoftSurface365 {
    void* vtable;                    // +0x00
    std::int32_t surfaceType;        // +0x08 m_surfaceType (1 = 8bit palette, 2 = RGBA, 3 = RGB)
    std::int32_t width;              // +0x0c m_width
    std::int32_t height;             // +0x10 m_height
    std::uint8_t unknown_14[4];
    std::uint8_t* pixels;            // +0x18 m_pPixels
    std::int32_t bytesPerPixel;      // +0x20 m_bytesPerPixel
    std::int32_t usedPitch;          // +0x24 m_usedPitch
    std::int32_t pitchOffset;        // +0x28 m_pitchOffset
    std::uint8_t usesAlpha;          // +0x2c m_bUsesAlpha
    std::uint8_t unknown_2d[3];
    std::int32_t colorKeyType;       // +0x30 m_colorKeyType
    std::uint8_t palette[256][4];    // +0x34 m_palette (glColorBytes r,g,b,a)
    std::int32_t paletteColors;      // +0x434 m_paletteColors
    std::int32_t colorKeyPaletteIndex; // +0x438 m_colorKeyPaletteIndex
    std::uint8_t unknown_43c[4];
    std::int32_t memUsed;            // +0x440 m_memUsed
    std::uint8_t unknown_444[2];
    std::uint8_t customColorKey[4];  // +0x446 m_customColorKey (r,g,b,a)
    std::uint8_t forceBlackAndWhite; // +0x44a m_bForceBlackAndWhiteOnBmpPalettes
    std::uint8_t unknown_44b[0xd];
};
static_assert(offsetof(SoftSurface365, surfaceType) == 0x08);
static_assert(offsetof(SoftSurface365, width) == 0x0c);
static_assert(offsetof(SoftSurface365, height) == 0x10);
static_assert(offsetof(SoftSurface365, pixels) == 0x18);
static_assert(offsetof(SoftSurface365, bytesPerPixel) == 0x20);
static_assert(offsetof(SoftSurface365, usedPitch) == 0x24);
static_assert(offsetof(SoftSurface365, pitchOffset) == 0x28);
static_assert(offsetof(SoftSurface365, usesAlpha) == 0x2c);
static_assert(offsetof(SoftSurface365, colorKeyType) == 0x30);
static_assert(offsetof(SoftSurface365, palette) == 0x34);
static_assert(offsetof(SoftSurface365, paletteColors) == 0x434);
static_assert(offsetof(SoftSurface365, colorKeyPaletteIndex) == 0x438);
static_assert(offsetof(SoftSurface365, memUsed) == 0x440);
static_assert(offsetof(SoftSurface365, customColorKey) == 0x446);
static_assert(offsetof(SoftSurface365, forceBlackAndWhite) == 0x44a);
static_assert(sizeof(SoftSurface365) == 0x458);

// __gnu_cxx::hash_map<std::string, T*> node (size 0x30, freed with 0x30).
struct HashNode365 {
    HashNode365* next;               // +0x00
    RawString key;                   // +0x08
    void* value;                     // +0x28
};
static_assert(offsetof(HashNode365, key) == 0x08);
static_assert(offsetof(HashNode365, value) == 0x28);
static_assert(sizeof(HashNode365) == 0x30);

// SGI hashtable body: bucket vector + element count.
struct HashTable365 {
    HashNode365** begin;             // +0x00
    HashNode365** end;               // +0x08
    HashNode365** cap;               // +0x10
    std::uint64_t count;             // +0x18
};
static_assert(sizeof(HashTable365) == 0x20);

// VariantDB (shared/Manager/VariantDB.h), size 0x58 (deleting dtor).
struct VariantDB365 {
    void* vtable;                    // +0x00
    HashTable365 data;               // +0x08 m_data (string -> Variant*)
    HashTable365 functionData;       // +0x28 m_functionData (string -> FunctionObject*)
    std::uint8_t unknown_48[0x10];
};
static_assert(offsetof(VariantDB365, data) == 0x08);
static_assert(offsetof(VariantDB365, functionData) == 0x28);
static_assert(sizeof(VariantDB365) == 0x58);

// std::list node with a pointer payload (size 0x18).
struct ListNode365 {
    ListNode365* next;               // +0x00
    ListNode365* prev;               // +0x08
    std::uint8_t* data;              // +0x10
};
static_assert(sizeof(ListNode365) == 0x18);

// Owner of two std::list<Entry*> (vtable 0x140c8d4b8), size 0x38.
struct EntryLists365 {
    void* vtable;                    // +0x00
    ListNode365 head8;               // +0x08 (next, prev, size at +0x18)
    ListNode365 head20;              // +0x20 (next, prev, size at +0x30)
};
static_assert(offsetof(EntryLists365, head8) == 0x08);
static_assert(offsetof(EntryLists365, head20) == 0x20);
static_assert(sizeof(EntryLists365) == 0x38);

}  // namespace proton
