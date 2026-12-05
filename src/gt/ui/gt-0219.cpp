// Batch gt-0219 (work/batches.json index 218): gt-app functions at
// 0x140302bf0..0x140305152 ("menus / HUD / GUI components").  Translated from
// the disassembly (out/cache/text.dis, rebuild-asm/text/chunks/1402fc220.asm
// lines 5327-7300); Hex-Rays was used only as a hint.
//
//   0x140302bf0  HUD button layout: move "MENU"/"CHAT"/"FRIENDS" children and
//                the +0x140 / +0x138 widgets when the cached positions differ
//   0x140302f20  options record {2,1,str,str,fn} -> 0x1407926c0 (cf. gt-0038
//                0x1400a41d0), callback 0x140302bb0
//   0x140303340  vec2 -> "[x,y]" via an inlined std::ostringstream (precision 9)
//   0x140303740  {list,out}: find the value of `name` in a (const char*, int)
//                list; when it differs from `actual` append "name=actual" and
//                " (expected N)" to *out
//   0x140303c40  big item-id classification of the local player state
//                (returns 0, 2, 5, 0xd, 0x11, 0x12, 0x13 or *(u32*)(self+0xdb4))
//   0x140304ff0  destructor of 7 consecutive std::function objects
//   0x1403050c0  window_foreground: SDL_GetWindowWMInfo + ShowWindow(SW_RESTORE)
//                + SetForegroundWindow, then SDL_RaiseWindow
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

#define F(T, B, O) GB_FIELD(T, B, O)

extern "C" {
// runtime
void sub_140af1ff0(void* p, u64 size);                              // operator delete(void*, size_t)
void sub_140acf650(void* str);                                       // string::_M_dispose
void sub_140ad2440(void* dst, const void* src);                      // string::_M_assign
void sub_140acf670(void* s, u64 pos, u64 n1, const char* p, u64 n2); // string::_M_replace
void* sub_140ad2550(void* s, u64* cap, u64 old_cap);                 // string::_M_create
void sub_140ad2260(void* s, u64 n);                                  // string::reserve
void sub_140ad2390(void* s, const char* p, u64 n);                   // string::_M_append
void sub_140ad25d0(void* s, u64 pos, u64 len1, const char* p, u64 len2);  // string::_M_mutate
void sub_140ad2730(void* s, char c);                                 // string::push_back
void sub_140ad0ee0(void* s, const char* p);                          // string::append(const char*)
void sub_140ad0f30(void* s, const char* p, u64 n);                   // string::append(const char*, n)
[[noreturn]] void sub_140b99940(const char* msg);                    // __throw_logic_error
[[noreturn]] void sub_140b99a30(const char* msg);                    // __throw_length_error
void sub_140ae79c0(void* ios);                                       // ios_base::ios_base
void sub_140ae7a60(void* ios);                                       // ios_base::~ios_base
void sub_140ae89c0(void* ios, void* sb);                             // basic_ios::init
void sub_140ace190(void* loc);                                       // locale::locale
void sub_140ace280(void* loc);                                       // locale::~locale
void sub_140ae3bf0(void* oss);                                       // ~basic_ostringstream
void* sub_140aeb180(void* os, const char* s, i64 n);                 // __ostream_insert
void* sub_140a8c550(void* os, double v);                             // ostream::_M_insert<double>
void* sub_140a8b4b0(void* os, char c);                               // ostream::put
u64 strlen(const char* s);
void* memcpy(void* d, const void* s, u64 n);
int memcmp(const void* a, const void* b, u64 n);

// SDL2 / Win32 imports
void* SDL_GL_GetCurrentWindow();
int SDL_GetWindowWMInfo(void* window, void* info);
void SDL_RaiseWindow(void* window);
__attribute__((dllimport)) int ShowWindow(void* hwnd, int cmd);
__attribute__((dllimport)) int SetForegroundWindow(void* hwnd);

// original code
void* sub_1405e9310(void* parent, void* name);                       // find child by name
void sub_1405fab70(void* ent, void* pos2);                           // set position
void sub_1405faa00(void* ent, void* size2);                          // set size
void sub_1405f2e60(void* ent, int v);
void* sub_140008d50();                                               // application singleton
void* sub_14030a6a0(void* out_str);
void* sub_1407926c0(void* result, void* a, void* opts);
void sub_14000dda0(void* opts);                                      // options record destructor
void sub_140302bb0();                                                // std::function invoker
void sub_140001770(void* out_str, int v);                            // std::to_string(int)
void* sub_140793310(void* p, u32 id);
char sub_14073eba0(void* p, int v);
void* sub_1400786b0(void* p, u32 net_id);
int sub_14077cc00(void* p, int v);
int sub_1401be3d0(void* p, int v);
u32 sub_1401be5f0(void* p, int v);
u32 sub_1401be680(void* p, int v);
int sub_1401b1640(void* p, int v);
u64 sub_1401b15e0(void* p, int v);
}

namespace gt::ui {

namespace {

using Manager = bool (*)(void* dst, const void* src, int op);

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

struct StrDisposeGuard {  // out-of-line _M_dispose on unwind only
    Str* s;
    ~StrDisposeGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

struct FnHolder {
    void* storage[2];
    Manager mgr;
    void* inv;
};
static_assert(sizeof(FnHolder) == 0x20);

}  // namespace

// ---------------------------------------------------------------------------
// 0x140302bf0
u64 HudLayoutApply(char* self, const char* pos, bool force) {
    // pos: four (x, y) pairs at +0x00, +0x10, +0x20, +0x30 (cached at self+0x1b0..)
    if (F(float, pos, 0) != F(float, self, 0x1b0) || F(float, self, 0x1b4) != F(float, pos, 4)) {
        float x = F(float, pos, 0);
        Str name;
        std::memcpy(name.buf, "MENU", 5);
        name.p = name.buf;
        name.len = 4;
        void* c = sub_1405e9310(F(void*, self, 0x118), &name);
        if (c != nullptr) {
            float v[2] = {x, F(float, pos, 4)};
            sub_1405fab70(c, v);
        }
    }
    if (F(float, pos, 0x10) != F(float, self, 0x1c0) || F(float, self, 0x1c4) != F(float, pos, 0x14)) {
        float x = F(float, pos, 0x10);
        Str name;
        std::memcpy(name.buf, "CHAT", 5);
        name.p = name.buf;
        name.len = 4;
        void* c = sub_1405e9310(F(void*, self, 0x118), &name);
        if (c != nullptr) {
            float v[2] = {x, F(float, pos, 0x14)};
            sub_1405fab70(c, v);
        }
    }
    if (F(float, pos, 0x20) != F(float, self, 0x1d0) || F(float, self, 0x1d4) != F(float, pos, 0x24)) {
        float x = F(float, pos, 0x20);
        Str name;
        std::memcpy(name.buf, "FRIENDS", 8);
        name.p = name.buf;
        name.len = 7;
        void* c = sub_1405e9310(F(void*, self, 0x118), &name);
        if (c != nullptr) {
            float v[2] = {x, F(float, pos, 0x24)};
            sub_1405fab70(c, v);
        }
    }
    float x3 = F(float, pos, 0x30);
    float y3 = F(float, pos, 0x34);
    bool update;
    if (x3 != F(float, self, 0x1e0) || y3 != F(float, self, 0x1e4)) {
        float v[2] = {x3, y3};
        sub_1405fab70(F(void*, self, 0x140), v);
        F(u8, self, 0x190) = 1;
        update = true;
    } else {
        update = force && F(u8, self, 0x190) != 0;
    }
    if (update) {
        void* w = F(void*, self, 0x138);
        if (w != nullptr) {
            char* tex = F(char*, self, 0x150);
            if (tex != nullptr && (F(i32, tex, 0x18) != 2000000000 || F(u64, tex, 0x50) != 0)) {
                u64 p30 = F(u64, pos, 0x30);
                sub_1405fab70(w, &p30);
                char* t = F(char*, self, 0x150);
                float sc = F(float, self, 0x160);
                void* w2 = F(void*, self, 0x138);
                float v[2];
                v[0] = static_cast<float>(F(i32, t, 0x24)) * sc;
                v[1] = static_cast<float>(F(i32, t, 0x28)) * sc;
                sub_1405faa00(w2, v);
                sub_1405f2e60(F(void*, self, 0x138), 3);
                F(u8, self, 0x190) = 0;
            }
        }
    }
    std::memcpy(self + 0x1b0, pos, 0x10);
    std::memcpy(self + 0x1c0, pos + 0x10, 0x10);
    std::memcpy(self + 0x1d0, pos + 0x20, 0x10);
    u64 r = F(u64, pos, 0x30);
    F(u64, self, 0x1e0) = r;
    return r;
}

// ---------------------------------------------------------------------------
// 0x140302f20: builds the options record {2, 1, string, string, std::function}
// and passes it to 0x1407926c0; returns the hidden result.
void* HudOptionsRequest(void* result, void* a2) {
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
    o->fn.storage[0] = nullptr;
    o->fn.storage[1] = nullptr;
    o->fn.mgr = nullptr;
    o->fn.inv = nullptr;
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
                if (n == 1)
                    d->p[0] = tmp.buf[0];
                else
                    std::memcpy(d->p, tmp.buf, n);
            }
            d->p[n] = 0;
            d->len = n;
        }
        tmp.p[0] = 0;
        StrDestroyInline(&tmp);
    }

    char* app = static_cast<char*>(sub_140008d50());
    sub_140ad2440(&o->s2, app + 0x10ec0);
    {
        FnHolder old;
        old.storage[0] = o->fn.storage[0];
        old.storage[1] = o->fn.storage[1];
        old.mgr = o->fn.mgr;
        old.inv = o->fn.inv;
        o->fn.storage[0] = nullptr;
        o->fn.storage[1] = nullptr;
        o->fn.mgr = GB_G(Manager, 0x140c20398);  // 0x1403021f0
        o->fn.inv = reinterpret_cast<void*>(&sub_140302bb0);
        if (old.mgr != nullptr) old.mgr(&old, &old, 3);
    }

    sub_1407926c0(result, a2, o);

    og.p = nullptr;
    if (o->fn.mgr != nullptr) o->fn.mgr(&o->fn, &o->fn, 3);
    StrDestroyInline(&o->s2);
    StrDestroyInline(&o->s1);
    return result;
}

// ---------------------------------------------------------------------------
// Inlined std::ostringstream (GCC __cxx11), 0x180 bytes on the stack.
namespace {

struct OSS {
    u64 os_vptr;         // +0x00
    u64 sb_vptr;         // +0x08
    u64 sb_ptrs[6];      // +0x10 eback gptr egptr pbase pptr epptr
    u64 sb_locale;       // +0x40
    u32 sb_mode;         // +0x48
    u32 pad_4c;
    Str sb_str;          // +0x50
    u64 ios[0x110 / 8];  // +0x70 basic_ios<char>
};
static_assert(offsetof(OSS, sb_locale) == 0x40);
static_assert(offsetof(OSS, sb_str) == 0x50);
static_assert(offsetof(OSS, ios) == 0x70);
static_assert(sizeof(OSS) == 0x180);

struct OssVt {
    u64 oss;
    u64 vtt1;
    u64 vtt2;
};

inline OssVt OssConstruct(OSS* s) {
    OssVt v;
    v.oss = *GB_G(u64*, 0x140d08cf0);
    u64 sbuf = *GB_G(u64*, 0x140d08f30) + 0x10;
    char* ios = reinterpret_cast<char*>(s->ios);
    sub_140ae79c0(ios);
    std::memset(ios + 0xe8, 0, 0x20);
    F(u64, ios, 0xd8) = 0;
    F(u64, ios, 0) = *GB_G(u64*, 0x140d092a0) + 0x10;
    F(u16, ios, 0xe0) = 0;
    u64* vtt = *GB_G(u64**, 0x140d07dd0);
    v.vtt1 = vtt[1];
    v.vtt2 = vtt[2];
    s->os_vptr = v.vtt1;
    F(u64, s, F(i64, v.vtt1, -0x18)) = v.vtt2;
    sub_140ae89c0(ios, nullptr);
    s->os_vptr = v.oss + 0x18;
    s->sb_vptr = sbuf;
    F(u64, ios, 0) = v.oss + 0x40;
    for (int i = 0; i < 6; ++i) s->sb_ptrs[i] = 0;
    sub_140ace190(&s->sb_locale);
    s->sb_mode = 0x10;
    s->sb_str.p = s->sb_str.buf;
    s->sb_vptr = *GB_G(u64*, 0x140d08cc0) + 0x10;
    s->sb_str.buf[0] = 0;
    s->sb_str.len = 0;
    sub_140ae89c0(ios, &s->sb_vptr);
    return v;
}

inline void OssDestroy(OSS* s, const OssVt& v) {
    char* ios = reinterpret_cast<char*>(s->ios);
    s->os_vptr = v.oss + 0x18;
    F(u64, ios, 0) = v.oss + 0x40;
    StrDestroyInline(&s->sb_str);
    s->sb_vptr = *GB_G(u64*, 0x140d08f30) + 0x10;
    sub_140ace280(&s->sb_locale);
    s->os_vptr = v.vtt1;
    F(u64, s, F(i64, v.vtt1, -0x18)) = v.vtt2;
    F(u64, ios, 0) = *GB_G(u64*, 0x140d092a0) + 0x10;
    sub_140ae7a60(ios);
}

struct OssGuard {
    OSS* s;
    ~OssGuard() {
        if (s != nullptr) sub_140ae3bf0(s);
    }
};

// os << c (inlined operator<<(ostream&, char)); returns the stream used next.
inline void* PutChar(void* os, char c) {
    char tmp = c;
    i64 vb = F(i64, F(u64, os, 0), -0x18);
    if (F(u64, os, vb + 0x10) != 0) return sub_140aeb180(os, &tmp, 1);
    sub_140a8b4b0(os, c);
    return os;
}

}  // namespace

// 0x140303340: "[x,y]" of a float pair.
Str* Vec2ToString(Str* result, const float* v) {
    OSS s;
    OssVt vt = OssConstruct(&s);
    OssGuard g{&s};
    F(u64, s.ios, 8) = 9;  // precision
    void* o = PutChar(&s, '[');
    o = sub_140a8c550(o, static_cast<double>(v[0]));
    o = PutChar(o, ',');
    o = sub_140a8c550(o, static_cast<double>(v[1]));
    PutChar(o, ']');
    result->buf[0] = 0;
    result->p = result->buf;
    result->len = 0;
    {
        StrDisposeGuard rg{result};
        u64 pptr = s.sb_ptrs[4];
        if (pptr != 0) {
            u64 eg = s.sb_ptrs[2];
            u64 hi = pptr;
            if (eg >= pptr) hi = eg;
            if (eg == 0) hi = pptr;
            u64 pbase = s.sb_ptrs[3];
            sub_140acf670(result, 0, 0, reinterpret_cast<const char*>(pbase), hi - pbase);
        } else {
            sub_140ad2440(result, &s.sb_str);
        }
        rg.s = nullptr;
    }
    g.s = nullptr;
    OssDestroy(&s, vt);
    return result;
}

// ---------------------------------------------------------------------------
// 0x140303740
namespace {
struct NameValue {
    const char* name;
    i32 value;
    u32 pad;
};
struct NameValueList {
    NameValue* begin;
    u64 count;
};
struct ExpectCtx {
    NameValueList* list;
    Str* out;
};
}  // namespace

void AppendExpectedValue(ExpectCtx* ctx, const char* name, u32 actual) {
    i32 expected = 0;
    NameValue* it = ctx->list->begin;
    NameValue* end = it + ctx->list->count;
    for (; it != end; ++it) {
        const char* nm = it->name;
        Str tmp;
        tmp.p = tmp.buf;
        if (nm == nullptr) sub_140b99940(GB_GP(const char, 0x140c1f570));
        u64 n = strlen(nm);
        bool match;
        if (n > 0xf) {
            u64 cap = n;
            tmp.p = static_cast<char*>(sub_140ad2550(&tmp, &cap, 0));
            tmp.cap = cap;
            memcpy(tmp.p, nm, n);
            tmp.p[cap] = 0;
            tmp.len = cap;
            if (strlen(name) != cap)
                match = false;
            else
                match = cap == 0 || memcmp(tmp.p, name, cap) == 0;
        } else if (n == 1) {
            tmp.len = 1;
            tmp.buf[0] = nm[0];
            tmp.buf[1] = 0;
            if (strlen(name) == 1 && memcmp(tmp.p, name, 1) == 0) {
                match = true;
            } else {
                continue;  // local buffer, nothing to free
            }
        } else if (n != 0) {
            memcpy(tmp.buf, nm, n);
            tmp.p[n] = 0;
            tmp.len = n;
            if (strlen(name) != n)
                match = false;
            else
                match = memcmp(tmp.p, name, n) == 0;
        } else {
            tmp.buf[0] = 0;
            if (strlen(name) != 0) continue;
            match = true;
        }
        StrDestroyInline(&tmp);
        if (match) expected = it->value;
    }
    if (actual == static_cast<u32>(expected)) return;

    Str* out = ctx->out;
    u64 nlen;
    if (out->len != 0) {
        sub_140ad2730(out, ' ');
        out = ctx->out;
        nlen = strlen(name);
        if (0x7ffffffffffffffeull - out->len < nlen) sub_140b99a30(GB_GP(const char, 0x140c1f5a2));
    } else {
        nlen = strlen(name);
    }
    sub_140ad2390(out, name, nlen);
    out = ctx->out;
    {
        u64 sz = out->len;
        u64 cap = (out->p == out->buf) ? 15 : out->cap;
        if (cap < sz + 1) sub_140ad25d0(out, sz, 0, nullptr, 1);
        out->p[sz] = '=';
        out->p[sz + 1] = 0;
        out->len = sz + 1;
    }

    // std::to_string(actual), appended
    const char* digits = GB_GP(const char, 0x140c1f5c8);
    u32 v = actual;
    u32 len;
    if (v <= 9) {
        len = 1;
    } else {
        len = 1;
        u32 t = v;
        for (;;) {
            if (t <= 99) { len += 1; break; }
            if (t <= 999) { len += 2; break; }
            if (t <= 9999) { len += 3; break; }
            u32 d = t / 10000;
            len += 4;
            if (t <= 99999) break;
            t = d;
        }
    }
    Str ds;
    ds.buf[0] = 0;
    ds.len = 0;
    ds.p = ds.buf;
    {
        StrDisposeGuard dg{&ds};
        sub_140ad2260(&ds, len);
        char* p = ds.p;
        if (v > 9) {
            u32 pos = len - 1;
            while (v > 99) {
                u32 num = (v % 100) * 2;
                v /= 100;
                p[pos] = digits[num + 1];
                p[pos - 1] = digits[num];
                pos -= 2;
            }
            if (v > 9) {
                u32 num = v * 2;
                p[1] = digits[num + 1];
                p[0] = digits[num];
            } else {
                p[0] = static_cast<char>(v + '0');
            }
        } else {
            p[0] = static_cast<char>(v + '0');
        }
        ds.p[len] = 0;
        ds.len = len;
        Str* o2 = ctx->out;
        if (0x7ffffffffffffffeull - o2->len < len) sub_140b99a30(GB_GP(const char, 0x140c1f5a2));
        sub_140ad2390(o2, ds.p, len);
        dg.s = nullptr;
    }
    StrDestroyInline(&ds);

    if (expected == 0) return;
    sub_140ad0ee0(ctx->out, GB_GP(const char, 0x140c1f5b7));  // " (expected "
    Str es;
    sub_140001770(&es, expected);
    {
        StrDisposeGuard eg{&es};
        sub_140ad0f30(ctx->out, es.p, es.len);
        eg.s = nullptr;
    }
    sub_140acf650(&es);
    sub_140ad2730(ctx->out, ')');
}

// ---------------------------------------------------------------------------
// 0x140303c40
namespace {

// std::map<int/unsigned, ...> lower_bound on the inlined red-black tree
// (header at hdr, root at hdr+8, node: left +0x10, right +0x18, key +0x20).
inline char* LowerBoundS(char* hdr, char* root, i32 key) {
    char* r = hdr;
    for (char* n = root; n != nullptr;) {
        if (key > F(i32, n, 0x20)) {
            n = F(char*, n, 0x18);
        } else {
            r = n;
            n = F(char*, n, 0x10);
        }
    }
    return r;
}

inline char* LowerBoundU(char* hdr, char* root, u32 key) {
    char* r = hdr;
    for (char* n = root; n != nullptr;) {
        if (F(u32, n, 0x20) < key) {
            n = F(char*, n, 0x18);
        } else {
            r = n;
            n = F(char*, n, 0x10);
        }
    }
    return r;
}

inline bool Bt(u64 mask, u32 idx) { return ((mask >> (idx & 63)) & 1) != 0; }

inline bool Is14or22(u32 v) { return ((v - 14) & 0xfffffff7u) == 0; }

}  // namespace

u32 ClassifyLocalAction(char* s) {
    u32 key;
    u32 edx;
    u8 d94;
    bool di = false;
    char* q;
    char* n;

    if (F(u8, s, 0xd1ed) != 0 && F(u64, s, 0x11100) == F(u64, s, 0x11108)) goto L_f58;
L_c69:
    d94 = F(u8, s, 0xd94);
    if (d94 == 0) goto L_e00;
    if (F(u8, s, 0xd97) == 0) goto L_f30;
    {
        i32 k = F(i32, s, 0xedb8);
        n = LowerBoundS(s + 0xed78, F(char*, s, 0xed80), k);
        if (n == s + 0xed78 || k < F(i32, n, 0x20)) goto L_e60;
    }
    key = F(u32, s, 0xdd0);
    {
        void* p = sub_140793310(s + 0xeb80, key);
        if (p == nullptr) goto L_d35;
        if (sub_14073eba0(p, 4) == 0x6b) goto L_4bb5;
    }
L_d2e:
    key = F(u32, s, 0xdd0);
L_d35:
    if (key == 0xc22 || key == 0x149e) goto L_e30;
    if (key != 0x12d4) goto L_42e0;
    {
        u32 e = F(u32, s, 0xb1c);
        if (e == 0x1f) goto L_45c0;
        if (e != 3) goto L_4b20;
    }
    {
        u64* b = F(u64*, s, 0xbab8);
        if (b != nullptr && *b != 0) goto L_e40;
    }
    q = static_cast<char*>(sub_1400786b0(s + 0xed70, F(u32, s, 0xedb8)));
    if (F(u8, q, 0x2f4) == 0) goto L_e40;
    if (sub_14077cc00(s + 0x4058, 2) == 0) goto L_e40;
    {
        char* root = F(char*, s, 0x3490);
        if (root == nullptr) goto L_e40;
        n = LowerBoundU(s + 0x3488, root, 2);
        if (n == s + 0x3488 || F(u32, n, 0x20) > 2) goto L_e40;
        if (F(u32, s, 0xae4) >= F(u32, n, 0x24)) goto L_e40;
        return 0x11;
    }
L_e00:
    if (F(u8, s, 0xb64) == 0) return 0;
    {
        u32 e = F(u32, s, 0xdc8);
        if (Is14or22(e)) {
            di = e == 0x16;
            d94 = 0;
            goto L_4071;
        }
    }
    return 0;
L_e30:
    if (F(u32, s, 0xb1c) == 3) goto L_4920;
L_e40:
    if (F(u8, s, 0xd94) == 0) goto L_e00;
    if (F(u8, s, 0xd97) == 0) goto L_f30;
L_e60:
    key = F(u32, s, 0xdd0);
    if (key == 0x25a) goto L_4008;
    if (F(u32, s, 0xdb4) == 1) goto L_4200;
    if (F(u8, s, 0xb64) == 0) goto L_ea5;
L_e8c:
    {
        u32 e = F(u32, s, 0xdc8);
        if (Is14or22(e)) {
            di = e == 0x16;
            goto L_4071;
        }
    }
L_e9e:
    key = F(u32, s, 0xdd0);
L_ea5:
    if (key > 0x7ba) goto L_4118;
    if (key > 0x78d) goto L_47a0;
    if (key > 0x5d8) goto L_fc8;
L_ecc:
    if (key > 0x59d) goto L_4900;
    if (key > 0x334) goto L_4aa0;
    if (key > 0x2f7) goto L_48e0;
    if (key == 0x23e) goto L_ret_db4;
    if (key > 0x23e) goto L_4bf8;
    if (key == 0x120) goto L_ret_db4;
L_f0b:
    if (key != 0x1d6) return 0;
L_ret_db4:
    return F(u32, s, 0xdb4);
L_f30:
    if (F(u8, s, 0xb64) == 0) goto L_e9e;
    {
        u32 e = F(u32, s, 0xdc8);
        if (!Is14or22(e)) goto L_e9e;
        di = e == 0x16;
        goto L_4071;
    }
L_f58:
    if (F(u64, s, 0x110c0) != F(u64, s, 0x110c8)) goto L_c69;
    {
        char* root = F(char*, s, 0xed80);
        if (root == nullptr) goto L_c69;
        i32 k = F(i32, s, 0xedb8);
        n = LowerBoundS(s + 0xed78, root, k);
        if (n == s + 0xed78 || F(i32, n, 0x20) > k) goto L_c69;
        if (sub_1401be3d0(s + 0x2220, k) != 5) goto L_c69;
        if (sub_1401be5f0(s + 0x2220, 5) == 0) goto L_c69;
        if (sub_1401be680(s + 0x2220, 5) == 0) goto L_c69;
        return 2;
    }
L_fc8:
    if (key > 0x6f4) goto L_46b0;
    if (key > 0x6c9) goto L_4550;
L_fe2:
    if ((key & 0xfffffffdu) == 0x688) goto L_ret_db4;
    if (key != 0x60e) return 0;
    goto L_ret_db4;
L_4008:
    {
        u32 e = F(u32, s, 0xdb4);
        if (e == 1) goto L_49b0;
        if (e != 2) goto L_4100;
        char* root = F(char*, s, 0x3d10);
        if (root == nullptr) goto L_4100;
        i32 k = F(i32, s, 0xedb8);
        n = LowerBoundS(s + 0x3d08, root, k);
        if (n == s + 0x3d08 || k < F(i32, n, 0x20)) goto L_4100;
        if (F(u8, n, 0x9c) != 9) goto L_4100;
        if (sub_1401b1640(s + 0x2220, k) == 0) return 5;
    }
L_4100:
    if (F(u8, s, 0xb64) != 0) goto L_e8c;
    return 0;
L_4071:
    q = static_cast<char*>(sub_1400786b0(s + 0xed70, F(u32, s, 0xedb8)));
    if (di) goto L_42a8;
    if (F(u8, s, 0xb65) == 0) goto L_4180;
    if (F(u8, q, 0x95) != 0 && F(u32, s, 0xb78) >= F(u32, s, 0x3478)) goto L_4180;
    return 5;
L_4118:
    if (key == 0x11a6) goto L_ret_db4;
    if (key > 0x11a6) goto L_41b0;
L_412b:
    if (key == 0xb34) goto L_ret_db4;
L_4138:
    if (key > 0xb34) goto L_4510;
    if (key > 0x8ac) goto L_4c2a;
    if (key <= 0x8a5) return 0;
    if (Bt(0x45, key - 0x8a6)) goto L_ret_db4;
    return 0;
L_4180:
    if (d94 != 0) goto L_e9e;
    return 0;
L_418e:
    if (F(u8, s, 0xb64) != 0) goto L_e8c;
    if (key == 0x11a6) goto L_ret_db4;
    if (key < 0x11a6) goto L_4510;
L_41b0:
    if (key > 0x1384) goto L_4ac9;
    if (key > 0x1351) goto L_45a0;
    if (key == 0x12d4) goto L_ret_db4;
    if (key > 0x12d4) goto L_4c68;
    if (key == 0x11b8) goto L_ret_db4;
    if (key != 0x1236) return 0;
    goto L_ret_db4;
L_4200:
    if (key == 0x688) { edx = 0x46; goto L_4235; }
    if (key == 0x5a2) { edx = 0x3a; goto L_4235; }
    if (key == 0xc8e) { edx = 0x3b; goto L_4235; }
    if (key != 0x5a4) goto L_4ab2;
    edx = 0x3b;
L_4235:
    if (sub_14077cc00(s + 0x4058, static_cast<int>(edx)) == 0) goto L_4660;
    {
        char* root = F(char*, s, 0x3490);
        if (root == nullptr) goto L_4660;
        n = LowerBoundU(s + 0x3488, root, edx);
        if (n == s + 0x3488 || edx < F(u32, n, 0x20)) goto L_4660;
        if (F(u32, n, 0x24) == 0) goto L_4660;
        q = static_cast<char*>(sub_1400786b0(s + 0xed70, F(u32, s, 0xedb8)));
        if (!(F(float, q, 0xd0) > 0.0f)) goto L_4660;
        if (F(u32, s, 0xdd8) != 0x798) return 2;
        if (sub_14077cc00(s + 0x4058, 0x66) == 0) goto L_4660;
        n = LowerBoundU(s + 0x3488, root, 0x66);
        if (n == s + 0x3488 || F(u32, n, 0x20) > 0x66) goto L_4660;
        if (F(u32, n, 0x24) != 0) return 2;
    }
L_4660:
    if (F(u8, s, 0xb64) != 0) goto L_e8c;
    if (key > 0x7ba) goto L_4570;
    if (key > 0x78d) goto L_ret_db4;
    if (key <= 0x5d8) goto L_ecc;
    if (key <= 0x6f4) goto L_fe2;
    key = 0x72c;  // the original materialises the only key reaching here
L_46b0:
    {
        u32 idx = key - 0x71e;
        if (idx > 0xe) return 0;
        if (Bt(0x4005, idx)) goto L_ret_db4;
        return 0;
    }
L_42a8:
    {
        float x = F(float, s, 0xb68);
        float c = GB_G(float, 0x140c203a0);
        float v = F(float, q, 0x28);
        float lo = x - c;
        if (lo > v) return 2;
        float hi = x + c;
        if (!(v > hi)) goto L_4180;
        return 2;
    }
L_42e0:
    if (((key - 0x78e) & 0xfffffffdu) != 0) goto L_43bd;
    if (F(u32, s, 0xb1c) != 3) goto L_e40;
    {
        u64* b = F(u64*, s, 0xbab8);
        if (b != nullptr && *b != 0) goto L_e40;
    }
    q = static_cast<char*>(sub_1400786b0(s + 0xed70, F(u32, s, 0xedb8)));
    if (F(u8, q, 0x2f4) == 0) goto L_e40;
    {
        u32 e = F(u32, s, 0xdd4);
        u32 id;
        if (e == 0 || F(u32, s, 0xb18) <= 2)
            id = (key != 0x78e ? 1u : 0u) + 0x63;
        else
            id = (e != 0x78e ? 1u : 0u) + 0x63;
        if (sub_14077cc00(s + 0x4058, static_cast<int>(id)) == 0) goto L_e40;
        char* root = F(char*, s, 0x3490);
        if (root == nullptr) goto L_e40;
        n = LowerBoundU(s + 0x3488, root, id);
        if (n == s + 0x3488 || id < F(u32, n, 0x20)) goto L_e40;
        if (F(u32, s, 0xb28) >= F(u32, n, 0x24)) goto L_e40;
        return 0xd;
    }
L_43bd:
    if (key != 0x68a) goto L_4468;
L_43ca:
    if (F(u32, s, 0xb1c) != 3) goto L_e40;
    {
        u64* b = F(u64*, s, 0xbab8);
        if (b != nullptr && *b != 0) goto L_e40;
    }
    q = static_cast<char*>(sub_1400786b0(s + 0xed70, F(u32, s, 0xedb8)));
    if (F(u8, q, 0x2f4) == 0) goto L_e40;
    if (sub_14077cc00(s + 0x4058, 0x2b) == 0) goto L_e40;
    {
        char* root = F(char*, s, 0x3490);
        if (root == nullptr) goto L_e40;
        n = LowerBoundU(s + 0x3488, root, 0x2b);
        if (n == s + 0x3488 || F(u32, n, 0x20) > 0x2b) goto L_e40;
        if (F(u32, s, 0xb28) >= F(u32, n, 0x24)) goto L_e40;
        return 0xd;
    }
L_4468:
    if (key == 0xc20) goto L_43ca;
    di = key == 0xc28;
    if (key != 0x48e && !di) goto L_4f30;
    if (F(u32, s, 0xb1c) != 3) goto L_e40;
    {
        u64* b = F(u64*, s, 0xbab8);
        if (b != nullptr && *b != 0) goto L_e40;
    }
    q = static_cast<char*>(sub_1400786b0(s + 0xed70, F(u32, s, 0xedb8)));
    if (F(u8, q, 0x2f4) == 0) goto L_e40;
    {
        u32 want = di ? 1u : 0u;
        for (char* p = s + 0x4130; p != s + 0xb130; p += 0x38) {
            if (F(u32, p, 0) == 0x33 && F(u32, p, 0x2c) == want) return 2;
        }
        goto L_e40;
    }
L_4510:
    if (key > 0xc2e) goto L_4c49;
L_451d:
    if (key <= 0xc03) return 0;
    if (Bt(0x40010000001ull, key - 0xc04)) goto L_ret_db4;
    return 0;
L_4550:
    if (!Bt(0x40001100001ull, key - 0x6ca)) return 0;
    goto L_ret_db4;
L_4570:
    if (key <= 0x11a6) goto L_412b;
    if (key > 0x1384) goto L_ret_db4;
    if (key <= 0x1351) goto L_ret_db4;
L_45a0:
    if (!Bt(0x4140000000401ull, key - 0x1352)) return 0;
    goto L_ret_db4;
L_45c0:
    {
        u64* b = F(u64*, s, 0xbab8);
        if (b != nullptr && *b != 0) goto L_e40;
    }
    {
        i32 k = F(i32, s, 0xedb8);
        q = static_cast<char*>(sub_1400786b0(s + 0xed70, static_cast<u32>(k)));
        if (F(u8, q, 0x2f4) == 0) goto L_e40;
        char* root = F(char*, s, 0x35b8);
        if (root == nullptr) goto L_e40;
        n = LowerBoundS(s + 0x35b0, root, k);
        if (n == s + 0x35b0 || k < F(i32, n, 0x20)) goto L_e40;
        if (F(u32, s, 0xad0) >= F(u32, n, 0x2c)) goto L_e40;
        char* root2 = F(char*, s, 0x3490);
        if (root2 == nullptr) goto L_e40;
        n = LowerBoundU(s + 0x3488, root2, 2);
        if (n == s + 0x3488 || F(u32, n, 0x20) > 2) goto L_e40;
        if (F(u32, s, 0xad8) >= F(u32, n, 0x24)) goto L_e40;
        return 0x13;
    }
L_473a:
    if (key == 0xc2e) goto L_4abf;
    if (key > 0xc2e) goto L_4e40;
    if (key == 0x966) { edx = 0x11; goto L_4235; }
    if (key > 0x966) goto L_4e8b;
    edx = 0x66;
    if (key == 0x798) goto L_4235;
    if (key == 0x8a6) goto L_4abf;
    if (F(u8, s, 0xb64) != 0) goto L_e8c;
    if (key > 0x7ba) goto L_4138;
L_47a0:
    if (!Bt(0x101000100415ull, key - 0x78e)) return 0;
    goto L_ret_db4;
L_4877:
    if (key == 0x334) { edx = 0x20; goto L_4235; }
    if (key == 0x498) { edx = 0x2b; goto L_4235; }
    edx = 0x1c;
    if (key == 0x32e) goto L_4235;
    if (F(u8, s, 0xb64) != 0) goto L_e8c;
    if (key > 0x5d8) goto L_fc8;
    if (key > 0x59d) goto L_4900;
    if (key > 0x334) return 0;
L_48e0:
    if (!Bt(0x1040000100000001ull, key - 0x2f8)) return 0;
    goto L_ret_db4;
L_4900:
    if (!Bt(0x400000000000051ull, key - 0x59e)) return 0;
    goto L_ret_db4;
L_4920:
    {
        u64* b = F(u64*, s, 0xbab8);
        if (b != nullptr && *b != 0) goto L_e40;
    }
    q = static_cast<char*>(sub_1400786b0(s + 0xed70, F(u32, s, 0xedb8)));
    if (F(u8, q, 0x2f4) == 0) goto L_e40;
    if (key == 0xc22) goto L_4de3;
    if (sub_1401be5f0(s + 0x2220, 0x24) == 0) goto L_e40;
    if (F(u32, s, 0xb28) >= sub_1401be680(s + 0x2220, 0x24)) goto L_e40;
    return 0x12;
L_49b0:
    {
        char* root = F(char*, s, 0x3d10);
        if (root == nullptr) goto L_4a10;
        i32 k = F(i32, s, 0xedb8);
        n = LowerBoundS(s + 0x3d08, root, k);
        if (n == s + 0x3d08 || k < F(i32, n, 0x20)) goto L_4a10;
        if (F(u8, n, 0x9c) != 8) goto L_4a10;
        if ((sub_1401b15e0(s + 0x2220, k) >> 32) == 0) goto L_4a10;
        return 2;
    }
L_4a10:
    if (key == 0x135c || key == 0x59e) { edx = 0x12; goto L_4235; }
    if (key == 0x120 || key == 0x5ee) { edx = 8; goto L_4235; }
    if (key == 0x78e) { edx = 0x62; goto L_4235; }
    if (key > 0x78e) goto L_473a;
    if (key == 0x318) { edx = 0x11; goto L_4235; }
    if (key > 0x318) goto L_4877;
    if (key == 0x240) { edx = 0x14; goto L_4235; }
    if (key > 0x240) goto L_4ed5;
    if (key == 0x1d6) { edx = 0x11; goto L_4235; }
    if (key == 0x23e) { edx = 8; goto L_4235; }
    if (F(u8, s, 0xb64) != 0) goto L_e8c;
    if (key != 0x23f) goto L_f0b;
    return 0;
L_4aa0:
    if (key != 0x498) return 0;
    goto L_ret_db4;
L_4ab2:
    if (key != 0x72c) goto L_4a10;
L_4abf:
    edx = 0x5d;
    goto L_4235;
L_4ac9:
    if (key == 0x1394) goto L_ret_db4;
    if (key != 0x145c) return 0;
    goto L_ret_db4;
L_4b20:
    if (F(u32, s, 0xb1c) != 4) goto L_e40;
    {
        u64* b = F(u64*, s, 0xbab8);
        if (b != nullptr && *b != 0) goto L_e40;
    }
    q = static_cast<char*>(sub_1400786b0(s + 0xed70, F(u32, s, 0xedb8)));
    if (F(u8, q, 0x2f4) != 0) goto L_e40;
    if (sub_14077cc00(s + 0x4058, 0x2b) == 0) goto L_e40;
    {
        char* root = F(char*, s, 0x3490);
        if (root == nullptr) goto L_e40;
        n = LowerBoundU(s + 0x3488, root, 0x2b);
        if (n == s + 0x3488 || F(u32, n, 0x20) > 0x2b) goto L_e40;
        if (F(u32, s, 0xb28) >= F(u32, n, 0x24)) goto L_e40;
        return 0xd;
    }
L_4bb5:
    q = static_cast<char*>(sub_1400786b0(s + 0xed70, F(u32, s, 0xedb8)));
    {
        u32 e = F(u32, s, 0xdc8);
        if (e == 4) {
            if (!(F(float, q, 0xd0) > 0.0f)) goto L_d2e;
            return 2;
        }
        if (e != 6) goto L_d2e;
        if (F(u8, q, 0x2c9) != 0) goto L_d2e;
        return 5;
    }
L_4bf8:
    if (key == 0x240) goto L_ret_db4;
L_4c05:
    if (key == 0x2c6) goto L_ret_db4;
    return 0;
L_4c2a:
    if (key == 0x966) goto L_ret_db4;
L_4c37:
    if (key != 0xa0e) return 0;
    goto L_ret_db4;
L_4c49:
    if (key == 0x1038) goto L_ret_db4;
    if (key != 0x10a6) return 0;
    goto L_ret_db4;
L_4c68:
    if (key != 0x1310) return 0;
    goto L_ret_db4;
L_4de3:
    if (sub_14077cc00(s + 0x4058, 0x6a) == 0) goto L_e40;
    {
        char* root = F(char*, s, 0x3490);
        if (root == nullptr) goto L_e40;
        n = LowerBoundU(s + 0x3488, root, 0x6a);
        if (n == s + 0x3488 || F(u32, n, 0x20) > 0x6a) goto L_e40;
        if (F(u32, s, 0xb28) >= F(u32, n, 0x24)) goto L_e40;
        return 0x12;
    }
L_4e40:
    if ((key & 0xffffffefu) == 0x1384 || key == 0x12d4) {
        edx = 0xe7;
        goto L_4235;
    }
    goto L_418e;
L_4e8b:
    if (key == 0xb34) goto L_4abf;
    if (F(u8, s, 0xb64) != 0) goto L_e8c;
    if (key > 0xb34) goto L_451d;
    goto L_4c37;
L_4ed5:
    edx = 0x18;
    if (key == 0x2c6) goto L_4235;
    if (F(u8, s, 0xb64) != 0) goto L_e8c;
    if (key <= 0x2f7) goto L_4c05;
    goto L_48e0;
L_4f30:
    if (key != 0x1456) goto L_e40;
    q = static_cast<char*>(sub_1400786b0(s + 0xed70, F(u32, s, 0xedb8)));
    if (F(u32, s, 0xdb4) == 1) {
        if (F(u8, q, 0x2c9) == 0 && sub_1401be5f0(s + 0x2220, 0x21) != 0 &&
            sub_1401be680(s + 0x2220, 0x21) != 0)
            return 2;
    }
    if (F(u32, s, 0xdc8) != 0xe) goto L_e40;
    if (sub_1401be5f0(s + 0x2220, 0x22) == 0) goto L_e40;
    if (F(u32, s, 0xb70) >= sub_1401be680(s + 0x2220, 0x22)) goto L_e40;
    return 5;
}

// ---------------------------------------------------------------------------
// 0x140304ff0: destroys seven consecutive std::function<> members (reverse order).
void DestroyFunctions7(FnHolder* f) {
    for (int i = 6; i >= 0; --i) {
        if (f[i].mgr != nullptr) f[i].mgr(&f[i], &f[i], 3);
    }
}

// ---------------------------------------------------------------------------
// 0x1403050c0: window_foreground
bool WindowForeground() {
    void* win = SDL_GL_GetCurrentWindow();
    if (win == nullptr) return false;
    struct alignas(16) WmInfo {
        u32 version;    // SDL_version {2, 32, 10}
        u32 subsystem;  // +0x04
        void* hwnd;     // +0x08
        u8 rest[0x38];
    } info;
    std::memset(&info, 0, sizeof(info));
    info.version = 0xa2002;
    bool r;
    if (SDL_GetWindowWMInfo(win, &info) != 0 && info.subsystem == 1) {
        ShowWindow(info.hwnd, 9);
        r = SetForegroundWindow(info.hwnd) != 0;
    } else {
        r = false;
    }
    SDL_RaiseWindow(win);
    return r;
}

}  // namespace gt::ui

GB_HOOK(0x140302bf0, gt::ui::HudLayoutApply)
GB_HOOK(0x140302f20, gt::ui::HudOptionsRequest)
GB_HOOK(0x140303340, gt::ui::Vec2ToString)
GB_HOOK(0x140303740, gt::ui::AppendExpectedValue)
GB_HOOK(0x140303c40, gt::ui::ClassifyLocalAction)
GB_HOOK(0x140304ff0, gt::ui::DestroyFunctions7)
GB_HOOK(0x1403050c0, gt::ui::WindowForeground)
