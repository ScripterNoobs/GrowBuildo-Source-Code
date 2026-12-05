// Batch gt-0514 (index 513): world / tiles / rendering, 0x1408ad0a0..0x1408af1e9.
//
// Background layer classes (names from their GetName slots, vtable slot 7):
//   * Background_Warp  (vtable 0x140cc14b0): GetName 0x1408ad0a0, Render 0x1408ad440
//   * Background_Wolf  (vtable 0x140cc1460): GetName 0x1408ad0b0
//   * Background_Party (vtable 0x140cc1640): cell write 0x1408ad0c0, border fill
//     0x1408ad170, deleting destructor 0x1408af070 (object size 0xd8)
//   * Background_Snow  (vtable 0x140cc15f0): deleting destructor 0x1408af0e0 (0x88)
//   * Background_Undersea (vtable 0x140cc1500): deleting destructor 0x1408af180 (0x528)
// The base-class destructor (vtable 0x140cc01a0 via .refptr 0x140d08010) is
// inlined into each deleting destructor: it calls slot 0x28 of the owner at
// +0x08 with the u32 id at +0x10.
//
// Not converted here (listed as skipped in work/manifest/batch_513.json): the
// large FP render paths Background_Pagoda::DrawHill (0x1408ad7b0),
// Background_Undersea::Render (0x1408ade10), Background_Pagoda::Render
// (0x1408ae2c0) and Background_Spooky::DrawCloud (0x1408aec10).
//
// Translated from out/cache/text.dis (addresses) and the ida-full Hex-Rays
// output; float constants read from the original image (0x140ccad3c..0x140ccae50).
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // ~logic_error

// speculative devirtualisation targets (compared by address) and their clones
void sub_1404018a0();
void sub_140401e50();
void sub_140402710(void* self, std::uint64_t id, float x, float y, std::uint64_t scale, std::uint32_t a6,
                   std::uint32_t color, std::uint32_t a8);
void sub_140402ea0(void* self, std::uint64_t id, float x, float y, std::int32_t frame_x, std::int32_t frame_y,
                   std::uint64_t scale, std::uint32_t a8, std::uint32_t color, float a10, std::uint64_t a11,
                   std::uint32_t a12);
}

namespace gt::world {
namespace {

#define F(T, p, off) GB_FIELD(T, p, off)

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// __cxa_allocate_exception + std::logic_error(const char*) + __cxa_throw; the
// exception object is freed when the constructor throws (original landing pad).
[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

inline u32 F32Bits(float f) {
    u32 u;
    __builtin_memcpy(&u, &f, 4);
    return u;
}
inline u64 PackVec2(float x, float y) {
    return static_cast<u64>(F32Bits(x)) | (static_cast<u64>(F32Bits(y)) << 32);
}
// cvttss2si (32-bit)
inline i32 Cvtt32(float v) { return _mm_cvttss_si32(_mm_set_ss(v)); }

// Base-class (Background) destructor body: vtable 0x140cc01a0, then
// owner(+0x08)->slot 0x28(owner, id(+0x10)).
inline void BackgroundBaseDtor(void* self) {
    void* owner = F(void*, self, 0x08);
    u32 id = F(u32, self, 0x10);
    F(char*, self, 0x00) = GB_G(char*, 0x140d08010) + 0x10;
    GB_VCALL(void(void*, u32), owner, 0x28)(owner, id);
}

// Border-cell predicate shared by the three loops of 0x1408ad170.
inline bool PartyIsBorder(i32 x, i32 y, i32 border, i32 right, i32 bottom) {
    bool on_row = (border == y) || (y == bottom);
    if (border == x || x == right) {
        if (on_row && border <= x && x <= right) return true;
        return border <= y && y <= bottom;
    }
    return on_row && border <= x && x <= right;
}

}  // namespace

// ---- GetName (vtable slot 7) ------------------------------------------------

const char* BackgroundWarp_GetName() { return GB_GP(const char, 0x140cca099); }    // "Background_Warp"
const char* BackgroundWolf_GetName() { return GB_GP(const char, 0x140cca0a9); }    // "Background_Wolf"

// ---- Background_Party ---------------------------------------------------------
// layout: +0x74 u8 use_color, +0x78 u32 color, +0x7c i32 border,
//         +0x98 i32 width, +0x9c i32 height,
//         +0xa8/+0xb0/+0xb8 std::vector<u32> colors, +0xc0/+0xc8/+0xd0 std::vector<float> alpha

void BackgroundParty_SetCell(void* self, i32 row, i32 col) {
    i32 idx = row * F(i32, self, 0x98) + col;
    if (idx < 0) ThrowLogicError(GB_GP(const char, 0x140cca0c0));
    u8* alpha = F(u8*, self, 0xc0);
    u64 uidx = static_cast<u32>(idx);
    i64 alpha_n = (F(u8*, self, 0xc8) - alpha) >> 2;
    if (uidx >= static_cast<u64>(alpha_n)) ThrowLogicError(GB_GP(const char, 0x140cca0c0));
    u8* colors = F(u8*, self, 0xa8);
    i64 colors_n = (F(u8*, self, 0xb0) - colors) >> 2;
    if (uidx >= static_cast<u64>(colors_n)) ThrowLogicError(GB_GP(const char, 0x140cca0c0));
    if (F(u8, self, 0x74) != 0) F(u32, colors, uidx * 4) = F(u32, self, 0x78);
    F(u32, alpha, uidx * 4) = 0x3f800000u;  // 1.0f
}

void BackgroundParty_FillBorder(void* self) {
    i32 h = F(i32, self, 0x9c);
    if (h <= 0) return;
    u8* colors = F(u8*, self, 0xa8);
    u8* alpha = F(u8*, self, 0xc0);
    i64 alpha_bytes = F(u8*, self, 0xc8) - alpha;
    i64 colors_bytes = F(u8*, self, 0xb0) - colors;
    i32 border = F(i32, self, 0x7c);
    u8 use_color = F(u8, self, 0x74);
    i32 w = F(i32, self, 0x98);
    u64 alpha_n = static_cast<u64>(alpha_bytes >> 2);
    u64 colors_n = static_cast<u64>(colors_bytes >> 2);

    if (colors_bytes < 0 || alpha_bytes < 0) {
        // Negative vector sizes: every border cell is out of range.
        i32 bottom = h - 1 - border;
        i32 right = w - 1 - border;
        for (i32 y = 0; y < h; ++y) {
            if (w <= 0) continue;
            for (i32 x = 0; x != w; ++x)
                if (PartyIsBorder(x, y, border, right, bottom)) ThrowLogicError(GB_GP(const char, 0x140cca0c0));
        }
        return;
    }

    for (i32 y = 0;;) {
        if (w <= 0) return;
        for (i32 x = 0; x < w; ++x) {
            i32 bottom = h - 1 - border;
            i32 right = w - 1 - border;
            if (!PartyIsBorder(x, y, border, right, bottom)) continue;
            i32 idx = w * y + x;
            if (idx < 0) ThrowLogicError(GB_GP(const char, 0x140cca0c0));
            u64 uidx = static_cast<u32>(idx);
            if (uidx >= alpha_n || uidx >= colors_n) ThrowLogicError(GB_GP(const char, 0x140cca0c0));
            if (use_color != 0) {
                F(u32, colors, uidx * 4) = F(u32, self, 0x78);
                w = F(i32, self, 0x98);
                h = F(i32, self, 0x9c);
            }
            F(u32, alpha, uidx * 4) = 0x3f800000u;  // 1.0f
        }
        ++y;
        if (h <= y) return;
    }
}

void BackgroundParty_DeletingDtor(void* self) {
    u8* p = F(u8*, self, 0xc0);
    if (p != nullptr) sub_140af1ff0(p, static_cast<u64>(F(u8*, self, 0xd0) - p));
    p = F(u8*, self, 0xa8);
    if (p != nullptr) sub_140af1ff0(p, static_cast<u64>(F(u8*, self, 0xb8) - p));
    BackgroundBaseDtor(self);
    sub_140af1ff0(self, 0xd8);
}

// ---- Background_Snow ----------------------------------------------------------

void BackgroundSnow_DeletingDtor(void* self) {
    F(char*, self, 0x00) = GB_G(char*, 0x140d080a0) + 0x10;
    u8* p = F(u8*, self, 0x70);
    if (p != nullptr) sub_140af1ff0(p, static_cast<u64>(F(u8*, self, 0x80) - p));
    void* held = F(void*, self, 0x58);
    if (held != nullptr) {
        u32 id = F(u32, held, 0x10);
        void* mgr = F(void*, held, 0x08);
        GB_VCALL(void(void*), held, 0x08)(held);
        GB_VCALL(void(void*, u32), mgr, 0x18)(mgr, id);
    }
    void* surf = F(void*, self, 0x40);
    GB_VCALL(void(void*, u64, u32), surf, 0x38)(surf, F(u64, self, 0x48), F(u8, self, 0x50));
    BackgroundBaseDtor(self);
    sub_140af1ff0(self, 0x88);
}

// ---- Background_Undersea ------------------------------------------------------

void BackgroundUndersea_DeletingDtor(void* self) {
    F(char*, self, 0x00) = GB_G(char*, 0x140d08190) + 0x10;
    void* s1 = F(void*, self, 0x58);
    GB_VCALL(void(void*, u64, u32), s1, 0x38)(s1, F(u64, self, 0x60), F(u8, self, 0x68));
    void* s0 = F(void*, self, 0x40);
    GB_VCALL(void(void*, u64, u32), s0, 0x38)(s0, F(u64, self, 0x48), F(u8, self, 0x50));
    BackgroundBaseDtor(self);
    sub_140af1ff0(self, 0x528);
}

// ---- Background_Warp::Render --------------------------------------------------
// layout: +0x08 renderer, +0x18 float fade, +0x1c/+0x20 float screen w/h,
//         +0x40/+0x48 star surface + id, +0x58/+0x60 backdrop surface + id,
//         +0x70/+0x78 std::vector<WarpStar> (stride 0x20)

void BackgroundWarp_Render(void* self, void* /*unused rdx*/, float t) {
    float sx = F(float, self, 0x1c) * 0.03125f;
    float sy = F(float, self, 0x20) * 0.03125f;
    u64 scale = PackVec2(sx, sy);
    void* bg = F(void*, self, 0x58);
    auto slot = GB_VCALL(void(void*, u64, float, float, u64, u32, u32, u32, u32), bg, 0x60);
    u64 bg_id = F(u64, self, 0x60);
    if (reinterpret_cast<void*>(slot) == reinterpret_cast<void*>(&sub_1404018a0))
        sub_140402710(bg, bg_id, 0.0f, 0.0f, scale, 0u, 0xffffffffu, 0u);
    else
        slot(bg, bg_id, 0.0f, 0.0f, scale, 0u, 0xffffffffu, 0u, 0u);

    if (0.1f >= t) {
        alignas(16) u8 buf[16];
        void* r = F(void*, self, 0x08);
        GB_VCALL(void*(void*, void*), r, 0x90)(buf, r);
        r = F(void*, self, 0x08);
        GB_VCALL(void(void*, void*, u32), r, 0x80)(r, buf, 0x3f0901ffu);
        return;
    }

    float cnt_f = t * 200.0f;
    if (!(cnt_f != cnt_f)) {
        i32 cnt = 0x7fffffff;
        if (!(cnt_f >= 2147483648.0f)) cnt = Cvtt32(cnt_f);
        u8* stars = F(u8*, self, 0x70);
        u64 n = static_cast<u32>(cnt);
        i64 have = (F(u8*, self, 0x78) - stars) >> 5;
        if (static_cast<u64>(have) < n) ThrowLogicError(GB_GP(const char, 0x140cca138));
        u64 end = n << 5;
        u64 off = 0;
        for (;;) {
            u8* s = stars + off;
            i32 frame = F(i32, s, 0x00);
            float star_scale = F(float, s, 0x14);
            float f10 = F(float, s, 0x10);
            u32 color = F(u32, s, 0x1c);
            float y = F(float, s, 0x08);
            float x = F(float, s, 0x04);
            i32 fy = frame / 4;
            i32 fx = frame % 4;
            void* surf = F(void*, self, 0x40);
            auto draw = GB_VCALL(void(void*, u64, float, float, i32, i32, u64, u32, u32, float, u64, u32, u32, u32),
                                 surf, 0x78);
            u64 id = F(u64, self, 0x48);
            off += 0x20;
            if (reinterpret_cast<void*>(draw) == reinterpret_cast<void*>(&sub_140401e50))
                sub_140402ea0(surf, id, x, y, fx, fy, PackVec2(star_scale, star_scale), 1u, color, f10, 0u, 0u);
            else
                draw(surf, id, x, y, fx, fy, PackVec2(star_scale, star_scale), 1u, color, f10, 0u, 0u, 0u, 0u);
            if (off == end) break;
            stars = F(u8*, self, 0x70);
        }
    }

    float a = F(float, self, 0x18) * 255.0f;
    if (a != a) return;
    if (!(a >= 2147483648.0f)) {
        if (-2147483648.0f >= a) return;
        if (Cvtt32(a) <= 0) return;
    }
    alignas(16) u8 buf[16];
    void* r = F(void*, self, 0x08);
    GB_VCALL(void*(void*, void*), r, 0x90)(buf, r);
    float v = 255.0f * F(float, self, 0x18);
    r = F(void*, self, 0x08);
    u32 rgba;
    if (v != v)
        rgba = 0xffffff00u;
    else if (v >= 2147483648.0f)
        rgba = 0x7ffffeffu;
    else if (-2147483648.0f >= v)
        rgba = 0x7fffff00u;
    else
        rgba = static_cast<u32>(Cvtt32(v)) - 0x100u;
    GB_VCALL(void(void*, void*, u32), r, 0x80)(r, buf, rgba);
    r = F(void*, self, 0x08);
    i32 dt = GB_VCALL(i32(void*), r, 0x98)(r);
    F(float, self, 0x18) = static_cast<float>(dt) / -1000.0f + F(float, self, 0x18);
}

#undef F

}  // namespace gt::world

GB_HOOK(0x1408ad0a0, gt::world::BackgroundWarp_GetName)
GB_HOOK(0x1408ad0b0, gt::world::BackgroundWolf_GetName)
GB_HOOK(0x1408ad0c0, gt::world::BackgroundParty_SetCell)
GB_HOOK(0x1408ad170, gt::world::BackgroundParty_FillBorder)
GB_HOOK(0x1408ad440, gt::world::BackgroundWarp_Render)
GB_HOOK(0x1408af070, gt::world::BackgroundParty_DeletingDtor)
GB_HOOK(0x1408af0e0, gt::world::BackgroundSnow_DeletingDtor)
GB_HOOK(0x1408af180, gt::world::BackgroundUndersea_DeletingDtor)
