// Batch 385 (pr-0386) pending types: Proton EntityUtils OnShowTextMessage.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace proton {

// Proton Variant as laid out in the original (stride 0x48 inside VariantList).
struct VariantRaw385 {
    std::int32_t type;               // +0x00 eType (3 vector2, 5 uint32, 6 entity)
    std::uint32_t pad_04;            // +0x04
    void* pvoid;                     // +0x08 m_pVoid
    alignas(8) std::uint8_t var[16]; // +0x10 m_var
    gt::enet::RawString str;         // +0x20 m_string
    void* sig_on_changed;            // +0x40 m_pSig_onChanged
};
static_assert(offsetof(VariantRaw385, type) == 0x00);
static_assert(offsetof(VariantRaw385, pvoid) == 0x08);
static_assert(offsetof(VariantRaw385, var) == 0x10);
static_assert(offsetof(VariantRaw385, str) == 0x20);
static_assert(offsetof(VariantRaw385, sig_on_changed) == 0x40);
static_assert(sizeof(VariantRaw385) == 0x48);

// Proton VariantList: 8 Variants (stack frame 0x120..0x360 = 0x240 bytes).
struct VariantListRaw385 {
    VariantRaw385 v[8];
};
static_assert(sizeof(VariantListRaw385) == 0x240);

struct Vec2Raw385 { float x, y; };
struct RectfRaw385 { float left, top, right, bottom; };
static_assert(sizeof(RectfRaw385) == 0x10);

// Entity offsets used (layout: Entity):
//   +0x48 std::list<Entity*> m_children (size at +0x58), +0x78 VariantDB m_sharedDB,
//   +0xd0 Entity* m_pParent.  FunctionObject: +0x18 signal impl.

}  // namespace proton
