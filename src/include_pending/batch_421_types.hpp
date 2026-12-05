// Batch gt-0422 (index 421): layouts used by src_pending/gt/dialogs/gt-0422.cpp.
// Offsets observed in the disassembly of 0x1406c2580..0x1406c310a
// (rebuild-asm/text/chunks/1406b7390.asm, out/cache/text.dis).
// std::string / std::function / std::vector / std::deque follow the GCC 16
// __cxx11 libstdc++ ABI; std::map nodes are _Rb_tree_node<value> with the
// value at node+0x20.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::dialogs::b421 {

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

// std::function<...>: _Any_data +0x00, _M_manager +0x10, _M_invoker +0x18.
// Manager op 3 = __destroy_functor.
using FnManager = void (*)(void* dst, void* src, int op);
struct Fn {
    std::uint8_t storage[16];   // +0x00
    FnManager manager;          // +0x10
    void* invoker;              // +0x18
};
static_assert(sizeof(Fn) == 0x20);
static_assert(offsetof(Fn, manager) == 0x10);

// _Rb_tree_node_base
struct RbNode {
    std::uint32_t color;          // +0x00
    std::uint8_t unknown_04[4];   // +0x04
    RbNode* parent;               // +0x08
    RbNode* left;                 // +0x10
    RbNode* right;                // +0x18
};
static_assert(sizeof(RbNode) == 0x20);

// Tree node freed by 0x1406c2580 (0x190 bytes).
struct Node190 {
    RbNode base;                      // +0x00
    std::uint8_t unknown_20[0x18];    // +0x20
    Str str_38;                       // +0x38
    Str str_58;                       // +0x58
    std::uint8_t obj_78[0x08];        // +0x78
    std::uint8_t obj_80[0x58];        // +0x80 destroyed by sub_1402bbac0
    Str str_d8;                       // +0xd8
    Str str_f8;                       // +0xf8
    std::uint8_t unknown_118[0x40];   // +0x118
    std::uint8_t obj_158[0x18];       // +0x158 destroyed by sub_1402bbac0
    std::uint8_t* vec_begin;          // +0x170 std::vector storage
    std::uint8_t* vec_end;            // +0x178
    std::uint8_t* vec_eos;            // +0x180
    std::uint8_t unknown_188[0x08];   // +0x188
};
static_assert(offsetof(Node190, str_38) == 0x38);
static_assert(offsetof(Node190, str_58) == 0x58);
static_assert(offsetof(Node190, obj_80) == 0x80);
static_assert(offsetof(Node190, str_d8) == 0xd8);
static_assert(offsetof(Node190, str_f8) == 0xf8);
static_assert(offsetof(Node190, obj_158) == 0x158);
static_assert(offsetof(Node190, vec_begin) == 0x170);
static_assert(offsetof(Node190, vec_eos) == 0x180);
static_assert(sizeof(Node190) == 0x190);   // operator delete size

// std::deque element (0x78 bytes, 4 per 0x1e0-byte deque node).
struct DequeElem78 {
    std::uint8_t unknown_00[0x10];  // +0x00
    Str str_10;                     // +0x10
    Str str_30;                     // +0x30
    Fn fn_50;                       // +0x50
    std::uint8_t unknown_70[0x08];  // +0x70
};
static_assert(offsetof(DequeElem78, str_10) == 0x10);
static_assert(offsetof(DequeElem78, str_30) == 0x30);
static_assert(offsetof(DequeElem78, fn_50) == 0x50);
static_assert(sizeof(DequeElem78) == 0x78);

// std::map<std::string, std::deque<DequeElem78>> node (0x90 bytes),
// freed by 0x1406c2670.
struct Node90 {
    RbNode base;                 // +0x00
    Str key;                     // +0x20
    DequeElem78** map;           // +0x40 _M_map
    std::uint64_t map_size;      // +0x48 _M_map_size
    DequeElem78* start_cur;      // +0x50
    DequeElem78* start_first;    // +0x58
    DequeElem78* start_last;     // +0x60
    DequeElem78** start_node;    // +0x68
    DequeElem78* finish_cur;     // +0x70
    DequeElem78* finish_first;   // +0x78
    DequeElem78* finish_last;    // +0x80
    DequeElem78** finish_node;   // +0x88
};
static_assert(offsetof(Node90, key) == 0x20);
static_assert(offsetof(Node90, map) == 0x40);
static_assert(offsetof(Node90, map_size) == 0x48);
static_assert(offsetof(Node90, start_cur) == 0x50);
static_assert(offsetof(Node90, start_last) == 0x60);
static_assert(offsetof(Node90, start_node) == 0x68);
static_assert(offsetof(Node90, finish_cur) == 0x70);
static_assert(offsetof(Node90, finish_first) == 0x78);
static_assert(offsetof(Node90, finish_node) == 0x88);
static_assert(sizeof(Node90) == 0x90);

// 0x18-byte entries of the per-node vector processed by 0x1406c2930.
struct PendingEntry {
    std::uint8_t unknown_00[8];   // +0x00
    std::uint64_t value_08;       // +0x08 third argument of the handlers
    std::uint8_t flag_10;         // +0x10 != 0 -> sub_140645fe0, else sub_1406474b0
    std::uint8_t unknown_11[7];   // +0x11
};
static_assert(offsetof(PendingEntry, value_08) == 0x08);
static_assert(offsetof(PendingEntry, flag_10) == 0x10);
static_assert(sizeof(PendingEntry) == 0x18);

// Node of the tree at model+0x08 walked by 0x1406c2930 (same layout as Node190).
struct PendingNode {
    RbNode base;                      // +0x00
    std::uint8_t unknown_20[0x18];    // +0x20
    std::uint8_t key_38[0x138];       // +0x38 passed as second handler argument
    PendingEntry* pend_begin;         // +0x170
    PendingEntry* pend_end;           // +0x178
};
static_assert(offsetof(PendingNode, key_38) == 0x38);
static_assert(offsetof(PendingNode, pend_begin) == 0x170);
static_assert(offsetof(PendingNode, pend_end) == 0x178);

// Node of the map at model+0x38 (0x48 bytes).
struct Node48 {
    RbNode base;                   // +0x00
    Str str_20;                    // +0x20
    void* value_40;                // +0x40 mapped value
};
static_assert(offsetof(Node48, str_20) == 0x20);
static_assert(sizeof(Node48) == 0x48);

// Node of the map at model+0x68 (0xe0 bytes).
struct NodeE0 {
    RbNode base;                   // +0x00
    std::uint8_t unknown_20[8];    // +0x20
    Str str_28;                    // +0x28
    std::uint8_t unknown_48[0x10]; // +0x48
    Str str_58;                    // +0x58
    Str str_78;                    // +0x78
    std::uint8_t unknown_98[0x48]; // +0x98
};
static_assert(offsetof(NodeE0, str_28) == 0x28);
static_assert(offsetof(NodeE0, str_58) == 0x58);
static_assert(offsetof(NodeE0, str_78) == 0x78);
static_assert(sizeof(NodeE0) == 0xe0);

// Element (0x88 bytes) of the vector inside Node100.
struct Elem88 {
    Str str_00;                    // +0x00
    Str str_20;                    // +0x20
    Str str_40;                    // +0x40
    Str str_60;                    // +0x60
    std::uint8_t unknown_80[8];    // +0x80
};
static_assert(offsetof(Elem88, str_60) == 0x60);
static_assert(sizeof(Elem88) == 0x88);

// Node of the map at model+0x98 (0x100 bytes).
struct Node100 {
    RbNode base;                   // +0x00
    std::uint8_t unknown_20[0x18]; // +0x20
    Str str_38;                    // +0x38
    Str str_58;                    // +0x58
    std::uint8_t unknown_78[8];    // +0x78
    Str str_80;                    // +0x80
    Str str_a0;                    // +0xa0
    Str str_c0;                    // +0xc0
    std::uint8_t unknown_e0[8];    // +0xe0
    Elem88* vec_begin;             // +0xe8
    Elem88* vec_end;               // +0xf0
    Elem88* vec_eos;               // +0xf8
};
static_assert(offsetof(Node100, str_38) == 0x38);
static_assert(offsetof(Node100, str_58) == 0x58);
static_assert(offsetof(Node100, str_80) == 0x80);
static_assert(offsetof(Node100, str_a0) == 0xa0);
static_assert(offsetof(Node100, str_c0) == 0xc0);
static_assert(offsetof(Node100, vec_begin) == 0xe8);
static_assert(offsetof(Node100, vec_eos) == 0xf8);
static_assert(sizeof(Node100) == 0x100);

// Element (0x68 bytes) of the vector inside Owned60.
struct Elem68 {
    Str str_00;                    // +0x00
    Str str_20;                    // +0x20
    Str str_40;                    // +0x40
    std::uint8_t unknown_60[8];    // +0x60
};
static_assert(offsetof(Elem68, str_40) == 0x40);
static_assert(sizeof(Elem68) == 0x68);

// Owned 0x60-byte object at model+0xf0.
struct Owned60 {
    Str str_00;                    // +0x00 (disposed with the original _M_dispose)
    std::uint8_t unknown_20[8];    // +0x20
    Elem68* vec_begin;             // +0x28
    Elem68* vec_end;               // +0x30
    Elem68* vec_eos;               // +0x38
    Fn fn_40;                      // +0x40
};
static_assert(offsetof(Owned60, vec_begin) == 0x28);
static_assert(offsetof(Owned60, vec_eos) == 0x38);
static_assert(offsetof(Owned60, fn_40) == 0x40);
static_assert(sizeof(Owned60) == 0x60);

// std::_Rb_tree header (+0x00 node base, +0x20 node count)
struct RbHeader {
    RbNode node;                   // +0x00 (root = node.parent)
    std::uint64_t count;           // +0x20
};
static_assert(sizeof(RbHeader) == 0x28);

// The "dialog model" reached through *arg0 ("dialog model is not reentrant").
struct DialogModel {
    std::uint8_t unknown_00[8];    // +0x00
    RbHeader pending;              // +0x08 tree of PendingNode (Node190 layout)
    std::uint8_t unknown_30[8];    // +0x30 (map at +0x30 searched by 0x1406c2f30)
    RbHeader map_38;               // +0x38 Node48
    std::uint8_t unknown_60[8];    // +0x60
    RbHeader map_68;               // +0x68 NodeE0
    std::uint8_t unknown_90[8];    // +0x90
    RbHeader map_98;               // +0x98 Node100
    std::uint8_t unknown_c0[8];    // +0xc0
    RbHeader map_c8;               // +0xc8 Node90
    Owned60* owned_f0;             // +0xf0
    void* sink_f8;                 // +0xf8
    std::uint8_t unknown_100[0x30];// +0x100
    std::uint8_t zero_130[16];     // +0x130 cleared by 0x1406c2930
    std::uint8_t busy;             // +0x140 re-entrancy flag
};
static_assert(offsetof(DialogModel, pending) == 0x08);
static_assert(offsetof(DialogModel, map_38) == 0x38);
static_assert(offsetof(DialogModel, map_68) == 0x68);
static_assert(offsetof(DialogModel, map_98) == 0x98);
static_assert(offsetof(DialogModel, map_c8) == 0xc8);
static_assert(offsetof(DialogModel, owned_f0) == 0xf0);
static_assert(offsetof(DialogModel, sink_f8) == 0xf8);
static_assert(offsetof(DialogModel, zero_130) == 0x130);
static_assert(offsetof(DialogModel, busy) == 0x140);

// Map searched by 0x1406c2f30: std::map<std::string, ...> header at +0x08,
// key string at node+0x20, mapped value at node+0x40.
struct StrMap {
    std::uint8_t unknown_00[8];    // +0x00
    RbHeader header;               // +0x08
};
static_assert(offsetof(StrMap, header) == 0x08);

struct StrMapNode {
    RbNode base;                   // +0x00
    const char* key_p;             // +0x20
    std::uint64_t key_n;           // +0x28
    std::uint8_t key_buf[0x10];    // +0x30
    void* value;                   // +0x40
};
static_assert(offsetof(StrMapNode, key_p) == 0x20);
static_assert(offsetof(StrMapNode, key_n) == 0x28);
static_assert(offsetof(StrMapNode, value) == 0x40);

// {data, size} key argument of 0x1406c3030 (string / string_view prefix)
struct KeyView {
    const char* p;   // +0x00
    std::uint64_t n; // +0x08
};
static_assert(offsetof(KeyView, n) == 0x08);

}  // namespace gt::dialogs::b421
