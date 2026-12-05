// gt-0525 (lua_bridge part) — small Lua 5.4 runtime helpers of the client
// scripting host: an extraspace-backed integer push, the instruction-budget
// count hook, the budgeted lua_Alloc, a resource counter sum, entity
// integer/number argument readers that throw std::invalid_argument, a
// 3-std::string record destructor and std::function<bool()> gate checks.
//
// layout (Lua 5.4): lua_State +0x10 top, +0x18 l_G, +0x20 ci (ci->func at +0);
//   TValue {value 8, tt 1} stride 0x10; global_State +0x50 nilvalue;
//   TString +0xb shrlen (0xff = long), +0x10 u.lnglen, +0x18 contents.
// layout: *(L - 8) (lua_getextraspace) = host context: +0x618 int value,
//   +0x628 budget, +0x630 nested budget, +0x638 exceeded flag, +0x639 nested
//   mode, +0x798 executed-instruction counter.
// layout: lua_Alloc ud: +0x40 limit, +0x600 bytes in use, +0x608 peak.
#include <cstdint>
#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void free(void* p);                                        // CRT import thunk 0x1409e15b8
void* realloc(void* p, std::uint64_t n);                   // CRT import thunk 0x1409e15c8
[[noreturn]] void sub_140983470(void* L, const char* fmt, ...);   // luaL_error
std::int64_t sub_140980380(void* L, int idx);              // lua_tointeger (2-arg form)
int sub_140980160(void* L, int idx);                       // lua_type
std::uint64_t sub_14099a650(const char* s, void* out_tv);  // luaO_str2num
void* sub_140af2120(std::uint64_t size);                   // __cxa_allocate_exception
void sub_140af2410(void* e);                               // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);           // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                            // ~invalid_argument
void sub_140af1ff0(void* p, std::uint64_t size);           // operator delete(void*, size_t)
int sub_14097fe50(void* L);                                // lua_gettop
int sub_140981060(void* L, int idx);                       // lua_getmetatable (pushes when present)
void sub_140980990(void* L);                               // lua_pushnil
int sub_140983050(void* L, int idx);                       // lua_next
const char* sub_140980720(void* L, std::uint64_t* len);    // lua_tolstring(L, -2, &len) (constprop)
int sub_1406334d0(const void* a, const void* b);           // std::string_view compare
void sub_14097ff40(void* L);                               // lua_pop(L, 1) (constprop)
void sub_140980a30(void* L, const char* s);                // lua_pushstring
int sub_140980db0(void* L, int idx);                       // lua_rawget
int sub_140987120(void* L);                                // luaL_ref (constprop)
std::uint64_t sub_1408f90b0(void* ctx);                    // resource counter sum
}

namespace gt::lua_bridge {

namespace {

template <class T>
inline T& At(void* base, std::uint64_t off)
{
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + off);
}

// Releases an allocated exception if its constructor throws (cleanup pad).
struct ExcGuard {
    void* e;
    ~ExcGuard()
    {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowInvalidArgument(const char* msg)
{
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140ac6080(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// index2value as inlined in these readers: idx <= 0 -> top - 1.
inline std::uint8_t* ArgValue(void* L, int idx)
{
    std::uint8_t* top = At<std::uint8_t*>(L, 0x10);
    std::uint8_t* o = top - 0x10;
    if (idx > 0) {
        o = *At<std::uint8_t**>(L, 0x20) + (static_cast<std::uint64_t>(static_cast<std::uint32_t>(idx)) << 4);
        if (o >= top) o = At<std::uint8_t*>(L, 0x18) + 0x50;
    }
    return o;
}

// std::function<bool()> stored at base+off: manager at +0x10, invoker at +0x18.
inline bool CallFunctionNoThrow(std::uint8_t* fn, bool& ok)
{
    try {
        ok = reinterpret_cast<bool (*)(void*)>(At<void*>(fn, 0x18))(fn);
        return true;
    } catch (...) {
        return false;
    }
}

}  // namespace

// 0x1408f8240: lua_CFunction returning the context integer at +0x618.
int sub_1408f8240(void* L)
{
    std::int64_t v = At<std::int64_t>(At<void*>(L, static_cast<std::uint64_t>(-8)), 0x618);
    std::uint8_t* top = At<std::uint8_t*>(L, 0x10) + 0x10;
    top[-8] = 3;                                   // LUA_VNUMINT
    *reinterpret_cast<std::int64_t*>(top - 0x10) = v;
    At<std::uint8_t*>(L, 0x10) = top;
    return 1;
}

// 0x1408f8e90: lua_Hook (count) enforcing the instruction budget.
void sub_1408f8e90(void* L, void* /*ar*/)
{
    std::uint8_t* c = At<std::uint8_t*>(L, static_cast<std::uint64_t>(-8));
    std::int64_t budget = At<std::int64_t>(c, 0x628);
    if (budget != 0) {
        if (c[0x639] == 0) {
            At<std::int64_t>(c, 0x798) += 1;
            At<std::int64_t>(c, 0x628) = budget - 1;
            return;
        }
        if (At<std::int64_t>(c, 0x630) != 0) {
            At<std::int64_t>(c, 0x798) += 1;
            At<std::int64_t>(c, 0x628) = budget - 1;
            At<std::int64_t>(c, 0x630) -= 1;
            return;
        }
    }
    c[0x638] = 1;
    sub_140983470(L, GB_GP(const char, 0x140ccebfa));   // "instruction budget exceeded"
}

// 0x1408f8f40: lua_Alloc with a byte limit and peak tracking.
void* sub_1408f8f40(void* ud, void* ptr, std::uint64_t osize, std::uint64_t nsize)
{
    std::uint64_t old = 0;
    if (ptr != nullptr) old = osize;
    if (nsize == 0) {
        free(ptr);
        At<std::uint64_t>(ud, 0x600) -= old;
        return nullptr;
    }
    if (At<std::uint64_t>(ud, 0x40) + old - At<std::uint64_t>(ud, 0x600) < nsize) return nullptr;
    void* r = realloc(ptr, nsize);
    if (r != nullptr) {
        std::uint64_t peak = At<std::uint64_t>(ud, 0x608);
        std::uint64_t used = nsize + At<std::uint64_t>(ud, 0x600) - old;
        At<std::uint64_t>(ud, 0x600) = used;
        if (peak < used) peak = used;
        At<std::uint64_t>(ud, 0x608) = peak;
    }
    return r;
}

// 0x1408f90b0: sum of eight counters, (+0x438 != 0) and the number of the four
// int32 slots at +0x5cc that are not -2.
std::uint64_t sub_1408f90b0(void* self)
{
    std::uint64_t r = At<std::uint64_t>(self, 0x668) + At<std::uint64_t>(self, 0x698)
                    + At<std::uint64_t>(self, 0x6f8) + At<std::uint64_t>(self, 0x590)
                    + At<std::uint64_t>(self, 0x3c8) + At<std::uint64_t>(self, 0x530)
                    + At<std::uint64_t>(self, 0x548) + At<std::uint64_t>(self, 0x550);
    r += (At<std::uint64_t>(self, 0x438) != 0) ? 1u : 0u;
    std::uint64_t n = 0;
    for (int i = 0; i < 4; ++i)
        n += (At<std::int32_t>(self, 0x5cc + 4 * i) != -2) ? 1u : 0u;
    return r + n;
}

// 0x1408f9150: lua_CFunction registering the fishing provider table
// {api = 1, start, input, tick, cancel}; stores luaL_ref handles at +0x5cc.
int sub_1408f9150(void* L)
{
    std::uint8_t* c = At<std::uint8_t*>(L, static_cast<std::uint64_t>(-8));
    if (c[0x5c9] == 0 || At<std::uint64_t>(c, 0x788) != 0 || c[0x5ca] != 0)
        sub_140983470(L, GB_GP(const char, 0x140ccec40));   // "fishing provider registration is initializer-only and unique"
    if (c[0x5c8] == 0) sub_140983470(L, GB_GP(const char, 0x140ccec80));   // "fishing registration service unavailable"
    if (At<std::uint64_t>(c, 0x5b8) == 0) sub_140983470(L, GB_GP(const char, 0x140cceca9));   // "fishing service unavailable"
    std::uint64_t first = At<std::uint64_t>(c, 0x788);   // 0 here
    if (sub_14097fe50(L) != 1 || sub_140980160(L, 1) != 5 || sub_140981060(L, 1) != 0)
        sub_140983470(L, GB_GP(const char, 0x140ccecc8));   // "fishing provide requires a plain table"
    int count = 0;
    sub_140980990(L);
    struct StrView {
        std::uint64_t len;
        const char* ptr;
    };
    while (sub_140983050(L, 1) != 0) {
        if (sub_140980160(L, -2) != 4)
            sub_140983470(L, GB_GP(const char, 0x140ccecf0));   // "invalid fishing provider field"
        std::uint64_t len = 0;
        const char* key = sub_140980720(L, &len);
        StrView k{len, key};
        StrView want;
        bool callback = false;
        if (len == 3) {
            want = {3, GB_GP(const char, 0x140cced0f)};   // "api"
            if (sub_1406334d0(&k, &want) != 0)
                sub_140983470(L, GB_GP(const char, 0x140cced60));   // "invalid fishing provider callback"
            std::uint8_t* top = At<std::uint8_t*>(L, 0x10);
            if (top[-8] != 3 || sub_140980380(L, -1) != 1)
                sub_140983470(L, GB_GP(const char, 0x140cced30));   // "fishing provider api must be integer one"
        } else if (len == 5) {
            want = {5, GB_GP(const char, 0x140cced13)};   // "start"
            if (sub_1406334d0(&k, &want) == 0) {
                callback = true;
            } else {
                k = {5, key};
                want = {5, GB_GP(const char, 0x140cced19)};   // "input"
                if (sub_1406334d0(&k, &want) != 0)
                    sub_140983470(L, GB_GP(const char, 0x140cced60));
                callback = true;
            }
        } else if (len == 4) {
            want = {4, GB_GP(const char, 0x140cced1f)};   // "tick"
            if (sub_1406334d0(&k, &want) != 0)
                sub_140983470(L, GB_GP(const char, 0x140cced60));
            callback = true;
        } else if (len == 6) {
            want = {6, GB_GP(const char, 0x140cced24)};   // "cancel"
            if (sub_1406334d0(&k, &want) != 0)
                sub_140983470(L, GB_GP(const char, 0x140cced60));
            callback = true;
        } else {
            sub_140983470(L, GB_GP(const char, 0x140cced60));
        }
        if (callback && sub_140980160(L, -1) != 6)
            sub_140983470(L, GB_GP(const char, 0x140cced60));
        ++count;
        sub_14097ff40(L);
    }
    if (count != 5) sub_140983470(L, GB_GP(const char, 0x140cced88));   // "fishing provider needs all four callbacks and api"
    std::uint64_t used = sub_1408f90b0(c);
    if (At<std::uint64_t>(c, 0x58) < At<std::uint64_t>(c, 0x778) + 4 - At<std::uint64_t>(c, 0x780) + used)
        sub_140983470(L, GB_GP(const char, 0x140ccedba));   // "resource budget exceeded"
    const char* names[4] = {GB_G(const char* const, 0x140ccf8d0), GB_GP(const char, 0x140cced19),
                            GB_G(const char* const, 0x140ccf8d8), GB_GP(const char, 0x140cced24)};
    std::uint64_t i = first;
    do {
        sub_140980a30(L, names[i]);
        sub_140980db0(L, 1);
        At<std::int32_t>(c, 0x5cc + 4 * i) = sub_140987120(L);
        ++i;
    } while (i != 4);
    c[0x5ca] = 1;
    std::uint8_t* top = At<std::uint8_t*>(L, 0x10) + 0x10;
    top[-8] = 0x11;   // LUA_VTRUE
    At<std::uint8_t*>(L, 0x10) = top;
    return 1;
}

// 0x1408f9620: integer argument within [lo, hi] (unsigned compare).
std::uint64_t sub_1408f9620(void* L, int idx, std::uint64_t lo, std::uint64_t hi)
{
    if (ArgValue(L, idx)[8] != 3 || sub_140980380(L, idx) < 0)
        ThrowInvalidArgument(GB_GP(const char, 0x140ccedd3));   // "entity integer required"
    std::uint64_t v = static_cast<std::uint64_t>(sub_140980380(L, idx));
    if (v < lo || hi < v)
        ThrowInvalidArgument(GB_GP(const char, 0x140ccedeb));   // "entity integer outside range"
    return v;
}

// 0x1408f9700: integer argument within [1, count].
std::uint64_t sub_1408f9700(void* L, int idx, std::uint64_t count)
{
    if (ArgValue(L, idx)[8] != 3 || sub_140980380(L, idx) < 0)
        ThrowInvalidArgument(GB_GP(const char, 0x140ccedd3));   // "entity integer required"
    std::uint64_t v = static_cast<std::uint64_t>(sub_140980380(L, idx));
    if (v - 1 >= count)
        ThrowInvalidArgument(GB_GP(const char, 0x140ccedeb));   // "entity integer outside range"
    return v;
}

// 0x1408f97d0: finite number argument (inlined lua_tonumberx).
double sub_1408f97d0(void* L, int idx)
{
    if (sub_140980160(L, idx) != 3)
        ThrowInvalidArgument(GB_GP(const char, 0x140ccee08));   // "entity number required"
    std::uint8_t* o = ArgValue(L, idx);
    std::uint8_t tt = o[8];
    double d;
    if (tt == 0x13) {
        d = *reinterpret_cast<double*>(o);
    } else if (tt == 3) {
        return static_cast<double>(*reinterpret_cast<std::int64_t*>(o));
    } else {
        if ((tt & 0xf) != 4) return 0.0;
        std::uint8_t* ts = *reinterpret_cast<std::uint8_t**>(o);
        struct {
            std::uint64_t value;
            std::uint8_t tt;
        } v;
        v.value = 0;
        std::uint64_t n = sub_14099a650(reinterpret_cast<const char*>(ts + 0x18), &v);
        std::uint8_t sl = ts[0xb];
        std::uint64_t len1 = (sl == 0xff) ? At<std::uint64_t>(ts, 0x10) + 1
                                          : static_cast<std::uint8_t>(sl + 1);
        if (n != len1) return 0.0;
        if (v.tt == 3) return static_cast<double>(static_cast<std::int64_t>(v.value));
        __builtin_memcpy(&d, &v.value, 8);
    }
    if (!(__builtin_fabs(d) <= GB_G(const double, 0x140ccf8c0)))   // DBL_MAX
        ThrowInvalidArgument(GB_GP(const char, 0x140ccee1f));   // "entity number must be finite"
    return d;
}

// 0x1408fa2c0: destructor of three adjacent std::string (+0x48, +0x20, +0x00).
void sub_1408fa2c0(std::uint8_t* self)
{
    if (At<std::uint8_t*>(self, 0x48) != self + 0x58)
        sub_140af1ff0(At<void*>(self, 0x48), At<std::uint64_t>(self, 0x58) + 1);
    if (At<std::uint8_t*>(self, 0x20) != self + 0x30)
        sub_140af1ff0(At<void*>(self, 0x20), At<std::uint64_t>(self, 0x30) + 1);
    if (At<std::uint8_t*>(self, 0) != self + 0x10)
        sub_140af1ff0(At<void*>(self, 0), At<std::uint64_t>(self, 0x10) + 1);
}

// 0x1408fa330: optional std::function<bool()> at +0xc8; empty -> true,
// exception -> false.
bool sub_1408fa330(std::uint8_t* self)
{
    if (At<void*>(self, 0xd8) == nullptr) return true;
    bool r;
    if (!CallFunctionNoThrow(self + 0xc8, r)) return false;
    return r;
}

// 0x1408fa370: gate check then walk a chain of std::map<uint64,{next,
// std::function<bool()>}> entries (header at +0x758) starting at key.
bool sub_1408fa370(std::uint8_t* self, std::uint64_t key)
{
    std::int32_t mode = At<std::int32_t>(self, 0x5f8);
    if (mode != 1) {
        if (mode != 0) return false;
        if (At<std::uint64_t>(self, 0x5f0) == 0) return false;
    }
    if (At<void*>(self, 0xd8) != nullptr) {
        bool r;
        if (!CallFunctionNoThrow(self + 0xc8, r)) return false;
        if (!r) return false;
    }
    std::uint8_t* header = self + 0x758;
    while (key != 0) {
        std::uint8_t* x = At<std::uint8_t*>(self, 0x760);
        if (x == nullptr) return false;
        std::uint8_t* y = header;
        do {
            std::uint8_t* left = At<std::uint8_t*>(x, 0x10);
            std::uint8_t* right = At<std::uint8_t*>(x, 0x18);
            if (At<std::uint64_t>(x, 0x20) < key) {
                x = right;
            } else {
                y = x;
                x = left;
            }
        } while (x != nullptr);
        if (y == header || key < At<std::uint64_t>(y, 0x20)) return false;
        if (At<void*>(y, 0x40) != nullptr) {
            bool r;
            if (!CallFunctionNoThrow(y + 0x30, r)) return false;
            if (!r) return false;
        }
        key = At<std::uint64_t>(y, 0x28);
    }
    return true;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x1408f8240, gt::lua_bridge::sub_1408f8240)
GB_HOOK(0x1408f8e90, gt::lua_bridge::sub_1408f8e90)
GB_HOOK(0x1408f8f40, gt::lua_bridge::sub_1408f8f40)
GB_HOOK(0x1408f90b0, gt::lua_bridge::sub_1408f90b0)
GB_HOOK(0x1408f9150, gt::lua_bridge::sub_1408f9150)
GB_HOOK(0x1408f9620, gt::lua_bridge::sub_1408f9620)
GB_HOOK(0x1408f9700, gt::lua_bridge::sub_1408f9700)
GB_HOOK(0x1408f97d0, gt::lua_bridge::sub_1408f97d0)
GB_HOOK(0x1408fa2c0, gt::lua_bridge::sub_1408fa2c0)
GB_HOOK(0x1408fa330, gt::lua_bridge::sub_1408fa330)
GB_HOOK(0x1408fa370, gt::lua_bridge::sub_1408fa370)
