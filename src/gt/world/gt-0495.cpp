// Batch gt-0495 (index 494): 0x14083dec0 .. 0x140842cc0.
//
// Fish tank / music-context / tile-extra helpers of the native world.
//
// 0x14083ec00  FishList::OnWorldLoaded (strings at 0x140cc0b48/b68/bc8): scans
//              the bound world for tiles whose item type is 63 through the
//              owner's FindNextTileOfType (vtable slot +0x48, default
//              0x1407bdbf0 inlined) and resets every fish tank (0x14083dec0).
// 0x14083ef80  FindMusic (strings 0x140cc0c18/0x140cc0c68): column-block scan
//              over a WorldMusicHost made of std::function objects.
// 0x140842cc0  GetTileSafe-style invoker: fills a TileView from world tile x,y.
// 0x140842680..0x140842c80  std::function _M_manager / _M_invoker thunks of
//              the lambdas in gt::WithWorldMusicContext, gt::HydrateTileExtra
//              and gt::StoreInitExtra (typeinfo addresses 0x140cc2768..2878).
//
// Layouts (observed): owner object (vtable) +0x148 World*, +0x150 std::function
// tile -> TileExtra*, +0x170 ItemDatabase*. World +0x38 width, +0x3c height,
// +0x68/+0x70 tile vector (stride 0xf8). Item table +0x08/+0x10 (stride 0x118),
// item +0x04 type. Tile +0x00 u16 (x lo, y hi), +0x02, +0x14 item, +0x16,
// +0x1c kind, +0xa8/+0xb0 extra byte vector.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <utility>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_494_types.hpp"

extern "C" {
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                   // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                     // ~logic_error
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call
void sub_14083dec0(void* fish_list, std::uint32_t x, std::uint32_t y);  // FishList::ResetTank
}

namespace gt::world {
namespace {

using gt::batch494::TileView;

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// __cxa_allocate_exception(16) + std::logic_error(msg) + __cxa_throw with the
// typeinfo pointer from the slot at 0x140d06a10; the exception is freed if the
// constructor throws (original landing pad).
[[noreturn]] __attribute__((noinline)) void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

inline std::uint64_t TileCount(const std::uint8_t* world) {
    std::int64_t d = GB_FIELD(std::int64_t, world, 0x70) - GB_FIELD(std::int64_t, world, 0x68);
    return static_cast<std::uint64_t>(d >> 3) * 0xef7bdef7bdef7bdfull;
}
inline std::uint64_t ItemCount(const std::uint8_t* items) {
    std::int64_t d = GB_FIELD(std::int64_t, items, 0x10) - GB_FIELD(std::int64_t, items, 0x08);
    return static_cast<std::uint64_t>(d >> 3) * 0xaf8af8af8af8af8bull;
}

// Inlined default FindNextTileOfType (0x1407bdbf0) for type 63, starting at
// tile index `start`. Returns false when the end of the map is reached.
bool FindNextType63(std::uint8_t* owner, std::uint64_t start, std::uint64_t* found) {
    std::uint8_t* world = GB_FIELD(std::uint8_t*, owner, 0x148);
    if (world == nullptr) ThrowLogicError(GB_GP(const char, 0x140cc0b48));
    std::uint8_t* items = GB_FIELD(std::uint8_t*, owner, 0x170);
    if (items == nullptr) ThrowLogicError(GB_GP(const char, 0x140cc0b48));
    std::uint8_t* tiles = GB_FIELD(std::uint8_t*, world, 0x68);
    std::uint64_t n = TileCount(world);
    for (std::uint64_t i = start; i < n; ++i) {
        std::uint64_t id = GB_FIELD(std::uint16_t, tiles + i * 0xf8, 0x14);
        if (id == 0) continue;
        if (id >= ItemCount(items)) ThrowLogicError(GB_GP(const char, 0x140cc0b68));
        if (GB_FIELD(std::int32_t, GB_FIELD(std::uint8_t*, items, 0x08) + id * 0x118, 0x4) == 0x3f) {
            *found = i;
            return true;
        }
    }
    return false;
}

using GetBindingFn = void** (*)(void*);
using FindNextFn = std::int32_t (*)(void*, std::int32_t, std::uint32_t*);
using ExtraInvoker = std::uint8_t* (*)(void*, void*);

bool IsMusicSpecialId(std::uint16_t id) {
    return id == 0x1060 || static_cast<std::uint16_t>(id - 0x19c) <= 0xe ||
           static_cast<std::uint16_t>(id | 2) == 0x1222 || static_cast<std::uint16_t>(id - 0x121a) <= 4;
}

using IntFn = std::int32_t (*)(void*);
using U64Fn0 = std::uint64_t (*)(void*);
using U64FnI = std::uint64_t (*)(void*, std::int32_t*);
using U64FnPF = std::uint64_t (*)(void*, void*, float*);
using TileQueryFn = bool (*)(void*, std::int32_t*, std::int32_t*, TileView*);
using ItemTypeFn = std::int32_t (*)(void*, std::uint16_t*);

// std::function _M_manager pattern: op 0 -> typeinfo, 1 -> functor pointer,
// 2 -> clone of N bytes, other -> nothing.
template <std::uint64_t TypeinfoVa, int CopyBytes>
inline std::uint64_t Manager(void* dest, void* src, std::int32_t op) {
    if (op == 0) {
        *static_cast<void**>(dest) = GB_GP(void, TypeinfoVa);
    } else if (op == 1) {
        *static_cast<void**>(dest) = src;
    } else if (op == 2) {
        if constexpr (CopyBytes == 16) {
            std::memcpy(dest, src, 16);
        } else if constexpr (CopyBytes == 8) {
            *static_cast<std::uint64_t*>(dest) = *static_cast<std::uint64_t*>(src);
        } else if constexpr (CopyBytes == 4) {
            *static_cast<std::uint32_t*>(dest) = *static_cast<std::uint32_t*>(src);
        }
    }
    return 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x14083ec00  FishList::OnWorldLoaded
void FishList_OnWorldLoaded(std::uint8_t* self) {
    std::uint8_t* owner = GB_FIELD(std::uint8_t*, self, 0x0);
    void* slot40 = GB_FIELD(void*, GB_FIELD(void*, owner, 0x0), 0x40);
    void** binding;
    if (slot40 == GB_GP(void, 0x1407bcf30)) {
        if (GB_FIELD(void*, owner, 0x148) == nullptr) goto clear;
        binding = &GB_FIELD(void*, owner, 0x148);
    } else {
        binding = reinterpret_cast<GetBindingFn>(slot40)(owner);
        if (binding == nullptr || *binding == nullptr) goto clear;
        owner = GB_FIELD(std::uint8_t*, self, 0x0);
    }
    {
        std::uint32_t next = 0;
        std::int32_t idx;
        void* slot48 = GB_FIELD(void*, GB_FIELD(void*, owner, 0x0), 0x48);
        if (slot48 == GB_GP(void, 0x1407bdbf0)) {
            std::uint64_t i;
            if (!FindNextType63(owner, 0, &i)) return;
            next = static_cast<std::uint32_t>(i) + 1;
            idx = static_cast<std::int32_t>(i);
        } else {
            idx = reinterpret_cast<FindNextFn>(slot48)(owner, 0x3f, &next);
        }
        while (idx >= 0) {
            std::uint8_t* world = static_cast<std::uint8_t*>(*binding);
            std::uint64_t ui = static_cast<std::uint32_t>(idx);
            std::uint8_t* tiles = GB_FIELD(std::uint8_t*, world, 0x68);
            if (ui >= TileCount(world)) ThrowLogicError(GB_GP(const char, 0x140cc0bc8));
            std::uint8_t* fn = reinterpret_cast<std::uint8_t*>(binding) + 0x8;
            if (GB_FIELD(void*, binding, 0x18) != nullptr) {
                std::uint8_t* tile = tiles + ui * 0xf8;
                std::uint8_t* extra = GB_FIELD(ExtraInvoker, binding, 0x20)(fn, tile);
                if (extra != nullptr && extra[8] == 0x19) {
                    std::uint16_t xy = GB_FIELD(std::uint16_t, tile, 0);
                    sub_14083dec0(self, static_cast<std::uint8_t>(xy), static_cast<std::uint8_t>(xy >> 8));
                }
            }
            owner = GB_FIELD(std::uint8_t*, self, 0x0);
            slot48 = GB_FIELD(void*, GB_FIELD(void*, owner, 0x0), 0x48);
            if (slot48 == GB_GP(void, 0x1407bdbf0)) {
                std::uint64_t i;
                std::uint64_t start = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(next)));
                if (!FindNextType63(owner, start, &i)) return;
                next = static_cast<std::uint32_t>(i) + 1;
                idx = static_cast<std::int32_t>(i);
            } else {
                idx = reinterpret_cast<FindNextFn>(slot48)(owner, 0x3f, &next);
            }
        }
        return;
    }
clear:
    if (GB_FIELD(void*, self, 0x10) != GB_FIELD(void*, self, 0x8))
        GB_FIELD(void*, self, 0x10) = GB_FIELD(void*, self, 0x8);
}

// ---------------------------------------------------------------------------
// 0x14083ef80  FindMusic(bool last_match, const WorldMusicHost& host)
// host: +0x40 std::function<int()> rows, +0x60 std::function<int()> columns,
//       +0x80 std::function<bool(int&, int&, TileView&)> GetTileSafe,
//       +0xa0 std::function<int(uint16&)> item type.
std::int32_t FindMusic(std::uint8_t mode, std::uint8_t* host) {
    if (GB_FIELD(void*, host, 0x50) == nullptr) sub_140b99cb0();
    std::int32_t h = GB_FIELD(IntFn, host, 0x58)(host + 0x40);
    if (GB_FIELD(void*, host, 0x70) == nullptr) sub_140b99cb0();
    std::int32_t w = GB_FIELD(IntFn, host, 0x78)(host + 0x60);
    if (w <= 0) return -1;
    if (h <= 0) return -1;
    const std::int32_t step = h * 14;
    if (mode == 0) {
        std::int32_t base = 0;
        std::int32_t col0 = 0;
        std::int32_t x;
        do {
            for (std::int32_t y = 0; y != h; ++y) {
                for (x = col0; x != col0 + 14; ++x) {
                    if (w <= x) continue;
                    TileView tv{};
                    std::int32_t qy = y;
                    std::int32_t qx = x;
                    if (GB_FIELD(void*, host, 0x90) == nullptr) sub_140b99cb0();
                    if (!GB_FIELD(TileQueryFn, host, 0x98)(host + 0x80, &qy, &qx, &tv))
                        ThrowLogicError(GB_GP(const char, 0x140cc0c18));
                    if (IsMusicSpecialId(tv.item_02)) return y + base;
                    std::uint16_t item = tv.item_00;
                    if (GB_FIELD(void*, host, 0xb0) == nullptr) sub_140b99cb0();
                    if (GB_FIELD(ItemTypeFn, host, 0xb8)(host + 0xa0, &item) == 0x63) {
                        if (tv.has_extra_06 == 0) ThrowLogicError(GB_GP(const char, 0x140cc0c68));
                        if (tv.value_08 > 0) return y + base;
                    }
                }
            }
            col0 = x;
            base += step;
        } while (w > x);
        return -1;
    }
    std::int32_t result = -1;
    std::int32_t base = 0;
    std::int32_t col0 = 0;
    std::int32_t x;
    do {
        for (std::int32_t y = 0; y != h; ++y) {
            const std::int32_t cur = base + y;
            for (x = col0; x != col0 + 14; ++x) {
                if (w <= x) continue;
                TileView tv{};
                std::int32_t qy = y;
                std::int32_t qx = x;
                if (GB_FIELD(void*, host, 0x90) == nullptr) sub_140b99cb0();
                if (!GB_FIELD(TileQueryFn, host, 0x98)(host + 0x80, &qy, &qx, &tv))
                    ThrowLogicError(GB_GP(const char, 0x140cc0c18));
                if (IsMusicSpecialId(tv.item_02)) {
                    result = cur;
                    continue;
                }
                std::uint16_t item = tv.item_00;
                if (GB_FIELD(void*, host, 0xb0) == nullptr) sub_140b99cb0();
                if (GB_FIELD(ItemTypeFn, host, 0xb8)(host + 0xa0, &item) != 0x63) continue;
                if (tv.has_extra_06 == 0) ThrowLogicError(GB_GP(const char, 0x140cc0c68));
                if (tv.value_08 > 0) result = cur;
            }
        }
        base += step;
        col0 = x;
    } while (w > x);
    return result;
}

// ---------------------------------------------------------------------------
// 0x140842cc0  tile view query (x, y) on the world bound in *closure.
std::uint32_t QueryTileView(std::uint8_t** closure, const std::uint32_t* px, const std::uint32_t* py,
                            TileView* out) {
    std::uint32_t y = *py;
    std::uint32_t x = *px;
    if (static_cast<std::int32_t>(y | x) < 0) return 0;
    std::uint8_t* world = *closure;
    std::uint32_t width = GB_FIELD(std::uint32_t, world, 0x38);
    if (static_cast<std::int32_t>(x) >= static_cast<std::int32_t>(width)) return 0;
    if (static_cast<std::int32_t>(y) >= GB_FIELD(std::int32_t, world, 0x3c)) return 0;
    std::uint8_t* tile = GB_FIELD(std::uint8_t*, world, 0x68) +
                         (static_cast<std::uint64_t>(y) * width + x) * 0xf8;
    out->item_00 = GB_FIELD(std::uint16_t, tile, 0x14);
    out->item_02 = GB_FIELD(std::uint16_t, tile, 0x16);
    std::uint16_t v = GB_FIELD(std::uint16_t, tile, 0x02);
    out->has_extra_06 = 1;
    out->value_04 = v;
    out->value_08 = 0;
    out->text_10.clear();
    if (GB_FIELD(std::uint8_t, tile, 0x1c) == 0x38) {
        const std::uint8_t* b = GB_FIELD(const std::uint8_t*, tile, 0xa8);
        std::int64_t sz = GB_FIELD(const std::uint8_t*, tile, 0xb0) - b;
        if (sz > 2 && b[0] == 0x38) {
            std::uint16_t len16;
            std::memcpy(&len16, b + 1, 2);
            std::uint64_t len = len16;
            if (static_cast<std::uint64_t>(sz) >= len + 7) {
                std::string tmp(reinterpret_cast<const char*>(b + 3), reinterpret_cast<const char*>(b + 3 + len));
                out->text_10 = std::move(tmp);
                const std::uint8_t* d = GB_FIELD(const std::uint8_t*, tile, 0xa8);
                out->value_08 = static_cast<std::int32_t>(
                    (static_cast<std::uint32_t>(d[len + 6]) << 24) | d[len + 3] |
                    (static_cast<std::uint32_t>(d[len + 5]) << 16) | (static_cast<std::uint32_t>(d[len + 4]) << 8));
                return 1;
            }
        }
    }
    out->value_08 = 0;
    out->text_10.clear();
    return 1;
}

// ---------------------------------------------------------------------------
// std::function invokers whose _Any_data holds a pointer to a closure
// object of std::function members.

// 0x140842680: closure +0x80 std::function<R()>.
std::uint64_t Invoke_80(std::uint8_t** a1) {
    std::uint8_t* o = *a1;
    if (GB_FIELD(void*, o, 0x90) == nullptr) return reinterpret_cast<std::uint64_t>(o);
    return GB_FIELD(U64Fn0, o, 0x98)(o + 0x80);
}

// 0x1408426b0: closure +0x60 std::function<R(int&)>, argument copied.
std::uint64_t Invoke_60(std::uint8_t** a1, const std::int32_t* arg) {
    std::uint8_t* o = *a1;
    if (GB_FIELD(void*, o, 0x70) == nullptr) return reinterpret_cast<std::uint64_t>(o);
    std::int32_t copy = *arg;
    return GB_FIELD(U64FnI, o, 0x78)(o + 0x60, &copy);
}

// 0x1408426e0: closure +0x40 std::function<R()>, 0 when empty.
std::uint64_t Invoke_40(std::uint8_t** a1) {
    std::uint8_t* o = *a1;
    if (GB_FIELD(void*, o, 0x50) == nullptr) return 0;
    return GB_FIELD(U64Fn0, o, 0x58)(o + 0x40);
}

// 0x140842700: closure +0x20 std::function<R(A, float&)>, float copied.
std::uint64_t Invoke_20(std::uint8_t** a1, void* a2, const float* a3) {
    std::uint8_t* o = *a1;
    if (GB_FIELD(void*, o, 0x30) == nullptr) return reinterpret_cast<std::uint64_t>(o);
    float copy = *a3;
    return GB_FIELD(U64FnPF, o, 0x38)(o + 0x20, a2, &copy);
}

// 0x140842730
bool TileIsKind3(std::uint8_t** a1) {
    std::uint8_t* t = *a1;
    if (t == nullptr) return false;
    std::uint8_t flag = t[0xa0];
    std::uint8_t kind = t[0x1c];
    if (flag != 0) return kind == 3;
    if (kind == 0) return false;
    return kind == 3;
}

// 0x140842760
std::uint32_t TileByte9(std::uint8_t*** a1) {
    std::uint8_t* p = **a1;
    if (p == nullptr) return 0;
    return p[9];
}

// 0x140842780
bool IsBound(void** a1) { return *a1 != nullptr; }

// 0x1408427d0 / 0x1408427e0: world height / width.
std::uint32_t WorldHeight(std::uint8_t** a1) { return GB_FIELD(std::uint32_t, *a1, 0x3c); }
std::uint32_t WorldWidth(std::uint8_t** a1) { return GB_FIELD(std::uint32_t, *a1, 0x38); }

// 0x1408427f0: *a1 is itself a std::function<R()> object.
std::uint64_t InvokeDirect(std::uint8_t** a1) {
    std::uint8_t* f = *a1;
    if (GB_FIELD(void*, f, 0x10) == nullptr) return 0;
    return GB_FIELD(U64Fn0, f, 0x18)(f);
}

// 0x140842840
std::uint64_t ReturnOne_140842840() { return 1; }

// 0x140842c80: index of the first negative int in extra +0x70/+0x78, else -1.
std::uint64_t FirstNegativeIndex(std::uint8_t*** a1) {
    std::uint8_t* e = **a1;
    if (e == nullptr) return 0xffffffffull;
    const std::int32_t* v = GB_FIELD(const std::int32_t*, e, 0x70);
    std::int64_t d = reinterpret_cast<std::intptr_t>(GB_FIELD(const std::int32_t*, e, 0x78)) -
                     reinterpret_cast<std::intptr_t>(v);
    if (d == 0) return 0xffffffffull;
    std::uint64_t n = static_cast<std::uint64_t>(d >> 2);
    for (std::uint64_t i = 0;; ++i) {
        if (v[i] < 0) return i;
        if (i + 1 >= n) return 0xffffffffull;
    }
}

// std::function _M_manager instances (WithWorldMusicContext lambdas etc.).
std::uint64_t Manager_790(void* d, void* s, std::int32_t op) { return Manager<0x140cc2878, 16>(d, s, op); }
std::uint64_t Manager_810(void* d, void* s, std::int32_t op) { return Manager<0x140cc2868, 0>(d, s, op); }
std::uint64_t Manager_850(void* d, void* s, std::int32_t op) { return Manager<0x140cc2858, 8>(d, s, op); }
std::uint64_t Manager_890(void* d, void* s, std::int32_t op) { return Manager<0x140cc2848, 8>(d, s, op); }
std::uint64_t Manager_8d0(void* d, void* s, std::int32_t op) { return Manager<0x140cc2838, 8>(d, s, op); }
std::uint64_t Manager_910(void* d, void* s, std::int32_t op) { return Manager<0x140cc2828, 8>(d, s, op); }
std::uint64_t Manager_950(void* d, void* s, std::int32_t op) { return Manager<0x140cc2818, 8>(d, s, op); }
std::uint64_t Manager_990(void* d, void* s, std::int32_t op) { return Manager<0x140cc2808, 8>(d, s, op); }
std::uint64_t Manager_9d0(void* d, void* s, std::int32_t op) { return Manager<0x140cc27f8, 8>(d, s, op); }
std::uint64_t Manager_a10(void* d, void* s, std::int32_t op) { return Manager<0x140cc27e8, 8>(d, s, op); }
std::uint64_t Manager_a50(void* d, void* s, std::int32_t op) { return Manager<0x140cc27d8, 8>(d, s, op); }
std::uint64_t Manager_a90(void* d, void* s, std::int32_t op) { return Manager<0x140cc27c8, 8>(d, s, op); }
std::uint64_t Manager_ad0(void* d, void* s, std::int32_t op) { return Manager<0x140cc27b8, 8>(d, s, op); }
std::uint64_t Manager_b10(void* d, void* s, std::int32_t op) { return Manager<0x140cc27a8, 8>(d, s, op); }
std::uint64_t Manager_b50(void* d, void* s, std::int32_t op) { return Manager<0x140cc2798, 8>(d, s, op); }
std::uint64_t Manager_bc0(void* d, void* s, std::int32_t op) { return Manager<0x140cc2788, 4>(d, s, op); }
std::uint64_t Manager_c00(void* d, void* s, std::int32_t op) { return Manager<0x140cc2778, 4>(d, s, op); }
std::uint64_t Manager_c40(void* d, void* s, std::int32_t op) { return Manager<0x140cc2768, 4>(d, s, op); }

}  // namespace gt::world

GB_HOOK(0x14083ec00, gt::world::FishList_OnWorldLoaded)
GB_HOOK(0x14083ef80, gt::world::FindMusic)
GB_HOOK(0x140842cc0, gt::world::QueryTileView)
GB_HOOK(0x140842680, gt::world::Invoke_80)
GB_HOOK(0x1408426b0, gt::world::Invoke_60)
GB_HOOK(0x1408426e0, gt::world::Invoke_40)
GB_HOOK(0x140842700, gt::world::Invoke_20)
GB_HOOK(0x140842730, gt::world::TileIsKind3)
GB_HOOK(0x140842760, gt::world::TileByte9)
GB_HOOK(0x140842780, gt::world::IsBound)
GB_HOOK(0x1408427d0, gt::world::WorldHeight)
GB_HOOK(0x1408427e0, gt::world::WorldWidth)
GB_HOOK(0x1408427f0, gt::world::InvokeDirect)
GB_HOOK(0x140842840, gt::world::ReturnOne_140842840)
GB_HOOK(0x140842c80, gt::world::FirstNegativeIndex)
GB_HOOK(0x140842790, gt::world::Manager_790)
GB_HOOK(0x140842810, gt::world::Manager_810)
GB_HOOK(0x140842850, gt::world::Manager_850)
GB_HOOK(0x140842890, gt::world::Manager_890)
GB_HOOK(0x1408428d0, gt::world::Manager_8d0)
GB_HOOK(0x140842910, gt::world::Manager_910)
GB_HOOK(0x140842950, gt::world::Manager_950)
GB_HOOK(0x140842990, gt::world::Manager_990)
GB_HOOK(0x1408429d0, gt::world::Manager_9d0)
GB_HOOK(0x140842a10, gt::world::Manager_a10)
GB_HOOK(0x140842a50, gt::world::Manager_a50)
GB_HOOK(0x140842a90, gt::world::Manager_a90)
GB_HOOK(0x140842ad0, gt::world::Manager_ad0)
GB_HOOK(0x140842b10, gt::world::Manager_b10)
GB_HOOK(0x140842b50, gt::world::Manager_b50)
GB_HOOK(0x140842bc0, gt::world::Manager_bc0)
GB_HOOK(0x140842c00, gt::world::Manager_c00)
GB_HOOK(0x140842c40, gt::world::Manager_c40)
