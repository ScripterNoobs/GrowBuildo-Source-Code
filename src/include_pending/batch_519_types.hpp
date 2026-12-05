// Types for batch gt-0520 (index 519): avatar render helpers in
// 0x1408d2a70 .. 0x1408dcc6d.  Pending; the importer merges these.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b519 {

// Item-metadata record storage: records of 0x118 (280) bytes in
// [begin, end).  Only begin/end are touched here.
struct MetaStore {
    std::uint8_t unknown_0[8];
    std::uint8_t* begin;   // +0x08
    std::uint8_t* end;     // +0x10
};
static_assert(offsetof(MetaStore, begin) == 0x08);
static_assert(offsetof(MetaStore, end) == 0x10);

// Retained handle to one record: {store, begin snapshot, index}.
struct MetaHandle {
    MetaStore* store;      // +0x00
    std::uint8_t* begin;   // +0x08
    std::uint32_t index;   // +0x10
};
static_assert(offsetof(MetaHandle, store) == 0x00);
static_assert(offsetof(MetaHandle, begin) == 0x08);
static_assert(offsetof(MetaHandle, index) == 0x10);

// libstdc++ std::function: _Any_data[16], _M_manager (+0x10), _M_invoker (+0x18).
struct StdFunction {
    std::uint8_t any[0x10];
    void* manager;         // +0x10
    void* invoker;         // +0x18
};
static_assert(offsetof(StdFunction, manager) == 0x10);
static_assert(offsetof(StdFunction, invoker) == 0x18);
static_assert(sizeof(StdFunction) == 0x20);

// std::_Rb_tree node of std::map<uint32_t, T*> (allocated with 0x30 bytes).
struct MapNodeU32 {
    std::int32_t color;
    std::uint8_t unknown_4[4];
    MapNodeU32* parent;    // +0x08
    MapNodeU32* left;      // +0x10
    MapNodeU32* right;     // +0x18
    std::uint32_t key;     // +0x20
    std::uint8_t unknown_24[4];
    void* value;           // +0x28
};
static_assert(offsetof(MapNodeU32, left) == 0x10);
static_assert(offsetof(MapNodeU32, right) == 0x18);
static_assert(offsetof(MapNodeU32, key) == 0x20);
static_assert(offsetof(MapNodeU32, value) == 0x28);
static_assert(sizeof(MapNodeU32) == 0x30);

// std::_Rb_tree node keyed by uint64_t at +0x20.
struct MapNodeU64 {
    std::int32_t color;
    std::uint8_t unknown_4[4];
    MapNodeU64* parent;    // +0x08
    MapNodeU64* left;      // +0x10
    MapNodeU64* right;     // +0x18
    std::uint64_t key;     // +0x20
};
static_assert(offsetof(MapNodeU64, left) == 0x10);
static_assert(offsetof(MapNodeU64, right) == 0x18);
static_assert(offsetof(MapNodeU64, key) == 0x20);

// std::_Rb_tree<uint64_t, ...> object: compare (empty, 8 bytes), header.
struct RbTreeU64 {
    std::uint8_t unknown_0[8];
    MapNodeU64 header_head;  // +0x08 color/parent(root, +0x10)/left(leftmost, +0x18)/right(+0x20)
};
static_assert(offsetof(RbTreeU64, header_head) == 0x08);

// std::pair<_Base_ptr, _Base_ptr> returned by _M_get_insert_unique_pos.
struct NodePair {
    void* first;
    void* second;
};
static_assert(sizeof(NodePair) == 0x10);

}  // namespace gt::world::b519
