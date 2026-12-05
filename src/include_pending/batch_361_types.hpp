// Pending types for batch pr-0362 (index 361). Merge into include/gt/ by the importer.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>  // CxxString, Vec2f

namespace proton::batch361 {

using gt::inventory::CxxString;
using gt::inventory::Vec2f;

// layout: Proton Variant (shared/util/Variant.h), 0x48 bytes as built in the
// original (stride of the 8-entry VariantList destroyed by 0x140622750 in
// 0x1405c3fb0).
struct ProtonVariant361 {
    std::int32_t type;              // +0x00 eType
    std::uint8_t unknown_04[4];
    void* pvoid;                    // +0x08 m_pVoid
    std::uint8_t var[16];           // +0x10 m_var
    CxxString str;                  // +0x20 m_string
    void* sig_on_changed;           // +0x40 m_pSig_onChanged
};
static_assert(offsetof(ProtonVariant361, pvoid) == 0x08);
static_assert(offsetof(ProtonVariant361, var) == 0x10);
static_assert(offsetof(ProtonVariant361, str) == 0x20);
static_assert(offsetof(ProtonVariant361, sig_on_changed) == 0x40);
static_assert(sizeof(ProtonVariant361) == 0x48);

// layout: VariantList = 8 Variants (0x240 bytes, see 0x1405c3fb0 frame).
struct ProtonVariantList361 {
    ProtonVariant361 v[8];
};
static_assert(sizeof(ProtonVariantList361) == 0x240);

// Cached GLES-emulation state block behind refptr 0x140d04970 (byte offsets):
//   +0x804 + mode*0x804   int   matrix stack top for mode
//   +0x4 + mode*0x804 + top*0x40   float[16] matrix
//   +0x100c  int   current matrix mode (0 modelview, 1 projection)
//   +0x1010  float[4] current color
//   +0x1020/+0x1038/+0x1050/+0x1068  client-state enable bytes
//            (vertex, texcoord, color, normal arrays)
//   +0x1024 int size, +0x1028 int64 type, +0x1030 ptr  vertex pointer
//   +0x1080  byte  GL_TEXTURE_2D enabled
inline std::uint8_t* GlState361() { return GB_G(std::uint8_t*, 0x140d04970); }
// Byte behind refptr 0x140d098c0: non-zero = GLES emulation active.
inline std::uint8_t* GlesFlagPtr361() { return GB_G(std::uint8_t*, 0x140d098c0); }

template <class T>
inline T& At361(void* base, std::int64_t off) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + off);
}

}  // namespace proton::batch361
