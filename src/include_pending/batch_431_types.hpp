// Batch 431 (gt-0432) pending types: native font-model fixture (weak_ptr
// subscriber vector + two string-keyed maps), the function-local static
// std::set<std::string> of Lua capability names, and the Lua package record
// torn down by the retirement helpers at 0x1406feb70 / 0x1406ff040.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::b431 {

using gt::enet::RawString;

// libstdc++ _Sp_counted_base (vptr, use count, weak count).
struct SpCounted {
    void** vtbl;          // +0x00 (+0x10 _M_dispose, +0x18 _M_destroy)
    std::int32_t use;     // +0x08
    std::int32_t weak;    // +0x0c
};
static_assert(offsetof(SpCounted, use) == 0x08);
static_assert(offsetof(SpCounted, weak) == 0x0c);

// std::weak_ptr<T> / std::shared_ptr<T> object layout.
struct WeakRef {
    void* px;             // +0x00
    SpCounted* pi;        // +0x08
};
static_assert(sizeof(WeakRef) == 0x10);

// std::_Rb_tree_node_base
struct RbNode {
    std::int32_t color;       // +0x00
    std::uint8_t unknown_04[4];
    RbNode* parent;           // +0x08
    RbNode* left;             // +0x10
    RbNode* right;            // +0x18
};
static_assert(offsetof(RbNode, parent) == 0x08);
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(offsetof(RbNode, right) == 0x18);
static_assert(sizeof(RbNode) == 0x20);

// std::_Rb_tree_header (header node + node count)
struct RbHeader {
    RbNode node;              // +0x00 (parent = root, left = leftmost, right = rightmost)
    std::uint64_t count;      // +0x20
};
static_assert(offsetof(RbHeader, count) == 0x20);
static_assert(sizeof(RbHeader) == 0x28);

// Node of the two font-model maps (allocated as 0x60 bytes).
struct FontMapNode {
    RbNode base;              // +0x00
    std::uint64_t key_20;     // +0x20
    RawString key;            // +0x28
    std::uint8_t unknown_48[8];
    void* value_px;           // +0x50 shared_ptr<...>
    SpCounted* value_pi;      // +0x58
};
static_assert(offsetof(FontMapNode, key) == 0x28);
static_assert(offsetof(FontMapNode, value_pi) == 0x58);
static_assert(sizeof(FontMapNode) == 0x60);

// Native font model (the object guarded by "font model is not reentrant").
struct FontModel {
    std::uint8_t unknown_00[0x78];
    RbHeader map_78;          // +0x78
    std::uint8_t unknown_a0[8];
    RbHeader map_a8;          // +0xa8
    WeakRef* subs_begin;      // +0xd0 std::vector<std::weak_ptr<...>>
    WeakRef* subs_end;        // +0xd8
    WeakRef* subs_cap;        // +0xe0
    std::uint8_t unknown_e8[8];
    std::uint64_t generation; // +0xf0 saturating at ~0
    std::uint8_t busy;        // +0xf8 reentrancy flag
};
static_assert(offsetof(FontModel, map_78) == 0x78);
static_assert(offsetof(FontModel, map_a8) == 0xa8);
static_assert(offsetof(FontModel, subs_begin) == 0xd0);
static_assert(offsetof(FontModel, subs_end) == 0xd8);
static_assert(offsetof(FontModel, generation) == 0xf0);
static_assert(offsetof(FontModel, busy) == 0xf8);

// Closure passed to 0x1406fe2c0: { FontModel** model_ref; ?; std::string key }.
struct FontModelClosure {
    FontModel** model_ref;    // +0x00
    std::uint8_t unknown_08[8];
    const char* key_p;        // +0x10
    std::uint64_t key_n;      // +0x18
};
static_assert(offsetof(FontModelClosure, key_p) == 0x10);
static_assert(offsetof(FontModelClosure, key_n) == 0x18);

// Node of the static std::set<std::string> (allocated as 0x40 bytes).
struct StrSetNode {
    RbNode base;              // +0x00
    RawString value;          // +0x20
};
static_assert(offsetof(StrSetNode, value) == 0x20);
static_assert(sizeof(StrSetNode) == 0x40);

// std::set<std::string> object (empty comparator + header).
struct StrSet {
    std::uint8_t cmp[8];      // +0x00
    RbHeader hdr;             // +0x08
};
static_assert(offsetof(StrSet, hdr) == 0x08);

// pair<_Base_ptr,_Base_ptr> returned by 0x14016dbe0.
struct InsertPos {
    RbNode* x;
    RbNode* p;
};

// {size, data} view passed to the std::function callbacks.
struct NameView {
    std::uint64_t n;
    const char* p;
};

// Four-string error record pushed into the vector at owner+0x210.
struct ErrorRecord {
    RawString s[4];           // name, source, "cleanup", message
};
static_assert(sizeof(ErrorRecord) == 0x80);

// std::function<...> raw layout.
struct StdFunctionRaw {
    std::uint8_t storage[16]; // +0x00
    void* manager;            // +0x10
    void* invoker;            // +0x18
};
static_assert(offsetof(StdFunctionRaw, manager) == 0x10);
static_assert(offsetof(StdFunctionRaw, invoker) == 0x18);

// Owner of the retirement callbacks (rcx of 0x1406feb70 / 0x1406ff040).
struct RetireOwner {
    std::uint8_t unknown_00[0xd0];
    StdFunctionRaw on_release_d0;   // +0xd0 (0x1406feb70)
    StdFunctionRaw on_retire_f0;    // +0xf0 (0x1406ff040)
    std::uint8_t unknown_110[0x100];
    std::uint8_t errors_210[0x18];  // +0x210 std::vector<ErrorRecord>
};
static_assert(offsetof(RetireOwner, on_release_d0) == 0xd0);
static_assert(offsetof(RetireOwner, on_retire_f0) == 0xf0);
static_assert(offsetof(RetireOwner, errors_210) == 0x210);

// Holder at package+0x1c0: std::map<?, std::unique_ptr<std::unique_ptr<PkgEntry>>>.
struct PkgHolder {
    std::uint8_t unknown_00[8];
    RbHeader hdr;             // +0x08
    std::uint64_t value_30;   // +0x30 (zeroed together with count)
};
static_assert(offsetof(PkgHolder, hdr) == 0x08);
static_assert(offsetof(PkgHolder, value_30) == 0x30);

// Value object of PkgHolder (allocated as 0xe8 bytes).
struct PkgEntry {
    std::uint8_t unknown_00[0x20];
    RawString s_20;           // +0x20
    RawString s_40;           // +0x40
    std::uint8_t unknown_60[0x18];
    std::uint8_t flag_78;     // +0x78
    std::uint8_t unknown_79[0xf];
    RbHeader tree_88;         // +0x88 (nodes 0x130 bytes)
    std::uint8_t unknown_b0[8];
    RbHeader tree_b8;         // +0xb8
    std::uint16_t state_e0;   // +0xe0
    std::uint8_t unknown_e2[6];
};
static_assert(offsetof(PkgEntry, s_20) == 0x20);
static_assert(offsetof(PkgEntry, s_40) == 0x40);
static_assert(offsetof(PkgEntry, flag_78) == 0x78);
static_assert(offsetof(PkgEntry, tree_88) == 0x88);
static_assert(offsetof(PkgEntry, tree_b8) == 0xb8);
static_assert(offsetof(PkgEntry, state_e0) == 0xe0);
static_assert(sizeof(PkgEntry) == 0xe8);

// Lua package record (rdx of 0x1406feb70 / 0x1406ff040).
struct LuaPackage {
    RawString name;               // +0x000
    RawString source;             // +0x020
    std::uint8_t unknown_40[0xa8];
    void** host_e8;               // +0x0e8 (*host_e8)+0x5f8 == 1 checked
    std::uint8_t unknown_f0[2];
    std::uint8_t retired_f2;      // +0x0f2
    std::uint8_t unknown_f3[5];
    std::uint64_t handle_f8;      // +0x0f8
    std::uint64_t value_100;      // +0x100
    RawString opt_108;            // +0x108 std::optional<std::string>
    std::uint8_t opt_108_set;     // +0x128
    std::uint8_t unknown_129[7];
    std::uint64_t value_130;      // +0x130
    RawString opt_138;            // +0x138 std::optional<std::string>
    std::uint8_t opt_138_set;     // +0x158
    std::uint8_t unknown_159[0x17];
    void* dq_start[4];            // +0x170 std::deque _M_start (cur, first, last, node)
    void* dq_finish[4];           // +0x190 _M_finish
    std::uint8_t unknown_1b0[0x10];
    PkgHolder* holder_1c0;        // +0x1c0
};
static_assert(offsetof(LuaPackage, source) == 0x20);
static_assert(offsetof(LuaPackage, host_e8) == 0xe8);
static_assert(offsetof(LuaPackage, retired_f2) == 0xf2);
static_assert(offsetof(LuaPackage, handle_f8) == 0xf8);
static_assert(offsetof(LuaPackage, value_100) == 0x100);
static_assert(offsetof(LuaPackage, opt_108) == 0x108);
static_assert(offsetof(LuaPackage, opt_108_set) == 0x128);
static_assert(offsetof(LuaPackage, value_130) == 0x130);
static_assert(offsetof(LuaPackage, opt_138) == 0x138);
static_assert(offsetof(LuaPackage, opt_138_set) == 0x158);
static_assert(offsetof(LuaPackage, dq_start) == 0x170);
static_assert(offsetof(LuaPackage, dq_finish) == 0x190);
static_assert(offsetof(LuaPackage, holder_1c0) == 0x1c0);

}  // namespace gt::b431
