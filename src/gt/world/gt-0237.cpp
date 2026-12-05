// Batch gt-0237 (index 236): native world-view tile drawing helpers and the
// recording renderer used by the "Native world draw order" self-check.
// Translated 1:1 from text/chunks/14033eae0.asm (Hex-Rays used as a hint).
// Object layouts are only partially known, so fields are accessed by offset
// (GB_FIELD); see the "layout:" comments.
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime (original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
int sub_140af2500(void* guard);                                   // __cxa_guard_acquire
void sub_140af2630(void* guard);                                  // __cxa_guard_release
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // std::logic_error::~logic_error
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
void* sub_140aec1b0(void* node);                                  // std::_Rb_tree_decrement

// original code
void sub_1405d4b90(void* obj, std::uint32_t flag);
void sub_1405e01a0(void* obj, float f1, float f2, std::int32_t i3, std::int32_t i4, void* p5,
                   std::int32_t i6, std::int32_t i7, float f8, void* p9, std::int32_t b10,
                   std::int32_t b11, void* batch, void* p13);
void sub_1405c0e40(float* out, const float* in, std::int32_t align);
void sub_1405c0d60(const char* msg);
void sub_1405df650(void* batch, void* obj, float* rect, float* tex, std::int32_t a9);
void sub_1405e3160(void* self, void* a2, float a3, float a4);
void sub_1402c74d0(void* list, std::uint32_t idx, float* pos, float f, std::int32_t i4,
                   std::int32_t i5, std::int32_t i6, std::int32_t i7, std::int32_t i8);
std::uint8_t sub_1408220d0(std::uint32_t idx, void* p);
void sub_140823020(void* a, void* frame, void* b);
std::int32_t sub_14073eba0(void* rec, std::int32_t off);
std::uint8_t sub_14073eb40(void* rec, std::int32_t off);
std::uint16_t sub_14073ead0(void* rec, std::int32_t off);
void sub_140343050(void* node);
void sub_140343200(void* node);
void sub_140343790(void* out, void* self, std::uint16_t idx);
}

namespace gt::world {
namespace {

#define F(T, B, O) GB_FIELD(T, B, O)

using Fn0 = void (*)(void*, void*, std::uint8_t*);
using Fn1 = void (*)(void*, void*);
using Fn2 = std::uint8_t (*)(void*, std::uint64_t*);
using Fn3 = char* (*)(void*);
using Fn4 = void (*)(void*, void*, char*, std::uint8_t*, std::uint8_t*);
using Fn5 = void (*)(void*, char*, std::int32_t*);
using Fn6 = void (*)(void*, void*, void*);

constexpr std::uint64_t kDrawTileGuard = 0x140deeaa8;  // static-local guard
constexpr std::uint64_t kDrawTileFlag = 0x140deeaa0;   // getenv("GT_DRAWTILE_IMMEDIATE") != 0
constexpr std::uint64_t kBatchPtr = 0x140d09930;       // pointer to the global batcher (0x140ded800)

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowLogicError(std::uint64_t msg_va) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, GB_GP(const char, msg_va));
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// "DrawTile tile index outside the frame list"
[[noreturn]] void ThrowFrameList() { ThrowLogicError(0x140c2a3f0); }

// Static local: bool immediate = getenv("GT_DRAWTILE_IMMEDIATE") != nullptr;
void InitDrawTileFlag() {
    if (__atomic_load_n(GB_GP(std::uint8_t, kDrawTileGuard), __ATOMIC_ACQUIRE) == 0) {
        if (sub_140af2500(GB_GP(void, kDrawTileGuard)) != 0) {
            GB_G(std::uint8_t, kDrawTileFlag) =
                std::getenv(GB_GP(const char, 0x140c2a3a0)) != nullptr;
            sub_140af2630(GB_GP(void, kDrawTileGuard));
        }
    }
}

// std::map<uint64_t, Obj*> at self+0x498 (header), root at +0x4a0;
// node: left +0x10, right +0x18, key +0x20, value +0x28.
char* MapFind498(char* self, std::uint64_t key, bool* found) {
    char* header = self + 0x498;
    char* x = F(char*, self, 0x4a0);
    char* y = header;
    while (x != nullptr) {
        if (F(std::uint64_t, x, 0x20) >= key) {
            y = x;
            x = F(char*, x, 0x10);
        } else {
            x = F(char*, x, 0x18);
        }
    }
    *found = (header != y && key >= F(std::uint64_t, y, 0x20));
    return y;
}

using KeyInvoker = char* (*)(void*, std::uint64_t*);

// std::function<Frame*(uint64_t)> at self+0x138 (manager +0x148, invoker +0x150)
char* LookupFrame(char* self, std::uint64_t* key) {
    if (F(void*, self, 0x148) == nullptr) sub_140b99cb0();
    return F(KeyInvoker, self, 0x150)(self + 0x138, key);
}

std::uint64_t RecCount(char* list) {  // vector of 0x118-byte records, signed element count
    return static_cast<std::uint64_t>(
        (static_cast<std::int64_t>(F(char*, list, 0x10) - F(char*, list, 0x8)) >> 3) *
        static_cast<std::int64_t>(0xaf8af8af8af8af8bull));
}

}  // namespace

// 0x140342d80
std::uint64_t Get128(char* self) { return F(std::uint64_t, self, 0x128); }
// 0x140342d90
std::uint32_t Get198(char* self) { return F(std::uint32_t, self, 0x198); }
// 0x140342da0
void Nop_342da0() {}
// 0x140342db0
std::uint64_t Get130(char* self) { return F(std::uint64_t, self, 0x130); }

// 0x140342dc0: 10-entry u32 table at 0x140c2b040, 0xffffffff otherwise.
std::uint32_t ColorTable_c2b040(void*, std::uint32_t idx) {
    if (idx > 9) return 0xffffffffu;
    return GB_GP(const std::uint32_t, 0x140c2b040)[idx];
}

// 0x140342de0: resize the recorded object of a tile.
void SetTileObjectSize(char* self, char* tile, std::int32_t w, std::int32_t h) {
    if (tile == nullptr) return;
    if (F(char*, self, 0x4a0) == nullptr) return;
    bool found;
    char* n = MapFind498(self, reinterpret_cast<std::uint64_t>(tile), &found);
    if (!found) return;
    char* obj = F(char*, n, 0x28);
    if (obj == nullptr) return;
    std::int32_t v = F(std::int32_t, obj, 0x24);
    F(float, obj, 0x7c) = static_cast<float>(w);
    F(float, obj, 0x80) = static_cast<float>(h);
    F(std::int32_t, obj, 0x74) = v / w;
    F(std::int32_t, obj, 0x78) = v / h;
    std::uint8_t flag = 0;
    std::int32_t e = 0;
    if (F(std::int32_t, obj, 0x18) == 2000000000 && F(std::uint64_t, obj, 0x50) == 0) {
        flag = 1;
        e = 2000000000;
    }
    F(std::int32_t, tile, 0x4) = e;
    F(std::uint8_t, tile, 0xc) = flag;
    F(std::int32_t, tile, 0x10) = F(std::int32_t, obj, 0x74);
    F(std::int32_t, tile, 0x14) = F(std::int32_t, obj, 0x78);
    F(std::int32_t, tile, 0x8) = F(std::int32_t, obj, 0x34);
}

// 0x140342ed0: MT19937-style seeding with multiplier 69069.
void* SeedRandom(char* self, std::int32_t seed) {
    std::uint32_t* st = F(std::uint32_t*, self, 0x4c0);
    std::uint32_t* p = st + 2;
    std::uint32_t* end = st + 625;
    st[1] = static_cast<std::uint32_t>(seed);
    std::uint32_t v = static_cast<std::uint32_t>(seed);
    do {
        v *= 69069u;
        *p++ = v;
    } while (end != p);
    st[625] = 624;
    st[0] = static_cast<std::uint32_t>(seed);
    return p;
}

// 0x140342f30
std::uint32_t Get110_38(char* self) { return F(std::uint32_t, F(char*, self, 0x110), 0x38); }

// 0x140342f40
std::uint32_t Get110_10c(char* self) {
    char* p = F(char*, self, 0x110);
    std::uint16_t v = F(std::uint16_t, p, 0x10c);
    if (v == 0) v = F(std::uint16_t, p, 0x108);
    return v;
}

// 0x140342f60: 4-entry u32 table through the pointer at 0x140d094b0.
std::uint32_t ColorTable_d094b0(void*, std::uint8_t idx) {
    if (idx > 3) return 0x808080ffu;
    return GB_G(const std::uint32_t*, 0x140d094b0)[idx];
}

// 0x140342f80
std::uint32_t SplitIndex16(void*, std::int32_t v, std::int32_t* x, std::int32_t* y) {
    *y = v / 16;
    *x = v % 16;
    return static_cast<std::uint32_t>(v >> 31) >> 28;
}

// 0x140342fb0: std::function<void(T, bool)> at +0x300 called with false.
void Record_342fb0(char* self, void*, void*, void*, void*, void*, void* a7) {
    if (F(void*, self, 0x310) != nullptr) {
        std::uint8_t b = 0;
        F(Fn0, self, 0x318)(self + 0x300, a7, &b);
        F(std::int32_t, self, 0xac) += 1;
    } else {
        F(std::int32_t, self, 0xb4) += 1;
    }
}

// 0x140343000: same callback with true.
void Record_343000(char* self, void*, void*, void*, void* a5) {
    if (F(void*, self, 0x310) != nullptr) {
        std::uint8_t b = 1;
        F(Fn0, self, 0x318)(self + 0x300, a5, &b);
        F(std::int32_t, self, 0xb0) += 1;
    } else {
        F(std::int32_t, self, 0xb4) += 1;
    }
}

// 0x140343050 / 0x140343200: std::_Rb_tree::_M_erase (node size 0x30).
void RbErase_343050(char* x) {
    while (x != nullptr) {
        sub_140343050(F(char*, x, 0x18));
        char* y = F(char*, x, 0x10);
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}
void RbErase_343200(char* x) {
    while (x != nullptr) {
        sub_140343200(F(char*, x, 0x18));
        char* y = F(char*, x, 0x10);
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}

namespace {
// std::string-style compare(a, b): memcmp of the common prefix, then the
// length difference clamped to int.  big_pos/big_neg report the clamp.
std::int32_t KeyCompare(const char* ad, std::uint64_t al, const char* bd, std::uint64_t bl, bool* big_pos,
                        bool* big_neg) {
    *big_pos = false;
    *big_neg = false;
    std::uint64_t n = bl <= al ? bl : al;
    if (n != 0) {
        std::int32_t r = std::memcmp(ad, bd, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(al - bl);
    if (d > 0x7fffffffLL) {
        *big_pos = true;
        return 1;
    }
    if (d < -0x80000000LL) {
        *big_neg = true;
        return -1;
    }
    return static_cast<std::int32_t>(d);
}
}  // namespace

// 0x1403433b0: _Rb_tree<string-key>::_M_get_insert_unique_pos for key (data, len);
// tree: header +0x8, root +0x10, leftmost +0x18; node key: data +0x20, length +0x28.
void** GetInsertUniquePos(void** result, char* tree, const char* kd, std::uint64_t kl) {
    char* x = F(char*, tree, 0x10);
    char* y;
    char* j;
    bool bp, bn;
    if (x == nullptr) {
        y = tree + 0x8;
        goto comp_true;
    }
    for (;;) {
        y = x;
        std::int32_t r = KeyCompare(kd, kl, F(const char*, x, 0x20), F(std::uint64_t, x, 0x28), &bp, &bn);
        if (r < 0) {
            x = F(char*, x, 0x10);
            if (x == nullptr) goto comp_true;
        } else {
            x = F(char*, x, 0x18);
            if (x == nullptr) break;
        }
    }
    j = y;
    goto check_j;
comp_true:
    if (F(char*, tree, 0x18) == y) {
        result[0] = nullptr;
        result[1] = y;
        return result;
    }
    j = static_cast<char*>(sub_140aec1b0(y));
check_j: {
        std::int32_t r = KeyCompare(F(const char*, j, 0x20), F(std::uint64_t, j, 0x28), kd, kl, &bp, &bn);
        char* first = j;
        char* second = y;
        if (bp) {
            second = nullptr;
        } else if (bn) {
            first = nullptr;
        } else if (r < 0) {
            first = nullptr;
        } else {
            second = nullptr;
        }
        result[0] = first;
        result[1] = second;
        return result;
    }
}

// 0x140343500 / 0x140343530 / 0x140343560: std::function<R()>::operator()
// tail calls (integer argument registers are forwarded unchanged).
using Invoker4 = std::uint64_t (*)(void*, std::uint64_t, std::uint64_t, std::uint64_t);
std::uint64_t CallFn_158(char* self, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4) {
    if (F(void*, self, 0x168) == nullptr) sub_140b99cb0();
    return F(Invoker4, self, 0x170)(self + 0x158, a2, a3, a4);
}
std::uint64_t CallFn_178(char* self, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4) {
    if (F(void*, self, 0x188) == nullptr) sub_140b99cb0();
    return F(Invoker4, self, 0x190)(self + 0x178, a2, a3, a4);
}
std::uint64_t CallFn_2a0(char* self, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4) {
    if (F(void*, self, 0x2b0) == nullptr) sub_140b99cb0();
    return F(Invoker4, self, 0x2b8)(self + 0x2a0, a2, a3, a4);
}

// 0x140343590: std::function<T()> at a2+0x1e0 returning T by hidden pointer.
void* CallFn_1e0(void* result, char* a2) {
    if (F(void*, a2, 0x1f0) == nullptr) sub_140b99cb0();
    F(Fn1, a2, 0x1f8)(result, a2 + 0x1e0);
    return result;
}

// 0x1403435d0: std::function<bool(uint64_t)> at +0x2c0.
std::uint32_t CallPred_2c0(char* self, const std::uint64_t* a2) {
    if (a2 == nullptr) return 0;
    std::uint64_t v = *a2;
    if (F(void*, self, 0x2d0) == nullptr) sub_140b99cb0();
    return F(Fn2, self, 0x2d8)(self + 0x2c0, &v);
}

// 0x140343620 / 0x140343650: std::function<R()> inside the object at +0x130.
std::uint64_t CallFn_130_180(char* self, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4) {
    char* o = F(char*, self, 0x130);
    if (F(void*, o, 0x190) == nullptr) sub_140b99cb0();
    return F(Invoker4, o, 0x198)(o + 0x180, a2, a3, a4);
}
std::uint64_t CallFn_130_1a0(char* self, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4) {
    char* o = F(char*, self, 0x130);
    if (F(void*, o, 0x1b0) == nullptr) sub_140b99cb0();
    return F(Invoker4, o, 0x1b8)(o + 0x1a0, a2, a3, a4);
}

// 0x140343680: classify the item record (+0x108 -> vector of 0x118-byte records).
std::uint32_t ItemKindClass(char* self, const std::int32_t* idx) {
    char* list = F(char*, self, 0x108);
    if (list == nullptr) return 0;
    std::int32_t i = *idx;
    if (i < 0) return 0;
    char* b = F(char*, list, 0x8);
    std::uint64_t n = static_cast<std::uint64_t>((F(char*, list, 0x10) - b) >> 3) * 0xaf8af8af8af8af8bull;
    if (static_cast<std::uint64_t>(static_cast<std::uint32_t>(i)) >= n) return 0;
    std::int32_t v = sub_14073eba0(b + 0x118ull * static_cast<std::uint32_t>(i), 4);
    if (v > 21) {
        if (v > 36) {
            if (v == 37 || v == 64) return 7;
            return (v == 107) ? 8u : 0u;
        }
        return static_cast<std::uint8_t>((static_cast<std::uint32_t>(v - 22) <= 1) | (v == 28));
    }
    if (v > 17) {
        if (v == 18) return 1;
        if (v == 19) return 3;
        return (v == 20) ? 8u : 0u;
    }
    if (v == 0) return 0;
    if (v == 3) return 6;
    return (v == 8) ? 5u : 0u;
}

// 0x140343790: cached 40-byte item info (+0x388 vector, +0x3a0 valid bytes).
void* ItemInfoCached(void* out, char* self, std::uint16_t idx) {
    char* list = F(char*, self, 0x108);
    std::uint64_t i = idx;
    if (list != nullptr) {
        char* vb = F(char*, self, 0x388);
        std::uint64_t n = static_cast<std::uint64_t>((F(char*, self, 0x390) - vb) >> 3) * 0xcccccccccccccccdull;
        if (i < n) {
            if (F(std::uint8_t*, self, 0x3a0)[i] == 0) {
                char* rec = F(char*, list, 0x8) + 0x118 * i;
                std::int32_t next72 = 0;
                std::int32_t v0 = sub_14073eba0(rec, 0);
                std::int32_t v4 = sub_14073eba0(rec, 4);
                std::int32_t v28 = sub_14073eba0(rec, 0x1c);
                std::int32_t v40 = sub_14073eba0(rec, 0x28);
                std::int32_t v108 = sub_14073eba0(rec, 0x6c);
                std::uint8_t b36 = sub_14073eb40(rec, 0x24);
                std::uint8_t b37 = sub_14073eb40(rec, 0x25);
                std::uint16_t w54 = sub_14073ead0(rec, 0x36);
                std::int32_t v72 = sub_14073eba0(rec, 0x48);
                std::int32_t v76 = sub_14073eba0(rec, 0x4c);
                char* rb = F(char*, list, 0x8);
                std::uint64_t j = static_cast<std::uint64_t>(idx) + 1;
                std::uint64_t rn = static_cast<std::uint64_t>((F(char*, list, 0x10) - rb) >> 3) * 0xaf8af8af8af8af8bull;
                std::int32_t next76 = 0;
                if (j < rn) {
                    next72 = sub_14073eba0(rb + 0x118 * j, 0x48);
                    next76 = sub_14073eba0(F(char*, list, 0x8) + 0x118 * j, 0x4c);
                }
                char* e = F(char*, self, 0x388) + 40 * i;
                F(std::int32_t, e, 0x1c) = v72;
                F(std::int32_t, e, 0x20) = v76;
                F(std::uint8_t, e, 0x24) = b36;
                F(std::uint8_t, e, 0x25) = b37;
                F(std::int32_t, e, 0x18) = next76;
                F(std::int32_t, e, 0x0) = v0;
                F(std::int32_t, e, 0x4) = v4;
                F(std::int32_t, e, 0x8) = v28;
                F(std::int32_t, e, 0xc) = v40;
                F(std::int32_t, e, 0x10) = v108;
                F(std::int32_t, e, 0x14) = next72;
                F(std::uint16_t, e, 0x26) = w54;
                F(std::uint8_t*, self, 0x3a0)[i] = 1;
                vb = F(char*, self, 0x388);
            }
            std::memcpy(out, vb + 40 * i, 40);
            return out;
        }
    }
    std::memset(out, 0, 40);
    return out;
}

// 0x140343a10
void* ItemInfo(void* out, char* self, std::int32_t idx) {
    if (F(void*, self, 0x108) != nullptr && idx >= 0) {
        std::uint64_t n = static_cast<std::uint64_t>(
            (static_cast<std::int64_t>(F(char*, self, 0x390) - F(char*, self, 0x388)) >> 3) *
            static_cast<std::int64_t>(0xcccccccccccccccdull));
        if (static_cast<std::uint64_t>(static_cast<std::uint32_t>(idx)) < n) {
            sub_140343790(out, self, static_cast<std::uint16_t>(idx));
            return out;
        }
    }
    std::memset(out, 0, 40);
    return out;
}

// 0x140343a90
void SetTileObjectFlag(char* self, char* tile, std::uint8_t flag) {
    if (tile == nullptr) return;
    if (F(char*, self, 0x4a0) == nullptr) return;
    bool found;
    char* n = MapFind498(self, reinterpret_cast<std::uint64_t>(tile), &found);
    if (!found) return;
    char* obj = F(char*, n, 0x28);
    if (obj == nullptr) return;
    sub_1405d4b90(obj, flag);
}

// 0x140343b10: record a DrawTile command.
// layout: cmd +0 key, +8 use_fn, +0xc/+0x10 float, +0x14/+0x18 int x/y,
//         +0x1c 8 bytes, +0x20 float, +0x24/+0x28 int, +0x2c float,
//         +0x30 8 bytes, +0x38/+0x39/+0x3a bytes
void RecordDrawTile(char* self, char* cmd) {
    F(std::int32_t, self, 0x3c) += 1;
    char* obj = nullptr;
    std::uint64_t key;
    if (F(std::uint8_t, cmd, 0x8) != 0) {
        if (F(void*, self, 0x210) == nullptr) sub_140b99cb0();
        obj = F(Fn3, self, 0x218)(self + 0x200);
        if (obj == nullptr) {
            F(std::int32_t, self, 0xc0) += 1;
            return;
        }
        if (F(std::uint8_t, cmd, 0x8) != 0) goto draw;
        key = F(std::uint64_t, cmd, 0);
    } else {
        key = F(std::uint64_t, cmd, 0);
        if (key == 0 || F(char*, self, 0x4a0) == nullptr) {
            F(std::int32_t, self, 0xc0) += 1;
            return;
        }
        bool found;
        char* n = MapFind498(self, key, &found);
        if (!found || (obj = F(char*, n, 0x28)) == nullptr) {
            F(std::int32_t, self, 0xc0) += 1;
            return;
        }
    }
    if (F(std::uint64_t, self, 0x20) == key && F(std::uint8_t, self, 0x28) == 0) {
        F(std::uint8_t, self, 0x28) = 1;
        F(std::int32_t, self, 0x2c) = F(std::int32_t, cmd, 0x14);
        F(float, self, 0x34) = F(float, cmd, 0x1c);
        F(std::int32_t, self, 0x30) = F(std::int32_t, cmd, 0x18);
        F(float, self, 0x38) = F(float, cmd, 0x20);
    }
draw: {
        std::int32_t x = F(std::int32_t, cmd, 0x14);
        bool out_of_range = true;
        if (x >= 0) {
            std::int32_t y = F(std::int32_t, cmd, 0x18);
            if (y >= 0 && x < F(std::int32_t, obj, 0x74) && y < F(std::int32_t, obj, 0x78))
                out_of_range = false;
        }
        if (out_of_range) F(std::int32_t, self, 0xc4) += 1;
        std::uint8_t use_batch = F(std::uint8_t, cmd, 0x3a);
        alignas(16) std::uint8_t zero16[16] = {};
        InitDrawTileFlag();
        void* batch = nullptr;
        if (use_batch != 0 && GB_G(std::uint8_t, kDrawTileFlag) == 0) batch = GB_G(void*, kBatchPtr);
        std::uint64_t c1c = F(std::uint64_t, cmd, 0x1c);
        std::uint64_t c30 = F(std::uint64_t, cmd, 0x30);
        sub_1405e01a0(obj, F(float, cmd, 0xc), F(float, cmd, 0x10), F(std::int32_t, cmd, 0x14),
                      F(std::int32_t, cmd, 0x18), &c1c, F(std::int32_t, cmd, 0x24),
                      F(std::int32_t, cmd, 0x28), F(float, cmd, 0x2c), &c30,
                      F(std::uint8_t, cmd, 0x38), F(std::uint8_t, cmd, 0x39), batch, zero16);
    }
}

// 0x140343dc0: record a DrawTileRect (scaled/aligned quad with flip flags).
void RecordDrawTileRect(char* self, char* tile, float x, float y, const float* r, float sx, float sy,
                        std::int32_t align, std::int32_t a9, std::uint8_t flip_x, std::uint8_t flip_y,
                        std::uint8_t a12) {
    F(std::int32_t, self, 0x3c) += 1;
    bool found = false;
    char* n = nullptr;
    if (tile != nullptr && F(char*, self, 0x4a0) != nullptr)
        n = MapFind498(self, reinterpret_cast<std::uint64_t>(tile), &found);
    char* obj = found ? F(char*, n, 0x28) : nullptr;
    if (obj == nullptr) {
        F(std::int32_t, self, 0xc0) += 1;
        return;
    }
    F(std::int32_t, obj, 0x34) = F(std::int32_t, tile, 0x8);
    InitDrawTileFlag();
    void* batch = nullptr;
    if (a12 != 0 && GB_G(std::uint8_t, kDrawTileFlag) == 0) batch = GB_G(void*, kBatchPtr);
    if (!(sy == 0.0f && sx == 0.0f)) {
        float r3 = r[3];
        float r2 = r[2];
        float r1 = r[1];
        float r0 = r[0];
        float h = r3 - r1;
        float w = r2 - r0;
        float tu0 = r2, tu1 = r0, tv0 = r3, tv1 = r1;
        if (flip_x == 0) {
            tu0 = r0;
            tu1 = r2;
        }
        if (flip_y == 0) {
            tv0 = r1;
            tv1 = r3;
        }
        alignas(16) float tex[4] = {tu0, tv0, tu1, tv1};
        float sxm = sx - 1.0f;
        float sym = sy - 1.0f;
        alignas(16) float rect[4];
        if (align == 0) {
            float x2 = x + w;
            float x1 = x + 0.0f;
            float y1 = 0.0f + y;
            float y2 = y + h;
            rect[0] = x1;
            rect[1] = y1;
            rect[2] = (x2 - x1) * sxm + x2;
            rect[3] = (y2 - y1) * sym + y2;
        } else {
            float in[2] = {tu1 - tu0, tv1 - tv0};
            float off[2];
            sub_1405c0e40(off, in, align);
            float X = x - off[0];
            float Y = y - off[1];
            float X2 = X + w;
            float X1 = X + 0.0f;
            float Y1 = 0.0f + Y;
            float Y2 = Y + h;
            float dh = (Y2 - Y1) * sym;
            float dw = (X2 - X1) * sxm;
            switch (align) {
                case 1: {
                    float hw = dw * 0.5f;
                    float hh = dh * 0.5f;
                    rect[0] = X1 - hw; rect[1] = Y1 - hh; rect[2] = X2 + hw; rect[3] = hh + Y2;
                    break;
                }
                case 2: {
                    float hw = 0.5f * dw;
                    rect[0] = X1 - hw; rect[1] = Y1 - dh; rect[2] = hw + X2; rect[3] = Y2;
                    break;
                }
                case 3:
                    rect[0] = X1 - dw; rect[1] = Y1; rect[2] = X2; rect[3] = dh + Y2;
                    break;
                case 4:
                    rect[0] = X1; rect[1] = Y1 - dh; rect[2] = X2 + dw; rect[3] = Y2;
                    break;
                case 5: {
                    float hw = 0.5f * dw;
                    rect[0] = X1 - hw; rect[1] = Y1; rect[2] = hw + X2; rect[3] = Y2 + dh;
                    break;
                }
                case 6: {
                    float hh = 0.5f * dh;
                    rect[0] = X1; rect[1] = Y1 - hh; rect[2] = X2 + dw; rect[3] = hh + Y2;
                    break;
                }
                case 7:
                    rect[0] = X1 - dw; rect[1] = Y1 - dh; rect[2] = X2; rect[3] = Y2;
                    break;
                case 8: {
                    float hh = 0.5f * dh;
                    rect[0] = X1 - dw; rect[1] = Y1 - hh; rect[2] = X2; rect[3] = hh + Y2;
                    break;
                }
                default:
                    sub_1405c0d60(GB_GP(const char, 0x140c2a3b6));  // "Unknown alignment"
                    rect[0] = X1; rect[1] = Y1; rect[2] = X2; rect[3] = Y2;
                    break;
            }
        }
        if (batch != nullptr) {
            sub_1405df650(batch, obj, rect, tex, a9);
        } else {
            std::uint64_t zero = 0;
            GB_VCALL(void(void*, float*, float*, std::int32_t, std::int32_t, std::uint64_t*), obj, 0x20)(
                obj, rect, tex, a9, 0, &zero);
        }
    }
    F(std::int32_t, obj, 0x34) = 2;
    std::uint8_t flag = 0;
    std::int32_t e = 0;
    if (F(std::int32_t, obj, 0x18) == 2000000000 && F(std::uint64_t, obj, 0x50) == 0) {
        flag = 1;
        e = 2000000000;
    }
    F(std::int32_t, tile, 0x4) = e;
    F(std::uint8_t, tile, 0xc) = flag;
    F(std::int32_t, tile, 0x10) = F(std::int32_t, obj, 0x74);
    std::int32_t v78 = F(std::int32_t, obj, 0x78);
    F(std::int32_t, tile, 0x8) = 2;
    F(std::int32_t, tile, 0x14) = v78;
}

// 0x140344560
void AddItemAt(char* self, const std::int32_t* idx, float px, float py, float f5, std::int32_t a6,
               std::int32_t a7, std::int32_t a8, std::int32_t a9) {
    sub_1405e3160(self, const_cast<std::int32_t*>(idx), px, py);
    char* list = F(char*, self, 0x108);
    if (list == nullptr) return;
    std::int32_t i = *idx;
    if (i < 0) return;
    if (static_cast<std::uint64_t>(static_cast<std::uint32_t>(i)) >= RecCount(list)) return;
    alignas(8) float pos[2] = {px, py};
    sub_1402c74d0(list, static_cast<std::uint32_t>(i), pos, f5, a6, a7, a9, 0, a8);
}

// 0x140344630
std::uint32_t ItemFlag_344630(char* self, std::int32_t idx) {
    char* p = F(char*, self, 0x118);
    if (p == nullptr) return 0;
    char* list = F(char*, self, 0x108);
    if (idx < 0 || list == nullptr) return 0;
    if (static_cast<std::uint64_t>(static_cast<std::uint32_t>(idx)) >= RecCount(list)) return 0;
    return sub_1408220d0(static_cast<std::uint32_t>(idx), p + 0x60);
}

// 0x1403446a0
void UpdateTileFrame(char* self, char* tile) {
    if (F(void*, self, 0x118) == nullptr || F(void*, self, 0x120) == nullptr) return;
    std::uint64_t key = F(std::uint64_t, tile, 0);
    char* fr = LookupFrame(self, &key);
    if (fr == nullptr) ThrowFrameList();
    F(float, fr, 0xd4) = F(float, tile, 0x2c);
    F(std::uint8_t, fr, 0xd8) = F(std::uint8_t, tile, 0x30);
    sub_140823020(F(void*, self, 0x120), fr, F(void*, self, 0x118));
    F(float, tile, 0x2c) = F(float, fr, 0xd4);
}

// 0x140344790
std::uint32_t TileFrameResult(char* self, char* tile, std::int32_t a3) {
    alignas(8) std::uint8_t buf[16];
    std::uint64_t key = F(std::uint64_t, tile, 0);
    std::memcpy(buf, &key, 8);
    if (F(void*, self, 0x148) == nullptr) sub_140b99cb0();
    char* fr = F(KeyInvoker, self, 0x150)(self + 0x138, reinterpret_cast<std::uint64_t*>(buf));
    if (fr == nullptr) ThrowFrameList();
    std::uint8_t is1 = F(std::uint8_t, tile, 0x30) == 1;
    std::uint8_t b380 = F(std::uint8_t, self, 0x380);
    std::uint8_t b3f = static_cast<std::uint8_t>(a3);
    F(std::int32_t, self, 0xc) += 1;
    std::uint8_t b3e = b380;
    F(std::uint8_t, self, 0x8) = static_cast<std::uint8_t>(is1 & static_cast<std::uint8_t>(a3));
    if (F(void*, self, 0x270) == nullptr) sub_140b99cb0();
    F(Fn4, self, 0x278)(buf, self + 0x260, fr, &b3f,
                                                                                &b3e);
    std::uint64_t lo;
    std::uint32_t hi;
    std::memcpy(&lo, buf, 8);
    std::memcpy(&hi, buf + 8, 4);
    F(std::uint64_t, self, 0x10) = lo;
    F(std::uint32_t, self, 0x18) = hi;
    return static_cast<std::uint32_t>(lo);
}

// 0x140344890: tile frame centre in pixels (+0xe = x,y bytes).
void TileFrameCenter(char* self, const std::uint64_t* tile, float* ox, float* oy) {
    std::uint64_t key = *tile;
    if (LookupFrame(self, &key) == nullptr) ThrowFrameList();
    std::uint16_t v = F(std::uint16_t, tile, 0xe);
    *ox = static_cast<float>(static_cast<std::int32_t>(v & 0xff)) * 32.0f + 16.0f;
    *oy = static_cast<float>(static_cast<std::int32_t>(v >> 8)) * 32.0f + 16.0f;
}

// 0x140344970: tile frame origin in pixels.
void TileFrameOrigin(char* self, const std::uint64_t* tile, float* ox, float* oy) {
    std::uint64_t key = *tile;
    if (LookupFrame(self, &key) == nullptr) ThrowFrameList();
    std::uint16_t v = F(std::uint16_t, tile, 0xe);
    *ox = static_cast<float>(static_cast<std::int32_t>(v & 0xff)) * 32.0f;
    *oy = static_cast<float>(static_cast<std::int32_t>(v >> 8)) * 32.0f;
}

// 0x140344a40
void TileFrameCallback(char* self, std::int32_t a2, const std::uint64_t* tile) {
    std::uint64_t key = *tile;
    char* fr = LookupFrame(self, &key);
    if (fr == nullptr) ThrowFrameList();
    std::int32_t v = a2;
    if (F(void*, self, 0x290) == nullptr) sub_140b99cb0();
    F(Fn5, self, 0x298)(self + 0x280, fr, &v);
}

// 0x140344af0: Tile::IsCrystal
std::uint64_t TileIsCrystal(char* self, const std::uint64_t* tile) {
    if (tile == nullptr)
        ThrowLogicError(0x140c2a420);  // "Tile::IsCrystal(null) (original dereferences Tile+0x24)"
    std::uint64_t key = *tile;
    char* fr = LookupFrame(self, &key);
    if (fr == nullptr) ThrowFrameList();
    std::uint8_t k = F(std::uint8_t, fr, 0x1c);
    if (F(std::uint8_t, fr, 0xa0) == 0) {
        if (k == 0) return 0;
    }
    return k == 20;
}

// 0x140344bc0
char* TileFrame(char* self, const std::uint64_t* tile) {
    std::uint64_t key = *tile;
    char* fr = LookupFrame(self, &key);
    if (fr == nullptr) ThrowFrameList();
    return fr;
}

// 0x140344c50: AvatarRenderData::LoadDataFromAvatarData recording.
void RecordLoadAvatarData(char* self, std::uint32_t idx) {
    if (idx == 0) ThrowLogicError(0x140c2a458);
    char* b = F(char*, self, 0x3f8);
    std::int64_t n = (F(char*, self, 0x400) - b) >> 3;
    if (static_cast<std::uint64_t>(n) < static_cast<std::uint64_t>(idx)) ThrowLogicError(0x140c2a458);
    if (F(void*, self, 0x2f0) != nullptr) {
        F(Fn6, self, 0x2f8)(self + 0x2e0, reinterpret_cast<void**>(b)[idx - 1],
                                                      self + 0x88);
        F(std::int32_t, self, 0xa8) += 1;
    } else {
        F(std::int32_t, self, 0xb4) += 1;
    }
}

#undef F
}  // namespace gt::world

GB_HOOK(0x140342d80, gt::world::Get128)
GB_HOOK(0x140342d90, gt::world::Get198)
// 0x140342da0 not hooked: 1-byte entry, next function within 5 bytes
GB_HOOK(0x140342db0, gt::world::Get130)
GB_HOOK(0x140342dc0, gt::world::ColorTable_c2b040)
GB_HOOK(0x140342de0, gt::world::SetTileObjectSize)
GB_HOOK(0x140342ed0, gt::world::SeedRandom)
GB_HOOK(0x140342f30, gt::world::Get110_38)
GB_HOOK(0x140342f40, gt::world::Get110_10c)
GB_HOOK(0x140342f60, gt::world::ColorTable_d094b0)
GB_HOOK(0x140342f80, gt::world::SplitIndex16)
GB_HOOK(0x140342fb0, gt::world::Record_342fb0)
GB_HOOK(0x140343000, gt::world::Record_343000)
GB_HOOK(0x140343050, gt::world::RbErase_343050)
GB_HOOK(0x140343200, gt::world::RbErase_343200)
GB_HOOK(0x1403433b0, gt::world::GetInsertUniquePos)
GB_HOOK(0x140343500, gt::world::CallFn_158)
GB_HOOK(0x140343530, gt::world::CallFn_178)
GB_HOOK(0x140343560, gt::world::CallFn_2a0)
GB_HOOK(0x140343590, gt::world::CallFn_1e0)
GB_HOOK(0x1403435d0, gt::world::CallPred_2c0)
GB_HOOK(0x140343620, gt::world::CallFn_130_180)
GB_HOOK(0x140343650, gt::world::CallFn_130_1a0)
GB_HOOK(0x140343680, gt::world::ItemKindClass)
GB_HOOK(0x140343790, gt::world::ItemInfoCached)
GB_HOOK(0x140343a10, gt::world::ItemInfo)
GB_HOOK(0x140343a90, gt::world::SetTileObjectFlag)
GB_HOOK(0x140343b10, gt::world::RecordDrawTile)
GB_HOOK(0x140343dc0, gt::world::RecordDrawTileRect)
GB_HOOK(0x140344560, gt::world::AddItemAt)
GB_HOOK(0x140344630, gt::world::ItemFlag_344630)
GB_HOOK(0x1403446a0, gt::world::UpdateTileFrame)
GB_HOOK(0x140344790, gt::world::TileFrameResult)
GB_HOOK(0x140344890, gt::world::TileFrameCenter)
GB_HOOK(0x140344970, gt::world::TileFrameOrigin)
GB_HOOK(0x140344a40, gt::world::TileFrameCallback)
GB_HOOK(0x140344af0, gt::world::TileIsCrystal)
GB_HOOK(0x140344bc0, gt::world::TileFrame)
GB_HOOK(0x140344c50, gt::world::RecordLoadAvatarData)
