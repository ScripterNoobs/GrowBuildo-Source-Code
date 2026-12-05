// gt/types_platform.hpp - layouts observed by the "platform / startup /
// filesystem" batches.
// Owner: src/gt/platform/gt-0048.cpp.  Append-only; never redefine elsewhere.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::platform {

// std::vector<uint8_t> (libstdc++): begin, end, end_of_storage.
// Returned by sub_14073e8b0 / sub_14073e980 (serialized packet buffers).
struct ByteVector {
    std::uint8_t* begin;  // +0x00
    std::uint8_t* end;    // +0x08
    std::uint8_t* cap;    // +0x10
};
static_assert(offsetof(ByteVector, begin) == 0x0);
static_assert(offsetof(ByteVector, end) == 0x8);
static_assert(offsetof(ByteVector, cap) == 0x10);
static_assert(sizeof(ByteVector) == 0x18);

// Packet object built on the stack: 0x38 bytes of inline header storage,
// a pointer to the header (initially the inline storage at +0), and a
// std::vector<uint8_t> of extra data.  sub_14073e940 constructs it, the
// invokers of this batch construct it inline (zeros + self pointer).
// The header byte at +0 is the packet type (3 is counted after sending),
// +0xc and +0x14 are 32-bit fields.
struct PacketBuf {
    std::uint64_t inline_header[7];  // +0x00
    std::uint8_t* header;            // +0x38
    ByteVector extra;                // +0x40
};
static_assert(offsetof(PacketBuf, header) == 0x38);
static_assert(offsetof(PacketBuf, extra) == 0x40);
static_assert(sizeof(PacketBuf) == 0x58);

// boost::detail::function::function_buffer viewed for the managers of
// small (in-place) functors: obj_ref data, or {type, const, volatile}.
struct BoostFunctionTypeInfo {
    const void* type;            // +0x00 const std::type_info*
    std::uint8_t const_q;        // +0x08
    std::uint8_t volatile_q;     // +0x09
};
static_assert(offsetof(BoostFunctionTypeInfo, const_q) == 0x8);
static_assert(offsetof(BoostFunctionTypeInfo, volatile_q) == 0x9);

// std::wstring (libstdc++ __cxx11, wchar_t = 2 bytes): pointer, length (in
// wchar_t), local buffer of 8 wchar_t / capacity.  Batch gt-0226.
struct CxxWString {
    wchar_t* ptr;            // +0x00
    std::uint64_t length;    // +0x08
    union {
        wchar_t buf[8];      // +0x10 (local buffer)
        std::uint64_t capacity;
    };
};
static_assert(offsetof(CxxWString, length) == 0x08);
static_assert(offsetof(CxxWString, buf) == 0x10);
static_assert(sizeof(CxxWString) == 0x20);

}  // namespace gt::platform
