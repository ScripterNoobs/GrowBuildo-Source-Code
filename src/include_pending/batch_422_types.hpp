// batch_422_types.hpp - layouts used by batch 422 (gt-0423) pending conversions.
// Owner: src_pending/gt/dialogs/gt-0423.cpp.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>  // gt::inventory::CxxString

namespace gt::b422 {

// Dialog value variant (json-like). Payload at +0x00, type tag at +0x30:
// 1 = bool, 2 = int64, 3 = double, 4 = std::string, 5 = vector, 6 = object (map).
struct DialogValue {
    union {
        std::uint8_t b;
        std::int64_t i;
        double d;
        gt::inventory::CxxString s;  // +0x00 .. +0x20
    };
    std::uint8_t unknown_20[0x10];
    std::uint8_t type;  // +0x30
};
static_assert(offsetof(DialogValue, s) == 0x00);
static_assert(offsetof(DialogValue, type) == 0x30);

// std::_Rb_tree_node_base
struct RbNode {
    std::int32_t color;  // +0x00
    std::uint8_t unknown_04[4];
    RbNode* parent;  // +0x08
    RbNode* left;    // +0x10
    RbNode* right;   // +0x18
};
static_assert(offsetof(RbNode, parent) == 0x08);
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(offsetof(RbNode, right) == 0x18);

// Node with a std::string key at +0x20.
struct RbStrNode {
    RbNode base;                    // +0x00
    gt::inventory::CxxString key;   // +0x20
};
static_assert(offsetof(RbStrNode, key) == 0x20);

// Node with a uint64 key at +0x20.
struct RbU64Node {
    RbNode base;         // +0x00
    std::uint64_t key;   // +0x20
};
static_assert(offsetof(RbU64Node, key) == 0x20);

// std::_Rb_tree (std::map) object: compare at +0, header at +8, count at +0x28.
struct RbTree {
    std::uint8_t unknown_00[8];
    RbNode header;        // +0x08 (root = header.parent, leftmost = header.left, rightmost = header.right)
    std::uint64_t count;  // +0x28
};
static_assert(offsetof(RbTree, header) == 0x08);
static_assert(offsetof(RbTree, count) == 0x28);

// std::pair<_Base_ptr, _Base_ptr> returned through a hidden pointer.
struct RbPosPair {
    RbNode* first;   // +0x00
    RbNode* second;  // +0x08
};
static_assert(offsetof(RbPosPair, second) == 0x08);

// {length, pointer} entry of the allowed-field list checked by 0x1406c5160.
struct FieldName {
    std::uint64_t len;  // +0x00
    const char* ptr;    // +0x08
};
static_assert(offsetof(FieldName, ptr) == 0x08);
static_assert(sizeof(FieldName) == 0x10);

struct FieldNameList {
    const FieldName* data;  // +0x00
    std::uint64_t count;    // +0x08
};
static_assert(offsetof(FieldNameList, count) == 0x08);

// std::function manager signature (op 3 = destroy).
using FnManager = bool (*)(void* dst, const void* src, int op);

// Element of the deque destroyed by 0x1406c3560 (0x78 bytes, 4 per 0x1e0 block).
struct DialogQueueEntry {
    std::uint8_t unknown_00[0x10];
    gt::inventory::CxxString str_10;  // +0x10
    gt::inventory::CxxString str_30;  // +0x30
    std::uint64_t fn_storage[2];      // +0x50 std::function _Any_data
    FnManager fn_manager;             // +0x60
    void* fn_invoker;                 // +0x68
    std::uint8_t unknown_70[8];
};
static_assert(offsetof(DialogQueueEntry, str_10) == 0x10);
static_assert(offsetof(DialogQueueEntry, str_30) == 0x30);
static_assert(offsetof(DialogQueueEntry, fn_storage) == 0x50);
static_assert(offsetof(DialogQueueEntry, fn_manager) == 0x60);
static_assert(sizeof(DialogQueueEntry) == 0x78);

// map<std::string, std::deque<DialogQueueEntry>> node (0x90 bytes).
struct DialogQueueNode {
    RbNode base;                         // +0x00
    gt::inventory::CxxString key;        // +0x20
    DialogQueueEntry** map;              // +0x40
    std::uint64_t map_size;              // +0x48
    DialogQueueEntry* start_cur;         // +0x50
    DialogQueueEntry* start_first;       // +0x58
    DialogQueueEntry* start_last;        // +0x60
    DialogQueueEntry** start_node;       // +0x68
    DialogQueueEntry* finish_cur;        // +0x70
    DialogQueueEntry* finish_first;      // +0x78
    DialogQueueEntry* finish_last;       // +0x80
    DialogQueueEntry** finish_node;      // +0x88
};
static_assert(offsetof(DialogQueueNode, key) == 0x20);
static_assert(offsetof(DialogQueueNode, map) == 0x40);
static_assert(offsetof(DialogQueueNode, map_size) == 0x48);
static_assert(offsetof(DialogQueueNode, start_cur) == 0x50);
static_assert(offsetof(DialogQueueNode, start_last) == 0x60);
static_assert(offsetof(DialogQueueNode, start_node) == 0x68);
static_assert(offsetof(DialogQueueNode, finish_cur) == 0x70);
static_assert(offsetof(DialogQueueNode, finish_first) == 0x78);
static_assert(offsetof(DialogQueueNode, finish_node) == 0x88);
static_assert(sizeof(DialogQueueNode) == 0x90);

// Heap-stored functor of the ClientLuaDialogExtension lambda (0x38 bytes).
struct LuaDialogExtLambda {
    void* sp_ptr;              // +0x00 shared_ptr<ClientLuaDialog>::_M_ptr
    void* sp_ctrl;             // +0x08 shared_ptr control block
    std::uint64_t value_10;    // +0x10
    std::uint64_t value_18[2]; // +0x18
    std::uint64_t value_28;    // +0x28
    std::uint16_t value_30;    // +0x30
};
static_assert(offsetof(LuaDialogExtLambda, sp_ctrl) == 0x08);
static_assert(offsetof(LuaDialogExtLambda, value_10) == 0x10);
static_assert(offsetof(LuaDialogExtLambda, value_18) == 0x18);
static_assert(offsetof(LuaDialogExtLambda, value_28) == 0x28);
static_assert(offsetof(LuaDialogExtLambda, value_30) == 0x30);

// Plain vector header {begin, end, cap}.
struct RawVector {
    char* begin;  // +0x00
    char* end;    // +0x08
    char* cap;    // +0x10
};

// Object move-assigned by 0x1406c8ec0.
struct DialogRecord {
    gt::inventory::CxxString name;  // +0x00
    RawVector strings;              // +0x20 vector<std::string>
    RawVector vec_38;               // +0x38 vector<trivial>
    std::uint64_t value_50;         // +0x50
};
static_assert(offsetof(DialogRecord, strings) == 0x20);
static_assert(offsetof(DialogRecord, vec_38) == 0x38);
static_assert(offsetof(DialogRecord, value_50) == 0x50);

}  // namespace gt::b422
