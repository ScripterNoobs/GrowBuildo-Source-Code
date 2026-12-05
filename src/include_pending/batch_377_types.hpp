// Batch 377 (gt-0378) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b377 {

// Element of the batcher's draw-command deque (16 bytes, 32 per 0x200 node).
struct DrawCmd {
    void* surface;                   // +0x00 texture/surface (nullptr = untextured run)
    std::int32_t vertex_count;       // +0x08
    std::uint8_t unknown_c[4];
};
static_assert(offsetof(DrawCmd, vertex_count) == 0x08);
static_assert(sizeof(DrawCmd) == 0x10);

// Global triangle batcher (object at 0x140ded800, pointer at refptr 0x140d09930).
// +0x10/+0x18: std::vector of 36-byte vertices (xyz, uv, rgba8);
// +0x28..+0x78: std::deque<DrawCmd>.
struct TriBatcher {
    std::uint8_t unknown_0[0x10];
    std::uint8_t* verts_begin;       // +0x10
    std::uint8_t* verts_end;         // +0x18
    std::uint8_t unknown_20[8];
    DrawCmd** dq_map;                // +0x28
    std::uint64_t dq_map_size;       // +0x30
    DrawCmd* start_cur;              // +0x38
    DrawCmd* start_first;            // +0x40
    DrawCmd* start_last;             // +0x48
    DrawCmd** start_node;            // +0x50
    DrawCmd* finish_cur;             // +0x58
    DrawCmd* finish_first;           // +0x60
    DrawCmd* finish_last;            // +0x68
    DrawCmd** finish_node;           // +0x70
};
static_assert(offsetof(TriBatcher, verts_begin) == 0x10);
static_assert(offsetof(TriBatcher, verts_end) == 0x18);
static_assert(offsetof(TriBatcher, start_cur) == 0x38);
static_assert(offsetof(TriBatcher, start_first) == 0x40);
static_assert(offsetof(TriBatcher, start_last) == 0x48);
static_assert(offsetof(TriBatcher, start_node) == 0x50);
static_assert(offsetof(TriBatcher, finish_cur) == 0x58);
static_assert(offsetof(TriBatcher, finish_first) == 0x60);
static_assert(offsetof(TriBatcher, finish_last) == 0x68);
static_assert(offsetof(TriBatcher, finish_node) == 0x70);

// Raw libstdc++ __cxx11::basic_string<char> (SSO) image.
struct RawString {
    char* ptr;                       // +0x00
    std::uint64_t len;               // +0x08
    union {
        char buf[16];                // +0x10
        std::uint64_t cap;
    };
};
static_assert(sizeof(RawString) == 0x20);

}  // namespace gt::world::b377
