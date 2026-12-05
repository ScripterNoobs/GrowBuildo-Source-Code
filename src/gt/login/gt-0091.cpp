// Batch gt-0091 (work/batches.json index 90): gt-app functions at
// 0x1401752f0..0x140175ec5 (weakly attributed to login / server_data / HTTP).
// All of them are std::function<> invokers of lambdas (first argument is the
// _Any_data holding the captured pointer(s)).  Translated from the
// disassembly (rebuild-asm/text/chunks/140169ef0.asm) with ida-full as a hint.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                             // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);   // string::_M_create
void sub_140acf650(void* str);                                               // string::_M_dispose
void sub_140ad2260(void* str, std::uint64_t n);                              // string::reserve
void sub_140ad2390(void* str, const char* s, std::uint64_t n);               // string::_M_append
std::uint64_t sub_140a3aed0(const void* str, char c, std::uint64_t pos);     // string::rfind(char, size_t)
[[noreturn]] void sub_140b99a30(const char* what);                           // std::__throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                       // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99eb0(int e);                                      // std::__throw_system_error
void* sub_140af2120(std::uint64_t size);                                     // __cxa_allocate_exception
void sub_140af2410(void* exc);                                               // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140ac6080(void* exc, const char* what);                             // std::invalid_argument::invalid_argument(const char*)
void sub_140ac61e0(void* exc);                                               // std::invalid_argument::~invalid_argument
void sub_140ace5a0(void* thr);                                               // std::thread::join
int gb_pthread_mutex_lock(void* m) __asm__("pthread_mutex_lock");
int gb_pthread_mutex_unlock(void* m) __asm__("pthread_mutex_unlock");
void* gb_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");
int gb_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");

// original code
std::uint64_t sub_1405c20c0(void* a, void* b, void* c);
std::uint64_t sub_140146930(void* a, void* b, void* c, void* d);
std::uint64_t sub_140535310(void* a, void* b, void* c, void* d);
void* sub_140120240(void* out_vec, void* arg);                // builds a std::vector<char> from a file
void* sub_140741220(void* out, void* in_vec);                 // parses cached items
void sub_1402c4260();
void sub_1400b61f0(void* node);                               // _Rb_tree::_M_erase(subtree)
void* sub_140008d50();                                        // GetApp()
void* sub_14073e8b0(void* out_vec, std::uint32_t type, const void* str);
void sub_1405bd990(void* list, void* pos, void* vec, std::uint32_t flag);
void sub_1405e3610(void* p);
void* sub_140075c40(void* out_str, const char* s, void* alloc);  // std::string(const char*)
}

namespace gt::login {

namespace {

#define F(T, base, off) GB_FIELD(T, base, off)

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

// std::vector<T> layout.
struct RawVec {
    char* begin;
    char* end;
    char* cap;
};
static_assert(sizeof(RawVec) == 0x18);

struct DisposeGuard {
    RawString* s;
    bool armed;
    ~DisposeGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Inlined std::string copy constructor as emitted in this binary
// (copies size+1 bytes including the terminator).
inline void CopyConstruct(RawString* dst, const RawString* src) {
    std::uint64_t n = src->len;
    const char* p = src->ptr;
    char* d = dst->buf;
    dst->ptr = d;
    if (n > 15) {
        d = sub_140ad2550(dst, &n, 0);
        dst->ptr = d;
        dst->cap = n;
        if (n != 0) {
            if (n + 1 == 0) {
                n = ~0ull;
            } else {
                gb_memcpy(d, p, n + 1);
            }
            dst->len = n;
            return;
        }
    } else if (n != 0) {
        gb_memcpy(d, p, n + 1);
        dst->len = n;
        return;
    }
    d[0] = p[0];
    dst->len = n;
}

inline void DisposeInline(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// Destroys the elements (0x118 bytes, a std::map at +0xe8 whose nodes are
// 0x48 bytes with a std::string at +0x28) of a cached-item vector.
inline void DestroyItems(char* b, char* e) {
    if (e == b) return;
    char* p = b;
    do {
        char* n = F(char*, p, 0xf8);
        while (n != nullptr) {
            char* cur = n;
            sub_1400b61f0(F(void*, n, 0x18));
            char* sp = F(char*, cur, 0x28);
            n = F(char*, n, 0x10);
            if (sp != cur + 0x38) sub_140af1ff0(sp, F(std::uint64_t, cur, 0x38) + 1);
            sub_140af1ff0(cur, 0x48);
        }
        p += 0x118;
    } while (p != e);
}

struct ExcGuard {
    void* e;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(e);
    }
};

struct VecDeleteGuard {
    char* b;
    char* c;
    ~VecDeleteGuard() {
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(c - b));
    }
};

// "action|enter_game\n"
inline bool IsEnterGame(const RawString* s) {
    if (s->len != 18) return false;
    const char* p = s->ptr;
    std::uint64_t a = F(std::uint64_t, p, 0) ^ 0x657c6e6f69746361ull;
    std::uint64_t b = F(std::uint64_t, p, 8) ^ 0x6d61675f7265746eull;
    if ((a | b) != 0) return false;
    return F(std::uint16_t, p, 0x10) == 0x0a65;
}

}  // namespace

// 0x1401752f0: lambda forwarding its argument to sub_1405c20c0.
std::uint64_t sub_1401752f0(void* /*functor*/, void* arg, void* r8, void* r9) {
    return sub_1405c20c0(arg, r8, r9);
}

// 0x140175300: returns  <captured object string at +0x32c0> + arg.
RawString* sub_140175300(RawString* out, void** functor, const RawString* arg) {
    char* obj = static_cast<char*>(*functor);
    std::uint64_t n2 = arg->len;
    const char* p2 = arg->ptr;
    std::uint64_t n1 = F(std::uint64_t, obj, 0x32c8);
    const char* p1 = F(const char*, obj, 0x32c0);
    out->buf[0] = 0;
    out->ptr = out->buf;
    out->len = 0;
    DisposeGuard g{out, true};
    sub_140ad2260(out, n2 + n1);
    if (0x7ffffffffffffffeull - out->len < n1) sub_140b99a30(GB_GP(const char, 0x140be3226));
    sub_140ad2390(out, p1, n1);
    if (0x7ffffffffffffffeull - out->len < n2) sub_140b99a30(GB_GP(const char, 0x140be3226));
    sub_140ad2390(out, p2, n2);
    g.armed = false;
    return out;
}

// 0x1401753c0: *captured_vec = load(arg); returns {non-empty, size}.
std::uint64_t sub_1401753c0(RawVec** functor, void* arg) {
    RawVec tmp;
    sub_140120240(&tmp, arg);
    RawVec* v = *functor;
    char* old_b = v->begin;
    char* old_c = v->cap;
    v->begin = tmp.begin;
    v->end = tmp.end;
    v->cap = tmp.cap;
    char* b;
    char* e;
    if (old_b != nullptr) {
        sub_140af1ff0(old_b, static_cast<std::uint64_t>(old_c - old_b));
        RawVec* v2 = *functor;
        e = v2->end;
        b = v2->begin;
    } else {
        b = tmp.begin;
        e = tmp.end;
    }
    if (b == e) return 0;
    std::uint32_t d = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(e)) -
                      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(b));
    return (static_cast<std::uint64_t>(d) << 32) | 1u;
}

// 0x140175450: parses cached items from captured vector, stores them in the
// captured object at +0xf80..+0xfa0.
void sub_140175450(void** functor) {
    RawVec* in = static_cast<RawVec*>(functor[0]);
    char* obj = static_cast<char*>(functor[1]);
    alignas(16) unsigned char tmp[0x28];
    sub_140741220(tmp, in);
    std::uint64_t count = F(std::uint64_t, tmp, 0x20);
    char* nb = F(char*, tmp, 0x08);
    char* ne = F(char*, tmp, 0x10);
    char* nc = F(char*, tmp, 0x18);
    if (count != static_cast<std::uint64_t>(in->end - in->begin)) {
        DestroyItems(nb, ne);
        if (nb != nullptr) sub_140af1ff0(nb, static_cast<std::uint64_t>(nc - nb));
        void* exc = sub_140af2120(16);
        ExcGuard g{exc, true};
        sub_140ac6080(exc, GB_GP(const char, 0x140be323b));  // "Invalid cached items"
        g.armed = false;
        sub_140af2760(exc, GB_G(void*, 0x140d06aa0), sub_140ac61e0);
    }
    sub_1402c4260();
    char* ob = F(char*, obj, 0xf88);
    char* oe = F(char*, obj, 0xf90);
    std::uint16_t w = F(std::uint16_t, tmp, 0);
    char* oc = F(char*, obj, 0xf98);
    F(std::uint16_t, obj, 0xf80) = w;
    F(char*, obj, 0xf88) = nb;
    F(char*, obj, 0xf90) = ne;
    F(std::uint8_t, obj, 0xf82) = F(std::uint8_t, tmp, 2);
    F(char*, obj, 0xf98) = nc;
    DestroyItems(ob, oe);
    if (ob != nullptr) sub_140af1ff0(ob, static_cast<std::uint64_t>(oc - ob));
    F(std::uint64_t, obj, 0xfa0) = count;
}

// 0x140175650: lambda forwarding its captured pointer to sub_140146930.
std::uint64_t sub_140175650(void** functor, void* rdx, void* r8, void* r9) {
    return sub_140146930(*functor, rdx, r8, r9);
}

// 0x140175660: looks the string up in the map at GetApp()+0x818 and returns
// whether the mapped value (+0x40 in the node) is non-null.  The upper bits
// of the returned eax are the low bits of the found key length (setnz bl).
std::uint32_t sub_140175660(void* /*functor*/, const RawString* key) {
    char* app = static_cast<char*>(sub_140008d50());
    RawString s;
    CopyConstruct(&s, key);
    const char* sp = s.ptr;
    std::uint64_t sl = s.len;
    std::uint32_t result = 0;
    char* x = F(char*, app, 0x828);
    if (x != nullptr) {
        char* hdr = app + 0x820;
        char* y = hdr;
        for (;;) {
            const char* kp = F(const char*, x, 0x20);
            std::uint64_t kl = F(std::uint64_t, x, 0x28);
            std::uint64_t m = kl <= sl ? kl : sl;
            int c = 0;
            bool go_left;
            if (m != 0 && (c = gb_memcmp(kp, sp, m)) != 0) {
                go_left = c >= 0;
            } else {
                std::int64_t diff = static_cast<std::int64_t>(kl - sl);
                if (diff > 0x7fffffffll) {
                    go_left = true;
                } else if (diff < -0x80000000ll) {
                    go_left = false;
                } else {
                    go_left = static_cast<std::int32_t>(diff) >= 0;
                }
            }
            if (go_left) {
                y = x;
                x = F(char*, x, 0x10);
            } else {
                x = F(char*, x, 0x18);
            }
            if (x == nullptr) break;
        }
        if (y != hdr) {
            std::uint64_t yl = F(std::uint64_t, y, 0x28);
            std::uint64_t m = yl <= sl ? yl : sl;
            int c = 0;
            bool found;
            if (m != 0 && (c = gb_memcmp(sp, F(const char*, y, 0x20), m)) != 0) {
                found = c >= 0;
            } else {
                std::int64_t diff = static_cast<std::int64_t>(sl - yl);
                if (diff > 0x7fffffffll) {
                    found = true;
                } else if (diff < -0x80000000ll) {
                    found = false;
                } else {
                    found = static_cast<std::int32_t>(diff) >= 0;
                }
            }
            if (found) {
                result = (static_cast<std::uint32_t>(yl) & 0xffffff00u) |
                         (F(std::uint64_t, y, 0x40) != 0 ? 1u : 0u);
            }
        }
    }
    DisposeInline(&s);
    return result;
}

// 0x140175820: "action|enter_game\n" sets the enter-game flags and updates;
// anything else is packed and queued at captured object +0xf40.
void sub_140175820(void** functor, const std::uint32_t* type, const RawString* text) {
    char* obj = static_cast<char*>(*functor);
    if (IsEnterGame(text)) {
        if (F(std::uint8_t, obj, 0x8e0) != 0 && F(std::uint8_t, obj, 0x8e8) == 0 &&
            F(std::uint64_t, obj, 0x938) == F(std::uint64_t, obj, 0x8d8) && F(std::uint8_t, obj, 0x8e1) != 0)
            F(std::uint8_t, obj, 0x8e2) = 1;
        sub_140535310(obj, nullptr, nullptr, nullptr);
        char* o2 = static_cast<char*>(*functor);
        if (F(std::uint8_t, o2, 0x8e0) != 0 && F(std::uint8_t, o2, 0x8e8) == 0 &&
            F(std::uint64_t, o2, 0x938) == F(std::uint64_t, o2, 0x8d8) && F(std::uint8_t, o2, 0x8e1) != 0)
            F(std::uint8_t, o2, 0x8e3) = 1;
        sub_140535310(o2, nullptr, nullptr, nullptr);
        return;
    }
    RawVec tmp;
    sub_14073e8b0(&tmp, *type, text);
    VecDeleteGuard g{tmp.begin, tmp.cap};
    sub_1405bd990(obj + 0xf40, F(void*, obj, 0xf48), &tmp, 1);
}

// 0x1401759a0
std::uint64_t sub_1401759a0(void** functor, void* rdx, void* r8, void* r9) {
    char* o = static_cast<char*>(*functor);
    if (F(std::uint8_t, o, 0x8e0) != 0 && F(std::uint8_t, o, 0x8e8) == 0 &&
        F(std::uint64_t, o, 0x938) == F(std::uint64_t, o, 0x8d8) && F(std::uint8_t, o, 0x8e1) != 0)
        F(std::uint8_t, o, 0x8e3) = 1;
    return sub_140535310(o, rdx, r8, r9);
}

// 0x140175a00: stops two worker threads (atomic stop flag + join) and resets
// their shared state under their mutexes.
void sub_140175a00(void** functor) {
    sub_1405e3610(static_cast<char*>(*functor) + 0xd40);
    char* w = F(char*, *functor, 0x13b0);
    __atomic_store_n(reinterpret_cast<bool*>(w + 0x80), true, __ATOMIC_SEQ_CST);
    if (F(std::uint64_t, w, 0x88) != 0) sub_140ace5a0(w + 0x88);
    int e = gb_pthread_mutex_lock(w + 0x20);
    if (e != 0) sub_140b99eb0(e);
    std::uint64_t cnt = F(std::uint64_t, w, 0x78);
    // move-assign of a default-constructed {int, string, string, int}
    F(std::int32_t, w, 0x28) = 0;
    F(char*, w, 0x30)[0] = 0;
    F(std::uint64_t, w, 0x38) = 0;
    F(char*, w, 0x50)[0] = 0;
    F(std::uint64_t, w, 0x58) = 0;
    F(std::int32_t, w, 0x70) = 0;
    F(std::uint64_t, w, 0x78) = cnt + 1;
    gb_pthread_mutex_unlock(w + 0x20);

    char* q = F(char*, *functor, 0x1440);
    __atomic_store_n(reinterpret_cast<bool*>(q + 0x38), true, __ATOMIC_SEQ_CST);
    if (F(std::uint64_t, q, 0x40) != 0) sub_140ace5a0(q + 0x40);
    e = gb_pthread_mutex_lock(q);
    if (e != 0) sub_140b99eb0(e);
    char* b = F(char*, q, 0x10);
    F(std::uint8_t, q, 0x8) = 0;
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(F(char*, q, 0x30) - b));
    F(std::uint64_t, q, 0x10) = 0;
    F(std::uint64_t, q, 0x18) = 0;
    F(std::uint64_t, q, 0x20) = 0;
    F(std::uint64_t, q, 0x28) = 0;
    F(std::uint64_t, q, 0x30) = 0;
    gb_pthread_mutex_unlock(q);
}

// 0x140175ce0: returns the part of `name` after the last '.', or "".
RawString* sub_140175ce0(RawString* out, void* /*rdx*/, const RawString* name) {
    RawString s;
    CopyConstruct(&s, name);
    DisposeGuard g{&s, true};
    std::uint64_t pos = sub_140a3aed0(&s, '.', ~0ull);
    if (pos == ~0ull) {
        std::uint64_t alloc_slot = s.len;  // dummy allocator argument slot
        sub_140075c40(out, GB_GP(const char, 0x140be3263), &alloc_slot);
    } else {
        std::uint64_t len = s.len;
        pos += 1;
        if (len < pos)
            sub_140b99ad0(GB_GP(const char, 0x140be3280), GB_GP(const char, 0x140be3264), pos, len);
        std::uint64_t n = len - pos;
        char* d = out->buf;
        out->ptr = d;
        std::uint64_t m = n;
        const char* src = s.ptr + pos;
        if (n > 15) {
            d = sub_140ad2550(out, &m, 0);
            out->ptr = d;
            out->cap = m;
            gb_memcpy(d, src, n);
            d = out->ptr;
        } else if (n == 1) {
            out->buf[0] = src[0];
        } else if (n != 0) {
            gb_memcpy(d, src, n);
            d = out->ptr;
        }
        d[m] = 0;
        out->len = m;
    }
    g.armed = false;
    DisposeInline(&s);
    return out;
}

}  // namespace gt::login

GB_HOOK(0x1401752f0, gt::login::sub_1401752f0)
GB_HOOK(0x140175300, gt::login::sub_140175300)
GB_HOOK(0x1401753c0, gt::login::sub_1401753c0)
GB_HOOK(0x140175450, gt::login::sub_140175450)
GB_HOOK(0x140175650, gt::login::sub_140175650)
GB_HOOK(0x140175660, gt::login::sub_140175660)
GB_HOOK(0x140175820, gt::login::sub_140175820)
GB_HOOK(0x1401759a0, gt::login::sub_1401759a0)
GB_HOOK(0x140175a00, gt::login::sub_140175a00)
GB_HOOK(0x140175ce0, gt::login::sub_140175ce0)
