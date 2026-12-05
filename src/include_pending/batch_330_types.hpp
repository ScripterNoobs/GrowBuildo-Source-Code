// Types used by batch gt-0331 (index 330), pre-conversion pass.
// Layouts are the GCC __cxx11 ABI objects observed in the original code.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::testharness::b330 {

// std::__cxx11::basic_string<char> (0x20 bytes).
struct RawStr {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(offsetof(RawStr, p) == 0x0);
static_assert(offsetof(RawStr, len) == 0x8);
static_assert(offsetof(RawStr, buf) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

// std::vector<T> raw triple.
struct RawVec {
    std::uint8_t* begin;
    std::uint8_t* end;
    std::uint8_t* cap;
};
static_assert(offsetof(RawVec, end) == 0x8);
static_assert(offsetof(RawVec, cap) == 0x10);
static_assert(sizeof(RawVec) == 0x18);

// 12-byte element of the vector grown by 0x140512480 (u64 + u32).
struct Elem12 {
    std::uint64_t q0;
    std::uint32_t d8;
};
static_assert(offsetof(Elem12, d8) == 0x8);

// 40-byte element of the vector grown by 0x140512570 (copied as 16+16+8 bytes).
struct Elem40 {
    std::uint64_t q[5];
};
static_assert(sizeof(Elem40) == 0x28);

// 16-byte constant block read from .rdata.
struct Blk16 {
    std::uint64_t lo;
    std::uint64_t hi;
};
static_assert(sizeof(Blk16) == 0x10);

// In-place boost::function functor of
// gt::(anonymous namespace)::Fixture::Fixture()::{lambda(std::string const&)#1}:
// a std::shared_ptr (object pointer + _Sp_counted_base*).
struct SharedFunctor {
    void* obj;
    std::uint8_t* ctrl;  // _Sp_counted_base: +0x8 use count (int32)
};
static_assert(offsetof(SharedFunctor, ctrl) == 0x8);

}  // namespace gt::testharness::b330
