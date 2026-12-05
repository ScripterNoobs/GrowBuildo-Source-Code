// gt-0529 (batch 528) - client Lua scripting natives (partial).
//
// Lua state layout used here (Lua 5.4, inlined into the app code):
//   L+0x10 top (TValue*), L+0x18 l_G, L+0x20 ci (ci->func at +0), L-0x08 the
//   LUA_EXTRASPACE pointer to the owning script context.
//   TValue = { value (8 bytes), tt (1 byte) at +8 }, 16 bytes;
//   tt 1 = false, 0x11 = true, 3 = integer, 0x26 = C closure, 0x66 = collectable C closure.
//
// 0x14090e8f0 / 0x14090e950 / 0x14090e9b0 / 0x14090ea10
//              wrappers around 0x14090e0e0(L, a, b) with catch (const std::exception&)
//              -> luaL_error(L, "native timer allocation failed" /
//              "native subscription allocation failed") (LSDA: action filter 1 =
//              typeinfo 0x140ba6cc0 std::exception; end_catch cleanup pad).
// 0x14090ee10  time.unix_ms: budget counters ctx+0x110 (<=0x1f) / ctx+0x7a8 (<=0x3f),
//              system_clock::now()/1000000; the whole body after the argument
//              check is inside catch (const std::exception&) -> "UTC time failed: %s".
// 0x14090f840  task cancel by ID (std::map<u64,Task> header ctx+0x6d8, count ctx+0x6f8,
//              node 0x48 bytes, key +0x20, registry ref +0x30; inlined luaL_unref on
//              the state at ctx+0x5f0).
// 0x140911280  checked Lua string argument -> std::string (length 1..limit, no NUL).
// 0x140912650  inlined lua_pushinteger + lua_pushcclosure(0x140914df0, 1) + GC step,
//              tail call 0x140981160(L, top-2, key).
#include <cstddef>
#include <cstdint>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

// catch (const std::exception&): COMDAT replica of the __class_type_info vtable whose
// slots point at the ORIGINAL members (same as src/gt/ui/gt-0075.cpp); type_info
// equality is by name, so this matches the original std::exception typeinfo.
__asm__(".section .rdata$_ZTVN10__cxxabiv117__class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv117__class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv117__class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c5d0\n"   // typeinfo for __cxxabiv1::__class_type_info
        ".quad gb_image_base + 0xa26bc0\n"   // ~__class_type_info (D1)
        ".quad gb_image_base + 0xa26b90\n"   // ~__class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __do_catch
        ".quad gb_image_base + 0xa29440\n"   // __do_upcast(const __class_type_info*, void**)
        ".quad gb_image_base + 0xa29410\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa294d0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa29550\n"   // __do_find_public_src
        ".text\n");

extern "C" {
int sub_14090e0e0(void* L, int a, int b);
int sub_140983470(void* L, const char* fmt, ...);                         // luaL_error
void* sub_140af2120(std::uint64_t size);                                   // __cxa_allocate_exception
void sub_140af2410(void* e);                                               // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void (*dtor)(void*));   // __cxa_throw
void sub_140aa9170(void* e, const char* what);   // exception ctor (typeinfo via 0x140d06a50)
void sub_140aa92d0(void* e);                     // its dtor
void sub_140aa5ec0(void* e, const char* what);   // exception ctor (typeinfo via 0x140d06a20)
void sub_140aa6020(void* e);                     // its dtor
void sub_140ac6080(void* e, const char* what);   // std::invalid_argument(const char*)
void sub_140ac61e0(void* e);                     // ~invalid_argument
std::int64_t sub_140acb730() noexcept;           // chrono::system_clock::now() (ns)
std::int64_t sub_140980380(void* L, int idx);    // lua_tointeger (2-arg clone)
void sub_140980eb0(void* L, int idx, long long n);   // lua_rawgeti
void sub_140981650(void* L, int idx, long long n);   // lua_rawseti
void* sub_140aec890(void* node, void* header);       // _Rb_tree_rebalance_for_erase
void sub_140af1ff0(void* p, std::uint64_t size);     // operator delete(void*, size_t)
int sub_140980160(void* L, int idx);                 // lua_type
const char* sub_1409805f0(void* L, int idx, std::uint64_t* len);  // lua_tolstring
void* memchr(const void* p, int c, std::size_t n);              // import thunk 0x1409e1460
void* memcpy(void* d, const void* s, std::size_t n);             // import thunk 0x1409e1470
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // basic_string::_M_create
void* sub_140992840(void* L, int sz, int tt);        // luaC_newobj clone
void sub_140995210(void* L);                         // luaC_step
std::uint64_t sub_140981160(void* L, void* t, const char* k);
int sub_140914df0(void* L);
}

namespace gt::lua_bridge {

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

struct ExcGuard529 {
    void* obj;
    ~ExcGuard529() {
        if (obj) sub_140af2410(obj);
    }
};

inline char* LTop(void* L) { return GB_FIELD(char*, L, 0x10); }
inline char* LFuncArg1(void* L) { return *GB_FIELD(char**, L, 0x20) + 0x10; }

}  // namespace

// 0x14090e8f0
int TimerWrap_14090e8f0(void* L) {
    try {
        return sub_14090e0e0(L, 1, 0);
    } catch (const std::exception&) {
        return sub_140983470(L, GB_GP(const char, 0x140cd1a38));  // "native timer allocation failed"
    }
}

// 0x14090e950
int SubscriptionWrap_14090e950(void* L) {
    try {
        return sub_14090e0e0(L, 0, 0);
    } catch (const std::exception&) {
        return sub_140983470(L, GB_GP(const char, 0x140cd1a58));  // "native subscription allocation failed"
    }
}

// 0x14090e9b0
int TimerWrap_14090e9b0(void* L) {
    try {
        return sub_14090e0e0(L, 1, 1);
    } catch (const std::exception&) {
        return sub_140983470(L, GB_GP(const char, 0x140cd1a38));
    }
}

// 0x14090ea10
int SubscriptionWrap_14090ea10(void* L) {
    try {
        return sub_14090e0e0(L, 0, 1);
    } catch (const std::exception&) {
        return sub_140983470(L, GB_GP(const char, 0x140cd1a58));
    }
}

// 0x14090ee10: time.unix_ms
int TimeUnixMs_14090ee10(void* L) {
    if (static_cast<std::int32_t>((LTop(L) - LFuncArg1(L)) >> 4) != 0)
        return sub_140983470(L, GB_GP(const char, 0x140cd1be8));  // "time.unix_ms expects no arguments"
    try {
        char* ctx = GB_FIELD(char*, L, -0x8);
        u64 reads = GB_FIELD(u64, ctx, 0x110);
        u64 reads2;
        if (reads > 0x1f || (reads2 = GB_FIELD(u64, ctx, 0x7a8)) > 0x3f) {
            void* e = sub_140af2120(16);
            {
                ExcGuard529 g{e};
                sub_140aa9170(e, GB_GP(const char, 0x140cd1c0a));  // "native read budget exceeded"
                g.obj = nullptr;
            }
            sub_140af2760(e, GB_G(void*, 0x140d06a50), &sub_140aa92d0);
        }
        GB_FIELD(u64, ctx, 0x110) = reads + 1;
        GB_FIELD(u64, ctx, 0x7a8) = reads2 + 1;
        i64 t = sub_140acb730();
        i64 ms = t / 1000000;
        if (t < -999999) {
            void* e = sub_140af2120(16);
            {
                ExcGuard529 g{e};
                sub_140aa5ec0(e, GB_GP(const char, 0x140cd1c28));  // "UTC epoch time outside Lua integer range"
                g.obj = nullptr;
            }
            sub_140af2760(e, GB_G(void*, 0x140d06a20), &sub_140aa6020);
        }
        char* top = LTop(L);
        GB_FIELD(i64, top, 0) = ms;
        top += 0x10;
        GB_FIELD(u8, top, -0x8) = 3;
        GB_FIELD(char*, L, 0x10) = top;
        return 1;
    } catch (const std::exception& e) {
        return sub_140983470(L, GB_GP(const char, 0x140cd1c51), e.what());  // "UTC time failed: %s"
    }
}

// 0x14090f840: task cancel
int TaskCancel_14090f840(void* L) {
    char* top = LTop(L);
    char* o = LFuncArg1(L);
    u32 nargs = static_cast<u32>((top - o) >> 4);
    if (nargs != 1)
        return sub_140983470(L, GB_GP(const char, 0x140cd1d30));  // "task cancel requires a positive integer ID"
    if (!(o < top)) o = GB_FIELD(char*, L, 0x18) + 0x50;  // &G(L)->nilvalue
    if (GB_FIELD(u8, o, 8) != 3) return sub_140983470(L, GB_GP(const char, 0x140cd1d30));
    if (sub_140980380(L, 1) <= 0) return sub_140983470(L, GB_GP(const char, 0x140cd1d30));
    char* ctx = GB_FIELD(char*, L, -0x8);
    u64 id = static_cast<u64>(sub_140980380(L, 1));
    u8 result_tt;
    if (id == GB_FIELD(u64, ctx, 0x700)) {
        result_tt = 1;
    } else {
        char* x = GB_FIELD(char*, ctx, 0x6e0);
        if (x == nullptr) {
            result_tt = 1;
        } else {
            char* header = ctx + 0x6d8;
            char* y = header;
            do {
                char* left = GB_FIELD(char*, x, 0x10);
                char* right = GB_FIELD(char*, x, 0x18);
                if (GB_FIELD(u64, x, 0x20) < id) {
                    x = right;
                } else {
                    y = x;
                    x = left;
                }
            } while (x != nullptr);
            if (y == header || id < GB_FIELD(u64, y, 0x20)) {
                result_tt = 1;
            } else {
                std::int32_t ref = GB_FIELD(std::int32_t, y, 0x30);
                if (ref >= 0) {
                    void* L2 = GB_FIELD(void*, ctx, 0x5f0);
                    // inlined luaL_unref(L2, LUA_REGISTRYINDEX, ref)
                    sub_140980eb0(L2, -1001000, 3);
                    sub_140981650(L2, -1001000, static_cast<long long>(static_cast<u32>(ref)));
                    char* t2 = GB_FIELD(char*, L2, 0x10);
                    GB_FIELD(u64, t2, 0) = static_cast<u32>(ref);
                    t2 += 0x10;
                    GB_FIELD(u8, t2, -0x8) = 3;
                    GB_FIELD(char*, L2, 0x10) = t2;
                    sub_140981650(L2, -1001000, 3);
                }
                void* node = sub_140aec890(y, header);
                sub_140af1ff0(node, 0x48);
                GB_FIELD(u64, ctx, 0x6f8) -= 1;
                result_tt = 0x11;
            }
        }
    }
    char* t = LTop(L);
    GB_FIELD(u8, t, 8) = result_tt;
    GB_FIELD(char*, L, 0x10) = t + 0x10;
    return static_cast<int>(nargs);
}

// 0x140911280: read a Lua string argument into a std::string (sret).
// layout: std::__cxx11::string { char* p; u64 len; union { char buf[16]; u64 cap; } }
void* CheckedStringArg_140911280(void* result, void* L, u32 idx, u64 limit) {
    const char* msg;
    if (sub_140980160(L, static_cast<int>(idx)) != 4) {
        msg = GB_GP(const char, 0x140cd20ae);  // "string argument required"
    } else {
        u64 len = 0;
        const char* s = sub_1409805f0(L, static_cast<int>(idx), &len);
        if (len != 0 && !(limit < len) && memchr(s, 0, len) == nullptr) {
            char* r = static_cast<char*>(result);
            char* p = r + 0x10;
            u64 cap = len;
            GB_FIELD(char*, r, 0) = p;
            if (len > 0xf) {
                p = sub_140ad2550(r, &cap, 0);
                GB_FIELD(char*, r, 0) = p;
                GB_FIELD(u64, r, 0x10) = cap;
                memcpy(p, s, len);
                len = cap;
                p = GB_FIELD(char*, r, 0);
            } else if (len == 1) {
                GB_FIELD(u8, r, 0x10) = static_cast<u8>(*s);
            } else {
                memcpy(p, s, len);
                len = cap;
                p = GB_FIELD(char*, r, 0);
            }
            p[len] = 0;
            GB_FIELD(u64, r, 0x8) = len;
            return result;
        }
        msg = GB_GP(const char, 0x140cd20c8);  // "string argument outside bounds"
    }
    void* e = sub_140af2120(16);
    {
        ExcGuard529 g{e};
        sub_140ac6080(e, msg);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

// 0x140912650: push integer upvalue, wrap 0x140914df0 into a C closure, store it.
u64 PushNativeClosure_140912650(void* L, const char* key, u32 upvalue) {
    char* top = LTop(L);
    GB_FIELD(u8, top, 8) = 3;
    top += 0x10;
    GB_FIELD(u64, top, -0x10) = upvalue;
    char* g = GB_FIELD(char*, L, 0x18);
    GB_FIELD(char*, L, 0x10) = top;
    char* cl = static_cast<char*>(sub_140992840(L, 0x30, 6));
    u8 white = GB_FIELD(u8, g, 0x64);
    GB_FIELD(u8, cl, 8) = 0x26;
    GB_FIELD(u8, cl, 9) = static_cast<u8>(white & 0x18);
    GB_FIELD(char*, cl, 0) = GB_FIELD(char*, g, 0x70);
    GB_FIELD(char*, g, 0x70) = cl;
    GB_FIELD(u8, cl, 0xa) = 1;
    char* t = LTop(L);
    GB_FIELD(void*, cl, 0x18) = reinterpret_cast<void*>(&sub_140914df0);
    GB_FIELD(u64, cl, 0x20) = GB_FIELD(u64, t, -0x10);
    GB_FIELD(u8, cl, 0x28) = GB_FIELD(u8, t, -0x8);
    GB_FIELD(char*, t, -0x10) = cl;
    GB_FIELD(u8, t, -0x8) = 0x66;
    char* g2 = GB_FIELD(char*, L, 0x18);
    GB_FIELD(char*, L, 0x10) = t;
    if (GB_FIELD(i64, g2, 0x18) > 0) {
        sub_140995210(L);
        t = LTop(L);
    }
    return sub_140981160(L, t - 0x20, key);
}

}  // namespace gt::lua_bridge

GB_HOOK(0x14090e8f0, gt::lua_bridge::TimerWrap_14090e8f0)
GB_HOOK(0x14090e950, gt::lua_bridge::SubscriptionWrap_14090e950)
GB_HOOK(0x14090e9b0, gt::lua_bridge::TimerWrap_14090e9b0)
GB_HOOK(0x14090ea10, gt::lua_bridge::SubscriptionWrap_14090ea10)
GB_HOOK(0x14090ee10, gt::lua_bridge::TimeUnixMs_14090ee10)
GB_HOOK(0x14090f840, gt::lua_bridge::TaskCancel_14090f840)
GB_HOOK(0x140911280, gt::lua_bridge::CheckedStringArg_140911280)
GB_HOOK(0x140912650, gt::lua_bridge::PushNativeClosure_140912650)
