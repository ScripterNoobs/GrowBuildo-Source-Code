// Batch gt-0206 (index 205): gt-app functions at 0x1402c2ec0..0x1402c5320.
//
// * 0x1402c2ec0..0x1402c3660: boost functor_manager<F>::manage for in-place
//   lambdas (op 0 clone, 1 move, 2 destroy, 3 check_functor_type,
//   4.. get_functor_type).  0x1402c2ec0/2f40/2fc0: trivially copyable
//   (NativeGenericDialog::VerifyClosingCallback / VerifyHotkeyFixtures
//   lambdas); 0x1402c3040..3660: lambdas of MountLuaDialogSkin / LuaPageAlpha
//   that capture a std::weak_ptr (weak count at ctrl+0xc).
// * 0x1402c3740..0x1402c3db0: lambda invokers (UI callbacks).
// * 0x1402c3a50..0x1402c3ac0: destructors of two Entity components.
// * 0x1402c3ec0, 0x1402c3f30, 0x1402c4020: three-string record destructor,
//   std::__uninitialized_copy<std::string>, std::vector<uint32_t>::operator=.
// * 0x1402c4190..0x1402c5320: the inventory-drawing tile sheet cache of
//   `anonymous namespace'::EnsureTileSheets(gt::ItemDatabase const&) (a
//   256-byte object behind the pointer at 0x140dee290 holding the
//   ItemDatabase*, seven std::function callbacks and a vector, plus the
//   std::map<Surface*, int> at 0x140dee2c0), LayerSurface(ItemDatabase const&,
//   GuiItemLayer const&) and VerifyGUIItemCatalogFixtures().
//
// Translated from text/chunks/1402c2ec0.asm and the ida-full Hex-Rays output.
// The std::ifstream construction/destruction that the original inlines is
// written out with the same library calls (ios_base, basic_ios::init,
// basic_filebuf, open/close, locale) and its landing pads.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <utility>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

using gt::enet::RawStdFunction;
using gt::enet::RawString;

extern "C" {
// runtime
bool sub_140a847f0(const void* self_type, const void* other);      // std::type_info::operator==
void* sub_140af2030(std::uint64_t size);                            // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                    // operator delete(void*, size_t)
void sub_140acf650(RawString* s);                                   // basic_string::_M_dispose
void sub_140ad2440(void* dst, const void* src);                     // basic_string::_M_assign
char* sub_140ad2550(RawString* s, std::uint64_t* cap, std::uint64_t old_cap);  // basic_string::_M_create
void sub_140ad3540(RawString* dst, RawString* src);                 // basic_string::operator=(&&) (out of line)
void sub_140075c40(RawString* s, const char* lit, void* alloc);    // basic_string(const char*, const alloc&)
[[noreturn]] void sub_140b99cb0();                                  // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);              // std::__throw_out_of_range_fmt
void sub_14008c2e0(void* ctrl);                                     // _Sp_counted_base::_M_weak_release
void sub_140ae79c0(void* ios_base);                                 // ios_base::ios_base()
void sub_140ae7a60(void* ios_base);                                 // ios_base::~ios_base()
void sub_140ae89c0(void* ios, void* sb);                            // basic_ios::init
void sub_140ae8be0(void* ios, std::uint32_t state);                 // basic_ios::clear
void sub_140ab24b0(void* fb);                                       // basic_filebuf::basic_filebuf()
void sub_140ab2890(void* fb);                                       // basic_filebuf::~basic_filebuf()
void* sub_140ab0a60(void* fb, const char* path, std::uint32_t mode);  // basic_filebuf::open
void* sub_140ab0eb0(void* fb);                                      // basic_filebuf::close
void sub_140aa7310(void* f);                                        // __basic_file<char>::~__basic_file()
void sub_140ace280(void* loc);                                      // locale::~locale()
void sub_140abe600(void* ifs);                                      // basic_ifstream::~basic_ifstream()
void* sub_140a88260(void* is, void* v);                             // istream >> unsigned
void* sub_140a880f0(void* is, void* v);                             // istream >> float
void* sub_140a87ca0(void* is, void* v);                             // istream >> (1-byte value)
void* sub_140aeffc0(void* is, void* s);                             // istream >> std::string

// original code
void sub_140088ca0(void* sig, void* var);
std::uint64_t sub_1402c18b0(void* p, std::uint32_t v);
void sub_140164b00(void* p, std::uint64_t v);
void sub_14009ef10(void* p, std::uint64_t v);
void sub_14008d190(void* p, std::uint64_t v);
std::uint64_t sub_1402c0680(void* p, void* v);
void sub_14015d8b0(void* p, RawString* s);
void sub_14009cc70(void* vec, std::uint32_t* v);
void sub_1405ed160(void* p);
char* sub_1405cfad0(void* vars, RawString* name);                   // VariantDB::GetVar
bool sub_14073eb40(void* item, std::uint64_t flag);
void sub_14078cfa0(RawString* result, void* item, std::int32_t count);
char* sub_140008d50();
void* sub_14062d9c0(void* p);
void sub_1405c8140(float* result, void* font, RawString* s, float scale);
void sub_1405cbd50(void* font, float x, float y, RawString* s, float scale, std::int32_t color, std::uint64_t a7,
                   std::uint64_t a8);
void sub_1405c8e10(void* font, float x, float y, RawString* s, float scale, std::uint64_t a6);
void sub_1402c4190(void* fns);
void sub_1402c4260();
void sub_1402c43f0(void* db);
void sub_1402cdd60(void* node);
char* sub_1407958a0(void* cache, std::uint32_t id, std::uint32_t flag);
char* sub_1402c4840(void* db, std::uint32_t id, std::uint32_t flag);
char* sub_1402c4920(void* db, void* layer);
void sub_14030a6a0(RawString* out);
char* sub_14030d300();
void sub_1407926c0(RawString* result, RawString* name, void* opts);
void sub_14000dda0(void* opts);
char* sub_1405d58c0(void* p, RawString* path, std::uint32_t flag);
char* sub_1405d5db0(void* p, RawString* name);
void sub_1405d73f0(void* surf);
void sub_1405c0d60(const char* fmt, ...);
void sub_140305160(const char* fmt, ...);
void sub_140239550(void* out, void* begin, void* end);
void sub_140741220(void* db, void* bytes);
void sub_140082e60(void* items);
std::uint32_t sub_14083d080(void* item);
void sub_140788c90(void* out, void* db, std::uint32_t id, float a4, float a5, float a6, std::int32_t a7,
                   std::uint32_t a8, std::uint32_t a9, std::uint32_t a10, std::uint32_t a11, float a12,
                   std::uint32_t a13, std::int32_t a14);
void sub_1405e01a0(void* surf, float x, float y, std::uint32_t a4, std::uint32_t a5, float* scale,
                   std::uint32_t a7, std::uint32_t a8, std::uint32_t a9, std::uint64_t* a10, std::uint32_t a11,
                   std::uint32_t a12, std::uint64_t a13, void* a14);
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
inline T& F(const void* base, std::uintptr_t off) { return GB_FIELD(T, base, off); }
inline char* At(const void* base, std::uintptr_t off) {
    return reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

// Runs f() only when the scope is left by an exception (landing pads of the
// original); disarm() on the normal path.
template <class Fn>
struct OnUnwind {
    Fn f;
    bool armed = true;
    ~OnUnwind() {
        if (armed) f();
    }
    void disarm() { armed = false; }
};
template <class Fn>
OnUnwind(Fn) -> OnUnwind<Fn>;

inline void StrInit(RawString* s) {
    s->p = s->buf;
    s->n = 0;
    s->buf[0] = 0;
}
// Inline basic_string::_M_dispose.
inline void StrDispose(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}
// std::string move assignment as inlined by the original.
inline void StrMoveAssign(RawString* dst, RawString* src) {
    *reinterpret_cast<std::string*>(dst) = std::move(*reinterpret_cast<std::string*>(src));
}

// Stack string with a short literal built in place, disposed on scope exit.
struct LStr {
    RawString s;
    LStr(const char* lit, u64 n) {
        s.p = s.buf;
        std::memcpy(s.buf, lit, n + 1);
        s.n = n;
    }
    ~LStr() { StrDispose(&s); }
};

constexpr u64 kItemInv = 0xaf8af8af8af8af8bull;  // 1 / (0x118 / 8)

// --- boost functor managers ------------------------------------------------

template <u64 TypeInfoVa>
inline void GetType(void* out) {
    F<const void*>(out, 0) = GB_GP(const void, TypeInfoVa);
    F<u16>(out, 8) = 0;
}

template <u64 TypeInfoVa>
inline void CheckType(const void* in, void* out) {
    bool same = sub_140a847f0(F<const void*>(out, 0), GB_GP(const void, TypeInfoVa));
    F<const void*>(out, 0) = same ? in : nullptr;
}

template <u64 TypeInfoVa>
inline void ManageTrivial8(const void* in, void* out, u32 op) {
    if (op == 4) {
        GetType<TypeInfoVa>(out);
        return;
    }
    if (op <= 1) {
        F<u64>(out, 0) = F<u64>(in, 0);
        return;
    }
    if (op == 2) return;
    if (op == 3) {
        CheckType<TypeInfoVa>(in, out);
        return;
    }
    GetType<TypeInfoVa>(out);
}

template <u64 TypeInfoVa>
inline void ManageTrivial16(const void* in, void* out, u32 op) {
    if (op == 4) {
        GetType<TypeInfoVa>(out);
        return;
    }
    if (op <= 1) {
        u64 a = F<u64>(in, 0), b = F<u64>(in, 8);
        F<u64>(out, 0) = a;
        F<u64>(out, 8) = b;
        return;
    }
    if (op == 2) return;
    if (op == 3) {
        CheckType<TypeInfoVa>(in, out);
        return;
    }
    GetType<TypeInfoVa>(out);
}

// Functor {X, std::weak_ptr control block at +8}.
template <u64 TypeInfoVa>
inline void ManageWeak16(const void* in, void* out, u32 op) {
    if (op == 4) {
        GetType<TypeInfoVa>(out);
        return;
    }
    if (op <= 1) {
        u64 a = F<u64>(in, 0);
        char* ctrl = F<char*>(in, 8);
        F<u64>(out, 0) = a;
        F<char*>(out, 8) = ctrl;
        if (ctrl != nullptr) {
            if (__atomic_add_fetch(&F<i32>(ctrl, 0xc), 1, __ATOMIC_ACQ_REL) == 0) __builtin_trap();
        }
        if (op == 1) {
            char* c = F<char*>(in, 8);
            if (c != nullptr) sub_14008c2e0(c);
        }
        return;
    }
    if (op == 2) {
        char* c = F<char*>(out, 8);
        if (c == nullptr) return;
        if (__atomic_sub_fetch(&F<i32>(c, 0xc), 1, __ATOMIC_ACQ_REL) != 0) return;
        GB_VCALL(void(void*), c, 0x18)(c);
        return;
    }
    if (op == 3) {
        CheckType<TypeInfoVa>(in, out);
        return;
    }
    GetType<TypeInfoVa>(out);
}

// Variant (0x90 bytes): type +0, value +0x10, change signal pointer +0x40.
inline void VariantSignal(char* var, std::uintptr_t sig_off) {
    void* sig = F<void*>(var, sig_off);
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
}

}  // namespace

// ---------------------------------------------------------------------------
// Managers.
void Manage_2ec0(const void* in, void* out, u32 op) { ManageTrivial8<0x140c19950>(in, out, op); }
void Manage_2f40(const void* in, void* out, u32 op) { ManageTrivial16<0x140c19940>(in, out, op); }
void Manage_2fc0(const void* in, void* out, u32 op) { ManageTrivial16<0x140c19930>(in, out, op); }
void Manage_3040(const void* in, void* out, u32 op) { ManageWeak16<0x140c19a70>(in, out, op); }
void Manage_3120(const void* in, void* out, u32 op) { ManageWeak16<0x140c19a60>(in, out, op); }
void Manage_3200(const void* in, void* out, u32 op) { ManageWeak16<0x140c19a50>(in, out, op); }
void Manage_32e0(const void* in, void* out, u32 op) { ManageWeak16<0x140c19a40>(in, out, op); }
void Manage_33c0(const void* in, void* out, u32 op) { ManageWeak16<0x140c19a30>(in, out, op); }
void Manage_34a0(const void* in, void* out, u32 op) { ManageWeak16<0x140c19a20>(in, out, op); }
void Manage_3580(const void* in, void* out, u32 op) { ManageWeak16<0x140c19a10>(in, out, op); }
void Manage_3660(const void* in, void* out, u32 op) { ManageWeak16<0x140c19a00>(in, out, op); }

// ---------------------------------------------------------------------------
// 0x1402c3740: lambda(Entity* e): if e is the owner's pending entity
// (+0x1e8), clear it and set the entity variant at +0xd8 to uint32 1.
void Invoke_3740(void* const* closure, char* e) {
    char* owner = static_cast<char*>(*closure);
    if (e != F<char*>(owner, 0x1e8)) return;
    F<void*>(owner, 0x1e8) = nullptr;
    void* sig = F<void*>(e, 0x118);
    F<u32>(e, 0xd8) = 5;
    F<u32>(e, 0xe8) = 1;
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), e + 0xd8);
}

// 0x1402c3790 / 0x1402c37a0
u64 Invoke_3790(void* const* closure, u8 v) { return sub_1402c18b0(F<void*>(*closure, 0x48), v); }
u64 Invoke_37a0(void* const* closure, u8 v) { return sub_1402c18b0(F<void*>(*closure, 0x30), v); }
// 0x1402c37b0 / 0x1402c37c0 / 0x1402c37d0 / 0x1402c37e0 (argument forwarded unchanged)
void Invoke_37b0(void* const* closure, u64 v) { sub_140164b00(F<void*>(*closure, 0x60), v); }
void Invoke_37c0(void* const* closure, u64 v) { sub_14009ef10(F<void*>(*closure, 0x78), v); }
void Invoke_37d0(void* const* closure, u64 v) { sub_14009ef10(F<void*>(*closure, 0x18), v); }
void Invoke_37e0(void* const* closure, u64 v) { sub_14008d190(F<void*>(*closure, 0x90), v); }

// 0x1402c37f0
u64 Invoke_37f0(void* const* closure, const u64* v) {
    void* p = F<void*>(*closure, 0xa8);
    u64 copy = *v;
    return sub_1402c0680(p, &copy);
}

// 0x1402c3820: lambda(bool on) { if (on) owner->Show("menus"); }
void Invoke_3820(void* const* closure, bool on) {
    if (!on) return;
    void* owner = *closure;
    LStr s("menus", 5);
    sub_14015d8b0(owner, &s.s);
}

// 0x1402c38a0: lambda(const std::string& text) { owner->Show("reply"); *out = text; }
void Invoke_38a0(void* const* closure, const void* text) {
    void* owner = closure[0];
    {
        LStr s("reply", 5);
        sub_14015d8b0(owner, &s.s);
    }
    sub_140ad2440(closure[1], text);
}

// 0x1402c3920: lambda(VariantList* v): collects ids whose second variant is 11.
void Invoke_3920(void* const* closure, char* vl) {
    u32 r9 = F<u32>(vl, 0);
    u32 r10;
    if (r9 == 0) {
        F<u32>(vl, 0) = 1;
        F<u32>(vl, 0x10) = 0;
        void* sig = F<void*>(vl, 0x40);
        if (sig == nullptr) {
            r10 = 0;
            goto second;
        }
        sub_140088ca0(F<void*>(sig, 8), vl);
    }
    r10 = static_cast<u32>(_mm_cvtt_ss2si(_mm_set_ss(F<float>(vl, 0x10))));
    r9 = r10;
    if (r10 > 1) return;
second:
    if (F<u32>(vl, 0x90) == 0) {
        void* sig = F<void*>(vl, 0xd0);
        F<u32>(vl, 0x90) = 5;
        F<u32>(vl, 0xa0) = 0;
        if (sig == nullptr) return;
        sub_140088ca0(F<void*>(sig, 8), vl + 0x90);
    }
    if (F<u32>(vl, 0xa0) != 11) return;
    char* vec = static_cast<char*>(closure[0]);
    u32 tmp = r9;
    u32* end = F<u32*>(vec, 8);
    if (end == F<u32*>(vec, 0x10)) {
        sub_14009cc70(vec, &tmp);
    } else {
        *end = r9;
        F<u32*>(vec, 8) = end + 1;
    }
    if (r10 == 1) ++F<i32>(closure[1], 0);
}

// 0x1402c3a50 / 0x1402c3a70 / 0x1402c3aa0 / 0x1402c3ac0: component destructors.
void Dtor_3a50(void* self) {
    F<char*>(self, 0) = GB_G(char*, 0x140d08240) + 0x10;
    sub_1405ed160(self);
}
void DeletingDtor_3a70(void* self) {
    F<char*>(self, 0) = GB_G(char*, 0x140d08240) + 0x10;
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xa0);
}
void Dtor_3aa0(void* self) {
    F<char*>(self, 0) = GB_G(char*, 0x140d08220) + 0x10;
    sub_1405ed160(self);
}
void DeletingDtor_3ac0(void* self) {
    F<char*>(self, 0) = GB_G(char*, 0x140d08220) + 0x10;
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x98);
}

// 0x1402c3af0: one-shot lambda drawing an item's count text with a shadow.
// Closure: [0] bool* done, [1] ItemDatabase*, [2] u32* item id, [3] float[2]
// position, [4] float* scale, [5] u8* flags, [6] i32* count.
void Invoke_3af0(void* const* c) {
    u8* done = static_cast<u8*>(c[0]);
    if (*done != 0) return;
    *done = 1;
    struct Guard {
        RawString s;
        ~Guard() { StrDispose(&s); }
    } text;
    StrInit(&text.s);
    i32 count = F<i32>(c[6], 0);
    u32 id = F<u32>(c[2], 0);
    if (id == 0 || count == 0 || (F<u8>(c[5], 0) & 2) != 0) return;
    char* db = static_cast<char*>(c[1]);
    char* begin = F<char*>(db, 8);
    u64 n = static_cast<u64>((F<char*>(db, 0x10) - begin) >> 3) * kItemInv;
    if (static_cast<u64>(id) >= n) return;
    float scale = F<float>(c[4], 0);
    float px = F<float>(c[3], 0);
    float py = F<float>(c[3], 4);
    u64 off = static_cast<u64>(id) * 0x118;
    if (!sub_14073eb40(begin + off, 0x62)) return;
    RawString tmp;
    sub_14078cfa0(&tmp, F<char*>(db, 8) + off, count);
    sub_140ad3540(&text.s, &tmp);
    sub_140acf650(&tmp);
    float half = 0.5f * scale;
    char* app = sub_140008d50();
    void* font = sub_14062d9c0(app + 0x2c0);
    float m[2];
    sub_1405c8140(m, font, &text.s, half);
    float s32 = scale * 32.0f;
    float x = (px + s32) - m[0];
    float y = (py + s32) - m[1];
    app = sub_140008d50();
    font = sub_14062d9c0(app + 0x2c0);
    sub_1405cbd50(font, 2.0f + x, y + 2.0f, &text.s, half, 0x96, 0, 0);
    sub_1405c8e10(font, x, y, &text.s, half, 0);
}

// 0x1402c3db0: lambda(Variant* size): entity "size2d" = size * 32.
void Invoke_3db0(void* closure, char* var) {
    void* vars = F<char*>(closure, 0x38) + 0x78;
    LStr key("size2d", 6);
    char* dst = sub_1405cfad0(vars, &key.s);
    u64 bits;
    if (F<u32>(var, 0) != 0) {
        __m128 v = _mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(var + 0x10)));
        v = _mm_mul_ps(v, _mm_loadu_ps(GB_GP(const float, 0x140c19b10)));
        _mm_storel_pi(reinterpret_cast<__m64*>(&bits), v);
    } else {
        void* sig = F<void*>(var, 0x40);
        F<u32>(var, 0) = 3;
        F<u64>(var, 0x10) = 0;
        if (sig != nullptr) {
            sub_140088ca0(F<void*>(sig, 8), var);
            __m128 v = _mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(var + 0x10)));
            v = _mm_mul_ps(v, _mm_loadu_ps(GB_GP(const float, 0x140c19b10)));
            _mm_storel_pi(reinterpret_cast<__m64*>(&bits), v);
        } else {
            bits = 0;
        }
    }
    F<u64>(dst, 0x10) = bits;
    F<u32>(dst, 0) = 3;
    VariantSignal(dst, 0x40);
}

// 0x1402c3ec0: destructor of a record of three std::string at +0, +0x20, +0x40.
void Dtor_3ec0(RawString* s) {
    StrDispose(&s[2]);
    StrDispose(&s[1]);
    StrDispose(&s[0]);
}

// 0x1402c3f30: std::__uninitialized_copy for std::string.
RawString* UninitCopyStrings(const RawString* first, const RawString* last, RawString* dest) {
    RawString* cur = dest;
    if (first == last) return dest;
    try {
        for (const RawString* src = first;;) {
            u64 len = src->n;
            char* dp = cur->buf;
            cur->p = cur->buf;
            const char* sp = src->p;
            u64 tmp = len;
            u64 out_len;
            if (len > 0xf) {
                dp = sub_140ad2550(cur, &tmp, 0);
                u64 cap = tmp;
                cur->p = dp;
                cur->cap = cap;
                if (cap == 0) {
                    *dp = *sp;
                    out_len = tmp;
                } else if (cap + 1 == 0) {
                    out_len = ~0ull;
                } else {
                    std::memcpy(dp, sp, cap + 1);
                    out_len = tmp;
                }
            } else if (len == 0) {
                *dp = *sp;
                out_len = tmp;
            } else {
                std::memcpy(dp, sp, len + 1);
                out_len = tmp;
            }
            ++src;
            cur->n = out_len;
            ++cur;
            if (last == src) return cur;
        }
    } catch (...) {
        for (RawString* p = dest; p != cur; ++p) sub_140acf650(p);
        throw;
    }
}

// 0x1402c4020: std::vector<uint32_t>::operator=(const vector&).
void VectorU32Assign(char* self, const char* other) {
    if (other == self) return;
    char* oend = F<char*>(other, 8);
    char* sb = F<char*>(self, 0);
    char* ob = F<char*>(other, 0);
    i64 n = oend - ob;
    char* new_end;
    if (static_cast<u64>(F<char*>(self, 0x10) - sb) < static_cast<u64>(n)) {
        i64 cap = F<char*>(self, 0x10) - sb;
        char* p = static_cast<char*>(sub_140af2030(static_cast<u64>(n)));
        std::memcpy(p, ob, static_cast<u64>(n));
        if (sb != nullptr) sub_140af1ff0(sb, static_cast<u64>(cap));
        new_end = p + n;
        F<char*>(self, 0) = p;
        F<char*>(self, 0x10) = new_end;
    } else {
        i64 sz = F<char*>(self, 8) - sb;
        if (static_cast<u64>(sz) < static_cast<u64>(n)) {
            if (sz > 4) {
                std::memmove(sb, ob, static_cast<u64>(sz));
            } else if (sz == 4) {
                F<u32>(sb, 0) = F<u32>(ob, 0);
            }
            char* se = F<char*>(self, 8);
            char* b = F<char*>(self, 0);
            i64 have = se - b;
            char* src = F<char*>(other, 0) + have;
            i64 rest = F<char*>(other, 8) - src;
            new_end = b + n;
            if (rest > 0) {
                std::memcpy(se, src, static_cast<u64>(rest));
                new_end = F<char*>(self, 0) + n;
            }
        } else if (n > 4) {
            std::memmove(sb, ob, static_cast<u64>(n));
            new_end = F<char*>(self, 0) + n;
        } else {
            new_end = sb + n;
            if (n == 4) F<u32>(sb, 0) = F<u32>(ob, 0);
        }
    }
    F<char*>(self, 8) = new_end;
}

// 0x1402c4170 / 0x1402c4180
void Nullsub_4170() {}
void Nullsub_4180() {}

// ---------------------------------------------------------------------------
// Tile sheet cache (EnsureTileSheets).
namespace {

// Seven std::function callbacks: destroy in reverse order.
inline void DestroyFns(char* fns) {
    for (int i = 6; i >= 0; --i) {
        RawStdFunction* f = reinterpret_cast<RawStdFunction*>(fns + 0x20 * i);
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
}

// std::map<Surface*, int> at 0x140dee2c0: erase all nodes, reset header.
inline void ClearSurfaceMap(char* node) {
    while (node != nullptr) {
        sub_1402cdd60(F<void*>(node, 0x18));
        char* next = F<char*>(node, 0x10);
        sub_140af1ff0(node, 0x30);
        node = next;
    }
}
inline void ResetSurfaceMapHeader() {
    char* header = GB_GP(char, 0x140dee2c8);
    GB_G(void*, 0x140dee2d0) = nullptr;
    GB_G(char*, 0x140dee2d8) = header;
    GB_G(char*, 0x140dee2e0) = header;
    GB_G(u64, 0x140dee2e8) = 0;
}

inline void** CacheRef() { return GB_G(void**, 0x140d04a10); }

}  // namespace

// 0x1402c4190: destroy the seven callbacks of a cache object (at +8).
void DestroyTileSheetCallbacks(char* fns) { DestroyFns(fns); }

// 0x1402c4260: drop the cache object and the surface map.
void ResetTileSheets() {
    void** ref = CacheRef();
    char* old = static_cast<char*>(*ref);
    *ref = nullptr;
    if (old != nullptr) {
        char* vb = F<char*>(old, 0xe8);
        if (vb != nullptr) sub_140af1ff0(vb, static_cast<u64>(F<char*>(old, 0xf8) - vb));
        DestroyFns(old + 8);
        sub_140af1ff0(old, 0x100);
    }
    char* node = GB_G(char*, 0x140dee2d0);
    GB_G(u64, 0x140dee2f8) = 0;
    GB_G(u64, 0x140dee2f0) = 0;
    ClearSurfaceMap(node);
    ResetSurfaceMapHeader();
}

// 0x1402c43f0: (re)build the cache for this ItemDatabase.
void EnsureTileSheets(char* db) {
    void** ref = CacheRef();
    if (*ref != nullptr && GB_G(char*, 0x140dee2f8) == db && GB_G(u64, 0x140dee2f0) == F<u64>(db, 8)) return;
    sub_1402c4260();
    GB_G(u64, 0x140dee2f0) = F<u64>(db, 8);

    static constexpr u64 kTmpInvoker[7] = {0x1402cc1c0, 0x1402cc600, 0x1402d2230, 0x1402cbfa0,
                                           0x1402cc7f0, 0x1402ccb70, 0x1402d22b0};
    static constexpr u64 kHeapManager[7] = {0x140d057e0, 0x140d057c0, 0x140d063e0, 0x140d06310,
                                            0x140d06380, 0x140d062b0, 0x140d06020};
    static constexpr u64 kHeapInvoker[7] = {0x140d057f0, 0x140d057d0, 0x140d063f0, 0x140d06320,
                                            0x140d06390, 0x140d062c0, 0x140d06030};
    alignas(16) RawStdFunction tmp[7];
    for (int i = 0; i < 7; ++i) {
        tmp[i].storage[0] = 0;
        tmp[i].storage[1] = 0;
        tmp[i].manager = GB_G(gt::enet::StdFunctionManager, 0x140c19b20 + 8 * i);
        tmp[i].invoker = GB_GP(char, kTmpInvoker[i]);
    }
    GB_G(char*, 0x140dee2f8) = db;
    char* obj;
    try {
        obj = static_cast<char*>(sub_140af2030(0x100));
    } catch (...) {
        sub_1402c4190(tmp);
        throw;
    }
    F<char*>(obj, 0) = db;
    for (int i = 0; i < 7; ++i) {
        RawStdFunction* f = reinterpret_cast<RawStdFunction*>(obj + 8 + 0x20 * i);
        f->storage[0] = tmp[i].storage[0];
        f->storage[1] = tmp[i].storage[1];
        f->manager = GB_G(gt::enet::StdFunctionManager, kHeapManager[i]);
        f->invoker = GB_G(void*, kHeapInvoker[i]);
        tmp[i].manager = nullptr;
        tmp[i].invoker = nullptr;
    }
    F<u64>(obj, 0xe8) = 0;
    F<u64>(obj, 0xf0) = 0;
    F<u64>(obj, 0xf8) = 0;
    char* old = static_cast<char*>(*ref);
    *ref = obj;
    if (old != nullptr) {
        char* vb = F<char*>(old, 0xe8);
        if (vb != nullptr) sub_140af1ff0(vb, static_cast<u64>(F<char*>(old, 0xf8) - vb));
        sub_1402c4190(old + 8);
        sub_140af1ff0(old, 0x100);
    }
    DestroyFns(reinterpret_cast<char*>(tmp));
}

// 0x1402c4840: surface of an item tile sheet, with the frame size override
// from the surface map.
char* TileSheetSurface(char* db, u16 id, u8 flag) {
    sub_1402c43f0(db);
    char* tex = sub_1407958a0(*CacheRef(), id, flag);
    char* node = GB_G(char*, 0x140dee2d0);
    if (node == nullptr) return tex;
    char* header = GB_GP(char, 0x140dee2c8);
    char* res = header;
    do {
        if (F<char*>(node, 0x20) < tex) {
            node = F<char*>(node, 0x18);
        } else {
            res = node;
            node = F<char*>(node, 0x10);
        }
    } while (node != nullptr);
    if (res == header) return tex;
    if (tex < F<char*>(res, 0x20)) return tex;
    if (tex == nullptr) return tex;
    i32 frame = F<i32>(res, 0x28);
    float f = static_cast<float>(frame);
    if (f == F<float>(tex, 0x7c) && f == F<float>(tex, 0x80)) return tex;
    i32 w = F<i32>(tex, 0x24);
    F<float>(tex, 0x7c) = f;
    F<float>(tex, 0x80) = f;
    i32 q = w / frame;
    F<i32>(tex, 0x74) = q;
    F<i32>(tex, 0x78) = q;
    return tex;
}

namespace {

// TileSheet load options (0x68 bytes) passed to 0x1407926c0, destroyed by
// 0x14000dda0: {u32 2, u32 1 (+5, +6 bytes overwritten)}, two strings, a
// std::function<bool(const std::string&)> predicate.
struct alignas(16) SheetOpts {
    u64 hdr;               // +0x00
    RawString s1;          // +0x08
    RawString s2;          // +0x28
    RawStdFunction pred;   // +0x48
};
static_assert(offsetof(SheetOpts, s1) == 0x08);
static_assert(offsetof(SheetOpts, s2) == 0x28);
static_assert(offsetof(SheetOpts, pred) == 0x48);
static_assert(sizeof(SheetOpts) == 0x70);

inline void SheetOptsInit(SheetOpts* o) {
    o->hdr = 0x100000002ull;
    StrInit(&o->s1);
    StrInit(&o->s2);
    o->pred.storage[0] = 0;
    o->pred.storage[1] = 0;
    o->pred.manager = nullptr;
    o->pred.invoker = nullptr;
}

// Fill the options like the original: s1 = 0x14030a6a0(), s2 = app path,
// flag bytes +6 / +5, predicate = (manager, invoker).
inline void SheetOptsFill(SheetOpts* o, gt::enet::StdFunctionManager mgr, void* inv) {
    {
        RawString tmp;
        sub_14030a6a0(&tmp);
        StrMoveAssign(&o->s1, &tmp);
        StrDispose(&tmp);
    }
    char* app = sub_140008d50();
    sub_140ad2440(&o->s2, app + 0x10ec0);
    app = sub_140008d50();
    reinterpret_cast<u8*>(&o->hdr)[6] = F<u8>(app, 0xe570);
    char* am = sub_14030d300();
    RawStdFunction old = o->pred;
    o->pred.storage[0] = 0;
    o->pred.storage[1] = 0;
    reinterpret_cast<u8*>(&o->hdr)[5] = F<u8>(am, 0x90);
    o->pred.manager = mgr;
    o->pred.invoker = inv;
    if (old.manager != nullptr) old.manager(&old, &old, 3);
}

}  // namespace

// 0x1402c4920: `anonymous namespace'::LayerSurface(ItemDatabase const&, GuiItemLayer const&).
char* LayerSurface(char* db, char* layer) {
    i32 kind = F<i32>(layer, 0);
    if (kind >= 0) {
        u64 n = static_cast<u64>((F<char*>(db, 0x10) - F<char*>(db, 8)) >> 3) * kItemInv;
        if (static_cast<u64>(static_cast<u32>(kind)) < n) return sub_1402c4840(db, static_cast<u32>(kind), F<u8>(layer, 0x24));
        return nullptr;
    }
    const char* lit;
    switch (kind) {
        case -3: lit = GB_GP(const char, 0x140c18927); break;  // "game/petleo.rttex"
        case -2: lit = GB_GP(const char, 0x140c18910); break;  // "game/gui_itembox.rttex"
        case -1: lit = GB_GP(const char, 0x140c18900); break;  // "game/seed.rttex"
        default: return nullptr;
    }
    RawString path;
    {
        u64 alloc;
        sub_140075c40(&path, lit, &alloc);
    }
    OnUnwind path_guard{[&] { StrDispose(&path); }};
    u8 flag;
    if (F<i32>(layer, 0) == -2) {
        flag = 1;
    } else {
        SheetOpts opts;
        SheetOptsInit(&opts);
        OnUnwind opts_guard{[&] { sub_14000dda0(&opts); }};
        SheetOptsFill(&opts, GB_G(gt::enet::StdFunctionManager, 0x140c19b60), GB_GP(char, 0x1402cc140));
        RawString name;
        {
            char alloc;
            sub_140075c40(&name, lit, &alloc);
        }
        OnUnwind name_guard{[&] { StrDispose(&name); }};
        RawString res;
        sub_1407926c0(&res, &name, &opts);
        StrMoveAssign(&path, &res);
        StrDispose(&res);
        name_guard.disarm();
        StrDispose(&name);
        opts_guard.disarm();
        sub_14000dda0(&opts);
        flag = 0;
    }
    char* app = sub_140008d50();
    char* tex = sub_1405d58c0(app + 0x810, &path, flag & 1);
    if (tex != nullptr) {
        sub_1405d73f0(tex);
        i32 k = F<i32>(layer, 0);
        float f;
        i32 d;
        if (k == -1) {
            f = 16.0f;
            d = 16;
        } else if (k == -2) {
            f = 40.0f;
            d = 40;
        } else {
            f = 32.0f;
            d = 32;
        }
        i32 w = F<i32>(tex, 0x24);
        F<float>(tex, 0x7c) = f;
        F<float>(tex, 0x80) = f;
        i32 q = w / d;
        F<i32>(tex, 0x74) = q;
        F<i32>(tex, 0x78) = q;
    }
    path_guard.disarm();
    StrDispose(&path);
    return tex;
}

// 0x1402c5220: run the pending-surface callback (+0xa8) for every queued
// entry, clear the queue and the surface map.
void FlushTileSheets() {
    char* g = static_cast<char*>(*CacheRef());
    if (g != nullptr) {
        u64* it = F<u64*>(g, 0xe8);
        u64* end = F<u64*>(g, 0xf0);
        if (it != end) {
            for (; end != it; ++it) {
                u64 v = *it;
                if (v == 0) continue;
                u64 tmp = v;
                if (F<void*>(g, 0xb8) == nullptr) sub_140b99cb0();
                F<void (*)(void*, u64*)>(g, 0xc0)(g + 0xa8, &tmp);
            }
            u64* b = F<u64*>(g, 0xe8);
            if (F<u64*>(g, 0xf0) != b) F<u64*>(g, 0xf0) = b;
        }
    }
    ClearSurfaceMap(GB_G(char*, 0x140dee2d0));
    ResetSurfaceMapHeader();
}

// ---------------------------------------------------------------------------
// 0x1402c5320: VerifyGUIItemCatalogFixtures().
namespace {

// std::ifstream (0x1f0 bytes): istream vptr +0, gcount +8, basic_filebuf
// +0x10 (locale +0x48, __basic_file +0x58), virtual base basic_ios +0xe0
// (state +0x100, rdbuf +0x1c8).
constexpr std::uintptr_t kIos = 0xe0;

inline std::uintptr_t VbOff(const char* vptr) { return static_cast<std::uintptr_t>(*reinterpret_cast<const i64*>(vptr - 0x18)); }

inline void IfsIstreamPartDtor(char* S, char* v1, char* v2) {
    F<char*>(S, 0) = v1;
    F<char*>(S, VbOff(v1)) = v2;
    F<u64>(S, 8) = 0;
}
inline void IfsIosDtor(char* S) {
    F<char*>(S, kIos) = GB_G(char*, 0x140d092a0) + 0x10;
    sub_140ae7a60(S + kIos);
}

void IfsConstruct(char* S, const char* path, u32 mode) {
    char* ios = S + kIos;
    sub_140ae79c0(ios);
    F<u16>(S, 0x1c0) = 0;
    F<u64>(S, 0x1c8) = 0;
    F<u64>(S, 0x1d0) = 0;
    F<u64>(S, 0x1d8) = 0;
    F<u64>(S, 0x1e0) = 0;
    F<char*>(S, kIos) = GB_G(char*, 0x140d092a0) + 0x10;
    char** vtt = GB_G(char**, 0x140d07de0);
    char* v1 = vtt[1];
    char* v2 = vtt[2];
    F<u64>(S, 0x1b8) = 0;
    F<char*>(S, 0) = v1;
    F<char*>(S, VbOff(v1)) = v2;
    F<u64>(S, 8) = 0;
    try {
        sub_140ae89c0(S + VbOff(v1), nullptr);
    } catch (...) {
        IfsIosDtor(S);
        throw;
    }
    char* vt = GB_G(char*, 0x140d08ee0);
    F<char*>(S, 0) = vt + 0x18;
    F<char*>(S, kIos) = vt + 0x40;
    try {
        sub_140ab24b0(S + 0x10);
    } catch (...) {
        IfsIstreamPartDtor(S, v1, v2);
        IfsIosDtor(S);
        throw;
    }
    try {
        sub_140ae89c0(S + kIos, S + 0x10);
        void* r = sub_140ab0a60(S + 0x10, path, mode);
        char* io = S + VbOff(F<char*>(S, 0));
        if (r != nullptr)
            sub_140ae8be0(io, 0);
        else
            sub_140ae8be0(io, F<u32>(io, 0x20) | 4);
    } catch (...) {
        sub_140ab2890(S + 0x10);
        IfsIstreamPartDtor(S, v1, v2);
        IfsIosDtor(S);
        throw;
    }
}

// Inline ~basic_ifstream (normal path).
void IfsDestroy(char* S) {
    char* vt = GB_G(char*, 0x140d08ee0);
    F<char*>(S, 0) = vt + 0x18;
    F<char*>(S, kIos) = vt + 0x40;
    F<char*>(S, 0x10) = GB_G(char*, 0x140d08e90) + 0x10;
    try {
        sub_140ab0eb0(S + 0x10);
    } catch (...) {
    }
    sub_140aa7310(S + 0x58);
    F<char*>(S, 0x10) = GB_G(char*, 0x140d08f30) + 0x10;
    sub_140ace280(S + 0x48);
    char** vtt = GB_G(char**, 0x140d07de0);
    IfsIstreamPartDtor(S, vtt[1], vtt[2]);
    IfsIosDtor(S);
}

inline bool StreamFailed(void* s) {
    char* p = static_cast<char*>(s);
    return (F<u8>(p, VbOff(F<char*>(p, 0)) + 0x20) & 5) != 0;
}

inline void FreeVec(char* v) {
    char* b = F<char*>(v, 0);
    if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F<char*>(v, 0x10) - b));
}

inline float AbsF(float x) { return __builtin_fabsf(x); }

// Everything between the two stream constructions and their destruction.
u32 VerifyBody(char* fx, char* cache) {
    alignas(16) u64 it_end[2] = {0, 0xffffffffull};
    alignas(16) u64 it_begin[2];
    it_begin[0] = F<u64>(cache, VbOff(F<char*>(cache, 0)) + 0xe8);
    it_begin[1] = 0xffffffffull;
    alignas(16) char bytes[0x18];
    sub_140239550(bytes, it_begin, it_end);
    OnUnwind bytes_guard{[&] { FreeVec(bytes); }};
    alignas(16) char db[0x30];
    sub_140741220(db, bytes);
    OnUnwind db_guard{[&] { sub_140082e60(db + 8); }};
    sub_1402c4260();
    u32 draws = 0;
    u32 lists = 0;
    gt::enet::StdFunctionManager pred_mgr = GB_G(gt::enet::StdFunctionManager, 0x140c19ba0);
    void* pred_inv = GB_GP(char, 0x1402cc180);
    u32 ok = 0;
    for (;;) {
        u32 id, u_d4, u_d0, u_cc, cnt;
        float f_c4, f_c0;
        u8 ch;
        void* s = sub_140a88260(fx, &id);
        s = sub_140a880f0(s, &f_c4);
        s = sub_140a88260(s, &u_d4);
        s = sub_140a88260(s, &u_d0);
        s = sub_140a88260(s, &u_cc);
        s = sub_140a880f0(s, &f_c0);
        s = sub_140a87ca0(s, &ch);
        s = sub_140a88260(s, &cnt);
        if (StreamFailed(s)) {
            sub_1402c4260();
            const char* verdict = GB_GP(const char, 0x140c18939);  // "FAIL"
            ok = 0;
            if (lists == 0x1ebf && F<char*>(db, 0x10) - F<char*>(db, 8) == 0x1746c0 && (F<u8>(fx, 0x100) & 2) != 0) {
                ok = 1;
                verdict = GB_GP(const char, 0x140c1893e);  // "PASS"
            }
            sub_140305160(GB_GP(const char, 0x140c18ab0), verdict, lists, draws);
            break;
        }
        u8 chv = ch;
        char* begin = F<char*>(db, 8);
        u64 n = static_cast<u64>((F<char*>(db, 0x10) - begin) >> 3) * kItemInv;
        if (static_cast<u64>(id) >= n) sub_140b99ad0(GB_GP(const char, 0x140c189c8), static_cast<u64>(id), n);
        u32 e = sub_14083d080(begin + static_cast<u64>(id) * 0x118);
        alignas(16) char layers[0x18];
        sub_140788c90(layers, db, id, 12.25f, 19.5f, f_c4, -1, e, u_d4, u_cc, u_d0, f_c0, chv, 1);
        OnUnwind layers_guard{[&] { FreeVec(layers); }};
        char* lb = F<char*>(layers, 0);
        char* le = F<char*>(layers, 8);
        bool failed = false;
        if (static_cast<u64>(cnt) != static_cast<u64>((le - lb) >> 3) * 0xcccccccccccccccdull) {
            sub_1405c0d60(GB_GP(const char, 0x140c18a18), id);
            sub_1402c4260();
            failed = true;
        }
        for (char* L = lb; !failed && L != le; L += 0x28) {
            RawString name;
            StrInit(&name);
            OnUnwind name_guard{[&] { StrDispose(&name); }};
            u32 u_f0, u_ec, u_e8, u_e4, u_e0, u_dc;
            float f_fc, f_f8, f_f4;
            void* t = sub_140aeffc0(fx, &name);
            t = sub_140a880f0(t, &f_fc);
            t = sub_140a880f0(t, &f_f8);
            t = sub_140a88260(t, &u_f0);
            t = sub_140a88260(t, &u_ec);
            t = sub_140a880f0(t, &f_f4);
            t = sub_140a88260(t, &u_e8);
            t = sub_140a88260(t, &u_e4);
            t = sub_140a88260(t, &u_e0);
            t = sub_140a88260(t, &u_dc);
            if (StreamFailed(t) || AbsF(f_fc - F<float>(L, 0xc)) > 1.0e-4f ||
                AbsF(f_f8 - F<float>(L, 0x10)) > 1.0e-4f || AbsF(f_f4 - F<float>(L, 0x14)) > 1.0e-4f ||
                F<u32>(L, 4) != u_f0 || F<u32>(L, 8) != u_ec || F<u32>(L, 0x18) != u_e8 ||
                static_cast<u32>(F<u8>(L, 0x1c)) != u_e4 || F<u32>(L, 0x20) != u_e0) {
                sub_1405c0d60(GB_GP(const char, 0x140c18a48), id);
                sub_1402c4260();
                name_guard.disarm();
                sub_140acf650(&name);
                failed = true;
                break;
            }
            if (name.n == 7 && std::memcmp(name.p, GB_GP(const char, 0x140c18a3e), 7) == 0) {  // "country"
                name_guard.disarm();
                sub_140acf650(&name);
                continue;
            }
            char* surf = sub_1402c4920(db, L);
            SheetOpts opts;
            SheetOptsInit(&opts);
            OnUnwind opts_guard{[&] { sub_14000dda0(&opts); }};
            SheetOptsFill(&opts, pred_mgr, pred_inv);
            char* res;
            if (F<i32>(L, 0) == -2) {
                char* app = sub_140008d50();
                res = sub_1405d5db0(app + 0x810, &name);
            } else {
                char* app = sub_140008d50();
                char* where = app + 0x810;
                RawString path;
                sub_1407926c0(&path, &name, &opts);
                OnUnwind path_guard{[&] { StrDispose(&path); }};
                res = sub_1405d58c0(where, &path, 0);
                path_guard.disarm();
                StrDispose(&path);
            }
            bool bad = false;
            if (surf == nullptr) {
                bad = true;
            } else if (F<i32>(surf, 0x18) == 2000000000 && F<u64>(surf, 0x50) == 0) {
                bad = true;
            } else if (surf != res) {
                bad = true;
            } else if (u_dc != 0) {
                float fv = static_cast<float>(static_cast<i64>(static_cast<u64>(u_dc)));
                if (!(fv == F<float>(surf, 0x7c)) || !(fv == F<float>(surf, 0x80))) bad = true;
            }
            if (bad) {
                sub_1405c0d60(GB_GP(const char, 0x140c18a78), id, name.p);
                sub_1402c4260();
                opts_guard.disarm();
                sub_14000dda0(&opts);
                name_guard.disarm();
                sub_140acf650(&name);
                failed = true;
                break;
            }
            u64 zero8 = 0;
            alignas(16) u64 zero16[2] = {0, 0};
            float sc[2] = {F<float>(L, 0x14), F<float>(L, 0x14)};
            sub_1405e01a0(surf, F<float>(L, 0xc), F<float>(L, 0x10), u_f0, u_ec, sc, F<u32>(L, 0x20),
                          F<u32>(L, 0x18), 0, &zero8, static_cast<u32>(F<u8>(L, 0x1c)), 0, 0, zero16);
            opts_guard.disarm();
            sub_14000dda0(&opts);
            name_guard.disarm();
            StrDispose(&name);
            ++draws;
        }
        layers_guard.disarm();
        FreeVec(layers);
        if (failed) {
            ok = 0;
            break;
        }
        ++lists;
    }
    db_guard.disarm();
    sub_140082e60(db + 8);
    bytes_guard.disarm();
    FreeVec(bytes);
    return ok;
}

}  // namespace

u32 VerifyGUIItemCatalogFixtures() {
    alignas(16) char fx[0x1f0];
    alignas(16) char cache[0x1f0];
    IfsConstruct(fx, GB_GP(const char, 0x140c18948), 8);  // "analysis/inventory-drawing/native-catalog-fixtures.txt"
    OnUnwind fx_guard{[&] { sub_140abe600(fx); }};
    IfsConstruct(cache, GB_GP(const char, 0x140c1897f), 12);  // "userdata/cache/items.dat", in|binary
    OnUnwind cache_guard{[&] { sub_140abe600(cache); }};
    u32 ok;
    if (((F<u32>(cache, 0x100) | F<u32>(fx, 0x100)) & 5) != 0) {
        sub_1405c0d60(GB_GP(const char, 0x140c18998));  // "Inventory drawing: missing catalog fixtures"
        ok = 0;
    } else {
        ok = VerifyBody(fx, cache);
    }
    cache_guard.disarm();
    IfsDestroy(cache);
    fx_guard.disarm();
    IfsDestroy(fx);
    return ok;
}

}  // namespace gt::ui

GB_HOOK(0x1402c2ec0, gt::ui::Manage_2ec0)
GB_HOOK(0x1402c2f40, gt::ui::Manage_2f40)
GB_HOOK(0x1402c2fc0, gt::ui::Manage_2fc0)
GB_HOOK(0x1402c3040, gt::ui::Manage_3040)
GB_HOOK(0x1402c3120, gt::ui::Manage_3120)
GB_HOOK(0x1402c3200, gt::ui::Manage_3200)
GB_HOOK(0x1402c32e0, gt::ui::Manage_32e0)
GB_HOOK(0x1402c33c0, gt::ui::Manage_33c0)
GB_HOOK(0x1402c34a0, gt::ui::Manage_34a0)
GB_HOOK(0x1402c3580, gt::ui::Manage_3580)
GB_HOOK(0x1402c3660, gt::ui::Manage_3660)
GB_HOOK(0x1402c3740, gt::ui::Invoke_3740)
GB_HOOK(0x1402c3790, gt::ui::Invoke_3790)
GB_HOOK(0x1402c37a0, gt::ui::Invoke_37a0)
GB_HOOK(0x1402c37b0, gt::ui::Invoke_37b0)
GB_HOOK(0x1402c37c0, gt::ui::Invoke_37c0)
GB_HOOK(0x1402c37d0, gt::ui::Invoke_37d0)
GB_HOOK(0x1402c37e0, gt::ui::Invoke_37e0)
GB_HOOK(0x1402c37f0, gt::ui::Invoke_37f0)
GB_HOOK(0x1402c3820, gt::ui::Invoke_3820)
GB_HOOK(0x1402c38a0, gt::ui::Invoke_38a0)
GB_HOOK(0x1402c3920, gt::ui::Invoke_3920)
GB_HOOK(0x1402c3a50, gt::ui::Dtor_3a50)
GB_HOOK(0x1402c3a70, gt::ui::DeletingDtor_3a70)
GB_HOOK(0x1402c3aa0, gt::ui::Dtor_3aa0)
GB_HOOK(0x1402c3ac0, gt::ui::DeletingDtor_3ac0)
GB_HOOK(0x1402c3af0, gt::ui::Invoke_3af0)
GB_HOOK(0x1402c3db0, gt::ui::Invoke_3db0)
GB_HOOK(0x1402c3ec0, gt::ui::Dtor_3ec0)
GB_HOOK(0x1402c3f30, gt::ui::UninitCopyStrings)
GB_HOOK(0x1402c4020, gt::ui::VectorU32Assign)
GB_HOOK(0x1402c4190, gt::ui::DestroyTileSheetCallbacks)
GB_HOOK(0x1402c4260, gt::ui::ResetTileSheets)
GB_HOOK(0x1402c43f0, gt::ui::EnsureTileSheets)
GB_HOOK(0x1402c4840, gt::ui::TileSheetSurface)
GB_HOOK(0x1402c4920, gt::ui::LayerSurface)
GB_HOOK(0x1402c5220, gt::ui::FlushTileSheets)
GB_HOOK(0x1402c5320, gt::ui::VerifyGUIItemCatalogFixtures)
