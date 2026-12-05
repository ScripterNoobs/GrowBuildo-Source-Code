// Batch gt-0188 (avatar / players / pets, ENet weak, world/tiles weak attribution).
// Translated from text/chunks/14027d9c0.asm + ida-full Hex-Rays output; every
// function re-checked against `objdump -M intel` of out/base.exe.
//
// Almost all functions here are libstdc++ std::function _M_invoke / _M_manager
// instances of lambdas.  `cap` is the _Any_data of the std::function (locally
// stored functor: cap[0], cap[1], ... are the captures; heap-stored functor:
// cap[0] points to the capture block).
//
// Objects are opaque (no owning types header yet), fields are reached with
// GB_FIELD at the observed offsets.
//  * std::function: RawStdFunction (include/gt/types_enet.hpp).
//  * std::map<int, ...> header (_Rb_tree): +0x08 root; node +0x10 left,
//    +0x18 right, +0x20 key, +0x28 value.
//  * Owner object: std::map<int, Avatar*> at +0x1b18 (value +0x28);
//    avatar +0x1470 -> +0x1200 (or itself) -> 32-bit id at +0x111c.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                          // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                  // __cxa_allocate_exception
void sub_140af2410(void* e);                                              // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);           // __cxa_throw
[[noreturn]] void sub_140b99a80(const char* what);                        // std::__throw_out_of_range
[[noreturn]] void sub_140b99cb0();                                        // std::__throw_bad_function_call
void sub_140aa5ba0(void* e, const char* what);                            // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                              // std::logic_error::~logic_error
void sub_140aa9330(void* e, const char* what);                            // exception ctor (const char*)
void sub_140aa9490(void* e);                                              // matching exception dtor
void sub_140acf650(void* str);                                            // basic_string::_M_dispose
void* sub_140aec260(void* node);                                          // _Rb_tree_increment
int toupper(int c);

// original code
void* sub_140008d50();                                                    // app singleton
void* sub_14079bfb0(std::uint32_t a, std::uint32_t b, void* c, std::uint32_t x, std::uint32_t y);
std::uint8_t sub_1407b1a10(void* a, std::int32_t b, void* c, std::int32_t d, void* e);
std::uint64_t sub_1408299f0(void* a, void* b, std::int32_t c, void* d);
void* sub_140828c00(void* result, void* a, std::int32_t b, void* c, void* d);
std::uint64_t sub_14077db10(void* self, std::uint32_t a, std::uint32_t b, std::uint32_t c, void* d,
                            std::int32_t e, std::int32_t f, std::int32_t g, std::int32_t h);
std::uint64_t sub_1401bd2c0(void* a, void* b, void* c, void* d, std::int32_t e, void* f, void* g);
char* sub_1405cfad0(void* self, void* key);
void sub_140088ca0(void* a, void* b);
void* sub_140217110(void* result, void* a);
std::uint64_t sub_1407ca770(void* a, std::int32_t b);
std::uint32_t sub_14073e870(const void* p);                               // returns *(uint32*)p
char* sub_140252ca0(void* map, void* hint, void* key_tuple);              // _M_emplace_hint_unique (specialised)
char* sub_140242250(void* map, void* hint, void* key_tuple);              // _M_emplace_hint_unique (specialised)
void sub_140305160(const char* fmt, ...);                                 // log
bool sub_14024c800(void* dst, const void* src, int op);                   // manager of the 0x140254380 lambda
}

namespace gt::avatar {
using gt::enet::RawString;
using gt::enet::RawStdFunction;
namespace {

using Inv0 = void* (*)(void* functor);

[[noreturn]] __attribute__((noinline)) void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        struct Guard {
            void* e;
            ~Guard() {
                if (e != nullptr) sub_140af2410(e);
            }
        } g{e};
        sub_140aa5ba0(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] __attribute__((noinline)) void ThrowRuntimeError(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        struct Guard {
            void* e;
            ~Guard() {
                if (e != nullptr) sub_140af2410(e);
            }
        } g{e};
        sub_140aa9330(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// std::map<int,...>::lower_bound from a non-null root.
inline char* LowerBound(char* header, char* root, std::int32_t key) {
    char* y = header;
    char* x = root;
    while (x != nullptr) {
        if (key > GB_FIELD(std::int32_t, x, 0x20)) {
            x = GB_FIELD(char*, x, 0x18);
        } else {
            y = x;
            x = GB_FIELD(char*, x, 0x10);
        }
    }
    return y;
}

// avatar -> +0x1470 -> (+0x1200 or itself) -> uint32 at +0x111c
inline std::uint32_t AvatarNetId(const char* avatar) {
    char* q = GB_FIELD(char*, avatar, 0x1470);
    char* r = GB_FIELD(char*, q, 0x1200);
    if (r == nullptr) r = q;
    std::uint32_t v;
    std::memcpy(&v, r + 0x111c, 4);
    return v;
}

inline std::int32_t SatScaled(float v) {
    std::int32_t r = 0;
    if (!(v != v)) {
        r = 0x7fffffff;
        if (v < 2147483648.0f) r = static_cast<std::int32_t>(v);
    }
    return r;
}

inline std::int64_t Count248(const char* base, const char* end) {
    std::int64_t d = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(end) -
                                               reinterpret_cast<std::uintptr_t>(base));
    return static_cast<std::int64_t>(static_cast<std::uint64_t>(d >> 3) * 0xef7bdef7bdef7bdfull);
}

}  // namespace

// 0x14027f1f0: tile lookup from pixel coordinates (/32).
void* sub_14027f1f0(void* /*cap*/, const std::uint32_t* key, const float* px, const float* py) {
    if (0.0f > *px) return nullptr;
    float y = *py;
    if (0.0f > y) return nullptr;
    std::int32_t tx = SatScaled(*px * 0.03125f);
    std::int32_t ty = SatScaled(y * 0.03125f);
    return sub_14079bfb0(key[0], key[1], GB_FIELD(void*, key, 0x8), static_cast<std::uint32_t>(tx),
                         static_cast<std::uint32_t>(ty));
}

// 0x14027f280
std::uint32_t sub_14027f280(void* /*cap*/, const std::uint32_t* key, const std::uint16_t* pos) {
    std::uint16_t w = *pos;
    char* t = static_cast<char*>(sub_14079bfb0(key[0], key[1], GB_FIELD(void*, key, 0x8), w & 0xffu,
                                               static_cast<std::uint16_t>((w >> 8) + 1)));
    if (t == nullptr) return 0;
    std::int32_t kind = GB_FIELD(std::int32_t, t, 0xc8);
    if (kind == 9) return (GB_FIELD(std::uint16_t, t, 0x1a) >> 6) & 1u;
    if (kind == 4) return ((GB_FIELD(std::uint8_t, t, 0x1a) >> 6) & 1u) ^ 1u;
    return GB_FIELD(std::uint8_t, t, 0xcc);
}

namespace {
inline const char* CallStoredFn(char* rbx) {
    GB_FIELD(std::int32_t, rbx, 0xa28) = GB_FIELD(std::int32_t, sub_140008d50(), 0xe59c);
    if (GB_FIELD(void*, rbx, 0x730) == nullptr) sub_140b99cb0();
    const char* r = static_cast<const char*>(GB_FIELD(Inv0, rbx, 0x738)(rbx + 0x720));
    std::uint64_t lo, hi;
    std::memcpy(&lo, r, 8);
    std::memcpy(&hi, r + 0x18, 8);
    std::memcpy(rbx + 0xa50, &lo, 8);
    std::memcpy(rbx + 0xa58, &hi, 8);
    return r;
}
}  // namespace

// 0x14027f300
void* sub_14027f300(char** cap) {
    char* rbx = GB_FIELD(char*, *cap, 0x1940);
    CallStoredFn(rbx);
    GB_FIELD(std::int32_t, rbx, 0xa40) = GB_FIELD(std::int32_t, *cap, 0x964);
    return rbx + 0xa28;
}

// 0x14027f370
const void* sub_14027f370(char** cap) {
    char* rbx = GB_FIELD(char*, *cap, 0x1940);
    return CallStoredFn(rbx);
}

// 0x14027f3d0
void* sub_14027f3d0(char** cap) {
    char* rbx = GB_FIELD(char*, *cap, 0x1940);
    CallStoredFn(rbx);
    return rbx + 0xa28;
}

// 0x14027f430
std::uint32_t sub_14027f430(char** cap, void* a, const std::int32_t* b, void* c, const std::int32_t* d) {
    return sub_1407b1a10(a, *b, c, *d, *cap + 0x1a0);
}

// 0x14027f470: "automatic door packet/peer"
void* sub_14027f470(char** cap, char* peer, const std::uint64_t* tag) {
    if (*tag == 0x1234) {
        char* p = GB_FIELD(char*, peer, 0x38);
        if (GB_FIELD(std::uint8_t, p, 0) == 7 && GB_FIELD(std::int32_t, p, 0x2c) == 12 &&
            GB_FIELD(std::int32_t, p, 0x30) == 8) {
            char* c = *cap;
            GB_FIELD(std::int32_t, c, 0) += 1;
            return c;
        }
    }
    ThrowLogicError(GB_GP(const char, 0x140c0fa52));
}

// 0x14027f4f0: if (fn) fn(map.at(key)) with logic_error on a missing key.
void sub_14027f4f0(void** cap) {
    RawStdFunction* fn = static_cast<RawStdFunction*>(cap[0]);
    if (fn->manager == nullptr) return;
    char* blk = static_cast<char*>(cap[1]);
    char* obj = GB_FIELD(char*, blk, 0);
    char* root = GB_FIELD(char*, obj, 0x150);
    char* header = obj + 0x148;
    if (root != nullptr) {
        std::int32_t key = *GB_FIELD(std::int32_t*, blk, 0x8);
        char* y = LowerBound(header, root, key);
        if (y != header && !(GB_FIELD(std::int32_t, y, 0x20) > key)) {
            reinterpret_cast<void (*)(void*, void*)>(fn->invoker)(fn, y + 0x28);
            return;
        }
    }
    ThrowLogicError(GB_GP(const char, 0x140c0fa70));
}

// 0x14027f5e0: returns map.at(key) 16-byte value (hidden result pointer).
void* sub_14027f5e0(void* result, void** cap) {
    char* blk = static_cast<char*>(cap[0]);
    char* obj = GB_FIELD(char*, blk, 0);
    char* root = GB_FIELD(char*, obj, 0x150);
    char* header = obj + 0x148;
    if (root != nullptr) {
        std::int32_t key = *GB_FIELD(std::int32_t*, blk, 0x8);
        char* y = header;
        char* x = root;
        while (x != nullptr) {
            if (GB_FIELD(std::int32_t, x, 0x20) < key) {
                x = GB_FIELD(char*, x, 0x18);
            } else {
                y = x;
                x = GB_FIELD(char*, x, 0x10);
            }
        }
        if (y != header && !(key < GB_FIELD(std::int32_t, y, 0x20))) {
            std::memcpy(result, y + 0x50, 16);
            return result;
        }
    }
    ThrowLogicError(GB_GP(const char, 0x140c0fa70));
}

// 0x14027f6b0
std::uint32_t sub_14027f6b0(void** cap, char* out, char* elem) {
    char** blk = static_cast<char**>(cap[0]);
    RawStdFunction* fn = reinterpret_cast<RawStdFunction*>(blk[0]);
    if (fn->manager == nullptr) ThrowLogicError(GB_GP(const char, 0x140c0faa0));
    char* p = elem;
    std::int32_t idx = static_cast<std::int32_t>(Count248(GB_FIELD(char*, blk[2], 0x68), elem));
    reinterpret_cast<void (*)(void*, void*, char**, std::int32_t*)>(fn->invoker)(fn, blk[1], &p, &idx);
    std::uint32_t v = GB_FIELD(std::uint32_t, blk[1], 0x2e8);
    GB_FIELD(std::uint32_t, out, 0x100) = v;
    return v;
}

namespace {
struct TempFn {
    RawStdFunction f;
    ~TempFn() {
        if (f.manager != nullptr) f.manager(&f, &f, 3);
    }
};
}  // namespace

// 0x14027f760
void sub_14027f760(void* /*cap*/, char* out, const std::int32_t* v) {
    std::int32_t base = *v;
    TempFn tmp;
    tmp.f.storage[0] = 0;
    tmp.f.storage[1] = 0;
    tmp.f.manager = &sub_14024c800;
    tmp.f.invoker = GB_GP(void, 0x140254380);
    char* app = static_cast<char*>(sub_140008d50());
    std::int32_t add;
    if (GB_FIELD(std::uint8_t, app, 0x1e4) == 0) {
        add = GB_FIELD(std::int32_t, app, 0x1d4);
    } else {
        add = GB_FIELD(std::int32_t, app, 0x1cc);
    }
    GB_FIELD(std::int32_t, out, 0xe8) = base + add;
}

// 0x14027f800
void sub_14027f800(void** cap) {
    char** blk = static_cast<char**>(cap[0]);
    RawStdFunction* fn = reinterpret_cast<RawStdFunction*>(blk[0]);
    if (fn->manager == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*)>(fn->invoker)(fn);
    if (GB_FIELD(std::uint8_t, blk[1], 0) != 0) {
        char* p = GB_FIELD(char*, blk[2], 0);
        std::int32_t a = GB_FIELD(std::int32_t, p, 4);
        std::int32_t b = GB_FIELD(std::int32_t, p, 8);
        GB_FIELD(std::int32_t, blk[3], 0) = a;
        GB_FIELD(std::int32_t, blk[4], 0) = b;
        GB_FIELD(std::uint8_t, blk[1], 0) = 0;
    }
}

// 0x14027f860: avatar net id from map<int,Avatar*> at owner+0x1b18, 0 when missing.
std::uint32_t sub_14027f860(void** cap) {
    char* obj = static_cast<char*>(cap[0]);
    char* root = GB_FIELD(char*, obj, 0x1b20);
    if (root == nullptr) return 0;
    char* header = obj + 0x1b18;
    std::int32_t key = GB_FIELD(std::int32_t, cap[1], 0x188);
    char* y = LowerBound(header, root, key);
    if (y == header || key < GB_FIELD(std::int32_t, y, 0x20)) return 0;
    return AvatarNetId(GB_FIELD(char*, y, 0x28));
}

// std::function managers of heap-stored lambdas: op 0 typeinfo, 1 functor ptr,
// 2 clone (new + copy), 3 destroy (sized delete).
namespace {
template <std::uint64_t Size, std::uint64_t TypeInfoVa>
inline std::uint32_t HeapManager(void** dst, void* const* src, int op) {
    if (op == 0) {
        *dst = GB_GP(void, TypeInfoVa);
        return 0;
    }
    if (op == 1) {
        *dst = *src;
    } else if (op == 2) {
        void* s = *src;
        void* p = sub_140af2030(Size);
        std::memcpy(p, s, Size);
        *dst = p;
    } else if (op == 3) {
        if (*dst != nullptr) sub_140af1ff0(*dst, Size);
    }
    return 0;
}
}  // namespace

#define GB_MANAGER(NAME, SIZE, TI) \
    std::uint32_t NAME(void** dst, void* const* src, int op) { return HeapManager<SIZE, TI>(dst, src, op); }
GB_MANAGER(sub_14027f920, 0x18, 0x140c144e0)
GB_MANAGER(sub_14027f9b0, 0x20, 0x140c144a0)
GB_MANAGER(sub_14027fa40, 0x20, 0x140c14470)
GB_MANAGER(sub_14027fad0, 0x20, 0x140c14340)
GB_MANAGER(sub_14027fb60, 0x28, 0x140c14330)
GB_MANAGER(sub_14027fc00, 0x18, 0x140c14320)
GB_MANAGER(sub_14027fc90, 0x30, 0x140c142a0)
GB_MANAGER(sub_14027fd30, 0x48, 0x140c14180)
GB_MANAGER(sub_14027fde0, 0x18, 0x140c14100)
GB_MANAGER(sub_14027fe70, 0x18, 0x140c140f0)
GB_MANAGER(sub_14027ff00, 0x18, 0x140c14040)
GB_MANAGER(sub_14027ff90, 0x18, 0x140c14000)
#undef GB_MANAGER

// 0x140280020: tree punch check.
std::uint32_t sub_140280020(void** cap, char* world) {
    char* obj = static_cast<char*>(cap[0]);
    char* root = GB_FIELD(char*, obj, 0x1b20);
    if (root == nullptr) sub_140b99a80(GB_GP(const char, 0x140c0fa4a));  // "map::at"
    char* header = obj + 0x1b18;
    std::int32_t key = GB_FIELD(std::int32_t, cap[1], 0x20);
    char* y = LowerBound(header, root, key);
    if (y == header || key < GB_FIELD(std::int32_t, y, 0x20)) sub_140b99a80(GB_GP(const char, 0x140c0fa4a));
    std::uint32_t id = AvatarNetId(GB_FIELD(char*, y, 0x28));
    std::uint32_t kind;
    std::uint16_t item;
    if (id != 0) {
        char* n = GB_FIELD(char*, obj, 0x1b28);
        if (n == header) ThrowLogicError(GB_GP(const char, 0x140c0fac7));
        char* av;
        for (;;) {
            av = GB_FIELD(char*, n, 0x28);
            if (id == AvatarNetId(av)) break;
            n = static_cast<char*>(sub_140aec260(n));
            if (header == n) ThrowLogicError(GB_GP(const char, 0x140c0fac7));
        }
        if (header == n) ThrowLogicError(GB_GP(const char, 0x140c0fac7));
        std::uint32_t bits = sub_14073e870(GB_FIELD(char*, av, 0x12b8) + 0xa0);
        float f;
        std::memcpy(&f, &bits, 4);
        char* sub = GB_FIELD(char*, world, 0x27c0);
        if (sub != nullptr) {
            item = GB_FIELD(std::uint16_t, sub, 0x8);
            kind = GB_FIELD(std::uint8_t, sub, 0xe24);
        } else {
            item = GB_FIELD(std::uint16_t, world, 0x15c8);
            kind = GB_FIELD(std::uint8_t, world, 0x23e4);
        }
        if (f > 0.0f) return 0;
    } else {
        char* sub = GB_FIELD(char*, world, 0x27c0);
        if (sub != nullptr) {
            item = GB_FIELD(std::uint16_t, sub, 0x8);
            kind = GB_FIELD(std::uint8_t, sub, 0xe24);
        } else {
            kind = GB_FIELD(std::uint8_t, world, 0x23e4);
            item = GB_FIELD(std::uint16_t, world, 0x15c8);
        }
    }
    std::uint32_t k = kind - 3;
    if (k <= 3) return (6u >> k) & 1u;
    return item != 0x10a4 ? 1u : 0u;
}

// 0x140280260
void sub_140280260(void* /*cap*/, const char* const* s) {
    sub_140305160(GB_GP(const char, 0x140c0fae5), *s);  // "%s"
}

// 0x140280270: "Native tree contact..." log after updating two per-net maps.
void sub_140280270(void** cap, void* a, char* pkt, const std::int32_t* item_p) {
    std::int32_t item = *item_p;
    char** blk = static_cast<char**>(cap[0]);
    sub_1408299f0(a, pkt, item, blk[0]);
    char* owner = blk[1];
    if (GB_FIELD(std::uint8_t, owner, 0x848) == 0) return;
    char* net = blk[2];
    std::int32_t* keyp = reinterpret_cast<std::int32_t*>(net + 0x20);
    char* header = owner + 0x2e8;
    char* root = GB_FIELD(char*, owner, 0x2f0);
    char* node;
    {
        char* y = header;
        if (root != nullptr) y = LowerBound(header, root, *keyp);
        if (y == header || *keyp < GB_FIELD(std::int32_t, y, 0x20)) {
            std::int32_t* kp = keyp;
            node = sub_140252ca0(owner + 0x2e0, y, &kp);
            net = blk[2];
            owner = blk[1];
            keyp = reinterpret_cast<std::int32_t*>(net + 0x20);
        } else {
            node = y;
        }
    }
    std::uint16_t tile = GB_FIELD(std::uint16_t, pkt, 0x2);
    GB_FIELD(std::int32_t, node, 0x2c) = item;
    GB_FIELD(std::int32_t, node, 0x28) += 1;
    header = owner + 0x318;
    root = GB_FIELD(char*, owner, 0x320);
    {
        char* y = header;
        std::int32_t key = 0;
        if (root != nullptr) {
            key = GB_FIELD(std::int32_t, net, 0x20);
            y = LowerBound(header, root, key);
        }
        if (root == nullptr || y == header || key < GB_FIELD(std::int32_t, y, 0x20)) {
            std::int32_t* kp = keyp;
            node = sub_140242250(owner + 0x310, y, &kp);
            owner = blk[1];
        } else {
            node = y;
        }
    }
    GB_FIELD(std::uint32_t, node, 0x24) = tile;
    if (GB_FIELD(std::uint8_t, owner, 0x848) == 0) return;
    char* netc = blk[2];
    char* src = blk[3];
    double vx = static_cast<double>(GB_FIELD(float, netc, 0xd0));
    std::uint32_t c8 = sub_14073e870(src + 0xc8);
    std::uint32_t bc = sub_14073e870(src + 0xbc);
    std::int32_t growth = GB_FIELD(std::int32_t, pkt, 0x58);
    std::uint32_t cooldown = sub_14073e870(src + 0xa0);
    sub_140305160(GB_GP(const char, 0x140c0fae8), GB_FIELD(std::int32_t, netc, 0x20),
                  static_cast<std::uint32_t>(GB_FIELD(std::uint16_t, pkt, 0x2)), item,
                  static_cast<std::uint32_t>(GB_FIELD(std::uint16_t, src, 0x1de)), cooldown,
                  static_cast<std::uint32_t>(GB_FIELD(std::uint16_t, pkt, 0x14)),
                  static_cast<std::uint32_t>(GB_FIELD(std::uint16_t, pkt, 0x1a)), growth, bc, c8, vx);
}

// 0x1402804d0 (hidden result pointer)
void* sub_1402804d0(void* result, void** cap, void* a, const std::int32_t* b, void* c) {
    sub_140828c00(result, a, *b, c, cap[0]);
    return result;
}

// 0x140280500
std::uint64_t sub_140280500(void** cap, void* /*a2*/, char* pkt, void* a4, const std::int32_t* a5,
                            const std::int32_t* a6, const std::int32_t* a7) {
    std::int32_t v7 = *a7;
    std::int32_t v6 = *a6;
    std::int32_t v5 = *a5;
    char* obj = static_cast<char*>(cap[0]);
    if (GB_FIELD(std::uint8_t, obj, 0x848) != 0) {
        char* net = static_cast<char*>(cap[1]);
        char* header = obj + 0x2e8;
        char* root = GB_FIELD(char*, obj, 0x2f0);
        char* y = header;
        std::int32_t key = 0;
        if (root != nullptr) {
            key = GB_FIELD(std::int32_t, net, 0x20);
            y = LowerBound(header, root, key);
        }
        char* node;
        if (root == nullptr || y == header || key < GB_FIELD(std::int32_t, y, 0x20)) {
            std::int32_t* kp = reinterpret_cast<std::int32_t*>(net + 0x20);
            node = sub_140252ca0(obj + 0x2e0, y, &kp);
            obj = static_cast<char*>(cap[0]);
        } else {
            node = y;
        }
        GB_FIELD(std::int32_t, node, 0x24) += 1;
        GB_FIELD(std::int32_t, node, 0x30) = GB_FIELD(std::int32_t, pkt, 0x58);
        GB_FIELD(std::int32_t, node, 0x3c) = GB_FIELD(std::int32_t, pkt, 0x20);
    }
    char* app = static_cast<char*>(sub_140008d50());
    std::uint16_t w = GB_FIELD(std::uint16_t, pkt, 0);
    return sub_14077db10(obj + 0x1e20, GB_FIELD(std::uint16_t, pkt, 0x2), w & 0xffu, (w >> 8) & 0xffu, a4,
                         v5 != 0 ? 1 : 0, v6 != 0 ? 1 : 0, GB_FIELD(std::int32_t, app, 0x1cc), v7);
}

// 0x140280660
std::uint64_t sub_140280660(void** cap, void* a2, void* a3, const std::int32_t* a4) {
    void** blk = static_cast<void**>(cap[0]);
    return sub_1401bd2c0(blk[3], a2, blk[0], a3, *a4, blk[1], blk[2]);
}

// 0x1402806a0: config value "swearFilter".
std::uint32_t sub_1402806a0(void** cap) {
    char* obj = static_cast<char*>(cap[0]);
    void* cfg = GB_FIELD(void*, obj, 0x1a10);
    if (cfg == nullptr) ThrowLogicError(GB_GP(const char, 0x140c0fb70));
    RawString s;
    s.p = s.buf;
    std::memcpy(s.buf, "swearFilter", 12);
    s.n = 0xb;
    struct Guard {
        RawString* s;
        ~Guard() {
            if (s != nullptr) sub_140acf650(s);
        }
    } g{&s};
    char* v = sub_1405cfad0(cfg, &s);
    std::uint32_t r = GB_FIELD(std::uint32_t, v, 0);
    if (r == 0) {
        char* d = GB_FIELD(char*, v, 0x40);
        GB_FIELD(std::uint32_t, v, 0) = 5;
        GB_FIELD(std::uint32_t, v, 0x10) = 0;
        if (d != nullptr) {
            sub_140088ca0(GB_FIELD(void*, d, 0x8), v);
            r = GB_FIELD(std::uint32_t, v, 0x10);
        }
    } else {
        r = GB_FIELD(std::uint32_t, v, 0x10);
    }
    g.s = nullptr;
    if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    return r;
}

// 0x1402807b0
int sub_1402807b0(void* /*cap*/, const std::uint8_t* c) { return toupper(*c); }

// 0x1402807c0 (hidden result pointer)
void* sub_1402807c0(void* result, void* /*cap*/, void* a) {
    sub_140217110(result, a);
    return result;
}

// 0x1402807e0: does one of five equip slots hold item `id`.
std::uint32_t sub_1402807e0(void** cap, void* /*a2*/, const std::int32_t* idp) {
    std::int32_t id = *idp;
    char* obj = static_cast<char*>(cap[0]);
    char* inv = static_cast<char*>(cap[1]);
    for (int i = 0; i < 5; ++i) {
        std::int32_t slot = GB_FIELD(std::int32_t, obj, 0x2f8 + 4 * i);
        if (slot == -1) {
            if (i == 4) return 0;
            continue;
        }
        if (slot < 0) ThrowRuntimeError(GB_GP(const char, 0x140c0fb95));
        char* base = GB_FIELD(char*, inv, 0x68);
        std::uint64_t n = static_cast<std::uint64_t>(Count248(base, GB_FIELD(char*, inv, 0x70)));
        std::uint64_t u = static_cast<std::uint32_t>(slot);
        if (u >= n) ThrowRuntimeError(GB_GP(const char, 0x140c0fb95));
        std::uint32_t v = GB_FIELD(std::uint16_t, base, u * 0xf8 + 0x14);
        if (i == 4) return v == static_cast<std::uint32_t>(id) ? 1u : 0u;
        if (v == static_cast<std::uint32_t>(id)) return 1;
    }
    return 0;
}

namespace {
inline std::uint32_t TwoFnCall(char* o) {
    std::int32_t t;
    std::uint32_t r;
    using Inv = std::uint32_t (*)(void*, std::int32_t*);
    if (GB_FIELD(void*, o, 0x40) != nullptr) {
        t = 0x11c;
        GB_FIELD(Inv, o, 0x48)(o + 0x30, &t);
        if (GB_FIELD(void*, o, 0x40) != nullptr) {
            t = 0xb8;
            r = GB_FIELD(Inv, o, 0x48)(o + 0x30, &t);
            goto tail;
        }
    }
    r = GB_FIELD(std::uint8_t, o, 0x8e);
tail:
    if (GB_FIELD(void*, o, 0x20) != nullptr) {
        t = 0xe4;
        GB_FIELD(Inv, o, 0x28)(o + 0x10, &t);
    }
    return r;
}
}  // namespace

// 0x1402809e0 / 0x140280a60 / 0x140280ae0 (identical bodies)
std::uint32_t sub_1402809e0(void* /*cap*/, char* o) { return TwoFnCall(o); }
std::uint32_t sub_140280a60(void* /*cap*/, char* o) { return TwoFnCall(o); }
std::uint32_t sub_140280ae0(void* /*cap*/, char* o) { return TwoFnCall(o); }

// 0x140280b60
std::uint64_t sub_140280b60(void** cap, const std::int32_t* a, const std::int32_t* b) {
    std::int32_t off = *b;
    char* obj = static_cast<char*>(cap[0]);
    if (*a != GB_FIELD(std::int32_t, obj, 0x15c8)) ThrowRuntimeError(GB_GP(const char, 0x140c0fbb0));
    return sub_1407ca770(GB_FIELD(void*, obj, 0x1470), off);
}

// 0x140280be0 (hidden result pointer, 16 bytes)
void* sub_140280be0(char* result, void** cap, void* who) {
    void** blk = static_cast<void**>(cap[0]);
    if (who != blk[0]) ThrowRuntimeError(GB_GP(const char, 0x140c0fbd6));
    GB_FIELD(std::int32_t, result, 0x4) = 0;
    std::int32_t id = GB_FIELD(std::int32_t, blk[1], 0x15c8);
    void* v = GB_FIELD(void*, blk[2], 0);
    GB_FIELD(std::int32_t, result, 0) = id;
    GB_FIELD(void*, result, 0x8) = v;
    return result;
}

}  // namespace gt::avatar

GB_HOOK(0x14027f1f0, gt::avatar::sub_14027f1f0)
GB_HOOK(0x14027f280, gt::avatar::sub_14027f280)
GB_HOOK(0x14027f300, gt::avatar::sub_14027f300)
GB_HOOK(0x14027f370, gt::avatar::sub_14027f370)
GB_HOOK(0x14027f3d0, gt::avatar::sub_14027f3d0)
GB_HOOK(0x14027f430, gt::avatar::sub_14027f430)
GB_HOOK(0x14027f470, gt::avatar::sub_14027f470)
GB_HOOK(0x14027f4f0, gt::avatar::sub_14027f4f0)
GB_HOOK(0x14027f5e0, gt::avatar::sub_14027f5e0)
GB_HOOK(0x14027f6b0, gt::avatar::sub_14027f6b0)
GB_HOOK(0x14027f760, gt::avatar::sub_14027f760)
GB_HOOK(0x14027f800, gt::avatar::sub_14027f800)
GB_HOOK(0x14027f860, gt::avatar::sub_14027f860)
GB_HOOK(0x14027f920, gt::avatar::sub_14027f920)
GB_HOOK(0x14027f9b0, gt::avatar::sub_14027f9b0)
GB_HOOK(0x14027fa40, gt::avatar::sub_14027fa40)
GB_HOOK(0x14027fad0, gt::avatar::sub_14027fad0)
GB_HOOK(0x14027fb60, gt::avatar::sub_14027fb60)
GB_HOOK(0x14027fc00, gt::avatar::sub_14027fc00)
GB_HOOK(0x14027fc90, gt::avatar::sub_14027fc90)
GB_HOOK(0x14027fd30, gt::avatar::sub_14027fd30)
GB_HOOK(0x14027fde0, gt::avatar::sub_14027fde0)
GB_HOOK(0x14027fe70, gt::avatar::sub_14027fe70)
GB_HOOK(0x14027ff00, gt::avatar::sub_14027ff00)
GB_HOOK(0x14027ff90, gt::avatar::sub_14027ff90)
GB_HOOK(0x140280020, gt::avatar::sub_140280020)
GB_HOOK(0x140280260, gt::avatar::sub_140280260)
GB_HOOK(0x140280270, gt::avatar::sub_140280270)
GB_HOOK(0x1402804d0, gt::avatar::sub_1402804d0)
GB_HOOK(0x140280500, gt::avatar::sub_140280500)
GB_HOOK(0x140280660, gt::avatar::sub_140280660)
GB_HOOK(0x1402806a0, gt::avatar::sub_1402806a0)
GB_HOOK(0x1402807b0, gt::avatar::sub_1402807b0)
GB_HOOK(0x1402807c0, gt::avatar::sub_1402807c0)
GB_HOOK(0x1402807e0, gt::avatar::sub_1402807e0)
GB_HOOK(0x1402809e0, gt::avatar::sub_1402809e0)
GB_HOOK(0x140280a60, gt::avatar::sub_140280a60)
GB_HOOK(0x140280ae0, gt::avatar::sub_140280ae0)
GB_HOOK(0x140280b60, gt::avatar::sub_140280b60)
GB_HOOK(0x140280be0, gt::avatar::sub_140280be0)
