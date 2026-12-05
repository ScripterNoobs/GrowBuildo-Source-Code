// batch_313_types.hpp - layouts used by src_pending/gt/avatar/gt-0314.cpp
// (batch index 313, gt-0314, 0x1404aa7d0 .. 0x1404b4500).
//
// cJSON (1.7.x) node / parse_buffer / printbuffer as compiled into the game
// (LTO clones of parse_string, ensure, print_string_ptr, print_value,
// add_item_to_object, get_object_item), plus local helper layouts of the
// NativeWorldView::VerifyLuaNameplateNative test code.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::avatar::b313 {

using gt::enet::RawString;

// struct cJSON
struct CJson {
    CJson* next;         // +0x00
    CJson* prev;         // +0x08
    CJson* child;        // +0x10
    std::int32_t type;   // +0x18
    std::uint8_t unknown_1c[4];
    char* valuestring;   // +0x20
    std::int32_t valueint;  // +0x28
    std::uint8_t unknown_2c[4];
    double valuedouble;  // +0x30
    char* string;        // +0x38
};
static_assert(offsetof(CJson, next) == 0x00);
static_assert(offsetof(CJson, prev) == 0x08);
static_assert(offsetof(CJson, child) == 0x10);
static_assert(offsetof(CJson, type) == 0x18);
static_assert(offsetof(CJson, valuestring) == 0x20);
static_assert(offsetof(CJson, valuedouble) == 0x30);
static_assert(offsetof(CJson, string) == 0x38);

struct CJsonHooks {
    void* (*allocate)(std::uint64_t size);
    void (*deallocate)(void* p);
    void* (*reallocate)(void* p, std::uint64_t size);
};

// parse_buffer
struct CJsonParseBuffer {
    const std::uint8_t* content;  // +0x00
    std::uint64_t length;         // +0x08
    std::uint64_t offset;         // +0x10
    std::uint64_t depth;          // +0x18
    CJsonHooks hooks;             // +0x20
};
static_assert(offsetof(CJsonParseBuffer, offset) == 0x10);
static_assert(offsetof(CJsonParseBuffer, hooks) == 0x20);

// printbuffer
struct CJsonPrintBuffer {
    std::uint8_t* buffer;   // +0x00
    std::uint64_t length;   // +0x08
    std::uint64_t offset;   // +0x10
    std::uint64_t depth;    // +0x18
    std::int32_t noalloc;   // +0x20
    std::int32_t format;    // +0x24
    CJsonHooks hooks;       // +0x28
};
static_assert(offsetof(CJsonPrintBuffer, noalloc) == 0x20);
static_assert(offsetof(CJsonPrintBuffer, format) == 0x24);
static_assert(offsetof(CJsonPrintBuffer, hooks) == 0x28);

// Captured framebuffer region: GL_VIEWPORT + std::vector<uint8_t> RGBA pixels.
struct NameplateCapture {
    std::int32_t x;          // +0x00
    std::int32_t y;          // +0x04
    std::int32_t w;          // +0x08
    std::int32_t h;          // +0x0c
    std::uint8_t* px_begin;  // +0x10
    std::uint8_t* px_end;    // +0x18
    std::uint8_t* px_cap;    // +0x20
};
static_assert(offsetof(NameplateCapture, w) == 0x08);
static_assert(offsetof(NameplateCapture, px_begin) == 0x10);
static_assert(sizeof(NameplateCapture) == 0x28);

// Three 64-bit channel sums (returned by hidden pointer).
struct ColorSum3 {
    std::uint64_t r;
    std::uint64_t g;
    std::uint64_t b;
};
static_assert(sizeof(ColorSum3) == 0x18);

// std::vector<std::string>
struct RawStrVec {
    RawString* begin;
    RawString* end;
    RawString* cap;
};

// 56-byte record of the avatar-settings update argument array.
struct SettingRecord {
    std::uint64_t f00;    // +0x00
    RawString s;          // +0x08
    std::int32_t v28;     // +0x28
    std::uint32_t pad2c;  // +0x2c
    std::uint64_t f30;    // +0x30
};
static_assert(offsetof(SettingRecord, s) == 0x08);
static_assert(offsetof(SettingRecord, v28) == 0x28);
static_assert(sizeof(SettingRecord) == 0x38);

// std::function<...> storage (_Any_data + manager + invoker).
struct RawFunction {
    std::uint8_t functor[16];
    std::int32_t (*manager)(void* dst, const void* src, std::int32_t op);
    void* invoker;
};
static_assert(sizeof(RawFunction) == 0x20);

}  // namespace gt::avatar::b313
