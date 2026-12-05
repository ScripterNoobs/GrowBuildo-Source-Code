// Batch gt-0424 (index 423): layouts used by src_pending/gt/dialogs/gt-0424.cpp.
// Offsets observed in the disassembly of 0x1406c94f0..0x1406d1bec and in the
// destructors 0x1402c9270 (primitive) / 0x14029ac90 (dialog document).
// std::string follows the GCC 16 __cxx11 libstdc++ ABI.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::dialogs::b423 {

// std::__cxx11::basic_string<char> (SSO, 0x20 bytes)
struct Str {
    char* p;             // +0x00
    std::uint64_t n;     // +0x08
    union {
        std::uint64_t cap;   // +0x10
        char buf[16];        // +0x10
    };
};
static_assert(sizeof(Str) == 0x20);
static_assert(offsetof(Str, n) == 0x08);
static_assert(offsetof(Str, cap) == 0x10);

// std::string_view {size, data} as stored in the allowed-key lists.
struct StrView {
    std::uint64_t len;   // +0x00
    const char* ptr;     // +0x08
};
static_assert(sizeof(StrView) == 0x10);

// std::initializer_list<std::string_view> handed to 0x1406c5160.
struct KeyList {
    const StrView* items;  // +0x00
    std::uint64_t count;   // +0x08
};
static_assert(sizeof(KeyList) == 0x10);

// Parsed JSON value (0x38 bytes; array stride 56).  Index byte at +0x30,
// 5 = array whose element vector is begin/end at +0x00/+0x08.
struct JsonValue {
    std::uint8_t* arr_begin;       // +0x00
    std::uint8_t* arr_end;         // +0x08
    std::uint8_t unknown_10[0x20]; // +0x10
    std::uint8_t index;            // +0x30
    std::uint8_t unknown_31[7];    // +0x31
};
static_assert(sizeof(JsonValue) == 0x38);
static_assert(offsetof(JsonValue, arr_end) == 0x08);
static_assert(offsetof(JsonValue, index) == 0x30);

// Map node of a JSON object (std::map<std::string, JsonValue>): key at +0x20,
// value at +0x40.
struct JsonMapNode {
    std::uint8_t rb[0x20];         // +0x00 _Rb_tree_node_base
    Str key;                       // +0x20
    JsonValue value;               // +0x40
};
static_assert(offsetof(JsonMapNode, key) == 0x20);
static_assert(offsetof(JsonMapNode, value) == 0x40);

// JSON object as returned by 0x1406c48c0: map header (end()) at +0x08,
// leftmost node at +0x18.
struct JsonObject {
    std::uint8_t unknown_00[8];    // +0x00
    std::uint8_t header[0x10];     // +0x08 end() sentinel
    JsonMapNode* leftmost;         // +0x18
};
static_assert(offsetof(JsonObject, header) == 0x08);
static_assert(offsetof(JsonObject, leftmost) == 0x18);

// _Sp_counted_base: vtable +0x00, use_count +0x08, weak_count +0x0c.
struct SpCtrl {
    void** vtbl;                   // +0x00
    std::int32_t use_count;        // +0x08
    std::int32_t weak_count;       // +0x0c
};
static_assert(offsetof(SpCtrl, use_count) == 0x08);
static_assert(offsetof(SpCtrl, weak_count) == 0x0c);

// Dialog primitive (0x220 bytes, built by 0x1406c5300, destroyed by 0x1402c9270).
struct DialogPrimitive {
    Str s_000;                     // +0x000
    Str s_020;                     // +0x020
    Str s_040;                     // +0x040
    Str s_060;                     // +0x060
    std::uint8_t pod_080[0x50];    // +0x080
    Str s_0d0;                     // +0x0d0
    std::uint8_t pod_0f0[0x18];    // +0x0f0
    Str s_108;                     // +0x108
    std::uint8_t pod_128[0x08];    // +0x128
    Str s_130;                     // +0x130
    std::uint8_t pod_150[0x10];    // +0x150
    Str s_160;                     // +0x160
    Str s_180;                     // +0x180
    std::uint8_t pod_1a0[0x08];    // +0x1a0
    void* sp_ptr;                  // +0x1a8 shared_ptr element
    SpCtrl* sp_ctrl;               // +0x1b0 shared_ptr control block
    std::uint8_t* vec_begin;       // +0x1b8 vector of trivially destructible elements
    std::uint8_t* vec_end;         // +0x1c0
    std::uint8_t* vec_cap;         // +0x1c8
    std::uint8_t pod_1d0[0x50];    // +0x1d0
};
static_assert(sizeof(DialogPrimitive) == 0x220);  // vector stride 544
static_assert(offsetof(DialogPrimitive, pod_080) == 0x080);
static_assert(offsetof(DialogPrimitive, s_0d0) == 0x0d0);
static_assert(offsetof(DialogPrimitive, pod_0f0) == 0x0f0);
static_assert(offsetof(DialogPrimitive, s_108) == 0x108);
static_assert(offsetof(DialogPrimitive, pod_128) == 0x128);
static_assert(offsetof(DialogPrimitive, s_130) == 0x130);
static_assert(offsetof(DialogPrimitive, pod_150) == 0x150);
static_assert(offsetof(DialogPrimitive, s_160) == 0x160);
static_assert(offsetof(DialogPrimitive, s_180) == 0x180);
static_assert(offsetof(DialogPrimitive, pod_1a0) == 0x1a0);
static_assert(offsetof(DialogPrimitive, sp_ptr) == 0x1a8);
static_assert(offsetof(DialogPrimitive, sp_ctrl) == 0x1b0);
static_assert(offsetof(DialogPrimitive, vec_begin) == 0x1b8);
static_assert(offsetof(DialogPrimitive, vec_cap) == 0x1c8);
static_assert(offsetof(DialogPrimitive, pod_1d0) == 0x1d0);

// std::vector<DialogPrimitive>
struct PrimitiveVec {
    DialogPrimitive* start;        // +0x00
    DialogPrimitive* finish;       // +0x08
    DialogPrimitive* eos;          // +0x10
};
static_assert(sizeof(PrimitiveVec) == 0x18);

// Opening/closing animation options (filled by 0x1406c76f0).
struct DialogAnimOptions {
    std::uint8_t has_opening;      // +0x00
    std::uint8_t has_closing;      // +0x01
    std::uint8_t unknown_02[6];    // +0x02
    Str opening_mode;              // +0x08
    Str closing_mode;              // +0x28
    std::int32_t opening_ms;       // +0x48
    std::int32_t closing_ms;       // +0x4c
};
static_assert(sizeof(DialogAnimOptions) == 0x50);
static_assert(offsetof(DialogAnimOptions, opening_mode) == 0x08);
static_assert(offsetof(DialogAnimOptions, closing_mode) == 0x28);
static_assert(offsetof(DialogAnimOptions, opening_ms) == 0x48);
static_assert(offsetof(DialogAnimOptions, closing_ms) == 0x4c);

// Dialog document built by 0x1406c94f0 (destroyed by 0x14029ac90).
struct DialogDocument {
    double height;                  // +0x00 "height"
    PrimitiveVec primitives;        // +0x08 "primitives"
    std::uint8_t has_skin;          // +0x20
    std::uint8_t skin_native;       // +0x21 style == "native"
    std::uint8_t unknown_22[2];     // +0x22
    std::uint32_t background;       // +0x24
    std::uint32_t border;           // +0x28
    std::uint32_t close_background; // +0x2c
    std::uint32_t close_color;      // +0x30
    std::uint8_t unknown_34[4];     // +0x34
    double border_width;            // +0x38
    double close_size;              // +0x40
    std::uint8_t hide_footer;       // +0x48
    std::uint8_t unknown_49[7];     // +0x49
    double max_width;               // +0x50
    DialogAnimOptions anim;         // +0x58
    double design_width;            // +0xa8
    std::uint8_t has_scroll;        // +0xb0
    std::uint8_t unknown_b1[7];     // +0xb1
    double scroll_x;                // +0xb8
    double scroll_y;                // +0xc0
    double scroll_width;            // +0xc8
    double scroll_height;           // +0xd0
    double scroll_content_height;   // +0xd8
    PrimitiveVec scroll_primitives; // +0xe0
};
static_assert(sizeof(DialogDocument) == 0xf8);
static_assert(offsetof(DialogDocument, primitives) == 0x08);
static_assert(offsetof(DialogDocument, has_skin) == 0x20);
static_assert(offsetof(DialogDocument, skin_native) == 0x21);
static_assert(offsetof(DialogDocument, background) == 0x24);
static_assert(offsetof(DialogDocument, border) == 0x28);
static_assert(offsetof(DialogDocument, close_background) == 0x2c);
static_assert(offsetof(DialogDocument, close_color) == 0x30);
static_assert(offsetof(DialogDocument, border_width) == 0x38);
static_assert(offsetof(DialogDocument, close_size) == 0x40);
static_assert(offsetof(DialogDocument, hide_footer) == 0x48);
static_assert(offsetof(DialogDocument, max_width) == 0x50);
static_assert(offsetof(DialogDocument, anim) == 0x58);
static_assert(offsetof(DialogDocument, design_width) == 0xa8);
static_assert(offsetof(DialogDocument, has_scroll) == 0xb0);
static_assert(offsetof(DialogDocument, scroll_x) == 0xb8);
static_assert(offsetof(DialogDocument, scroll_y) == 0xc0);
static_assert(offsetof(DialogDocument, scroll_width) == 0xc8);
static_assert(offsetof(DialogDocument, scroll_height) == 0xd0);
static_assert(offsetof(DialogDocument, scroll_content_height) == 0xd8);
static_assert(offsetof(DialogDocument, scroll_primitives) == 0xe0);

}  // namespace gt::dialogs::b423
