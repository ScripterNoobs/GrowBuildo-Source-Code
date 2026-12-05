// Batch gt-0425 (index 424): layouts used by
//   src_pending/gt/dialogs/gt-0425.cpp  (gt::lua::MakeClientLuaDialogBindings and its lambdas)
//   src_pending/gt/world/gt-0425.cpp    (native tile world: std::map<u64, TileRecord>)
// Offsets observed in the disassembly of 0x1406d6ee0..0x1406da275.
// Pending: to be merged into the owning include/gt/types_<subsystem>.hpp by the coordinator.
// std::string / std::function follow the GCC 16 libstdc++ ABI.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::b424 {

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

// std::vector<std::string>
struct StrVector {
    Str* begin;   // +0x00
    Str* end;     // +0x08
    Str* cap;     // +0x10
};
static_assert(sizeof(StrVector) == 0x18);

// std::function<...> (0x20 bytes): _Any_data, _M_manager, _M_invoker.
using FnManager = bool (*)(void* dest, const void* src, int op);
struct StdFunction {
    void* functor[2];      // +0x00 _Any_data
    FnManager manager;     // +0x10
    void* invoker;         // +0x18
};
static_assert(sizeof(StdFunction) == 0x20);
static_assert(offsetof(StdFunction, manager) == 0x10);
static_assert(offsetof(StdFunction, invoker) == 0x18);

// _Rb_tree_node_base
struct RbNode {
    std::uint32_t color;          // +0x00
    std::uint8_t unknown_04[4];   // +0x04
    RbNode* parent;               // +0x08
    RbNode* left;                 // +0x10
    RbNode* right;                // +0x18
};
static_assert(sizeof(RbNode) == 0x20);

// ---------------------------------------------------------------------------
// gt::lua::MakeClientLuaDialogBindings(std::shared_ptr<gt::ClientLuaDialog>, std::string)

// Heap functor of the three binding lambdas (0x30 bytes): {shared_ptr<ClientLuaDialog>, std::string}.
struct DialogLambdaCapture {
    void* object;                 // +0x00 gt::ClientLuaDialog*
    void* ctrl;                   // +0x08 _Sp_counted_base*
    Str package;                  // +0x10
};
static_assert(sizeof(DialogLambdaCapture) == 0x30);
static_assert(offsetof(DialogLambdaCapture, package) == 0x10);

// Return value of 0x1406d6ff0: three std::function objects (0x60 bytes).
struct DialogBindings {
    StdFunction call;             // +0x00 lambda(std::string_view, unsigned long long, gt::lua::Value const&)
    StdFunction on_close;         // +0x20 lambda(unsigned long long)
    StdFunction on_void;          // +0x40 lambda(void)
};
static_assert(sizeof(DialogBindings) == 0x60);
static_assert(offsetof(DialogBindings, on_close) == 0x20);
static_assert(offsetof(DialogBindings, on_void) == 0x40);

// Heap functor built by 0x1406d6f20 (0x38 bytes, operator new(0x38)): the
// component-parser lambda invoked through 0x1406d88a0 -> 0x1406d7de0.
struct ComponentParserCapture {
    void* object;                 // +0x00 dialog object (null -> parser rejects)
    void* ctrl;                   // +0x08 _Sp_counted_base*
    StrVector* errors;            // +0x10 "Lua dialog component rejected: ..." sink (<= 8 entries)
    std::uint64_t rows;           // +0x18 accepted custom rows (budget 0x20)
    std::uint64_t primitives;     // +0x20 accepted primitives (budget 0x100)
    std::uint64_t content;        // +0x28 accepted content bytes (budget 0x1000)
    std::uint8_t live_seen;       // +0x30 set_dialog_live consumed
    std::uint8_t transition_seen; // +0x31 set_dialog_transition consumed
    std::uint8_t unknown_32[6];   // +0x32
};
static_assert(sizeof(ComponentParserCapture) == 0x38);
static_assert(offsetof(ComponentParserCapture, errors) == 0x10);
static_assert(offsetof(ComponentParserCapture, rows) == 0x18);
static_assert(offsetof(ComponentParserCapture, primitives) == 0x20);
static_assert(offsetof(ComponentParserCapture, content) == 0x28);
static_assert(offsetof(ComponentParserCapture, live_seen) == 0x30);
static_assert(offsetof(ComponentParserCapture, transition_seen) == 0x31);

// Parsed command handed to the component parser: name + string arguments.
struct DialogCommand {
    Str name;                     // +0x00 ("set_dialog_live", "set_dialog_transition", ...)
    StrVector args;               // +0x20
};
static_assert(offsetof(DialogCommand, args) == 0x20);

// std::vector<int>
struct IntVector {
    std::int32_t* begin;
    std::int32_t* end;
    std::int32_t* cap;
};
static_assert(sizeof(IntVector) == 0x18);

// Component appended through 0x1406c8ec0, destroyed by 0x140290fc0 (0x58 bytes).
struct DialogComponent {
    Str type;                     // +0x00 "LuaComponent" / "LuaLive" / "LuaTransition"
    StrVector strings;            // +0x20
    IntVector ints;               // +0x38
    std::uint64_t value_50;       // +0x50
};
static_assert(sizeof(DialogComponent) == 0x58);
static_assert(offsetof(DialogComponent, strings) == 0x20);
static_assert(offsetof(DialogComponent, ints) == 0x38);
static_assert(offsetof(DialogComponent, value_50) == 0x50);

// Generic vector header (begin/end/cap) for element strides not modelled here.
struct RawVector {
    char* begin;
    char* end;
    char* cap;
};
static_assert(sizeof(RawVector) == 0x18);

// Component spec filled by 0x1406c3030; destroyed by 0x14029aed0 (0x148 bytes on stack).
struct ComponentSpec {
    std::uint64_t value_00;       // +0x00 copied into DialogComponent::value_50
    std::uint64_t value_08;       // +0x08
    Str str_10;                   // +0x10
    Str str_30;                   // +0x30
    std::uint64_t value_50;       // +0x50 (init 32.0 bits)
    RawVector rows;               // +0x58 elements of 0x220 bytes (sizes at +0x28 and +0x110)
    std::uint16_t value_70;       // +0x70
    std::uint8_t init_72[2];      // +0x72
    std::uint8_t init_74[16];     // +0x74 (init from 0x140c9c5d0)
    std::uint8_t unknown_84[4];   // +0x84
    double pair_88[2];            // +0x88 (init 3.0, 30.0)
    std::uint8_t flag_98;         // +0x98 (init 1)
    std::uint8_t unknown_99[7];   // +0x99
    std::uint64_t value_a0;       // +0xa0
    std::uint16_t value_a8;       // +0xa8
    std::uint8_t unknown_aa[6];   // +0xaa
    Str effect_b0;                // +0xb0 "bounce"
    Str easing_d0;                // +0xd0 "ease_in"
    std::uint64_t durations_f0;   // +0xf0 (1000, 500)
    std::uint64_t value_f8;       // +0xf8
    std::uint8_t flag_100;        // +0x100
    std::uint8_t unknown_101[7];  // +0x101
    std::uint64_t value_108[2];   // +0x108
    double pair_118[2];           // +0x118 (1.0, 1.0)
    double value_128;             // +0x128 (1.0)
    RawVector prims;              // +0x130 elements of 0x220 bytes (size at +0x28)
};
static_assert(offsetof(ComponentSpec, str_10) == 0x10);
static_assert(offsetof(ComponentSpec, str_30) == 0x30);
static_assert(offsetof(ComponentSpec, value_50) == 0x50);
static_assert(offsetof(ComponentSpec, rows) == 0x58);
static_assert(offsetof(ComponentSpec, value_70) == 0x70);
static_assert(offsetof(ComponentSpec, init_74) == 0x74);
static_assert(offsetof(ComponentSpec, pair_88) == 0x88);
static_assert(offsetof(ComponentSpec, flag_98) == 0x98);
static_assert(offsetof(ComponentSpec, value_a0) == 0xa0);
static_assert(offsetof(ComponentSpec, value_a8) == 0xa8);
static_assert(offsetof(ComponentSpec, effect_b0) == 0xb0);
static_assert(offsetof(ComponentSpec, easing_d0) == 0xd0);
static_assert(offsetof(ComponentSpec, durations_f0) == 0xf0);
static_assert(offsetof(ComponentSpec, flag_100) == 0x100);
static_assert(offsetof(ComponentSpec, value_108) == 0x108);
static_assert(offsetof(ComponentSpec, pair_118) == 0x118);
static_assert(offsetof(ComponentSpec, value_128) == 0x128);
static_assert(offsetof(ComponentSpec, prims) == 0x130);
static_assert(sizeof(ComponentSpec) == 0x148);

// ---------------------------------------------------------------------------
// Native tile world: std::map<std::uint64_t, TileRecord> + two std::function resolvers.

// Mutable tile description (node+0x68, 0xa8 bytes).
struct TileSpec {
    std::uint32_t x;              // +0x00
    std::uint32_t y;              // +0x04
    std::uint8_t flag_08;         // +0x08
    std::uint8_t flag_09;         // +0x09
    std::uint8_t flag_0a;         // +0x0a
    std::uint8_t flag_0b;         // +0x0b
    std::uint8_t flag_0c;         // +0x0c
    std::uint8_t unknown_0d[3];   // +0x0d
    std::uint64_t parent;         // +0x10 key of the parent record (0 = none)
    std::uint32_t item;           // +0x18
    std::uint32_t tile_id;        // +0x1c (0 = any)
    std::uint32_t value_20;       // +0x20
    std::uint32_t value_24;       // +0x24
    std::uint32_t value_28;       // +0x28
    std::uint8_t unknown_2c[4];   // +0x2c
    double value_30;              // +0x30
    double value_38;              // +0x38
    double value_40;              // +0x40
    double value_48;              // +0x48
    double pos_x;                 // +0x50
    double pos_y;                 // +0x58
    double size_x;                // +0x60
    double size_y;                // +0x68
    double value_70;              // +0x70
    double value_78;              // +0x78
    std::uint32_t duration;       // +0x80 platform motion duration
    std::uint8_t unknown_84[4];   // +0x84
    Str collider;                 // +0x88
};
static_assert(offsetof(TileSpec, parent) == 0x10);
static_assert(offsetof(TileSpec, item) == 0x18);
static_assert(offsetof(TileSpec, tile_id) == 0x1c);
static_assert(offsetof(TileSpec, value_28) == 0x28);
static_assert(offsetof(TileSpec, value_30) == 0x30);
static_assert(offsetof(TileSpec, pos_x) == 0x50);
static_assert(offsetof(TileSpec, size_x) == 0x60);
static_assert(offsetof(TileSpec, value_78) == 0x78);
static_assert(offsetof(TileSpec, duration) == 0x80);
static_assert(offsetof(TileSpec, collider) == 0x88);
static_assert(sizeof(TileSpec) == 0xa8);

// Map value (node+0x28, 0x128 bytes). 0x1406d98c0 copies its first 0xf8 bytes.
struct TileRecord {
    std::uint64_t value_00;       // +0x00 (node +0x28)
    std::uint64_t owner;          // +0x08 (node +0x30)
    std::uint64_t generation;     // +0x10 (node +0x38)
    Str name;                     // +0x18 (node +0x40)
    std::int32_t kind;            // +0x38 (node +0x60) 1 = platform, 2 = no source check
    std::uint8_t unknown_3c[4];   // +0x3c
    TileSpec spec;                // +0x40 (node +0x68)
    double prev[2];               // +0xe8 (node +0x110)
    std::uint32_t source_tile;    // +0xf8 (node +0x120)
    std::uint8_t unknown_fc[4];   // +0xfc
    double from[2];               // +0x100 (node +0x128)
    double to[2];                 // +0x110 (node +0x138)
    std::uint64_t start;          // +0x120 (node +0x148)
};
static_assert(offsetof(TileRecord, owner) == 0x08);
static_assert(offsetof(TileRecord, generation) == 0x10);
static_assert(offsetof(TileRecord, name) == 0x18);
static_assert(offsetof(TileRecord, kind) == 0x38);
static_assert(offsetof(TileRecord, spec) == 0x40);
static_assert(offsetof(TileRecord, prev) == 0xe8);
static_assert(offsetof(TileRecord, source_tile) == 0xf8);
static_assert(offsetof(TileRecord, from) == 0x100);
static_assert(offsetof(TileRecord, to) == 0x110);
static_assert(offsetof(TileRecord, start) == 0x120);
static_assert(sizeof(TileRecord) == 0x128);

struct TileNode {
    RbNode rb;                    // +0x00
    std::uint64_t key;            // +0x20
    TileRecord value;             // +0x28
};
static_assert(offsetof(TileNode, key) == 0x20);
static_assert(offsetof(TileNode, value) == 0x28);
static_assert(sizeof(TileNode) == 0x150);  // operator delete(node, 0x150)

// 12-byte result of the native source resolver (hidden-pointer return of 0x1406d88d0).
struct TileSourceResult {
    std::uint32_t tile_id;        // +0x00
    std::uint32_t width;          // +0x04
    std::uint32_t height;         // +0x08
};
static_assert(sizeof(TileSourceResult) == 0x0c);

struct TileWorld {
    std::uint8_t unknown_00[8];   // +0x00
    RbNode header;                // +0x08 (root +0x10, leftmost +0x18, rightmost +0x20)
    std::uint64_t count;          // +0x28
    StdFunction source_resolver;  // +0x30 bool(u32 x, u32 y, bool flag, TileSourceResult&)
    StdFunction item_exists;      // +0x50 bool(u32 item)
    std::uint8_t unknown_70[8];   // +0x70
    std::uint64_t generation;     // +0x78
    std::uint64_t clock;          // +0x80
};
static_assert(offsetof(TileWorld, header) == 0x08);
static_assert(offsetof(TileWorld, count) == 0x28);
static_assert(offsetof(TileWorld, source_resolver) == 0x30);
static_assert(offsetof(TileWorld, item_exists) == 0x50);
static_assert(offsetof(TileWorld, generation) == 0x78);
static_assert(offsetof(TileWorld, clock) == 0x80);

}  // namespace gt::b424
