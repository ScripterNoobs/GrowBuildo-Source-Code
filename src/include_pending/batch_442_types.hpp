// batch_442_types.hpp - layouts first observed in batch gt-0443 (index 442).
// Pending (src_pending) types; move into include/gt/types_<subsystem>.hpp on merge.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::b442 {

// std::__cxx11::basic_string<char> (GCC 16 ABI): pointer, length, 16-byte
// local buffer whose first 8 bytes hold the capacity when on the heap.
struct Str442 {
    char* p;            // +0x00
    std::uint64_t n;    // +0x08
    union {
        std::uint64_t cap;  // +0x10
        char buf[16];       // +0x10
    };
};
static_assert(sizeof(Str442) == 0x20);
static_assert(offsetof(Str442, n) == 0x08);
static_assert(offsetof(Str442, cap) == 0x10);

// std::function<...> (GCC): 16-byte _Any_data, _M_manager, _M_invoker.
struct Function442 {
    std::uint8_t storage[16];  // +0x00
    void* manager;             // +0x10
    void* invoker;             // +0x18
};
static_assert(sizeof(Function442) == 0x20);
static_assert(offsetof(Function442, manager) == 0x10);
static_assert(offsetof(Function442, invoker) == 0x18);

// 4-byte inventory entry (item id, count, flags; bit 0 of flags = worn).
struct InvEntry442 {
    std::int16_t id;      // +0x00
    std::uint8_t count;   // +0x02
    std::uint8_t flags;   // +0x03
};
static_assert(sizeof(InvEntry442) == 4);

// Player inventory (vector<InvEntry442> at +0x08, worn clothing per body
// part at +0x20 (9 slots, index from 0x14073eba0(item, 0x40)), four quick
// slots at +0x32 cleared when the item is removed).
struct Inventory442 {
    std::uint8_t unknown_0[8];   // +0x00
    InvEntry442* begin;          // +0x08
    InvEntry442* end;            // +0x10
    InvEntry442* cap;            // +0x18
    std::uint16_t clothing[9];   // +0x20
    std::int16_t quick[4];       // +0x32
};
static_assert(offsetof(Inventory442, begin) == 0x08);
static_assert(offsetof(Inventory442, end) == 0x10);
static_assert(offsetof(Inventory442, cap) == 0x18);
static_assert(offsetof(Inventory442, clothing) == 0x20);
static_assert(offsetof(Inventory442, quick) == 0x32);

// Serialised inventory source passed to 0x140747fe0.
struct InvSource442 {
    std::uint8_t version;        // +0x00
    std::uint8_t unknown_1[3];   // +0x01
    std::uint32_t value_4;       // +0x04
    InvEntry442* begin;          // +0x08
    InvEntry442* end;            // +0x10
};
static_assert(offsetof(InvSource442, value_4) == 0x04);
static_assert(offsetof(InvSource442, begin) == 0x08);
static_assert(offsetof(InvSource442, end) == 0x10);

// Item database: vector of 0x118-byte item records at +0x08.
struct ItemDb442 {
    std::uint8_t unknown_0[8];   // +0x00
    std::uint8_t* items_begin;   // +0x08
    std::uint8_t* items_end;     // +0x10
};
static_assert(offsetof(ItemDb442, items_begin) == 0x08);
static_assert(offsetof(ItemDb442, items_end) == 0x10);

// Byte vector (std::vector<uint8_t>).
struct ByteVec442 {
    std::uint8_t* begin;   // +0x00
    std::uint8_t* end;     // +0x08
    std::uint8_t* cap;     // +0x10
};

// World blob reader: {const vector<uint8_t>* data; size_t pos}.
struct Reader442 {
    ByteVec442* data;    // +0x00
    std::uint64_t pos;   // +0x08
};
static_assert(offsetof(Reader442, pos) == 0x08);

// Closure stored in the std::function managers of
// gt::lua::MakeClientLuaTileBindings (48 bytes): shared_ptr + string.
struct TileLambda442 {
    void* tiles;        // +0x00 shared_ptr<gt::ClientLuaTiles> pointer
    void* tiles_ctrl;   // +0x08 shared_ptr control block
    Str442 name;        // +0x10
};
static_assert(sizeof(TileLambda442) == 0x30);
static_assert(offsetof(TileLambda442, name) == 0x10);

}  // namespace gt::b442
