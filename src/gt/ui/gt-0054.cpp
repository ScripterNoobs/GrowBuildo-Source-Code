// Batch gt-0054 (index 53): gt-app functions 0x1400efb90 .. 0x1400f92e0
// ("menus / HUD / GUI components", "world / tiles / rendering").
// Translated from the original disassembly (out/cache/text.dis) with the
// ida-full Hex-Rays output as a guide.
//
//   0x1400efb90  main-menu layout self check ("Recovered %s menu layout ...")
//   0x1400f1a30  find the index of a button entity, then fire the menu's
//                signal<void(int)> (0x1400f10b0) with it
//   0x1400f39b0  VariantList(const Variant& v0)   (8 Variants of 0x48 bytes)
//   0x1400f3bc0  entity->GetFunction("OnRender") style call with
//                VariantList(Variant(CL_Vec2f(0,0))) and "pos2d"
//   0x1400f5ea0  sky/background init: mt19937 seed + sun/cloud/hills textures
//   0x1400f6340, 0x1400f63a0  boost::function invokers of
//                bind(&T::f, obj, _1) (member-pointer call, args forwarded)
//   0x1400f6360  std::function _M_manager of an 8-byte locally stored functor
//   0x1400f63c0  float getter (+0x60)
//   0x1400f63d0, 0x1400f6460  boost functor_manager<F>::manage for a 24-byte
//                in-place functor (bound member pointer + object)
//   0x1400f7be0  lambda: SetCursor-style call with scaled entity pos + size
//   0x1400f7c80  lambda: scale X of an entity's position by a Variant float
//   0x1400f7d20, 0x1400f7ed0, 0x1400f8080  std::__adjust_heap on 24-byte
//                elements keyed by the float at +0x0c
//   0x1400f8230  Variant::GetRect()
//   0x1400f8280  set RectRender bmpBorderFileName / borderColor
//   0x1400f84f0  create a "BGRect" border rectangle behind an entity
//   0x1400f8760  set the "Scroll" component progress (clamped to [0,1])
//   0x1400f8850  std::vector<{std::string, std::string}> destructor
//   0x1400f88e0  About menu layout self check ("Recovered About layout ...")
//   0x1400f8fa0  allocate and queue a 0x310-byte message object
//   0x1400f92e0  destroy 15 std::vector members (reverse order)
//
// Every std::string is handled like the original inline code; out-of-line
// libstdc++ members bind to the ORIGINAL instances.  Float compares follow the
// ucomiss/comiss parity behaviour of the original.
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;
using gt::inventory::Vec2f;

// ---- original libstdc++ / runtime ------------------------------------------
extern "C" char* sub_140ad2550(CxxString* self, std::uint64_t* capacity, std::uint64_t old_capacity);  // _M_create
extern "C" void sub_140acf650(CxxString* self);                                                        // _M_dispose
extern "C" CxxString* sub_140acf670(CxxString* self, std::uint64_t pos, std::uint64_t len1,
                                    const char* s, std::uint64_t len2);                                // _M_replace
extern "C" CxxString* sub_140ad2390(CxxString* self, const char* s, std::uint64_t n);                 // _M_append
extern "C" void sub_140ad2440(CxxString* self, const CxxString* other);                               // _M_assign
extern "C" void sub_140ad2260(CxxString* self, std::uint64_t n);                                       // reserve
extern "C" void* sub_1400883a0(CxxString* self, const char* p, std::uint64_t n);                      // _M_construct<true>
extern "C" void sub_140075c40(CxxString* out, const char* s, void* alloc);                             // string(const char*)
extern "C" std::uint64_t sub_140a3ac60(const CxxString* self, const char* s, std::uint64_t pos,
                                       std::uint64_t n);                                               // find
extern "C" void sub_140af1ff0(void* p, std::uint64_t size);                                            // operator delete(void*, size_t)
extern "C" void* sub_140af2030(std::uint64_t size);                                                    // operator new(size_t)
extern "C" bool sub_140a847f0(const void* a, const void* b);                                           // type_info::operator==
extern "C" [[noreturn]] void sub_140b99a30(const char* what);                                          // __throw_length_error
extern "C" [[noreturn]] void sub_140b99940(const char* what);                                          // __throw_logic_error

// ---- original game / engine functions ----------------------------------------
extern "C" void* sub_140008d50();                                              // GetApp()
extern "C" std::uint32_t sub_140621c50();                                      // desktop-build flag (returns 1)
extern "C" void sub_140305160(const char* fmt, ...);                           // LogMsg
extern "C" void sub_140088ca0(void* sig, void* variant);                       // Variant onChanged signal
extern "C" void sub_140622750(void* variant);                                  // Variant::~Variant
extern "C" void* sub_1405e98f0(void* entity, CxxString* name);                 // GetComponentByName
extern "C" void* sub_1405e9310(void* entity, CxxString* name);                 // GetEntityByName
extern "C" void* sub_1405cfad0(void* vardb, CxxString* name);                  // VariantDB::GetVar
extern "C" void sub_140627e00(void* variant, CxxString* value);                // Variant::Set(string)
extern "C" Vec2f* sub_1405fa930(Vec2f* out, void* entity);
extern "C" Vec2f* sub_1405faaa0(Vec2f* out, void* entity);
extern "C" Vec2f* sub_1405fac10(Vec2f* out, void* entity);
extern "C" std::uint64_t sub_1405fab70(void* entity, Vec2f* v);
extern "C" std::uint64_t sub_1405d3270(std::uint32_t a1, float x, float y, std::uint32_t a4);
extern "C" void* sub_14062d8d0(std::uint32_t id, void* table);
extern "C" std::uint32_t sub_1405f3040(void* entity);
extern "C" Vec2f* sub_1405c0e40(Vec2f* out, Vec2f* size, std::uint32_t alignment);
extern "C" void* sub_1405f6de0(void* parent, void* rect, std::uint32_t color);
extern "C" std::uint64_t sub_1405e9a20(void* parent, void* child);             // AddEntity
extern "C" void sub_1405f5300(void* entity, void* v);
extern "C" Vec2f* sub_1405c4790(Vec2f* out);
extern "C" float sub_1405c4730(float v);
extern "C" float sub_1405c4760(float v);
extern "C" Vec2f* sub_1405c3f50(Vec2f* out);
extern "C" std::int32_t sub_1400eb9b0(void* menu, float x, float y);
extern "C" void sub_1405ec2b0(void* p, CxxString* name, void* vlist, CxxString* name2);
extern "C" std::uint32_t sub_1405d57c0(void* surface, CxxString* file, std::uint32_t flag);
extern "C" void sub_1400f3f70(void* self, std::uint32_t a2, std::uint32_t a3);
extern "C" void sub_1400f10b0(void* sig, std::int32_t index);
extern "C" void sub_140001a90(void* counted);                                  // sp_counted_base::release
extern "C" std::uint64_t sub_1405d2820(void* queue, void* msg);
extern "C" void sub_1400f8280(void* entity, const char* file, std::uint32_t color);
extern "C" void sub_1400f8760(void* self, float p);

namespace gt::ui {

namespace {

template <class T>
inline T& At(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}
inline std::uint8_t* P8(const void* base, std::uintptr_t off) {
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(base) + off);
}
inline const char* Str(std::uint64_t va) {
    return GB_GP(const char, va);
}

// layout: Proton Variant (0x48 bytes) as used by the inlined accessors.
struct ProtonVariant {
    std::int32_t type;            // +0x00  (5 = UINT32, 6 = ENTITY, 8 = RECT ...)
    std::uint8_t unknown_04[4];
    void* pvoid;                  // +0x08
    std::uint8_t var[16];         // +0x10
    CxxString str;                // +0x20
    void* sig;                    // +0x40  boost::signal* onChanged
};
static_assert(offsetof(ProtonVariant, pvoid) == 0x08);
static_assert(offsetof(ProtonVariant, var) == 0x10);
static_assert(offsetof(ProtonVariant, str) == 0x20);
static_assert(offsetof(ProtonVariant, sig) == 0x40);
static_assert(sizeof(ProtonVariant) == 0x48);

inline void VariantChanged(ProtonVariant* v) {
    if (v->sig != nullptr) sub_140088ca0(At<void*>(v->sig, 8), v);
}

// Variant::GetUINT32() (inline form: TYPE_UNUSED -> Set(uint32(0))).
inline std::uint32_t VariantGetU32(ProtonVariant* v) {
    if (v->type == 0) {
        v->type = 5;
        At<std::uint32_t>(v->var, 0) = 0;
        if (v->sig == nullptr) return 0;
        sub_140088ca0(At<void*>(v->sig, 8), v);
    }
    return At<std::uint32_t>(v->var, 0);
}

// Destroys a string through the original _M_dispose when the scope is left
// (normal path: same as the original inline "free if not local").
struct StrGuard {
    CxxString* s;
    ~StrGuard() { sub_140acf650(s); }
};

// Inline construction from n known bytes (no strlen): local buffer for n <= 15,
// _M_create otherwise.
inline void StrInitN(CxxString* s, const char* text, std::uint64_t n) {
    s->ptr = s->buf;
    if (n > 0xF) {
        std::uint64_t cap = n;
        char* p = sub_140ad2550(s, &cap, 0);
        s->ptr = p;
        s->capacity = cap;
        std::memcpy(p, text, n);
        n = cap;
    } else {
        std::memcpy(s->buf, text, n);
    }
    s->ptr[n] = 0;
    s->length = n;
}

// Inline std::string(const char*) as the original emits it (strlen, local or
// _M_create, memcpy, terminator).
inline void StrFromCStr(CxxString* s, const char* text) {
    s->ptr = s->buf;
    std::uint64_t len = std::strlen(text);
    std::uint64_t cap = len;
    char* dst = s->buf;
    if (len > 0xF) {
        dst = sub_140ad2550(s, &cap, 0);
        s->ptr = dst;
        s->capacity = cap;
        std::memcpy(dst, text, len);
        len = cap;
        dst = s->ptr;
    } else if (len == 1) {
        s->buf[0] = text[0];
    } else if (len != 0) {
        std::memcpy(s->buf, text, len);
    }
    dst[len] = 0;
    s->length = len;
}

// Inline move construction (string&& returned by _M_replace/_M_append).
inline void StrMoveFrom(CxxString* dst, CxxString* src) {
    dst->ptr = dst->buf;
    if (src->ptr != src->buf) {
        dst->ptr = src->ptr;
        dst->capacity = src->capacity;
    } else {
        std::uint32_t n = static_cast<std::uint32_t>(src->length + 1) & 0x3F;
        for (std::uint32_t i = 0; i < n; ++i) dst->buf[i] = src->buf[i];
    }
    dst->length = src->length;
    src->ptr = src->buf;
    src->buf[0] = 0;
    src->length = 0;
}

inline std::int32_t ScreenW() { return *GB_G(std::int32_t*, 0x140d099a0); }
inline std::int32_t ScreenH() { return *GB_G(std::int32_t*, 0x140d099b0); }

// VariantList: 8 default-constructed Variants (0x240 bytes).
inline void VariantListInit(std::uint8_t* base) {
    for (int i = 0; i < 8; ++i) {
        ProtonVariant* v = reinterpret_cast<ProtonVariant*>(base + 0x48 * i);
        v->str.ptr = v->str.buf;
        v->str.length = 0;
        v->str.buf[0] = 0;
        v->sig = nullptr;
        v->type = 0;
    }
}
inline void VariantListDestroy(std::uint8_t* base) {
    for (int i = 7; i >= 0; --i) sub_140622750(base + 0x48 * i);
}

// Variant::operator=(const Variant&)
inline void VariantAssign(ProtonVariant* dst, const ProtonVariant* src) {
    dst->type = src->type;
    dst->pvoid = src->pvoid;
    std::memcpy(dst->var, src->var, 16);
    sub_140ad2440(&dst->str, &src->str);
    VariantChanged(dst);
}

struct VariantListGuard {
    std::uint8_t* base;
    bool armed;
    ~VariantListGuard() {
        if (armed) VariantListDestroy(base);
    }
};

}  // namespace

// ---------------------------------------------------------------------------
// 0x1400efb90: main menu layout check.  Returns PASS flag in al.
std::uint32_t MenuLayoutCheck(void* self) {
    float W = static_cast<float>(ScreenW());
    float H = static_cast<float>(ScreenH());
    std::uint32_t desk = sub_140621c50();
    std::int32_t n = At<std::int32_t>(self, 0x70);
    float t = static_cast<float>(static_cast<std::int32_t>(15.0f * H)) / 768.0f;
    float x10;
    float x12;
    std::int32_t expect;
    if (static_cast<std::uint8_t>(desk) != 0) {
        x10 = H / 11.0f;
        x12 = t + x10;
        expect = 4;
    } else {
        x10 = H / 9.0f;
        x12 = t + x10;
        expect = 3;
    }

    std::uint32_t edi = 0;
    Vec2f v50;
    Vec2f v48;
    Vec2f v40;
    const char* status;
    bool run_loop;
    if (n == expect) {
        void* root = At<void*>(self, 0x28);
        CxxString s;
        void* e;
        {
            sub_140075c40(&s, Str(0x140bd3ed9), &v48);  // "Quit"
            StrGuard g{&s};
            e = sub_1405e9310(root, &s);
            edi = sub_140621c50();
        }
        std::uint8_t eq = (static_cast<std::uint8_t>(e != nullptr) == static_cast<std::uint8_t>(edi)) ? 1 : 0;
        edi = (edi & 0xFFFFFF00u) | eq;
        run_loop = At<std::int32_t>(self, 0x70) > 0;
    } else {
        run_loop = n > 0;
        edi = 0;
    }

    if (run_loop) {
        std::int64_t i = 0;
        do {
            void* btn = At<void*>(self, 0x30 + 8 * i);
            sub_1405faaa0(&v50, btn);
            sub_1405fa930(&v48, btn);
            sub_1405fa930(&v40, At<void*>(self, 0x50 + 8 * i));
            if (static_cast<std::uint8_t>(edi) != 0) {
                float px = v50.x;
                bool ok = false;
                if (0.01f > std::fabs(px - W * 0.5f)) {
                    float py = v50.y;
                    float e1 = static_cast<float>(static_cast<std::int32_t>(i)) * x12;
                    float e0 = static_cast<float>(static_cast<std::int32_t>(static_cast<float>(ScreenH()) * 420.0f)) / 768.0f;
                    e0 = e0 + e1;
                    if (0.01f > std::fabs(py - e0)) {
                        float x5 = static_cast<float>(static_cast<std::int32_t>(static_cast<float>(ScreenW()) * 5.0f)) * 0.0009765625f;
                        float x2 = (x5 + x5) + v48.x;
                        if (0.01f > std::fabs(v40.x - x2)) {
                            float m = (x10 > v48.y) ? x10 : v48.y;
                            float y5 = x5 * 1.8f + m;
                            if (0.01f > std::fabs(v40.y - y5)) {
                                float hx = v48.x * 0.5f;
                                float hy = v48.y * 0.5f;
                                float x11 = px - hx;
                                float cy = hy + py;
                                float cx = hx + x11;
                                if (sub_1400eb9b0(self, cx, cy) == static_cast<std::int32_t>(i)) {
                                    float q = static_cast<float>(static_cast<std::int32_t>(static_cast<float>(ScreenW()) * 5.0f)) * 0.0009765625f;
                                    q = q * 0.5f;
                                    std::int32_t r = sub_1400eb9b0(self, x11 - q, cy);
                                    edi = (edi & 0xFFFFFF00u) | (r == -1 ? 1u : 0u);
                                    ok = true;
                                }
                            }
                        }
                    }
                }
                if (!ok) edi = 0;
            }
            ++i;
        } while (At<std::int32_t>(self, 0x70) > static_cast<std::int32_t>(i));
    }

    if (static_cast<std::uint8_t>(edi) != 0) {
        void* panel = At<void*>(self, 0x78);
        sub_1405fa930(&v50, panel);
        if (!(0.01f > std::fabs(v50.y - 0.4f * H))) {
            sub_1405fac10(&v50, At<void*>(self, 0x78));
            edi = 0;
            status = Str(0x140bd3e85);  // "FAIL"
        } else {
            sub_1405fac10(&v50, At<void*>(self, 0x78));
            if (!(v50.x > 0.0f) || !(0.0001f > std::fabs(v50.x - v50.y))) {
                edi = 0;
                status = Str(0x140bd3e85);
            } else {
                status = Str(0x140bd3e80);  // "PASS"
                if (sub_1400eb9b0(self, -1.0f, -1.0f) != -1) {
                    edi = 0;
                    status = Str(0x140bd3e85);
                }
            }
        }
    } else {
        sub_1405fac10(&v50, At<void*>(self, 0x78));
        edi = 0;
        status = Str(0x140bd3e85);
    }

    std::int32_t count = At<std::int32_t>(self, 0x70);
    double wd = static_cast<double>(W);
    double hd = static_cast<double>(H);
    const char* name = (static_cast<std::uint8_t>(sub_140621c50()) != 0) ? Str(0x140bd3eca)   // "desktop"
                                                                         : Str(0x140bd3ed2);  // "mobile"
    sub_140305160(Str(0x140bd3ee0), name, wd, hd, count, status);
    return edi;
}

// ---------------------------------------------------------------------------
// 0x1400f1a30: look up the index of the entity held by the Variant at
// holder+0x48 in the button array (+0x30, count +0x70) and emit the signal at
// +0x18 with it.
void SelectButtonEntity(void* self, void* holder) {
    if (At<std::uint8_t>(self, 0x137d) != 0) return;
    if (At<std::int32_t>(self, 0x70) <= 0) return;
    ProtonVariant* v = reinterpret_cast<ProtonVariant*>(P8(holder, 0x48));
    std::int64_t rsi = 1;
    std::int32_t edi;
    for (;;) {
        edi = static_cast<std::int32_t>(rsi) - 1;
        if (v->type != 0) {
            void* rdx = At<void*>(v, 0x08);
            if (rdx == At<void*>(self, 0x28 + rsi * 8)) break;
            std::int32_t ecx = At<std::int32_t>(self, 0x70);
            edi = static_cast<std::int32_t>(rsi);
            if (ecx <= edi) return;
            bool found = false;
            for (;;) {
                if (At<void*>(self, 0x30 + 8 * static_cast<std::int64_t>(edi)) == rdx) {
                    found = true;
                    break;
                }
                ++edi;
                if (edi == ecx) break;
            }
            if (!found) return;
            break;
        }
        v->type = 6;
        At<void*>(v, 0x08) = nullptr;
        if (v->sig != nullptr) {
            sub_140088ca0(At<void*>(v->sig, 8), v);
            if (At<void*>(self, 0x28 + rsi * 8) == At<void*>(v, 0x08)) break;
        } else if (At<void*>(self, 0x28 + rsi * 8) == nullptr) {
            break;
        }
        if (At<std::int32_t>(self, 0x70) <= static_cast<std::int32_t>(rsi)) return;
        ++rsi;
    }
    sub_1400f10b0(At<void*>(self, 0x18), edi);
}

// ---------------------------------------------------------------------------
// 0x1400f39b0: VariantList::VariantList(const Variant& v0)
void VariantListCtor(void* self, const void* v0) {
    std::uint8_t* base = static_cast<std::uint8_t*>(self);
    VariantListInit(base);
    VariantListGuard g{base, true};
    VariantAssign(reinterpret_cast<ProtonVariant*>(base), static_cast<const ProtonVariant*>(v0));
    g.armed = false;
}

// ---------------------------------------------------------------------------
// 0x1400f3bc0: call "OnRender" on the entity at +0x28 with
// VariantList(Variant(CL_Vec2f(0, 0))) and "pos2d".
void CallOnRenderPos2d(void* self) {
    alignas(16) std::uint8_t vl[0x240];
    alignas(16) ProtonVariant tmp;
    // Variant(CL_Vec2f(0,0)); bytes +0x08 and +0x18 are not written by the
    // original (stack contents); written as 0 here.
    tmp.str.ptr = tmp.str.buf;
    tmp.str.length = 0;
    tmp.str.buf[0] = 0;
    tmp.sig = nullptr;
    tmp.type = 3;
    tmp.pvoid = nullptr;
    std::memset(tmp.var, 0, 16);
    struct VarGuard {
        ProtonVariant* v;
        ~VarGuard() { sub_140622750(v); }
    };
    {
        VarGuard tg{&tmp};
        VariantListInit(vl);
        VariantListGuard g0{vl, true};
        VariantAssign(reinterpret_cast<ProtonVariant*>(vl), &tmp);
        g0.armed = false;
    }
    VariantListGuard g{vl, true};
    void* target = At<void*>(self, 0x28);
    CxxString pos2d;
    StrInitN(&pos2d, "pos2d", 5);
    StrGuard g1{&pos2d};
    CxxString on_render;
    StrInitN(&on_render, "OnRender", 8);
    StrGuard g2{&on_render};
    sub_1405ec2b0(target, &on_render, vl, &pos2d);
}

// ---------------------------------------------------------------------------
// 0x1400f5ea0: background init: std::mt19937::seed(seed), load sun, cloud
// and hills3..hills1 textures, then 0x1400f3f70(self, 0, 1).
std::uint32_t BackgroundInit(void* self, std::uint32_t seed) {
    At<std::uint32_t>(self, 0x9a8) = seed;
    std::uint32_t x = seed;
    for (std::uint64_t i = 1; i != 0x270; ++i) {
        x = 0x6c078965u * (x ^ (x >> 30)) + static_cast<std::uint32_t>(i);
        At<std::uint32_t>(self, 0x9a8 + 4 * i) = x;
    }
    At<std::uint64_t>(self, 0x1368) = 0x270;
    At<std::uint32_t>(self, 0xbc) = 2;

    std::uint32_t r;
    {
        CxxString sun;
        StrInitN(&sun, "game/sun.rttex", 14);
        StrGuard gs{&sun};
        r = sub_1405d57c0(P8(self, 0x88), &sun, 1);
        if (static_cast<std::uint8_t>(r) == 0) return r;
        CxxString cloud;
        StrInitN(&cloud, GB_GP(const char, 0x140bd44a0), 16);  // "game/cloud.rttex"
        StrGuard gc{&cloud};
        r = sub_1405d57c0(P8(self, 0x110), &cloud, 1);
    }
    if (static_cast<std::uint8_t>(r) == 0) return r;

    At<std::uint64_t>(self, 0xfc) = 0x100000001ull;
    At<std::uint64_t>(self, 0x184) = 0x100000001ull;
    At<float>(self, 0x104) = static_cast<float>(At<std::int32_t>(self, 0xac));
    At<float>(self, 0x108) = static_cast<float>(At<std::int32_t>(self, 0xb0));
    At<float>(self, 0x18c) = static_cast<float>(At<std::int32_t>(self, 0x134));
    At<float>(self, 0x190) = static_cast<float>(At<std::int32_t>(self, 0x138));

    std::uint8_t* surf = P8(self, 0x198);
    std::uint8_t ch = 0x33;  // '3'
    for (;;) {
        At<std::uint32_t>(surf, 0x34) = 2;
        CxxString digit;
        digit.ptr = digit.buf;
        digit.buf[0] = 0;
        digit.length = 0;
        StrGuard g1{&digit};
        sub_140ad2260(&digit, 1);
        digit.ptr[0] = static_cast<char>(ch);
        digit.ptr[1] = 0;
        digit.length = 1;
        CxxString* r1 = sub_140acf670(&digit, 0, 0, Str(0x140bd402a), 10);  // "game/hills"
        CxxString name;
        StrMoveFrom(&name, r1);
        StrGuard g2{&name};
        if (name.length + 0x8000000000000007ull <= 5) sub_140b99a30(Str(0x140bd4035));  // "basic_string::append"
        CxxString* r2 = sub_140ad2390(&name, Str(0x140bd404a), 6);  // ".rttex"
        CxxString file;
        StrMoveFrom(&file, r2);
        {
            StrGuard g3{&file};
            r = sub_1405d57c0(surf, &file, 1);
        }
        if (static_cast<std::uint8_t>(r) == 0) return r;
        --ch;
        surf += 0x78;
        if (ch == 0x30) break;
    }
    sub_1400f3f70(self, 0, 1);
    return r;
}

// ---------------------------------------------------------------------------
// 0x1400f6340 / 0x1400f63a0: boost::function invoker of
// bind(&T::f, obj, _1): {mfp ptr, this adjustment, obj} in the buffer.
void BoundMemberInvoke(void* buf, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4) {
    std::uintptr_t fn = At<std::uintptr_t>(buf, 0);
    std::uint8_t* obj = static_cast<std::uint8_t*>(At<void*>(buf, 0x10)) + At<std::int64_t>(buf, 0x08);
    if (fn & 1) fn = At<std::uintptr_t>(At<void*>(obj, 0), fn - 1);
    reinterpret_cast<void (*)(void*, std::uint64_t, std::uint64_t, std::uint64_t)>(fn)(obj, a2, a3, a4);
}
void BoundMemberInvoke2(void* buf, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4) {
    std::uintptr_t fn = At<std::uintptr_t>(buf, 0);
    std::uint8_t* obj = static_cast<std::uint8_t*>(At<void*>(buf, 0x10)) + At<std::int64_t>(buf, 0x08);
    if (fn & 1) fn = At<std::uintptr_t>(At<void*>(obj, 0), fn - 1);
    reinterpret_cast<void (*)(void*, std::uint64_t, std::uint64_t, std::uint64_t)>(fn)(obj, a2, a3, a4);
}

// 0x1400f6360: std::function _Base_manager<F>::_M_manager, F stored locally (8 bytes).
std::uint64_t LocalFunctorManager(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140bd5790);  // typeid(F)
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// 0x1400f63c0
float GetFloat60(const void* self) { return At<float>(self, 0x60); }

namespace {
inline void ManageInPlace24(const void* in, void* out, std::uint32_t op, const void* ti) {
    if (op == 4) {
        At<const void*>(out, 0) = ti;
        At<std::uint16_t>(out, 8) = 0;
        return;
    }
    if (op <= 1) {
        std::memcpy(out, in, 16);
        At<std::uint64_t>(out, 0x10) = At<std::uint64_t>(in, 0x10);
        return;
    }
    if (op == 2) return;
    if (op != 3) {
        At<const void*>(out, 0) = ti;
        At<std::uint16_t>(out, 8) = 0;
        return;
    }
    bool eq = sub_140a847f0(At<const void*>(out, 0), ti);
    At<const void*>(out, 0) = eq ? in : nullptr;
}
}  // namespace

// 0x1400f63d0 / 0x1400f6460: boost functor_manager<F>::manage (in-place, 24 bytes)
void FunctorManage24A(const void* in, void* out, std::uint32_t op) {
    ManageInPlace24(in, out, op, GB_GP(void, 0x140bd5b00));
}
void FunctorManage24B(const void* in, void* out, std::uint32_t op) {
    ManageInPlace24(in, out, op, GB_GP(void, 0x140bd5780));
}

// ---------------------------------------------------------------------------
// 0x1400f7be0: lambda: (*closure)+0x38 entity, scale = *v.
std::uint64_t ScaledCursorLambda(void** closure, const Vec2f* scale) {
    Vec2f a;
    sub_1405fa930(&a, At<void*>(*closure, 0x38));
    float y = scale->y * a.y;
    float x = scale->x * a.x;
    Vec2f b;
    sub_1405faaa0(&b, At<void*>(*closure, 0x38));
    y = y + b.y;
    x = x + b.x;
    sub_140008d50();
    return sub_1405d3270(3, x, y, 0);
}

// 0x1400f7c80: lambda: pos(+0x98).x = size(+0x38).x * variant float.
std::uint64_t ScaleXByVariantLambda(void* self, ProtonVariant* v) {
    Vec2f p;
    sub_1405faaa0(&p, At<void*>(self, 0x98));
    Vec2f s;
    sub_1405fa930(&s, At<void*>(self, 0x38));
    float x0 = s.x;
    float f;
    if (v->type != 0) {
        f = At<float>(v->var, 0);
    } else {
        v->type = 1;
        At<std::uint32_t>(v->var, 0) = 0;
        f = 0.0f;
        if (v->sig != nullptr) {
            sub_140088ca0(At<void*>(v->sig, 8), v);
            f = At<float>(v->var, 0);
        }
    }
    p.x = x0 * f;
    return sub_1405fab70(At<void*>(self, 0x98), &p);
}

// ---------------------------------------------------------------------------
// 0x1400f7d20 / 0x1400f7ed0 / 0x1400f8080: std::__adjust_heap on 24-byte
// elements, comp(a, b) = b.key > a.key (key = float at +0x0c).
namespace {
struct HeapElem {
    float v[4];               // +0x00 (key = v[3])
    std::uint8_t b10;         // +0x10
    std::uint8_t pad_11[3];
    std::int32_t i14;         // +0x14
};
static_assert(offsetof(HeapElem, b10) == 0x10);
static_assert(offsetof(HeapElem, i14) == 0x14);
static_assert(sizeof(HeapElem) == 24);

inline void Move24(HeapElem* d, const HeapElem* s) {
    std::memcpy(d, s, 16);
    std::uint64_t t;
    std::memcpy(&t, reinterpret_cast<const std::uint8_t*>(s) + 16, 8);
    std::memcpy(reinterpret_cast<std::uint8_t*>(d) + 16, &t, 8);
}

inline void AdjustHeap24(HeapElem* first, std::int64_t hole, std::int64_t len, const HeapElem* value) {
    float val[4];
    std::memcpy(val, value->v, 16);
    std::uint8_t vb = value->b10;
    std::int32_t vi = value->i14;
    const std::int64_t top = hole;
    std::int64_t child = hole;
    while (child < (len - 1) / 2) {
        child = 2 * (child + 1);
        if (first[child - 1].v[3] > first[child].v[3]) child--;
        Move24(first + hole, first + child);
        hole = child;
    }
    if ((len & 1) == 0 && child == (len - 2) / 2) {
        child = 2 * (child + 1);
        Move24(first + hole, first + (child - 1));
        hole = child - 1;
    }
    std::int64_t parent = (hole - 1) / 2;
    while (hole > top && val[3] > first[parent].v[3]) {
        Move24(first + hole, first + parent);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    first[hole].b10 = vb;
    first[hole].i14 = vi;
    std::memcpy(first[hole].v, val, 16);
}
}  // namespace

void AdjustHeapA(void* first, std::int64_t hole, std::int64_t len, const void* value) {
    AdjustHeap24(static_cast<HeapElem*>(first), hole, len, static_cast<const HeapElem*>(value));
}
void AdjustHeapB(void* first, std::int64_t hole, std::int64_t len, const void* value) {
    AdjustHeap24(static_cast<HeapElem*>(first), hole, len, static_cast<const HeapElem*>(value));
}
void AdjustHeapC(void* first, std::int64_t hole, std::int64_t len, const void* value) {
    AdjustHeap24(static_cast<HeapElem*>(first), hole, len, static_cast<const HeapElem*>(value));
}

// ---------------------------------------------------------------------------
// 0x1400f8230: Variant::GetRect()
void* VariantGetRect(ProtonVariant* v) {
    if (v->type == 0) {
        v->type = 8;
        std::memset(v->var, 0, 16);
        if (v->sig != nullptr) sub_140088ca0(At<void*>(v->sig, 8), v);
    }
    return v->var;
}

// ---------------------------------------------------------------------------
// 0x1400f8280: RectRender component: bmpBorderFileName = file, borderColor = color.
void SetRectRenderBorder(void* entity, const char* file, std::uint32_t color) {
    void* comp;
    {
        CxxString name;
        StrInitN(&name, "RectRender", 10);
        StrGuard g{&name};
        comp = sub_1405e98f0(entity, &name);
    }
    void* vars = P8(comp, 0x40);
    {
        CxxString key;
        StrInitN(&key, GB_GP(const char, 0x140bd5b30), 17);  // "bmpBorderFileName"
        StrGuard gk{&key};
        void* var = sub_1405cfad0(vars, &key);
        CxxString value;
        StrFromCStr(&value, file);
        StrGuard gv{&value};
        sub_140627e00(var, &value);
    }
    CxxString key2;
    StrInitN(&key2, "borderColor", 11);
    StrGuard g2{&key2};
    ProtonVariant* v = static_cast<ProtonVariant*>(sub_1405cfad0(vars, &key2));
    v->type = 5;
    At<std::uint32_t>(v->var, 0) = color;
    VariantChanged(v);
}

// ---------------------------------------------------------------------------
// 0x1400f84f0: add a "BGRect"+name border rectangle around an entity.
std::uint64_t AddBorderRect(void* ent, float pad, float scale, std::uint32_t id) {
    Vec2f size;
    sub_1405fa930(&size, ent);
    float sy = size.y;
    void* app = sub_140008d50();
    void* rec = sub_14062d8d0(id, P8(app, 0x2c0));
    float s6 = static_cast<float>(At<std::int16_t>(rec, 0x12)) * scale;
    std::uint32_t align = sub_1405f3040(ent);
    s6 = (s6 > sy) ? s6 : sy;
    size.y = s6;
    Vec2f off;
    sub_1405c0e40(&off, &size, align);
    Vec2f pos;
    sub_1405faaa0(&pos, ent);
    float y0 = pos.y - off.y;
    float x0 = pos.x - off.x;
    void* parent = At<void*>(ent, 0xd0);
    x0 = x0 - pad;
    y0 = y0 - 0.6f * pad;
    float x1 = ((pad + pad) + size.x) + x0;
    float y1 = ((pad * 1.8f) + s6) + y0;
    alignas(16) float rect[4] = {x0, y0, x1, y1};
    void* child = sub_1405f6de0(parent, rect, 0xccb887ffu);
    sub_1400f8280(child, Str(0x140bd4589), 0xccb887ffu);  // "game/gui_box_upwhite.rttex"
    {
        CxxString name;
        name.ptr = name.buf;
        sub_1400883a0(&name, At<const char*>(ent, 0x28), At<std::uint64_t>(ent, 0x30));
        StrGuard g1{&name};
        CxxString* r = sub_140acf670(&name, 0, 0, Str(0x140bd45b9), 6);  // "BGRect"
        CxxString full;
        StrMoveFrom(&full, r);
        StrGuard g2{&full};
        sub_140ad2440(reinterpret_cast<CxxString*>(P8(child, 0x28)), &full);
    }
    return sub_1405e9a20(parent, child);
}

// ---------------------------------------------------------------------------
// 0x1400f8760: set the "Scroll" component progress, clamped to [0, 1].
void SetScrollProgress(void* self, float p) {
    if (At<void*>(self, 0x28) == nullptr) return;
    void* comp;
    {
        CxxString name;
        StrInitN(&name, "Scroll", 6);
        StrGuard g{&name};
        comp = sub_1405e98f0(At<void*>(self, 0x38), &name);
    }
    float v = 1.0f;
    At<std::uint64_t>(comp, 0xe8) = 0;
    At<std::uint8_t>(comp, 0x150) = 1;
    if (1.0f > p) v = (p > 0.0f) ? p : 0.0f;
    struct {
        std::uint32_t x;
        float y;
    } vec{0, v};
    sub_1405f5300(At<void*>(self, 0x38), &vec);
}

// ---------------------------------------------------------------------------
// 0x1400f8850: std::vector<{std::string a; std::string b;}> destructor.
void DestroyStringPairVector(void** vec) {
    std::uint8_t* end = static_cast<std::uint8_t*>(vec[1]);
    std::uint8_t* it = static_cast<std::uint8_t*>(vec[0]);
    if (end != it) {
        do {
            CxxString* b = reinterpret_cast<CxxString*>(it + 0x20);
            if (b->ptr != b->buf) sub_140af1ff0(b->ptr, b->capacity + 1);
            CxxString* a = reinterpret_cast<CxxString*>(it);
            if (a->ptr != a->buf) sub_140af1ff0(a->ptr, a->capacity + 1);
            it += 0x40;
        } while (end != it);
        it = static_cast<std::uint8_t*>(vec[0]);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(static_cast<std::uint8_t*>(vec[2]) - it));
}

// ---------------------------------------------------------------------------
// 0x1400f88e0: About menu layout check.  The return value keeps the register
// contents of the original (low byte = PASS flag).
std::uint32_t AboutLayoutCheck(void* self) {
    if (At<void*>(self, 0x28) == nullptr) return 0;
    float by;
    std::uint32_t bx_bits;
    {
        CxxString s1;
        StrInitN(&s1, "Scroll", 6);
        StrGuard g1{&s1};
        void* comp = sub_1405e98f0(At<void*>(self, 0x38), &s1);
        CxxString s2;
        StrInitN(&s2, "boundsRect", 10);
        StrGuard g2{&s2};
        ProtonVariant* v = static_cast<ProtonVariant*>(sub_1405cfad0(P8(comp, 0x40), &s2));
        if (v->type == 0) {
            v->type = 8;
            std::memset(v->var, 0, 16);
            VariantChanged(v);
        }
        by = At<float>(v->var, 4);
        bx_bits = At<std::uint32_t>(v->var, 0);
    }
    float bx;
    std::memcpy(&bx, &bx_bits, 4);

    std::int32_t hgt = ScreenH();
    std::uint64_t rsi = static_cast<std::uint32_t>(hgt);
    float wf = static_cast<float>(ScreenW());
    Vec2f v70;
    Vec2f v50;
    Vec2f v48;
    sub_1405fa930(&v70, At<void*>(self, 0x28));
    bool pass = false;
    if (wf == v70.x && static_cast<float>(hgt) == v70.y && bx == 0.0f && 0.0f > by) {
        sub_1405c4790(&v50);
        sub_1405faaa0(&v70, At<void*>(self, 0x38));
        if (v70.x == v50.x && v50.y == v70.y) {
            sub_1405c4790(&v48);
            float x7 = sub_1405c4730(48.0f);
            sub_1405c3f50(&v50);
            float d = v50.x - v48.x;
            float sy = v50.y;
            float x6 = v48.y;
            sub_1405fa930(&v70, At<void*>(self, 0x38));
            if (d == v70.x && ((sy - x7) - x6) == v70.y) {
                std::int32_t h2 = ScreenH();
                float y7 = sub_1405c4730(40.0f);
                float x3c = sub_1405c4760(5.0f);
                sub_1405faaa0(&v70, At<void*>(self, 0x48));
                if (x3c == v70.x) {
                    float e = static_cast<float>(h2) - y7;
                    rsi = (e == v70.y) ? ((rsi & ~0xFFull) | 1) : 0;
                    pass = true;
                }
            }
        }
    }
    if (!pass) rsi = 0;

    for (int k = 0; k < 8; ++k) {
        if (static_cast<std::uint8_t>(rsi) == 0) continue;
        const char* text = GB_G(const char*, 0x140bd5a00 + 0x20 * k);
        void* root = At<void*>(self, 0x40);
        rsi = reinterpret_cast<std::uintptr_t>(root);
        if (text == nullptr) sub_140b99940(Str(0x140bd45d0));  // "basic_string: construction from null is not valid"
        CxxString s;
        StrFromCStr(&s, text);
        StrGuard g{&s};
        void* e = sub_1405e9310(root, &s);
        rsi = (rsi & ~0xFFull) | (e != nullptr ? 1u : 0u);
    }

    void* tbr;
    {
        CxxString s1;
        StrInitN(&s1, "Credits", 7);
        StrGuard g1{&s1};
        void* credits = sub_1405e9310(At<void*>(self, 0x40), &s1);
        CxxString s2;
        StrInitN(&s2, "TextBoxRender", 13);
        StrGuard g2{&s2};
        tbr = sub_1405e98f0(credits, &s2);
    }

    double range;
    const char* status;
    bool ok = false;
    if (static_cast<std::uint8_t>(rsi) == 0) {
        sub_1400f8760(self, 1.0f);
    } else {
        std::uint64_t pos;
        {
            CxxString key;
            sub_140075c40(&key, Str(0x140bd457c), &v50);  // "text"
            StrGuard gk{&key};
            void* var = sub_1405cfad0(P8(tbr, 0x40), &key);
            pos = sub_140a3ac60(reinterpret_cast<CxxString*>(P8(var, 0x20)), Str(0x140bd4608), 0, 0x485);
        }
        sub_1400f8760(self, 1.0f);
        if (pos + 1 != 0) {
            float x6 = by;
            sub_1405faaa0(&v70, At<void*>(self, 0x40));
            if (0.01f > std::fabs(v70.y - by)) {
                sub_1400f8760(self, 0.0f);
                sub_1405faaa0(&v70, At<void*>(self, 0x40));
                range = static_cast<double>(-x6);
                if (0.01f > std::fabs(v70.y)) {
                    status = Str(0x140bd45c0);  // "PASS"
                } else {
                    rsi = 0;
                    status = Str(0x140bd45c5);  // "FAIL"
                }
                ok = true;
            }
        }
    }
    if (!ok) {
        sub_1400f8760(self, 0.0f);
        rsi = 0;
        range = static_cast<double>(-by);
        status = Str(0x140bd45c5);
    }
    sub_140305160(Str(0x140bd4a90), ScreenW(), ScreenH(), status, range);
    return static_cast<std::uint32_t>(rsi);
}

// ---------------------------------------------------------------------------
// 0x1400f8fa0: create a 0x310-byte message (shared_ptr member at +0) and queue it.
std::uint64_t QueueMessage(std::int32_t kind, const Vec2f* pos) {
    void* app = sub_140008d50();
    float y = pos->y;
    float x = pos->x;
    std::uint8_t flag = At<std::uint8_t>(app, 0x1e4);
    std::uint8_t* o = static_cast<std::uint8_t*>(sub_140af2030(0x310));
    std::memset(o, 0, 16);
    std::uint32_t inv = static_cast<std::uint8_t>(flag ^ 1);
    void* cnt;
    try {
        cnt = sub_140af2030(0x18);
    } catch (...) {
        if (At<void*>(o, 8) != nullptr) sub_140001a90(At<void*>(o, 8));
        sub_140af1ff0(o, 0x310);
        throw;
    }
    At<std::uint64_t>(cnt, 0x10) = 0;
    At<std::uint64_t>(cnt, 0x08) = 0x100000001ull;
    At<void*>(o, 0x08) = cnt;
    At<void*>(cnt, 0x00) = GB_G(std::uint8_t*, 0x140d08500) + 0x10;
    // eleven std::string members (+0x50, +0x98, +0xe0, +0x128, +0x170, +0x1b8,
    // +0x200, +0x248, +0x290, +0x2c8, +0x2e8): empty, local buffer.
    static constexpr std::uint16_t kStr[] = {0x50, 0x98, 0xe0, 0x128, 0x170, 0x1b8,
                                             0x200, 0x248, 0x290, 0x2c8, 0x2e8};
    for (std::uint16_t off : kStr) {
        At<void*>(o, off) = o + off + 0x10;
        At<std::uint64_t>(o, off + 8) = 0;
        At<std::uint8_t>(o, off + 0x10) = 0;
    }
    At<std::int32_t>(o, 0x10) = kind;
    At<std::uint32_t>(o, 0x14) = inv;
    At<std::uint32_t>(o, 0x18) = 1;
    At<std::uint64_t>(o, 0x70) = 0;
    At<std::uint32_t>(o, 0x78) = 0;
    At<std::uint64_t>(o, 0xb8) = 0;
    At<std::uint32_t>(o, 0xc0) = 0;
    At<std::uint64_t>(o, 0x100) = 0;
    At<std::uint32_t>(o, 0x108) = 0;
    At<std::uint64_t>(o, 0x148) = 0;
    At<std::uint32_t>(o, 0x150) = 0;
    At<std::uint64_t>(o, 0x190) = 0;
    At<std::uint32_t>(o, 0x198) = 0;
    At<std::uint64_t>(o, 0x1d8) = 0;
    At<std::uint32_t>(o, 0x1e0) = 0;
    At<std::uint64_t>(o, 0x220) = 0;
    At<std::uint32_t>(o, 0x228) = 0;
    At<std::uint64_t>(o, 0x268) = 0;
    At<std::uint32_t>(o, 0x270) = 0;
    At<std::uint64_t>(o, 0x2b0) = 0;
    At<std::uint64_t>(o, 0x2c) = 0;
    At<std::uint64_t>(o, 0x308) = 0;
    At<std::uint32_t>(o, 0x24) = 0;
    std::memset(o + 0x2b8, 0, 16);
    At<float>(o, 0x1c) = x;
    At<float>(o, 0x20) = y;
    if (flag != 0) {
        At<std::uint32_t>(o, 0x2c) = At<std::uint32_t>(sub_140008d50(), 0x1cc);
    } else {
        At<std::uint32_t>(o, 0x2c) = At<std::uint32_t>(sub_140008d50(), 0x1d4);
    }
    return sub_1405d2820(GB_G(void*, 0x140d04a50), o);
}

// ---------------------------------------------------------------------------
// 0x1400f92e0: destroy 15 std::vector members (stride 0x18) in reverse order.
void DestroyVectorArray15(void* self) {
    std::uint8_t* base = static_cast<std::uint8_t*>(self);
    std::uint8_t* it = base + 0x150;
    for (;;) {
        void* p = At<void*>(it, 0);
        if (p != nullptr) {
            sub_140af1ff0(p, static_cast<std::uint64_t>(At<std::uint8_t*>(it, 0x10) - static_cast<std::uint8_t*>(p)));
            if (base == it) return;
        } else if (base == it) {
            return;
        }
        it -= 0x18;
    }
}

}  // namespace gt::ui

GB_HOOK(0x1400efb90, gt::ui::MenuLayoutCheck)
GB_HOOK(0x1400f1a30, gt::ui::SelectButtonEntity)
GB_HOOK(0x1400f39b0, gt::ui::VariantListCtor)
GB_HOOK(0x1400f3bc0, gt::ui::CallOnRenderPos2d)
GB_HOOK(0x1400f5ea0, gt::ui::BackgroundInit)
GB_HOOK(0x1400f6340, gt::ui::BoundMemberInvoke)
GB_HOOK(0x1400f6360, gt::ui::LocalFunctorManager)
GB_HOOK(0x1400f63a0, gt::ui::BoundMemberInvoke2)
GB_HOOK(0x1400f63c0, gt::ui::GetFloat60)
GB_HOOK(0x1400f63d0, gt::ui::FunctorManage24A)
GB_HOOK(0x1400f6460, gt::ui::FunctorManage24B)
GB_HOOK(0x1400f7be0, gt::ui::ScaledCursorLambda)
GB_HOOK(0x1400f7c80, gt::ui::ScaleXByVariantLambda)
GB_HOOK(0x1400f7d20, gt::ui::AdjustHeapA)
GB_HOOK(0x1400f7ed0, gt::ui::AdjustHeapB)
GB_HOOK(0x1400f8080, gt::ui::AdjustHeapC)
GB_HOOK(0x1400f8230, gt::ui::VariantGetRect)
GB_HOOK(0x1400f8280, gt::ui::SetRectRenderBorder)
GB_HOOK(0x1400f84f0, gt::ui::AddBorderRect)
GB_HOOK(0x1400f8760, gt::ui::SetScrollProgress)
GB_HOOK(0x1400f8850, gt::ui::DestroyStringPairVector)
GB_HOOK(0x1400f88e0, gt::ui::AboutLayoutCheck)
GB_HOOK(0x1400f8fa0, gt::ui::QueueMessage)
GB_HOOK(0x1400f92e0, gt::ui::DestroyVectorArray15)
