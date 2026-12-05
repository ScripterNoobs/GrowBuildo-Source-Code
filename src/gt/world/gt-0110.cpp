// Batch gt-0110 (work/batches.json index 109): gt-app functions
// 0x1401ad240..0x1401b6c20 (world / tiles / rendering, avatar resources).
//
// Most functions of this batch are compiler-generated destructors of large
// aggregates made of std::function<> members (0x20 bytes: functor storage,
// manager at +0x10, invoker at +0x18; destroyed by manager(f, f, 3) =
// __destroy_functor) and std::map<int, ...> members (_Rb_tree: header at +0x8
// of the map, root at +0x10 of the map; nodes left +0x10, right +0x18, key
// +0x20). Their bodies were translated mechanically from the original
// disassembly (out/cache/text.dis) with a strict pattern recognizer
// (gb-analysis-scratch/batch109/gen.py) that rejects any instruction it does
// not understand; every member destruction, node size and callee is taken from
// the binary. The return value follows rax of the original: the result of the
// last manager call / tail call, which callers ignore.
//
// The map lookups (0x1401b01b0, 0x1401b15e0, 0x1401b1640, 0x1401b16c0,
// 0x1401b18d0) operate on std::map<int, ...> members of a large object
// (maps at +0x1b18, +0x1bb0, +0x1c18, +0x1c48, +0x1c78).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

using u8 = std::uint8_t;
using i32 = std::int32_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

#define F(T, P, OFF) GB_FIELD(T, P, OFF)

}  // namespace

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                  // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
void sub_140abd5c0(void* self, const char* msg);                  // std::runtime_error(const char*)
void sub_140abd840(void* self);                                   // ~runtime_error
[[noreturn]] void sub_140b99a80(const char* what);                // std::__throw_out_of_range
// game
void sub_14035e6a0(void* out, void* owner);                       // builds 0x1a0-byte callback set
std::uint64_t sub_1407b0fb0(void* a, void* b);
std::uint64_t sub_1407a1710(std::uint64_t a, std::int32_t id, void* callbacks);
std::uint64_t sub_14035db60(void* owner, std::uint64_t v);
std::uint64_t sub_1407e3ab0(void* p);
// member destructors / map node erasers
std::uint64_t sub_14002e8e0(void* p);
std::uint64_t sub_14009c910(void* p);
std::uint64_t sub_14009cac0(void* p);
std::uint64_t sub_140191460(void* p);
std::uint64_t sub_1401917f0(void* p);
std::uint64_t sub_1401b1b70(void* p);
std::uint64_t sub_1401b4e20(void* p);
std::uint64_t sub_1401b4f30(void* p);
std::uint64_t sub_1401b51f0(void* p);
std::uint64_t sub_1401b5420(void* p);
std::uint64_t sub_1401b5be0(void* p);
std::uint64_t sub_1401b6010(void* p);
std::uint64_t sub_1401b63b0(void* p);
std::uint64_t sub_1401b6a30(void* p);
std::uint64_t sub_140241d40(void* p);
std::uint64_t sub_140241ef0(void* p);
std::uint64_t sub_1402420a0(void* p);
std::uint64_t sub_140242c00(void* p);
std::uint64_t sub_140242f60(void* p);
std::uint64_t sub_140243e60(void* p);
std::uint64_t sub_140244010(void* p);
std::uint64_t sub_1402441c0(void* p);
std::uint64_t sub_140244370(void* p);
std::uint64_t sub_140244520(void* p);
std::uint64_t sub_1402446d0(void* p);
std::uint64_t sub_140244880(void* p);
std::uint64_t sub_140244a30(void* p);
std::uint64_t sub_140244be0(void* p);
std::uint64_t sub_140244d90(void* p);
std::uint64_t sub_140244f40(void* p);
}

namespace gt::world {
namespace {

using Manager = u64 (*)(void*, void*, int);

// std::function<> destructor: if (_M_manager) _M_manager(&_M_functor, &_M_functor, __destroy_functor)
inline void DestroyFunction(u8* f) {
    Manager m = F(Manager, f, 0x10);
    if (m != nullptr) m(f, f, 3);
}

// Same, as the last statement of a function: rax is the manager result, or 0
// (the null manager pointer) when empty.
inline u64 DestroyFunctionTail(u8* f) {
    Manager m = F(Manager, f, 0x10);
    if (m == nullptr) return 0;
    return m(f, f, 3);
}

// std::map<int, V>::find on an _Rb_tree header (lower_bound, then !(key < k)).
// Returns nullptr when not found.
inline u8* MapFind(u8* header, i32 key) {
    u8* y = header;
    u8* x = F(u8*, header, 0x8);
    while (x != nullptr) {
        if (key > F(i32, x, 0x20)) {
            x = F(u8*, x, 0x18);
        } else {
            y = x;
            x = F(u8*, x, 0x10);
        }
    }
    if (y == header || key < F(i32, y, 0x20)) return nullptr;
    return y;
}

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

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140abd5c0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

}  // namespace

// 0x1401b01b0: map<int, 20-byte value>::at(key) on the map at +0x1bb0, returned
// by value (hidden result pointer).
void* sub_1401b01b0(void* result, u8* self, i32 key) {
    u8* n = MapFind(self + 0x1bb0, key);
    if (n == nullptr) sub_140b99a80(GB_GP(const char, 0x140be9660));
    u8 v[16];
    std::memcpy(v, n + 0x24, 16);
    u32 tail = F(u32, n, 0x34);
    F(u32, result, 0x10) = tail;
    std::memcpy(result, v, 16);
    return result;
}

// 0x1401b03c0 / 0x1401b0400: static destructors of two global std::map
// objects (root pointers at 0x140dedd50 / 0x140dedd10, node size 0x28).
u64 sub_1401b03c0() {
    u8* n = GB_G(u8*, 0x140dedd50);
    while (n != nullptr) {
        ::sub_140242f60(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        sub_140af1ff0(d, 0x28);
    }
    return 0;
}

u64 sub_1401b0400() {
    u8* n = GB_G(u8*, 0x140dedd10);
    while (n != nullptr) {
        ::sub_140242f60(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        sub_140af1ff0(d, 0x28);
    }
    return 0;
}

// 0x1401b15e0: map<int, u64> at +0x1c78, value or 0.
u64 sub_1401b15e0(u8* self, i32 key) {
    u8* n = MapFind(self + 0x1c78, key);
    if (n == nullptr) return 0;
    return F(u64, n, 0x24);
}

// 0x1401b1640: map<int, T*>::at(key) at +0x1b18; reads a byte of the entry's
// (override or base) record.
u64 sub_1401b1640(u8* self, i32 key) {
    u8* n = MapFind(self + 0x1b18, key);
    if (n == nullptr) sub_140b99a80(GB_GP(const char, 0x140bea360));
    u8* base = F(u8*, F(u8*, n, 0x28), 0x1470);
    u8* p = F(u8*, base, 0x1200);
    if (p == nullptr) p = base;
    return F(u8, p, 0xea0);
}

// 0x1401b16c0: builds a 20-byte record for `key` (hidden result pointer).
void* sub_1401b16c0(u8* result, u8* self, i32 key) {
    u8* n = MapFind(self + 0x1b18, key);
    if (n == nullptr) {
        F(u32, result, 0x10) = 0;
        std::memset(result, 0, 16);
        return result;
    }
    u8* entry = F(u8*, n, 0x28);
    u8* rec = F(u8*, entry, 0x12b8);
    u8* n2 = MapFind(self + 0x1c18, key);
    u8* n3 = MapFind(self + 0x1c48, key);
    F(u64, result, 0x0) = F(u64, rec, 0xe4);
    F(i32, result, 0x8) = n2 != nullptr ? F(i32, n2, 0x24) : 0;
    F(i32, result, 0xc) = n3 != nullptr ? F(i32, n3, 0x24) : 0;
    u8* base = F(u8*, entry, 0x1470);
    u8* p = F(u8*, base, 0x1200);
    if (p == nullptr) p = base;
    u32 c = (static_cast<u32>(F(u8, p, 0xee9)) << 8) | (static_cast<u32>(F(u8, p, 0xeea)) << 16);
    c |= F(u8, p, 0xee8);
    c |= static_cast<u32>(F(u8, p, 0xeeb)) << 24;
    F(u32, result, 0x10) = c;
    return result;
}

// 0x1401b18d0: looks up the entry for item->+0x20 in the map at +0x1b18 and
// copies item->+0x28 into its record (+0x4), then calls 0x1407e3ab0 on it.
// Throws std::logic_error when the entry or its record is missing.
u64 sub_1401b18d0(u8* self, u8* item) {
    u8* n = MapFind(self + 0x1b18, F(i32, item, 0x20));
    if (n == nullptr) ThrowLogicError(GB_GP(const char, 0x140bea468));
    u8* rec = F(u8*, F(u8*, n, 0x28), 0x12b8);
    if (rec == nullptr) ThrowLogicError(GB_GP(const char, 0x140bea468));
    F(u64, rec, 0x4) = F(u64, item, 0x28);
    return sub_1407e3ab0(rec);
}

namespace {
// Local callback set of 0x1401b1cf0 (13 std::function members, destroyed by 0x1401b1b70).
struct CallbackSet {
    alignas(16) u8 bytes[0x1a0];
    ~CallbackSet() { ::sub_1401b1b70(bytes); }
};
}  // namespace

// 0x1401b1cf0
u64 sub_1401b1cf0(u8** self) {
    CallbackSet cb;
    sub_14035e6a0(cb.bytes, F(u8*, *self, 0x1900));
    u8* owner = F(u8*, *self, 0x1900);
    if (F(u64, owner, 0x128) != F(u64, F(u8*, owner, 0x120), 0x8))
        ThrowRuntimeError(GB_GP(const char, 0x140bea498));  // "avatar resource metadata owner replaced"
    u64 a = sub_1407b0fb0(owner + 0x218, owner + 0x240);
    u64 b = sub_1407a1710(a, 0x148e, cb.bytes);
    return sub_14035db60(owner, b);
}

// 0x1401b0230: 13 members destroyed in reverse declaration order
u64 sub_1401b0230(u8* self) {
    DestroyFunction(self + 0x180);
    DestroyFunction(self + 0x160);
    DestroyFunction(self + 0x140);
    DestroyFunction(self + 0x120);
    DestroyFunction(self + 0x100);
    DestroyFunction(self + 0xe0);
    DestroyFunction(self + 0xc0);
    DestroyFunction(self + 0xa0);
    DestroyFunction(self + 0x80);
    DestroyFunction(self + 0x60);
    DestroyFunction(self + 0x40);
    DestroyFunction(self + 0x20);
    return DestroyFunctionTail(self + 0x0);
}

// 0x1401b19a0: 7 members destroyed in reverse declaration order
u64 sub_1401b19a0(u8* self) {
    DestroyFunction(self + 0xd0);
    DestroyFunction(self + 0xb0);
    DestroyFunction(self + 0x90);
    DestroyFunction(self + 0x70);
    for (u8* n = F(u8*, self, 0x50); n != nullptr;) {
        ::sub_140242c00(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x40);
    }
    DestroyFunction(self + 0x20);
    return DestroyFunctionTail(self + 0x0);
}

// 0x1401b1a80: 8 members destroyed in reverse declaration order
u64 sub_1401b1a80(u8* self) {
    DestroyFunction(self + 0xe0);
    DestroyFunction(self + 0xc0);
    DestroyFunction(self + 0xa0);
    DestroyFunction(self + 0x80);
    DestroyFunction(self + 0x60);
    DestroyFunction(self + 0x40);
    DestroyFunction(self + 0x20);
    return DestroyFunctionTail(self + 0x0);
}

// 0x1401b1b70: 13 members destroyed in reverse declaration order
u64 sub_1401b1b70(u8* self) {
    DestroyFunction(self + 0x180);
    DestroyFunction(self + 0x160);
    DestroyFunction(self + 0x140);
    DestroyFunction(self + 0x120);
    DestroyFunction(self + 0x100);
    DestroyFunction(self + 0xe0);
    DestroyFunction(self + 0xc0);
    DestroyFunction(self + 0xa0);
    DestroyFunction(self + 0x80);
    DestroyFunction(self + 0x60);
    DestroyFunction(self + 0x40);
    DestroyFunction(self + 0x20);
    return DestroyFunctionTail(self + 0x0);
}

// 0x1401b1f60: 4 members destroyed in reverse declaration order
u64 sub_1401b1f60(u8* self) {
    DestroyFunction(self + 0x60);
    DestroyFunction(self + 0x40);
    DestroyFunction(self + 0x20);
    return DestroyFunctionTail(self + 0x0);
}

// 0x1401b1fd0: 13 members destroyed in reverse declaration order
u64 sub_1401b1fd0(u8* self) {
    DestroyFunction(self + 0x190);
    DestroyFunction(self + 0x170);
    DestroyFunction(self + 0x150);
    DestroyFunction(self + 0x130);
    DestroyFunction(self + 0x110);
    DestroyFunction(self + 0xf0);
    DestroyFunction(self + 0xd0);
    DestroyFunction(self + 0xa0);
    DestroyFunction(self + 0x80);
    DestroyFunction(self + 0x60);
    DestroyFunction(self + 0x40);
    DestroyFunction(self + 0x20);
    return DestroyFunctionTail(self + 0x0);
}

// 0x1401b2150: 12 members destroyed in reverse declaration order
u64 sub_1401b2150(u8* self) {
    DestroyFunction(self + 0x178);
    DestroyFunction(self + 0x158);
    DestroyFunction(self + 0x130);
    DestroyFunction(self + 0x108);
    DestroyFunction(self + 0xe8);
    DestroyFunction(self + 0xc8);
    DestroyFunction(self + 0xa8);
    DestroyFunction(self + 0x80);
    DestroyFunction(self + 0x60);
    DestroyFunction(self + 0x40);
    DestroyFunction(self + 0x20);
    return DestroyFunctionTail(self + 0x0);
}

// 0x1401b4ba0: 19 members destroyed in reverse declaration order
u64 sub_1401b4ba0(u8* self) {
    DestroyFunction(self + 0x298);
    for (u8* n = F(u8*, self, 0x278); n != nullptr;) {
        ::sub_140244010(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x248);
    DestroyFunction(self + 0x228);
    DestroyFunction(self + 0x208);
    for (u8* n = F(u8*, self, 0x1e0); n != nullptr;) {
        ::sub_1402420a0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    for (u8* n = F(u8*, self, 0x1b0); n != nullptr;) {
        ::sub_140241ef0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    for (u8* n = F(u8*, self, 0x180); n != nullptr;) {
        ::sub_140241d40(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x38);
    }
    DestroyFunction(self + 0x150);
    for (u8* n = F(u8*, self, 0x130); n != nullptr;) {
        ::sub_140243e60(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x28);
    }
    DestroyFunction(self + 0x100);
    DestroyFunction(self + 0xe0);
    DestroyFunction(self + 0xc0);
    DestroyFunction(self + 0xa0);
    DestroyFunction(self + 0x80);
    DestroyFunction(self + 0x60);
    DestroyFunction(self + 0x40);
    DestroyFunction(self + 0x20);
    return DestroyFunctionTail(self + 0x0);
}

// 0x1401b4e20: 9 members destroyed in reverse declaration order
u64 sub_1401b4e20(u8* self) {
    DestroyFunction(self + 0x100);
    DestroyFunction(self + 0xe0);
    DestroyFunction(self + 0xc0);
    DestroyFunction(self + 0xa0);
    DestroyFunction(self + 0x80);
    DestroyFunction(self + 0x60);
    DestroyFunction(self + 0x40);
    DestroyFunction(self + 0x20);
    return DestroyFunctionTail(self + 0x0);
}

// 0x1401b4f30: 22 members destroyed in reverse declaration order
u64 sub_1401b4f30(u8* self) {
    for (u8* n = F(u8*, self, 0x2d8); n != nullptr;) {
        ::sub_1402441c0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x2a8);
    DestroyFunction(self + 0x288);
    DestroyFunction(self + 0x268);
    DestroyFunction(self + 0x248);
    DestroyFunction(self + 0x228);
    for (u8* n = F(u8*, self, 0x208); n != nullptr;) {
        ::sub_14009cac0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x1d8);
    for (u8* n = F(u8*, self, 0x1b8); n != nullptr;) {
        ::sub_14009c910(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x188);
    DestroyFunction(self + 0x168);
    DestroyFunction(self + 0x148);
    DestroyFunction(self + 0x128);
    DestroyFunction(self + 0x100);
    DestroyFunction(self + 0xe0);
    DestroyFunction(self + 0xc0);
    DestroyFunction(self + 0xa0);
    DestroyFunction(self + 0x80);
    DestroyFunction(self + 0x60);
    DestroyFunction(self + 0x40);
    DestroyFunction(self + 0x20);
    return DestroyFunctionTail(self + 0x0);
}

// 0x1401b51f0: 17 members destroyed in reverse declaration order
u64 sub_1401b51f0(u8* self) {
    DestroyFunction(self + 0x380);
    DestroyFunction(self + 0x360);
    for (u8* n = F(u8*, self, 0x340); n != nullptr;) {
        ::sub_1402420a0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x310);
    for (u8* n = F(u8*, self, 0x2f0); n != nullptr;) {
        ::sub_1402446d0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x2c0);
    for (u8* n = F(u8*, self, 0x2a0); n != nullptr;) {
        ::sub_140244520(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    for (u8* n = F(u8*, self, 0x270); n != nullptr;) {
        ::sub_140244370(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x240);
    DestroyFunction(self + 0x220);
    DestroyFunction(self + 0x200);
    DestroyFunction(self + 0x1e0);
    DestroyFunction(self + 0x1c0);
    DestroyFunction(self + 0x1a0);
    DestroyFunction(self + 0x180);
    DestroyFunction(self + 0x160);
    return ::sub_14002e8e0(self + 0x0);
}

// 0x1401b5420: 15 members destroyed in reverse declaration order
u64 sub_1401b5420(u8* self) {
    DestroyFunction(self + 0x1f0);
    DestroyFunction(self + 0x1d0);
    for (u8* n = F(u8*, self, 0x1b0); n != nullptr;) {
        ::sub_140244a30(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x180);
    DestroyFunction(self + 0x160);
    DestroyFunction(self + 0x140);
    DestroyFunction(self + 0x120);
    DestroyFunction(self + 0x100);
    for (u8* n = F(u8*, self, 0xe0); n != nullptr;) {
        ::sub_14009cac0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0xb0);
    for (u8* n = F(u8*, self, 0x90); n != nullptr;) {
        ::sub_14009c910(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x60);
    DestroyFunction(self + 0x40);
    DestroyFunction(self + 0x20);
    return DestroyFunctionTail(self + 0x0);
}

// 0x1401b5610: 18 members destroyed in reverse declaration order
u64 sub_1401b5610(u8* self) {
    DestroyFunction(self + 0x388);
    for (u8* n = F(u8*, self, 0x368); n != nullptr;) {
        ::sub_1402441c0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x338);
    DestroyFunction(self + 0x318);
    DestroyFunction(self + 0x2f8);
    for (u8* n = F(u8*, self, 0x2d8); n != nullptr;) {
        ::sub_140244a30(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x2a8);
    DestroyFunction(self + 0x288);
    ::sub_14002e8e0(self + 0x128);
    DestroyFunction(self + 0x100);
    DestroyFunction(self + 0xe0);
    DestroyFunction(self + 0xc0);
    DestroyFunction(self + 0xa0);
    DestroyFunction(self + 0x80);
    DestroyFunction(self + 0x60);
    DestroyFunction(self + 0x40);
    DestroyFunction(self + 0x20);
    return DestroyFunctionTail(self + 0x0);
}

// 0x1401b5830: 18 members destroyed in reverse declaration order
u64 sub_1401b5830(u8* self) {
    DestroyFunction(self + 0x388);
    DestroyFunction(self + 0x368);
    DestroyFunction(self + 0x348);
    DestroyFunction(self + 0x328);
    for (u8* n = F(u8*, self, 0x308); n != nullptr;) {
        ::sub_140244880(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    for (u8* n = F(u8*, self, 0x2d8); n != nullptr;) {
        ::sub_1402441c0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x2a8);
    DestroyFunction(self + 0x288);
    ::sub_14002e8e0(self + 0x128);
    DestroyFunction(self + 0x100);
    DestroyFunction(self + 0xe0);
    DestroyFunction(self + 0xc0);
    DestroyFunction(self + 0xa0);
    DestroyFunction(self + 0x80);
    DestroyFunction(self + 0x60);
    DestroyFunction(self + 0x40);
    DestroyFunction(self + 0x20);
    return DestroyFunctionTail(self + 0x0);
}

// 0x1401b5a50: 13 members destroyed in reverse declaration order
u64 sub_1401b5a50(u8* self) {
    for (u8* n = F(u8*, self, 0x198); n != nullptr;) {
        ::sub_140244010(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x168);
    DestroyFunction(self + 0x148);
    DestroyFunction(self + 0x128);
    DestroyFunction(self + 0x100);
    DestroyFunction(self + 0xe0);
    DestroyFunction(self + 0xc0);
    DestroyFunction(self + 0xa0);
    DestroyFunction(self + 0x80);
    DestroyFunction(self + 0x60);
    DestroyFunction(self + 0x40);
    DestroyFunction(self + 0x20);
    return DestroyFunctionTail(self + 0x0);
}

// 0x1401b5be0: 37 members destroyed in reverse declaration order
u64 sub_1401b5be0(u8* self) {
    DestroyFunction(self + 0x1018);
    DestroyFunction(self + 0xff8);
    DestroyFunction(self + 0xfd8);
    DestroyFunction(self + 0xfb8);
    DestroyFunction(self + 0xf98);
    for (u8* n = F(u8*, self, 0xf78); n != nullptr;) {
        ::sub_140244010(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0xf48);
    DestroyFunction(self + 0xf28);
    DestroyFunction(self + 0xf08);
    ::sub_1401b4e20(self + 0xde0);
    DestroyFunction(self + 0xdc0);
    DestroyFunction(self + 0xda0);
    DestroyFunction(self + 0xd80);
    DestroyFunction(self + 0xd60);
    DestroyFunction(self + 0xd40);
    DestroyFunction(self + 0xd20);
    for (u8* n = F(u8*, self, 0xd00); n != nullptr;) {
        ::sub_1402420a0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0xcd0);
    ::sub_14002e8e0(self + 0xb70);
    ::sub_1401b4e20(self + 0xa48);
    DestroyFunction(self + 0xa28);
    DestroyFunction(self + 0xa08);
    DestroyFunction(self + 0x9e8);
    DestroyFunction(self + 0x9c8);
    for (u8* n = F(u8*, self, 0x9a8); n != nullptr;) {
        ::sub_140244880(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    ::sub_1401b4f30(self + 0x6a0);
    DestroyFunction(self + 0x680);
    for (u8* n = F(u8*, self, 0x660); n != nullptr;) {
        ::sub_1402441c0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x630);
    DestroyFunction(self + 0x610);
    DestroyFunction(self + 0x5f0);
    for (u8* n = F(u8*, self, 0x5d0); n != nullptr;) {
        ::sub_140244a30(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x5a0);
    DestroyFunction(self + 0x580);
    ::sub_14002e8e0(self + 0x420);
    ::sub_1401b4e20(self + 0x2f8);
    return ::sub_1401b4f30(self + 0x0);
}

// 0x1401b6010: 32 members destroyed in reverse declaration order
u64 sub_1401b6010(u8* self) {
    DestroyFunction(self + 0x2330);
    DestroyFunction(self + 0x2310);
    DestroyFunction(self + 0x22f0);
    DestroyFunction(self + 0x22d0);
    ::sub_1401b5be0(self + 0x1298);
    DestroyFunction(self + 0x1278);
    DestroyFunction(self + 0x1258);
    for (u8* n = F(u8*, self, 0x1238); n != nullptr;) {
        ::sub_140244880(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    ::sub_1401b4f30(self + 0xf30);
    DestroyFunction(self + 0xf10);
    DestroyFunction(self + 0xef0);
    DestroyFunction(self + 0xed0);
    for (u8* n = F(u8*, self, 0xeb0); n != nullptr;) {
        ::sub_140244a30(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0xe80);
    DestroyFunction(self + 0xe60);
    ::sub_14002e8e0(self + 0xd00);
    ::sub_1401b4f30(self + 0xa08);
    DestroyFunction(self + 0x9e8);
    DestroyFunction(self + 0x9c8);
    for (u8* n = F(u8*, self, 0x9a8); n != nullptr;) {
        ::sub_140244880(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x970);
    DestroyFunction(self + 0x950);
    for (u8* n = F(u8*, self, 0x930); n != nullptr;) {
        ::sub_1402420a0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x900);
    for (u8* n = F(u8*, self, 0x8e0); n != nullptr;) {
        ::sub_1402446d0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x8b0);
    for (u8* n = F(u8*, self, 0x890); n != nullptr;) {
        ::sub_140244520(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    for (u8* n = F(u8*, self, 0x860); n != nullptr;) {
        ::sub_140244370(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    ::sub_140191460(self + 0x750);
    ::sub_14002e8e0(self + 0x5f0);
    ::sub_1401b4f30(self + 0x2f8);
    return ::sub_1401b4f30(self + 0x0);
}

// 0x1401b63b0: 56 members destroyed in reverse declaration order
u64 sub_1401b63b0(u8* self) {
    DestroyFunction(self + 0x41b8);
    for (u8* n = F(u8*, self, 0x4198); n != nullptr;) {
        ::sub_140244be0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    for (u8* n = F(u8*, self, 0x4160); n != nullptr;) {
        ::sub_1402420a0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    for (u8* n = F(u8*, self, 0x4130); n != nullptr;) {
        ::sub_140241ef0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    for (u8* n = F(u8*, self, 0x4100); n != nullptr;) {
        ::sub_140241d40(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x38);
    }
    DestroyFunction(self + 0x40d0);
    ::sub_140191460(self + 0x3fd0);
    DestroyFunction(self + 0x3fa8);
    for (u8* n = F(u8*, self, 0x3f88); n != nullptr;) {
        ::sub_1402420a0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x3f58);
    for (u8* n = F(u8*, self, 0x3f38); n != nullptr;) {
        ::sub_1402446d0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    ::sub_14002e8e0(self + 0x3dc8);
    DestroyFunction(self + 0x3da0);
    for (u8* n = F(u8*, self, 0x3d80); n != nullptr;) {
        ::sub_1402420a0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x3d50);
    for (u8* n = F(u8*, self, 0x3d30); n != nullptr;) {
        ::sub_1402446d0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    ::sub_14002e8e0(self + 0x3bc0);
    DestroyFunction(self + 0x3ba0);
    ::sub_1401b4f30(self + 0x38a8);
    DestroyFunction(self + 0x3888);
    for (u8* n = F(u8*, self, 0x3868); n != nullptr;) {
        ::sub_140244be0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    ::sub_140191460(self + 0x3758);
    ::sub_14002e8e0(self + 0x35f8);
    DestroyFunction(self + 0x35d8);
    DestroyFunction(self + 0x35b8);
    for (u8* n = F(u8*, self, 0x3598); n != nullptr;) {
        ::sub_140244a30(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x3568);
    DestroyFunction(self + 0x3548);
    ::sub_14002e8e0(self + 0x33e8);
    ::sub_1401b4f30(self + 0x30f0);
    DestroyFunction(self + 0x30d0);
    DestroyFunction(self + 0x30b0);
    for (u8* n = F(u8*, self, 0x3090); n != nullptr;) {
        ::sub_140244880(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    for (u8* n = F(u8*, self, 0x3060); n != nullptr;) {
        ::sub_140244be0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x3030);
    ::sub_140191460(self + 0x2f30);
    DestroyFunction(self + 0x2f08);
    for (u8* n = F(u8*, self, 0x2ee8); n != nullptr;) {
        ::sub_1402420a0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x2eb8);
    for (u8* n = F(u8*, self, 0x2e98); n != nullptr;) {
        ::sub_1402446d0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    ::sub_14002e8e0(self + 0x2d28);
    ::sub_1401b4f30(self + 0x2a30);
    DestroyFunction(self + 0x2a10);
    DestroyFunction(self + 0x29f0);
    for (u8* n = F(u8*, self, 0x29d0); n != nullptr;) {
        ::sub_140244880(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    for (u8* n = F(u8*, self, 0x29a0); n != nullptr;) {
        ::sub_140244be0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x2970);
    ::sub_140191460(self + 0x2870);
    DestroyFunction(self + 0x2848);
    for (u8* n = F(u8*, self, 0x2828); n != nullptr;) {
        ::sub_1402420a0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x27f8);
    for (u8* n = F(u8*, self, 0x27d8); n != nullptr;) {
        ::sub_1402446d0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    ::sub_14002e8e0(self + 0x2668);
    ::sub_1401b4f30(self + 0x2370);
    DestroyFunction(self + 0x2350);
    return ::sub_1401b6010(self + 0x0);
}

// 0x1401b6a30: 15 members destroyed in reverse declaration order
u64 sub_1401b6a30(u8* self) {
    DestroyFunction(self + 0x1f0);
    DestroyFunction(self + 0x1d0);
    DestroyFunction(self + 0x1b0);
    for (u8* n = F(u8*, self, 0x190); n != nullptr;) {
        ::sub_140244370(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x160);
    for (u8* n = F(u8*, self, 0x140); n != nullptr;) {
        ::sub_140243e60(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x28);
    }
    for (u8* n = F(u8*, self, 0x110); n != nullptr;) {
        ::sub_14009c910(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0xe0);
    DestroyFunction(self + 0xc0);
    DestroyFunction(self + 0xa0);
    DestroyFunction(self + 0x80);
    DestroyFunction(self + 0x60);
    DestroyFunction(self + 0x40);
    DestroyFunction(self + 0x20);
    return DestroyFunctionTail(self + 0x0);
}

// 0x1401b6c20: 114 members destroyed in reverse declaration order
u64 sub_1401b6c20(u8* self) {
    ::sub_1401b63b0(self + 0x118b0);
    DestroyFunction(self + 0x11890);
    DestroyFunction(self + 0x11870);
    DestroyFunction(self + 0x11850);
    DestroyFunction(self + 0x11830);
    for (u8* n = F(u8*, self, 0x11810); n != nullptr;) {
        ::sub_140244880(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x117e0);
    DestroyFunction(self + 0x117c0);
    ::sub_140244f40(F(u8*, self, 0x117a0));
    ::sub_1401b5420(self + 0x11580);
    ::sub_1401b4f30(self + 0x11288);
    ::sub_1401b4f30(self + 0x10f90);
    DestroyFunction(self + 0x10f70);
    DestroyFunction(self + 0x10f50);
    DestroyFunction(self + 0x10f30);
    for (u8* n = F(u8*, self, 0x10f10); n != nullptr;) {
        ::sub_140244880(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    ::sub_1401b4f30(self + 0x10c08);
    ::sub_1401b5be0(self + 0xfbd0);
    ::sub_1401b4f30(self + 0xf8d8);
    DestroyFunction(self + 0xf8b8);
    DestroyFunction(self + 0xf898);
    DestroyFunction(self + 0xf878);
    ::sub_1401b5420(self + 0xf668);
    ::sub_1401b4f30(self + 0xf370);
    DestroyFunction(self + 0xf350);
    DestroyFunction(self + 0xf330);
    for (u8* n = F(u8*, self, 0xf310); n != nullptr;) {
        ::sub_140244880(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    ::sub_1401b51f0(self + 0xef58);
    ::sub_1401b4f30(self + 0xec60);
    DestroyFunction(self + 0xec40);
    ::sub_1401b4f30(self + 0xe948);
    ::sub_1401b4f30(self + 0xe650);
    DestroyFunction(self + 0xe630);
    DestroyFunction(self + 0xe610);
    for (u8* n = F(u8*, self, 0xe5f0); n != nullptr;) {
        ::sub_140244880(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    for (u8* n = F(u8*, self, 0xe5c0); n != nullptr;) {
        ::sub_140244be0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0xe590);
    ::sub_140191460(self + 0xe490);
    DestroyFunction(self + 0xe468);
    for (u8* n = F(u8*, self, 0xe448); n != nullptr;) {
        ::sub_1402420a0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0xe418);
    for (u8* n = F(u8*, self, 0xe3f8); n != nullptr;) {
        ::sub_1402446d0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    ::sub_14002e8e0(self + 0xe288);
    ::sub_1401b4f30(self + 0xdf90);
    DestroyFunction(self + 0xdf70);
    ::sub_140244be0(F(u8*, self, 0xdf50));
    ::sub_140191460(self + 0xde40);
    ::sub_14002e8e0(self + 0xdce0);
    ::sub_1401b5420(self + 0xdad0);
    ::sub_1401b4f30(self + 0xd7d8);
    DestroyFunction(self + 0xd7b8);
    ::sub_1401b4f30(self + 0xd4c0);
    DestroyFunction(self + 0xd4a0);
    DestroyFunction(self + 0xd480);
    ::sub_140244f40(F(u8*, self, 0xd460));
    DestroyFunction(self + 0xd430);
    ::sub_1401917f0(self + 0xd2d0);
    ::sub_1401b4f30(self + 0xcfd8);
    DestroyFunction(self + 0xcfb8);
    DestroyFunction(self + 0xcf98);
    ::sub_140244f40(F(u8*, self, 0xcf78));
    ::sub_1401b5420(self + 0xcd58);
    ::sub_1401b4f30(self + 0xca60);
    ::sub_1401b4f30(self + 0xc768);
    ::sub_1401b4f30(self + 0xc470);
    DestroyFunction(self + 0xc450);
    DestroyFunction(self + 0xc430);
    DestroyFunction(self + 0xc410);
    DestroyFunction(self + 0xc3f0);
    DestroyFunction(self + 0xc3d0);
    DestroyFunction(self + 0xc3b0);
    DestroyFunction(self + 0xc390);
    ::sub_1401b4e20(self + 0xc268);
    DestroyFunction(self + 0xc248);
    DestroyFunction(self + 0xc228);
    for (u8* n = F(u8*, self, 0xc208); n != nullptr;) {
        ::sub_140244880(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    ::sub_1401b4f30(self + 0xbf00);
    DestroyFunction(self + 0xbee0);
    ::sub_1401b4f30(self + 0xbbe8);
    DestroyFunction(self + 0xbbc8);
    DestroyFunction(self + 0xbba8);
    for (u8* n = F(u8*, self, 0xbb88); n != nullptr;) {
        ::sub_140244880(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    for (u8* n = F(u8*, self, 0xbb58); n != nullptr;) {
        ::sub_140244be0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0xbb28);
    ::sub_140191460(self + 0xba28);
    DestroyFunction(self + 0xba00);
    for (u8* n = F(u8*, self, 0xb9e0); n != nullptr;) {
        ::sub_1402420a0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0xb9b0);
    for (u8* n = F(u8*, self, 0xb990); n != nullptr;) {
        ::sub_1402446d0(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    ::sub_14002e8e0(self + 0xb820);
    ::sub_1401b4f30(self + 0xb528);
    ::sub_1401b4f30(self + 0xb230);
    DestroyFunction(self + 0xb210);
    ::sub_1401b4e20(self + 0xb0e8);
    DestroyFunction(self + 0xb0c8);
    DestroyFunction(self + 0xb0a8);
    ::sub_1401b63b0(self + 0x6ed0);
    DestroyFunction(self + 0x6eb0);
    DestroyFunction(self + 0x6e90);
    DestroyFunction(self + 0x6e70);
    DestroyFunction(self + 0x6e50);
    for (u8* n = F(u8*, self, 0x6e30); n != nullptr;) {
        ::sub_140244880(F(u8*, n, 0x18));
        u8* d = n;
        n = F(u8*, n, 0x10);
        ::sub_140af1ff0(d, 0x30);
    }
    DestroyFunction(self + 0x6e00);
    ::sub_1401b4f30(self + 0x6b08);
    ::sub_1401b6010(self + 0x47b8);
    DestroyFunction(self + 0x4798);
    DestroyFunction(self + 0x4778);
    DestroyFunction(self + 0x4758);
    DestroyFunction(self + 0x4738);
    DestroyFunction(self + 0x4718);
    ::sub_140244d90(F(u8*, self, 0x46f0));
    ::sub_1401b6a30(self + 0x44d0);
    ::sub_1401b63b0(self + 0x2f8);
    return ::sub_1401b4f30(self + 0x0);
}

}  // namespace gt::world

GB_HOOK(0x1401b01b0, gt::world::sub_1401b01b0)
GB_HOOK(0x1401b03c0, gt::world::sub_1401b03c0)
GB_HOOK(0x1401b0400, gt::world::sub_1401b0400)
GB_HOOK(0x1401b15e0, gt::world::sub_1401b15e0)
GB_HOOK(0x1401b1640, gt::world::sub_1401b1640)
GB_HOOK(0x1401b16c0, gt::world::sub_1401b16c0)
GB_HOOK(0x1401b18d0, gt::world::sub_1401b18d0)
GB_HOOK(0x1401b1cf0, gt::world::sub_1401b1cf0)
GB_HOOK(0x1401b0230, gt::world::sub_1401b0230)
GB_HOOK(0x1401b19a0, gt::world::sub_1401b19a0)
GB_HOOK(0x1401b1a80, gt::world::sub_1401b1a80)
GB_HOOK(0x1401b1b70, gt::world::sub_1401b1b70)
GB_HOOK(0x1401b1f60, gt::world::sub_1401b1f60)
GB_HOOK(0x1401b1fd0, gt::world::sub_1401b1fd0)
GB_HOOK(0x1401b2150, gt::world::sub_1401b2150)
GB_HOOK(0x1401b4ba0, gt::world::sub_1401b4ba0)
GB_HOOK(0x1401b4e20, gt::world::sub_1401b4e20)
GB_HOOK(0x1401b4f30, gt::world::sub_1401b4f30)
GB_HOOK(0x1401b51f0, gt::world::sub_1401b51f0)
GB_HOOK(0x1401b5420, gt::world::sub_1401b5420)
GB_HOOK(0x1401b5610, gt::world::sub_1401b5610)
GB_HOOK(0x1401b5830, gt::world::sub_1401b5830)
GB_HOOK(0x1401b5a50, gt::world::sub_1401b5a50)
GB_HOOK(0x1401b5be0, gt::world::sub_1401b5be0)
GB_HOOK(0x1401b6010, gt::world::sub_1401b6010)
GB_HOOK(0x1401b63b0, gt::world::sub_1401b63b0)
GB_HOOK(0x1401b6a30, gt::world::sub_1401b6a30)
GB_HOOK(0x1401b6c20, gt::world::sub_1401b6c20)
