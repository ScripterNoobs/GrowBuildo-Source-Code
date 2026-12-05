// Batch gt-0399 (index 398): gt-app functions at 0x140639f80..0x14063aef6.
//
// Identified from RTTI typeinfo names:
//  * _Sp_counted_ptr_inplace<...> control-block vtable slots for
//    gt::ClientLuaFonts::Implementation::Resource (0xc8) / ::Epoch (0x20),
//    gt::(anon)::Owner (0x68) and gt::(anon)::FixtureOwner (0x88):
//    slot 0 ~dtor (empty), slot 1 deleting dtor, slot 2 _M_dispose, slot 3 _M_destroy.
//  * ClientLuaFonts prepared-server-font byte readers (throw
//    std::invalid_argument("Invalid or oversized prepared server font")).
//  * std::function _M_manager/_M_invoke instances for lambdas of
//    gt::PrepareNativeDailycaseFixture(shared_ptr<lua::ClientLuaAssets>, double, double)
//    and gt::PrepareCustomStoreNativeFixture(shared_ptr<lua::ClientLuaAssets>).
//  * the font package name validator ("font requires a qualified package",
//    "invalid font package").
// Translated from text/chunks/14062f610.asm, objdump of out/base.exe and the
// ida-full Hex-Rays output.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_398_types.hpp"

extern "C" {
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                 // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                  // std::invalid_argument::~invalid_argument
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call
std::uint64_t sub_140a3ad40(const void* str, char c, std::uint64_t pos);  // std::string::find(char, size_t)
void* sub_140aec1b0(void* node);                                 // std::_Rb_tree_decrement
void sub_1400057b0(void* ctrl);                                  // _Sp_counted_base::_M_release
void sub_140632440(void* group);                                 // FixtureHandlerGroup::~FixtureHandlerGroup
void sub_1406324a0(void* dst, const void* src);                  // FixtureHandlerGroup copy ctor
}

namespace gt::lua_bridge {

using b398::ByteVector;
using b398::FixtureHandlerGroup;
using b398::FixtureHandlers;
using b398::RbInsertPos;
using b398::SharedPtrRaw;
using b398::StdFunction;
using b398::StringView;

namespace {

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// GCC __cxx11::basic_string: data +0x00, size +0x08, local buffer / capacity +0x10.
inline void DestroyStringAt(char* s) {
    char* data = GB_FIELD(char*, s, 0x0);
    if (data != s + 0x10) sub_140af1ff0(data, GB_FIELD(std::uint64_t, s, 0x10) + 1);
}

inline void DestroyVectorAt(char* v) {
    char* begin = GB_FIELD(char*, v, 0x0);
    if (begin != nullptr)
        sub_140af1ff0(begin, static_cast<std::uint64_t>(GB_FIELD(char*, v, 0x10) - begin));
}

// Manager op 3 / landing pad helper for the 0x180 fixture closure.
struct FixtureCloneGuard {
    FixtureHandlers* p;
    int constructed;
    ~FixtureCloneGuard() {
        if (p == nullptr) return;
        for (int i = constructed - 1; i >= 0; --i) sub_140632440(&p->group[i]);
        sub_140af1ff0(p, 0x180);
    }
};

bool FixtureManager(void** dest, void* const* src, std::int32_t op, void* type_info) {
    if (op == 0) {
        *dest = type_info;
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        const FixtureHandlers* from = static_cast<const FixtureHandlers*>(*src);
        FixtureHandlers* to = static_cast<FixtureHandlers*>(sub_140af2030(0x180));
        FixtureCloneGuard g{to, 0};
        sub_1406324a0(&to->group[0], &from->group[0]);
        g.constructed = 1;
        sub_1406324a0(&to->group[1], &from->group[1]);
        g.constructed = 2;
        sub_1406324a0(&to->group[2], &from->group[2]);
        g.constructed = 3;
        sub_1406324a0(&to->group[3], &from->group[3]);
        g.p = nullptr;
        *dest = to;
    } else if (op == 3) {
        FixtureHandlers* p = static_cast<FixtureHandlers*>(*dest);
        if (p != nullptr) {
            sub_140632440(&p->group[3]);
            sub_140632440(&p->group[2]);
            sub_140632440(&p->group[1]);
            sub_140632440(&p->group[0]);
            sub_140af1ff0(p, 0x180);
        }
    }
    return false;
}

bool SharedPtrLambdaManager(void** dest, void* const* src, std::int32_t op, void* type_info) {
    if (op == 0) {
        *dest = type_info;
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        const SharedPtrRaw* from = static_cast<const SharedPtrRaw*>(*src);
        SharedPtrRaw* to = static_cast<SharedPtrRaw*>(sub_140af2030(0x10));
        SharedPtrRaw copy;
        std::memcpy(&copy, from, sizeof(copy));
        std::memcpy(to, &copy, sizeof(copy));
        if (copy.ctrl != nullptr) {
            std::int32_t old = __atomic_fetch_add(&GB_FIELD(std::int32_t, copy.ctrl, 0x8), 1,
                                                   __ATOMIC_ACQ_REL);
            if (old == 0x7fffffff) __builtin_trap();  // ud2
        }
        *dest = to;
    } else if (op == 3) {
        SharedPtrRaw* p = static_cast<SharedPtrRaw*>(*dest);
        if (p != nullptr) {
            if (p->ctrl != nullptr) sub_1400057b0(p->ctrl);
            sub_140af1ff0(p, 0x10);
        }
    }
    return false;
}

}  // namespace

// 0x140639f80: tail call through vtable slot +0x10 (_M_dispose) of *self.
std::uint64_t sub_140639f80(void* self, void* a2, void* a3, void* a4) {
    return GB_VCALL(std::uint64_t(void*, void*, void*, void*), self, 0x10)(self, a2, a3, a4);
}

// 0x140639f90: _Sp_counted_ptr_inplace<ClientLuaFonts::Implementation::Resource>::~_Sp_counted_ptr_inplace
void SpCountedResource_Dtor(void* /*self*/) {}
// 0x140639fa0: _Sp_counted_ptr_inplace<ClientLuaFonts::Implementation::Epoch>::~_Sp_counted_ptr_inplace
void SpCountedEpoch_Dtor(void* /*self*/) {}
// 0x140639fb0: _Sp_counted_ptr_inplace<ClientLuaFonts::Implementation::Epoch>::_M_dispose
void SpCountedEpoch_Dispose(void* /*self*/) {}

// 0x140639fc0: prepared server font check.
void RequirePreparedFont(bool ok) {
    if (ok) return;
    ThrowInvalidArgument("Invalid or oversized prepared server font");
}

// 0x14063a020: little-endian uint32 at offset of the font byte vector.
std::uint32_t PreparedFontReadU32(const ByteVector* bytes, std::uint64_t offset) {
    const std::uint8_t* b = bytes->begin;
    if (static_cast<std::uint64_t>(bytes->end - b) < offset + 4)
        ThrowInvalidArgument("Invalid or oversized prepared server font");
    std::uint32_t v = static_cast<std::uint32_t>(b[offset + 1]) << 8;
    v |= static_cast<std::uint32_t>(b[offset + 2]) << 16;
    v |= b[offset];
    v |= static_cast<std::uint32_t>(b[offset + 3]) << 24;
    return v;
}

// 0x14063a0b0: little-endian int16 (sign-extended) at offset.
std::int32_t PreparedFontReadI16(const ByteVector* bytes, std::uint64_t offset) {
    const std::uint8_t* b = bytes->begin;
    if (static_cast<std::uint64_t>(bytes->end - b) < offset + 2)
        ThrowInvalidArgument("Invalid or oversized prepared server font");
    std::uint32_t v = (static_cast<std::uint32_t>(b[offset + 1]) << 8) | b[offset];
    std::uint32_t r = v - 0x10000u;
    if (v <= 0x7fff) r = v;
    return static_cast<std::int32_t>(r);
}

// Deleting dtor / _M_destroy of _Sp_counted_ptr_inplace control blocks.
void SpCountedOwner_DeletingDtor(void* self) { sub_140af1ff0(self, 0x68); }          // 0x14063a140
void SpCountedOwner_Destroy(void* self) { sub_140af1ff0(self, 0x68); }               // 0x14063a150
void SpCountedFixtureOwner_DeletingDtor(void* self) { sub_140af1ff0(self, 0x88); }   // 0x14063a240
void SpCountedFixtureOwner_Destroy(void* self) { sub_140af1ff0(self, 0x88); }        // 0x14063a250
void SpCountedResource_DeletingDtor(void* self) { sub_140af1ff0(self, 0xc8); }       // 0x14063a260
void SpCountedResource_Destroy(void* self) { sub_140af1ff0(self, 0xc8); }            // 0x14063a270
void SpCountedEpoch_DeletingDtor(void* self) { sub_140af1ff0(self, 0x20); }          // 0x14063a280
void SpCountedEpoch_Destroy(void* self) { sub_140af1ff0(self, 0x20); }               // 0x14063a290

// 0x14063a160: atexit destructor of the static object at 0x140df0cd0 (same
// layout as the object destroyed by 0x14063ae30): strings +0xb8, vector +0x98,
// strings +0x70, +0x50, +0x28, +0x08.
void sub_14063a160() {
    char* obj = GB_GP(char, 0x140df0cd0);
    DestroyStringAt(obj + 0xb8);
    DestroyVectorAt(obj + 0x98);
    DestroyStringAt(obj + 0x70);
    DestroyStringAt(obj + 0x50);
    DestroyStringAt(obj + 0x28);
    DestroyStringAt(obj + 0x08);
}

// 0x14063a2a0: _M_invoke of the fixture lambda taking uint64_t: forwards the
// value to group[0..3].on_value in order.
void FixtureHandlers_InvokeValue(void* const* functor, const std::uint64_t* arg) {
    std::uint64_t v = *arg;
    FixtureHandlers* h = static_cast<FixtureHandlers*>(*functor);
    for (int i = 0; i < 4; ++i) {
        std::uint64_t copy = v;
        StdFunction* f = &h->group[i].on_value;
        if (f->manager == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, std::uint64_t*)>(f->invoker)(f, &copy);
    }
}

// 0x14063a340: _M_invoke of the fixture lambda taking no arguments.
void FixtureHandlers_InvokeVoid(void* const* functor) {
    FixtureHandlers* h = static_cast<FixtureHandlers*>(*functor);
    for (int i = 0; i < 4; ++i) {
        StdFunction* f = &h->group[i].on_void;
        if (f->manager == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*)>(f->invoker)(f);
    }
}

// 0x14063a3b0: _M_invoke of the fixture lambda taking (string_view, uint64_t, X):
// routes by name prefix to one handler group.
void* FixtureHandlers_InvokeText(void* result, void* const* functor, const StringView* key,
                                 const std::uint64_t* value, std::uint64_t extra) {
    std::uint64_t v = *value;
    std::uint64_t len = key->size;
    FixtureHandlers* h = static_cast<FixtureHandlers*>(*functor);
    const char* s = key->data;
    int group = 3;
    auto ld32 = [](const char* p) { std::uint32_t x; std::memcpy(&x, p, 4); return x; };
    auto ld16 = [](const char* p) { std::uint16_t x; std::memcpy(&x, p, 2); return x; };
    auto scene_audio = [&]() -> int {
        if (ld32(s) == 0x6e656373u) {  // "scen"
            if (ld16(s + 4) == 0x2e65) return 2;  // "e."
        }
        if (ld32(s) == 0x69647561u && ld16(s + 4) == 0x2e6f) return 2;  // "audio."
        return 3;
    };
    if (len > 6) {
        if (ld32(s) == 0x6c616964u && ld32(s + 3) == 0x2e676f6cu) {  // "dialog."
            group = 0;
        } else if (ld16(s) == 0x6975 && static_cast<std::uint8_t>(s[2]) == 0x2e) {  // "ui."
            group = 1;
        } else if (ld32(s) == 0x75706e69u && ld16(s + 4) == 0x2e74) {  // "input."
            group = 1;
        } else if (ld32(s) == 0x646e6572u && ld32(s + 3) == 0x2e726564u) {  // "render."
            group = 1;
        } else {
            group = scene_audio();
        }
    } else if (len > 2) {
        if (std::memcmp(s, GB_GP(const char, 0x140c93792), 3) == 0) {  // "ui."
            group = 1;
        } else if (len == 6) {
            if (std::memcmp(s, GB_GP(const char, 0x140c937ac), 6) == 0)  // "input."
                group = 1;
            else
                group = scene_audio();
        }
    }
    StringView sv{len, s};
    std::uint64_t copy = v;
    StdFunction* f = &h->group[group].on_text;
    if (f->manager == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, void*, StringView*, std::uint64_t*, std::uint64_t)>(
        f->invoker)(result, f, &sv, &copy, extra);
    return result;
}

// 0x14063a680 / 0x14063a7f0 / 0x14063a960: _M_manager of the three
// PrepareNativeDailycaseFixture lambdas sharing the 0x180 closure.
bool DailycaseFixture_ManagerText(void** dest, void* const* src, std::int32_t op) {
    return FixtureManager(dest, src, op, GB_GP(void, 0x140c94168));
}
bool DailycaseFixture_ManagerValue(void** dest, void* const* src, std::int32_t op) {
    return FixtureManager(dest, src, op, GB_GP(void, 0x140c94158));
}
bool DailycaseFixture_ManagerVoid(void** dest, void* const* src, std::int32_t op) {
    return FixtureManager(dest, src, op, GB_GP(void, 0x140c94148));
}

// 0x14063aad0: validates a qualified font package name.
void ValidateFontPackage(const char* const* str) {
    std::uint64_t n = GB_FIELD(std::uint64_t, str, 0x8);
    if (n == 0 || n > 0x80 || sub_140a3ad40(str, '.', 0) == ~0ull)
        ThrowInvalidArgument("font requires a qualified package");
    const std::uint64_t mask = 0xfffbffffffffe004ull;
    const char* p = *str;
    const char* end = p + n;
    do {
        std::uint32_t c = static_cast<std::uint8_t>(*p);
        if (static_cast<std::uint8_t>((c & 0xffffffdfu) - 0x41) > 0x19) {
            std::uint32_t d = c - 0x2d;
            if (static_cast<std::uint8_t>(d) > 0x32 || ((mask >> (d & 63)) & 1))
                ThrowInvalidArgument("invalid font package");
        }
        ++p;
    } while (end != p);
}

// 0x14063abc0: std::_Rb_tree<uint64_t, ...>::_M_get_insert_unique_pos
// (header at tree+0x8, root +0x10, leftmost +0x18; node key +0x20).
RbInsertPos* RbTreeU64_GetInsertUniquePos(RbInsertPos* result, char* tree, std::uint64_t key) {
    char* x = GB_FIELD(char*, tree, 0x10);
    char* y;
    char* j;
    std::uint64_t jkey;
    if (x == nullptr) {
        y = tree + 0x8;
    } else {
        bool comp;
        do {
            y = x;
            jkey = GB_FIELD(std::uint64_t, y, 0x20);
            comp = key < jkey;
            x = comp ? GB_FIELD(char*, y, 0x10) : GB_FIELD(char*, y, 0x18);
        } while (x != nullptr);
        if (!comp) {
            j = y;
            goto compare;
        }
    }
    if (y == GB_FIELD(char*, tree, 0x18)) {
        result->second = y;
        result->first = nullptr;
        return result;
    }
    j = static_cast<char*>(sub_140aec1b0(y));
    jkey = GB_FIELD(std::uint64_t, j, 0x20);
compare:
    if (jkey < key) {
        result->second = y;
        result->first = nullptr;
    } else {
        result->second = nullptr;
        result->first = j;
    }
    return result;
}

// 0x14063ac80: _Sp_counted_ptr_inplace<gt::(anon)::Owner>::~_Sp_counted_ptr_inplace
void SpCountedOwner_Dtor(void* /*self*/) {}

// 0x14063ac90 / 0x14063ad60: _M_manager of lambdas capturing
// shared_ptr<lua::ClientLuaAssets> by value.
bool DailycaseFixture_ManagerValue0(void** dest, void* const* src, std::int32_t op) {
    return SharedPtrLambdaManager(dest, src, op, GB_GP(void, 0x140c94178));
}
bool CustomStoreFixture_ManagerValue(void** dest, void* const* src, std::int32_t op) {
    return SharedPtrLambdaManager(dest, src, op, GB_GP(void, 0x140c94138));
}

// 0x14063ae30: destructor of an object with strings at +0x08, +0x28, +0x50,
// +0x70, +0xb8 and a vector at +0x98.
void sub_14063ae30(char* self) {
    DestroyStringAt(self + 0xb8);
    DestroyVectorAt(self + 0x98);
    DestroyStringAt(self + 0x70);
    DestroyStringAt(self + 0x50);
    DestroyStringAt(self + 0x28);
    DestroyStringAt(self + 0x08);
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140639f80, gt::lua_bridge::sub_140639f80)
// not hooked (entry < 5 bytes before next function): 0x140639f90, gt::lua_bridge::SpCountedResource_Dtor)
// not hooked (entry < 5 bytes before next function): 0x140639fa0, gt::lua_bridge::SpCountedEpoch_Dtor)
// not hooked (entry < 5 bytes before next function): 0x140639fb0, gt::lua_bridge::SpCountedEpoch_Dispose)
GB_HOOK(0x140639fc0, gt::lua_bridge::RequirePreparedFont)
GB_HOOK(0x14063a020, gt::lua_bridge::PreparedFontReadU32)
GB_HOOK(0x14063a0b0, gt::lua_bridge::PreparedFontReadI16)
GB_HOOK(0x14063a140, gt::lua_bridge::SpCountedOwner_DeletingDtor)
GB_HOOK(0x14063a150, gt::lua_bridge::SpCountedOwner_Destroy)
GB_HOOK(0x14063a160, gt::lua_bridge::sub_14063a160)
GB_HOOK(0x14063a240, gt::lua_bridge::SpCountedFixtureOwner_DeletingDtor)
GB_HOOK(0x14063a250, gt::lua_bridge::SpCountedFixtureOwner_Destroy)
GB_HOOK(0x14063a260, gt::lua_bridge::SpCountedResource_DeletingDtor)
GB_HOOK(0x14063a270, gt::lua_bridge::SpCountedResource_Destroy)
GB_HOOK(0x14063a280, gt::lua_bridge::SpCountedEpoch_DeletingDtor)
GB_HOOK(0x14063a290, gt::lua_bridge::SpCountedEpoch_Destroy)
GB_HOOK(0x14063a2a0, gt::lua_bridge::FixtureHandlers_InvokeValue)
GB_HOOK(0x14063a340, gt::lua_bridge::FixtureHandlers_InvokeVoid)
GB_HOOK(0x14063a3b0, gt::lua_bridge::FixtureHandlers_InvokeText)
GB_HOOK(0x14063a680, gt::lua_bridge::DailycaseFixture_ManagerText)
GB_HOOK(0x14063a7f0, gt::lua_bridge::DailycaseFixture_ManagerValue)
GB_HOOK(0x14063a960, gt::lua_bridge::DailycaseFixture_ManagerVoid)
GB_HOOK(0x14063aad0, gt::lua_bridge::ValidateFontPackage)
GB_HOOK(0x14063abc0, gt::lua_bridge::RbTreeU64_GetInsertUniquePos)
// not hooked (entry < 5 bytes before next function): 0x14063ac80, gt::lua_bridge::SpCountedOwner_Dtor)
GB_HOOK(0x14063ac90, gt::lua_bridge::DailycaseFixture_ManagerValue0)
GB_HOOK(0x14063ad60, gt::lua_bridge::CustomStoreFixture_ManagerValue)
GB_HOOK(0x14063ae30, gt::lua_bridge::sub_14063ae30)
