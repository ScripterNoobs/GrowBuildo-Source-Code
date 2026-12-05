// Batch gt-0497 (index 496): world / tiles / rendering, 0x140849a60 .. 0x14084e9a0.
//
// Converted (translated from the objdump of out/base.exe, Hex-Rays only as a
// hint because every function carries JUMPOUT/warnings):
//   0x14084aba0  lambda invoker: loads "interface/flags/game_icons.rttex" through
//                the resource manager, binds it 16x16, advances two float
//                cursors by 16 * (size from an owner callback) and submits a
//                draw record; "Error loading team icons" on failure.
//   0x14084b000  lambda invoker: builds a draw record (position = sum of two
//                vec2) and pushes it through the std::function at +0x130 of the
//                renderer, then increments a counter (+0x10) of the third capture.
//   0x14084b0e0  WorldTileMap tile accessor (bounds-checked, vector::at).
//   0x14084b1b0  Tile::AcceptsSteam-style predicate (string evidence
//                "Tile::AcceptsSteam provider unavailable").
//   0x14084b4c0  tile item/flag predicate (foreground/background item id match).
// Deferred: 0x140849a60, 0x14084a4c0, 0x14084b5f0, 0x14084e9a0 (see manifest).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_496_types.hpp"

extern "C" {
// runtime
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                   // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                     // ~logic_error
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);           // std::__throw_out_of_range_fmt
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // basic_string::_M_create
void sub_140acf650(void* str);                                   // basic_string::~basic_string
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)

// original code
std::uint8_t* sub_14084b0e0(gt::batch496::WorldTileMap* map, std::int32_t x, std::int32_t y);
void* sub_140348ff0(void* mgr, void* p);
void sub_1405d4b90(void* p, std::int32_t flag);
// devirtualisation targets compared by address
void sub_140343590();
void sub_140349c30();
void sub_140343a90();
void sub_140343500();
}

namespace gt::world {
namespace {

using gt::batch496::Tile;
using gt::batch496::WorldTileMap;

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// "WorldTileMap tile storage unavailable"
[[noreturn]] void ThrowTileStorage() { ThrowLogicError(GB_GP(const char, 0x140cc29c0)); }

// GCC std::__cxx11::string layout (SSO).
struct RawStr {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(RawStr) == 0x20);

// Runs the out-of-line std::string destructor on unwinding (original landing pads).
struct StrGuard {
    RawStr* s;
    ~StrGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

inline void DisposeInline(RawStr* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

using U64Fn = std::uint64_t (*)(void*);  // vtable slot 0x28 / std::function invoker
using StrFn = void (*)(RawStr*, void*, RawStr*);
using TexFn = void* (*)(void*, RawStr*);
using PushFn = void (*)(void*, void*);
using IntFn = std::int32_t (*)(void*);

// Owner vtable slot 0x28 (devirtualised to the std::function at +0x158 when the
// slot is 0x140343500); returns a packed vec2 in rax.
std::uint64_t OwnerSize(std::uint8_t* o) {
    auto fn = GB_VCALL(std::uint64_t(void*), o, 0x28);
    if (reinterpret_cast<void*>(fn) == reinterpret_cast<void*>(&sub_140343500)) {
        if (GB_FIELD(void*, o, 0x168) == nullptr) sub_140b99cb0();
        return GB_FIELD(U64Fn, o, 0x170)(o + 0x158);
    }
    return fn(o);
}

inline float LoF(std::uint64_t v) {
    float f;
    std::uint32_t u = static_cast<std::uint32_t>(v);
    std::memcpy(&f, &u, 4);
    return f;
}
inline float HiF(std::uint64_t v) {
    float f;
    std::uint32_t u = static_cast<std::uint32_t>(v >> 32);
    std::memcpy(&f, &u, 4);
    return f;
}

}  // namespace

// 0x14084aba0: lambda invoker, captures (rcx) = array of pointers.
std::uint64_t TeamIconsDraw_14084aba0(void** caps) {
    std::uint8_t* mgr = **reinterpret_cast<std::uint8_t***>(caps[0]);
    void* vfn_d0 = reinterpret_cast<void*>(GB_VCALL(void*(void*, void*, int), mgr, 0xd0));
    void* vfn_d8 = reinterpret_cast<void*>(GB_VCALL(void(void*, void*, void*), mgr, 0xd8));

    RawStr path;
    path.p = path.buf;
    std::uint64_t cap = 0x20;
    path.p = sub_140ad2550(&path, &cap, 0);
    path.cap = cap;
    std::memcpy(path.p, "interface/flags/game_icons.rttex", 32);
    path.p[cap] = 0;
    path.len = cap;

    std::uint8_t* tex;
    {
        StrGuard g_path{&path};
        RawStr full;
        if (vfn_d8 == reinterpret_cast<void*>(&sub_140343590)) {
            if (GB_FIELD(void*, mgr, 0x1f0) == nullptr) sub_140b99cb0();
            GB_FIELD(StrFn, mgr, 0x1f8)(&full, mgr + 0x1e0, &path);
        } else {
            reinterpret_cast<void (*)(RawStr*, void*, RawStr*)>(vfn_d8)(&full, mgr, &path);
        }
        StrGuard g_full{&full};
        if (vfn_d0 == reinterpret_cast<void*>(&sub_140349c30)) {
            if (GB_FIELD(void*, mgr, 0x1d0) == nullptr) sub_140b99cb0();
            void* r = GB_FIELD(TexFn, mgr, 0x1d8)(mgr + 0x1c0, &full);
            tex = static_cast<std::uint8_t*>(sub_140348ff0(mgr, r));
        } else {
            tex = static_cast<std::uint8_t*>(
                reinterpret_cast<void* (*)(void*, RawStr*, int)>(vfn_d0)(mgr, &full, 0));
        }
        g_full.s = nullptr;
        g_path.s = nullptr;
        DisposeInline(&full);
        DisposeInline(&path);
    }

    std::uint8_t* gfx = static_cast<std::uint8_t*>(caps[1]);
    if (tex == nullptr) {
        // "Error loading team icons" (tail call)
        return GB_VCALL(std::uint64_t(void*, const char*, int, int), gfx, 0xe0)(
            gfx, GB_GP(const char, 0x140cc29a0), 0, 0);
    }

    GB_VCALL(void(void*, void*, int, int), gfx, 0xe8)(gfx, tex, 16, 16);
    gfx = static_cast<std::uint8_t*>(caps[1]);
    auto vfn_f0 = GB_VCALL(void(void*, void*, int), gfx, 0xf0);
    if (reinterpret_cast<void*>(vfn_f0) == reinterpret_cast<void*>(&sub_140343a90)) {
        // inline std::map<void*, T*> lookup: header +0x498, root +0x4a0
        std::uint8_t* node = GB_FIELD(std::uint8_t*, gfx, 0x4a0);
        if (node != nullptr) {
            std::uint8_t* hdr = gfx + 0x498;
            std::uint8_t* best = hdr;
            do {
                std::uint8_t* l = GB_FIELD(std::uint8_t*, node, 0x10);
                std::uint8_t* r = GB_FIELD(std::uint8_t*, node, 0x18);
                if (reinterpret_cast<std::uint64_t>(GB_FIELD(void*, node, 0x20)) >=
                    reinterpret_cast<std::uint64_t>(tex)) {
                    best = node;
                    node = l;
                } else {
                    node = r;
                }
            } while (node != nullptr);
            if (hdr != best && reinterpret_cast<std::uint64_t>(tex) >=
                                   reinterpret_cast<std::uint64_t>(GB_FIELD(void*, best, 0x20))) {
                void* v = GB_FIELD(void*, best, 0x28);
                if (v != nullptr) sub_1405d4b90(v, 0);
            }
        }
    } else {
        vfn_f0(gfx, tex, 0);
    }

    float* px = static_cast<float*>(caps[2]);
    *px = *static_cast<float*>(caps[3]);
    std::uint64_t s1 = OwnerSize(*static_cast<std::uint8_t**>(caps[4]));
    float* py = static_cast<float*>(caps[5]);
    *py = *static_cast<float*>(caps[6]);
    std::uint64_t s2 = OwnerSize(*static_cast<std::uint8_t**>(caps[4]));

    const float k = GB_G(float, 0x140cc2c80);  // 16.0f
    float x = LoF(s1) * k + *px;
    *px = x;
    float y = HiF(s2) * k + *py;
    *py = y;

    void** c7 = static_cast<void**>(caps[7]);
    alignas(16) std::uint8_t rec[0x40];
    std::memset(rec + 0x08, 0, 0x38);
    std::memcpy(rec + 0x00, &tex, 8);
    std::int32_t c8 = *static_cast<std::uint8_t*>(caps[8]);
    std::memcpy(rec + 0x14, &c8, 4);
    std::int32_t v28 = *static_cast<std::int32_t*>(c7[0]);
    rec[0x3a] = 1;
    std::memcpy(rec + 0x28, &v28, 4);
    float xr = *px;
    std::memcpy(rec + 0x0c, &xr, 4);
    std::memcpy(rec + 0x10, &y, 4);
    rec[0x38] = *static_cast<std::uint8_t*>(c7[1]);
    std::uint64_t s3 = OwnerSize(*static_cast<std::uint8_t**>(c7[2]));
    std::memcpy(rec + 0x1c, &s3, 8);
    std::uint64_t k64 = 0xffffffff00000001ull;
    std::memcpy(rec + 0x24, &k64, 8);
    rec[0x38] = 0;
    rec[0x3a] = 0;
    std::uint8_t* sink = *static_cast<std::uint8_t**>(caps[9]);
    return GB_VCALL(std::uint64_t(void*, void*), sink, 0x168)(sink, rec);
}

// 0x14084b000: lambda invoker pushing a draw record through a std::function.
void* PushDrawRecord_14084b000(void*** caps, std::uint64_t a2, std::int32_t a3, std::int32_t a4,
                               float a5, float a6, std::int32_t a7, float a8) {
    float** pts = reinterpret_cast<float**>(*caps);
    float* p1 = pts[1];
    float* p0 = pts[0];
    alignas(16) std::uint8_t rec[0x38];
    std::memset(rec + 0x10, 0, 0x28);
    std::memcpy(rec + 0x00, &a2, 8);
    float x = p1[0] + p0[0];
    std::memcpy(rec + 0x08, &a3, 4);
    float y = p1[1] + p0[1];
    std::memcpy(rec + 0x0c, &a4, 4);
    std::int32_t one = 1;
    std::memcpy(rec + 0x20, &one, 4);
    std::memcpy(rec + 0x24, &a7, 4);
    std::uint8_t* r = reinterpret_cast<std::uint8_t*>(caps[1]);
    std::memcpy(rec + 0x10, &x, 4);
    std::memcpy(rec + 0x14, &y, 4);
    std::memcpy(rec + 0x18, &a5, 4);
    std::memcpy(rec + 0x1c, &a6, 4);
    std::memcpy(rec + 0x28, &a8, 4);
    if (GB_FIELD(void*, r, 0x140) == nullptr) sub_140b99cb0();
    GB_FIELD(PushFn, r, 0x148)(r + 0x130, rec);
    std::uint8_t* c2 = reinterpret_cast<std::uint8_t*>(caps[2]);
    GB_FIELD(std::int32_t, c2, 0x10) += 1;
    return c2;
}

// 0x14084b0e0: WorldTileMap tile at (x, y), nullptr when out of the map.
Tile* WorldTileMap_GetTile(WorldTileMap* map, std::int32_t x, std::int32_t y) {
    if ((x | y) < 0) return nullptr;
    std::int32_t w = map->width;
    if (x >= w || y >= map->height) return nullptr;
    auto* vec = map->storage;
    if (vec == nullptr) ThrowTileStorage();
    std::uint64_t idx = static_cast<std::uint64_t>(static_cast<std::uint32_t>(y)) *
                            static_cast<std::uint64_t>(static_cast<std::uint32_t>(w)) +
                        static_cast<std::uint64_t>(static_cast<std::uint32_t>(x));
    std::uint64_t size = static_cast<std::uint64_t>(static_cast<std::int64_t>(vec->end - vec->begin) >> 3) *
                         0xef7bdef7bdef7bdfull;
    if (idx >= size)
        sub_140b99ad0(GB_GP(const char, 0x140cc29e8), idx, size);  // vector::_M_range_check
    return reinterpret_cast<Tile*>(vec->begin + idx * 0xf8);
}

namespace {
inline bool AcceptsDefault(const std::uint8_t* t, std::uint32_t fg, std::int32_t a4) {
    std::uint32_t f = static_cast<std::uint8_t>(t[0x1b] >> 2);
    return ((f & static_cast<std::uint32_t>(fg == 0x13aa)) | static_cast<std::uint32_t>(fg == static_cast<std::uint32_t>(a4))) & 1;
}
}  // namespace

// 0x14084b1b0: self +0x00 WorldTileMap*, +0x28 std::function<int()> steam provider.
bool Tile_AcceptsSteam_14084b1b0(std::uint8_t* self, std::int32_t x, std::int32_t y, std::int32_t item,
                                 std::int32_t mode) {
    std::uint8_t* t = sub_14084b0e0(GB_FIELD(WorldTileMap*, self, 0), x, y);
    if (t == nullptr) return true;
    std::uint32_t fg = GB_FIELD(std::uint16_t, t, 0x14);
    if (fg == 0) {
        if (item == 0xdec) goto L3d0;
        if (item == 0xdee && mode == 2) return AcceptsDefault(t, fg, item);
        // b290
        if (item > 0xeaf) {
            // b328
            if (item > 0x1069) {
                if (item != 0x106a) goto L304;
                return AcceptsDefault(t, fg, item);
            }
            goto L334;
        }
        if (item == 2) return AcceptsDefault(t, fg, item);
        goto L2a5;
    }
    if ((fg & 1) == 0 && (t[0x1b] & 8) != 0) return true;
    if (item == 0xdec) {
        // b378
        if (mode != 0 && fg == 0xdee) return true;
        if (mode == 2 && fg == 0xdf0) return true;
        if (mode == 1 && fg == 0xdf2) return true;
        goto L3d0;
    }
    if (item == 0xdee && mode == 2) {
        if (fg != 0xdf4) return AcceptsDefault(t, fg, item);
        return true;
    }
    if (item > 0xeaf) {
        // b2f0
        if (item <= 0x1069) goto L334;
        if (item == 0x106a) {
            // b458
            if (fg != 0x106e) return AcceptsDefault(t, fg, item);
            return mode == 0;
        }
        goto L304;
    }
    if (item == 2) {
        if (fg != 0x13a8) return AcceptsDefault(t, fg, item);
        return true;
    }
L2a5:
    if (item == 8) goto L418;
    if (item != 0xe08) return AcceptsDefault(t, fg, item);
    if (GB_FIELD(void*, self, 0x38) == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cc2a38));  // "Tile::AcceptsSteam provider unavailable"
    if (GB_FIELD(IntFn, self, 0x40)(self + 0x28) == 0) return AcceptsDefault(t, fg, item);
    return true;
L304:
    if (item == 0x125e && fg == 0x126e) return true;
    return AcceptsDefault(t, fg, item);
L334:
    if (item == 0xeb0) goto L418;
    if (item != 0x1062) return AcceptsDefault(t, fg, item);
    if (fg == 0x1064) return true;
    if (fg != 0x106e) return AcceptsDefault(t, fg, item);
    return mode != 2;
L3d0:
    if ((fg == 0xdf4 || fg == 0xe02) && mode == 0) return true;
    if (static_cast<std::uint16_t>(static_cast<std::uint16_t>(fg) - 0xdfc) > 4) return AcceptsDefault(t, fg, item);
    return true;
L418:
    if (fg == 8 || fg == 0xeb0) return true;
    return AcceptsDefault(t, fg, item);
}

// 0x14084b4c0: background (bg != 0) or foreground item / flag predicate.
std::uint8_t TileItemMatches_14084b4c0(WorldTileMap* map, std::uint8_t bg, std::int32_t x, std::int32_t y,
                                       std::uint16_t item, std::uint8_t flag) {
    if ((x | y) < 0) return 1;
    std::int32_t w = map->width;
    if (x >= w || y >= map->height) return 1;
    auto* vec = map->storage;
    if (vec == nullptr) ThrowTileStorage();
    std::uint64_t idx = static_cast<std::uint64_t>(static_cast<std::uint32_t>(y)) *
                            static_cast<std::uint64_t>(static_cast<std::uint32_t>(w)) +
                        static_cast<std::uint64_t>(static_cast<std::uint32_t>(x));
    std::uint8_t* begin = vec->begin;
    std::uint64_t size = static_cast<std::uint64_t>(static_cast<std::int64_t>(vec->end - begin) >> 3) *
                         0xef7bdef7bdef7bdfull;
    if (idx >= size) sub_140b99ad0(GB_GP(const char, 0x140cc29e8), idx, size);
    std::uint8_t* t = begin + idx * 0xf8;
    if (t == nullptr) return 1;
    std::uint16_t id;
    if (bg != 0) {
        id = GB_FIELD(std::uint16_t, t, 0x16);
        if (id != 0 && (t[0x1b] & 8) != 0) return bg;
    } else {
        id = GB_FIELD(std::uint16_t, t, 0x14);
        if (id != 0 && (id & 1) == 0 && (t[0x1b] & 8) != 0) return 1;
    }
    if (id != item) return 0;
    return static_cast<std::uint8_t>(((t[0x1a] >> 5) & 1) == flag);
}

}  // namespace gt::world

GB_HOOK(0x14084aba0, gt::world::TeamIconsDraw_14084aba0)
GB_HOOK(0x14084b000, gt::world::PushDrawRecord_14084b000)
GB_HOOK(0x14084b0e0, gt::world::WorldTileMap_GetTile)
GB_HOOK(0x14084b1b0, gt::world::Tile_AcceptsSteam_14084b1b0)
GB_HOOK(0x14084b4c0, gt::world::TileItemMatches_14084b4c0)
