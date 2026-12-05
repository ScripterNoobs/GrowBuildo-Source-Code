// Batch gt-0074 (work/batches.json index 73): gt-app functions at
// 0x140145180..0x140146926 (startup / item-update flow, W6A trace).
//
//   0x140145180  W6A-FN trace line: builds " [%u]t%u w%08x,%08x,%08x txt%zu"
//                for entries 1..5 of a 0x38-byte entry array, a
//                "W6A-FN %s %s target%d tick%u" header and the result of a
//                std::function<std::string(int)>, logs it and appends it to
//                the file named by GT_W6A_TRACE (absolute paths only).
//   0x140145b80  item-update step: 12 local std::function lambdas (invokers /
//                managers 0x140172a30..0x1401764c0), beta-mode skip checks,
//                "Updating items... (`w%d``/`w%d``)" and pop_back of the
//                pending 0x48-byte item-asset entries at +0x3340/+0x3348.
//   0x1401466a0  send a type-3 world command (vector built by 0x14073e8b0)
//                only when authenticated and stage == 6, otherwise logs
//                "NATIVE-GUARD dropped a type-3 world command ...".
//   0x140146780  reset of some UI state (+0xaa0/+0xaa9/+0x3178), restarts the
//                two GUI entities at +0xa38/+0xa90 ("pos2d" interpolation).
//
// Translated from text/chunks/14013ac10.asm (lines 8010..9330); ida-full was
// only a hint (it dropped arguments of 0x140305160 and 0x1405eea60).  All
// std::string operations are the inlined libstdc++ code of the original,
// reproduced on raw storage with the original out-of-line members.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>
#include <gt/types_platform.hpp>

extern "C" {
// runtime / CRT
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void sub_140acf650(void* str);                     // std::string::_M_dispose
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);             // std::string::_M_replace
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);  // std::string::_M_append
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // std::string::_M_create
void sub_1400883a0(void* str, const char* s, std::uint64_t n);   // std::string::_M_construct<true>
void sub_140075c40(void* str, const char* s, void* alloc);       // std::string(const char*, const allocator&)
[[noreturn]] void sub_140b99a30(const char* what);  // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                  // std::__throw_bad_function_call
int sub_1409d5840(char* buf, std::uint64_t n, const char* fmt, ...);  // snprintf
int sub_1409d2b30(void* f, const char* fmt, ...);                     // fprintf
std::uint64_t gb_strlen(const char* s) __asm__("strlen");
void* gb_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");
char* gb_getenv(const char* name) __asm__("getenv");
void* gb_fopen(const char* path, const char* mode) __asm__("fopen");
int gb_fclose(void* f) __asm__("fclose");

// original code
std::uint64_t sub_140305160(const char* fmt, ...);  // log printf
void* sub_140008d50();                              // App singleton
void* sub_14073e8b0(gt::platform::ByteVector* out, std::int32_t type, const void* str);
std::uint64_t sub_1405bd990(void* self, std::uint64_t a, gt::platform::ByteVector* vec, std::uint32_t b);
void sub_1405f1340(void* ent);
void sub_1405ed760(void* ent, std::uint32_t a);
void sub_1405f3ae0(void* ent, std::uint32_t a, std::uint32_t b, std::uint32_t c, std::uint32_t d);
void sub_1405eea60(void* ent, void* name, void* vec2, std::uint32_t ms, std::uint32_t a, std::uint32_t b);
void sub_14012ad30(void* self, void* msg);
void sub_140538c10(void* self, const char* s, std::uint64_t n);
std::uint8_t sub_140172a30(void* fn);   // lambda #0 invoker (beta skip?)
void sub_1401759a0(void* fn);           // lambda #1 invoker
std::uint64_t sub_140174180(void* fn);  // lambda #5 invoker
}

namespace gt::platform {

namespace {

#define F(T, base, off) GB_FIELD(T, base, off)

using gt::enet::RawStdFunction;
using gt::enet::RawString;
using gt::enet::StdFunctionManager;

constexpr std::uint64_t kMaxSize = 0x7ffffffffffffffeull;

inline void InitEmpty(RawString* s) {
    s->p = s->buf;
    s->n = 0;
    s->buf[0] = 0;
}

inline std::uint64_t Capacity(const RawString* s) { return s->p == s->buf ? 15u : s->cap; }

// Inline ~basic_string (normal path of the original).
inline void Dispose(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Inline basic_string(basic_string&& src).
inline void MoveConstruct(RawString* dst, RawString* src) {
    dst->p = dst->buf;
    if (src->p != src->buf) {
        dst->p = src->p;
        dst->cap = src->cap;
    } else {
        std::uint64_t n = src->n + 1;
        for (std::uint64_t i = 0; i < n; ++i) dst->buf[i] = src->buf[i];
    }
    dst->n = src->n;
    src->p = src->buf;
    src->buf[0] = 0;
    src->n = 0;
}

[[noreturn]] inline void ThrowAppend() { sub_140b99a30(GB_GP(const char, 0x140bdc3b9)); }  // "basic_string::append"

// std::operator+(string&& lhs, string&& rhs): the string to move from.
inline RawString* PlusRR(RawString* lhs, RawString* rhs) {
    const std::uint64_t size = lhs->n + rhs->n;
    if (size > Capacity(lhs) && size <= Capacity(rhs))
        return static_cast<RawString*>(sub_140acf670(rhs, 0, 0, lhs->p, lhs->n));
    if (kMaxSize - lhs->n < rhs->n) ThrowAppend();
    return static_cast<RawString*>(sub_140ad2390(lhs, rhs->p, rhs->n));
}

// Local std::string whose landing pad calls _M_dispose while armed.
struct LocalStr {
    RawString s;
    bool armed;
    LocalStr() : armed(true) { InitEmpty(&s); }
    ~LocalStr() {
        if (armed) sub_140acf650(&s);
    }
    void DisposeNow() {
        armed = false;
        Dispose(&s);
    }
};

// Local std::function: ~function on scope exit (manager op 3).
struct LocalFn {
    RawStdFunction f;
    ~LocalFn() {
        if (f.manager != nullptr) f.manager(&f, &f, 3);
    }
};

inline void InitFn(LocalFn* l, void* capture, std::uint64_t mgr_slot_va, void* invoker) {
    l->f.storage[0] = reinterpret_cast<std::uint64_t>(capture);
    l->f.storage[1] = 0;
    l->f.manager = *reinterpret_cast<StdFunctionManager*>(::gb_image_base + (mgr_slot_va - GB_IMAGE_BASE));
    l->f.invoker = invoker;
}

inline void CheckFn(const LocalFn* l) {
    if (l->f.manager == nullptr) sub_140b99cb0();
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140145180: W6A-FN trace.
//   ctx+0x00: std::function<std::string(int)>*
//   ctx+0x08: entry array (0x38-byte entries: +0x00 u32 type, +0x08
//             std::string text, +0x28/+0x2c/+0x30 u32 words)
//   ctx+0x10: u32 target index
void W6ATraceFunction(void* ctx, const char* name) {
    char buf[0xa0];

    LocalStr acc;
    for (std::uint64_t i = 1; i != 6; ++i) {
        char* e = F(char*, ctx, 0x08) + i * 0x38;
        sub_1409d5840(buf, 0x60, GB_GP(const char, 0x140bdc7e8),  // " [%u]t%u w%08x,%08x,%08x txt%zu"
                      static_cast<std::uint32_t>(i - 1), F(std::uint32_t, e, 0x00), F(std::uint32_t, e, 0x28),
                      F(std::uint32_t, e, 0x2c), F(std::uint32_t, e, 0x30), F(std::uint64_t, e, 0x10));
        std::uint64_t n = gb_strlen(buf);
        if (kMaxSize - acc.s.n < n) ThrowAppend();
        sub_140ad2390(&acc.s, buf, n);
    }
    void* app = sub_140008d50();
    std::uint32_t tick = F(std::uint32_t, app, 0x1cc);
    sub_1409d5840(buf, 0xa0, GB_GP(const char, 0x140bdc808),  // "W6A-FN %s %s target%d tick%u"
                  name, F(const char*, F(char*, ctx, 0x08), 0x08), F(std::uint32_t, ctx, 0x10), tick);

    // s90 = (*fn)(target)
    std::int32_t arg = F(std::int32_t, ctx, 0x10);
    RawStdFunction* fn = F(RawStdFunction*, ctx, 0x00);
    if (fn->manager == nullptr) sub_140b99cb0();
    LocalStr s90;
    reinterpret_cast<void* (*)(RawString*, RawStdFunction*, std::int32_t*)>(fn->invoker)(&s90.s, fn, &arg);

    // sf0 = name[1] == 'r' ? acc : std::string()
    LocalStr sf0;
    if (name[1] == 'r') sub_1400883a0(&sf0.s, acc.s.p, acc.s.n);

    // s110 = std::string(buf)
    LocalStr s110;
    {
        std::uint64_t len = gb_strlen(buf);
        std::uint64_t n = len;
        char* dst = s110.s.buf;
        if (len > 0xf) {
            dst = sub_140ad2550(&s110.s, &n, 0);
            s110.s.p = dst;
            s110.s.cap = n;
            gb_memcpy(dst, buf, static_cast<std::uint32_t>(len));
        } else if (len == 1) {
            dst[0] = buf[0];
        } else if (len != 0) {
            gb_memcpy(dst, buf, static_cast<std::uint32_t>(len));
        }
        s110.s.p[n] = 0;
        s110.s.n = n;
    }

    // sd0 = std::move(s110) + std::move(sf0)
    LocalStr sd0;
    MoveConstruct(&sd0.s, PlusRR(&s110.s, &sf0.s));

    // sb0 = std::move(sd0) + " "
    LocalStr sb0;
    if (sd0.s.n == kMaxSize) ThrowAppend();
    MoveConstruct(&sb0.s, static_cast<RawString*>(sub_140ad2390(&sd0.s, GB_GP(const char, 0x140bdc825), 1)));

    // line = std::move(sb0) + std::move(s90)
    LocalStr line;
    MoveConstruct(&line.s, PlusRR(&sb0.s, &s90.s));

    sb0.DisposeNow();
    sd0.DisposeNow();
    s110.DisposeNow();
    sf0.DisposeNow();
    s90.DisposeNow();

    sub_140305160(GB_GP(const char, 0x140bdc320), line.s.p);  // "%s"
    char* path = gb_getenv(GB_GP(const char, 0x140bdc323));    // "GT_W6A_TRACE"
    if (path != nullptr && *path == '/') {
        void* f = gb_fopen(path, GB_GP(const char, 0x140bdc330));  // "a"
        if (f != nullptr) {
            sub_1409d2b30(f, GB_GP(const char, 0x140bdc332), line.s.p);  // "%s\n"
            gb_fclose(f);
        }
    }
    line.DisposeNow();
    acc.DisposeNow();
}

// ---------------------------------------------------------------------------
// 0x140145b80: item-asset update step.
void ItemUpdateStep(char* self) {
    char* end = F(char*, self, 0x3348);
    char* begin = F(char*, self, 0x3340);

    if (F(std::uint8_t, self, 0x13b8) != 0 && F(std::uint8_t, self, 0x970) != 0 && begin != end) {
        RawString s;
        char alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140bdcee0), &alloc);  // "Required server item assets cannot be skipped in beta mode."
        struct Guard {
            RawString* s;
            bool armed;
            ~Guard() {
                if (armed) sub_140acf650(s);
            }
        } g{&s, true};
        sub_14012ad30(self, &s);
        g.armed = false;
        sub_140acf650(&s);
        F(std::uint32_t, self, 0xa28) = 9;
        return;
    }
    if (void** pp = F(void**, self, 0x890); pp != nullptr) {
        char* q = static_cast<char*>(*pp);
        if (F(std::uint8_t, q, 0x22b) != 0 && F(std::uint8_t, q, 0x228) != 0 &&
            F(std::uint8_t, self, 0x970) != 0 && begin != end) {
            RawString s;
            char alloc;
            sub_140075c40(&s, GB_GP(const char, 0x140bdcf80), &alloc);  // "Required native assets cannot be skipped in beta mode"
            struct Guard {
                RawString* s;
                ~Guard() { sub_140acf650(s); }
            } g{&s};
            sub_140538c10(self, s.p, s.n);
            return;
        }
    }

    LocalFn f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11;
    InitFn(&f0, self, 0x140bde2d8, GB_GP(char, 0x140172a30));
    InitFn(&f1, self, 0x140bde2e0, GB_GP(char, 0x1401759a0));
    InitFn(&f2, self, 0x140bde308, GB_GP(char, 0x140175a00));
    InitFn(&f3, self, 0x140bde2e8, GB_GP(char, 0x140174910));
    InitFn(&f4, nullptr, 0x140bde2f0, GB_GP(char, 0x140173440));
    InitFn(&f5, self, 0x140bde2f8, GB_GP(char, 0x140174180));
    InitFn(&f6, self, 0x140bde300, GB_GP(char, 0x1401741f0));
    InitFn(&f7, nullptr, 0x140bde310, GB_GP(char, 0x140175ce0));
    InitFn(&f8, self, 0x140bde328, GB_GP(char, 0x140176080));
    InitFn(&f9, nullptr, 0x140bde318, GB_GP(char, 0x140175660));
    InitFn(&f10, nullptr, 0x140bde320, GB_GP(char, 0x140175ed0));
    InitFn(&f11, self, 0x140bde330, GB_GP(char, 0x1401764c0));

    using InvV = void (*)(RawStdFunction*);
    using InvStr = void (*)(RawStdFunction*, RawString*);
    using InvU64 = std::uint64_t (*)(RawStdFunction*);
    using InvPU64 = void (*)(RawStdFunction*, std::uint64_t*);
    using InvRetStr = void* (*)(RawString*, RawStdFunction*, void*);
    using InvBool = std::uint8_t (*)(RawStdFunction*, void*);
    using InvSetBool = void (*)(RawStdFunction*, void*, std::uint8_t*);
    using InvP = void (*)(RawStdFunction*, void*);

    if (begin == end) {
        // Nothing (left) to update: enter the game.
        sub_1401759a0(&f1.f);
        LocalStr s60;
        char alloc;
        sub_140075c40(&s60.s, GB_GP(const char, 0x140bdcf1c), &alloc);  // "Entering game..."
        CheckFn(&f4);
        reinterpret_cast<InvStr>(f4.f.invoker)(&f4.f, &s60.s);
        s60.armed = false;
        sub_140acf650(&s60.s);
        CheckFn(&f5);
        if (reinterpret_cast<InvU64>(f5.f.invoker)(&f5.f) != 0) {
            CheckFn(&f5);
            std::uint64_t v = reinterpret_cast<InvU64>(f5.f.invoker)(&f5.f);
            CheckFn(&f6);
            reinterpret_cast<InvPU64>(f6.f.invoker)(&f6.f, &v);
        }
        return;  // ~f11 .. ~f0
    }

    if (sub_140172a30(&f0.f) != 0) {
        // Beta mode: skip file updates.
        if (sub_140174180(&f5.f) != 0) {
            CheckFn(&f5);
            std::uint64_t v = reinterpret_cast<InvU64>(f5.f.invoker)(&f5.f);
            CheckFn(&f6);
            reinterpret_cast<InvPU64>(f6.f.invoker)(&f6.f, &v);
        }
        CheckFn(&f1);
        reinterpret_cast<InvV>(f1.f.invoker)(&f1.f);
        LocalStr s60;
        char alloc;
        sub_140075c40(&s60.s, GB_GP(const char, 0x140bdcf30), &alloc);  // "BETA MODE: Skipping file updates..."
        CheckFn(&f3);
        reinterpret_cast<InvStr>(f3.f.invoker)(&f3.f, &s60.s);
        s60.armed = false;
        sub_140acf650(&s60.s);
        return;
    }

    // "Updating items... (`w%d``/`w%d``)": done + remaining + 1, done.
    char buf[0x80];
    {
        std::uint32_t remaining = static_cast<std::uint32_t>((end - begin) >> 3) * 0xc71c71c7u;  // (end - begin) / 0x48
        std::uint32_t done = F(std::uint32_t, self, 0x33fc);
        sub_1409d5840(buf, 0x80, GB_GP(const char, 0x140bdcf58), done + remaining + 1, done);
    }
    LocalStr s40;
    {
        char alloc;
        sub_140075c40(&s40.s, buf, &alloc);
    }
    CheckFn(&f3);
    reinterpret_cast<InvStr>(f3.f.invoker)(&f3.f, &s40.s);
    Dispose(&s40.s);
    InitEmpty(&s40.s);
    CheckFn(&f2);
    reinterpret_cast<InvV>(f2.f.invoker)(&f2.f);

    char* last_end = F(char*, self, 0x3348);
    char* field20 = last_end - 0x28;  // back().+0x20 (std::string)
    CheckFn(&f7);
    reinterpret_cast<InvRetStr>(f7.f.invoker)(&s40.s, &f7.f, field20);
    bool handled_rttex = false;
    if (s40.s.n == 5 && *reinterpret_cast<std::uint32_t*>(s40.s.p) == 0x65747472u && s40.s.p[4] == 'x') {  // "rttex"
        CheckFn(&f9);
        std::uint8_t r = reinterpret_cast<InvBool>(f9.f.invoker)(&f9.f, field20);
        if (r != 0) {
            Dispose(&s40.s);
            InitEmpty(&s40.s);
            std::uint8_t t = 1;
            CheckFn(&f10);
            reinterpret_cast<InvSetBool>(f10.f.invoker)(&f10.f, field20, &t);
            handled_rttex = true;
        }
    }
    if (!handled_rttex) {
        Dispose(&s40.s);
        InitEmpty(&s40.s);
    }
    char* back = last_end - 0x48;  // back()
    {
        std::uint8_t t = 1;
        CheckFn(&f10);
        reinterpret_cast<InvSetBool>(f10.f.invoker)(&f10.f, back, &t);
    }
    CheckFn(&f8);
    reinterpret_cast<InvRetStr>(f8.f.invoker)(&s40.s, &f8.f, back);
    {
        std::uint8_t t = 1;
        CheckFn(&f10);
        reinterpret_cast<InvSetBool>(f10.f.invoker)(&f10.f, &s40.s, &t);
    }
    Dispose(&s40.s);
    InitEmpty(&s40.s);
    CheckFn(&f11);
    reinterpret_cast<InvP>(f11.f.invoker)(&f11.f, back);

    // pending.pop_back(): element = { std::string +0x00, std::string +0x20, ... } (0x48 bytes)
    char* cur = F(char*, self, 0x3348);
    char* elem = cur - 0x48;
    F(char*, self, 0x3348) = elem;
    sub_140acf650(cur - 0x28);
    sub_140acf650(elem);
}  // ~f11 .. ~f0

// ---------------------------------------------------------------------------
// 0x1401466a0: send a type-3 world command (payload = str) when allowed.
std::uint64_t SendWorldCommandType3(char* self, const void* str) {
    std::uint8_t authenticated = F(std::uint8_t, self, 0x32a6);
    std::int32_t stage = F(std::int32_t, self, 0xa28);
    if (authenticated == 0 || stage != 6) {
        // "NATIVE-GUARD dropped a type-3 world command (authenticated=%d stage=%d; ..."
        sub_140305160(GB_GP(const char, 0x140bdcfb8), static_cast<std::uint32_t>(authenticated), stage);
        return 0;
    }
    ByteVector vec;
    sub_14073e8b0(&vec, 3, str);
    std::uint8_t* b = vec.begin;
    std::uint8_t* c = vec.cap;
    struct Guard {
        std::uint8_t* b;
        std::uint8_t* c;
        ~Guard() {
            if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(c - b));
        }
    } g{b, c};
    vec.begin = b;
    vec.cap = c;
    std::uint64_t r = sub_1405bd990(self + 0xf40, F(std::uint64_t, self, 0xf48), &vec, 1);
    if (b == nullptr) return r;
    return static_cast<std::uint8_t>(r);  // g: operator delete(begin, cap - begin)
}

// ---------------------------------------------------------------------------
// 0x140146780
void* ResetAndRestartPos2d(char* self) {
    F(std::uint8_t, self, 0xaa0) = 0;
    F(std::uint8_t, self, 0xaa9) = 0;
    F(std::uint8_t, self, 0x3178) = 1;
    if (F(void*, self, 0xa38) != nullptr) {
        std::uint32_t v;
        if (F(std::uint8_t, sub_140008d50(), 0x1e4) != 0)
            v = F(std::uint32_t, sub_140008d50(), 0x1cc);
        else
            v = F(std::uint32_t, sub_140008d50(), 0x1d4);
        F(std::uint32_t, self, 0x31a4) = v;
        sub_1405f1340(F(void*, self, 0xa38));
        sub_1405ed760(F(void*, self, 0xa38), 0);
    }
    if (F(void*, self, 0xa90) != nullptr) {
        void* app = sub_140008d50();
        sub_1405f3ae0(F(void*, self, 0xa90), 1, 300, 0,
                      static_cast<std::uint32_t>(static_cast<std::uint8_t>(F(std::uint8_t, app, 0x1e4) ^ 1)));
        sub_1405f1340(F(void*, self, 0xa90));
        LocalStr name;
        name.s.buf[0] = 'p';
        name.s.buf[1] = 'o';
        name.s.buf[2] = 's';
        name.s.buf[3] = '2';
        name.s.buf[4] = 'd';
        name.s.buf[5] = 0;
        name.s.n = 5;
        // screen size (.refptr 0x140d099a0 / 0x140d099b0) * {0.5f, 0.16f}
        const float* k = GB_GP(const float, 0x140bde340);
        float pos[2];
        pos[0] = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)) * k[0];
        pos[1] = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) * k[1];
        sub_1405eea60(F(void*, self, 0xa90), &name.s, pos, 500, 1, 0);
        name.DisposeNow();
    }
    char* st = F(char*, sub_140008d50(), 0x9b8);
    F(std::uint64_t, st, 0x18) = 0;
    F(std::uint8_t, st, 0x00) = 0;
    st = F(char*, sub_140008d50(), 0x9b8);
    F(std::uint8_t, st, 0x01) = 0;
    F(std::uint64_t, st, 0x20) = 0;
    return st;
}

}  // namespace gt::platform

GB_HOOK(0x140145180, gt::platform::W6ATraceFunction)
GB_HOOK(0x140145b80, gt::platform::ItemUpdateStep)
GB_HOOK(0x1401466a0, gt::platform::SendWorldCommandType3)
GB_HOOK(0x140146780, gt::platform::ResetAndRestartPos2d)
