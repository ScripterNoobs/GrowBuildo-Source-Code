// Batch gt-0499 (index 498): world / tiles / rendering functions at
// 0x1408549c0..0x1408559db.
//
// Almost all functions are std::function _M_manager / _M_invoke instances of
// lambdas inside gt::NativePickVisualOnTheFly(gt::WorldTileData&, bool,
// gt::NativePickInputs const&, unsigned int*), gt::WireAvatarRaceVariants and
// gt::NativeTileAvatarRenderer::Load (names from the typeinfo symbols the
// managers return), plus two deleting destructors and one destructor of an
// object holding several std::function members and two std::map members.
//
// std::function layout (GCC): _Any_data functor [16 bytes] at +0x00,
// _M_manager at +0x10, _M_invoker at +0x18.  Manager ops: 0 get typeinfo,
// 1 get functor pointer, 2 clone, 3 destroy.
//
// Translated from text/chunks/140849a60.asm (lines 9154..10230) and ida-full
// Hex-Rays.  JUMPOUT functions are noreturn throw tails; landing pads are
// reproduced with RAII guards.
#include <bit>
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);            // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99a30(const char* msg);                 // std::__throw_length_error
void sub_140aa5ba0(void* self, const char* msg);                  // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
void sub_140aa9330(void* self, const char* msg);                  // std::out_of_range(const char*)
void sub_140aa9490(void* self);                                   // ~out_of_range
void* memcpy(void* dst, const void* src, std::uint64_t n) noexcept;  // CRT import (thunk 0x1409e1470)

// original code
std::uint8_t sub_140754f10(void* a, void* b);
void sub_14009cac0(void* node);  // _Rb_tree::_M_erase (map at +0xf8)
void sub_14009c910(void* node);  // _Rb_tree::_M_erase (map at +0xa8)
std::uint64_t sub_140861560(void* p1, float f2, float f3, std::uint32_t v4, float f5,
                            std::uint32_t v6, void* p7);
}

namespace gt::world {
namespace {

using Manager = bool (*)(void* dest, void* src, std::int32_t op);

struct StdFunction {
    std::uint8_t functor[16];
    Manager manager;
    void* invoker;
};
static_assert(offsetof(StdFunction, manager) == 0x10);
static_assert(offsetof(StdFunction, invoker) == 0x18);
static_assert(sizeof(StdFunction) == 0x20);

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa9330(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// Manager of a locally stored lambda (ops 0, 1, 2).
inline bool ManagerLocalCopy(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return false;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}

// Manager of an empty locally stored lambda (ops 0, 1).
inline bool ManagerEmpty(void** dest, void* src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return false;
    }
    if (op == 1) *dest = src;
    return false;
}

// Manager of a heap-stored trivially copyable lambda of N bytes.
template <std::uint64_t N>
inline bool ManagerHeap(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        const std::uint64_t* s = static_cast<const std::uint64_t*>(*src);
        std::uint64_t* d = static_cast<std::uint64_t*>(sub_140af2030(N));
        for (std::uint64_t i = 0; i < N / 8; ++i) d[i] = s[i];
        *dest = d;
    } else if (op == 3) {
        void* p = *dest;
        if (p != nullptr) sub_140af1ff0(p, N);
    }
    return false;
}

struct VecU32 {
    std::uint32_t* begin;
    std::uint32_t* end;
    std::uint32_t* cap;
};

// Landing pads: free the vector storage and resume.
struct VecGuard {
    VecU32* v;
    ~VecGuard() {
        if (v != nullptr && v->begin != nullptr)
            sub_140af1ff0(v->begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) -
                                                              reinterpret_cast<char*>(v->begin)));
    }
};

using InvokeVec = std::uint64_t (*)(void* functor, std::int32_t* key, VecU32* vec);

}  // namespace

// 0x1408549c0: lambda invoker, returns dword at (*cap)+0xa4.
std::uint32_t sub_1408549c0(void** a1) {
    return GB_FIELD(std::uint32_t, *a1, 0xa4);
}

// 0x1408549d0: manager of NativePickVisualOnTheFly ... {lambda()#3}.
bool sub_1408549d0(void** dest, void** src, std::int32_t op) {
    return ManagerLocalCopy(dest, src, op, GB_GP(void, 0x140cc5b70));
}

// 0x140854a10: lambda invoker, returns dword at (*cap)+0x38.
std::uint32_t sub_140854a10(void** a1) {
    return GB_FIELD(std::uint32_t, *a1, 0x38);
}

// 0x140854a20: manager of NativePickVisualOnTheFly ... {lambda()#4}.
bool sub_140854a20(void** dest, void** src, std::int32_t op) {
    return ManagerLocalCopy(dest, src, op, GB_GP(void, 0x140cc5b60));
}

// 0x140854a60: lambda invoker returning 0.0f.
float sub_140854a60() {
    return 0.0f;
}

// 0x140854a70: manager of NativePickVisualOnTheFly ... {lambda(float,float)#1}.
bool sub_140854a70(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cc5b40));
}

// 0x140854aa0: invoker; forwards a tile position (two bytes scaled by the
// float at 0x140cc5d6c) to the std::function at (*cap)+0xb8 if it is set.
std::uint64_t sub_140854aa0(void** a1, const std::uint16_t* pos, void* a3) {
    char* obj = static_cast<char*>(*a1);
    if (GB_FIELD(void*, obj, 0xc8) == nullptr) return 0;  // original leaves rax unset
    std::uint16_t w = *pos;
    float k = GB_G(float, 0x140cc5d6c);
    float x = static_cast<float>(static_cast<std::int32_t>(w & 0xff)) * k;
    float y = static_cast<float>(static_cast<std::int32_t>(w >> 8)) * k;
    using Fn = std::uint64_t (*)(void*, float*, float*, void*);
    return GB_FIELD(Fn, obj, 0xd0)(obj + 0xb8, &x, &y, a3);
}

// 0x140854b10: manager; typeinfo pointer loaded from 0x140d07a40.
bool sub_140854b10(void** dest, void** src, std::int32_t op) {
    return ManagerLocalCopy(dest, src, op, GB_G(void*, 0x140d07a40));
}

// 0x140854b50: returns the address of the original object at 0x140df1160.
void* sub_140854b50() {
    return GB_GP(void, 0x140df1160);
}

// 0x140854b60: manager of NativePickVisualOnTheFly ... {lambda()#5}.
bool sub_140854b60(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cc5b30));
}

// 0x140854b90: invoker; calls the captured std::function with a copy of *a2.
std::uint64_t sub_140854b90(StdFunction** a1, const std::uint32_t* a2) {
    std::uint32_t arg = *a2;
    StdFunction* f = *a1;
    if (f->manager == nullptr) sub_140b99cb0();
    using Fn = std::uint64_t (*)(StdFunction*, std::uint32_t*);
    return reinterpret_cast<Fn>(f->invoker)(f, &arg);
}

// 0x140854bc0: std::array<_, 6>::at(*a2 + 1), element stride 0x38, dword at +0x28.
std::uint32_t sub_140854bc0(char** a1, const std::uint32_t* a2) {
    std::uint64_t n = static_cast<std::uint32_t>(*a2 + 1u);
    if (n > 5) sub_140b99ad0(GB_GP(const char, 0x140cc2d40), n, static_cast<std::uint64_t>(6));
    return GB_FIELD(std::uint32_t, *a1 + n * 0x38, 0x28);
}

// 0x140854c00: std::array<_, 6>::at(*a2 + 1), element stride 0x38, address of +0x8.
char* sub_140854c00(char** a1, const std::uint32_t* a2) {
    std::uint64_t n = static_cast<std::uint32_t>(*a2 + 1u);
    if (n > 5) sub_140b99ad0(GB_GP(const char, 0x140cc2d40), n, static_cast<std::uint64_t>(6));
    return *a1 + n * 0x38 + 8;
}

// 0x140854c40: bounds-checked lookup (no throw) in vector<0x118-byte> at
// (*cap)+0x40 -> +0x8/+0x10.
char* sub_140854c40(char** a1, const std::int32_t* a2) {
    std::int32_t v = *a2;
    if (v < 0) return nullptr;
    std::uint64_t idx = static_cast<std::uint32_t>(v);
    char* vec = GB_FIELD(char*, *a1, 0x40);
    char* b = GB_FIELD(char*, vec, 0x8);
    char* e = GB_FIELD(char*, vec, 0x10);
    std::uint64_t size = static_cast<std::uint64_t>((e - b) >> 3) * 0xaf8af8af8af8af8bull;
    if (idx >= size) return nullptr;
    return b + idx * 0x118;
}

// 0x140854c90: vector<0x118-byte>::at(word index), vector at (*cap)+0x8.
char* sub_140854c90(char** a1, const std::uint16_t* a2) {
    char* c = *a1;
    std::uint64_t idx = *a2;
    char* b = GB_FIELD(char*, c, 0x8);
    std::uint64_t size =
        static_cast<std::uint64_t>((GB_FIELD(char*, c, 0x10) - b) >> 3) * 0xaf8af8af8af8af8bull;
    if (idx >= size) sub_140b99ad0(GB_GP(const char, 0x140cc2d78), idx, size);
    return b + idx * 0x118;
}

// 0x140854ce0: tile lookup in the world tile map (width +0, height +4,
// vector<0xf8-byte tile>* +8).
char* sub_140854ce0(char*** a1, const std::int32_t* px, const std::int32_t* py) {
    std::int32_t x = *px;
    std::int32_t y = *py;
    if ((y | x) < 0) return nullptr;
    char* map = **a1;
    std::int32_t w = GB_FIELD(std::int32_t, map, 0);
    if (x >= w) return nullptr;
    if (y >= GB_FIELD(std::int32_t, map, 4)) return nullptr;
    char** vec = GB_FIELD(char**, map, 8);
    if (vec == nullptr) ThrowLogicError(GB_GP(const char, 0x140cc2dc8));
    std::uint64_t idx = static_cast<std::uint64_t>(static_cast<std::uint32_t>(y)) *
                            static_cast<std::uint64_t>(static_cast<std::uint32_t>(w)) +
                        static_cast<std::uint64_t>(static_cast<std::uint32_t>(x));
    char* b = vec[0];
    std::uint64_t size = static_cast<std::uint64_t>((vec[1] - b) >> 3) * 0xef7bdef7bdef7bdfull;
    if (idx >= size) sub_140b99ad0(GB_GP(const char, 0x140cc2d78), idx, size);
    return b + idx * 0xf8;
}

// 0x140854db0: Tile::AcceptsSteam provider: calls the std::function at
// (*cap)+0x28, throws std::logic_error when empty.
std::uint64_t sub_140854db0(char** a1) {
    char* c = *a1;
    if (GB_FIELD(void*, c, 0x38) == nullptr) ThrowLogicError(GB_GP(const char, 0x140cc2df0));
    using Fn = std::uint64_t (*)(void*);
    return GB_FIELD(Fn, c, 0x40)(c + 0x28);
}

// 0x140854e20
std::uint32_t sub_140854e20(char*** a1, void* a2) {
    return sub_140754f10(a2, **a1 + 0x10);
}

// 0x140854e50: vector<0x118-byte>::at(word index); returns dword +0x28 in the
// low half and byte +0x36 in the high half.
std::uint64_t sub_140854e50(char** a1, const std::uint16_t* a2) {
    char* c = *a1;
    std::uint64_t idx = *a2;
    char* b = GB_FIELD(char*, c, 0x8);
    std::uint64_t size =
        static_cast<std::uint64_t>((GB_FIELD(char*, c, 0x10) - b) >> 3) * 0xaf8af8af8af8af8bull;
    if (idx >= size) sub_140b99ad0(GB_GP(const char, 0x140cc2d78), idx, size);
    char* e = b + idx * 0x118;
    return (static_cast<std::uint64_t>(GB_FIELD(std::uint8_t, e, 0x36)) << 32) |
           GB_FIELD(std::uint32_t, e, 0x28);
}

// 0x140854eb0: true if any of the five adventure tile slots (+0x2f8..+0x308,
// -1 = empty) refers to a tile whose word +0x14 equals *a2.
bool sub_140854eb0(char** a1, const std::int32_t* a2) {
    std::int32_t want = *a2;
    char* c = a1[0];
    char* ctx = a1[1];
    for (int i = 0; i < 5; ++i) {
        std::int32_t s = GB_FIELD(std::int32_t, c, 0x2f8 + 4 * i);
        if (s == -1) {
            if (i == 4) return false;
            continue;
        }
        if (s < 0) ThrowOutOfRange(GB_GP(const char, 0x140cc2e18));
        std::uint64_t idx = static_cast<std::uint32_t>(s);
        char* b = GB_FIELD(char*, ctx, 0x68);
        std::uint64_t size =
            static_cast<std::uint64_t>((GB_FIELD(char*, ctx, 0x70) - b) >> 3) * 0xef7bdef7bdef7bdfull;
        if (idx >= size) ThrowOutOfRange(GB_GP(const char, 0x140cc2e18));
        std::int32_t t = GB_FIELD(std::uint16_t, b + idx * 0xf8, 0x14);
        if (i == 4) return t == want;
        if (t == want) return true;
    }
    return false;
}

// 0x1408550b0: deleting destructor tail (object size 0x180).
void sub_1408550b0(void* self) {
    sub_140af1ff0(self, 0x180);
}

namespace {
inline void DestroyFn(char* base, std::uint64_t off) {
    Manager m = GB_FIELD(Manager, base, off + 0x10);
    if (m != nullptr) m(base + off, base + off, 3);
}
}  // namespace

// 0x1408550c0: destructor: std::function members and two std::map members
// (node size 0x30) in reverse declaration order.
void sub_1408550c0(char* self) {
    DestroyFn(self, 0x160);
    DestroyFn(self, 0x140);
    DestroyFn(self, 0x120);
    for (char* n = GB_FIELD(char*, self, 0x100); n != nullptr;) {
        sub_14009cac0(GB_FIELD(void*, n, 0x18));
        char* l = GB_FIELD(char*, n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = l;
    }
    DestroyFn(self, 0xd0);
    for (char* n = GB_FIELD(char*, self, 0xb0); n != nullptr;) {
        sub_14009c910(GB_FIELD(void*, n, 0x18));
        char* l = GB_FIELD(char*, n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = l;
    }
    DestroyFn(self, 0x80);
    DestroyFn(self, 0x60);
    DestroyFn(self, 0x40);
    DestroyFn(self, 0x20);
}

// 0x140855210: deleting destructor tail (object size 0x180).
void sub_140855210(void* self) {
    sub_140af1ff0(self, 0x180);
}

namespace {
// Landing pad helpers for the clone of the two-std::function lambda.
struct FnDestroyGuard {
    StdFunction* f;
    ~FnDestroyGuard() {
        if (f != nullptr && f->manager != nullptr) f->manager(f, f, 3);
    }
};
struct DeleteGuard {
    void* p;
    std::uint64_t n;
    ~DeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, n);
    }
};
}  // namespace

// 0x140855220: manager of WireAvatarRaceVariants ... {lambda(unsigned int)#1}
// (heap-stored, two std::function captures at +0x00 and +0x20).
bool sub_140855220(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140cc5cc0);
        return false;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        StdFunction* s = static_cast<StdFunction*>(*src);
        StdFunction* d = static_cast<StdFunction*>(sub_140af2030(0x40));
        d[0].manager = nullptr;
        d[0].invoker = nullptr;
        for (auto& b : d[0].functor) b = 0;
        {
            DeleteGuard mem{d, 0x40};
            FnDestroyGuard g0{&d[0]};
            if (s[0].manager != nullptr) {
                s[0].manager(&d[0], &s[0], 2);
                d[0].manager = s[0].manager;
                d[0].invoker = s[0].invoker;
            }
            d[1].manager = nullptr;
            d[1].invoker = nullptr;
            for (auto& b : d[1].functor) b = 0;
            FnDestroyGuard g1{&d[1]};
            if (s[1].manager != nullptr) {
                s[1].manager(&d[1], &s[1], 2);
                d[1].manager = s[1].manager;
                d[1].invoker = s[1].invoker;
            }
            g1.f = nullptr;
            g0.f = nullptr;
            mem.p = nullptr;
        }
        *dest = d;
    } else if (op == 3) {
        StdFunction* p = static_cast<StdFunction*>(*dest);
        if (p != nullptr) {
            if (p[1].manager != nullptr) p[1].manager(&p[1], &p[1], 3);
            if (p[0].manager != nullptr) p[0].manager(&p[0], &p[0], 3);
            sub_140af1ff0(p, 0x40);
        }
    }
    return false;
}

// 0x140855400: manager of NativeTileAvatarRenderer::Load ... {lambda(int,int)#1}.
bool sub_140855400(void** dest, void** src, std::int32_t op) {
    return ManagerHeap<0x18>(dest, src, op, GB_GP(void, 0x140cc5c80));
}

// 0x140855490: manager of NativeTileAvatarRenderer::Load ... {lambda(int)#2}.
bool sub_140855490(void** dest, void** src, std::int32_t op) {
    return ManagerHeap<0x18>(dest, src, op, GB_GP(void, 0x140cc5c70));
}

// 0x140855520: manager of NativeTileAvatarRenderer::Load ... {lambda(int)#3}.
bool sub_140855520(void** dest, void** src, std::int32_t op) {
    return ManagerHeap<0x18>(dest, src, op, GB_GP(void, 0x140cc5c60));
}

// 0x1408555b0: manager of NativePickVisualOnTheFly ... {lambda(WorldTileData const&)#1}.
bool sub_1408555b0(void** dest, void** src, std::int32_t op) {
    return ManagerHeap<0x30>(dest, src, op, GB_GP(void, 0x140cc5b90));
}

// 0x140855650: manager of NativePickVisualOnTheFly ... {lambda(WorldTileData const&)#2}.
bool sub_140855650(void** dest, void** src, std::int32_t op) {
    return ManagerHeap<0x18>(dest, src, op, GB_GP(void, 0x140cc5b50));
}

// 0x1408556e0: copies (data, count) into a std::vector<uint32_t> and passes it
// with `key` to the std::function at self+0xf58 if that is set.
std::uint64_t sub_1408556e0(char* self, std::int32_t key, const std::uint64_t* list) {
    const void* data = reinterpret_cast<const void*>(list[0]);
    std::uint64_t count = list[1];
    if (GB_FIELD(void*, self, 0xf68) == nullptr) return 0;
    VecU32 vec{nullptr, nullptr, nullptr};
    VecGuard guard{&vec};
    if ((count >> 61) != 0) sub_140b99a30(GB_GP(const char, 0x140cc2e30));
    std::uint32_t* end;
    if (count != 0) {
        std::uint64_t bytes = count << 2;
        std::uint32_t* p = static_cast<std::uint32_t*>(sub_140af2030(bytes));
        vec.begin = p;
        end = reinterpret_cast<std::uint32_t*>(reinterpret_cast<char*>(p) + bytes);
        vec.cap = end;
        memcpy(p, data, bytes);
    } else {
        vec.begin = nullptr;
        end = nullptr;
        vec.cap = nullptr;
    }
    vec.end = end;
    std::int32_t k = key;
    std::uint64_t r = GB_FIELD(InvokeVec, self, 0xf70)(self + 0xf58, &k, &vec);
    guard.v = nullptr;
    if (vec.begin != nullptr) {
        std::uint8_t b = static_cast<std::uint8_t>(r);
        sub_140af1ff0(vec.begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(vec.cap) -
                                                            reinterpret_cast<char*>(vec.begin)));
        return b;
    }
    return r;
}

// 0x140855810: lambda body (closure of references, float argument in xmm1).
// Resolves an avatar-like object through a captured std::function, then either
// sends a 5-dword record with key 0x338fe4 through the std::function at
// (*cap2)+0xf58 or, when that is empty or returns false, calls sub_140861560.
std::uint64_t sub_140855810(void** cap, float a2) {
    void** c0 = static_cast<void**>(cap[0]);
    std::uint32_t arg = *static_cast<std::uint32_t*>(c0[1]);
    StdFunction* f = *static_cast<StdFunction**>(c0[0]);
    if (f->manager == nullptr) sub_140b99cb0();
    using GetFn = char* (*)(StdFunction*, std::uint32_t*);
    char* obj = reinterpret_cast<GetFn>(f->invoker)(f, &arg);
    char* c1 = static_cast<char*>(cap[1]);
    std::uint32_t* c3 = static_cast<std::uint32_t*>(cap[3]);
    char* owner = GB_FIELD(char*, obj, 0x1200);
    std::uint32_t v44 = GB_FIELD(std::uint32_t, c1, 0x44);
    std::uint32_t v3 = *c3;
    if (owner == nullptr) owner = obj;
    std::uint32_t id = GB_FIELD(std::uint16_t, owner, 0x8);
    char* target = *static_cast<char**>(cap[2]);
    std::uint32_t flag = *static_cast<std::uint8_t*>(cap[4]);
    if (GB_FIELD(void*, target, 0xf68) != nullptr) {
        std::uint32_t* p = static_cast<std::uint32_t*>(sub_140af2030(0x14));
        std::int32_t key = 0x338fe4;
        VecU32 vec{p, reinterpret_cast<std::uint32_t*>(reinterpret_cast<char*>(p) + 0x14),
                   reinterpret_cast<std::uint32_t*>(reinterpret_cast<char*>(p) + 0x14)};
        VecGuard guard{&vec};
        p[4] = flag;
        p[0] = v3;
        p[1] = std::bit_cast<std::uint32_t>(a2);
        p[2] = id;
        p[3] = v44;
        if (GB_FIELD(void*, target, 0xf68) == nullptr) sub_140b99cb0();
        std::uint64_t r = GB_FIELD(InvokeVec, target, 0xf70)(target + 0xf58, &key, &vec);
        guard.v = nullptr;
        if (vec.begin != nullptr) {
            std::uint8_t b = static_cast<std::uint8_t>(r);
            sub_140af1ff0(vec.begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(vec.cap) -
                                                                reinterpret_cast<char*>(vec.begin)));
            r = b;
        }
        if (static_cast<std::uint8_t>(r) != 0) return r;
        c1 = static_cast<char*>(cap[1]);
        flag = *static_cast<std::uint8_t*>(cap[4]);
    }
    return sub_140861560(c1, *static_cast<float*>(cap[5]), a2, id, std::bit_cast<float>(v44),
                         flag, cap[6]);
}

}  // namespace gt::world

GB_HOOK(0x1408549c0, gt::world::sub_1408549c0)
GB_HOOK(0x1408549d0, gt::world::sub_1408549d0)
GB_HOOK(0x140854a10, gt::world::sub_140854a10)
GB_HOOK(0x140854a20, gt::world::sub_140854a20)
GB_HOOK(0x140854a60, gt::world::sub_140854a60)
GB_HOOK(0x140854a70, gt::world::sub_140854a70)
GB_HOOK(0x140854aa0, gt::world::sub_140854aa0)
GB_HOOK(0x140854b10, gt::world::sub_140854b10)
GB_HOOK(0x140854b50, gt::world::sub_140854b50)
GB_HOOK(0x140854b60, gt::world::sub_140854b60)
GB_HOOK(0x140854b90, gt::world::sub_140854b90)
GB_HOOK(0x140854bc0, gt::world::sub_140854bc0)
GB_HOOK(0x140854c00, gt::world::sub_140854c00)
GB_HOOK(0x140854c40, gt::world::sub_140854c40)
GB_HOOK(0x140854c90, gt::world::sub_140854c90)
GB_HOOK(0x140854ce0, gt::world::sub_140854ce0)
GB_HOOK(0x140854db0, gt::world::sub_140854db0)
GB_HOOK(0x140854e20, gt::world::sub_140854e20)
GB_HOOK(0x140854e50, gt::world::sub_140854e50)
GB_HOOK(0x140854eb0, gt::world::sub_140854eb0)
GB_HOOK(0x1408550b0, gt::world::sub_1408550b0)
GB_HOOK(0x1408550c0, gt::world::sub_1408550c0)
GB_HOOK(0x140855210, gt::world::sub_140855210)
GB_HOOK(0x140855220, gt::world::sub_140855220)
GB_HOOK(0x140855400, gt::world::sub_140855400)
GB_HOOK(0x140855490, gt::world::sub_140855490)
GB_HOOK(0x140855520, gt::world::sub_140855520)
GB_HOOK(0x1408555b0, gt::world::sub_1408555b0)
GB_HOOK(0x140855650, gt::world::sub_140855650)
GB_HOOK(0x1408556e0, gt::world::sub_1408556e0)
GB_HOOK(0x140855810, gt::world::sub_140855810)
