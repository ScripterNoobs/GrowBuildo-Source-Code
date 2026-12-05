// Batch gt-0065 (work/batches.json index 64): gt-app functions
// 0x1401150e0..0x14011b8c4 of the "Online / named server" login dialog and
// the tankid_password save helpers.  Translated from the disassembly
// (out/cache/text.dis); Hex-Rays (ida-full/140110cd0.c) used as a hint only.
//
//   0x1401150e0  fills 6 std::function objects bound to a variant map
//                (functor = map pointer, manager table 0x140bd9180)
//   0x140115a00  creates a labelled button + "BGRect" border rect entity and
//                connects its OnButtonSelected signal (boost::signals2 slot)
//   0x140116290  forwards "OnInput" (with "pos2d") to the dialog entity
//   0x140116440  entity -> "InputTextRender" component
//   0x1401164d0  returns a copy of the InputTextRender "text" variant string
//   0x1401165d0  creates a "<name>_label" text label + input box entity
//   0x140117010  stores tankid_password (obfuscated, with _chk2 checksum)
//   0x140118140  loads tankid_password (reverses 0x140117010)
//   0x140119480  sets the server name text (input box or cloud_server_name)
//   0x140119590  validates the server name (3-16 [a-z0-9]) and shows errors
//   0x140119a40  layout self-check, logs "Native named-server Online layout"
//   0x14011a840  layout JSON dump (inlined std::ostringstream)
//   0x14011b1f0  / 0x14011b290  centre of an entity -> 0x1405d2c10 / 0x1405d2f40
//   0x14011b330  replaces the dialog root entity
//   0x14011b400  initialises the login variant defaults / password migration
//
// Layouts are opaque (GB_FIELD by observed offset); std::string, Variant and
// std::function are accessed with their GCC/Proton layouts.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

namespace {
// libstdc++ std::__cxx11::string layout (local view).
struct Str {
    char* ptr;
    u64 len;
    union {
        u64 cap;
        char buf[16];
    };
};
static_assert(sizeof(Str) == 0x20);
}  // namespace

extern "C" {
long long strtoll(const char* s, char** end, int base);   // CRT import
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, u64 size);                         // operator delete(void*, size_t)
void sub_140acf650(Str* s);                                     // string::_M_dispose
char* sub_140ad2550(Str* s, u64* cap, u64 old_cap);             // string::_M_create
Str* sub_140ad2390(Str* s, const char* p, u64 n);               // string::_M_append
void sub_140ad2440(void* dst, const Str* src);                  // string::_M_assign
void sub_140ad2260(Str* s, u64 n);                              // string::reserve
void sub_140acf670(Str* s, u64 pos, u64 n1, const char* p, u64 n2);  // string::_M_replace
void sub_1400883a0(Str* s, const char* p, u64 n);               // string::_M_construct<true>
void sub_140075c40(Str* s, const char* p, void* alloc);         // string(const char*, const alloc&)
[[noreturn]] void sub_140b99a30(const char* what);              // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                              // std::__throw_bad_function_call
void sub_140b70b80(void* funcs);                                // ~array<std::function, 6>
void* sub_140aeb180(void* os, const char* p, i64 n);            // __ostream_insert
void* sub_140a8c550(void* os, double v);                        // ostream::_M_insert<double>
void* sub_140a8cca0(void* os, i32 v);                           // ostream::operator<<(int)
void* sub_140a8b4b0(void* os, char c);                          // ostream::put
void sub_140ae79c0(void* ios_base);                             // ios_base::ios_base()
void sub_140ae7a60(void* ios_base);                             // ios_base::~ios_base()
void sub_140ae89c0(void* ios, void* sb);                        // basic_ios::init
void sub_140ace190(void* loc);                                  // locale::locale()
void sub_140ace280(void* loc);                                  // locale::~locale()
void sub_140ae3bf0(void* oss);                                  // ~basic_ostringstream()

// original code
void* sub_140008d50();                                          // GetApp()
void sub_140088ca0(void* sig, void* variant);                   // variant changed signal
void sub_140305160(const char* fmt, ...);                       // LogMsg
void* sub_1405cfad0(void* map, Str* key);                       // VariantDB::GetVar
void* sub_1405cf700(void* map, Str* key, void* def);            // VariantDB::GetVarWithDefault
void sub_140622750(void* variant);                              // ~Variant
void sub_140627e00(void* variant, Str* s);                      // Variant::Set(string)
void* sub_1405e98f0(void* ent, Str* name);                      // Entity::GetComponentByName
void* sub_1405e9310(void* ent, Str* name);                      // Entity::GetEntityByName
void sub_1405e9a20(void* parent, void* child);                  // Entity::AddEntity
void sub_1405ec030(void* ent, Str* fn, void* var, Str* key);    // call entity function
void* sub_1405cff00(void* fmap, Str* name);                     // FunctionDB::GetFunction
void sub_1405fa930(float* out, void* ent);                      // GetSize2DEntity
void sub_1405faaa0(float* out, void* ent);                      // GetPos2DEntity
void sub_1405f2600(void* ent, u32 v, float f);
void sub_1405f29c0(void* ent, i32 v);
u32 sub_1405f3040(void* ent);
void sub_1405c0e40(float* out, float* in, u32 v);
void* sub_14062d8d0(u32 id, void* p);
void* sub_1405f6de0(void* parent, float* rect, u32 color);
void* sub_1405f7ba0(void* parent, Str* name, float a, float b, const char* text, u64 text_len);
void* sub_1405f63c0(void* parent, const char* name, u64 name_len, float a, float b, Str* text);
void* sub_1405f69d0(void* parent, const char* name, u64 name_len, float a, float b, Str* text,
                    float c, i32 d);
float sub_1405c47e0(float v);                                   // iPhoneMapY
float sub_1405c4810(float v);                                   // iPhoneMapX
u8 sub_1405f62e0(void* ent);
void* sub_1405d2c10(void* obj, float x, float y, u8 flag);
void* sub_1405d2f40(void* obj, float x, float y, u8 flag);
void sub_1400fa230();
void sub_140103f10(void* self, void* ent);
void sub_1405f1340(void* ent);
void sub_1405eda80(void* ent, i32 v);
void sub_1405f0550(void* ent);                                  // ~Entity
void* sub_1405f3410(void* ent, i32 a, i32 b, u8 c);
u32 sub_1400eeb70();                                            // current tick (ms)
u8 sub_140621c50();
void sub_140621c60(Str* out);
void sub_140115570(Str* out, Str* in);
void* sub_140116440(void* ent);
void sub_140117010(void* map, Str* pw);
// boost::signals2 / boost::function helpers
void sub_1400ab140(void* src_fn, void* dst_fn);                 // boost::function move-assign
void sub_140001b10(void* slot, void* obj);
void sub_14008b3b0(void* conn, void* sig, void* slot);          // signal::connect
void sub_140001ae0(void* pn);                                   // sp_counted_base::weak_release
void sub_1400040b0(void* slot);                                 // ~slot
void sub_140078310(void* vec);                                  // ~tracked-object vector
void sub_14011caf0();                                           // bound member (address only)
// std::function invokers stored by 0x1401150e0 (address only)
void sub_14011fe70();
void sub_140123890();
void sub_14011fed0();
void sub_140123a10();
void sub_14011fe90();
void sub_14011ff20();
}

namespace gt::ui {

namespace {

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

inline const char* Lit(std::uintptr_t va) { return GB_GP(const char, va); }

constexpr u64 kStrMax = 0x7ffffffffffffffeULL;

// Local std::string with an unwinding guard (_M_dispose on exceptions).
struct LStr {
    Str s;
    LStr() { s.ptr = s.buf; }
    ~LStr() {
        if (s.ptr != s.buf) sub_140acf650(&s);
    }
    LStr(const LStr&) = delete;
    LStr& operator=(const LStr&) = delete;
    // inline _M_dispose as emitted by the original
    void Dispose() {
        if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);
        s.ptr = s.buf;
    }
    // explicit out-of-line _M_dispose call
    void DisposeCall() {
        sub_140acf650(&s);
        s.ptr = s.buf;
    }
};

inline void SetSmall(Str* s, const char* lit, u64 n) {
    s->ptr = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->len = n;
}

// literal of 16+ bytes: _M_create then copy (as the inlined constructor does)
inline void SetBig(Str* s, const char* lit, u64 n) {
    s->ptr = s->buf;
    u64 c = n;
    char* p = sub_140ad2550(s, &c, 0);
    s->ptr = p;
    s->cap = c;
    std::memcpy(p, lit, n);
    p[c] = 0;
    s->len = c;
}

// std::string(const char*) inlined form (strlen + _M_create when > 15)
inline void FromCStr(Str* s, const char* src) {
    s->ptr = s->buf;
    u64 n = std::strlen(src);
    u64 c = n;
    if (n > 15) {
        char* p = sub_140ad2550(s, &c, 0);
        s->ptr = p;
        s->cap = c;
        std::memcpy(p, src, n);
        n = c;
    } else if (n == 1) {
        s->buf[0] = src[0];
    } else if (n != 0) {
        std::memcpy(s->buf, src, n);
    }
    s->ptr[n] = 0;
    s->len = n;
}

// std::string(std::string&&) inlined form
inline void MoveConstruct(Str* d, Str* r) {
    d->ptr = d->buf;
    if (r->ptr != r->buf) {
        d->ptr = r->ptr;
        d->cap = r->cap;
    } else {
        u64 n = r->len + 1;
        for (u64 i = 0; i < n; ++i) d->buf[i] = r->buf[i];
    }
    d->len = r->len;
    r->ptr = r->buf;
    r->buf[0] = 0;
    r->len = 0;
}

// std::string::operator=(std::string&&) inlined form
inline void MoveAssign(Str* d, Str* s) {
    if (s->ptr == s->buf) {
        if (d != s) {
            u64 n = s->len;
            if (n != 0) {
                if (n == 1)
                    d->ptr[0] = s->buf[0];
                else
                    for (u64 i = 0; i < n; ++i) d->ptr[i] = s->buf[i];
            }
            d->len = n;
            d->ptr[n] = 0;
        }
    } else {
        char* old = nullptr;
        u64 old_cap = 0;
        if (d->ptr != d->buf) {
            old = d->ptr;
            old_cap = d->cap;
        }
        d->ptr = s->ptr;
        d->len = s->len;
        d->cap = s->cap;
        if (old != nullptr) {
            s->ptr = old;
            s->cap = old_cap;
        } else {
            s->ptr = s->buf;
        }
    }
    s->len = 0;
    s->ptr[0] = 0;
}

// string::append(p, n) with the inlined _M_check_length
inline void AppendChecked(Str* s, const char* p, u64 n) {
    if (kStrMax - s->len < n) sub_140b99a30(Lit(0x140bd8977));  // "basic_string::append"
    sub_140ad2390(s, p, n);
}

// Proton Variant (0x48): type +0, value +0x10, string +0x20, sig +0x40.
inline void VarSetU32(void* v, u32 x) {
    void* sig = F<void*>(v, 0x40);
    F<i32>(v, 0) = 5;
    F<u32>(v, 0x10) = x;
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
}

// Variant::GetUINT32 (inlined): untyped variants become uint32 0.
inline u32 VarGetU32(void* v) {
    if (F<i32>(v, 0) == 0) {
        F<i32>(v, 0) = 5;
        F<u32>(v, 0x10) = 0;
        void* sig = F<void*>(v, 0x40);
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
    }
    return F<u32>(v, 0x10);
}

// Proton HashString(str, len)
inline u32 HashString(const char* str, i32 len) {
    if (str == nullptr) return 0;
    const u8* n = reinterpret_cast<const u8*>(str);
    u32 acc = 0x55555555;
    if (len == 0) {
        while (*n != 0) {
            acc = ((acc << 5) | (acc >> 27)) + *n;
            ++n;
        }
    } else {
        for (i32 i = 0; i < len; ++i) {
            acc = ((acc << 5) | (acc >> 27)) + *n;
            ++n;
        }
    }
    return acc;
}

using RawFn = gt::enet::RawStdFunction;

inline void FuncDestroy(RawFn* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

struct FuncsGuard {
    RawFn* f;
    bool live = false;
    ~FuncsGuard() {
        if (live) sub_140b70b80(f);
    }
};

// Destroys f[5]..f[0] like the inlined ~array.
inline void FuncsDestroyInline(RawFn* f) {
    for (int i = 5; i >= 0; --i) FuncDestroy(&f[i]);
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1401150e0: six std::function objects whose functor is the variant map.
RawFn* MakeVariantFunctions(RawFn* out, void* map) {
    static_assert(sizeof(RawFn) == 0x20);
    void* const inv[6] = {reinterpret_cast<void*>(&sub_14011fe70), reinterpret_cast<void*>(&sub_140123890),
                          reinterpret_cast<void*>(&sub_14011fed0), reinterpret_cast<void*>(&sub_140123a10),
                          reinterpret_cast<void*>(&sub_14011fe90), reinterpret_cast<void*>(&sub_14011ff20)};
    for (int i = 0; i < 6; ++i) {
        out[i].storage[0] = reinterpret_cast<u64>(map);
        out[i].storage[1] = 0;
        out[i].manager = GB_G(gt::enet::StdFunctionManager, 0x140bd9180 + 8 * i);
        out[i].invoker = inv[i];
    }
    return out;
}

// ---------------------------------------------------------------------------
// 0x140116440: entity -> "InputTextRender" component.
void* GetInputTextRender(void* ent) {
    LStr k;
    SetSmall(&k.s, "InputTextRender", 15);
    void* r = sub_1405e98f0(ent, &k.s);
    k.Dispose();
    return r;
}

// ---------------------------------------------------------------------------
// 0x1401164d0: copy of the InputTextRender "text" variant string.
Str* GetInputText(Str* out, void* ent) {
    char* comp = static_cast<char*>(sub_140116440(ent));
    LStr k;
    SetSmall(&k.s, "text", 4);
    char* var = static_cast<char*>(sub_1405cfad0(comp + 0x40, &k.s));
    u64 n = F<u64>(var, 0x28);
    out->ptr = out->buf;
    const char* src = F<const char*>(var, 0x20);
    u64 c = n;
    if (n > 15) {
        char* p = sub_140ad2550(out, &c, 0);
        out->ptr = p;
        out->cap = c;
        if (c == 0) {
            p[0] = src[0];
            n = c;
        } else if (c + 1 == 0) {
            n = ~0ULL;
        } else {
            std::memcpy(p, src, c + 1);
            n = c;
        }
    } else if (n == 0) {
        out->buf[0] = src[0];
    } else {
        std::memcpy(out->buf, src, n + 1);
    }
    out->len = n;
    k.Dispose();
    return out;
}

// ---------------------------------------------------------------------------
// 0x140116290: input handler of the dialog: forwards "OnInput"/"pos2d".
void DialogOnInput(char* self, char* var) {
    if (F<i32>(var, 0) == 0) {
        void* sig = F<void*>(var, 0x40);
        F<i32>(var, 0) = 1;
        F<u32>(var, 0x10) = 0;
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
    }
    i32 v = static_cast<i32>(F<float>(var, 0x10));
    void* ent = F<void*>(self, 0x38);
    if (v == 1) {
        F<u8>(self, 0xa6) = 0;
        if (ent == nullptr || F<u8>(self, 0xa4) != 0) return;
    } else {
        if (ent == nullptr || F<u8>(self, 0xa4) != 0) return;
        if (v == 2) {
            if (F<u8>(self, 0xa6) == 0) return;
            char* app = static_cast<char*>(sub_140008d50());
            if (F<u8>(F<char*>(app, 0x9b8), 2) == 0) return;
            ent = F<void*>(self, 0x38);
        } else if (v == 0) {
            F<u8>(self, 0xa6) = 1;
        }
    }
    LStr key, fn;
    SetSmall(&key.s, "pos2d", 5);
    SetSmall(&fn.s, "OnInput", 7);
    sub_1405ec030(ent, &fn.s, var, &key.s);
    fn.Dispose();
    key.Dispose();
}

// ---------------------------------------------------------------------------
// 0x140115a00: labelled button with a "BGRect" border and OnButtonSelected.
void* CreateBorderedButton(char* self, const char* name, const char* text, float a4, float a5, u32 a6,
                           float a7) {
    LStr s60;
    FromCStr(&s60.s, text);
    LStr s80;
    FromCStr(&s80.s, name);
    void* ent = sub_1405f7ba0(F<void*>(self, 0x38), &s80.s, a4, a5, s60.s.ptr, s60.s.len);
    s80.Dispose();
    s60.Dispose();
    sub_1405f2600(ent, a6, a7);
    float sz[2];
    sub_1405fa930(sz, ent);
    float h0 = sz[1];
    char* app = static_cast<char*>(sub_140008d50());
    char* rec = static_cast<char*>(sub_14062d8d0(a6, app + 0x2c0));
    float h = static_cast<float>(F<std::int16_t>(rec, 0x12)) * a7;
    float t = static_cast<float>(*GB_G(i32*, 0x140d099b0)) * 20.0f;
    h = h > h0 ? h : h0;
    float k = static_cast<float>(static_cast<i32>(t)) / 768.0f;
    u32 u = sub_1405f3040(ent);
    sz[1] = h;
    float off[2];
    sub_1405c0e40(off, sz, u);
    alignas(16) float rect[4];
    sub_1405faaa0(rect, ent);
    float x0 = (rect[0] - off[0]) - k;
    float y0 = (rect[1] - off[1]) - 0.6f * k;
    float x1 = ((k + k) + sz[0]) + x0;
    float y1 = ((k * 1.8f) + h) + y0;
    rect[0] = x0;
    rect[1] = y0;
    rect[2] = x1;
    rect[3] = y1;
    char* bg = static_cast<char*>(sub_1405f6de0(F<void*>(self, 0x38), rect, 0xccb887ffu));
    SetSmall(&s80.s, "BGRect", 6);
    u64 n = std::strlen(name);
    if (0x7ffffffffffffff8ULL < n) sub_140b99a30(Lit(0x140bd8977));
    Str* r = sub_140ad2390(&s80.s, name, n);
    MoveConstruct(&s60.s, r);
    sub_140ad2440(bg + 0x28, &s60.s);
    s60.Dispose();
    s80.Dispose();
    SetSmall(&s80.s, "RectRender", 10);
    char* rr = static_cast<char*>(sub_1405e98f0(bg, &s80.s));
    s80.Dispose();
    char* db = rr + 0x40;
    SetBig(&s60.s, "bmpBorderFileName", 17);
    void* var = sub_1405cfad0(db, &s60.s);
    SetBig(&s80.s, "game/gui_box_upwhite.rttex", 26);
    sub_140627e00(var, &s80.s);
    s80.Dispose();
    s60.Dispose();
    SetSmall(&s80.s, "borderColor", 11);
    var = sub_1405cfad0(db, &s80.s);
    VarSetU32(var, 0xccb887ffu);
    s80.Dispose();
    sub_1405e9a20(F<void*>(self, 0x38), bg);
    sub_1405f29c0(ent, 0x96);
    LStr s40;
    SetBig(&s40.s, "OnButtonSelected", 16);
    char* fo = static_cast<char*>(sub_1405cff00(static_cast<char*>(ent) + 0x78, &s40.s));

    // boost::signals2 slot(boost::bind(&T::sub_14011caf0, self, _1))
    alignas(16) u64 tmp[4];   // boost::function temp: vtable, functor[3]
    alignas(16) u64 slot[7];  // tracked vector (3), function vtable, storage (3)
    tmp[2] = 0;
    tmp[1] = reinterpret_cast<u64>(&sub_14011caf0);
    tmp[3] = reinterpret_cast<u64>(self);
    tmp[0] = reinterpret_cast<u64>(GB_GP(char, 0x140bd9160)) | 1;
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = 0;
    auto fn_destroy = [](u64* f) {
        u64 vt = f[0];
        if (vt != 0 && (vt & 1) == 0) {
            using Mgr = void (*)(void*, void*, int);
            Mgr m = *reinterpret_cast<Mgr*>(vt & ~1ULL);
            if (m != nullptr) m(&f[1], &f[1], 2);
        }
    };
    try {
        sub_1400ab140(tmp, &slot[3]);
    } catch (...) {
        fn_destroy(tmp);
        fn_destroy(&slot[3]);
        sub_140078310(slot);
        throw;
    }
    fn_destroy(tmp);
    alignas(16) u64 conn[2];
    try {
        sub_140001b10(slot, self);
        sub_14008b3b0(conn, F<void*>(fo, 0x18), slot);
    } catch (...) {
        sub_1400040b0(slot);
        throw;
    }
    if (conn[1] != 0) sub_140001ae0(reinterpret_cast<void*>(conn[1]));
    sub_1400040b0(slot);
    s40.Dispose();
    return ent;
}

// ---------------------------------------------------------------------------
// 0x1401165d0: "<name>_label" text label and the input box.
void* CreateLabelledInput(char* self, const char* name, const char* label, float a4, float a5,
                          const Str* text, i32 max_len, u32 a8, float a9) {
    LStr e0;
    FromCStr(&e0.s, name);
    LStr s60;
    {
        AppendChecked(&e0.s, "_label", 6);
        Str* r = &e0.s;  // _M_append returns *this
        MoveConstruct(&s60.s, r);
    }
    e0.Dispose();
    LStr s80;
    FromCStr(&s80.s, label);
    LStr a0;
    SetBig(&a0.s, "name_input_box_online", 21);
    float y_extra = 0.0f;
    {
        u64 n = a0.s.len;
        if (n == std::strlen(name)) {
            if (n == 0 || std::memcmp(a0.s.ptr, name, n) == 0) y_extra = 2.0f;
        }
    }
    LStr c0;
    SetBig(&e0.s, "name_input_box_online", 21);
    {
        u64 n = e0.s.len;
        bool eq = false;
        if (n == std::strlen(name)) eq = (n == 0 || std::memcmp(e0.s.ptr, name, n) == 0);
        char alloc;
        if (eq)
            sub_140075c40(&c0.s, "name", &alloc);
        else
            sub_1400883a0(&c0.s, s60.s.ptr, s60.s.len);
    }
    y_extra += a5;
    void* lbl = sub_1405f63c0(F<void*>(self, 0x38), c0.s.ptr, c0.s.len, a4, y_extra, &s80.s);
    c0.Dispose();
    e0.Dispose();
    a0.Dispose();
    s80.Dispose();
    sub_1405f2600(lbl, a8, a9);
    i32 sw = *GB_G(i32*, 0x140d099a0);
    sub_1400883a0(&c0.s, text->ptr, text->len);
    float lsz[2];
    sub_1405fa930(lsz, lbl);
    float lw = lsz[0];
    FromCStr(&e0.s, name);
    float bw = static_cast<float>(static_cast<i32>(static_cast<float>(sw) * 280.0f)) * 0.0009765625f;
    void* box = sub_1405f69d0(F<void*>(self, 0x38), e0.s.ptr, e0.s.len, lw + a4, a5, &c0.s, bw, 0);
    e0.Dispose();
    c0.Dispose();
    sub_1405f2600(box, a8, a9);
    char* itr = static_cast<char*>(sub_140116440(box));
    SetSmall(&e0.s, "inputLengthMax", 14);
    void* var = sub_1405cfad0(itr + 0x40, &e0.s);
    VarSetU32(var, static_cast<u32>(max_len));
    e0.Dispose();
    SetBig(&e0.s, "name_input_box_online", 21);
    u64 n = e0.s.len;
    bool eq = false;
    if (n == std::strlen(name)) eq = (n == 0 || std::memcmp(e0.s.ptr, name, n) == 0);
    e0.Dispose();
    if (!eq) {
        char alloc;
        itr = static_cast<char*>(sub_140116440(box));
        sub_140075c40(&e0.s, Lit(0x140bd8998), &alloc);  // "inputType"
        var = sub_1405cfad0(itr + 0x40, &e0.s);
        VarSetU32(var, 3);
        e0.Dispose();
        itr = static_cast<char*>(sub_140116440(box));
        sub_140075c40(&e0.s, Lit(0x140bd89a2), &alloc);  // "filtering"
        var = sub_1405cfad0(itr + 0x40, &e0.s);
        VarSetU32(var, 1);
        e0.Dispose();
    }
    s60.Dispose();
    return box;
}

// ---------------------------------------------------------------------------
// 0x140117010: stores the password under "tankid_password".
void SavePassword(void* map, const Str* password) {
    LStr key;
    key.s.len = 0;
    key.s.buf[0] = 0;
    u8 flag = sub_140621c50();
    {
        LStr tmp;
        sub_140621c60(&tmp.s);
        MoveAssign(&key.s, &tmp.s);
        tmp.Dispose();
    }
    LStr pw;
    sub_1400883a0(&pw.s, password->ptr, password->len);
    LStr name;
    SetSmall(&name.s, "tankid_password", 15);
    alignas(16) RawFn funcs[6];
    FuncsGuard fg{funcs};
    MakeVariantFunctions(funcs, map);
    fg.live = true;
    if (flag != 0) {
        LStr chk2;
        chk2.s.len = 0;
        chk2.s.buf[0] = 0;
        sub_140ad2260(&chk2.s, 20);
        AppendChecked(&chk2.s, name.s.ptr, 15);
        AppendChecked(&chk2.s, "_chk2", 5);
        u32 h = HashString(key.s.ptr, static_cast<i32>(key.s.len));
        i32 sum = 0;
        if (pw.s.len != 0) {
            u32 n = static_cast<u32>(pw.s.len);
            u8* p = reinterpret_cast<u8*>(pw.s.ptr);
            for (u32 i = 0; i < n; ++i) {
                u8 b = static_cast<u8>(p[i] + static_cast<u8>(h + 2 + i));
                p[i] = b;
                sum += static_cast<i32>(b + h + i);
            }
        }
        if (funcs[2].manager == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, Str*, Str*)>(funcs[2].invoker)(&funcs[2], &name.s, &pw.s);
        LStr chk;
        i32 sum_arg = sum;
        if (funcs[4].manager == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, Str*, i32*)>(funcs[4].invoker)(&funcs[4], &chk2.s, &sum_arg);
        const char* np = name.s.ptr;
        u64 nl = name.s.len;
        chk.s.len = 0;
        chk.s.buf[0] = 0;
        sub_140ad2260(&chk.s, nl + 4);
        AppendChecked(&chk.s, np, nl);
        AppendChecked(&chk.s, "_chk", 4);
        if (funcs[5].manager == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, Str*)>(funcs[5].invoker)(&funcs[5], &chk.s);
        chk.Dispose();
        chk2.Dispose();
    } else {
        LStr tmp;
        MoveConstruct(&tmp.s, &pw.s);
        if (tmp.s.len != 0) {
            u32 n = static_cast<u32>(tmp.s.len);
            u8* p = reinterpret_cast<u8*>(tmp.s.ptr);
            for (u32 i = 0; i < n; ++i) p[i] = static_cast<u8>(p[i] + static_cast<u8>(i + 100));
        }
        if (funcs[2].manager == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, Str*, Str*)>(funcs[2].invoker)(&funcs[2], &name.s, &tmp.s);
        tmp.Dispose();
    }
    fg.live = false;
    FuncsDestroyInline(funcs);
    name.Dispose();
    pw.Dispose();
    key.Dispose();
}

// ---------------------------------------------------------------------------
// 0x140118140: loads the password stored by 0x140117010.
Str* LoadPassword(Str* result, void* map) {
    LStr key;
    key.s.len = 0;
    key.s.buf[0] = 0;
    u8 flag = sub_140621c50();
    {
        LStr tmp;
        sub_140621c60(&tmp.s);
        MoveAssign(&key.s, &tmp.s);
        tmp.Dispose();
    }
    LStr name;
    SetSmall(&name.s, "tankid_password", 15);
    alignas(16) RawFn funcs[6];
    FuncsGuard fg{funcs};
    MakeVariantFunctions(funcs, map);
    fg.live = true;
    LStr chk;
    chk.s.len = 0;
    chk.s.buf[0] = 0;
    sub_140ad2260(&chk.s, 19);
    AppendChecked(&chk.s, name.s.ptr, 15);
    AppendChecked(&chk.s, "_chk", 4);
    LStr chk2;
    {
        u64 nl = name.s.len;
        const char* np = name.s.ptr;
        chk2.s.len = 0;
        chk2.s.buf[0] = 0;
        sub_140ad2260(&chk2.s, nl + 5);
        AppendChecked(&chk2.s, np, nl);
        AppendChecked(&chk2.s, "_chk2", 5);
    }
    using HasFn = u8 (*)(void*, Str*);
    using GetStrFn = void (*)(Str*, void*, Str*);
    using GetIntFn = i32 (*)(void*, Str*);
    bool checked = false;
    if (flag != 0) {
        if (funcs[0].manager == nullptr) sub_140b99cb0();
        if (reinterpret_cast<HasFn>(funcs[0].invoker)(&funcs[0], &chk.s) != 0) {
            checked = true;
        } else {
            if (funcs[0].manager == nullptr) sub_140b99cb0();
            if (reinterpret_cast<HasFn>(funcs[0].invoker)(&funcs[0], &chk2.s) != 0) checked = true;
        }
    }
    if (checked) {
        LStr tmp;
        if (funcs[1].manager == nullptr) sub_140b99cb0();
        reinterpret_cast<GetStrFn>(funcs[1].invoker)(&tmp.s, &funcs[1], &name.s);
        if (funcs[0].manager == nullptr) sub_140b99cb0();
        u8 old_fmt = reinterpret_cast<HasFn>(funcs[0].invoker)(&funcs[0], &chk.s);
        u32 h;
        if (old_fmt != 0) {
            i64 v = strtoll(key.s.ptr, nullptr, 10);
            if (v > 0x7fffffffLL)
                h = 0x7fffffffu;
            else if (v < -0x80000000LL)
                h = 0x80000000u;
            else
                h = static_cast<u32>(v);
        } else {
            h = HashString(key.s.ptr, static_cast<i32>(key.s.len));
        }
        i32 sum = 0;
        if (tmp.s.len != 0) {
            u32 n = static_cast<u32>(tmp.s.len);
            u8* p = reinterpret_cast<u8*>(tmp.s.ptr);
            u32 k = static_cast<u32>(-2) - h;
            for (u32 i = 0; i < n; ++i) {
                u8 old = p[i];
                sum += static_cast<i32>(h + old + i);
                p[i] = static_cast<u8>(old + k - i);
            }
        }
        Str* which = old_fmt != 0 ? &chk.s : &chk2.s;
        if (funcs[3].manager == nullptr) sub_140b99cb0();
        i32 stored = reinterpret_cast<GetIntFn>(funcs[3].invoker)(&funcs[3], which);
        result->ptr = result->buf;
        if (stored == sum) {
            sub_1400883a0(result, tmp.s.ptr, tmp.s.len);
        } else {
            result->buf[0] = 0;
            result->len = 0;
        }
        tmp.Dispose();
    } else {
        if (funcs[1].manager == nullptr) sub_140b99cb0();
        reinterpret_cast<GetStrFn>(funcs[1].invoker)(result, &funcs[1], &name.s);
        if (result->len != 0) {
            u32 n = static_cast<u32>(result->len);
            u8* p = reinterpret_cast<u8*>(result->ptr);
            for (u32 i = 0; i < n; ++i) p[i] = static_cast<u8>(p[i] + static_cast<u8>(-100 - static_cast<i32>(i)));
        }
    }
    chk2.Dispose();
    chk.Dispose();
    fg.live = false;
    FuncsDestroyInline(funcs);
    name.Dispose();
    key.Dispose();
    return result;
}

// ---------------------------------------------------------------------------
// 0x140119480: sets the server name text.
void SetServerNameText(char* self, Str* text) {
    LStr k;
    if (F<void*>(self, 0x38) != nullptr) {
        char* itr = static_cast<char*>(sub_140116440(F<void*>(self, 0x40)));
        SetSmall(&k.s, "text", 4);
        void* var = sub_1405cfad0(itr + 0x40, &k.s);
        sub_140627e00(var, text);
    } else {
        void* map = F<void*>(self, 0x28);
        if (map == nullptr) return;
        SetBig(&k.s, "cloud_server_name", 17);
        void* var = sub_1405cfad0(map, &k.s);
        sub_140627e00(var, text);
    }
    k.Dispose();
}

// ---------------------------------------------------------------------------
// 0x140119590: validates the entered server name.
u8 ValidateServerName(char* self) {
    u8 ok = F<u8>(self, 0xf0);
    if (ok == 0) {
        **reinterpret_cast<char**>(self + 0xd0) = 0;
        F<u64>(self, 0xd8) = 0;
        return 1;
    }
    LStr name;
    {
        LStr raw;
        GetInputText(&raw.s, F<void*>(self, 0x40));
        sub_140115570(&name.s, &raw.s);
        raw.Dispose();
    }
    const char* msg = nullptr;
    u64 len = name.s.len;
    if (len - 3 > 0xd) {
        msg = len != 0 ? Lit(0x140bd89e0) : Lit(0x140bd89b8);
    } else {
        const char* p = name.s.ptr;
        const char* e = p + len;
        for (; p != e; ++p) {
            u8 c = static_cast<u8>(*p);
            if (static_cast<u8>(c - 0x61) > 0x19 && static_cast<u8>(c - 0x30) > 9) break;
        }
        if (p != e) msg = Lit(0x140bd89e0);
    }
    char alloc;
    if (msg != nullptr) {
        LStr m, tr, tx;
        sub_140075c40(&m.s, msg, &alloc);
        void* status = F<void*>(self, 0x48);
        sub_140075c40(&tr.s, Lit(0x140bd8a11), &alloc);  // "TextRender"
        char* comp = static_cast<char*>(sub_1405e98f0(status, &tr.s));
        sub_140075c40(&tx.s, Lit(0x140bd8a1c), &alloc);  // "text"
        void* var = sub_1405cfad0(comp + 0x40, &tx.s);
        sub_140627e00(var, &m.s);
        tx.Dispose();
        tr.Dispose();
        m.Dispose();
        ok = 0;
    } else {
        sub_140ad2440(self + 0xd0, &name.s);
        char* itr = static_cast<char*>(sub_140116440(F<void*>(self, 0x40)));
        {
            LStr tx;
            sub_140075c40(&tx.s, Lit(0x140bd8a1c), &alloc);
            void* var = sub_1405cfad0(itr + 0x40, &tx.s);
            sub_140627e00(var, &name.s);
            tx.Dispose();
        }
        void* status = F<void*>(self, 0x48);
        LStr tr, tx, em;
        sub_140075c40(&tr.s, Lit(0x140bd8a11), &alloc);
        char* comp = static_cast<char*>(sub_1405e98f0(status, &tr.s));
        sub_140075c40(&tx.s, Lit(0x140bd8a1c), &alloc);
        void* var = sub_1405cfad0(comp + 0x40, &tx.s);
        sub_140075c40(&em.s, Lit(0x140bd8a21), &alloc);  // ""
        sub_140627e00(var, &em.s);
        em.Dispose();
        tx.Dispose();
        tr.Dispose();
    }
    name.Dispose();
    return ok;
}

// ---------------------------------------------------------------------------
// 0x140119a40: layout self-check of the named-server Online dialog.
namespace {
inline bool Near(float d) { return 0.01 > static_cast<double>(__builtin_fabsf(d)); }

inline float Scale280(const i32* pw) {
    return static_cast<float>(static_cast<i32>(static_cast<float>(*pw) * 280.0f)) * 0.0009765625f;
}

bool LayoutCheckBody(char* self, const i32* pw, const i32* ph) {
    float m40 = sub_1405c47e0(40.0f);
    i32 h0 = *ph;
    float v[2];
    sub_1405fa930(v, F<void*>(self, 0x80));
    float intro_h = v[1];
    float m20 = sub_1405c47e0(20.0f);
    float m88 = sub_1405c47e0(88.0f);
    i32 h1 = *ph;
    float wf = static_cast<float>(*pw);
    sub_1405fa930(v, F<void*>(self, 0x38));
    if (!(wf == v[0])) return false;
    if (!(static_cast<float>(h1) == v[1])) return false;
    char alloc;
    float top;
    float fields_y;
    {
        void* root = F<void*>(self, 0x38);
        float ex = static_cast<float>(
            static_cast<i32>(static_cast<float>(*pw) * 45.0f * 0.0009765625f));
        LStr s;
        sub_140075c40(&s.s, Lit(0x140bd8993), &alloc);  // "name"
        void* e = sub_1405e9310(root, &s.s);
        float p[2];
        sub_1405faaa0(p, e);
        if (!(ex == p[0])) {
            s.DisposeCall();
            return false;
        }
        float t = static_cast<float>(static_cast<i32>(static_cast<float>(h0) * 10.0f / 768.0f));
        top = ((m40 + m40) + t) + intro_h;
        fields_y = m88 + top;
        if (!(2.0f + fields_y == p[1])) {
            s.DisposeCall();
            return false;
        }
        s.DisposeCall();
    }
    {
        float mx = sub_1405c4810(512.0f);
        sub_1405faaa0(v, F<void*>(self, 0x68));
        if (!(mx == v[0])) return false;
        if (!(fields_y == v[1])) return false;
    }
    {
        sub_1405faaa0(v, F<void*>(self, 0x58));
        float d = v[1] - fields_y;
        d = d - sub_1405c47e0(88.0f);
        if (!Near(d)) return false;
    }
    {
        float p[2];
        sub_1405faaa0(p, F<void*>(self, 0x60));
        float d = p[1];
        sub_1405faaa0(v, F<void*>(self, 0x58));
        d = d - v[1];
        d = d - sub_1405c47e0(80.0f);
        if (!Near(d)) return false;
    }
    {
        float my = sub_1405c47e0(630.0f);
        float mx = sub_1405c4810(600.0f);
        sub_1405faaa0(v, F<void*>(self, 0x70));
        if (!(mx == v[0])) return false;
        if (!(my == v[1])) return false;
    }
    {
        float my = sub_1405c47e0(630.0f);
        float mx = sub_1405c4810(100.0f);
        sub_1405faaa0(v, F<void*>(self, 0x78));
        if (!(mx == v[0])) return false;
        if (!(my == v[1])) return false;
    }
    {
        void* e58 = F<void*>(self, 0x58);
        void* e60 = F<void*>(self, 0x60);
        sub_1405fa930(v, F<void*>(self, 0x50));
        if (!(Scale280(pw) == v[0])) return false;
        sub_1405fa930(v, e58);
        if (!(Scale280(pw) == v[0])) return false;
        sub_1405fa930(v, e60);
        if (!(v[0] == Scale280(pw))) return false;
    }
    {
        char* c = static_cast<char*>(sub_140116440(F<void*>(self, 0x50)));
        LStr s50;
        sub_140075c40(&s50.s, Lit(0x140bd8a2c), &alloc);  // "inputLengthMax"
        void* var = sub_1405cfad0(c + 0x40, &s50.s);
        if (VarGetU32(var) != 10) {
            s50.DisposeCall();
            return false;
        }
        c = static_cast<char*>(sub_140116440(F<void*>(self, 0x58)));
        LStr s70;
        sub_140075c40(&s70.s, Lit(0x140bd8a2c), &alloc);
        var = sub_1405cfad0(c + 0x40, &s70.s);
        if (VarGetU32(var) != 64) {
            s70.DisposeCall();
            s50.DisposeCall();
            return false;
        }
        c = static_cast<char*>(sub_140116440(F<void*>(self, 0x60)));
        LStr s90;
        sub_140075c40(&s90.s, Lit(0x140bd8a2c), &alloc);
        var = sub_1405cfad0(c + 0x40, &s90.s);
        if (VarGetU32(var) != 18) {
            s90.DisposeCall();
            s70.DisposeCall();
            s50.DisposeCall();
            return false;
        }
        s90.DisposeCall();
        s70.DisposeCall();
        s50.DisposeCall();
    }
    {
        char* c = static_cast<char*>(sub_140116440(F<void*>(self, 0x60)));
        LStr s90;
        sub_140075c40(&s90.s, Lit(0x140bd8a3b), &alloc);  // "visualStyle"
        void* var = sub_1405cfad0(c + 0x40, &s90.s);
        if (VarGetU32(var) != 1) {
            s90.DisposeCall();
            return false;
        }
        s90.DisposeCall();
    }
    {
        float y = top - m20;
        float p[2];
        sub_1405faaa0(p, F<void*>(self, 0x40));
        if (!Near(p[1] - y)) return false;
    }
    {
        char* c = static_cast<char*>(sub_140116440(F<void*>(self, 0x40)));
        LStr s90;
        sub_140075c40(&s90.s, Lit(0x140bd8a47), &alloc);  // "disabled"
        void* var = sub_1405cfad0(c + 0x40, &s90.s);
        if (VarGetU32(var) != 0) {
            s90.DisposeCall();
            return false;
        }
        s90.DisposeCall();
        c = static_cast<char*>(sub_140116440(F<void*>(self, 0x40)));
        LStr s70;
        sub_140075c40(&s70.s, Lit(0x140bd8a3b), &alloc);  // "visualStyle"
        var = sub_1405cfad0(c + 0x40, &s70.s);
        if (VarGetU32(var) != 0) {
            s70.DisposeCall();
            return false;
        }
        c = static_cast<char*>(sub_140116440(F<void*>(self, 0x40)));
        sub_140075c40(&s90.s, Lit(0x140bd8a2c), &alloc);  // "inputLengthMax"
        var = sub_1405cfad0(c + 0x40, &s90.s);
        if (VarGetU32(var) != 32) {
            s90.DisposeCall();
            s70.DisposeCall();
            return false;
        }
        s90.DisposeCall();
        s70.DisposeCall();
    }
    {
        void* root = F<void*>(self, 0x38);
        LStr s70;
        sub_140075c40(&s70.s, Lit(0x140bd8a50), &alloc);  // "instructions"
        void* e = sub_1405e9310(root, &s70.s);
        float p40[2];
        sub_1405faaa0(p40, e);
        float iy = p40[1];
        root = F<void*>(self, 0x38);
        LStr s90;
        sub_140075c40(&s90.s, Lit(0x140bd8a50), &alloc);
        e = sub_1405e9310(root, &s90.s);
        float p48[2];
        sub_1405fa930(p48, e);
        float bottom = p48[1] + iy;
        float p50[2];
        sub_1405faaa0(p50, F<void*>(self, 0x70));
        float limit = p50[1] - sub_1405c47e0(20.0f);
        s90.DisposeCall();
        s70.DisposeCall();
        if (!(limit > bottom)) return false;
    }
    void* b70 = F<void*>(self, 0x70);
    void* b78 = F<void*>(self, 0x78);
    void* b68 = F<void*>(self, 0x68);
    void* const btns[3] = {b70, b78, b68};
    bool ok = true;
    for (int i = 0; i < 3; ++i) {
        LStr s70, s90;
        sub_140075c40(&s70.s, Lit(0x140bd8a5d), &alloc);  // "Button2D"
        char* comp = static_cast<char*>(sub_1405e98f0(btns[i], &s70.s));
        sub_140075c40(&s90.s, Lit(0x140bd8a66), &alloc);  // "buttonStyle"
        void* var = sub_1405cfad0(comp + 0x40, &s90.s);
        ok = VarGetU32(var) == 0;
        s90.Dispose();
        s70.Dispose();
        if (i < 2 && !ok) return false;
    }
    return ok;
}
}  // namespace

bool OnlineLayoutSelfCheck(char* self) {
    if (F<void*>(self, 0x38) == nullptr) return false;
    const i32* ph = GB_G(i32*, 0x140d099b0);
    const i32* pw = GB_G(i32*, 0x140d099a0);
    bool ok = LayoutCheckBody(self, pw, ph);
    sub_140305160(Lit(0x140bd8a78), *pw, *ph, ok ? Lit(0x140bd8a22) : Lit(0x140bd8a27));
    return ok;
}

// ---------------------------------------------------------------------------
// 0x14011a840: JSON dump of the dialog layout (inlined ostringstream).
namespace {
// operator<<(ostream&, char): insert when width != 0, else put.
inline void* PutChar(void* os, char* c) {
    char* o = static_cast<char*>(os);
    i64 vb = *reinterpret_cast<i64*>(F<char*>(o, 0) - 0x18);
    if (F<i64>(o, vb + 0x10) != 0)
        sub_140aeb180(os, c, 1);
    else
        sub_140a8b4b0(os, *c);
    return os;
}
}  // namespace

Str* LayoutJson(Str* result, char* self) {
    if (F<void*>(self, 0x38) == nullptr) {
        char alloc;
        sub_140075c40(result, Lit(0x140bd8aaf), &alloc);  // "{}"
        return result;
    }
    // std::__cxx11::ostringstream: ostream +0, stringbuf +8, basic_ios +0x70
    alignas(16) char o[0x178];
    char* ios = o + 0x70;
    u64 vt_oss = reinterpret_cast<u64>(GB_G(char*, 0x140d08cf0) + 0x18);
    u64 vt_sb = reinterpret_cast<u64>(GB_G(char*, 0x140d08f30) + 0x10);
    sub_140ae79c0(ios);
    F<u64>(o, 0x158) = 0;
    F<u64>(o, 0x160) = 0;
    F<u64>(o, 0x168) = 0;
    F<u64>(o, 0x170) = 0;
    F<char*>(o, 0x70) = GB_G(char*, 0x140d092a0) + 0x10;
    F<u16>(o, 0x150) = 0;
    char** vtt = GB_G(char**, 0x140d07dd0);
    F<u64>(o, 0x148) = 0;
    char* vtt1 = vtt[1];
    char* vtt2 = vtt[2];
    F<char*>(o, 0) = vtt1;
    i64 vb = *reinterpret_cast<i64*>(vtt1 - 0x18);
    F<char*>(o, vb) = vtt2;
    sub_140ae89c0(o + vb, nullptr);
    F<u64>(o, 0) = vt_oss;
    F<u64>(o, 8) = vt_sb;
    F<char*>(o, 0x70) = GB_G(char*, 0x140d08cf0) + 0x40;
    for (int i = 0x10; i < 0x40; i += 8) F<u64>(o, i) = 0;
    sub_140ace190(o + 0x40);
    char* vt_strbuf = GB_G(char*, 0x140d08cc0);
    F<u32>(o, 0x48) = 0x10;
    F<char*>(o, 8) = vt_strbuf + 0x10;
    F<u8>(o, 0x60) = 0;
    F<char*>(o, 0x50) = o + 0x60;
    F<u64>(o, 0x58) = 0;
    sub_140ae89c0(ios, o + 8);

    try {
        char alloc;
        float a[2];
        sub_140aeb180(o, "{\"elapsed_ms\":", 14);
        u32 now = sub_1400eeb70();
        void* os = sub_140a8cca0(o, static_cast<i32>(now - F<u32>(self, 0x88)));
        sub_140aeb180(os, ",\"root_x\":", 10);
        sub_1405faaa0(a, F<void*>(self, 0x38));
        os = sub_140a8c550(os, static_cast<double>(a[0]));
        sub_140aeb180(os, ",\"intro_height\":", 16);
        sub_1405fa930(a, F<void*>(self, 0x80));
        os = sub_140a8c550(os, static_cast<double>(a[1]));
        sub_140aeb180(os, ",\"growid_checked\":", 18);
        if (sub_1405f62e0(F<void*>(self, 0x68)) != 0)
            sub_140aeb180(os, "true", 4);
        else
            sub_140aeb180(os, "false", 5);
        sub_140aeb180(os, ",\"fields\":[", 11);
        void* fields[3] = {F<void*>(self, 0x50), F<void*>(self, 0x58), F<void*>(self, 0x60)};
        for (u64 i = 0; i != 3; ++i) {
            void* f = fields[i];
            if (i != 0) {
                char comma = ',';
                PutChar(o, &comma);
            }
            float p[2];
            sub_1405faaa0(p, f);
            sub_140aeb180(o, "{\"x\":", 5);
            void* s = sub_140a8c550(o, static_cast<double>(p[0]));
            sub_140aeb180(s, ",\"y\":", 5);
            s = sub_140a8c550(s, static_cast<double>(p[1]));
            sub_140aeb180(s, ",\"width\":", 9);
            float z[2];
            sub_1405fa930(z, f);
            s = sub_140a8c550(s, static_cast<double>(z[0]));
            sub_140aeb180(s, ",\"disabled\":", 12);
            char* c = static_cast<char*>(sub_140116440(f));
            LStr k;
            SetSmall(&k.s, "disabled", 8);
            void* var = sub_1405cfad0(c + 0x40, &k.s);
            u32 dv = VarGetU32(var);
            void* r = sub_140a8cca0(s, static_cast<i32>(dv));
            char brace = '}';
            PutChar(r, &brace);
            k.Dispose();
        }
        float p[2];
        sub_1405faaa0(p, F<void*>(self, 0x40));
        sub_140aeb180(o, "],\"server_field\":{\"x\":", 22);
        void* s = sub_140a8c550(o, static_cast<double>(p[0]));
        sub_140aeb180(s, ",\"y\":", 5);
        s = sub_140a8c550(s, static_cast<double>(p[1]));
        sub_140aeb180(s, ",\"width\":", 9);
        float z[2];
        sub_1405fa930(z, F<void*>(self, 0x40));
        s = sub_140a8c550(s, static_cast<double>(z[0]));
        sub_140aeb180(s, ",\"disabled\":", 12);
        LStr k80, ka0;
        {
            char* c = static_cast<char*>(sub_140116440(F<void*>(self, 0x40)));
            sub_140075c40(&k80.s, Lit(0x140bd8a47), &alloc);  // "disabled"
            void* var = sub_1405cfad0(c + 0x40, &k80.s);
            s = sub_140a8cca0(s, static_cast<i32>(VarGetU32(var)));
        }
        sub_140aeb180(s, ",\"masked\":", 10);
        {
            char* c = static_cast<char*>(sub_140116440(F<void*>(self, 0x40)));
            sub_140075c40(&ka0.s, Lit(0x140bd8a3b), &alloc);  // "visualStyle"
            void* var = sub_1405cfad0(c + 0x40, &ka0.s);
            s = sub_140a8cca0(s, static_cast<i32>(VarGetU32(var)));
        }
        sub_140aeb180(s, "},\"back_x\":", 11);
        float b[2];
        sub_1405faaa0(b, F<void*>(self, 0x78));
        s = sub_140a8c550(s, static_cast<double>(b[0]));
        sub_140aeb180(s, ",\"connect_x\":", 13);
        float c2[2];
        sub_1405faaa0(c2, F<void*>(self, 0x70));
        s = sub_140a8c550(s, static_cast<double>(c2[0]));
        sub_140aeb180(s, ",\"buttons_y\":", 13);
        float y[2];
        sub_1405faaa0(y, F<void*>(self, 0x78));
        s = sub_140a8c550(s, static_cast<double>(y[1]));
        char brace = '}';
        PutChar(s, &brace);
        ka0.Dispose();
        k80.Dispose();
    } catch (...) {
        sub_140ae3bf0(o);
        throw;
    }

    // result = oss.str()
    result->ptr = result->buf;
    result->buf[0] = 0;
    result->len = 0;
    try {
        char* pptr = F<char*>(o, 0x30);
        if (pptr != nullptr) {
            char* egptr = F<char*>(o, 0x20);
            char* pbase = F<char*>(o, 0x28);
            char* hi = pptr;
            if (egptr >= pptr) hi = egptr;
            if (egptr == nullptr) hi = pptr;
            sub_140acf670(result, 0, 0, pbase, static_cast<u64>(hi - pbase));
        } else {
            sub_140ad2440(result, reinterpret_cast<Str*>(o + 0x50));
        }
    } catch (...) {
        sub_140acf650(result);
        sub_140ae3bf0(o);
        throw;
    }

    // ~ostringstream (inlined)
    F<char*>(o, 0) = GB_G(char*, 0x140d08cf0) + 0x18;
    F<char*>(o, 0x70) = GB_G(char*, 0x140d08cf0) + 0x40;
    {
        char* sp = F<char*>(o, 0x50);
        if (sp != o + 0x60) sub_140af1ff0(sp, F<u64>(o, 0x60) + 1);
    }
    F<char*>(o, 8) = GB_G(char*, 0x140d08f30) + 0x10;
    sub_140ace280(o + 0x40);
    F<char*>(o, 0) = vtt1;
    F<char*>(o, *reinterpret_cast<i64*>(vtt1 - 0x18)) = vtt2;
    F<char*>(o, 0x70) = GB_G(char*, 0x140d092a0) + 0x10;
    sub_140ae7a60(ios);
    return result;
}

// ---------------------------------------------------------------------------
// 0x14011b1f0 / 0x14011b290: entity centre (pos + size * 0.5).
void* EntityCenterA(void* ent) {
    float sz[2];
    sub_1405fa930(sz, ent);
    float y = sz[1] * 0.5f;
    float x = 0.5f * sz[0];
    float p[2];
    sub_1405faaa0(p, ent);
    y = y + p[1];
    x = x + p[0];
    char* app = static_cast<char*>(sub_140008d50());
    u8 f = static_cast<u8>(F<u8>(app, 0x1e4) ^ 1);
    return sub_1405d2c10(GB_G(void*, 0x140d04a50), x, y, f);
}

void* EntityCenterB(void* ent) {
    float sz[2];
    sub_1405fa930(sz, ent);
    float y = sz[1] * 0.5f;
    float x = 0.5f * sz[0];
    float p[2];
    sub_1405faaa0(p, ent);
    y = y + p[1];
    x = x + p[0];
    char* app = static_cast<char*>(sub_140008d50());
    u8 f = static_cast<u8>(F<u8>(app, 0x1e4) ^ 1);
    return sub_1405d2f40(GB_G(void*, 0x140d04a50), x, y, f);
}

// ---------------------------------------------------------------------------
// 0x14011b330: replaces the dialog root entity.
void* ReplaceDialogRoot(char* self) {
    sub_1400fa230();
    sub_140103f10(self, F<void*>(self, 0x178));
    sub_1405f1340(F<void*>(self, 0x178));
    sub_1405eda80(F<void*>(self, 0x178), 0);
    void* cur = F<void*>(self, 0x178);
    void* old = F<void*>(self, 0x180);
    F<void*>(self, 0x178) = nullptr;
    F<void*>(self, 0x180) = cur;
    if (old != nullptr) {
        sub_1405f0550(old);
        sub_140af1ff0(old, 0xf8);
    }
    char* app = static_cast<char*>(sub_140008d50());
    char* app2 = static_cast<char*>(sub_140008d50());
    u32 v = F<u8>(app2, 0x1e4) != 0 ? F<u32>(app, 0x1cc) : F<u32>(app, 0x1d4);
    F<u32>(self, 0x570) = v;
    char* app3 = static_cast<char*>(sub_140008d50());
    return sub_1405f3410(F<void*>(self, 0x168), 1, 100, static_cast<u8>(F<u8>(app3, 0x1e4) ^ 1));
}

// ---------------------------------------------------------------------------
// 0x14011b400: login variant defaults and the password format migration.
void InitLoginVariants(char* self, void* map) {
    alignas(16) char var[0x48];
    LStr k;
    F<void*>(self, 0x28) = map;
    F<char*>(var, 0x20) = var + 0x30;
    F<u8>(var, 0x30) = 0;
    F<u64>(var, 0x28) = 0;
    F<u64>(var, 0x40) = 0;
    F<i32>(var, 0) = 5;
    F<u32>(var, 0x10) = 0;
    SetSmall(&k.s, "tankid_checkbox", 15);
    bool var_live = true;
    struct VarGuard {
        char* v;
        bool* live;
        ~VarGuard() {
            if (*live) sub_140622750(v);
        }
    } vg{var, &var_live};
    sub_1405cf700(map, &k.s, var);
    k.Dispose();
    var_live = false;
    sub_140622750(var);

    LStr e;
    e.s.buf[0] = 0;
    void* m = F<void*>(self, 0x28);
    e.s.len = 0;
    F<char*>(var, 0x20) = var + 0x30;
    F<u8>(var, 0x30) = 0;
    F<u64>(var, 0x28) = 0;
    F<i32>(var, 0) = 0;
    F<u64>(var, 0x40) = 0;
    var_live = true;
    sub_140627e00(var, &e.s);
    SetSmall(&k.s, "tankid_name", 11);
    sub_1405cf700(m, &k.s, var);
    k.Dispose();
    var_live = false;
    sub_140622750(var);
    e.Dispose();

    e.s.ptr = e.s.buf;
    m = F<void*>(self, 0x28);
    e.s.buf[0] = 0;
    e.s.len = 0;
    F<char*>(var, 0x20) = var + 0x30;
    F<u8>(var, 0x30) = 0;
    F<u64>(var, 0x28) = 0;
    F<i32>(var, 0) = 0;
    F<u64>(var, 0x40) = 0;
    var_live = true;
    sub_140627e00(var, &e.s);
    SetBig(&k.s, "cloud_server_name", 17);
    sub_1405cf700(m, &k.s, var);
    k.Dispose();
    var_live = false;
    sub_140622750(var);
    e.Dispose();

    m = F<void*>(self, 0x28);
    F<char*>(var, 0x20) = var + 0x30;
    F<u8>(var, 0x30) = 0;
    F<u64>(var, 0x28) = 0;
    F<u64>(var, 0x40) = 0;
    F<i32>(var, 0) = 5;
    F<u32>(var, 0x10) = 0;
    SetSmall(&k.s, "pass_update", 11);
    var_live = true;
    void* pu = sub_1405cf700(m, &k.s, var);
    u32 updated = VarGetU32(pu);
    k.Dispose();
    var_live = false;
    sub_140622750(var);
    if (updated != 0) return;

    char alloc;
    {
        m = F<void*>(self, 0x28);
        LStr t;
        sub_140075c40(&t.s, Lit(0x140bd8b69), &alloc);  // "tankid_password"
        char* pv = static_cast<char*>(sub_1405cfad0(m, &t.s));
        sub_140117010(F<void*>(self, 0x28), reinterpret_cast<Str*>(pv + 0x20));
        t.Dispose();
    }
    {
        m = F<void*>(self, 0x28);
        LStr t;
        sub_140075c40(&t.s, Lit(0x140bd8b79), &alloc);  // "pass_update"
        void* v = sub_1405cfad0(m, &t.s);
        VarSetU32(v, 1);
        t.Dispose();
    }
}

}  // namespace gt::ui

GB_HOOK(0x1401150e0, gt::ui::MakeVariantFunctions)
GB_HOOK(0x140115a00, gt::ui::CreateBorderedButton)
GB_HOOK(0x140116290, gt::ui::DialogOnInput)
GB_HOOK(0x140116440, gt::ui::GetInputTextRender)
GB_HOOK(0x1401164d0, gt::ui::GetInputText)
GB_HOOK(0x1401165d0, gt::ui::CreateLabelledInput)
GB_HOOK(0x140117010, gt::ui::SavePassword)
GB_HOOK(0x140118140, gt::ui::LoadPassword)
GB_HOOK(0x140119480, gt::ui::SetServerNameText)
GB_HOOK(0x140119590, gt::ui::ValidateServerName)
GB_HOOK(0x140119a40, gt::ui::OnlineLayoutSelfCheck)
GB_HOOK(0x14011a840, gt::ui::LayoutJson)
GB_HOOK(0x14011b1f0, gt::ui::EntityCenterA)
GB_HOOK(0x14011b290, gt::ui::EntityCenterB)
GB_HOOK(0x14011b330, gt::ui::ReplaceDialogRoot)
GB_HOOK(0x14011b400, gt::ui::InitLoginVariants)
