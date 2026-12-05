// Batch 296 (gt-0297) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::store {

// std::vector<unsigned char> (libstdc++): begin, end, end_of_storage.
struct W6ByteVector {
    std::uint8_t* begin;   // +0x00
    std::uint8_t* end;     // +0x08
    std::uint8_t* cap;     // +0x10
};
static_assert(offsetof(W6ByteVector, end) == 0x08);
static_assert(offsetof(W6ByteVector, cap) == 0x10);
static_assert(sizeof(W6ByteVector) == 0x18);

// Heap-stored closure (0x28 bytes, allocation size in manager 0x140448000) of
// App::VerifyW6VariantNetwork()::{lambda(std::string const&,int,int,
// std::vector<unsigned char>,unsigned int,std::string const&,
// std::function<std::string()>)#1}::operator()::{lambda()#1}:
// owner pointer, two 32-bit values and a std::vector<unsigned char> by value.
struct W6PacketClosure {
    void* app;                 // +0x00 (+0xdc00 passed to sub_140433be0)
    std::uint32_t value_8;     // +0x08
    std::uint32_t value_c;     // +0x0c
    W6ByteVector bytes;        // +0x10
};
static_assert(offsetof(W6PacketClosure, value_8) == 0x08);
static_assert(offsetof(W6PacketClosure, value_c) == 0x0c);
static_assert(offsetof(W6PacketClosure, bytes) == 0x10);
static_assert(sizeof(W6PacketClosure) == 0x28);

}  // namespace gt::store
