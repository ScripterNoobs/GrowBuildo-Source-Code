// Batch 380 (pr-0381) pending types: Proton EntityUtils helpers.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace proton {

// Proton Variant as laid out in the original (stride 0x48 inside VariantList).
struct VariantRaw380 {
    std::int32_t type;               // +0x00 eType (1 float, 3 vector2, 5 uint32, 6 entity, 8 rect)
    std::uint32_t pad_04;            // +0x04
    void* pvoid;                     // +0x08 m_pVoid
    alignas(8) std::uint8_t var[16]; // +0x10 m_var
    gt::enet::RawString str;         // +0x20 m_string
    void* sig_on_changed;            // +0x40 m_pSig_onChanged (boost::signal*)
};
static_assert(offsetof(VariantRaw380, type) == 0x00);
static_assert(offsetof(VariantRaw380, pvoid) == 0x08);
static_assert(offsetof(VariantRaw380, var) == 0x10);
static_assert(offsetof(VariantRaw380, str) == 0x20);
static_assert(offsetof(VariantRaw380, sig_on_changed) == 0x40);
static_assert(sizeof(VariantRaw380) == 0x48);

// Proton VariantList: 8 Variants (observed stack frames: 0x240 bytes).
struct VariantListRaw380 {
    VariantRaw380 v[8];
};
static_assert(sizeof(VariantListRaw380) == 0x240);

// Entity field offsets used here (layout: Entity):
//   +0x48  std::list<Entity*> m_children (node: next +0x00, value +0x10)
//   +0x78  VariantDB m_sharedDB
//   +0xd0  Entity* m_pParent
// EntityComponent: +0x18 std::string m_name, +0x40 VariantDB m_sharedDB.
struct ListNodeRaw380 {
    ListNodeRaw380* next;   // +0x00
    ListNodeRaw380* prev;   // +0x08
    void* value;            // +0x10
};
static_assert(offsetof(ListNodeRaw380, value) == 0x10);

}  // namespace proton
