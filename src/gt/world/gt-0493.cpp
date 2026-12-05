// Batch gt-0493 (index 492): gt-app functions at 0x140832740..0x14083caf5
// (menus / HUD, adventure / minigames, world / tiles / rendering, dialogs,
// items.dat, audio).  Translated from rebuild-asm/text/chunks/140832740.asm and
// the ida-full Hex-Rays output.
//
// Many functions here call std::function members of a context object
// (libstdc++ layout: 16 bytes storage, +0x10 _M_manager, +0x18 _M_invoker).
// This pre-conversion pass translates the small and medium bodies; the large
// bodies are listed as skipped in work/manifest/batch_492.json.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a80(const char* what);                    // std::__throw_out_of_range
[[noreturn]] void sub_140b999e0(const char* what);                    // std::__throw_invalid_argument
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* exc, const char* what);                      // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* exc);                                        // std::logic_error::~logic_error
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void sub_140acf650(void* str);                                        // std::__cxx11::string::~basic_string
void sub_1400883a0(void* str, const char* data, std::uint64_t len);   // string construct from (data, len)
void* sub_140832f40(void* result, void* str, std::uint32_t a3, void* ctx);
long strtol(const char* s, char** end, int base);                     // import thunk 0x1409e1660
void sub_1403eb9e0(void* tree, void* node);                           // _Rb_tree::_M_erase
}

namespace gt::world {

namespace {

template <typename T>
inline T& F(void* base, std::size_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

inline char* At(void* base, std::size_t off) { return static_cast<char*>(base) + off; }

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// throw std::logic_error(msg); typeinfo pointer read from 0x140d06a10
[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa5ba0(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// _errno() through the original IAT slot
using ErrnoFn = int* (*)();
inline int* Errno() { return GB_G(ErrnoFn, 0x140df49b8)(); }

// libstdc++ __stoa _Save_errno: restore the saved errno if it is still 0
struct SaveErrno {
    int saved;
    ~SaveErrno() {
        if (*Errno() == 0) *Errno() = saved;
    }
};

// GCC __cxx11 std::string layout
struct Str {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(offsetof(Str, cap) == 0x10);

struct StrGuard {
    Str* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct NewGuard {
    void* p;
    std::uint64_t size;
    bool armed;
    ~NewGuard() {
        if (armed) sub_140af1ff0(p, size);
    }
};

}  // namespace

// 0x140832b00: std::function call fn(&a3, owner + 0x15c0)
std::uint64_t sub_140832b00(void* fn, void* owner, std::int32_t a3) {
    using Inv = std::uint64_t(void*, std::int32_t*, void*);
    std::int32_t v = a3;
    void* arg = At(owner, 0x15c0);
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    return F<Inv*>(fn, 0x18)(fn, &v, arg);
}

// 0x140832ed0: result = fn(a2, a3); throws if the result is null
void* sub_140832ed0(void* fn, void* a2, void* a3) {
    using Inv = void*(void*, void*, void*);
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    void* r = F<Inv*>(fn, 0x18)(fn, a2, a3);
    if (r == nullptr) ThrowLogicError(GB_GP(const char, 0x140cbf548));  // "silkworm label extra invalidated"
    return r;
}

// 0x140833b40: ctx.fn@0x128(self, &key) if set, otherwise a lookup in the
// std::map<int, uint64> at self+0x78 (0 when missing)
std::uint64_t sub_140833b40(void* self, std::int32_t key, void* ctx) {
    using Inv = std::uint64_t(void*, void*, std::int32_t*);
    if (F<void*>(ctx, 0x138) != nullptr) {
        std::int32_t v = key;
        return F<Inv*>(ctx, 0x140)(At(ctx, 0x128), self, &v);
    }
    char* node = F<char*>(self, 0x80);
    if (node == nullptr) return 0;
    char* header = At(self, 0x78);
    char* best = header;
    while (node != nullptr) {
        char* left = F<char*>(node, 0x10);
        char* right = F<char*>(node, 0x18);
        if (key > F<std::int32_t>(node, 0x20)) {
            node = right;
        } else {
            best = node;
            node = left;
        }
    }
    if (header == best) return 0;
    if (key < F<std::int32_t>(best, 0x20)) return 0;
    return F<std::uint64_t>(best, 0x28);
}

// 0x140834000: owner.fn@0x208(a2, &0)
std::uint64_t sub_140834000(void* owner, void* a2) {
    using Inv = std::uint64_t(void*, void*, std::int32_t*);
    if (F<void*>(owner, 0x218) == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cbf618));  // "battle client owner unavailable"
    std::int32_t v = 0;
    return F<Inv*>(owner, 0x220)(At(owner, 0x208), a2, &v);
}

// 0x140834080: returns fn after checking that it is set
void* sub_140834080(void* fn) {
    if (F<void*>(fn, 0x10) == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cbf618));  // "battle client owner unavailable"
    return fn;
}

// 0x1408340e0: owner.fn@0x228(&cx, &cy, a3) with the centre of the rect at
// rect+0x78 (x, y, w, h)
std::uint64_t sub_1408340e0(void* owner, const float* rect, void* a3) {
    using Inv = std::uint64_t(void*, float*, float*, void*);
    if (F<void*>(owner, 0x238) == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cbf618));  // "battle client owner unavailable"
    float k = GB_G(const float, 0x140cc040c);
    float cy = rect[0x84 / 4] * k + rect[0x7c / 4];
    float cx = k * rect[0x80 / 4] + rect[0x78 / 4];
    return F<Inv*>(owner, 0x240)(At(owner, 0x228), &cx, &cy, a3);
}

// 0x140834a00: fn(*base, &off) if set, otherwise *(uint32*)(*base + off)
std::uint64_t sub_140834a00(void* fn, char** base, std::uint32_t off) {
    using Inv = std::uint64_t(void*, char*, std::uint32_t*);
    char* b = *base;
    if (F<void*>(fn, 0x10) == nullptr) return *reinterpret_cast<std::uint32_t*>(b + off);
    std::uint32_t v = off;
    return F<Inv*>(fn, 0x18)(fn, b, &v);
}

// 0x140835090: std::stol(str) (libstdc++ __stoa, base 10), returns the low 32 bits
std::int32_t sub_140835090(const char* str) {
    const char* name = GB_GP(const char, 0x140cbf6ec);  // "stol"
    int saved = *Errno();
    char* end;
    *Errno() = 0;
    std::int32_t v = static_cast<std::int32_t>(strtol(str, &end, 10));
    if (str == end) sub_140b999e0(name);
    if (*Errno() == 34) {
        SaveErrno guard{saved};
        sub_140b99a80(name);
    }
    if (*Errno() == 0) *Errno() = saved;
    return v;
}

// 0x140835130: if ctx.fn@0x80() is non-zero, result = sub_140832f40(copy of
// text, a3, ctx); otherwise result = copy of text
Str* sub_140835130(Str* result, const Str* text, std::uint32_t a3, void* ctx) {
    using Inv = std::int32_t(void*);
    if (F<void*>(ctx, 0x90) == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cbf6f8));  // "swear filter App setting owner unavailable"
    std::int32_t on = F<Inv*>(ctx, 0x98)(At(ctx, 0x80));
    std::uint64_t len = text->len;
    if (on != 0) {
        Str tmp;
        tmp.ptr = tmp.buf;
        sub_1400883a0(&tmp, text->ptr, len);
        {
            StrGuard guard{&tmp, true};
            sub_140832f40(result, &tmp, a3, ctx);
            guard.armed = false;
        }
        if (tmp.ptr != tmp.buf) sub_140af1ff0(tmp.ptr, tmp.cap + 1);
        return result;
    }
    result->ptr = result->buf;
    sub_1400883a0(result, text->ptr, len);
    return result;
}

// 0x140838c00: std::function invoker: (*pmf)(out, a3, *a4); returns out
void* sub_140838c00(void* out, void (**fp)(void*, void*, std::uint32_t), void* a3, const std::uint32_t* a4) {
    (*fp)(out, a3, *a4);
    return out;
}

// 0x140838c20: std::function _M_manager for a locally stored functor
std::uint64_t sub_140838c20(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140cc1430);  // typeinfo of the functor
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// 0x140838c60: *out = new 0xd8-byte "Background_Party" object
void** sub_140838c60(void** out, void* owner) {
    using GetId = std::uint32_t(void*, const char*, std::int32_t);
    using SetId = void(void*, std::uint32_t);
    char* obj = static_cast<char*>(sub_140af2030(0xd8));
    {
        NewGuard guard{obj, 0xd8, true};
        F<void*>(obj, 0x8) = owner;
        F<void*>(obj, 0x0) = GB_G(char*, 0x140d08280) + 0x10;
        std::uint32_t id = GB_VCALL(GetId, owner, 0x10)(owner, GB_GP(const char, 0x140cc0560), 0xf4);
        void* o8 = F<void*>(obj, 0x8);
        F<std::uint32_t>(obj, 0x10) = id;
        F<std::uint8_t>(obj, 0x14) = 0;
        F<std::uint64_t>(obj, 0x18) = GB_G(const std::uint64_t, 0x140cc16d0);
        F<std::uint64_t>(obj, 0x20) = GB_G(const std::uint64_t, 0x140cc16d8);
        F<std::uint32_t>(obj, 0x38) = 0;
        F<void*>(obj, 0x0) = GB_G(char*, 0x140d08010) + 0x10;
        F<std::uint32_t>(obj, 0x28) = GB_G(const std::uint32_t, 0x140cc16e0);
        F<std::uint32_t>(obj, 0x2c) = 0;
        F<std::uint64_t>(obj, 0x30) = 0;
        GB_VCALL(SetId, o8, 0x20)(o8, id);
        guard.armed = false;
    }
    F<std::uint32_t>(obj, 0x3c) = 6;
    F<void*>(obj, 0x0) = GB_GP(void, 0x140cc1640);
    F<std::uint64_t>(obj, 0x40) = 0;
    F<std::uint64_t>(obj, 0x68) = 0;
    F<std::uint32_t>(obj, 0x70) = 0;
    F<std::uint8_t>(obj, 0x74) = 0;
    F<std::uint64_t>(obj, 0x78) = 0;
    F<std::uint64_t>(obj, 0x90) = 0;
    F<std::uint32_t>(obj, 0x18) = 0x3f800000;
    *out = obj;
    for (std::size_t o = 0x48; o < 0x68; o += 8) F<std::uint64_t>(obj, o) = 0;
    for (std::size_t o = 0x80; o < 0x90; o += 8) F<std::uint64_t>(obj, o) = 0;
    for (std::size_t o = 0x98; o < 0xd8; o += 8) F<std::uint64_t>(obj, o) = 0;
    return out;
}

// 0x140838d80: deleting destructor of a 0x70-byte object holding a
// std::function (+0x8), a vector<string> (+0x28) and a map (+0x40) whose
// values hold a string (+0x20) and a vector (+0x40)
void sub_140838d80(void* self) {
    using Mgr = void(void*, void*, std::int32_t);
    char* node = F<char*>(self, 0x50);
    F<void*>(self, 0x0) = GB_G(char*, 0x140d081d0) + 0x10;
    if (node != nullptr) {
        void* tree = At(self, 0x40);
        do {
            char* cur = node;
            sub_1403eb9e0(tree, F<void*>(node, 0x18));
            char* vb = F<char*>(cur, 0x40);
            node = F<char*>(node, 0x10);
            if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(F<char*>(cur, 0x50) - vb));
            char* sp = F<char*>(cur, 0x20);
            if (sp != At(cur, 0x30)) sub_140af1ff0(sp, F<std::uint64_t>(cur, 0x30) + 1);
            sub_140af1ff0(cur, 0x58);
        } while (node != nullptr);
    }
    char* end = F<char*>(self, 0x30);
    char* it = F<char*>(self, 0x28);
    if (end != it) {
        do {
            char* sp = F<char*>(it, 0x0);
            if (sp != it + 0x10) sub_140af1ff0(sp, F<std::uint64_t>(it, 0x10) + 1);
            it += 0x20;
        } while (end != it);
        it = F<char*>(self, 0x28);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(F<char*>(self, 0x38) - it));
    Mgr* mgr = F<Mgr*>(self, 0x18);
    if (mgr != nullptr) mgr(At(self, 0x8), At(self, 0x8), 3);
    sub_140af1ff0(self, 0x70);
}

}  // namespace gt::world

GB_HOOK(0x140832b00, gt::world::sub_140832b00)
GB_HOOK(0x140832ed0, gt::world::sub_140832ed0)
GB_HOOK(0x140833b40, gt::world::sub_140833b40)
GB_HOOK(0x140834000, gt::world::sub_140834000)
GB_HOOK(0x140834080, gt::world::sub_140834080)
GB_HOOK(0x1408340e0, gt::world::sub_1408340e0)
GB_HOOK(0x140834a00, gt::world::sub_140834a00)
GB_HOOK(0x140835090, gt::world::sub_140835090)
GB_HOOK(0x140835130, gt::world::sub_140835130)
GB_HOOK(0x140838c00, gt::world::sub_140838c00)
GB_HOOK(0x140838c20, gt::world::sub_140838c20)
GB_HOOK(0x140838c60, gt::world::sub_140838c60)
GB_HOOK(0x140838d80, gt::world::sub_140838d80)
