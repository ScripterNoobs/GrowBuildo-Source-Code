// Batch 290 (gt-0291) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::avatar::b290 {

// libstdc++ _Rb_tree node of a std::map<unsigned, std::pair<float,float>>
// (node size 0x30: allocation size in 0x1404293c0).
struct RbNodeU32Pair {
    std::uint32_t color;            // +0x00
    std::uint8_t unknown_4[4];
    RbNodeU32Pair* parent;          // +0x08
    RbNodeU32Pair* left;            // +0x10
    RbNodeU32Pair* right;           // +0x18
    std::uint32_t key;              // +0x20
    float first;                    // +0x24
    float second;                   // +0x28
    std::uint8_t unknown_2c[4];
};
static_assert(offsetof(RbNodeU32Pair, parent) == 0x08);
static_assert(offsetof(RbNodeU32Pair, left) == 0x10);
static_assert(offsetof(RbNodeU32Pair, right) == 0x18);
static_assert(offsetof(RbNodeU32Pair, key) == 0x20);
static_assert(offsetof(RbNodeU32Pair, first) == 0x24);
static_assert(offsetof(RbNodeU32Pair, second) == 0x28);
static_assert(sizeof(RbNodeU32Pair) == 0x30);

// libstdc++ _Rb_tree object (std::map): empty compare, header, node count.
struct RbTreeU32Pair {
    std::uint8_t unknown_0[8];      // key compare (empty) + padding
    RbNodeU32Pair header;           // +0x08 (only the _Rb_tree_node_base part is used)
};
static_assert(offsetof(RbTreeU32Pair, header) == 0x08);
// header.parent = root (+0x10), header.left = leftmost (+0x18),
// header.right = rightmost (+0x20), node count at +0x28 (header.key/first).

// Raw libstdc++ std::string (GCC __cxx11 ABI).
struct StdStringRaw {
    char* p;                        // +0x00
    std::uint64_t length;           // +0x08
    char local_buf[16];             // +0x10 (capacity when heap-allocated)
};
static_assert(offsetof(StdStringRaw, length) == 0x08);
static_assert(offsetof(StdStringRaw, local_buf) == 0x10);
static_assert(sizeof(StdStringRaw) == 0x20);

// std::shared_ptr<T> raw pair.
struct SharedPtrRaw {
    void* ptr;                      // +0x00
    void* ctrl;                     // +0x08 (_Sp_counted_base*, use count at +0x08)
};
static_assert(sizeof(SharedPtrRaw) == 0x10);

// Return value of the 0x14042a260 lambda (12 bytes, returned via hidden pointer).
struct Vec3fRaw {
    float x;                        // +0x00
    float y;                        // +0x04
    float z;                        // +0x08
};
static_assert(sizeof(Vec3fRaw) == 0x0c);

}  // namespace gt::avatar::b290
