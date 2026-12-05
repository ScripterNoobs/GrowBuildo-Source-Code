// Batch 337 (gt-0338) pending types.
//
// Stack/heap layouts observed in 0x14053fe80 .. 0x140541480.  std::string
// reuses gt::enet::RawString (include/gt/types_enet.hpp).
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::app::b337 {

using gt::enet::RawString;

// std::vector<T> (libstdc++): begin / end / end_of_storage.
struct RawVector {
    char* begin;  // +0x00
    char* end;    // +0x08
    char* cap;    // +0x10
};
static_assert(offsetof(RawVector, end) == 0x08);
static_assert(offsetof(RawVector, cap) == 0x10);
static_assert(sizeof(RawVector) == 0x18);

// Element of the vector destroyed by 0x1405400d0: two std::string members.
struct StringPair40 {
    RawString first;   // +0x00
    RawString second;  // +0x20
};
static_assert(offsetof(StringPair40, second) == 0x20);
static_assert(sizeof(StringPair40) == 0x40);  // loop stride 0x40

// Result object of sub_1408ed700 (destroyed by sub_1400052a0): four strings.
struct Obj8ed700 {
    std::uint64_t value_0;  // +0x00
    RawString s08;          // +0x08
    RawString s28;          // +0x28
    RawString s48;          // +0x48
    RawString s68;          // +0x68
};
static_assert(offsetof(Obj8ed700, s08) == 0x08);
static_assert(offsetof(Obj8ed700, s28) == 0x28);
static_assert(offsetof(Obj8ed700, s48) == 0x48);
static_assert(offsetof(Obj8ed700, s68) == 0x68);

// Result object of sub_1406e6d90 (stack slot rsp+0x50 .. rsp+0xb8).
struct Obj6e6d90 {
    std::uint64_t value_0;       // +0x00
    RawString s08;               // +0x08
    RawString s28;               // +0x28
    std::uint8_t unknown_48[1];  // +0x48
    std::uint8_t flag_49;        // +0x49
    std::uint8_t unknown_4a[0x1e];
};
static_assert(offsetof(Obj6e6d90, s08) == 0x08);
static_assert(offsetof(Obj6e6d90, s28) == 0x28);
static_assert(offsetof(Obj6e6d90, flag_49) == 0x49);

// Heap functor of App::SyncLuaUI(void)::{lambda(void)#1} (0x18 bytes).
struct SyncLuaUIFunctor {
    std::uint64_t value_0;  // +0x00
    std::uint64_t value_8;  // +0x08
    char* counted;          // +0x10 refcount at +0x0c
};
static_assert(offsetof(SyncLuaUIFunctor, counted) == 0x10);
static_assert(sizeof(SyncLuaUIFunctor) == 0x18);  // operator new(0x18)

}  // namespace gt::app::b337
