// batch_410_types.hpp - layouts used by batch gt-0411 (work/batches.json
// index 410, 0x14067dfe0..0x1406876d0).  Pending: owner subsystem headers in
// include/gt/ do not contain these yet.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge::b410 {

// std::__cxx11::basic_string<char> representation (GCC).
struct StrRep {
    char* ptr_00;
    std::uint64_t len_08;
    union {
        char buf_10[16];
        std::uint64_t cap_10;
    };
};
static_assert(offsetof(StrRep, ptr_00) == 0x00);
static_assert(offsetof(StrRep, len_08) == 0x08);
static_assert(offsetof(StrRep, buf_10) == 0x10);
static_assert(sizeof(StrRep) == 0x20);

// std::string_view (GCC: length first, pointer second).
struct StrView {
    std::uint64_t len_00;
    const char* ptr_08;
};
static_assert(offsetof(StrView, len_00) == 0x00);
static_assert(offsetof(StrView, ptr_08) == 0x08);
static_assert(sizeof(StrView) == 0x10);

// std::span<const std::string_view> / initializer_list: {data, count}.
struct StrViewSpan {
    const StrView* data_00;
    std::uint64_t count_08;
};
static_assert(offsetof(StrViewSpan, data_00) == 0x00);
static_assert(offsetof(StrViewSpan, count_08) == 0x08);

// _Rb_tree_node_base followed by the value; key at +0x20.
struct RbNode {
    std::int32_t color_00;
    std::uint8_t unknown_04[4];
    RbNode* parent_08;
    RbNode* left_10;
    RbNode* right_18;
};
static_assert(offsetof(RbNode, parent_08) == 0x08);
static_assert(offsetof(RbNode, left_10) == 0x10);
static_assert(offsetof(RbNode, right_18) == 0x18);
static_assert(sizeof(RbNode) == 0x20);

// std::_Rb_tree header inside a map object (map at +0, header at +8).
struct RbTree {
    std::uint8_t unknown_00[8];
    RbNode header_08;        // header_08.parent_08 = root (+0x10), left = leftmost (+0x18), right = rightmost (+0x20)
    std::uint64_t count_28;
};
static_assert(offsetof(RbTree, header_08) == 0x08);
static_assert(offsetof(RbTree, count_28) == 0x28);

// std::pair<_Rb_tree_node_base*, _Rb_tree_node_base*>
struct RbPair {
    RbNode* first_00;
    RbNode* second_08;
};
static_assert(offsetof(RbPair, first_00) == 0x00);
static_assert(offsetof(RbPair, second_08) == 0x08);
static_assert(sizeof(RbPair) == 0x10);

// std::deque iterator.
struct DequeIter {
    char* cur_00;
    char* first_08;
    char* last_10;
    char** node_18;
};
static_assert(offsetof(DequeIter, cur_00) == 0x00);
static_assert(offsetof(DequeIter, first_08) == 0x08);
static_assert(offsetof(DequeIter, last_10) == 0x10);
static_assert(offsetof(DequeIter, node_18) == 0x18);
static_assert(sizeof(DequeIter) == 0x20);

// Native Lua world projection snapshot (input of 0x14067dfe0).
struct ProjectionSnapshot {
    std::uint8_t valid_00;
    std::uint8_t unknown_01[7];
    std::int64_t count_08;
    double x_10;
    double y_18;
    double z_20;
    std::uint8_t has_player_28;
    std::uint8_t unknown_29[7];
    double player_x_30;
    double player_y_38;
    double player_w_40;
    double player_h_48;
};
static_assert(offsetof(ProjectionSnapshot, valid_00) == 0x00);
static_assert(offsetof(ProjectionSnapshot, count_08) == 0x08);
static_assert(offsetof(ProjectionSnapshot, x_10) == 0x10);
static_assert(offsetof(ProjectionSnapshot, y_18) == 0x18);
static_assert(offsetof(ProjectionSnapshot, z_20) == 0x20);
static_assert(offsetof(ProjectionSnapshot, has_player_28) == 0x28);
static_assert(offsetof(ProjectionSnapshot, player_x_30) == 0x30);
static_assert(offsetof(ProjectionSnapshot, player_y_38) == 0x38);
static_assert(offsetof(ProjectionSnapshot, player_w_40) == 0x40);
static_assert(offsetof(ProjectionSnapshot, player_h_48) == 0x48);

// Record built by 0x1406827f0: {int, string, string, string, int}.
struct UiFieldRecord {
    std::int32_t id_00;
    std::uint8_t unknown_04[4];
    StrRep str_08;
    StrRep str_28;
    StrRep str_48;
    std::int32_t value_68;
};
static_assert(offsetof(UiFieldRecord, id_00) == 0x00);
static_assert(offsetof(UiFieldRecord, str_08) == 0x08);
static_assert(offsetof(UiFieldRecord, str_28) == 0x28);
static_assert(offsetof(UiFieldRecord, str_48) == 0x48);
static_assert(offsetof(UiFieldRecord, value_68) == 0x68);

// Heap closure of the MakeClientLuaUIBindings lambdas: [shared_ptr, std::string].
struct Pair16 {
    std::uint64_t lo_00;
    std::uint64_t hi_08;
};
static_assert(sizeof(Pair16) == 0x10);

struct ClosureSpStr {
    Pair16 sp_00;
    StrRep str_10;
};
static_assert(offsetof(ClosureSpStr, sp_00) == 0x00);
static_assert(offsetof(ClosureSpStr, str_10) == 0x10);
static_assert(sizeof(ClosureSpStr) == 0x30);

}  // namespace gt::lua_bridge::b410
