// gt-0546 (batch 545): Lua 5.4 C-API clones compiled into the client (LTO
// specialisations of lua_gettop/lua_checkstack/lua_pushvalue/lua_type/
// lua_isinteger/lua_tonumberx/lua_tointegerx/lua_toboolean/lua_tolstring/
// lua_pushnil/lua_pushinteger) and helpers of the Lua-side "instance" value
// decoder (variant Value copy, map<string,Value> erase, instance request
// validation).  Translated 1:1 from text/chunks/1409787f0.asm; Hex-Rays used
// as a hint only.  Index resolution (index2value) is inlined in every API
// clone of the original; IndexToValue below reproduces it exactly.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/libswap.h>
#include <gb/orig.hpp>
#include "../../include_pending/batch_545_types.hpp"

extern "C" {
// lua internals
int sub_140996610(void* L, int n, int raiseerror);                 // luaD_growstack
std::uint64_t sub_14099a650(const char* s, void* result);          // luaO_str2num
void sub_14099be00(void* L, void* obj);                            // luaO_tostring
void sub_140995210(void* L);                                       // luaC_step
// runtime
void* sub_140af2030(std::uint64_t n);                              // operator new
void sub_140af1ff0(void* p, std::uint64_t n);                      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t n);                              // __cxa_allocate_exception
void sub_140af2410(void* e);                                       // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140ac6080(void* e, const char* what);                     // exception ctor (const char*)
void sub_140ac61e0(void* e);                                       // exception dtor
void sub_1400883a0(void* str, const char* s, std::uint64_t len);   // string::_M_construct<true>
void sub_140acf650(void* str);                                     // string::_M_dispose
// Value / map / set helpers
void sub_140633600(void* value);                                   // Value variant reset
void sub_140633530(void* vec);                                     // vector<Value> dtor
void sub_1406336a0(void* root);                                    // map<string,Value>::_M_erase
void* sub_140633bd0(void* src_root, void* parent);                 // map<string,Value>::_M_copy
void sub_140634010(void* dst, const void* src);                    // Value copy ctor (56 bytes)
void* sub_14009cee0(void* result, void* set, const int* key);      // set<int>::_M_insert_unique
void sub_14008b790(void* root);                                    // set<int>::_M_erase
}

namespace gt::lua_bridge {

namespace {

constexpr std::int32_t kRegistryIndex = -1001000;   // LUA_REGISTRYINDEX

inline std::uint8_t* NilValue(LuaState* L) { return L->l_G + 0x50; }

// index2value as inlined in the original clones.
inline LuaTValue* IndexToValue(LuaState* L, std::int32_t idx) {
    LuaCallInfo* ci = L->ci;
    if (idx > 0) {
        LuaTValue* o = reinterpret_cast<LuaTValue*>(
            reinterpret_cast<std::uint8_t*>(ci->func) +
            (static_cast<std::uint64_t>(static_cast<std::uint32_t>(idx)) << 4));
        if (o < L->top) return o;
        return reinterpret_cast<LuaTValue*>(NilValue(L));
    }
    if (idx >= -1000999) return L->top + static_cast<std::int64_t>(idx);
    if (idx == kRegistryIndex) return reinterpret_cast<LuaTValue*>(L->l_G + 0x40);
    LuaTValue* func = ci->func;
    if (func->tt == 0x66) {
        std::uint8_t* cl = reinterpret_cast<std::uint8_t*>(func->value);
        std::int32_t n = static_cast<std::int32_t>(static_cast<std::uint32_t>(kRegistryIndex) -
                                                   static_cast<std::uint32_t>(idx));
        if (n <= static_cast<std::int32_t>(cl[0xa])) {
            std::uint32_t k = 0xfff0b9d9u - static_cast<std::uint32_t>(idx);
            return reinterpret_cast<LuaTValue*>(cl + (static_cast<std::uint64_t>(k) << 4));
        }
    }
    return reinterpret_cast<LuaTValue*>(NilValue(L));
}

// tsslen + 1 as the clones compute it (byte wrap for short strings).
inline std::uint64_t StringSizePlusOne(const std::uint8_t* ts) {
    std::uint8_t b = ts[0xb];
    if (b == 0xff) return *reinterpret_cast<const std::uint64_t*>(ts + 0x10) + 1;
    return static_cast<std::uint8_t>(b + 1);
}

inline double BitsToDouble(std::uint64_t v) {
    double d;
    std::memcpy(&d, &v, 8);
    return d;
}
inline std::uint64_t DoubleToBits(double d) {
    std::uint64_t v;
    std::memcpy(&v, &d, 8);
    return v;
}

}  // namespace

// 0x14097fe50: lua_gettop (full 64-bit quotient left in rax).
std::int64_t lua_gettop(LuaState* L) {
    std::int64_t d = reinterpret_cast<std::uint8_t*>(L->top) -
                     (reinterpret_cast<std::uint8_t*>(L->ci->func) + 0x10);
    return d >> 4;
}

// 0x14097fdc0: lua_checkstack.
std::int32_t lua_checkstack(LuaState* L, std::int32_t n) {
    LuaCallInfo* ci = L->ci;
    std::int64_t nn = n;
    LuaTValue* top = L->top;
    std::int64_t room = (reinterpret_cast<std::uint8_t*>(L->stack_last) -
                         reinterpret_cast<std::uint8_t*>(top)) >> 4;
    if (!(room > nn)) {
        if (sub_140996610(L, static_cast<std::int32_t>(nn), 0) == 0) return 0;
        top = L->top;
    }
    LuaTValue* newtop = reinterpret_cast<LuaTValue*>(reinterpret_cast<std::uint8_t*>(top) +
                                                     (static_cast<std::uint64_t>(nn) << 4));
    if (ci->top < newtop) ci->top = newtop;
    return 1;
}

// 0x1409800b0: lua_pushvalue.
LuaTValue* lua_pushvalue(LuaState* L, std::int32_t idx) {
    LuaTValue* o = IndexToValue(L, idx);
    LuaTValue* top = L->top + 1;
    top[-1].value = o->value;
    top[-1].tt = o->tt;
    L->top = top;
    return top;
}

// 0x140980160: lua_type.
std::int32_t lua_type(LuaState* L, std::int32_t idx) {
    LuaTValue* o = IndexToValue(L, idx);
    std::uint8_t t = o->tt & 0xf;
    if (t != 0) return t;
    if (reinterpret_cast<std::uint8_t*>(o) != NilValue(L)) return t;
    return -1;
}

// 0x140980210: lua_isinteger(L, 3) (constant-propagated index).
std::int32_t lua_isinteger_3(LuaState* L) {
    LuaTValue* o = reinterpret_cast<LuaTValue*>(reinterpret_cast<std::uint8_t*>(L->ci->func) + 0x30);
    if (!(o < L->top)) o = reinterpret_cast<LuaTValue*>(NilValue(L));
    return o->tt == 3;
}

// 0x140980240: lua_tonumberx(L, idx, NULL).
double lua_tonumber(LuaState* L, std::int32_t idx) {
    LuaTValue* o = IndexToValue(L, idx);
    std::uint8_t tt = o->tt;
    if (tt == 0x13) return BitsToDouble(o->value);
    if (tt == 3) return static_cast<double>(static_cast<std::int64_t>(o->value));
    if ((tt & 0xf) != 4) return 0.0;
    LuaTValue v;
    v.value = 0;
    std::uint8_t* ts = reinterpret_cast<std::uint8_t*>(o->value);
    std::uint64_t sz = sub_14099a650(reinterpret_cast<const char*>(ts + 0x18), &v);
    if (sz != StringSizePlusOne(ts)) return 0.0;
    if (v.tt == 3) return static_cast<double>(static_cast<std::int64_t>(v.value));
    return BitsToDouble(v.value);
}

// 0x140980380: lua_tointegerx(L, idx, NULL) (F2Ieq, inline floor).
std::int64_t lua_tointeger(LuaState* L, std::int32_t idx) {
    LuaTValue* o = IndexToValue(L, idx);
    std::uint8_t tt = o->tt;
    LuaTValue v;
    if (tt == 3) return static_cast<std::int64_t>(o->value);
    if ((tt & 0xf) == 4) {
        std::uint8_t* ts = reinterpret_cast<std::uint8_t*>(o->value);
        std::uint64_t sz = sub_14099a650(reinterpret_cast<const char*>(ts + 0x18), &v);
        if (sz == StringSizePlusOne(ts)) o = &v;
        tt = o->tt;
        if (tt != 0x13) {
            if (tt == 3) return static_cast<std::int64_t>(o->value);
            return 0;
        }
    } else if (tt != 0x13) {
        return 0;
    }
    double x = BitsToDouble(o->value);
    double f = x;
    if (4503599627370496.0 > __builtin_fabs(x)) {
        double td = static_cast<double>(static_cast<std::int64_t>(x));
        double adj = !(td <= x) ? 1.0 : 0.0;
        f = BitsToDouble(DoubleToBits(td - adj) | (DoubleToBits(x) & 0x8000000000000000ull));
    }
    if (!(x == f)) return 0;
    if (f < -9.223372036854775808e18) return 0;
    if (!(9.223372036854775808e18 > f)) return 0;
    return static_cast<std::int64_t>(f);
}

// 0x140980550: lua_toboolean.
std::int32_t lua_toboolean(LuaState* L, std::int32_t idx) {
    LuaTValue* o = IndexToValue(L, idx);
    std::uint8_t tt = o->tt;
    if (tt == 1) return 0;
    return (tt & 0xf) != 0;
}

// 0x140980720: lua_tolstring(L, -2, len) (constant-propagated index; this
// clone leaves *len untouched for non-string/non-number values).
const char* lua_tolstring_m2(LuaState* L, std::uint64_t* len) {
    LuaTValue* o = L->top - 2;
    std::uint8_t t = o->tt & 0xf;
    if (t != 4) {
        if (t != 3) return nullptr;
        sub_14099be00(L, o);
        if (*reinterpret_cast<std::int64_t*>(L->l_G + 0x18) > 0) sub_140995210(L);
        o = L->top - 2;
    }
    if (len != nullptr) {
        std::uint8_t* ts = reinterpret_cast<std::uint8_t*>(o->value);
        std::uint8_t b = ts[0xb];
        *len = (b == 0xff) ? *reinterpret_cast<std::uint64_t*>(ts + 0x10) : b;
    }
    return reinterpret_cast<const char*>(o->value + 0x18);
}

// 0x140980990: lua_pushnil.
LuaTValue* lua_pushnil(LuaState* L) {
    LuaTValue* top = L->top;
    top->tt = 0;
    L->top = top + 1;
    return top + 1;
}

// 0x1409809b0: lua_pushinteger.
LuaTValue* lua_pushinteger(LuaState* L, std::int64_t n) {
    LuaTValue* top = L->top;
    top->tt = 3;
    top->value = static_cast<std::uint64_t>(n);
    L->top = top + 1;
    return top + 1;
}

// 0x14097f2c0: take the pointer at +8 of a (+0 value, +8 owner) pair: if the
// owner is set, store it to *out, clear it and return the +0 value.
std::uint64_t sub_14097f2c0(void* /*unused*/, std::uint64_t* pair, std::uint64_t* out) {
    std::uint64_t v = pair[1];
    if (v == 0) return 0;
    *out = v;
    std::uint64_t r = pair[0];
    pair[1] = 0;
    return r;
}

// 0x14097f7d0: std::map<std::string, Value>::_M_erase (node 0x130 bytes:
// key string at +0x50, Value at +0xc0 with variant index at +0xf0).
void sub_14097f7d0(std::uint8_t* x) {
    while (x != nullptr) {
        sub_14097f7d0(*reinterpret_cast<std::uint8_t**>(x + 0x18));
        std::int64_t idx = static_cast<std::int8_t>(x[0xf0]);
        std::uint8_t* left = *reinterpret_cast<std::uint8_t**>(x + 0x10);
        if (static_cast<std::uint8_t>(idx) != 0xff && static_cast<std::uint64_t>(idx) > 3) {
            if (idx == 5) {
                sub_140633530(x + 0xc0);
            } else if (idx == 6) {
                sub_1406336a0(*reinterpret_cast<void**>(x + 0xd0));
            } else {
                void* p = *reinterpret_cast<void**>(x + 0xc0);
                if (p != x + 0xd0) sub_140af1ff0(p, *reinterpret_cast<std::uint64_t*>(x + 0xd0) + 1);
            }
        }
        void* k = *reinterpret_cast<void**>(x + 0x50);
        if (k != x + 0x60) sub_140af1ff0(k, *reinterpret_cast<std::uint64_t*>(x + 0x60) + 1);
        sub_140af1ff0(x, 0x130);
        x = left;
    }
}

namespace {

// Landing pad of 0x14097d6c0: reset the Value if constructed, dispose the
// string at +0x28.
struct CopyPad {
    std::uint8_t* dst;
    bool active;
    ~CopyPad() {
        if (!active) return;
        if (dst[0xc8] != 0xff) sub_140633600(dst + 0x98);
        sub_140acf650(dst + 0x28);
    }
};

// Landing pad of the vector<Value> copy: _UninitDestroyGuard dtor, then free.
struct VecCopyPad {
    std::uint8_t* dst;
    std::uint8_t* first;
    std::uint8_t** cur;
    bool active;
    ~VecCopyPad() {
        if (!active) return;
        if (cur != nullptr) {
            std::uint8_t* end = *cur;
            for (std::uint8_t* e = first; e != end; e += 0x38)
                if (e[0x30] != 0xff) sub_140633600(e);
        }
        void* b = *reinterpret_cast<void**>(dst + 0x98);
        if (b != nullptr)
            sub_140af1ff0(b, *reinterpret_cast<std::uint8_t**>(dst + 0xa8) - static_cast<std::uint8_t*>(b));
    }
};

template <typename T>
inline T& F(std::uint8_t* p, std::uint64_t off) { return *reinterpret_cast<T*>(p + off); }
template <typename T>
inline const T& F(const std::uint8_t* p, std::uint64_t off) { return *reinterpret_cast<const T*>(p + off); }

}  // namespace

// 0x14097d6c0: copy constructor of a record holding a string at +0x28 and a
// Value variant at +0x98 (index +0xc8: 0 none, 1 bool, 2/3 8-byte scalar,
// 4 string, 5 vector<Value>, 6 map<string,Value>).  Returns the byte at +0xd0.
std::uint64_t sub_14097d6c0(std::uint8_t* dst, const std::uint8_t* src) {
    std::memcpy(dst, src, 16);
    F<std::uint64_t>(dst, 0x10) = F<std::uint64_t>(src, 0x10);
    std::memcpy(dst + 0x18, src + 0x18, 16);
    F<void*>(dst, 0x28) = dst + 0x38;
    sub_1400883a0(dst + 0x28, F<const char*>(src, 0x28), F<std::uint64_t>(src, 0x30));
    CopyPad pad{dst, true};
    F<std::uint64_t>(dst, 0x48) = F<std::uint64_t>(src, 0x48);
    std::memcpy(dst + 0x58, src + 0x58, 16);
    F<std::uint64_t>(dst, 0x50) = F<std::uint64_t>(src, 0x50);
    std::memcpy(dst + 0x70, src + 0x70, 16);
    F<std::uint64_t>(dst, 0x68) = F<std::uint64_t>(src, 0x68);
    F<std::uint64_t>(dst, 0x80) = F<std::uint64_t>(src, 0x80);
    F<std::uint64_t>(dst, 0x88) = F<std::uint64_t>(src, 0x88);
    std::uint32_t d90 = F<std::uint32_t>(src, 0x90);
    dst[0xc8] = 0xff;
    F<std::uint32_t>(dst, 0x90) = d90;
    std::int64_t idx = static_cast<std::int8_t>(src[0xc8]);
    std::uint8_t v;
    switch (static_cast<std::uint64_t>(idx)) {
    case 0:
        v = 0;
        break;
    case 1:
        dst[0x98] = src[0x98];
        v = src[0xc8];
        break;
    case 2:
    case 3:
        F<std::uint64_t>(dst, 0x98) = F<std::uint64_t>(src, 0x98);
        v = src[0xc8];
        break;
    case 4:
        F<void*>(dst, 0x98) = dst + 0xa8;
        sub_1400883a0(dst + 0x98, F<const char*>(src, 0x98), F<std::uint64_t>(src, 0xa0));
        v = src[0xc8];
        break;
    case 5: {
        std::uint64_t n = F<std::uint8_t*>(src, 0xa0) - F<std::uint8_t*>(src, 0x98);
        F<std::uint64_t>(dst, 0xa8) = 0;
        F<std::uint64_t>(dst, 0x98) = 0;
        F<std::uint64_t>(dst, 0xa0) = 0;
        std::uint8_t* p = n != 0 ? static_cast<std::uint8_t*>(sub_140af2030(n)) : nullptr;
        std::uint8_t* cur = p;
        F<std::uint8_t*>(dst, 0x98) = p;
        F<std::uint8_t*>(dst, 0xa0) = p;
        F<std::uint8_t*>(dst, 0xa8) = p + n;
        std::uint8_t* send = F<std::uint8_t*>(src, 0xa0);
        std::uint8_t* it = F<std::uint8_t*>(src, 0x98);
        {
            VecCopyPad vpad{dst, p, &cur, true};
            for (; send != it; it += 0x38) {
                sub_140634010(cur, it);
                cur += 0x38;
            }
            vpad.active = false;
        }
        F<std::uint8_t*>(dst, 0xa0) = cur;
        v = src[0xc8];
        break;
    }
    case 6: {
        F<std::uint64_t>(dst, 0xa8) = 0;
        std::uint8_t* sroot = F<std::uint8_t*>(src, 0xa8);
        F<std::uint32_t>(dst, 0xa0) = 0;
        F<std::uint8_t*>(dst, 0xb0) = dst + 0xa0;
        F<std::uint8_t*>(dst, 0xb8) = dst + 0xa0;
        F<std::uint64_t>(dst, 0xc0) = 0;
        if (sroot != nullptr) {
            std::uint8_t* r = static_cast<std::uint8_t*>(sub_140633bd0(sroot, dst + 0xa0));
            std::uint8_t* a = r;
            std::uint8_t* lm;
            do {
                lm = a;
                a = F<std::uint8_t*>(a, 0x10);
            } while (a != nullptr);
            F<std::uint8_t*>(dst, 0xb0) = lm;
            a = r;
            std::uint8_t* rm;
            do {
                rm = a;
                a = F<std::uint8_t*>(a, 0x18);
            } while (a != nullptr);
            std::uint64_t cnt = F<std::uint64_t>(src, 0xc0);
            F<std::uint8_t*>(dst, 0xb8) = rm;
            F<std::uint8_t*>(dst, 0xa8) = r;
            F<std::uint64_t>(dst, 0xc0) = cnt;
        }
        v = src[0xc8];
        break;
    }
    default:
        v = 0xff;
        break;
    }
    dst[0xc8] = v;
    pad.active = false;
    std::uint8_t r = src[0xd0];
    dst[0xd0] = r;
    return r;
}

namespace {

struct FreeExceptionPad {
    void* e;
    bool active;
    ~FreeExceptionPad() {
        if (active) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowInstanceError(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        FreeExceptionPad pad{e, true};
        sub_140ac6080(e, msg);
        pad.active = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), sub_140ac61e0);
}

struct LocalIntSetPad {
    LocalIntSet* s;
    ~LocalIntSetPad() { sub_14008b790(s->root); }
};

inline bool KeyChar(std::uint8_t c) {
    if (static_cast<std::uint8_t>((c & 0xdf) - 0x41) <= 0x19) return true;
    if (static_cast<std::uint8_t>(c - 0x2d) <= 0xc) return true;
    return c == 0x5f;
}

}  // namespace

// 0x14097f980: validate an instance request (op +0, key string +8, template
// string +0x28, actor vector<int32> +0x48, i64 +0x60, dims +0x70..+0x7c,
// flags +0x80/+0x84); throws the original exception type with the original
// messages.
void sub_14097f980(std::uint8_t* req) {
    std::uint64_t klen = F<std::uint64_t>(req, 0x10);
    if (klen - 1 > 0x5f) ThrowInstanceError(GB_GP(const char, 0x140cd95d0));  // "invalid instance key"
    {
        const std::uint8_t* p = F<const std::uint8_t*>(req, 0x8);
        const std::uint8_t* e = p + klen;
        do {
            if (!KeyChar(*p)) ThrowInstanceError(GB_GP(const char, 0x140cd95d0));
            ++p;
        } while (e != p);
    }
    std::int32_t op = F<std::int32_t>(req, 0);
    std::int64_t i60 = F<std::int64_t>(req, 0x60);
    if (op == 1) {
        if (i60 > 0 && F<std::uint64_t>(req, 0x30) == 0 &&
            F<std::uint64_t>(req, 0x48) == F<std::uint64_t>(req, 0x50) && req[0x80] == 0) {
            if (req[0x84] != 0) return;
        }
        ThrowInstanceError(GB_GP(const char, 0x140cd95e5));  // "invalid instance close"
    }
    const std::int32_t* last = F<const std::int32_t*>(req, 0x50);
    const std::int32_t* it = F<const std::int32_t*>(req, 0x48);
    if (i60 != 0 || last == it ||
        reinterpret_cast<const std::uint8_t*>(last) - reinterpret_cast<const std::uint8_t*>(it) > 0x20)
        ThrowInstanceError(GB_GP(const char, 0x140cd95fc));  // "invalid instance open"
    if (op == 0) {
        std::uint64_t tlen = F<std::uint64_t>(req, 0x30);
        bool ok = false;
        if (tlen - 1 <= 0x1f) {
            const std::uint8_t* p = F<const std::uint8_t*>(req, 0x28);
            const std::uint8_t* e = p + tlen;
            ok = true;
            for (;;) {
                std::uint8_t c = *p;
                if (static_cast<std::uint8_t>((c & 0xdf) - 0x41) > 0x19) {
                    std::uint8_t d = static_cast<std::uint8_t>(c - 0x2d);
                    if (d > 0x32 || ((0xfffbffffffffe004ull >> d) & 1)) {
                        ok = false;
                        break;
                    }
                }
                ++p;
                if (e == p) break;
            }
            if (ok && req[0x80] != 0) ok = false;
        }
        if (!ok) ThrowInstanceError(GB_GP(const char, 0x140cd9618));  // "invalid instance template open"
    } else {
        if (op != 2) ThrowInstanceError(GB_GP(const char, 0x140cd9683));  // "invalid instance operation"
        if (F<std::uint64_t>(req, 0x30) != 0 || req[0x80] == 0)
            ThrowInstanceError(GB_GP(const char, 0x140cd9637));  // "invalid empty instance create"
        std::uint32_t w = F<std::uint32_t>(req, 0x70);
        std::uint32_t h = F<std::uint32_t>(req, 0x74);
        std::uint32_t sx = F<std::uint32_t>(req, 0x78);
        std::uint32_t sy = F<std::uint32_t>(req, 0x7c);
        if (w - 8 > 0xf7 || h - 8 > 0xf7 || sx == 0 || sx >= w - 1 || sy == 0 || sy >= h - 1)
            ThrowInstanceError(GB_GP(const char, 0x140cd9658));  // "invalid empty instance dimensions or spawn"
    }
    // actor ACL: strictly positive, unique ids
    LocalIntSet set;
    set.header_color = 0;
    set.root = nullptr;
    set.leftmost = &set.header_color;
    set.rightmost = &set.header_color;
    set.count = 0;
    LocalIntSetPad set_pad{&set};
    for (;;) {
        std::int32_t key = *it;
        if (key <= 0) break;
        struct {
            void* node;
            std::uint8_t inserted;
            std::uint8_t unknown_9[7];
        } res;
        sub_14009cee0(&res, &set, &key);
        if (res.inserted == 0) break;
        ++it;
        if (last == it) return;
    }
    ThrowInstanceError(GB_GP(const char, 0x140cd969e));  // "invalid instance actor ACL"
}

}  // namespace gt::lua_bridge

// Lua 5.4.8 library code (LTO clones of the C API and lauxlib getS): with
// GB_LUA_SWAP these entries are hooked to the pristine upstream build in
// src/thirdparty_glue/lua_upstream.cpp (third_party/lua-SWAP.md); the
// translations above are kept for the non-swap build only.
#if !GB_LUA_SWAP
GB_HOOK(0x14097fe50, gt::lua_bridge::lua_gettop)
GB_HOOK(0x14097fdc0, gt::lua_bridge::lua_checkstack)
GB_HOOK(0x1409800b0, gt::lua_bridge::lua_pushvalue)
GB_HOOK(0x140980160, gt::lua_bridge::lua_type)
GB_HOOK(0x140980210, gt::lua_bridge::lua_isinteger_3)
GB_HOOK(0x140980240, gt::lua_bridge::lua_tonumber)
GB_HOOK(0x140980380, gt::lua_bridge::lua_tointeger)
GB_HOOK(0x140980550, gt::lua_bridge::lua_toboolean)
GB_HOOK(0x140980720, gt::lua_bridge::lua_tolstring_m2)
GB_HOOK(0x140980990, gt::lua_bridge::lua_pushnil)
GB_HOOK(0x1409809b0, gt::lua_bridge::lua_pushinteger)
GB_HOOK(0x14097f2c0, gt::lua_bridge::sub_14097f2c0)
#endif
GB_HOOK(0x14097f7d0, gt::lua_bridge::sub_14097f7d0)
GB_HOOK(0x14097d6c0, gt::lua_bridge::sub_14097d6c0)
GB_HOOK(0x14097f980, gt::lua_bridge::sub_14097f980)
