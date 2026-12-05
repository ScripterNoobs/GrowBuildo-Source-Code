// tools/lua_probe/probe.cpp - in-process Lua differential probe (debug overlay,
// never part of src/).  tools/lua_probe/run.py compiles it with
// `build.py --extra-src` into two probe images:
//   A  the normal tree (GB_LUA_SWAP=1): the original Lua entries are hooked to
//      the pristine Lua 5.4.8 build (src/thirdparty_glue/lua_upstream.cpp);
//   B  the same tree with every Lua hook of third_party/lua-map.tsv (and the two
//      Growbuildo task hooks) listed in the disable file: the ORIGINAL image
//      Lua code runs.
// The probe replaces the argv comparison helper 0x140076850 (same semantics
// as gt::ui::StringEqCStr); when main() compares an argument equal to
// "--smoke-test", it runs probe.lua through the original Lua ENTRY POINTS
// (sub_<va>, so A and B differ only in which Lua implementation answers),
// writes the script's result to stdout and exits.  The texts of A and B must be
// identical.
#include <gb/hook.hpp>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

extern "C" {
[[noreturn]] void _exit(int);
// original entries (third_party/lua-map.tsv, kind hooked-entry)
void* sub_1409a37f0(void* (*alloc)(void*, void*, size_t, size_t), void* ud);              // lua_newstate
void sub_140987d80(void* L, const char* modname, int (*openf)(void*));                    // luaL_requiref(..,1)
int sub_140987c90(void*);                                                                // luaopen_base
int sub_1409988e0(void*);                                                                // luaopen_math
int sub_1409a9210(void*);                                                                // luaopen_table
int sub_1409a9240(void*);                                                                // luaopen_string
int sub_1409aab80(void*);                                                                // luaopen_utf8
void sub_14097fe70(void* L, int idx);                                                    // lua_settop
int sub_140981c90(void* L, const char* (*reader)(void*, void*, size_t*), void* data,
                  const char* chunkname, const char* mode);                              // lua_load
const char* sub_14097f2c0(void* L, void* ud, size_t* size);                              // getS
void sub_1409818b0(void* L, void* ud);                                                   // f_call
const char* sub_1409805f0(void* L, int idx, size_t* len);                                // lua_tolstring
}

#include "probe_script.inc"  // static const char kProbeLua[] (generated from probe.lua)

namespace gb_lua_probe {

static void* alloc(void*, void* ptr, size_t, size_t nsize) {
    if (nsize == 0) {
        std::free(ptr);
        return nullptr;
    }
    return std::realloc(ptr, nsize);
}

struct LoadS { const char* s; size_t size; };
struct CallS { void* func; int nresults; };
struct LongJmp { LongJmp* previous; int b; volatile int status; };  // lua_longjmp (C++ mode)
static_assert(sizeof(LongJmp) == 16 && offsetof(LongJmp, status) == 12, "lua_longjmp");

#define AT(T, p, off) (*reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(p) + (off)))

// luaD_rawrunprotected (inlined into app code in the original): errorJmp at
// L+0x58, nCcalls at L+0xb0; errors are a C++ throw of lua_longjmp*.
static int run_protected(void* L, void* ud) {
    const std::uint32_t old_ncalls = AT(std::uint32_t, L, 0xb0);
    LongJmp lj;
    lj.status = 0;
    lj.previous = AT(LongJmp*, L, 0x58);
    AT(LongJmp*, L, 0x58) = &lj;
    try {
        sub_1409818b0(L, ud);
    } catch (...) {
        if (lj.status == 0) lj.status = -1;
    }
    AT(LongJmp*, L, 0x58) = lj.previous;
    AT(std::uint32_t, L, 0xb0) = old_ncalls;
    return lj.status;
}

static void out(const char* s, size_t n) {
    std::fwrite(s, 1, n, stdout);
}
static void outs(const char* s) { out(s, std::strlen(s)); }

[[noreturn]] static void run() {
    void* L = sub_1409a37f0(&alloc, nullptr);
    if (L == nullptr) {
        outs("LUAPROBE newstate failed\n");
        std::fflush(stdout);
        _exit(3);
    }
    sub_140987d80(L, "_G", &sub_140987c90);
    sub_14097fe70(L, -2);
    sub_140987d80(L, "math", &sub_1409988e0);
    sub_14097fe70(L, -2);
    sub_140987d80(L, "table", &sub_1409a9210);
    sub_14097fe70(L, -2);
    sub_140987d80(L, "string", &sub_1409a9240);
    sub_14097fe70(L, -2);
    sub_140987d80(L, "utf8", &sub_1409aab80);
    sub_14097fe70(L, -2);

    LoadS ls{kProbeLua, sizeof(kProbeLua) - 1};
    int st = sub_140981c90(L, &sub_14097f2c0, &ls, "=probe", nullptr);
    if (st == 0) {
        CallS c{AT(unsigned char*, L, 0x10) - 16, 1};  // func = L->top - 1, one result
        st = run_protected(L, &c);
    }
    size_t len = 0;
    const char* s = sub_1409805f0(L, -1, &len);
    outs("LUAPROBE BEGIN status=");
    const char buf[3] = {static_cast<char>('0' + (st & 7)), '\n', 0};  // LUA_OK..LUA_ERRERR = 0..5
    outs(buf);
    if (s != nullptr) out(s, len);
    else outs("(non-string result)");
    outs("\nLUAPROBE END\n");
    std::fflush(stdout);
    _exit(0);
}

// 0x140076850: std::string == const char* (gt::ui::StringEqCStr).
static bool string_eq_cstr(const std::uint64_t* str, const char* cs) {
    const std::uint64_t n = str[1];
    if (n != std::strlen(cs)) return false;
    const bool eq = n == 0 || std::memcmp(reinterpret_cast<const char*>(str[0]), cs, n) == 0;
    if (eq && std::strcmp(cs, "--smoke-test") == 0) run();
    return eq;
}

}  // namespace gb_lua_probe

// Own record name: the tree's gt-0022.cpp already defines gb_hook_0x140076850;
// build.py lets an --extra-src overlay record replace a same-VA hook.
extern "C" __attribute__((used, section(".gbhook"))) const ::gb::HookRec gb_luaprobe_0x140076850 = {
    0x140076850ull, ::gb::hook_kind(&gb_lua_probe::string_eq_cstr), GB_HOOK_MAGIC,
    reinterpret_cast<const void*>(&gb_lua_probe::string_eq_cstr), 0};
