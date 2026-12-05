// Batch gt-0072 (work/batches.json index 71): gt-app functions at
// 0x1401308d0..0x140136e20 (weakly attributed to login / server_data / HTTP).
// Most of the converted functions build, assign and destroy aggregates of
// libstdc++ std::function<> objects (callback tables passed to the
// connection layer).  A std::function is 0x20 bytes in the GCC ABI:
//   +0x00 _Any_data (16 bytes functor storage)
//   +0x10 _M_manager  bool(*)(_Any_data& dst, const _Any_data& src, op)
//   +0x18 _M_invoker
// op 2 = __clone_functor, op 3 = __destroy_functor.  The managers of the
// lambdas are read from the original constant pool (0x140bdc140...), the
// invokers are the original lambda bodies (sub_1401xxxxx).
// Translated from out/cache/text.dis with ida-full as a hint.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);           // operator new(size_t)
void sub_140acf650(void* str);                     // std::string::_M_dispose
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
std::uint64_t gb_strlen(const char* s) __asm__("strlen");
void* gb_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");
int sub_1409d5840(char* buf, std::uint64_t n, const char* fmt, ...);  // snprintf
[[noreturn]] void sub_140b99cb0();  // std::__throw_bad_function_call

// original code
void sub_14012aaa0(void* cbs22);             // destroys a 22-std::function table (0x2c0 bytes)
void sub_14012ad30(void* obj, void* str);
void sub_1403f0820(void* obj);               // ctor of a 0x2c0-byte object
void sub_1403eb9e0(void* tree, void* node);  // _Rb_tree::_M_erase(subtree)
void sub_140622840(void* obj);
void sub_1405bdcf0(void* p, void* cbs22);
void sub_1407d2130(std::uint8_t a, std::uint32_t b, void* cbs10);
void sub_140541480(void* self);
void sub_1403020e0();
void sub_140132a00(void* cbs10);
void sub_140ad2440(void* dst_str, const void* src_str);  // std::string::_M_assign
void sub_140088ca0(void* sig_impl, void* variant);       // Variant onChanged signal emit
void sub_140622750(void* variant);                       // Variant::~Variant
void* sub_140008d50();                                    // GetApp()
void sub_1403fc170(void* p, std::uint32_t id, void* str, void* vlist, std::uint32_t flag, void* fn);
void sub_14010ba20();
void sub_1400014a0();
void sub_14015e660();
void sub_14015e6c0();

// lambda invokers (only their addresses are used)
void sub_14016b110();
void sub_14016b180();
void sub_140168f10();
void sub_14016b760();
void sub_14016a500();
void sub_140168fd0();
void sub_140169020();
void sub_1401712a0();
void sub_140169090();
void sub_14016c0d0();
void sub_14016aed0();
void sub_14016af60();
void sub_1401711c0();
void sub_14016b2c0();
void sub_140169c80();
void sub_14016b2e0();
void sub_14016b2f0();
void sub_140168a60();
void sub_14016b370();
void sub_140168b10();
void sub_14016c5c0();
void sub_14016b380();
}

namespace gt::login {

namespace {

#define F(T, base, off) GB_FIELD(T, base, off)

using Manager = bool (*)(void* dst, void* src, int op);

// Raw libstdc++ std::function<...> (0x20 bytes).
struct RawFunction {
    std::uint64_t d0;
    std::uint64_t d1;
    Manager mgr;
    void* inv;
};
static_assert(sizeof(RawFunction) == 0x20);

// std::__cxx11::string layout.
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

inline RawFunction* Fn(void* base, std::uint64_t off) {
    return reinterpret_cast<RawFunction*>(static_cast<char*>(base) + off);
}

inline Manager Mgr(std::uint64_t va) { return reinterpret_cast<Manager>(GB_G(void*, va)); }

inline void* Inv(void (*f)()) { return reinterpret_cast<void*>(f); }

// ~std::function
inline void DestroyFn(RawFunction* f) {
    if (f->mgr != nullptr) f->mgr(f, f, 3);
}

// Lambda capturing one pointer: {cap, 0, mgr, inv}.
inline void SetLambda(RawFunction* f, void* cap, std::uint64_t mgr_va, void (*inv)()) {
    f->d0 = reinterpret_cast<std::uint64_t>(cap);
    f->d1 = 0;
    f->mgr = Mgr(mgr_va);
    f->inv = Inv(inv);
}

// Captureless lambda: {0, 0, mgr, inv}.
inline void SetEmptyLambda(RawFunction* f, std::uint64_t mgr_va, void (*inv)()) {
    f->d0 = 0;
    f->d1 = 0;
    f->mgr = Mgr(mgr_va);
    f->inv = Inv(inv);
}

struct DisposeGuard {
    RawString* s;
    bool armed;
    ~DisposeGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct Cbs10Guard {
    void* p;
    bool armed;
    ~Cbs10Guard();
};

struct Cbs22Guard {
    void* p;
    bool armed;
    ~Cbs22Guard() {
        if (armed) sub_14012aaa0(p);
    }
};

struct TmpFnGuard {
    RawFunction* f;
    bool armed;
    ~TmpFnGuard() {
        if (armed && f->mgr != nullptr) f->mgr(f, f, 3);
    }
};

template <class Fn_>
struct Scope {
    Fn_ f;
    bool armed;
    ~Scope() {
        if (armed) f();
    }
};
template <class Fn_>
Scope<Fn_> MakeScope(Fn_ f) {
    return Scope<Fn_>{f, true};
}

// Proton Variant (0x48 bytes): type u32 +0, value +0x8..+0x1f,
// std::string +0x20, onChanged signal pointer +0x40.  VariantList = 8 Variants (0x240 bytes).
constexpr std::uint64_t kVariantSize = 0x48;
constexpr int kVariantListCount = 8;

inline void VariantInitEmpty(char* v) {
    RawString* s = reinterpret_cast<RawString*>(v + 0x20);
    s->ptr = s->buf;
    s->len = 0;
    s->buf[0] = 0;
    F(void*, v, 0x40) = nullptr;
    F(std::uint32_t, v, 0) = 0;
}

inline void VariantListDestroyOutOfLine(char* list) {
    char* v = list + kVariantSize * kVariantListCount;
    do {
        v -= kVariantSize;
        sub_140622750(v);
    } while (v != list);
}

struct DeleteGuard {
    void* p;
    std::uint64_t n;
    bool armed;
    ~DeleteGuard() {
        if (armed) sub_140af1ff0(p, n);
    }
};

}  // namespace

// ---------------------------------------------------------------------------
// 0x140132a00: destructor of the 10-std::function callback table built by
// 0x140132b30 (members destroyed in reverse order).
void Callbacks10_Destroy(void* self) {
    for (int i = 9; i >= 0; --i) DestroyFn(Fn(self, static_cast<std::uint64_t>(i) * 0x20));
}

Cbs10Guard::~Cbs10Guard() {
    if (armed) sub_140132a00(p);
}

// ---------------------------------------------------------------------------
// 0x140132b30: build the 10-std::function callback table, every lambda
// capturing `owner` (slots 4, 5 and 8 are captureless).
void* Callbacks10_Init(void* out, void* owner) {
    SetLambda(Fn(out, 0x00), owner, 0x140bdc140, sub_14016b110);
    SetLambda(Fn(out, 0x20), owner, 0x140bdc148, sub_14016b180);
    SetLambda(Fn(out, 0x40), owner, 0x140bdc150, sub_140168f10);
    SetLambda(Fn(out, 0x60), owner, 0x140bdc168, sub_140168fd0);
    SetEmptyLambda(Fn(out, 0x80), 0x140bdc178, sub_140169090);
    SetEmptyLambda(Fn(out, 0xa0), 0x140bdc158, sub_14016b760);
    SetLambda(Fn(out, 0xc0), owner, 0x140bdc160, sub_14016a500);
    SetLambda(Fn(out, 0xe0), owner, 0x140bdc170, sub_140169020);
    SetEmptyLambda(Fn(out, 0x100), 0x140bdc180, sub_1401712a0);
    SetLambda(Fn(out, 0x120), owner, 0x140bdc188, sub_14016c0d0);
    return out;
}

// ---------------------------------------------------------------------------
// 0x140132cf0: destructor of a 12-std::function table.
void Callbacks12_Destroy(void* self) {
    for (int i = 11; i >= 0; --i) DestroyFn(Fn(self, static_cast<std::uint64_t>(i) * 0x20));
}

// ---------------------------------------------------------------------------
// 0x140132e50: lazily create the holder at +0x3298 (unique_ptr to a
// 0x2c0-byte object constructed by 0x1403f0820).  The previous holder value
// (re-read after construction) is destroyed with an inlined destructor.
void** GetOrCreateHolder3298(char* self) {
    void** holder = F(void**, self, 0x3298);
    if (holder != nullptr) return holder;

    holder = static_cast<void**>(sub_140af2030(8));
    DeleteGuard hg{holder, 8, true};
    char* obj = static_cast<char*>(sub_140af2030(0x2c0));
    DeleteGuard og{obj, 0x2c0, true};
    sub_1403f0820(obj);
    og.armed = false;
    hg.armed = false;

    void** old = F(void**, self, 0x3298);
    *holder = obj;
    F(void**, self, 0x3298) = holder;
    if (old == nullptr) return holder;

    char* in = static_cast<char*>(*old);
    if (in != nullptr) {
        F(char*, in, 0x250) = GB_G(char*, 0x140d081d0) + 0x10;
        char* node = F(char*, in, 0x2a0);
        while (node != nullptr) {
            char* cur = node;
            sub_1403eb9e0(in + 0x290, F(void*, node, 0x18));
            char* vb = F(char*, cur, 0x40);
            node = F(char*, node, 0x10);
            if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(F(char*, cur, 0x50) - vb));
            char* sp = F(char*, cur, 0x20);
            if (sp != cur + 0x30) sub_140af1ff0(sp, F(std::uint64_t, cur, 0x30) + 1);
            sub_140af1ff0(cur, 0x58);
        }
        char* e = F(char*, in, 0x280);
        char* b = F(char*, in, 0x278);
        if (e != b) {
            do {
                RawString* s = reinterpret_cast<RawString*>(b);
                if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
                b += 0x20;
            } while (e != b);
            b = F(char*, in, 0x278);
        }
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(F(char*, in, 0x288) - b));
        DestroyFn(Fn(in, 0x258));
        for (std::uint64_t off = 0x230; off >= 0x110; off -= 0x20) DestroyFn(Fn(in, off));
        sub_140622840(in);
        sub_140af1ff0(in, 0x2c0);
    }
    sub_140af1ff0(old, 8);
    return F(void**, self, 0x3298);
}

// ---------------------------------------------------------------------------
// 0x140133150: printf-style helper: format into a 4 KiB buffer, build a
// std::string and pass it to 0x14012ad30(*self, str).
void FormatAndSend(void** self, const char* fmt, std::uint32_t arg) {
    char buf[0x1000];
    sub_1409d5840(buf, 0x1000, fmt, arg);
    void* target = *self;
    RawString s;
    s.ptr = s.buf;
    std::uint64_t n = gb_strlen(buf);
    std::uint64_t cap = n;
    char* p;
    if (n > 0xf) {
        p = sub_140ad2550(&s, &cap, 0);
        s.ptr = p;
        s.cap = cap;
        gb_memcpy(p, buf, n);
        n = cap;
        p = s.ptr;
    } else if (n == 1) {
        s.buf[0] = buf[0];
        p = s.buf;
    } else if (n == 0) {
        p = s.buf;
    } else {
        gb_memcpy(s.buf, buf, n);
        n = cap;
        p = s.ptr;
    }
    p[n] = 0;
    s.len = n;
    DisposeGuard g{&s, true};
    sub_14012ad30(target, &s);
    g.armed = false;
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);
}

// ---------------------------------------------------------------------------
// 0x140133260: build the 22-std::function callback table (0x2c0 bytes) for
// `owner`; four members are copied from a temporary 10-entry table.
void* Callbacks22_Init(char* out, void* owner) {
    for (std::uint64_t off = 0xc0; off < 0x220; off += 8) F(std::uint64_t, out, off) = 0;
    for (std::uint64_t off = 0x220; off < 0x2c0; off += 8) F(std::uint64_t, out, off) = 0;
    SetLambda(Fn(out, 0x00), owner, 0x140bdc190, sub_14016aed0);
    SetLambda(Fn(out, 0x20), owner, 0x140bdc198, sub_14016af60);
    SetEmptyLambda(Fn(out, 0x40), 0x140bdc1a0, sub_1401711c0);
    SetEmptyLambda(Fn(out, 0x60), 0x140bdc1a8, sub_14016b2c0);
    SetEmptyLambda(Fn(out, 0x80), 0x140bdc1b0, sub_140169c80);
    SetLambda(Fn(out, 0xa0), owner, 0x140bdc1b8, sub_14016b2e0);

    Cbs22Guard og{out, true};
    alignas(16) char cb[0x140];
    Callbacks10_Init(cb, owner);
    Cbs10Guard cg{cb, true};
    RawFunction tmp;
    TmpFnGuard tg{&tmp, true};

    // out[slot] = cb[src]  (copy-construct a temporary, swap, destroy old)
    auto copy_assign = [&](std::uint64_t dst_off, std::uint64_t src_off) {
        RawFunction* src = Fn(cb, src_off);
        RawFunction* dst = Fn(out, dst_off);
        tmp.d0 = 0;
        tmp.d1 = 0;
        tmp.mgr = nullptr;
        tmp.inv = nullptr;
        Manager m = src->mgr;
        void* inv = nullptr;
        if (m != nullptr) {
            m(&tmp, src, 2);
            m = src->mgr;
            inv = src->inv;
        }
        RawFunction old = *dst;
        dst->d0 = tmp.d0;
        dst->d1 = tmp.d1;
        dst->mgr = m;
        dst->inv = inv;
        tmp = old;
        if (old.mgr != nullptr) old.mgr(&tmp, &tmp, 3);
    };
    copy_assign(0x140, 0x80);
    copy_assign(0x160, 0x60);
    copy_assign(0x1e0, 0x100);
    copy_assign(0x200, 0x120);

    // out[slot] = [owner]{...}
    auto lambda_assign = [&](std::uint64_t dst_off, std::uint64_t mgr_va, void (*inv)()) {
        RawFunction* dst = Fn(out, dst_off);
        tmp = *dst;
        SetLambda(dst, owner, mgr_va, inv);
        if (tmp.mgr != nullptr) tmp.mgr(&tmp, &tmp, 3);
    };
    lambda_assign(0x240, 0x140bdc1c0, sub_14016b2f0);
    lambda_assign(0x260, 0x140bdc1c8, sub_140168a60);
    lambda_assign(0x280, 0x140bdc1d0, sub_14016b370);
    lambda_assign(0x180, 0x140bdc1d8, sub_140168b10);
    lambda_assign(0x1a0, 0x140bdc1e0, sub_14016c5c0);

    // out[0x1c0] = captureless lambda; the old manager is skipped when it is
    // the trivial manager 0x1403020e0.
    {
        RawFunction* dst = Fn(out, 0x1c0);
        tmp = *dst;
        SetEmptyLambda(dst, 0x140bdc1e8, sub_14016b380);
        Manager m = tmp.mgr;
        if (m != nullptr && m != reinterpret_cast<Manager>(&sub_1403020e0)) m(&tmp, &tmp, 3);
    }
    tg.armed = false;
    og.armed = false;
    return out;  // ~cg destroys the temporary table
}

// ---------------------------------------------------------------------------
// 0x140134770: install a fresh 22-callback table into self+0xf40.
void InstallCallbacks22(char* self) {
    alignas(16) char cbs[0x2c0];
    Callbacks22_Init(cbs, self);
    Cbs22Guard g{cbs, true};
    sub_1405bdcf0(self + 0xf40, cbs);
    g.armed = false;
    for (int i = 21; i >= 0; --i) DestroyFn(Fn(cbs, static_cast<std::uint64_t>(i) * 0x20));
}

// ---------------------------------------------------------------------------
// 0x140134a70: call 0x1407d2130(a, b, callbacks) with a fresh 10-callback table.
void CallWithCallbacks10(void* self, std::uint8_t a, std::uint32_t b) {
    alignas(16) char cb[0x140];
    Callbacks10_Init(cb, self);
    Cbs10Guard g{cb, true};
    sub_1407d2130(a, b, cb);
    g.armed = false;
    for (int i = 9; i >= 0; --i) DestroyFn(Fn(cb, static_cast<std::uint64_t>(i) * 0x20));
}

// ---------------------------------------------------------------------------
// 0x140134fd0: query callback 0 with 0x90; unless the result is 0, 3 or 5,
// drive a fixed sequence through callbacks 2, 5 and 1 and call
// 0x1407d2130(0, 2000, callbacks).
void ProbeWithCallbacks10(char* self) {
    sub_140541480(self);
    alignas(16) char cb[0x140];
    Callbacks10_Init(cb, self);
    Cbs10Guard g{cb, true};

    union {
        std::uint64_t q;
        std::int32_t d;
    } v28;
    std::int32_t v24;
    std::int32_t v20;

    v28.d = 0x90;
    RawFunction* f0 = Fn(cb, 0x00);
    if (f0->mgr == nullptr) sub_140b99cb0();
    std::uint32_t r = reinterpret_cast<std::uint32_t (*)(void*, void*)>(f0->inv)(f0, &v28);
    if (!(r <= 5 && ((0x29ull >> r) & 1) != 0)) {
        RawFunction* f2 = Fn(cb, 0x40);
        if (f2->mgr == nullptr) sub_140b99cb0();
        v28.q = reinterpret_cast<std::uint64_t (*)(void*)>(f2->inv)(f2);
        v24 = 0;
        RawFunction* f5 = Fn(cb, 0xa0);
        if (f5->mgr == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, void*, void*)>(f5->inv)(f5, &v28, &v24);

        RawFunction* f1 = Fn(cb, 0x20);
        void (*call1)(void*, void*, void*, void*);
        v20 = 0x90;
        v24 = 4;
        v28.d = 3;
        if (f1->mgr == nullptr) sub_140b99cb0();
        call1 = reinterpret_cast<void (*)(void*, void*, void*, void*)>(f1->inv);
        call1(f1, &v20, &v24, &v28);
        v20 = 0x84;
        v24 = 4;
        v28.d = 0;
        if (f1->mgr == nullptr) sub_140b99cb0();
        call1 = reinterpret_cast<void (*)(void*, void*, void*, void*)>(f1->inv);
        call1(f1, &v20, &v24, &v28);
        v20 = 0xb0;
        v24 = 4;
        v28.d = 0;
        if (f1->mgr == nullptr) sub_140b99cb0();
        call1 = reinterpret_cast<void (*)(void*, void*, void*, void*)>(f1->inv);
        call1(f1, &v20, &v24, &v28);
        v20 = 0xa1;
        v24 = 1;
        v28.d = 0;
        if (f1->mgr == nullptr) sub_140b99cb0();
        call1 = reinterpret_cast<void (*)(void*, void*, void*, void*)>(f1->inv);
        call1(f1, &v20, &v24, &v28);
        sub_1407d2130(0, 2000, cb);
    }
    g.armed = false;
    for (int i = 9; i >= 0; --i) DestroyFn(Fn(cb, static_cast<std::uint64_t>(i) * 0x20));
}

// ---------------------------------------------------------------------------
// 0x1401352f0: build VariantList(Variant(str)) and pass it with a fixed
// 16-character string (constant 0x140bdc240) and a callback to
// 0x1403fc170(self+0x9a8, id, ...).
void SendStringRequest(char* self, const void* str, std::uint32_t id) {
    alignas(16) char v[kVariantSize];
    RawString* vs = reinterpret_cast<RawString*>(v + 0x20);
    vs->ptr = vs->buf;
    vs->buf[0] = 0;
    vs->len = 0;
    F(void*, v, 0x40) = nullptr;
    F(std::uint32_t, v, 0) = 2;
    {
        auto g = MakeScope([&] { sub_140acf650(vs); });
        sub_140ad2440(vs, str);
        if (F(char*, v, 0x40) != nullptr) sub_140088ca0(F(void*, F(char*, v, 0x40), 8), v);
        g.armed = false;
    }

    alignas(16) char list[kVariantSize * kVariantListCount];
    for (int i = 0; i < kVariantListCount; ++i) VariantInitEmpty(list + kVariantSize * i);
    // Variant::operator=: type and the 24 value bytes (+0x8 and +0x10 are not
    // initialised by the string constructor; copied as-is like the original).
    F(std::uint32_t, list, 0) = F(std::uint32_t, v, 0);
    F(std::uint64_t, list, 0x8) = F(std::uint64_t, v, 0x8);
    F(std::uint64_t, list, 0x10) = F(std::uint64_t, v, 0x10);
    F(std::uint64_t, list, 0x18) = F(std::uint64_t, v, 0x18);
    {
        auto g = MakeScope([&] {
            VariantListDestroyOutOfLine(list);
            sub_140622750(v);
        });
        sub_140ad2440(list + 0x20, vs);
        if (F(char*, list, 0x40) != nullptr) sub_140088ca0(F(void*, F(char*, list, 0x40), 8), list);
        g.armed = false;
    }
    sub_140622750(v);

    RawFunction fn;
    fn.d0 = 0;
    fn.d1 = 0;
    fn.mgr = Mgr(0x140bdc250);
    fn.inv = Inv(sub_14015e660);
    auto gl = MakeScope([&] {
        DestroyFn(&fn);
        VariantListDestroyOutOfLine(list);
    });
    char* app = static_cast<char*>(sub_140008d50());
    std::uint32_t flag = static_cast<std::uint8_t>(F(std::uint8_t, app, 0x1e4) ^ 1);
    RawString* s = reinterpret_cast<RawString*>(v);  // the storage of v is reused
    s->ptr = s->buf;
    std::uint64_t cap = 0x10;
    char* p = sub_140ad2550(s, &cap, 0);
    s->ptr = p;
    std::uint64_t n = cap;
    s->cap = n;
    F(std::uint64_t, p, 0) = GB_G(std::uint64_t, 0x140bdc240);
    F(std::uint64_t, p, 8) = GB_G(std::uint64_t, 0x140bdc248);
    s->ptr[n] = 0;
    s->len = n;
    {
        auto gs = MakeScope([&] { sub_140acf650(s); });
        sub_1403fc170(F(void*, self, 0x9a8), id, s, list, flag, &fn);
        gs.armed = false;
    }
    gl.armed = false;
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
    DestroyFn(&fn);
    VariantListDestroyOutOfLine(list);
}

// ---------------------------------------------------------------------------
// 0x140135750: VariantList of string Variants from `args` (vector<string>;
// no bound check against the 8 slots, as in the original) passed with `str`
// and a callback to 0x1403fc170((*self)+0x9a8, id, ...).  The Variant
// destructors are inlined (onChanged signal delete + string dispose).
void SendStringListRequest(char** self, std::uint32_t id, void* str, char** args) {
    alignas(16) char list[kVariantSize * kVariantListCount];
    for (int i = 0; i < kVariantListCount; ++i) VariantInitEmpty(list + kVariantSize * i);
    {
        auto g = MakeScope([&] { VariantListDestroyOutOfLine(list); });
        char* b = args[0];
        if (b != args[1]) {
            std::uint64_t i = 0;
            do {
                char* v = list + kVariantSize * static_cast<std::int64_t>(static_cast<std::int32_t>(i));
                F(std::uint32_t, v, 0) = 2;
                sub_140ad2440(v + 0x20, b + i * 0x20);
                if (F(char*, v, 0x40) != nullptr) sub_140088ca0(F(void*, F(char*, v, 0x40), 8), v);
                b = args[0];
                ++i;
            } while (i < static_cast<std::uint64_t>((args[1] - args[0]) >> 5));
        }
        g.armed = false;
    }

    RawFunction fn;
    fn.d0 = 0;
    fn.d1 = 0;
    fn.mgr = Mgr(0x140bdc258);
    fn.inv = Inv(sub_14015e6c0);
    {
        auto g = MakeScope([&] {
            DestroyFn(&fn);
            VariantListDestroyOutOfLine(list);
        });
        char* app = static_cast<char*>(sub_140008d50());
        sub_1403fc170(F(void*, *self, 0x9a8), id, str, list,
                      static_cast<std::uint8_t>(F(std::uint8_t, app, 0x1e4) ^ 1), &fn);
        g.armed = false;
    }
    DestroyFn(&fn);

    char* vt = GB_G(char*, 0x140d08a90) + 0x10;
    char* v = list + kVariantSize * kVariantListCount;
    do {
        char* sig = F(char*, v, -8);
        v -= kVariantSize;
        if (sig != nullptr) {
            using VFn = void (*)(void*);
            VFn d = GB_VCALL(void(void*), sig, 0x8);
            if (d == reinterpret_cast<VFn>(&sub_14010ba20)) {
                char* cnt = F(char*, sig, 0x10);
                F(char*, sig, 0) = vt;
                if (cnt != nullptr) {
                    if (__atomic_sub_fetch(&F(std::int32_t, cnt, 8), 1, __ATOMIC_SEQ_CST) == 0) {
                        GB_VCALL(void(void*), cnt, 0x10)(cnt);
                        if (__atomic_sub_fetch(&F(std::int32_t, cnt, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
                            VFn dd = GB_VCALL(void(void*), cnt, 0x18);
                            if (dd == reinterpret_cast<VFn>(&sub_1400014a0)) {
                                GB_VCALL(void(void*), cnt, 0x8)(cnt);
                            } else {
                                dd(cnt);
                            }
                        }
                    }
                }
                sub_140af1ff0(sig, 0x18);
            } else {
                d(sig);
            }
        }
        RawString* s = reinterpret_cast<RawString*>(v + 0x20);
        if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
    } while (v != list);
}

}  // namespace gt::login

GB_HOOK(0x140132a00, gt::login::Callbacks10_Destroy)
GB_HOOK(0x140132b30, gt::login::Callbacks10_Init)
GB_HOOK(0x140132cf0, gt::login::Callbacks12_Destroy)
GB_HOOK(0x140132e50, gt::login::GetOrCreateHolder3298)
GB_HOOK(0x140133150, gt::login::FormatAndSend)
GB_HOOK(0x140133260, gt::login::Callbacks22_Init)
GB_HOOK(0x140134770, gt::login::InstallCallbacks22)
GB_HOOK(0x140134a70, gt::login::CallWithCallbacks10)
GB_HOOK(0x140134fd0, gt::login::ProbeWithCallbacks10)
GB_HOOK(0x1401352f0, gt::login::SendStringRequest)
GB_HOOK(0x140135750, gt::login::SendStringListRequest)
