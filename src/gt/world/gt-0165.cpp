// Batch gt-0165 (index 164): translated 1:1 from text/chunks/140266190.asm.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {

namespace {
// libstdc++ _Rb_tree node of a std::map<std::uint32_t, T*>:
// +0x10 left, +0x18 right, +0x20 key (u32), +0x28 mapped pointer.
struct MapNode_u32_ptr {
    std::uint8_t unknown_00[0x10];
    MapNode_u32_ptr* left;     // +0x10
    MapNode_u32_ptr* right;    // +0x18
    std::uint32_t key;         // +0x20
    std::uint8_t unknown_24[4];
    std::uint8_t* mapped;      // +0x28
};
static_assert(__builtin_offsetof(MapNode_u32_ptr, left) == 0x10);
static_assert(__builtin_offsetof(MapNode_u32_ptr, right) == 0x18);
static_assert(__builtin_offsetof(MapNode_u32_ptr, key) == 0x20);
static_assert(__builtin_offsetof(MapNode_u32_ptr, mapped) == 0x28);
}  // namespace

// 0x1402692c0 (146 bytes): look up *key in the std::map at
// (*(owner))->+0x1900 +0x388 (header; root at +0x390). The mapped object
// must exist (map::at-style; missing key falls into the original's
// "read [0x18]; ud2" trap). Returns true unless the object's u32 at +0x18
// equals 2000000000, in which case returns (qword at +0x50 != 0).
bool sub_1402692c0(std::uint8_t** owner, const std::uint32_t* key) {
    const std::uint32_t k = *key;
    std::uint8_t* base = *reinterpret_cast<std::uint8_t**>(*owner + 0x1900);
    auto* header = reinterpret_cast<MapNode_u32_ptr*>(base + 0x388);
    MapNode_u32_ptr* node = *reinterpret_cast<MapNode_u32_ptr**>(base + 0x390);
    if (node != nullptr) {
        MapNode_u32_ptr* best = header;
        do {
            if (node->key < k) {
                node = node->right;
            } else {
                best = node;
                node = node->left;
            }
        } while (node != nullptr);
        if (header != best && !(k < best->key)) {
            std::uint8_t* obj = best->mapped;
            if (*reinterpret_cast<std::uint32_t*>(obj + 0x18) == 2000000000u)
                return *reinterpret_cast<std::uint64_t*>(obj + 0x50) != 0;
            return true;
        }
    }
    // Original: mov eax,[0x18]; ud2 (null dereference of end()->mapped).
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Warray-bounds"
    (void)*reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uintptr_t>(0x18));
#pragma GCC diagnostic pop
    __builtin_trap();
}

}  // namespace gt::world

GB_HOOK(0x1402692c0, gt::world::sub_1402692c0)
