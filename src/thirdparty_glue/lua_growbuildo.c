/* lua_growbuildo.c - Growbuildo-specific code found among the original Lua
 * functions (work/libraries.json lists both as "lua"; neither has a Lua 5.4.8
 * counterpart).  See third_party/lua-SWAP.md and patches/lua.patch.
 *
 * Both are lua_CFunctions of the client's "managed task" scheduler.  The
 * original was written against the public Lua API; GCC's LTO inlined
 * lua_yield / lua_resume (with luaD_rawrunprotected, resume, precover,
 * luaD_seterrorobj) into them, which is why they referenced Lua internals.
 * They are translated here against that public API - the same 5.4.8 code the
 * original inlined - and hooked like every other converted function.
 *
 * Client state reached through lua_getextraspace(L) (LUA_EXTRASPACE ==
 * sizeof(void*), stock luaconf.h; the original reads *(L - 8)):
 *   +0x618  int64            clock used for deadlines ("now")
 *   +0x6d8  std::map<uint64,  _Rb_tree header (root pointer at +0x6e0);
 *           ManagedTask>      node: +0x20 key, +0x28 lua_State* (task thread),
 *                             +0x40 int64 deadline
 *   +0x700  uint64            id of the task being run
 *   +0x710  uint8             "task sleep requested" flag
 *   +0x748  pointer           non-null while module initialization runs
 *
 * This file is #included by lua_upstream.cpp (one C++ translation unit with
 * the pristine sources).  Compiled on its own (build.py compiles every src .c
 * file) it is intentionally empty.
 */
#if defined(GB_LUA_UNITY) && defined(__cplusplus)

#include <cstdint>

namespace gb_lua_growbuildo {

#define GB_AT(T, base, off) (*reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(base) + (off)))

/* std::map<uint64_t, ManagedTask>::find as inlined by the original
 * (lower_bound walk, then !(key < node.key)); returns nullptr for end(). */
static unsigned char* managed_task_find(unsigned char* app) {
    unsigned char* header = app + 0x6d8;
    unsigned char* x = GB_AT(unsigned char*, app, 0x6e0);
    if (x == nullptr) return nullptr;
    const std::uint64_t key = GB_AT(std::uint64_t, app, 0x700);
    unsigned char* y = header;
    while (x != nullptr) {
        if (GB_AT(std::uint64_t, x, 0x20) < key) {
            x = GB_AT(unsigned char*, x, 0x18);
        } else {
            y = x;
            x = GB_AT(unsigned char*, x, 0x10);
        }
    }
    if (y == header || key < GB_AT(std::uint64_t, y, 0x20)) return nullptr;
    return y;
}

/* 0x140910580 (address stored in .rdata 0x140d05580): task sleep(delay). */
static int task_sleep(lua_State* L) {
    if (lua_gettop(L) == 1 && lua_isinteger(L, 1)) {
        unsigned char* app = *static_cast<unsigned char**>(lua_getextraspace(L));
        if (lua_tointeger(L, 1) >= 0) {
            unsigned char* node = managed_task_find(app);
            if (node != nullptr && GB_AT(lua_State*, node, 0x28) == L && lua_isyieldable(L) &&
                GB_AT(void*, app, 0x748) == nullptr) {
                const std::uint64_t delay = static_cast<std::uint64_t>(lua_tointeger(L, 1));
                const std::int64_t now = GB_AT(std::int64_t, app, 0x618);
                if (0x7fffffffffffffffull - static_cast<std::uint64_t>(now) < delay)
                    return luaL_error(L, "task deadline out of range");
                GB_AT(std::int64_t, node, 0x40) = static_cast<std::int64_t>(delay + static_cast<std::uint64_t>(now));
                GB_AT(unsigned char, app, 0x710) = 1;
                return lua_yield(L, 0);
            }
            return luaL_error(L, "task sleep requires a managed yieldable task outside module initialization");
        }
    }
    return luaL_error(L, "task sleep requires a nonnegative integer delay");
}

/* 0x140910740 (pushed by 0x1409391d0 @0x140939dff, run through the
 * protected-call helper 0x140935bd0): resume the current managed task. */
static int task_resume(lua_State* L) {
    unsigned char* app = *static_cast<unsigned char**>(lua_getextraspace(L));
    unsigned char* node = managed_task_find(app);
    if (node == nullptr) return luaL_error(L, "managed task missing");
    lua_State* co = GB_AT(lua_State*, node, 0x28);
    int nres;
    int status = lua_resume(co, L, 0, &nres);
    if (status == LUA_YIELD) {
        if (nres != 0 || GB_AT(unsigned char, app, 0x710) != 1)
            return luaL_error(L, "unexpected managed task yield");
        return 0;
    }
    if (status == LUA_OK) return 0;
    const char* msg = "non-string Lua task error";
    if (lua_type(co, -1) == LUA_TSTRING) msg = lua_tolstring(co, -1, NULL);
    luaL_traceback(L, co, msg, 1);
    return lua_error(L);
}

#undef GB_AT

}  // namespace gb_lua_growbuildo

GB_HOOK(0x140910580, gb_lua_growbuildo::task_sleep)
GB_HOOK(0x140910740, gb_lua_growbuildo::task_resume)

#endif
