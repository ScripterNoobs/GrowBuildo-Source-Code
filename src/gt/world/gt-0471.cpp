// gt-0471 (batch index 470): battle-status / player-list / shoe-world helpers.
// Pre-converted (src_pending). The large render/update functions of this
// batch are deferred to the main workflow (see work/manifest/batch_470.json).
//
// Objects in this batch are not owned by a struct header yet, so their fields
// are reached with GB_FIELD at the observed offsets. std::function objects are
// the GCC layout: _Any_data (16 bytes), manager at +0x10, invoker at +0x18.

#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#define F(T, B, OFF) GB_FIELD(T, B, OFF)

extern "C" {
// runtime (original instances)
void* sub_140af2120(std::uint64_t size);                     // __cxa_allocate_exception
void sub_140af2410(void* e);                                 // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99cb0();                           // std::__throw_bad_function_call
void sub_140aa9330(void* e, const char* what);               // exception ctor (typeinfo via 0x140d06a60)
void sub_140aa9490(void* e);                                 // its destructor
void sub_140ac6080(void* e, const char* what);               // exception ctor (typeinfo via 0x140d06aa0)
void sub_140ac61e0(void* e);                                 // its destructor
void* sub_140aec1b0(void* node);                             // std::_Rb_tree_decrement

// original code
std::uint32_t sub_1407ccd30(void* list);
std::uint32_t sub_1407cced0(void* list);
void* sub_1407a8530(void* a, std::int32_t b, float* v, float f, std::int32_t c, void* p);
std::uint64_t sub_14077abe0(void* self, std::int32_t a, float f0, float f1, float f2, float f3, float f4,
                            std::int32_t b, void* fns3, std::uint64_t zero);
}

namespace gt::world {

namespace {

// Frees the allocated exception if its constructor unwinds (the original
// landing pad: __cxa_free_exception + _Unwind_Resume).
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowAA9330(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa9330(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

[[noreturn]] void ThrowAC6080(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140ac6080(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// std::function helpers on a function object at `fn`
using U64Fn = std::uint64_t (*)(void*);
using PtrFn = void* (*)(void*);

inline bool FnEmpty(void* fn) { return F(void*, fn, 0x10) == nullptr; }
template <class Sig>
inline auto FnInv(void* fn) { return F(Sig*, fn, 0x18); }

// 32-bit little-endian value from four separately loaded bytes
inline std::uint32_t Bytes4(const std::uint8_t* p) {
    return static_cast<std::uint32_t>(p[0]) | (static_cast<std::uint32_t>(p[1]) << 8) |
           (static_cast<std::uint32_t>(p[2]) << 16) | (static_cast<std::uint32_t>(p[3]) << 24);
}
inline float BytesF32(const std::uint8_t* p) {
    std::uint32_t u = Bytes4(p);
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

}  // namespace

// 0x1407ccd30: advances a player-list cursor (+0x04) from the start id (+0x00)
// through map<u32, node> (+0x10, header +0x18) until a node whose avatar in
// map<u32, avatar*> (+0x40, header +0x48) has byte +0x54 clear; returns that
// avatar key, or 0 when the end id (+0x08) is reached.
std::uint32_t PlayerListNext(char* list) {
    std::uint32_t cur = F(std::uint32_t, list, 0x0);
    std::int32_t end = F(std::int32_t, list, 0x8);
    F(std::uint32_t, list, 0x4) = cur;
    if (static_cast<std::int32_t>(cur) == end) return 0;
    char* root1 = F(char*, list, 0x20);
    if (root1 == nullptr) ThrowAC6080(GB_GP(const char, 0x140cb422f));  // "Player-list node unavailable"
    char* root2 = F(char*, list, 0x50);
    char* hdr1 = list + 0x18;
    char* hdr2 = list + 0x48;
    std::uint64_t guard = 1000000;
    for (;;) {
        char* y = hdr1;
        char* x = root1;
        do {
            if (F(std::uint32_t, x, 0x20) < cur) {
                x = F(char*, x, 0x18);
            } else {
                y = x;
                x = F(char*, x, 0x10);
            }
        } while (x != nullptr);
        if (hdr1 == y || cur < F(std::uint32_t, y, 0x20))
            ThrowAC6080(GB_GP(const char, 0x140cb422f));  // "Player-list node unavailable"
        if (root2 == nullptr) ThrowAC6080(GB_GP(const char, 0x140cb4250));  // "Player-list avatar unavailable"
        std::uint32_t k = F(std::uint32_t, y, 0x28);
        char* z = hdr2;
        x = root2;
        do {
            if (F(std::uint32_t, x, 0x20) < k) {
                x = F(char*, x, 0x18);
            } else {
                z = x;
                x = F(char*, x, 0x10);
            }
        } while (x != nullptr);
        if (hdr2 == z || k < F(std::uint32_t, z, 0x20))
            ThrowAC6080(GB_GP(const char, 0x140cb4250));
        char* av = F(char*, z, 0x28);
        if (av == nullptr) ThrowAC6080(GB_GP(const char, 0x140cb4250));
        if (F(std::uint8_t, av, 0x54) == 0) return k;
        cur = F(std::uint32_t, y, 0x24);
        F(std::uint32_t, list, 0x4) = cur;
        if (static_cast<std::int32_t>(cur) == end) return 0;
        if (--guard == 0) ThrowAC6080(GB_GP(const char, 0x140cb4210));  // "Native player-list cycle guard"
    }
}

// 0x1407cd0f0: little-endian u32 at offset `off` of a 0x410-byte battle field
// span; throws when off > 0x40c.
std::uint32_t BattleFieldReadU32(const std::uint8_t* base, std::uint32_t off) {
    if (off > 0x40c) ThrowAA9330(GB_GP(const char, 0x140cb4291));  // "Battle field span"
    std::uint32_t b0 = base[off];
    std::uint32_t b1 = base[static_cast<std::uint32_t>(off + 1)];
    std::uint32_t b2 = base[static_cast<std::uint32_t>(off + 2)];
    std::uint32_t b3 = base[static_cast<std::uint32_t>(off + 3)];
    return b0 | (b1 << 8) | (b2 << 16) | (b3 << 24);
}

// 0x1407cd190: walks the player list (cursor from fns[0]) and keeps the three
// best entries by the +0x58 score of fns[1](id) in out+0x20/+0x24/+0x28,
// skipping entries whose +0x55 byte is 0xff.
std::uint32_t BattleTopThree(char* out, char* fns) {
    F(std::uint64_t, out, 0x20) = 0;
    F(std::uint32_t, out, 0x28) = 0;
    if (FnEmpty(fns)) sub_140b99cb0();
    char* lookup = fns + 0x20;
    using GetFn = void*(void*);
    using LookFn = char*(void*, std::int32_t*);
    std::uint32_t id = sub_1407ccd30(FnInv<GetFn>(fns)(fns));
    if (id == 0) return 0;
    for (;;) {
        std::int32_t key = static_cast<std::int32_t>(id);
        if (FnEmpty(lookup)) sub_140b99cb0();
        if (F(std::uint8_t, FnInv<LookFn>(lookup)(lookup, &key), 0x55) != 0xff) {
            std::int32_t s2 = F(std::int32_t, out, 0x28);
            bool done = false;
            if (s2 != 0) {
                std::int32_t a = static_cast<std::int32_t>(id);
                if (FnEmpty(lookup)) sub_140b99cb0();
                char* pa = FnInv<LookFn>(lookup)(lookup, &a);
                std::int32_t b = s2;
                std::int32_t va = F(std::int32_t, pa, 0x58);
                if (FnEmpty(lookup)) sub_140b99cb0();
                if (va < F(std::int32_t, FnInv<LookFn>(lookup)(lookup, &b), 0x58)) done = true;
            }
            if (!done) {
                std::int32_t s1 = F(std::int32_t, out, 0x24);
                bool third = false;
                if (s1 != 0) {
                    std::int32_t a = static_cast<std::int32_t>(id);
                    if (FnEmpty(lookup)) sub_140b99cb0();
                    char* pa = FnInv<LookFn>(lookup)(lookup, &a);
                    std::int32_t b = s1;
                    std::int32_t va = F(std::int32_t, pa, 0x58);
                    if (FnEmpty(lookup)) sub_140b99cb0();
                    if (va < F(std::int32_t, FnInv<LookFn>(lookup)(lookup, &b), 0x58)) {
                        F(std::uint32_t, out, 0x28) = id;
                        third = true;
                    }
                }
                if (!third) {
                    std::int32_t s0 = F(std::int32_t, out, 0x20);
                    bool second = false;
                    if (s0 != 0) {
                        std::int32_t a = static_cast<std::int32_t>(id);
                        if (FnEmpty(lookup)) sub_140b99cb0();
                        char* pa = FnInv<LookFn>(lookup)(lookup, &a);
                        std::int32_t b = s0;
                        std::int32_t va = F(std::int32_t, pa, 0x58);
                        if (FnEmpty(lookup)) sub_140b99cb0();
                        if (va < F(std::int32_t, FnInv<LookFn>(lookup)(lookup, &b), 0x58)) {
                            F(std::uint32_t, out, 0x24) = id;
                            F(std::int32_t, out, 0x28) = s1;
                            second = true;
                        }
                    }
                    if (!second) {
                        F(std::uint32_t, out, 0x20) = id;
                        F(std::int32_t, out, 0x24) = s0;
                        F(std::int32_t, out, 0x28) = s1;
                    }
                }
            }
        }
        if (FnEmpty(fns)) sub_140b99cb0();
        id = sub_1407cced0(FnInv<GetFn>(fns)(fns));
        if (id == 0) return 0;
    }
}

// 0x1407d1d80: std::function manager of the empty-state lambda #1 of
// gt::BattleStatus::RenderBattleScores (pointer-sized local storage).
std::uint64_t RenderBattleScoresLambda1_Manager(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140cb55e8);  // typeinfo for the lambda
        return 0;
    }
    if (op == 1)
        *dest = src;
    else if (op == 2)
        *dest = *src;
    return 0;
}

// 0x1407d1dc0: manager of lambda #2 of RenderBattleScores (16-byte local storage).
std::uint64_t RenderBattleScoresLambda2_Manager(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140cb55d8);
        return 0;
    }
    if (op == 1)
        *dest = src;
    else if (op == 2)
        std::memcpy(dest, src, 16);
    return 0;
}

// 0x1407d1e00: invoker returning byte +0xd of the captured object.
std::uint32_t Invoke_7d1e00(void** any) { return F(std::uint8_t, *any, 0xd); }

// 0x1407d1e10: manager of lambda #1 of gt::ProcessTankUpdatePacketPing.
std::uint64_t ProcessTankUpdatePacketPingLambda1_Manager(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140cb55c8);
        return 0;
    }
    if (op == 1)
        *dest = src;
    else if (op == 2)
        *dest = *src;
    return 0;
}

// 0x1407d1e50: calls the captured std::function (stored in the lambda storage)
// to get an object; if its std::function at +0x8 is set, returns its result,
// otherwise the u32 at +0x0.
std::uint64_t Invoke_7d1e50(char* fn) {
    if (FnEmpty(fn)) sub_140b99cb0();
    char* o = FnInv<char*(void*)>(fn)(fn);
    if (F(void*, o, 0x18) != nullptr) return F(U64Fn, o, 0x20)(o + 8);
    return F(std::uint32_t, o, 0x0);
}

// 0x1407d1e90: same as 0x1407d1e50 with the std::function behind a pointer.
std::uint64_t Invoke_7d1e90(char** any) {
    char* fn = *any;
    if (FnEmpty(fn)) sub_140b99cb0();
    char* o = FnInv<char*(void*)>(fn)(fn);
    if (F(void*, o, 0x18) != nullptr) return F(U64Fn, o, 0x20)(o + 8);
    return F(std::uint32_t, o, 0x0);
}

// 0x1407d1ed0: lambda reading the u32 of battle field slot *cap[1] (offset
// 4 * slot + 0x20) from the span cap[0]; throws "Battle field span".
std::uint32_t Invoke_7d1ed0(void** cap) {
    const std::uint8_t* base = static_cast<const std::uint8_t*>(cap[0]);
    std::uint32_t off = *static_cast<std::uint32_t*>(cap[1]) * 4u + 0x20u;
    if (off > 0x40c) ThrowAA9330(GB_GP(const char, 0x140cb4ca0));  // "Battle field span"
    std::uint32_t b0 = base[off];
    std::uint32_t b1 = base[static_cast<std::uint32_t>(off + 1)];
    std::uint32_t b2 = base[static_cast<std::uint32_t>(off + 2)];
    std::uint32_t b3 = base[static_cast<std::uint32_t>(off + 3)];
    return b0 | (b1 << 8) | (b2 << 16) | (b3 << 24);
}

// 0x1407d1f70: chain of seven std::functions (at +0x00 .. +0xc0, 0x20 apart).
std::uint64_t Invoke_7d1f70(char* c) {
    char* f0 = c + 0x00;
    char* f1 = c + 0x20;
    char* f2 = c + 0x40;
    char* f3 = c + 0x60;
    char* f4 = c + 0x80;
    char* f5 = c + 0xa0;
    char* f6 = c + 0xc0;
    using Get = std::uint64_t(void*);
    using Map = std::uint64_t(void*, std::uint64_t*);
    using Set = std::uint64_t(void*, std::uint64_t*, std::uint8_t*);

    if (FnEmpty(f0)) sub_140b99cb0();
    std::uint64_t v68 = FnInv<Get>(f0)(f0);
    if (FnEmpty(f2)) sub_140b99cb0();
    std::uint64_t r = FnInv<Map>(f2)(f2, &v68);
    if (static_cast<std::uint8_t>(r) != 0) return r;

    if (FnEmpty(f0)) sub_140b99cb0();
    std::uint64_t v60 = FnInv<Get>(f0)(f0);
    std::uint8_t flag = 1;
    if (FnEmpty(f3)) sub_140b99cb0();
    FnInv<Set>(f3)(f3, &v60, &flag);

    if (FnEmpty(f1)) sub_140b99cb0();
    r = FnInv<Get>(f1)(f1);
    if (r == 0) return r;
    if (FnEmpty(f1)) sub_140b99cb0();
    std::uint64_t v58 = FnInv<Get>(f1)(f1);
    if (FnEmpty(f4)) sub_140b99cb0();
    r = FnInv<Map>(f4)(f4, &v58);
    if (r == 0) return r;

    if (FnEmpty(f1)) sub_140b99cb0();
    std::uint64_t v48 = FnInv<Get>(f1)(f1);
    if (FnEmpty(f4)) sub_140b99cb0();
    std::uint64_t v50 = FnInv<Map>(f4)(f4, &v48);
    if (FnEmpty(f5)) sub_140b99cb0();
    r = FnInv<Map>(f5)(f5, &v50);
    if (r == 0) return r;

    if (FnEmpty(f1)) sub_140b99cb0();
    std::uint64_t v30 = FnInv<Get>(f1)(f1);
    if (FnEmpty(f4)) sub_140b99cb0();
    std::uint64_t v38 = FnInv<Map>(f4)(f4, &v30);
    if (FnEmpty(f5)) sub_140b99cb0();
    std::uint64_t v40 = FnInv<Map>(f5)(f5, &v38);
    if (FnEmpty(f6)) sub_140b99cb0();
    return FnInv<Map>(f6)(f6, &v40);
}

// 0x1407d23e0: invokes the std::function at +0x5c0 with (&*a, &b).
std::uint64_t Invoke5C0(char* self, const std::int32_t* a, std::int32_t b) {
    std::int32_t x = *a;
    std::int32_t y = b;
    char* fn = self + 0x5c0;
    if (FnEmpty(fn)) sub_140b99cb0();
    return FnInv<std::uint64_t(void*, std::int32_t*, std::int32_t*)>(fn)(fn, &x, &y);
}

// 0x1407d28c0: std::_Rb_tree<u64,...>::_M_get_insert_unique_pos(key);
// result = {x, y} (pair of node pointers).
void** TreeGetInsertUniquePosU64(void** result, char* tree, std::uint64_t key) {
    char* x = F(char*, tree, 0x10);
    char* y;
    char* j;
    std::uint64_t jk;
    if (x != nullptr) {
        bool comp;
        char* n;
        for (;;) {
            jk = F(std::uint64_t, x, 0x20);
            comp = key < jk;
            n = comp ? F(char*, x, 0x10) : F(char*, x, 0x18);
            if (n == nullptr) break;
            x = n;
        }
        y = x;
        j = x;
        if (!comp) goto done;
    } else {
        x = tree + 8;
    }
    if (x == F(char*, tree, 0x18)) {
        result[1] = x;
        result[0] = nullptr;
        return result;
    }
    y = x;
    j = static_cast<char*>(sub_140aec1b0(x));
    jk = F(std::uint64_t, j, 0x20);
done:
    if (jk < key)
        j = nullptr;
    else
        y = nullptr;
    result[1] = y;
    result[0] = j;
    return result;
}

// 0x1407d56e0: packs (float(lo byte), float(hi byte)) * the vec2 at 0x140cb5690.
std::uint64_t ByteVec2Scaled(void* /*unused*/, std::uint16_t v) {
    const float* k = GB_GP(const float, 0x140cb5690);
    float xy[2];
    xy[0] = static_cast<float>(static_cast<std::int32_t>(v & 0xff)) * k[0];
    xy[1] = static_cast<float>(static_cast<std::int32_t>(v >> 8)) * k[1];
    std::uint64_t r;
    std::memcpy(&r, xy, 8);
    return r;
}

// 0x1407d5d50: offset = (+0xddc) + (+0xdfc), (+0xde0) + (+0xe00) of the world
// (or its +0x1200 override), passed to sub_1407a8530.
void* DrawWithWorldOffset(void** cap, void* a, std::int32_t b) {
    char* w = static_cast<char*>(cap[0]);
    char* o = F(char*, w, 0x1200);
    if (o == nullptr) o = w;
    const std::uint8_t* p = reinterpret_cast<const std::uint8_t*>(o);
    float y = BytesF32(p + 0xde0) + BytesF32(p + 0xe00);
    float x = BytesF32(p + 0xddc) + BytesF32(p + 0xdfc);
    float v[2] = {x, y};
    return sub_1407a8530(a, b, v, 0.0f, 0, static_cast<char*>(cap[1]) + 0x10);
}

// 0x1407d5e90: angled shoe render lambda.
std::uint64_t AngledShoe_Invoke(void** cap, float a) {
    char* owner = static_cast<char*>(cap[0]);
    if (F(void*, owner, 0x18) == nullptr)
        ThrowAC6080(GB_GP(const char, 0x140cb4e88));  // "Angled shoe world owner unavailable"
    void* r = F(PtrFn, owner, 0x20)(owner + 8);
    char* fn = static_cast<char*>(cap[1]);
    if (!FnEmpty(fn)) FnInv<void(void*)>(fn)(fn);
    char* w = static_cast<char*>(cap[2]);
    char* o = F(char*, w, 0x1200);
    if (o == nullptr) o = w;
    const std::uint8_t* p = reinterpret_cast<const std::uint8_t*>(o);
    float dx = BytesF32(p + 0xde8);
    float sx = dx * dx;
    float dy = BytesF32(p + 0xde4);
    float sy = dy * dy;
    float f1 = *static_cast<float*>(cap[4]);
    float f0 = a + *static_cast<float*>(cap[3]);
    float len = __builtin_sqrtf(sy + sx) / GB_G(const float, 0x140cb56a0);
    float f2 = *static_cast<float*>(cap[5]);
    return sub_14077abe0(r, 0x50, f0, f1, f2, len, 0.0f, 0, static_cast<char*>(cap[0]) + 0x28, 0);
}

// 0x1407d6000: random shoe render lambda.
std::uint64_t RandomShoe_Invoke(void** cap, float a) {
    float f0 = a + *static_cast<float*>(cap[0]);
    char* owner = static_cast<char*>(cap[1]);
    if (F(void*, owner, 0x18) == nullptr)
        ThrowAC6080(GB_GP(const char, 0x140cb4eb0));  // "Random shoe world owner unavailable"
    void* r = F(PtrFn, owner, 0x20)(owner + 8);
    float f1 = *static_cast<float*>(cap[2]);
    return sub_14077abe0(r, 0x12, f0, f1, 0.0f, 0.0f, 0.0f, 0, static_cast<char*>(cap[1]) + 0x28, 0);
}

}  // namespace gt::world

GB_HOOK(0x1407ccd30, gt::world::PlayerListNext)
GB_HOOK(0x1407cd0f0, gt::world::BattleFieldReadU32)
GB_HOOK(0x1407cd190, gt::world::BattleTopThree)
GB_HOOK(0x1407d1d80, gt::world::RenderBattleScoresLambda1_Manager)
GB_HOOK(0x1407d1dc0, gt::world::RenderBattleScoresLambda2_Manager)
GB_HOOK(0x1407d1e00, gt::world::Invoke_7d1e00)
GB_HOOK(0x1407d1e10, gt::world::ProcessTankUpdatePacketPingLambda1_Manager)
GB_HOOK(0x1407d1e50, gt::world::Invoke_7d1e50)
GB_HOOK(0x1407d1e90, gt::world::Invoke_7d1e90)
GB_HOOK(0x1407d1ed0, gt::world::Invoke_7d1ed0)
GB_HOOK(0x1407d1f70, gt::world::Invoke_7d1f70)
GB_HOOK(0x1407d23e0, gt::world::Invoke5C0)
GB_HOOK(0x1407d28c0, gt::world::TreeGetInsertUniquePosU64)
GB_HOOK(0x1407d56e0, gt::world::ByteVec2Scaled)
GB_HOOK(0x1407d5d50, gt::world::DrawWithWorldOffset)
GB_HOOK(0x1407d5e90, gt::world::AngledShoe_Invoke)
GB_HOOK(0x1407d6000, gt::world::RandomShoe_Invoke)
