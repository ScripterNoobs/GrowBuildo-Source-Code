// Pending shared layouts for batch gt-0494 (index 493). Importer merges these.
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

namespace gt::chat {

// Node of the global std::map<std::string, std::function<...>> rooted at
// 0x140df1120 (header at +8). Node size 0x60 (sized delete in 0x14083cb00).
struct FnMapNode {
    std::int32_t color_00;
    std::uint8_t unknown_04[4];
    FnMapNode* parent_08;
    FnMapNode* left_10;
    FnMapNode* right_18;
    char* key_data_20;         // std::string (__cxx11) _M_p
    std::uint64_t key_len_28;  // _M_string_length
    char key_sso_30[16];       // _M_local_buf
    std::uint8_t fn_storage_40[16];  // std::function _Any_data
    void (*fn_manager_50)(void* dst, void* src, int op);
    void* fn_invoker_58;
};
static_assert(offsetof(FnMapNode, left_10) == 0x10);
static_assert(offsetof(FnMapNode, right_18) == 0x18);
static_assert(offsetof(FnMapNode, key_data_20) == 0x20);
static_assert(offsetof(FnMapNode, key_len_28) == 0x28);
static_assert(offsetof(FnMapNode, key_sso_30) == 0x30);
static_assert(offsetof(FnMapNode, fn_storage_40) == 0x40);
static_assert(offsetof(FnMapNode, fn_manager_50) == 0x50);
static_assert(sizeof(FnMapNode) == 0x60);

// Result of _M_get_insert_unique_pos: {x, y} returned through a hidden pointer.
struct FnMapInsertPos {
    FnMapNode* first;
    FnMapNode* second;
};

// Wandering object updated by 0x14083d260 / initialised by 0x14083db30.
struct WanderState {
    float x_00;
    float y_04;
    float vel_x_08;
    float vel_y_0c;
    float home_x_10;
    float home_y_14;
    float scale_18;
    float angle_1c;
    float timer_20;
    bool active_24;
    std::uint8_t unknown_25;
    bool flag_26;
    std::uint8_t unknown_27;
    std::int32_t level_28;
};
static_assert(offsetof(WanderState, vel_x_08) == 0x08);
static_assert(offsetof(WanderState, vel_y_0c) == 0x0c);
static_assert(offsetof(WanderState, home_x_10) == 0x10);
static_assert(offsetof(WanderState, scale_18) == 0x18);
static_assert(offsetof(WanderState, angle_1c) == 0x1c);
static_assert(offsetof(WanderState, timer_20) == 0x20);
static_assert(offsetof(WanderState, active_24) == 0x24);
static_assert(offsetof(WanderState, flag_26) == 0x26);
static_assert(offsetof(WanderState, level_28) == 0x28);

// 8-byte packed (x, y) passed in rdx to vtable slot +0x80 of the context.
struct PackedVec2 {
    float x;
    float y;
};

}  // namespace gt::chat
