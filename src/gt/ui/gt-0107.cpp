// Batch gt-0107 (index 106): gt-app functions 0x1401900f0..0x140198b50,
// translated from text/chunks/14018d670.asm and the ida-full Hex-Rays output.
//
//   * 0x1401900f0: boost::function functor_manager of the small lambda
//       NativeWorldSelectMenu::ShowLoadingMessage(std::string const&)::
//       {lambda(Entity*)#1} (typeinfo 0x140be7c70), capturing a
//       {pointer, sp_counted_base*} weak reference (weak count at +0xc).
//   * 0x1401901d0: _Sp_counted_ptr_inplace::_M_get_deleter (make_shared tag).
//   * 0x140190230 / 0x140190370: copy of that weak reference.
//   * 0x140190250: std::vector<16-byte movable pair>::_M_realloc_append(T&&).
//   * 0x140190400: JSON status line of the world-select menu (test harness,
//       inlined std::ostringstream).
//   * 0x1401910a0, 0x140191420, 0x140191460, 0x140191550, 0x140191790,
//       0x1401917f0: destructors of std::function aggregates (one owned
//       polymorphic object in 0x1401910a0, devirtualised).
//   * 0x1401911b0 / 0x1401912c0 / 0x140191370: float add / mul / sub with
//       explicit NaN-payload propagation (quietened operand NaNs,
//       canonical NaN 0x140be7da4 for invalid results).
//   * 0x140191640: copy constructor of three std::function members.
//   * 0x140191930: builds an 8-std::function callback set and calls
//       0x14080ad20.
//   * 0x140193e00 .. 0x140198b50: see the comments at each function.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using i64 = std::int64_t;
using u64 = std::uint64_t;

#define F(T, P, OFF) GB_FIELD(T, P, OFF)

struct RawString {  // std::__cxx11::string
    char* ptr;
    u64 len;
    union {
        u64 cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

struct Vec2 {
    float x, y;
};
static_assert(sizeof(Vec2) == 8);

using FnMgr = u64 (*)(void*, void*, int);

struct RawFunction {  // std::function<...>
    u64 storage[2];
    FnMgr manager;  // +0x10
    void* invoker;  // +0x18
};
static_assert(offsetof(RawFunction, manager) == 0x10);
static_assert(sizeof(RawFunction) == 0x20);

// boost::detail::sp_counted_base / std::_Sp_counted_base: vtable, use, weak.
struct CountedBase {
    void** vtable;  // +0x00
    i32 use;        // +0x08
    i32 weak;       // +0x0c
};
static_assert(offsetof(CountedBase, weak) == 0xc);

}  // namespace

extern "C" {
void* sub_140af2030(u64 size);                                   // operator new
void sub_140af1ff0(void* p, u64 size);                           // operator delete(void*, size_t)
void sub_140acf650(void* str);                                   // string::_M_dispose (dtor)
RawString* sub_140acf670(void* str, u64 pos, u64 n1, const char* s, u64 n2);  // _M_replace
void sub_140ad2440(void* dst, const void* src);                  // string::_M_assign
void sub_140075c40(RawString* out, const char* s, void* alloc);  // string(const char*)
[[noreturn]] void sub_140b99a30(const char* what);               // __throw_length_error
bool sub_140a847f0(const void* a, const void* b);                // type_info::operator==
void sub_14008c2e0(void* cb);                                    // weak release
u64 sub_140188f00(u64 a, void* b);
char* sub_140008d50();                                           // GetApp()
u64 sub_1401865d0(void* self, void* str, u32 v);
u32 sub_1400eeb70();                                             // current tick (ms)
void sub_140088ca0(void* slots, void* variant);                  // Variant onChanged
char* sub_1405cfad0(void* db, void* name);                       // VariantDB::GetVar
char* sub_1405e98f0(void* entity, void* name);                   // GetComponentByName
void sub_1405fa930(Vec2* out, void* entity);                     // GetSize2D
void sub_1405faaa0(Vec2* out, void* entity);                     // GetPos2D
void sub_1407c7e80(void* self, u64 a, u32 b);
u64 sub_1407c73b0(void* self);                                   // deleting dtor (devirtualised)

// std::ostream / ostringstream pieces
void sub_140ae79c0(void* ios);                                   // ios_base::ios_base
void sub_140ae7a60(void* ios);                                   // ios_base::~ios_base
void sub_140ae89c0(void* ios, void* sb);                         // basic_ios::init
void sub_140ace190(void* loc);                                   // locale::locale
void sub_140ace280(void* loc);                                   // locale::~locale
void sub_140ae3bf0(void* oss);                                   // ~basic_ostringstream
void* sub_140aeb180(void* os, const char* s, i64 n);             // __ostream_insert
void* sub_140a8cca0(void* os, i32 v);                            // ostream << int
void* sub_140a8db10(void* os, u32 v);                            // ostream << unsigned
void* sub_140a8c550(void* os, double v);                         // ostream << double
void* sub_140a8c2f0(void* os, u32 v);                            // ostream << bool
void* sub_140a8b4b0(void* os, u32 c);                            // ostream::put

void sub_14080ad20(i32 a, float b, void* c, i32 d, void* fns);
u64 sub_140191550(void* fns);                                    // ~8 std::functions
u64 sub_14024d490(void*);
u64 sub_140254790(void*);
u64 sub_1402504d0(void*);
u64 sub_14024d560(void*);
u64 sub_1402506e0(void*);
void sub_1400111d0(void* app);                                   // application ctor
u64 sub_1405f3410(void* a, u32 b, u32 c, u32 d);
u64 sub_1405f3ae0(void* a, u32 b, u32 c, u32 d, u32 e);
void sub_140077ce0(void* cb);                                    // _M_release_last_use_cold
void sub_140001a90(void* cb);                                    // sp_counted_base::release
void sub_140001bd0(void* gcl);                                   // ~garbage_collecting_lock
void sub_140b6df20(void* buf);                                   // ~auto_buffer body
void sub_1400888e0(void* body, void* gcl);                       // dec_slot_refcount
u64 sub_1400014a0(void* cb);                                     // sp_counted_base::destroy
}

namespace {

inline void DisposeInline(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// Inline construction of a short literal into an SSO string.
inline void SsoInit(RawString* s, const char* lit, u64 n) {
    s->ptr = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->len = n;
}

// Landing pad of a local std::string: destructor on unwind.
struct StrGuard {
    RawString* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct DeleteGuard {
    void* p;
    u64 size;
    ~DeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, size);
    }
};

// Lazily constructed application singleton (pointer variable reached through
// the .refptr slot at 0x140d04b70).
inline char* AppLazy() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        {
            DeleteGuard g{app, 0x115f0};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

// Weak-count increment with the original's overflow trap.
inline void WeakAddRef(CountedBase* cb) {
    if (__atomic_add_fetch(&cb->weak, 1, __ATOMIC_SEQ_CST) == 0) __builtin_trap();
}

inline void DestroyFunction(RawFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

// Destroy n std::function members laid out at stride 0x20, last first.
inline void DestroyFunctions(void* base, int n) {
    RawFunction* f = static_cast<RawFunction*>(base);
    for (int i = n - 1; i >= 0; --i) DestroyFunction(&f[i]);
}

// --- inlined std::ostringstream (GCC __cxx11) ------------------------------
struct OSS {  // std::__cxx11::ostringstream, 0x180 bytes
    u64 os_vptr;         // +0x00
    u64 sb_vptr;         // +0x08
    u64 sb_ptrs[6];      // +0x10 eback gptr egptr pbase pptr epptr
    u64 sb_locale;       // +0x40
    u32 sb_mode;         // +0x48
    u32 pad_4c;
    RawString sb_str;    // +0x50
    u64 ios[0x110 / 8];  // +0x70 basic_ios<char>
};
static_assert(offsetof(OSS, sb_locale) == 0x40);
static_assert(offsetof(OSS, sb_str) == 0x50);
static_assert(offsetof(OSS, ios) == 0x70);
static_assert(sizeof(OSS) == 0x180);

struct OssVt {
    u64 oss;  // ostringstream vtable
    u64 r12;  // VTT[1]
    u64 r13;  // VTT[2]
};

inline OssVt OssConstruct(OSS* s) {
    OssVt v;
    v.oss = *GB_G(u64*, 0x140d08cf0);
    char* ios = reinterpret_cast<char*>(s->ios);
    sub_140ae79c0(ios);
    std::memset(ios + 0xe8, 0, 0x20);
    F(u16, ios, 0xe0) = 0;
    F(u64, ios, 0) = *GB_G(u64*, 0x140d092a0) + 0x10;
    F(u64, ios, 0xd8) = 0;
    u64* vtt = *GB_G(u64**, 0x140d07dd0);
    v.r12 = vtt[1];
    v.r13 = vtt[2];
    s->os_vptr = v.r12;
    F(u64, s, F(i64, v.r12, -0x18)) = v.r13;
    sub_140ae89c0(ios, nullptr);
    s->os_vptr = v.oss + 0x18;
    s->sb_vptr = *GB_G(u64*, 0x140d08f30) + 0x10;
    for (int i = 0; i < 6; ++i) s->sb_ptrs[i] = 0;
    F(u64, ios, 0) = v.oss + 0x40;
    sub_140ace190(&s->sb_locale);
    u64 strbuf_vt = *GB_G(u64*, 0x140d08cc0);
    s->sb_mode = 0x10;
    s->sb_str.buf[0] = 0;
    s->sb_vptr = strbuf_vt + 0x10;
    s->sb_str.ptr = s->sb_str.buf;
    s->sb_str.len = 0;
    sub_140ae89c0(ios, &s->sb_vptr);
    return v;
}

// os << char (inlined operator<<(ostream&, char)) on any ostream.
inline void PutChar(void* os, char c) {
    char tmp = c;
    i64 vb = F(i64, F(u64, os, 0), -0x18);
    if (F(u64, os, vb + 0x10) != 0)
        sub_140aeb180(os, &tmp, 1);
    else
        sub_140a8b4b0(os, static_cast<u8>(c));
}

// s.str() into an unconstructed std::string (inlined).
inline void OssStr(OSS* s, RawString* out) {
    out->buf[0] = 0;
    out->ptr = out->buf;
    out->len = 0;
    u64 pptr = s->sb_ptrs[4];
    if (pptr != 0) {
        u64 eg = s->sb_ptrs[2];
        u64 hi = pptr;
        if (eg >= pptr) hi = eg;
        if (eg == 0) hi = pptr;
        u64 pbase = s->sb_ptrs[3];
        sub_140acf670(out, 0, 0, reinterpret_cast<const char*>(pbase), hi - pbase);
    } else {
        sub_140ad2440(out, &s->sb_str);
    }
}

inline void OssDestroy(OSS* s, const OssVt& v) {
    char* ios = reinterpret_cast<char*>(s->ios);
    s->os_vptr = v.oss + 0x18;
    F(u64, ios, 0) = v.oss + 0x40;
    DisposeInline(&s->sb_str);
    s->sb_vptr = *GB_G(u64*, 0x140d08f30) + 0x10;
    sub_140ace280(&s->sb_locale);
    s->os_vptr = v.r12;
    F(u64, s, F(i64, v.r12, -0x18)) = v.r13;
    F(u64, ios, 0) = *GB_G(u64*, 0x140d092a0) + 0x10;
    sub_140ae7a60(ios);
}

struct OssGuard {
    OSS* s;
    bool armed = true;
    ~OssGuard() {
        if (armed) sub_140ae3bf0(s);
    }
};

}  // namespace

#define S(VA) GB_GP(const char, VA)

namespace gt::ui {

// 0x1401900f0: boost::function functor_manager for the in-place lambda of
// NativeWorldSelectMenu::ShowLoadingMessage (captures a weak reference).
// ops: 0 clone, 1 move, 2 destroy, 3 check type, 4 get type.
void ShowLoadingMessageLambdaManager(u64* in, u64* out, u32 op) {
    if (op == 4) {
    get_type:
        out[0] = reinterpret_cast<u64>(GB_GP(void, 0x140be7c70));
        F(u16, out, 8) = 0;
        return;
    }
    if (op <= 1) {
        u64 cb = in[1];
        out[0] = in[0];
        out[1] = cb;
        if (cb != 0) WeakAddRef(reinterpret_cast<CountedBase*>(cb));
        if (op == 1) {
            void* icb = reinterpret_cast<void*>(in[1]);
            if (icb != nullptr) sub_14008c2e0(icb);
        }
        return;
    }
    if (op == 2) {
        CountedBase* cb = reinterpret_cast<CountedBase*>(out[1]);
        if (cb != nullptr && __atomic_sub_fetch(&cb->weak, 1, __ATOMIC_SEQ_CST) == 0)
            reinterpret_cast<void (*)(void*)>(cb->vtable[3])(cb);
        return;
    }
    if (op != 3) goto get_type;
    {
        bool eq = sub_140a847f0(reinterpret_cast<void*>(out[0]), GB_GP(void, 0x140be7c70));
        out[0] = eq ? reinterpret_cast<u64>(in) : 0;
    }
}

// 0x1401901d0: _Sp_counted_ptr_inplace::_M_get_deleter(const type_info&).
void* SpInplaceGetDeleter(char* self, const void* ti) {
    if (ti == GB_GP(void, 0x140be7c60)) return self + 0x10;
    if (sub_140a847f0(ti, GB_GP(void, 0x140be7c50))) return self + 0x10;
    return nullptr;
}

// 0x140190220: forwards (*a1, a2 + 0x20) to 0x140188f00.
u64 Forward188f00(u64* a1, char* a2) { return sub_140188f00(*a1, a2 + 0x20); }

// 0x140190230 / 0x140190370: copy a weak reference {ptr, counted base}
// (only the first word is written: the second is copied by the caller).
u64 CopyWeakRef(u64* dst, u64* src) {
    u64 p = *src;
    *dst = p;
    if (p != 0) WeakAddRef(reinterpret_cast<CountedBase*>(p));
    return p;
}
u64 CopyWeakRef2(u64* dst, u64* src) {
    u64 p = *src;
    *dst = p;
    if (p != 0) WeakAddRef(reinterpret_cast<CountedBase*>(p));
    return p;
}

// 0x140190250: std::vector<{u64,u64}>::_M_realloc_append(T&&) (the moved-from
// element is zeroed).
void Vec16ReallocAppend(u64* v, u64* elem) {
    char* end = reinterpret_cast<char*>(v[1]);
    char* begin = reinterpret_cast<char*>(v[0]);
    i64 bytes = end - begin;
    i64 n = bytes >> 4;
    if (n == 0x7ffffffffffffffLL) sub_140b99a30(S(0x140be6760));  // "vector::_M_realloc_append"
    i64 grow = n != 0 ? n : 1;
    u64 cap = static_cast<u64>(grow + n);
    if (cap > 0x7ffffffffffffffULL) cap = 0x7ffffffffffffffULL;
    u64 cap_bytes = cap << 4;
    char* mem = static_cast<char*>(sub_140af2030(cap_bytes));
    u64* slot = reinterpret_cast<u64*>(mem + bytes);
    slot[0] = elem[0];
    slot[1] = elem[1];
    elem[0] = 0;
    elem[1] = 0;
    char* new_end;
    if (end == begin) {
        new_end = mem + 0x10;
        if (begin == nullptr) goto done;
    } else {
        u64 count = (static_cast<u64>(end - 0x10 - begin) >> 4) + 1;
        u64 off = 0;
        for (u64 i = 0; i < count; ++i) {
            std::memcpy(mem + off, begin + off, 16);
            off += 16;
        }
        new_end = mem + (end - begin) + 0x10;
    }
    sub_140af1ff0(begin, v[2] - reinterpret_cast<u64>(begin));
done:
    v[0] = reinterpret_cast<u64>(mem);
    v[1] = reinterpret_cast<u64>(new_end);
    v[2] = reinterpret_cast<u64>(mem) + cap_bytes;
}

// 0x140190390: records the current tick, clears +0x220, assigns the text and
// the mode, then forwards to 0x1401865d0.
u64 WorldSelectSetText(char* self, void* text, u32 mode) {
    char* app = sub_140008d50();
    u32 t;
    if (F(u8, sub_140008d50(), 0x1e4) != 0)
        t = F(u32, app, 0x1cc);
    else
        t = F(u32, app, 0x1d4);
    F(u32, self, 0x218) = t;
    F(u8, self, 0x220) = 0;
    sub_140ad2440(self + 0x1d8, text);
    F(u32, self, 0x228) = mode;
    return sub_1401865d0(self, text, mode);
}

namespace {

// Variant::GetFloat() as inlined: unset -> TYPE_FLOAT 0.0 with signal.
inline float VariantGetFloatInline(char* v) {
    if (F(i32, v, 0) == 0) {
        F(i32, v, 0) = 1;
        F(u32, v, 0x10) = 0;
        void* sig = F(void*, v, 0x40);
        if (sig == nullptr) return 0.0f;
        sub_140088ca0(F(void*, sig, 8), v);
    }
    return F(float, v, 0x10);
}

}  // namespace

// 0x140190400: JSON status line of the world-select menu (test harness).
RawString* WorldSelectStatusJson(RawString* out, char* self) {
    OSS s;
    OssVt vt = OssConstruct(&s);
    OssGuard og{&s};
    void* os = &s;
    sub_140aeb180(os, S(0x140be677a), 0xe);  // {"elapsed_ms":
    u32 now = sub_1400eeb70();
    void* o = sub_140a8cca0(os, static_cast<i32>(now - F(u32, self, 0x230)));
    sub_140aeb180(o, S(0x140be6789), 8);  // ,"open":
    u32 open = 0;
    if (F(u64, self, 0x88) != 0) open = static_cast<u8>(F(u8, self, 0x23c) ^ 1);
    o = sub_140a8c2f0(o, open);
    sub_140aeb180(o, S(0x140be6792), 0xb);  // ,"waiting":
    o = sub_140a8c2f0(o, F(u8, self, 0x220));
    sub_140aeb180(o, S(0x140be679e), 0x17);  // ,"validation_requests":
    o = sub_140a8db10(o, F(u32, self, 0x248));
    sub_140aeb180(o, S(0x140be67b6), 0x15);  // ,"category_requests":
    o = sub_140a8db10(o, F(u32, self, 0x24c));
    sub_140aeb180(o, S(0x140be67cc), 0x11);  // ,"join_requests":
    o = sub_140a8db10(o, F(u32, self, 0x250));
    sub_140aeb180(o, S(0x140be67de), 0x12);  // ,"enter_disabled":

    RawString comp_name;
    RawString var_name;
    StrGuard g1{&comp_name, false};
    StrGuard g2{&var_name, false};
    bool have_names;
    u32 disabled;
    char* entity = F(char*, self, 0x108);
    u8 alloc_tmp[8];
    if (entity == nullptr) {
        have_names = false;
        disabled = 0xffffffffu;
    } else {
        sub_140075c40(&comp_name, S(0x140be67f1), alloc_tmp);  // "Button2D"
        g1.armed = true;
        char* comp = sub_1405e98f0(entity, &comp_name);
        sub_140075c40(&var_name, S(0x140be67fa), alloc_tmp);  // "disabled"
        g2.armed = true;
        char* v = sub_1405cfad0(comp + 0x40, &var_name);
        have_names = true;
        if (F(i32, v, 0) != 0) {
            disabled = F(u32, v, 0x10);
        } else {
            // Variant::GetUINT32 on an unset variant: TYPE_UINT32 (5) = 0
            F(i32, v, 0) = 5;
            F(u32, v, 0x10) = 0;
            void* sig = F(void*, v, 0x40);
            if (sig != nullptr) {
                sub_140088ca0(F(void*, sig, 8), v);
                disabled = F(u32, v, 0x10);
            } else {
                disabled = 0;
            }
        }
    }
    o = sub_140a8db10(o, disabled);
    sub_140aeb180(o, S(0x140be6803), 0xb);  // ,"focused":
    u64 focused = **GB_G(u64**, 0x140d09970);
    o = sub_140a8c2f0(o, F(u64, self, 0xf8) == focused ? 1u : 0u);
    sub_140aeb180(o, S(0x140be680f), 0xb);  // ,"leaving":
    o = sub_140a8c2f0(o, F(u8, self, 0x23c));
    sub_140aeb180(o, S(0x140be681b), 9);  // ,"text":"
    void* o2 = sub_140aeb180(o, F(const char*, self, 0x198), F(i64, self, 0x1a0));
    sub_140aeb180(o2, S(0x140be6825), 1);  // "
    g2.armed = false;
    g1.armed = false;
    if (have_names) {
        sub_140acf650(&var_name);
        sub_140acf650(&comp_name);
    }

    if (F(u64, self, 0x88) != 0) {
        Vec2 p0, p1, p2, p3, p4, p5;
        sub_140aeb180(os, S(0x140be6827), 0xa);  // ,"root_x":
        sub_1405faaa0(&p0, F(void*, self, 0x88));
        o = sub_140a8c550(os, static_cast<double>(p0.x));
        sub_140aeb180(o, S(0x140be6832), 0xb);  // ,"field_x":
        sub_1405faaa0(&p1, F(void*, self, 0xf8));
        o = sub_140a8c550(o, static_cast<double>(p1.x));
        sub_140aeb180(o, S(0x140be683e), 0xb);  // ,"field_y":
        sub_1405faaa0(&p2, F(void*, self, 0xf8));
        o = sub_140a8c550(o, static_cast<double>(p2.y));
        sub_140aeb180(o, S(0x140be684a), 0xf);  // ,"field_width":
        sub_1405fa930(&p3, F(void*, self, 0xf8));
        o = sub_140a8c550(o, static_cast<double>(p3.x));
        sub_140aeb180(o, S(0x140be685a), 0x10);  // ,"field_height":
        sub_1405fa930(&p4, F(void*, self, 0xf8));
        o = sub_140a8c550(o, static_cast<double>(p4.y));
        sub_140aeb180(o, S(0x140be686b), 0xc);  // ,"status_y":
        sub_1405faaa0(&p5, F(void*, self, 0x100));
        o = sub_140a8c550(o, static_cast<double>(p5.y));
        sub_140aeb180(o, S(0x140be6878), 0xc);  // ,"choices":[

        char* it = F(char*, self, 0x120);
        char* end = F(char*, self, 0x128);
        if (end != it) {
            for (;;) {
                Vec2 pos, bpx, bpy;
                sub_1405faaa0(&pos, F(void*, it, 0));
                sub_140aeb180(os, S(0x140be6885), 0xc);  // {"category":
                void* c = sub_140a8c2f0(os, F(u8, it, 0x28));
                sub_140aeb180(c, S(0x140be6892), 5);  // ,"x":
                c = sub_140a8c550(c, static_cast<double>(pos.x));
                sub_140aeb180(c, S(0x140be6898), 5);  // ,"y":
                c = sub_140a8c550(c, static_cast<double>(pos.y));
                sub_140aeb180(c, S(0x140be689e), 0xc);  // ,"origin_y":
                c = sub_140a8c550(c, static_cast<double>(F(float, it, 0x14)));
                sub_140aeb180(c, S(0x140be68ab), 0xc);  // ,"border_x":
                sub_1405faaa0(&bpx, F(void*, it, 8));
                c = sub_140a8c550(c, static_cast<double>(bpx.x));
                sub_140aeb180(c, S(0x140be68b8), 0xc);  // ,"border_y":
                sub_1405faaa0(&bpy, F(void*, it, 8));
                c = sub_140a8c550(c, static_cast<double>(bpy.y));
                sub_140aeb180(c, S(0x140be68c5), 9);  // ,"alpha":
                RawString n1;
                SsoInit(&n1, "alpha", 5);
                StrGuard gn1{&n1};
                char* v1 = sub_1405cfad0(F(char*, it, 0) + 0x78, &n1);
                float a1 = VariantGetFloatInline(v1);
                c = sub_140a8c550(c, static_cast<double>(a1));
                sub_140aeb180(c, S(0x140be68cf), 0x10);  // ,"border_alpha":
                RawString n2;
                SsoInit(&n2, "alpha", 5);
                StrGuard gn2{&n2};
                char* v2 = sub_1405cfad0(F(char*, it, 8) + 0x78, &n2);
                float a2 = VariantGetFloatInline(v2);
                c = sub_140a8c550(c, static_cast<double>(a2));
                sub_140aeb180(c, S(0x140be68e0), 7);  // ,"bob":
                c = sub_140a8c550(c, static_cast<double>(F(float, it, 0x18)));
                sub_140aeb180(c, S(0x140be68e8), 0xa);  // ,"period":
                c = sub_140a8db10(c, F(u32, it, 0x1c));
                sub_140aeb180(c, S(0x140be68f3), 0xb);  // ,"fade_ms":
                c = sub_140a8db10(c, F(u32, it, 0x20));
                sub_140aeb180(c, S(0x140be68ff), 0xc);  // ,"delay_ms":
                c = sub_140a8db10(c, F(u32, it, 0x24));
                PutChar(c, '}');
                gn2.armed = false;
                gn1.armed = false;
                DisposeInline(&n2);
                DisposeInline(&n1);
                it += 0x30;
                if (end == it) break;
                PutChar(os, ',');
            }
        }
        PutChar(os, ']');
    }
    PutChar(os, '}');
    {
        StrGuard go{out};
        OssStr(&s, out);
        go.armed = false;
    }
    og.armed = false;
    OssDestroy(&s, vt);
    return out;
}

// 0x1401910a0: destructor of {fn +0x00, fn +0x20, fn +0x40, fn +0x60,
// owned object +0x88, fn +0x90}.
void CallbackSet6Destroy(char* self) {
    DestroyFunction(reinterpret_cast<RawFunction*>(self + 0x90));
    void** obj = F(void**, self, 0x88);
    if (obj != nullptr) {
        auto del = reinterpret_cast<u64 (*)(void*)>(F(void*, *obj, 8));
        if (del == &sub_1407c73b0) {
            // devirtualised deleting destructor of the 0x268-byte object
            *obj = GB_GP(void, 0x140be7c40);
            sub_1407c7e80(obj, 0, 0x51c130);
            RawString* str = reinterpret_cast<RawString*>(reinterpret_cast<char*>(obj) + 0x248);
            DisposeInline(str);
            sub_140af1ff0(obj, 0x268);
        } else {
            del(obj);
        }
    }
    DestroyFunction(reinterpret_cast<RawFunction*>(self + 0x60));
    DestroyFunction(reinterpret_cast<RawFunction*>(self + 0x40));
    DestroyFunction(reinterpret_cast<RawFunction*>(self + 0x20));
    DestroyFunction(reinterpret_cast<RawFunction*>(self + 0x00));
}

namespace {
constexpr u32 kExp = 0x7f800000u;
constexpr u32 kMant = 0x7fffffu;
constexpr u32 kQuiet = 0x400000u;
inline u32 Bits(float f) { return __builtin_bit_cast(u32, f); }
inline float FromBits(u32 b) { return __builtin_bit_cast(float, b); }
inline float CanonNaN() { return GB_G(float, 0x140be7da4); }
}  // namespace

// 0x1401911b0: a + b with explicit NaN propagation.
float NanAwareAdd(float a, float b) {
    u32 ea = Bits(a);
    u32 eb = Bits(b);
    if ((~ea & kExp) != 0) {
        if ((~eb & kExp) != 0) return a + b;
        if ((eb & kMant) == 0) {
            // a finite, b infinite
            if ((ea & 0x7fffffffu) != 0x7f800000u) return a + b;
            goto both_inf;
        }
        if ((eb & kQuiet) != 0) return b;
        return FromBits(eb | kQuiet);
    }
    if ((ea & kMant) == 0) {
        // a infinite
        if ((~eb & kExp) != 0) {
            if ((eb & 0x7fffffffu) != 0x7f800000u) return a + b;
            goto both_inf;
        }
        if ((eb & kMant) != 0) {
            if ((eb & kQuiet) == 0) return FromBits(eb | kQuiet);
            return b;
        }
    both_inf:
        if (ea == eb) return a + b;
        return CanonNaN();
    }
    if ((ea & kQuiet) == 0) return FromBits(ea | kQuiet);
    // a is a quiet NaN
    if ((~eb & kExp) != 0) return a;
    if ((eb & kMant) == 0) return a;
    if ((eb & kQuiet) == 0) return FromBits(eb | kQuiet);
    return a;
}

namespace {
// Shared shape of 0x1401912c0 (mul) and 0x140191370 (sub).
template <typename Op>
inline float NanAwareBinary(float a, float b, Op op) {
    u32 ea = Bits(a);
    u32 eb = Bits(b);
    if ((~ea & kExp) == 0) {
        if ((ea & kMant) != 0) {
            if ((ea & kQuiet) == 0) return FromBits(ea | kQuiet);
            if ((~eb & kExp) != 0) return a;
            if ((eb & kMant) == 0) return a;
            if ((eb & kQuiet) == 0) return FromBits(eb | kQuiet);
            return a;
        }
    }
    if ((~eb & kExp) == 0 && (eb & kMant) != 0) {
        if ((eb & kQuiet) != 0) return b;
        return FromBits(eb | kQuiet);
    }
    float r = op(a, b);
    if (__builtin_isnan(r)) return CanonNaN();
    return r;
}
}  // namespace

// 0x1401912c0: a * b (computed as b * a) with explicit NaN propagation.
float NanAwareMul(float a, float b) {
    return NanAwareBinary(a, b, [](float x, float y) { return y * x; });
}

// 0x140191370: a - b with explicit NaN propagation.
float NanAwareSub(float a, float b) {
    return NanAwareBinary(a, b, [](float x, float y) { return x - y; });
}

// 0x140191420: destructor of two std::function members (+0x00, +0x20).
void Functions2Destroy(char* self) { DestroyFunctions(self, 2); }

// 0x140191460 / 0x140191550: destructors of eight std::function members.
void Functions8Destroy(char* self) { DestroyFunctions(self, 8); }
void Functions8DestroyB(char* self) { DestroyFunctions(self, 8); }

namespace {
struct FnArrayGuard {
    RawFunction* f;
    int n;  // constructed count
    ~FnArrayGuard() {
        for (int i = n - 1; i >= 0; --i) DestroyFunction(&f[i]);
    }
};
// std::function copy constructor (as inlined).
inline void CopyFunction(RawFunction* d, RawFunction* s) {
    FnMgr m = s->manager;
    d->manager = nullptr;
    d->invoker = nullptr;
    d->storage[0] = 0;
    d->storage[1] = 0;
    if (m != nullptr) {
        m(d, s, 2);
        d->manager = s->manager;
        d->invoker = s->invoker;
    }
}
}  // namespace

// 0x140191640: copy constructor of three std::function members.
void Functions3Copy(char* self, char* src) {
    RawFunction* d = reinterpret_cast<RawFunction*>(self);
    RawFunction* s = reinterpret_cast<RawFunction*>(src);
    FnArrayGuard g{d, 0};
    CopyFunction(&d[0], &s[0]);
    g.n = 1;
    CopyFunction(&d[1], &s[1]);
    g.n = 2;
    CopyFunction(&d[2], &s[2]);
    g.n = 0;
}

// 0x140191790: destructor of three std::function members.
void Functions3Destroy(char* self) { DestroyFunctions(self, 3); }

// 0x1401917f0: destructor of eleven std::function members.
void Functions11Destroy(char* self) { DestroyFunctions(self, 11); }

namespace {
struct Fn8Guard {
    RawFunction* f;
    bool armed = true;
    ~Fn8Guard() {
        if (armed) sub_140191550(f);
    }
};
inline void SetLambda(RawFunction* f, u64 cap0, u64 cap1, u64 mgr_slot_va, void* invoker) {
    // std::function(lambda) + swap into an empty slot (old value is empty).
    RawFunction tmp;
    tmp.storage[0] = f->storage[0];
    tmp.storage[1] = f->storage[1];
    FnMgr old = f->manager;
    tmp.manager = old;
    tmp.invoker = f->invoker;
    f->storage[0] = cap0;
    f->storage[1] = cap1;
    f->manager = reinterpret_cast<FnMgr>(*GB_GP(u64, mgr_slot_va));
    f->invoker = invoker;
    if (old != nullptr) old(&tmp, &tmp, 3);
}
}  // namespace

// 0x140191930: builds an 8-entry std::function callback set from
// {std::function* f, ctx, ctx2} and passes it to 0x14080ad20.
void BuildCallbacksAndRun(u64* a1, i32 a2, float a3, void* a4, i32 a5) {
    RawFunction fns[8];
    std::memset(fns, 0, sizeof(fns));
    RawFunction* src = reinterpret_cast<RawFunction*>(a1[0]);
    Fn8Guard g{fns};
    {
        RawFunction tmp;
        std::memset(&tmp, 0, sizeof(tmp));
        FnMgr m = src->manager;
        if (m != nullptr) {
            m(&tmp, src, 2);
            RawFunction old = fns[1];
            fns[1].storage[0] = tmp.storage[0];
            fns[1].storage[1] = tmp.storage[1];
            fns[1].manager = src->manager;
            fns[1].invoker = src->invoker;
            if (old.manager != nullptr) old.manager(&old, &old, 3);
        } else {
            fns[1].manager = nullptr;
            fns[1].invoker = nullptr;
            fns[1].storage[0] = tmp.storage[0];
            fns[1].storage[1] = tmp.storage[1];
        }
    }
    SetLambda(&fns[3], a1[1], 0, 0x140be7da8, reinterpret_cast<void*>(&sub_14024d490));
    SetLambda(&fns[4], a1[1], 0, 0x140be7db0, reinterpret_cast<void*>(&sub_140254790));
    SetLambda(&fns[5], a1[1], 0, 0x140be7db8, reinterpret_cast<void*>(&sub_1402504d0));
    SetLambda(&fns[6], a1[1], 0, 0x140be7dc0, reinterpret_cast<void*>(&sub_14024d560));
    SetLambda(&fns[7], a1[1], a1[2], 0x140be7dc8, reinterpret_cast<void*>(&sub_1402506e0));
    sub_14080ad20(a2, a3, a4, a5, fns);
    g.armed = false;
    DestroyFunctions(fns, 8);
}

}  // namespace gt::ui

GB_HOOK(0x1401900f0, gt::ui::ShowLoadingMessageLambdaManager)
GB_HOOK(0x1401901d0, gt::ui::SpInplaceGetDeleter)
GB_HOOK(0x140190220, gt::ui::Forward188f00)
GB_HOOK(0x140190230, gt::ui::CopyWeakRef)
GB_HOOK(0x140190250, gt::ui::Vec16ReallocAppend)
GB_HOOK(0x140190370, gt::ui::CopyWeakRef2)
GB_HOOK(0x140190390, gt::ui::WorldSelectSetText)
GB_HOOK(0x140190400, gt::ui::WorldSelectStatusJson)
GB_HOOK(0x1401910a0, gt::ui::CallbackSet6Destroy)
GB_HOOK(0x1401911b0, gt::ui::NanAwareAdd)
GB_HOOK(0x1401912c0, gt::ui::NanAwareMul)
GB_HOOK(0x140191370, gt::ui::NanAwareSub)
GB_HOOK(0x140191420, gt::ui::Functions2Destroy)
GB_HOOK(0x140191460, gt::ui::Functions8Destroy)
GB_HOOK(0x140191550, gt::ui::Functions8DestroyB)
GB_HOOK(0x140191640, gt::ui::Functions3Copy)
GB_HOOK(0x140191790, gt::ui::Functions3Destroy)
GB_HOOK(0x1401917f0, gt::ui::Functions11Destroy)
GB_HOOK(0x140191930, gt::ui::BuildCallbacksAndRun)

namespace gt::ui {

// 0x140194980: if the std::weak_ptr<T> at self can be locked, store 0 into the
// first word of the object; then the temporary shared_ptr is released
// (libstdc++ _Sp_counted_base<_S_atomic>).
void WeakLockClearFirstWord(u64* self) {
    CountedBase* cb = reinterpret_cast<CountedBase*>(self[1]);
    if (cb == nullptr) return;
    i32 c = __atomic_load_n(&cb->use, __ATOMIC_RELAXED);
    do {
        if (c == 0) return;
    } while (!__atomic_compare_exchange_n(&cb->use, &c, c + 1, true, __ATOMIC_ACQ_REL,
                                          __ATOMIC_RELAXED));
    if (c == 0x7fffffff) __builtin_trap();
    if (__atomic_load_n(&cb->use, __ATOMIC_RELAXED) != 0) {
        u64* obj = reinterpret_cast<u64*>(self[0]);
        if (obj != nullptr) *obj = 0;
    }
    // shared_ptr::~shared_ptr -> _M_release()
    u64* both = reinterpret_cast<u64*>(&cb->use);
    if (__atomic_load_n(both, __ATOMIC_ACQUIRE) == 0x100000001ULL) {
        *both = 0;
        reinterpret_cast<void (*)(void*)>(cb->vtable[2])(cb);  // _M_dispose
        reinterpret_cast<void (*)(void*)>(cb->vtable[3])(cb);  // _M_destroy
    } else if (__atomic_sub_fetch(&cb->use, 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(cb);
    }
}

// 0x140198a10: std::function invoker of a lambda capturing `this`:
// forwards (this->+0x108, a, b, !app->+0x1e4) to 0x1405f3410.
u64 InvokeForward5f3410(void** functor, u8* a, u32* b) {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    u32 vb = *b;
    u32 va = *a;
    if (app == nullptr) app = AppLazy();
    return sub_1405f3410(F(void*, *functor, 0x108), va, vb, static_cast<u8>(F(u8, app, 0x1e4) ^ 1));
}

// 0x140198ab0: std::function invoker: forwards (this, a, b, 0,
// !app->+0x1e4) to 0x1405f3ae0.
u64 InvokeForward5f3ae0(void** functor, u8* a, u32* b) {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    u32 va = *a;
    u32 vb = *b;
    if (app == nullptr) app = AppLazy();
    return sub_1405f3ae0(*functor, va, vb, 0, static_cast<u8>(F(u8, app, 0x1e4) ^ 1));
}

namespace {

// boost::shared_ptr<void> release (inlined sp_counted_base::release with the
// devirtualised default destroy()).
inline void SpRelease(CountedBase* cb, bool via_refptr) {
    if (__atomic_sub_fetch(&cb->use, 1, __ATOMIC_SEQ_CST) != 0) return;
    reinterpret_cast<void (*)(void*)>(cb->vtable[2])(cb);  // dispose
    if (__atomic_sub_fetch(&cb->weak, 1, __ATOMIC_SEQ_CST) != 0) return;
    void* destroy = cb->vtable[3];
    void* deflt = via_refptr ? *GB_G(void**, 0x140d05610)
                             : reinterpret_cast<void*>(&sub_1400014a0);
    if (destroy == deflt)
        reinterpret_cast<void (*)(void*)>(cb->vtable[1])(cb);  // delete this
    else
        reinterpret_cast<void (*)(void*)>(destroy)(cb);
}

// boost::signals2::detail::garbage_collecting_lock<connection_body_base>:
// auto_buffer<shared_ptr<void>, store_n_objects<10>> + unique_lock.
struct GcLock {
    u64 storage[20];  // +0x00 10 inline shared_ptr<void>
    u64 capacity;     // +0xa0
    u64* buffer;      // +0xa8
    u64 size;         // +0xb0
    void* mutex_owner;  // +0xb8 (connection body)
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, mutex_owner) == 0xb8);

struct SpGuard {
    CountedBase* cb;
    bool armed = true;
    ~SpGuard() {
        if (armed) sub_140001a90(cb);
    }
};
struct BufGuard {
    GcLock* l;
    bool armed = true;
    ~BufGuard() {
        if (armed && l->buffer != nullptr) sub_140b6df20(l);
    }
};
struct LockedGuard {
    GcLock* l;
    bool armed = true;
    ~LockedGuard() {
        if (armed) sub_140001bd0(l);
    }
};

}  // namespace

// 0x140198b50: boost::signals2::scoped_connection destructor for the
// connection held at self+0x18 (weak_ptr<connection_body_base>):
// disconnect() then release of the weak count.
void ScopedConnectionDestroy(char* self) noexcept {
    CountedBase* cb = F(CountedBase*, self, 0x20);
    if (cb == nullptr) return;
    i32 c = cb->use;
    bool locked = false;
    while (c != 0) {
        if (__atomic_compare_exchange_n(&cb->use, &c, c + 1, false, __ATOMIC_SEQ_CST,
                                        __ATOMIC_SEQ_CST)) {
            locked = c != 0;
            break;
        }
    }
    if (locked) {
        char* body = F(char*, self, 0x18);
        if (body == nullptr) {
            sub_140001a90(cb);
        } else {
            SpGuard sg{cb};
            GcLock l;
            l.buffer = l.storage;
            l.capacity = 10;
            l.size = 0;
            l.mutex_owner = body;
            {
                BufGuard bg{&l};
                GB_VCALL(void(void*), body, 0x18)(body);  // lock()
                bg.armed = false;
                LockedGuard lg{&l};
                if (F(u8, body, 0x18) != 0) {
                    F(u8, body, 0x18) = 0;
                    sub_1400888e0(body, &l);
                }
                lg.armed = false;
                {
                    BufGuard bg2{&l};
                    void* owner = l.mutex_owner;
                    GB_VCALL(void(void*), owner, 0x20)(owner);  // unlock()
                    bg2.armed = false;
                }
            }
            // ~auto_buffer
            u64* buf = l.buffer;
            if (buf != nullptr) {
                if (l.size != 0) {
                    u64* first_minus = buf - 2;
                    u64* p = buf + 2 * (l.size - 1);
                    while (first_minus < p) {
                        CountedBase* e = reinterpret_cast<CountedBase*>(p[1]);
                        if (e != nullptr) SpRelease(e, true);
                        p -= 2;
                    }
                    buf = l.buffer;
                }
                if (l.capacity > 10) sub_140af1ff0(buf, l.capacity << 4);
            }
            sg.armed = false;
            SpRelease(cb, false);
        }
    }
    // ~weak_ptr
    CountedBase* w = F(CountedBase*, self, 0x20);
    if (w != nullptr && __atomic_sub_fetch(&w->weak, 1, __ATOMIC_SEQ_CST) == 0) {
        void* destroy = w->vtable[3];
        if (destroy == reinterpret_cast<void*>(&sub_1400014a0))
            reinterpret_cast<void (*)(void*)>(w->vtable[1])(w);
        else
            reinterpret_cast<void (*)(void*)>(destroy)(w);
    }
}

}  // namespace gt::ui

GB_HOOK(0x140194980, gt::ui::WeakLockClearFirstWord)
GB_HOOK(0x140198a10, gt::ui::InvokeForward5f3410)
GB_HOOK(0x140198ab0, gt::ui::InvokeForward5f3ae0)
GB_HOOK(0x140198b50, gt::ui::ScopedConnectionDestroy)

extern "C" {
int memcmp(const void* a, const void* b, std::size_t n);
void sub_14030a6a0(RawString* out);
char* sub_14030d300();
void sub_1407926c0(RawString* out, RawString* key, void* params);
char* sub_1405d58c0(void* mgr, RawString* path, u32 flag);
void sub_1405d73f0(void* res);
void sub_14000dda0(void* params);                                // ~LoadParams
char* sub_14024af00(void* map, void* hint, void* key_tuple);     // _M_emplace_hint_unique
i32 sub_14017e280(const char* a, u64 alen, const char* b, u64 blen);  // string compare
char* sub_140241560(void* map, const char* key, u64 len);        // map<string,..>::find
u64 sub_140259940(void*);
}

namespace {

// libstdc++ basic_string::operator=(basic_string&&)
inline void StrMoveAssign(RawString* d, RawString* s) {
    if (s->ptr != s->buf) {
        char* old = d->ptr;
        u64 old_cap = d->cap;
        bool d_local = old == d->buf;
        d->ptr = s->ptr;
        d->len = s->len;
        d->cap = s->cap;
        if (!d_local && old != nullptr) {
            s->ptr = old;
            s->cap = old_cap;
        } else {
            s->ptr = s->buf;
        }
    } else if (s != d) {
        u64 n = s->len;
        if (n != 0) {
            if (n == 1)
                d->ptr[0] = s->ptr[0];
            else
                std::memcpy(d->ptr, s->ptr, n);
        }
        n = s->len;
        d->ptr[n] = 0;
        d->len = n;
    }
    s->ptr[0] = 0;
    s->len = 0;
}

// Resource-load parameter block passed to 0x1407926c0 (destroyed by
// 0x14000dda0): {u32 2, u8 1, u8, u8, pad, string, string, std::function}.
struct LoadParams {
    u32 kind;           // +0x00
    u8 flag_4;          // +0x04
    u8 flag_5;          // +0x05
    u8 flag_6;          // +0x06
    u8 pad_7;
    RawString name;     // +0x08
    RawString dir;      // +0x28
    RawFunction cb;     // +0x48
};
static_assert(offsetof(LoadParams, name) == 0x8);
static_assert(offsetof(LoadParams, dir) == 0x28);
static_assert(offsetof(LoadParams, cb) == 0x48);
static_assert(sizeof(LoadParams) == 0x68);

struct LoadParamsGuard {
    LoadParams* p;
    ~LoadParamsGuard() { sub_14000dda0(p); }
};

inline i32 StrCmpClamp(const char* a, u64 alen, const char* b, u64 blen) {
    u64 n = blen <= alen ? blen : alen;
    if (n != 0) {
        i32 r = memcmp(a, b, n);
        if (r != 0) return r;
    }
    i64 d = static_cast<i64>(alen - blen);
    if (d > 0x7fffffff) return 0x7fffffff;  // only the sign is used
    if (d < -0x80000000LL) return -1;
    return static_cast<i32>(d);
}

}  // namespace

namespace gt::ui {

// 0x140193e00 / 0x1401943f0: cached texture/resource lookup by name: map at self+0x1ab0
// (std::map<std::string, Resource*>); on a miss the resource is loaded through
// the application's resource manager (app+0x810), its cell size is derived
// from the frame counts (cols, rows) and the map entry is set.
template <bool kFixed32>
inline char* GetOrLoadResourceImpl(char* self, RawString* key, i32 cols, i32 rows) {
    char* header = self + 0x1ab8;
    char* found = sub_140241560(self + 0x1ab0, key->ptr, key->len);
    if (found != header) return F(char*, found, 0x40);

    LoadParams params;
    F(u64, &params, 0) = 0x100000002ULL;
    params.name.ptr = params.name.buf;
    params.name.len = 0;
    params.name.buf[0] = 0;
    params.dir.ptr = params.dir.buf;
    params.dir.len = 0;
    params.dir.buf[0] = 0;
    std::memset(&params.cb, 0, sizeof(params.cb));
    char* res;
    {
        LoadParamsGuard pg{&params};
        {
            RawString tmp;
            sub_14030a6a0(&tmp);
            StrMoveAssign(&params.name, &tmp);
            DisposeInline(&tmp);
        }
        sub_140ad2440(&params.dir, self + 0x1a18);
        params.flag_6 = F(u8, sub_140008d50(), 0xe570);
        params.flag_5 = F(u8, sub_14030d300(), 0x90);
        {
            RawFunction old = params.cb;
            std::memset(&params.cb.storage, 0, sizeof(params.cb.storage));
            params.cb.manager = reinterpret_cast<FnMgr>(GB_G(u64, 0x140be7e80));
            params.cb.invoker = reinterpret_cast<void*>(&sub_140259940);
            if (old.manager != nullptr) old.manager(&old, &old, 3);
        }
        char* mgr = sub_140008d50() + 0x810;
        {
            RawString path;
            sub_1407926c0(&path, key, &params);
            StrGuard g{&path};
            res = sub_1405d58c0(mgr, &path, 0);
            g.armed = false;
            DisposeInline(&path);
        }
        if (res != nullptr) {
            if (F(i32, res, 0x18) == 2000000000 && F(u64, res, 0x50) == 0) {
                res = nullptr;
            } else {
                sub_1405d73f0(res);
                i32 total = F(i32, res, 0x24);
                char* x;
                if constexpr (kFixed32) {
                    x = F(char*, self, 0x1ac0);
                    F(i32, res, 0x74) = total / 32;
                    F(i32, res, 0x78) = total / 32;
                    F(u64, res, 0x7c) = 0x4200000042000000ULL;  // 32.0f, 32.0f
                } else {
                    F(float, res, 0x7c) = static_cast<float>(cols);
                    F(float, res, 0x80) = static_cast<float>(rows);
                    F(i32, res, 0x74) = total / cols;
                    x = F(char*, self, 0x1ac0);
                    F(i32, res, 0x78) = total / rows;
                }
                char* y = header;
                if (x != nullptr) {
                    const char* kp = key->ptr;
                    u64 kl = key->len;
                    do {
                        if (StrCmpClamp(F(const char*, x, 0x20), F(u64, x, 0x28), kp, kl) >= 0) {
                            y = x;
                            x = F(char*, x, 0x10);
                        } else {
                            x = F(char*, x, 0x18);
                        }
                    } while (x != nullptr);
                    if (y != header &&
                        sub_14017e280(kp, kl, F(const char*, y, 0x20), F(u64, y, 0x28)) >= 0) {
                        F(char*, y, 0x40) = res;
                        goto done;
                    }
                }
                {
                    RawString* tup = key;
                    y = sub_14024af00(self + 0x1ab0, y, &tup);
                }
                F(char*, y, 0x40) = res;
            }
        }
    done:;
    }
    return res;
}

char* GetOrLoadTiledResource(char* self, RawString* key, i32 cols, i32 rows) {
    return GetOrLoadResourceImpl<false>(self, key, cols, rows);
}

// 0x1401943f0: same as 0x140193e00 with a fixed 32x32 cell size.
char* GetOrLoadResource32(char* self, RawString* key) {
    return GetOrLoadResourceImpl<true>(self, key, 32, 32);
}

}  // namespace gt::ui

GB_HOOK(0x1401943f0, gt::ui::GetOrLoadResource32)
GB_HOOK(0x140193e00, gt::ui::GetOrLoadTiledResource)

extern "C" {
void sub_140305160(const char* fmt, ...);                        // log printf
void sub_1405c4840(Vec2* out, float x, float y);                 // scaled screen position
char* sub_140116440(void* entity);                               // text-input component
char* sub_1405e9310(void* parent, void* name);                   // GetEntityByName
}

namespace {

// Variant::GetUINT32 as inlined: unset -> TYPE_UINT32 (5) = 0 (+ signal).
inline u32 VariantGetU32Inline(char* v) {
    if (F(i32, v, 0) == 0) {
        F(i32, v, 0) = 5;
        F(u32, v, 0x10) = 0;
        void* sig = F(void*, v, 0x40);
        if (sig == nullptr) return 0;
        sub_140088ca0(F(void*, sig, 8), v);
    }
    return F(u32, v, 0x10);
}

inline bool ButtonStyleIsZero(void* entity) {
    u8 alloc_tmp[8];
    RawString comp_name, var_name;
    sub_140075c40(&comp_name, S(0x140be67f1), alloc_tmp);  // "Button2D"
    StrGuard g1{&comp_name};
    char* comp = sub_1405e98f0(entity, &comp_name);
    sub_140075c40(&var_name, S(0x140be6bb4), alloc_tmp);  // "buttonStyle"
    StrGuard g2{&var_name};
    char* v = sub_1405cfad0(comp + 0x40, &var_name);
    bool r = VariantGetU32Inline(v) == 0;
    g2.armed = false;
    g1.armed = false;
    DisposeInline(&var_name);
    DisposeInline(&comp_name);
    return r;
}

}  // namespace

namespace gt::ui {

// 0x140197540: test-harness check that the world-select menu was laid out for
// the current screen size; logs "Recovered WorldSelect layout %dx%d: PASS/FAIL"
// (nothing is logged when the menu is closed or leaving).
bool WorldSelectLayoutCheck(char* self) {
    if (F(void*, self, 0x88) == nullptr || F(u8, self, 0x23c) != 0) return false;
    i32 scr_h = **GB_G(i32**, 0x140d099b0);
    float scr_w = static_cast<float>(**GB_G(i32**, 0x140d099a0));
    bool ok = false;
    bool from_checks = false;
    {
        Vec2 root;
        sub_1405fa930(&root, F(void*, self, 0x88));
        if (!(scr_w == root.x)) goto loop;
        if (!(static_cast<float>(scr_h) == root.y)) goto loop;
        Vec2 field;
        sub_1405fa930(&field, F(void*, self, 0xf8));
        float d = field.x - static_cast<float>(**GB_G(i32**, 0x140d099a0)) * GB_G(float, 0x140be7f40);
        if (!(GB_G(double, 0x140be7f48) > static_cast<double>(__builtin_fabsf(d)))) goto loop;
    }
    {
        Vec2 want, pos;
        void* e = F(void*, self, 0x108);
        sub_1405c4840(&want, GB_G(float, 0x140be7f54), GB_G(float, 0x140be7f50));
        sub_1405faaa0(&pos, e);
        if (!(want.x == pos.x) || !(want.y == pos.y)) goto loop;
        e = F(void*, self, 0x118);
        sub_1405c4840(&want, GB_G(float, 0x140be7f58), GB_G(float, 0x140be7f50));
        sub_1405faaa0(&pos, e);
        if (!(want.x == pos.x) || !(want.y == pos.y)) goto loop;
    }
    {
        u8 alloc_tmp[8];
        char* input = sub_140116440(F(void*, self, 0xf8));
        RawString n_max;
        sub_140075c40(&n_max, S(0x140be6b8e), alloc_tmp);  // "inputLengthMax"
        StrGuard g0{&n_max};
        char* v = sub_1405cfad0(input + 0x40, &n_max);
        if (VariantGetU32Inline(v) != 0x20) {
            g0.armed = false;
            sub_140acf650(&n_max);
            goto loop;
        }
        RawString n_shade, n_color;
        sub_140075c40(&n_shade, S(0x140be6b9d), alloc_tmp);  // "WorldSelectShade"
        StrGuard g1{&n_shade};
        char* shade = sub_1405e9310(F(void*, self, 0x88), &n_shade);
        sub_140075c40(&n_color, S(0x140be6bae), alloc_tmp);  // "color"
        StrGuard g2{&n_color};
        char* cv = sub_1405cfad0(shade + 0x78, &n_color);
        u32 color = VariantGetU32Inline(cv);
        g2.armed = false;
        g1.armed = false;
        g0.armed = false;
        sub_140acf650(&n_color);
        sub_140acf650(&n_shade);
        sub_140acf650(&n_max);
        if (color != 0x5a) goto loop;
    }
    {
        void* b1 = F(void*, self, 0x108);
        void* b2 = F(void*, self, 0x118);
        if (!ButtonStyleIsZero(b1)) goto loop;
        ok = ButtonStyleIsZero(b2);
        from_checks = true;
    }
loop : {
    char* it = F(char*, self, 0x120);
    char* end = F(char*, self, 0x128);
    if (end == it) {
        if (!from_checks) ok = false;
    } else {
        for (; it != end; it += 0x30) {
            if (!ok) continue;
            bool has_main = false;
            void* main_e = F(void*, it, 0);
            if (main_e != nullptr) {
                RawString n;
                SsoInit(&n, "ic_bob", 6);
                char* r = sub_1405e98f0(main_e, &n);
                DisposeInline(&n);
                has_main = r != nullptr;
            }
            u8 cat = F(u8, it, 0x28);
            if (cat == static_cast<u8>(has_main)) {
                ok = false;
                continue;
            }
            void* border = F(void*, it, 8);
            if (border == nullptr) {
                ok = cat != 0;
                continue;
            }
            u8 alloc_tmp[8];
            RawString n;
            sub_140075c40(&n, S(0x140be6bc0), alloc_tmp);  // "ic_bob"
            char* r;
            {
                StrGuard g{&n};
                r = sub_1405e98f0(border, &n);
                g.armed = false;
            }
            DisposeInline(&n);
            ok = (static_cast<u8>(r != nullptr) ^ cat) != 0;
        }
    }
}
    sub_140305160(S(0x140be6bc8), **GB_G(i32**, 0x140d099a0), **GB_G(i32**, 0x140d099b0),
                  ok ? S(0x140be6b84) : S(0x140be6b89));  // "PASS" / "FAIL"
    return ok;
}

}  // namespace gt::ui

GB_HOOK(0x140197540, gt::ui::WorldSelectLayoutCheck)

extern "C" {
void sub_1405c0d60(const char* fmt, ...);                        // self-test failure log
bool sub_14018f860(void* ctx, const char* button, u32 activate); // find/press world-select button
bool sub_140076850(const void* str, const char* s);              // string == const char*
void sub_140627e00(void* variant, void* str);                    // Variant::Set(std::string)
bool sub_140197540(void* self);                                  // WorldSelectLayoutCheck
}

namespace {

// std::find_if over the 0x50-byte world entries at [begin, end): an entry
// with +0x4c == 0 named "START" (+0x20) whose +0x40 is 1.
inline bool HasOccupiedStart(char* begin, char* end) {
    for (char* p = begin; p != end; p += 0x50) {
        if (F(u8, p, 0x4c) != 0) continue;
        if (F(u64, p, 0x28) != 5) continue;
        if (memcmp(F(const char*, p, 0x20), S(0x140be6c61), 5) != 0) continue;  // "START"
        if (F(i32, p, 0x40) == 1) return true;
    }
    return false;
}

inline u32 NetFail(u64 msg_va) {
    sub_1405c0d60(S(0x140be6c49), GB_GP(const char, msg_va));  // "WorldSelect network: %s"
    return 0xffffffffu;
}

}  // namespace

namespace gt::ui {

// 0x140197c60: one step of the "Native WorldSelect live ENet" self-test state
// machine (state at +0x254, last-step tick at +0x260).  `responses` is the
// number of server responses seen so far.  Returns 0 (keep going), -1 (fail)
// or 1 (PASS).
u32 WorldSelectNetworkTestStep(char* self, u32 responses) {
    u32 state = F(u32, self, 0x254);
    if (state == 0) {
        if (F(void*, self, 0x88) == nullptr) return state;
        if (F(u8, self, 0x23c) != 0) return state;
        if (sub_1400eeb70() - F(u32, self, 0x230) <= 0xbb7) return state;
    }
    if (sub_1400eeb70() - F(u32, self, 0x260) <= 0x77) return 0;
    u32 scratch;
    void* ctx[2] = {self, &scratch};
    auto choices_bytes = [self]() -> i64 { return F(i64, self, 0x128) - F(i64, self, 0x120); };
    switch (F(u32, self, 0x254)) {
        case 0: {
            if (responses == 1 && sub_140197540(self) && choices_bytes() == 0x90) {
                if (F(u8, self, 0x25c) != 0 &&
                    !HasOccupiedStart(F(char*, self, 0x160), F(char*, self, 0x168)))
                    return NetFail(0x140be6c80);  // "real occupied START missing initial population"
                if (sub_14018f860(ctx, S(0x140be6c67), 0)) goto advance;  // "button|_catselect_"
                return NetFail(0x140be6caf);  // "initial category button"
            }
            u64 floaters = static_cast<u64>(choices_bytes() >> 4) * 0xaaaaaaaaaaaaaaabULL;
            sub_140305160(S(0x140be6bf0), responses, floaters, F(void*, self, 0x178));
            return NetFail(0x140be6c35);  // "initial server menu"
        }
        case 1:
            if (F(u32, self, 0x24c) == 0 && responses == 1) goto press_catselect;
            return NetFail(0x140be6cc8);  // "category activated before release"
        case 2:
            if (responses <= 1) return 0;
            if (responses == 2 && F(u32, self, 0x24c) == 1 && choices_bytes() == 0x60 &&
                sub_14018f860(ctx, S(0x140be6cea), 0))  // "button|_13"
                goto advance;
            return NetFail(0x140be6cf8);  // "category response/Your Worlds button"
        case 3:
            sub_14018f860(ctx, S(0x140be6cea), 1);  // "button|_13"
            goto advance;
        case 4:
            if (responses <= 2) return 0;
            if (responses == 3 && choices_bytes() == 0x30 &&
                sub_14018f860(ctx, S(0x140be6c67), 0))  // "button|_catselect_"
                goto advance;
            return NetFail(0x140be6d1d);  // "empty owned-world response"
        case 5:
        press_catselect:
            sub_14018f860(ctx, S(0x140be6c67), 1);  // "button|_catselect_"
            goto advance;
        case 6:
            if (responses <= 3) return 0;
            if (responses == 4 && sub_14018f860(ctx, S(0x140be6d38), 0))  // "button|_0"
                goto advance;
            return NetFail(0x140be6d48);  // "category refresh/Random button"
        case 7:
            sub_14018f860(ctx, S(0x140be6d38), 1);  // "button|_0"
            goto advance;
        case 8: {
            if (responses <= 4) return 0;
            if (sub_1400eeb70() - F(u32, self, 0x260) <= 0x9c3) return 0;
            if (responses != 5 || F(u32, self, 0x24c) != 4 || choices_bytes() != 0x90)
                return NetFail(0x140be6d67);  // "Random world response"
            if (F(u8, self, 0x25c) != 0 &&
                !HasOccupiedStart(F(char*, self, 0x160), F(char*, self, 0x168)))
                return NetFail(0x140be6d88);  // "real occupied START missing refreshed population"
            {
                u8 al1[8], al2[8];
                char* input = sub_140116440(F(void*, self, 0xf8));
                RawString n_text, value;
                sub_140075c40(&n_text, S(0x140be6d7d), al1);  // "text"
                StrGuard g1{&n_text};
                char* v = sub_1405cfad0(input + 0x40, &n_text);
                sub_140075c40(&value, S(0x140be6db9), al2);  // "INVALID-NAME"
                StrGuard g2{&value};
                sub_140627e00(v, &value);
                g2.armed = false;
                g1.armed = false;
                sub_140acf650(&value);
                sub_140acf650(&n_text);
            }
            if (sub_14018f860(ctx, S(0x140be6dc6), 0)) goto advance;  // "Start"
            return NetFail(0x140be6dcc);  // "Enter button"
        }
        case 9:
            if (F(u32, self, 0x250) != 0) return NetFail(0x140be6de0);  // "world activated before release"
            sub_14018f860(ctx, S(0x140be6dc6), 1);  // "Start"
            goto advance;
        case 10: {
            u32 v258 = F(u32, self, 0x258);
            if (v258 == 0) return v258;
            if (F(u32, self, 0x250) == 1 && F(void*, self, 0x90) == nullptr) {
                u8 al1[8];
                void* db = F(void*, self, 0x80);
                RawString n_last;
                sub_140075c40(&n_last, S(0x140be6dff), al1);  // "lastworld"
                bool eq;
                {
                    StrGuard g{&n_last};
                    char* v = sub_1405cfad0(db, &n_last);
                    eq = sub_140076850(v + 0x20, S(0x140be6e09));  // "INVALIDNAME"
                    g.armed = false;
                }
                sub_140acf650(&n_last);
                if (eq) goto advance;
            }
            return NetFail(0x140be6e15);  // "join request/failure callback"
        }
        case 11: {
            if (sub_1400eeb70() - F(u32, self, 0x260) <= 0x2bb) return 0;
            if (F(u64, self, 0xa8) != F(u64, self, 0xa0)) return NetFail(0x140be6e3e);
            u8 al1[8], al2[8], al3[8];
            void* ent = F(void*, self, 0x108);
            RawString n_alpha;
            sub_140075c40(&n_alpha, S(0x140be6e33), al1);  // "alpha"
            bool pass = false;
            {
                StrGuard g0{&n_alpha};
                char* va = sub_1405cfad0(static_cast<char*>(ent) + 0x78, &n_alpha);
                float alpha = VariantGetFloatInline(va);
                if (GB_G(float, 0x140be7da0) == alpha) {
                    void* ent2 = F(void*, self, 0x108);
                    RawString n_comp, n_dis;
                    sub_140075c40(&n_comp, S(0x140be67f1), al2);  // "Button2D"
                    StrGuard g1{&n_comp};
                    char* comp = sub_1405e98f0(ent2, &n_comp);
                    sub_140075c40(&n_dis, S(0x140be67fa), al3);  // "disabled"
                    StrGuard g2{&n_dis};
                    char* vd = sub_1405cfad0(comp + 0x40, &n_dis);
                    pass = VariantGetU32Inline(vd) == 0;
                    g2.armed = false;
                    g1.armed = false;
                    sub_140acf650(&n_dis);
                    sub_140acf650(&n_comp);
                }
                g0.armed = false;
            }
            sub_140acf650(&n_alpha);
            if (!pass) return NetFail(0x140be6e3e);  // "failed join/loading recovery"
            sub_14018f860(ctx, S(0x140be6e39), 0);  // "Back"
            goto advance;
        }
        case 12:
            if (F(u8, self, 0x23c) != 0 || F(u8, self, 0x23d) != 0)
                return NetFail(0x140be6e5b);  // "Back activated before release"
            sub_14018f860(ctx, S(0x140be6e39), 1);  // "Back"
            goto advance;
        default:
            if (F(void*, self, 0x88) != nullptr) return 0;
            if (F(u8, self, 0x23c) == 0) return NetFail(0x140be6e79);  // "Back release cleanup"
            sub_140305160(S(0x140be6e90));
            return 1;
    }
advance:
    {
        u32 now = sub_1400eeb70();
        F(u32, self, 0x254) += 1;
        F(u32, self, 0x260) = now;
    }
    return 0;
}

}  // namespace gt::ui

GB_HOOK(0x140197c60, gt::ui::WorldSelectNetworkTestStep)
