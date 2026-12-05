// batch_420_types.hpp - layouts observed in batch gt-0421 (batches.json index 420).
//
// All accesses in gt-0421.cpp go through GB_FIELD with the offsets below; the
// structs are documented here (no owner header exists for them yet).
//
// DialogModel (object behind the std::unique_ptr/handle passed as `DialogModel**`)
//   +0x008  std::map<std::uint64_t, DialogEntry> header (root +0x10, leftmost +0x18)
//   +0x028  map size
//   +0x030  std::map<std::string, ...> (node 0x48, key string at node+0x20) header +0x38
//   +0x058  map size
//   +0x0f0  std::function-holder pointer (bool() functor at +0x40, manager +0x50, invoker +0x58)
//   +0x0f8  std::shared_ptr<ImageAssetOwner> (ptr, ctrl +0x100)
//   +0x108  std::shared_ptr<FontOwner>       (ptr, ctrl +0x110)
//   +0x140  std::uint8_t  reentrancy flag ("dialog model is not reentrant")
//
// DialogEntry map node (0x190 bytes)
//   +0x020  std::uint64_t id (map key)
//   +0x038  std::string   name
//   +0x058  std::string   command (key into the +0x30 map)
//   +0x080  std::vector<DialogPrimitive>  (element 0x220)
//   +0x0d8  std::string
//   +0x0f8  std::string
//   +0x158  std::vector<DialogPrimitive>  (element 0x220)
//   +0x170  std::vector<ImageRef>  (element 0x18: +0x08 handle, +0x10 bool)
//   +0x188  std::uint64_t asset-owner generation
//
// DialogPrimitive (0x220 bytes)
//   +0x000  std::string kind ("progress", "countdown", "item", "image_button", ...)
//   +0x020  std::string text, +0x028 text length
//   +0x080  std::uint32_t text argument index (1-based, 0 = none)
//   +0x0fb  std::uint8_t  cancel flag
//   +0x0fc  std::uint32_t button-id argument index, +0x108 std::string button id
//   +0x128  std::uint32_t item id, +0x12c item-id argument index
//   +0x150/0x154 std::uint32_t timer duration/remaining, +0x158/0x15c argument indices
//   +0x168, +0x188 std::uint64_t countdown text lengths
//   +0x1a0  font pointer (non-null = uses a font)
//   +0x1b0  shared_ptr control block, +0x1b8 std::vector (cap end +0x1c8)
//   +0x1d4  std::uint32_t cycle seed, +0x1d8 seed argument index
//   strings at +0x020 +0x040 +0x060 +0x0d0 +0x108 +0x130 +0x160 +0x180
//
// Deque element (0x78 bytes, 4 per 0x1e0 deque buffer)
//   +0x00/+0x08 std::uint64_t, +0x10 std::string, +0x30 std::string,
//   +0x50 std::function<...>, +0x70 std::uint64_t
#pragma once
#include <cstdint>

namespace gt::b420 {

inline constexpr std::uint64_t kNodeSize190 = 0x190;
inline constexpr std::uint64_t kPrimitiveSize = 0x220;
inline constexpr std::uint64_t kDequeElemSize = 0x78;
inline constexpr std::uint64_t kDequeBufBytes = 0x1e0;

}  // namespace gt::b420
