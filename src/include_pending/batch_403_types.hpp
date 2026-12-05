// Layouts used by batch gt-0404 (work/batches.json index 403): the sprite
// model 0x140651d40 .. 0x14065a8bd.  Only what the batch needs is named; the
// .cpp reaches the rest by offset with `// layout:` comments.
//
// Sprite model (first qword = asset handle used by the asset core, see
// batch_400_types.hpp / gt-0401.cpp):
//   +0x00 asset handle (u8**)
//   +0x10 std::function<bool(const SpriteDesc&, u64&&)> filter
//         (+0x10 functor storage, +0x20 manager, +0x28 invoker)
//   +0x40 std::map<u64, SpriteEntry> (header +0x48, root +0x50,
//         leftmost +0x58, rightmost +0x60, size +0x68; node 0x1f0 bytes,
//         key at node+0x20, SpriteEntry at node+0x28)
//   +0x70 current world generation, +0x78 highest generation seen
//   +0x80 sprite clock, +0x88 busy flag, +0x89 reentrancy-violation flag
//
// SpriteEntry (node+0x28):
//   +0x08 filter id, +0x10 generation, +0x20 catalog value (info+0x60),
//   +0x28 std::string asset key, +0x48 SpriteDesc (kind at +0x48),
//   +0x50 asset id, +0x58 frame index, +0x60 std::string clip name,
//   +0x100 catalog generation (info+0x70), +0x108 asset lease,
//   +0x110 std::string atlas key, +0x130 std::string clip name,
//   +0x150 32 bytes of ClipRef+0x40, +0x190 frame rect (u32 x,y,w,h),
//   +0x1a8..+0x1e8 quad corners (4 x double2), +0x1e8..+0x228 UVs.
//
// SpriteDesc (entry+0x48, validated by 0x140659c90):
//   +0x00 kind (0 texture, 1 static atlas, 2 animated, 3 item)
//   +0x08 source handle, +0x10 frame, +0x18 std::string clip,
//   +0x38 item id, +0x40 coordinate space, +0x48 x, +0x50 y, +0x58 w,
//   +0x60 h, +0x68 pivot x, +0x70 pivot y, +0x78 rotation (degrees),
//   +0x84 flip x, +0x85 flip y, +0x88 order, +0x90 clip enabled,
//   +0x98 clip x, +0xa0 clip y, +0xa8 clip w, +0xb0 clip h.
#pragma once

#include <cstddef>
#include <cstdint>

namespace gt::world::b403 {

// Catalog info written by 0x140648050 (0xc0 bytes zeroed + filled).
struct alignas(16) CatalogInfo {
    std::uint8_t unknown_00[0x60];
    std::uint64_t value_60;       // +0x60
    std::uint8_t unknown_68[8];
    std::uint64_t generation_70;  // +0x70
    std::uint8_t unknown_78[0x48];
};
static_assert(offsetof(CatalogInfo, value_60) == 0x60);
static_assert(offsetof(CatalogInfo, generation_70) == 0x70);
static_assert(sizeof(CatalogInfo) == 0xc0);

// std::pair<_Rb_tree_node_base*, _Rb_tree_node_base*> (hidden result).
struct NodePair {
    void* first;   // +0x00
    void* second;  // +0x08
};
static_assert(offsetof(NodePair, second) == 0x08);

}  // namespace gt::world::b403
