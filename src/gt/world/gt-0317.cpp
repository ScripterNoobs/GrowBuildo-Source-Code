// Batch gt-0317 (index 316): gt-app functions 0x1404bff40 .. 0x1404c1398.
//
// Pre-conversion pass. Translated from rebuild-asm/text/chunks/1404b5c60.asm,
// cross-checked with the ida-full Hex-Rays output:
//   * 0x1404bff40 std::function _M_manager of a locally stored 16-byte
//     trivially copyable functor (typeinfo at 0x140c6a410),
//   * 0x1404bff80 the matching invoker: draws an item (vector of 0x118-byte
//     records at owner+8) centred inside a rect and bumps a counter,
//   * 0x1404c0070 chunked glTexSubImage2D upload ("texture padding ..."),
//   * 0x1404c0260 / 0x1404c0a80 GL_VIEWPORT framebuffer -> <dir>/<name>.tga
//     captures (GT_CRAFTING_CAPTURE_DIR / GT_DAILYCASE_CAPTURE_DIR) with an
//     inlined std::ofstream (original vtables / VTT),
//   * 0x1404c0a20 "throw std::runtime_error(msg) unless ok",
//   * 0x1404c1210 / 0x1404c12a0 inlined destructors of std::string members.
//
// Hex-Rays notes (verified against the asm):
//   * 0x1404bff80 calls sub_1402c8710 with a float 4th argument in xmm3
//     (min(dx,dy) / 32) and a byte-rotated colour on the stack; Hex-Rays
//     dropped both.  The invoker also takes a 4th pointer argument (colour).
//   * 0x1404c0260 computes the pixel buffer size in 32 bits; 0x1404c0a80 in
//     64 bits with a vector max_size check.
//   * In 0x1404bff40 the typeinfo address is 0x140c6a410 (lea), not the
//     off_ array element Hex-Rays prints.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_316_types.hpp"

using gt::enet::RawString;
using gt::world::b316::Rec108;
using gt::world::b316::Strings4;
using gt::world::b316::VecRec108;
using gt::world::b316::VecU32;

extern "C" {
// runtime (original instances)
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void sub_140abd5c0(void* exc, const char* what);                      // std::runtime_error(const char*)
void sub_140abd840(void* exc);                                        // ~runtime_error()
void sub_140aa9170(void* exc, const char* what);                      // std exception ctor (typeinfo via 0x140d06a50)
void sub_140aa92d0(void* exc);                                        // its destructor
[[noreturn]] void sub_140b99a30(const char* what);                    // std::__throw_length_error
void sub_140acf650(RawString* s);                                     // basic_string::_M_dispose
void sub_140075c40(RawString* s, const char* lit, void* alloc);      // basic_string(const char*, const alloc&)
RawString* sub_140ad2390(RawString* s, const char* p, std::uint64_t n);  // basic_string::_M_append
void sub_140ae79c0(void* ios_base);                                   // ios_base::ios_base()
void sub_140ae7a60(void* ios_base);                                   // ios_base::~ios_base()
void sub_140ae89c0(void* ios, void* sb);                              // basic_ios::init
void sub_140ae8be0(void* ios, std::uint32_t state);                   // basic_ios::clear
void sub_140ab24b0(void* fb);                                         // basic_filebuf::basic_filebuf()
void sub_140ab2890(void* fb);                                         // basic_filebuf::~basic_filebuf()
void* sub_140ab0a60(void* fb, const char* path, std::uint32_t mode);  // basic_filebuf::open
void* sub_140ab0eb0(void* fb);                                        // basic_filebuf::close
void sub_140aa7310(void* f);                                          // __basic_file<char>::~__basic_file()
void sub_140ace280(void* loc);                                        // locale::~locale()
void sub_140ac0ba0(void* ofs);                                        // basic_ofstream::~basic_ofstream()
void sub_140a8bc70(void* os, const void* p, std::int64_t n);          // ostream::write
char* getenv(const char* name);                                       // import (thunk 0x1409e1638)

// original code
void sub_1405e3160();
void sub_1402c8710(void* owner, std::uint32_t index, float* pos, float scale, std::uint32_t color,
                   std::int32_t flag);
void sub_1404c0a20(std::uint8_t ok, const char* msg);  // this file
}

namespace gt::world {
namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

template <class Fn>
struct OnUnwind {
    Fn fn;
    bool armed = true;
    ~OnUnwind() {
        if (armed) fn();
    }
};
template <class Fn>
OnUnwind(Fn) -> OnUnwind<Fn>;

// __cxa_allocate_exception + ctor (freeing the object if the ctor throws) +
// __cxa_throw, as emitted for `throw E(msg)`.
[[noreturn]] void ThrowStd(void (*ctor)(void*, const char*), const char* msg, void* tinfo, void* dtor) {
    void* e = sub_140af2120(16);
    try {
        ctor(e, msg);
    } catch (...) {
        sub_140af2410(e);
        throw;
    }
    sub_140af2760(e, tinfo, dtor);
}

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    ThrowStd(&sub_140abd5c0, msg, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// Inline basic_string move construction (local buffer copies (len+1)&0x3f bytes).
inline void StrMoveConstruct(RawString* d, RawString* s) {
    d->p = d->buf;
    if (s->p != s->buf) {
        d->p = s->p;
        d->cap = s->cap;
    } else {
        u32 n = static_cast<u32>(s->n + 1) & 0x3f;
        for (u32 i = 0; i < n; ++i) d->buf[i] = s->buf[i];
    }
    d->n = s->n;
    s->p = s->buf;
    s->buf[0] = 0;
    s->n = 0;
}

// Inline basic_string destructor.
inline void StrDestroy(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// ---------------------------------------------------------------------------
// Inline std::ofstream (0x1e0 bytes): ostream vptr +0, basic_filebuf +8
// (locale +0x40, __basic_file +0x50), virtual base basic_ios +0xd8
// (state +0xf8 = ios+0x20).
constexpr std::uintptr_t kIos = 0xd8;

inline std::uintptr_t VbOff(const char* vptr) {
    return static_cast<std::uintptr_t>(*reinterpret_cast<const i64*>(vptr - 0x18));
}

inline void OfsIosDtor(char* S) {
    F<char*>(S, kIos) = GB_G(char*, 0x140d092a0) + 0x10;
    sub_140ae7a60(S + kIos);
}

inline void OfsOstreamPartDtor(char* S, char* v1, char* v2) {
    F<char*>(S, 0) = v1;
    F<char*>(S, VbOff(v1)) = v2;
}

void OfsConstruct(char* S, const char* path, u32 mode) {
    sub_140ae79c0(S + kIos);
    F<u16>(S, 0x1b8) = 0;
    F<u64>(S, 0x1c0) = 0;
    F<u64>(S, 0x1c8) = 0;
    F<u64>(S, 0x1d0) = 0;
    F<u64>(S, 0x1d8) = 0;
    F<char*>(S, kIos) = GB_G(char*, 0x140d092a0) + 0x10;
    char** vtt = GB_G(char**, 0x140d07df0);
    char* v1 = vtt[1];
    char* v2 = vtt[2];
    F<u64>(S, 0x1b0) = 0;
    F<char*>(S, 0) = v1;
    F<char*>(S, VbOff(v1)) = v2;
    try {
        sub_140ae89c0(S + VbOff(v1), nullptr);
    } catch (...) {
        OfsIosDtor(S);
        throw;
    }
    char* vt = GB_G(char*, 0x140d08ef0);
    F<char*>(S, 0) = vt + 0x18;
    F<char*>(S, kIos) = vt + 0x40;
    try {
        sub_140ab24b0(S + 8);
    } catch (...) {
        OfsOstreamPartDtor(S, v1, v2);
        OfsIosDtor(S);
        throw;
    }
    try {
        sub_140ae89c0(S + kIos, S + 8);
        void* r = sub_140ab0a60(S + 8, path, mode);
        char* io = S + VbOff(F<char*>(S, 0));
        if (r != nullptr)
            sub_140ae8be0(io, 0);
        else
            sub_140ae8be0(io, F<u32>(io, 0x20) | 4);
    } catch (...) {
        sub_140ab2890(S + 8);
        OfsOstreamPartDtor(S, v1, v2);
        OfsIosDtor(S);
        throw;
    }
}

// Inline ~basic_ofstream (normal path).
void OfsDestroy(char* S) {
    char* vt = GB_G(char*, 0x140d08ef0);
    F<char*>(S, 0) = vt + 0x18;
    F<char*>(S, 8) = GB_G(char*, 0x140d08e90) + 0x10;
    F<char*>(S, kIos) = vt + 0x40;
    try {
        sub_140ab0eb0(S + 8);
    } catch (...) {
    }
    sub_140aa7310(S + 0x50);
    F<char*>(S, 8) = GB_G(char*, 0x140d08f30) + 0x10;
    sub_140ace280(S + 0x40);
    char** vtt = GB_G(char**, 0x140d07df0);
    OfsOstreamPartDtor(S, vtt[1], vtt[2]);
    OfsIosDtor(S);
}

using GetIntegervFn = void (*)(u32, std::int32_t*);
using ReadPixelsFn = void (*)(std::int32_t, std::int32_t, std::int32_t, std::int32_t, u32, u32, void*);
using TexSubImage2DFn = void (*)(u32, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t, u32, u32,
                                 const void*);
using GetErrorFn = u32 (*)();

// <dir>/<name>.tga path construction (std::string(dir) + "/" + name + ".tga")
// followed by the ofstream construction (ios::out | ios::binary).
void OpenTga(char* ofs, const char* dir, const char* name, u64 name_len) {
    RawString s0, s1, s2, s3;
    char alloc;
    sub_140075c40(&s0, dir, &alloc);
    OnUnwind g0{[&] { sub_140acf650(&s0); }};
    if (s0.n == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140c683c4));  // "basic_string::append"
    RawString* r = sub_140ad2390(&s0, GB_GP(const char, 0x140c683d9), 1);               // "/"
    StrMoveConstruct(&s1, r);
    OnUnwind g1{[&] { sub_140acf650(&s1); }};
    if (0x7ffffffffffffffeull - s1.n < name_len) sub_140b99a30(GB_GP(const char, 0x140c683c4));
    r = sub_140ad2390(&s1, name, name_len);
    StrMoveConstruct(&s2, r);
    OnUnwind g2{[&] { sub_140acf650(&s2); }};
    if (s2.n + 0x8000000000000005ull <= 3) sub_140b99a30(GB_GP(const char, 0x140c683c4));
    r = sub_140ad2390(&s2, GB_GP(const char, 0x140c683db), 4);  // ".tga"
    StrMoveConstruct(&s3, r);
    OnUnwind g3{[&] { sub_140acf650(&s3); }};
    OfsConstruct(ofs, s3.p, 0x14);
    g3.armed = false;
    g2.armed = false;
    g1.armed = false;
    g0.armed = false;
    StrDestroy(&s3);
    StrDestroy(&s2);
    StrDestroy(&s1);
    StrDestroy(&s0);
}

// 18-byte uncompressed true-colour TGA header + BGR pixel stream.
void WriteTga(char* ofs, const u8* pixels, u64 size, u32 w, u32 h) {
    alignas(16) u8 hdr[0x12];
    std::memset(hdr, 0, sizeof(hdr));
    hdr[2] = 2;
    hdr[0xc] = static_cast<u8>(w);
    hdr[0xd] = static_cast<u8>(w >> 8);
    hdr[0xe] = static_cast<u8>(h);
    hdr[0xf] = static_cast<u8>(h >> 8);
    hdr[0x10] = 0x18;
    sub_140a8bc70(ofs, hdr, 0x12);
    if (size != 0) {
        u64 i = 0;
        do {
            u8 bgr[3];
            bgr[0] = pixels[i + 2];
            bgr[1] = pixels[i + 1];
            bgr[2] = pixels[i];
            sub_140a8bc70(ofs, bgr, 3);
            i += 4;
        } while (i < size);
    }
}

}  // namespace

// 0x1404bff40: std::function _M_manager for a locally stored 16-byte functor.
bool FunctorManager_1404bff40(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140c6a410);  // typeinfo of the functor
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 16);
    }
    return false;
}

// 0x1404bff80: functor invoker. functor = {owner, u32* counter}; draws the
// item `*index` (owner+8 vector of 0x118-byte records) centred in rect.
bool DrawItemInRect_1404bff80(void** functor, const u32* index, const float* rect, const u32* color) {
    u32 idx = *index;
    if (idx == 0) return false;
    char* owner = static_cast<char*>(functor[0]);
    u64 count = static_cast<u64>((F<char*>(owner, 0x10) - F<char*>(owner, 8)) >> 3) * 0xaf8af8af8af8af8bull;
    if (static_cast<u64>(idx) >= count) return false;
    float x0 = rect[0];
    float y0 = rect[1];
    float dx = rect[2] - x0;
    float dy = rect[7] - y0;
    u32 c = __builtin_bswap32(*color);
    c = (c << 8) | (c >> 24);
    float m = (dy < dx) ? dy : dx;  // minss
    float scale = m * 0.03125f;
    float s = 32.0f * scale;
    alignas(8) float pos[2];
    pos[0] = (dx - s) * 0.5f + x0;
    pos[1] = (dy - s) * 0.5f + y0;
    sub_1402c8710(owner, idx, pos, scale, c, 0);
    ++*static_cast<u32*>(functor[1]);
    return true;
}

// 0x1404c0070: uploads a (w x h) RGBA region at (x, y) in strips whose pixel
// count fits the staging buffer `buf` (u32 per pixel).
void TexturePaddingUpload_1404c0070(std::int32_t x, std::int32_t y, std::int32_t w, std::int32_t h, VecU32* buf) {
    if (w == 0 || h == 0) return;
    u64 cap = static_cast<u64>(reinterpret_cast<char*>(buf->end) - reinterpret_cast<char*>(buf->begin)) >> 2;
    if (cap == 0)
        ThrowStd(&sub_140aa9170, GB_GP(const char, 0x140c68340), GB_G(void*, 0x140d06a50),  // "texture padding work budget exhausted"
                 reinterpret_cast<void*>(&sub_140aa92d0));
    std::int32_t col = 0;
    if (w <= 0) return;
    u64 width;
    for (;;) {
        width = static_cast<u32>(w - col);
        if (width > cap) width = cap;
        if (h > 0) break;
        col += static_cast<std::int32_t>(width);
        if (w <= col) return;
    }
    TexSubImage2DFn tex = GB_G(TexSubImage2DFn, 0x140df4ee8);  // glTexSubImage2D (IAT)
    for (;;) {
        u64 q = cap / width;
        u64 rows = 1;
        if (q != 0) rows = q;
        std::int32_t xoff = x + col;
        std::int32_t row = 0;
        do {
            u64 height = static_cast<u32>(h - row);
            if (height > rows) height = rows;
            tex(0xde1, 0, xoff, y + row, static_cast<std::int32_t>(width), static_cast<std::int32_t>(height), 0x1908,
                0x1401, buf->begin);
            if (GB_G(GetErrorFn, 0x140df4e28)() != 0)
                ThrowRuntimeError(GB_GP(const char, 0x140c68366));  // "texture padding upload failed"
            row += static_cast<std::int32_t>(height);
        } while (h > row);
        col += static_cast<std::int32_t>(width);
        if (w <= col) return;
        width = static_cast<u32>(w - col);
        if (width > cap) width = cap;
    }
}

}  // namespace gt::world

namespace gt::inventory {

using namespace gt::world;  // helpers above live in gt::world's anonymous namespace

// 0x1404c0260: if GT_CRAFTING_CAPTURE_DIR is set, dumps the GL viewport as
// <dir>/<name>.tga.
void CaptureCraftingFramebuffer_1404c0260(const char* name) {
    const char* dir = getenv(GB_GP(const char, 0x140c68384));  // "GT_CRAFTING_CAPTURE_DIR"
    if (dir == nullptr || dir[0] == 0) return;
    sub_1405e3160();
    alignas(16) std::int32_t vp[4] = {0, 0, 0, 0};
    GB_G(GetIntegervFn, 0x140df4e38)(0xba2, vp);  // glGetIntegerv(GL_VIEWPORT)
    u32 w = static_cast<u32>(vp[2]);
    u32 h = static_cast<u32>(vp[3]);
    if (w == 0 || h == 0 || w > 0x4000 || h > 0x4000)
        ThrowRuntimeError(GB_GP(const char, 0x140c683a0));  // "crafting capture dimensions invalid"
    u64 size = static_cast<u32>(w * h * 4);
    u8* pixels = static_cast<u8*>(sub_140af2030(size));
    pixels[0] = 0;
    std::memset(pixels + 1, 0, size - 1);
    OnUnwind gp{[&] { sub_140af1ff0(pixels, size); }};
    GB_G(ReadPixelsFn, 0x140df4eb0)(vp[0], vp[1], static_cast<std::int32_t>(w), static_cast<std::int32_t>(h), 0x1908,
                                    0x1401, pixels);  // glReadPixels(GL_RGBA, GL_UNSIGNED_BYTE)
    alignas(16) char ofs[0x1e0];
    OpenTga(ofs, dir, name, std::strlen(name));
    OnUnwind go{[&] { sub_140ac0ba0(ofs); }};
    WriteTga(ofs, pixels, size, w, h);  // size != 0 here (w, h >= 1)
    if ((F<u8>(ofs, 0xf8) & 5) != 0)
        ThrowRuntimeError(GB_GP(const char, 0x140c683e0));  // "crafting native framebuffer capture failed"
    go.armed = false;
    OfsDestroy(ofs);
    gp.armed = false;
    sub_140af1ff0(pixels, size);
}

// 0x1404c0a20: throws std::runtime_error(msg) unless ok.
void RequireOrThrow_1404c0a20(std::uint8_t ok, const char* msg) {
    if (ok != 0) return;
    ThrowRuntimeError(msg);
}

// 0x1404c0a80: if GT_DAILYCASE_CAPTURE_DIR is set, dumps the GL viewport as
// <dir>/<name>.tga (name is a std::string).
void CaptureDailyCaseFramebuffer_1404c0a80(const RawString* name) {
    const char* dir = getenv(GB_GP(const char, 0x140c6840b));  // "GT_DAILYCASE_CAPTURE_DIR"
    if (dir == nullptr || dir[0] == 0) return;
    sub_1405e3160();
    alignas(16) std::int32_t vp[4] = {0, 0, 0, 0};
    GB_G(GetIntegervFn, 0x140df4e38)(0xba2, vp);  // glGetIntegerv(GL_VIEWPORT)
    u32 w = static_cast<u32>(vp[2]);
    u32 h = static_cast<u32>(vp[3]);
    u8 ok = (w != 0) & (h != 0);
    if (ok != 0) ok = (w <= 0x4000) & (h <= 0x4000);
    sub_1404c0a20(ok, GB_GP(const char, 0x140c68428));  // "dailycase framebuffer dimensions invalid"
    u64 size = static_cast<u64>(w) * static_cast<u64>(h);
    size <<= 2;
    if (static_cast<i64>(size) < 0)
        sub_140b99a30(GB_GP(const char, 0x140c68458));  // "cannot create std::vector larger than max_size()"
    u8* pixels = nullptr;
    if (size != 0) {
        pixels = static_cast<u8*>(sub_140af2030(size));
        pixels[0] = 0;
        std::memset(pixels + 1, 0, size - 1);
    }
    OnUnwind gp{[&] {
        if (pixels != nullptr) sub_140af1ff0(pixels, size);
    }};
    GB_G(ReadPixelsFn, 0x140df4eb0)(vp[0], vp[1], static_cast<std::int32_t>(w), static_cast<std::int32_t>(h), 0x1908,
                                    0x1401, pixels);  // glReadPixels(GL_RGBA, GL_UNSIGNED_BYTE)
    alignas(16) char ofs[0x1e0];
    OpenTga(ofs, dir, name->p, name->n);
    OnUnwind go{[&] { sub_140ac0ba0(ofs); }};
    WriteTga(ofs, pixels, size, w, h);
    sub_1404c0a20((F<u8>(ofs, 0xf8) & 5) == 0,
                  GB_GP(const char, 0x140c68490));  // "dailycase framebuffer capture failed"
    go.armed = false;
    OfsDestroy(ofs);
    gp.armed = false;
    if (pixels != nullptr) sub_140af1ff0(pixels, size);
}

}  // namespace gt::inventory

namespace gt::world {

// 0x1404c1210: destroys the four std::string members of a Strings4.
void DestroyStrings4_1404c1210(Strings4* o) {
    StrDestroy(&o->s80);
    StrDestroy(&o->s60);
    StrDestroy(&o->s40);
    StrDestroy(&o->s18);
}

// 0x1404c12a0: std::vector<Rec108>::~vector.
void DestroyVecRec108_1404c12a0(VecRec108* v) {
    Rec108* end = v->end;
    Rec108* it = v->begin;
    if (end != it) {
        do {
            StrDestroy(&it->sc8);
            StrDestroy(&it->sa8);
            StrDestroy(&it->s88);
            StrDestroy(&it->s60);
            StrDestroy(&it->s28);
            ++it;
        } while (end != it);
        it = v->begin;
    }
    if (it != nullptr)
        sub_140af1ff0(it, static_cast<u64>(reinterpret_cast<char*>(v->cap) - reinterpret_cast<char*>(it)));
}

}  // namespace gt::world

GB_HOOK(0x1404bff40, gt::world::FunctorManager_1404bff40)
GB_HOOK(0x1404bff80, gt::world::DrawItemInRect_1404bff80)
GB_HOOK(0x1404c0070, gt::world::TexturePaddingUpload_1404c0070)
GB_HOOK(0x1404c0260, gt::inventory::CaptureCraftingFramebuffer_1404c0260)
GB_HOOK(0x1404c0a20, gt::inventory::RequireOrThrow_1404c0a20)
GB_HOOK(0x1404c0a80, gt::inventory::CaptureDailyCaseFramebuffer_1404c0a80)
GB_HOOK(0x1404c1210, gt::world::DestroyStrings4_1404c1210)
GB_HOOK(0x1404c12a0, gt::world::DestroyVecRec108_1404c12a0)
