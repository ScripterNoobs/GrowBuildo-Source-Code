// Batch gt-0352 (work/batches.json index 351): 0x14058f2f0 .. 0x140590dab.
//
//   0x14058f2f0  lambda of gt::ClientLuaDialogRenderComponent: locks the
//                component's weak_ptr, takes the pending image token of record
//                [index] (owner+0x200, stride 0xb0), re-queries the record
//                (0x140580620) and hands the image to the std::function at
//                owner+0x1b8; std::exception / anything else is reported via
//                0x1405803e0 ("nonstandard native dialog image failure").
//   0x14058f4c0  gt::ClientLuaDialogRenderComponent::~ClientLuaDialogRenderComponent (D1)
//   0x14058f6f0  gt::ClientLuaDialogRenderComponent::~ClientLuaDialogRenderComponent (D0, 0x248 bytes)
//                (RTTI N2gt30ClientLuaDialogRenderComponentE, vtable 0x140c84198,
//                 slots 0/1 = D1/D0; base EntityComponent dtor 0x1405ed160)
//   0x14058f930  copy of the "text" variant of LuaNativeFixture's
//                "txtStatus" -> "TextRender" component
//   0x14058fa80  builds the "LuaNativeFixture" entity with the "txtStatus"
//                label "Native status" (unique_ptr<Entity> result)
//   0x14058fcb0  "OnRender" on an entity with VariantList{vec2(0,0)}
//   0x140590060  renders the fixture with a given glyph-snapping flag
//                (app+0x9f0) and reads back up to 512x128 RGBA pixels of the
//                GL viewport into a std::vector<unsigned char>
//   0x140590220  synthetic touch-down at (x, y): app+0x9b8 input state, then
//                "OnInput" VariantList{1:0.0f, 3:vec2, 5:0}
//   0x1405907f0  synthetic touch-up at (x, y): same with float 1.0f
//
// Translated from rebuild-asm/text/chunks/140585110.asm (lines 8379..9700),
// Hex-Rays only as a guide; landing pads from the LSDA
// (gb-analysis-scratch/b258/lsda.py) and the asm cleanup blocks.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

#include "../../include_pending/batch_351_types.hpp"

// catch (const std::exception&): same linkonce replica of
// __cxxabiv1::__class_type_info's vtable as src/gt/testharness/gt-0239.cpp
// (slots point at the ORIGINAL members, original vtable at 0x140d10e70);
// libsupc++ compares type_info by name, so the handler matches the original
// std::exception typeinfo used by the original LSDA of 0x14058f2f0.
__asm__(".section .rdata$_ZTVN10__cxxabiv117__class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv117__class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv117__class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c5d0\n"   // typeinfo for __cxxabiv1::__class_type_info
        ".quad gb_image_base + 0xa26bc0\n"   // ~__class_type_info (D1)
        ".quad gb_image_base + 0xa26b90\n"   // ~__class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __do_catch
        ".quad gb_image_base + 0xa29440\n"   // __do_upcast(const __class_type_info*, void**)
        ".quad gb_image_base + 0xa29410\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa294d0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa29550\n"   // __do_find_public_src
        ".text\n");

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call
void sub_140abd5c0(void* exc, const char* what);                      // std::runtime_error(const char*)
void sub_140abd840(void* exc);                                        // ~runtime_error()
void sub_140077ce0(void* ctrl);              // _Sp_counted_base::_M_release_last_use_cold
void sub_140acf650(void* str);               // string::_M_dispose
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140ad2440(void* dst, const void* src);                       // string::_M_assign
void sub_1400883a0(void* str, const char* p, std::uint64_t n);        // string::_M_construct(p, p + n)

// game / Proton
void* sub_140008d50();                                                // GetApp
bool sub_140580620(void* owner, std::uint64_t index, void* out);      // query dialog image record
void sub_1405803e0(void* owner, const char* what);                    // report image failure
void sub_1402bbac0(void* p);
void sub_1405ed160(void* comp);                                       // EntityComponent::~EntityComponent
void* sub_1405e9310(void* ent, void* name);                           // entity by name
void* sub_1405e98f0(void* ent, void* name);                           // component by name
void* sub_1405cfad0(void* vardb, void* name);                         // VariantDB::GetVar
void sub_1405ea620(void* ent, void* name);                            // Entity::Entity(std::string)
void* sub_1405f63c0(void* parent, const char* name, std::uint64_t name_len, float x, float y,
                    void* text);                                      // create text label
void sub_1405f2600(void* ent, int a, float b);
void sub_140088ca0(void* sig, void* variant);                         // fire Variant changed signal
void sub_14007d7e0(void* holder);                                     // unique_ptr<Entity> dtor
void sub_140622750(void* variant);                                    // Variant destructor
void sub_1405ec2b0(void* ent, void* fn, void* vlist, void* var);
void sub_1405ebdf0(void* ent, void* fn, void* vlist, void* var);
void sub_14008d190(void* sig, void* vlist);                           // signal(VariantList*)
void sub_1405e3160();
void sub_1405c4ab0();
void sub_14058fcb0(void* ent);                                        // converted below
}

namespace gt::dialogs {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;
using gt::inventory::CxxString;
using b351::ProtonVariant;
using b351::VariantList8;
using b351::VecU8;

// std::string with SSO contents (n < 16), as the original builds it inline.
inline void InitSso(CxxString& s, const char* text, u64 n) {
    s.ptr = s.buf;
    std::memcpy(s.buf, text, n);
    s.buf[n] = 0;
    s.length = n;
}
// inline ~basic_string on the normal path
inline void DisposeInline(CxxString& s) {
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.capacity + 1);
}

// Cleanup on unwind only (the original landing pads call _M_dispose).
struct StrPad {
    CxxString* s;
    bool armed;
    ~StrPad() {
        if (armed) sub_140acf650(s);
    }
};
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// Variant default constructor as inlined (type, string, signal only).
inline void InitVariantEmpty(ProtonVariant& v, i32 type) {
    v.type = type;
    v.str.ptr = v.str.buf;
    v.str.length = 0;
    v.str.buf[0] = 0;
    v.sig = nullptr;
}
// Variant::Set(const Variant&) as inlined: m_type, m_pVoid, m_var, m_string,
// then the changed signal.
inline void AssignVariant(ProtonVariant& d, const ProtonVariant& s) {
    d.type = s.type;
    std::memcpy(&d.pvoid, &s.pvoid, sizeof(d.pvoid));
    std::memcpy(d.var, s.var, sizeof(d.var));
    sub_140ad2440(&d.str, &s.str);
    if (d.sig != nullptr) sub_140088ca0(GB_FIELD(void*, d.sig, 0x8), &d);
}
// ~Variant with an armed flag (normal path destroys explicitly).
struct VarPad {
    ProtonVariant* v;
    bool armed;
    ~VarPad() {
        if (armed) sub_140622750(v);
    }
};
// ~VariantList: back to front.
struct ListPad {
    VariantList8* l;
    ~ListPad() {
        ProtonVariant* p = &l->v[8];
        do {
            --p;
            sub_140622750(p);
        } while (p != &l->v[0]);
    }
};
inline void InitList(VariantList8& l) {
    for (int i = 0; i < 8; ++i) InitVariantEmpty(l.v[i], 0);
}

// shared_ptr<T>::~shared_ptr on control block c (libstdc++ _M_release).
inline void ReleaseShared(u8* c) {
    u64* both = reinterpret_cast<u64*>(c + 0x8);
    if (__atomic_load_n(both, __ATOMIC_ACQUIRE) == 0x100000001ull) {
        __atomic_store_n(both, 0, __ATOMIC_RELAXED);
        GB_VCALL(void(void*), c, 0x10)(c);  // _M_dispose
        GB_VCALL(void(void*), c, 0x18)(c);  // _M_destroy
    } else if (__atomic_sub_fetch(reinterpret_cast<i32*>(c + 0x8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(c);
    }
}

// Shared body of both destructors (everything up to the base destructor).
inline void DestroyMembers(u8* self) {
    u8* end = GB_FIELD(u8*, self, 0x208);
    u8* rec = GB_FIELD(u8*, self, 0x200);
    GB_FIELD(u8*, self, 0x0) = GB_G(u8*, 0x140d08230) + 0x10;  // vtable 0x140c84198 + 0x10
    if (end != rec) {
        // std::vector of 0x68-byte records: {vector<string> +0x00,
        // vector +0x18, string +0x30}
        do {
            CxxString& s30 = GB_FIELD(CxxString, rec, 0x30);
            if (s30.ptr != s30.buf) sub_140af1ff0(s30.ptr, s30.capacity + 1);
            u8* v18 = GB_FIELD(u8*, rec, 0x18);
            if (v18 != nullptr) sub_140af1ff0(v18, static_cast<u64>(GB_FIELD(u8*, rec, 0x28) - v18));
            u8* sEnd = GB_FIELD(u8*, rec, 0x8);
            u8* s = GB_FIELD(u8*, rec, 0x0);
            if (sEnd != s) {
                do {
                    CxxString& str = *reinterpret_cast<CxxString*>(s);
                    if (str.ptr != str.buf) sub_140af1ff0(str.ptr, str.capacity + 1);
                    s += 0x20;
                } while (sEnd != s);
                s = GB_FIELD(u8*, rec, 0x0);
            }
            if (s != nullptr) {
                u8* cap = GB_FIELD(u8*, rec, 0x10);
                rec += 0x68;
                sub_140af1ff0(s, static_cast<u64>(cap - s));
            } else {
                rec += 0x68;
            }
        } while (end != rec);
        rec = GB_FIELD(u8*, self, 0x200);
    }
    if (rec != nullptr) sub_140af1ff0(rec, static_cast<u64>(GB_FIELD(u8*, self, 0x210) - rec));

    u8* ctrl = GB_FIELD(u8*, self, 0x1f8);  // shared_ptr control block
    if (ctrl != nullptr) ReleaseShared(ctrl);

    sub_1402bbac0(self + 0x1d8);
    {
        CxxString& s = GB_FIELD(CxxString, self, 0x178);
        if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.capacity + 1);
    }
    {
        CxxString& s = GB_FIELD(CxxString, self, 0x158);
        if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.capacity + 1);
    }
    sub_1402bbac0(self + 0x100);
    {
        CxxString& s = GB_FIELD(CxxString, self, 0xd8);
        if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.capacity + 1);
    }
    {
        CxxString& s = GB_FIELD(CxxString, self, 0xb8);
        if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.capacity + 1);
    }
    u8* weak = GB_FIELD(u8*, self, 0xa0);  // weak_ptr control block
    if (weak != nullptr && __atomic_sub_fetch(reinterpret_cast<i32*>(weak + 0xc), 1, __ATOMIC_ACQ_REL) == 0)
        GB_VCALL(void(void*), weak, 0x18)(weak);  // _M_destroy
}

// Synthetic touch helper shared by 0x140590220 / 0x1405907f0 after the input
// state update: VariantList{float(type 1) msg, vec2(x, y), uint32 0}.
}  // namespace

// ---------------------------------------------------------------------------
// 0x14058f2f0
void sub_14058f2f0(b351::DialogImageClosure* c, void* image) {
    u8* ctrl = c->ctrl;
    if (ctrl == nullptr) return;
    i32* use = reinterpret_cast<i32*>(ctrl + 0x8);
    i32 cur = __atomic_load_n(use, __ATOMIC_RELAXED);
    for (;;) {
        if (cur == 0) return;
        if (__atomic_compare_exchange_n(use, &cur, cur + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) break;
    }
    if (cur == 0x7fffffff) __builtin_trap();  // ud2

    if (__atomic_load_n(use, __ATOMIC_RELAXED) != 0) {
        u8* owner = c->owner;
        if (owner != nullptr) {
            u8* rec = GB_FIELD(u8*, owner, 0x200) + c->index * 0xb0;
            u64 token = GB_FIELD(u64, rec, 0xa0);
            GB_FIELD(u64, rec, 0xa0) = 0;
            alignas(16) u8 info[0xa0];
            std::memset(info, 0, sizeof(info));
            if (image != nullptr && GB_FIELD(u64, rec, 0x90) != 0 && token != 0) {
                try {
                    if (sub_140580620(owner, c->index, info) && token == GB_FIELD(u64, info, 0x50)) {
                        void* arg = image;
                        if (GB_FIELD(void*, owner, 0x1c8) == nullptr) sub_140b99cb0();
                        using InvokeFn = void (*)(void*, void**);
                        GB_FIELD(InvokeFn, owner, 0x1d0)(owner + 0x1b8, &arg);
                    }
                } catch (const std::exception& e) {
                    sub_1405803e0(owner, e.what());
                } catch (...) {
                    // "nonstandard native dialog image failure"
                    sub_1405803e0(owner, GB_GP(const char, 0x140c844e8));
                }
            }
        }
    }
    ReleaseShared(ctrl);
}

// 0x14058f4c0: ~ClientLuaDialogRenderComponent (complete object)
void ClientLuaDialogRenderComponent_D1(u8* self) {
    DestroyMembers(self);
    sub_1405ed160(self);
}

// 0x14058f6f0: ~ClientLuaDialogRenderComponent (deleting)
void ClientLuaDialogRenderComponent_D0(u8* self) {
    DestroyMembers(self);
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x248);
}

// ---------------------------------------------------------------------------
// 0x14058f930: std::string result = fixture "txtStatus"/"TextRender" var "text"
CxxString* sub_14058f930(CxxString* result, void* fixture) {
    CxxString n1;
    InitSso(n1, "txtStatus", 9);
    StrPad p1{&n1, true};
    void* child = sub_1405e9310(fixture, &n1);
    CxxString n2;
    InitSso(n2, "TextRender", 10);
    StrPad p2{&n2, true};
    u8* comp = static_cast<u8*>(sub_1405e98f0(child, &n2));
    CxxString n3;
    InitSso(n3, "text", 4);
    StrPad p3{&n3, true};
    u8* var = static_cast<u8*>(sub_1405cfad0(comp + 0x40, &n3));
    u64 len = GB_FIELD(u64, var, 0x28);
    result->ptr = result->buf;
    sub_1400883a0(result, GB_FIELD(const char*, var, 0x20), len);
    p3.armed = false;
    DisposeInline(n3);
    p2.armed = false;
    DisposeInline(n2);
    p1.armed = false;
    DisposeInline(n1);
    return result;
}

// ---------------------------------------------------------------------------
// 0x14058fa80: unique_ptr<Entity> result = "LuaNativeFixture" with label
void** sub_14058fa80(void** result) {
    u8* ent = static_cast<u8*>(sub_140af2030(0xf8));
    CxxString name;
    name.ptr = name.buf;
    {
        // landing pad: _M_dispose(name), operator delete(ent, 0xf8)
        struct EntPad {
            CxxString* s;
            u8* e;
            bool armed;
            ~EntPad() {
                if (armed) {
                    sub_140acf650(s);
                    sub_140af1ff0(e, 0xf8);
                }
            }
        } pad{&name, ent, true};
        u64 cap = 0x10;
        char* p = static_cast<char*>(sub_140ad2550(&name, &cap, 0));
        name.ptr = p;
        name.capacity = cap;
        std::memcpy(p, GB_GP(const char, 0x140c857e0), 16);  // "LuaNativeFixture"
        u64 n = cap;
        name.ptr[n] = 0;
        name.length = n;
        sub_1405ea620(ent, &name);
        pad.armed = false;
    }
    *result = ent;
    DisposeInline(name);

    struct UniqPad {
        void** holder;
        bool armed;
        ~UniqPad() {
            if (armed) sub_14007d7e0(holder);
        }
    } up{result, true};

    void* label;
    {
        CxxString text;
        InitSso(text, "Native status", 13);
        StrPad pt{&text, true};
        CxxString id;
        InitSso(id, "txtStatus", 9);
        StrPad pi{&id, true};
        label = sub_1405f63c0(*result, id.buf, 9, 20.0f, 20.0f, &text);
        pi.armed = false;
        DisposeInline(id);
        pt.armed = false;
        DisposeInline(text);
    }
    sub_1405f2600(label, 0, 1.0f);
    {
        CxxString key;
        InitSso(key, "color", 5);
        StrPad pk{&key, true};
        u8* var = static_cast<u8*>(sub_1405cfad0(static_cast<u8*>(label) + 0x78, &key));
        void* sig = GB_FIELD(void*, var, 0x40);
        GB_FIELD(u32, var, 0x0) = 5;
        GB_FIELD(u32, var, 0x10) = 0x123456ffu;
        if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), var);
        pk.armed = false;
        DisposeInline(key);
    }
    up.armed = false;
    return result;
}

// ---------------------------------------------------------------------------
// 0x14058fcb0: entity "OnRender" with VariantList{vec2(0, 0)}, var "pos2d"
void Fixture_OnRender(void* ent) {
    ProtonVariant tmp;  // Variant(CL_Vec2f(0, 0)); m_pVoid not initialised
    tmp.type = 3;
    std::memset(tmp.var, 0, 8);
    tmp.str.ptr = tmp.str.buf;
    tmp.str.length = 0;
    tmp.str.buf[0] = 0;
    tmp.sig = nullptr;
    VarPad tp{&tmp, true};

    VariantList8 list;
    InitList(list);
    {
        ListPad lp{&list};
        AssignVariant(list.v[0], tmp);
        tp.armed = false;
        sub_140622750(&tmp);

        CxxString var;
        InitSso(var, "pos2d", 5);
        StrPad pv{&var, true};
        CxxString fn;
        InitSso(fn, "OnRender", 8);
        StrPad pf{&fn, true};
        sub_1405ec2b0(ent, &fn, &list, &var);
        pf.armed = false;
        DisposeInline(fn);
        pv.armed = false;
        DisposeInline(var);
    }
}

// ---------------------------------------------------------------------------
// 0x140590060: render the fixture with glyph snapping `snap` and read back
// the viewport (at most 512x128) as RGBA bytes.
VecU8* sub_140590060(VecU8* result, void* fixture, u8 snap) {
    using ClearColorFn = void (*)(float, float, float, float);
    using ClearFn = void (*)(u32);
    using GetIntegervFn = void (*)(u32, i32*);
    using ReadPixelsFn = void (*)(i32, i32, i32, i32, u32, u32, void*);

    sub_1405e3160();
    GB_G(ClearColorFn, 0x140df4da8)(0.0f, 0.0f, 0.0f, 1.0f);  // glClearColor
    GB_G(ClearFn, 0x140df4da0)(0x4000);                       // glClear(GL_COLOR_BUFFER_BIT)
    if (*GB_G(u8*, 0x140d09950) != 0) sub_1405c4ab0();         // flag 0x140b9bd40
    GB_FIELD(u8, sub_140008d50(), 0x9f0) = snap;
    sub_14058fcb0(fixture);
    sub_1405e3160();
    if (snap != GB_FIELD(u8, sub_140008d50(), 0x9f0)) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            // "custom label restores its caller's glyph snapping policy after drawing"
            sub_140abd5c0(e, GB_GP(const char, 0x140c84510));
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
    }
    alignas(16) i32 vp[4] = {0, 0, 0, 0};
    u32 w = 0x200;
    u32 h = 0x80;
    GB_G(GetIntegervFn, 0x140df4e38)(0xba2, vp);  // GL_VIEWPORT
    i32 vw = vp[2];
    i32 vh = vp[3];
    if (vw <= static_cast<i32>(w)) w = static_cast<u32>(vw);
    if (vh <= static_cast<i32>(h)) h = static_cast<u32>(vh);
    if (vh <= 0 || vw <= 0) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            // "fractional text fixture has a visible GPU viewport"
            sub_140abd5c0(e, GB_GP(const char, 0x140c84558));
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
    }
    u64 size = (static_cast<u64>(w) * static_cast<u64>(h)) << 2;
    u8* p = static_cast<u8*>(sub_140af2030(size));
    u8* pend = p + size;
    result->begin = p;
    result->cap = pend;
    p[0] = 0;
    GB_FNP(void*(void*, int, u64), 0x1409e1248)(p + 1, 0, size - 1);  // memset import thunk
    result->end = pend;
    struct VecPad {
        VecU8* v;
        bool armed;
        ~VecPad() {
            if (armed && v->begin != nullptr)
                sub_140af1ff0(v->begin, static_cast<u64>(v->cap - v->begin));
        }
    } vpad{result, true};
    GB_G(ReadPixelsFn, 0x140df4eb0)(vp[0], (vh + vp[1]) - static_cast<i32>(h), static_cast<i32>(w),
                                    static_cast<i32>(h), 0x1908 /*GL_RGBA*/, 0x1401 /*GL_UNSIGNED_BYTE*/, p);
    vpad.armed = false;
    return result;
}

namespace {
// Common tail of 0x140590220 / 0x1405907f0: msg float `msgBits`, vec2 `xy`.
inline void SendFixtureInput(void* ent, u32 msgBits, const float xy[2]) {
    ProtonVariant tA;  // Variant(float)
    tA.type = 1;
    std::memcpy(tA.var, &msgBits, 4);
    tA.str.ptr = tA.str.buf;
    tA.str.length = 0;
    tA.str.buf[0] = 0;
    tA.sig = nullptr;
    VarPad pa{&tA, true};
    ProtonVariant tB;  // Variant(CL_Vec2f)
    tB.type = 3;
    std::memcpy(tB.var, xy, 8);
    tB.str.ptr = tB.str.buf;
    tB.str.length = 0;
    tB.str.buf[0] = 0;
    tB.sig = nullptr;
    VarPad pb{&tB, true};
    ProtonVariant tC;  // Variant(uint32)
    tC.type = 5;
    std::memset(tC.var, 0, 4);
    tC.str.ptr = tC.str.buf;
    tC.str.length = 0;
    tC.str.buf[0] = 0;
    tC.sig = nullptr;
    VarPad pc{&tC, true};

    VariantList8 list;
    InitList(list);
    ListPad lp{&list};
    AssignVariant(list.v[0], tA);
    AssignVariant(list.v[1], tB);
    AssignVariant(list.v[2], tC);
    pc.armed = false;
    sub_140622750(&tC);
    pb.armed = false;
    sub_140622750(&tB);
    pa.armed = false;
    sub_140622750(&tA);

    if (ent != nullptr) {
        CxxString var;
        InitSso(var, "pos2d", 5);
        StrPad pv{&var, true};
        CxxString fn;
        InitSso(fn, "OnInput", 7);
        StrPad pf{&fn, true};
        sub_1405ebdf0(ent, &fn, &list, &var);
        pf.armed = false;
        DisposeInline(fn);
        pv.armed = false;
        DisposeInline(var);
    } else {
        void* app = sub_140008d50();
        sub_14008d190(GB_FIELD(void*, app, 0x10), &list);
    }
}
}  // namespace

// 0x140590220: touch down at (x, y)
void sub_140590220(void* ent, float x, float y) {
    float xy[2] = {x, y};
    u8* st = GB_FIELD(u8*, sub_140008d50(), 0x9b8);
    GB_FIELD(u16, st, 0x0) = 0;
    u64 prev = GB_FIELD(u64, st, 0x4);
    GB_FIELD(u8, st, 0x2) = 1;
    GB_FIELD(u64, st, 0xc) = prev;
    std::memset(st + 0x18, 0, 16);
    std::memcpy(st + 0x4, xy, 8);
    SendFixtureInput(ent, 0x00000000u /*0.0f*/, xy);
}

// 0x1405907f0: touch up at (x, y)
void sub_1405907f0(void* ent, float x, float y) {
    float xy[2] = {x, y};
    u8* st = GB_FIELD(u8*, sub_140008d50(), 0x9b8);
    GB_FIELD(u8, st, 0x2) = 0;
    const float m1[4] = {-1.0f, -1.0f, -1.0f, -1.0f};  // 0x140c857f0 splatted
    std::memcpy(st + 0x4, m1, 16);
    SendFixtureInput(ent, 0x3f800000u /*1.0f*/, xy);
}

}  // namespace gt::dialogs

GB_HOOK(0x14058f2f0, gt::dialogs::sub_14058f2f0)
GB_HOOK(0x14058f4c0, gt::dialogs::ClientLuaDialogRenderComponent_D1)
GB_HOOK(0x14058f6f0, gt::dialogs::ClientLuaDialogRenderComponent_D0)
GB_HOOK(0x14058f930, gt::dialogs::sub_14058f930)
GB_HOOK(0x14058fa80, gt::dialogs::sub_14058fa80)
GB_HOOK(0x14058fcb0, gt::dialogs::Fixture_OnRender)
GB_HOOK(0x140590060, gt::dialogs::sub_140590060)
GB_HOOK(0x140590220, gt::dialogs::sub_140590220)
GB_HOOK(0x1405907f0, gt::dialogs::sub_1405907f0)
