// Types for batch gt-0430 (index 429): ClientLuaSession hook lambdas.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge {

// libstdc++ std::function<...> (0x20 bytes): _Any_data, _M_manager, _M_invoker.
struct StdFunction429 {
    std::uint8_t storage[0x10];
    void* manager;
    void* invoker;
};
static_assert(offsetof(StdFunction429, manager) == 0x10);
static_assert(offsetof(StdFunction429, invoker) == 0x18);
static_assert(sizeof(StdFunction429) == 0x20);

// std::vector<T> (begin, end, end_of_storage).
struct Vec429 {
    std::uint8_t* begin;
    std::uint8_t* end;
    std::uint8_t* cap;
};
static_assert(sizeof(Vec429) == 0x18);

// Element of the std::vector<gt::lua::PackageSource> handled by the
// UpdateRemote lambda: stride 0x158 (add rbx,0x158). Only the owned
// strings/vectors its inline destructor touches are described by offset in
// the .cpp (layout: PackageSource +0x00..+0x150).
constexpr std::uint64_t kPackageSourceStride429 = 0x158;

}  // namespace gt::lua_bridge
