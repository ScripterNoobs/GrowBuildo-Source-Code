// Batch gt-0274 (work/batches.json index 273): gt-app functions at
// 0x1403e93e0..0x1403f1e6d.
//
// Mostly std::function invokers / managers and helpers around the native
// reconnect verification harness (GT_VERIFY_ON_RECONNECT) and the PauseMenu /
// ConsoleInputBG / GameMenu / ToolSelectMenu UI lookups, plus a few world /
// NativeWinterBackground helpers.
//
//  * 0x1403e9690  operator<<(ostream&, std::quoted(const std::string&))
//                 (libstdc++ __quoted_string_impl with an inlined ostringstream).
//  * 0x1403e9b30  reconnect UI driver: builds 16 std::function objects on the
//                 stack (managers from the table at 0x140c43798) and calls
//                 through them.
//  * 0x1403f15f0  invoker: "GameMenu" / "ConsoleInputBG" / "ToolSelectMenu"
//                 teardown, throws logic_error("reconnect named owner unavailable").
//  * 0x1403f1800..0x1403f1950  std::function _M_manager instances for
//                 locally stored stateless / pointer functors.
//
// Translated from the objdump listing (out/cache/text.dis); Hex-Rays used as a
// hint only.
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <new>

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
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
void sub_140075c40(void* out_str, const char* s, void* alloc);    // std::string(const char*, const allocator&)
void sub_1400883a0(void* str, const char* p, std::uint64_t n);    // string::_M_construct(p, p + n)
void sub_140acf650(void* str);                                    // string::_M_dispose
void sub_140ad2440(void* dst, const void* src);                   // string::_M_assign
void sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                   std::uint64_t n2);                             // string::_M_replace
void* sub_140aeb180(void* os, const char* s, std::int64_t n);     // __ostream_insert
void* sub_140a8b4b0(void* os, char c);                            // ostream::put
void sub_140ae79c0(void* ios);                                    // ios_base::ios_base
void sub_140ae7a60(void* ios);                                    // ios_base::~ios_base
void sub_140ae89c0(void* ios, void* sb);                          // basic_ios::init
void sub_140ace190(void* loc);                                    // locale::locale
void sub_140ace280(void* loc);                                    // locale::~locale
void sub_140ae3bf0(void* oss);                                    // ~basic_ostringstream

// original code
void sub_1400111d0(void* app);
void* sub_14030d300();
std::uint64_t sub_14077bdc0(void* a, std::uint32_t id, float x, float y, std::int32_t a5,
                            std::int32_t a6, std::int32_t a7, std::int32_t a8, void* cbs, void* fn,
                            void* a11);
std::uint64_t sub_1405c51a0(std::uint32_t id, float a, float b, float c, float d);
void sub_140628ce0(void* p);
std::uint64_t sub_1402fa4f0(void* p);
std::uint64_t sub_1402fa1e0(void* p);
void sub_1405f0550(void* p);
std::uint64_t sub_14006d8d0(void* app);
std::uint64_t sub_1402d2350(void* p);
std::uint64_t sub_1401704c0(void* p, float f);
void* sub_1403e8c90(void* functor, void* unused, const std::string* name);
std::uint64_t sub_1403eb9e0(void* tree, void* node);
void sub_1405c6140(void* p, void* v);
void sub_1405c6480(void* p);
}

namespace gt::ui {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

template <class T>
inline T& F(void* base, i64 off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

using Manager = u64 (*)(void* dst, void* src, int op);

// libstdc++ std::function layout; destroys its target like ~_Function_base.
struct Fn {
    void* storage[2];  // +0x00
    Manager mgr;       // +0x10
    void* inv;         // +0x18
    ~Fn() {
        if (mgr != nullptr) mgr(this, this, 3);
    }
};
static_assert(sizeof(Fn) == 0x20);
static_assert(offsetof(Fn, mgr) == 0x10);

// std::function::operator(): throws bad_function_call when empty, then calls
// _M_invoker(&_M_functor, args...) (arguments forwarded by reference).
template <class R, class... A>
inline R Invoke(Fn& f, A*... a) {
    if (f.mgr == nullptr) sub_140b99cb0();
    return reinterpret_cast<R (*)(Fn*, A*...)>(f.inv)(&f, a...);
}

// std::string built by an out-of-line original constructor; destroyed only
// when construction completed.
struct OutStr {
    alignas(8) unsigned char b[32];
    bool live = false;
    std::string& s() { return *reinterpret_cast<std::string*>(b); }
    void Make(const char* lit) {
        char alloc;
        sub_140075c40(b, lit, &alloc);
        live = true;
    }
    void Kill() {
        if (live) {
            live = false;
            s().~basic_string();
        }
    }
    ~OutStr() { Kill(); }
};

[[noreturn]] void ThrowLogic(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        struct FreeOnThrow {
            void* e;
            ~FreeOnThrow() {
                if (e) sub_140af2410(e);
            }
        } guard{e};
        sub_140aa5ba0(e, what);
        guard.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// Lazily created application singleton behind the refptr at 0x140d04b70.
inline char* AppSingleton() {
    char* p = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (p == nullptr) {
        p = static_cast<char*>(sub_140af2030(0x115f0));
        try {
            sub_1400111d0(p);
        } catch (...) {
            sub_140af1ff0(p, 0x115f0);
            throw;
        }
        *GB_G(void**, 0x140d04b70) = p;
    }
    return p;
}

// ---- inlined std::__cxx11::ostringstream (ostream +0, stringbuf +8, ios +0x70)
struct Oss {
    alignas(16) char o[0x178];
    char* vtt1;
    char* vtt2;
};

inline void OssInit(Oss& s) {
    char* o = s.o;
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
    s.vtt1 = vtt[1];
    s.vtt2 = vtt[2];
    F<char*>(o, 0) = s.vtt1;
    i64 vb = *reinterpret_cast<i64*>(s.vtt1 - 0x18);
    F<char*>(o, vb) = s.vtt2;
    sub_140ae89c0(o + vb, nullptr);
    F<u64>(o, 0) = vt_oss;
    F<u64>(o, 8) = vt_sb;
    for (int i = 0x10; i < 0x40; i += 8) F<u64>(o, i) = 0;
    F<char*>(o, 0x70) = GB_G(char*, 0x140d08cf0) + 0x40;
    sub_140ace190(o + 0x40);
    char* vt_strbuf = GB_G(char*, 0x140d08cc0);
    F<u32>(o, 0x48) = 0x10;
    F<char*>(o, 0x50) = o + 0x60;
    F<char*>(o, 8) = vt_strbuf + 0x10;
    F<u8>(o, 0x60) = 0;
    F<u64>(o, 0x58) = 0;
    sub_140ae89c0(ios, o + 8);
}

// result = oss.str() (inlined basic_stringbuf::str()).
inline void OssStr(Oss& s, void* result) {
    char* o = s.o;
    char* pptr = F<char*>(o, 0x30);
    if (pptr != nullptr) {
        char* egptr = F<char*>(o, 0x20);
        char* pbase = F<char*>(o, 0x28);
        char* hi = pptr;
        if (egptr >= pptr) hi = egptr;
        if (egptr == nullptr) hi = pptr;
        sub_140acf670(result, 0, 0, pbase, static_cast<u64>(hi - pbase));
    } else {
        sub_140ad2440(result, o + 0x50);
    }
}

// ~ostringstream (inlined).
inline void OssDestroy(Oss& s) {
    char* o = s.o;
    F<char*>(o, 0) = GB_G(char*, 0x140d08cf0) + 0x18;
    F<char*>(o, 0x70) = GB_G(char*, 0x140d08cf0) + 0x40;
    {
        char* sp = F<char*>(o, 0x50);
        if (sp != o + 0x60) sub_140af1ff0(sp, F<u64>(o, 0x60) + 1);
    }
    F<char*>(o, 8) = GB_G(char*, 0x140d08f30) + 0x10;
    sub_140ace280(o + 0x40);
    F<char*>(o, 0) = s.vtt1;
    F<char*>(o, *reinterpret_cast<i64*>(s.vtt1 - 0x18)) = s.vtt2;
    F<char*>(o, 0x70) = GB_G(char*, 0x140d092a0) + 0x10;
    sub_140ae7a60(o + 0x70);
}

// operator<<(ostream&, char): __ostream_insert when width != 0, else put.
inline void* PutChar(void* os, char* c) {
    char* o = static_cast<char*>(os);
    i64 vb = *reinterpret_cast<i64*>(F<char*>(o, 0) - 0x18);
    if (F<i64>(o, vb + 0x10) != 0)
        sub_140aeb180(os, c, 1);
    else
        sub_140a8b4b0(os, *c);
    return os;
}

// Releases a handle through the singleton at 0x14030d300 (vtable slot 0x30,
// skipped when it is the no-op 0x1404b42f0).
// The handle is re-read from *slot after the singleton call, like the original.
inline void ReleaseHandle(void* slot) {
    void* r = sub_14030d300();
    auto fn = GB_VCALL(void(void*, void*), r, 0x30);
    if (GB_RUNTIME_TO_VA(reinterpret_cast<void*>(fn)) != 0x1404b42f0) fn(r, *static_cast<void**>(slot));
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1403e93e0: invoker (functor = {app}, const u32& id, const float& x, const float& y).
void Invoke_1403e93e0(void** functor, const u32* id, const float* x, const float* y) {
    Fn fn{{nullptr, nullptr}, nullptr, nullptr};
    Fn cbs[3]{{{nullptr, nullptr}, nullptr, nullptr},
              {{nullptr, nullptr}, nullptr, nullptr},
              {{nullptr, nullptr}, nullptr, nullptr}};
    sub_14077bdc0(*functor, *id, *x, *y, 0, 0, 0, 0, cbs, &fn, nullptr);
}

// 0x1403e9570: invoker (functor, const float (&)[4], const u32& id).
u64 Invoke_1403e9570(void* /*functor*/, const float* v, const u32* id) {
    return sub_1405c51a0(*id, v[0], v[1], v[2], v[3]);
}

// 0x1403e95a0: invoker (functor = {obj}).
void Invoke_1403e95a0(void** functor) {
    char* o = static_cast<char*>(*functor);
    if (F<u8>(o, 0x24c) != 0) {
        F<u32>(o, 0x248) = 0;
        sub_140628ce0(o + 0x1a0);
        F<u8>(o, 0x24c) = 0;
    }
}

// 0x1403e95e0: invoker (functor = {obj}): releases the two handles once.
void Invoke_1403e95e0(void** functor) {
    char* o = static_cast<char*>(*functor);
    if (F<u8>(o, 0x24c) != 0) return;
    if (F<void*>(o, 0x230) != nullptr) {
        ReleaseHandle(o + 0x230);
        F<void*>(o, 0x230) = nullptr;
    }
    if (F<void*>(o, 0x238) != nullptr) {
        ReleaseHandle(o + 0x238);
        F<void*>(o, 0x238) = nullptr;
    }
    F<u8>(o, 0x240) = 0;
    F<u8>(o, 0x24c) = 1;
}

// 0x1403e9690: operator<<(std::ostream&, std::quoted(const std::string&)).
// q = _Quoted_string {const std::string* str; char delim; char escape}.
void* QuotedInsert(void* os, const void* q) {
    const std::string* str = *static_cast<const std::string* const*>(q);
    Oss s;
    OssInit(s);
    void* o = s.o;
    void* ret;
    try {
        char c0 = F<char>(const_cast<void*>(q), 8);
        PutChar(o, &c0);
        const char* p = str->data();
        const char* e = p + str->size();
        for (; p != e; ++p) {
            char ch = *p;
            char esc = F<char>(const_cast<void*>(q), 9);
            if (F<char>(const_cast<void*>(q), 8) == ch || esc == ch) {
                char t = esc;
                PutChar(o, &t);
            }
            char t2 = ch;
            PutChar(o, &t2);
        }
        char c1 = F<char>(const_cast<void*>(q), 8);
        PutChar(o, &c1);
        std::string out;
        OssStr(s, &out);
        ret = sub_140aeb180(os, out.data(), static_cast<i64>(out.size()));
    } catch (...) {
        sub_140ae3bf0(o);
        throw;
    }
    OssDestroy(s);
    return ret;
}

// 0x1403e9b30: reconnect UI driver.
void ReconnectUiDriver(void* app) {
    const Manager* T = GB_GP(const Manager, 0x140c43798);
    struct Hooks {
        Fn f[12];
    };
    struct Ctx {
        Hooks* hooks;
        Fn g[4];
    };
    Hooks h{{
        {{nullptr, nullptr}, T[0], GB_GP(char, 0x1403e7d70)},   // +0x000
        {{nullptr, nullptr}, T[5], GB_GP(char, 0x1403e7dc0)},   // +0x020
        {{app, nullptr}, T[1], GB_GP(char, 0x1403e8c90)},       // +0x040
        {{nullptr, nullptr}, T[2], GB_GP(char, 0x1403e8b50)},   // +0x060
        {{nullptr, nullptr}, T[3], GB_GP(char, 0x1403f14a0)},   // +0x080
        {{nullptr, nullptr}, T[4], GB_GP(char, 0x1403e8b20)},   // +0x0a0
        {{app, nullptr}, T[6], GB_GP(char, 0x1403e8db0)},       // +0x0c0
        {{nullptr, nullptr}, T[7], GB_GP(char, 0x1403e7e10)},   // +0x0e0
        {{app, nullptr}, T[8], GB_GP(char, 0x1403e8ed0)},       // +0x100
        {{app, nullptr}, T[9], GB_GP(char, 0x1403e8b10)},       // +0x120
        {{nullptr, nullptr}, T[10], GB_GP(char, 0x1403e8ef0)},  // +0x140
        {{app, nullptr}, T[11], GB_GP(char, 0x1403f15f0)},      // +0x160
    }};
    Ctx c{&h,
          {
              {{app, nullptr}, T[12], GB_GP(char, 0x1403e8fc0)},
              {{app, nullptr}, T[13], GB_GP(char, 0x1403e9050)},
              {{app, nullptr}, T[14], GB_GP(char, 0x1403ef3e0)},
              {{app, nullptr}, T[15], GB_GP(char, 0x1403efa00)},
          }};

    {
        std::string name("PauseMenu", 9);
        void* tmp80 = app;
        void* menu = sub_1403e8c90(&h.f[2], &tmp80, &name);
        if (menu != nullptr) {
            tmp80 = menu;
            u8 b58 = 1;
            Invoke<void>(h.f[3], &tmp80, &b58);
            u32 e = Invoke<u32>(h.f[4]);
            tmp80 = menu;
            u8 b44 = 1;
            u32 i48 = 0x1f3;
            u32 i50 = 0;
            u32 i58 = e;
            Invoke<void>(h.f[5], &tmp80, &b44, &i48, &i50, &i58);
            u64 r15 = Invoke<u64>(h.f[1]);
            u32 e2 = Invoke<u32>(h.f[4]);
            std::string ev("OnDelete", 8);
            u64 q48 = r15;
            u64 q50 = reinterpret_cast<u64>(menu);
            u32 i40 = 0x1f4;
            u64 q58 = 0;
            u32 i44 = e2;
            Invoke<void>(h.f[6], &q48, &q50, &i40, &ev, &q58, &i44);
        }
    }

    Hooks* hk = c.hooks;
    if (Invoke<u32>(hk->f[7]) == 1) {
        u64 q80 = 0;
        u8 b58 = 1;
        u8 b60 = 0;
        Invoke<void>(hk->f[8], &q80, &b58, &b60);
        Invoke<void>(hk->f[9]);
    }
    Invoke<void>(hk->f[10]);
    const char* names[3] = {GB_GP(const char, 0x140c4146a),   // "ConsoleInputBG"
                            GB_GP(const char, 0x140c41479),   // "GameMenu"
                            GB_GP(const char, 0x140c41482)};  // "ToolSelectMenu"
    for (int i = 0; i < 3; ++i) {
        OutStr s;
        s.Make(names[i]);
        u64 q60 = Invoke<u64>(hk->f[0]);
        u8 b50 = 1;
        Invoke<void>(hk->f[11], &q60, &s.s(), &b50);
    }
    {
        u32 i58 = 0x11c;
        u32 i60 = 4;
        u32 i80 = 0;
        Invoke<void>(c.g[1], &i58, &i60, &i80);
        i60 = 0x12c;
        i80 = 1;
        if (Invoke<u32>(c.g[0], &i60, &i80) != 0) {
            i60 = 0x74;
            i80 = 4;
            if (Invoke<u32>(c.g[0], &i60, &i80) != 0) {
                Invoke<void>(c.g[2]);
                i58 = 0x12c;
                i60 = 1;
                i80 = 0;
                Invoke<void>(c.g[1], &i58, &i60, &i80);
            }
        }
    }
    Invoke<void>(c.g[3]);
}

}  // namespace gt::ui

GB_HOOK(0x1403e93e0, gt::ui::Invoke_1403e93e0)
GB_HOOK(0x1403e9570, gt::ui::Invoke_1403e9570)
GB_HOOK(0x1403e95a0, gt::ui::Invoke_1403e95a0)
GB_HOOK(0x1403e95e0, gt::ui::Invoke_1403e95e0)
GB_HOOK(0x1403e9690, gt::ui::QuotedInsert)
GB_HOOK(0x1403e9b30, gt::ui::ReconnectUiDriver)

// ===========================================================================
// Part 2: reconnect verification state machine, analytics invoker, map/vector
// helpers.
extern "C" {
std::uint64_t sub_140305160(const char* fmt, ...);                // self-test logger
std::uint64_t sub_1405c0d60(const char* fmt, ...);                // failure logger
void* sub_140008d50();                                            // GetApp
void sub_140abd5c0(void* e, const char* what);                    // std::runtime_error(const char*)
void sub_140abd840(void* e);                                      // ~runtime_error
void sub_14023abe0(void* p, std::uint32_t ms);
void sub_14028d360(void* p, void* name, std::uint64_t a, std::uint64_t b);
void sub_1400ae450(void* src_fn, void* dst_fn);
void sub_14008c840(void* conn, void* signal, void* slot);
void sub_140001ae0(void* counted);
void sub_14000eef0(void* slot);
void sub_140078310(void* slot);
bool sub_14029f8f0(void* mgr, void* text, void* a3, std::uint64_t a4, std::uint32_t a5, std::uint64_t a6);
void sub_140134fd0(void* p);
void sub_140158960(void* ctx, std::uint32_t a, std::uint32_t ms);
bool sub_1402ad230(void* p);
void** sub_140132e50(void* p);
void sub_1407db1f0(std::uint64_t a, void* p);
void sub_14030a6a0(void* out_str);
void* sub_1407926c0(void* result, void* a, void* opts);
}

namespace gt::ui {

namespace {

[[noreturn]] void ThrowRuntime(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        struct FreeOnThrow {
            void* e;
            ~FreeOnThrow() {
                if (e) sub_140af2410(e);
            }
        } guard{e};
        sub_140abd5c0(e, what);
        guard.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// boost::function: vtable pointer (bit 0 = trivially copyable functor) + buffer.
struct BoostFn {
    u64 vt;
    void* buf[3];
};

inline void BoostFnDestroy(BoostFn* f) {
    u64 v = f->vt;
    if (v != 0 && (v & 1) == 0) {
        auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(v & ~u64{1});
        if (mgr != nullptr) mgr(f->buf, f->buf, 2);
    }
}

// Pending timer message payload "OnReconnect" (11 bytes).
inline bool IsOnReconnect(char* m) {
    if (F<u64>(m, 0x2d0) != 11) return false;
    const char* s = F<const char*>(m, 0x2c8);
    u64 a;
    u32 b;
    std::memcpy(&a, s, 8);
    if (a != 0x6e6e6f6365526e4full) return false;  // "OnReconn"
    std::memcpy(&b, s + 7, 4);
    return b == 0x7463656eu;                         // "nect"
}

}  // namespace

// 0x1403ea8f0: native reconnect / ENet queue fixture state machine.
i32 ReconnectFixtureStep(char* t) {
    if (getenv(GB_GP(const char, 0x140c413ac)) != nullptr && F<u8>(t, 0xa8c) == 0) {  // "GT_VERIFY_ON_RECONNECT"
        F<u8>(t, 0xa8c) = 1;
        F<u64>(t, 0xec68) = 0x3c00000064ull;
        F<u8>(t, 0xedbc) = 1;
        sub_14023abe0(t + 0xec98, 6000);
        F<u8>(t, 0xe5b1) = 1;
        {
            OutStr s;
            s.Make(GB_GP(const char, 0x140c41491));  // "DummyReconnect"
            sub_14028d360(t + 0xbaa8, s.b, 0, 0);
        }
        {
            alignas(16) unsigned char slot[0x40];
            std::memset(slot, 0, 0x20);
            BoostFn tmp;
            tmp.vt = reinterpret_cast<u64>(GB_GP(char, 0x140c43710)) | 1;
            tmp.buf[0] = t;
            try {
                sub_1400ae450(&tmp, slot + 0x18);
            } catch (...) {
                BoostFnDestroy(&tmp);
                BoostFnDestroy(reinterpret_cast<BoostFn*>(slot + 0x18));
                sub_140078310(slot);
                throw;
            }
            BoostFnDestroy(&tmp);
            void* conn[2];
            try {
                sub_14008c840(conn, F<void*>(t, 0xbbb0), slot);
            } catch (...) {
                sub_14000eef0(slot);
                throw;
            }
            if (conn[1] != nullptr) sub_140001ae0(conn[1]);
            sub_14000eef0(slot);
        }
        bool ok;
        {
            OutStr s;
            s.Make(GB_GP(const char, 0x140c414a0));  // dummy reconnect dialog text
            ok = sub_14029f8f0(t + 0xbb38, s.b, t + 0xeb80, 0, 0, 0);
        }
        if (!ok) return -1;
    }

    const char* kFail = GB_GP(const char, 0x140c41528);  // "Native ENet queue fixture FAILED: %s"
    u32 st = F<u32>(t, 0xe5c8);
    char* q = t + 0xdc00;
    void* q50 = q;
    void* ctx[2] = {q, &q50};

    if (st == 0) {
        F<u8>(t, 0x10ea1) = 0;
        F<u8>(sub_140008d50(), 0x1e4) = 0;
        sub_140134fd0(q);
        if ((F<u32>(t, 0xe5b4) | F<u32>(t, 0xe5b8)) != 0) {
            sub_1405c0d60(kFail, GB_GP(const char, 0x140c41500));  // "inactive state scheduled a reconnect"
            return -1;
        }
        sub_140158960(ctx, 0, 2000);
        F<u32>(t, 0xe5c8) = 1;
        return 0;
    }

    if (st <= 3) {
        u32 c = F<u32>(t, 0xe5b8);
        if (c < st) return 0;
        u32 r11 = F<u32>(t, 0xe5c4);
        if (F<u32>(t, 0xe5cc) < r11) {
            sub_1405c0d60(kFail, GB_GP(const char, 0x140c41550));  // "actual callback delivered before ..."
            return -1;
        }
        if (st != c) {
            sub_1405c0d60(kFail, GB_GP(const char, 0x140c415f8));  // "wrong actual delivery count/remaining target"
            return -1;
        }
        char* g = GB_G(char*, 0x140d04a50);
        char* heads[2] = {g + 8, g + 0x20};
        i32 n = 0;
        for (char* h : heads) {
            for (char* node = F<char*>(h, 0); node != h; node = F<char*>(node, 0)) {
                char* m = F<char*>(node, 0x10);
                if (F<u64>(m, 0x2c0) != F<u64>(t, 0xe5a8)) continue;
                if (!IsOnReconnect(m)) ThrowRuntime(GB_GP(const char, 0x140c415a0));
                ++n;
                if (F<u32>(m, 0x14) != F<u32>(t, 0xe5c0) || r11 != F<u32>(m, 0x2c) - F<u32>(t, 0xe5bc))
                    ThrowRuntime(GB_GP(const char, 0x140c415a0));  // "actual reconnect Message payload/timer mismatch"
                if (F<i32>(m, 0x78) != 0 || F<i32>(m, 0xc0) != 0 || F<i32>(m, 0x108) != 0 ||
                    F<i32>(m, 0x150) != 0 || F<i32>(m, 0x198) != 0 || F<i32>(m, 0x1e0) != 0)
                    ThrowRuntime(GB_GP(const char, 0x140c415d0));  // "reconnect Message gained arguments"
            }
        }
        if (n != 0) {
            sub_1405c0d60(kFail, GB_GP(const char, 0x140c415f8));
            return -1;
        }
        if (st == 1) {
            sub_140158960(ctx, 1, 0xffffffb3u);
            F<u32>(t, 0xe5c8) = 2;
            return 0;
        }
        if (st == 2) {
            F<u8>(sub_140008d50(), 0x1e4) = 1;
            sub_140158960(ctx, 0, 2000);
            F<u32>(t, 0xe5c8) = 3;
            return 0;
        }
        F<u8>(sub_140008d50(), 0x1e4) = 0;
        F<u32>(t, 0xe5c8) = 4;
        if (F<u32>(t, 0xe5b4) != 3 || F<u8>(t, 0xedd9) == 0 || F<u8>(t, 0x10ea6) != 0 ||
            F<u32>(t, 0xef08) != 0) {
            sub_1405c0d60(kFail, GB_GP(const char, 0x140c41628));  // "mapped reconnect flags not owned by real login"
            return -1;
        }
        if (getenv(GB_GP(const char, 0x140c41657)) != nullptr) {  // "GT_VERIFY_SESSION_TRACKING"
            if (F<void*>(t, 0x10e98) == nullptr) {
                void** r = sub_140132e50(q);
                sub_1407db1f0(0, static_cast<char*>(*r) + 0x110);
            }
            if (F<u32>(*F<char**>(t, 0x10e98), 0x10c) != 1) {
                sub_1405c0d60(kFail, GB_GP(const char, 0x140c41678));  // "offline actual SDK analytics event count"
                return -1;
            }
            sub_140305160(GB_GP(const char, 0x140c416a8));
        }
        sub_140305160(GB_GP(const char, 0x140c41738));
    }

    if (getenv(GB_GP(const char, 0x140c413ac)) == nullptr) return 1;
    void** owner = F<void**>(t, 0xbab8);
    if (owner != nullptr && *owner != nullptr) {
        u32 sec = F<u32>(sub_140008d50(), 0x1cc) / 500u;
        if (sec == GB_G(u32, 0x140b9b2c0)) return 0;
        GB_G(u32, 0x140b9b2c0) = sec;
        char* g = GB_G(char*, 0x140d04a50);
        char* heads[2] = {g + 8, g + 0x20};
        u32 n = 0;
        for (char* h : heads) {
            for (char* node = F<char*>(h, 0); node != h; node = F<char*>(node, 0)) {
                char* m = F<char*>(node, 0x10);
                void* target = F<void*>(t, 0xbab8);
                if (target != nullptr) target = *static_cast<void**>(target);
                if (F<void*>(m, 0x2b8) != target) continue;
                ++n;
                u32 sys = F<u32>(sub_140008d50(), 0x1cc);
                char* app = static_cast<char*>(sub_140008d50());
                // "Native pause pending: timer%u delivery%u game%u system%u"
                sub_140305160(GB_GP(const char, 0x140c41810), F<u32>(m, 0x14), F<u32>(m, 0x2c),
                              F<u32>(app, 0x1d4), sys);
            }
        }
        char* app = static_cast<char*>(sub_140008d50());
        sub_140305160(GB_GP(const char, 0x140c41850), n, static_cast<u32>(F<u8>(app, 0x1e4)));
        return 0;
    }
    if (F<u8>(t, 0xe5b1) != 0 || F<u8>(t, 0xedbc) != 0 || (F<u32>(t, 0xedc0) | F<u32>(t, 0xa88)) != 0 ||
        sub_1402ad230(t + 0xbb38))
        return -1;
    if (F<u8>(t, 0xa8d) == 0) {
        sub_140305160(GB_GP(const char, 0x140c41880));
        F<u8>(t, 0xa8d) = 1;
    }
    return 1;
}

// 0x1403eb1f0: std::string copy of element idx of the vector<string> at self+8
// (empty string when out of range).
void* StringAt(void* result, char* self, i32 idx) {
    char* b = F<char*>(self, 8);
    i64 cnt = (F<char*>(self, 0x10) - b) >> 5;
    F<void*>(result, 0) = static_cast<char*>(result) + 0x10;
    if (idx >= static_cast<i32>(cnt) || idx < 0) {
        F<u8>(result, 0x10) = 0;
        F<u64>(result, 8) = 0;
        return result;
    }
    char* e = b + (static_cast<u64>(static_cast<u32>(idx)) << 5);
    sub_1400883a0(result, F<const char*>(e, 0), F<u64>(e, 8));
    return result;
}

// 0x1403eb260: analytics OSMessage invoker (functor = {owner}, Obj* const& target,
// const int& kind, std::string&& event, std::string&& key, std::string&& data).
void AnalyticsInvoke(void** functor, void** target, const i32* kind, std::string* a4, std::string* a5,
                     std::string* a6) {
    std::string s6(std::move(*a6));
    std::string s5(std::move(*a5));
    std::string s4(std::move(*a4));
    i32 k = *kind;
    void* obj = *target;
    char* vt = *static_cast<char**>(obj);
    i64 slot = k == 0 ? 0x58 : (k == 1 ? 0x60 : 0x68);
    u32 expect = k == 0 ? 0x21u : (k == 1 ? 0x29u : 0x2au);
    auto fn = F<void (*)(void*, std::string*, std::string*, std::string*)>(vt, slot);
    {
        std::string c6(s6);
        std::string c5(s5);
        std::string c4(s4);
        if (GB_RUNTIME_TO_VA(reinterpret_cast<void*>(fn)) != 0x1403e7fb0) fn(obj, &c4, &c5, &c6);
    }
    char* app = static_cast<char*>(sub_140008d50());
    char* e = F<char*>(app, 0x7e8);  // back() of the OSMessage deque (element size 0x198)
    if (F<char*>(app, 0x7f0) == e) e = F<char*>(F<char*>(app, 0x800), -8) + 0x198;
    bool same = F<u32>(e, -0x88) == expect;
    if (same) {
        u64 l = F<u64>(e, -0x60);
        same = l == s4.size() && (l == 0 || std::memcmp(F<const char*>(e, -0x68), s4.data(), l) == 0);
    }
    if (same) {
        u64 l = F<u64>(e, -0x38);
        same = l == s5.size() && (l == 0 || std::memcmp(F<const char*>(e, -0x40), s5.data(), l) == 0);
    }
    if (same) {
        u64 l = F<u64>(e, -0x18);
        same = l == s6.size() && (l == 0 || std::memcmp(F<const char*>(e, -0x20), s6.data(), l) == 0);
    }
    if (!same) ThrowLogic(GB_GP(const char, 0x140c41940));  // "actual SDK analytics OSMessage differs"
    F<u32>(*functor, 0x10c) += 1;
    if (getenv(GB_GP(const char, 0x140c41657)) != nullptr) {  // "GT_VERIFY_SESSION_TRACKING"
        sub_140305160(GB_GP(const char, 0x140c41968), static_cast<u32>(k), s4.data(), s5.data(), s6.data(),
                      F<u32>(*functor, 0x10c));
    }
}

namespace {
inline void DestroyMapNode(char* x) {
    char* vb = F<char*>(x, 0x40);
    if (vb != nullptr) sub_140af1ff0(vb, static_cast<u64>(F<char*>(x, 0x50) - vb));
    char* sp = F<char*>(x, 0x20);
    if (sp != x + 0x30) sub_140af1ff0(sp, F<u64>(x, 0x30) + 1);
    sub_140af1ff0(x, 0x58);
}
}  // namespace

// 0x1403eb9e0: _Rb_tree<std::string, pair<const string, vector<T>>>::_M_erase
// (the original unrolls the recursion eight levels deep).
void MapErase(void* tree, char* x) {
    while (x != nullptr) {
        MapErase(tree, F<char*>(x, 0x18));
        char* y = F<char*>(x, 0x10);
        DestroyMapNode(x);
        x = y;
    }
}

// 0x1403ebdd0: destructor (map at +0x40, vector<string> at +0x28, std::function at +8).
void ObjDtor_1403ebdd0(char* self) {
    F<char*>(self, 0) = GB_G(char*, 0x140d081d0) + 0x10;
    char* x = F<char*>(self, 0x50);
    while (x != nullptr) {
        sub_1403eb9e0(self + 0x40, F<char*>(x, 0x18));
        char* y = F<char*>(x, 0x10);
        DestroyMapNode(x);
        x = y;
    }
    char* e = F<char*>(self, 0x30);
    char* b = F<char*>(self, 0x28);
    for (char* p = b; p != e; p += 0x20) {
        char* sp = F<char*>(p, 0);
        if (sp != p + 0x10) sub_140af1ff0(sp, F<u64>(p, 0x10) + 1);
    }
    b = F<char*>(self, 0x28);
    if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F<char*>(self, 0x38) - b));
    Manager m = F<Manager>(self, 0x18);
    if (m != nullptr) m(self + 8, self + 8, 3);
}

// 0x1403ebec0: creates the 0x28-byte object (vtable 0x140c43440) holding a
// sub-object at +8 built from *arg.
void** MakeObj_1403ebec0(void** result, void* /*unused*/, void** arg) {
    void* v = *arg;
    char* p = static_cast<char*>(sub_140af2030(0x28));
    F<u32>(p, 0x20) = 0;
    F<void*>(p, 0) = GB_GP(char, 0x140c43440);
    F<u64>(p, 8) = 0;
    F<u64>(p, 0x10) = 0;
    F<u64>(p, 0x18) = 0;
    try {
        sub_1405c6140(p + 8, v);
    } catch (...) {
        sub_1405c6480(p + 8);
        sub_140af1ff0(p, 0x28);
        throw;
    }
    *result = p;
    return result;
}

// 0x1403ebf40: opens the UI options record (sub_1407926c0) with the default
// string, the app string at app+0x10ec0 and a lambda callback.
void* OpenWithOptions(void* result, void* a2) {
    struct Opts {
        u64 head;
        std::string s1;
        std::string s2;
        Fn fn{{nullptr, nullptr}, nullptr, nullptr};
    } o;
    static_assert(offsetof(Opts, s1) == 8 && offsetof(Opts, s2) == 0x28 && offsetof(Opts, fn) == 0x48);
    o.head = 0x100000002ull;
    {
        alignas(8) unsigned char raw[32];
        sub_14030a6a0(raw);
        std::string& tmp = *reinterpret_cast<std::string*>(raw);
        o.s1 = std::move(tmp);
        tmp.~basic_string();
    }
    sub_140ad2440(&o.s2, static_cast<char*>(sub_140008d50()) + 0x10ec0);
    {
        Fn old{{o.fn.storage[0], o.fn.storage[1]}, o.fn.mgr, o.fn.inv};
        o.fn.storage[0] = nullptr;
        o.fn.storage[1] = nullptr;
        o.fn.mgr = GB_G(Manager, 0x140c43818);
        o.fn.inv = GB_GP(char, 0x1403e92c0);
    }
    sub_1407926c0(result, a2, &o);
    return result;
}

}  // namespace gt::ui

GB_HOOK(0x1403ea8f0, gt::ui::ReconnectFixtureStep)
GB_HOOK(0x1403eb1f0, gt::ui::StringAt)
GB_HOOK(0x1403eb260, gt::ui::AnalyticsInvoke)
GB_HOOK(0x1403eb9e0, gt::ui::MapErase)
GB_HOOK(0x1403ebdd0, gt::ui::ObjDtor_1403ebdd0)
GB_HOOK(0x1403ebec0, gt::ui::MakeObj_1403ebec0)
GB_HOOK(0x1403ebf40, gt::ui::OpenWithOptions)
