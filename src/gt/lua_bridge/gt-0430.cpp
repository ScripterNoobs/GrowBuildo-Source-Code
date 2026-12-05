// Batch gt-0430 (index 429): gt-app functions in 0x1406f2900..0x1406f40b5
// (client Lua scripting, gt::ClientLuaSession / ClientLuaSession::Implementation).
//
// std::function managers / invokers of the hook lambdas installed by
// ClientLuaSession::Implementation::Hooks() and ::MakeHost(), and of the
// UpdateRemote(...) lambda that receives std::vector<gt::lua::PackageSource>
// (names from the typeinfo objects the managers return).
//
// Translated from text/chunks/1406e8100.asm (Hex-Rays used as a hint only).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_429_types.hpp"

using gt::lua_bridge::kPackageSourceStride429;
using gt::lua_bridge::Vec429;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                            // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                    // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // std::string::_M_create
void sub_140acf650(void* str);                                      // std::string::_M_dispose
[[noreturn]] void sub_140b71110();   // __throw_logic_error("basic_string: construction from null is not valid")
[[noreturn]] void sub_140b99cb0();   // std::__throw_bad_function_call()
// original code
void sub_1406f0da0(void* impl);                                     // rebuilds the Lua host/package runtime
std::uint32_t sub_140712cc0(void* runtime, Vec429* sources, std::uint64_t value, std::int32_t flag);
void sub_1406303a0(Vec429* v);                                      // ~vector<PackageSource>
std::uint64_t sub_1406dceb0(void* self, void* arg, std::uint64_t value);
std::uint64_t sub_1406e4a00(void* self, void* a, void* b, void* c);
void sub_1406deb30(void* ret, std::uint64_t a, void* b, std::uint64_t c, std::uint64_t d);
std::uint64_t sub_1406e71c0(void* self, void* a, std::uint64_t b);
std::uint64_t sub_1406e8100(void* self, void* a);
void sub_1406ef510(void* self, void* a, void* b);
void sub_1406324a0(void* dst, const void* src);                     // std::function copy-construct
void sub_140632440(void* f);                                        // std::function destructor
void sub_1406ddd80(void* p);                                        // lambda (0x4e8) destructor
void sub_1406de210(void* p);                                        // lambda (0x4e0) destructor
void sub_1406de6a0(void* p);                                        // lambda (0x4e0) destructor
}

namespace gt::lua_bridge {

namespace {

struct Pair16 {
    std::uint64_t lo;
    std::uint64_t hi;
};

// libstdc++ std::string (pointer, length, local buffer)
struct Str429 {
    char* p;
    std::uint64_t len;
    char buf[16];
};

// std::function manager of a lambda stored locally (pointer-sized capture):
// 0 get type_info, 1 get functor pointer (= &source), 2 clone (copy pointer),
// 3 destroy (nothing).
inline std::uint64_t LocalManager(void** dest, void** source, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = source;
        return 0;
    }
    if (op == 2) *dest = *source;
    return 0;
}

inline void StrDispose(std::uint8_t* base, std::uint64_t off) {
    char* p = GB_FIELD(char*, base, off);
    if (p != reinterpret_cast<char*>(base + off + 0x10))
        sub_140af1ff0(p, GB_FIELD(std::uint64_t, base, off + 0x10) + 1);
}

inline void VecFree(std::uint8_t* base, std::uint64_t off) {
    std::uint8_t* p = GB_FIELD(std::uint8_t*, base, off);
    if (p != nullptr)
        sub_140af1ff0(p, static_cast<std::uint64_t>(GB_FIELD(std::uint8_t*, base, off + 0x10) - p));
}

// Inline ~PackageSource (stride 0x158) as emitted at 0x1406f2c10.
inline void DestroyPackageSource(std::uint8_t* e) {
    {
        std::uint8_t* end = GB_FIELD(std::uint8_t*, e, 0x148);
        for (std::uint8_t* c = GB_FIELD(std::uint8_t*, e, 0x140); end != c; c += 0x58) {
            VecFree(c, 0x40);
            StrDispose(c, 0x20);
            StrDispose(c, 0x00);
        }
        VecFree(e, 0x140);
    }
    {
        std::uint8_t* end = GB_FIELD(std::uint8_t*, e, 0x130);
        for (std::uint8_t* c = GB_FIELD(std::uint8_t*, e, 0x128); end != c; c += 0x60) {
            StrDispose(c, 0x40);
            StrDispose(c, 0x20);
            StrDispose(c, 0x00);
        }
        VecFree(e, 0x128);
    }
    StrDispose(e, 0x108);
    StrDispose(e, 0xe8);
    {
        std::uint8_t* end = GB_FIELD(std::uint8_t*, e, 0xd8);
        for (std::uint8_t* c = GB_FIELD(std::uint8_t*, e, 0xd0); end != c; c += 0x40) {
            StrDispose(c, 0x20);
            StrDispose(c, 0x00);
        }
        VecFree(e, 0xd0);
    }
    {
        std::uint8_t* end = GB_FIELD(std::uint8_t*, e, 0xc0);
        for (std::uint8_t* c = GB_FIELD(std::uint8_t*, e, 0xb8); end != c; c += 0x40) {
            StrDispose(c, 0x20);
            StrDispose(c, 0x00);
        }
        VecFree(e, 0xb8);
    }
    StrDispose(e, 0x98);
    {
        std::uint8_t* end = GB_FIELD(std::uint8_t*, e, 0x88);
        for (std::uint8_t* c = GB_FIELD(std::uint8_t*, e, 0x80); end != c; c += 0x40) {
            StrDispose(c, 0x20);
            StrDispose(c, 0x00);
        }
        VecFree(e, 0x80);
    }
    {
        std::uint8_t* end = GB_FIELD(std::uint8_t*, e, 0x70);
        for (std::uint8_t* c = GB_FIELD(std::uint8_t*, e, 0x68); end != c; c += 0x20) StrDispose(c, 0x00);
        VecFree(e, 0x68);
    }
    StrDispose(e, 0x48);
    StrDispose(e, 0x20);
    StrDispose(e, 0x00);
}

// Landing pad: destroy the vector<PackageSource> with the original destructor.
struct VecGuard {
    Vec429* v;
    bool armed;
    ~VecGuard() {
        if (armed) sub_1406303a0(v);
    }
};

struct StrGuard {
    Str429* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Landing pad of the heap clone: destroy the copied std::function members
// (reverse order) and free the 'size'-byte lambda object.
struct CloneGuard {
    std::uint8_t* obj;
    std::uint64_t first;
    std::uint64_t size;
    int count;
    bool armed;
    ~CloneGuard() {
        if (!armed) return;
        for (int i = count - 1; i >= 0; --i) sub_140632440(obj + first + static_cast<std::uint64_t>(i) * 0x60);
        sub_140af1ff0(obj, size);
    }
};

// Heap-stored lambda with 13 std::function captures (0x60 bytes each, from
// 'first'), possibly preceded by an 8-byte capture.
inline std::uint64_t HeapManager13(void** dest, void** source, std::int32_t op, void* ti,
                                   std::uint64_t size, std::uint64_t first, void (*dtor)(void*)) {
    if (op == 0) {
        *dest = ti;
    } else if (op == 1) {
        *dest = *source;
    } else if (op == 2) {
        std::uint8_t* src = static_cast<std::uint8_t*>(*source);
        std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(size));
        if (first != 0) GB_FIELD(std::uint64_t, p, 0) = GB_FIELD(std::uint64_t, src, 0);
        CloneGuard g{p, first, size, 0, true};
        for (int i = 0; i < 13; ++i) {
            std::uint64_t off = first + static_cast<std::uint64_t>(i) * 0x60;
            sub_1406324a0(p + off, src + off);
            g.count = i + 1;
        }
        g.armed = false;
        *dest = p;
    } else if (op == 3) {
        void* p = *dest;
        if (p != nullptr) {
            dtor(p);
            sub_140af1ff0(p, size);
        }
    }
    return 0;
}

inline bool FnEmpty(std::uint8_t* obj, std::uint64_t off) {
    return GB_FIELD(void*, obj, off + 0x10) == nullptr;
}

inline void FnCall1(std::uint8_t* obj, std::uint64_t off, std::uint64_t v) {
    std::uint64_t arg = v;
    reinterpret_cast<void (*)(void*, std::uint64_t*)>(GB_FIELD(void*, obj, off + 0x18))(obj + off, &arg);
}

inline void FnCall0(std::uint8_t* obj, std::uint64_t off) {
    reinterpret_cast<void (*)(void*)>(GB_FIELD(void*, obj, off + 0x18))(obj + off);
}

}  // namespace

// ---- 0x1406f2900 .. 0x1406f2a80: managers of locally stored lambdas -------
std::uint64_t Manager_MakeHost_1406f2900(void** dest, void** source, std::int32_t op) {
    return LocalManager(dest, source, op, GB_GP(unsigned char, 0x140c9e5e8));
}
std::uint64_t Manager_1406f2940(void** dest, void** source, std::int32_t op) {
    return LocalManager(dest, source, op, GB_GP(unsigned char, 0x140c9e5d8));
}
std::uint64_t Manager_1406f2980(void** dest, void** source, std::int32_t op) {
    return LocalManager(dest, source, op, GB_G(void*, 0x140d078c0));
}
std::uint64_t Manager_1406f29c0(void** dest, void** source, std::int32_t op) {
    return LocalManager(dest, source, op, GB_G(void*, 0x140d07890));
}
std::uint64_t Manager_1406f2a00(void** dest, void** source, std::int32_t op) {
    return LocalManager(dest, source, op, GB_G(void*, 0x140d078d0));
}
std::uint64_t Manager_1406f2a40(void** dest, void** source, std::int32_t op) {
    return LocalManager(dest, source, op, GB_G(void*, 0x140d078b0));
}
std::uint64_t Manager_1406f2a80(void** dest, void** source, std::int32_t op) {
    return LocalManager(dest, source, op, GB_G(void*, 0x140d078a0));
}

// ---- 0x1406f2ae0 .. 0x1406f2b10: operator delete(p, 0x18) ----------------
void Delete18_1406f2ae0(void* p) { sub_140af1ff0(p, 0x18); }
void Delete18_1406f2af0(void* p) { sub_140af1ff0(p, 0x18); }
void Delete18_1406f2b00(void* p) { sub_140af1ff0(p, 0x18); }
void Delete18_1406f2b10(void* p) { sub_140af1ff0(p, 0x18); }

// ---- 0x1406f2b20: invoker of the ClientLuaSession::UpdateRemote lambda ----
// (std::vector<gt::lua::PackageSource>&& sources, unsigned long long&& value)
std::uint32_t UpdateRemoteInvoke_1406f2b20(void** functor, Vec429* sources, std::uint64_t* value) {
    Vec429 moved;
    moved.begin = sources->begin;
    moved.end = sources->end;
    moved.cap = sources->cap;
    std::uint64_t v = *value;
    sources->cap = nullptr;
    sources->begin = nullptr;
    sources->end = nullptr;
    VecGuard g30{&moved, true};

    sub_1406f0da0(*functor);

    Vec429 empty50{nullptr, nullptr, nullptr};
    std::uint8_t* impl = static_cast<std::uint8_t*>(*functor);
    Vec429 taken;
    std::uint8_t* cap = GB_FIELD(std::uint8_t*, impl, 0x240);
    taken.begin = GB_FIELD(std::uint8_t*, impl, 0x230);
    taken.end = GB_FIELD(std::uint8_t*, impl, 0x238);
    GB_FIELD(std::uint8_t*, impl, 0x240) = nullptr;
    void* runtime = GB_FIELD(void*, impl, 0xc8);
    GB_FIELD(std::uint8_t*, impl, 0x230) = nullptr;
    GB_FIELD(std::uint8_t*, impl, 0x238) = nullptr;
    taken.cap = cap;
    VecGuard g50{&empty50, true};
    VecGuard g70{&taken, true};

    std::uint32_t r = sub_140712cc0(runtime, &taken, v, 1);

    g70.armed = false;
    g50.armed = false;
    g30.armed = false;

    {
        std::uint8_t* b = taken.begin;
        std::uint8_t* e = taken.end;
        std::uint8_t* c = taken.cap;
        for (std::uint8_t* p = b; p != e; p += kPackageSourceStride429) DestroyPackageSource(p);
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(c - b));
    }

    if (static_cast<std::uint8_t>(r) != 0)
        r = static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, *functor, 0x22d)) ^ 1u;

    for (std::uint8_t* p = moved.begin; p != moved.end; p += kPackageSourceStride429) DestroyPackageSource(p);
    if (moved.begin != nullptr)
        sub_140af1ff0(moved.begin, static_cast<std::uint64_t>(moved.cap - moved.begin));
    return r;
}

// ---- 0x1406f33e0: MakeHost lambda(string_view, string_view, string_view) --
std::uint64_t MakeHostInvoke_1406f33e0(void** functor, const Pair16* a, const Pair16* b, const Pair16* c) {
    void* impl = *functor;
    Pair16 x = *a;
    Pair16 y = *b;
    Pair16 z = *c;
    return sub_1406e4a00(impl, &x, &y, &z);
}

// ---- 0x1406f3420 ---------------------------------------------------------
std::uint64_t Invoke_1406f3420(void** functor, std::uint64_t value) {
    std::uint8_t* cap = static_cast<std::uint8_t*>(*functor);
    return sub_1406dceb0(GB_FIELD(void*, cap, 0), cap + 8, value);
}

// ---- 0x1406f3440: lambda(std::string_view, value) -> std::string copy ----
std::uint64_t Invoke_1406f3440(void** functor, const std::uint64_t* sv, std::uint64_t value) {
    const char* src = reinterpret_cast<const char*>(sv[1]);
    void* self = *functor;
    std::uint64_t len = sv[0];
    Str429 s;
    s.p = s.buf;
    if (src == nullptr && len != 0) sub_140b71110();
    std::uint64_t cap = len;
    char* dst;
    if (len > 0xf) {
        char* np = sub_140ad2550(&s, &cap, 0);
        s.p = np;
        GB_FIELD(std::uint64_t, s.buf, 0) = cap;
        std::memcpy(np, src, len);
        len = cap;
        dst = s.p;
    } else if (len == 1) {
        s.buf[0] = *src;
        dst = s.buf;
    } else if (len == 0) {
        dst = s.buf;
    } else {
        std::memcpy(s.buf, src, len);
        len = cap;
        dst = s.p;
    }
    dst[len] = 0;
    s.len = len;
    std::uint64_t r;
    {
        StrGuard g{&s, true};
        r = sub_1406dceb0(self, &s, value);
        g.armed = false;
    }
    if (s.p != s.buf) sub_140af1ff0(s.p, GB_FIELD(std::uint64_t, s.buf, 0) + 1);
    return r;
}

// ---- 0x1406f3550 ---------------------------------------------------------
void* Invoke_1406f3550(void* ret, std::uint64_t* a2, const Pair16* a3, std::uint64_t* a4, std::uint64_t a5) {
    std::uint64_t x = *a2;
    Pair16 t = *a3;
    sub_1406deb30(ret, x, &t, *a4, a5);
    return ret;
}

// ---- 0x1406f3590: manager of Hooks()::lambda#1::lambda(string_view,ull,Value const&)
std::uint64_t Manager_1406f3590(void** dest, void** source, std::int32_t op) {
    return HeapManager13(dest, source, op, GB_GP(unsigned char, 0x140c9e5b8), 0x4e8, 8, sub_1406ddd80);
}

// ---- 0x1406f3810: invoker of Hooks()::lambda#1::lambda(unsigned long long)
void Invoke_1406f3810(void** functor, const std::uint64_t* arg) {
    std::uint64_t v = *arg;
    std::uint8_t* o = static_cast<std::uint8_t*>(*functor);
    if (FnEmpty(o, 0x2c0)) sub_140b99cb0();
    FnCall1(o, 0x2c0, v);
    if (!FnEmpty(o, 0x20)) FnCall1(o, 0x20, v);
    static constexpr std::uint64_t kReq[] = {0x80, 0xe0, 0x140, 0x1a0, 0x4a0, 0x380, 0x320, 0x3e0, 0x200};
    for (std::uint64_t off : kReq) {
        if (FnEmpty(o, off)) sub_140b99cb0();
        FnCall1(o, off, v);
    }
    if (!FnEmpty(o, 0x260)) FnCall1(o, 0x260, v);
    if (FnEmpty(o, 0x440)) sub_140b99cb0();
    FnCall1(o, 0x440, v);
}

// ---- 0x1406f3a00: invoker of Hooks()::lambda#1::lambda(void) -------------
void Invoke_1406f3a00(void** functor) {
    std::uint8_t* o = static_cast<std::uint8_t*>(*functor);
    if (FnEmpty(o, 0x2e0)) sub_140b99cb0();
    FnCall0(o, 0x2e0);
    if (!FnEmpty(o, 0x40)) FnCall0(o, 0x40);
    static constexpr std::uint64_t kReq[] = {0xa0, 0x100, 0x160, 0x1c0, 0x4c0, 0x3a0, 0x340, 0x400, 0x220};
    for (std::uint64_t off : kReq) {
        if (FnEmpty(o, off)) sub_140b99cb0();
        FnCall0(o, off);
    }
    if (!FnEmpty(o, 0x280)) FnCall0(o, 0x280);
    if (FnEmpty(o, 0x460)) sub_140b99cb0();
    FnCall0(o, 0x460);
}

// ---- 0x1406f3b60: manager of Hooks()::lambda#1::lambda(unsigned long long)
std::uint64_t Manager_1406f3b60(void** dest, void** source, std::int32_t op) {
    return HeapManager13(dest, source, op, GB_GP(unsigned char, 0x140c9e5a8), 0x4e0, 0, sub_1406de210);
}

// ---- 0x1406f3dd0: manager of Hooks()::lambda#1::lambda(void) -------------
std::uint64_t Manager_1406f3dd0(void** dest, void** source, std::int32_t op) {
    return HeapManager13(dest, source, op, GB_GP(unsigned char, 0x140c9e598), 0x4e0, 0, sub_1406de6a0);
}

// ---- 0x1406f4050 / 0x1406f4070 / 0x1406f4090 -----------------------------
std::uint64_t Invoke_1406f4050(void* a1, const Pair16* a2, const std::uint64_t* a3) {
    Pair16 t = *a2;
    return sub_1406e71c0(a1, &t, *a3);
}

std::uint64_t Invoke_1406f4070(void* a1, const Pair16* a2) {
    Pair16 t = *a2;
    return sub_1406e8100(a1, &t);
}

void* Invoke_1406f4090(void* a1, void* a2, const Pair16* a3) {
    Pair16 t = *a3;
    sub_1406ef510(a1, a2, &t);
    return a1;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x1406f2900, gt::lua_bridge::Manager_MakeHost_1406f2900)
GB_HOOK(0x1406f2940, gt::lua_bridge::Manager_1406f2940)
GB_HOOK(0x1406f2980, gt::lua_bridge::Manager_1406f2980)
GB_HOOK(0x1406f29c0, gt::lua_bridge::Manager_1406f29c0)
GB_HOOK(0x1406f2a00, gt::lua_bridge::Manager_1406f2a00)
GB_HOOK(0x1406f2a40, gt::lua_bridge::Manager_1406f2a40)
GB_HOOK(0x1406f2a80, gt::lua_bridge::Manager_1406f2a80)
GB_HOOK(0x1406f2ae0, gt::lua_bridge::Delete18_1406f2ae0)
GB_HOOK(0x1406f2af0, gt::lua_bridge::Delete18_1406f2af0)
GB_HOOK(0x1406f2b00, gt::lua_bridge::Delete18_1406f2b00)
GB_HOOK(0x1406f2b10, gt::lua_bridge::Delete18_1406f2b10)
GB_HOOK(0x1406f2b20, gt::lua_bridge::UpdateRemoteInvoke_1406f2b20)
GB_HOOK(0x1406f33e0, gt::lua_bridge::MakeHostInvoke_1406f33e0)
GB_HOOK(0x1406f3420, gt::lua_bridge::Invoke_1406f3420)
GB_HOOK(0x1406f3440, gt::lua_bridge::Invoke_1406f3440)
GB_HOOK(0x1406f3550, gt::lua_bridge::Invoke_1406f3550)
GB_HOOK(0x1406f3590, gt::lua_bridge::Manager_1406f3590)
GB_HOOK(0x1406f3810, gt::lua_bridge::Invoke_1406f3810)
GB_HOOK(0x1406f3a00, gt::lua_bridge::Invoke_1406f3a00)
GB_HOOK(0x1406f3b60, gt::lua_bridge::Manager_1406f3b60)
GB_HOOK(0x1406f3dd0, gt::lua_bridge::Manager_1406f3dd0)
GB_HOOK(0x1406f4050, gt::lua_bridge::Invoke_1406f4050)
GB_HOOK(0x1406f4070, gt::lua_bridge::Invoke_1406f4070)
GB_HOOK(0x1406f4090, gt::lua_bridge::Invoke_1406f4090)
