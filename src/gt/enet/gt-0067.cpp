// Batch gt-0067 (work/batches.json index 66): gt-app functions at
// 0x14011bc20..0x14011cae5 of the server/login ("tankid") dialog object.
// Translated from rebuild-asm/text/chunks/140110cd0.asm (lines 9294-10200);
// Hex-Rays was a hint only (it lost the self argument of 0x14011b8d0, the
// boost refcount devirtualisation and the string move-assignment).
//
//   0x14011bc20  dialog destructor body (strings +0xb0/+0xd0, owned 0xf8-byte
//                object at +0x38, boost shared_count/weak_count releases)
//   0x14011bda0  enable/disable the six named controls from two const char*
//                tables (0x140bd8e80[4], 0x140bd8e30[2]) by the checkbox state
//   0x14011c010  "checked" variant update + 0x1405ea280 + 0x14011bda0
//   0x14011c0f0  commit dialog fields into the variant map at +0x28
//                ("cloud_server_name", "name", "tankid_checkbox", "tankid_name")
//   0x14011c7d0  build the result struct (returned via hidden pointer)
//
// Dialog fields (opaque, by offset):
//   +0x08 boost shared_count   +0x10 vtable ptr   +0x20 boost shared_count
//   +0x28 variant map          +0x38 owned object (0xf8, dtor 0x1405f0550)
//   +0x40/+0x50/+0x58/+0x60 edit controls (text via 0x1401164d0)
//   +0x68 checkbox control     +0xa4 u8
//   +0xb0 std::string          +0xd0 std::string
//   +0xf8 object (0x140006e40) +0x100 boost weak_count
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                                // operator delete(void*, size_t)
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);     // string::_M_create
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                   std::uint64_t len2);                                         // string::_M_mutate
void sub_140ad2440(void* dst, const void* src);                                 // string::_M_assign
void sub_140075c40(void* str, const char* s, void* alloc);                     // string(const char*, alloc)
[[noreturn]] void sub_140b99940(const char* what);                              // std::__throw_logic_error
void sub_1400014a0();                                                           // sp_counted_base::destroy (default)

// original code
void sub_14011b8d0(void* self);
void sub_140006e40(void* p);
void sub_1405f0550(void* obj);
std::uint8_t sub_1405f62e0(void* ctl);
void* sub_1405e9310(void* obj, void* name);
void sub_1405f5820(void* ctl, std::uint32_t enabled);
void* sub_1405cfad0(void* map, void* key);
void sub_140088ca0(void* sig, void* variant);
void sub_1405ea280(void* ctl, std::uint32_t v, std::uint32_t z);
void sub_1401164d0(void* out_str, void* ctl);
void sub_140115570(void* out_str, void* in_str);
void sub_140627e00(void* variant, void* str);
void sub_140117010(void* map, void* str);
void sub_14011bda0(void* self);
void sub_14011c0f0(void* self);
void sub_140005120(void* result);
}

std::uint64_t gb_strlen_0067(const char* s) __asm__("strlen");
void* gb_memcpy_0067(void* d, const void* s, std::uint64_t n) __asm__("memcpy");

namespace gt::enet {

namespace {
template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// libstdc++ std::__cxx11::string layout.
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(RawString) == 0x20);

inline void Dispose(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

struct StrGuard {
    RawString* s;
    ~StrGuard() { Dispose(s); }
};

inline void SetLiteral(RawString* s, const char* lit, std::uint64_t n) {
    s->ptr = s->buf;
    for (std::uint64_t i = 0; i < n; ++i) s->buf[i] = lit[i];
    s->buf[n] = 0;
    s->len = n;
}

// Inlined std::string(const char*) of 0x14011bda0.
inline void ConstructFromCStr(RawString* s, const char* p) {
    s->ptr = s->buf;
    if (p == nullptr) sub_140b99940(GB_GP(const char, 0x140bd8b88));  // "basic_string: construction from null is not valid"
    std::uint64_t n = gb_strlen_0067(p);
    std::uint64_t cap = n;
    char* d;
    if (n > 0xf) {
        d = static_cast<char*>(sub_140ad2550(s, &cap, 0));
        s->ptr = d;
        s->cap = cap;
        gb_memcpy_0067(d, p, n);
        n = cap;
        d = s->ptr;
    } else if (n == 1) {
        s->buf[0] = *p;
        d = s->buf;
    } else if (n == 0) {
        d = s->buf;
    } else {
        gb_memcpy_0067(s->buf, p, n);
        n = cap;
        d = s->ptr;
    }
    d[n] = 0;
    s->len = n;
}

// boost::detail::sp_counted_base::weak_release with destroy() devirtualised.
inline void WeakRelease(void* c) {
    if (__atomic_sub_fetch(&F<std::int32_t>(c, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
        auto destroy = GB_VCALL(void(void*), c, 0x18);
        if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0))
            GB_VCALL(void(void*), c, 0x8)(c);
        else
            destroy(c);
    }
}

// boost::detail::sp_counted_base::release.
inline void Release(void* c) {
    if (__atomic_sub_fetch(&F<std::int32_t>(c, 0x8), 1, __ATOMIC_SEQ_CST) == 0) {
        GB_VCALL(void(void*), c, 0x10)(c);
        WeakRelease(c);
    }
}

inline bool IsLowerOrDigit(std::uint8_t c) {
    return static_cast<std::uint8_t>(c - 0x61) <= 0x19 || static_cast<std::uint8_t>(c - 0x30) <= 9;
}

inline bool IsAlnum(std::uint8_t c) {
    return static_cast<std::uint8_t>((c & 0xdf) - 0x41) <= 0x19 || static_cast<std::uint8_t>(c - 0x30) <= 9;
}

// Variant map entry: set to type 5 (u32/bool) with value v and fire its signal.
inline void SetVariantU32(void* var, std::uint32_t v) {
    F<std::int32_t>(var, 0) = 5;
    F<std::uint32_t>(var, 0x10) = v;
    void* sig = F<void*>(var, 0x40);
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
}
}  // namespace

void Dialog_Destroy(void* self) {
    sub_14011b8d0(self);
    sub_140006e40(&F<std::uint8_t>(self, 0xf8));
    void* wc = F<void*>(self, 0x100);
    if (wc != nullptr) WeakRelease(wc);
    Dispose(&F<RawString>(self, 0xd0));
    Dispose(&F<RawString>(self, 0xb0));
    void* owned = F<void*>(self, 0x38);
    if (owned != nullptr) {
        sub_1405f0550(owned);
        sub_140af1ff0(owned, 0xf8);
    }
    void* c20 = F<void*>(self, 0x20);
    F<std::uintptr_t>(self, 0x10) = GB_G(std::uintptr_t, 0x140d08c20) + 0x10;
    if (c20 != nullptr) Release(c20);
    void* c08 = F<void*>(self, 0x8);
    if (c08 != nullptr) Release(c08);
}

void Dialog_UpdateControlStates(void* self) {
    std::uint8_t checked = sub_1405f62e0(F<void*>(self, 0x68));
    sub_14011b8d0(self);
    std::uint32_t inv = static_cast<std::uint8_t>(checked ^ 1);
    const char* const* tab1 = GB_GP(const char* const, 0x140bd8e80);
    for (int i = 0; i < 4; ++i) {
        const char* p = tab1[i];
        void* owner = F<void*>(self, 0x38);
        RawString s;
        s.ptr = s.buf;
        StrGuard g{&s};
        ConstructFromCStr(&s, p);
        void* ctl = sub_1405e9310(owner, &s);
        sub_1405f5820(ctl, inv);
    }
    const char* const* tab2 = GB_GP(const char* const, 0x140bd8e30);
    std::uint32_t val = checked;
    for (int i = 0; i < 2; ++i) {
        const char* p = tab2[i];
        void* owner = F<void*>(self, 0x38);
        RawString s;
        s.ptr = s.buf;
        StrGuard g{&s};
        ConstructFromCStr(&s, p);
        void* ctl = sub_1405e9310(owner, &s);
        sub_1405f5820(ctl, val);
    }
}

void Dialog_SetChecked(void* self, std::uint8_t checked) {
    if (F<void*>(self, 0x38) == nullptr) return;
    if (F<std::uint8_t>(self, 0xa4) != 0) return;
    void* ctl = F<void*>(self, 0x68);
    std::uint32_t v = checked;
    {
        RawString key;
        SetLiteral(&key, "checked", 7);
        StrGuard g{&key};
        void* var = sub_1405cfad0(&F<std::uint8_t>(ctl, 0x78), &key);
        SetVariantU32(var, v);
    }
    sub_1405ea280(F<void*>(self, 0x68), v, 0);
    sub_14011bda0(self);
}

void Dialog_Commit(void* self) {
    if (F<void*>(self, 0x38) == nullptr) return;
    sub_14011b8d0(self);

    RawString server;
    {
        RawString tmp;
        sub_1401164d0(&tmp, F<void*>(self, 0x40));
        StrGuard g{&tmp};
        sub_140115570(&server, &tmp);
    }
    StrGuard g_server{&server};

    if (server.len - 3 <= 0xd) {
        const char* p = server.ptr;
        const char* end = server.ptr + server.len;
        while (p != end && IsLowerOrDigit(static_cast<std::uint8_t>(*p))) ++p;
        if (p == end) {
            sub_140ad2440(&F<std::uint8_t>(self, 0xd0), &server);
            void* map = F<void*>(self, 0x28);
            RawString key;
            std::uint8_t alloc_dummy[8];
            sub_140075c40(&key, GB_GP(const char, 0x140bd8bba), alloc_dummy);  // "cloud_server_name"
            StrGuard g{&key};
            void* var = sub_1405cfad0(map, &key);
            sub_140627e00(var, &server);
        }
    }

    {
        RawString key;
        SetLiteral(&key, "name", 4);
        StrGuard g_key{&key};
        void* var = sub_1405cfad0(F<void*>(self, 0x28), &key);
        RawString text;
        sub_1401164d0(&text, F<void*>(self, 0x50));
        StrGuard g_text{&text};
        RawString out;
        out.ptr = out.buf;
        out.len = 0;
        out.buf[0] = 0;
        StrGuard g_out{&out};
        const char* end = text.ptr + text.len;
        for (const char* q = text.ptr; q != end; ++q) {
            char c = *q;
            if (!IsAlnum(static_cast<std::uint8_t>(c))) continue;
            std::uint64_t n = out.len;
            std::uint64_t cap = (out.ptr == out.buf) ? 0xf : out.cap;
            if (cap < n + 1) sub_140ad25d0(&out, n, 0, nullptr, 1);
            out.ptr[n] = c;
            out.ptr[n + 1] = 0;
            out.len = n + 1;
        }
        sub_140627e00(var, &out);
    }

    {
        RawString key;
        SetLiteral(&key, "tankid_checkbox", 15);
        StrGuard g{&key};
        void* var = sub_1405cfad0(F<void*>(self, 0x28), &key);
        std::uint8_t b = sub_1405f62e0(F<void*>(self, 0x68));
        SetVariantU32(var, b);
    }

    {
        RawString key;
        SetLiteral(&key, "tankid_name", 11);
        StrGuard g_key{&key};
        void* var = sub_1405cfad0(F<void*>(self, 0x28), &key);
        RawString text;
        sub_1401164d0(&text, F<void*>(self, 0x58));
        StrGuard g_text{&text};
        sub_140627e00(var, &text);
    }

    {
        RawString src;
        sub_1401164d0(&src, F<void*>(self, 0x60));
        StrGuard g{&src};
        // Inlined std::string::operator=(string&&) into self+0xb0.
        RawString* dst = &F<RawString>(self, 0xb0);
        char* old = dst->ptr;
        if (src.ptr != src.buf) {
            if (old == dst->buf) {
                dst->ptr = src.ptr;
                dst->len = src.len;
                dst->cap = src.cap;
                src.ptr = src.buf;
                src.buf[0] = 0;
            } else {
                std::uint64_t old_cap = dst->cap;
                dst->ptr = src.ptr;
                dst->len = src.len;
                dst->cap = src.cap;
                if (old == nullptr) {
                    src.ptr = src.buf;
                    src.buf[0] = 0;
                } else {
                    src.ptr = old;
                    src.cap = old_cap;
                    old[0] = 0;
                }
            }
        } else {
            std::uint64_t n = src.len;
            if (n != 0) {
                if (n == 1)
                    old[0] = src.buf[0];
                else
                    gb_memcpy_0067(old, src.buf, n);
                n = src.len;
            }
            dst->ptr[n] = 0;
            dst->len = n;
            src.ptr[0] = 0;
        }
    }
    sub_140117010(F<void*>(self, 0x28), &F<std::uint8_t>(self, 0xb0));
}

void* Dialog_GetResult(void* result, void* self) {
    sub_14011c0f0(self);
    std::uint8_t* r = static_cast<std::uint8_t*>(result);
    F<std::uint16_t>(r, 0) = 0;
    static constexpr std::uint32_t kStr[9] = {0x8, 0x28, 0x48, 0x68, 0x88, 0xa8, 0xc8, 0xe8, 0x108};
    for (std::uint32_t off : kStr) {
        RawString* s = &F<RawString>(r, off);
        s->ptr = s->buf;
        s->len = 0;
        s->buf[0] = 0;
    }
    {
        RawString* s = &F<RawString>(r, 0xa8);
        s->buf[0] = '0';
        s->buf[1] = '0';
        s->buf[2] = 0;
        s->len = 2;
    }
    F<std::uint64_t>(r, 0x128) = 0;
    const std::uint64_t* k = GB_GP(const std::uint64_t, 0x140bd92c0);
    F<std::uint64_t>(r, 0x130) = k[0];
    F<std::uint64_t>(r, 0x138) = k[1];
    {
        RawString* s = &F<RawString>(r, 0x140);
        s->ptr = s->buf;
        s->buf[0] = '0';
        s->buf[1] = 0;
        s->len = 1;
    }
    F<std::uint32_t>(r, 0x160) = 0;
    {
        RawString* s = &F<RawString>(r, 0x168);
        s->ptr = s->buf;
        s->buf[0] = 0;
        s->len = 0;
    }

    struct ResultGuard {
        void* r;
        bool armed;
        ~ResultGuard() {
            if (armed) sub_140005120(r);
        }
    } g_result{result, true};

    {
        RawString key;
        SetLiteral(&key, "tankid_checkbox", 15);
        StrGuard g{&key};
        void* var = sub_1405cfad0(F<void*>(self, 0x28), &key);
        bool v;
        if (F<std::int32_t>(var, 0) != 0) {
            v = F<std::int32_t>(var, 0x10) != 0;
        } else {
            void* sig = F<void*>(var, 0x40);
            F<std::int32_t>(var, 0) = 5;
            F<std::int32_t>(var, 0x10) = 0;
            if (sig == nullptr) {
                v = false;
            } else {
                sub_140088ca0(F<void*>(sig, 8), var);
                v = F<std::int32_t>(var, 0x10) != 0;
            }
        }
        r[0] = v ? 1 : 0;
    }
    {
        RawString key;
        SetLiteral(&key, "name", 4);
        StrGuard g{&key};
        void* var = sub_1405cfad0(F<void*>(self, 0x28), &key);
        sub_140ad2440(r + 0x8, static_cast<std::uint8_t*>(var) + 0x20);
    }
    {
        RawString key;
        SetLiteral(&key, "tankid_name", 11);
        StrGuard g{&key};
        void* var = sub_1405cfad0(F<void*>(self, 0x28), &key);
        sub_140ad2440(r + 0x28, static_cast<std::uint8_t*>(var) + 0x20);
    }
    sub_140ad2440(r + 0x48, &F<std::uint8_t>(self, 0xb0));
    g_result.armed = false;
    return result;
}

}  // namespace gt::enet

GB_HOOK(0x14011bc20, gt::enet::Dialog_Destroy)
GB_HOOK(0x14011bda0, gt::enet::Dialog_UpdateControlStates)
GB_HOOK(0x14011c010, gt::enet::Dialog_SetChecked)
GB_HOOK(0x14011c0f0, gt::enet::Dialog_Commit)
GB_HOOK(0x14011c7d0, gt::enet::Dialog_GetResult)
