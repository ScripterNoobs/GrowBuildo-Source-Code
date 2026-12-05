// batch_539 (gt-0540) pending shared types; the importer merges this into include/.
#pragma once
#include <cstddef>
#include <cstdint>
#include <gt/types_inventory.hpp>  // gt::inventory::CxxString
#include <gt/types_platform.hpp>   // gt::platform::CxxWString

namespace gt::lua_bridge {

// std::filesystem::__cxx11::path (libstdc++, Windows: value_type = wchar_t).
// _M_pathname followed by _M_cmpts (path::_List: a unique_ptr<_Impl> whose
// low two pointer bits hold the _Type; _Type 0 == _Multi).
struct FsPath {
    gt::platform::CxxWString name;  // +0x00 _M_pathname
    std::uintptr_t cmpts;           // +0x20 _M_cmpts (tagged _Impl*)
};
static_assert(offsetof(FsPath, name) == 0x00);
static_assert(offsetof(FsPath, cmpts) == 0x20);
static_assert(sizeof(FsPath) == 0x28);

// path::_Cmpt: path + _M_pos (array stride 0x30: "add rsi, 0x30" in 0x140957b70).
struct FsPathCmpt {
    FsPath path;           // +0x00
    std::uint64_t pos;     // +0x28
};
static_assert(offsetof(FsPathCmpt, pos) == 0x28);
static_assert(sizeof(FsPathCmpt) == 0x30);

// std::basic_string_view<wchar_t> as laid out by libstdc++ (length, data);
// passed by hidden reference to the UTF-16 -> UTF-8 converter 0x140643810.
struct WStrView {
    std::uint64_t len;     // +0x00
    const wchar_t* ptr;    // +0x08
};
static_assert(offsetof(WStrView, ptr) == 0x08);
static_assert(sizeof(WStrView) == 0x10);

// std::error_code / std::error_condition: {int value; const error_category*}.
struct ErrorCode {
    std::int32_t value;    // +0x00
    std::uint32_t pad_04;  // +0x04
    const void* category;  // +0x08 const std::error_category* (original vtable)
};
static_assert(offsetof(ErrorCode, value) == 0x00);
static_assert(offsetof(ErrorCode, category) == 0x08);
static_assert(sizeof(ErrorCode) == 0x10);

// Package descriptor filled by 0x140958080 (automatic package for a script
// name): id "local.<name>", version "1.0.0", entry "startup".  Destroyed on
// unwind by 0x14062e910.  Field meaning beyond the literals is not proven.
struct LuaAutoPackage {
    gt::inventory::CxxString id_00;       // +0x00 "local.<sanitised name>"
    gt::inventory::CxxString version_20;  // +0x20 "1.0.0"
    std::int32_t value_40;                // +0x40 = 1
    std::uint8_t unknown_44[4];           // +0x44
    gt::inventory::CxxString str_48;      // +0x48 copy of the third argument
    std::uint64_t zero_68[6];             // +0x68 .. +0x98 zero-initialised
    gt::inventory::CxxString entry_98;    // +0x98 "startup"
    std::uint64_t zero_b8[6];             // +0xb8 .. +0xe8 zero-initialised
};
static_assert(offsetof(LuaAutoPackage, version_20) == 0x20);
static_assert(offsetof(LuaAutoPackage, value_40) == 0x40);
static_assert(offsetof(LuaAutoPackage, str_48) == 0x48);
static_assert(offsetof(LuaAutoPackage, zero_68) == 0x68);
static_assert(offsetof(LuaAutoPackage, entry_98) == 0x98);
static_assert(offsetof(LuaAutoPackage, zero_b8) == 0xb8);

}  // namespace gt::lua_bridge
