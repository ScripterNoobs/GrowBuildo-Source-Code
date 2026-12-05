// gt-0530 (batch 529): Lua bindings of the client script API.
//
//   0x140918c70  registers the script API tables (net / ui / input / render /
//                physics / dialog / avatar / asset / sprite / hud / motion /
//                scene / nameplate / particles / audio / collider / store /
//                world_menu) into the table on top of the stack.
//   0x14091aca0  reads the string on top of the stack into a std::string
//                ("store string required" / "store string length").
//   0x14091af40  validates a dense 1..n array argument and returns n
//                ("store dense array required/keys", "store array size/hole").
//   0x14091fbe0  drop.watch(owner, block, generation, item[, enabled]).
//
// Translated from text/chunks/140917040.asm (Hex-Rays used as a hint).
// lua_pushinteger / lua_pushboolean / lua_pushcclosure(f, 1) /
// lua_setfield(L, -2, k) are inlined in 0x140918c70 exactly as reproduced
// below.  The other ten functions of this batch catch `const std::exception&`
// (LSDA type entry -> typeinfo 0x140ba6cc0) and are not converted here, see
// the manifest.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_529_types.hpp"

using gt::lua_bridge::b529::CClosure1;
using gt::lua_bridge::b529::LuaReg;
using gt::lua_bridge::b529::RawString;
using gt::lua_bridge::b529::State;
using gt::lua_bridge::b529::TValue;

extern "C" {
// lua API / internals
void sub_140980f90(State* L, int narr);                                   // lua_createtable(L, narr, 0) clone
void sub_140987bc0(State* L, const LuaReg* l);                            // luaL_setfuncs(L, l, 0) clone
std::uint64_t sub_1409812d0(State* L, const char* k);                     // lua_setfield(L, -2, k) clone
void sub_140981160(State* L, TValue* t, const char* k);                   // auxsetstr
void* sub_140992840(State* L, std::uint64_t sz, int tt);                  // luaC_newobj
void sub_140995210(State* L);                                             // luaC_step
const char* sub_1409805f0(State* L, int idx, std::uint64_t* len);         // lua_tolstring
std::int32_t sub_140980160(State* L, std::int32_t idx);                   // lua_type
std::int32_t sub_140981060(State* L, std::int32_t idx);                   // (metatable probe)
TValue* sub_14097fd40(State* L, std::int32_t idx);                        // index2value
std::uint64_t sub_1409ac040(void* t);                                     // luaH_getn
std::int32_t sub_140983050(State* L, std::int32_t idx);                   // lua_next
TValue* sub_140996e20(State* L, TValue* level, int status);                // luaF_close
std::int32_t sub_140983470(State* L, const char* fmt, ...);               // luaL_error
std::int64_t sub_1408f9700(State* L, std::int32_t idx, std::int64_t max); // checked integer arg
bool sub_1408fa370(void* self, std::uint64_t scope);                      // scope alive check
// game helpers registered as closures / table entries
void sub_140912650(State* L, const char* name, std::uint32_t id);
std::int32_t sub_140912700(State* L);
std::int32_t sub_1409113d0(State* L);
std::int32_t sub_1409117a0(State* L);
std::int32_t sub_140914010(State* L);
std::int32_t sub_140917040(State* L);
std::int32_t sub_140918140(State* L);
std::int32_t sub_14091b130(State* L);
std::int32_t sub_14091bec0(State* L);
std::int32_t sub_14091c920(State* L);
std::int32_t sub_14091df10(State* L);
std::int32_t sub_14091ef10(State* L);
// runtime
void* sub_140af2120(std::uint64_t n);                                     // __cxa_allocate_exception
void sub_140af2410(void* e);                                              // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void (*dtor)(void*));  // __cxa_throw
void sub_140ac6080(void* e, const char* what);                            // std::invalid_argument(const char*)
void sub_140ac61e0(void* e);                                              // std::invalid_argument dtor
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);    // basic_string::_M_create
[[noreturn]] void sub_140b71110();                                        // __throw_logic_error (null string)
[[noreturn]] void sub_140b99cb0();                                        // std::__throw_bad_function_call
void* memcpy(void* d, const void* s, std::size_t n);                      // import thunk 0x1409e1470
}

namespace gt::lua_bridge {

namespace {

using PredInvoker = bool (*)(void*);
using WatchInvoker = bool (*)(void*, std::uint64_t*, std::int16_t*, bool*);

struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj) sub_140af2410(obj);
    }
};

// Inlined at every throw site of the original.
[[noreturn]] void ThrowInvalidArgument(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExceptionAllocGuard g{e};
        sub_140ac6080(e, what);
        g.obj = nullptr;
    }
    // typeinfo for std::invalid_argument, loaded through the pointer at 0x140d06aa0
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

// Inlined lua_pushcclosure(L, f, 1) tail (after the upvalue was pushed).
inline void CloseOverTop1(State* L, void* f) {
    auto* g = L->l_G;
    auto* cl = static_cast<CClosure1*>(sub_140992840(L, 0x30, 6));
    cl->tt = 0x26;                                  // LUA_VCCL
    cl->marked = g->currentwhite & 0x18;
    cl->next = g->allgc;
    g->allgc = cl;
    cl->nupvalues = 1;
    TValue* top = L->top;
    cl->f = f;
    cl->up_value = top[-1].value;
    cl->up_tt = top[-1].tt;
    top[-1].value = reinterpret_cast<std::uint64_t>(cl);
    top[-1].tt = 0x66;                              // ctb(LUA_VCCL)
    L->top = top;
    if (L->l_G->GCdebt > 0) sub_140995210(L);
}

inline void PushIntegerCClosure1(State* L, std::int64_t n, std::int32_t (*f)(State*)) {
    TValue* top = L->top;
    top->tt = 3;                                    // LUA_VNUMINT
    top->value = static_cast<std::uint64_t>(n);
    L->top = top + 1;
    CloseOverTop1(L, reinterpret_cast<void*>(f));
}

inline void PushBooleanCClosure1(State* L, bool b, std::int32_t (*f)(State*)) {
    TValue* top = L->top;
    top->tt = b ? 0x11 : 0x01;                      // LUA_VTRUE / LUA_VFALSE
    L->top = top + 1;
    CloseOverTop1(L, reinterpret_cast<void*>(f));
}

}  // namespace

// 0x140918c70: register the script API tables.  `full` selects the complete
// API (otherwise only `net` is registered).  Returns what the last
// lua_setfield clone left in rax.
std::uint64_t sub_140918c70(State* L, bool full) {
    sub_140980f90(L, 0);
    LuaReg net[4];
    net[0].name = "define";
    net[3].name = nullptr;
    net[0].func = reinterpret_cast<void*>(&sub_140912700);
    net[1].name = "on";
    net[3].func = nullptr;
    net[1].func = reinterpret_cast<void*>(&sub_1409113d0);
    net[2].name = "send";
    net[2].func = reinterpret_cast<void*>(&sub_1409117a0);
    sub_140987bc0(L, net);
    std::uint64_t r = sub_1409812d0(L, "net");
    if (!full) return r;
    sub_140980f90(L, 0);
    sub_140912650(L, "create", 0);
    sub_140912650(L, "set", 1);
    sub_140912650(L, "destroy", 2);
    sub_140912650(L, "patch", 3);
    sub_1409812d0(L, "ui");
    sub_140980f90(L, 0);
    sub_140912650(L, "state", 4);
    sub_140912650(L, "capture", 12);
    sub_140912650(L, "release", 13);
    sub_1409812d0(L, "input");
    sub_140980f90(L, 0);
    sub_140912650(L, "rect", 5);
    sub_140912650(L, "world_rect", 6);
    sub_140912650(L, "tile", 7);
    sub_140912650(L, "world_beam", 8);
    sub_1409812d0(L, "render");
    sub_140980f90(L, 0);
    sub_140912650(L, "platform", 9);
    sub_1409812d0(L, "physics");
    sub_140980f90(L, 0);
    sub_140912650(L, "register", 10);
    sub_140912650(L, "unregister", 11);
    PushIntegerCClosure1(L, 0, &sub_140914010);
    sub_1409812d0(L, "set_defaults");
    PushIntegerCClosure1(L, 1, &sub_140914010);
    sub_1409812d0(L, "reset_defaults");
    PushIntegerCClosure1(L, 2, &sub_140914010);
    sub_1409812d0(L, "insert");
    PushIntegerCClosure1(L, 3, &sub_140914010);
    sub_1409812d0(L, "remove_insertion");
    PushIntegerCClosure1(L, 4, &sub_140914010);
    sub_1409812d0(L, "inspect");
    sub_1409812d0(L, "dialog");
    sub_140980f90(L, 0);
    sub_140912650(L, "create", 14);
    sub_140912650(L, "set", 15);
    sub_140912650(L, "destroy", 16);
    sub_140912650(L, "profile", 27);
    sub_140980f90(L, 0);
    PushBooleanCClosure1(L, false, &sub_14091ef10);
    sub_1409812d0(L, "create");
    PushBooleanCClosure1(L, true, &sub_14091ef10);
    sub_1409812d0(L, "destroy");
    sub_1409812d0(L, "costume");
    sub_1409812d0(L, "avatar");
    sub_140980f90(L, 0);
    sub_140912650(L, "texture", 17);
    sub_140912650(L, "atlas", 18);
    sub_140912650(L, "close", 19);
    PushIntegerCClosure1(L, 0, &sub_140917040);
    sub_1409812d0(L, "font");
    sub_1409812d0(L, "asset");
    sub_140980f90(L, 0);
    PushIntegerCClosure1(L, 1, &sub_140917040);
    sub_1409812d0(L, "set_global");
    PushIntegerCClosure1(L, 2, &sub_140917040);
    sub_1409812d0(L, "reset_global");
    sub_1409812d0(L, "font");
    sub_140980f90(L, 0);
    sub_140912650(L, "create", 20);
    sub_140912650(L, "set", 21);
    sub_140912650(L, "destroy", 22);
    sub_140912650(L, "restart", 23);
    sub_1409812d0(L, "sprite");
    sub_140980f90(L, 0);
    sub_140912650(L, "button", 24);
    sub_140912650(L, "set", 25);
    sub_140912650(L, "destroy", 26);
    sub_1409812d0(L, "hud");
    sub_140980f90(L, 0);
    PushIntegerCClosure1(L, 0, &sub_14091bec0);
    sub_1409812d0(L, "create");
    PushIntegerCClosure1(L, 1, &sub_14091bec0);
    sub_1409812d0(L, "set");
    PushIntegerCClosure1(L, 2, &sub_14091bec0);
    sub_1409812d0(L, "get");
    PushIntegerCClosure1(L, 3, &sub_14091bec0);
    sub_1409812d0(L, "destroy");
    sub_1409812d0(L, "motion");
    sub_140980f90(L, 0);
    PushIntegerCClosure1(L, 0, &sub_14091c920);
    sub_140981160(L, L->top - 2, "view");
    PushIntegerCClosure1(L, 1, &sub_14091c920);
    sub_140981160(L, L->top - 2, "raycast");
    sub_1409812d0(L, "scene");
    sub_140980f90(L, 0);
    PushIntegerCClosure1(L, 0, &sub_14091df10);
    sub_1409812d0(L, "list");
    PushIntegerCClosure1(L, 1, &sub_14091df10);
    sub_1409812d0(L, "create");
    PushIntegerCClosure1(L, 2, &sub_14091df10);
    sub_1409812d0(L, "set");
    PushIntegerCClosure1(L, 3, &sub_14091df10);
    sub_1409812d0(L, "destroy");
    PushIntegerCClosure1(L, 4, &sub_14091df10);
    sub_1409812d0(L, "capabilities");
    sub_1409812d0(L, "nameplate");
    sub_140980f90(L, 0);
    PushIntegerCClosure1(L, 2, &sub_14091c920);
    sub_140981160(L, L->top - 2, "create");
    PushIntegerCClosure1(L, 3, &sub_14091c920);
    sub_140981160(L, L->top - 2, "set");
    PushIntegerCClosure1(L, 4, &sub_14091c920);
    sub_140981160(L, L->top - 2, "burst");
    PushIntegerCClosure1(L, 5, &sub_14091c920);
    sub_140981160(L, L->top - 2, "destroy");
    sub_1409812d0(L, "particles");
    sub_140980f90(L, 0);
    PushIntegerCClosure1(L, 6, &sub_14091c920);
    sub_140981160(L, L->top - 2, "play");
    PushIntegerCClosure1(L, 7, &sub_14091c920);
    sub_140981160(L, L->top - 2, "stop");
    sub_1409812d0(L, "audio");
    sub_140980f90(L, 0);
    PushIntegerCClosure1(L, 8, &sub_14091c920);
    sub_140981160(L, L->top - 2, "create");
    PushIntegerCClosure1(L, 9, &sub_14091c920);
    sub_140981160(L, L->top - 2, "set");
    PushIntegerCClosure1(L, 10, &sub_14091c920);
    sub_140981160(L, L->top - 2, "destroy");
    sub_1409812d0(L, "collider");
    sub_140980f90(L, 0);
    PushIntegerCClosure1(L, 0, &sub_14091b130);
    sub_140981160(L, L->top - 2, "snapshot");
    PushIntegerCClosure1(L, 1, &sub_14091b130);
    sub_140981160(L, L->top - 2, "claim");
    PushIntegerCClosure1(L, 2, &sub_14091b130);
    sub_140981160(L, L->top - 2, "release");
    PushIntegerCClosure1(L, 3, &sub_14091b130);
    sub_140981160(L, L->top - 2, "select");
    PushIntegerCClosure1(L, 4, &sub_14091b130);
    sub_140981160(L, L->top - 2, "buy");
    PushIntegerCClosure1(L, 5, &sub_14091b130);
    sub_140981160(L, L->top - 2, "back");
    PushIntegerCClosure1(L, 6, &sub_14091b130);
    sub_140981160(L, L->top - 2, "present");
    PushIntegerCClosure1(L, 7, &sub_14091b130);
    sub_140981160(L, L->top - 2, "frontend");
    sub_1409812d0(L, "store");
    sub_140980f90(L, 0);
    PushIntegerCClosure1(L, 0, &sub_140918140);
    sub_140981160(L, L->top - 2, "claim");
    PushIntegerCClosure1(L, 1, &sub_140918140);
    sub_140981160(L, L->top - 2, "release");
    PushIntegerCClosure1(L, 2, &sub_140918140);
    sub_140981160(L, L->top - 2, "state");
    PushIntegerCClosure1(L, 3, &sub_140918140);
    sub_140981160(L, L->top - 2, "back");
    PushIntegerCClosure1(L, 4, &sub_140918140);
    sub_140981160(L, L->top - 2, "set_name");
    PushIntegerCClosure1(L, 5, &sub_140918140);
    sub_140981160(L, L->top - 2, "select_category");
    PushIntegerCClosure1(L, 6, &sub_140918140);
    sub_140981160(L, L->top - 2, "join");
    PushIntegerCClosure1(L, 7, &sub_140918140);
    sub_140981160(L, L->top - 2, "set_chat_visible");
    return sub_1409812d0(L, "world_menu");
}

// 0x14091aca0: std::string from the string on top of the stack, length in
// [1, max_len].  Struct return: `result` is the hidden pointer in rcx.
RawString* sub_14091aca0(RawString* result, State* L, std::uint64_t max_len) {
    std::uint8_t t = L->top[-1].tt & 0xf;
    if (t == 0) ThrowInvalidArgument(GB_GP(const char, 0x140cd3700));  // "store string required"
    if (t != 4) ThrowInvalidArgument(GB_GP(const char, 0x140cd3700));
    std::uint64_t len = 0;
    const char* s = sub_1409805f0(L, -1, &len);
    if (len - 1 >= max_len) ThrowInvalidArgument(GB_GP(const char, 0x140cd3716));  // "store string length"
    char* p = result->local;
    result->p = p;
    if (s == nullptr) sub_140b71110();
    std::uint64_t cap = len;
    if (len > 0xf) {
        p = sub_140ad2550(result, &cap, 0);
        result->p = p;
        result->capacity = cap;
        memcpy(p, s, static_cast<std::uint32_t>(len));
    } else if (len == 1) {
        p[0] = s[0];
    } else {
        memcpy(p, s, static_cast<std::uint32_t>(len));
    }
    std::uint64_t n = cap;
    result->p[n] = 0;
    result->size = n;
    return result;
}

// 0x14091af40: validate a dense array (keys exactly 1..n, n - 1 < max_len, no
// metatable) at stack index `idx`; returns n.
std::uint64_t sub_14091af40(State* L, std::int32_t idx, std::uint64_t max_len) {
    std::int32_t i = idx;
    if (static_cast<std::uint32_t>(idx + 0xf4627) <= 0xf4627u)
        i = idx + static_cast<std::int32_t>((reinterpret_cast<std::uint8_t*>(L->top) -
                                             reinterpret_cast<std::uint8_t*>(L->ci->func)) >> 4);
    if (sub_140980160(L, i) != 5 || sub_140981060(L, i) != 0)
        ThrowInvalidArgument(GB_GP(const char, 0x140cd372a));  // "store dense array required"
    TValue* v = sub_14097fd40(L, i);
    std::uint8_t tt = v->tt;
    std::uint8_t vt = tt & 0x3f;
    std::uint64_t n;
    if (vt == 7) {
        n = GB_FIELD(std::uint64_t, v->value, 0x10);
    } else if ((tt & 0x38) != 0) {
        if (vt != 0x14) ThrowInvalidArgument(GB_GP(const char, 0x140cd3745));  // "store array size"
        n = GB_FIELD(std::uint64_t, v->value, 0x10);
    } else if (vt == 4) {
        n = GB_FIELD(std::uint8_t, v->value, 0xb);
    } else {
        if (vt != 5) ThrowInvalidArgument(GB_GP(const char, 0x140cd3745));
        n = sub_1409ac040(reinterpret_cast<void*>(v->value));
    }
    if (n - 1 >= max_len) ThrowInvalidArgument(GB_GP(const char, 0x140cd3745));
    TValue* top = L->top;
    std::uint64_t count = 0;
    top->tt = 0;                                    // lua_pushnil
    TValue* p = top + 1;
    for (;;) {
        L->top = p;
        if (sub_140983050(L, i) == 0) break;
        TValue* t2 = L->top;
        if (t2[-2].tt != 3) ThrowInvalidArgument(GB_GP(const char, 0x140cd3756));  // "store dense array keys"
        std::int64_t key = static_cast<std::int64_t>(t2[-2].value);
        if (key <= 0) ThrowInvalidArgument(GB_GP(const char, 0x140cd3756));
        if (n < static_cast<std::uint64_t>(key)) ThrowInvalidArgument(GB_GP(const char, 0x140cd3756));
        ++count;
        p = t2 - 1;                                 // lua_pop(L, 1)
        if (!(L->tbclist < p)) p = sub_140996e20(L, p, 0);
    }
    if (count != n) ThrowInvalidArgument(GB_GP(const char, 0x140cd376d));  // "store array hole"
    return count;
}

// 0x14091fbe0: drop.watch(owner, block, generation, item[, enabled]).
std::int32_t sub_14091fbe0(State* L) {
    std::int64_t nargs = (reinterpret_cast<std::uint8_t*>(L->top) -
                          (reinterpret_cast<std::uint8_t*>(L->ci->func) + 0x10)) >> 4;
    if (static_cast<std::uint32_t>(static_cast<std::int32_t>(nargs) - 4) > 1u)
        return sub_140983470(L, GB_GP(const char, 0x140cd47e0));
    std::uint8_t* self = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(L) - 8);
    bool enabled = true;
    std::uint64_t key[3];   // owner, block, generation (contiguous, passed by address)
    key[0] = static_cast<std::uint64_t>(sub_1408f9700(L, 1, 0x7fffffffffffffffll));
    key[1] = static_cast<std::uint64_t>(sub_1408f9700(L, 2, 0x7fffffffffffffffll));
    key[2] = static_cast<std::uint64_t>(sub_1408f9700(L, 3, 0x7fffffffffffffffll));
    std::int16_t item = static_cast<std::int16_t>(sub_1408f9700(L, 4, 0xffff));
    if (static_cast<std::int32_t>(nargs) == 5) {
        if (sub_140980160(L, 5) != 1) return sub_140983470(L, GB_GP(const char, 0x140cd4820));
        TValue* v = L->ci->func + 5;
        if (!(v < L->top)) v = &L->l_G->nilvalue;
        std::uint8_t t = v->tt;
        enabled = false;
        if (t != 1) enabled = (t & 0xf) != 0;
    }
    if (GB_FIELD(std::uint8_t, self, 0x2d8) == 0 || GB_FIELD(void*, self, 0x2f0) == nullptr)
        return sub_140983470(L, GB_GP(const char, 0x140cd4848));  // "drop watch service unavailable"

    // std::map<uint64_t, Watch> header at self+0x308 (root +0x310): lower_bound(block).
    std::uint8_t* header = self + 0x308;
    std::uint8_t* node = header;
    std::uint8_t* x = GB_FIELD(std::uint8_t*, self, 0x310);
    bool found = false;
    if (x != nullptr) {
        do {
            if (GB_FIELD(std::uint64_t, x, 0x20) < key[1]) {
                x = GB_FIELD(std::uint8_t*, x, 0x18);
            } else {
                node = x;
                x = GB_FIELD(std::uint8_t*, x, 0x10);
            }
        } while (x != nullptr);
        found = header != node && !(key[1] < GB_FIELD(std::uint64_t, node, 0x20));
    }
    if (!found) node = header;

    // std::function<bool()> predicate at self+0xc8; an exception counts as false.
    if (GB_FIELD(void*, self, 0xd8) != nullptr) {
        bool ok;
        try {
            ok = GB_FIELD(PredInvoker, self, 0xe0)(self + 0xc8);
        } catch (...) {
            ok = false;
        }
        if (!ok || header == node) goto push_false;
    } else if (!found) {
        goto push_false;
    }
    if (GB_FIELD(std::uint64_t, node, 0x28) != key[0] ||
        GB_FIELD(std::uint64_t, node, 0x30) != key[1] ||
        GB_FIELD(std::uint64_t, node, 0x38) != key[2] ||
        !sub_1408fa370(self, GB_FIELD(std::uint64_t, node, 0x60)))
        goto push_false;
    {
        std::uint64_t reads = GB_FIELD(std::uint64_t, self, 0x110);
        if (reads > 0x1f) return sub_140983470(L, GB_GP(const char, 0x140cd4867));  // "native read budget exceeded"
        std::uint64_t total = GB_FIELD(std::uint64_t, self, 0x7a8);
        if (total > 0x3f) return sub_140983470(L, GB_GP(const char, 0x140cd4867));
        GB_FIELD(std::uint64_t, self, 0x110) = reads + 1;
        GB_FIELD(std::uint64_t, self, 0x7a8) = total + 1;
        bool r;
        try {
            // std::function<bool(const Key&, const uint16_t&, const bool&)> at self+0x2e0
            if (GB_FIELD(void*, self, 0x2f0) == nullptr) sub_140b99cb0();
            r = GB_FIELD(WatchInvoker, self, 0x2f8)(
                self + 0x2e0, key, &item, &enabled);
        } catch (...) {
            return sub_140983470(L, GB_GP(const char, 0x140cd4883));  // "drop watch failed"
        }
        TValue* top = L->top + 1;
        top[-1].tt = r ? 0x11 : 0x01;
        L->top = top;
        return 1;
    }
push_false:
    {
        TValue* top = L->top;
        top->tt = 1;
        L->top = top + 1;
        return 1;
    }
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140918c70, gt::lua_bridge::sub_140918c70)
GB_HOOK(0x14091aca0, gt::lua_bridge::sub_14091aca0)
GB_HOOK(0x14091af40, gt::lua_bridge::sub_14091af40)
GB_HOOK(0x14091fbe0, gt::lua_bridge::sub_14091fbe0)
