// Batch gt-0121 (index 120, 0x1401fdb20 .. 0x140207bb0).
//
// Converted here (checked against rebuild-asm/text/chunks/1401fdb20.asm):
//  * 0x140203d80  destructor of an aggregate of nine std::function members
//                 (+0x00 .. +0x100, manager at +0x10 of each), reverse order.
//  * 0x140203e90 / 0x140203ed0 / 0x140203f10
//                 destructors of a pair of std::function members (+0x00, +0x20).
//  * 0x140203f50  destructor of a callback context: 21 std::function members
//                 (+0x2a0 .. +0x140, then +0x50 .. +0x10) and a std::map whose
//                 root is at +0x80 (_Rb_tree::_M_erase inlined, node 0x30).
//  * 0x1402049a0 / 0x140204a90 / 0x140204b40 / 0x140204c50 / 0x140204da0
//                 lookups in the std::map<int, Obj*> at +0x1b18 (net id ->
//                 player object, object +0x12b8 = per-player record) that copy
//                 record fields into caller structures.
//  * 0x140204d20  std::map<int, 32-byte record> lookup at +0x420, by value.
//  * 0x1402078e0 / 0x140207a20 / 0x140207bb0
//                 per-player info getters returning small structs (hidden
//                 result pointer), using the record's rectangle centre.
//
// Not converted in this pass (see work/manifest/batch_120.json): 0x1401fdb20,
// 0x140201640, 0x140201cd0, 0x140202540, 0x140204250, 0x140204f10, 0x140207480.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

// ---------------------------------------------------------------------------
// Original functions / runtime entries used here.
extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                         // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a80(const char* what);                       // std::__throw_out_of_range
void sub_140252940(void* node);                                          // _Rb_tree::_M_erase (node 0x30)
void sub_140ad2440(void* dst, const void* src);                          // std::string::_M_assign
void* sub_14035d420(void* p);
void sub_1407907d0(void* obj);
void sub_1407e3b80(float* rect_out, void* record);                       // fills {x0, y0, x1, y1}
void* sub_14079c0b0(std::uint32_t a, std::uint32_t b, void* table, float cx, float cy);
std::int32_t sub_1407ca770(void* owner, std::uint32_t id);
}

namespace gt::enet {

namespace {

using FnManager = std::uint64_t (*)(void* dst, void* src, std::int32_t op);

// Inlined ~std::function: if (_M_manager) _M_manager(&f, &f, __destroy_functor).
// Returns the value left in rax (manager result, or the null manager pointer).
inline std::uint64_t DestroyFunction(std::uint8_t* f, std::uint64_t prev) {
    FnManager m = *reinterpret_cast<FnManager*>(f + 0x10);
    if (m != nullptr) return m(f, f, 3);
    (void)prev;
    return 0;
}

template <typename T>
inline T& At(void* base, std::size_t off) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + off);
}

// std::map<int, ...>::lower_bound on an _Rb_tree whose header is at `header`
// (root = header->_M_parent at +0x08, node key int at +0x20). Returns the
// header when not found (== end()).
inline std::uint8_t* LowerBound(std::uint8_t* header, std::int32_t key) {
    std::uint8_t* result = header;
    std::uint8_t* node = *reinterpret_cast<std::uint8_t**>(header + 0x8);
    while (node != nullptr) {
        if (key > *reinterpret_cast<std::int32_t*>(node + 0x20)) {
            node = *reinterpret_cast<std::uint8_t**>(node + 0x18);
        } else {
            result = node;
            node = *reinterpret_cast<std::uint8_t**>(node + 0x10);
        }
    }
    return result;
}

// find() in the player map at +0x1b18; returns nullptr when absent.
inline std::uint8_t* FindPlayerNode(void* self, std::int32_t key) {
    std::uint8_t* header = static_cast<std::uint8_t*>(self) + 0x1b18;
    if (*reinterpret_cast<void**>(header + 0x8) == nullptr) return nullptr;
    std::uint8_t* n = LowerBound(header, key);
    if (n == header) return nullptr;
    if (key < *reinterpret_cast<std::int32_t*>(n + 0x20)) return nullptr;
    return n;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140203d80
std::uint64_t FunctionArray9_Dtor(std::uint8_t* self) {
    std::uint64_t r = 0;
    for (int off = 0x100; off >= 0; off -= 0x20) r = DestroyFunction(self + off, r);
    return r;
}

// 0x140203e90 / 0x140203ed0 / 0x140203f10
std::uint64_t FunctionPair_Dtor_140203e90(std::uint8_t* self) {
    DestroyFunction(self + 0x20, 0);
    return DestroyFunction(self, 0);
}
std::uint64_t FunctionPair_Dtor_140203ed0(std::uint8_t* self) {
    DestroyFunction(self + 0x20, 0);
    return DestroyFunction(self, 0);
}
std::uint64_t FunctionPair_Dtor_140203f10(std::uint8_t* self) {
    DestroyFunction(self + 0x20, 0);
    return DestroyFunction(self, 0);
}

// 0x140203f50
std::uint64_t CallbackContext_Dtor(std::uint8_t* self) {
    for (int off = 0x320; off >= 0xa0; off -= 0x20) DestroyFunction(self + off, 0);
    // std::map at +0x70 (root +0x80): _M_erase inlined at the top level.
    std::uint8_t* node = *reinterpret_cast<std::uint8_t**>(self + 0x80);
    while (node != nullptr) {
        sub_140252940(*reinterpret_cast<void**>(node + 0x18));
        std::uint8_t* left = *reinterpret_cast<std::uint8_t**>(node + 0x10);
        sub_140af1ff0(node, 0x30);
        node = left;
    }
    DestroyFunction(self + 0x50, 0);
    DestroyFunction(self + 0x30, 0);
    return DestroyFunction(self + 0x10, 0);
}

// ---------------------------------------------------------------------------
// 0x1402049a0
std::int32_t Player_GetStats12(void* self, std::int32_t id, std::uint32_t* out) {
    std::uint8_t* n = FindPlayerNode(self, id);
    if (n == nullptr) return 0;
    std::uint8_t* rec = At<std::uint8_t*>(At<void*>(n, 0x28), 0x12b8);
    if (rec == nullptr) return 0;
    out[0] = At<std::uint32_t>(rec, 0x1ac);
    out[1] = At<std::uint32_t>(rec, 0x1c8);
    out[2] = At<std::uint32_t>(rec, 0x135c);
    out[3] = At<std::uint32_t>(rec, 0x1364);
    out[4] = At<std::uint32_t>(rec, 0x1cc);
    out[5] = At<std::uint32_t>(rec, 0x1360);
    out[6] = At<std::uint32_t>(rec, 0x1b0);
    out[7] = At<std::uint32_t>(rec, 0x1b4);
    out[8] = At<std::uint32_t>(rec, 0x1368);
    out[9] = At<std::uint32_t>(rec, 0x136c);
    out[10] = At<std::uint32_t>(rec, 0x1370);
    out[11] = At<std::uint8_t>(rec, 0x1b8);
    return 1;
}

// 0x140204a90
std::int32_t Player_GetStats5(void* self, std::int32_t id, std::uint32_t* out) {
    std::uint8_t* n = FindPlayerNode(self, id);
    if (n == nullptr) return 0;
    std::uint8_t* rec = At<std::uint8_t*>(At<void*>(n, 0x28), 0x12b8);
    if (rec == nullptr) return 0;
    out[0] = At<std::uint32_t>(rec, 0x90);
    out[1] = At<std::uint32_t>(rec, 0x94);
    out[2] = At<std::uint32_t>(rec, 0x98);
    out[3] = At<std::uint32_t>(rec, 0x13b4);
    out[4] = At<std::uint32_t>(rec, 0x13b8);
    return 1;
}

// 0x140204b40
std::int32_t Player_GetNames(void* self, std::int32_t id, void* str_a, void* str_b, std::uint32_t* out_u,
                             bool* out_flag) {
    std::uint8_t* n = FindPlayerNode(self, id);
    if (n == nullptr) return 0;
    std::uint8_t* rec = At<std::uint8_t*>(At<void*>(n, 0x28), 0x12b8);
    if (rec == nullptr) return 0;
    if (At<void*>(self, 0x1900) == nullptr) return 0;
    sub_140ad2440(str_a, rec + 0x2890);
    sub_140ad2440(str_b, rec + 0x2810);
    std::uint32_t v = At<std::uint32_t>(rec, 0x118);
    void* owner = At<void*>(self, 0x1900);
    *out_u = v;
    std::uint8_t* p = static_cast<std::uint8_t*>(sub_14035d420(owner));
    bool f = false;
    if (p != nullptr) {
        f = true;
        if (At<std::int32_t>(p, 0x18) == 2000000000) f = At<void*>(p, 0x50) != nullptr;
    }
    *out_flag = f;
    return 1;
}

// 0x140204c50
std::int32_t Player_GetTriple(void* self, std::int32_t id, std::uint32_t* out_u, std::uint8_t* out_str) {
    std::uint8_t* n = FindPlayerNode(self, id);
    if (n == nullptr) return 0;
    std::uint8_t* rec = At<std::uint8_t*>(At<void*>(n, 0x28), 0x12b8);
    if (rec == nullptr) return 0;
    std::uint8_t* src = rec + 0x2830;
    for (std::int64_t i = 0; i != 3; ++i) {
        std::uint8_t* s = src;
        std::uint8_t* d = out_str;
        src += 0x20;
        out_str += 0x20;
        out_u[i] = rec[i + 0x11c];
        sub_140ad2440(d, s);
    }
    return 1;
}

// 0x140204d20 - std::map<int, 32-byte value> at +0x420, returned by value
// (zero when absent).
struct Record32 {
    std::uint8_t bytes[0x20];
};
static_assert(sizeof(Record32) == 0x20);

Record32* Map420_GetRecord(Record32* result, void* self, std::int32_t key) {
    std::uint8_t* header = static_cast<std::uint8_t*>(self) + 0x420;
    if (*reinterpret_cast<void**>(header + 0x8) != nullptr) {
        std::uint8_t* n = LowerBound(header, key);
        if (n != header && key >= At<std::int32_t>(n, 0x20)) {
            std::memcpy(result->bytes, n + 0x24, 0x10);
            std::memcpy(result->bytes + 0x10, n + 0x34, 0x10);
            return result;
        }
    }
    std::memset(result->bytes, 0, 0x20);
    return result;
}

// 0x140204da0
std::uint32_t Player_FillDisplayInfo(void* self, std::uint8_t* out) {
    std::int32_t key = At<std::int32_t>(out, 0x20);
    std::uint8_t* n = FindPlayerNode(self, key);
    if (n == nullptr) sub_140b99a80(GB_GP(const char, 0x140bf0d40));  // "map::at"
    std::uint8_t* obj = At<std::uint8_t*>(n, 0x28);
    std::uint8_t* rec = At<std::uint8_t*>(obj, 0x12b8);
    sub_1407907d0(obj);
    const float half = GB_G(float, 0x140bf1d48);  // 0.5f
    At<std::uint32_t>(out, 0x28) = At<std::uint32_t>(rec, 0x4);
    At<std::uint32_t>(out, 0x2c) = At<std::uint32_t>(rec, 0x8);
    At<float>(out, 0xd0) = At<float>(rec, 0xbc) - At<float>(rec, 0xc8) * half;
    At<float>(out, 0xd4) = At<float>(rec, 0xcc) - half * At<float>(rec, 0xd8);
    At<std::uint32_t>(out, 0x2c0) = At<std::uint32_t>(rec, 0x10c);
    At<std::uint32_t>(out, 0x2c4) = At<std::uint32_t>(rec, 0x110);
    At<std::uint8_t>(out, 0x2c8) = At<std::uint8_t>(rec, 0x85) != 0;
    At<std::uint8_t>(out, 0x2c9) = At<std::uint8_t>(rec, 0xb8) != 0;
    At<std::uint8_t>(out, 0x2d8) = At<std::uint8_t>(rec, 0xb9) != 0;
    At<std::uint32_t>(out, 0xd8) = At<std::uint32_t>(rec, 0x88);
    At<std::uint32_t>(out, 0xdc) = At<std::uint32_t>(rec, 0x8c);
    At<std::uint32_t>(out, 0x2cc) = At<std::uint32_t>(rec, 0xfc);
    std::uint32_t b = At<std::uint8_t>(At<void*>(obj, 0x1488), 0x74);
    At<std::uint8_t>(out, 0x2ca) = static_cast<std::uint8_t>(b);
    return b;
}

// ---------------------------------------------------------------------------
struct PlayerPos12 {
    std::uint32_t x;      // record +0x1a0
    std::uint32_t y;      // record +0x1a8
    std::uint32_t value;  // map +0x700 value or 0
};
static_assert(sizeof(PlayerPos12) == 12);

// 0x1402078e0
PlayerPos12* Player_GetPosAndValue(PlayerPos12* result, void* self, std::int32_t id) {
    std::uint8_t* n = FindPlayerNode(self, id);
    if (n == nullptr) sub_140b99a80(GB_GP(const char, 0x140bf0d40));  // "map::at"
    std::uint8_t* rec = At<std::uint8_t*>(At<void*>(n, 0x28), 0x12b8);
    std::uint8_t* header = static_cast<std::uint8_t*>(self) + 0x700;
    std::uint32_t value = 0;
    if (*reinterpret_cast<void**>(header + 0x8) != nullptr) {
        std::uint8_t* m = LowerBound(header, id);
        if (m != header && At<std::int32_t>(m, 0x20) <= id) value = At<std::uint32_t>(m, 0x24);
    }
    std::uint32_t x = At<std::uint32_t>(rec, 0x1a0);
    std::uint32_t y = At<std::uint32_t>(rec, 0x1a8);
    result->value = value;
    result->x = x;
    result->y = y;
    return result;
}

struct PlayerInfo20 {
    std::int32_t prop_111c;   // sub_1407ca770(obj+0x1470, 0x111c)
    std::uint32_t rec_13a4;
    std::int32_t tile_index;  // (entry - table) / 0x108 + 1, or 0
    std::uint32_t rec_139;
    std::uint32_t rec_1042;
};
static_assert(sizeof(PlayerInfo20) == 20);

// 0x140207a20
PlayerInfo20* Player_GetInfo20(PlayerInfo20* result, void* self, std::int32_t id) {
    std::uint8_t* n = FindPlayerNode(self, id);
    if (n == nullptr) {
        std::memset(result, 0, sizeof(PlayerInfo20));
        return result;
    }
    std::uint8_t* rec = At<std::uint8_t*>(At<void*>(n, 0x28), 0x12b8);
    float r[4];
    sub_1407e3b80(r, rec);
    const float half = GB_G(float, 0x140bf1d48);  // 0.5f
    float cy = (r[3] - r[1]) * half + r[1];
    float cx = (r[2] - r[0]) * half + r[0];
    void* hit = sub_14079c0b0(At<std::uint32_t>(self, 0x1960), At<std::uint32_t>(self, 0x1964),
                              At<void*>(self, 0x1968), cx, cy);
    result->prop_111c = sub_1407ca770(At<void*>(At<void*>(n, 0x28), 0x1470), 0x111c);
    result->rec_13a4 = At<std::uint32_t>(rec, 0x13a4);
    std::int32_t idx = 0;
    if (hit != nullptr) {
        std::int64_t diff = (reinterpret_cast<std::int64_t>(hit) -
                             *reinterpret_cast<std::int64_t*>(At<void*>(self, 0x1968))) >> 3;
        idx = static_cast<std::int32_t>(static_cast<std::uint32_t>(diff) * 0xbdef7bdfu + 1u);
    }
    result->tile_index = idx;
    result->rec_139 = At<std::uint8_t>(rec, 0x139);
    result->rec_1042 = At<std::uint8_t>(rec, 0x1042);
    return result;
}

struct PlayerTileInfo16 {
    std::uint32_t rec_1384;
    std::uint32_t tile_14;   // u16 at tile +0x14
    std::uint32_t tile_e8;
    std::uint32_t tile_e4;   // u8 at tile +0xe4
};
static_assert(sizeof(PlayerTileInfo16) == 16);

// 0x140207bb0
PlayerTileInfo16* Player_GetTileInfo(PlayerTileInfo16* result, void* self, std::int32_t id) {
    std::uint8_t* n = FindPlayerNode(self, id);
    if (n == nullptr) {
        std::memset(result, 0, sizeof(PlayerTileInfo16));
        return result;
    }
    std::uint8_t* rec = At<std::uint8_t*>(At<void*>(n, 0x28), 0x12b8);
    float r[4];
    sub_1407e3b80(r, rec);
    const float half = GB_G(float, 0x140bf1d48);  // 0.5f
    float cy = (r[3] - r[1]) * half + r[1];
    float cx = (r[2] - r[0]) * half + r[0];
    std::uint8_t* tile = static_cast<std::uint8_t*>(sub_14079c0b0(
        At<std::uint32_t>(self, 0x1960), At<std::uint32_t>(self, 0x1964), At<void*>(self, 0x1968), cx, cy));
    std::uint32_t a = 0, b = 0, c = 0;
    result->rec_1384 = At<std::uint32_t>(rec, 0x1384);
    if (tile != nullptr) {
        a = At<std::uint16_t>(tile, 0x14);
        b = At<std::uint32_t>(tile, 0xe8);
        c = At<std::uint8_t>(tile, 0xe4);
    }
    result->tile_e4 = c;
    result->tile_14 = a;
    result->tile_e8 = b;
    return result;
}

}  // namespace gt::enet

GB_HOOK(0x140203d80, gt::enet::FunctionArray9_Dtor)
GB_HOOK(0x140203e90, gt::enet::FunctionPair_Dtor_140203e90)
GB_HOOK(0x140203ed0, gt::enet::FunctionPair_Dtor_140203ed0)
GB_HOOK(0x140203f10, gt::enet::FunctionPair_Dtor_140203f10)
GB_HOOK(0x140203f50, gt::enet::CallbackContext_Dtor)
GB_HOOK(0x1402049a0, gt::enet::Player_GetStats12)
GB_HOOK(0x140204a90, gt::enet::Player_GetStats5)
GB_HOOK(0x140204b40, gt::enet::Player_GetNames)
GB_HOOK(0x140204c50, gt::enet::Player_GetTriple)
GB_HOOK(0x140204d20, gt::enet::Map420_GetRecord)
GB_HOOK(0x140204da0, gt::enet::Player_FillDisplayInfo)
GB_HOOK(0x1402078e0, gt::enet::Player_GetPosAndValue)
GB_HOOK(0x140207a20, gt::enet::Player_GetInfo20)
GB_HOOK(0x140207bb0, gt::enet::Player_GetTileInfo)
