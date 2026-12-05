// batch_483_types.hpp - layouts observed by batch gt-0484 (index 483):
// gt::NativePetBattleOwners / NativePetBattleRender std::function lambdas.
// Pending header: the importer merges it into include/gt/types_avatar.hpp.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>   // RawStdFunction, RawString, SpCountedBase

namespace gt::avatar {

// Heap-stored functor of
//   gt::(anonymous)::Scope<Args...>(NativePetBattleOwners&, std::function<void(ClientPetBattleStorage&, Args...)>&)
//   ::{lambda(ClientPetBattleStorage&, Args...)#1}
// and NativePetBattleOwners::Bind(PetBattleEventServices&)::{lambda(int, const unsigned char*, unsigned long long)#1}.
// Size 0x28 proven by operator new(0x28) / sized delete(0x28) in the managers.
struct PbScopeFunctor {
    std::uint8_t* owner;              // +0x00 NativePetBattleOwners* (owner+0x1350 = current storage)
    gt::enet::RawStdFunction fn;      // +0x08 wrapped std::function
};
static_assert(offsetof(PbScopeFunctor, owner) == 0x0);
static_assert(offsetof(PbScopeFunctor, fn) == 0x8);
static_assert(sizeof(PbScopeFunctor) == 0x28);

// std::_Rb_tree node of a map keyed by u64 (storage map at owner+0x1488).
struct PbMapNode {
    std::uint32_t color;              // +0x00
    std::uint8_t unknown_4[4];
    PbMapNode* parent;                // +0x08
    PbMapNode* left;                  // +0x10
    PbMapNode* right;                 // +0x18
    std::uint64_t key;                // +0x20
    std::uint8_t* value;              // +0x28
};
static_assert(offsetof(PbMapNode, left) == 0x10);
static_assert(offsetof(PbMapNode, right) == 0x18);
static_assert(offsetof(PbMapNode, key) == 0x20);
static_assert(offsetof(PbMapNode, value) == 0x28);

// std::_Rb_tree header part used by _M_get_insert_unique_pos (tree object, comparator at +0).
struct PbMapTree {
    std::uint8_t unknown_0[8];
    PbMapNode header;                 // +0x08 (_M_header; root at +0x10, leftmost at +0x18)
};
static_assert(offsetof(PbMapTree, header) == 0x8);

// std::pair<_Base_ptr, _Base_ptr> returned through the hidden result pointer.
struct PbNodePair {
    PbMapNode* first;                 // +0x00
    PbMapNode* second;                // +0x08
};
static_assert(sizeof(PbNodePair) == 0x10);

// Argument of 0x140806580: a u32 value followed by a std::function<void(unsigned&)>.
struct PbWordArg {
    std::uint32_t value;              // +0x00
    std::uint8_t unknown_4[4];
    gt::enet::RawStdFunction fn;      // +0x08
};
static_assert(offsetof(PbWordArg, fn) == 0x8);

}  // namespace gt::avatar
