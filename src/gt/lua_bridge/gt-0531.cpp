// Batch gt-0531 (index 530): client Lua scripting bindings, combat and drop
// actions, 0x140921150..0x140922a9d (asm chunk 140917040.asm).
//
//   0x140921150  Lua C function: submit a combat request (upvalue 1 selects
//                the 4-argument or 7-argument form), returns ticket or
//                nil + failure code string.
//   0x1409218c0  Lua C function: define a combat ability from (name, table).
//   0x1409221f0  Lua C function: submit a drop action (kind from upvalue 1).
//   0x140922850  std::map<std::string, variant>::at(key) + std::get<2>
//                (int64) with an inclusive range check.
//
// Translated from the disassembly (out/cache/text.dis) with Hex-Rays as a
// guide; the exception tables were decoded (gb-analysis-scratch/b3tools/lsda.py):
//   * 0x140921150: argument validation in try { } catch (const std::exception&)
//     (type-table entry -> typeinfo 0x140ba6cc0) -> luaL_error("invalid combat
//     request"); the std::function invoke in catch (...) -> "combat submission
//     failed".
//   * 0x1409218c0: same, "invalid combat definition" / "combat definition
//     failed"; the std::string name is destroyed on every path.
//   * 0x1409221f0: catch (...) around the gate std::function (swallowed ->
//     nil) and around the submit std::function ("drop action submission
//     failed"); the 0x240-byte request is destroyed inline on normal exit and
//     by its out-of-line destructor 0x140907380 on unwind (as the original).
// Lua API calls that are not in the original call-site tables (lua_type,
// lua_tointegerx) are declared noexcept so GCC omits them from the table too.
// The context object is the Lua extra space (*(L - 8)).
#include <cstddef>
#include <cstdint>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

// catch (const std::exception&): same COMDAT replicas as src/gt/ui/gt-0075.cpp
// (slots point at the ORIGINAL __class_type_info members; typeinfo matching is
// by name in libsupc++, so the original std::exception typeinfo 0x140ba6cc0
// and its derived classes match exactly as in the original catch clause).
__asm__(".section .rdata$_ZTVN10__cxxabiv117__class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv117__class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv117__class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c5d0\n"
        ".quad gb_image_base + 0xa26bc0\n"
        ".quad gb_image_base + 0xa26b90\n"
        ".quad gb_image_base + 0xa847e0\n"
        ".quad gb_image_base + 0xa847e0\n"
        ".quad gb_image_base + 0xa293a0\n"
        ".quad gb_image_base + 0xa29440\n"
        ".quad gb_image_base + 0xa29410\n"
        ".quad gb_image_base + 0xa294d0\n"
        ".quad gb_image_base + 0xa29550\n"
        ".text\n");
__asm__(".section .rdata$_ZTVN10__cxxabiv120__si_class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv120__si_class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv120__si_class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c660\n"
        ".quad gb_image_base + 0xa26ce0\n"
        ".quad gb_image_base + 0xa26cb0\n"
        ".quad gb_image_base + 0xa847e0\n"
        ".quad gb_image_base + 0xa847e0\n"
        ".quad gb_image_base + 0xa293a0\n"
        ".quad gb_image_base + 0xa29440\n"
        ".quad gb_image_base + 0xa29860\n"
        ".quad gb_image_base + 0xa298b0\n"
        ".quad gb_image_base + 0xa299c0\n"
        ".text\n");

extern "C" {
void* sub_140af2120(std::uint64_t size);                                  // __cxa_allocate_exception
void sub_140af2410(void* e);                                              // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void (*dtor)(void*));  // __cxa_throw
void sub_140ac6080(void* e, const char* what);                            // std::invalid_argument(const char*)
void sub_140ac61e0(void* e);                                              // ~invalid_argument
void sub_140af1ff0(void* p, std::uint64_t size);                          // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                                        // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a80(const char* what);                        // std::__throw_out_of_range
[[noreturn]] void sub_140b83300(bool valueless);                          // std::__throw_bad_variant_access
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);    // basic_string::_M_create
void sub_140acf650(void* str);                                            // basic_string::~basic_string
void sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1,
                   const char* s, std::uint64_t n2);                      // basic_string::_M_replace

int sub_140980160(void* L, int idx) noexcept;                             // lua_type
std::int64_t sub_140980380(void* L, int idx) noexcept;                    // lua_tointeger
double sub_140980240(void* L, int idx);                                   // lua_tonumber
const char* sub_1409805f0(void* L, int idx, std::uint64_t* len);          // lua_tolstring
void sub_1409809d0(void* L, const char* s, std::uint64_t len);            // lua_pushlstring
void sub_140980a30(void* L, const char* s);                               // lua_pushstring
void sub_140980db0(void* L, int idx);                                     // lua_gettable
void sub_140980990(void* L);                                              // lua_pushnil
void sub_1409809b0(void* L, std::int64_t n);                              // lua_pushinteger
void sub_14097ff40(void* L);                                              // lua_pop(L, 1) clone
int sub_140983470(void* L, const char* msg);                              // luaL_error
std::int64_t sub_1408f9700(void* L, int idx, std::int64_t max);           // checked integer field
std::uint8_t sub_1408f9620(void* L, int idx, std::int64_t min, std::int64_t max);
double sub_1408f97d0(void* L, int idx);                                   // checked number field
void sub_1408f9950(void* L, int idx, const void* names, const void* allowed);  // table key check
bool sub_1408fa370(void* ctx, std::uint64_t scope);                       // scope still current
void sub_140907380(void* req);                                            // drop request destructor
void* memset(void* p, int c, std::size_t n);                              // CRT import
void* memcpy(void* d, const void* s, std::size_t n);                      // CRT import
int memcmp(const void* a, const void* b, std::size_t n);                  // CRT import
std::size_t strlen(const char* s);                                        // CRT import
}

namespace gt::lua_bridge {
namespace {

using u8 = std::uint8_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

struct ExcGuard531 {
    void* e;
    ~ExcGuard531() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// Inlined throw sequence: std::invalid_argument(what), typeinfo via 0x140d06aa0.
[[noreturn]] void ThrowInvalid(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard531 g{e};
        sub_140ac6080(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

// Lua 5.4 state access (lua_State: +0x10 top, +0x18 l_G, +0x20 ci; TValue 16 bytes, tag at +8).
inline u8* Top(void* L) { return GB_FIELD(u8*, L, 0x10); }
inline u8* NilValue(void* L) { return GB_FIELD(u8*, L, 0x18) + 0x50; }
inline u8* Func(void* L) { return *GB_FIELD(u8**, L, 0x20); }
inline u8* ArgSlot(void* L, u64 off) {
    u8* p = Func(L) + off;
    if (p >= Top(L)) p = NilValue(L);
    return p;
}
inline void PushNilRaw(void* L) {
    u8* t = Top(L);
    t[8] = 0;
    GB_FIELD(u8*, L, 0x10) = t + 0x10;
}
inline void PushIntRaw(void* L, i64 v) {
    u8* t = Top(L);
    *reinterpret_cast<i64*>(t) = v;
    t[8] = 3;
    GB_FIELD(u8*, L, 0x10) = t + 0x10;
}

// layout: std::__cxx11::basic_string<char>
struct Str531 {
    char* p;
    u64 len;
    union {
        char buf[16];
        u64 cap;
    };
};
static_assert(offsetof(Str531, len) == 0x08);
static_assert(offsetof(Str531, buf) == 0x10);

inline void StrDispose(Str531* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// 0x140921150 request (std::function argument), rsp+0x40 in the original.
struct CombatRequest531 {
    std::int32_t two_step;     // +0x00 1 = 7-argument form
    std::uint32_t unknown_04;  // +0x04 (uninitialised padding in the original)
    u64 scope;                 // +0x08 ctx+0x788
    i64 entity;                // +0x10 arg 1
    i64 arg2;                  // +0x18
    i64 arg3;                  // +0x20
    i64 arg4;                  // +0x28
    i64 arg5;                  // +0x30
    i64 arg6;                  // +0x38
    i64 arg7;                  // +0x40
};
static_assert(offsetof(CombatRequest531, scope) == 0x08);
static_assert(offsetof(CombatRequest531, arg7) == 0x40);

struct CombatResult531 {
    i64 ticket;          // +0x00
    std::int32_t code;   // +0x08
    std::int32_t unknown_0c;
};

// Inlined "positive entity integer" argument check of 0x140921150.
inline i64 CheckEntityArg(void* L, u64 slot_off, int idx) {
    u8* slot = ArgSlot(L, slot_off);
    if (slot[8] != 3 || sub_140980380(L, idx) < 0) ThrowInvalid(GB_GP(const char, 0x140cd49d8));
    i64 v = sub_140980380(L, idx);
    if (v <= 0) ThrowInvalid(GB_GP(const char, 0x140cd49f0));
    return v;
}

}  // namespace

// 0x140921150
int CombatSubmit_140921150(void* L) {
    u8* ctx = GB_FIELD(u8*, L, -8);
    CombatRequest531 req;
    req.scope = 0;
    req.entity = 0;
    req.arg2 = 0;
    req.arg3 = 0;
    req.arg4 = 0;
    req.arg5 = 0;
    req.arg6 = 0;
    req.arg7 = 0;

    // lua_toboolean(L, lua_upvalueindex(1)), inlined
    u8* func = Func(L);
    u8* up;
    if (func[8] == 0x66 && GB_FIELD(u8, *reinterpret_cast<u8**>(func), 0xa) != 0)
        up = *reinterpret_cast<u8**>(func) + 0x20;
    else
        up = NilValue(L);
    const u8 tag = up[8];
    const std::int32_t nargs = static_cast<std::int32_t>((Top(L) - (func + 0x10)) >> 4);
    bool short_form;
    std::int32_t expected;
    if (tag != 1 && (tag & 0xf) != 0) {
        req.two_step = 0;
        short_form = true;
        expected = 4;
    } else {
        req.two_step = 1;
        short_form = false;
        expected = 7;
    }

    try {
        if (expected != nargs) ThrowInvalid(GB_GP(const char, 0x140cd4b67));  // "combat argument count"
        req.entity = CheckEntityArg(L, 0x10, 1);
        i64 a2 = CheckEntityArg(L, 0x20, 2);
        i64 a3 = CheckEntityArg(L, 0x30, 3);
        i64 a4 = sub_1408f9700(L, 4, 0x7fffffffffffffffll);
        req.arg2 = a2;
        req.arg3 = a3;
        req.arg4 = a4;
        if (!short_form) {
            req.arg5 = sub_1408f9700(L, 5, 0x7fffffffffffffffll);
            req.arg6 = sub_1408f9700(L, 6, 0x7fffffffffffffffll);
            req.arg7 = sub_1408f9700(L, 7, 0x7fffffffffffffffll);
        }
    } catch (const std::exception&) {
        return sub_140983470(L, GB_GP(const char, 0x140cd4bc9));  // "invalid combat request"
    }

    const u64 scope = GB_FIELD(u64, ctx, 0x788);
    req.scope = scope;
    if (GB_FIELD(u64, ctx, 0x248) == 0)
        return sub_140983470(L, GB_GP(const char, 0x140cd4b80));  // "combat submit service unavailable"
    if (!sub_1408fa370(ctx, scope)) {
        PushNilRaw(L);
        sub_1409809d0(L, "scope_stale", 11);
        return 2;
    }
    if (GB_FIELD(u64, ctx, 0x140) > 7 || GB_FIELD(u64, ctx, 0x7b0) > 0xf)
        sub_140983470(L, GB_GP(const char, 0x140cd4915));  // "native action budget exceeded"
    u64 reads = GB_FIELD(u64, ctx, 0x110);
    u64 reads2;
    if (reads > 0x1f || (reads2 = GB_FIELD(u64, ctx, 0x7a8)) > 0x3f) {
        sub_140983470(L, GB_GP(const char, 0x140cd4867));  // "native read budget exceeded"
        reads = GB_FIELD(u64, ctx, 0x110);
        reads2 = GB_FIELD(u64, ctx, 0x7a8);
    }
    GB_FIELD(u64, ctx, 0x140) += 1;
    GB_FIELD(u64, ctx, 0x7b0) += 1;
    GB_FIELD(u64, ctx, 0x110) = reads + 1;
    GB_FIELD(u64, ctx, 0x7a8) = reads2 + 1;

    CombatResult531 res;
    try {
        if (GB_FIELD(u64, ctx, 0x248) == 0) sub_140b99cb0();
        using Invoker = CombatResult531* (*)(CombatResult531*, void*, const CombatRequest531*);
        GB_FIELD(Invoker, ctx, 0x250)(&res, ctx + 0x238, &req);
    } catch (...) {
        return sub_140983470(L, GB_GP(const char, 0x140cd4be0));  // "combat submission failed"
    }

    const i64 ticket = res.ticket;
    const std::uint32_t code = static_cast<std::uint32_t>(res.code);
    if (ticket < 0 || code > 0x10 || (ticket != 0) != (code == 0))
        return sub_140983470(L, GB_GP(const char, 0x140cd4ba8));  // "invalid combat submission result"
    if (ticket != 0) {
        PushIntRaw(L, ticket);
        return 1;
    }
    const char* s;
    u64 n;
    switch (code) {
    case 0: s = "none"; n = 4; break;
    case 2: s = "ability_stale"; n = 13; break;
    case 3: s = "actor_stale"; n = 11; break;
    case 4: s = "life_stale"; n = 10; break;
    case 5: s = "entity_stale"; n = 12; break;
    case 6: s = "world_stale"; n = 11; break;
    case 7: s = "already_dead"; n = 12; break;
    case 8: s = "expired"; n = 7; break;
    case 9: s = "out_of_range"; n = 12; break;
    case 10: s = "blocked"; n = 7; break;
    case 11: s = "unavailable"; n = 11; break;
    case 12: s = "cooldown"; n = 8; break;
    case 13: s = "capacity"; n = 8; break;
    case 14: s = "clock"; n = 5; break;
    case 15: s = "scope_stale"; n = 11; break;
    case 16: s = "native_failure"; n = 14; break;
    default: s = "invalid"; n = 7; break;  // case 1
    }
    PushNilRaw(L);
    sub_1409809d0(L, s, n);
    return 2;
}

namespace {

// 0x1409218c0 request (rsp+0x80 in the original).
struct CombatAbility531 {
    std::int32_t kind;          // +0x00 0 player_to_entity, 1 entity_to_player
    std::uint32_t unknown_04;   // +0x04 (uninitialised in the original)
    double damage;              // +0x08
    double range;               // +0x10
    std::int32_t cooldown_ms;   // +0x18
    std::int32_t ttl_ms;        // +0x1c
};
static_assert(offsetof(CombatAbility531, damage) == 0x08);
static_assert(offsetof(CombatAbility531, cooldown_ms) == 0x18);
static_assert(offsetof(CombatAbility531, ttl_ms) == 0x1c);

struct StrView531 {
    u64 len;
    const char* ptr;
};

inline u64 Bits(double d) {
    u64 b;
    __builtin_memcpy(&b, &d, 8);
    return b;
}
inline double FromBits(u64 b) {
    double d;
    __builtin_memcpy(&d, &b, 8);
    return d;
}
// fabs(d) <= DBL_MAX via ucomisd (false for NaN and infinities)
inline bool Finite531(double d) {
    const double a = FromBits(Bits(d) & 0x7fffffffffffffffull);
    return !(a > 1.7976931348623157e308 || a != a);
}

struct StrGuard531 {
    Str531* s;
    ~StrGuard531() {
        if (s != nullptr) sub_140acf650(s);
    }
};

}  // namespace

// 0x1409218c0
int CombatDefine_1409218c0(void* L) {
    u8* ctx = GB_FIELD(u8*, L, -8);
    CombatAbility531 ab;
    ab.cooldown_ms = 500;
    ab.ttl_ms = 200;
    Str531 name;
    name.p = name.buf;
    name.len = 0;
    name.buf[0] = 0;
    ab.damage = 1.0;
    ab.range = 32.0;
    ab.kind = 0;
    const std::int64_t nargs64 = (Top(L) - (Func(L) + 0x10)) >> 4;
    int ret = static_cast<int>(nargs64);
    StrView531 fields[5];

    {
        StrGuard531 sg{&name};
        try {
            if (static_cast<std::int32_t>(nargs64) != 2 || sub_140980160(L, 1) != 4)
                ThrowInvalid(GB_GP(const char, 0x140cd4c40));  // "define argument count/name"
            u64 len = 0;
            const char* s = sub_1409805f0(L, 1, &len);
            if (len > 0x30) ThrowInvalid(GB_GP(const char, 0x140cd4c5b));  // "ability name length"
            sub_140acf670(&name, 0, name.len, s, len);
            if (name.len - 1 > 0x2f) ThrowInvalid(GB_GP(const char, 0x140cd4c6f));  // "ability name"
            const u8* p = reinterpret_cast<const u8*>(name.p);
            if (static_cast<u8>(*p - 0x61) > 0x19) ThrowInvalid(GB_GP(const char, 0x140cd4c6f));
            const u8* e = p + name.len;
            do {
                const u8 c = *p;
                if (static_cast<u8>(c - 0x61) > 0x19 && static_cast<u8>(c - 0x30) > 9 &&
                    static_cast<u8>(c - 0x2d) > 1 && c != 0x5f)
                    ThrowInvalid(GB_GP(const char, 0x140cd4c6f));
                ++p;
            } while (p != e);

            fields[0] = {9, GB_GP(const char, 0x140cd4c7c)};   // "direction"
            fields[1] = {6, GB_GP(const char, 0x140cd4cba)};   // "damage"
            fields[2] = {5, GB_GP(const char, 0x140cd4cc1)};   // "range"
            fields[3] = {11, GB_GP(const char, 0x140cd4cc7)};  // "cooldown_ms"
            fields[4] = {6, GB_GP(const char, 0x140cd4cd3)};   // "ttl_ms"
            struct {
                const void* p;
                u64 n;
            } names{fields, 5}, allowed{GB_GP(const char*, 0x140cd5d80), 5};
            sub_1408f9950(L, 2, &names, &allowed);

            sub_140980a30(L, GB_GP(const char, 0x140cd4c7c));
            sub_140980db0(L, 2);
            if (sub_140980160(L, -1) != 4) ThrowInvalid(GB_GP(const char, 0x140cd4c86));  // "ability direction"
            const u64* d = reinterpret_cast<const u64*>(sub_1409805f0(L, -1, &len));
            if (len != 0x10) ThrowInvalid(GB_GP(const char, 0x140cd4c86));
            std::int32_t kind;
            if (((d[0] ^ 0x745f726579616c70ull) | (d[1] ^ 0x797469746e655f6full)) == 0)
                kind = 0;  // "player_to_entity"
            else if (((d[0] ^ 0x745f797469746e65ull) | (d[1] ^ 0x726579616c705f6full)) == 0)
                kind = 1;  // "entity_to_player"
            else
                ThrowInvalid(GB_GP(const char, 0x140cd4c86));
            ab.kind = kind;
            sub_14097ff40(L);

            sub_140980a30(L, GB_GP(const char, 0x140cd4cba));
            sub_140980db0(L, 2);
            ab.damage = sub_1408f97d0(L, -1);
            sub_14097ff40(L);

            sub_140980a30(L, GB_GP(const char, 0x140cd4cc1));
            sub_140980db0(L, 2);
            ab.range = sub_1408f97d0(L, -1);
            sub_14097ff40(L);

            sub_140980a30(L, GB_GP(const char, 0x140cd4cc7));
            sub_140980db0(L, 2);
            if (Top(L)[-8] != 3 || sub_140980380(L, -1) < 0)
                ThrowInvalid(GB_GP(const char, 0x140cd49d8));  // "entity integer required"
            const i64 cd = sub_140980380(L, -1);
            if (static_cast<u64>(cd - 1) > 0xea5f)
                ThrowInvalid(GB_GP(const char, 0x140cd49f0));  // "entity integer outside range"
            ab.cooldown_ms = static_cast<std::int32_t>(cd);
            sub_14097ff40(L);

            sub_140980a30(L, GB_GP(const char, 0x140cd4cd3));
            sub_140980db0(L, 2);
            ab.ttl_ms = static_cast<std::int32_t>(sub_1408f9700(L, -1, 0x3e8));
            sub_14097ff40(L);

            const double dmg = ab.damage;
            const char* bad = GB_GP(const char, 0x140cd4cda);  // "invalid combat ability"
            if (ab.kind == 0) {
                if (!Finite531(dmg)) ThrowInvalid(bad);
                if (0.0 >= dmg) ThrowInvalid(bad);
                if (dmg > 1000000.0) ThrowInvalid(bad);
                double r = dmg;
                if (FromBits(Bits(dmg) & 0x7fffffffffffffffull) < 4503599627370496.0) {
                    double t = static_cast<double>(static_cast<i64>(dmg));
                    double adj = !(t <= dmg) ? 1.0 : 0.0;
                    t = t - adj;
                    r = FromBits(Bits(t) | (Bits(dmg) & 0x8000000000000000ull));
                }
                if (!(dmg == r)) ThrowInvalid(bad);
            } else {
                if (ab.kind != 1) ThrowInvalid(bad);
                if (!Finite531(dmg)) ThrowInvalid(bad);
                if (0.0 >= dmg) ThrowInvalid(bad);
                if (dmg > 5.0) ThrowInvalid(bad);
                if (0.0f >= static_cast<float>(dmg)) ThrowInvalid(bad);
            }
            const double rng = ab.range;
            if (!Finite531(rng)) ThrowInvalid(bad);
            if (0.0 >= rng) ThrowInvalid(bad);
            if (rng > 256.0) ThrowInvalid(bad);
            if (static_cast<std::uint32_t>(ab.ttl_ms - 1) > 0x3e7) ThrowInvalid(bad);
            if (static_cast<std::uint32_t>(ab.cooldown_ms - 1) > 0xea5f) ThrowInvalid(bad);
        } catch (const std::exception&) {
            ret = sub_140983470(L, GB_GP(const char, 0x140cd4d78));  // "invalid combat definition"
            goto done;
        }

        if (GB_FIELD(u8, ctx, 0x5c9) == 0 || GB_FIELD(std::int32_t, ctx, 0x5f8) != 0) {
            // "combat definitions require package initialization"
            ret = sub_140983470(L, GB_GP(const char, 0x140cd4cf8));
            goto done;
        }
        if (GB_FIELD(u64, ctx, 0x228) == 0) {
            ret = sub_140983470(L, GB_GP(const char, 0x140cd4d30));  // "combat define service unavailable"
            goto done;
        }
        if (!sub_1408fa370(ctx, GB_FIELD(u64, ctx, 0x788))) {
            PushNilRaw(L);
            sub_1409809d0(L, "scope_stale", 11);
            goto done;  // returns the argument count (2)
        }
        {
            u64 a = GB_FIELD(u64, ctx, 0x140);
            u64 b;
            if (a > 7 || (b = GB_FIELD(u64, ctx, 0x7b0)) > 0xf) {
                sub_140983470(L, GB_GP(const char, 0x140cd4915));  // "native action budget exceeded"
                a = GB_FIELD(u64, ctx, 0x140);
                b = GB_FIELD(u64, ctx, 0x7b0);
            }
            GB_FIELD(u64, ctx, 0x140) = a + 1;
            GB_FIELD(u64, ctx, 0x7b0) = b + 1;
        }
        fields[0].len = name.len;
        fields[0].ptr = name.p;
        i64 id;
        try {
            if (GB_FIELD(u64, ctx, 0x228) == 0) sub_140b99cb0();
            using Invoker = i64 (*)(void*, const StrView531*, const CombatAbility531*);
            id = GB_FIELD(Invoker, ctx, 0x230)(ctx + 0x218, &fields[0], &ab);
        } catch (...) {
            ret = sub_140983470(L, GB_GP(const char, 0x140cd4d92));  // "combat definition failed"
            goto done;
        }
        if (id <= 0) {
            ret = sub_140983470(L, GB_GP(const char, 0x140cd4d58));  // "invalid combat ability identity"
        } else {
            ret = 1;
            PushIntRaw(L, id);
        }
    done:
        StrDispose(&name);
        sg.s = nullptr;
    }
    return ret;
}

namespace {

// 0x1409221f0 request, 0x240 bytes (rsp+0x20 in the original); destroyed by
// 0x140907380. Only the members this function touches are named.
struct DropElem531 {  // 0x40-byte vector element with a std::string at +0x08
    u8 unknown_00[8];
    Str531 s;
    u8 unknown_28[0x18];
};
static_assert(sizeof(DropElem531) == 0x40);

struct DropRequest531 {
    std::int32_t kind;        // +0x000
    u8 unknown_004[4];
    i64 arg1;                 // +0x008
    i64 arg2;                 // +0x010 (arg 5 for kind 15)
    Str531 str_18;            // +0x018
    u64 scope;                // +0x038
    i64 arg6;                 // +0x040 (kind 15)
    double x;                 // +0x048
    double y;                 // +0x050
    std::int32_t arg3_u16;    // +0x058 (kind 12)
    std::int32_t arg_u8;      // +0x05c
    i64 arg2_copy;            // +0x060
    i64 arg4;                 // +0x068
    std::int32_t arg3_u32;    // +0x070
    u8 arg7_u8;               // +0x074 (kind 12)
    u8 unknown_075[0x4b];
    Str531 str_c0;            // +0x0c0
    DropElem531* vec_begin;   // +0x0e0
    DropElem531* vec_end;     // +0x0e8
    DropElem531* vec_cap;     // +0x0f0
    u8 unknown_0f8[8];
    Str531 str_100;           // +0x100
    u8 unknown_120[0x10];
    Str531 str_130;           // +0x130
    Str531 str_150;           // +0x150
    u8 unknown_170[8];
    std::int32_t value_178;   // +0x178
    u8 unknown_17c[0x3c];
    u8 fn_storage[0x10];      // +0x1b8 std::function
    void (*fn_manager)(void*, void*, int);  // +0x1c8
    void* fn_invoker;         // +0x1d0
    u8 unknown_1d8[0x30];
    Str531 str_208;           // +0x208
};
static_assert(offsetof(DropRequest531, str_18) == 0x18);
static_assert(offsetof(DropRequest531, scope) == 0x38);
static_assert(offsetof(DropRequest531, x) == 0x48);
static_assert(offsetof(DropRequest531, arg3_u16) == 0x58);
static_assert(offsetof(DropRequest531, arg2_copy) == 0x60);
static_assert(offsetof(DropRequest531, arg3_u32) == 0x70);
static_assert(offsetof(DropRequest531, arg7_u8) == 0x74);
static_assert(offsetof(DropRequest531, str_c0) == 0xc0);
static_assert(offsetof(DropRequest531, vec_begin) == 0xe0);
static_assert(offsetof(DropRequest531, str_100) == 0x100);
static_assert(offsetof(DropRequest531, str_130) == 0x130);
static_assert(offsetof(DropRequest531, str_150) == 0x150);
static_assert(offsetof(DropRequest531, value_178) == 0x178);
static_assert(offsetof(DropRequest531, fn_storage) == 0x1b8);
static_assert(offsetof(DropRequest531, fn_manager) == 0x1c8);
static_assert(offsetof(DropRequest531, str_208) == 0x208);
static_assert(sizeof(DropRequest531) == 0x228);  // + 0x18 tail bytes, memset 0x240

struct DropStorage531 {
    DropRequest531 r;
    u8 tail[0x18];
};
static_assert(sizeof(DropStorage531) == 0x240);

struct DropGuard531 {
    DropRequest531* r;
    ~DropGuard531() {
        if (r != nullptr) sub_140907380(r);
    }
};

// Inline destructor sequence of the original normal exit.
void DestroyDropRequest(DropRequest531* r) {
    StrDispose(&r->str_208);
    if (r->fn_manager != nullptr) r->fn_manager(r->fn_storage, r->fn_storage, 3);
    StrDispose(&r->str_150);
    StrDispose(&r->str_130);
    StrDispose(&r->str_100);
    DropElem531* e = r->vec_end;
    DropElem531* it = r->vec_begin;
    if (e != it) {
        do {
            StrDispose(&it->s);
            ++it;
        } while (e != it);
        it = r->vec_begin;
    }
    if (it != nullptr)
        sub_140af1ff0(it, reinterpret_cast<u8*>(r->vec_cap) - reinterpret_cast<u8*>(it));
    StrDispose(&r->str_c0);
    StrDispose(&r->str_18);
}

}  // namespace

// 0x1409221f0
int DropAction_1409221f0(void* L) {
    u8* ctx = GB_FIELD(u8*, L, -8);
    const i64 kind64 = sub_140980380(L, -1001001);  // lua_upvalueindex(1)
    const std::int32_t kind = static_cast<std::int32_t>(kind64);
    const std::int32_t nargs = static_cast<std::int32_t>((Top(L) - (Func(L) + 0x10)) >> 4);
    bool flag;
    if (kind == 12) {
        if (static_cast<std::uint32_t>(nargs - 6) > 1)
            return sub_140983470(L, GB_GP(const char, 0x140cd4db0));  // "invalid drop action argument count"
        flag = true;
    } else {
        flag = (nargs != 6) && (kind == 14);
        if (flag) return sub_140983470(L, GB_GP(const char, 0x140cd4db0));
        if (kind == 15) {
            if (static_cast<std::uint32_t>(nargs - 6) > 1)
                return sub_140983470(L, GB_GP(const char, 0x140cd4db0));
            flag = true;
        } else if ((kind & ~2) != 12) {
            if (static_cast<std::uint32_t>(nargs - 4) > 1)
                return sub_140983470(L, GB_GP(const char, 0x140cd4db0));
            flag = true;
        }
    }

    DropStorage531 store;
    DropRequest531* r = &store.r;
    memset(&store, 0, 0x240);
    r->kind = kind;
    r->str_18.p = r->str_18.buf;
    r->str_c0.p = r->str_c0.buf;
    r->str_100.p = r->str_100.buf;
    r->str_130.p = r->str_130.buf;
    r->str_150.p = r->str_150.buf;
    r->str_208.p = r->str_208.buf;
    r->scope = GB_FIELD(u64, ctx, 0x788);
    r->value_178 = 2;

    int ret;
    {
        DropGuard531 g{r};
        r->arg1 = sub_1408f9700(L, 1, 0x7fffffffffffffffll);
        const i64 a2 = sub_1408f9700(L, 2, 0x7fffffffffffffffll);
        r->arg2_copy = a2;
        r->arg2 = a2;
        bool coords;
        if (kind == 12) {
            r->arg3_u16 = static_cast<std::int32_t>(sub_1408f9700(L, 3, 0xffff));
            r->arg_u8 = static_cast<std::int32_t>(sub_1408f9700(L, 4, 0xff));
            if (nargs == 7) r->arg7_u8 = sub_1408f9620(L, 7, 0, 0xff);
            coords = true;
        } else {
            r->arg3_u32 = static_cast<std::int32_t>(sub_1408f9700(L, 3, 0xffffffffll));
            r->arg4 = sub_1408f9700(L, 4, 0x7fffffffffffffffll);
            if (kind == 15) {
                r->arg2 = sub_1408f9700(L, 5, 0x7fffffffffffffffll);
                r->arg6 = sub_1408f9700(L, 6, 0x7fffffffffffffffll);
                if (nargs == 7) r->arg_u8 = static_cast<std::int32_t>(sub_1408f9700(L, 7, 0xff));
                coords = false;
            } else {
                if (nargs == 5 && flag) r->arg_u8 = static_cast<std::int32_t>(sub_1408f9700(L, 5, 0xff));
                coords = (kind == 14);
            }
        }
        if (coords) {
            if (sub_140980160(L, 5) != 3 || sub_140980160(L, 6) != 3) {
                // "drop coordinates must be finite numbers"
                ret = sub_140983470(L, GB_GP(const char, 0x140cd4dd8));
                goto done;
            }
            const double x = sub_140980240(L, 5);
            r->x = x;
            const double y = sub_140980240(L, 6);
            r->y = y;
            if (!Finite531(x) || !Finite531(y) || 0.0 > x || 0.0 > y || x > 10000000.0 || y > 10000000.0) {
                ret = sub_140983470(L, GB_GP(const char, 0x140cd4e00));  // "drop coordinates out of range"
                goto done;
            }
        }

        if (GB_FIELD(u8, ctx, 0x13f) == 0 || GB_FIELD(u64, ctx, 0x128) == 0) {
            ret = sub_140983470(L, GB_GP(const char, 0x140cd4e20));  // "drop action service unavailable"
            goto done;
        }
        if (GB_FIELD(u64, ctx, 0xd8) != 0) {
            bool ok;
            try {
                using Gate = bool (*)(void*);
                ok = GB_FIELD(Gate, ctx, 0xe0)(ctx + 0xc8);
            } catch (...) {
                ok = false;
            }
            if (!ok) {
                sub_140980990(L);
                ret = 1;
                goto done;
            }
        }
        {
            const u64 a = GB_FIELD(u64, ctx, 0x140);
            if (a > 7) {
                ret = sub_140983470(L, GB_GP(const char, 0x140cd4915));  // "native action budget exceeded"
                goto done;
            }
            const u64 b = GB_FIELD(u64, ctx, 0x7b0);
            if (b > 0xf) {
                ret = sub_140983470(L, GB_GP(const char, 0x140cd4915));
                goto done;
            }
            GB_FIELD(u64, ctx, 0x140) = a + 1;
            GB_FIELD(u64, ctx, 0x7b0) = b + 1;
        }
        i64 t;
        try {
            if (GB_FIELD(u64, ctx, 0x128) == 0) sub_140b99cb0();
            using Invoker = i64 (*)(void*, const DropRequest531*);
            t = GB_FIELD(Invoker, ctx, 0x130)(ctx + 0x118, r);
        } catch (...) {
            ret = sub_140983470(L, GB_GP(const char, 0x140cd4e5c));  // "drop action submission failed"
            goto done;
        }
        if (t < 0) {
            ret = sub_140983470(L, GB_GP(const char, 0x140cd4e40));  // "invalid drop request ticket"
            goto done;
        }
        if (t == 0)
            sub_140980990(L);
        else
            sub_1409809b0(L, t);
        ret = 1;
    done:
        DestroyDropRequest(r);
        g.r = nullptr;
    }
    return ret;
}

// 0x140922850: node layout of std::map<std::string, std::variant<...>>:
// +0x10 left, +0x18 right, +0x20 key, +0x40 value storage, +0x70 variant index.
i64 MapGetInt_140922850(u8* map, const char* key, i64 lo, i64 hi) {
    Str531 k;
    k.p = k.buf;
    u64 n = strlen(key);
    u64 cap = n;
    if (n > 0xf) {
        k.p = static_cast<char*>(sub_140ad2550(&k, &cap, 0));
        k.cap = cap;
        memcpy(k.p, key, n);
        n = cap;
    } else if (n == 1) {
        k.buf[0] = key[0];
    } else if (n != 0) {
        memcpy(k.p, key, n);
        n = cap;
    }
    k.p[n] = 0;
    k.len = n;

    i64 value;
    {
        StrGuard531 sg{&k};
        u8* node = GB_FIELD(u8*, map, 0x10);
        u8* const header = map + 8;
        u8* best = header;
        if (node == nullptr) sub_140b99a80(GB_GP(const char, 0x140cd4e7a));  // "map::at"
        // lower_bound: node_key.compare(key) < 0 -> right, else record and go left
        do {
            const char* nk = GB_FIELD(const char*, node, 0x20);
            const u64 nl = GB_FIELD(u64, node, 0x28);
            const u64 m = n <= nl ? n : nl;
            int c = 0;
            bool decided = false;
            if (m != 0) {
                c = memcmp(nk, k.p, m);
                decided = c != 0;
            }
            if (!decided) {
                const i64 diff = static_cast<i64>(nl - n);
                if (diff > 0x7fffffff) {
                    best = node;
                    node = GB_FIELD(u8*, node, 0x10);
                    continue;
                }
                if (diff < -0x80000000ll) {
                    node = GB_FIELD(u8*, node, 0x18);
                    continue;
                }
                c = static_cast<int>(diff);
            }
            if (c >= 0) {
                best = node;
                node = GB_FIELD(u8*, node, 0x10);
            } else {
                node = GB_FIELD(u8*, node, 0x18);
            }
        } while (node != nullptr);
        if (header == best) sub_140b99a80(GB_GP(const char, 0x140cd4e7a));
        // key.compare(best_key) < 0 -> not found
        {
            const u64 bl = GB_FIELD(u64, best, 0x28);
            const u64 m = n <= bl ? n : bl;
            int c = 0;
            bool decided = false;
            if (m != 0) {
                c = memcmp(k.p, GB_FIELD(const char*, best, 0x20), m);
                decided = c != 0;
            }
            if (!decided) {
                const i64 diff = static_cast<i64>(n - bl);
                if (diff > 0x7fffffff)
                    c = 0;
                else if (diff < -0x80000000ll)
                    sub_140b99a80(GB_GP(const char, 0x140cd4e7a));
                else
                    c = static_cast<int>(diff);
            }
            if (c < 0) sub_140b99a80(GB_GP(const char, 0x140cd4e7a));
        }
        const u8 idx = GB_FIELD(u8, best, 0x70);
        if (idx != 2) sub_140b83300(static_cast<u8>(idx + 1) == 0);
        value = GB_FIELD(i64, best, 0x40);
        StrDispose(&k);
        sg.s = nullptr;
    }
    if (value < lo || value > hi) ThrowInvalid(key);
    return value;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140921150, gt::lua_bridge::CombatSubmit_140921150)
GB_HOOK(0x1409218c0, gt::lua_bridge::CombatDefine_1409218c0)
GB_HOOK(0x1409221f0, gt::lua_bridge::DropAction_1409221f0)
GB_HOOK(0x140922850, gt::lua_bridge::MapGetInt_140922850)
