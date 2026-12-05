// Pending types for batch gt-0501 (index 500); to be merged into include/gt/types_avatar.hpp.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::avatar {

// Vector of 0x118-byte caller metadata records: begin at +0x08, end at +0x10
// (0x14085f370, 0x14085f400, 0x14085f490).
struct CallerMetaVec {
    std::uint8_t unknown_00[8];
    std::uint8_t* begin;  // +0x08
    std::uint8_t* end;    // +0x10
};
static_assert(offsetof(CallerMetaVec, begin) == 0x08);
static_assert(offsetof(CallerMetaVec, end) == 0x10);

// {vector*, cached begin, index} cursor (0x14085f370 .. 0x14085f820).
struct CallerMetaCursor {
    CallerMetaVec* vec;    // +0x00
    std::uint8_t* begin;   // +0x08
    std::uint32_t index;   // +0x10
};
static_assert(offsetof(CallerMetaCursor, vec) == 0x00);
static_assert(offsetof(CallerMetaCursor, begin) == 0x08);
static_assert(offsetof(CallerMetaCursor, index) == 0x10);

// libstdc++ std::function storage (32 bytes): _Any_data, _M_manager, _M_invoker.
struct StdFunctionRaw {
    std::uint8_t storage[16];  // +0x00
    void* manager;             // +0x10
    void* invoker;             // +0x18
};
static_assert(offsetof(StdFunctionRaw, manager) == 0x10);
static_assert(offsetof(StdFunctionRaw, invoker) == 0x18);
static_assert(sizeof(StdFunctionRaw) == 0x20);

// {std::function<Obj*(const uint32_t&)>*, source}: the source's u32 at +0x3c is the
// key passed to the function (0x14085f520, 0x14085f820).
struct CallerLookup {
    StdFunctionRaw* fn;   // +0x00
    std::uint8_t* src;    // +0x08 (u32 key at +0x3c)
};
static_assert(offsetof(CallerLookup, fn) == 0x00);
static_assert(offsetof(CallerLookup, src) == 0x08);

// Two packed floats passed by value in one integer register / stack slot.
struct Vec2f {
    float x;
    float y;
};
static_assert(sizeof(Vec2f) == 8);

// Captures of the hair (0x14085f520) and hat (0x14085f820) draw lambdas.
struct CallerDrawCapture {
    std::uint8_t* owner;          // +0x00 std::function<void()> at +0xe0
    CallerLookup* lookup;         // +0x08
    std::uint8_t* scale_src;      // +0x10 two floats at +0x54
    float* x;                     // +0x18
    float* y;                     // +0x20
    CallerMetaCursor* meta;       // +0x28
    void** renderer;              // +0x30
    std::uint32_t* value_38;      // +0x38
};
static_assert(offsetof(CallerDrawCapture, owner) == 0x00);
static_assert(offsetof(CallerDrawCapture, lookup) == 0x08);
static_assert(offsetof(CallerDrawCapture, scale_src) == 0x10);
static_assert(offsetof(CallerDrawCapture, x) == 0x18);
static_assert(offsetof(CallerDrawCapture, y) == 0x20);
static_assert(offsetof(CallerDrawCapture, meta) == 0x28);
static_assert(offsetof(CallerDrawCapture, renderer) == 0x30);
static_assert(offsetof(CallerDrawCapture, value_38) == 0x38);

// 0x2c0-byte parameter block destroyed by 0x1401b4ba0 (std::function members and
// several std::map headers); built on the stack in 0x14085c790.
struct alignas(16) ResourceParams2c0 {
    std::uint8_t bytes[0x2c0];
};
static_assert(sizeof(ResourceParams2c0) == 0x2c0);

// 0x165f0-byte object constructed by 0x14037d6d0 and destroyed by 0x1401bdf50.
struct alignas(16) ResourceBuilder165f0 {
    std::uint8_t bytes[0x165f0];
};
static_assert(sizeof(ResourceBuilder165f0) == 0x165f0);

// libstdc++ __cxx11::basic_string<char> raw layout (SSO buffer at +0x10).
struct RawString {
    char* p;                 // +0x00
    std::uint64_t len;       // +0x08
    union {
        std::uint64_t cap;   // +0x10 (heap)
        char buf[16];        // +0x10 (SSO)
    };
};
static_assert(offsetof(RawString, len) == 0x08);
static_assert(offsetof(RawString, cap) == 0x10);
static_assert(sizeof(RawString) == 0x20);

// 0x38-byte vector element appended by 0x14085b200 (name + payload).
#pragma pack(push, 4)
struct NamedEntry38 {
    RawString name;          // +0x00
    std::uint64_t q20;       // +0x20 (copied from arg+0x08)
    std::uint32_t d28;       // +0x28 (copied from arg+0x24)
    std::uint64_t q2c;       // +0x2c (copied from arg+0x10, unaligned)
    std::uint8_t flag34;     // +0x34
    std::uint8_t unknown_35[3];
};
#pragma pack(pop)
static_assert(offsetof(NamedEntry38, q20) == 0x20);
static_assert(offsetof(NamedEntry38, d28) == 0x28);
static_assert(offsetof(NamedEntry38, q2c) == 0x2c);
static_assert(offsetof(NamedEntry38, flag34) == 0x34);
static_assert(sizeof(NamedEntry38) == 0x38);

// Statistics owner used by 0x14085b200: counters and a vector<NamedEntry38>.
struct EntryCollector {
    std::uint8_t unknown_00[0x10];
    NamedEntry38* begin;     // +0x10
    NamedEntry38* end;       // +0x18
    NamedEntry38* cap_end;   // +0x20
    std::int32_t total_28;   // +0x28
    std::int32_t flagged_2c; // +0x2c
    std::int32_t face_30;    // +0x30 names containing "player_face"
    std::int32_t plain_34;   // +0x34
    void* lookup_38;         // +0x38 (passed to 0x14035d420)
};
static_assert(offsetof(EntryCollector, begin) == 0x10);
static_assert(offsetof(EntryCollector, end) == 0x18);
static_assert(offsetof(EntryCollector, cap_end) == 0x20);
static_assert(offsetof(EntryCollector, total_28) == 0x28);
static_assert(offsetof(EntryCollector, flagged_2c) == 0x2c);
static_assert(offsetof(EntryCollector, face_30) == 0x30);
static_assert(offsetof(EntryCollector, plain_34) == 0x34);
static_assert(offsetof(EntryCollector, lookup_38) == 0x38);

// Lambda capture of 0x14085b200: {collector, std::function next, flag}.
struct CollectCapture {
    EntryCollector* collector;  // +0x00
    StdFunctionRaw next;        // +0x08
    std::uint8_t flag;          // +0x28
};
static_assert(offsetof(CollectCapture, next) == 0x08);
static_assert(offsetof(CollectCapture, flag) == 0x28);

}  // namespace gt::avatar
