// Layouts used by batch gt-0401 (work/batches.json index 400): the texture
// "asset core" lease/atlas functions 0x140645650 .. 0x140646ef5.
// Only the fields the batch touches are named; everything else is reached by
// offset with a `// layout:` comment in the .cpp.
#pragma once

#include <cstddef>
#include <cstdint>

namespace gt::world::b400 {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

// GCC __cxx11 std::string storage.
struct RawString {
    char* ptr;     // +0x00
    u64 len;       // +0x08
    union {
        u64 cap;   // +0x10
        char buf[16];
    };
};
static_assert(offsetof(RawString, ptr) == 0x00);
static_assert(offsetof(RawString, len) == 0x08);
static_assert(offsetof(RawString, cap) == 0x10);
static_assert(sizeof(RawString) == 0x20);

// {data, size} span passed to the SHA-256 helper 0x140946660.
struct ByteSpan {
    const void* data;  // +0x00
    u64 size;          // +0x08
};
static_assert(sizeof(ByteSpan) == 0x10);

// Request handed to the texture backend std::function (owner+0x00) by
// 0x140645650; built on the stack at rsp+0x50 (0x60 bytes).
struct TextureRequest {
    const void* data;   // +0x00  asset+0x60
    u64 size;           // +0x08  asset+0x68 - asset+0x60
    u64 q10;            // +0x10  asset+0x00
    u64 q18;            // +0x18  asset+0x20
    u64 sha[4];         // +0x20  asset+0x78 .. +0x98
    u32 width;          // +0x40
    u32 height;         // +0x44
    u64 decoded_bytes;  // +0x48  4*w*h
    u64 gpu_bytes;      // +0x50  4*pow2(w)*pow2(h)
    u64 work_limit;     // +0x58  owner+0x88
};
static_assert(offsetof(TextureRequest, sha) == 0x20);
static_assert(offsetof(TextureRequest, width) == 0x40);
static_assert(offsetof(TextureRequest, height) == 0x44);
static_assert(offsetof(TextureRequest, decoded_bytes) == 0x48);
static_assert(offsetof(TextureRequest, gpu_bytes) == 0x50);
static_assert(offsetof(TextureRequest, work_limit) == 0x58);
static_assert(sizeof(TextureRequest) == 0x60);

// Backend result (hidden result pointer of 0x140645650).
struct TextureResult {
    u64 token;          // +0x00
    u32 width;          // +0x08
    u32 height;         // +0x0c
    u32 tex_width;      // +0x10
    u32 tex_height;     // +0x14
    u64 decoded_bytes;  // +0x18
    u64 gpu_bytes;      // +0x20
    u64 work_bytes;     // +0x28
};
static_assert(offsetof(TextureResult, width) == 0x08);
static_assert(offsetof(TextureResult, height) == 0x0c);
static_assert(offsetof(TextureResult, tex_width) == 0x10);
static_assert(offsetof(TextureResult, tex_height) == 0x14);
static_assert(offsetof(TextureResult, decoded_bytes) == 0x18);
static_assert(offsetof(TextureResult, gpu_bytes) == 0x20);
static_assert(offsetof(TextureResult, work_bytes) == 0x28);

// Begin/end of a std::vector<Elem64> (element stride 0x40).
struct Vec64 {
    u8* begin;  // +0x00
    u8* end;    // +0x08
};

// std::pair<_Rb_tree_node_base*, _Rb_tree_node_base*> returned by
// _M_get_insert_hint_unique_pos (0x140644a10).
struct InsertPos {
    void* first;   // +0x00
    u8* second;    // +0x08
};
static_assert(offsetof(InsertPos, second) == 0x08);

// Texture info written by 0x140645df0 (0x88 bytes).
struct TextureInfo {
    u64 handle;         // +0x00
    u64 backend_00;     // +0x08  backend(core+0xb8)+0x00
    u64 backend_18[2];  // +0x10  backend+0x18
    u64 backend_28[2];  // +0x20  backend+0x28
    u64 rec_78[2];      // +0x30
    u64 rec_88[2];      // +0x40
    u64 rec_a0[2];      // +0x50
    u64 rec_b0[2];      // +0x60
    u64 rec_c0[2];      // +0x70
    u64 backend_10;     // +0x80
};
static_assert(offsetof(TextureInfo, backend_00) == 0x08);
static_assert(offsetof(TextureInfo, backend_18) == 0x10);
static_assert(offsetof(TextureInfo, backend_28) == 0x20);
static_assert(offsetof(TextureInfo, rec_78) == 0x30);
static_assert(offsetof(TextureInfo, rec_c0) == 0x70);
static_assert(offsetof(TextureInfo, backend_10) == 0x80);

// Atlas frame info written by 0x1406468b0 (bytes 0x00 .. 0x9c written).
struct AtlasFrameInfo {
    u64 node_58;        // +0x00  atlas node+0x58
    u64 backend_00;     // +0x08
    u64 backend_18[2];  // +0x10
    u64 backend_28[2];  // +0x20
    u64 rec_78[2];      // +0x30
    u64 rec_88[2];      // +0x40
    u64 rec_a0[2];      // +0x50
    u64 rec_b0[2];      // +0x60
    u64 rec_c0[2];      // +0x70
    u64 backend_10;     // +0x80
    u64 frame[2];       // +0x88  atlas frames[index] (16 bytes)
    u32 index;          // +0x98
    u8 flag_9c;         // +0x9c  always 0
};
static_assert(offsetof(AtlasFrameInfo, rec_78) == 0x30);
static_assert(offsetof(AtlasFrameInfo, backend_10) == 0x80);
static_assert(offsetof(AtlasFrameInfo, frame) == 0x88);
static_assert(offsetof(AtlasFrameInfo, index) == 0x98);
static_assert(offsetof(AtlasFrameInfo, flag_9c) == 0x9c);

// Clip reference returned by 0x140646b20 (hidden result pointer).
struct ClipRef {
    RawString atlas_key;  // +0x00
    RawString clip_name;  // +0x20
    u64 handle;           // +0x40
    u64 backend_10;       // +0x48
    u64 value_50;         // +0x50
    u64 value_58;         // +0x58
};
static_assert(offsetof(ClipRef, clip_name) == 0x20);
static_assert(offsetof(ClipRef, handle) == 0x40);
static_assert(offsetof(ClipRef, backend_10) == 0x48);
static_assert(offsetof(ClipRef, value_50) == 0x50);
static_assert(offsetof(ClipRef, value_58) == 0x58);

}  // namespace gt::world::b400
