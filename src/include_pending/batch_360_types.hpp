// Batch pr-0361 (index 360): layouts used by src_pending/proton/BaseApp_pr-0361.cpp.
//
// Only the bytes the converted code touches are named; everything else is an
// unknown gap.  All layouts follow the GCC 16 __cxx11 libstdc++ ABI of the
// original image.
#pragma once
#include <cstddef>
#include <cstdint>

namespace proton::b360 {

// std::__cxx11::basic_string<char> (SSO, 0x20 bytes)
struct Str {
    char* p;             // +0x00 _M_p
    std::uint64_t n;     // +0x08 _M_string_length
    union {
        std::uint64_t cap;   // +0x10 _M_allocated_capacity
        char buf[16];        // +0x10 _M_local_buf
    };
};
static_assert(sizeof(Str) == 0x20);
static_assert(offsetof(Str, n) == 0x08);
static_assert(offsetof(Str, cap) == 0x10);

// std::vector<std::string> (begin, end, end_of_storage)
struct StrVec {
    Str* begin;          // +0x00
    Str* end;            // +0x08
    Str* cap_end;        // +0x10
};
static_assert(sizeof(StrVec) == 0x18);

// Proton OSMessage (shared/BaseApp.h), 0x88 bytes = deque element stride
// (the node size 0x198 holds three of them).
struct OSMessage {
    std::int32_t type;          // +0x00 m_type (eMessageType)
    std::uint32_t unknown_04;   // +0x04 (copied as part of a qword, never set)
    float x;                    // +0x08 m_x
    float y;                    // +0x0c m_y
    std::uint8_t unknown_10[8]; // +0x10 (copied, never set by this batch)
    float f18;                  // +0x18 m_fontSize (aspect ratio slot)
    std::uint32_t unknown_1c;   // +0x1c (not copied)
    Str s20;                    // +0x20 m_string
    std::int32_t i40;           // +0x40
    std::uint8_t b44;           // +0x44 m_fullscreen
    std::uint8_t unknown_45[3]; // +0x45 (not copied)
    Str s48;                    // +0x48
    Str s68;                    // +0x68
};
static_assert(sizeof(OSMessage) == 0x88);
static_assert(offsetof(OSMessage, x) == 0x08);
static_assert(offsetof(OSMessage, y) == 0x0c);
static_assert(offsetof(OSMessage, f18) == 0x18);
static_assert(offsetof(OSMessage, s20) == 0x20);
static_assert(offsetof(OSMessage, i40) == 0x40);
static_assert(offsetof(OSMessage, b44) == 0x44);
static_assert(offsetof(OSMessage, s48) == 0x48);
static_assert(offsetof(OSMessage, s68) == 0x68);

// std::deque<OSMessage>::iterator
struct OSMessageDequeIter {
    OSMessage* cur;      // +0x00
    OSMessage* first;    // +0x08
    OSMessage* last;     // +0x10
    OSMessage** node;    // +0x18
};
static_assert(sizeof(OSMessageDequeIter) == 0x20);

// std::deque<OSMessage> (BaseApp::m_OSMessages lives at BaseApp +0x7b8)
struct OSMessageDeque {
    OSMessage** map;           // +0x00
    std::uint64_t map_size;    // +0x08
    OSMessageDequeIter start;  // +0x10
    OSMessageDequeIter finish; // +0x30
};
static_assert(sizeof(OSMessageDeque) == 0x50);
static_assert(offsetof(OSMessageDeque, start) == 0x10);
static_assert(offsetof(OSMessageDeque, finish) == 0x30);

}  // namespace proton::b360
