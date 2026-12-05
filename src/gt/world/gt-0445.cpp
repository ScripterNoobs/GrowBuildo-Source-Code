// Batch gt-0445 (index 444): 0x14074cad0 .. 0x140753ccc.
// gt world/tile code: std::function managers/invokers of lambdas in
// gt::decodeWorld, gt::WorldTileData::Set, gt::WorldState::TileUpdate,
// gt::worldObjectScale, gt::AvatarPacketReceiver::{OnUpdate,Step,Update} and
// gt::(anon)::ReadTileUpdate (typeinfo names at the VAs used below), the tile
// access reader, the tile lock/owner update, a string range-assign clone and
// the "netID" removal handler.
//
// Translated from rebuild-asm/text/chunks/14074cad0.asm, cross-checked with
// Hex-Rays (ida-full).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_444_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void sub_140ac6080(void* exc, const char* what);                      // std::runtime_error(const char*)
void sub_140ac61e0(void* exc);                                        // ~runtime_error()
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call
void sub_140ae6730(void* node, void* position);                       // _List_node_base::_M_hook
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // basic_string::_M_create
void sub_140acf650(void* str);                                        // basic_string::_M_dispose
void* sub_140aec890(void* node, void* header);                        // _Rb_tree_rebalance_for_erase
long long strtoll(const char* s, char** end, int base);               // import (thunk 0x1409e1668)

// game code
bool sub_14074b510(void* src, const char* key, void* out_string);
void sub_1400370c0(void* value);
std::uint32_t sub_14073e870(const void* p);                           // unaligned u32 read
void sub_14073e880(void* p, std::uint32_t v);                         // unaligned u32 write
void sub_14009cc70(void* vec, const std::uint32_t* value);           // vector<u32>::_M_realloc_append
void sub_14074cad0(void* tile, std::uint32_t item, std::uint32_t a3, void* world, void* db,
                   std::uint32_t a6, void* fn_a, void* fn_b);
std::uint64_t sub_140752fb0();
}

namespace gt::world {

using b444::CxxString;

namespace {

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140ac6080(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// libstdc++ _Function_base manager ops: 0 get_type_info, 1 get_functor_ptr,
// 2 clone_functor, 3 destroy_functor.

// Locally stored functor, clone copies one qword.
inline std::uint64_t ManagerQword(void** dest, void** src, int op, std::uint64_t tinfo_va) {
    if (op == 0) {
        *dest = GB_GP(void, tinfo_va);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// Locally stored functor, clone copies one dword.
inline std::uint64_t ManagerDword(void** dest, void** src, int op, std::uint64_t tinfo_va) {
    if (op == 0) {
        *dest = GB_GP(void, tinfo_va);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *reinterpret_cast<std::uint32_t*>(dest) = *reinterpret_cast<std::uint32_t*>(src);
    }
    return 0;
}

// Empty (stateless) functor: no clone/destroy work.
inline std::uint64_t ManagerEmpty(void** dest, void* src, int op, std::uint64_t tinfo_va) {
    if (op == 0) {
        *dest = GB_GP(void, tinfo_va);
    } else if (op == 1) {
        *dest = src;
    }
    return 0;
}

// Heap stored functor of `size` bytes.
inline std::uint64_t ManagerHeap(void** dest, void** src, int op, std::uint64_t tinfo_va,
                                 std::uint64_t size) {
    if (op == 0) {
        *dest = GB_GP(void, tinfo_va);
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        const void* from = *src;
        void* p = sub_140af2030(size);
        std::memcpy(p, from, size);
        *dest = p;
    } else if (op == 3) {
        if (*dest != nullptr) sub_140af1ff0(*dest, size);
    }
    return 0;
}

inline bool IsLockTile(std::uint16_t id) {
    return id == 0x694 || id == 0x778 || id == 0x115e || id == 0x1182;
}

}  // namespace

// Tile lock update from a tile-extra packet: header at a2+0x38 (type byte 0x0f,
// +0x2c x, +0x30 y, +0x08 count, +0x14 item, +0x04 owner), u16 tile indices at
// a2+0x40..+0x48.  Re-applies the lock owner index (+0x18) and flag bit 1 of
// +0x1a on every tile of the world.
// layout: world +0x18c u8 ready, +0x38 width, +0x3c height, +0x68/+0x70 tiles (stride 0xf8)
// layout: tile +0x14 u16, +0x18 u16 lock index, +0x1a u16 flags, +0x1c u8 kind, +0xa8/+0xb0 extra bytes, +0xf2 u16
void sub_140752750(char* world, char* pkt, void* db) {
    if (GB_FIELD(std::uint8_t, world, 0x18c) == 0) return;
    char* hdr = GB_FIELD(char*, pkt, 0x38);
    if (static_cast<std::uint8_t>(*hdr) != 0x0f) return;
    std::uint32_t x = sub_14073e870(hdr + 0x2c);
    std::uint32_t width = GB_FIELD(std::uint32_t, world, 0x38);
    if (x >= width) return;
    std::uint32_t y = sub_14073e870(hdr + 0x30);
    std::uint32_t height = GB_FIELD(std::uint32_t, world, 0x3c);
    if (y >= height) return;
    char* tiles = GB_FIELD(char*, world, 0x68);
    std::uint64_t ntiles = static_cast<std::uint64_t>((GB_FIELD(char*, world, 0x70) - tiles) >> 3) *
                           0xef7bdef7bdef7bdfull;
    if (ntiles != static_cast<std::uint64_t>(height) * static_cast<std::uint64_t>(width)) return;
    std::uint32_t index = width * y + x;
    char* tile = tiles + static_cast<std::uint64_t>(index) * 0xf8;
    std::uint8_t kind = GB_FIELD(std::uint8_t, tile, 0x1c);
    if (kind == 3 &&
        static_cast<std::int64_t>(GB_FIELD(char*, tile, 0xb0) - GB_FIELD(char*, tile, 0xa8)) <= 9)
        return;
    std::uint32_t count = sub_14073e870(hdr + 0x08);
    if (static_cast<std::int32_t>(count) < 0) return;
    std::uint64_t cnt = count;
    {
        char* b = GB_FIELD(char*, pkt, 0x40);
        std::uint64_t bytes = static_cast<std::uint64_t>(GB_FIELD(char*, pkt, 0x48) - b);
        if ((bytes >> 1) < cnt) return;
        if (bytes != cnt * 2) return;
    }

    struct Vec {
        std::uint32_t* begin;
        std::uint32_t* end;
        std::uint32_t* cap;
        ~Vec() {
            if (begin != nullptr)
                sub_140af1ff0(begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) -
                                                                reinterpret_cast<char*>(begin)));
        }
    } vec{nullptr, nullptr, nullptr};

    if (cnt != 0) {
        std::uint64_t sz = cnt * 4;
        vec.begin = static_cast<std::uint32_t*>(sub_140af2030(sz));
        vec.end = vec.begin;
        vec.cap = reinterpret_cast<std::uint32_t*>(reinterpret_cast<char*>(vec.begin) + sz);
        const std::uint64_t last = static_cast<std::uint64_t>(count - 1) * 2;
        std::uint64_t off = 0;
        for (;;) {
            char* b = GB_FIELD(char*, pkt, 0x40);
            char* e = GB_FIELD(char*, pkt, 0x48);
            if (static_cast<std::uint64_t>(e - b) - off <= 1)
                ThrowRuntimeError(GB_GP(const char, 0x140ca38a0));
            std::uint32_t idx = static_cast<std::uint32_t>(static_cast<std::uint8_t>(b[off + 1])) << 8 |
                                static_cast<std::uint8_t>(b[off]);
            std::uint64_t n = static_cast<std::uint64_t>(
                                  (GB_FIELD(char*, world, 0x70) - GB_FIELD(char*, world, 0x68)) >> 3) *
                              0xef7bdef7bdef7bdfull;
            std::uint32_t tmp = idx;
            if (static_cast<std::uint64_t>(idx) >= n) return;  // vector freed by ~Vec
            if (vec.end == vec.cap) {
                sub_14009cc70(&vec, &tmp);
            } else {
                *vec.end = idx;
                ++vec.end;
            }
            if (off == last) break;
            off += 2;
        }
        index = GB_FIELD(std::uint32_t, world, 0x38) * y + x;
        kind = GB_FIELD(std::uint8_t, tile, 0x1c);
        hdr = GB_FIELD(char*, pkt, 0x38);
    }

    bool apply_item = true;
    if (kind == 3) {
        std::uint32_t cur = sub_14073e870(GB_FIELD(char*, tile, 0xa8) + 2);
        std::uint32_t owner = sub_14073e870(hdr + 4);
        apply_item = cur != owner;
    }
    if (apply_item) {
        std::uint16_t item = static_cast<std::uint16_t>(sub_14073e870(hdr + 0x14));
        {
            struct Fn {
                void* data[2];
                std::uint64_t (*manager)(void*, void*, int);
                void* invoker;
                ~Fn() {
                    if (manager != nullptr) manager(this, this, 3);
                }
            };
            Fn fa{{nullptr, nullptr},
                  reinterpret_cast<std::uint64_t (*)(void*, void*, int)>(GB_G(void*, 0x140ca3ed0)),
                  reinterpret_cast<void*>(&sub_140752fb0)};
            Fn fb{{nullptr, nullptr}, nullptr, nullptr};
            sub_14074cad0(tile, item, 0, world, db, 0, &fa, &fb);
        }
        std::uint32_t owner = sub_14073e870(GB_FIELD(char*, pkt, 0x38) + 4);
        sub_14073e880(GB_FIELD(char*, tile, 0xa8) + 2, owner);
    }

    char* tb = GB_FIELD(char*, world, 0x68);
    char* te = GB_FIELD(char*, world, 0x70);
    if (tb != te) {
        std::uint16_t g = *GB_G(std::uint16_t*, 0x140d055c0);
        for (char* t = tb; t != te; t += 0xf8) {
            if (static_cast<std::uint32_t>(GB_FIELD(std::uint16_t, t, 0x18)) != index) continue;
            std::uint32_t fl = GB_FIELD(std::uint16_t, t, 0x1a) & 0xfffffffdu;
            std::uint32_t w14 = static_cast<std::uint32_t>(GB_FIELD(std::uint16_t, t, 0x14)) + g;
            GB_FIELD(std::uint16_t, t, 0x1a) = static_cast<std::uint16_t>(fl);
            GB_FIELD(std::uint16_t, t, 0xf2) = static_cast<std::uint16_t>(fl + w14);
            GB_FIELD(std::uint16_t, t, 0x18) = 0;
        }
    }
    if (vec.begin != vec.end) {
        std::uint16_t g = *GB_G(std::uint16_t*, 0x140d055c0);
        if (static_cast<std::uint16_t>(index) == 0) {
            for (std::uint32_t* p = vec.begin; p != vec.end; ++p) {
                char* t = tb + static_cast<std::uint64_t>(*p) * 0xf8;
                std::uint32_t fl = GB_FIELD(std::uint16_t, t, 0x1a) & 0xfffffffdu;
                std::uint32_t v = static_cast<std::uint32_t>(GB_FIELD(std::uint16_t, t, 0x14)) + g + fl;
                GB_FIELD(std::uint16_t, t, 0x1a) = static_cast<std::uint16_t>(fl);
                GB_FIELD(std::uint16_t, t, 0xf2) = static_cast<std::uint16_t>(v);
                GB_FIELD(std::uint16_t, t, 0x18) = 0;
            }
        } else {
            for (std::uint32_t* p = vec.begin; p != vec.end; ++p) {
                char* t = tb + static_cast<std::uint64_t>(*p) * 0xf8;
                std::uint32_t fl = GB_FIELD(std::uint16_t, t, 0x1a);
                std::uint32_t w14 = GB_FIELD(std::uint16_t, t, 0x14);
                GB_FIELD(std::uint16_t, t, 0x18) = static_cast<std::uint16_t>(index);
                fl |= 2;
                GB_FIELD(std::uint16_t, t, 0x1a) = static_cast<std::uint16_t>(fl);
                GB_FIELD(std::uint16_t, t, 0xf2) = static_cast<std::uint16_t>(w14 + g + fl);
            }
        }
    }
}

// Tile rectangle lambda: a1 -> captured int* width, writes {u8 x | u8 y << 8,
// (u8)y * width + (u8)x, x*32, y*32, x*32+32, y*32+32} and returns the index.
std::uint32_t sub_140752e80(std::int32_t** a1, std::uint8_t* out, const std::int32_t* px,
                            const std::int32_t* py) {
    const float k32 = GB_G(float, 0x140ca4f10);
    std::int32_t y = *py;
    std::int32_t x = *px;
    float fy = static_cast<float>(y) * k32;
    std::int32_t width = **a1;
    float fx = static_cast<float>(x) * k32;
    std::uint32_t xb = static_cast<std::uint8_t>(x);
    std::uint32_t idx = static_cast<std::uint32_t>(static_cast<std::uint8_t>(y)) *
                        static_cast<std::uint32_t>(width);
    std::uint32_t packed = (static_cast<std::uint32_t>(y) << 8) | xb;
    *reinterpret_cast<std::uint16_t*>(out) = static_cast<std::uint16_t>(packed);
    idx += xb;
    *reinterpret_cast<std::uint16_t*>(out + 2) = static_cast<std::uint16_t>(idx);
    float v[4] = {fx, fy, fx + k32, k32 + fy};
    std::memcpy(out + 4, v, sizeof v);
    return idx;
}

// decodeWorld(...)::{lambda(gt::WorldTileData&,int,int)#1} manager.
std::uint64_t sub_140752ef0(void** d, void** s, int op) { return ManagerQword(d, s, op, 0x140ca4ea0); }
std::uint64_t sub_140752f30() { return 0; }
// WorldTileData::Set(...)::{lambda()#1} manager.
std::uint64_t sub_140752f40(void** d, void* s, int op) { return ManagerEmpty(d, s, op, 0x140ca4e90); }
std::uint64_t sub_140752f70() { return 0; }
// WorldTileData::Set(...)::{lambda()#2} manager.
std::uint64_t sub_140752f80(void** d, void* s, int op) { return ManagerEmpty(d, s, op, 0x140ca4e80); }
std::uint64_t sub_140752fb0() { return 0; }
// Empty lambda manager (typeinfo 0x140ca4e70).
std::uint64_t sub_140752fc0(void** d, void* s, int op) { return ManagerEmpty(d, s, op, 0x140ca4e70); }
// decodeWorld(...)::{lambda()#2} manager.
std::uint64_t sub_140752ff0(void** d, void** s, int op) { return ManagerQword(d, s, op, 0x140ca4e50); }
void nullsub_140753030() {}
std::uint32_t sub_140753040(const std::uint32_t* a1) { return *a1; }
std::uint32_t sub_140753050(const std::uint32_t* a1) { return *a1; }
// WorldState::TileUpdate(...)::{lambda()#1} manager.
std::uint64_t sub_140753060(void** d, void** s, int op) { return ManagerDword(d, s, op, 0x140ca4e08); }
// WorldState::TileUpdate(...)::{lambda()#2} manager.
std::uint64_t sub_1407530a0(void** d, void** s, int op) { return ManagerDword(d, s, op, 0x140ca4df8); }
std::uint32_t sub_1407530e0(const std::uint32_t* a1) { return *a1; }
// worldObjectScale(...)::{lambda()#1} manager.
std::uint64_t sub_1407530f0(void** d, void** s, int op) { return ManagerDword(d, s, op, 0x140ca4de8); }
std::uint64_t sub_140753130(const std::uint64_t* a1) { return *a1; }
std::uint32_t sub_140753140(std::uint32_t* const* a1) { return **a1; }
// AvatarPacketReceiver::OnUpdate(...)::{lambda()#1} manager.
std::uint64_t sub_140753150(void** d, void** s, int op) { return ManagerQword(d, s, op, 0x140ca4dd8); }
// AvatarPacketReceiver::Step(...)::{lambda()#1} manager.
std::uint64_t sub_140753190(void** d, void** s, int op) { return ManagerQword(d, s, op, 0x140ca4dc8); }
// AvatarPacketReceiver::Update(...)::{lambda()#1} manager.
std::uint64_t sub_1407531d0(void** d, void** s, int op) { return ManagerQword(d, s, op, 0x140ca4db8); }

// Tile count lambda: element count of a vector with stride 0xf8 (captured
// object +0x08 begin / +0x10 end).
std::uint32_t sub_140753210(char* const* a1) {
    char* o = *a1;
    std::int64_t n = (GB_FIELD(std::int64_t, o, 0x10) - GB_FIELD(std::int64_t, o, 0x08)) >> 3;
    return static_cast<std::uint32_t>(n) * 0x8af8af8bu;
}

// Tile access reader: u32 at begin+offset, throws "truncated tile access data".
std::uint32_t sub_140753230(char* const* vec, std::uint64_t offset) {
    char* begin = vec[0];
    std::uint64_t avail = static_cast<std::uint64_t>(vec[1] - begin);
    if (avail < offset + 4) ThrowRuntimeError(GB_GP(const char, 0x140ca3ee0));
    return *reinterpret_cast<std::uint32_t*>(begin + offset);
}

// Deleting destructor of a 0xe0-byte object.
void sub_1407532a0(void* p) { sub_140af1ff0(p, 0xe0); }

// _Sp_counted_ptr_inplace<...>::_M_dispose: devirtualised destructor of the
// object at +0x10 (dtor 0x1401d0260: vector +0x80, strings +0x60/+0x40/+0x20).
void sub_1407532b0(char* self) {
    char* obj = self + 0x10;
    using Dtor = void (*)(void*);
    Dtor dtor = **reinterpret_cast<Dtor* const*>(obj);
    if (GB_RUNTIME_TO_VA(reinterpret_cast<void*>(dtor)) != 0x1401d0260) {
        dtor(obj);
        return;
    }
    char* v = GB_FIELD(char*, self, 0x80);
    if (v != nullptr) sub_140af1ff0(v, static_cast<std::uint64_t>(GB_FIELD(char*, self, 0x90) - v));
    char* s = GB_FIELD(char*, self, 0x60);
    if (s != self + 0x70) sub_140af1ff0(s, GB_FIELD(std::uint64_t, self, 0x70) + 1);
    s = GB_FIELD(char*, self, 0x40);
    if (s != self + 0x50) sub_140af1ff0(s, GB_FIELD(std::uint64_t, self, 0x50) + 1);
    s = GB_FIELD(char*, self, 0x20);
    if (s != self + 0x30) sub_140af1ff0(s, GB_FIELD(std::uint64_t, self, 0x30) + 1);
}

// Deleting destructor of a 0xe0-byte object.
void sub_140753360(void* p) { sub_140af1ff0(p, 0xe0); }

// decodeWorld(...)::{lambda()#1} manager (heap functor, 0x18 bytes).
std::uint64_t sub_140753370(void** d, void** s, int op) { return ManagerHeap(d, s, op, 0x140ca4eb0, 0x18); }
// (anon)::ReadTileUpdate(...)::{lambda()#1} manager (heap functor, 0x38 bytes).
std::uint64_t sub_140753400(void** d, void** s, int op) { return ManagerHeap(d, s, op, 0x140ca4e60, 0x38); }

// Invoker: calls the captured std::function<unsigned&()> and reads the dword.
std::uint32_t sub_1407534a0(char* const* a1) {
    char* o = *a1;
    if (GB_FIELD(void*, o, 0xa0) == nullptr) sub_140b99cb0();
    using Inv = std::uint32_t* (*)(void*);
    return *GB_FIELD(Inv, o, 0xa8)(o + 0x90);
}

// Lock-tile lambda: captures {tile**, list*, u32*}.
// layout: tile +0x14 u16 item id, +0x1c u8, +0xa0 u8; list +0x10 size, +0x84 u32 counter
void sub_1407534d0(void* const* a1) {
    void* const* c = static_cast<void* const*>(*a1);
    char* tile = static_cast<char*>(c[0]);
    std::uint8_t b1c = GB_FIELD(std::uint8_t, tile, 0x1c);
    if (GB_FIELD(std::uint8_t, tile, 0xa0) != 0 || b1c != 0) {
        if (b1c == 1 || IsLockTile(GB_FIELD(std::uint16_t, tile, 0x14))) {
            std::uint32_t* pv = static_cast<std::uint32_t*>(c[2]);
            char* list = static_cast<char*>(c[1]);
            std::uint32_t val = *pv;
            char* node = static_cast<char*>(sub_140af2030(0x18));
            GB_FIELD(std::uint32_t, node, 0x10) = val;
            sub_140ae6730(node, list);
            GB_FIELD(std::uint64_t, list, 0x10) += 1;
            return;
        }
    }
    if (GB_FIELD(std::uint16_t, tile, 0x14) == 0xcf4) {
        GB_FIELD(std::uint32_t, static_cast<char*>(c[1]), 0x84) += 1;
    }
}

// Lock-tile lambda #2: captures {u8* seen, u8* out_a0, tile*, u8* out_1c,
// list*, u32*, u8* added}.
void sub_140753570(void* const* a1) {
    void* const* c = static_cast<void* const*>(*a1);
    *static_cast<std::uint8_t*>(c[0]) = 1;
    char* tile = static_cast<char*>(c[2]);
    *static_cast<std::uint8_t*>(c[1]) = GB_FIELD(std::uint8_t, tile, 0xa0);
    *static_cast<std::uint8_t*>(c[3]) = GB_FIELD(std::uint8_t, tile, 0x1c);
    tile = static_cast<char*>(c[2]);
    std::uint8_t b1c = GB_FIELD(std::uint8_t, tile, 0x1c);
    if (GB_FIELD(std::uint8_t, tile, 0xa0) != 0 || b1c != 0) {
        if (b1c == 1 || IsLockTile(GB_FIELD(std::uint16_t, tile, 0x14))) {
            std::uint32_t* pv = static_cast<std::uint32_t*>(c[5]);
            char* list = static_cast<char*>(c[4]);
            std::uint32_t val = *pv;
            char* node = static_cast<char*>(sub_140af2030(0x18));
            GB_FIELD(std::uint32_t, node, 0x10) = val;
            sub_140ae6730(node, list);
            std::uint8_t* added = static_cast<std::uint8_t*>(c[6]);
            GB_FIELD(std::uint64_t, list, 0x10) += 1;
            *added = 1;
            return;
        }
    }
    if (GB_FIELD(std::uint16_t, tile, 0x14) == 0xcf4) {
        GB_FIELD(std::uint32_t, static_cast<char*>(c[4]), 0x84) += 1;
    }
}

// std::string = std::string(first, last) (constructs a temporary, then
// move-assigns it).
void sub_140753630(CxxString* dst, const char* first, const char* last) {
    CxxString tmp;
    tmp.ptr = tmp.buf;
    tmp.len = 0;
    std::uint64_t n = static_cast<std::uint64_t>(last - first);
    char* p = tmp.buf;
    if (n > 15) {
        p = sub_140ad2550(&tmp, &n, 0);
        tmp.ptr = p;
        tmp.cap = n;
    }
    if (last != first) {
        std::uint64_t cnt = static_cast<std::uint64_t>(last - first);
        for (std::uint64_t i = 0; i < cnt; ++i) p[i] = first[i];
        p = tmp.ptr;
    }
    p[n] = 0;
    tmp.len = n;

    char* d = dst->ptr;
    char* dlocal = dst->buf;
    if (tmp.ptr != tmp.buf) {
        // steal the heap buffer
        std::uint64_t old_cap = dst->cap;
        dst->len = n;
        dst->ptr = tmp.ptr;
        dst->cap = tmp.cap;
        if (d != dlocal && d != nullptr) {
            tmp.ptr = d;
            tmp.cap = old_cap;
        } else {
            tmp.ptr = tmp.buf;
        }
    } else {
        if (n != 0) {
            if (n == 1)
                d[0] = tmp.buf[0];
            else
                std::memcpy(d, tmp.buf, n);
            d = dst->ptr;
        }
        d[n] = 0;
        dst->len = n;
    }
    tmp.ptr[0] = 0;
    if (tmp.ptr != tmp.buf) sub_140af1ff0(tmp.ptr, tmp.cap + 1);
}

// Removes the netID read from `src` from the map at +0x148 (node 0x378 bytes,
// key int at +0x20, value at +0x28), from the int vector at +0x170 and resets
// +0x188 when it matches.  The std::function `cb` is invoked in between.
// layout: self +0x148 map header, +0x150 root, +0x168 count, +0x170/+0x178 vector<int>, +0x188 int
void sub_140753a60(char* self, void* src, char* cb) {
    struct StrGuard {
        CxxString* s;
        bool armed;
        ~StrGuard() {
            if (armed) sub_140acf650(s);
        }
    };
    CxxString s;
    s.buf[0] = 0;
    s.len = 0;
    s.ptr = s.buf;
    std::int64_t id = 0;
    bool ok;
    {
        StrGuard g{&s, true};
        ok = sub_14074b510(src, GB_GP(const char, 0x140ca3efb), &s);
        if (ok) {
            std::int64_t v = strtoll(s.ptr, nullptr, 10);
            id = static_cast<std::int64_t>(0xffffffff80000000ull);
            if (v >= id) id = v;
            if (id > 0x7fffffff) id = 0x7fffffff;
        }
        g.armed = false;
    }
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);
    if (GB_FIELD(void*, cb, 0x10) != nullptr) {
        using Inv = void (*)(void*);
        GB_FIELD(Inv, cb, 0x18)(cb);
    }
    if (!ok) return;
    const std::int32_t key = static_cast<std::int32_t>(id);

    char* node = GB_FIELD(char*, self, 0x150);
    if (node != nullptr) {
        char* header = self + 0x148;
        char* lb = header;
        while (node != nullptr) {
            char* left = GB_FIELD(char*, node, 0x10);
            char* right = GB_FIELD(char*, node, 0x18);
            if (GB_FIELD(std::int32_t, node, 0x20) < key) {
                node = right;
            } else {
                lb = node;
                node = left;
            }
        }
        if (header != lb && !(key < GB_FIELD(std::int32_t, lb, 0x20))) {
            char* n = static_cast<char*>(sub_140aec890(lb, header));
            sub_1400370c0(n + 0x28);
            sub_140af1ff0(n, 0x378);
            GB_FIELD(std::uint64_t, self, 0x168) -= 1;
        }
    }

    std::int32_t* end = GB_FIELD(std::int32_t*, self, 0x178);
    std::int32_t* it = GB_FIELD(std::int32_t*, self, 0x170);
    while (it != end && *it != key) ++it;
    if (it != end) {
        std::int32_t* out = it;
        for (std::int32_t* r = it + 1; r != end; ++r) {
            std::int32_t x = *r;
            if (x != key) {
                *out = x;
                ++out;
            }
        }
        if (out != end) GB_FIELD(std::int32_t*, self, 0x178) = out;
    }
    if (GB_FIELD(std::int32_t, self, 0x188) == key) GB_FIELD(std::int32_t, self, 0x188) = -1;
}

}  // namespace gt::world

GB_HOOK(0x140752750, gt::world::sub_140752750)
GB_HOOK(0x140752e80, gt::world::sub_140752e80)
GB_HOOK(0x140752ef0, gt::world::sub_140752ef0)
GB_HOOK(0x140752f40, gt::world::sub_140752f40)
GB_HOOK(0x140752f80, gt::world::sub_140752f80)
GB_HOOK(0x140752fc0, gt::world::sub_140752fc0)
GB_HOOK(0x140752ff0, gt::world::sub_140752ff0)
GB_HOOK(0x140753060, gt::world::sub_140753060)
GB_HOOK(0x1407530a0, gt::world::sub_1407530a0)
GB_HOOK(0x1407530f0, gt::world::sub_1407530f0)
GB_HOOK(0x140753130, gt::world::sub_140753130)
GB_HOOK(0x140753140, gt::world::sub_140753140)
GB_HOOK(0x140753150, gt::world::sub_140753150)
GB_HOOK(0x140753190, gt::world::sub_140753190)
GB_HOOK(0x1407531d0, gt::world::sub_1407531d0)
GB_HOOK(0x140753210, gt::world::sub_140753210)
GB_HOOK(0x140753230, gt::world::sub_140753230)
GB_HOOK(0x1407532a0, gt::world::sub_1407532a0)
GB_HOOK(0x1407532b0, gt::world::sub_1407532b0)
GB_HOOK(0x140753360, gt::world::sub_140753360)
GB_HOOK(0x140753370, gt::world::sub_140753370)
GB_HOOK(0x140753400, gt::world::sub_140753400)
GB_HOOK(0x1407534a0, gt::world::sub_1407534a0)
GB_HOOK(0x1407534d0, gt::world::sub_1407534d0)
GB_HOOK(0x140753570, gt::world::sub_140753570)
GB_HOOK(0x140753630, gt::world::sub_140753630)
GB_HOOK(0x140753a60, gt::world::sub_140753a60)
