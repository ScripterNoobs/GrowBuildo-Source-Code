// Batch gt-0122 (index 121): gt-app functions at 0x140207cf0..0x14020976f.
//
//  0x140207cf0  assigns a std::function {app} at ctx+0 and copies per-player
//               controller fields into the std::map<u64,...> at ctx+0x20 for
//               every entry of the map at owner+0x148.
//  0x140207ee0  local-controller action dispatch (ids 500004..500056) built on
//               the controller std::function table (0x1401a7660 / 0x1401a7440).
//  0x140208470  draws the floating text boxes of the list at app+0x1e20 and
//               mirrors every visible box (hex encoded text, scale, colour,
//               rects, wrapped lines) into the debug ostream at app+0x13e8.
//
// Translated from the assembly in rebuild-asm/text/chunks/1401fdb20.asm (the
// Hex-Rays output drops the double conversions of 0x140208470 and the jump
// table cases of 0x140207ee0).  App/world layouts are not owned by a header,
// so fields are reached with GB_FIELD at the observed offsets.
#include <cstdint>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);             // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                     // __cxa_allocate_exception
void sub_140af2410(void* ex);                                // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99cb0();                           // std::__throw_bad_function_call
void sub_140ac6080(void* self, const char* msg);             // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                              // ~invalid_argument
void sub_140acf650(void* str);                               // string::_M_dispose
void sub_140075c40(void* str, const char* s, void* alloc);   // string(const char*, const alloc&)
void sub_1400883a0(void* str, const char* p, std::uint64_t len);  // string construct from (ptr, len)
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                   std::uint64_t len2);                      // string::_M_mutate
void* sub_140aec260(void* node);                             // _Rb_tree_increment
void* sub_140aeb180(void* os, const char* s, std::int64_t n);  // __ostream_insert
void sub_140a8b4b0(void* os, int c);                         // ostream::put
void* sub_140a8c550(void* os, double v);                     // ostream::_M_insert<double>
void* sub_140a8db10(void* os, int v);                        // ostream::operator<<(int)
void* sub_140a8d160(void* os, std::uint64_t v);              // ostream::_M_insert<unsigned long long>

// original code
void* sub_1402428b0(void* tree, void* hint, void* key_tuple);  // map<u64,...>::_M_emplace_hint_unique
void sub_140277900();                                        // std::function invoker
void sub_1401a7660(void* fns, void* app);                    // builds the controller std::function table
void sub_1401a7440(void* fns);                               // destroys it
std::uint32_t sub_14081edd0(void* fns);
std::uint32_t sub_14073e870(const void* p);
void sub_14073e880(void* p, std::uint32_t v);
void* sub_140008d50();
void* sub_14062d9c0(void* p);
void* sub_140193e00(void* app, void* name, int a, int b);
void sub_1405c56f0(void* rectf, std::uint32_t c0, std::uint32_t c1, void* tex);
void sub_1405cb520(void* rectf, void* font, void* rect, void* text, int a5, int a6,
                   std::uint32_t color, float scale, int a9, int a10);
void sub_140252540(void* dq);                                // deque<string> map init
void sub_14023a6f0(void* dq);                                // ~deque<string>
void sub_1405c8890(void* font, void* size, const char* text, void* dq, float scale, void* out);
void sub_1405c79c0(void* font, void* out, const char* p, std::uint64_t len, float scale);
}

namespace gt::ui {
namespace {

using Manager = bool (*)(void* dst, const void* src, int op);

// libstdc++ std::function: _Any_data (16 bytes), _M_manager, _M_invoker.
struct RawFn {
    void* storage[2];
    Manager mgr;
    void* inv;
};
static_assert(sizeof(RawFn) == 0x20);

// std::__cxx11::basic_string<char> layout.
struct Str {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(Str) == 0x20);

inline void StrDestroyInline(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Out-of-line _M_dispose on unwind only.
struct StrUnwindGuard {
    Str* s;
    bool armed;
    ~StrUnwindGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// std::map<int, T>::lower_bound + equality (header, root at header+8; node
// left +0x10, right +0x18, key int32 +0x20).  nullptr when absent.
inline char* MapFindInt(char* header, char* node, std::int32_t key) {
    char* y = header;
    while (node != nullptr) {
        if (key > GB_FIELD(std::int32_t, node, 0x20)) {
            node = GB_FIELD(char*, node, 0x18);
        } else {
            y = node;
            node = GB_FIELD(char*, node, 0x10);
        }
    }
    if (y == header || key < GB_FIELD(std::int32_t, y, 0x20)) return nullptr;
    return y;
}

// Controller std::function table built by 0x1401a7660 at rsp+0x70
// (frame top 0x2b0 -> 18 slots).
struct ControllerFns {
    RawFn f[18];
};
static_assert(sizeof(ControllerFns) == 0x240);

struct ControllerFnsGuard {
    ControllerFns* p;
    ~ControllerFnsGuard() { sub_1401a7440(p); }
};

template <class R, class... A>
inline R FnCall(RawFn* f, A... a) {
    if (f->mgr == nullptr) sub_140b99cb0();
    return reinterpret_cast<R (*)(RawFn*, A...)>(f->inv)(f, a...);
}

inline void SlotSet32(std::uint64_t* slot, std::uint32_t v) { __builtin_memcpy(slot, &v, 4); }

// operator<<(ostream&, char) as inlined by the original: __ostream_insert
// when a field width is set, put() otherwise.
inline void* OsChar(void* os, char c) {
    char ch = c;
    std::int64_t vb = *reinterpret_cast<std::int64_t*>(*static_cast<char**>(os) - 0x18);
    if (GB_FIELD(std::int64_t, static_cast<char*>(os) + vb, 0x10) != 0)
        return sub_140aeb180(os, &ch, 1);
    sub_140a8b4b0(os, c);
    return os;
}

inline void PushBack(Str* s, char c) {
    std::uint64_t len = s->len;
    std::uint64_t cap = (s->p == s->buf) ? 15 : s->cap;
    if (cap < len + 1) sub_140ad25d0(s, len, 0, nullptr, 1);
    s->p[len] = c;
    s->p[len + 1] = 0;
    s->len = len + 1;
}

// Hex-encodes [b, e) into a fresh SSO string (inline loop of the original).
inline void HexInto(Str* out, const char* b, const char* e) {
    const char* hex = GB_GP(const char, 0x140bf10f9);  // "0123456789abcdef"
    for (const char* it = b; it != e; ++it) {
        std::uint8_t ch = static_cast<std::uint8_t>(*it);
        PushBack(out, hex[ch >> 4]);
        PushBack(out, hex[ch & 0xf]);
    }
}

inline std::int32_t CvtF2I(float f) { return _mm_cvtt_ss2si(_mm_set_ss(f)); }
inline std::int64_t CvtF2L(float f) { return _mm_cvttss_si64(_mm_set_ss(f)); }

// std::deque<std::string> (16 elements per 0x200-byte node).
struct StrDeque {
    void** map;
    std::uint64_t map_size;
    Str* s_cur;
    Str* s_first;
    Str* s_last;
    Str** s_node;
    Str* f_cur;
    Str* f_first;
    Str* f_last;
    Str** f_node;
};
static_assert(sizeof(StrDeque) == 0x50);

struct DequeGuard {
    StrDeque* d;
    ~DequeGuard() { sub_14023a6f0(d); }
};

}  // namespace

// 0x140207cf0
void sub_140207cf0(char* app, char* owner, char* ctx) {
    {
        RawFn* fn = reinterpret_cast<RawFn*>(ctx);
        RawFn old = *fn;
        fn->storage[0] = app;
        fn->storage[1] = nullptr;
        fn->mgr = GB_G(Manager, 0x140bf1e90);
        fn->inv = reinterpret_cast<void*>(&sub_140277900);
        if (old.mgr != nullptr) old.mgr(&old, &old, 3);
    }
    char* end = owner + 0x148;
    char* it = GB_FIELD(char*, owner, 0x158);
    if (end != it) {
        char* hdr = app + 0x1b18;
        char* hdr2 = ctx + 0x28;
        do {
            char* root = GB_FIELD(char*, app, 0x1b20);
            if (root == nullptr) break;
            char* y = MapFindInt(hdr, root, GB_FIELD(std::int32_t, it, 0x20));
            if (y != nullptr) {
                char* obj = GB_FIELD(char*, GB_FIELD(char*, y, 0x28), 0x12b8);
                std::uint64_t key = reinterpret_cast<std::uint64_t>(it + 0x28);
                std::uint8_t b20a = GB_FIELD(std::uint8_t, obj, 0x20a);
                std::uint16_t w208 = GB_FIELD(std::uint16_t, obj, 0x208);
                std::uint8_t b1b8 = GB_FIELD(std::uint8_t, obj, 0x1b8);
                std::uint32_t d1ac = GB_FIELD(std::uint32_t, obj, 0x1ac);
                char* z = hdr2;
                char* n = GB_FIELD(char*, ctx, 0x30);
                while (n != nullptr) {
                    if (GB_FIELD(std::uint64_t, n, 0x20) < key) {
                        n = GB_FIELD(char*, n, 0x18);
                    } else {
                        z = n;
                        n = GB_FIELD(char*, n, 0x10);
                    }
                }
                if (z == hdr2 || key < GB_FIELD(std::uint64_t, z, 0x20)) {
                    std::uint64_t* kp = &key;
                    void* tup = &kp;
                    z = static_cast<char*>(sub_1402428b0(ctx + 0x20, z, tup));
                }
                GB_FIELD(std::uint16_t, z, 0x28) = w208;
                GB_FIELD(std::uint8_t, z, 0x2a) = b20a;
                GB_FIELD(std::uint8_t, z, 0x2b) = b1b8;
                GB_FIELD(std::uint32_t, z, 0x2c) = d1ac;
                GB_FIELD(char*, z, 0x30) = owner;
            }
            it = static_cast<char*>(sub_140aec260(it));
        } while (end != it);
    }
    GB_FIELD(char*, ctx, 0xb0) = owner;
}

// 0x140207ee0
void sub_140207ee0(char* app, std::int32_t action, std::uint32_t state) {
    char* cur = GB_FIELD(char*, app, 0x1b70);
    if (cur == nullptr || GB_FIELD(std::uint8_t, cur, 0x18c) == 0) return;
    char* root = GB_FIELD(char*, app, 0x1b20);
    if (root == nullptr) return;
    char* y = MapFindInt(app + 0x1b18, root, GB_FIELD(std::int32_t, cur, 0x188));
    if (y == nullptr) return;
    if (GB_FIELD(void*, GB_FIELD(char*, y, 0x28), 0x12e0) == nullptr) return;

    ControllerFns S;
    sub_1401a7660(&S, app);
    ControllerFnsGuard guard{&S};
    char* ctrl = GB_FIELD(char*, GB_FIELD(char*, y, 0x28), 0x12e0);

    std::uint64_t slot = FnCall<std::uint64_t>(&S.f[2]);
    if (FnCall<void*>(&S.f[4], &slot) != nullptr) {
        slot = FnCall<std::uint64_t>(&S.f[2]);
        char* fresh = FnCall<char*>(&S.f[4], &slot);
        if (fresh == nullptr) {
            void* ex = sub_140af2120(16);
            ExFreeGuard g{ex};
            sub_140ac6080(ex, GB_GP(const char, 0x140bf0fe0));  // "controller fresh local owner unavailable"
            g.p = nullptr;
            sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
        }
        if (static_cast<std::int32_t>(sub_14073e870(fresh + 0x13ac)) >= 0) return;
    }

    switch (action) {
        case 500004: {
            SlotSet32(&slot, sub_14073e870(ctrl + 4));
            void* a = FnCall<void*>(&S.f[0], &slot);
            SlotSet32(&slot, state);
            FnCall<void>(&S.f[10], a, &slot);
            std::uint32_t v = 0;
            if (state == 1) v = sub_14081edd0(&S);
            sub_14073e880(ctrl + 0x18, v);
            break;
        }
        case 500005: {
            SlotSet32(&slot, sub_14073e870(ctrl + 4));
            void* a = FnCall<void*>(&S.f[0], &slot);
            SlotSet32(&slot, state);
            FnCall<void>(&S.f[11], a, &slot);
            std::uint32_t v = 0;
            if (state == 1) v = sub_14081edd0(&S);
            sub_14073e880(ctrl + 0x1c, v);
            break;
        }
        case 500006:
        case 500007: {
            slot = FnCall<std::uint64_t>(&S.f[1]);
            std::int32_t i44 = action == 500007 ? 1 : 0;
            std::int32_t i48 = static_cast<std::int32_t>(state);
            std::int32_t i4c = 0;
            FnCall<void>(&S.f[5], &slot, &i44, &i48, &i4c);
            std::uint32_t v = 0;
            if (state == 1) v = sub_14081edd0(&S);
            sub_14073e880(ctrl + (action == 500007 ? 0x14 : 0x10), v);
            break;
        }
        case 500014: {
            GB_FIELD(std::uint8_t, ctrl, 0xc) = static_cast<std::uint8_t>(state);
            std::uint32_t v = 0;
            if (state == 1) v = sub_14081edd0(&S);
            sub_14073e880(ctrl + 0x20, v);
            break;
        }
        case 500015: {
            const char* msg = GB_GP(const char, 0x140bf0fc4);  // "Released action button"
            if (state == 1) msg = GB_GP(const char, 0x140bf0faf);  // "Pushed action button"
            char alloc;
            Str s;
            sub_140075c40(&s, msg, &alloc);
            StrUnwindGuard sg{&s, true};
            FnCall<void>(&S.f[17], &s);
            sg.armed = false;
            sub_140acf650(&s);
            break;
        }
        case 500056: {
            SlotSet32(&slot, sub_14073e870(ctrl + 4));
            void* a = FnCall<void*>(&S.f[0], &slot);
            SlotSet32(&slot, state);
            FnCall<void>(&S.f[10], a, &slot);
            std::uint32_t v = 0;
            if (state == 1) v = sub_14081edd0(&S);
            sub_14073e880(ctrl + 0x24, v);
            break;
        }
        default:
            break;
    }
}

// 0x140208470
void sub_140208470(char* app) {
    GB_FIELD(std::uint32_t, app, 0x92dc) = 0;
    char* font = static_cast<char*>(sub_14062d9c0(static_cast<char*>(sub_140008d50()) + 0x2c0));
    void* tex;
    {
        char alloc;
        Str name;
        sub_140075c40(&name, GB_GP(const char, 0x140bf10e0), &alloc);  // "game/gui_box_white.rttex"
        StrUnwindGuard ng{&name, true};
        tex = sub_140193e00(app, &name, 10, 10);
        ng.armed = false;
        StrDestroyInline(&name);
    }
    if (tex == nullptr) return;
    char* g = static_cast<char*>(sub_140008d50());
    char* list = app + 0x1e20;
    char* node = GB_FIELD(char*, app, 0x1e20);
    if (node == list) return;
    std::int32_t now = GB_FIELD(std::int32_t, g, 0x1cc);

    for (; list != node; node = GB_FIELD(char*, node, 0)) {
        std::int32_t start = GB_FIELD(std::int32_t, node, 0x88);
        std::int32_t d = now - start;
        std::int32_t dur = GB_FIELD(std::int32_t, node, 0x8c) - start;
        if (d <= 0 || d >= dur) continue;
        float alpha;
        if (d >= dur - 999) {
            alpha = 1.0f - static_cast<float>(d - (dur - 1000)) / 1000.0f;
            if (0.1f > alpha) continue;
        } else {
            alpha = 1.0f;
            if (d <= 299) {
                alpha = static_cast<float>(d) / 300.0f;
                if (0.1f > alpha) continue;
            }
        }

        Str text;
        text.p = text.buf;
        sub_1400883a0(&text, GB_FIELD(const char*, node, 0x68), GB_FIELD(std::uint64_t, node, 0x70));
        StrUnwindGuard tg{&text, true};

        __m128i rect = _mm_loadu_si128(reinterpret_cast<const __m128i*>(node + 0x9c));
        float scale = GB_FIELD(float, node, 0xac);
        float fb0 = GB_FIELD(float, node, 0xb0);
        float fb4 = GB_FIELD(float, node, 0xb4);
        std::uint32_t cbc = GB_FIELD(std::uint32_t, node, 0xbc);
        std::uint32_t cb8 = GB_FIELD(std::uint32_t, node, 0xb8);
        alignas(16) std::int32_t r[4];
        _mm_store_si128(reinterpret_cast<__m128i*>(r), rect);
        __m128i box = _mm_add_epi32(rect, _mm_load_si128(GB_GP(const __m128i, 0x140bf1ea0)));  // {-10,-10,13,10}
        alignas(16) std::int32_t m[4];
        _mm_store_si128(reinterpret_cast<__m128i*>(m), box);
        if (alpha != 1.0f) {
            cbc = (cbc & 0xffffff00u) +
                  static_cast<std::uint8_t>(CvtF2I(static_cast<float>(static_cast<std::uint8_t>(cbc)) * alpha));
            cb8 = (cb8 & 0xffffff00u) +
                  static_cast<std::uint8_t>(CvtF2I(static_cast<float>(static_cast<std::uint8_t>(cb8)) * alpha));
        }
        alignas(16) float rectf[4];
        _mm_store_ps(rectf, _mm_cvtepi32_ps(box));
        sub_1405c56f0(rectf, cb8, cbc, tex);
        std::uint32_t color = static_cast<std::uint32_t>(CvtF2L(alpha * 255.0f)) | 0xffffff00u;
        sub_1405cb520(rectf, font, r, &text, 1, 0, color, scale, 0, 0);

        void* os = GB_FIELD(void*, app, 0x13e8);
        if (os != nullptr) {
            os = OsChar(os, ' ');
            Str enc;
            {
                Str tmp;
                tmp.p = tmp.buf;
                tmp.buf[0] = 0;
                tmp.len = 0;
                StrUnwindGuard tmpg{&tmp, true};
                const char* b = text.p;
                const char* e = text.p + text.len;
                if (b != e) {
                    HexInto(&tmp, b, e);
                    enc.p = enc.buf;
                    sub_1400883a0(&enc, tmp.p, tmp.len);
                } else {
                    char alloc2;
                    sub_140075c40(&enc, GB_GP(const char, 0x140bf110a), &alloc2);  // "-"
                }
                tmpg.armed = false;
                StrDestroyInline(&tmp);
            }
            {
                StrUnwindGuard eg{&enc, true};
                void* o = sub_140aeb180(os, enc.p, static_cast<std::int64_t>(enc.len));
                o = OsChar(o, ' ');
                double dscale = static_cast<double>(scale);
                o = sub_140a8c550(o, dscale);
                o = OsChar(o, ' ');
                o = sub_140a8c550(o, static_cast<double>(fb0));
                o = OsChar(o, ' ');
                o = sub_140a8c550(o, static_cast<double>(fb4));
                o = OsChar(o, ' ');
                o = sub_140a8db10(o, r[0]);
                o = OsChar(o, ' ');
                o = sub_140a8db10(o, r[1]);
                o = OsChar(o, ' ');
                o = sub_140a8db10(o, r[2]);
                o = OsChar(o, ' ');
                o = sub_140a8db10(o, r[3]);
                o = OsChar(o, ' ');
                o = sub_140a8db10(o, m[0]);
                o = OsChar(o, ' ');
                o = sub_140a8db10(o, m[1]);
                o = OsChar(o, ' ');
                o = sub_140a8db10(o, m[2]);
                o = OsChar(o, ' ');
                sub_140a8db10(o, m[3]);
                eg.armed = false;
                StrDestroyInline(&enc);
            }

            StrDeque dq;
            __builtin_memset(&dq, 0, sizeof(dq));
            sub_140252540(&dq);
            DequeGuard dg{&dq};
            std::int32_t w = r[2] - r[0];
            std::int32_t h = r[3] - r[1];
            alignas(8) float size2[2];
            _mm_storel_pi(reinterpret_cast<__m64*>(size2),
                          _mm_cvtepi32_ps(_mm_unpacklo_epi32(_mm_cvtsi32_si128(w), _mm_cvtsi32_si128(h))));
            std::uint64_t outv = 0;
            sub_1405c8890(font, size2, text.p, &dq, scale, &outv);

            Str* s_cur = dq.s_cur;
            Str* s_last = dq.s_last;
            Str** s_node = dq.s_node;
            Str* f_cur = dq.f_cur;
            Str* f_first = dq.f_first;
            Str** f_node = dq.f_node;

            void* o = OsChar(GB_FIELD(void*, app, 0x13e8), ' ');
            std::int64_t nodes = (static_cast<std::int64_t>(reinterpret_cast<char*>(f_node) -
                                                            reinterpret_cast<char*>(s_node)) >> 3) +
                                 (f_node == nullptr ? 1 : 0) - 1;
            std::int64_t count = (nodes << 4) +
                                 (static_cast<std::int64_t>(reinterpret_cast<char*>(f_cur) -
                                                            reinterpret_cast<char*>(f_first)) >> 5) +
                                 (static_cast<std::int64_t>(reinterpret_cast<char*>(s_last) -
                                                            reinterpret_cast<char*>(s_cur)) >> 5);
            sub_140a8d160(o, static_cast<std::uint64_t>(count));

            if (s_cur != f_cur) {
                Str* it = s_cur;
                Str** np = s_node;
                Str* last = s_last;
                std::int32_t yy = r[1];
                for (;;) {
                    float ext[8];  // callee writes at least +0..+0xc
                    sub_1405c79c0(font, ext, it->p, it->len, scale);
                    float e2 = ext[2];
                    float e0 = ext[0];
                    void* o2 = OsChar(GB_FIELD(void*, app, 0x13e8), ' ');
                    o2 = sub_140a8db10(o2, (w - CvtF2I(e2 - e0)) / 2 + r[0]);
                    o2 = OsChar(o2, ' ');
                    void* o68 = sub_140a8db10(o2, yy);
                    o68 = OsChar(o68, ' ');

                    Str line;
                    {
                        Str tmp;
                        tmp.p = tmp.buf;
                        tmp.buf[0] = 0;
                        tmp.len = 0;
                        const char* b = it->p;
                        const char* e = it->p + it->len;
                        if (b == e) {
                            line.p = line.buf;
                            line.len = 1;
                            line.buf[0] = '-';
                            line.buf[1] = 0;
                        } else {
                            StrUnwindGuard tmpg{&tmp, true};
                            HexInto(&tmp, b, e);
                            line.p = line.buf;
                            sub_1400883a0(&line, tmp.p, tmp.len);
                            tmpg.armed = false;
                            StrDestroyInline(&tmp);
                        }
                    }
                    {
                        StrUnwindGuard lg{&line, true};
                        void* o3 = sub_140aeb180(o68, line.p, static_cast<std::int64_t>(line.len));
                        o3 = OsChar(o3, ' ');
                        sub_140a8c550(o3, static_cast<double>(scale));
                        lg.armed = false;
                        StrDestroyInline(&line);
                    }

                    ++it;
                    if (it == last) {
                        it = reinterpret_cast<Str*>(np[1]);
                        if (f_cur == it) break;
                        ++np;
                        last = it + 16;
                    } else if (it == f_cur) {
                        break;
                    }
                    yy += CvtF2I(static_cast<float>(GB_FIELD(std::int16_t, font, 0x12)) * scale);
                }
            }
            OsChar(GB_FIELD(void*, app, 0x13e8), '\n');
        }
        GB_FIELD(std::int32_t, app, 0x92dc) += 1;
        tg.armed = false;
        StrDestroyInline(&text);
    }
}

}  // namespace gt::ui

GB_HOOK(0x140207cf0, gt::ui::sub_140207cf0)
GB_HOOK(0x140207ee0, gt::ui::sub_140207ee0)
GB_HOOK(0x140208470, gt::ui::sub_140208470)
