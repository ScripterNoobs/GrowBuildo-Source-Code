// Batch gt-0358 (work/batches.json index 357): 0x1405ae990 .. 0x1405b534c,
// self-test harness code for the Lua-driven native GenericDialog renderer
// (subsystem "menus / HUD / GUI components").
//
//   0x1405ae990  sub-test "Client Lua native dialog skin" (fixture
//                "LuaNativeSkinFixture"): custom skin/close mount, GPU-sampled
//                frame/fill colours, focus/Escape, resize, held/dragged close,
//                cancel reply serialisation, retirement and registry
//                replacement.  Called from 0x1405b0cd0 (+0x18d0).
//   0x1405b0cd0  suite driver (see the second half of this file).
//
// Translated from `objdump -M intel` of the original (Hex-Rays only as a
// guide: it drops float arguments, e.g. of 0x14058db40/0x1402ae530, and
// mis-renders several call results).  Every landing pad of the original is a
// cleanup pad (LSDA action 0, dumped with gb-analysis-scratch/b258/lsda.py);
// they are reproduced with RAII guards whose order follows the original
// object lifetimes (full-expression std::string temporaries included).
// All check failures throw std::runtime_error from 0x1404c0a20.
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

// catch (const std::exception&) in 0x1405b0cd0 needs the COMDAT typeinfo for
// std::exception, whose vptr is __cxxabiv1::__class_type_info's vtable: same
// linkonce replica as src/gt/testharness/gt-0239.cpp (slots point at the
// ORIGINAL members, original vtable at 0x140d10e70).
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
// OpenGL imports (original IAT)
__declspec(dllimport) unsigned int __stdcall glGetError();
__declspec(dllimport) void __stdcall glClearColor(float r, float g, float b, float a);
__declspec(dllimport) void __stdcall glClear(unsigned int mask);
__declspec(dllimport) void __stdcall glGetIntegerv(unsigned int pname, int* params);

// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);        // operator delete(void*, size_t)
void sub_140acf650(void* str);                          // basic_string::_M_dispose
void sub_140075c40(void* str, const char* s, void* alloc);  // basic_string(const char*, const allocator&)
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                  // basic_string::_M_replace
std::uint64_t sub_140a3ac60(const void* str, const char* s, std::uint64_t pos,
                            std::uint64_t n);           // basic_string::find(const char*, pos, n)
std::uint8_t sub_140076850(const void* str, const char* s);  // operator==(const string&, const char*)
void sub_1400057b0(void* ctrl);                         // _Sp_counted_base::_M_release
void sub_140305160(const char* fmt, ...);               // self-test log (stderr)

// harness / Proton entity code
void sub_1404c0a20(std::uint8_t ok, const char* what);  // check: throws runtime_error(what) if !ok
std::uint8_t* sub_140008d50();                          // GetApp()
void sub_140088ca0(void* sig_impl, void* variant);      // Variant onChanged signal
void sub_1404a0c30(void** ctrl, void** ptr);            // make_shared<unique_ptr<skin registry>>
std::uint64_t sub_1406b8f00(void* reg, const void* name, std::int32_t kind, const void* fn,
                            void* skin);                // register native skin -> handle
void sub_1406b6250(void* reg, const void* name, std::int32_t a, void* defaults);
void sub_1406c3110(void* reg, const void* name, std::int32_t kind);
void sub_1406c2930(void* reg);
void sub_14049fd00(void* style);                        // text style ctor (0x220 bytes)
void sub_14049ff60(void* dst, const void* src);         // text style copy ctor
void sub_1402c9270(void* style);                        // text style dtor
void sub_1404a1750(void* vec, const void* first, const void* last);  // vector<style>::assign
void sub_1402bbac0(void* vec);                          // vector<style> dtor
void sub_14029ac90(void* skin);                         // skin descriptor dtor
void sub_140005810(void* fx);                           // harness fixture ctor
void sub_140298a90(void* fx);                           // harness fixture dtor
void sub_140297e00(void* fx);
void sub_14029a840(void* fx, void* sp);                 // takes shared_ptr<registry> by value
void sub_1402ab130(void* fx, void* resize);
std::uint8_t sub_1402acfe0(void* fx, void* reply);      // pop dialog reply
void sub_1402ade20(void* out_xy, void* fx, const void* name);
std::uint8_t sub_1402adcd0(void* fx, const void* name);
void sub_1402ae1e0(void* out_str, void* fx, const void* name);
void sub_1402b4bf0(void* fx, const void* text);
void sub_1402b6b50(void* fx);                           // Escape
void sub_1402ae530(void* scroll, float v);
float sub_1402ae5b0(void* scroll);
void sub_140082e60(void* p);
void sub_14007d7e0(void** holder);                      // unique_ptr<Entity>::~unique_ptr
void sub_1405ea620(void* entity, const void* name);     // Entity::Entity(string)
void sub_1405f0550(void* entity);                       // Entity::~Entity
void* sub_1405e9310(void* entity, const void* name);    // Entity::GetEntityByName
void* sub_1405e98f0(void* entity, const void* name);    // Entity::GetComponentByName
void* sub_1405cfad0(void* vardb, const void* name);     // VariantDB::GetVar
void sub_1405faf30(void* out_xy, void* entity, void* offset);
void sub_1405fa930(void* out_xy, void* entity);
void sub_1405f56d0(void* out_xy, void* entity);
void sub_1405ec030(void* entity, const void* comp, void* vlist, const void* func);
void sub_140597490(void* root, void* fx);
void sub_1405a03e0(void* root, void* pos);
void sub_1405a0980(void* root, void* pos, std::int32_t kind);
void sub_1405a20c0(void* ctx, const char* name, std::uint8_t flag);
void sub_1405a9bd0(void* cap);
std::uint32_t sub_14058db40(float x, float y);          // glReadPixels of one RGBA pixel
void sub_1400072b0(void* vlist, void* a, void* b, void* c);  // VariantList(Variant, Variant, Variant)
void sub_140622750(void* variant);                      // Variant::~Variant
void sub_140b81b90(void* p);
void sub_1406c2670(void* node);
void sub_1406bedb0(void* node);
void sub_1406bfc80(void* node);
void sub_1406c01b0(void* node);
void sub_1406c2580(void* node);

// used by 0x1405b0cd0
void* sub_140af27e0(void* p, void* src_ti, void* dst_ti, std::int64_t hint);  // __dynamic_cast
void sub_140077e00(void** dst_ctrl, void** src_ctrl);                        // __shared_count copy
void sub_140001ae0(void* ctrl);                                              // weak_ptr release
void sub_1405c0d60(const char* fmt, ...);                                    // failure log
void sub_1405e3160();
void sub_14058fcb0(void* entity);                                            // draw entity tree
void sub_1406d6f20(void* out_fn, void* sp, void* errors);                    // returns std::function
std::uint8_t sub_140781c90(const void* text, void* parsed, void* fn);        // parse dialog text
void sub_140293750(void* parsed);                                            // parsed dialog dtor
void sub_1400776c0(void* vec);                                               // vector<string> dtor
void* sub_140588c40(void* entity, void* sp, void* row, float* pos, float width, void* cfg);
void sub_14029b150(void* cfg);
void sub_1405123c0(void* vec, void* il);
void sub_140512360(void* vec, void* il);
void sub_1406b7a70(void* reg, const void* name, std::uint64_t handle);
std::uint8_t sub_14029f8f0(void* fx, const void* text, void* resize, void* r9, std::int32_t zero,
                           void* entity);
void sub_1400019a0(void* out_str, std::uint64_t v);                          // to_string
void* sub_140ad1580(void* str, std::uint64_t pos, const char* s);            // string::insert
void sub_140ad27c0(void* dst, void* src);                                    // string(string&&)
void sub_1402b39b0(void* fx);
std::uint8_t sub_1402ad230(void* fx);
void sub_1400ae450(void* src_fn, void* dst_fn);                              // boost::function swap
void sub_14008c840(void* out_conn, void* signal, void* slot);                // signal::connect
void sub_14000eef0(void* slot);                                              // slot dtor
void sub_140078310(void* slot);                                              // slot tracked-list dtor
void sub_1405a1bf0(void* out_str, const char* dialog, const char* button, std::int32_t live);
std::uint8_t sub_14029e240(void* fx, const void* text, const void* token, void* resize);
void sub_1405a9960(void* out_vec, void* cap, void* entity);                  // sample pixels
std::uint8_t sub_1402ae410(void* checkbox, const void* name);
void sub_14059ed10();
void sub_1405a75d0();
void sub_1405a23b0();
void sub_1405a4100();
void sub_1405ae990();
void sub_1405a9d40();
void sub_1405a6030();
}

namespace gt::testharness {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;

#define F(T, base, off) GB_FIELD(T, base, off)
#define L(va) GB_GP(const char, va)

// std::__cxx11::string built by the out-of-line const char* constructor and
// destroyed by _M_dispose (also on unwind).  Used for named locals and for
// full-expression temporaries exactly like the original source did.
struct Str {
    char* p;
    u64 n;
    union {
        u64 cap;
        char buf[16];
    };
    explicit Str(const char* s) {
        u8 alloc;
        sub_140075c40(this, s, &alloc);
    }
    ~Str() { sub_140acf650(this); }
    Str* ptr() { return this; }
    Str(const Str&) = delete;
    Str& operator=(const Str&) = delete;
};
static_assert(sizeof(Str) == 0x20);

// Inline-constructed empty std::string (destroyed by _M_dispose).
struct EmptyStr {
    char* p;
    u64 n;
    union {
        u64 cap;
        char buf[16];
    };
    EmptyStr() {
        buf[0] = 0;
        p = buf;
        n = 0;
    }
    ~EmptyStr() { sub_140acf650(this); }
    EmptyStr(const EmptyStr&) = delete;
};

// Generic cleanup with an arm flag (landing pad only when armed).
template <class Fn>
struct Guard {
    Fn fn;
    bool armed;
    ~Guard() {
        if (armed) fn();
    }
};
template <class Fn>
Guard<Fn> MakeGuard(Fn fn, bool armed = true) {
    return Guard<Fn>{fn, armed};
}

inline void Check(u8 ok, u64 msg_va) { sub_1404c0a20(ok, GB_GP(const char, msg_va)); }

// shared_ptr copy: ++use_count with the libstdc++ overflow trap.
inline void AddRefTrap(void* ctrl) {
    i32 old = __atomic_fetch_add(reinterpret_cast<i32*>(static_cast<u8*>(ctrl) + 8), 1,
                                 __ATOMIC_ACQ_REL);
    if (old == 0x7fffffff) __builtin_trap();
}

// Proton Variant (0x48 bytes): type +0, data +0x10, string +0x20, sig +0x40.
// GetFloat()/GetUINT32(): an unused variant becomes a zero of that type and
// fires its onChanged signal.
inline float VarGetFloat(u8* v) {
    if (F(i32, v, 0) == 0) {
        u8* sig = F(u8*, v, 0x40);
        F(i32, v, 0) = 1;
        F(u32, v, 0x10) = 0;
        if (sig != nullptr) sub_140088ca0(F(void*, sig, 8), v);
    }
    return F(float, v, 0x10);
}
inline u32 VarGetU32(u8* v) {
    if (F(i32, v, 0) == 0) {
        u8* sig = F(u8*, v, 0x40);
        F(i32, v, 0) = 5;
        F(u32, v, 0x10) = 0;
        if (sig != nullptr) sub_140088ca0(F(void*, sig, 8), v);
    }
    return F(u32, v, 0x10);
}

// Dialog still open in the harness: fx+0x1f8 (pointer, *p != 0) and the
// "closed" byte fx+0x238 clear.
inline bool FxHasDialog(u8* fx) {
    u64* p = F(u64*, fx, 0x1f8);
    return p != nullptr && *p != 0;
}

inline int AbsDiff(u32 c, int shift, int want) {
    int d = static_cast<int>((c >> shift) & 0xff) - want;
    return d < 0 ? -d : d;
}

struct alignas(16) Variant48 {
    u8 b[0x48];
};
struct alignas(16) VariantList8 {
    u8 b[0x240];
};

// Variant constructed inline as in the original: only type, the first data
// word, the empty string and the null signal are written.
inline void VarInitHead(u8* v, i32 type) {
    F(char*, v, 0x20) = reinterpret_cast<char*>(v + 0x30);
    F(u8, v, 0x30) = 0;
    F(u64, v, 0x28) = 0;
    F(u64, v, 0x40) = 0;
    F(i32, v, 0) = type;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1405ae990  Client Lua native dialog skin sub-test.
void VerifyClientLuaNativeDialogSkin() {
    u8 alloc_dummy[8];
    void* sp_ctrl_out = nullptr;  // rsp+0x88
    void* sp_ptr_out = nullptr;   // rsp+0x80
    sub_1404a0c30(&sp_ctrl_out, &sp_ptr_out);
    void* reg = sp_ptr_out;   // rsp+0x38
    void* ctrl = sp_ctrl_out;  // rsp+0x40
    auto g_ctrl = MakeGuard([&] {
        if (ctrl != nullptr) sub_1400057b0(ctrl);
    });

    // text style template (rsp+0x360)
    alignas(16) u8 style[0x220];
    sub_14049fd00(style);
    auto g_style = MakeGuard([&] { sub_1402c9270(style); });
    sub_140acf670(style, 0, F(u64, style, 8), L(0x140c89de9), 4);  // "rect"

    // skin descriptor (rsp+0x260), destroyed as a whole by 0x14029ac90
    alignas(16) u8 skin[0x100];
    auto g_skin = MakeGuard([&] { sub_14029ac90(skin); }, false);
    F(u32, style, 0xa8) = 0x264e5aff;
    std::memcpy(skin + 0x24, GB_GP(u8, 0x140c8baa0), 16);
    F(u64, skin, 0x00) = F(u64, GB_GP(u8, 0x140c8baf8), 0);  // 32.0
    F(u64, skin, 0x18) = 0;
    F(u16, skin, 0x20) = 0;
    F(u8, skin, 0x48) = 1;
    F(u64, skin, 0x50) = 0;
    F(u16, skin, 0x58) = 0;
    std::memset(skin + 0x08, 0, 16);
    std::memcpy(skin + 0x38, GB_GP(u8, 0x140c8bab0), 16);  // {3.0, 30.0}
    auto g_skin_vec = MakeGuard([&] { sub_1402bbac0(skin + 0x08); });
    {
        sub_140075c40(skin + 0x60, L(0x140c89dee), alloc_dummy);  // "bounce"
        auto g_s60 = MakeGuard([&] { sub_140acf650(skin + 0x60); });
        sub_140075c40(skin + 0x80, L(0x140c89df5), alloc_dummy);  // "ease_in"
        g_s60.armed = false;
    }
    g_skin_vec.armed = false;
    g_skin.armed = true;
    F(u64, skin, 0xa0) = 0x1f4000003e8ull;
    F(u64, skin, 0xd8) = F(u64, GB_GP(u8, 0x140c8bac8), 0);  // 1.0
    F(u64, skin, 0xa8) = 0;
    F(u8, skin, 0xb0) = 0;
    F(u64, skin, 0xf0) = 0;
    F(u64, skin, 0x00) = F(u64, GB_GP(u8, 0x140c8bad0), 0);  // 90.0
    std::memset(skin + 0xb8, 0, 16);
    F(double, skin, 0xc8) = F(double, GB_GP(u8, 0x140c8bac8), 0);
    F(double, skin, 0xd0) = F(double, GB_GP(u8, 0x140c8bac8), 0);
    std::memset(skin + 0xe0, 0, 16);
    {
        alignas(16) u8 tmp[0x220];  // initializer_list<style>{style}
        sub_14049ff60(tmp, style);
        auto g_tmp = MakeGuard([&] { sub_1402c9270(tmp); });
        sub_1404a1750(skin + 0x08, tmp, tmp + 0x220);
    }
    F(u8, skin, 0x20) = 1;
    std::memcpy(skin + 0x24, GB_GP(u8, 0x140c8bae0), 16);
    F(u8, skin, 0x48) = 1;
    std::memcpy(skin + 0x38, GB_GP(u8, 0x140c8baf0), 16);  // {3.0, 32.0}

    u64 old_handle;
    {
        Str fn(L(0x140c89dfd));    // "add_native_skin"
        Str name(L(0x140c89e0d));  // "test.native_skin"
        old_handle = sub_1406b8f00(reg, &name, 7, &fn, skin);
    }

    // skin defaults (rsp+0x1d0): two strings and plain fields
    alignas(16) u8 defs[0x90];
    F(u16, defs, 0) = 0;
    sub_140075c40(defs + 0x08, L(0x140c89dee), alloc_dummy);  // "bounce"
    auto g_d08 = MakeGuard([&] { sub_140acf650(defs + 0x08); });
    sub_140075c40(defs + 0x28, L(0x140c89df5), alloc_dummy);  // "ease_in"
    auto g_d28 = MakeGuard([&] { sub_140acf650(defs + 0x28); });
    F(u64, defs, 0x50) = 0x100000000000101ull;
    std::memcpy(defs + 0x5c, GB_GP(u8, 0x140c8bb10), 16);
    F(u64, defs, 0x48) = 0x1f4000003e8ull;
    F(u8, defs, 0x58) = 0;
    F(u32, defs, 0x7c) = 0;
    F(u8, defs, 0x80) = 1;
    F(u64, defs, 0x88) = F(u64, GB_GP(u8, 0x140c8bb00), 0);  // 9.0
    std::memcpy(defs + 0x6c, GB_GP(u8, 0x140c8bb20), 16);
    {
        Str name(L(0x140c89e1e));  // "test.skin_defaults"
        sub_1406b6250(reg, &name, 0, defs);
    }

    // resize request (rsp+0xb0)
    alignas(16) u8 resize[0x28];
    F(u64, resize, 0x00) = 0;
    F(u64, resize, 0x18) = 0;
    F(u64, resize, 0x20) = 0;
    std::memset(resize + 0x08, 0, 16);
    auto g_resize = MakeGuard([&] { sub_140082e60(resize + 0x08); });

    alignas(16) u8 fx[0x4f0];  // harness fixture (rsp+0x7c0)
    sub_140005810(fx);
    auto g_fx = MakeGuard([&] { sub_140298a90(fx); });
    {
        alignas(16) void* sp[2] = {reg, ctrl};
        if (ctrl != nullptr) AddRefTrap(ctrl);
        auto g_sp = MakeGuard([&] {
            if (sp[1] != nullptr) sub_1400057b0(sp[1]);
        });
        sub_14029a840(fx, sp);
    }

    void* root = nullptr;  // unique_ptr<Entity> (rsp+0x60)
    bool normal_exit = false;
    // ~unique_ptr<Entity>: inlined on the normal path, out of line (0x14007d7e0)
    // in the landing pads.
    auto g_root = MakeGuard(
        [&] {
            if (!normal_exit) {
                sub_14007d7e0(&root);
            } else if (root != nullptr) {
                sub_1405f0550(root);
                sub_140af1ff0(root, 0xf8);
            }
        },
        false);
    {
        void* mem = sub_140af2030(0xf8);
        auto g_mem = MakeGuard([&] { sub_140af1ff0(mem, 0xf8); });
        Str name(L(0x140c89e31));  // "LuaNativeSkinFixture"
        sub_1405ea620(mem, &name);
        g_mem.armed = false;
        root = mem;
        g_root.armed = true;
    }
    u8 cap_54[4];
    void* ctx[4] = {fx, cap_54, resize, &root};  // rsp+0x90
    void* cap = &root;                           // rsp+0x58
    sub_1405a20c0(ctx, L(0x140c89e46), 0);       // "lua_7_1"

    void* dlg = sub_1405e9310(root, Str(L(0x140c89e4e)).ptr());    // "GenericDialog"
    void* close = sub_1405e9310(root, Str(L(0x140c89e5c)).ptr());  // "button_quick_exit"
    {
        bool both = (dlg != nullptr) & (close != nullptr);
        if (!both) {
            Check(0, 0x140c89e70);
        } else {
            Str s1(L(0x140c89ead));  // "LuaDialogSkin"
            if (sub_1405e98f0(dlg, &s1) == nullptr) {
                Check(0, 0x140c89e70);
            } else {
                Str s2(L(0x140c89ebb));  // "LuaDialogClose"
                Check(sub_1405e98f0(close, &s2) != nullptr, 0x140c89e70);
            }
        }
    }
    {
        Str s1(L(0x140c89eca));  // "LuaDialogDefaultFrame"
        if (sub_1405e98f0(dlg, &s1) != nullptr) {
            Check(0, 0x140c89ef0);
        } else {
            Str s2(L(0x140c89ee0));  // "OverlayRender"
            Check(sub_1405e98f0(close, &s2) == nullptr, 0x140c89ef0);
        }
    }
    {
        Str s1(L(0x140c89f42));  // "button_cancel"
        if (sub_1405e9310(root, &s1) != nullptr) {
            Check(0, 0x140c89f60);
        } else {
            Str s2(L(0x140c89f50));  // "button_ok"
            Check(sub_1405e9310(root, &s2) == nullptr, 0x140c89f60);
        }
    }
    void* scroll = sub_1405e9310(root, Str(L(0x140c89f90)).ptr());  // "scroll"
    if (scroll == nullptr) {
        Check(0, 0x140c89fb8);
    } else {
        Str s1(L(0x140c89f97));  // "Scroll"
        if (sub_1405e98f0(scroll, &s1) == nullptr) {
            Check(0, 0x140c89fb8);
        } else {
            Str s2(L(0x140c89f9e));  // "RenderScissor"
            if (sub_1405e98f0(scroll, &s2) == nullptr) {
                Check(0, 0x140c89fb8);
            } else {
                Str s3(L(0x140c89fac));  // "FilterInput"
                Check(sub_1405e98f0(scroll, &s3) != nullptr, 0x140c89fb8);
            }
        }
    }
    sub_1405a9bd0(&cap);

    float pos[2];   // rsp+0x78
    float size[2];  // rsp+0x70
    {
        u64 zero = 0;
        sub_1405faf30(pos, dlg, &zero);
    }
    sub_1405fa930(size, dlg);
    float h = size[1];
    float half_h = 0.5f * h;
    u32 border = sub_14058db40(1.0f + pos[0], pos[1] + half_h);
    u32 fill = sub_14058db40(4.0f + pos[0], pos[1] + half_h);
    Check(AbsDiff(border, 0, 0xe0) <= 2 && AbsDiff(border, 8, 0xb0) <= 2 &&
              AbsDiff(border, 16, 0x60) <= 2,
          0x140c89ff0);
    Check(AbsDiff(fill, 0, 0x12) <= 2 && AbsDiff(fill, 8, 0x34) <= 2 && AbsDiff(fill, 16, 0x56) <= 2,
          0x140c8a028);
    float cx, cy;
    {
        float xy[2];
        sub_1402ade20(xy, fx, Str(L(0x140c89e5c)).ptr());  // "button_quick_exit"
        cx = xy[0];
        cy = xy[1];
    }
    float px = pos[0];
    Check(cx > px && size[0] + px > cx && cy > pos[1] && h + pos[1] > cy, 0x140c8a060);
    Check(sub_1402adcd0(fx, Str(L(0x140c8a093)).ptr()), 0x140c8a0a0);  // "value"
    sub_1402b4bf0(fx, Str(L(0x140c8a0c6)).ptr());                       // "X"
    sub_1402b6b50(fx);
    if (FxHasDialog(fx) && F(u8, fx, 0x238) == 0) {
        Str key(L(0x140c8a093));  // "value"
        alignas(8) u8 text[0x20];  // returned std::string
        sub_1402ae1e0(text, fx, &key);
        auto g_text = MakeGuard([&] { sub_140acf650(text); });
        Check(sub_140076850(text, L(0x140c8a0c8)), 0x140c8a0d8);  // "InitialX"
    } else {
        Check(0, 0x140c8a0d8);
    }
    sub_1402ae530(F(void*, fx, 0x240), 0.35f);
    float scroll_y;
    if (F(void*, fx, 0x240) != nullptr) {
        float xy[2];
        sub_1405f56d0(xy, F(void*, fx, 0x240));
        scroll_y = xy[1];
    } else {
        scroll_y = 0.0f;
    }
    i32 generation = F(i32, fx, 0x47c);
    sub_1402ab130(fx, resize);
    sub_1405a9bd0(&cap);
    if (F(i32, fx, 0x47c) == generation) {
        Str key(L(0x140c8a093));  // "value"
        alignas(8) u8 text[0x20];  // returned std::string
        sub_1402ae1e0(text, fx, &key);
        auto g_text = MakeGuard([&] { sub_140acf650(text); });
        if (sub_140076850(text, L(0x140c8a0c8)) &&
            0.001f > __builtin_fabsf(sub_1402ae5b0(F(void*, fx, 0x240)) - scroll_y))
            Check(1, 0x140c8a108);
        else
            Check(0, 0x140c8a108);
    } else {
        Check(0, 0x140c8a108);
    }
    float close_dx = cx - px;
    void* dlg2 = sub_1405e9310(root, Str(L(0x140c89e4e)).ptr());  // "GenericDialog"
    float x2, y2;
    {
        float xy[2];
        sub_1402ade20(xy, fx, Str(L(0x140c89e5c)).ptr());
        x2 = xy[0];
        y2 = xy[1];
    }
    {
        float dpos[2];
        u64 zero = 0;
        sub_1405faf30(dpos, dlg2, &zero);
        Check(0.01f > __builtin_fabsf((x2 - dpos[0]) - close_dx), 0x140c8a140);
    }
    float close_pos[2] = {x2, y2};
    u64 close_pos_q;
    std::memcpy(&close_pos_q, close_pos, 8);
    u64 pt;  // rsp+0x580
    sub_140597490(root, fx);
    pt = close_pos_q;
    sub_1405a03e0(root, &pt);
    sub_140597490(root, fx);
    u8* close_ent = static_cast<u8*>(sub_1405e9310(root, Str(L(0x140c89e5c)).ptr()));
    if (FxHasDialog(fx) && F(u8, fx, 0x238) == 0) {
        Str k(L(0x140c8a17d));  // "alpha"
        u8* v = static_cast<u8*>(sub_1405cfad0(close_ent + 0x78, &k));
        Check(VarGetFloat(v) == 0.5f, 0x140c8a188);
    } else {
        Check(0, 0x140c8a188);
    }
    {
        void* r = root;
        u8* touch = F(u8*, sub_140008d50(), 0x9b8);
        u64 prev = F(u64, touch, 0x54);
        F(u64, touch, 0x54) = 0xc2c80000c2c80000ull;
        F(u64, touch, 0x5c) = prev;
        Variant48 va, vb, vc;
        VarInitHead(va.b, 1);
        F(u32, va.b, 0x10) = 0x40000000;  // 2.0f
        VarInitHead(vb.b, 3);
        F(u64, vb.b, 0x10) = 0xc2c80000c2c80000ull;  // (-100, -100)
        VarInitHead(vc.b, 5);
        F(u32, vc.b, 0x10) = 2;
        VariantList8 list;
        {
            auto g_a = MakeGuard([&] { sub_140622750(va.b); });
            auto g_b = MakeGuard([&] { sub_140622750(vb.b); });
            auto g_c = MakeGuard([&] { sub_140622750(vc.b); });
            sub_1400072b0(list.b, va.b, vb.b, vc.b);
        }
        auto g_list = MakeGuard([&] {
            for (u8* e = list.b + 0x240; e != list.b;) {
                e -= 0x48;
                sub_140622750(e);
            }
        });
        Str func(L(0x140c8a1cd));  // "pos2d"
        Str comp(L(0x140c8a1d3));  // "OnInput"
        sub_1405ec030(r, &comp, list.b, &func);
    }
    pt = 0xc2c80000c2c80000ull;
    sub_1405a0980(root, &pt, 2);
    sub_140597490(root, fx);
    if (FxHasDialog(fx) && F(u8, fx, 0x238) == 0) {
        Str k(L(0x140c8a17d));  // "alpha"
        u8* v = static_cast<u8*>(sub_1405cfad0(close_ent + 0x78, &k));
        Check(1.0f == VarGetFloat(v), 0x140c8a1e0);
    } else {
        Check(0, 0x140c8a1e0);
    }
    pt = close_pos_q;
    sub_1405a03e0(root, &pt);
    {
        u8* touch = F(u8*, sub_140008d50(), 0x9b8);
        void* r = root;
        F(void*, touch, 0x68) = r;
        F(u8, touch, 0x50) = 1;
        pt = close_pos_q;
        sub_1405a0980(r, &pt, 2);
    }
    sub_140597490(root, fx);
    Check(FxHasDialog(fx) ? static_cast<u8>(F(u8, fx, 0x238) ^ 1) : 0, 0x140c8a220);
    pt = close_pos_q;
    sub_1405a03e0(root, &pt);
    pt = close_pos_q;
    sub_1405a0980(root, &pt, 3);
    sub_140597490(root, fx);
    Check(FxHasDialog(fx) ? static_cast<u8>(F(u8, fx, 0x238) ^ 1) : 0, 0x140c8a278);
    pt = close_pos_q;
    sub_1405a0980(root, &pt, 2);
    sub_140597490(root, fx);
    pt = close_pos_q;
    sub_1405a03e0(root, &pt);
    pt = close_pos_q;
    sub_1405a0980(root, &pt, 2);
    sub_140597490(root, fx);

    EmptyStr reply;  // rsp+0xe0
    {
        u8 ok;
        if (!FxHasDialog(fx) || F(u8, fx, 0x238) != 0) {
            ok = sub_1402acfe0(fx, &reply);
            if (ok != 0)
                ok = sub_140a3ac60(&reply, L(0x140c8a2b6), 0, 0x14) + 1 != 0 &&
                     sub_140a3ac60(&reply, L(0x140c8a2cb), 0, 0x1d) + 1 != 0 &&
                     sub_140a3ac60(&reply, L(0x140c8a2e9), 0, 0xf) + 1 != 0;
        } else {
            ok = F(u8, fx, 0x238);
        }
        Check(ok, 0x140c8a300);
    }
    sub_1405a20c0(ctx, L(0x140c8a33e), 1);  // "lua_7_2"
    u64 qpos;
    {
        u64 xy;
        sub_1402ade20(&xy, fx, Str(L(0x140c89e5c)).ptr());
        qpos = xy;
    }
    pt = qpos;
    sub_1405a03e0(root, &pt);
    pt = qpos;
    sub_1405a0980(root, &pt, 2);
    sub_140597490(root, fx);
    Check((FxHasDialog(fx) && F(u8, fx, 0x238) == 0)
              ? static_cast<u8>(sub_1402acfe0(fx, &reply) ^ 1)
              : 0,
          0x140c8a348);
    sub_1405a20c0(ctx, L(0x140c8a378), 0);  // "lua_7_3"
    sub_1405a9bd0(&cap);
    {
        u64 xy;
        sub_1402ade20(&xy, fx, Str(L(0x140c89e5c)).ptr());
        qpos = xy;
    }
    pt = qpos;
    sub_1405a03e0(root, &pt);
    sub_1402ab130(fx, resize);
    sub_140597490(root, fx);
    Check((FxHasDialog(fx) && F(u8, fx, 0x238) == 0)
              ? static_cast<u8>(sub_1402acfe0(fx, &reply) ^ 1)
              : 0,
          0x140c8a380);
    pt = qpos;
    sub_1405a0980(root, &pt, 2);
    sub_1405a20c0(ctx, L(0x140c8a3b5), 0);  // "lua_7_4"
    sub_1405a9bd0(&cap);
    u64 rpos;
    {
        u64 xy;
        sub_1402ade20(&xy, fx, Str(L(0x140c89e5c)).ptr());
        rpos = xy;
    }
    void* close2 = sub_1405e9310(root, Str(L(0x140c89e5c)).ptr());
    pt = rpos;
    sub_1405a03e0(root, &pt);
    sub_1406c3110(reg, Str(L(0x140c89e0d)).ptr(), 7);  // "test.native_skin"
    sub_140597490(root, fx);
    sub_1405a9bd0(&cap);
    Check((FxHasDialog(fx) && F(u8, fx, 0x238) == 0)
              ? static_cast<u8>(sub_1402acfe0(fx, &reply) ^ 1)
              : 0,
          0x140c8a3c0);
    u8* dlg3;
    {
        Str s(L(0x140c89e4e));  // "GenericDialog"
        dlg3 = static_cast<u8*>(sub_1405e9310(root, &s));
        Check(dlg3 != nullptr, 0x140c8a3f0);
    }
    {
        Str k(L(0x140c8a41a));  // "color"
        u8* v = static_cast<u8*>(sub_1405cfad0(dlg3 + 0x78, &k));
        if (VarGetU32(v) == 0x9f7d27d2u) {
            Str rr(L(0x140c8a420));  // "RectRender"
            u8* comp = static_cast<u8*>(sub_1405e98f0(dlg3, &rr));
            Str bk(L(0x140c8a42b));  // "bmpBorderFileName"
            u8* bv = static_cast<u8*>(sub_1405cfad0(comp + 0x40, &bk));
            Check(sub_140076850(bv + 0x20, L(0x140c8a43d)), 0x140c8a458);
        } else {
            Check(0, 0x140c8a458);
        }
    }
    pt = rpos;
    sub_1405a0980(root, &pt, 2);
    pt = rpos;
    sub_1405a03e0(root, &pt);
    {
        u8 ok = 1;
        if (F(u8, F(u8*, sub_140008d50(), 0x9b8), 0x50) != 0)
            ok = F(void*, F(u8*, sub_140008d50(), 0x9b8), 0x68) != close2;
        Check(ok, 0x140c8a490);
    }
    pt = rpos;
    sub_1405a0980(root, &pt, 2);
    sub_1402b6b50(fx);
    {
        u8 ok;
        bool call = true;
        if (FxHasDialog(fx)) {
            bool again_open = true;
            if (F(u8, fx, 0x238) == 0) {
                sub_1402b6b50(fx);
                again_open = FxHasDialog(fx);
            }
            if (again_open) {
                ok = F(u8, fx, 0x238);
                if (ok == 0) call = false;
            }
        }
        if (call) ok = sub_1402acfe0(fx, &reply);
        Check(ok, 0x140c8a4c8);
    }
    u64 new_handle;
    {
        Str fn(L(0x140c89dfd));    // "add_native_skin"
        Str name(L(0x140c89e0d));  // "test.native_skin"
        new_handle = sub_1406b8f00(reg, &name, 7, &fn, skin);
    }
    Check(old_handle < new_handle, 0x140c8a4f8);
    sub_1405a20c0(ctx, L(0x140c8a52a), 0);  // "lua_7_5"
    sub_1405a9bd0(&cap);

    // std::make_shared<std::unique_ptr<registry>>(new registry) inlined.
    u8* blk = static_cast<u8*>(sub_140af2030(0x18));
    F(u64, blk, 8) = F(u64, GB_GP(u8, 0x140c8ba98), 0);  // use = weak = 1
    F(u64, blk, 0) = F(u64, GB_GP(u8, 0x140d09080), 0) + 0x10;
    u8* reg2 = blk + 0x10;
    auto g_blk_raw = MakeGuard([&] { sub_140af1ff0(blk, 0x18); });
    {
        u8* r = static_cast<u8*>(sub_140af2030(0x148));
        F(u32, r, 0x08) = 0;
        F(u64, r, 0x10) = 0;
        F(u8*, r, 0x18) = r + 0x08;
        F(u8*, r, 0x20) = r + 0x08;
        F(u8*, r, 0x48) = r + 0x38;
        F(u8*, r, 0x50) = r + 0x38;
        F(u8*, r, 0x78) = r + 0x68;
        F(u8*, r, 0x80) = r + 0x68;
        F(u8*, r, 0xa8) = r + 0x98;
        F(u8*, r, 0xb0) = r + 0x98;
        F(u64, r, 0x28) = 0;
        F(u32, r, 0x38) = 0;
        F(u64, r, 0x40) = 0;
        F(u64, r, 0x58) = 0;
        F(u32, r, 0x68) = 0;
        F(u64, r, 0x70) = 0;
        F(u64, r, 0x88) = 0;
        F(u32, r, 0x98) = 0;
        F(u64, r, 0xa0) = 0;
        F(u64, r, 0xb8) = 0;
        F(u32, r, 0xc8) = 0;
        F(u64, r, 0xd0) = 0;
        F(u8*, r, 0xd8) = r + 0xc8;
        F(u8*, r, 0xe0) = r + 0xc8;
        F(u64, r, 0xe8) = 0;
        F(u64, r, 0xf0) = 0;
        std::memset(r + 0xf8, 0, 16);
        std::memset(r + 0x108, 0, 16);
        auto g_r = MakeGuard([&] {
            sub_140b81b90(r + 0xf0);
            sub_1406c2670(F(void*, r, 0xd0));
            sub_1406bedb0(F(void*, r, 0xa0));
            sub_1406bfc80(F(void*, r, 0x70));
            sub_1406c01b0(F(void*, r, 0x40));
            sub_1406c2580(F(void*, r, 0x10));
            sub_140af1ff0(r, 0x148);
        });
        u8* c = static_cast<u8*>(sub_140af2030(0x18));
        g_r.armed = false;
        u64 vt = F(u64, GB_GP(u8, 0x140d09130), 0) + 0x10;
        F(u32, c, 0x10) = 0;
        F(u8*, r, 0x120) = c;
        F(u8, r, 0x140) = 0;
        F(u64, c, 0) = vt;
        F(u8*, r, 0x118) = c + 0x10;
        F(u64, r, 0x138) = 0;
        F(u8*, blk, 0x10) = r;
        F(u64, c, 8) = F(u64, GB_GP(u8, 0x140c8ba98), 0);
        std::memcpy(r + 0x128, GB_GP(u8, 0x140c8bb60), 16);
    }
    g_blk_raw.armed = false;
    auto g_blk = MakeGuard([&] { sub_1400057b0(blk); });
    {
        Str fn(L(0x140c89dfd));    // "add_native_skin"
        Str name(L(0x140c89e0d));  // "test.native_skin"
        sub_1406b8f00(reg2, &name, 7, &fn, skin);
    }
    {
        alignas(16) void* sp[2] = {reg2, blk};
        AddRefTrap(blk);
        auto g_sp = MakeGuard([&] {
            if (sp[1] != nullptr) sub_1400057b0(sp[1]);
        });
        sub_14029a840(fx, sp);
    }
    sub_140597490(root, fx);
    sub_1405a9bd0(&cap);
    {
        u8* dlg4 = static_cast<u8*>(sub_1405e9310(root, Str(L(0x140c89e4e)).ptr()));
        Str k(L(0x140c8a41a));  // "color"
        u8* v = static_cast<u8*>(sub_1405cfad0(dlg4 + 0x78, &k));
        Check(VarGetU32(v) == 0x9f7d27d2u, 0x140c8a538);
    }
    sub_1402ab130(fx, resize);
    sub_1405a9bd0(&cap);
    {
        Str g(L(0x140c89e4e));  // "GenericDialog"
        void* dlg5 = sub_1405e9310(root, &g);
        Str s(L(0x140c89ead));  // "LuaDialogSkin"
        Check(sub_1405e98f0(dlg5, &s) == nullptr, 0x140c8a578);
    }
    sub_140297e00(fx);
    sub_1406c2930(reg);
    sub_1406c2930(reg2);
    {
        void* e = root;
        root = nullptr;
        if (e != nullptr) {
            sub_1405f0550(e);
            sub_140af1ff0(e, 0xf8);
        }
    }
    {
        u8* touch = F(u8*, sub_140008d50(), 0x9b8);
        F(u8, touch, 0x52) = 0;
        F(u16, touch, 0x50) = 0;
        F(float, touch, 0x54) = -1.0f;
        F(float, touch, 0x58) = -1.0f;
        F(float, touch, 0x5c) = -1.0f;
        F(float, touch, 0x60) = -1.0f;
        std::memset(touch + 0x68, 0, 16);
    }
    Check(glGetError() == 0, 0x140c8a5b8);
    sub_140305160(L(0x140c8a5e8));

    // Normal path: the guards run in reverse construction order exactly like
    // the original epilogue (registry 2, reply, root, fixture, resize, defaults
    // strings, skin, style, registry 1).
    normal_exit = true;
}


namespace {

// std::function destructor (manager at +0x10, op 3 = __destroy_functor).
inline void StdFnDestroy(u8* f) {
    using Mgr = void (*)(void*, void*, int);
    Mgr mgr = F(Mgr, f, 0x10);
    if (mgr != nullptr) mgr(f, f, 3);
}

// boost::function destructor: vtable pointer, bit 0 tags a trivial functor.
inline void BoostFnDestroy(u8* f) {
    u64 vt = F(u64, f, 0);
    if (vt != 0 && (vt & 1) == 0) {
        auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~1ull);
        if (mgr != nullptr) mgr(f + 8, f + 8, 2);
    }
}

// Skin descriptor head as initialised inline by 0x1405b0cd0 (destroyed as a
// whole by 0x14029ac90): vector<text style> at +0x08, strings at +0x60/+0x80.
inline void InitSkinHead(u8* k) {
    std::memset(k + 0xb8, 0, 16);
    std::memset(k + 0xd8, 0, 16);
    std::memset(k + 0xe8, 0, 16);
    std::memset(k + 0x08, 0, 0xc0);
    F(u8, k, 0x48) = 1;
    F(u64, k, 0x00) = F(u64, GB_GP(u8, 0x140c8bb88), 0);  // 48.0
    std::memcpy(k + 0x24, GB_GP(u8, 0x140c8baa0), 16);
    std::memcpy(k + 0x38, GB_GP(u8, 0x140c8bab0), 16);    // {3.0, 30.0}
    F(u64, k, 0xa0) = F(u64, GB_GP(u8, 0x140c8bac0), 0);  // 1000, 500
    F(u64, k, 0xc8) = F(u64, GB_GP(u8, 0x140c8bac8), 0);  // 1.0
    F(u64, k, 0xd0) = F(u64, GB_GP(u8, 0x140c8bac8), 0);  // 1.0
    F(u64, k, 0xd8) = F(u64, GB_GP(u8, 0x140c8bac8), 0);  // 1.0
}

// Parsed native dialog (0xb8 bytes, destroyed by 0x140293750).
inline void InitParsed(u8* p) {
    F(char*, p, 0x30) = reinterpret_cast<char*>(p + 0x40);
    F(char*, p, 0x50) = reinterpret_cast<char*>(p + 0x60);
    F(u16, p, 0x88) = 0;
    F(u8, p, 0x40) = 0;
    F(u64, p, 0x38) = 0;
    F(u8, p, 0x60) = 0;
    F(u64, p, 0x58) = 0;
    F(u64, p, 0x80) = 0;
    F(u64, p, 0x8c) = 0;
    F(u32, p, 0x94) = 0;
    F(u8, p, 0x98) = 0;
    F(u64, p, 0xb0) = 0;
    std::memset(p, 0, 0x30);
    std::memset(p + 0x70, 0, 16);
    std::memset(p + 0xa0, 0, 16);
}

// Component creation config (destroyed by 0x14029b150).
inline void InitCfg(u8* o) {
    std::memset(o, 0, 0xa0);
    F(u64, o, 0x18) = ~0ull;
    F(u64, o, 0xa0) = ~0ull;
}

// Count sampled pixels with any colour channel above 100 in the glyph area.
inline u32 CountGlyphPixels() {
    u32 n = 0;
    for (i32 y = 30; y != 60; y += 3) {
        float fy = static_cast<float>(y);
        for (i32 x = 40; x != 241; x += 3) {
            u32 c = sub_14058db40(static_cast<float>(x), fy);
            if ((c & 0xff) > 100 || ((c >> 8) & 0xff) > 100 || ((c >> 16) & 0xff) > 100) ++n;
        }
    }
    return n;
}

inline u64 PosOf(u8* fx, u64 name_va) {
    Str s(L(name_va));
    u64 xy;
    sub_1402ade20(&xy, fx, &s);
    return xy;
}
inline void Press(void* root, u64 xy) {
    u64 pt = xy;
    sub_1405a03e0(root, &pt);
}
inline void Release(void* root, u64 xy, i32 kind) {
    u64 pt = xy;
    sub_1405a0980(root, &pt, kind);
}

inline std::int64_t VecBytes(u8* v) { return F(char*, v, 8) - F(char*, v, 0); }

// std::equal over two u32 ranges of equal byte length.
inline bool SameU32(const u8* a, const u8* a_end, const u8* b) {
    for (; a != a_end; a += 4, b += 4)
        if (F(u32, a, 0) != F(u32, b, 0)) return false;
    return true;
}

// std::string move construction as inlined in 0x1405b0cd0.
inline void StrMoveInline(u8* dst, u8* src) {
    char* sbuf = reinterpret_cast<char*>(src + 0x10);
    F(char*, dst, 0) = reinterpret_cast<char*>(dst + 0x10);
    if (F(char*, src, 0) == sbuf) {
        std::memcpy(dst + 0x10, sbuf, static_cast<u32>(F(u64, src, 8) + 1));
    } else {
        F(char*, dst, 0) = F(char*, src, 0);
        F(u64, dst, 0x10) = F(u64, src, 0x10);
    }
    u64 n = F(u64, src, 8);
    F(char*, src, 0) = sbuf;
    F(u64, src, 8) = 0;
    F(u64, dst, 8) = n;
    F(u8, src, 0x10) = 0;
}

// unique_ptr<Entity>: inline delete on the normal path, 0x14007d7e0 in the
// landing pads.
struct EntityPtr {
    void* p;
    const bool* normal;
    ~EntityPtr() {
        if (!*normal) {
            sub_14007d7e0(&p);
        } else if (p != nullptr) {
            sub_1405f0550(p);
            sub_140af1ff0(p, 0xf8);
        }
    }
    void Reset() {
        void* e = p;
        sub_1405f0550(e);
        sub_140af1ff0(e, 0xf8);
        p = nullptr;
    }
};

inline void* NewEntity(u64 name_va) {
    void* mem = sub_140af2030(0xf8);
    auto g_mem = MakeGuard([&] { sub_140af1ff0(mem, 0xf8); });
    Str name(L(name_va));
    sub_1405ea620(mem, &name);
    g_mem.armed = false;
    return mem;
}

inline u8 FindAll3(const void* s, u64 a, u64 na, u64 b, u64 nb, u64 c, u64 nc) {
    return sub_140a3ac60(s, L(a), 0, na) + 1 != 0 && sub_140a3ac60(s, L(b), 0, nb) + 1 != 0 &&
           sub_140a3ac60(s, L(c), 0, nc) + 1 != 0;
}

// Skin registration as inlined three times in 0x1405b0cd0: text-style copies
// into an initializer_list, vector init (`vec_init`), animation strings,
// registry call, then ~skin and the copies in reverse.
template <int N>
u64 RegisterSkin(void* reg, const u8* const (&styles)[N], void (*vec_init)(void*, void*),
                 u64 fn_va, std::int32_t kind) {
    u8 alloc_dummy[8];
    alignas(16) u8 skin[0x100];
    InitSkinHead(skin);
    alignas(16) u8 copies[N][0x220];
    int ncopy = 0;
    auto g_copies = MakeGuard([&] {
        while (ncopy > 0) sub_1402c9270(copies[--ncopy]);
    });
    for (int i = 0; i < N; ++i) {
        sub_14049ff60(copies[i], styles[i]);
        ncopy = i + 1;
    }
    void* il[2] = {copies[0], reinterpret_cast<void*>(static_cast<std::uintptr_t>(N))};
    vec_init(skin + 0x08, il);
    auto g_vec = MakeGuard([&] { sub_1402bbac0(skin + 0x08); });
    sub_140075c40(skin + 0x60, L(0x140c89dee), alloc_dummy);  // "bounce"
    auto g_s60 = MakeGuard([&] { sub_140acf650(skin + 0x60); });
    sub_140075c40(skin + 0x80, L(0x140c89df5), alloc_dummy);  // "ease_in"
    g_s60.armed = false;
    g_vec.armed = false;
    auto g_skin = MakeGuard([&] { sub_14029ac90(skin); });
    F(u64, skin, 0xf0) = 0;
    std::memset(skin + 0xe0, 0, 16);
    Str fn(L(fn_va));
    Str name(L(0x140c8a68d));  // "test.native_dialog"
    return sub_1406b8f00(reg, &name, kind, &fn, skin);
}

// Parse a dialog text with a fresh std::function from 0x1406d6f20; the
// shared_ptr copy, the function and the text are full-expression temporaries.
template <class Pred>
void ParseCheck(void* reg, void* ctrl, u8* errors, u8* parsed, u64 text_va, Pred pred, u64 msg_va) {
    void* sp[2] = {reg, ctrl};
    if (ctrl != nullptr) AddRefTrap(ctrl);
    auto g_sp = MakeGuard([&] {
        if (ctrl != nullptr) sub_1400057b0(ctrl);
    });
    alignas(16) u8 fn[0x20];
    sub_1406d6f20(fn, sp, errors);
    auto g_fn = MakeGuard([&] { StdFnDestroy(fn); });
    Str text(L(text_va));
    u8 ok = sub_140781c90(&text, parsed, fn);
    if (ok != 0) ok = pred();
    Check(ok, msg_va);
}

inline void RenderFrame(void* entity) {
    sub_1405e3160();
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(0x4000);
    sub_14058fcb0(entity);
    sub_1405e3160();
}

inline void Click(u8* fx, void* root, u64 name_va) {
    u64 xy = PosOf(fx, name_va);
    Press(root, xy);
    Release(root, xy, 2);
}

// Live update helper: `text` built by 0x1405a1bf0, token string; returns the
// 0x14029e240 result while both strings are alive (caller checks).
template <class Use>
void WithDialogText(u64 dialog_va, u64 button_va, std::int32_t live, Use use) {
    alignas(8) u8 text[0x20];
    sub_1405a1bf0(text, L(dialog_va), L(button_va), live);
    auto g_text = MakeGuard([&] { sub_140acf650(text); });
    use(text);
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1405b0cd0  Client Lua native dialog suite driver: parser/layout/renderer/
// GPU-colour/glyphs/resize/retirement/cancel wire, the sub-tests 0x14059ed10,
// 0x1405a75d0, 0x1405a23b0, 0x1405a4100, 0x1405ae990, the live native dialog
// cases ("LuaLiveDialogFixture") and the sub-tests 0x1405a9d40, 0x1405a6030.
// Returns 1 on PASS; a std::exception is logged and 0 returned.
std::int32_t VerifyClientLuaNativeDialogSuite() {
    try {
        bool normal = false;
        void* out_ctrl = nullptr;  // rsp+0x118
        void* out_ptr = nullptr;   // rsp+0x110
        sub_1404a0c30(&out_ctrl, &out_ptr);
        void* reg = out_ptr;    // rsp+0x98
        void* ctrl = out_ctrl;  // rsp+0x90
        auto g_ctrl = MakeGuard([&] {
            if (ctrl != nullptr) sub_1400057b0(ctrl);
        });

        alignas(16) u8 styleA[0x220];  // rsp+0x9b0
        sub_14049fd00(styleA);
        auto g_A = MakeGuard([&] { sub_1402c9270(styleA); });
        sub_140acf670(styleA, 0, F(u64, styleA, 8), L(0x140c89de9), 4);  // "rect"
        F(u32, styleA, 0xa8) = 0x173451ff;
        alignas(16) u8 styleB[0x220];  // rsp+0x790
        sub_14049fd00(styleB);
        auto g_B = MakeGuard([&] { sub_1402c9270(styleB); });
        F(i32, styleB, 0x80) = 1;
        F(u64, styleB, 0x88) = F(u64, GB_GP(u8, 0x140c8bb78), 0);  // 0.05
        F(i32, styleB, 0xac) = 2000;
        F(u64, styleB, 0x98) = F(u64, GB_GP(u8, 0x140c8bb80), 0);  // 0.9
        sub_140acf670(styleB + 0x60, 0, F(u64, styleB, 0x68), L(0x140c8a675), 6);  // "center"
        alignas(16) u8 styleC[0x220];  // rsp+0x570
        sub_14049ff60(styleC, styleA);
        auto g_C = MakeGuard([&] { sub_1402c9270(styleC); });
        F(u32, styleC, 0xa8) = 0xffffff00;

        // --- register and parse "add_rainbow_text" -----------------------------
        u64 handle1;  // rsp+0xb0
        {
            const u8* const styles[3] = {styleA, styleB, styleC};
            handle1 = RegisterSkin(reg, styles, sub_1405123c0, 0x140c8a67c, 7);  // "add_rainbow_text"
        }
        alignas(16) u8 vec160[0x18];  // vector<string> rsp+0x160
        F(u64, vec160, 0x10) = 0;
        alignas(16) u8 P[0xb8];  // rsp+0x4b0
        InitParsed(P);
        std::memset(vec160, 0, 16);
        auto g_vec160 = MakeGuard([&] { sub_1400776c0(vec160); });
        auto g_P = MakeGuard([&] { sub_140293750(P); });
        ParseCheck(
            reg, ctrl, vec160, P, 0x140c8a6a0,
            [&]() -> u8 {
                if (F(u64, P, 0x20) - F(u64, P, 0x18) != 0xb0) return 0;
                return F(u64, vec160, 8) == F(u64, vec160, 0);
            },
            0x140c8a6e0);

        EntityPtr e1{nullptr, &normal};  // rsp+0xa0
        e1.p = NewEntity(0x140c8a703);   // "LuaDialogFixture"
        void* c1;
        {
            alignas(16) u8 cfg[0xa8];  // rsp+0x340
            InitCfg(cfg);
            float pos[2] = {20.0f, 20.0f};  // rsp+0x130
            void* sp[2] = {reg, ctrl};      // rsp+0x1e0
            auto g_cfg = MakeGuard([&] { sub_14029b150(cfg); });
            if (ctrl != nullptr) AddRefTrap(ctrl);
            auto g_sp = MakeGuard([&] {
                if (ctrl != nullptr) sub_1400057b0(ctrl);
            });
            c1 = sub_140588c40(e1.p, sp, F(void*, P, 0x18), pos, 240.0f, cfg);
        }
        u8* r1;  // gt::ClientLuaDialogRenderComponent
        {
            u8 ok = 0;
            if (c1 == nullptr) {
                r1 = nullptr;
            } else {
                void* comp;
                {
                    Str s(L(0x140c8a714));  // "LuaDialogRender"
                    comp = sub_1405e98f0(c1, &s);
                    r1 = static_cast<u8*>(comp);
                    if (comp != nullptr)
                        r1 = static_cast<u8*>(sub_140af27e0(comp, GB_G(void*, 0x140d06820),
                                                            GB_G(void*, 0x140d06960), 0));
                }
                if (comp != nullptr && r1 != nullptr) {
                    float sz[2];
                    sub_1405fa930(sz, c1);
                    if (sz[0] == 240.0f) {
                        float sz2[2];
                        sub_1405fa930(sz2, c1);
                        ok = sz2[1] == 48.0f;
                    }
                }
            }
            Check(ok, 0x140c8a728);
        }
        {
            Str s(L(0x140c8a761));  // "TouchHandler"
            if (sub_1405e98f0(c1, &s) != nullptr) {
                Check(0, 0x140c8a778);
            } else {
                Str s2(L(0x140c8a76e));  // "Button2D"
                Check(sub_1405e98f0(c1, &s2) == nullptr, 0x140c8a778);
            }
        }
        RenderFrame(e1.p);
        Check(F(u64, r1, 0x228) == 1 && F(u64, r1, 0x220) == 2, 0x140c8a7a8);
        {
            u32 c = sub_14058db40(22.0f, 22.0f);
            u8 ok;
            if (AbsDiff(c, 0, 0x17) <= 1 && AbsDiff(c, 8, 0x34) <= 1 && AbsDiff(c, 16, 0x51) <= 1) {
                ok = 1;
            } else {
                int vp[4] = {0, 0, 0, 0};  // rsp+0x2f0
                glGetIntegerv(0xba2, vp);  // GL_VIEWPORT
                u32 c2 = sub_14058db40(42.0f, 42.0f);
                u32 err = glGetError();
                double sh = static_cast<float>(*GB_G(int*, 0x140d099b0));
                double sw = static_cast<float>(*GB_G(int*, 0x140d099a0));
                sub_1405c0d60(L(0x140c8a7e8), c & 0xff, (c >> 8) & 0xff, (c >> 16) & 0xff, c >> 24,
                              c2 & 0xff, (c2 >> 8) & 0xff, (c2 >> 16) & 0xff, c2 >> 24, vp[0], vp[1],
                              vp[2], vp[3], sw, sh, err);
                ok = 0;
            }
            Check(ok, 0x140c8a858);
        }
        Check(CountGlyphPixels() > 4, 0x140c8a8a8);

        // --- register and parse "add_covered_text" -----------------------------
        u64 handle2;  // rsp+0xc8
        {
            const u8* const styles[2] = {styleB, styleA};
            handle2 = RegisterSkin(reg, styles, sub_140512360, 0x140c8a8d5, 8);  // "add_covered_text"
        }
        alignas(16) u8 vec140[0x18];  // vector<string> rsp+0x140
        F(u64, vec140, 0x10) = 0;
        alignas(16) u8 P2[0xb8];  // rsp+0x3f0
        InitParsed(P2);
        std::memset(vec140, 0, 16);
        auto g_vec140 = MakeGuard([&] { sub_1400776c0(vec140); });
        auto g_P2 = MakeGuard([&] { sub_140293750(P2); });
        ParseCheck(
            reg, ctrl, vec140, P2, 0x140c8a8e8,
            [&]() -> u8 { return F(u64, P2, 0x20) - F(u64, P2, 0x18) == 0x58; }, 0x140c8a910);

        EntityPtr e2{nullptr, &normal};  // rsp+0xa8
        e2.p = NewEntity(0x140c8a935);   // "LuaDialogOrderFixture"
        {
            alignas(16) u8 cfg[0xa8];  // rsp+0xbd0
            InitCfg(cfg);
            float pos[2] = {20.0f, 20.0f};  // rsp+0x180
            void* sp[2] = {reg, ctrl};      // rsp+0x220
            auto g_cfg = MakeGuard([&] { sub_14029b150(cfg); });
            if (ctrl != nullptr) AddRefTrap(ctrl);
            auto g_sp = MakeGuard([&] {
                if (ctrl != nullptr) sub_1400057b0(ctrl);
            });
            void* c2 = sub_140588c40(e2.p, sp, F(void*, P2, 0x18), pos, 240.0f, cfg);
            Check(c2 != nullptr, 0x140c8a950);
        }
        RenderFrame(e2.p);
        Check(CountGlyphPixels() == 0, 0x140c8a978);
        {
            Str name(L(0x140c8a68d));  // "test.native_dialog"
            sub_1406b7a70(reg, &name, handle2);
        }
        e2.Reset();

        // --- actual GenericDialog -------------------------------------------
        alignas(16) u8 fx[0x4f0];  // rsp+0xe10
        sub_140005810(fx);
        auto g_fx = MakeGuard([&] { sub_140298a90(fx); });
        alignas(16) u8 resize[0x28];  // rsp+0x240
        F(u64, resize, 0x00) = 0;
        F(u64, resize, 0x18) = 0;
        F(u64, resize, 0x20) = 0;
        std::memset(resize + 0x08, 0, 16);
        auto g_resize = MakeGuard([&] { sub_140082e60(resize + 0x08); });
        {
            alignas(16) void* sp[2] = {reg, ctrl};  // rsp+0x2a0
            if (ctrl != nullptr) AddRefTrap(ctrl);
            auto g_sp = MakeGuard([&] {
                if (sp[1] != nullptr) sub_1400057b0(sp[1]);
            });
            sub_14029a840(fx, sp);
        }
        {
            Str text(L(0x140c8a9a8));
            Check(sub_14029f8f0(fx, &text, resize, nullptr, 0, nullptr), 0x140c8aa30);
        }
        float cxy[2];  // rsp+0x108
        {
            alignas(8) u8 num[0x20];  // rsp+0x200
            sub_1400019a0(num, handle1);
            auto g_num = MakeGuard([&] { sub_140acf650(num); });
            u8* r = static_cast<u8*>(sub_140acf670(num, 0, 0, L(0x140c8aa76), 19));  // "LuaDialogComponent:"
            alignas(8) u8 key[0x20];  // rsp+0x1300
            StrMoveInline(key, r);
            auto g_key = MakeGuard([&] { sub_140acf650(key); });
            sub_1402ade20(cxy, fx, key);
        }
        Check(__builtin_fabsf(cxy[0]) <= __FLT_MAX__ && __builtin_fabsf(cxy[1]) <= __FLT_MAX__ &&
                  cxy[0] > 0.0f && cxy[1] > 0.0f,
              0x140c8aa90);
        {
            Str key(L(0x140c8a093));  // "value"
            alignas(8) u8 text[0x20];
            sub_1402ae1e0(text, fx, &key);
            auto g_text = MakeGuard([&] { sub_140acf650(text); });
            Check(sub_140076850(text, L(0x140c8aad7)), 0x140c8aae0);  // "Initial"
        }
        sub_1402b39b0(fx);
        sub_1402ab130(fx, resize);
        sub_1402b39b0(fx);
        {
            Str key(L(0x140c8a093));   // "value" rsp+0x2a0
            alignas(8) u8 text[0x20];  // rsp+0x340
            sub_1402ae1e0(text, fx, &key);
            auto g_text = MakeGuard([&] { sub_140acf650(text); });
            if (sub_140076850(text, L(0x140c8aad7))) {
                alignas(8) u8 num[0x20];  // rsp+0x1300
                sub_1400019a0(num, handle1);
                auto g_num = MakeGuard([&] { sub_140acf650(num); });
                void* r = sub_140ad1580(num, 0, L(0x140c8aa76));
                alignas(8) u8 key2[0x20];  // rsp+0xbd0
                sub_140ad27c0(key2, r);
                auto g_key2 = MakeGuard([&] { sub_140acf650(key2); });
                float xy[2];  // rsp+0x2f0
                sub_1402ade20(xy, fx, key2);
                if (xy[0] > 0.0f)
                    Check(1, 0x140c8ab10);
                else
                    Check(0, 0x140c8ab10);
            } else {
                Check(0, 0x140c8ab10);
            }
        }
        {
            Str name(L(0x140c8a68d));  // "test.native_dialog"
            sub_1406c3110(reg, &name, 7);
        }
        RenderFrame(e1.p);
        Check(F(u64, r1, 0x228) == 2 && F(u64, r1, 0x220) == 0, 0x140c8ab50);
        {
            u32 c = sub_14058db40(22.0f, 22.0f);
            Check(((c & 0xff) | ((c >> 8) & 0xff) | ((c >> 16) & 0xff)) == 0, 0x140c8ab98);
        }
        sub_1402b39b0(fx);

        // --- same-name re-registration ---------------------------------------
        u64 handle3;
        {
            const u8* const styles[2] = {styleA, styleB};
            handle3 = RegisterSkin(reg, styles, sub_140512360, 0x140c8a67c, 7);  // "add_rainbow_text"
        }
        sub_14058fcb0(e1.p);
        if (handle1 < handle3 && F(u64, r1, 0x220) == 0) {
            alignas(16) u8 cfg[0xa8];  // rsp+0x340
            InitCfg(cfg);
            float pos[2] = {0.0f, 0.0f};             // rsp+0xbd0
            alignas(16) void* src[2] = {reg, ctrl};  // rsp+0x110
            void* sp[2];                             // rsp+0x1300
            sp[0] = reg;
            sub_140077e00(&sp[1], &src[1]);
            void* sp_ctrl = sp[1];
            auto g_cfg = MakeGuard([&] { sub_14029b150(cfg); });
            auto g_sp = MakeGuard([&] {
                if (sp_ctrl != nullptr) sub_1400057b0(sp_ctrl);
            });
            void* c3 = sub_140588c40(e1.p, sp, F(void*, P, 0x18), pos, 200.0f, cfg);
            Check(c3 == nullptr, 0x140c8abc8);
        } else {
            Check(0, 0x140c8abc8);
        }
        sub_1402ab130(fx, resize);
        sub_1402b39b0(fx);
        sub_1402b6b50(fx);
        if (FxHasDialog(fx) && F(u8, fx, 0x238) == 0) sub_1402b6b50(fx);
        EmptyStr reply;  // rsp+0x1c0
        {
            u8 ok = sub_1402acfe0(fx, &reply);
            if (ok != 0) ok = FindAll3(&reply, 0x140c8ac0c, 0x14, 0x140c8a2cb, 0x1d, 0x140c8ac21, 0xe);
            Check(ok, 0x140c8ac30);
        }
        sub_140297e00(fx);
        Check(sub_1402ad230(fx) ^ 1, 0x140c8ac78);
        sub_1406c2930(reg);
        e1.Reset();

        sub_14059ed10();
        sub_1405a75d0();
        sub_1405a23b0();
        sub_1405a4100();
        sub_1405ae990();

        // --- live native dialog ----------------------------------------------
        {
            void* out2_ctrl = nullptr;  // rsp+0x128
            void* out2_ptr = nullptr;   // rsp+0x120
            sub_1404a0c30(&out2_ctrl, &out2_ptr);
            void* reg2 = out2_ptr;
            void* ctrl2 = out2_ctrl;  // rsp+0x98
            auto g_ctrl2 = MakeGuard([&] {
                if (ctrl2 != nullptr) sub_1400057b0(ctrl2);
            });
            alignas(16) u8 resize2[0x28];  // rsp+0x270
            F(u64, resize2, 0x00) = 0;
            F(u64, resize2, 0x18) = 0;
            std::memset(resize2 + 0x08, 0, 16);
            F(u64, resize2, 0x20) = 0;
            auto g_resize2 = MakeGuard([&] { sub_140082e60(resize2 + 0x08); });
            alignas(16) u8 fx2[0x4f0];  // rsp+0x1300
            sub_140005810(fx2);
            auto g_fx2 = MakeGuard([&] { sub_140298a90(fx2); });
            {
                alignas(16) void* sp[2] = {reg2, ctrl2};  // rsp+0x2f0
                if (ctrl2 != nullptr) AddRefTrap(ctrl2);
                auto g_sp = MakeGuard([&] {
                    if (sp[1] != nullptr) sub_1400057b0(sp[1]);
                });
                sub_14029a840(fx2, sp);
            }
            EntityPtr e3{nullptr, &normal};  // rsp+0xf0
            e3.p = NewEntity(0x140c8aca4);   // "LuaLiveDialogFixture"

            alignas(16) u8 replies[0x18];  // vector<string> rsp+0x180
            std::memset(replies, 0, 16);
            F(u64, replies, 0x10) = 0;
            auto g_replies = MakeGuard([&] { sub_1400776c0(replies); });
            void* conn_ctrl;  // rsp+0xa0
            {
                // boost::function holding a lambda that captures &replies
                // (trivial functor: vtable tagged with bit 0), moved into a
                // signal slot and connected to the fixture's reply signal.
                alignas(16) u8 bfn[0x20];  // rsp+0x340
                F(void*, bfn, 8) = replies;
                F(u64, bfn, 0) = reinterpret_cast<u64>(GB_GP(u8, 0x140c8ba80)) | 1;
                alignas(16) u8 slot[0x40];  // rsp+0xbd0
                std::memset(slot, 0, 0x20);
                {
                    auto g_pre = MakeGuard([&] {
                        BoostFnDestroy(bfn);
                        BoostFnDestroy(slot + 0x18);
                        sub_140078310(slot);
                    });
                    sub_1400ae450(bfn, slot + 0x18);
                    g_pre.armed = false;
                }
                BoostFnDestroy(bfn);
                auto g_slot = MakeGuard([&] { sub_14000eef0(slot); });
                alignas(16) void* conn[2];  // rsp+0x130
                sub_14008c840(conn, fx2 + 0x78, slot);
                conn_ctrl = conn[1];
            }
            auto g_conn = MakeGuard([&] {
                if (conn_ctrl != nullptr) sub_140001ae0(conn_ctrl);
            });

            {
                void* root = e3.p;
                WithDialogText(0x140c8acbe, 0x140c8acb9, 1, [&](u8* text) {  // "lua_8_1", "view"
                    Check(sub_14029f8f0(fx2, text, resize2, nullptr, 0, root), 0x140c8acc8);
                });
            }
            void* dlgR;  // rsp+0xb8
            {
                Str s(L(0x140c89e4e));  // "GenericDialog"
                dlgR = sub_1405e9310(e3.p, &s);
            }
            i32 gen = F(i32, fx2, 0x47c);  // rsp+0xb0
            if (dlgR == nullptr) {
                Check(0, 0x140c8acf0);
            } else {
                Str s(L(0x140c8a093));  // "value"
                Check(sub_1402adcd0(fx2, &s), 0x140c8acf0);
            }
            {
                Str s(L(0x140c8a0c6));  // "X"
                sub_1402b4bf0(fx2, &s);
            }
            void* cap = &e3.p;  // rsp+0xf8
            u8* other;
            {
                Str s(L(0x140c8ad15));  // "_button_other"
                other = static_cast<u8*>(sub_1405e9310(e3.p, &s));
            }
            alignas(16) u8 pix[0x18];  // vector<u32> rsp+0x1a0
            sub_1405a9960(pix, &cap, other);
            auto g_pix = MakeGuard([&] {
                u8* b = F(u8*, pix, 0);
                if (b != nullptr) sub_140af1ff0(b, F(u8*, pix, 0x10) - b);
            });
            float alpha_rest;
            {
                Str s(L(0x140c8a17d));  // "alpha"
                alpha_rest = VarGetFloat(static_cast<u8*>(sub_1405cfad0(other + 0x78, &s)));
            }
            u8* pix_end = F(u8*, pix, 8);    // rsp+0xa8
            u8* pix_begin = F(u8*, pix, 0);  // rsi
            Check(pix_end != pix_begin, 0x140c8ad28);
            u64 view_xy = PosOf(fx2, 0x140c8ad5e);  // "_button_view"
            Press(e3.p, view_xy);
            sub_140597490(e3.p, fx2);
            Check(F(u64, replies, 8) == F(u64, replies, 0), 0x140c8ad70);
            Release(e3.p, view_xy, 2);
            {
                Str s(L(0x140c8ad15));  // "_button_other" rsp+0x220
                float oxy[2];           // rsp+0x200
                sub_1402ade20(oxy, fx2, &s);
                void* root = e3.p;
                u8* touch = F(u8*, sub_140008d50(), 0x9b8);
                float o80 = F(float, touch, 0x80);
                float o7c = F(float, touch, 0x7c);
                F(u16, touch, 0x78) = 0;
                std::memset(touch + 0x90, 0, 16);
                F(u8, touch, 0x7a) = 1;
                F(float, touch, 0x7c) = oxy[0];
                F(float, touch, 0x80) = oxy[1];
                F(float, touch, 0x84) = o7c;
                F(float, touch, 0x88) = o80;
                Variant48 va, vb, vc;
                VarInitHead(va.b, 1);
                F(u32, va.b, 0x10) = 0;  // 0.0f
                VarInitHead(vb.b, 3);
                std::memcpy(vb.b + 0x10, oxy, 8);
                VarInitHead(vc.b, 5);
                F(u32, vc.b, 0x10) = 3;
                VariantList8 list;  // rsp+0xbd0
                {
                    auto g_a = MakeGuard([&] { sub_140622750(va.b); });
                    auto g_b = MakeGuard([&] { sub_140622750(vb.b); });
                    auto g_c = MakeGuard([&] { sub_140622750(vc.b); });
                    sub_1400072b0(list.b, va.b, vb.b, vc.b);
                }
                auto g_list = MakeGuard([&] {
                    for (u8* e = list.b + 0x240; e != list.b;) {
                        e -= 0x48;
                        sub_140622750(e);
                    }
                });
                Str func(L(0x140c8a1cd));  // "pos2d"
                Str comp(L(0x140c8a1d3));  // "OnInput"
                sub_1405ec030(root, &comp, list.b, &func);
            }
            {
                Str s(L(0x140c8a17d));  // "alpha"
                float a = VarGetFloat(static_cast<u8*>(sub_1405cfad0(other + 0x78, &s)));
                Check(alpha_rest > a, 0x140c8ada8);
            }
            sub_140597490(e3.p, fx2);
            if (FxHasDialog(fx2) && F(u8, fx2, 0x238) == 0) {
                Str s(L(0x140c89e4e));  // "GenericDialog"
                void* r = sub_1405e9310(e3.p, &s);
                Check(dlgR == r && gen == F(i32, fx2, 0x47c), 0x140c8ade0);
            } else {
                Check(0, 0x140c8ade0);
            }
            {
                u8 ok = 0;
                if (VecBytes(replies) == 0x20)
                    ok = FindAll3(F(void*, replies, 0), 0x140c8ae28, 0x14, 0x140c8ae3d, 0x14, 0x140c8a2e9, 0xf);
                Check(ok, 0x140c8ae58);
            }
            {
                Str s(L(0x140c8a17d));  // "alpha"
                u8* v = static_cast<u8*>(sub_1405cfad0(other + 0x78, &s));
                if (alpha_rest == VarGetFloat(v)) {
                    alignas(16) u8 pix2[0x18];  // rsp+0x2a0
                    sub_1405a9960(pix2, &cap, other);
                    u8* b2 = F(u8*, pix2, 0);
                    u8* e2end = F(u8*, pix2, 8);
                    u8* c2 = F(u8*, pix2, 0x10);
                    auto g_pix2 = MakeGuard([&] {
                        if (b2 != nullptr) sub_140af1ff0(b2, c2 - b2);
                    });
                    if (e2end - b2 == pix_end - pix_begin && SameU32(b2, e2end, pix_begin)) {
                        Str s1(L(0x140c8a76e));  // "Button2D"
                        u8* comp = static_cast<u8*>(sub_1405e98f0(other, &s1));
                        Str s2(L(0x140c8aea2));  // "disabled"
                        u8* dv = static_cast<u8*>(sub_1405cfad0(comp + 0x40, &s2));
                        Check(VarGetU32(dv) == 0, 0x140c8aeb0);
                    } else {
                        Check(0, 0x140c8aeb0);
                    }
                } else {
                    Check(0, 0x140c8aeb0);
                }
            }
            {
                Str s(L(0x140c8ad15));  // "_button_other"
                float xy[2];            // rsp+0x340
                sub_1402ade20(xy, fx2, &s);
                sub_1405a0980(e3.p, xy, 3);
            }
            sub_140597490(e3.p, fx2);
            Click(fx2, e3.p, 0x140c8ad15);  // "_button_other"
            sub_140597490(e3.p, fx2);
            Click(fx2, e3.p, 0x140c8af1b);  // "input_checkbox|enabled"
            sub_140597490(e3.p, fx2);
            if (VecBytes(replies) == 0x20) {
                Str s(L(0x140c8af95));  // "enabled"
                u8 on = sub_1402ae410(F(void*, fx2, 0x248), &s);
                if (on != 0) {
                    Check(0, 0x140c8af38);
                } else {
                    alignas(16) u8 pix3[0x18];  // rsp+0x340
                    sub_1405a9960(pix3, &cap, other);
                    u8* b3 = F(u8*, pix3, 0);
                    u8* e3end = F(u8*, pix3, 8);
                    u8* c3 = F(u8*, pix3, 0x10);
                    auto g_pix3 = MakeGuard([&] {
                        if (b3 != nullptr) sub_140af1ff0(b3, c3 - b3);
                    });
                    if (e3end - b3 == pix_end - pix_begin) {
                        if (SameU32(b3, e3end, pix_begin)) on = 1;
                        Check(on, 0x140c8af38);
                    } else {
                        Check(0, 0x140c8af38);
                    }
                }
            } else {
                Check(0, 0x140c8af38);
            }
            sub_1402ab130(fx2, resize2);
            void* dlg2;  // rsp+0xa8
            {
                Str s(L(0x140c89e4e));  // "GenericDialog"
                dlg2 = sub_1405e9310(e3.p, &s);
            }
            Click(fx2, e3.p, 0x140c8ad15);  // "_button_other"
            sub_140597490(e3.p, fx2);
            Check((VecBytes(replies) == 0x20 && FxHasDialog(fx2)) ? static_cast<u8>(F(u8, fx2, 0x238) ^ 1) : 0,
                  0x140c8afa0);
            Click(fx2, e3.p, 0x140c8ad5e);  // "_button_view"
            sub_140597490(e3.p, fx2);
            Check((VecBytes(replies) == 0x20 && FxHasDialog(fx2)) ? static_cast<u8>(F(u8, fx2, 0x238) ^ 1) : 0,
                  0x140c8afe0);
            {
                Str tok(L(0x140c8b011));  // "lua_8_99"
                WithDialogText(0x140c8b01f, 0x140c8b01a, 1, [&](u8* text) {  // "lua_8_2", "back"
                    if (sub_14029e240(fx2, text, &tok, resize2)) {
                        Check(0, 0x140c8b068);
                        return;
                    }
                    Str tok2(L(0x140c8acbe));  // "lua_8_1"
                    WithDialogText(0x140c8b01f, 0x140c8b01a, 0, [&](u8* text2) {
                        if (sub_14029e240(fx2, text2, &tok2, resize2)) {
                            Check(0, 0x140c8b068);
                            return;
                        }
                        Str tok3(L(0x140c8acbe));   // "lua_8_1"
                        Str text3(L(0x140c8b028));  // "set_dialog_live|1|..."
                        if (sub_14029e240(fx2, &text3, &tok3, resize2)) {
                            Check(0, 0x140c8b068);
                        } else {
                            Str g(L(0x140c89e4e));  // "GenericDialog"
                            void* r = sub_1405e9310(e3.p, &g);
                            if (dlg2 == r)
                                Check(sub_140076850(fx2 + 0x3f0, L(0x140c8acbe)), 0x140c8b068);
                            else
                                Check(0, 0x140c8b068);
                        }
                    });
                });
            }
            {
                Str tok(L(0x140c8acbe));  // "lua_8_1"
                WithDialogText(0x140c8b01f, 0x140c8b01a, 1, [&](u8* text) {  // "lua_8_2", "back"
                    Check(sub_14029e240(fx2, text, &tok, resize2), 0x140c8b0c0);
                });
            }
            {
                Str g(L(0x140c89e4e));  // "GenericDialog"
                void* r = sub_1405e9310(e3.p, &g);
                if (dlg2 == r && gen == F(i32, fx2, 0x47c) &&
                    sub_140076850(fx2 + 0x3f0, L(0x140c8b01f))) {  // "lua_8_2"
                    Str key(L(0x140c8a093));                        // "value"
                    alignas(8) u8 text[0x20];
                    sub_1402ae1e0(text, fx2, &key);
                    auto g_text = MakeGuard([&] { sub_140acf650(text); });
                    if (sub_140076850(text, L(0x140c8a0c8))) {  // "InitialX"
                        Str v(L(0x140c8ad5e));                  // "_button_view"
                        if (sub_1405e9310(e3.p, &v) != nullptr) {
                            Check(0, 0x140c8b100);
                        } else {
                            Str b(L(0x140c8b0ed));  // "_button_back"
                            Check(sub_1405e9310(e3.p, &b) != nullptr, 0x140c8b100);
                        }
                    } else {
                        Check(0, 0x140c8b100);
                    }
                } else {
                    Check(0, 0x140c8b100);
                }
            }
            {
                Str s(L(0x140c8b14e));  // "ic_size2d"
                if (sub_1405e98f0(dlg2, &s) != nullptr) {
                    Check(0, 0x140c8b170);
                } else {
                    Str c(L(0x140c8b158));  // "GenericDialogClosing"
                    Check(sub_1405e9310(e3.p, &c) == nullptr, 0x140c8b170);
                }
            }
            {
                Str tok(L(0x140c8acbe));  // "lua_8_1"
                WithDialogText(0x140c8b1b6, 0x140c8b1b1, 1, [&](u8* text) {  // "lua_8_3", "next"
                    Check(sub_14029e240(fx2, text, &tok, resize2) ^ 1, 0x140c8b1c0);
                });
            }
            Click(fx2, e3.p, 0x140c8b0ed);  // "_button_back"
            sub_140597490(e3.p, fx2);
            {
                u8 ok = 0;
                char* end = F(char*, replies, 8);
                if (end - F(char*, replies, 0) == 0x40) {
                    ok = sub_140a3ac60(end - 0x20, L(0x140c8b1f8), 0, 0x14) + 1 != 0 &&
                         sub_140a3ac60(F(char*, replies, 8) - 0x20, L(0x140c8b20d), 0, 0x14) + 1 != 0 &&
                         sub_140a3ac60(F(char*, replies, 8) - 0x20, L(0x140c8b222), 0, 0x12) + 1 == 0;
                }
                Check(ok, 0x140c8b238);
            }
            sub_1402b6b50(fx2);
            {
                u8 ok = 0;
                bool tail = true;
                if (FxHasDialog(fx2)) {
                    bool open = true;
                    if (F(u8, fx2, 0x238) == 0) {
                        sub_1402b6b50(fx2);
                        open = FxHasDialog(fx2);
                    }
                    if (open) {
                        ok = F(u8, fx2, 0x238);
                        if (ok == 0) tail = false;
                    }
                }
                if (tail) {
                    ok = 0;
                    char* end = F(char*, replies, 8);
                    if (end - F(char*, replies, 0) == 0x60)
                        ok = sub_140a3ac60(end - 0x20, L(0x140c8a2cb), 0, 0x1d) + 1 != 0;
                }
                Check(ok, 0x140c8b288);
            }
            {
                Str tok(L(0x140c8b01f));  // "lua_8_2"
                WithDialogText(0x140c8b1b6, 0x140c8b1b1, 1, [&](u8* text) {  // "lua_8_3", "next"
                    Check(sub_14029e240(fx2, text, &tok, resize2) ^ 1, 0x140c8b2c8);
                });
            }
            sub_140297e00(fx2);
            {
                void* root = e3.p;
                WithDialogText(0x140c8b2f9, 0x140c8b2f5, 1, [&](u8* text) {  // "lua_8_4", "old"
                    Check(sub_14029f8f0(fx2, text, resize2, nullptr, 0, root), 0x140c8b308);
                });
            }
            void* dlg3;
            {
                Str g(L(0x140c89e4e));  // "GenericDialog"
                dlg3 = sub_1405e9310(e3.p, &g);
            }
            std::int64_t before;
            {
                u64 xy = PosOf(fx2, 0x140c8b329);  // "_button_old"
                Press(e3.p, xy);
                Release(e3.p, xy, 2);
                before = VecBytes(replies);
            }
            {
                Str tok(L(0x140c8b2f9));  // "lua_8_4"
                WithDialogText(0x140c8b33b, 0x140c8b335, 1, [&](u8* text) {  // "lua_8_5", "fresh"
                    Check(sub_14029e240(fx2, text, &tok, resize2), 0x140c8b348);
                });
            }
            sub_140597490(e3.p, fx2);
            if (before == VecBytes(replies) && sub_140076850(fx2 + 0x3f0, L(0x140c8b33b))) {
                Str g(L(0x140c89e4e));  // "GenericDialog"
                void* r = sub_1405e9310(e3.p, &g);
                Check(dlg3 == r, 0x140c8b380);
            } else {
                Check(0, 0x140c8b380);
            }
            std::int64_t count = before >> 5;
            Click(fx2, e3.p, 0x140c8b3bf);  // "_button_fresh"
            sub_140597490(e3.p, fx2);
            Check((VecBytes(replies) >> 5) == count + 1, 0x140c8b3d0);
            Click(fx2, e3.p, 0x140c89e5c);  // "button_quick_exit"
            sub_140597490(e3.p, fx2);
            {
                u8 ok;
                if (FxHasDialog(fx2) && F(u8, fx2, 0x238) == 0)
                    ok = 0;
                else
                    ok = (VecBytes(replies) >> 5) == count + 2;
                Check(ok, 0x140c8b410);
            }
            sub_140297e00(fx2);
            {
                void* root = e3.p;
                WithDialogText(0x140c8b44f, 0x140c8b448, 0, [&](u8* text) {  // "lua_8_6", "legacy"
                    Check(sub_14029f8f0(fx2, text, resize2, nullptr, 0, root), 0x140c8b458);
                });
            }
            Click(fx2, e3.p, 0x140c8b477);  // "_button_legacy"
            sub_140597490(e3.p, fx2);
            Check(FxHasDialog(fx2) ? static_cast<u8>((F(u8, fx2, 0x238) ^ 1) ^ 1) : 0, 0x140c8b488);
            sub_140297e00(fx2);
            sub_1406c2930(reg2);
            {
                void* e = e3.p;
                e3.p = nullptr;
                if (e != nullptr) {
                    sub_1405f0550(e);
                    sub_140af1ff0(e, 0xf8);
                }
            }
            // Reset touch slots {2, 3} (table 0x140c8ba90), index clamped to 11.
            for (int k = 0; k < 2; ++k) {
                std::int64_t idx = GB_GP(const i32, 0x140c8ba90)[k];
                u8* touch = F(u8*, sub_140008d50(), 0x9b8);
                u8* t = idx > 11 ? touch + 0x1b8 : touch + idx * 0x28;
                F(u8, t, 2) = 0;
                F(u16, t, 0) = 0;
                F(float, t, 0x04) = -1.0f;
                F(float, t, 0x08) = -1.0f;
                F(float, t, 0x0c) = -1.0f;
                F(float, t, 0x10) = -1.0f;
                std::memset(t + 0x18, 0, 16);
            }
            sub_140305160(L(0x140c8b4c0));
            normal = true;
        }
        sub_1405a9d40();
        sub_1405a6030();
        sub_140305160(L(0x140c8b550));
    } catch (const std::exception& e) {
        sub_1405c0d60(L(0x140c8b5b5), e.what());  // "Client Lua native dialog: %s"
        return 0;
    }
    return 1;
}

}  // namespace gt::testharness

GB_HOOK(0x1405ae990, gt::testharness::VerifyClientLuaNativeDialogSkin)
GB_HOOK(0x1405b0cd0, gt::testharness::VerifyClientLuaNativeDialogSuite)
