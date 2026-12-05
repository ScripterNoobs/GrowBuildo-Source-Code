// Batch 430 (gt-0431) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::b430 {

// std::__cxx11::basic_string<char> (GCC layout).
struct CxxString430 {
    char* p;                      // +0x00
    std::uint64_t len;            // +0x08
    union {
        char buf[16];             // +0x10
        std::uint64_t cap;        // +0x10
    };
};
static_assert(offsetof(CxxString430, len) == 0x08);
static_assert(offsetof(CxxString430, buf) == 0x10);
static_assert(sizeof(CxxString430) == 0x20);

// std::string_view / std::pair<size_t, const char*> as laid out in memory.
struct StrView430 {
    std::uint64_t len;            // +0x00
    const char* ptr;              // +0x08
};
static_assert(sizeof(StrView430) == 0x10);

// std::span<const std::string_view>
struct StrViewSpan430 {
    const StrView430* ptr;        // +0x00
    std::uint64_t count;          // +0x08
};
static_assert(sizeof(StrViewSpan430) == 0x10);

// gt::lua::Value: std::variant<monostate, bool, int64, double, std::string,
// std::vector<Value>, std::map<std::string, Value>>; storage 0x30, index
// byte +0x30 (0xff = valueless), stride 0x38.
struct LuaValue430 {
    std::uint8_t storage[0x30];   // +0x00
    std::uint8_t index;           // +0x30
    std::uint8_t unknown_31[7];
};
static_assert(offsetof(LuaValue430, index) == 0x30);
static_assert(sizeof(LuaValue430) == 0x38);

// std::_Rb_tree_node_base
struct RbNode430 {
    std::int32_t color;           // +0x00
    std::uint8_t unknown_04[4];
    RbNode430* parent;            // +0x08
    RbNode430* left;              // +0x10
    RbNode430* right;             // +0x18
};
static_assert(offsetof(RbNode430, parent) == 0x08);
static_assert(offsetof(RbNode430, left) == 0x10);
static_assert(offsetof(RbNode430, right) == 0x18);

// std::_Sp_counted_base<_S_atomic>: vtable, use count +0x08, weak count +0x0c.
struct SpCounted430 {
    void** vtbl;                  // +0x00
    std::int32_t use;             // +0x08
    std::int32_t weak;            // +0x0c
};
static_assert(offsetof(SpCounted430, use) == 0x08);
static_assert(offsetof(SpCounted430, weak) == 0x0c);

// Heap functor of the MakeClientLuaFontBindings lambdas (0x30 bytes):
// std::shared_ptr<gt::ClientLuaFonts> + std::string.
struct FontBindingCapture430 {
    void* fonts;                  // +0x00
    SpCounted430* fonts_ctrl;     // +0x08
    CxxString430 prefix;          // +0x10
};
static_assert(offsetof(FontBindingCapture430, fonts_ctrl) == 0x08);
static_assert(offsetof(FontBindingCapture430, prefix) == 0x10);
static_assert(sizeof(FontBindingCapture430) == 0x30);

// Heap functor of the NetworkSendRequest hook lambda (0x28 bytes):
// one pointer + std::string.
struct NetSendCapture430 {
    void* owner;                  // +0x00
    CxxString430 text;            // +0x08
};
static_assert(offsetof(NetSendCapture430, text) == 0x08);
static_assert(sizeof(NetSendCapture430) == 0x28);

}  // namespace gt::b430
