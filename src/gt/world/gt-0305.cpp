// Batch gt-0305 (index 304): gt-app functions 0x140470710..0x14047a300
// (menus / HUD / chat helpers and world text-label rendering).
//
// Text labels: 0xe0-byte elements (gt::b304::TextLabel) holding a box
// (x, y, w, h doubles at +8..+0x20), colour at +0x80, mode at +0x98 and two
// std::strings at +0xa0 / +0xc0.  Fonts come from sub_14062d8d0(flag,
// app + 0x2c0); sub_1405c79c0 measures, sub_1405cbd50 draws a shadow pass,
// sub_1405cae20 / sub_1405c8e10 draw the text.  App byte +0x9f0 is a
// render flag that is cleared around some draws and restored afterwards
// (also on unwind).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_304_types.hpp"

using gt::b304::DequeImpl;
using gt::b304::GlyphBuffer;
using gt::b304::RectD;
using gt::b304::RectF;
using gt::b304::SsoString;
using gt::b304::TextLabel;

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                     // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                             // operator new(size_t)
char* sub_140ad2550(SsoString* self, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void sub_140acf650(SsoString* self);                                 // string::_M_dispose
void* sub_140af2120(std::uint64_t size);                             // __cxa_allocate_exception
void sub_140af2410(void* e);                                         // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);      // __cxa_throw
void sub_140abd5c0(void* self, const void* what);                    // std::runtime_error ctor
void sub_140abd840(void* self);                                      // std::runtime_error dtor
void* memcpy(void* dst, const void* src, std::size_t n);
int memcmp(const void* a, const void* b, std::size_t n);
double round(double x);

void* sub_140008d50();                                               // app singleton
void* sub_14062d8d0(std::int32_t flag, void* table);                 // font by flag
void* sub_14062d950(void* table);                                    // default font
std::uint64_t sub_1405c79c0(void* font, RectF* out, const char* text, std::uint32_t len, float scale);
std::uint64_t sub_1405cbd50(void* font, float x, float y, const SsoString* text, float scale,
                            std::uint32_t color, std::uint64_t a7, std::uint64_t a8);
std::uint64_t sub_1405cae20(void* font, float x, float y, const SsoString* text, float scale,
                            std::uint32_t color, std::uint64_t a7, std::uint64_t a8);
std::uint64_t sub_1405c8e10(void* font, float x, float y, const SsoString* text, float scale, void* out);
void sub_1405c8140(RectF* out, void* font, const SsoString* text, float scale);
void sub_1405df550(GlyphBuffer* self);                               // glyph buffer base ctor
void sub_1405d8ff0(GlyphBuffer* self);                               // glyph buffer base dtor
void* sub_1405d58c0(void* cache, SsoString* name, std::int32_t flag); // texture lookup
void sub_1405d4650(void* tex, float x, float y, const float* scale, std::int32_t a5,
                   std::uint32_t color, std::int32_t a7, const float* pos, std::uint64_t a9);
void sub_1405e3160();

void sub_14046a080(SsoString* out, float v);                         // float -> string
void sub_14046a250(SsoString* out, std::uint64_t v);
std::uint64_t sub_140001db0(void* variant);
std::uint8_t* sub_1400f8230(void* variant);                          // -> float[4]
SsoString* sub_140acf670(SsoString* self, std::uint64_t pos, std::uint64_t n1, const char* s,
                         std::uint64_t n2);                          // string::_M_replace
SsoString* sub_140ad0ee0(SsoString* self, const char* s);            // string::append(const char*)
void sub_140ad27c0(SsoString* dst, SsoString* src);                  // string(string&&)
void sub_140075c40(SsoString* dst, const char* s, void* alloc);      // string(const char*, alloc)
SsoString* sub_140085a30(SsoString* result, const char* lhs, const SsoString* rhs);  // const char* + string
SsoString* sub_140077ea0(SsoString* result, SsoString* lhs, const SsoString* rhs);   // string&& + string
int sub_1409d5840(char* buf, std::uint64_t n, const char* fmt, ...); // snprintf
void sub_1400883a0(SsoString* self, const char* s, std::uint64_t n); // string::_M_construct<true>
void* sub_140aeb180(void* os, const char* s, std::int64_t n);       // std::__ostream_insert
void* sub_140a8b4b0(void* os, char c);                               // ostream::put
void sub_140ae8be0(void* ios, std::uint32_t state);                  // basic_ios::clear
void* sub_140a8cca0(void* os, std::uint32_t v);                      // ostream::operator<<
void* sub_140a8db10(void* os, std::uint32_t v);                      // ostream::operator<<
std::uint64_t strlen(const char* s);
std::int32_t sub_140af2500(std::uint8_t* g);                         // __cxa_guard_acquire
void sub_140af2630(std::uint8_t* g);                                 // __cxa_guard_release
const char* getenv(const char* name);
void sub_140ac0260(void* self, const char* path, std::uint32_t mode); // ofstream(const char*, openmode)
void sub_140ac0ba0(void* self);                                      // ~ofstream
void sub_140ae3230(void* self);                                      // ostringstream()
void sub_140ae3bf0(void* self);                                      // ~ostringstream
void* sub_140aef170(void* os, char c);                               // operator<<(ostream&, char)
void sub_140a3c310(SsoString* out, const void* sbuf);                // stringbuf::str()
void sub_140001770(SsoString* out, std::uint32_t v);                 // to_string(unsigned)
std::int32_t sub_1405c3b10();
std::uint8_t sub_140621c50();
void* memset(void* dst, int c, std::size_t n);
void sub_1409e16d0(double x, double* s, double* c);                  // sincos
std::uint8_t sub_1405e0f60();
std::uint8_t sub_1405e1e60();
void* sub_14062d9c0(void* table);                                    // label font
std::uint64_t sub_140a3aed0(const SsoString* self, char c, std::uint64_t pos);  // string::rfind(char)
void sub_140088440(SsoString* self, const char* b, const char* e, std::uint64_t tag);  // _M_construct(beg, end)
void sub_140ad2440(SsoString* self, const SsoString* other);         // string::_M_assign
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);               // std::__throw_out_of_range_fmt
void sub_140470c90(void* os, const char* prefix, const char* name, std::uint8_t* obj,
                   std::uint64_t* a5, SsoString* path, std::int32_t a7);
}

extern "C" __declspec(dllimport) void __stdcall glGetIntegerv(unsigned int pname, int* params);
extern "C" __declspec(dllimport) void __stdcall glReadPixels(int x, int y, int w, int h, unsigned int fmt,
                                                  unsigned int type, void* pixels);

namespace gt::world {

namespace {

inline std::uint32_t Rol8Bswap(std::uint32_t v) {
    v = __builtin_bswap32(v);
    return (v << 8) | (v >> 24);
}

// Restores the app render flag byte (+0x9f0) on scope exit (normal or unwind).
struct RenderFlagRestore {
    std::uint8_t* app;
    std::uint8_t saved;
    ~RenderFlagRestore() { app[0x9f0] = saved; }
};

// _M_dispose of a string on unwind only (the normal path frees inline).
struct DisposeOnUnwind {
    SsoString* s;
    bool armed;
    ~DisposeOnUnwind() {
        if (armed) sub_140acf650(s);
    }
};

// Copy of one std::string as the inlined libstdc++ _M_construct does it.
void CopyString(SsoString* dst, const SsoString* src) {
    std::uint64_t tmp = src->length;
    char* d = dst->local;
    dst->data = d;
    const char* s = src->data;
    std::uint64_t n;
    if (tmp <= 0xf) {
        n = tmp + 1;
        if (tmp == 0) {
            *d = *s;
            dst->length = tmp;
            return;
        }
    } else {
        d = sub_140ad2550(dst, &tmp, 0);
        dst->data = d;
        dst->capacity = tmp;
        if (tmp == 0) {
            *d = *s;
            dst->length = tmp;
            return;
        }
        n = tmp + 1;
        if (n == 0) {
            dst->length = ~0ull;
            return;
        }
    }
    memcpy(d, s, n);
    dst->length = tmp;
}

}  // namespace

namespace {

// Owned std::string temporary: the initialiser runs inside the constructor
// so a throwing initialiser leaves nothing to destroy; destruction calls the
// original _M_dispose (as the original does on both paths).
struct OwnedStr {
    SsoString s;
    template <class F>
    explicit OwnedStr(F init) { init(&s); }
    ~OwnedStr() { sub_140acf650(&s); }
    OwnedStr(const OwnedStr&) = delete;
    OwnedStr& operator=(const OwnedStr&) = delete;
};

// Inlined std::string move construction from *src (src left empty).
void MoveString(SsoString* dst, SsoString* src) {
    dst->data = dst->local;
    std::uint64_t len;
    if (src->data == src->local) {
        std::uint32_t n = static_cast<std::uint32_t>(src->length + 1) & 0x3f;
        if (n != 0) {
            std::uint32_t i = 0;
            do {
                dst->local[i] = src->local[i];
                ++i;
            } while (i < n);
        }
        len = src->length;
    } else {
        dst->data = src->data;
        dst->capacity = src->capacity;
        len = src->length;
    }
    src->data = src->local;
    src->local[0] = 0;
    src->length = 0;
    dst->length = len;
}

// Inlined `os << (const char*)s`.
void WriteCStr(void* os, const char* s) {
    if (s != nullptr) {
        sub_140aeb180(os, s, static_cast<std::int64_t>(strlen(s)));
    } else {
        std::uint8_t* ios = static_cast<std::uint8_t*>(os) +
                            *reinterpret_cast<const std::int64_t*>(*static_cast<std::uint8_t**>(os) - 0x18);
        sub_140ae8be0(ios, *reinterpret_cast<const std::uint32_t*>(ios + 0x20) | 1u);
    }
}

// Inlined `os << (char)c`: width() != 0 -> __ostream_insert, else put().
void* PutChar(void* os, char c) {
    char ch = c;
    std::int64_t off = *reinterpret_cast<const std::int64_t*>(*static_cast<std::uint8_t**>(os) - 0x18);
    if (*reinterpret_cast<const std::int64_t*>(static_cast<std::uint8_t*>(os) + off + 0x10) != 0)
        return sub_140aeb180(os, &ch, 1);
    sub_140a8b4b0(os, c);
    return os;
}

}  // namespace

// 0x140470710: tagged textual form of a variant value: "-" (null), "f<float>",
// "s<string>", "v<vec2>", "u<uint>", "r<a>,<b>,<c>,<d>", "i<int>", "?".
SsoString* VariantToTaggedString(SsoString* result, std::uint32_t* var) {
    char dummy_alloc;
    if (var == nullptr) {
        sub_140075c40(result, GB_GP(const char, 0x140c5eb4b), &dummy_alloc);  // "-"
        return result;
    }
    std::uint8_t* vb = reinterpret_cast<std::uint8_t*>(var);
    switch (*var) {
    case 1: {  // float
        OwnedStr t([&](SsoString* p) { sub_14046a080(p, *reinterpret_cast<const float*>(vb + 0x10)); });
        SsoString* r = sub_140acf670(&t.s, 0, 0, GB_GP(const char, 0x140c5eb4d), 1);  // "f"
        sub_140ad27c0(result, r);
        return result;
    }
    case 2:  // string
        sub_140085a30(result, GB_GP(const char, 0x140c5eb59),  // "s"
                      reinterpret_cast<const SsoString*>(vb + 0x20));
        return result;
    case 3: {  // vec2
        std::uint64_t v = sub_140001db0(var);
        OwnedStr t([&](SsoString* p) { sub_14046a250(p, v); });
        SsoString* r = sub_140acf670(&t.s, 0, 0, GB_GP(const char, 0x140c5eb4f), 1);  // "v"
        sub_140ad27c0(result, r);
        return result;
    }
    case 5:
    case 9: {  // uint / int
        const char* fmt = (*var == 5) ? GB_GP(const char, 0x140c5eb51)   // "u%u"
                                      : GB_GP(const char, 0x140c5eb55);  // "i%d"
        char buf[0x20];
        sub_1409d5840(buf, 0x18, fmt, *reinterpret_cast<const std::uint32_t*>(vb + 0x10));
        sub_140075c40(result, buf, &dummy_alloc);
        return result;
    }
    case 8: {  // rect (four floats)
        const float* v = reinterpret_cast<const float*>(sub_1400f8230(var));
        float f2 = v[2];
        float f3 = v[3];
        float f0 = v[0];
        float f1 = v[1];
        const char* comma = GB_GP(const char, 0x140c5b013);  // ","
        OwnedStr s30([&](SsoString* p) { sub_14046a080(p, f3); });
        OwnedStr s90([&](SsoString* p) { sub_14046a080(p, f2); });
        OwnedStr sf0([&](SsoString* p) { sub_14046a080(p, f1); });
        OwnedStr s150([&](SsoString* p) { sub_14046a080(p, f0); });
        OwnedStr s130([&](SsoString* p) {
            MoveString(p, sub_140acf670(&s150.s, 0, 0, GB_GP(const char, 0x140c5eb5b), 1));  // "r"
        });
        OwnedStr s110([&](SsoString* p) { MoveString(p, sub_140ad0ee0(&s130.s, comma)); });
        OwnedStr sd0([&](SsoString* p) { sub_140077ea0(p, &s110.s, &sf0.s); });
        OwnedStr sb0([&](SsoString* p) { MoveString(p, sub_140ad0ee0(&sd0.s, comma)); });
        OwnedStr s70([&](SsoString* p) { sub_140077ea0(p, &sb0.s, &s90.s); });
        OwnedStr s50([&](SsoString* p) { sub_140ad27c0(p, sub_140ad0ee0(&s70.s, comma)); });
        sub_140077ea0(result, &s50.s, &s30.s);
        return result;
    }
    default:
        sub_140075c40(result, GB_GP(const char, 0x140c5eb5d), &dummy_alloc);  // "?"
        return result;
    }
}

// 0x1404720b0: one line of the GUI state dump: "R\t<prefix>\t<name>\tabsent\n"
// when the widget is missing, otherwise 0x140470c90 with the widget's path
// prefixed by "/".
void DumpWidgetEntry(void* os, const char* prefix, const char* name, std::uint8_t* widget,
                     const std::uint64_t* a5) {
    if (widget == nullptr) {
        sub_140aeb180(os, GB_GP(const char, 0x140c5ec6a), 2);  // "R\t"
        WriteCStr(os, prefix);
        void* o = PutChar(os, '\t');
        sub_140aeb180(o, name, static_cast<std::int64_t>(strlen(name)));
        sub_140aeb180(o, GB_GP(const char, 0x140c5ec6d), 8);  // "\tabsent\n"
        return;
    }
    OwnedStr s70([&](SsoString* p) {
        p->data = p->local;
        sub_1400883a0(p, *reinterpret_cast<const char* const*>(widget + 0x28),
                      *reinterpret_cast<const std::uint64_t*>(widget + 0x30));
    });
    OwnedStr s50([&](SsoString* p) {
        MoveString(p, sub_140acf670(&s70.s, 0, 0, GB_GP(const char, 0x140c5af42), 1));  // "/"
    });
    std::uint64_t tmp = *a5;
    sub_140470c90(os, prefix, name, widget, &tmp, &s50.s, 0);
}

// 0x140472300: dump the GUI state of the main HUD objects to the global
// log stream (std::ostream at 0x140defa00).
void DumpGuiState(std::uint8_t** app, const char* prefix) {
    void* os = GB_GP(void, 0x140defa00);
    sub_140aeb180(os, GB_GP(const char, 0x140c5ec76), 2);  // "S\t"
    WriteCStr(os, prefix);
    void* o = PutChar(os, '\t');
    o = sub_140a8cca0(o, *reinterpret_cast<const std::uint32_t*>(*app + 0x1cc));
    PutChar(o, '\n');
    std::uint64_t z;
    z = 0;
    DumpWidgetEntry(os, prefix, GB_GP(const char, 0x140c5ec79),  // "touch"
                    *reinterpret_cast<std::uint8_t**>(*app + 0xc698), &z);
    z = 0;
    DumpWidgetEntry(os, prefix, GB_GP(const char, 0x140c5ec7f),  // "inventory"
                    *reinterpret_cast<std::uint8_t**>(*app + 0xc298), &z);
    z = 0;
    DumpWidgetEntry(os, prefix, GB_GP(const char, 0x140c5ec89),  // "hud"
                    *reinterpret_cast<std::uint8_t**>(*app + 0xc890), &z);
    z = 0;
    DumpWidgetEntry(os, prefix, GB_GP(const char, 0x140c5ec8d),  // "console"
                    *reinterpret_cast<std::uint8_t**>(*app + 0xe640), &z);
    z = 0;
    DumpWidgetEntry(os, prefix, GB_GP(const char, 0x140c5ec95),  // "chat"
                    *reinterpret_cast<std::uint8_t**>(*app + 0xc898), &z);
    std::uint32_t v_c8d4 = *reinterpret_cast<const std::uint32_t*>(*app + 0xc8d4);
    sub_140aeb180(os, GB_GP(const char, 0x140c5ec9a), 2);  // "G\t"
    WriteCStr(os, prefix);
    o = PutChar(os, '\t');
    o = sub_140a8db10(o, *reinterpret_cast<const std::uint32_t*>(*app + 0xc8d0));
    o = PutChar(o, '\t');
    o = sub_140a8cca0(o, v_c8d4);
    PutChar(o, '\n');
}

// 0x140473560: periodic HUD rectangle log (enabled by the GT_HUD_RECT_LOG
// environment variable, appends to that file).  Writes the screen/HUD state
// lines and the pending O/I text buffers, then clears the O buffer.
void HudRectLogTick(std::uint8_t* app) {
    std::uint8_t& guard = GB_G(std::uint8_t, 0x140def920);
    const char*& path = GB_G(const char*, 0x140def918);
    if (guard == 0) {
        if (sub_140af2500(&guard) != 0) {
            path = getenv(GB_GP(const char, 0x140c5b015));  // "GT_HUD_RECT_LOG"
            sub_140af2630(&guard);
        }
    }
    SsoString& obuf = GB_G(SsoString, 0x140def8c0);
    if (path == nullptr || *reinterpret_cast<void* const*>(app + 0xc890) == nullptr) {
        obuf.data[0] = 0;
        obuf.length = 0;
        return;
    }
    std::uint32_t& start = GB_G(std::uint32_t, 0x140def914);
    std::uint32_t& count = GB_G(std::uint32_t, 0x140def910);
    std::uint32_t now = *reinterpret_cast<const std::uint32_t*>(app + 0x1cc);
    if (start == 0) {
        start = now;
        return;
    }
    if (count > 2 || now - start < GB_GP(const std::uint32_t, 0x140c5fa18)[count]) {
        obuf.data[0] = 0;
        obuf.length = 0;
        return;
    }

    alignas(16) std::uint8_t file_raw[0x1e8];
    sub_140ac0260(file_raw, path, 1);
    struct FileDtor {
        void* f;
        ~FileDtor() { sub_140ac0ba0(f); }
    } file_dtor{file_raw};
    std::uint32_t bad = GB_FIELD(std::uint32_t, file_raw, 0xf8) & 5;
    if (bad != 0) return;

    alignas(16) std::uint8_t ss_raw[0x180];
    sub_140ae3230(ss_raw);
    struct SsDtor {
        void* s;
        ~SsDtor() { sub_140ae3bf0(s); }
    } ss_dtor{ss_raw};
    void* ss = ss_raw;

    sub_140aeb180(ss, GB_GP(const char, 0x140c5ecdd), 2);  // "H\t"
    void* o = sub_140a8db10(ss, *GB_G(std::int32_t*, 0x140d099a0));
    o = sub_140aef170(o, '\t');
    o = sub_140a8db10(o, *GB_G(std::int32_t*, 0x140d099b0));
    o = sub_140aef170(o, '\t');
    std::int32_t v = sub_1405c3b10();
    o = sub_140a8db10(o, static_cast<std::uint32_t>(v));
    o = sub_140aef170(o, '\t');
    std::uint32_t big = 1;
    if (!(*GB_G(std::int32_t*, 0x140d099a0) > 0x1e0))
        big = *GB_G(std::int32_t*, 0x140d099b0) > 0x1e0 ? 1u : 0u;
    o = sub_140a8db10(o, big);
    o = sub_140aef170(o, '\t');
    std::uint32_t small = bad;  // 0
    if (*GB_G(std::int32_t*, 0x140d099a0) > 0x3ff || *GB_G(std::int32_t*, 0x140d099b0) > 0x3ff)
        small = (sub_1405c3b10() <= 0x111) ? 1u : 0u;
    o = sub_140a8db10(o, small);
    o = sub_140aef170(o, '\t');
    std::uint8_t b = sub_140621c50();
    void* o2 = sub_140a8db10(o, b);
    sub_140aeb180(o2, GB_GP(const char, 0x140c5ed48), 6);  // "\tlive\t"
    o = sub_140a8cca0(o2, count);
    sub_140aef170(o, '\n');

    OwnedStr label([&](SsoString* p) {
        OwnedStr num([&](SsoString* q) { sub_140001770(q, count); });
        sub_140ad27c0(p, sub_140acf670(&num.s, 0, 0, GB_GP(const char, 0x140c5ed4f), 4));  // "live"
    });

    sub_140aeb180(ss, GB_GP(const char, 0x140c5ec76), 2);  // "S\t"
    o = sub_140aeb180(ss, label.s.data, static_cast<std::int64_t>(label.s.length));
    o = sub_140aef170(o, '\t');
    o2 = sub_140a8cca0(o, now);
    sub_140aeb180(o2, GB_GP(const char, 0x140c5ed54), 9);  // "\tupdates="
    o2 = sub_140a8cca0(o2, *reinterpret_cast<const std::uint32_t*>(app + 0xc6d0));
    sub_140aeb180(o2, GB_GP(const char, 0x140c5ed5e), 9);  // "\trenders="
    o = sub_140a8cca0(o2, *reinterpret_cast<const std::uint32_t*>(app + 0xc6d4));
    sub_140aef170(o, '\n');

    std::uint64_t z;
    z = 0;
    DumpWidgetEntry(ss, label.s.data, GB_GP(const char, 0x140c5ec79),  // "touch"
                    *reinterpret_cast<std::uint8_t**>(app + 0xc698), &z);
    z = 0;
    DumpWidgetEntry(ss, label.s.data, GB_GP(const char, 0x140c5ec7f),  // "inventory"
                    *reinterpret_cast<std::uint8_t**>(app + 0xc298), &z);
    z = 0;
    DumpWidgetEntry(ss, label.s.data, GB_GP(const char, 0x140c5ec89),  // "hud"
                    *reinterpret_cast<std::uint8_t**>(app + 0xc890), &z);
    z = 0;
    DumpWidgetEntry(ss, label.s.data, GB_GP(const char, 0x140c5ec8d),  // "console"
                    *reinterpret_cast<std::uint8_t**>(app + 0xe640), &z);
    z = 0;
    DumpWidgetEntry(ss, label.s.data, GB_GP(const char, 0x140c5ec95),  // "chat"
                    *reinterpret_cast<std::uint8_t**>(app + 0xc898), &z);

    sub_140aeb180(ss, GB_GP(const char, 0x140c5ed68), 2);  // "O\t"
    o = sub_140aeb180(ss, label.s.data, static_cast<std::int64_t>(label.s.length));
    o = sub_140aef170(o, '\t');
    o = sub_140aeb180(o, obuf.data, static_cast<std::int64_t>(obuf.length));
    sub_140aef170(o, '\n');

    const SsoString& ibuf = GB_G(SsoString, 0x140def8e0);
    sub_140aeb180(ss, GB_GP(const char, 0x140c5ed6b), 2);  // "I\t"
    o = sub_140aeb180(ss, label.s.data, static_cast<std::int64_t>(label.s.length));
    o = sub_140aef170(o, '\t');
    o = sub_140aeb180(o, ibuf.data, static_cast<std::int64_t>(ibuf.length));
    sub_140aef170(o, '\n');

    {
        OwnedStr text([&](SsoString* p) { sub_140a3c310(p, ss_raw + 8); });
        sub_140aeb180(file_raw, text.s.data, static_cast<std::int64_t>(text.s.length));
    }
    count += 1;
    obuf.data[0] = 0;
    obuf.length = 0;
}

// 0x140476ec0: bounding box (x, y, w, h) of the vertex quads in a glyph
// buffer (9 floats per vertex, 6 vertices per quad); empty quads are ignored.
RectD* GlyphBufferBounds(RectD* out, const GlyphBuffer* buf) {
    const float* v = reinterpret_cast<const float*>(buf->vec_begin_10);
    std::int64_t bytes = buf->vec_end_18 - buf->vec_begin_10;
    double min_x, min_y, ext_x, ext_y;
    if (bytes <= 0xb4) {
        min_x = min_y = ext_x = ext_y = 0.0;
    } else {
        std::uint64_t count = static_cast<std::uint64_t>(bytes >> 2) * 0x8e38e38e38e38e39ull;
        double max_x = -1.7976931348623157e+308, max_y = -1.7976931348623157e+308;
        min_x = 1.7976931348623157e+308;
        min_y = 1.7976931348623157e+308;
        bool found = false;
        std::uint64_t i = 5;
        do {
            double lo_x, hi_x, lo_y, hi_y;
            {
                float f0 = v[0], f1 = v[9];
                double d0 = f0, d1 = f1;
                lo_x = (f0 > f1) ? d1 : d0;
                hi_x = (f1 > f0) ? d1 : d0;
                double d;
                d = v[18]; hi_x = (d > hi_x) ? d : hi_x; lo_x = (d < lo_x) ? d : lo_x;
                d = v[27]; hi_x = (d > hi_x) ? d : hi_x; lo_x = (d < lo_x) ? d : lo_x;
                d = v[36]; hi_x = (d > hi_x) ? d : hi_x; lo_x = (d < lo_x) ? d : lo_x;
                d = v[45]; lo_x = (d < lo_x) ? d : lo_x; hi_x = (d > hi_x) ? d : hi_x;
            }
            if (lo_x >= hi_x) continue;
            {
                float f0 = v[1], f1 = v[10];
                double d0 = f0, d1 = f1;
                lo_y = (f0 > f1) ? d1 : d0;
                hi_y = (f1 > f0) ? d1 : d0;
                double d;
                d = v[19]; hi_y = (d > hi_y) ? d : hi_y; lo_y = (d < lo_y) ? d : lo_y;
                d = v[28]; hi_y = (d > hi_y) ? d : hi_y; lo_y = (d < lo_y) ? d : lo_y;
                d = v[37]; hi_y = (d > hi_y) ? d : hi_y; lo_y = (d < lo_y) ? d : lo_y;
                d = v[46]; hi_y = (d > hi_y) ? d : hi_y; lo_y = (d < lo_y) ? d : lo_y;
            }
            if (lo_y >= hi_y) continue;
            found = true;
            max_x = (max_x < hi_x) ? hi_x : max_x;
            max_y = (max_y < hi_y) ? hi_y : max_y;
            min_x = (lo_x < min_x) ? lo_x : min_x;
            min_y = (lo_y < min_y) ? lo_y : min_y;
        } while ((i += 6, v += 54, i < count));
        if (found) {
            ext_x = max_x - min_x;
            ext_y = max_y - min_y;
        } else {
            min_x = min_y = ext_x = ext_y = 0.0;
        }
    }
    out->x = min_x;
    out->y = min_y;
    out->w = ext_x;
    out->h = ext_y;
    return out;
}

namespace {
// Shared body of the GlyphBuffer base destructor variants.
inline void GlyphBufferBaseDtorBody(GlyphBuffer* self) {
    self->vptr = GB_G(std::uint8_t*, 0x140d07e40) + 0x10;
    DequeImpl& dq = self->deque_28;
    if (dq.map != nullptr) {
        void** node = dq.start_node;
        void** last = dq.finish_node + 1;
        for (; node < last; ++node) sub_140af1ff0(*node, 0x200);
        sub_140af1ff0(dq.map, dq.map_size * 8);
    }
    if (self->vec_begin_10 != nullptr)
        sub_140af1ff0(self->vec_begin_10,
                      static_cast<std::uint64_t>(self->vec_cap_20 - self->vec_begin_10));
}
}  // namespace

// 0x140477100: GlyphBuffer derived (vtable 0x140c60850) complete destructor.
void GlyphBufferDtor(GlyphBuffer* self) { GlyphBufferBaseDtorBody(self); }

// 0x1404771a0: deleting destructor of the same object (size 0x78).
void GlyphBufferDeletingDtor(GlyphBuffer* self) {
    GlyphBufferBaseDtorBody(self);
    sub_140af1ff0(self, 0x78);
}

// 0x140477240: identical complete destructor (second vtable).
void GlyphBufferDtor2(GlyphBuffer* self) { GlyphBufferBaseDtorBody(self); }

// 0x1404772e0: identical deleting destructor (second vtable).
void GlyphBufferDeletingDtor2(GlyphBuffer* self) {
    GlyphBufferBaseDtorBody(self);
    sub_140af1ff0(self, 0x78);
}

// 0x140477380: TextLabel copy constructor.  Returns the length stored last.
std::uint64_t TextLabelCopy(TextLabel* dst, const TextLabel* src) {
    dst->kind_0 = src->kind_0;
    memcpy(&dst->x_8, &src->x_8, 0x60);  // +0x08..+0x68 (six 16-byte moves)
    dst->flag_68 = src->flag_68;
    memcpy(dst->block_70, src->block_70, 0x10);
    dst->mode_98 = src->mode_98;
    dst->color_80 = src->color_80;
    memcpy(dst->unknown_84, src->unknown_84, 4);
    dst->value_90 = src->value_90;
    dst->value_88 = src->value_88;
    CopyString(&dst->text_a0, &src->text_a0);
    DisposeOnUnwind guard{&dst->text_a0, true};
    CopyString(&dst->text_c0, &src->text_c0);
    guard.armed = false;
    return dst->text_c0.length;
}

// 0x1404775a0: per-vertex callback that writes a 2D position and a colour
// interpolated between two RGBA byte quadruples by the normalised height.
struct GradientVertexCtx {
    float* positions;           // +0x00
    std::uint32_t* index;       // +0x08
    const double* range;        // +0x10 (+0x08 origin, +0x18 extent)
    const std::uint8_t* colors; // +0x18 (+0x80..+0x83 from, +0x84..+0x87 to)
    std::uint8_t* out_colors;   // +0x20
};
std::uint32_t* GradientVertex(GradientVertexCtx* ctx, const double* pt) {
    std::uint32_t i = *ctx->index;
    double px = pt[0], py = pt[1];
    float* pos = ctx->positions + static_cast<std::uint32_t>(i * 2);
    pos[0] = static_cast<float>(px);
    pos[1] = static_cast<float>(py);
    double t = (py - ctx->range[1]) / ctx->range[3];
    double s = GB_G(double, 0x140c60870);  // 1.0
    if (s > t) s = (t > 0.0) ? t : 0.0;
    const std::uint8_t* c;
    double from, to;
    c = ctx->colors;
    from = c[0x83]; to = c[0x87];
    ctx->out_colors[static_cast<std::uint32_t>(i * 4)] =
        static_cast<std::uint8_t>(static_cast<std::int32_t>(round((to - from) * s + from)));
    c = ctx->colors;
    from = c[0x82]; to = c[0x86];
    {
        double r = round((to - from) * s + from);
        ctx->out_colors[static_cast<std::uint32_t>(*ctx->index * 4 + 1)] =
            static_cast<std::uint8_t>(static_cast<std::int32_t>(r));
    }
    c = ctx->colors;
    from = c[0x81]; to = c[0x85];
    {
        double r = round((to - from) * s + from);
        ctx->out_colors[static_cast<std::uint32_t>(*ctx->index * 4 + 2)] =
            static_cast<std::uint8_t>(static_cast<std::int32_t>(r));
    }
    c = ctx->colors;
    from = c[0x80]; to = c[0x84];
    {
        double r = round((to - from) * s + from);
        ctx->out_colors[static_cast<std::uint32_t>(*ctx->index * 4 + 3)] =
            static_cast<std::uint8_t>(static_cast<std::int32_t>(r));
    }
    std::uint32_t* idx = ctx->index;
    *idx += 1;
    return idx;
}

// 0x140477730: draw a soft radial "glow" ellipse inside a box: six rings of
// 64 segments (two triangles each) with white vertices whose alpha fades
// outwards, through the GL fixed pipeline or its emulation (flag at
// *0x140d098c0, emulated state block at *0x140d04970).
void DrawRadialGlow(const RectD* box, std::uint32_t alpha_arg) {
    using GlEnum1 = void(__stdcall*)(unsigned int);
    using GlBlend = void(__stdcall*)(unsigned int, unsigned int);
    using GlPtr = void(__stdcall*)(int, unsigned int, int, const void*);
    using GlDraw = void(__stdcall*)(unsigned int, int, int);
    using GlColor = void(__stdcall*)(float, float, float, float);
    GlEnum1 glDisable_ = GB_G(GlEnum1, 0x140df4de8);
    GlEnum1 glEnable_;

    sub_1405e3160();
    const std::uint8_t* emu = GB_G(const std::uint8_t*, 0x140d098c0);
    if (*emu != 0) {
        std::uint8_t* st = GB_G(std::uint8_t*, 0x140d04970);
        glDisable_ = GB_G(GlEnum1, 0x140df4de8);
        st[0x1080] = 0;
    } else {
        glDisable_ = GB_G(GlEnum1, 0x140df4de8);
        glDisable_(0xde1);  // GL_TEXTURE_2D
    }
    glEnable_ = GB_G(GlEnum1, 0x140df4e08);
    double alpha = static_cast<double>(static_cast<std::uint8_t>(alpha_arg));
    glEnable_(0xbe2);  // GL_BLEND
    GB_G(GlBlend, 0x140df4d98)(0x302, 0x303);

    static constexpr double kOuter[5] = {0.46, 0.62, 0.76, 0.9, 1.0};
    static constexpr double kAlpha[5] = {0.72, 0.46, 0.2, 0.045, 0.0};

    float positions[0x900 * 2];
    std::uint8_t colors[0x900 * 4];
    memset(positions, 0, 0x4800);
    memset(colors, 0, 0x2400);

    const double rx = GB_G(double, 0x140c608f0) * box->w;
    const double ry = GB_G(double, 0x140c608f8) * box->h;
    const double cx = box->w * GB_G(double, 0x140c60900) + box->x;
    const double cy = box->h * GB_G(double, 0x140c60900) + box->y;

    double a_in = round(GB_G(double, 0x140c608c0) * alpha);
    double a_out = a_in;
    double s_out = GB_G(double, 0x140c60898);  // 0.3
    double s_in = 0.0;
    const double step = GB_G(double, 0x140c60908);
    std::uint32_t ring_base = 0;
    int k = 0;
    for (;;) {
        std::int32_t ai = static_cast<std::int32_t>(a_in);
        std::int32_t ao = static_cast<std::int32_t>(a_out);
        std::uint32_t pi = ring_base * 2;
        std::uint32_t ci = ring_base * 4;
        double prev_c = GB_G(double, 0x140c60870), prev_s = 0.0;
        double next_c = GB_G(double, 0x140c60880), next_s = GB_G(double, 0x140c60888);
        std::int32_t seg = 1;
        for (;;) {
            double ax = prev_c * rx, ay = prev_s * ry;
            ++seg;
            double bx = next_c * rx, by = next_s * ry;
            float p4x = static_cast<float>(ax * s_in + cx), p4y = static_cast<float>(ay * s_in + cy);
            float p0x = static_cast<float>(ax * s_out + cx), p0y = static_cast<float>(ay * s_out + cy);
            float p3x = static_cast<float>(s_out * bx + cx), p3y = static_cast<float>(s_out * by + cy);
            float p1x = static_cast<float>(bx * s_in + cx), p1y = static_cast<float>(by * s_in + cy);
            positions[pi + 0] = p4x; positions[pi + 1] = p4y;
            colors[ci + 2] = 0xff;
            colors[ci + 0] = 0xff; colors[ci + 1] = 0xff;
            colors[ci + 3] = static_cast<std::uint8_t>(ai);
            positions[pi + 2] = p0x; positions[pi + 3] = p0y;
            colors[ci + 6] = 0xff;
            colors[ci + 4] = 0xff; colors[ci + 5] = 0xff;
            colors[ci + 7] = static_cast<std::uint8_t>(ao);
            positions[pi + 4] = p3x; positions[pi + 5] = p3y;
            colors[ci + 10] = 0xff;
            colors[ci + 8] = 0xff; colors[ci + 9] = 0xff;
            colors[ci + 11] = static_cast<std::uint8_t>(ao);
            positions[pi + 6] = p4x; positions[pi + 7] = p4y;
            colors[ci + 14] = 0xff;
            colors[ci + 12] = 0xff; colors[ci + 13] = 0xff;
            colors[ci + 15] = static_cast<std::uint8_t>(ai);
            positions[pi + 8] = p3x; positions[pi + 9] = p3y;
            colors[ci + 18] = 0xff;
            colors[ci + 16] = 0xff; colors[ci + 17] = 0xff;
            colors[ci + 19] = static_cast<std::uint8_t>(ao);
            positions[pi + 10] = p1x; positions[pi + 11] = p1y;
            colors[ci + 22] = 0xff;
            colors[ci + 20] = 0xff; colors[ci + 21] = 0xff;
            colors[ci + 23] = static_cast<std::uint8_t>(ai);
            if (seg == 0x41) break;
            pi += 12;
            ci += 24;
            double sn, cs;
            sub_1409e16d0(static_cast<double>(seg) * step, &sn, &cs);
            prev_c = next_c;
            prev_s = next_s;
            next_c = cs;
            next_s = sn;
        }
        ring_base += 0x180;
        if (ring_base == 0x900) break;
        s_in = s_out;
        double na = round(kAlpha[k] * alpha);
        s_out = kOuter[k];
        ++k;
        a_in = a_out;
        a_out = na;
    }

    std::uint8_t* st;
    if (*GB_G(const std::uint8_t*, 0x140d098c0) != 0) {
        st = GB_G(std::uint8_t*, 0x140d04970);
        st[0x1020] = 1;
        goto set_1050;
    }
    GB_G(GlEnum1, 0x140df4e10)(0x8074);  // glEnableClientState(GL_VERTEX_ARRAY)
    if (*GB_G(const std::uint8_t*, 0x140d098c0) != 0) {
        st = GB_G(std::uint8_t*, 0x140d04970);
        goto set_1050;
    }
    GB_G(GlEnum1, 0x140df4e10)(0x8076);  // GL_COLOR_ARRAY
    if (*GB_G(const std::uint8_t*, 0x140d098c0) != 0) {
        st = GB_G(std::uint8_t*, 0x140d04970);
        goto set_1038;
    }
    GB_G(GlEnum1, 0x140df4df0)(0x8078);  // glDisableClientState(GL_TEXTURE_COORD_ARRAY)
    if (*GB_G(const std::uint8_t*, 0x140d098c0) != 0) {
        st = GB_G(std::uint8_t*, 0x140d04970);
        goto set_vtx;
    }
    GB_G(GlPtr, 0x140df4ef8)(2, 0x1406, 0, positions);  // glVertexPointer
    if (*GB_G(const std::uint8_t*, 0x140d098c0) != 0) {
        st = GB_G(std::uint8_t*, 0x140d04970);
        goto set_col;
    }
    GB_G(GlPtr, 0x140df4db8)(4, 0x1401, 0, colors);  // glColorPointer
    if (*GB_G(const std::uint8_t*, 0x140d098c0) != 0) goto emu_draw;
    goto draw;

set_1050:
    st[0x1050] = 1;
set_1038:
    st[0x1038] = 0;
set_vtx:
    *reinterpret_cast<std::uint32_t*>(st + 0x1024) = 2;
    *reinterpret_cast<std::uint64_t*>(st + 0x1028) = 0x1406;
    *reinterpret_cast<float**>(st + 0x1030) = positions;
set_col:
    *reinterpret_cast<std::uint32_t*>(st + 0x1054) = 4;
    *reinterpret_cast<std::uint64_t*>(st + 0x1058) = 0x1401;
    *reinterpret_cast<std::uint8_t**>(st + 0x1060) = colors;
emu_draw:
    if (sub_1405e0f60() == 0 || sub_1405e1e60() == 0) {
        if (*GB_G(const std::uint8_t*, 0x140d098c0) != 0) goto emu_restore;
        goto restore;
    }
draw:
    GB_G(GlDraw, 0x140df4df8)(4, 0, 0x900);  // glDrawArrays(GL_TRIANGLES)
    if (*GB_G(const std::uint8_t*, 0x140d098c0) != 0) goto emu_restore;
restore:
    GB_G(GlEnum1, 0x140df4df0)(0x8076);  // glDisableClientState(GL_COLOR_ARRAY)
    if (*GB_G(const std::uint8_t*, 0x140d098c0) != 0) {
        st = GB_G(std::uint8_t*, 0x140d04970);
        goto emu_1080;
    }
    GB_G(GlEnum1, 0x140df4e10)(0x8078);  // glEnableClientState(GL_TEXTURE_COORD_ARRAY)
    if (*GB_G(const std::uint8_t*, 0x140d098c0) != 0) {
        st = GB_G(std::uint8_t*, 0x140d04970);
        goto emu_1038;
    }
    glEnable_(0xde1);
    goto blend_off;

emu_restore:
    st = GB_G(std::uint8_t*, 0x140d04970);
    st[0x1050] = 0;
emu_1038:
    st[0x1038] = 1;
emu_1080:
    st[0x1080] = 1;
blend_off:
    glDisable_(0xbe2);
    if (*GB_G(const std::uint8_t*, 0x140d098c0) != 0) {
        float* c = reinterpret_cast<float*>(GB_G(std::uint8_t*, 0x140d04970) + 0x1010);
        float one = GB_G(float, 0x140c60928);
        c[0] = one; c[1] = one; c[2] = one; c[3] = one;
    } else {
        float one = GB_G(float, 0x140c60928);
        GB_G(GlColor, 0x140df4db0)(one, one, one, one);
    }
}

// 0x140477e20: draw a label's text with a four-direction shadow (offsets
// +-off on x and y, colour = alpha byte + 0x2a1f0b00) and the text on top.
std::uint64_t DrawLabelTextWithShadow(void* font, float x, float y, TextLabel* label, float scale,
                                      float off) {
    std::uint8_t* app = static_cast<std::uint8_t*>(sub_140008d50());
    std::uint32_t shadow = static_cast<std::uint32_t>(
                               reinterpret_cast<const std::uint8_t*>(&label->color_80)[0]) +
                           0x2a1f0b00u;
    float offs[8] = {};
    float neg = -off;
    offs[0] = neg;
    offs[2] = off;
    offs[5] = neg;
    offs[7] = off;
    RenderFlagRestore restore{app, app[0x9f0]};
    app[0x9f0] = 0;
    for (int k = 0; k < 8; k += 2)
        sub_1405cbd50(font, offs[k] + x, offs[k + 1] + y, &label->text_a0, scale, shadow, 0, 0);
    return sub_1405cae20(font, x, y, &label->text_a0, scale, Rol8Bswap(label->color_80), 0, 0);
}

// 0x140477fa0: fit a label's text into its box, centre it, draw the shadow
// passes (fixed colour 0x2a1f0bff) and the text.
std::uint64_t DrawLabelFitted(TextLabel* label) {
    void* app = sub_140008d50();
    void* font = sub_14062d8d0(label->mode_98 != 1 ? 1 : 0, static_cast<std::uint8_t*>(app) + 0x2c0);
    const float one = GB_G(float, 0x140c60928);
    RectF r;
    sub_1405c79c0(font, &r, label->text_a0.data, static_cast<std::uint32_t>(label->text_a0.length), one);
    float a = static_cast<float>(label->h_20) / (r.y1 - r.y0);
    float b = static_cast<float>(label->w_18) / (r.x1 - r.x0);
    float k = (a < b) ? a : b;
    sub_1405c79c0(font, &r, label->text_a0.data, static_cast<std::uint32_t>(label->text_a0.length), k);
    float dx = r.x1 - r.x0;
    float dy = r.y1 - r.y0;
    double half = GB_G(double, 0x140c60900);  // 0.5
    float sx = static_cast<float>((label->w_18 - static_cast<double>(dx)) * half + label->x_8);
    float sy = static_cast<float>((label->h_20 - static_cast<double>(dy)) * half + label->y_10);
    float s = static_cast<float>(label->h_20) * GB_G(float, 0x140c60920);  // 0.025f
    s = (one < s) ? s : one;
    float offs[8] = {};
    offs[2] = s;
    offs[0] = -s;
    offs[5] = -s;
    offs[7] = s;
    for (int i = 0; i < 8; i += 2)
        sub_1405cbd50(font, offs[i] + sx, offs[i + 1] + sy, &label->text_a0, k, 0x2a1f0bffu, 0, 0);
    return sub_1405c8e10(font, sx, sy, &label->text_a0, k, nullptr);
}

// 0x1404781c0: read the RGBA pixel under a point given in screen units.
std::uint32_t ReadPixelAt(double x, double y) {
    sub_1405e3160();
    int vp[4] = {0, 0, 0, 0};
    glGetIntegerv(0xba2, vp);  // GL_VIEWPORT
    std::uint32_t pixel = 0;
    double fy = static_cast<double>(vp[3]) * y / static_cast<double>(GB_G(float, 0x140defba8));
    double fx = static_cast<double>(vp[2]) * x / static_cast<double>(GB_G(float, 0x140defba4));
    int py = (vp[1] + vp[3] - 1) - static_cast<int>(fy);
    int px = static_cast<int>(fx) + vp[0];
    glReadPixels(px, py, 1, 1, 0x1908, 0x1401, &pixel);  // GL_RGBA, GL_UNSIGNED_BYTE
    return pixel;
}

// 0x1404782a0: count a check and throw std::runtime_error(msg) if it failed.
void CheckOrThrow(std::int32_t* counter, bool ok, const void* msg) {
    ++*counter;
    if (ok) return;
    void* e = sub_140af2120(0x10);
    struct FreeOnUnwind {
        void* e;
        bool armed;
        ~FreeOnUnwind() {
            if (armed) sub_140af2410(e);
        }
    } guard{e, true};
    sub_140abd5c0(e, msg);
    guard.armed = false;
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// 0x140478300: std::map<std::string, ...>::find(key) on a (data, length) key.
void* StringMapFind(std::uint8_t* tree, const char* key, std::uint64_t len) {
    std::uint8_t* header = tree + 8;
    std::uint8_t* node = *reinterpret_cast<std::uint8_t**>(tree + 0x10);
    if (node == nullptr) return header;
    std::uint8_t* y = header;
    do {
        const char* nd = *reinterpret_cast<const char**>(node + 0x20);
        std::uint64_t nl = *reinterpret_cast<const std::uint64_t*>(node + 0x28);
        std::uint64_t n = (len <= nl) ? len : nl;
        int c = 0;
        bool have = false;
        if (n != 0) {
            c = memcmp(nd, key, n);
            have = c != 0;
        }
        bool not_less;
        if (have) {
            not_less = c >= 0;
        } else {
            std::int64_t d = static_cast<std::int64_t>(nl - len);
            if (d > 0x7fffffff) not_less = true;
            else if (d < -0x80000000ll) not_less = false;
            else not_less = static_cast<std::int32_t>(d) >= 0;
        }
        if (not_less) {
            y = node;
            node = *reinterpret_cast<std::uint8_t**>(node + 0x10);
        } else {
            node = *reinterpret_cast<std::uint8_t**>(node + 0x18);
        }
    } while (node != nullptr);
    if (header == y) return y;
    std::uint64_t yl = *reinterpret_cast<const std::uint64_t*>(y + 0x28);
    std::uint64_t n = (len <= yl) ? len : yl;
    if (n != 0) {
        int c = memcmp(key, *reinterpret_cast<const char**>(y + 0x20), n);
        if (c != 0) return (c >= 0) ? y : header;
    }
    std::int64_t d = static_cast<std::int64_t>(len - yl);
    if (d > 0x7fffffff) return y;
    if (d < -0x80000000ll) return header;
    return (static_cast<std::int32_t>(d) >= 0) ? y : header;
}

// 0x140478400: draw a label using mode-dependent font, fit and shadow size.
std::uint64_t DrawLabel(TextLabel* label, float fixed_scale, float shadow_factor) {
    void* app = sub_140008d50();
    std::int32_t mode = label->mode_98;
    std::int32_t flag = static_cast<std::int32_t>(mode != 4) & static_cast<std::int32_t>(mode != 1);
    void* font = sub_14062d8d0(flag, static_cast<std::uint8_t*>(app) + 0x2c0);
    RectF r;
    std::uint64_t res =
        sub_1405c79c0(font, &r, label->text_a0.data, static_cast<std::uint32_t>(label->text_a0.length), 1.0f);
    float w = r.x1 - r.x0;
    if (0.0f >= w) return res;
    float h = r.y1 - r.y0;
    if (0.0f >= h) return res;
    float k = fixed_scale;
    if (label->mode_98 != 4) {
        float a = static_cast<float>(label->h_20) / h;
        float b = static_cast<float>(label->w_18) / w;
        k = (a < b) ? a : b;
    }
    if (0.0f >= k) return res;
    sub_1405c8140(&r, font, &label->text_a0, k);
    double half = GB_G(double, 0x140c60900);  // 0.5
    double hh = label->h_20;
    double ox = label->x_8;
    float sy = static_cast<float>((hh - static_cast<double>(r.y0)) * half + label->y_10);
    std::int32_t m = label->mode_98;
    float sx;
    float hf;
    float s;
    const float one = GB_G(float, 0x140c60928);
    if (m == 5 || m == 2) {
        hf = static_cast<float>(hh);
        sx = static_cast<float>(0.0 + ox);
        if (m == 5) shadow_factor = GB_G(float, 0x140c60924);  // 0.06f
    } else {
        sx = static_cast<float>((label->w_18 - static_cast<double>(r.x0)) * half + ox);
        if (m == 4) {
            return DrawLabelTextWithShadow(font, sx, sy, label, k, one);
        }
        hf = static_cast<float>(hh);
    }
    s = hf * shadow_factor;
    s = (one < s) ? s : one;
    return DrawLabelTextWithShadow(font, sx, sy, label, k, s);
}

// 0x140479bc0: smallest text scale that fits every two-line (mode 4,
// kind 6) label of a vector of TextLabels into its box.  Labels whose
// text contains a space are split at the last space into two lines, each
// 0.44 * height tall with a 0.1 gap; returns 0 when nothing was measured.
float FitTwoLineLabelsScale(TextLabel* const* vec) {
    void* app = sub_140008d50();
    void* font = sub_14062d9c0(static_cast<std::uint8_t*>(app) + 0x2c0);
    TextLabel* it = vec[0];
    TextLabel* end = vec[1];
    if (end == it) return 0.0f;
    float best = GB_G(float, 0x140c60978);  // FLT_MAX
    bool found = false;
    const double two = GB_G(double, 0x140c60988);
    for (;;) {
        if (it->kind_0 == 6 && it->mode_98 == 4) {
            const double line_h = GB_G(double, 0x140c60980) * it->h_20;
            std::uint64_t pos = sub_140a3aed0(&it->text_a0, ' ', ~0ull);
            if (pos == ~0ull) {
                RectF r;
                sub_1405c79c0(font, &r, it->text_a0.data, static_cast<std::uint32_t>(it->text_a0.length), 1.0f);
                float w = r.x1 - r.x0;
                if (!(0.0f >= w)) {
                    float h = r.y1 - r.y0;
                    if (!(0.0f >= h)) {
                        found = true;
                        double a = line_h - two;
                        a = (a > 0.0) ? a : 0.0;
                        float t = static_cast<float>(a) / h;
                        double b = it->w_18 - two;
                        b = (b > 0.0) ? b : 0.0;
                        float u = static_cast<float>(b) / w;
                        float m = (t < u) ? t : u;
                        best = (m < best) ? m : best;
                    }
                }
            } else {
                TextLabel L;
                L.kind_0 = it->kind_0;
                memcpy(&L.x_8, &it->x_8, 0x60);
                L.flag_68 = it->flag_68;
                memcpy(&L.color_80, &it->color_80, 8);
                memcpy(&L.value_88, &it->value_88, 8);
                L.value_90 = it->value_90;
                L.mode_98 = it->mode_98;
                memcpy(L.block_70, it->block_70, 0x10);
                OwnedStr la([&](SsoString* p) {
                    p->data = p->local;
                    sub_1400883a0(p, it->text_a0.data, it->text_a0.length);
                });
                OwnedStr lc([&](SsoString* p) {
                    p->data = p->local;
                    sub_1400883a0(p, it->text_c0.data, it->text_c0.length);
                });
                OwnedStr first([&](SsoString* p) {
                    p->data = p->local;
                    std::uint64_t n = it->text_a0.length;
                    if (pos <= n) n = pos;
                    sub_140088440(p, it->text_a0.data, it->text_a0.data + n, 0);
                });
                std::uint64_t len = it->text_a0.length;
                if (len < pos + 1)
                    sub_140b99ad0(GB_GP(const char, 0x140c5ff20), GB_GP(const char, 0x140c5ff09), pos + 1, len);
                OwnedStr second([&](SsoString* p) {
                    p->data = p->local;
                    sub_140088440(p, it->text_a0.data + (pos + 1), it->text_a0.data + len, 0);
                });
                double hh = it->h_20;
                double lh = GB_G(double, 0x140c60980) * hh;
                double gap = GB_G(double, 0x140c60990) * lh;
                double y0 = it->y_10;
                L.h_20 = lh;
                double y1 = (hh - ((lh + lh) + gap)) * GB_G(double, 0x140c60900) + y0;
                L.y_10 = y1;
                sub_140ad2440(&la.s, &first.s);
                RectF r;
                sub_1405c79c0(font, &r, la.s.data, static_cast<std::uint32_t>(la.s.length), 1.0f);
                float w = r.x1 - r.x0;
                if (!(0.0f >= w)) {
                    float h = r.y1 - r.y0;
                    if (!(0.0f >= h)) {
                        found = true;
                        double a = line_h - two;
                        a = (a > 0.0) ? a : 0.0;
                        float t = static_cast<float>(a) / h;
                        double b = L.w_18 - two;
                        b = (b > 0.0) ? b : 0.0;
                        float u = static_cast<float>(b) / w;
                        float m = (t < u) ? t : u;
                        best = (m < best) ? m : best;
                    }
                }
                L.y_10 = (lh + y1) + gap;
                sub_140ad2440(&la.s, &second.s);
                sub_1405c79c0(font, &r, la.s.data, static_cast<std::uint32_t>(la.s.length), 1.0f);
                w = r.x1 - r.x0;
                if (!(0.0f >= w)) {
                    float h = r.y1 - r.y0;
                    if (!(0.0f >= h)) {
                        found = true;
                        double a = line_h - two;
                        a = (a > 0.0) ? a : 0.0;
                        float t = static_cast<float>(a) / h;
                        double b = L.w_18 - two;
                        b = (b > 0.0) ? b : 0.0;
                        float u = static_cast<float>(b) / w;
                        float m = (t < u) ? t : u;
                        best = (m < best) ? m : best;
                    }
                }
            }
        }
        if (end == it + 1) break;
        ++it;
    }
    if (!found) return 0.0f;
    return best;
}

// 0x14047a1d0: std::deque<T> (512-byte nodes) storage destructor.
void DequeDestroyStorage(DequeImpl* dq) {
    if (dq->map == nullptr) return;
    void** node = dq->start_node;
    void** last = dq->finish_node + 1;
    for (; node < last; ++node) sub_140af1ff0(*node, 0x200);
    sub_140af1ff0(dq->map, dq->map_size * 8);
}

// 0x14047a240: std::deque<T> _M_initialize_map(0) (8-entry map, one node).
void* DequeInitializeMap(DequeImpl* dq) {
    dq->map_size = 8;
    void** map = static_cast<void**>(sub_140af2030(0x40));
    dq->map = map;
    void** nstart = map + 3;
    void* node;
    try {
        try {
            node = sub_140af2030(0x200);
        } catch (...) {
            throw;
        }
    } catch (...) {
        sub_140af1ff0(dq->map, dq->map_size * 8);
        dq->map = nullptr;
        dq->map_size = 0;
        throw;
    }
    map[3] = node;
    char* last = static_cast<char*>(node) + 0x200;
    dq->start_node = nstart;
    dq->start_first = node;
    dq->start_last = last;
    dq->finish_node = nstart;
    dq->finish_first = node;
    dq->finish_last = last;
    dq->start_cur = node;
    dq->finish_cur = node;
    return node;
}

// 0x1404796f0: draw the cash icon overlay texture stretched over a box.
void DrawCashIconOverlay(const RectD* box, std::uint32_t color) {
    std::uint8_t* app = static_cast<std::uint8_t*>(sub_140008d50());
    SsoString name;
    name.data = name.local;
    std::uint64_t cap = 0x21;
    name.data = sub_140ad2550(&name, &cap, 0);
    name.capacity = cap;
    memcpy(name.data, "interface/cash_icon_overlay.rttex", 0x21);
    std::uint64_t len = cap;
    name.data[len] = 0;
    name.length = len;
    void* tex;
    {
        DisposeOnUnwind guard{&name, true};
        tex = sub_1405d58c0(app + 0x810, &name, 1);
        guard.armed = false;
    }
    if (name.data != name.local) sub_140af1ff0(name.data, name.capacity + 1);
    if (tex == nullptr) return;
    std::int32_t tw = *reinterpret_cast<const std::int32_t*>(static_cast<std::uint8_t*>(tex) + 0x24);
    if (tw <= 0) return;
    std::int32_t th = *reinterpret_cast<const std::int32_t*>(static_cast<std::uint8_t*>(tex) + 0x28);
    if (th <= 0) return;
    float pos[2] = {static_cast<float>(box->x), static_cast<float>(box->y)};
    float scale[2] = {static_cast<float>(box->w) / static_cast<float>(tw),
                      static_cast<float>(box->h) / static_cast<float>(th)};
    sub_1405d4650(tex, pos[0], pos[1], scale, 0, Rol8Bswap(color), 0, pos, 0);
}

// 0x140479860: layout of the "price tag" style label: measures the text
// glyphs and computes icon/text boxes (12 doubles, scale float at +0x58).
struct PriceTagLayout {
    double text_x, text_y;      // +0x00
    double icon_w, icon_h;      // +0x10
    double icon_x, icon_y;      // +0x20
    double text_w, text_h;      // +0x30
    double origin_x, origin_y;  // +0x40
    double margin;              // +0x50
    float scale;                // +0x58
    std::uint8_t unknown_5c[4];
};
static_assert(sizeof(PriceTagLayout) == 0x60);

PriceTagLayout* PriceTagLayoutCompute(PriceTagLayout* out, TextLabel* label) {
    *out = PriceTagLayout{};
    if (0.0 >= label->w_18) return out;
    if (0.0 >= label->h_20) return out;
    if (label->text_a0.length == 0) return out;

    void* app = sub_140008d50();
    void* font = sub_14062d950(static_cast<std::uint8_t*>(app) + 0x2c0);
    GlyphBuffer buf;
    sub_1405df550(&buf);
    buf.vptr = GB_GP(void, 0x140c60850);
    struct Destroy {
        GlyphBuffer* b;
        ~Destroy() {
            b->vptr = GB_GP(void, 0x140c60850);
            sub_1405d8ff0(b);
        }
    } destroy{&buf};
    {
        std::uint8_t* a = static_cast<std::uint8_t*>(sub_140008d50());
        RenderFlagRestore restore{a, a[0x9f0]};
        a[0x9f0] = 0;
        sub_1405c8e10(font, 0.0f, 0.0f, &label->text_a0, 1.0f, &buf);
    }
    RectD bb;
    GlyphBufferBounds(&bb, &buf);
    double bw = bb.w;
    if (0.0 >= bw) return out;
    double bh = bb.h;
    if (0.0 >= bh) return out;

    double h = label->h_20;
    double w = label->w_18;
    double x6 = GB_G(double, 0x140c608f8) * h;   // 0.78
    double m = GB_G(double, 0x140c60950) * h;    // 0.02
    double B = GB_G(double, 0x140c60960) * h;    // 0.16
    double one = GB_G(double, 0x140c60870);
    m = (m > one) ? m : one;
    double A = GB_G(double, 0x140c60958) * x6;   // 1.04
    out->margin = m;
    double m2 = m + m;
    double avail = ((w - A) - B) - m2;
    if (0.0 >= avail) return out;
    double lim = GB_G(double, 0x140c60968) * h / bh;  // 0.65
    double fit = avail / bw;
    fit = (fit < lim) ? fit : lim;
    float f = static_cast<float>(fit);
    out->scale = f;
    if (0.0f >= f) return out;
    double fd = f;
    double sw = bw * fd;
    double sh = bh * fd;
    out->icon_h = x6;
    double ox = fd * bb.x;
    double oy = fd * bb.y;
    out->icon_w = A;
    double half = GB_G(double, 0x140c60900);
    double sum = ((A + B) + m2) + sw;
    out->text_w = sw;
    out->text_h = sh;
    double hx6 = half * x6;
    double x0 = half * (w - sum) + label->x_8;
    double cy = half * h + label->y_10;
    double ty = h * GB_G(double, 0x140c60970) + cy;  // 1/36
    double ix = ((A + x0) + B) + m;
    out->text_x = x0;
    out->text_y = cy - hx6;
    double iy = ty - half * sh;
    out->icon_x = ix;
    out->icon_y = iy;
    out->origin_x = ix - ox;
    out->origin_y = iy - oy;
    return out;
}

}  // namespace gt::world

GB_HOOK(0x140470710, gt::world::VariantToTaggedString)
GB_HOOK(0x1404720b0, gt::world::DumpWidgetEntry)
GB_HOOK(0x140472300, gt::world::DumpGuiState)
GB_HOOK(0x140473560, gt::world::HudRectLogTick)
GB_HOOK(0x140476ec0, gt::world::GlyphBufferBounds)
GB_HOOK(0x140477100, gt::world::GlyphBufferDtor)
GB_HOOK(0x1404771a0, gt::world::GlyphBufferDeletingDtor)
GB_HOOK(0x140477240, gt::world::GlyphBufferDtor2)
GB_HOOK(0x1404772e0, gt::world::GlyphBufferDeletingDtor2)
GB_HOOK(0x140477380, gt::world::TextLabelCopy)
GB_HOOK(0x1404775a0, gt::world::GradientVertex)
GB_HOOK(0x140477730, gt::world::DrawRadialGlow)
GB_HOOK(0x140477e20, gt::world::DrawLabelTextWithShadow)
GB_HOOK(0x140477fa0, gt::world::DrawLabelFitted)
GB_HOOK(0x1404781c0, gt::world::ReadPixelAt)
GB_HOOK(0x1404782a0, gt::world::CheckOrThrow)
GB_HOOK(0x140478300, gt::world::StringMapFind)
GB_HOOK(0x140478400, gt::world::DrawLabel)
GB_HOOK(0x1404796f0, gt::world::DrawCashIconOverlay)
GB_HOOK(0x140479860, gt::world::PriceTagLayoutCompute)
GB_HOOK(0x140479bc0, gt::world::FitTwoLineLabelsScale)
GB_HOOK(0x14047a1d0, gt::world::DequeDestroyStorage)
GB_HOOK(0x14047a240, gt::world::DequeInitializeMap)
