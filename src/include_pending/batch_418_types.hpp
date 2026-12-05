// Batch gt-0419 (index 418): layouts used by src_pending/gt/dialogs/gt-0419.cpp.
// Offsets observed in the disassembly of 0x1406ab6d0..0x1406b4425.
// std::string follows the GCC 16 __cxx11 libstdc++ ABI.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::dialogs::b418 {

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

// _Rb_tree_node_base
struct RbNode {
    std::uint32_t color;          // +0x00
    std::uint8_t unknown_04[4];   // +0x04
    RbNode* parent;               // +0x08
    RbNode* left;                 // +0x10
    RbNode* right;                // +0x18
};
static_assert(sizeof(RbNode) == 0x20);

// Particle model reached through *arg0 ("particle model is not reentrant").
// Map header at +0x08 (root +0x10, leftmost +0x18, rightmost +0x20, size +0x28);
// element payload at node+0x28.
struct ParticleModel {
    std::uint8_t unknown_00[8];   // +0x00
    RbNode header;                // +0x08
    std::uint64_t count;          // +0x28
    void** source;                // +0x30 shared_ptr element (params block at **source + 0x18)
    void* source_ctrl;            // +0x38 shared_ptr control block
    std::uint64_t clock_state;    // +0x40 (1 = clock initialised)
    std::uint64_t last_clock;     // +0x48
    std::uint8_t unknown_50[0x38];// +0x50
    std::uint64_t overrun_count;  // +0x88 steps with delta > 100
    std::uint8_t busy;            // +0x90 re-entrancy flag
};
static_assert(offsetof(ParticleModel, header) == 0x08);
static_assert(offsetof(ParticleModel, count) == 0x28);
static_assert(offsetof(ParticleModel, source) == 0x30);
static_assert(offsetof(ParticleModel, source_ctrl) == 0x38);
static_assert(offsetof(ParticleModel, clock_state) == 0x40);
static_assert(offsetof(ParticleModel, last_clock) == 0x48);
static_assert(offsetof(ParticleModel, overrun_count) == 0x88);
static_assert(offsetof(ParticleModel, busy) == 0x90);

// 0x58-byte parameter block copied from (*source)+0x18 by 0x1406ab6d0.
struct ParticleStepParams {
    std::uint8_t bytes[0x38];     // +0x00
    double value_38;              // +0x38 (1.0 when there is no source)
    std::uint8_t bytes_40[0x18];  // +0x40
};
static_assert(sizeof(ParticleStepParams) == 0x58);
static_assert(offsetof(ParticleStepParams, value_38) == 0x38);

// Dialog opening/closing animation options validated by 0x1406abce0.
struct DialogAnimOptions {
    std::uint8_t has_opening;     // +0x00
    std::uint8_t has_closing;     // +0x01
    std::uint8_t unknown_02[6];   // +0x02
    Str opening_mode;             // +0x08
    Str closing_mode;             // +0x28
    std::int32_t opening_ms;      // +0x48
    std::int32_t closing_ms;      // +0x4c
};
static_assert(offsetof(DialogAnimOptions, opening_mode) == 0x08);
static_assert(offsetof(DialogAnimOptions, closing_mode) == 0x28);
static_assert(offsetof(DialogAnimOptions, opening_ms) == 0x48);
static_assert(offsetof(DialogAnimOptions, closing_ms) == 0x4c);

// Heap-stored functor of the MakeClientLuaSceneBindings lambdas (0x30 bytes):
// {shared_ptr<gt::ClientLuaScene>, std::string}.
struct SceneLambdaCapture {
    void* object;                 // +0x00
    void* ctrl;                   // +0x08
    Str name;                     // +0x10
};
static_assert(sizeof(SceneLambdaCapture) == 0x30);
static_assert(offsetof(SceneLambdaCapture, name) == 0x10);

// Timer element sampled by 0x1406b1a80 ("progress" / "countdown").
struct DialogTimer {
    Str kind;                     // +0x00
    std::uint8_t unknown_20[0x130];
    std::uint32_t remaining_ms;   // +0x150
    std::int32_t total_ms;        // +0x154
    std::uint32_t value_158;      // +0x158 (must be 0)
    std::uint32_t value_15c;      // +0x15c (must be 0)
};
static_assert(offsetof(DialogTimer, remaining_ms) == 0x150);
static_assert(offsetof(DialogTimer, total_ms) == 0x154);
static_assert(offsetof(DialogTimer, value_158) == 0x158);
static_assert(offsetof(DialogTimer, value_15c) == 0x15c);

// Result of 0x1406b1a80.
struct DialogTimerSample {
    std::uint32_t remaining;      // +0x00
    std::uint8_t unknown_04[4];   // +0x04
    double progress;              // +0x08
};
static_assert(offsetof(DialogTimerSample, progress) == 0x08);

// Row element laid out by 0x1406b1ca0 / 0x1406b1f10.
struct DialogRowElement {
    Str kind;                     // +0x00 ("image" / "image_button")
    std::uint8_t unknown_20[0x68];
    double rel_x;                 // +0x88
    double rel_y;                 // +0x90
    double rel_w;                 // +0x98
    double rel_h;                 // +0xa0
    std::uint8_t unknown_a8[0x88];
    Str fit;                      // +0x130 ("contain")
};
static_assert(offsetof(DialogRowElement, rel_x) == 0x88);
static_assert(offsetof(DialogRowElement, rel_y) == 0x90);
static_assert(offsetof(DialogRowElement, rel_w) == 0x98);
static_assert(offsetof(DialogRowElement, rel_h) == 0xa0);
static_assert(offsetof(DialogRowElement, fit) == 0x130);

struct DialogRect {
    double x;   // +0x00
    double y;   // +0x08
    double w;   // +0x10
    double h;   // +0x18
};
static_assert(sizeof(DialogRect) == 0x20);

// std::vector<std::string> (0x18 bytes)
struct StrVector {
    Str* begin;
    Str* end;
    Str* cap;
};
static_assert(sizeof(StrVector) == 0x18);

// Element of the 24-byte vector at +0x148 of the object checked by 0x1406b3a80.
struct DialogBindEntry {
    std::uint8_t unknown_00[8];   // +0x00
    std::uint64_t value_08;       // +0x08
    std::uint8_t flag_10;         // +0x10
    std::uint8_t unknown_11[7];
};
static_assert(sizeof(DialogBindEntry) == 0x18);

// Dialog model ("dialog model is not reentrant"): map header at +0x68
// (root +0x70), size +0x88, clock +0x130, busy flag +0x140.
struct DialogModel {
    std::uint8_t unknown_00[0x68];
    RbNode header;                // +0x68
    std::uint64_t count;          // +0x88
    std::uint8_t unknown_90[0xa0];
    std::uint64_t clock;          // +0x130
    std::uint8_t unknown_138[8];
    std::uint8_t busy;            // +0x140
};
static_assert(offsetof(DialogModel, header) == 0x68);
static_assert(offsetof(DialogModel, count) == 0x88);
static_assert(offsetof(DialogModel, clock) == 0x130);
static_assert(offsetof(DialogModel, busy) == 0x140);

// Map node of DialogModel (0xe0 bytes, operator delete(p, 0xe0)).
struct DialogNode {
    RbNode base;                  // +0x00
    std::uint64_t key;            // +0x20
    Str package;                  // +0x28
    std::uint8_t unknown_48[0x10];
    Str str_58;                   // +0x58
    Str str_78;                   // +0x78
    std::uint8_t unknown_98[0x48];
};
static_assert(sizeof(DialogNode) == 0xe0);
static_assert(offsetof(DialogNode, key) == 0x20);
static_assert(offsetof(DialogNode, package) == 0x28);
static_assert(offsetof(DialogNode, str_58) == 0x58);
static_assert(offsetof(DialogNode, str_78) == 0x78);

}  // namespace gt::dialogs::b418
