// gt-0527 (batch index 526) — client Lua scripting / verification-harness
// helpers in 0x140903560..0x1409074df.
//
// Lua 5.4 layouts (as in the other lua_bridge batches):
//   lua_State: -0x8 extra space (owning host object), +0x10 top, +0x18 l_G,
//              +0x20 ci (ci->func at +0x00), +0x40 tbclist.
//   TValue {value 8, tt 1} stride 0x10; global_State nilvalue at +0x50.
//   TString: +0x0b shrlen (0xff => long string, lnglen at +0x10), contents at +0x18.
// Host object behind lua_getextraspace (layout: offsets only):
//   +0x070 uint64 log byte limit, +0x078 uint64 log call limit,
//   +0x084 bool log permission, +0x088 std::function<void(pair*)> log sink,
//   +0x610 uint64 log call counter, +0x788 int64 value pushed by sub_140903560.
#include <cstdint>
#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
int sub_140983470(void* L, const char* fmt, ...);                   // luaL_error
int sub_1409839f0(void* L, int arg, const char* tname);             // luaL_typeerror
const char* sub_1409805f0(void* L, int idx, std::uint64_t* len);    // lua_tolstring
int sub_140980160(void* L, int idx);                                // lua_type
int sub_140981060(void* L, int idx);                                // lua_getmetatable
int sub_140983050(void* L, int idx);                                // lua_next
void* sub_140996e20(void* L, void* level, int status);              // luaF_close
void sub_14097ff40(void* L);                                        // lua_settop(L, -2)
void* sub_140666100(void* map, const char* key, std::uint64_t len); // map<string,Value>::find
std::uint64_t sub_1409e1260(const char* s) __asm__("strlen");       // strlen (CRT import thunk)
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");  // memcpy (CRT import thunk)
int sub_1409e1468(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");  // memcmp (CRT import thunk)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // basic_string::_M_create
void sub_140af1ff0(void* p, std::uint64_t size);                    // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                            // __cxa_allocate_exception
void sub_140af2410(void* ex);                                       // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void (*dtor)(void*));  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                    // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                     // ~invalid_argument
[[noreturn]] void sub_140b71110();                                  // __throw_logic_error("basic_string: construction from null...")
}

namespace gt::lua_bridge {

namespace {

template <class T>
inline T& F(void* base, std::int64_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

struct ExFree {
    void* p;
    ~ExFree() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFree g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

// index2value(L, idx) for a positive stack index (inlined in the original).
inline std::uint8_t* StackArg(void* L, int idx) {
    std::uint8_t* func = *F<std::uint8_t**>(L, 0x20);
    std::uint8_t* v = *reinterpret_cast<std::uint8_t**>(func) + 0x10 * idx;
    if (v >= F<std::uint8_t*>(L, 0x10)) v = F<std::uint8_t*>(L, 0x18) + 0x50;
    return v;
}

// std::string inline helpers (GCC __cxx11 layout: ptr, size, SSO/capacity).
inline void FreeStr(void* s) {
    char* p = F<char*>(s, 0);
    if (p != static_cast<char*>(s) + 0x10) sub_140af1ff0(p, F<std::uint64_t>(s, 0x10) + 1);
}

// basic_string(const char* s, size_t n) constructor body, as inlined.
inline void* MakeString(void* out, const char* s, std::uint64_t n) {
    char* buf = static_cast<char*>(out) + 0x10;
    F<char*>(out, 0) = buf;
    if (s == nullptr) sub_140b71110();
    std::uint64_t cap = n;
    if (n > 0xf) {
        buf = sub_140ad2550(out, &cap, 0);
        F<char*>(out, 0) = buf;
        F<std::uint64_t>(out, 0x10) = cap;
    } else if (n == 1) {
        buf[0] = s[0];
        buf[1] = 0;
        F<std::uint64_t>(out, 8) = 1;
        return out;
    }
    if (n != 0) sub_1409e1470(buf, s, n);
    n = cap;
    F<char*>(out, 0)[n] = 0;
    F<std::uint64_t>(out, 8) = n;
    return out;
}

// Builds a temporary std::string from `key` and looks it up in the map that
// **ctx points at; returns the node or nullptr when it is the end node.
inline std::uint8_t* FindField(void** ctx, const char* key) {
    void** m = static_cast<void**>(*ctx);
    void* map = *m;
    struct {
        char* ptr;
        std::uint64_t size;
        union {
            std::uint64_t cap;
            char buf[16];
        };
    } tmp;
    tmp.ptr = tmp.buf;
    std::uint64_t n = sub_1409e1260(key);
    std::uint64_t cap = n;
    std::uint8_t* node;
    if (n <= 0xf && n == 1) {
        tmp.buf[1] = 0;
        tmp.buf[0] = key[0];
        tmp.size = 1;
        node = static_cast<std::uint8_t*>(sub_140666100(map, tmp.buf, 1));
    } else if (n == 0) {
        tmp.buf[0] = 0;
        tmp.size = 0;
        node = static_cast<std::uint8_t*>(sub_140666100(map, tmp.buf, 0));
    } else {
        char* d = tmp.buf;
        if (n > 0xf) {
            d = sub_140ad2550(&tmp, &cap, 0);
            tmp.ptr = d;
            tmp.cap = cap;
        }
        sub_1409e1470(d, key, n);
        std::uint64_t len = cap;
        tmp.ptr[len] = 0;
        char* p = tmp.ptr;
        tmp.size = len;
        node = static_cast<std::uint8_t*>(sub_140666100(map, p, len));
        if (p != tmp.buf) sub_140af1ff0(p, tmp.cap + 1);
        m = static_cast<void**>(*ctx);
    }
    if (node == static_cast<std::uint8_t*>(*m) + 8) return nullptr;
    return node;
}

}  // namespace

// Lua C function: pushes the integer at host+0x788.
int LuaPushHostValue788(void* L) {
    std::int64_t v = F<std::int64_t>(F<void*>(L, -8), 0x788);
    std::uint8_t* top = F<std::uint8_t*>(L, 0x10) + 0x10;
    top[-8] = 3;
    *reinterpret_cast<std::int64_t*>(top - 0x10) = v;
    F<std::uint8_t*>(L, 0x10) = top;
    return 1;
}

// Destructor body of a record: std::string +0x70, +0x40, vector of 64-byte
// elements (std::string at +0x08) at +0x20, std::string +0x00.
void Record903c70Destroy(void* self) {
    FreeStr(static_cast<char*>(self) + 0x70);
    FreeStr(static_cast<char*>(self) + 0x40);
    char* e = F<char*>(self, 0x28);
    char* b = F<char*>(self, 0x20);
    if (e != b) {
        for (; e != b; b += 0x40) FreeStr(b + 8);
        b = F<char*>(self, 0x20);
    }
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(F<char*>(self, 0x30) - b));
    FreeStr(self);
}

// Reads a numeric control field; returns it as float.
float ControlNumberField(void** ctx, const char* key) {
    std::uint8_t* node = FindField(ctx, key);
    if (node == nullptr) ThrowInvalidArgument("control numeric field required");
    std::uint8_t kind = node[0x70];
    double v;
    double a;
    if (kind == 3) {
        v = *reinterpret_cast<double*>(node + 0x40);
        a = __builtin_fabs(v);
        if (!(1.7976931348623157e308 >= a)) ThrowInvalidArgument("control number outside bounds");
    } else {
        if (kind != 2) ThrowInvalidArgument("control field must be numeric");
        v = static_cast<double>(*reinterpret_cast<std::int64_t*>(node + 0x40));
        a = __builtin_fabs(v);
    }
    if (a > 1000000.0) ThrowInvalidArgument("control number outside bounds");
    return static_cast<float>(v);
}

// Reads an integer field and checks lo <= value <= hi.
std::int64_t AtomicReaderIntField(void** ctx, const char* key, std::int64_t lo, std::int64_t hi) {
    std::uint8_t* node = FindField(ctx, key);
    if (node == nullptr) ThrowInvalidArgument("atomic reader field missing");
    if (node[0x70] == 2) {
        std::int64_t v = *reinterpret_cast<std::int64_t*>(node + 0x40);
        if (v >= lo && v <= hi) return v;
    }
    ThrowInvalidArgument("atomic reader integer field invalid");
}

// Returns (hidden result) the validated atomic key at stack index idx.
void* AtomicKeyArg(void* out, void* L, int idx) {
    if (sub_140980160(L, idx) != 4) ThrowInvalidArgument("atomic key must be a string");
    std::uint64_t len = 0;
    const char* s = sub_1409805f0(L, idx, &len);
    if (len - 1 > 0x7f) ThrowInvalidArgument("atomic key byte limit");
    const char* p = s;
    do {
        std::uint8_t c = static_cast<std::uint8_t>(*p);
        if (static_cast<std::uint8_t>((c & 0xdf) - 0x41) > 0x19 &&
            static_cast<std::uint8_t>(c - 0x2d) > 0xd && c != 0x5f)
            ThrowInvalidArgument("atomic key contains forbidden byte");
        ++p;
    } while (s + len != p);
    return MakeString(out, s, len);
}

// Returns (hidden result) the validated export name at stack index 1:
// segment ('.' segment)*, segment = [a-z][a-z0-9_]*, at most 128 bytes.
void* ExportNameArg(void* out, void* L) {
    std::uint8_t* v = StackArg(L, 1);
    if ((v[8] & 0xf) == 0 || (v[8] & 0xf) != 4) ThrowInvalidArgument("name must be a string");
    std::uint64_t len = 0;
    const char* s = sub_1409805f0(L, 1, &len);
    if (len - 1 > 0x7f) ThrowInvalidArgument("invalid export name");
    const char* end = s + len;
    const char* p = s;
    if (*p == '.') ThrowInvalidArgument("invalid export name");
    for (;;) {
        // p points at the first byte of a segment
        if (static_cast<std::uint8_t>(*p - 0x61) > 0x19) ThrowInvalidArgument("invalid export name");
        const char* q = p + 1;
        for (;;) {
            if (q == end) return MakeString(out, s, len);
            std::uint8_t c = static_cast<std::uint8_t>(*q);
            if (c == '.') break;
            if (static_cast<std::uint8_t>(c - 0x61) > 0x19 && static_cast<std::uint8_t>(c - 0x30) > 9 &&
                c != 0x5f)
                ThrowInvalidArgument("invalid export name");
            ++q;
        }
        p = q + 1;
        if (p == end || *p == '.') ThrowInvalidArgument("invalid export name");
    }
}

// Iterates the table at index 1; every key must be a string listed in
// `fields` ({len, ptr} pairs) and the table must not have a metatable.
int CheckDataTargetFields(void* L, std::uint64_t* fields) {
    std::uint64_t* names = reinterpret_cast<std::uint64_t*>(fields[0]);
    std::uint64_t count = fields[1];
    if (sub_140980160(L, 1) != 5) ThrowInvalidArgument("data target must be a table");
    if (sub_140981060(L, 1) != 0) {
        sub_14097ff40(L);
        ThrowInvalidArgument("data target metatable forbidden");
    }
    std::uint8_t* t = F<std::uint8_t*>(L, 0x10);
    std::uint64_t i = 0;
    std::uint64_t* end = names + count * 2;
    t[8] = 0;
    t += 0x10;
    for (;;) {
        F<std::uint8_t*>(L, 0x10) = t;
        int r = sub_140983050(L, 1);
        if (r == 0) return r;
        ++i;
        if (count < i) ThrowInvalidArgument("invalid data target field");
        std::uint8_t* top = F<std::uint8_t*>(L, 0x10);
        if ((top[-0x18] & 0xf) != 4) ThrowInvalidArgument("invalid data target field");
        std::uint8_t* ts = *reinterpret_cast<std::uint8_t**>(top - 0x20);
        std::uint64_t klen = ts[0xb];
        if (static_cast<std::uint8_t>(klen) == 0xff) klen = *reinterpret_cast<std::uint64_t*>(ts + 0x10);
        if (names == end) ThrowInvalidArgument("unknown data target field");
        std::uint64_t* e = names;
        for (;;) {
            if (klen == e[0] &&
                (klen == 0 || sub_1409e1468(ts + 0x18, reinterpret_cast<const void*>(e[1]), klen) == 0))
                break;
            e += 2;
            if (end == e) ThrowInvalidArgument("unknown data target field");
        }
        t = top - 0x10;
        if (!(F<std::uint8_t*>(L, 0x40) < t)) t = static_cast<std::uint8_t*>(sub_140996e20(L, t, 0));
    }
}

// Lua C function "log": permission + budget checks, forwards the string to
// the host's log sink std::function and returns true.
int LuaLog(void* L) {
    const char* err = "permission denied: log";
    void* host = F<void*>(L, -8);
    if (F<std::uint8_t>(host, 0x84) == 0) return sub_140983470(L, err);
    std::uint64_t len = 0;
    std::uint8_t* v = StackArg(L, 1);
    if ((v[8] & 0xf) != 4) sub_1409839f0(L, 1, "string");
    const char* s = sub_1409805f0(L, 1, &len);
    if (F<std::uint64_t>(host, 0x70) < len) return sub_140983470(L, "log budget exceeded");
    std::uint64_t n = F<std::uint64_t>(host, 0x610);
    if (n >= F<std::uint64_t>(host, 0x78)) return sub_140983470(L, "log budget exceeded");
    F<std::uint64_t>(host, 0x610) = n + 1;
    if (F<void*>(host, 0x98) != nullptr) {
        std::uint64_t pair[2] = {len, reinterpret_cast<std::uint64_t>(s)};
        try {
            F<void (*)(void*, void*)>(host, 0xa0)(static_cast<char*>(host) + 0x88, pair);
        } catch (...) {
            return sub_140983470(L, "log sink failed");
        }
    }
    std::uint8_t* top = F<std::uint8_t*>(L, 0x10);
    top[8] = 0x11;  // LUA_VTRUE
    F<std::uint8_t*>(L, 0x10) = top + 0x10;
    return 1;
}

// Destructor body of a harness record: std::string +0x208, std::function
// +0x1b8, std::string +0x150, +0x130, +0x100, vector of 64-byte elements
// (std::string at +0x08) at +0xe0, std::string +0xc0, +0x18.
void Record907380Destroy(void* self) {
    char* o = static_cast<char*>(self);
    FreeStr(o + 0x208);
    auto mgr = F<void (*)(void*, void*, int)>(self, 0x1c8);
    if (mgr != nullptr) mgr(o + 0x1b8, o + 0x1b8, 3);
    FreeStr(o + 0x150);
    FreeStr(o + 0x130);
    FreeStr(o + 0x100);
    char* e = F<char*>(self, 0xe8);
    char* b = F<char*>(self, 0xe0);
    if (e != b) {
        for (; e != b; b += 0x40) FreeStr(b + 8);
        b = F<char*>(self, 0xe0);
    }
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(F<char*>(self, 0xf0) - b));
    FreeStr(o + 0xc0);
    FreeStr(o + 0x18);
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140903560, gt::lua_bridge::LuaPushHostValue788)
GB_HOOK(0x140903c70, gt::lua_bridge::Record903c70Destroy)
GB_HOOK(0x140904cd0, gt::lua_bridge::ControlNumberField)
GB_HOOK(0x140904f00, gt::lua_bridge::AtomicReaderIntField)
GB_HOOK(0x1409050d0, gt::lua_bridge::AtomicKeyArg)
GB_HOOK(0x140905390, gt::lua_bridge::ExportNameArg)
GB_HOOK(0x140905710, gt::lua_bridge::CheckDataTargetFields)
GB_HOOK(0x140907220, gt::lua_bridge::LuaLog)
GB_HOOK(0x140907380, gt::lua_bridge::Record907380Destroy)
