// batch_489_types.hpp - layouts for batch gt-0490 (index 489), pending merge.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>  // gt::enet::RawStdFunction

namespace gt::world {

// libstdc++ _Rb_tree header (std::set / std::map) as embedded after its
// (empty) comparator: color, parent, left, right, node count.
struct RawRbHeader {
    std::int32_t color;           // +0x00
    std::uint8_t unknown_04[4];
    void* parent;                 // +0x08
    void* left;                   // +0x10
    void* right;                  // +0x18
    std::uint64_t count;          // +0x20
};
static_assert(offsetof(RawRbHeader, parent) == 0x08);
static_assert(offsetof(RawRbHeader, left) == 0x10);
static_assert(offsetof(RawRbHeader, right) == 0x18);
static_assert(offsetof(RawRbHeader, count) == 0x20);

// Local query object built by acceptsSteam (0x1408248f0) and passed to
// sub_140754f10; destroyed out of line by sub_14002e8e0 on unwind.
// Eight std::function members and two red-black trees (nodes are 0x30 bytes).
struct alignas(16) TileQuery754 {
    gt::enet::RawStdFunction f0;  // +0x00
    gt::enet::RawStdFunction f1;  // +0x20
    gt::enet::RawStdFunction f2;  // +0x40
    gt::enet::RawStdFunction f3;  // +0x60
    std::uint8_t unknown_80[8];   // +0x80 tree comparator
    RawRbHeader tree0;            // +0x88  (erase: sub_14009c910)
    gt::enet::RawStdFunction f4;  // +0xb0
    std::uint8_t unknown_d0[8];   // +0xd0 tree comparator
    RawRbHeader tree1;            // +0xd8  (erase: sub_14009cac0)
    gt::enet::RawStdFunction f5;  // +0x100
    gt::enet::RawStdFunction f6;  // +0x120
    gt::enet::RawStdFunction f7;  // +0x140
};
static_assert(offsetof(TileQuery754, f1) == 0x20);
static_assert(offsetof(TileQuery754, f3) == 0x60);
static_assert(offsetof(TileQuery754, tree0) == 0x88);
static_assert(offsetof(TileQuery754, f4) == 0xb0);
static_assert(offsetof(TileQuery754, tree1) == 0xd8);
static_assert(offsetof(TileQuery754, f5) == 0x100);
static_assert(offsetof(TileQuery754, f7) == 0x140);
static_assert(sizeof(TileQuery754) == 0x160);

}  // namespace gt::world
