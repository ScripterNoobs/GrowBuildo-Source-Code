// batch_383_types.hpp - layouts observed by batch gt-0384 (index 383):
// Proton EntityUtils SetCheckBoxChecked / OnCheckboxToggle.  Pending: to be
// merged into the owning include/gt/types_<subsystem>.hpp by the coordinator.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>  // gt::inventory::CxxString

namespace gt::ui::b383 {

// layout: Proton Variant (0x48 bytes, VariantList stride 0x48).
//   +0x00 m_type (1 float, 5 uint32, 6 entity), +0x08 m_pVoid,
//   +0x10 m_var, +0x20 m_string, +0x40 m_pSig_onChanged (fired as
//   sub_140088ca0(*(sig + 8), variant)).
struct Variant {
    std::int32_t type;                 // +0x00
    std::uint8_t unknown_04[4];        // +0x04
    void* pvoid;                       // +0x08
    std::uint8_t var[16];              // +0x10
    gt::inventory::CxxString str;      // +0x20
    void* sig;                         // +0x40
};
static_assert(offsetof(Variant, pvoid) == 0x08);
static_assert(offsetof(Variant, var) == 0x10);
static_assert(offsetof(Variant, str) == 0x20);
static_assert(offsetof(Variant, sig) == 0x40);
static_assert(sizeof(Variant) == 0x48);

// layout: Proton VariantList (m_variant[], stride 0x48); only [0],[1] used here.
struct VariantList {
    Variant v[2];
};
static_assert(offsetof(VariantList, v) == 0x00);

// layout: std::list<Entity*> node (next +0x00, prev +0x08, value +0x10).
struct ListNode {
    ListNode* next;                    // +0x00
    ListNode* prev;                    // +0x08
    void* value;                       // +0x10 (Entity*)
};
static_assert(offsetof(ListNode, value) == 0x10);

// layout: Proton Entity (partial).
//   +0x28 m_name (std::string), +0x48 m_children (std::list<Entity*> sentinel),
//   +0x78 m_sharedDB (VariantDB), +0xd0 m_pParent.
struct Entity {
    std::uint8_t unknown_00[0x28];
    gt::inventory::CxxString name;     // +0x28
    ListNode children;                 // +0x48
    std::uint8_t unknown_60[0x18];
    std::uint8_t shared_db[0x58];      // +0x78
    Entity* parent;                    // +0xd0
};
static_assert(offsetof(Entity, name) == 0x28);
static_assert(offsetof(Entity, children) == 0x48);
static_assert(offsetof(Entity, shared_db) == 0x78);
static_assert(offsetof(Entity, parent) == 0xd0);

}  // namespace gt::ui::b383
