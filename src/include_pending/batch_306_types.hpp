// batch_306_types.hpp - layouts first observed in batch gt-0307 (index 306).
// Pending (src_pending) types; move into include/gt/types_<subsystem>.hpp on merge.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::b306 {

// std::__cxx11::basic_string<char> (GCC 16): pointer, length, 16-byte SSO
// buffer whose first 8 bytes hold the capacity when the data is on the heap.
struct RawStr306 {
    char* p;               // +0x00
    std::uint64_t len;     // +0x08
    std::uint64_t cap;     // +0x10 (local buffer bytes 0..7)
    std::uint64_t buf_18;  // +0x18 (local buffer bytes 8..15)
    char* local() { return reinterpret_cast<char*>(&cap); }
};
static_assert(sizeof(RawStr306) == 0x20);
static_assert(offsetof(RawStr306, len) == 0x08);
static_assert(offsetof(RawStr306, cap) == 0x10);

// 224-byte element of the native store tab / button layout vectors copied by
// 0x140485a80 and inspected by 0x140486100 (stride 0xe0 from the vector loops,
// allocation size 0xe0 for one element).
struct TabElem306 {
    std::int32_t kind_0;          // +0x00 (6 = tab label, 8 = tab group marker)
    std::uint8_t unknown_4[4];    // +0x04 (never copied)
    double x_8;                   // +0x08
    double y_10;                  // +0x10
    double w_18;                  // +0x18
    double h_20;                  // +0x20
    std::uint8_t unknown_28[0x40];  // +0x28
    std::uint8_t byte_68;         // +0x68
    std::uint8_t unknown_69[7];   // +0x69 (never copied)
    double radius_70;             // +0x70 (corner radius, > 0 for rounded tabs)
    std::uint64_t qword_78;       // +0x78
    std::uint8_t byte_80;         // +0x80 (0xff on the group marker)
    std::uint8_t unknown_81[0x17];  // +0x81
    std::int32_t int_98;          // +0x98 (4 = label line)
    std::uint8_t unknown_9c[4];   // +0x9c (never copied)
    RawStr306 label_a0;           // +0xa0
    RawStr306 str_c0;             // +0xc0
};
static_assert(sizeof(TabElem306) == 0xe0);
static_assert(offsetof(TabElem306, x_8) == 0x08);
static_assert(offsetof(TabElem306, y_10) == 0x10);
static_assert(offsetof(TabElem306, w_18) == 0x18);
static_assert(offsetof(TabElem306, h_20) == 0x20);
static_assert(offsetof(TabElem306, byte_68) == 0x68);
static_assert(offsetof(TabElem306, radius_70) == 0x70);
static_assert(offsetof(TabElem306, byte_80) == 0x80);
static_assert(offsetof(TabElem306, int_98) == 0x98);
static_assert(offsetof(TabElem306, label_a0) == 0xa0);
static_assert(offsetof(TabElem306, str_c0) == 0xc0);

// std::vector<TabElem306>
struct TabVec306 {
    TabElem306* begin;  // +0x00
    TabElem306* end;    // +0x08
    TabElem306* cap;    // +0x10
};
static_assert(sizeof(TabVec306) == 0x18);

// std::vector of 8-byte elements (copy-constructed by 0x140485710)
struct Vec8_306 {
    std::uint64_t* begin;  // +0x00
    std::uint64_t* end;    // +0x08
    std::uint64_t* cap;    // +0x10
};

// Lambda capture block used by 0x140483f20 / 0x140485a80:
// {vector*, arg, arg, arg} forwarded to the store renderer 0x14047fe40.
struct RenderCapture306 {
    void* target_0;  // +0x00
    void* arg_8;     // +0x08
    void* arg_10;    // +0x10
    void* arg_18;    // +0x18
};

struct V2f306 {
    float x;
    float y;
};
static_assert(sizeof(V2f306) == 8);

}  // namespace gt::b306
