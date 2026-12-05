// batch_397_types.hpp - layouts used by src_pending/gt/testharness/gt-0398.cpp
// (batch index 397, gt-0398, 0x14062f610 .. 0x1406373b0).
//
// Local mirrors of the libstdc++ objects the converted functions touch
// (namespace b397 so they never clash with another batch's helpers).
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::testharness::b397 {

// libstdc++ __cxx11::basic_string<char> (32 bytes).
struct RawStr {
    char* p;             // +0x00
    std::uint64_t len;   // +0x08
    union {
        char buf[16];    // +0x10
        std::uint64_t cap;
    };
};
static_assert(offsetof(RawStr, len) == 0x8);
static_assert(offsetof(RawStr, buf) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

// libstdc++ __cxx11::basic_string<wchar_t> (wchar_t is 16-bit on Windows).
struct RawWStr {
    std::uint16_t* p;    // +0x00
    std::uint64_t len;   // +0x08
    union {
        std::uint16_t buf[8];  // +0x10
        std::uint64_t cap;
    };
};
static_assert(offsetof(RawWStr, len) == 0x8);
static_assert(offsetof(RawWStr, buf) == 0x10);
static_assert(sizeof(RawWStr) == 0x20);

// std::filesystem::__cxx11::path: wstring pathname + _List (unique_ptr<_Impl>).
struct RawPath {
    RawWStr pathname;    // +0x00
    void* cmpts_impl;    // +0x20
};
static_assert(offsetof(RawPath, cmpts_impl) == 0x20);
static_assert(sizeof(RawPath) == 0x28);

// std::_Rb_tree_node_base.
struct RbNode {
    std::int32_t color;     // +0x00
    std::uint32_t unknown_04;
    RbNode* parent;         // +0x08
    RbNode* left;           // +0x10
    RbNode* right;          // +0x18
};
static_assert(offsetof(RbNode, parent) == 0x08);
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(offsetof(RbNode, right) == 0x18);

// std::map impl: empty comparator (+padding), header, node count.
struct RbTree {
    std::uint64_t unknown_00;  // +0x00
    RbNode header;             // +0x08 (color, root, leftmost, rightmost)
    std::uint64_t count;       // +0x28
};
static_assert(offsetof(RbTree, header) == 0x08);
static_assert(offsetof(RbTree, count) == 0x28);

struct Value;

// std::vector<Value>.
struct ValueVec {
    Value* begin;
    Value* end;
    Value* cap;
};
static_assert(sizeof(ValueVec) == 0x18);

// gt::lua::Value (0x38 bytes): std::variant with index byte at +0x30:
// 0 nil, 1 bool, 2 int64, 3 double, 4 std::string, 5 std::vector<Value>,
// 6 std::map<std::string, Value, std::less<>>, 0xff valueless.
// 0x140633600 destroys, 0x140634010 copy-constructs, 0x140633200 moves.
struct Value {
    union {
        std::uint8_t b;
        std::int64_t i64;
        double f64;
        RawStr str;
        ValueVec arr;
        RbTree map;
        std::uint8_t raw[0x30];
    };
    std::int8_t index;  // +0x30
    std::uint8_t unknown_31[7];
};
static_assert(offsetof(Value, index) == 0x30);
static_assert(sizeof(Value) == 0x38);

// Node of std::map<std::string, Value> (operator new(0x78)).
struct StrValueNode {
    RbNode base;          // +0x00
    RawStr key;           // +0x20
    Value value;          // +0x40 (index at +0x70)
};
static_assert(offsetof(StrValueNode, key) == 0x20);
static_assert(offsetof(StrValueNode, value) == 0x40);
static_assert(sizeof(StrValueNode) == 0x78);

// std::pair<const std::string, Value> (initializer_list element, stride 0x58).
struct StrValuePair {
    RawStr key;           // +0x00
    Value value;          // +0x20 (index at +0x50)
};
static_assert(offsetof(StrValuePair, value) == 0x20);
static_assert(sizeof(StrValuePair) == 0x58);

// std::initializer_list<StrValuePair>.
struct StrValuePairList {
    StrValuePair* data;
    std::uint64_t count;
};
static_assert(sizeof(StrValuePairList) == 0x10);

// _Rb_tree insert-position result {first, second}.
struct RbPosPair {
    RbNode* first;
    RbNode* second;
};
static_assert(sizeof(RbPosPair) == 0x10);

// libstdc++ _UninitDestroyGuard<Value*> {first, &cur}; destroyed by the
// original cold helper 0x140b8119e.
struct ValueUninitGuard {
    Value* first;
    Value** cur;
};

// std::function<...> (32 bytes): _Any_data, manager, invoker.
struct RawFunction {
    std::uint8_t functor[16];                       // +0x00
    int (*manager)(void*, const void*, int);        // +0x10
    void* invoker;                                  // +0x18
};
static_assert(offsetof(RawFunction, manager) == 0x10);
static_assert(sizeof(RawFunction) == 0x20);

// Three std::function objects (0x60 bytes); the PrepareNativeCraftingFixture
// lambdas capture three of these (heap functor of 0x120 bytes).
struct FunctionTriple {
    RawFunction fn[3];
};
static_assert(sizeof(FunctionTriple) == 0x60);

struct FixtureLambdaCapture {
    FunctionTriple part[3];
};
static_assert(sizeof(FixtureLambdaCapture) == 0x120);

// 0x58-byte element: two strings + a vector of trivially copyable data.
struct Rec58 {
    RawStr a;             // +0x00
    RawStr b;             // +0x20
    std::uint8_t* vbegin; // +0x40
    std::uint8_t* vend;   // +0x48
    std::uint8_t* vcap;   // +0x50
};
static_assert(sizeof(Rec58) == 0x58);

// 0x60-byte element: three strings.
struct Rec60 {
    RawStr a;             // +0x00
    RawStr b;             // +0x20
    RawStr c;             // +0x40
};
static_assert(sizeof(Rec60) == 0x60);

// 0x40-byte element: two strings.
struct Rec40 {
    RawStr a;             // +0x00
    RawStr b;             // +0x20
};
static_assert(sizeof(Rec40) == 0x40);

// 0x158-byte record (vector element destroyed by 0x1406303a0).
struct Rec158 {
    RawStr s_00;             // +0x00
    RawStr s_20;             // +0x20
    std::uint8_t unknown_40[8];
    RawStr s_48;             // +0x48
    RawStr* v68_begin;       // +0x68
    RawStr* v68_end;         // +0x70
    RawStr* v68_cap;         // +0x78
    Rec40* v80_begin;        // +0x80
    Rec40* v80_end;          // +0x88
    Rec40* v80_cap;          // +0x90
    RawStr s_98;             // +0x98
    Rec40* vb8_begin;        // +0xb8
    Rec40* vb8_end;          // +0xc0
    Rec40* vb8_cap;          // +0xc8
    Rec40* vd0_begin;        // +0xd0
    Rec40* vd0_end;          // +0xd8
    Rec40* vd0_cap;          // +0xe0
    RawStr s_e8;             // +0xe8
    RawStr s_108;            // +0x108
    Rec60* v128_begin;       // +0x128
    Rec60* v128_end;         // +0x130
    Rec60* v128_cap;         // +0x138
    Rec58* v140_begin;       // +0x140
    Rec58* v140_end;         // +0x148
    Rec58* v140_cap;         // +0x150
};
static_assert(offsetof(Rec158, s_48) == 0x48);
static_assert(offsetof(Rec158, v68_begin) == 0x68);
static_assert(offsetof(Rec158, v80_begin) == 0x80);
static_assert(offsetof(Rec158, s_98) == 0x98);
static_assert(offsetof(Rec158, vb8_begin) == 0xb8);
static_assert(offsetof(Rec158, vd0_begin) == 0xd0);
static_assert(offsetof(Rec158, s_e8) == 0xe8);
static_assert(offsetof(Rec158, s_108) == 0x108);
static_assert(offsetof(Rec158, v128_begin) == 0x128);
static_assert(offsetof(Rec158, v140_begin) == 0x140);
static_assert(sizeof(Rec158) == 0x158);

struct Rec158Vec {
    Rec158* begin;
    Rec158* end;
    Rec158* cap;
};

// Native dailycase context (reached through a pointer): call state, call
// count and a vector of 0x40-byte {name, detail} string pairs.
struct DailycaseCtx {
    std::uint8_t unknown_000[0x5f8];
    std::int32_t state_5f8;          // +0x5f8
    std::uint8_t unknown_5fc[0x7d0 - 0x5fc];
    std::uint64_t calls_7d0;         // +0x7d0
    Rec40* frames_begin;             // +0x7d8
    Rec40* frames_end;               // +0x7e0
};
static_assert(offsetof(DailycaseCtx, state_5f8) == 0x5f8);
static_assert(offsetof(DailycaseCtx, calls_7d0) == 0x7d0);
static_assert(offsetof(DailycaseCtx, frames_begin) == 0x7d8);
static_assert(offsetof(DailycaseCtx, frames_end) == 0x7e0);

// 64-byte block copied by value into the 0x140933d40 constructor call.
struct Block64 {
    std::uint8_t b[64];
};

}  // namespace gt::testharness::b397
