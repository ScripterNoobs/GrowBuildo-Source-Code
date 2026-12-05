// Batch gt-0261 (work/batches.json index 260): gt-app functions
// 0x1403ae3d0..0x1403b7530 (store / custom-store popup area).  Translated
// from text/chunks/1403ae3c1.asm with the ida-full Hex-Rays output as a guide.
//
//   0x1403ae3d0  std::vector<std::string>(const char* const* first, last)
//   0x1403ae560  lambda: build the 0xe0-byte helper object (7 std::functions)
//                from app/+0x2220/+0xdc00 and run it.
//   0x1403ae680  std::function<bool(const std::string&)> invoker:
//                _stat64i32(path) == 0.
//   0x1403ae6a0  builds an options record {2, 1, string, string,
//                std::function} and passes it to 0x1407926c0.
//   0x1403aeac0 .. 0x1403aee40  small store-screen lambdas (app = *functor).
//   0x1403aef20  "OnStoreBuyConfirm" handler: re-validates the selected offer.
//   0x1403af600 / 0x1403af620 / 0x1403af700  further lambda invokers.
//   0x1403af750  boost::function functor manager of a locally stored functor.
//   0x1403afda0  getenv("GT_CUSTOM_STORE_POPUP_CAPTURE_DIR") -> 0x1403af7d0.
//   0x1403b0a20  returns a string chosen from the item description list.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
}  // namespace

extern "C" {
// runtime / CRT (bound to the original instances)
void* sub_140af2030(u64 size);                                // operator new
void sub_140af1ff0(void* p, u64 size);                        // operator delete(void*, size_t)
void sub_140acf650(void* str);                                // string::_M_dispose
void sub_140ad2440(void* dst, const void* src);               // string::_M_assign
char* sub_140ad2550(void* str, u64* cap, u64 old_cap);        // string::_M_create
[[noreturn]] void sub_140b99a30(const char* msg);             // std::__throw_length_error
[[noreturn]] void sub_140b99940(const char* msg);             // std::__throw_logic_error
[[noreturn]] void sub_140b99cb0();                            // std::__throw_bad_function_call
bool sub_140a847f0(const void* a, const void* b);             // std::type_info::operator==
std::size_t strlen(const char*);
int memcmp(const void*, const void*, std::size_t);
void* memcpy(void*, const void*, std::size_t);
char* getenv(const char*);
int _stat64i32(const char* path, void* st);

// game code
void sub_140077730(void* obj, void* app, void* a, void* b);
void sub_1407d1f70(void* obj);
void sub_140b6d4e0(void* obj);
void* sub_14030a6a0(void* out_str);
void* sub_1407926c0(void* result, void* a, void* opts);
void sub_14000dda0(void* opts);
bool sub_1403acb00(void* dst, const void* src, int op);
bool sub_1403ae680(void* functor, const void* path);
void sub_1402fa1e0(void* p);
void sub_1402ce540(void* p);
void* sub_1402e5470(void* p, const char* name);
void* sub_140008d50();
void sub_1405f3ae0(void* p, u32 a, u32 b, u32 c, u32 d);
void sub_1405f1340(void* p);
void sub_1402e5640(void* p);
u64 sub_140152d80(void* p, u32 flag);
u64 sub_14006d8d0(void* app);
void sub_1402ce470(void* p);
void sub_1402e60c0(void* p, u32 flag);
u64 sub_1402fc220(void* p, u32 flag);
u64 sub_1402fc130(void* p);
bool sub_14074b160(void* p, u32 key, void* out);
void sub_140001f90(void* p, void* data, u32 flag);
u64 sub_14012ad30(void* p, void* a2);
u64 sub_14047ca40(void* a2, void* p);
void sub_140616650(void* str);
void sub_1403972b0(void* p);
bool sub_140397b80(void* p, void* out_vec);
void sub_1403a9e20(void* app, void* p);
void sub_140695b60(void* out, void* str, u32 v);
void sub_1400826c0(void* p);
void sub_1403c1610(void* p, void* str);
u64 sub_1405ee060(void* p, float f, u32 a, u32 b);
void sub_14073e8b0(void* out_vec, u32 v);
u8 sub_1405bd990(void* p, void* q, void* vec, u32 flag);
u32 sub_1403af7d0(const char* dir, const char* name);
void sub_1405e3160();
void sub_140075c40(void* str, const char* s, void* alloc);           // string(const char*)
void* sub_140ad0ee0(void* str, const char* s);                       // string::append(const char*)
void* sub_140ad2390(void* str, const char* s, u64 n);                // string::_M_append
void* sub_140acf670(void* str, u64 pos, u64 n1, const char* s, u64 n2);  // string::_M_replace
void sub_140ad2260(void* str, u64 n);                                // string::reserve
void sub_140ac04c0(void* ofs, const void* name, u32 mode);           // ofstream(const string&, openmode)
void sub_140ac0ba0(void* ofs);                                       // ~ofstream
void sub_140a8bc70(void* os, const void* p, std::int64_t n);         // ostream::write
void sub_140305160(const char* fmt, ...);
void sub_1408f3a30(void* out_vec, void* src);
void sub_1400883a0(void* str, const char* p, u64 len);  // string construct from (ptr, len)
void sub_1403a0ff0(void* vec);
}

namespace gt::inventory {
namespace {

using Manager = bool (*)(void* dst, const void* src, int op);

// libstdc++ std::function: _Any_data (16 bytes), _M_manager, _M_invoker.
struct FnHolder {
    void* storage[2];
    Manager mgr;
    void* inv;
};
static_assert(sizeof(FnHolder) == 0x20);

// std::__cxx11::basic_string<char> layout.
struct Str {
    char* p;
    u64 len;
    union {
        char buf[16];
        u64 cap;
    };
};
static_assert(sizeof(Str) == 0x20);

inline void StrDestroyInline(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

struct StrGuard {  // inline basic_string destructor
    Str* s;
    ~StrGuard() { StrDestroyInline(s); }
};

struct StrDisposeGuard {  // out-of-line _M_dispose (landing pads)
    Str* s;
    ~StrDisposeGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

struct StrVec {  // std::vector<std::string>
    Str* b;
    Str* e;
    Str* c;
};

inline char* AppOf(void* functor) { return *static_cast<char**>(functor); }

}  // namespace

// 0x1403ae3d0: std::vector<std::string>::vector(const char* const* first,
// const char* const* last) (constructs into *out).
void VectorStringFromCStrs(StrVec* out, const char* const* first, const char* const* last) {
    u64 bytes = static_cast<u64>(reinterpret_cast<const char*>(last) -
                                 reinterpret_cast<const char*>(first));
    out->c = nullptr;
    out->b = nullptr;
    out->e = nullptr;
    if (bytes > 0x1ffffffffffffff8ull)
        sub_140b99a30(GB_GP(const char, 0x140c37478));  // "cannot create std::vector larger than max_size()"
    u64 n = bytes * 4;
    Str* p = nullptr;
    if (bytes != 0) p = static_cast<Str*>(sub_140af2030(n));
    out->e = p;
    out->c = reinterpret_cast<Str*>(reinterpret_cast<char*>(p) + n);
    out->b = p;

    // Landing pads: a throw from _M_create destroys the constructed strings
    // and frees the storage; the null-pointer logic_error only frees it.
    struct Guard {
        StrVec* v;
        Str* first;
        Str* cur;
        bool destroy;
        bool active;
        ~Guard() {
            if (!active) return;
            if (destroy) {
                for (Str* q = first; q != cur; ++q) sub_140acf650(q);
            }
            if (v->b != nullptr)
                sub_140af1ff0(v->b, static_cast<u64>(reinterpret_cast<char*>(v->c) -
                                                     reinterpret_cast<char*>(v->b)));
        }
    } g{out, p, p, true, true};

    Str* cur = p;
    for (; first != last; ++first) {
        const char* s = *first;
        char* d = cur->buf;
        cur->p = d;
        if (s == nullptr) {
            g.destroy = false;
            sub_140b99940(GB_GP(const char, 0x140c374b0));  // "basic_string: construction from null is not valid"
        }
        u64 len = strlen(s);
        u64 cap = len;
        if (len > 0xf) {
            d = sub_140ad2550(cur, &cap, 0);
            cur->p = d;
            cur->cap = cap;
            memcpy(d, s, len);
            len = cap;
            d = cur->p;
        } else if (len == 1) {
            d[0] = s[0];
        } else if (len != 0) {
            memcpy(d, s, len);
            len = cap;
            d = cur->p;
        }
        d[len] = 0;
        ++cur;
        g.cur = cur;
        (cur - 1)->len = len;
    }
    g.active = false;
    out->e = cur;
}

// 0x1403ae560
void RunHelper_1403ae560(void* functor) {
    char* app = AppOf(functor);
    alignas(16) u8 obj[0xe0];
    sub_140077730(obj, app, app + 0x2220, app + 0xdc00);
    struct Guard {
        void* o;
        ~Guard() {
            if (o != nullptr) sub_140b6d4e0(o);
        }
    } g{obj};
    sub_1407d1f70(obj);
    g.o = nullptr;
    for (int off = 0xc0; off >= 0; off -= 0x20) {
        Manager m = GB_FIELD(Manager, obj, off + 0x10);
        if (m != nullptr) m(obj + off, obj + off, 3);
    }
}

// 0x1403ae680: std::function<bool(const std::string&)> invoker.
bool PathExists_1403ae680(void* /*functor*/, const Str* path) {
    alignas(16) u8 st[0x38];
    return _stat64i32(path->p, st) == 0;
}

// 0x1403ae6a0: options record {u32 2, u32 1, string, string, std::function}
// handed to 0x1407926c0; returns the hidden result.
void* BuildOptions_1403ae6a0(void* result, void* functor, void* a3) {
    struct Opts {
        u64 head;
        Str s1;
        Str s2;
        FnHolder fn;
    };
    static_assert(offsetof(Opts, s1) == 0x8);
    static_assert(offsetof(Opts, s2) == 0x28);
    static_assert(offsetof(Opts, fn) == 0x48);
    alignas(16) u8 raw[sizeof(Opts)];
    Opts* o = reinterpret_cast<Opts*>(raw);
    o->head = 0x100000002ull;
    o->s1.p = o->s1.buf;
    o->s1.buf[0] = 0;
    o->s1.len = 0;
    o->s2.p = o->s2.buf;
    o->s2.buf[0] = 0;
    o->s2.len = 0;
    o->fn.mgr = nullptr;
    o->fn.inv = nullptr;
    o->fn.storage[0] = nullptr;
    o->fn.storage[1] = nullptr;
    struct OptsGuard {
        void* p;
        ~OptsGuard() {
            if (p != nullptr) sub_14000dda0(p);
        }
    } og{o};

    {
        Str tmp;
        sub_14030a6a0(&tmp);
        // inline basic_string move assignment o->s1 = std::move(tmp)
        Str* d = &o->s1;
        if (tmp.p != tmp.buf) {
            char* data = nullptr;
            u64 cap = 0;
            if (d->p != d->buf) {
                data = d->p;
                cap = d->cap;
            }
            d->p = tmp.p;
            d->len = tmp.len;
            d->cap = tmp.cap;
            if (data != nullptr) {
                tmp.p = data;
                tmp.cap = cap;
            } else {
                tmp.p = tmp.buf;
            }
        } else {
            u64 n = tmp.len;
            if (n != 0) {
                if (n == 1) d->p[0] = tmp.buf[0];
                else memcpy(d->p, tmp.p, n);
            }
            d->p[n] = 0;
            d->len = n;
        }
        tmp.p[0] = 0;
        StrDestroyInline(&tmp);
    }

    sub_140ad2440(&o->s2, AppOf(functor) + 0x10ec0);

    {
        FnHolder old;
        old.storage[0] = o->fn.storage[0];
        old.storage[1] = o->fn.storage[1];
        o->fn.storage[0] = nullptr;
        o->fn.storage[1] = nullptr;
        old.mgr = o->fn.mgr;
        old.inv = o->fn.inv;
        o->fn.mgr = reinterpret_cast<Manager>(GB_G(void*, 0x140c3a3f0));  // &0x1403acb00
        o->fn.inv = reinterpret_cast<void*>(&sub_1403ae680);
        if (old.mgr != nullptr) old.mgr(&old, &old, 3);
    }

    sub_1407926c0(result, a3, o);

    og.p = nullptr;
    if (o->fn.mgr != nullptr) o->fn.mgr(&o->fn, &o->fn, 3);
    StrDestroyInline(&o->s2);
    StrDestroyInline(&o->s1);
    return result;
}

// 0x1403aeac0
u64 Invoke_1403aeac0(void* functor) {
    sub_1402fa1e0(AppOf(functor) + 0xc778);
    sub_1402ce540(AppOf(functor) + 0xc038);
    char* list = AppOf(functor) + 0xc698;
    void* bg = sub_1402e5470(list, GB_GP(const char, 0x140c374e2));  // "TouchControlsBG"
    if (bg != nullptr) {
        char* app = static_cast<char*>(sub_140008d50());
        u32 flag = static_cast<u8>(GB_FIELD(u8, app, 0x1e4) ^ 1);
        sub_1405f3ae0(bg, 1, 500, 1, flag);
        sub_1405f1340(bg);
        sub_1402e5640(list);
    }
    sub_140152d80(AppOf(functor) + 0xdc00, 1);
    return sub_14006d8d0(AppOf(functor));
}

// 0x1403aeb70
u64 Invoke_1403aeb70(void* functor) {
    sub_1402ce470(AppOf(functor) + 0xc038);
    char* a = AppOf(functor);
    u8 al = 0;
    if (GB_FIELD(u64, a, 0xbdf0) != 0) al = GB_FIELD(u8, a, 0xbdf8);
    if (GB_FIELD(u64, a, 0xc590) == 0 && al == 0) {
        sub_1402e60c0(a + 0xc698, 1);
        a = AppOf(functor);
    }
    u64 rv = sub_140152d80(a + 0xdc00, 0);
    char* d = AppOf(functor);
    if (GB_FIELD(u64, d, 0xc890) == 0) return rv;
    if (GB_FIELD(u8, d, 0xc971) == 0) return rv;
    std::int32_t v;
    if (GB_FIELD(u64, d, 0xc7b8) != 0) {
        using Inv = std::int32_t (*)(void*);
        v = GB_FIELD(Inv, d, 0xc7c0)(d + 0xc7a8);
        GB_FIELD(std::int32_t, d, 0xc978) = v;
    } else {
        v = GB_FIELD(std::int32_t, d, 0xc978);
    }
    GB_FIELD(u8, d, 0xc971) = 0;
    float f = static_cast<float>(v);
    GB_FIELD(float, d, 0xc980) = f;
    std::int32_t r;
    if (f >= 2147483648.0f) {
        r = 0x7fffffff;
    } else if (-2147483648.0f >= f) {
        r = static_cast<std::int32_t>(0x80000000u);
    } else {
        r = static_cast<std::int32_t>(f);
    }
    GB_FIELD(std::int32_t, d, 0xc97c) = r;
    GB_FIELD(std::int32_t, d, 0xc984) = 0;
    GB_FIELD(u8, d, 0xc970) = 0;
    return sub_1402fc220(d + 0xc778, 1);
}

// 0x1403aecc0
u64 Invoke_1403aecc0(void* functor, const std::int32_t* a2) {
    char* app = AppOf(functor);
    std::int32_t key = *a2;
    char* x = GB_FIELD(char*, app, 0xed80);
    if (x != nullptr) {
        char* header = app + 0xed78;
        std::int32_t want = GB_FIELD(std::int32_t, app, 0xedb8);
        char* y = header;
        while (x != nullptr) {
            char* left = GB_FIELD(char*, x, 0x10);
            char* right = GB_FIELD(char*, x, 0x18);
            if (want > GB_FIELD(std::int32_t, x, 0x20)) {
                x = right;
            } else {
                y = x;
                x = left;
            }
        }
        if (header != y && !(GB_FIELD(std::int32_t, y, 0x20) > want) &&
            GB_FIELD(u8, app, 0xedbc) != 0) {
            struct Data {
                u8 zero[0x30];
                u64 v30;
                void* self;
                u8* vb;
                u8* ve;
                u8* vc;
            };
            static_assert(sizeof(Data) == 0x58);
            static_assert(offsetof(Data, self) == 0x38);
            static_assert(offsetof(Data, vb) == 0x40);
            Data data;
            std::memset(data.zero, 0, sizeof(data.zero));
            data.v30 = 0;
            data.self = &data;
            data.vb = nullptr;
            data.ve = nullptr;
            data.vc = nullptr;
            struct VecGuard {
                Data* d;
                ~VecGuard() {
                    if (d->vb != nullptr) sub_140af1ff0(d->vb, static_cast<u64>(d->vc - d->vb));
                }
            } vg{&data};
            if (sub_14074b160(y + 0x28, static_cast<u32>(key), &data))
                sub_140001f90(app + 0xdc00, &data, 1);
        }
    }
    if (key == 2) return sub_1402fc130(AppOf(functor) + 0xc778);
    return 0;
}

// 0x1403aee10
u64 Invoke_1403aee10(void* functor, void* a2) {
    return sub_14012ad30(AppOf(functor) + 0xdc00, a2);
}

// 0x1403aee20
u64 Invoke_1403aee20(void* functor, void* a2) {
    return sub_14047ca40(a2, AppOf(functor) + 0xeb80);
}

// 0x1403aee40: copies the string argument and passes the copy to 0x140616650.
void Invoke_1403aee40(void* /*functor*/, const Str* a2) {
    u64 len = a2->len;
    const char* src = a2->p;
    u64 cap = len;
    Str s;
    s.p = s.buf;
    char* d = s.buf;
    if (len > 0xf) {
        d = sub_140ad2550(&s, &cap, 0);
        s.p = d;
        s.cap = cap;
    }
    if (cap == 0) {
        d[0] = src[0];
    } else if (cap + 1 != 0) {
        memcpy(d, src, cap + 1);
    }
    s.len = cap;
    struct Guard {
        Str* s;
        bool armed;
        ~Guard() {
            if (armed) sub_140acf650(s);
        }
    } g{&s, true};
    sub_140616650(&s);
    g.armed = false;
    StrDestroyInline(&s);
}

namespace {
// One element of the offer list at app+0xb888 (stride 0xc0).
inline bool OfferMatches(const char* e, const char* offer) {
    u64 n = GB_FIELD(u64, e, 0x8);
    if (n != GB_FIELD(u64, offer, 0x280)) return false;
    if (n != 0 && memcmp(GB_FIELD(const char*, e, 0x0), GB_FIELD(const char*, offer, 0x278), n) != 0)
        return false;
    return GB_FIELD(std::int32_t, e, 0x8c) == GB_FIELD(std::int32_t, offer, 0x304) &&
           GB_FIELD(std::int32_t, e, 0x88) == GB_FIELD(std::int32_t, offer, 0x300) &&
           GB_FIELD(std::int32_t, e, 0x94) == GB_FIELD(std::int32_t, offer, 0x30c) &&
           GB_FIELD(std::int32_t, e, 0xb8) == GB_FIELD(std::int32_t, offer, 0x330);
}
}  // namespace

// 0x1403aef20: event handler; acts on "OnStoreBuyConfirm".
void OnStoreBuyConfirm_1403aef20(void* functor, const Str* name) {
    if (name->len != 17) return;
    if (std::memcmp(name->p, "OnStoreBuyConfirm", 17) != 0) return;
    char* app = AppOf(functor);
    char* offer = GB_FIELD(char*, app, 0xba28);
    if (offer != nullptr && GB_FIELD(u8, offer, 0x1b9) != 0) {
        char* end = GB_FIELD(char*, app, 0xb890);
        char* it = GB_FIELD(char*, app, 0xb888);
        for (; it != end; it += 0xc0) {
            if (OfferMatches(it, offer)) break;
        }
        if (GB_FIELD(u64, app, 0xb6e8) != 0 && GB_FIELD(u8, app, 0xb938) == 0 &&
            GB_FIELD(u8, app, 0xb901) != 0 && GB_FIELD(u64, app, 0xb738) != 0 && end != it) {
            alignas(16) u8 tmp[0x28];
            sub_140695b60(tmp, offer + 0x278, GB_FIELD(u32, offer, 0x338));
            struct Guard {
                void* p;
                ~Guard() {
                    if (p != nullptr) sub_1400826c0(p);
                }
            } g{tmp};
            sub_1403a9e20(app, tmp);
            g.p = nullptr;
            sub_1400826c0(tmp);
        } else {
            static constexpr char kMsg[] =
                "The store offer changed. Select it again to see the current offer.";
            static_assert(sizeof(kMsg) - 1 == 66);
            Str s;
            u64 cap = 66;
            s.p = s.buf;
            char* p = sub_140ad2550(&s, &cap, 0);
            s.p = p;
            s.cap = cap;
            memcpy(p, kMsg, 66);
            s.p[cap] = 0;
            s.len = cap;
            StrDisposeGuard g{&s};
            sub_1403c1610(app + 0xb9a8, &s);
            g.s = nullptr;
            StrDestroyInline(&s);
        }
        return;
    }

    sub_1403972b0(app + 0xb578);
    struct Elem {  // 0x70 bytes
        u64 v0;
        Str a;
        Str b;
        Str c;
        u64 v68;
    };
    static_assert(sizeof(Elem) == 0x70);
    static_assert(offsetof(Elem, c) == 0x48);
    struct Vec {
        Elem* b;
        Elem* e;
        Elem* c;
    } vec{nullptr, nullptr, nullptr};
    {
        // landing pad: sub_1400826c0 (vector<Elem> destructor) on unwind
        struct Guard {
            void* p;
            ~Guard() {
                if (p != nullptr) sub_1400826c0(p);
            }
        } g{&vec};
        if (sub_140397b80(AppOf(functor) + 0xb578, &vec)) sub_1403a9e20(AppOf(functor), &vec);
        g.p = nullptr;
    }
    for (Elem* q = vec.b; q != vec.e; ++q) {
        StrDestroyInline(&q->c);
        StrDestroyInline(&q->b);
        StrDestroyInline(&q->a);
    }
    if (vec.b != nullptr)
        sub_140af1ff0(vec.b, static_cast<u64>(reinterpret_cast<char*>(vec.c) -
                                              reinterpret_cast<char*>(vec.b)));
}

// 0x1403af600
u64 Invoke_1403af600(void* functor, const float* a2, const u32* a3, const u32* a4) {
    return sub_1405ee060(GB_FIELD(void*, AppOf(functor), 0xc8b8), *a2, *a3, *a4);
}

// 0x1403af620: functor {app, bool* out}.
u64 Invoke_1403af620(void** functor) {
    char* app = static_cast<char*>(functor[0]);
    u8* out = static_cast<u8*>(functor[1]);
    u8 r = GB_FIELD(u8, app, 0x10ea6);
    if (r != 0) {
        r = 0;
        if (GB_FIELD(std::int32_t, app, 0xe628) == 6) {
            struct {
                u8* b;
                u8* e;
                u8* c;
            } vec;
            sub_14073e8b0(&vec, 2);
            struct VecGuard {
                u8* b;
                u8* c;
                ~VecGuard() {
                    if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(c - b));
                }
            } vg{vec.b, vec.c};
            r = sub_1405bd990(app + 0xeb40, GB_FIELD(void*, app, 0xeb48), &vec, 1);
        }
    }
    *out = r;
    return r;
}

// 0x1403af700: forwards a byte to the std::function<void(u8)> at app+0xb5a8
// when the captured flags allow it.
void Invoke_1403af700(void** functor, const u8* a2) {
    char* s = static_cast<char*>(functor[0]);
    if (GB_FIELD(u8, s, 0x8) != 0) {
        if (*GB_FIELD(u8*, s, 0x10) == 0) return;
    }
    u8 b = *a2;
    char* app = GB_FIELD(char*, s, 0x0);
    if (GB_FIELD(u64, app, 0xb5b8) == 0) sub_140b99cb0();
    using Inv = void (*)(void*, u8*);
    GB_FIELD(Inv, app, 0xb5c0)(app + 0xb5a8, &b);
}

// 0x1403af750: boost::function functor manager (pointer-sized functor stored
// in the buffer).  ops: 0 clone, 1 move, 2 destroy, 3 check type, 4 get type.
void FunctorManager_1403af750(void** in, void** out, u32 op) {
    if (op != 4) {
        if (op <= 1) {
            out[0] = in[0];
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            bool eq = sub_140a847f0(out[0], GB_GP(void, 0x140c3a1e0));
            out[0] = eq ? static_cast<void*>(in) : nullptr;
            return;
        }
    }
    out[0] = GB_GP(void, 0x140c3a1e0);
    GB_FIELD(u16, out, 0x8) = 0;
}

namespace {
// Inline basic_string move construction as emitted by GCC (SSO copies
// ((len + 1) & 0x3f) bytes of the local buffer).
inline void StrMoveConstruct(Str* dst, Str* src) {
    dst->p = dst->buf;
    if (src->p != src->buf) {
        dst->p = src->p;
        dst->cap = src->cap;
    } else {
        u32 n = static_cast<u32>(src->len + 1) & 0x3f;
        for (u32 i = 0; i < n; ++i) dst->buf[i] = src->buf[i];
    }
    u64 len = src->len;
    src->p = src->buf;
    src->buf[0] = 0;
    src->len = 0;
    dst->len = len;
}

struct DeleteGuard {  // sized operator delete of a buffer
    void* p;
    u64 n;
    ~DeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, n);
    }
};
}  // namespace

// 0x1403af7d0: reads the current GL viewport and writes it as a 24-bit BMP to
// <dir>/<name>.bmp.  Returns 1 when dir is null/empty, 0 for an empty
// viewport, otherwise !ofstream::fail() after writing.
// Note: on the "viewport larger than 0x4000" and success paths the original
// leaves unrelated bits in eax[31:8] (only al is defined); callers test al.
u32 CaptureViewportBmp_1403af7d0(const char* dir, const char* name) {
    if (dir == nullptr || dir[0] == 0) return 1;
    sub_1405e3160();
    alignas(16) std::int32_t vp[4] = {0, 0, 0, 0};
    using GetIntegerv = void (*)(u32, std::int32_t*);
    GB_G(GetIntegerv, 0x140df4e38)(0xba2, vp);  // glGetIntegerv(GL_VIEWPORT)
    u32 w = static_cast<u32>(vp[2]);
    u32 h = static_cast<u32>(vp[3]);
    u16 w16 = static_cast<u16>(w);
    u16 h16 = static_cast<u16>(h);
    if (w == 0 || h == 0) return 0;
    if (w > 0x4000 || h > 0x4000) return 0;

    std::int64_t sw = static_cast<std::int32_t>(w);
    u64 npix = static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int32_t>(h)) * sw) * 4;
    u8* pixels = static_cast<u8*>(sub_140af2030(npix));
    pixels[0] = 0;
    std::memset(pixels + 1, 0, npix - 1);
    DeleteGuard pg{pixels, npix};
    using ReadPixels = void (*)(std::int32_t, std::int32_t, std::int32_t, std::int32_t, u32, u32, void*);
    GB_G(ReadPixels, 0x140df4eb0)(vp[0], vp[1], static_cast<std::int32_t>(w), static_cast<std::int32_t>(h),
                                  0x1908, 0x1401, pixels);  // glReadPixels(GL_RGBA, GL_UNSIGNED_BYTE)

    u32 row = (w * 3 + 3) & ~3u;
    alignas(16) u8 hdr[0x40];
    std::memset(hdr, 0, sizeof(hdr));
    GB_FIELD(u16, hdr, 0x0) = 0x4d42;  // "BM"
    u32 img = h * row;
    hdr[0xa] = 0x36;
    GB_FIELD(u32, hdr, 0x22) = img;
    GB_FIELD(u32, hdr, 0x2) = img + 0x36;
    hdr[0xe] = 0x28;
    GB_FIELD(u16, hdr, 0x12) = w16;
    GB_FIELD(u16, hdr, 0x16) = h16;
    hdr[0x1a] = 1;
    hdr[0x1c] = 0x18;

    alignas(16) u8 ofs[0x1e8];  // std::ofstream (ios_base at +0xd8)
    {
        Str s80, sa0, sc0, se0;
        char alloc;
        sub_140075c40(&s80, dir, &alloc);
        StrDisposeGuard g80{&s80};
        Str* r = static_cast<Str*>(sub_140ad0ee0(&s80, GB_GP(const char, 0x140c37504)));  // "/"
        StrMoveConstruct(&sa0, r);
        StrDisposeGuard ga0{&sa0};
        r = static_cast<Str*>(sub_140ad0ee0(&sa0, name));
        StrMoveConstruct(&sc0, r);
        StrDisposeGuard gc0{&sc0};
        r = static_cast<Str*>(sub_140ad0ee0(&sc0, GB_GP(const char, 0x140c37506)));  // ".bmp"
        StrMoveConstruct(&se0, r);
        StrDisposeGuard ge0{&se0};
        sub_140ac04c0(ofs, &se0, 4);  // ios::binary (ctor adds ios::out)
    }
    struct OfsGuard {
        void* o;
        ~OfsGuard() {
            if (o != nullptr) sub_140ac0ba0(o);
        }
    } og{ofs};
    sub_140a8bc70(ofs, hdr, 0x36);

    u64 rowlen = row;
    u8* line = static_cast<u8*>(sub_140af2030(rowlen));
    line[0] = 0;
    std::memset(line + 1, 0, rowlen - 1);
    DeleteGuard lg{line, rowlen};
    const u8* src = pixels;
    u32 y = 0;
    do {
        u8* d = line;
        u64 x = 0;
        do {
            d += 3;
            d[-3] = src[x * 4 + 2];
            d[-2] = src[x * 4 + 1];
            d[-1] = src[x * 4];
            ++x;
        } while (static_cast<u32>(x) < w);
        sub_140a8bc70(ofs, line, static_cast<std::int64_t>(rowlen));
        ++y;
        src += static_cast<u64>(sw) * 4;
    } while (y < h);

    u32 ok = (GB_FIELD(u32, ofs, 0xf8) & 5) == 0 ? 1u : 0u;  // !fail()
    lg.p = nullptr;
    sub_140af1ff0(line, rowlen);
    og.o = nullptr;
    sub_140ac0ba0(ofs);
    pg.p = nullptr;
    sub_140af1ff0(pixels, npix);
    return ok;
}

// 0x1403afdd0: captures the custom store popup as "shop-open-<0?><frame>".
// Functor: +0x8 -> char* dir, +0x10 -> u64 now_ms, +0x18 app.
u32 CaptureShopOpenFrame_1403afdd0(void** functor, u32 header_alpha) {
    u32 v = GB_G(u32, 0x140deebe8);
    Str num;
    num.p = num.buf;
    num.buf[0] = 0;
    num.len = 0;
    StrDisposeGuard gnum{&num};
    u64 len;
    if (v <= 9) {
        len = 1;
        sub_140ad2260(&num, 1);
        num.p[0] = static_cast<char>(v + '0');
    } else {
        u32 n = 1;
        u32 t = v;
        for (;;) {
            if (t <= 99) { n += 1; break; }
            if (t <= 999) { n += 2; break; }
            if (t <= 9999) { n += 3; break; }
            if (t <= 99999) { n += 4; break; }
            t /= 10000;
            n += 4;
        }
        len = n;
        sub_140ad2260(&num, len);
        static constexpr char kDigits[] =
            "0001020304050607080910111213141516171819"
            "2021222324252627282930313233343536373839"
            "4041424344454647484950515253545556575859"
            "6061626364656667686970717273747576777879"
            "8081828384858687888990919293949596979899";
        char* p = num.p;
        u32 pos = n - 1;
        while (v > 99) {
            u32 r = (v % 100) * 2;
            v /= 100;
            p[pos] = kDigits[r + 1];
            p[pos - 1] = kDigits[r];
            pos -= 2;
        }
        if (v > 9) {
            p[1] = kDigits[v * 2 + 1];
            p[0] = kDigits[v * 2];
        } else {
            p[0] = static_cast<char>(v + '0');
        }
    }
    num.p[len] = 0;
    num.len = len;

    const char* prefix = GB_G(u32, 0x140deebe8) > 9 ? GB_GP(const char, 0x140c37534)   // ""
                                                     : GB_GP(const char, 0x140c37532);  // "0"
    Str s90;
    s90.p = s90.buf;
    std::memcpy(s90.buf, "shop-open-", 10);
    s90.buf[10] = 0;
    s90.len = 10;
    StrDisposeGuard g90{&s90};
    Str* r = static_cast<Str*>(sub_140ad2390(&s90, prefix, strlen(prefix)));
    Str s70;
    StrMoveConstruct(&s70, r);
    StrDisposeGuard g70{&s70};

    // operator+(string&&, string&&)
    u64 l70 = s70.len;
    u64 l50 = num.len;
    u64 size = l70 + l50;
    bool insert;
    if (s70.p == s70.buf) {
        if (size <= 15 || num.p == num.buf) insert = false;
        else insert = num.cap >= size;
    } else if (s70.cap >= size || num.p == num.buf) {
        insert = false;
    } else {
        insert = num.cap >= size;
    }
    if (!insert && s70.p != s70.buf) {
        // explicit max_size check (omitted by the compiler on the SSO path)
        if (0x7ffffffffffffffeull - l70 < l50) sub_140b99a30(GB_GP(const char, 0x140c37535));
    }
    if (insert) r = static_cast<Str*>(sub_140acf670(&num, 0, 0, s70.p, l70));
    else r = static_cast<Str*>(sub_140ad2390(&s70, num.p, l50));
    Str s30;
    StrMoveConstruct(&s30, r);
    g70.s = nullptr;
    StrDestroyInline(&s70);
    g90.s = nullptr;
    StrDestroyInline(&s90);
    gnum.s = nullptr;
    StrDestroyInline(&num);

    StrDisposeGuard g30{&s30};
    u32 res = sub_1403af7d0(*static_cast<char**>(functor[1]), s30.p);
    if (static_cast<u8>(res) != 0) {
        char* app = static_cast<char*>(functor[3]);
        u32 frontend_b738 = GB_FIELD(u64, app, 0xb738) != 0 ? 1u : 0u;
        u32 active_b6e8 = 0;
        if (GB_FIELD(u64, app, 0xb6e8) != 0) active_b6e8 = static_cast<u8>(GB_FIELD(u8, app, 0xb938) ^ 1);
        u32 frame = GB_G(u32, 0x140deebe8);
        u64 elapsed = *static_cast<u64*>(functor[2]) - GB_G(u64, 0x140deebe0);
        GB_G(u32, 0x140deebe8) = frame + 1;
        // "Custom store opening frame=%u elapsed_ms=%llu active=%u frontend=%u header_alpha=%u"
        sub_140305160(GB_GP(const char, 0x140c37550), frame, elapsed, active_b6e8, frontend_b738, header_alpha);
    }
    g30.s = nullptr;
    StrDestroyInline(&s30);
    return res;
}

// 0x1403afda0
u32 CaptureStorePopup_1403afda0(const char* name) {
    char* dir = getenv(GB_GP(const char, 0x140c37510));  // "GT_CUSTOM_STORE_POPUP_CAPTURE_DIR"
    return sub_1403af7d0(dir, name);
}

// 0x1403b0a20: returns (hidden result) the text of the first type-6 entry
// with mode 2 that follows a type-5 entry with id 0x1c0 (no intervening
// type-3 entry with a zero +0x8c), or an empty string.
Str* PickEntryText_1403b0a20(Str* result, char* app) {
    void* src = GB_FIELD(void*, app, 0xb738);
    if (src != nullptr) {
        struct {
            char* b;
            char* e;
            char* c;
        } vec;
        sub_1408f3a30(&vec, src);
        char* first = vec.b;
        char* last = vec.e;
        if (first != last) {
            u8 acc = 0;
            for (char* it = first; it != last; it += 0xe0) {
                std::int32_t t = GB_FIELD(std::int32_t, it, 0x0);
                if (t == 3) {
                    acc &= static_cast<u8>(GB_FIELD(std::int32_t, it, 0x8c) != 0);
                    continue;
                }
                if (t == 5) {
                    acc |= static_cast<u8>(GB_FIELD(std::int32_t, it, 0x88) == 0x1c0);
                } else if (acc != 0 && t == 6 && GB_FIELD(std::int32_t, it, 0x98) == 2) {
                    const char* b = GB_FIELD(const char*, it, 0xa0);
                    u64 n = GB_FIELD(u64, it, 0xa8);
                    result->p = result->buf;
                    struct Guard {
                        void* v;
                        ~Guard() {
                            if (v != nullptr) sub_1403a0ff0(v);
                        }
                    } g{&vec};
                    sub_1400883a0(result, b, n);
                    g.v = nullptr;
                    sub_1403a0ff0(&vec);
                    return result;
                }
            }
            for (char* it = first; it != last; it += 0xe0) {
                StrDestroyInline(reinterpret_cast<Str*>(it + 0xc0));
                StrDestroyInline(reinterpret_cast<Str*>(it + 0xa0));
            }
            last = vec.b;
        }
        if (last != nullptr) sub_140af1ff0(last, static_cast<u64>(vec.c - last));
    }
    result->buf[0] = 0;
    result->p = result->buf;
    result->len = 0;
    return result;
}

}  // namespace gt::inventory

GB_HOOK(0x1403ae3d0, gt::inventory::VectorStringFromCStrs)
GB_HOOK(0x1403ae560, gt::inventory::RunHelper_1403ae560)
GB_HOOK(0x1403ae680, gt::inventory::PathExists_1403ae680)
GB_HOOK(0x1403ae6a0, gt::inventory::BuildOptions_1403ae6a0)
GB_HOOK(0x1403aeac0, gt::inventory::Invoke_1403aeac0)
GB_HOOK(0x1403aeb70, gt::inventory::Invoke_1403aeb70)
GB_HOOK(0x1403aecc0, gt::inventory::Invoke_1403aecc0)
GB_HOOK(0x1403aee10, gt::inventory::Invoke_1403aee10)
GB_HOOK(0x1403aee20, gt::inventory::Invoke_1403aee20)
GB_HOOK(0x1403aee40, gt::inventory::Invoke_1403aee40)
GB_HOOK(0x1403aef20, gt::inventory::OnStoreBuyConfirm_1403aef20)
GB_HOOK(0x1403af600, gt::inventory::Invoke_1403af600)
GB_HOOK(0x1403af620, gt::inventory::Invoke_1403af620)
GB_HOOK(0x1403af700, gt::inventory::Invoke_1403af700)
GB_HOOK(0x1403af750, gt::inventory::FunctorManager_1403af750)
GB_HOOK(0x1403af7d0, gt::inventory::CaptureViewportBmp_1403af7d0)
GB_HOOK(0x1403afdd0, gt::inventory::CaptureShopOpenFrame_1403afdd0)
GB_HOOK(0x1403afda0, gt::inventory::CaptureStorePopup_1403afda0)
GB_HOOK(0x1403b0a20, gt::inventory::PickEntryText_1403b0a20)
