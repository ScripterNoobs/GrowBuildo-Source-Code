// Batch gt-0307 (index 306): gt-app functions at 0x140483e70 .. 0x140486c80.
//
// Pre-conversion pass. Translated from text/chunks/14047b340.asm (asm_line
// 6976..9460) and the ida-full Hex-Rays output. The functions belong to the
// offline store self-test harness (native store menu / tab / price layout
// checks): lambda invokers that redraw the store with a modified tab vector
// (0x14047fe40 is the store renderer), assertion helpers that report through
// 0x14047dd70(ok, message) and read back pixels through 0x14047de30(x, y),
// a std::string copy constructor, a vector<8-byte> copy constructor, a
// lock-item record constructor ("custom_big_lock" / "Big Lock") and the
// destructor of a harness state object.
//
// Not converted here: 0x140483f90 (5.7 KB price-layout check with 56 Hex-Rays
// warnings, many string temporaries and EH landing pads; deferred).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_306_types.hpp"

using gt::b306::RawStr306;
using gt::b306::RenderCapture306;
using gt::b306::TabElem306;
using gt::b306::TabVec306;
using gt::b306::V2f306;
using gt::b306::Vec8_306;

extern "C" {
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);
__declspec(dllimport) void __stdcall glClearColor(float r, float g, float b, float a);
__declspec(dllimport) void __stdcall glClear(unsigned int mask);

// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                                 // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                         // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                 // __cxa_allocate_exception
void sub_140af2410(void* e);                                             // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);          // __cxa_throw
void sub_140abd5c0(void* e, const char* what);                           // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* e);                                             // std::runtime_error::~runtime_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                   // std::__throw_out_of_range_fmt
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);   // string::_M_create
void sub_140ad2440(void* dst, const void* src);                          // string::_M_assign
void sub_140acf650(void* str);                                           // string::_M_dispose
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                    std::uint64_t len2);                                 // string::_M_replace
void sub_1400883a0(void* str, const char* src, std::uint64_t len);       // string::_M_construct<true>
void sub_140088440(void* str, const char* b, const char* e, int tag);    // string::_M_construct(b, e)
std::uint64_t sub_140a3aed0(const void* str, char c, std::uint64_t pos); // string::rfind(char, pos)
std::uint64_t sub_1409e1260(const char* s) __asm__("strlen");           // strlen (CRT import thunk)
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");  // memcpy (CRT import thunk)
void* sub_1400b4220(std::uint64_t count);                                // allocator<8-byte T>::allocate
void sub_1400057b0(void* ctrl);                                          // _Sp_counted_base::_M_release

// original code
char* sub_140008d50();                                                   // GetApp()
void sub_140305160(const char* fmt, ...);                                // self-test logger
void sub_1405e3160();                                                    // GL state / batch flush
void sub_1405c4ab0();
void* sub_14062d9c0(void* p);                                            // font of App+0x2c0
void sub_1405c8140(V2f306* out, void* font, const void* text, float scale);  // text extent
void* sub_1405e9310(void* parent, void* name);                           // child entity by name
void sub_1405fa930(V2f306* out, void* entity);                           // GetSize2D
void sub_1405faf30(V2f306* out, void* entity, const V2f306* offset);
void sub_1403a68f0(void* p);
void sub_140003fa0(void* rec);                                           // lock record destructor
void sub_1403a0ff0(void* vec);                                           // vector<TabElem306>::~vector
void sub_140b7f530(void* guard);                                         // _UninitDestroyGuard<TabElem306*>
float sub_140479bc0(void* tabs);                                         // common native tab font scale
void sub_14047dd70(bool ok, const char* what);                           // self-test assertion
void sub_14047dde0();
std::uint32_t sub_14047de30(double x, double y);                         // read back pixel
void sub_14047fe40(void* a1, void* tabs, void* a3, void* a4);            // store renderer
}

namespace gt::store {
namespace {

using u8 = std::uint8_t;
using u64 = std::uint64_t;

// Runs f during unwinding unless disarmed (models the original landing pads).
template <class F>
struct OnUnwind {
    F f;
    bool armed;
    ~OnUnwind() {
        if (armed) f();
    }
};
template <class F>
OnUnwind<F> on_unwind(F f) {
    return OnUnwind<F>{f, true};
}

inline void DisposeStr(RawStr306* s) {
    if (s->p != s->local()) sub_140af1ff0(s->p, s->cap + 1);
}

// Element copy of the plain part (the gaps +0x04, +0x69, +0x9c are not copied).
inline void CopyPod(TabElem306* d, const TabElem306* s) {
    auto* db = reinterpret_cast<u8*>(d);
    auto* sb = reinterpret_cast<const u8*>(s);
    d->kind_0 = s->kind_0;
    __builtin_memcpy(db + 0x08, sb + 0x08, 0x60);
    d->byte_68 = s->byte_68;
    __builtin_memcpy(db + 0x70, sb + 0x70, 0x2c);
}

inline void CopyConstruct(TabElem306* d, const TabElem306* s) {
    CopyPod(d, s);
    d->label_a0.p = d->label_a0.local();
    sub_1400883a0(&d->label_a0, s->label_a0.p, s->label_a0.len);
    d->str_c0.p = d->str_c0.local();
    sub_1400883a0(&d->str_c0, s->str_c0.p, s->str_c0.len);
}

inline void DestroyElem(TabElem306* e) {
    DisposeStr(&e->str_c0);
    DisposeStr(&e->label_a0);
}

struct UninitGuard {
    TabElem306* first;
    TabElem306** cur;
};

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        auto g = on_unwind([e] { sub_140af2410(e); });
        sub_140abd5c0(e, what);
        g.armed = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// true when the extent sz (plus the 2 px outline) fits the tab element
inline bool LabelFits(const TabElem306* e, const V2f306& sz) {
    bool ok = false;
    if (0.05 + e->w_18 >= static_cast<double>(sz.x + 2.0f))
        ok = 0.44 * e->h_20 + 0.05 >= static_cast<double>(sz.y + 2.0f);
    return ok;
}

}  // namespace

// 0x140483e70: std::string copy constructor (second argument unused).
RawStr306* StrCopy_483e70(RawStr306* self, void* /*unused*/, const RawStr306* src) {
    char* p = self->local();
    u64 len = src->len;
    self->p = p;
    const char* s = src->p;
    u64 n;
    if (len <= 0xf) {
        n = len + 1;
        if (len == 0) {
            *p = *s;
            self->len = len;
            return self;
        }
    } else {
        p = sub_140ad2550(self, &len, 0);
        self->p = p;
        self->cap = len;
        if (len == 0) {
            *p = *s;
            self->len = len;
            return self;
        }
        n = len + 1;
        if (n == 0) {
            self->len = ~0ull;
            return self;
        }
    }
    sub_1409e1470(p, s, n);
    self->len = len;
    return self;
}

// 0x140483f20: lambda invoker - clear the frame and redraw the store.
void RedrawCleared_483f20(RenderCapture306** fn) {
    RenderCapture306* cap = *fn;
    sub_1405e3160();
    glDisable(0xc11);  // GL_SCISSOR_TEST
    glClearColor(0.08f, 0.19f, 0.24f, 1.0f);
    glClear(0x4000);  // GL_COLOR_BUFFER_BIT
    sub_14047fe40(static_cast<char*>(cap->target_0) + 0x10, cap->arg_8, cap->arg_10, cap->arg_18);
}

// 0x140485630: lambda invoker - native input keeps the mounted banner action
// ("locks") and category ("mystery_gacha"); counts the hit.
std::int32_t* BannerInput_485630(void** cap, char* a2, const u64* a3, const RawStr306* a4) {
    if (GB_FIELD(u64, cap[0], 0x190) == GB_FIELD(u64, a2, 8) && *a3 == 0 && a4->len == 5) {
        const char* s = a4->p;
        std::uint32_t w;
        __builtin_memcpy(&w, s, 4);
        if (w == 0x6b636f6cu && static_cast<u8>(s[4]) == 0x73) {
            char* cat = GB_FIELD(char*, a2, 0x128);
            if (GB_FIELD(u64, cat, 0x80) == 13) {
                const char* c = GB_FIELD(const char*, cat, 0x78);
                u64 q0, q5;
                __builtin_memcpy(&q0, c, 8);
                if (q0 == 0x5f7972657473796dull) {
                    __builtin_memcpy(&q5, c + 5, 8);
                    if (q5 == 0x61686361675f7972ull) {
                        ++*GB_G(std::int32_t*, 0x140d04eb0);
                        auto* r = static_cast<std::int32_t*>(cap[1]);
                        ++*r;
                        return r;
                    }
                }
            }
        }
    }
    ++*GB_G(std::int32_t*, 0x140d04eb0);
    // "native input retains the mounted banner action and category"
    ThrowRuntimeError(GB_GP(const char, 0x140c60f50));
}

// 0x140485710: std::vector<8-byte T> copy constructor.
void* VecCopy_485710(Vec8_306* self, const Vec8_306* src) {
    std::int64_t bytes = reinterpret_cast<const char*>(src->end) - reinterpret_cast<const char*>(src->begin);
    self->cap = nullptr;
    self->begin = nullptr;
    self->end = nullptr;
    char* p = nullptr;
    if ((bytes >> 3) != 0) p = static_cast<char*>(sub_1400b4220(static_cast<u64>(bytes >> 3)));
    self->begin = reinterpret_cast<u64*>(p);
    self->end = reinterpret_cast<u64*>(p);
    self->cap = reinterpret_cast<u64*>(p + bytes);
    void* r = src->begin;
    std::int64_t n = reinterpret_cast<const char*>(src->end) - static_cast<const char*>(r);
    if (n > 0) {
        r = sub_1409e1470(p, r, static_cast<u64>(n));
        p = static_cast<char*>(r) + n;
    }
    self->end = reinterpret_cast<u64*>(p);
    return r;
}

// 0x140485790: lock item record constructor ("custom_big_lock", "Big Lock").
char* LockRecordCtor_485790(char* self) {
    GB_FIELD(u8, self, 0x10) = 0;
    GB_FIELD(char*, self, 0x00) = self + 0x10;
    GB_FIELD(char*, self, 0x20) = self + 0x30;
    GB_FIELD(char*, self, 0x40) = self + 0x50;
    GB_FIELD(char*, self, 0x60) = self + 0x70;
    GB_FIELD(u64, self, 0x90) = 0x1397faaffull;
    GB_FIELD(u64, self, 0x08) = 0;
    GB_FIELD(u8, self, 0x30) = 0;
    GB_FIELD(u64, self, 0x28) = 0;
    GB_FIELD(u8, self, 0x50) = 0;
    GB_FIELD(u64, self, 0x48) = 0;
    GB_FIELD(u8, self, 0x70) = 0;
    GB_FIELD(u64, self, 0x68) = 0;
    GB_FIELD(u64, self, 0x80) = 0;
    GB_FIELD(u64, self, 0x88) = 0;
    GB_FIELD(char*, self, 0x98) = self + 0xa8;
    GB_FIELD(u8, self, 0xa8) = 0;
    GB_FIELD(u64, self, 0xa0) = 0;
    GB_FIELD(std::int32_t, self, 0xb8) = 1;
    {
        auto g = on_unwind([self] { sub_140003fa0(self); });
        sub_140acf670(self, 0, 0, GB_GP(const char, 0x140c60f8c), 0xf);  // "custom_big_lock"
        sub_140acf670(self + 0x20, 0, GB_FIELD(u64, self, 0x28), GB_GP(const char, 0x140c60f9c),
                      8);  // "Big Lock"
        g.armed = false;
    }
    GB_FIELD(std::int32_t, self, 0x94) = 1;
    GB_FIELD(u64, self, 0x88) = 0xcc000000faull;
    GB_FIELD(std::int32_t, self, 0xb8) = 3;
    return self;
}

// 0x1404858c0: center of the named popup button (half its size plus its
// position); throws when the popup or the button is missing.
V2f306* PopupButtonCenter_4858c0(V2f306* out, char* a2, const char* name) {
    char* popup = GB_FIELD(char*, a2, 0x80);
    char* parent;
    if (popup != nullptr && GB_FIELD(u8, popup, 0x1b9) != 0)
        parent = GB_FIELD(char*, popup, 0x3a0);
    else
        parent = GB_FIELD(char*, a2, 0x88);
    if (parent == nullptr) {
        ++GB_G(std::int32_t, 0x140defc60);
        // "custom popup keeps original named button targets"
        ThrowRuntimeError(GB_GP(const char, 0x140c60fa8));
    }
    RawStr306 s;
    s.p = s.local();
    u64 len = sub_1409e1260(name);
    u64 tmp = len;
    if (len > 0xf) {
        s.p = sub_140ad2550(&s, &tmp, 0);
        s.cap = tmp;
        sub_1409e1470(s.p, name, len);
        len = tmp;
        s.p[len] = 0;
        s.len = len;
    } else {
        if (len == 1)
            s.local()[0] = *name;
        else if (len != 0)
            sub_1409e1470(s.local(), name, len);
        s.local()[len] = 0;
        s.len = len;
    }
    void* btn;
    {
        auto g = on_unwind([&s] { sub_140acf650(&s); });
        btn = sub_1405e9310(parent, &s);
        g.armed = false;
    }
    DisposeStr(&s);
    ++GB_G(std::int32_t, 0x140defc60);
    if (btn == nullptr) {
        // "custom popup keeps original named button targets"
        ThrowRuntimeError(GB_GP(const char, 0x140c60fa8));
    }
    V2f306 size;
    sub_1405fa930(&size, btn);
    float hx = size.x * 0.5f;
    float hy = size.y * 0.5f;
    V2f306 off{0.0f, 0.0f};
    V2f306 pos;
    sub_1405faf30(&pos, btn, &off);
    out->x = hx + pos.x;
    out->y = hy + pos.y;
    return out;
}

// 0x140485a80: lambda invoker - assign the given tab vector to the captured
// vector (std::vector<TabElem306>::operator=) and redraw the store.
void AssignTabsAndRedraw_485a80(RenderCapture306** fn, void* a2, TabVec306* src) {
    RenderCapture306* cap = *fn;
    auto* dst = static_cast<TabVec306*>(cap->target_0);
    if (src != dst) {
        TabElem306* s_end = src->end;
        TabElem306* s = src->begin;
        TabElem306* d = dst->begin;
        u64 bytes = static_cast<u64>(reinterpret_cast<char*>(s_end) - reinterpret_cast<char*>(s));
        if (static_cast<u64>(reinterpret_cast<char*>(dst->cap) - reinterpret_cast<char*>(d)) < bytes) {
            auto* nb = static_cast<TabElem306*>(sub_140af2030(bytes));
            TabElem306* cur = nb;
            UninitGuard ug{nb, &cur};
            {
                RawStr306* cur_label = nullptr;
                auto g = on_unwind([&] {
                    if (cur_label != nullptr) sub_140acf650(cur_label);
                    sub_140b7f530(&ug);
                    sub_140af1ff0(nb, bytes);
                });
                for (; s != s_end; ++s) {
                    cur_label = &cur->label_a0;
                    CopyConstruct(cur, s);
                    cur_label = nullptr;
                    ++cur;
                }
                g.armed = false;
            }
            TabElem306* old = dst->begin;
            TabElem306* old_end = dst->end;
            for (TabElem306* e = old; e != old_end; ++e) DestroyElem(e);
            old = dst->begin;
            if (old != nullptr)
                sub_140af1ff0(old, static_cast<u64>(reinterpret_cast<char*>(dst->cap) -
                                                    reinterpret_cast<char*>(old)));
            dst->begin = nb;
            TabElem306* ne = reinterpret_cast<TabElem306*>(reinterpret_cast<char*>(nb) + bytes);
            dst->cap = ne;
            dst->end = ne;
        } else {
            TabElem306* d_end = dst->end;
            if (static_cast<u64>(reinterpret_cast<char*>(d_end) - reinterpret_cast<char*>(d)) >= bytes) {
                for (; s != s_end; ++s, ++d) {
                    CopyPod(d, s);
                    sub_140ad2440(&d->label_a0, &s->label_a0);
                    sub_140ad2440(&d->str_c0, &s->str_c0);
                }
                for (; d != d_end; ++d) DestroyElem(d);
                dst->end = reinterpret_cast<TabElem306*>(reinterpret_cast<char*>(dst->begin) + bytes);
            } else {
                TabElem306* mid = reinterpret_cast<TabElem306*>(
                    reinterpret_cast<char*>(s) + (reinterpret_cast<char*>(d_end) - reinterpret_cast<char*>(d)));
                if (s != mid) {
                    for (; s != mid; ++s, ++d) {
                        CopyPod(d, s);
                        sub_140ad2440(&d->label_a0, &s->label_a0);
                        sub_140ad2440(&d->str_c0, &s->str_c0);
                    }
                    d_end = dst->end;
                    s_end = src->end;
                    mid = reinterpret_cast<TabElem306*>(reinterpret_cast<char*>(src->begin) +
                                                        (reinterpret_cast<char*>(d_end) -
                                                         reinterpret_cast<char*>(dst->begin)));
                }
                TabElem306* cur = d_end;
                UninitGuard ug{d_end, &cur};
                if (s_end != mid) {
                    RawStr306* cur_label = nullptr;
                    auto g = on_unwind([&] {
                        if (cur_label != nullptr) sub_140acf650(cur_label);
                        sub_140b7f530(&ug);
                    });
                    for (TabElem306* e = mid; e != s_end; ++e) {
                        cur_label = &cur->label_a0;
                        CopyConstruct(cur, e);
                        cur_label = nullptr;
                        ++cur;
                    }
                    g.armed = false;
                }
                dst->end = reinterpret_cast<TabElem306*>(reinterpret_cast<char*>(dst->begin) + bytes);
            }
        }
    }
    sub_14047fe40(a2, src, cap->arg_8, cap->arg_10);
}

// 0x140486100: native store tab check - every label line fits the common tab
// font scale, the tabs have rounded top corners and square lower corners.
void CheckNativeTabs_486100(TabVec306* tabs, void* a2, void* a3, void* a4) {
    float scale = sub_140479bc0(tabs);
    bool ok = false;
    if (__builtin_fabsf(scale) <= 3.4028234663852886e38f) ok = scale > 0.0f;
    sub_14047dd70(ok, GB_GP(const char, 0x140c60fe0));  // "native tabs share one positive font scale"
    char* app = sub_140008d50();
    void* font = sub_14062d9c0(app + 0x2c0);

    const char* msg_fits = GB_GP(const char, 0x140c61010);
    const char* msg_all8 = GB_GP(const char, 0x140c610a8);
    const char* msg_round = GB_GP(const char, 0x140c61100);

    TabElem306* end = tabs->end;
    TabElem306* cur = tabs->begin;
    if (cur == end) {
        sub_14047dd70(false, msg_all8);
        sub_14047dd70(false, msg_round);
        // the original dereferences the null group element (+0x70) and hits ud2
        volatile double* volatile null_group = nullptr;
        static_cast<void>(null_group[0x70 / sizeof(double)]);
        __builtin_trap();
    }
    std::int32_t lines = 0;
    std::int32_t labels = 0;
    TabElem306* group = nullptr;
    TabElem306* e;
    std::int32_t kind;
    goto head;

next:
    ++cur;
    if (cur == end) goto done;
head:
    kind = cur->kind_0;
    e = cur;
    if (group == nullptr) goto nogroup;
chk6:
    if (kind != 6) goto next;
label:
    if (e->int_98 != 4) goto next;
    ++labels;
    {
        u64 pos = sub_140a3aed0(&cur->label_a0, ' ', ~0ull);
        if (pos == ~0ull) {
            V2f306 sz;
            sub_1405c8140(&sz, font, &cur->label_a0, scale);
            ++lines;
            sub_14047dd70(LabelFits(e, sz), msg_fits);
            goto next;
        }
        RawStr306 tmp;
        V2f306 sz;
        u64 n = e->label_a0.len;
        if (pos <= n) n = pos;
        tmp.p = tmp.local();
        sub_140088440(&tmp, e->label_a0.p, e->label_a0.p + n, 0);
        {
            auto g = on_unwind([&tmp] { sub_140acf650(&tmp); });
            sub_1405c8140(&sz, font, &tmp, scale);
            sub_14047dd70(LabelFits(e, sz), msg_fits);
            g.armed = false;
        }
        DisposeStr(&tmp);
        u64 len = e->label_a0.len;
        u64 start = pos + 1;
        if (len < start)
            sub_140b99ad0(GB_GP(const char, 0x140c61070), GB_GP(const char, 0x140c61057), start, len);
        tmp.p = tmp.local();
        sub_140088440(&tmp, e->label_a0.p + start, e->label_a0.p + len, 0);
        {
            auto g = on_unwind([&tmp] { sub_140acf650(&tmp); });
            sub_1405c8140(&sz, font, &tmp, scale);
            sub_14047dd70(LabelFits(e, sz), msg_fits);
            g.armed = false;
        }
        DisposeStr(&tmp);
        ++cur;
        lines += 2;
        if (cur != end) goto head;
        goto done;
    }

nogroup:
    if (kind == 8) goto marker;
nog6:
    if (kind == 6) goto label;
nognext:
    ++cur;
    if (cur == end) goto done;
    kind = cur->kind_0;
    e = cur;
    if (kind != 8) goto nog6;
marker:
    if (cur->byte_80 != 0xff) goto nognext;
    {
        TabElem306* nx = cur + 1;
        if (nx == end) {
            group = cur;
            sub_14047dd70(lines == 10 && labels == 8, msg_all8);
            goto rounded;
        }
        if (nx->kind_0 != 6) {
            cur += 2;
            if (cur == end) {
                group = e;
                goto done;
            }
            group = e;
            kind = cur->kind_0;
            e = cur;
            goto chk6;
        }
        group = e;
        cur = nx;
        e = nx;
        goto label;
    }

done:
    sub_14047dd70(labels == 8 && lines == 10, msg_all8);
    ok = false;
    if (group != nullptr) {
    rounded:
        ok = group->radius_70 > 0.0;
    }
    sub_14047dd70(ok, msg_round);

    double r = 0.06 * group->radius_70;
    sub_14047dde0();
    r = r > 0.5 ? r : 0.5;  // maxsd
    if (*GB_G(u8*, 0x140d09950) != 0) sub_1405c4ab0();
    std::uint32_t outside = sub_14047de30(group->x_8 + r, group->y_10 + r);

    // Render the store with a one-element copy of the group tab.
    {
        TabElem306 local;
        CopyPod(&local, group);
        local.label_a0.p = local.label_a0.local();
        sub_1400883a0(&local.label_a0, group->label_a0.p, group->label_a0.len);
        auto g_label = on_unwind([&local] { sub_140acf650(&local.label_a0); });
        local.str_c0.p = local.str_c0.local();
        sub_1400883a0(&local.str_c0, group->str_c0.p, group->str_c0.len);
        auto g_str = on_unwind([&local] { sub_140acf650(&local.str_c0); });

        auto* el = static_cast<TabElem306*>(sub_140af2030(0xe0));
        TabElem306* ecur = el;
        UninitGuard ug{el, &ecur};
        {
            auto g = on_unwind([&] {
                sub_140acf650(&el->label_a0);
                sub_140b7f530(&ug);
                sub_140af1ff0(el, 0xe0);
            });
            CopyConstruct(el, &local);
            g.armed = false;
        }
        TabElem306* el_end = el + 1;
        TabVec306 v{el, el_end, el_end};
        {
            auto g = on_unwind([&v] { sub_1403a0ff0(&v); });
            sub_14047fe40(a2, &v, a3, a4);
            g.armed = false;
        }
        for (TabElem306* i = el; i != el_end; ++i) DestroyElem(i);
        sub_140af1ff0(el, 0xe0);
        g_str.armed = false;
        g_label.armed = false;
        DisposeStr(&local.str_c0);
        DisposeStr(&local.label_a0);
    }

    const double x = group->x_8;
    const double y = group->y_10;
    bool top = false;
    if (sub_14047de30(x + r, y + r) == outside)
        top = sub_14047de30((group->x_8 + group->w_18) - r, group->y_10 + r) == outside;
    sub_14047dd70(top, GB_GP(const char, 0x140c61138));  // "both native tab top corners preserve the outside pixels"

    std::uint32_t center = sub_14047de30(0.5 * group->w_18 + group->x_8, group->h_20 * 0.5 + group->y_10);
    std::uint32_t left = sub_14047de30(group->x_8 + 1.5, (group->y_10 + group->h_20) - 1.5);
    std::uint32_t interior =
        sub_14047de30((group->x_8 + group->w_18) - 1.5, (group->y_10 + group->h_20) - 1.5);
    std::uint32_t edge = sub_14047de30((group->x_8 + group->w_18) - r, (group->y_10 + group->h_20) - r);
    if (edge != center) {
        // "Custom store tab raster boundary: center %u,%u,%u old edge %u,%u,%u interior %u,%u,%u"
        sub_140305160(GB_GP(const char, 0x140c61170), center & 0xffu, (center >> 8) & 0xffu,
                      (center >> 16) & 0xffu, edge & 0xffu, (edge >> 8) & 0xffu, (edge >> 16) & 0xffu,
                      interior & 0xffu, (interior >> 8) & 0xffu, (interior >> 16) & 0xffu);
    }
    bool lower = false;
    if (outside != center && center == left) lower = interior == center;
    sub_14047dd70(lower, GB_GP(const char, 0x140c611c8));  // "native tab lower corners stay square and meet the store panel"
}

// 0x140486c80: destructor of a store harness state object.
void HarnessStateDtor_486c80(char* self) {
    using Mgr = void (*)(void*, void*, int);
    Mgr mgr = GB_FIELD(Mgr, self, 0x240);
    if (mgr != nullptr) mgr(self + 0x230, self + 0x230, 3);  // __destroy_functor
    void* ctrl = GB_FIELD(void*, self, 0x228);
    if (ctrl != nullptr) sub_1400057b0(ctrl);
    DisposeStr(reinterpret_cast<RawStr306*>(self + 0x200));
    {
        char* last = GB_FIELD(char*, self, 0x1f0);
        for (char* it = GB_FIELD(char*, self, 0x1e8); last != it; it += 0x48) {
            DisposeStr(reinterpret_cast<RawStr306*>(it + 0x20));
            DisposeStr(reinterpret_cast<RawStr306*>(it));
        }
        char* b = GB_FIELD(char*, self, 0x1e8);
        if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(GB_FIELD(char*, self, 0x1f8) - b));
    }
    DisposeStr(reinterpret_cast<RawStr306*>(self + 0x1c0));
    DisposeStr(reinterpret_cast<RawStr306*>(self + 0x1a0));
    DisposeStr(reinterpret_cast<RawStr306*>(self + 0x180));
    {
        char* last = GB_FIELD(char*, self, 0x170);
        for (char* it = GB_FIELD(char*, self, 0x168); last != it; it += 0xc0) {
            DisposeStr(reinterpret_cast<RawStr306*>(it + 0x98));
            DisposeStr(reinterpret_cast<RawStr306*>(it + 0x60));
            DisposeStr(reinterpret_cast<RawStr306*>(it + 0x40));
            DisposeStr(reinterpret_cast<RawStr306*>(it + 0x20));
            DisposeStr(reinterpret_cast<RawStr306*>(it));
        }
        char* b = GB_FIELD(char*, self, 0x168);
        if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(GB_FIELD(char*, self, 0x178) - b));
    }
    sub_1403a68f0(self + 0x10);
    void* ctrl8 = GB_FIELD(void*, self, 0x8);
    if (ctrl8 != nullptr) sub_1400057b0(ctrl8);
}

}  // namespace gt::store

GB_HOOK(0x140483e70, gt::store::StrCopy_483e70)
GB_HOOK(0x140483f20, gt::store::RedrawCleared_483f20)
GB_HOOK(0x140485630, gt::store::BannerInput_485630)
GB_HOOK(0x140485710, gt::store::VecCopy_485710)
GB_HOOK(0x140485790, gt::store::LockRecordCtor_485790)
GB_HOOK(0x1404858c0, gt::store::PopupButtonCenter_4858c0)
GB_HOOK(0x140485a80, gt::store::AssignTabsAndRedraw_485a80)
GB_HOOK(0x140486100, gt::store::CheckNativeTabs_486100)
GB_HOOK(0x140486c80, gt::store::HarnessStateDtor_486c80)
