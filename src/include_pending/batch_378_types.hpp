// batch_378_types.hpp - layouts used by src_pending/proton/Entity/Entity_gt-0379.cpp
// (batch index 378, gt-0379, 0x1405e87e0 .. 0x1405ece20): Proton
// shared/Entity/Entity.cpp and Component.cpp as built into Growbuildo.
//
// Layouts follow the observed offsets (GCC __cxx11 std::string / std::list,
// boost::signals2) and upstream Entity.h / Component.h member order.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace proton::b378 {

using RawString = gt::enet::RawString;

// std::list<T*> node: next, prev, value.
struct ListNode {
    ListNode* next;   // +0x00
    ListNode* prev;   // +0x08
    void* value;      // +0x10
};
static_assert(offsetof(ListNode, value) == 0x10);
static_assert(sizeof(ListNode) == 0x18);  // operator new(0x18)

// std::list<T*> header (_List_node_header): next, prev, size.
struct ListHead {
    ListNode* next;      // +0x00
    ListNode* prev;      // +0x08
    std::uint64_t size;  // +0x10
};
static_assert(offsetof(ListHead, size) == 0x10);
static_assert(sizeof(ListHead) == 0x18);

// std::vector<T*> / std::vector<EntityCall>: begin, end, end_of_storage.
struct RawVec {
    char* begin;  // +0x00
    char* end;    // +0x08
    char* cap;    // +0x10
};
static_assert(sizeof(RawVec) == 0x18);

// Proton Variant (stride 0x48 inside VariantList).
struct Variant {
    std::int32_t type;               // +0x00 eType (3 vector2, 5 uint32, 6 entity, 7 component)
    std::uint32_t pad_04;            // +0x04
    void* pvoid;                     // +0x08 m_pVoid
    alignas(8) std::uint8_t var[16]; // +0x10 m_var
    RawString str;                   // +0x20 m_string
    void* sig_on_changed;            // +0x40 m_pSig_onChanged (FunctionObject*-like, impl at +0x08)
};
static_assert(offsetof(Variant, type) == 0x00);
static_assert(offsetof(Variant, pvoid) == 0x08);
static_assert(offsetof(Variant, var) == 0x10);
static_assert(offsetof(Variant, str) == 0x20);
static_assert(offsetof(Variant, sig_on_changed) == 0x40);
static_assert(sizeof(Variant) == 0x48);

// Proton VariantList: 8 Variants (0x240-byte frames destroyed backwards).
struct VariantList {
    Variant v[8];
};
static_assert(sizeof(VariantList) == 0x240);

// Proton Entity (boost::signals2::trackable base, sig_onRemoved, members in
// upstream order).
struct Entity {
    void* trackable_px;              // +0x00 shared_ptr<trackable_pointee>
    void* trackable_pn;              // +0x08
    void* sig_removed_vtbl;          // +0x10 signal<void(Entity*)> vtable
    void* sig_removed_impl;          // +0x18 pimpl px
    void* sig_removed_impl_pn;       // +0x20 pimpl count
    RawString name;                  // +0x28 m_name
    ListHead children;               // +0x48 m_children
    ListHead components;             // +0x60 m_components
    std::uint8_t shared_db[0x58];    // +0x78 m_sharedDB (VariantDB)
    Entity* parent;                  // +0xd0 m_pParent
    std::uint8_t tagged;             // +0xd8 m_bTaggedForDeletion
    std::uint8_t pad_d9[3];
    std::int32_t filter_refs;        // +0xdc m_recursiveFilterReferences
    Variant* pos_var_cache;          // +0xe0 m_pPosVarCache
    std::uint8_t* size_cache;        // +0xe8 m_pSizeCache (CL_Vec2f*)
    std::uint32_t* alignment;        // +0xf0 m_pAlignment
};
static_assert(offsetof(Entity, trackable_pn) == 0x08);
static_assert(offsetof(Entity, sig_removed_vtbl) == 0x10);
static_assert(offsetof(Entity, sig_removed_impl) == 0x18);
static_assert(offsetof(Entity, sig_removed_impl_pn) == 0x20);
static_assert(offsetof(Entity, name) == 0x28);
static_assert(offsetof(Entity, children) == 0x48);
static_assert(offsetof(Entity, components) == 0x60);
static_assert(offsetof(Entity, shared_db) == 0x78);
static_assert(offsetof(Entity, parent) == 0xd0);
static_assert(offsetof(Entity, tagged) == 0xd8);
static_assert(offsetof(Entity, filter_refs) == 0xdc);
static_assert(offsetof(Entity, pos_var_cache) == 0xe0);
static_assert(offsetof(Entity, size_cache) == 0xe8);
static_assert(offsetof(Entity, alignment) == 0xf0);

// Proton EntityComponent (vtable, trackable, m_name, m_parent, m_sharedDB).
struct EntityComponent {
    void* vtbl;                      // +0x00
    void* trackable_px;              // +0x08
    void* trackable_pn;              // +0x10
    RawString name;                  // +0x18 m_name
    Entity* parent;                  // +0x38 m_parent
    std::uint8_t shared_db[0x58];    // +0x40 m_sharedDB
};
static_assert(offsetof(EntityComponent, trackable_px) == 0x08);
static_assert(offsetof(EntityComponent, trackable_pn) == 0x10);
static_assert(offsetof(EntityComponent, name) == 0x18);
static_assert(offsetof(EntityComponent, parent) == 0x38);
static_assert(offsetof(EntityComponent, shared_db) == 0x40);

// EntityCall (vector element of CallFunctionRecursivelyWithUpdatedVar).
struct EntityCall {
    Entity* ent;              // +0x00
    std::uint64_t updated;    // +0x08 CL_Vec2f (raw 8 bytes)
};
static_assert(sizeof(EntityCall) == 0x10);

}  // namespace proton::b378
