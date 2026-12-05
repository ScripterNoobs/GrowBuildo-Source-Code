// batch_321_types.hpp - layouts used by src_pending/gt/ui/gt-0322.cpp
// (batch index 321, gt-0322, 0x1404d8ec0 .. 0x1404e2e00): gt::ClientLuaHUDNative
// helpers (HUD placement map, sort of HUD entries, boost::function managers of
// the Sync(NativeWorldUI*, bool) lambdas, weak_ptr callbacks).
//
// Only local helper layouts; the ClientLuaHUDNative object itself is reached
// through GB_FIELD with the observed offsets (see the comment block in the .cpp).
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

namespace gt::ui::b321 {

// boost::detail::function::function_buffer as written by the managers:
// object pointer / type_info pointer at +0, const/volatile flags at +8.
struct FunctionBuffer {
    void* obj_ptr;
    std::uint16_t cv_flags;
    std::uint8_t unknown_a[6];
};
static_assert(sizeof(FunctionBuffer) == 0x10);
static_assert(offsetof(FunctionBuffer, cv_flags) == 0x8);

// boost::weak_ptr<T> (px, pn); pn is a boost::detail::sp_counted_base*
// (vtable +0, use_count +8, weak_count +0xc).
struct WeakRef {
    void* px;
    char* pn;
};
static_assert(sizeof(WeakRef) == 0x10);

// std::shared_ptr<T> (ptr, _Sp_counted_base*: vtable +0, use +8, weak +0xc).
struct SharedRef {
    void* ptr;
    char* ctrl;
};
static_assert(sizeof(SharedRef) == 0x10);

// Heap functors of the Sync lambdas: a weak_ptr followed by trivially copied
// captures (0x20 or 0x28 bytes in total).
struct HeapFunctor20 {
    WeakRef ref;
    std::uint64_t cap[2];
};
static_assert(sizeof(HeapFunctor20) == 0x20);
struct HeapFunctor28 {
    WeakRef ref;
    std::uint64_t cap[3];
};
static_assert(sizeof(HeapFunctor28) == 0x28);

// std::function<...> storage (_Any_data + manager + invoker).
struct StdFunction {
    std::uint64_t data[2];
    bool (*manager)(void* dest, const void* src, int op);
    void* invoker;
};
static_assert(sizeof(StdFunction) == 0x20);

// 80-byte HUD entry sorted with std::sort (key, then both strings).
// Moves of the trailing four dwords are done as two qword copies in the
// original; a defaulted move does the same.
struct HudSortEntry {
    std::string s0;
    std::string s1;
    std::int32_t key;
    std::int32_t value_44;
    std::int32_t value_48;
    std::int32_t value_4c;
};
static_assert(sizeof(HudSortEntry) == 0x50);

// Other element types whose std::vector destructors live in this batch.
struct HudStrPair96 {
    std::string s0;
    std::string s1;
    std::uint8_t tail[0x20];
};
static_assert(sizeof(HudStrPair96) == 0x60);
struct HudStrPair72 {
    std::string s0;
    std::string s1;
    std::uint8_t tail[0x8];
};
static_assert(sizeof(HudStrPair72) == 0x48);

// libstdc++ __cxx11::basic_string<char> raw view.
struct RawStr {
    char* p;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawStr) == 0x20);

// 24-byte owning range copied with 0x14023aa90 (operator=) and freed with
// operator delete(begin, cap - begin).
struct RawRange {
    char* begin;
    char* end;
    char* cap;
};
static_assert(sizeof(RawRange) == 0x18);

// 64-byte element of the vector assigned by 0x1404dc5b0.
struct HudElem64 {
    RawStr name;        // +0x00
    RawRange range;     // +0x20
    std::int32_t i38;   // +0x38
    std::uint8_t b3c;   // +0x3c
    std::uint8_t pad_3d[3];
};
static_assert(sizeof(HudElem64) == 0x40);
static_assert(offsetof(HudElem64, range) == 0x20);
static_assert(offsetof(HudElem64, i38) == 0x38);
static_assert(offsetof(HudElem64, b3c) == 0x3c);

struct HudElem64Vec {
    HudElem64* begin;
    HudElem64* end;
    HudElem64* cap;
};

// std::_Rb_tree::_M_get_insert_unique_pos result.
struct NodePair {
    void* first;
    void* second;
};
static_assert(sizeof(NodePair) == 0x10);

// 0x1b0-byte HUD placement query built on the stack by 0x1404dd790 and
// passed to 0x1404dc8d0 (first 0x108 bytes match the object initialised by
// 0x1404dd670).  Field names follow the offsets.
struct HudPlacementQuery {
    std::uint64_t zero_00[4] = {};     // +0x00 (+0x08 compared by dc8d0)
    std::uint64_t value_20 = 0;        // +0x20 (compared by dc8d0)
    std::string name;                  // +0x28
    std::int32_t value_48 = 0;         // +0x48
    std::uint32_t pad_4c = 0;
    std::uint64_t value_50 = 0;        // +0x50
    std::int32_t value_58 = 0;         // +0x58
    std::uint32_t pad_5c = 0;
    std::string str_60;                // +0x60
    std::int32_t value_80 = 0;         // +0x80
    std::uint32_t pad_84 = 0;
    std::string str_88;                // +0x88
    std::string group;                 // +0xa8 ("friends")
    std::string relation;              // +0xc8 ("after")
    std::int32_t value_e8 = 0;         // +0xe8
    std::uint32_t pad_ec = 0;
    std::uint64_t value_f0 = 0;        // +0xf0 (bits of the double at 0x140c6c748)
    std::int32_t value_f8 = 0;         // +0xf8
    std::uint16_t value_fc = 0;        // +0xfc
    std::uint8_t pad_fe[2] = {};
    std::uint8_t value_100 = 0;        // +0x100
    std::uint8_t pad_101[7] = {};
    std::uint8_t zero_108[0x50] = {};  // +0x108
    std::uint64_t value_158 = 0;       // +0x158
    std::uint8_t zero_160[0x40] = {};  // +0x160
    std::int32_t value_1a0 = 0;        // +0x1a0
    std::uint8_t value_1a4 = 0;        // +0x1a4
    std::uint8_t pad_1a5[3] = {};
    std::uint64_t value_1a8 = 0;       // +0x1a8
};
static_assert(sizeof(HudPlacementQuery) == 0x1b0);

}  // namespace gt::ui::b321
