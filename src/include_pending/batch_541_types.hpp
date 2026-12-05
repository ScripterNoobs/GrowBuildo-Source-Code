// Pending types for batch 541 (gt-0542). Importer merges into include/gt/types_lua_bridge.hpp.
#pragma once
#include <cstddef>
#include <string>

namespace gt::lua_bridge {

// Element of the arrays sorted by the callers of 0x140962a80 / 0x140962f40:
// two GCC __cxx11 std::string objects (local buffer at +0x10 / +0x30).
struct StringPair40 {
    std::string first;   // +0x00
    std::string second;  // +0x20
};
static_assert(offsetof(StringPair40, first) == 0x00);
static_assert(offsetof(StringPair40, second) == 0x20);
static_assert(sizeof(StringPair40) == 0x40);

}  // namespace gt::lua_bridge
