// Batch gt-0545 (index 544): 0x140978080..0x1409787e7.
// Entity / replica description validators ("entity binding invalid",
// "invalid replica binding", ...).  The binding check accepts dotted
// identifiers: segments of [a-z][a-z0-9_]*, separated by single '.', with at
// least one '.'.  Translated from the disassembly (chunks/14096c920.asm) with
// the ida-full pseudo-C as a hint; failure paths throw through the original
// runtime exactly as the original (helper 0x140b97c3c for the "entity" checks,
// inline allocate/construct/throw for the "replica" checks).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* ex);                                    // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                 // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                  // ~invalid_argument
[[noreturn]] void sub_140b99940(const char* what);               // std::__throw_logic_error
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                   // string::_M_dispose
// CRT imports (thunks 0x1409e1260 / 0x1409e1470), bound by asm label so GCC
// does not expand them as builtins.
std::uint64_t gb_strlen(const char* s) __asm__("strlen");
void* gb_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");

// original code
[[noreturn]] void sub_140b97c3c(const char* msg);  // allocate + construct + throw (type 0x140d06aa0)
// map<std::string, ...>::find(key data, key length); end() == map + 8.
char* sub_140666100(void* map, const char* key, std::uint64_t len);
void sub_140974d80(void* self, void* arg);
}

namespace gt::lua_bridge {
namespace {

// std::__cxx11::basic_string<char> layout.
struct Str {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(Str) == 0x20);

// Out-of-line _M_dispose on unwind only.
struct StrUnwindGuard {
    Str* s;
    bool armed;
    ~StrUnwindGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] __attribute__((noinline)) void ThrowReplica(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// Builds a std::string from a C string the way the inlined libstdc++
// constructor in this binary does (null check, SSO for <= 15).
inline void StrFromCStr(Str* s, const char* name) {
    s->p = s->buf;
    if (name == nullptr)
        sub_140b99940(GB_GP(const char, 0x140cd8e20));  // "basic_string: construction from null is not valid"
    std::uint64_t n = gb_strlen(name);
    std::uint64_t len = n;
    char* d;
    if (n > 15) {
        d = sub_140ad2550(s, &len, 0);
        s->p = d;
        s->cap = len;
        gb_memcpy(d, name, n);
        n = len;
        d = s->p;
    } else if (n == 1) {
        s->buf[0] = name[0];
        d = s->buf;
    } else if (n == 0) {
        d = s->buf;
    } else {
        gb_memcpy(s->buf, name, n);
        n = len;
        d = s->p;
    }
    d[n] = 0;
    s->len = n;
}

}  // namespace

// layout: entity description
//   +0x00 const char* binding data, +0x08 uint64 binding length,
//   +0x20 int64 (must be > 0)
// 0x140978080: validates the entity binding name; throws
// "entity binding invalid".  Returns the scan pointer left in rax (callers
// ignore it).
const char* ValidateEntityBinding(const void* self) {
    const char* const fail = GB_GP(const char, 0x140cd8de8);  // "entity binding invalid"
    std::uint64_t len = GB_FIELD(std::uint64_t, self, 0x8);
    if (len - 1 > 0x7f) sub_140b97c3c(fail);
    const std::uint8_t* p = GB_FIELD(const std::uint8_t*, self, 0x0);
    bool dot = false;
    const std::uint8_t* end = p + len;
    const std::uint8_t* q;
    std::uint8_t c;
    std::uint8_t d;

seg_start:  // 0x1409780a9
    c = *p;
    if (c == '.') sub_140b97c3c(fail);
    c = static_cast<std::uint8_t>(c - 'a');
check_first:  // 0x1409780b3
    if (c > 0x19) sub_140b97c3c(fail);
    q = p + 1;
    if (end == q) goto done;
    d = p[1];
    if (d == '.') goto after_dot;
not_lower_check:  // 0x1409780cd
    if (static_cast<std::uint8_t>(d - 'a') > 0x19) goto not_lower;
lower_loop:  // 0x1409780d7
    if (end == q + 1) goto done;
    d = q[1];
    if (d == '.') {  // 0x140978160
        p = q + 2;
        dot = true;
        if (end != p) goto seg_start;
        sub_140b97c3c(fail);
    }
    ++q;
    if (static_cast<std::uint8_t>(d - 'a') <= 0x19) goto lower_loop;
not_lower:  // 0x1409780f6
    if (static_cast<std::uint8_t>(d - '0') > 9 && d != '_') sub_140b97c3c(fail);
    ++q;  // 0x140978105
    if (end == q) goto done;
    d = *q;
    if (d != '.') goto not_lower_check;
after_dot:  // 0x140978116
    p = q + 1;
    if (end == p) sub_140b97c3c(fail);
    c = q[1];
    if (c == '.') sub_140b97c3c(fail);
    c = static_cast<std::uint8_t>(c - 'a');
    dot = true;
    goto check_first;

done:  // 0x140978140
    if (!dot) sub_140b97c3c(fail);
    if (GB_FIELD(std::int64_t, self, 0x20) <= 0) sub_140b97c3c(fail);
    return reinterpret_cast<const char*>(q);
}

// layout: self +0x00 map<std::string,...> (end node at +0x08),
//   +0x28 uint64 expected field count, +0x30 uint8 kind (must be 6)
// names: { const char** data; uint64 count; }
// 0x140978180: checks that every name is a key of the object's field map.
void* ValidateEntityObjectFields(void* self, const void* names) {
    const char* const* it = GB_FIELD(const char* const*, names, 0x0);
    std::uint64_t count = GB_FIELD(std::uint64_t, names, 0x8);
    if (GB_FIELD(std::uint8_t, self, 0x30) != 6 || count != GB_FIELD(std::uint64_t, self, 0x28))
        sub_140b97c3c(GB_GP(const char, 0x140cd8dff));  // "entity object fields invalid"
    const char* const* last = it + count;
    char* end_node = static_cast<char*>(self) + 8;
    for (; last != it; ++it) {
        Str s;
        StrUnwindGuard g{&s, true};
        StrFromCStr(&s, *it);
        char* found = sub_140666100(self, s.p, s.len);
        if (end_node == found)
            sub_140b97c3c(GB_GP(const char, 0x140cd8e52));  // "entity object field missing"
        g.armed = false;
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    }
    return self;
}

// layout: entity state
//   +0x00 double x, +0x08 double y, +0x10 int32 (must be -1 or 1),
//   +0x18 double w, +0x20 double h, +0x28 int32 (non-zero),
//   +0x30 uint32 health, +0x34 uint32 max health, +0x38 int32,
//   +0x40 sub-object passed to 0x140974d80, +0x70 uint8
// 0x1409782e0
void ValidateEntityState(void* self, std::uint8_t require_alive) {
    const double kMax = GB_G(double, 0x140cd9530);  // DBL_MAX
    const char* const transform = GB_GP(const char, 0x140cd8e6e);  // "entity transform invalid"
    const char* const body = GB_GP(const char, 0x140cd8e87);       // "entity body invalid"
    double x = GB_FIELD(double, self, 0x0);
    if (!(kMax >= __builtin_fabs(x))) sub_140b97c3c(transform);
    double y = GB_FIELD(double, self, 0x8);
    if (!(kMax >= __builtin_fabs(y))) sub_140b97c3c(transform);
    if (x < 0.0) sub_140b97c3c(transform);
    if (y < 0.0) sub_140b97c3c(transform);
    if (((GB_FIELD(std::uint32_t, self, 0x10) + 1u) & 0xfffffffdu) != 0) sub_140b97c3c(transform);

    double w = GB_FIELD(double, self, 0x18);
    const double k128 = GB_G(double, 0x140cd9538);  // 128.0
    if (!(k128 >= w)) sub_140b97c3c(body);
    double h = GB_FIELD(double, self, 0x20);
    if (!(k128 >= h)) sub_140b97c3c(body);
    if (GB_FIELD(std::int32_t, self, 0x28) == 0) sub_140b97c3c(body);
    if (!(kMax >= __builtin_fabs(w))) sub_140b97c3c(body);
    if (!(kMax >= __builtin_fabs(h))) sub_140b97c3c(body);
    if (0.0 >= w) sub_140b97c3c(body);
    if (0.0 >= h) sub_140b97c3c(body);
    double right = w + x;
    if (!(kMax >= right)) sub_140b97c3c(body);
    double bottom = h + y;
    if (!(kMax >= bottom)) sub_140b97c3c(body);
    if (!(right > x)) sub_140b97c3c(body);
    if (!(bottom > y)) sub_140b97c3c(body);

    std::uint32_t max_hp = GB_FIELD(std::uint32_t, self, 0x34);
    const char* const health = GB_GP(const char, 0x140cd8e9b);  // "entity health invalid"
    if (max_hp - 1u > 0xf423fu) sub_140b97c3c(health);
    std::uint32_t hp = GB_FIELD(std::uint32_t, self, 0x30);
    if (max_hp < hp) sub_140b97c3c(health);
    if (require_alive == 1 && hp == 0) sub_140b97c3c(health);

    const char* const state = GB_GP(const char, 0x140cd8eb1);  // "entity state invalid"
    if (GB_FIELD(std::int32_t, self, 0x38) <= 0) sub_140b97c3c(state);
    if (GB_FIELD(std::uint8_t, self, 0x70) == 0) sub_140b97c3c(state);

    struct alignas(16) Block {
        std::uint64_t q[4];
    };
    Block arg;
    const std::uint64_t* src = GB_GP(const std::uint64_t, 0x140cd9540);
    arg.q[0] = src[0];
    arg.q[1] = src[1];
    arg.q[2] = src[2];
    arg.q[3] = src[3];
    sub_140974d80(static_cast<char*>(self) + 0x40, &arg);
}

// layout: replica packet header (int64 fields)
//   +0x00 uint32 begin flag/serial index, +0x08/+0x10/+0x18 > 0,
//   +0x20 >= 0, +0x28 binding data, +0x30 binding length, +0x48 > 0,
//   +0x50/+0x58 world (> 0)
// 0x140978460: returns the +0x18 field.
std::int64_t ValidateReplicaPacket(const void* self) {
    const char* const fail = GB_GP(const char, 0x140cd8ec6);  // "invalid replica binding"
    std::uint64_t len = GB_FIELD(std::uint64_t, self, 0x30);
    if (len - 1 > 0x5f) ThrowReplica(fail);
    const std::uint8_t* p = GB_FIELD(const std::uint8_t*, self, 0x28);
    bool dot = false;
    const std::uint8_t* end = p + len;
    const std::uint8_t* q;
    std::uint8_t c;
    std::uint8_t d;

seg_start:  // 0x1409784ba
    c = *p;
    if (c == '.') ThrowReplica(fail);
    c = static_cast<std::uint8_t>(c - 'a');
check_first:  // 0x1409784c4
    if (c > 0x19) ThrowReplica(fail);
    q = p + 1;
    if (end == q) goto done;
    d = p[1];
    if (d == '.') goto after_dot;
not_lower_check:
    if (static_cast<std::uint8_t>(d - 'a') > 0x19) goto not_lower;
lower_loop:
    if (q + 1 == end) goto done;
    d = q[1];
    if (d == '.') {  // 0x140978558
        p = q + 2;
        dot = true;
        if (end != p) goto seg_start;
        ThrowReplica(fail);
    }
    ++q;
    if (static_cast<std::uint8_t>(d - 'a') <= 0x19) goto lower_loop;
not_lower:
    if (static_cast<std::uint8_t>(d - '0') > 9 && d != '_') ThrowReplica(fail);
    ++q;
    if (end == q) goto done;
    d = *q;
    if (d != '.') goto not_lower_check;
after_dot:  // 0x14097852b
    p = q + 1;
    if (end == p) ThrowReplica(fail);
    c = q[1];
    if (c == '.') ThrowReplica(fail);
    c = static_cast<std::uint8_t>(c - 'a');
    dot = true;
    goto check_first;

done:  // 0x140978570
    if (!dot) ThrowReplica(fail);
    if (GB_FIELD(std::int64_t, self, 0x48) <= 0) ThrowReplica(fail);
    if (GB_FIELD(std::int64_t, self, 0x50) <= 0 || GB_FIELD(std::int64_t, self, 0x58) <= 0)
        ThrowReplica(GB_GP(const char, 0x140cd8ede));  // "invalid replica world"
    const char* const ident = GB_GP(const char, 0x140cd8ef8);  // "invalid replica packet identity"
    if (GB_FIELD(std::int64_t, self, 0x8) <= 0) ThrowReplica(ident);
    if (GB_FIELD(std::int64_t, self, 0x10) <= 0) ThrowReplica(ident);
    std::int64_t result = GB_FIELD(std::int64_t, self, 0x18);
    if (result <= 0) ThrowReplica(ident);
    if (GB_FIELD(std::int64_t, self, 0x20) < 0) ThrowReplica(ident);
    if (GB_FIELD(std::uint32_t, self, 0x0) == 0 && result != 1)
        ThrowReplica(GB_GP(const char, 0x140cd8f18));  // "replica begin serial must be one"
    return result;
}

// self: { map<std::string, ...>* fields; }
// 0x140978650: returns &value of fields[name] (node + 0x40); throws
// "replica packet field missing".  The temporary key string has no unwind
// cleanup in the original.
void* ReplicaPacketField(void* const* self, const char* name) {
    char* map = static_cast<char*>(self[0]);
    Str s;
    s.p = s.buf;
    if (name == nullptr)
        sub_140b99940(GB_GP(const char, 0x140cd8e20));  // "basic_string: construction from null is not valid"
    std::uint64_t n = gb_strlen(name);
    std::uint64_t len = n;
    char* found;
    if (n > 1) {
        char* dst;
        if (n > 15) {
            dst = sub_140ad2550(&s, &len, 0);
            s.p = dst;
            s.cap = len;
        } else {
            dst = s.buf;
        }
        gb_memcpy(dst, name, n);
        std::uint64_t l = len;
        s.p[l] = 0;
        s.len = l;
        char* p = s.p;
        found = sub_140666100(map, p, l);
        if (p != s.buf) sub_140af1ff0(p, s.cap + 1);
        map = static_cast<char*>(self[0]);
    } else if (n == 1) {
        s.buf[0] = name[0];
        s.buf[1] = 0;
        s.len = 1;
        found = sub_140666100(map, s.buf, 1);
    } else {
        s.buf[0] = 0;
        s.len = 0;
        found = sub_140666100(map, s.buf, 0);
    }
    if (found == map + 8) ThrowReplica(GB_GP(const char, 0x140cd8f39));  // "replica packet field missing"
    return found + 0x40;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140978080, gt::lua_bridge::ValidateEntityBinding)
GB_HOOK(0x140978180, gt::lua_bridge::ValidateEntityObjectFields)
GB_HOOK(0x1409782e0, gt::lua_bridge::ValidateEntityState)
GB_HOOK(0x140978460, gt::lua_bridge::ValidateReplicaPacket)
GB_HOOK(0x140978650, gt::lua_bridge::ReplicaPacketField)
