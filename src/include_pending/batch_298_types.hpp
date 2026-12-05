// Batch 298 (gt-0299) pending types: captures of App::VerifyW6VariantNetwork() lambdas.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::app {

// `anonymous namespace'::Arg used by App::VerifyW6VariantNetwork (0x38 bytes:
// vector stride 0x38, max_size 0x249249249249249).
struct W6NetArg {
    std::uint8_t kind_00;              // +0x00
    std::uint8_t unknown_01[7];
    gt::enet::RawString text_08;       // +0x08 std::string
    std::uint64_t value_28;            // +0x28
    std::uint32_t value_30;            // +0x30
    std::uint8_t unknown_34[4];
};
static_assert(offsetof(W6NetArg, kind_00) == 0x00);
static_assert(offsetof(W6NetArg, text_08) == 0x08);
static_assert(offsetof(W6NetArg, value_28) == 0x28);
static_assert(offsetof(W6NetArg, value_30) == 0x30);
static_assert(sizeof(W6NetArg) == 0x38);

// std::vector<Arg> (begin, end, end_of_storage).
struct W6NetArgVector {
    W6NetArg* begin;  // +0x00
    W6NetArg* end;    // +0x08
    W6NetArg* cap;    // +0x10
};
static_assert(offsetof(W6NetArgVector, end) == 0x08);
static_assert(offsetof(W6NetArgVector, cap) == 0x10);
static_assert(sizeof(W6NetArgVector) == 0x18);

// std::initializer_list<Arg>
struct W6NetArgInitList {
    const W6NetArg* data;  // +0x00
    std::uint64_t count;   // +0x08
};
static_assert(offsetof(W6NetArgInitList, count) == 0x08);

// Heap-stored capture of {lambda(std::string const&)#6}::operator()::{lambda()#1}
// (operator new(0x28)).
struct W6StrIntCapture {
    gt::enet::RawString text_00;  // +0x00
    std::uint32_t value_20;       // +0x20
    std::uint8_t unknown_24[4];
};
static_assert(offsetof(W6StrIntCapture, value_20) == 0x20);
static_assert(sizeof(W6StrIntCapture) == 0x28);

// Heap-stored capture of {lambda(std::string const&,int,int,std::string const&,
// std::vector<Arg>,unsigned int,std::string const&,std::function<std::string()>)#1}
// ::operator()::{lambda()#1} (operator new(0x48)).
struct W6RpcCallCapture {
    std::uint64_t value_00;       // +0x00
    std::uint64_t value_08;       // +0x08
    gt::enet::RawString text_10;  // +0x10
    W6NetArgVector args_30;       // +0x30
};
static_assert(offsetof(W6RpcCallCapture, value_08) == 0x08);
static_assert(offsetof(W6RpcCallCapture, text_10) == 0x10);
static_assert(offsetof(W6RpcCallCapture, args_30) == 0x30);
static_assert(sizeof(W6RpcCallCapture) == 0x48);

}  // namespace gt::app
