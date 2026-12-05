// Batch gt-0407 (work/batches.json index 406): gt-app functions at
// 0x140666370..0x14067079a around the client Lua HUD / presentation
// bindings (gt::lua::MakeClientLuaHUDBindings,
// gt::lua::MakeClientLuaPresentationBindings; names from the RTTI typeinfo
// of the lambdas whose std::function managers live here).
// Translated from rebuild-asm/text/chunks/140666370.asm; Hex-Rays
// (ida-full) only as a hint.
//
// Converted here:
//   0x140669330  std::function invoker, Presentation lambda(string_view,u64,Value const&) (heap closure)
//   0x140669370  HUD request map: field lookup by C string, throws "missing HUD request field"
//   0x1406694f0  HUD request map: contains(C string)
//   0x14066b590  std::function manager, Presentation lambda(string_view,u64,Value const&)  [shared_ptr]
//   0x14066b660  std::function manager, Presentation lambda(u64)                           [shared_ptr]
//   0x14066b730  std::function manager, Presentation lambda()                              [shared_ptr]
//   0x14066c010  std::function invoker, HUD lambda(string_view,u64,Value const&) (local closure)
//   0x14066c050  std::function manager, HUD lambda(string_view,u64,Value const&) [sp, sp, string]
//   0x14066c1e0  std::function manager, HUD lambda(u64)                          [sp, string]
//   0x14066c320  std::function manager, HUD lambda()                             [sp, string]
//   0x14066c460  throw if HUD model busy ("HUD model is not reentrant")
//   0x14066c4c0  ++UI revision at +0x2c0 ("UI revision exhausted")
//   0x14066c540  UI package identifier validator
//   0x14066d9e0  sprite/texture query through the asset core snapshot
//   0x14066e820  presentation binding state destructor (reentrancy guarded drain)
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_406_types.hpp"

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* ex);                                    // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor); // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                 // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                  // std::logic_error::~logic_error
void sub_140ac6080(void* self, const char* msg);                 // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                  // std::invalid_argument::~invalid_argument
void sub_140ac2970(void* self, const char* msg);                 // std exception ctor (typeinfo *0x140d06a90)
void sub_140ac2ad0(void* self);                                  // its destructor
[[noreturn]] void sub_140b99940(const char* msg);                // std::__throw_logic_error
void sub_1400057b0(void* ctrl);                                  // _Sp_counted_base::_M_release
void sub_140077ce0(void* ctrl);                                  // _Sp_counted_base::_M_release_last_use_cold
void sub_140acf650(void* str);                                   // string::_M_dispose
void sub_1400883a0(void* str, const char* src, std::uint64_t len);  // string::_M_construct
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
std::uint64_t sub_140a3ad40(const void* str, char c, std::uint64_t pos);    // string::find(char, pos)
void* sub_140aec890(void* node, void* header);                   // _Rb_tree_rebalance_for_erase
std::uint64_t sub_1409e1260(const char* s) __asm__("strlen");    // strlen (import thunk)
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");  // memcpy (import thunk)

// original code
void sub_140666370(void* result, std::uint64_t self, void* sv, std::uint64_t id, const void* value);
void sub_14066b800(void* result, std::uint64_t self, void* sv, std::uint64_t id, const void* value);
void* sub_140666100(void* map, const char* key, std::uint64_t len);
void sub_140648050(void* out, void* core);
std::uint64_t sub_140647f20(void* core, void* name, std::uint64_t id, std::uint32_t index, void* out);
std::uint64_t sub_140646770(void* core, void* name, std::uint64_t id, void* width, void* height);
void sub_14065f3b0(std::uint64_t obj, void* str);
void sub_140645fe0(void* core, void* str);
void sub_1406474b0(void* core, void* str, std::uint64_t key);
void sub_140665550(void* node);
}

namespace gt::lua_bridge {

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using b406::ClosureSp;
using b406::ClosureSpSpStr;
using b406::ClosureSpStr;
using b406::Pair16;
using b406::StrRep;

template <class T>
inline T& F(const void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowWith(void (*ctor)(void*, const char*), const char* msg, void* ti, void* dtor) {
    void* ex = sub_140af2120(0x10);
    ExFreeGuard g{ex};
    ctor(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, ti, dtor);
}

// shared_ptr copy: lock xadd +1 on use_count, ud2 when the old count was INT_MAX.
inline void AddRef(u64 ctrl) {
    if (ctrl != 0) {
        std::int32_t old = __atomic_fetch_add(reinterpret_cast<std::int32_t*>(ctrl + 8), 1, __ATOMIC_ACQ_REL);
        if (old == 0x7fffffff) __builtin_trap();
    }
}

// _Sp_counted_base::_M_release with the combined-count fast path (inlined form).
inline void ReleaseInline(char* ctrl) {
    if (ctrl == nullptr) return;
    if (F<u64>(ctrl, 8) == 0x100000001ull) {
        F<u64>(ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

// Inline std::string(const char*) of length n into s (buffer already = s->buf_10).
inline void BuildStr(StrRep* s, const char* src, u64 n, u64* cap) {
    char* d;
    if (n > 0xf) {
        d = static_cast<char*>(sub_140ad2550(s, cap, 0));
        s->ptr_00 = d;
        s->cap_10 = *cap;
    } else {
        d = s->buf_10;
    }
    sub_1409e1470(d, src, n);
    u64 len = *cap;
    s->ptr_00[len] = 0;
    s->len_08 = len;
}

// Common body of the [shared_ptr] managers (0x10-byte heap closure).
u64 ManagerSp(void** dest, void* const* src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        const ClosureSp* from = static_cast<const ClosureSp*>(*src);
        ClosureSp* c = static_cast<ClosureSp*>(sub_140af2030(0x10));
        c->sp_00 = from->sp_00;
        AddRef(c->sp_00.hi_08);
        *dest = c;
    } else if (op == 3) {
        ClosureSp* c = static_cast<ClosureSp*>(*dest);
        if (c != nullptr) {
            if (c->sp_00.hi_08 != 0) sub_1400057b0(reinterpret_cast<void*>(c->sp_00.hi_08));
            sub_140af1ff0(c, 0x10);
        }
    }
    return 0;
}

// Common body of the [shared_ptr, std::string] managers (0x30-byte heap closure).
struct SpStrCloneGuard {
    ClosureSpStr* c;
    ~SpStrCloneGuard() {
        if (c != nullptr) {
            if (c->sp_00.hi_08 != 0) sub_1400057b0(reinterpret_cast<void*>(c->sp_00.hi_08));
            sub_140af1ff0(c, 0x30);
        }
    }
};

u64 ManagerSpStr(void** dest, void* const* src, int op, const void* ti) {
    switch (op) {
    case 0:
        *dest = const_cast<void*>(ti);
        return 0;
    case 1:
        *dest = *src;
        return 0;
    case 2: {
        const ClosureSpStr* from = static_cast<const ClosureSpStr*>(*src);
        ClosureSpStr* c = static_cast<ClosureSpStr*>(sub_140af2030(0x30));
        c->sp_00 = from->sp_00;
        AddRef(c->sp_00.hi_08);
        u64 n = from->str_10.len_08;
        c->str_10.ptr_00 = c->str_10.buf_10;
        SpStrCloneGuard g{c};
        sub_1400883a0(&c->str_10, from->str_10.ptr_00, n);
        g.c = nullptr;
        *dest = c;
        return 0;
    }
    default:
        break;
    }
    if (op == 3) {
        ClosureSpStr* c = static_cast<ClosureSpStr*>(*dest);
        if (c != nullptr) {
            sub_140acf650(&c->str_10);
            if (c->sp_00.hi_08 != 0) sub_1400057b0(reinterpret_cast<void*>(c->sp_00.hi_08));
            sub_140af1ff0(c, 0x30);
        }
    }
    return 0;
}

struct SpSpStrCloneGuard {
    ClosureSpSpStr* c;
    ~SpSpStrCloneGuard() {
        if (c != nullptr) {
            if (c->sp_10.hi_08 != 0) sub_1400057b0(reinterpret_cast<void*>(c->sp_10.hi_08));
            if (c->sp_00.hi_08 != 0) sub_1400057b0(reinterpret_cast<void*>(c->sp_00.hi_08));
            sub_140af1ff0(c, 0x40);
        }
    }
};

}  // namespace

// ---------------------------------------------------------------------------
// 0x140669330: _M_invoke of MakeClientLuaPresentationBindings'
// lambda(std::string_view, unsigned long long, gt::lua::Value const&); the
// closure is heap-stored, its first field is passed to 0x140666370.
void* PresentationInvokeSvValue(void* result, u64** functor, const Pair16* sv, const u64* id,
                                const void* value) {
    u64 self = **functor;
    alignas(16) Pair16 copy = *sv;
    sub_140666370(result, self, &copy, *id, value);
    return result;
}

// 0x140669370: look up field `key` in the HUD request map (std::map<string, ...>
// at self, header at self+8); throws std::invalid_argument when absent.
// Returns the address of the mapped value (node + 0x40).
void* HudRequestField(char* self, const char* key) {
    StrRep tmp;
    tmp.ptr_00 = tmp.buf_10;
    u64 cap = sub_1409e1260(key);
    u64 n = cap;
    char* node;
    if (n > 0xf) {
        BuildStr(&tmp, key, n, &cap);
        char* p = tmp.ptr_00;
        node = static_cast<char*>(sub_140666100(self, p, cap));
        if (p != tmp.buf_10) sub_140af1ff0(p, tmp.cap_10 + 1);
    } else if (n == 1) {
        tmp.buf_10[1] = 0;
        tmp.buf_10[0] = key[0];
        tmp.len_08 = 1;
        node = static_cast<char*>(sub_140666100(self, tmp.buf_10, 1));
    } else if (n == 0) {
        tmp.buf_10[0] = 0;
        tmp.len_08 = 0;
        node = static_cast<char*>(sub_140666100(self, tmp.buf_10, 0));
    } else {
        BuildStr(&tmp, key, n, &cap);
        char* p = tmp.ptr_00;
        node = static_cast<char*>(sub_140666100(self, p, cap));
        if (p != tmp.buf_10) sub_140af1ff0(p, tmp.cap_10 + 1);
    }
    if (node == self + 8) {
        ThrowWith(&sub_140ac6080, GB_GP(const char, 0x140c9565d),  // "missing HUD request field"
                  GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
    }
    return node + 0x40;
}

// 0x1406694f0: true when the HUD request map contains `key`.  The result is
// formed with setnz bl / mov eax,ebx, i.e. the upper 24 bits of eax are the
// low bits of the key pointer.
u32 HudRequestHas(char* self, const char* key) {
    char* hdr = self + 8;
    StrRep tmp;
    tmp.ptr_00 = tmp.buf_10;
    if (key == nullptr)
        sub_140b99940(GB_GP(const char, 0x140c95678));  // "basic_string: construction from null is not valid"
    u32 hi = static_cast<u32>(reinterpret_cast<std::uintptr_t>(key)) & ~0xffu;
    u64 cap = sub_1409e1260(key);
    u64 n = cap;
    if (n <= 0xf && n == 1) {
        tmp.buf_10[1] = 0;
        tmp.len_08 = 1;
        tmp.buf_10[0] = key[0];
        return hi | (hdr != sub_140666100(self, tmp.buf_10, 1) ? 1u : 0u);
    }
    if (n == 0) {
        tmp.buf_10[0] = 0;
        tmp.len_08 = 0;
        return hi | (hdr != sub_140666100(self, tmp.buf_10, 0) ? 1u : 0u);
    }
    BuildStr(&tmp, key, n, &cap);
    char* p = tmp.ptr_00;
    u32 r = hi | (hdr != sub_140666100(self, p, cap) ? 1u : 0u);
    if (p != tmp.buf_10) sub_140af1ff0(p, tmp.cap_10 + 1);
    return r;
}

// 0x14066b590 / 0x14066b660 / 0x14066b730: _M_manager of the
// MakeClientLuaPresentationBindings lambdas (closure = one shared_ptr).
u64 PresentationManagerSvValue(void** dest, void* const* src, int op) {
    return ManagerSp(dest, src, op, GB_GP(const char, 0x140c96840));
}
u64 PresentationManagerU64(void** dest, void* const* src, int op) {
    return ManagerSp(dest, src, op, GB_GP(const char, 0x140c96830));
}
u64 PresentationManagerVoid(void** dest, void* const* src, int op) {
    return ManagerSp(dest, src, op, GB_GP(const char, 0x140c96820));
}

// 0x14066c010: _M_invoke of MakeClientLuaHUDBindings'
// lambda(std::string_view, unsigned long long, gt::lua::Value const&)
// (closure stored locally in _Any_data; first word passed on).
void* HudInvokeSvValue(void* result, const u64* functor, const Pair16* sv, const u64* id,
                       const void* value) {
    alignas(16) Pair16 copy = *sv;
    u64 self = *functor;
    sub_14066b800(result, self, &copy, *id, value);
    return result;
}

// 0x14066c050: _M_manager of MakeClientLuaHUDBindings'
// lambda(std::string_view, unsigned long long, gt::lua::Value const&)
// (closure = shared_ptr<ClientLuaUI>, shared_ptr<ClientLuaAssets>, std::string).
u64 HudManagerSvValue(void** dest, void* const* src, int op) {
    switch (op) {
    case 0:
        *dest = GB_GP(char, 0x140c967d8);
        return 0;
    case 1:
        *dest = *src;
        return 0;
    case 2: {
        const ClosureSpSpStr* from = static_cast<const ClosureSpSpStr*>(*src);
        ClosureSpSpStr* c = static_cast<ClosureSpSpStr*>(sub_140af2030(0x40));
        c->sp_00 = from->sp_00;
        AddRef(c->sp_00.hi_08);
        c->sp_10 = from->sp_10;
        AddRef(c->sp_10.hi_08);
        u64 n = from->str_20.len_08;
        c->str_20.ptr_00 = c->str_20.buf_10;
        SpSpStrCloneGuard g{c};
        sub_1400883a0(&c->str_20, from->str_20.ptr_00, n);
        g.c = nullptr;
        *dest = c;
        return 0;
    }
    default:
        break;
    }
    if (op == 3) {
        ClosureSpSpStr* c = static_cast<ClosureSpSpStr*>(*dest);
        if (c != nullptr) {
            sub_140acf650(&c->str_20);
            if (c->sp_10.hi_08 != 0) sub_1400057b0(reinterpret_cast<void*>(c->sp_10.hi_08));
            if (c->sp_00.hi_08 != 0) sub_1400057b0(reinterpret_cast<void*>(c->sp_00.hi_08));
            sub_140af1ff0(c, 0x40);
        }
    }
    return 0;
}

// 0x14066c1e0 / 0x14066c320: _M_manager of MakeClientLuaHUDBindings'
// lambda(unsigned long long) and lambda() (closure = shared_ptr, std::string).
u64 HudManagerU64(void** dest, void* const* src, int op) {
    return ManagerSpStr(dest, src, op, GB_GP(const char, 0x140c967c8));
}
u64 HudManagerVoid(void** dest, void* const* src, int op) {
    return ManagerSpStr(dest, src, op, GB_GP(const char, 0x140c967b8));
}

// 0x14066c460: throw std::logic_error("HUD model is not reentrant") if busy.
void HudCheckNotBusy(u8 busy) {
    if (busy == 0) return;
    ThrowWith(&sub_140aa5ba0, GB_GP(const char, 0x140c952d6),  // "HUD model is not reentrant"
              GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// 0x14066c4c0: ++revision at +0x2c0; throws "UI revision exhausted" at INT64_MAX.
u64 UiBumpRevision(char* ui) {
    u64 v = F<u64>(ui, 0x2c0);
    if (v == 0x7fffffffffffffffull) {
        ThrowWith(&sub_140ac2970, GB_GP(const char, 0x140c952f1),  // "UI revision exhausted"
                  GB_G(void*, 0x140d06a90), reinterpret_cast<void*>(&sub_140ac2ad0));
    }
    v = v + 1;
    F<u64>(ui, 0x2c0) = v;
    return v;
}

// 0x14066c540: validate a UI package name: 1..128 chars, contains '.', every
// char in [A-Za-z0-9._-].  Returns the end pointer (rax of the loop).
const char* UiValidatePackage(const StrRep* name) {
    u64 len = name->len_08;
    if (len == 0 || len > 0x80 || sub_140a3ad40(name, '.', 0) == ~0ull) {
        ThrowWith(&sub_140ac6080, GB_GP(const char, 0x140c959b8),  // "UI package must be a qualified identifier"
                  GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
    }
    const u64 mask = 0xfffbffffffffe004ull;
    const char* p = name->ptr_00;
    const char* end = p + len;
    do {
        u32 c = static_cast<u8>(*p);
        if (static_cast<u8>((c & ~0x20u) - 0x41u) > 0x19) {
            u32 k = c - 0x2du;
            if (static_cast<u8>(k) > 0x32 || ((mask >> (k & 63)) & 1) != 0) {
                ThrowWith(&sub_140ac6080, GB_GP(const char, 0x140c959e8),  // "UI package contains an invalid character"
                          GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
            }
        }
        ++p;
    } while (end != p);
    return p;
}

// 0x14066d9e0: if the asset core snapshot (0x140648050) still has the
// generation stored in the request (+0x20), query either frame rect
// (0x140647f20, when +0x48 != 0) or texture size (0x140646770).
u64 QueryAssetForRequest(char* self, char* req) {
    void* core = F<void*>(self, 0x10);
    if (core == nullptr) return 0;
    alignas(16) u8 snap[0xc0];
    u8 aux[4];
    u64 gen = F<u64>(req, 0x20);
    sub_140648050(snap, core);
    if (gen != F<u64>(snap, 0x70)) return 0;
    void* c = F<void*>(self, 0x10);
    void* name = req + 0x28;
    u64 id = F<u64>(req, 0x108);
    if (F<u32>(req, 0x48) != 0) return sub_140647f20(c, name, id, 0, snap);
    return sub_140646770(c, name, id, snap, aux);
}

// 0x14066e820: destructor of the presentation binding state.
// Layout: +0x10 asset core, +0x18 sp ctrl, +0x20 owner, +0x28 sp ctrl,
// +0x30 std::string, +0x58 std::map<u64, {.. +0x30 u32}> (0x38-byte nodes,
// root +0x60, leftmost +0x68, count +0x78), +0x80 busy flag.
// Pending entries are released one by one; a reentrant call (or any
// exception in the drain) is swallowed by catch(...).
void PresentationBindingDestroy(char* self) {
    char* str = self + 0x30;
    char* hdr = self + 0x58;
    try {
        if (F<u8>(self, 0x80) != 0) {
            ThrowWith(&sub_140aa5ba0, GB_GP(const char, 0x140c952b0),  // "presentation binding is not reentrant"
                      GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
        }
        F<u8>(self, 0x80) = 1;
        sub_14065f3b0(F<u64>(self, 0x20), str);
        char* root = F<char*>(self, 0x60);
        if (F<u64>(self, 0x78) != 0) {
            do {
                char* found;
                u64 key;
                for (;;) {
                    char* first = F<char*>(self, 0x68);
                    if (root == nullptr) {
                        for (;;) __asm__ volatile("");  // original spins forever here
                    }
                    key = F<u64>(first, 0x20);
                    found = hdr;
                    char* x = root;
                    while (x != nullptr) {
                        if (F<u64>(x, 0x20) < key) {
                            x = F<char*>(x, 0x18);
                        } else {
                            found = x;
                            x = F<char*>(x, 0x10);
                        }
                    }
                    if (hdr != found && key >= F<u64>(found, 0x20)) break;
                }
                void* core = F<void*>(self, 0x10);
                if (F<u32>(found, 0x30) != 0)
                    sub_1406474b0(core, str, key);
                else
                    sub_140645fe0(core, str);
                void* n = sub_140aec890(found, hdr);
                sub_140af1ff0(n, 0x38);
                root = F<char*>(self, 0x60);
            } while (--F<u64>(self, 0x78) != 0);
        }
        F<u8>(self, 0x80) = 0;
    } catch (...) {
        F<u8>(self, 0x80) = 0;
    }
    char* node = F<char*>(self, 0x60);
    while (node != nullptr) {
        sub_140665550(F<void*>(node, 0x18));
        char* left = F<char*>(node, 0x10);
        sub_140af1ff0(node, 0x38);
        node = left;
    }
    char* sp = F<char*>(self, 0x30);
    if (sp != self + 0x40) sub_140af1ff0(sp, F<u64>(self, 0x40) + 1);
    ReleaseInline(F<char*>(self, 0x28));
    ReleaseInline(F<char*>(self, 0x18));
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140669330, gt::lua_bridge::PresentationInvokeSvValue)
GB_HOOK(0x140669370, gt::lua_bridge::HudRequestField)
GB_HOOK(0x1406694f0, gt::lua_bridge::HudRequestHas)
GB_HOOK(0x14066b590, gt::lua_bridge::PresentationManagerSvValue)
GB_HOOK(0x14066b660, gt::lua_bridge::PresentationManagerU64)
GB_HOOK(0x14066b730, gt::lua_bridge::PresentationManagerVoid)
GB_HOOK(0x14066c010, gt::lua_bridge::HudInvokeSvValue)
GB_HOOK(0x14066c050, gt::lua_bridge::HudManagerSvValue)
GB_HOOK(0x14066c1e0, gt::lua_bridge::HudManagerU64)
GB_HOOK(0x14066c320, gt::lua_bridge::HudManagerVoid)
GB_HOOK(0x14066c460, gt::lua_bridge::HudCheckNotBusy)
GB_HOOK(0x14066c4c0, gt::lua_bridge::UiBumpRevision)
GB_HOOK(0x14066c540, gt::lua_bridge::UiValidatePackage)
GB_HOOK(0x14066d9e0, gt::lua_bridge::QueryAssetForRequest)
GB_HOOK(0x14066e820, gt::lua_bridge::PresentationBindingDestroy)
