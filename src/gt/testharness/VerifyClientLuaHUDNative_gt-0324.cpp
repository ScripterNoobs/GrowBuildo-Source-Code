// Batch gt-0324 (index 323): gt-app functions at 0x1404e3e00..0x1404ec6a3.
// Translated from rebuild-asm/text/chunks/1404e3e00.asm and the ida-full
// Hex-Rays output.
//
// Most functions here are helpers of gt::VerifyClientLuaHUDNative() (the
// client Lua HUD self-test, RTTI names of its lambdas are at 0x140c6df80..
// 0x140c6dfc0): expectation checks that bump the check counter at
// 0x140defd24 (0x140defd20 for the second variant) and throw
// std::runtime_error(msg) on failure, a GL pixel probe, HUD queue-record
// probes for the key "test.native_texture", std::function / boost::function
// helpers of its lambdas, plus a few HUD/dialog entity lookups.
//
// Exceptions are thrown through the original runtime (__cxa_allocate_exception
// / std::runtime_error ctor / __cxa_throw); the landing pads that free the
// exception object or dispose std::string temporaries are reproduced with
// RAII guards.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_323_types.hpp"

using gt::b323::FunctionBuffer;
using gt::b323::HudQueueRecord;
using gt::b323::RawStr;
using gt::b323::RawVec8;
using gt::b323::SharedFunctor;
using gt::b323::Vec2f;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* obj);                                    // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140abd5c0(void* self, const char* what);                 // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* self);                                   // std::runtime_error::~runtime_error
void* sub_140af27e0(const void* src, const void* src_ti, const void* dst_ti,
                    std::int64_t hint);                           // __dynamic_cast
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                    std::uint64_t len2);                          // string::_M_replace
void sub_140ad2440(void* dst, const void* src);                   // string::_M_assign
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
bool sub_140a847f0(const void* a, const void* b);                 // type_info equality helper
void sub_1400057b0(void* ctrl);                                   // _Sp_counted_base::_M_release

// original code
void sub_140305160(const char* fmt, ...);                         // log printf
void sub_1405e3160();                                             // flush/draw queued GL batches
void sub_140077b60(RawStr* s, std::uint64_t len, std::uint64_t value);  // to_string body (resize + digits)
void* sub_1405e9310(void* entity, RawStr* name);                  // Entity::GetEntityByName
void* sub_1405e98f0(void* entity, RawStr* name);                  // Entity::GetComponentByName
bool sub_140679d40(void* owner, RawStr* key, HudQueueRecord* out);  // pop queued HUD record for key
void sub_1405faf30(Vec2f* out, void* entity, Vec2f* zero);        // screen position of entity
void sub_1405fa930(Vec2f* out, void* entity);                     // GetSize2D
bool sub_1404ea790(void* entity);                                 // entry of the recursion below
void sub_14049fd00(void* self);                                   // base constructor
void sub_1402c9270(void* self);                                   // destructor of the 0x1404e9790 object
void sub_1404c1210(void* self);                                   // destructor of the 0x1404e89b0 object
void sub_1400111d0(void* app);                                    // application object constructor
void sub_1405d1960(void* p);
void sub_1405d8400(void* p);
}

namespace gt::testharness {

namespace {

using GlGetIntegervFn = void(__stdcall*)(std::uint32_t pname, std::int32_t* params);
using GlReadPixelsFn = void(__stdcall*)(std::int32_t x, std::int32_t y, std::int32_t w, std::int32_t h,
                                        std::uint32_t format, std::uint32_t type, void* pixels);

struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

// Disposes a std::string (inline _M_dispose).
struct StrGuard {
    RawStr* s;
    ~StrGuard() {
        if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* e = sub_140af2120(16);
    {
        ExceptionAllocGuard g{e};
        sub_140abd5c0(e, msg);
        g.obj = nullptr;
    }
    // typeinfo for std::runtime_error through the .refptr slot 0x140d06a80
    sub_140af2760(e, GB_G(void*, 0x140d06a80), &sub_140abd840);
}

// abs() as emitted: eax = -d; cmovs eax, d.
inline std::int32_t AbsDiff(std::int32_t d) {
    std::int32_t a = -d;
    if (a < 0) a = d;
    return a;
}

// Builds the std::string "test.native_texture" (19 chars, heap via _M_create).
inline void MakeNativeTextureKey(RawStr* s) {
    std::uint64_t cap = 0x13;
    s->p = s->buf;
    s->p = static_cast<char*>(sub_140ad2550(s, &cap, 0));
    s->cap = cap;
    std::memcpy(s->p, "test.native_texture", 0x13);
    s->p[cap] = 0;
    s->len = cap;
}

inline void InitEmptyRecord(HudQueueRecord* r) {
    r->text.buf[0] = 0;
    r->text.p = r->text.buf;
    r->text.len = 0;
    r->value_0 = 0;
    r->value_8 = 0;
}

inline void ManageSharedFunctor(SharedFunctor* in, FunctionBuffer* out, std::uint32_t op, const void* ti) {
    if (op != 4) {
        if (op <= 1) {  // clone / move
            SharedFunctor v = *in;
            *reinterpret_cast<SharedFunctor*>(out) = v;
            if (v.ctrl != nullptr) {
                std::int32_t old = __atomic_fetch_add(reinterpret_cast<std::int32_t*>(v.ctrl + 8), 1,
                                                      __ATOMIC_ACQ_REL);
                if (old == 0x7fffffff) __builtin_trap();  // ud2 (use count overflow)
            }
            if (op != 1) return;
            char* c = in->ctrl;
            if (c == nullptr) return;
            sub_1400057b0(c);
            return;
        }
        if (op == 2) {  // destroy
            char* c = reinterpret_cast<SharedFunctor*>(out)->ctrl;
            if (c == nullptr) return;
            sub_1400057b0(c);
            return;
        }
        if (op == 3) {  // check_functor_type_tag
            out->type = sub_140a847f0(out->type, ti) ? static_cast<const void*>(in) : nullptr;
            return;
        }
    }
    // get_functor_type_tag
    out->type = ti;
    out->cv_qualified = 0;
}

}  // namespace

// 0x1404e7b60 / 0x1404e7b70 / 0x1404e7b80 / 0x1404e7b90: invokers of
// VerifyClientLuaHUDNative lambdas that capture an int counter by reference
// (++counter).  rax = the counter pointer.
std::int32_t* sub_1404e7b60(std::int32_t** cap) {
    std::int32_t* c = *cap;
    ++*c;
    return c;
}
std::int32_t* sub_1404e7b70(std::int32_t** cap) {
    std::int32_t* c = *cap;
    ++*c;
    return c;
}
std::int32_t* sub_1404e7b80(std::int32_t** cap) {
    std::int32_t* c = *cap;
    ++*c;
    return c;
}
std::int32_t* sub_1404e7b90(std::int32_t** cap) {
    std::int32_t* c = *cap;
    ++*c;
    return c;
}

// 0x1404e7ba0: expectation check (counter 0x140defd24).
void sub_1404e7ba0(bool ok, const char* msg) {
    ++GB_G(std::int32_t, 0x140defd24);
    if (ok) return;
    ThrowRuntimeError(msg);
}

// 0x1404e7c10: samples the GL framebuffer at the HUD-space point (x, y) and
// expects RGB within +/-2.  Returns |b - expected_b| (eax at the ret).
std::uint32_t sub_1404e7c10(float x, float y, std::int32_t r, std::int32_t g, std::int32_t b) {
    sub_1405e3160();
    alignas(16) std::int32_t vp[4] = {0, 0, 0, 0};
    GB_G(GlGetIntegervFn, 0x140df4e38)(0xba2, vp);  // glGetIntegerv(GL_VIEWPORT)
    std::uint32_t pixel = 0;
    std::int32_t py = vp[1] + vp[3] - 1 -
                      static_cast<std::int32_t>(static_cast<float>(vp[3]) * y /
                                                static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)));
    std::int32_t px = static_cast<std::int32_t>(static_cast<float>(vp[2]) * x /
                                                static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0))) +
                      vp[0];
    GB_G(GlReadPixelsFn, 0x140df4eb0)(px, py, 1, 1, 0x1908, 0x1401, &pixel);  // GL_RGBA, GL_UNSIGNED_BYTE
    const std::uint8_t* c = reinterpret_cast<const std::uint8_t*>(&pixel);
    std::int32_t pr = c[0];
    std::int32_t pg = c[1];
    std::int32_t pb = c[2];
    if (AbsDiff(pr - r) <= 2 && AbsDiff(pg - g) <= 2) {
        std::int32_t d = AbsDiff(pb - b);
        if (d <= 2) {
            ++GB_G(std::int32_t, 0x140defd24);
            return static_cast<std::uint32_t>(d);
        }
    }
    sub_140305160(GB_GP(const char, 0x140c6c780), static_cast<double>(x), static_cast<double>(y), r, g, b,
                  static_cast<std::uint32_t>(pr), static_cast<std::uint32_t>(pg), static_cast<std::uint32_t>(pb),
                  static_cast<std::uint32_t>(c[3]));
    ++GB_G(std::int32_t, 0x140defd24);
    ThrowRuntimeError(GB_GP(const char, 0x140c6c7c0));  // "actual GameMenu Lua HUD pixel mismatch"
}

// 0x1404e7df0: HUD root (self+0x118) -> child "LuaHUDButton:" + to_string(index).
void* sub_1404e7df0(char* self, std::uint64_t index) {
    void* root = GB_FIELD(void*, self, 0x118);
    if (root == nullptr) return root;
    std::uint32_t n;
    if (index <= 9) {
        n = 1;
    } else {
        std::uint64_t v = index;
        std::uint32_t k = 1;
        for (;;) {
            if (v <= 0x63) {
                n = k + 1;
                break;
            }
            if (v <= 0x3e7) {
                n = k + 2;
                break;
            }
            if (v <= 0x270f) {
                n = k + 3;
                break;
            }
            k += 4;
            if (v <= 0x1869f) {
                n = k;
                break;
            }
            v /= 0x2710;
        }
    }
    RawStr num;
    num.p = num.buf;
    num.buf[0] = 0;
    num.len = 0;
    void* result;
    {
        StrGuard gnum{&num};
        sub_140077b60(&num, n, index);
        RawStr* r = static_cast<RawStr*>(sub_140acf670(&num, 0, 0, GB_GP(const char, 0x140c6c7e7), 0xd));
        RawStr tmp;
        tmp.p = tmp.buf;
        char* rp = r->p;
        std::uint64_t rlen = r->len;
        if (rp == r->buf) {
            std::uint32_t cnt = static_cast<std::uint32_t>(rlen + 1) & 0x3f;
            for (std::uint32_t i = 0; i < cnt; ++i) tmp.buf[i] = r->buf[i];
            r->p = r->buf;
            r->buf[0] = 0;
            r->len = 0;
            tmp.len = rlen;
            result = sub_1405e9310(root, &tmp);
        } else {
            std::uint64_t cap = r->cap;
            r->p = r->buf;
            r->buf[0] = 0;
            r->len = 0;
            tmp.p = rp;
            tmp.cap = cap;
            tmp.len = rlen;
            result = sub_1405e9310(root, &tmp);
            sub_140af1ff0(rp, cap + 1);
        }
    }
    return result;
}

// 0x1404e81c0: expects that no record is queued for "test.native_texture".
void sub_1404e81c0(void* owner, const char* msg) {
    HudQueueRecord rec;
    InitEmptyRecord(&rec);
    StrGuard grec{&rec.text};
    RawStr key;
    key.p = key.buf;
    StrGuard gkey{&key};
    MakeNativeTextureKey(&key);
    bool found = sub_140679d40(owner, &key, &rec);
    ++GB_G(std::int32_t, 0x140defd24);
    if (found) ThrowRuntimeError(msg);
}

// 0x1404e8310: drains every queued record for "test.native_texture".
void sub_1404e8310(void* owner) {
    HudQueueRecord rec;
    InitEmptyRecord(&rec);
    StrGuard grec{&rec.text};
    bool found;
    do {
        RawStr key;
        key.p = key.buf;
        StrGuard gkey{&key};
        MakeNativeTextureKey(&key);
        found = sub_140679d40(owner, &key, &rec);
    } while (found);
}

// 0x1404e8430: pops one record for "test.native_texture" and checks that it is
// (id, 0x11, text).
bool sub_1404e8430(void* owner, std::uint64_t id, const char* text) {
    HudQueueRecord rec;
    InitEmptyRecord(&rec);
    StrGuard grec{&rec.text};
    RawStr key;
    key.p = key.buf;
    StrGuard gkey{&key};
    MakeNativeTextureKey(&key);
    bool ok = sub_140679d40(owner, &key, &rec);
    if (ok) {
        if (rec.value_0 == id && rec.value_8 == 0x11) {
            std::uint64_t len = rec.text.len;
            if (len == std::strlen(text)) {
                if (len != 0) ok = std::memcmp(rec.text.p, text, len) == 0;
            } else {
                ok = false;
            }
        } else {
            ok = false;
        }
    }
    return ok;
}

// 0x1404e8780: invoker of a lambda(const std::string&) capturing an int
// counter: counts "GemTouch".
void sub_1404e8780(std::int32_t** cap, const RawStr* name) {
    if (name->len != 8) return;
    if (*reinterpret_cast<const std::uint64_t*>(name->p) != 0x6863756f546d6547ull) return;  // "GemTouch"
    ++**cap;
}

// 0x1404e89b0: constructor (kind 1, owner, name, 100, 4.0).
void* sub_1404e89b0(char* self, std::uint64_t owner, const RawStr* name) {
    GB_FIELD(std::uint8_t, self, 0x28) = 0;
    GB_FIELD(char*, self, 0x18) = self + 0x28;
    GB_FIELD(std::uint32_t, self, 0x10) = 0;
    GB_FIELD(std::uint64_t, self, 0x20) = 0;
    GB_FIELD(std::uint32_t, self, 0x38) = 0;
    GB_FIELD(char*, self, 0x40) = self + 0x50;
    GB_FIELD(char*, self, 0x60) = self + 0x70;
    GB_FIELD(char*, self, 0x80) = self + 0x90;
    GB_FIELD(std::uint32_t, self, 0x70) = 0x65697266;  // "frie"
    GB_FIELD(std::uint64_t, self, 0xa8) = GB_G(std::uint64_t, 0x140c6e080);
    GB_FIELD(std::uint8_t, self, 0x50) = 0;
    GB_FIELD(std::uint64_t, self, 0x48) = 0;
    GB_FIELD(std::uint32_t, self, 0x73) = 0x73646e65;  // "ends"
    GB_FIELD(std::uint8_t, self, 0x77) = 0;
    GB_FIELD(std::uint64_t, self, 0x68) = 7;
    GB_FIELD(std::uint32_t, self, 0x90) = 0x65746661;  // "afte"
    GB_FIELD(std::uint8_t, self, 0x94) = 0x72;         // "r"
    GB_FIELD(std::uint8_t, self, 0x95) = 0;
    GB_FIELD(std::uint64_t, self, 0x88) = 5;
    GB_FIELD(std::uint32_t, self, 0xa0) = 0;
    GB_FIELD(std::uint32_t, self, 0xb0) = 0xffffffffu;
    GB_FIELD(std::uint16_t, self, 0xb4) = 0x101;
    GB_FIELD(std::uint32_t, self, 0x0) = 1;
    GB_FIELD(std::uint64_t, self, 0x8) = owner;
    {
        struct Guard {
            char* s;
            ~Guard() {
                if (s != nullptr) sub_1404c1210(s);
            }
        } g{self};
        sub_140ad2440(self + 0x40, name);
        g.s = nullptr;
    }
    GB_FIELD(std::uint32_t, self, 0xa0) = 0x64;
    GB_FIELD(std::uint64_t, self, 0xa8) = GB_G(std::uint64_t, 0x140c6e0a0);
    return self;
}

// 0x1404e8ac0: expects the four quadrant colours of a HUD icon child.
std::uint32_t sub_1404e8ac0(void* entity) {
    ++GB_G(std::int32_t, 0x140defd24);
    if (entity == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140c6c880));  // "actual HUD icon child exists before pixel sampling"
    Vec2f size;
    size.x = 0.0f;
    size.y = 0.0f;
    Vec2f pos;
    sub_1405faf30(&pos, entity, &size);
    sub_1405fa930(&size, entity);
    const float q1 = GB_G(float, 0x140c6e0a8);  // 0.25
    const float w = size.x;
    const float h = size.y;
    const float hq1 = h * q1;
    const float wq1 = q1 * w;
    sub_1404e7c10(pos.x + wq1, pos.y + hq1, 0xff, 0, 0);
    const float wq3 = w * GB_G(float, 0x140c6e0ac);  // 0.75
    sub_1404e7c10(pos.x + wq3, pos.y + hq1, 0, 0xff, 0);
    const float hq3 = h * GB_G(float, 0x140c6e0ac);
    sub_1404e7c10(wq1 + pos.x, pos.y + hq3, 0, 0, 0xff);
    return sub_1404e7c10(wq3 + pos.x, pos.y + hq3, 0xff, 0xff, 0);
}

// 0x1404e8c70: expects the colour at the centre of a HUD icon child.
std::uint32_t sub_1404e8c70(void* entity, std::int32_t r, std::int32_t g, std::int32_t b) {
    ++GB_G(std::int32_t, 0x140defd24);
    if (entity == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140c6c8b8));  // "actual HUD icon child has a pixel center"
    Vec2f size;
    size.x = 0.0f;
    size.y = 0.0f;
    Vec2f pos;
    sub_1405faf30(&pos, entity, &size);
    sub_1405fa930(&size, entity);
    const float k = GB_G(float, 0x140c6e0b0);  // 0.5
    float yy = size.y * k;
    float xx = k * size.x;
    return sub_1404e7c10(xx + pos.x, yy + pos.y, r, g, b);
}

// 0x1404e8ff0..0x1404e9370: boost::function managers of
// VerifyClientLuaHUDNative lambdas holding a shared_ptr (16-byte functor).
void VerifyClientLuaHUDNative_LambdaVariantList1_Manager(SharedFunctor* in, FunctionBuffer* out, std::uint32_t op) {
    ManageSharedFunctor(in, out, op, GB_GP(const char, 0x140c6dfc0));
}
void VerifyClientLuaHUDNative_LambdaVariant1_Manager(SharedFunctor* in, FunctionBuffer* out, std::uint32_t op) {
    ManageSharedFunctor(in, out, op, GB_GP(const char, 0x140c6dfb0));
}
void VerifyClientLuaHUDNative_LambdaVariant2_Manager(SharedFunctor* in, FunctionBuffer* out, std::uint32_t op) {
    ManageSharedFunctor(in, out, op, GB_GP(const char, 0x140c6dfa0));
}
void VerifyClientLuaHUDNative_LambdaEntity1_Manager(SharedFunctor* in, FunctionBuffer* out, std::uint32_t op) {
    ManageSharedFunctor(in, out, op, GB_GP(const char, 0x140c6df90));
}
void VerifyClientLuaHUDNative_LambdaString1_Manager(SharedFunctor* in, FunctionBuffer* out, std::uint32_t op) {
    ManageSharedFunctor(in, out, op, GB_GP(const char, 0x140c6df80));
}

// 0x1404e9450: std::vector<8-byte T>::_M_realloc_append(const T&).
void sub_1404e9450(RawVec8* v, const std::uint64_t* value) {
    std::uint64_t* old = v->begin;
    std::int64_t bytes = reinterpret_cast<char*>(v->end) - reinterpret_cast<char*>(old);
    std::int64_t count = bytes >> 3;
    if (count == 0xfffffffffffffffll) sub_140b99a30(GB_GP(const char, 0x140c6c946));
    std::uint64_t grow = count != 0 ? static_cast<std::uint64_t>(count) : 1;
    std::uint64_t ncap = grow + static_cast<std::uint64_t>(count);
    if (ncap > 0xfffffffffffffffull) ncap = 0xfffffffffffffffull;
    std::uint64_t nbytes = ncap * 8;
    char* mem = static_cast<char*>(sub_140af2030(nbytes));
    *reinterpret_cast<std::uint64_t*>(mem + bytes) = *value;
    if (bytes != 0) std::memcpy(mem, old, static_cast<std::uint64_t>(bytes));
    char* nend = mem + bytes + 8;
    if (old != nullptr)
        sub_140af1ff0(old, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) - reinterpret_cast<char*>(old)));
    v->begin = reinterpret_cast<std::uint64_t*>(mem);
    v->end = reinterpret_cast<std::uint64_t*>(nend);
    v->cap = reinterpret_cast<std::uint64_t*>(mem + nbytes);
}

// 0x1404e9520: expectation check (counter 0x140defd20).
void sub_1404e9520(bool ok, const char* msg) {
    ++GB_G(std::int32_t, 0x140defd20);
    if (ok) return;
    ThrowRuntimeError(msg);
}

// 0x1404e9790: constructor (name "image", kind 1, owner, value).
void* sub_1404e9790(char* self, std::uint64_t owner, std::int32_t value) {
    sub_14049fd00(self);
    {
        struct Guard {
            char* s;
            ~Guard() {
                if (s != nullptr) sub_1402c9270(s);
            }
        } g{self};
        sub_140acf670(self, 0, GB_FIELD(std::uint64_t, self, 0x8), GB_GP(const char, 0x140c6c960), 5);  // "image"
        g.s = nullptr;
    }
    char* s = GB_FIELD(char*, self, 0xd0);
    GB_FIELD(std::uint64_t, self, 0xc0) = owner;
    GB_FIELD(std::uint32_t, self, 0xb8) = 1;
    GB_FIELD(std::int32_t, self, 0xc8) = value;
    *s = 0;
    GB_FIELD(std::uint64_t, self, 0xd8) = 0;
    GB_FIELD(std::uint32_t, self, 0xf0) = 0;
    return self;
}

}  // namespace gt::testharness

namespace gt::ui {

namespace {
struct StrGuard {
    RawStr* s;
    ~StrGuard() {
        if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
    }
};
}  // namespace

// 0x1404ea6d0: "LuaDialogRender" component as gt::ClientLuaDialogRenderComponent*.
void* GetLuaDialogRenderComponent(void* entity) {
    if (entity == nullptr) return nullptr;
    RawStr key;
    key.p = key.buf;
    std::memcpy(key.buf, "LuaDialogRender", 16);
    key.len = 0xf;
    StrGuard g{&key};
    void* c = sub_1405e98f0(entity, &key);
    if (c != nullptr)
        c = sub_140af27e0(c, GB_G(void*, 0x140d06820), GB_GP(const char, 0x140c6def8), 0);
    return c;
}

// 0x1404ea790: true when the entity or any descendant (child list at +0x48,
// entity pointer at node+0x10) has a "TouchHandler" or "Button2D" component.
bool HasTouchHandlerOrButton2D(char* entity) {
    {
        RawStr k1;
        k1.p = k1.buf;
        std::memcpy(k1.buf, "TouchHandler", 13);
        k1.len = 0xc;
        StrGuard g1{&k1};
        if (sub_1405e98f0(entity, &k1) != nullptr) return true;
        void* b;
        {
            RawStr k2;
            k2.p = k2.buf;
            std::memcpy(k2.buf, "Button2D", 9);
            k2.len = 8;
            StrGuard g2{&k2};
            b = sub_1405e98f0(entity, &k2);
        }
        if (b != nullptr) return true;
    }
    char* head = entity + 0x48;
    char* node = GB_FIELD(char*, entity, 0x48);
    if (node == head) return false;
    bool r;
    do {
        r = sub_1404ea790(GB_FIELD(void*, node, 0x10));
        if (r) return true;
        node = GB_FIELD(char*, node, 0x0);
    } while (node != head);
    return r;
}

// 0x1404ea8e0: application singleton -> sub_1405d1960(app+0x1c0), then
// sub_1405d8400(0x140dec280 via .refptr 0x140d04a50).
void sub_1404ea8e0() {
    char* app = *GB_G(char**, 0x140d04b70);
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        {
            struct DeleteGuard {
                char* p;
                ~DeleteGuard() {
                    if (p != nullptr) sub_140af1ff0(p, 0x115f0);
                }
            } g{app};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(char**, 0x140d04b70) = app;
    }
    sub_1405d1960(app + 0x1c0);
    sub_1405d8400(GB_G(void*, 0x140d04a50));
}

}  // namespace gt::ui

GB_HOOK(0x1404e7b60, gt::testharness::sub_1404e7b60)
GB_HOOK(0x1404e7b70, gt::testharness::sub_1404e7b70)
GB_HOOK(0x1404e7b80, gt::testharness::sub_1404e7b80)
GB_HOOK(0x1404e7b90, gt::testharness::sub_1404e7b90)
GB_HOOK(0x1404e7ba0, gt::testharness::sub_1404e7ba0)
GB_HOOK(0x1404e7c10, gt::testharness::sub_1404e7c10)
GB_HOOK(0x1404e7df0, gt::testharness::sub_1404e7df0)
GB_HOOK(0x1404e81c0, gt::testharness::sub_1404e81c0)
GB_HOOK(0x1404e8310, gt::testharness::sub_1404e8310)
GB_HOOK(0x1404e8430, gt::testharness::sub_1404e8430)
GB_HOOK(0x1404e8780, gt::testharness::sub_1404e8780)
GB_HOOK(0x1404e89b0, gt::testharness::sub_1404e89b0)
GB_HOOK(0x1404e8ac0, gt::testharness::sub_1404e8ac0)
GB_HOOK(0x1404e8c70, gt::testharness::sub_1404e8c70)
GB_HOOK(0x1404e8ff0, gt::testharness::VerifyClientLuaHUDNative_LambdaVariantList1_Manager)
GB_HOOK(0x1404e90d0, gt::testharness::VerifyClientLuaHUDNative_LambdaVariant1_Manager)
GB_HOOK(0x1404e91b0, gt::testharness::VerifyClientLuaHUDNative_LambdaVariant2_Manager)
GB_HOOK(0x1404e9290, gt::testharness::VerifyClientLuaHUDNative_LambdaEntity1_Manager)
GB_HOOK(0x1404e9370, gt::testharness::VerifyClientLuaHUDNative_LambdaString1_Manager)
GB_HOOK(0x1404e9450, gt::testharness::sub_1404e9450)
GB_HOOK(0x1404e9520, gt::testharness::sub_1404e9520)
GB_HOOK(0x1404e9790, gt::testharness::sub_1404e9790)
GB_HOOK(0x1404ea6d0, gt::ui::GetLuaDialogRenderComponent)
GB_HOOK(0x1404ea790, gt::ui::HasTouchHandlerOrButton2D)
GB_HOOK(0x1404ea8e0, gt::ui::sub_1404ea8e0)
