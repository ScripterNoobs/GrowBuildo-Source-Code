// Batch gt-0270 (work/batches.json index 269): gt-app functions at
// 0x1403dd500..0x1403e799d.
//
// Lambdas and helpers of NativeWorldView::VerifyNameLabelTeam (typeinfo names
// at 0x140c40720...).  Most of them perform an operation on the name label
// surface (token / sheet) and report a textual command through the
// function-local static std::function<void(const std::string&)> that
// 0x1403dc2f0 invokes ("smart", "getsurf", "smooth", "enforce", "draw",
// "solid", "bsa", "bra", "bs flag", "pulse", "ipadx", "ipady", "aspect",
// "loadfile").  Floats are reported as their IEEE bit pattern via "%08x"
// (0x1403de410).
//
//  * 0x1403dd500  std::function invoker: builds the options record
//                 {u32 2, u8 1, u8 app[0xe570], string, string, std::function}
//                 (destroyed by 0x14000dda0 on unwind), calls 0x1407926c0 and
//                 sends "smart <name>".
//  * 0x1403dda00  invoker: {surface*, loaded} lookup via 0x1405d58c0,
//                 "getsurf <name> <digit>".
//  * 0x1403dde50  invoker: 0x1405d4b90(token, flag), "smooth <sheet> <digit>".
//  * 0x1403de310  invoker of [vec](const std::string& s){ vec->push_back(s); }.
//  * 0x1403de410  std::string from snprintf("%08x", bits(float)).
//  * 0x1403de5e0  scale computation, "enforce b|n 0 <a> <b> <scale>".
//  * 0x1403df140 / 0x1403dff70  "draw" / "solid" via 0x1405cae20 / 0x1405cbd50.
//  * 0x1403e0da0 / 0x1403e1e90  "bsa" / "bra" via 0x1405e01a0.
//  * 0x1403e2f90  "bs flag" via 0x1405d4650.
//  * 0x1403e3e40  "pulse" (sin of the phase), 0x1403e4520 "ipadx",
//    0x1403e4960 "ipady", 0x1403e4da0 "aspect", 0x1403e6b20 "loadfile".
//  * 0x1403e5260  assigns the static command std::function (move + swap).
//  * 0x1403e5360  fills a table of 23 std::function objects.
//  * 0x1403e5e40  clears the command function, logs
//                 "Native name label team: FAIL %s".
//  * 0x1403e5f80  captures the commands produced by 0x1401d1fe0 into a
//                 std::vector<std::string>.
//  * 0x1403e6160  packet callback (kind 0x72): records a 64-byte entry in the
//                 vector at (*0x140d04ae0)+0x50 and logs "LIVE rx pulse114 ...".
//  * 0x1403e7280  std::vector<unsigned char>::_M_range_insert(pos, first, last).
//  * small std::function invokers and _M_manager instances.
//
// Translated from the objdump listing (out/cache/text.dis); Hex-Rays used as a
// hint only.
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <new>

// std::__throw_length_error is not mapped to a runtime symbol; bind the inline
// libstdc++ string code to the original instance (0x140b99a30).
namespace std {
[[noreturn]] void __throw_length_error(const char*) __asm__("sub_140b99a30");
}

#include <string>
#include <utility>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime / CRT
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // ~logic_error
void sub_140abd6b0(void* e, const std::string* what);             // std::runtime_error(const string&)
void sub_140abd840(void* e);                                      // ~runtime_error
int sub_140af2500(void* guard);                                   // __cxa_guard_acquire
void sub_140af2630(void* guard);                                  // __cxa_guard_release
int sub_140001460(void (*fn)());                                  // atexit
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
int sub_1409d5840(char* buf, std::size_t n, const char* fmt, ...);  // snprintf

// original code
void* sub_140008d50();                                            // GetApp
void sub_14030a6a0(void* out_str);
void* sub_1407926c0(void* result, const void* a, void* opts);
void sub_14000dda0(void* opts);
void sub_140ad2440(void* dst, const void* src);                   // string::_M_assign
char* sub_140ad2550(void* self, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
double sin(double);                                               // CRT import (thunk 0x1409e1568)
void sub_1403dc2f0(const std::string* s);
void* sub_1403dc8b0(void* token);
void* sub_1403dc990();
void* sub_1405d58c0(void* a, const std::string* name, std::uint32_t flag);
void sub_1405d4b90(void* token, std::uint32_t flag);
void sub_14008a470(void* vec, const std::string* s);              // vector<string>::_M_realloc_append
void* sub_14062d9c0(void* p);
void* sub_14062d8d0(void* a, void* p);
void* sub_1403de410(void* out_str, float v);
float sub_1403de5e0(float a, float b, std::uint32_t flag);
void sub_1405cae20(void* r, float x, float y, const std::string* name, float z, std::uint32_t color,
                   void* a7, void* a8);
void sub_1405cbd50(void* r, float x, float y, const std::string* name, float z, std::uint32_t color,
                   void* a7, void* a8);
void sub_1403df140(float x, float y, const std::string* name, float z, std::uint32_t color);
void sub_1403dff70(float x, float y, const std::string* name, float z, std::uint32_t color);
void sub_140001520(void* out_str, int v);                         // std::to_string(int)
void sub_140075c40(void* out_str, const char* s, void* alloc);    // std::string(const char*, const allocator&)
void sub_1405e01a0(void* surf, float x, float y, std::int32_t fx, std::int32_t fy, const float* v10,
                   std::int32_t al, std::uint32_t color, float r, const float* v24, std::int32_t a11,
                   std::int32_t a12, void* a13, void* a14);
void sub_1403e0da0(void* token, const void* args);
void sub_1403e1e90(void* token, const void* args);
void sub_1405d4650(void* surf, float x, float y, const float* s, std::int32_t al, std::uint32_t color,
                   float r, const float* xy, void* a9);
void sub_1403e2f90(void* token, float x, float y, float s1, float s2, std::int32_t al,
                   std::uint32_t color, float r);
void sub_1403db4e0();                                             // atexit dtor of the static std::function
int sub_140305160(const char* fmt, ...);                          // printf-style log
void sub_1403e5260(void* fn);
void sub_1401d1fe0(void* a, void* b, float s, std::int32_t c, void* d, std::int32_t e);
void sub_1400776c0(void* vec);                                    // ~vector<string>
void sub_1404158e0(void* a, void* b, void* c, void* fn);
void sub_1400883a0(void* str, const char* p, std::uint64_t n);    // string::_M_construct(p, p + n)
bool sub_1405d57c0(void* surf, const std::string* file, std::uint32_t cell);
void sub_140085a30(void* out, const char* l, const std::string* r);  // operator+(const char*, const string&)
void sub_1403e6b20(void* token, const std::string* file, std::uint32_t cell);
}

namespace gt::avatar {

namespace {

using Manager = std::uint64_t (*)(void* dst, void* src, int op);

// libstdc++ std::function layout.
struct FnHolder {
    void* storage[2];  // +0x00
    Manager mgr;       // +0x10
    void* inv;         // +0x18
};
static_assert(sizeof(FnHolder) == 0x20);

// Raw std::string storage (sret targets of original helpers).
struct alignas(8) RawStr {
    unsigned char b[32];
    std::string& s() { return *reinterpret_cast<std::string*>(b); }
};

inline void Send(const std::string& cmd) { sub_1403dc2f0(&cmd); }

inline std::string CStr(const char* p);

// std::string(snprintf("%08x", v)) as inlined in the original.
inline std::string HexStr(std::uint32_t v) {
    char buf[16];
    sub_1409d5840(buf, 16, GB_GP(const char, 0x140c40583), v);
    return CStr(buf);
}

inline std::string DigitStr(std::uint8_t v) {
    std::string s;
    s.reserve(1);
    s.push_back(static_cast<char>(v + 0x30));
    return s;
}

inline const char* SheetName(void* token) {
    return (token == sub_1403dc990()) ? GB_GP(const char, 0x140c40511)   // "wrench"
                                      : GB_GP(const char, 0x140c40518);  // "sheet"
}

[[noreturn]] void ThrowTokenNull() {
    void* e = sub_140af2120(0x10);
    {
        struct FreeOnThrow {
            void* e;
            ~FreeOnThrow() {
                if (e) sub_140af2410(e);
            }
        } guard{e};
        sub_140aa5ba0(e, GB_GP(const char, 0x140c404f0));  // "name label surface token is null"
        guard.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// Options record passed to 0x1407926c0 (destroyed by 0x14000dda0).
struct Opts {
    std::uint64_t head;  // +0x00 u32 2, u8 1, u8 +5, u8 +6, u8 0
    RawStr s1;           // +0x08
    RawStr s2;           // +0x28
    FnHolder fn;         // +0x48
};
static_assert(offsetof(Opts, s1) == 0x8);
static_assert(offsetof(Opts, s2) == 0x28);
static_assert(offsetof(Opts, fn) == 0x48);

}  // namespace

// ---------------------------------------------------------------------------
// 0x1403dd500: invoker (sret, any_data, const std::string& name).
void* SmartInvoke_1403dd500(void* result, void* /*functor*/, const std::string* name) {
    alignas(16) Opts o;
    o.head = 0x100000002ull;
    new (&o.s1.s()) std::string();
    new (&o.s2.s()) std::string();
    o.fn.storage[0] = nullptr;
    o.fn.storage[1] = nullptr;
    o.fn.mgr = nullptr;
    o.fn.inv = nullptr;
    struct OptsGuard {
        void* p;
        ~OptsGuard() {
            if (p != nullptr) sub_14000dda0(p);
        }
    } og{&o};

    {
        RawStr tmp;
        sub_14030a6a0(tmp.b);
        o.s1.s() = std::move(tmp.s());
        tmp.s().~basic_string();
    }
    {
        char* app = static_cast<char*>(sub_140008d50());
        sub_140ad2440(&o.s2.s(), app + 0x10ec0);
    }
    std::uint8_t b = static_cast<std::uint8_t*>(sub_140008d50())[0xe570];
    FnHolder old;
    old.storage[0] = o.fn.storage[0];
    old.storage[1] = o.fn.storage[1];
    o.fn.storage[0] = nullptr;
    o.fn.storage[1] = nullptr;
    reinterpret_cast<std::uint8_t*>(&o.head)[6] = b;
    old.mgr = o.fn.mgr;
    old.inv = o.fn.inv;
    o.fn.mgr = GB_G(Manager, 0x140c41270);  // 0x1403db980
    o.fn.inv = GB_GP(char, 0x1403dd4f0);
    if (old.mgr != nullptr) old.mgr(&old, &old, 3);

    sub_1407926c0(result, name, &o);

    Send("smart " + *name);

    og.p = nullptr;
    if (o.fn.mgr != nullptr) o.fn.mgr(&o.fn, &o.fn, 3);
    o.s2.s().~basic_string();
    o.s1.s().~basic_string();
    return result;
}

// 0x1403dda00: invoker returning {surface*, loaded}.
void* GetSurfInvoke_1403dda00(void* result, void* /*functor*/, const std::string* name,
                              const std::uint8_t* flag) {
    std::uint8_t f = *flag;
    std::uint8_t* r = static_cast<std::uint8_t*>(result);
    *reinterpret_cast<std::uint64_t*>(r + 8) = 0;
    char* app = static_cast<char*>(sub_140008d50());
    std::uint8_t* s = static_cast<std::uint8_t*>(sub_1405d58c0(app + 0x810, name, f));
    *reinterpret_cast<void**>(r) = s;
    bool ok = false;
    if (s != nullptr) {
        ok = true;
        if (*reinterpret_cast<std::int32_t*>(s + 0x18) == 2000000000)
            ok = *reinterpret_cast<std::uint64_t*>(s + 0x50) != 0;
    }
    r[8] = ok;
    std::string d = DigitStr(f);
    Send("getsurf " + *name + " " + std::move(d));
    return result;
}

// 0x1403dde50: invoker (any_data, token*&&, uchar&&).
void SmoothInvoke_1403dde50(void* /*functor*/, void* const* token_ref, const std::uint8_t* flag) {
    void* token = *token_ref;
    std::uint8_t f = *flag;
    if (token == nullptr) ThrowTokenNull();
    sub_1405d4b90(token, f);
    std::string d = DigitStr(f);
    const char* name = SheetName(token);
    Send(std::string("smooth ") + name + " " + std::move(d));
}

// 0x1403de310: [vec](const std::string& s) { vec->push_back(s); }
void PushBackInvoke_1403de310(void* const* functor, const std::string* src) {
    char* vec = static_cast<char*>(functor[0]);
    char* fin = *reinterpret_cast<char**>(vec + 8);
    if (fin == *reinterpret_cast<char**>(vec + 0x10)) {
        sub_14008a470(vec, src);
        return;
    }
    // inline std::string copy construction at *fin
    char** p = reinterpret_cast<char**>(fin);
    std::uint64_t len = *reinterpret_cast<const std::uint64_t*>(reinterpret_cast<const char*>(src) + 8);
    char* dst = fin + 0x10;
    *p = dst;
    const char* s = *reinterpret_cast<const char* const*>(src);
    std::uint64_t cap = len;
    if (len > 0xf) {
        dst = sub_140ad2550(fin, &cap, 0);
        *p = dst;
        *reinterpret_cast<std::uint64_t*>(fin + 0x10) = cap;
        if (cap == 0) {
            *dst = *s;
        } else if (cap + 1 != 0) {
            std::memcpy(dst, s, cap + 1);
        }
    } else if (len != 0) {
        std::memcpy(dst, s, len + 1);
    } else {
        *dst = *s;
    }
    *reinterpret_cast<std::uint64_t*>(fin + 8) = cap;
    *reinterpret_cast<char**>(vec + 8) += 0x20;
}

// 0x1403de410: std::string from the "%08x" image of a float.
void* FloatHex_1403de410(void* out, float v) {
    char buf[16];
    std::uint32_t bits;
    std::memcpy(&bits, &v, 4);
    sub_1409d5840(buf, 16, GB_GP(const char, 0x140c40583), bits);
    char* o = static_cast<char*>(out);
    char* dst = o + 0x10;
    *reinterpret_cast<char**>(o) = dst;
    std::size_t n = std::strlen(buf);
    if (n == 1) {
        dst[0] = buf[0];
    } else if (n != 0) {
        std::memcpy(dst, buf, n);
    }
    dst[n] = 0;
    *reinterpret_cast<std::uint64_t*>(o + 8) = n;
    return out;
}

namespace {
inline std::string FHex(float v) {
    RawStr r;
    sub_1403de410(r.b, v);
    return std::move(r.s());  // r.s() left empty (SSO), never destroyed: no heap
}
}  // namespace

// 0x1403de5e0
float Enforce_1403de5e0(float a, float b, std::uint8_t flag) {
    float v;
    if (flag != 0) {
        char* app = static_cast<char*>(sub_140008d50());
        std::uint8_t* t = static_cast<std::uint8_t*>(sub_14062d9c0(app + 0x2c0));
        v = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
        float h = static_cast<float>(*reinterpret_cast<std::int16_t*>(t + 0x12));
        v = v / b;
        v = v / h;
    } else {
        v = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
        char* app = static_cast<char*>(sub_140008d50());
        std::uint8_t* t = static_cast<std::uint8_t*>(sub_14062d8d0(nullptr, app + 0x2c0));
        float h = static_cast<float>(*reinterpret_cast<std::int16_t*>(t + 0x12));
        h = h * a;
        v = v / h;
        if (b > v)
            v = v / b;
        else
            v = a;
    }
    std::string r1 = FHex(v);
    std::string r2 = FHex(b);
    std::string r3 = FHex(a);
    const char* fl = (flag != 0) ? GB_GP(const char, 0x140c40588) : GB_GP(const char, 0x140c4058a);
    Send(std::string("enforce ") + fl + " 0 " + std::move(r3) + " " + std::move(r2) + " " +
         std::move(r1));
    return v;
}

// 0x1403df120: invoker (any_data, float&&, float&&, uchar&&).
float EnforceInvoke_1403df120(void* /*functor*/, const float* a, const float* b, const std::uint8_t* f) {
    return sub_1403de5e0(*a, *b, *f);
}

namespace {

using DrawFn = void (*)(void*, float, float, const std::string*, float, std::uint32_t, void*, void*);

inline void DrawCommon(DrawFn fn, const char* verb, std::size_t verb_len, float x, float y,
                       const std::string* name, float z, std::uint32_t color) {
    char* app = static_cast<char*>(sub_140008d50());
    void* r = sub_14062d9c0(app + 0x2c0);
    fn(r, x, y, name, z, color, nullptr, nullptr);
    std::string c = HexStr(color);
    std::string fz = FHex(z);
    std::string fy = FHex(y);
    std::string fx = FHex(x);
    fx.insert(0, verb, verb_len);
    Send(std::move(fx) + " " + std::move(fy) + " " + std::move(fz) + " " + std::move(c) + " " + *name);
}

}  // namespace

// 0x1403df140
void Draw_1403df140(float x, float y, const std::string* name, float z, std::uint32_t color) {
    DrawCommon(&sub_1405cae20, GB_GP(const char, 0x140c40590), 5, x, y, name, z, color);  // "draw "
}

// 0x1403dff40: invoker (any_data, float&&, float&&, const string&, float&&, uint&&).
void DrawInvoke_1403dff40(void* /*functor*/, const float* x, const float* y, const std::string* name,
                          const float* z, const std::uint32_t* color) {
    sub_1403df140(*x, *y, name, *z, *color);
}

// 0x1403dff70
void Solid_1403dff70(float x, float y, const std::string* name, float z, std::uint32_t color) {
    DrawCommon(&sub_1405cbd50, GB_GP(const char, 0x140c40596), 6, x, y, name, z, color);  // "solid "
}

// 0x1403e0d70
void SolidInvoke_1403e0d70(void* /*functor*/, const float* x, const float* y, const std::string* name,
                           const float* z, const std::uint32_t* color) {
    sub_1403dff70(*x, *y, name, *z, *color);
}

namespace {

// Argument record of the "bsa"/"bra" lambdas.
struct BlitArgs {
    float x;              // +0x00
    float y;              // +0x04
    std::int32_t fx;      // +0x08
    std::int32_t fy;      // +0x0c
    float s[2];           // +0x10
    std::int32_t al;      // +0x18
    std::uint32_t color;  // +0x1c
    float r;              // +0x20
    float e[2];           // +0x24
};
static_assert(offsetof(BlitArgs, fy) == 0xc);
static_assert(offsetof(BlitArgs, s) == 0x10);
static_assert(offsetof(BlitArgs, al) == 0x18);
static_assert(offsetof(BlitArgs, color) == 0x1c);
static_assert(offsetof(BlitArgs, r) == 0x20);
static_assert(offsetof(BlitArgs, e) == 0x24);

// std::string(const char*) via the original out-of-line constructor.
inline std::string CStr(const char* p) {
    RawStr r;
    char alloc;
    sub_140075c40(r.b, p, &alloc);
    return std::move(r.s());
}

inline std::string ToStr(int v) {
    RawStr r;
    sub_140001520(r.b, v);
    return std::move(r.s());
}

inline void BlitReport(void* token, const BlitArgs* p, const char* verb) {
    std::string r = FHex(p->r);
    std::string c = HexStr(p->color);
    std::string al = ToStr(p->al);
    std::string s2 = FHex(p->s[1]);
    std::string s1 = FHex(p->s[0]);
    std::string fy = ToStr(p->fy);
    std::string fx = ToStr(p->fx);
    std::string y = FHex(p->y);
    std::string x = FHex(p->x);
    void* t = sub_1403dc8b0(token);
    const char* name = SheetName(t);
    Send(CStr(verb) + name + " x=" + std::move(x) + " y=" + std::move(y) + " fx=" + std::move(fx) +
         " fy=" + std::move(fy) + " s=" + std::move(s1) + "," + std::move(s2) + " al=" + std::move(al) +
         " c=" + std::move(c) + " r=" + std::move(r));
}

}  // namespace

// 0x1403e0da0: "bsa"
void Bsa_1403e0da0(void* token, const BlitArgs* p) {
    void* surf = sub_1403dc8b0(token);
    float e[2] = {p->e[0], p->e[1]};
    float s[2] = {p->s[0], p->s[1]};
    alignas(16) std::uint8_t scratch[16] = {};
    sub_1405e01a0(surf, p->x, p->y, p->fx, p->fy, s, p->al, p->color, p->r, e, 0, 0, nullptr, scratch);
    BlitReport(token, p, GB_GP(const char, 0x140c4059d));  // "bsa "
}

// 0x1403e1e80: invoker (any_data, token*&&, const BlitArgs&).
void BsaInvoke_1403e1e80(void* /*functor*/, void* const* token, const BlitArgs* p) {
    sub_1403e0da0(*token, p);
}

// 0x1403e1e90: "bra"
void Bra_1403e1e90(void* token, const BlitArgs* p) {
    void* surf = sub_1403dc8b0(token);
    float s[2] = {p->s[0], p->s[1]};
    float xy[2] = {p->e[0] + p->x, p->e[1] + p->y};
    alignas(16) std::uint8_t scratch[16] = {};
    sub_1405e01a0(surf, p->x, p->y, p->fx, p->fy, s, p->al, p->color, p->r, xy, 0, 0, nullptr, scratch);
    BlitReport(token, p, GB_GP(const char, 0x140c405c7));  // "bra "
}

// 0x1403e2f80
void BraInvoke_1403e2f80(void* /*functor*/, void* const* token, const BlitArgs* p) {
    sub_1403e1e90(*token, p);
}

// 0x1403e2f90: "bs flag"
void BsFlag_1403e2f90(void* token, float x, float y, float s1, float s2, std::int32_t al,
                      std::uint32_t color, float r) {
    float xy[2] = {x, y};
    float s[2] = {s1, s2};
    void* surf = sub_1403dc8b0(token);
    sub_1405d4650(surf, x, y, s, al, color, r, xy, nullptr);
    std::string rs = FHex(r);
    std::string c = HexStr(color);
    std::string als = ToStr(al);
    std::string s2s = FHex(s2);
    std::string s1s = FHex(s1);
    std::string ys = FHex(y);
    std::string xs = FHex(x);
    Send(std::string("bs flag x=") + std::move(xs) + " y=" + std::move(ys) + " s=" + std::move(s1s) + "," +
         std::move(s2s) + " al=" + std::move(als) + " c=" + std::move(c) + " r=" + std::move(rs));
}

// 0x1403e3de0: invoker (any_data, token*&&, float&&, float&&, float&&, float&&, int&&, uint&&, float&&).
void BsFlagInvoke_1403e3de0(void* /*functor*/, void* const* token, const float* x, const float* y,
                            const float* s1, const float* s2, const std::int32_t* al,
                            const std::uint32_t* color, const float* r) {
    sub_1403e2f90(*token, *x, *y, *s1, *s2, *al, *color, *r);
}

// 0x1403e3e40: "pulse <period> <sin>"
float Pulse_1403e3e40(void* /*functor*/, const std::int32_t* period) {
    std::int32_t p = *period;
    char* app = static_cast<char*>(sub_140008d50());
    std::uint32_t t = *reinterpret_cast<std::uint32_t*>(app + 0x1cc);
    std::uint32_t rem = t % static_cast<std::uint32_t>(p);
    float fp = static_cast<float>(p);
    float fr = static_cast<float>(static_cast<std::int32_t>(rem));
    double d = static_cast<double>(fr / fp) * GB_G(double, 0x140c41278);
    d = d + d;
    float v = static_cast<float>(sin(d));
    std::string f = FHex(v);
    Send("pulse " + std::to_string(p) + " " + std::move(f));
    return v;
}

// 0x1403e4520: "ipadx"
float IpadX_1403e4520(void* /*functor*/, const float* x) {
    float w = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
    float xv = *x;
    w = w * xv;
    float v = static_cast<float>(static_cast<std::int32_t>(w)) * GB_G(float, 0x140c41280);
    std::string vs = FHex(v);
    std::string xs = FHex(xv);
    Send("ipadx " + std::move(xs) + " " + std::move(vs));
    return v;
}

// 0x1403e4960: "ipady"
float IpadY_1403e4960(void* /*functor*/, const float* y) {
    float h = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    float yv = *y;
    h = h * yv;
    float v = static_cast<float>(static_cast<std::int32_t>(h)) / GB_G(float, 0x140c41284);
    std::string vs = FHex(v);
    std::string ys = FHex(yv);
    Send("ipady " + std::move(ys) + " " + std::move(vs));
    return v;
}

// 0x1403e4da0: "aspect"
float Aspect_1403e4da0(void* /*functor*/, void* const* token_ref) {
    std::uint8_t* tok = static_cast<std::uint8_t*>(*token_ref);
    if (tok == nullptr) ThrowTokenNull();
    float h = *reinterpret_cast<float*>(tok + 0x80);
    float v;
    if (h == 0.0f)
        v = 1.0f;
    else
        v = *reinterpret_cast<float*>(tok + 0x7c) / h;
    std::string vs = FHex(v);
    const char* name = SheetName(tok);
    Send(std::string("aspect ") + name + " " + std::move(vs));
    return v;
}

namespace {

constexpr std::uint64_t kCmdGuard = 0x140def180;
constexpr std::uint64_t kCmdFn = 0x140def1a0;

inline FnHolder& CmdFn() { return GB_G(FnHolder, kCmdFn); }

inline void EnsureCmdFn() {
    if (GB_G(std::uint8_t, kCmdGuard) == 0 && sub_140af2500(GB_GP(char, kCmdGuard)) != 0) {
        CmdFn().storage[0] = nullptr;
        CmdFn().storage[1] = nullptr;
        CmdFn().mgr = nullptr;
        CmdFn().inv = nullptr;
        sub_140001460(&sub_1403db4e0);
        sub_140af2630(GB_GP(char, kCmdGuard));
    }
}

}  // namespace

// 0x1403e5260: static command function = std::move(*f).
void SetCommandFn_1403e5260(FnHolder* f) {
    EnsureCmdFn();
    Manager mgr = f->mgr;
    void* inv = f->inv;
    FnHolder tmp;
    tmp.storage[0] = nullptr;
    tmp.storage[1] = nullptr;
    if (mgr != nullptr) {
        tmp.storage[0] = f->storage[0];
        tmp.storage[1] = f->storage[1];
        f->mgr = nullptr;
        f->inv = nullptr;
    }
    FnHolder& g = CmdFn();
    void* os0 = g.storage[0];
    void* os1 = g.storage[1];
    g.storage[0] = tmp.storage[0];
    g.storage[1] = tmp.storage[1];
    Manager omgr = g.mgr;
    void* oinv = g.inv;
    tmp.storage[0] = os0;
    tmp.storage[1] = os1;
    g.mgr = mgr;
    g.inv = inv;
    tmp.mgr = omgr;
    tmp.inv = oinv;
    if (omgr != nullptr) omgr(&tmp, &tmp, 3);
}

// 0x1403e5360: table of 23 std::function objects.
void* FillFunctionTable_1403e5360(FnHolder* t) {
    static constexpr std::uint64_t kInv[23] = {
        0x1403e3e40, 0x1403e4520, 0x1403e4960, 0x1403dd3f0, 0x1403db960, 0x1403db970,
        0x1403df120, 0x1403dff40, 0x1403e0d70, 0x1403dd430, 0x1403dc400, 0x1403dd500,
        0x1403dda00, 0x1403dd270, 0x1403e7260, 0x1403dd250, 0x1403dde50, 0x1403e4da0,
        0x1403dc910, 0x1403e1e80, 0x1403e2f80, 0x1403e3de0, 0x1403dc7b0,
    };
    for (int i = 0; i < 23; ++i) {
        t[i].storage[0] = nullptr;
        t[i].storage[1] = nullptr;
        t[i].mgr = GB_GP(Manager, 0x140c41290)[i];
        t[i].inv = GB_GP(char, kInv[i]);
    }
    return t;
}

// 0x1403e5e40: clear the command function and log the failure.
int ClearAndFail_1403e5e40(const char* msg) {
    FnHolder f;
    f.storage[0] = nullptr;
    f.storage[1] = nullptr;
    f.mgr = nullptr;
    f.inv = nullptr;
    EnsureCmdFn();
    Manager mgr = f.mgr;
    void* inv = f.inv;
    FnHolder tmp;
    tmp.storage[0] = nullptr;
    tmp.storage[1] = nullptr;
    if (mgr != nullptr) {
        tmp.storage[0] = f.storage[0];
        tmp.storage[1] = f.storage[1];
        f.mgr = nullptr;
        f.inv = nullptr;
    }
    FnHolder& g = CmdFn();
    void* os0 = g.storage[0];
    void* os1 = g.storage[1];
    g.storage[0] = tmp.storage[0];
    g.storage[1] = tmp.storage[1];
    Manager omgr = g.mgr;
    void* oinv = g.inv;
    tmp.storage[0] = os0;
    tmp.storage[1] = os1;
    g.mgr = mgr;
    g.inv = inv;
    tmp.mgr = omgr;
    tmp.inv = oinv;
    if (omgr != nullptr) {
        omgr(&tmp, &tmp, 3);
        if (f.mgr != nullptr) f.mgr(&f, &f, 3);
    }
    return sub_140305160(GB_GP(const char, 0x140c40648), msg);  // "Native name label team: FAIL %s"
}

// 0x1403e5f80: capture the commands emitted by 0x1401d1fe0.
void* CaptureCommands_1403e5f80(void* result, void* const* ctx) {
    void** v = static_cast<void**>(result);
    v[2] = nullptr;
    v[0] = nullptr;
    v[1] = nullptr;
    struct VecGuard {
        void* p;
        ~VecGuard() {
            if (p != nullptr) sub_1400776c0(p);
        }
    } vg{result};
    {
        FnHolder fn;
        fn.storage[0] = result;
        fn.storage[1] = nullptr;
        fn.mgr = GB_G(Manager, 0x140c41348);  // 0x1403db9e0
        fn.inv = GB_GP(char, 0x1403de310);
        sub_1403e5260(&fn);
        if (fn.mgr != nullptr) fn.mgr(&fn, &fn, 3);
    }
    try {
        sub_1401d1fe0(ctx[1], ctx[0], 1.0f, 0, nullptr, 0);
    } catch (...) {
        FnHolder e;
        e.storage[0] = nullptr;
        e.storage[1] = nullptr;
        e.mgr = nullptr;
        e.inv = nullptr;
        sub_1403e5260(&e);
        if (e.mgr != nullptr) e.mgr(&e, &e, 3);
        throw;
    }
    {
        FnHolder e;
        e.storage[0] = nullptr;
        e.storage[1] = nullptr;
        e.mgr = nullptr;
        e.inv = nullptr;
        sub_1403e5260(&e);
        if (e.mgr != nullptr) e.mgr(&e, &e, 3);
    }
    vg.p = nullptr;
    return result;
}

// 0x1403e60d0
void CallWithCallback_1403e60d0(void* a, void* b, void* c) {
    struct FnGuard {
        FnHolder fn;
        ~FnGuard() {
            if (fn.mgr != nullptr) fn.mgr(&fn, &fn, 3);
        }
    } g;
    g.fn.storage[0] = nullptr;
    g.fn.storage[1] = nullptr;
    g.fn.mgr = GB_G(Manager, 0x140c41350);  // 0x1403db9b0
    g.fn.inv = GB_GP(char, 0x1403dba20);
    sub_1404158e0(b, a, c, &g.fn);
}

namespace {

// 64-byte record of the vector at (*0x140d04ae0)+0x50.
struct PulseRec {
    std::uint32_t t;       // +0x00
    std::uint32_t kind;    // +0x04
    float v[4];            // +0x08
    std::uint8_t found;    // +0x18
    std::uint8_t pad_19[3];
    std::uint32_t x1c;     // +0x1c
    RawStr s;              // +0x20
};
static_assert(offsetof(PulseRec, found) == 0x18);
static_assert(offsetof(PulseRec, x1c) == 0x1c);
static_assert(offsetof(PulseRec, s) == 0x20);
static_assert(sizeof(PulseRec) == 0x40);

// Header copy + std::string move construction (as the original relocates).
inline void MoveRec(PulseRec* d, PulseRec* s, std::string& src) {
    d->t = s->t;
    d->kind = s->kind;
    std::memcpy(d->v, s->v, 16);
    d->found = s->found;
    d->x1c = s->x1c;
    new (&d->s.s()) std::string(std::move(src));
}

}  // namespace

// 0x1403e6160: packet callback.
void LivePulse_1403e6160(void* const* self, std::int32_t kind, float a, float b, float c, float d) {
    if (kind != 0x72) return;
    char* app = static_cast<char*>(self[0]);
    std::uint32_t t = *reinterpret_cast<std::uint32_t*>(app + 0x1cc);
    PulseRec rec;
    std::int32_t col;
    bool search = true;
    if (1.0f > d) {
        col = 0xff00;
    } else if (2.0f > d) {
        col = 0xffff00;
    } else if (3.0f > d) {
        col = 0xff0000;
    } else if (d >= 3.0f) {
        col = 0;
        search = false;
    } else {
        col = 0;  // unordered (NaN)
    }
    rec.t = t;
    rec.kind = 0x72;
    rec.v[0] = a;
    rec.v[1] = b;
    rec.v[2] = c;
    rec.v[3] = d;
    std::uint8_t found = 1;
    if (search) {
        found = 0;
        for (char* p = app + 0x4130; p != app + 0xb130; p += 0x38) {
            if (*reinterpret_cast<std::int32_t*>(p) == 0x72 &&
                *reinterpret_cast<std::int32_t*>(p + 0x2c) == col) {
                found = 1;
                break;
            }
        }
    }
    rec.found = found;
    std::string s;
    char* q = *reinterpret_cast<char**>(app + 0x3b60);
    if (q != nullptr) {
        rec.x1c = *reinterpret_cast<std::uint32_t*>(q + 0xcd0);
        sub_1400883a0(&s, *reinterpret_cast<const char**>(q + 0xce0),
                      *reinterpret_cast<std::uint64_t*>(q + 0xce8));
    } else {
        rec.x1c = 0;
    }

    char* g = GB_G(char*, 0x140d04ae0);
    PulseRec* fin = *reinterpret_cast<PulseRec**>(g + 0x58);
    if (fin != *reinterpret_cast<PulseRec**>(g + 0x60)) {
        MoveRec(fin, &rec, s);
        *reinterpret_cast<PulseRec**>(g + 0x58) = fin + 1;
    } else {
        PulseRec* old = *reinterpret_cast<PulseRec**>(g + 0x50);
        PulseRec* old_cap = *reinterpret_cast<PulseRec**>(g + 0x60);
        std::uint64_t n = static_cast<std::uint64_t>(fin - old);
        if (n == 0x1ffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140c40668));
        std::uint64_t len = n + (n != 0 ? n : 1);
        if (len > 0x1ffffffffffffffull) len = 0x1ffffffffffffffull;
        std::uint64_t bytes = len << 6;
        PulseRec* nb = static_cast<PulseRec*>(sub_140af2030(bytes));
        MoveRec(nb + n, &rec, s);
        PulseRec* dst = nb;
        for (PulseRec* it = old; it != fin; ++it, ++dst)
            MoveRec(dst, it, it->s.s());  // relocation: source strings are not destroyed
        PulseRec* new_fin = dst + 1;
        if (old != nullptr) {
            sub_140af1ff0(old, static_cast<std::uint64_t>(reinterpret_cast<char*>(old_cap) -
                                                          reinterpret_cast<char*>(old)));
            g = GB_G(char*, 0x140d04ae0);
        }
        *reinterpret_cast<PulseRec**>(g + 0x50) = nb;
        *reinterpret_cast<PulseRec**>(g + 0x58) = new_fin;
        *reinterpret_cast<char**>(g + 0x60) = reinterpret_cast<char*>(nb) + bytes;
    }
    sub_140305160(GB_GP(const char, 0x140c40688), static_cast<double>(a), static_cast<double>(b),
                  static_cast<double>(c), static_cast<double>(d));
    fflush(__acrt_iob_func(1));
}

// 0x1403e6b20: "loadfile <sheet> <file> <cell>"
void LoadFile_1403e6b20(void* token, const std::string* file, std::uint8_t cell) {
    void* surf = sub_1403dc8b0(token);
    bool ok;
    {
        std::string copy;
        sub_1400883a0(&copy, file->data(), file->size());
        ok = sub_1405d57c0(surf, &copy, cell);
    }
    if (!ok) {
        void* e = sub_140af2120(0x10);
        struct FreeOnThrow {
            void* e;
            ~FreeOnThrow() {
                if (e) sub_140af2410(e);
            }
        } guard{e};
        RawStr msg;
        sub_140085a30(msg.b, GB_GP(const char, 0x140c406c8), file);  // "name label surface file unavailable: "
        {
            struct StrGuard {
                std::string* s;
                ~StrGuard() { s->~basic_string(); }
            } sg{&msg.s()};
            sub_140abd6b0(e, &msg.s());
        }
        guard.e = nullptr;
        sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
    }
    std::string cs = ToStr(cell);
    void* t = sub_1403dc8b0(token);
    const char* name = SheetName(t);
    Send(std::string("loadfile ") + name + " " + *file + " " + std::move(cs));
}

// 0x1403e7260: invoker (any_data, token*&&, const string&, uchar&&).
void LoadFileInvoke_1403e7260(void* /*functor*/, void* const* token, const std::string* file,
                              const std::uint8_t* cell) {
    sub_1403e6b20(*token, file, *cell);
}

// 0x1403e7280: std::vector<unsigned char>::_M_range_insert(pos, first, last).
void VectorU8RangeInsert_1403e7280(std::uint8_t** v, std::uint8_t* pos, const std::uint8_t* first,
                                   const std::uint8_t* last) {
    std::uint8_t* finish = v[1];
    std::uint8_t* cap = v[2];
    std::uint64_t n = static_cast<std::uint64_t>(last - first);
    if (static_cast<std::uint64_t>(cap - finish) < n) {
        std::uint8_t* start = v[0];
        std::uint64_t size = static_cast<std::uint64_t>(finish - start);
        if (0x7fffffffffffffffull - size < n) sub_140b99a30(GB_GP(const char, 0x140c406ee));
        std::uint64_t len = size + (n >= size ? n : size);
        if (len > 0x7fffffffffffffffull) len = 0x7fffffffffffffffull;
        std::uint8_t* nb = static_cast<std::uint8_t*>(sub_140af2030(len));
        std::uint8_t* dst = nb;
        if (pos != start) {
            std::uint64_t k = static_cast<std::uint64_t>(pos - start);
            for (std::uint64_t i = 0; i < k; ++i) nb[i] = start[i];
            dst = nb + k;
        }
        std::uint8_t* r = static_cast<std::uint8_t*>(std::memcpy(dst, first, n));
        std::uint8_t* nf = r + n;
        if (pos != finish) {
            std::uint64_t k = static_cast<std::uint64_t>(finish - pos);
            std::memcpy(nf, pos, k);
            nf += k;
        }
        if (start != nullptr) sub_140af1ff0(start, static_cast<std::uint64_t>(cap - start));
        v[0] = nb;
        v[1] = nf;
        v[2] = nb + len;
        return;
    }
    std::uint64_t after = static_cast<std::uint64_t>(finish - pos);
    if (n >= after) {
        const std::uint8_t* mid = first + after;
        std::int64_t tail = last - mid;
        std::uint8_t* f = finish;
        if (tail > 0) {
            std::memcpy(finish, mid, static_cast<std::uint64_t>(tail));
            f = v[1];
        }
        std::uint8_t* nf = f + (n - after);
        v[1] = nf;
        std::uint8_t* cur = nf;
        if (pos != finish) {
            for (std::uint64_t i = 0; i < after; ++i) nf[i] = pos[i];
            cur = v[1];
        }
        v[1] = cur + after;
        if (static_cast<std::int64_t>(after) > 1)
            std::memmove(pos, first, after);
        else if (after == 1)
            *pos = *first;
        return;
    }
    std::uint8_t* src = finish - n;
    for (std::uint64_t i = 0; i < n; ++i) finish[i] = src[i];
    v[1] += n;
    std::int64_t cnt = src - pos;
    std::uint8_t* d = finish - cnt;
    if (cnt > 1)
        std::memmove(d, pos, static_cast<std::uint64_t>(cnt));
    else if (cnt == 1)
        *d = *pos;
    if (static_cast<std::int64_t>(n) > 1)
        std::memmove(pos, first, n);
    else if (n == 1)
        *pos = *first;
}

// --- std::function _M_manager instances --------------------------------------
namespace {
inline std::uint64_t ManageEmpty(void** dest, void* src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}
inline std::uint64_t ManagePtr(void** dest, void** src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}
}  // namespace

std::uint64_t Manager_1403e7800(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c43688)); }
std::uint64_t Manager_1403e7830(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c43698)); }
std::uint64_t Manager_1403e7870(void** d, void** s, int op) { return ManagePtr(d, s, op, GB_GP(char, 0x140c43760)); }
std::uint64_t Manager_1403e78b0(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c436a8)); }
std::uint64_t Manager_1403e78f0(void** d, void** s, int op) { return ManagePtr(d, s, op, GB_GP(char, 0x140c43750)); }
std::uint64_t Manager_1403e7930(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c43740)); }
std::uint64_t Manager_1403e7970(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c43730)); }

// 0x1403e7860: invoker storing the captured value through the argument.
std::uint64_t StoreInvoke_1403e7860(void* const* functor, void** const* arg) {
    **arg = *functor;
    return 0;
}

// 0x1403e78e0: invoker returning *captured.
std::uint64_t LoadInvoke_1403e78e0(std::uint64_t* const* functor) { return **functor; }

// 0x1403e7960
std::int32_t ReturnThree_1403e7960() { return 3; }

}  // namespace gt::avatar

GB_HOOK(0x1403dd500, gt::avatar::SmartInvoke_1403dd500)
GB_HOOK(0x1403dda00, gt::avatar::GetSurfInvoke_1403dda00)
GB_HOOK(0x1403dde50, gt::avatar::SmoothInvoke_1403dde50)
GB_HOOK(0x1403de310, gt::avatar::PushBackInvoke_1403de310)
GB_HOOK(0x1403de410, gt::avatar::FloatHex_1403de410)
GB_HOOK(0x1403de5e0, gt::avatar::Enforce_1403de5e0)
GB_HOOK(0x1403df120, gt::avatar::EnforceInvoke_1403df120)
GB_HOOK(0x1403df140, gt::avatar::Draw_1403df140)
GB_HOOK(0x1403dff40, gt::avatar::DrawInvoke_1403dff40)
GB_HOOK(0x1403dff70, gt::avatar::Solid_1403dff70)
GB_HOOK(0x1403e0d70, gt::avatar::SolidInvoke_1403e0d70)
GB_HOOK(0x1403e0da0, gt::avatar::Bsa_1403e0da0)
GB_HOOK(0x1403e1e80, gt::avatar::BsaInvoke_1403e1e80)
GB_HOOK(0x1403e1e90, gt::avatar::Bra_1403e1e90)
GB_HOOK(0x1403e2f80, gt::avatar::BraInvoke_1403e2f80)
GB_HOOK(0x1403e2f90, gt::avatar::BsFlag_1403e2f90)
GB_HOOK(0x1403e3de0, gt::avatar::BsFlagInvoke_1403e3de0)
GB_HOOK(0x1403e3e40, gt::avatar::Pulse_1403e3e40)
GB_HOOK(0x1403e4520, gt::avatar::IpadX_1403e4520)
GB_HOOK(0x1403e4960, gt::avatar::IpadY_1403e4960)
GB_HOOK(0x1403e4da0, gt::avatar::Aspect_1403e4da0)
GB_HOOK(0x1403e5260, gt::avatar::SetCommandFn_1403e5260)
GB_HOOK(0x1403e5360, gt::avatar::FillFunctionTable_1403e5360)
GB_HOOK(0x1403e5e40, gt::avatar::ClearAndFail_1403e5e40)
GB_HOOK(0x1403e5f80, gt::avatar::CaptureCommands_1403e5f80)
GB_HOOK(0x1403e60d0, gt::avatar::CallWithCallback_1403e60d0)
GB_HOOK(0x1403e6160, gt::avatar::LivePulse_1403e6160)
GB_HOOK(0x1403e6b20, gt::avatar::LoadFile_1403e6b20)
GB_HOOK(0x1403e7260, gt::avatar::LoadFileInvoke_1403e7260)
GB_HOOK(0x1403e7280, gt::avatar::VectorU8RangeInsert_1403e7280)
GB_HOOK(0x1403e7800, gt::avatar::Manager_1403e7800)
GB_HOOK(0x1403e7830, gt::avatar::Manager_1403e7830)
GB_HOOK(0x1403e7860, gt::avatar::StoreInvoke_1403e7860)
GB_HOOK(0x1403e7870, gt::avatar::Manager_1403e7870)
GB_HOOK(0x1403e78b0, gt::avatar::Manager_1403e78b0)
GB_HOOK(0x1403e78e0, gt::avatar::LoadInvoke_1403e78e0)
GB_HOOK(0x1403e78f0, gt::avatar::Manager_1403e78f0)
GB_HOOK(0x1403e7930, gt::avatar::Manager_1403e7930)
GB_HOOK(0x1403e7960, gt::avatar::ReturnThree_1403e7960)
GB_HOOK(0x1403e7970, gt::avatar::Manager_1403e7970)
