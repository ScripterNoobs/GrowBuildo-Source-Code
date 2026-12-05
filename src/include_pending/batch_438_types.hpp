// Batch gt-0439 (index 438) layouts, observed in the disassembly of
// 0x14072c8e0..0x140734754.  Pending: to be merged into the owning
// include/gt/types_<subsystem>.hpp by the coordinator.
// std::string / std::function follow the GCC 16 libstdc++ ABI.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::b438 {

// std::string (__cxx11)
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

// std::function<...>
using FnManager = bool (*)(void* dest, const void* src, int op);
struct StdFunction {
    void* functor[2];      // +0x00 _Any_data
    FnManager manager;     // +0x10
    void* invoker;         // +0x18
};
static_assert(sizeof(StdFunction) == 0x20);
static_assert(offsetof(StdFunction, manager) == 0x10);
static_assert(offsetof(StdFunction, invoker) == 0x18);

// Result of gt::lua::MakeClientLua{Store,Avatar,Costume}Bindings: three
// std::function objects (destroyed by 0x140632440 on unwind).
struct LuaBindings {
    StdFunction call;      // +0x00 lambda(std::string_view, unsigned long long, gt::lua::Value const&)
    StdFunction on_id;     // +0x20 lambda(unsigned long long)
    StdFunction on_void;   // +0x40 lambda(void)
};
static_assert(sizeof(LuaBindings) == 0x60);
static_assert(offsetof(LuaBindings, on_id) == 0x20);
static_assert(offsetof(LuaBindings, on_void) == 0x40);

// Heap functor of those lambdas (operator new(0x30)): {shared_ptr<T>, std::string package}.
struct BindingCapture {
    void* object;          // +0x00
    void* ctrl;            // +0x08 _Sp_counted_base*
    Str package;           // +0x10
};
static_assert(sizeof(BindingCapture) == 0x30);
static_assert(offsetof(BindingCapture, package) == 0x10);

// gt::lua::Value: payload at +0x00 (bool / int64 / double / {data,len}), tag at +0x30
// (1 bool, 2 integer, 3 number, 4 string).
struct LuaValue {
    union {
        std::uint8_t b;            // +0x00
        std::int64_t i;            // +0x00
        double d;                  // +0x00
        const char* data;          // +0x00 (string)
    };
    std::uint64_t len;             // +0x08 (string)
    std::uint8_t unknown_10[0x20];
    std::uint8_t tag;              // +0x30
};
static_assert(offsetof(LuaValue, len) == 0x08);
static_assert(offsetof(LuaValue, tag) == 0x30);

// Captures of the "remove by package" lambdas: holder -> pointer to the owning
// container/slot, the package string_view at +0x10.
struct PackageCapture {
    void** holder;                 // +0x00
    std::uint8_t unknown_08[8];
    const char* pkg_data;          // +0x10
    std::uint64_t pkg_len;         // +0x18
};
static_assert(offsetof(PackageCapture, pkg_data) == 0x10);
static_assert(offsetof(PackageCapture, pkg_len) == 0x18);

// Map node of std::map<std::string, gt::lua::Value> (key at +0x20, value at +0x40).
struct FieldNode {
    std::uint8_t rb[0x20];         // _Rb_tree_node_base
    Str key;                       // +0x20
    LuaValue value;                // +0x40
};
static_assert(offsetof(FieldNode, key) == 0x20);
static_assert(offsetof(FieldNode, value) == 0x40);

}  // namespace gt::b438
