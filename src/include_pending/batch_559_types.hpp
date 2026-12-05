// batch_559 (gt-0560) pending shared types; the importer merges this into include/.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge {

// std::string_view as laid out by libstdc++ (length first, then data).
// Passed by hidden reference (16-byte aggregate, MS x64 ABI) to the
// "<prefix>: <message>" exception builders at 0x140b97760 / 0x140b97868 / ...
struct StrView {
    std::uint64_t len;  // +0x00
    const char* ptr;    // +0x08
};
static_assert(offsetof(StrView, len) == 0x0);
static_assert(offsetof(StrView, ptr) == 0x8);
static_assert(sizeof(StrView) == 0x10);

}  // namespace gt::lua_bridge
