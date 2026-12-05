// Batch gt-0298 (work/batches.json index 297): 40 gt-app functions
// 0x140449000..0x14044ccd0 - native self-test / verification harness lambdas.
//
// Most functions are std::function<std::string()> invokers of check lambdas:
// _M_invoke(std::string* result, const _Any_data& closure) returning the
// result pointer.  An empty result string means PASS, otherwise it is the
// failure text.  The others are std::function<void(...)> handlers that append
// a line to the harness event log.
//
// Harness helpers in the original (not part of this batch):
//   0x140434100  std::string* ExpectExactlyOnce(std::string* out, const std::string& prefix)
//                ("" when exactly one event starts with prefix, else "expected 1 x '...'")
//   0x140433f20  unsigned CountEvents(const std::string& prefix)
//   0x140433ff0  std::string* JoinEvents(std::string* out)   (events since the mark)
//   0x140434a10  std::string* ExpectNoEffect(std::string* out)
//   0x140437200  check lambda (out, closure) used by 0x14044c2f0
//   0x14008a470  std::vector<std::string>::_M_realloc_append(const std::string&)
//
// String building in the original is the inlined libstdc++ (GCC 16) code of
// std::string(const char*), std::to_string(int), operator+ and the move
// constructor; it is written here with the same libstdc++ operations
// (out-of-line members bind to the original instances).  Landing pads: locals
// are destroyed by their destructors; where the original also disposes the
// already-built result on unwind, an armed guard does the same.
//
// Translated from Hex-Rays (rebuild-asm/ida-full, chunk 140444020.c) and
// checked against out/cache/text.dis.
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <new>
#include <string>
#include <utility>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_297_types.hpp"

extern "C" {
__declspec(dllimport) unsigned long __stdcall GetTickCount(void);

void* sub_140434100(void* out_str, const void* prefix);   // ExpectExactlyOnce
std::uint32_t sub_140433f20(const void* prefix);          // CountEvents
void* sub_140433ff0(void* out_str);                       // JoinEvents
void* sub_140434a10(void* out_str);                       // ExpectNoEffect
void* sub_140437200(void* out_str, void* closure);        // check lambda
void sub_14008a470(void* vec, const void* str);           // vector<string>::_M_realloc_append(const&)
void sub_140297e00(void* p);
void sub_1402dc080(void* p);
void sub_1405d0660(void* self, void* name, int flag);
void sub_14008d190(void* sig, void* arg);                 // signal<...>::operator()
void* sub_14030d300(void);
void sub_14030be80(void* self);
void sub_1405b66f0(void* self);
void sub_140453cb0(void* self);
// libstdc++ runtime (original instances)
void sub_140ad2260(void* str, std::uint64_t n);                       // string::reserve
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);       // string::_M_append
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1,
                    const char* s, std::uint64_t len2);               // string::_M_replace
[[noreturn]] void sub_140b99a30(const char* what);                    // std::__throw_length_error
}

namespace gt::testharness {
namespace {

using Closure = void* const*;   // const _Any_data&: first qword = captured value
using BoolInvoker = bool (*)(void*);   // std::function<bool()>::_M_invoker
using VoidInvoker = void (*)(void*);   // std::function<void()>::_M_invoker

// libstdc++ __cxx11::basic_string<char> layout (GCC 16)
struct RawStr {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(RawStr) == sizeof(std::string), "std::string layout");

constexpr std::uint64_t kStrMax = 0x7ffffffffffffffeull;   // max_size()

// "basic_string::append" literal of the original
inline const char* AppendWhat() { return GB_GP(const char, 0x140c539b3); }

// Inlined append(const char*, n): length check, then _M_append.
inline std::string* AppendChecked(std::string* s, const char* p, std::uint64_t n) {
    if (kStrMax - s->size() < n) sub_140b99a30(AppendWhat());
    return static_cast<std::string*>(sub_140ad2390(s, p, n));
}

// Inlined insert(0, s, n) of operator+(const char*, string&&).
inline std::string* InsertFront(std::string* s, const char* p, std::uint64_t n) {
    return static_cast<std::string*>(sub_140acf670(s, 0, 0, p, n));
}

// Inlined std::to_string(int) into an empty string: reserve(neg + len),
// '-' at [0], digits at [neg], terminator, length.
inline void ToStringInto(std::string* out, std::int32_t v) {
    const bool neg = v < 0;
    const std::uint32_t uval = neg ? 0u - static_cast<std::uint32_t>(v) : static_cast<std::uint32_t>(v);
    const unsigned len = std::__detail::__to_chars_len(uval);
    const std::uint64_t n = static_cast<std::uint64_t>(neg) + len;
    sub_140ad2260(out, n);
    RawStr* r = reinterpret_cast<RawStr*>(out);
    r->p[0] = '-';
    std::__detail::__to_chars_10_impl(r->p + static_cast<unsigned>(neg), len, uval);
    r->p[n] = 0;
    r->len = n;
}

// Inlined "<lit>" + s (const string&): reserve(n + size), append both.
inline void ConcatLitStr(std::string* out, const char* lit, std::uint64_t n, const std::string* s) {
    sub_140ad2260(out, s->size() + n);
    AppendChecked(out, lit, n);
    AppendChecked(out, s->data(), s->size());
}

// Result already constructed; disposed if a later call unwinds (as the
// original landing pads do).
struct ResultGuard {
    std::string* r;
    bool armed;
    ~ResultGuard() {
        if (armed) r->~basic_string();
    }
};

inline std::string* ExpectOnce(std::string* r, const std::string* prefix) {
    return static_cast<std::string*>(sub_140434100(r, prefix));
}

inline std::uint32_t CountEvents(const std::string* prefix) { return sub_140433f20(prefix); }

inline std::string JoinEvents() {
    std::string s;
    // sub_140433ff0 constructs into the (uninitialised) out string
    s.~basic_string();
    sub_140433ff0(&s);
    return s;
}

// g_events.push_back(s) (copy), harness event log at 0x140ded8c0.
inline void LogPush(const std::string& s) {
    std::string* end = GB_G(std::string*, 0x140ded8c8);
    if (end != GB_G(std::string*, 0x140ded8d0)) {
        ::new (static_cast<void*>(end)) std::string(s);
        GB_G(std::string*, 0x140ded8c8) = GB_G(std::string*, 0x140ded8c8) + 1;
    } else {
        sub_14008a470(GB_GP(void, 0x140ded8c0), &s);
    }
}

inline std::string* ExpectOnceLit(std::string* r, const char* lit) {
    std::string key(lit);
    ExpectOnce(r, &key);
    return r;
}

// Inlined App::Save path (devirtualised vtable slot 0x40 == 0x140453cb0).
inline void AppSaveSlot40(std::uint8_t* app) {
    using V = void(void*);
    V* f40 = GB_VCALL(V, app, 0x40);
    if (reinterpret_cast<void*>(f40) != reinterpret_cast<void*>(&sub_140453cb0)) {
        f40(app);
        return;
    }
    {
        std::string name("save.dat");
        sub_1405d0660(app + 0xd5a8, &name, 1);
    }
    if (GB_FIELD(std::uint8_t, app, 0x10ea6) != 0)
        GB_FIELD(std::uint32_t, app, 0xa84) = static_cast<std::uint32_t>(GetTickCount()) + 20000;
    if (GB_FIELD(std::uint8_t, app, 0x858) == 0) {
        GB_FIELD(std::uint8_t, app, 0x858) = 1;
        sub_14008d190(GB_FIELD(void*, app, 0x88), nullptr);
        sub_14008d190(GB_FIELD(void*, app, 0xa0), nullptr);
    }
    void* obj = sub_14030d300();
    V* ff0 = GB_VCALL(V, obj, 0xf0);
    if (reinterpret_cast<void*>(ff0) == reinterpret_cast<void*>(&sub_14030be80)) return;
    if (reinterpret_cast<void*>(ff0) == reinterpret_cast<void*>(&sub_1405b66f0)) return;
    ff0(obj);
}

}  // namespace

// ---------------------------------------------------------------------------
// ExpectExactlyOnce(<literal>) checks
// ---------------------------------------------------------------------------

std::string* sub_140449000(std::string* r) { return ExpectOnceLit(r, "storeReq|"); }
std::string* sub_140449080(std::string* r) { return ExpectOnceLit(r, "storeReq|"); }

// 0x140449100: ExpectOnce("killStoreMenu"); if it passed but the App's
// store-menu predicate (std::function<bool()> at +0xe1b0) still holds, fail.
std::string* sub_140449100(std::string* r, Closure c) {
    {
        std::string key("killStoreMenu");
        ExpectOnce(r, &key);
    }
    ResultGuard g{r, true};
    if (r->size() == 0) {
        std::uint8_t* app = static_cast<std::uint8_t*>(c[0]);
        if (GB_FIELD(void*, app, 0xe1c0) != nullptr &&
            GB_FIELD(BoolInvoker, app, 0xe1c8)(app + 0xe1b0)) {
            r->assign("store menu still active");
        }
    }
    g.armed = false;
    return r;
}

std::string* sub_1404491f0(std::string* r) { return ExpectOnceLit(r, "storeRes|"); }
std::string* sub_140449270(std::string* r) { return ExpectOnceLit(r, "storeRes|"); }
std::string* sub_1404492f0(std::string* r) { return ExpectOnceLit(r, "zoom|1.500000|250"); }
std::string* sub_1404493a0(std::string* r) { return ExpectOnceLit(r, "pinchMod|0.750000"); }
std::string* sub_140449450(std::string* r) { return ExpectOnceLit(r, "joinFailed"); }
std::string* sub_1404494d0(std::string* r) { return ExpectOnceLit(r, "particle|1|300|400"); }
std::string* sub_140449580(std::string* r) { return ExpectOnceLit(r, "particleV2|1|300|400"); }
std::string* sub_140449630(std::string* r) {
    return ExpectOnceLit(
        r, "notify|interface/large/friend_button.rttex|W6 dummy notification|audio/hub_open.wav|0");
}
std::string* sub_140449710(std::string* r) { return ExpectOnceLit(r, "tradeStart|W6REMOTE|7771"); }
std::string* sub_1404497c0(std::string* r) { return ExpectOnceLit(r, "betaSwitch|toggle"); }
std::string* sub_140449870(std::string* r) { return ExpectOnceLit(r, "betaSwitch|set"); }
std::string* sub_140449900(std::string* r) { return ExpectOnceLit(r, "iapConfirmed|5"); }
std::string* sub_140449990(std::string* r) { return ExpectOnceLit(r, "reconnectRequested"); }
std::string* sub_140449a40(std::string* r) { return ExpectOnceLit(r, "worldCleared"); }

// ---------------------------------------------------------------------------
// count / join based checks
// ---------------------------------------------------------------------------

// 0x140449ac0
std::string* sub_140449ac0(std::string* r, Closure c) {
    std::uint8_t* app = static_cast<std::uint8_t*>(c[0]);
    if (GB_FIELD(std::uint32_t, app, 0xdc28) != 0 && GB_FIELD(std::uint32_t, app, 0xdc2c) != 0) {
        std::string key("console|");
        if (CountEvents(&key) == 0) {
            sub_140434a10(r);
            return r;
        }
        ::new (static_cast<void*>(r)) std::string("counters not incremented or handler ran after a bad list");
        return r;
    }
    ::new (static_cast<void*>(r)) std::string("counters not incremented or handler ran after a bad list");
    return r;
}

// 0x140449c10
std::string* sub_140449c10(std::string* r) {
    std::string key("console|");
    if (CountEvents(&key) == 0) {
        ::new (static_cast<void*>(r)) std::string();
        return r;
    }
    ::new (static_cast<void*>(r)) std::string("handler ran after a bad list");
    return r;
}

// 0x140449d00
std::string* sub_140449d00(std::string* r) {
    std::string key("console|");
    if (CountEvents(&key) == 1) {
        ::new (static_cast<void*>(r)) std::string();
        return r;
    }
    std::string ev = JoinEvents();
    ::new (static_cast<void*>(r)) std::string(std::move(*InsertFront(&ev, "expected one (empty) console line, ev: ", 39)));
    return r;
}

// 0x140449fc0
std::string* sub_140449fc0(std::string* r) {
    std::string key("bubble|");
    if (CountEvents(&key) == 0) {
        ::new (static_cast<void*>(r)) std::string();
        return r;
    }
    std::string ev = JoinEvents();
    ::new (static_cast<void*>(r)) std::string(std::move(*InsertFront(&ev, "bubble shown for a netID with no object: ", 41)));
    return r;
}

// 0x14044a280
std::string* sub_14044a280(std::string* r, Closure c) {
    std::uint8_t* app = static_cast<std::uint8_t*>(c[0]);
    if (GB_FIELD(std::int32_t, app, 0xebf0) != 1234) {
        ::new (static_cast<void*>(r)) std::string("OnSetBux did not store the gem count word (+0xfc)");
        return r;
    }
    if (GB_FIELD(void*, app, 0xe068) != nullptr && GB_FIELD(BoolInvoker, app, 0xe070)(app + 0xe058)) {
        std::string key("gems|1234|");
        ExpectOnce(r, &key);
        return r;
    }
    std::string key("gems|");
    if (CountEvents(&key) == 0) {
        ::new (static_cast<void*>(r)) std::string();
        return r;
    }
    std::string ev = JoinEvents();
    ::new (static_cast<void*>(r)) std::string(std::move(*InsertFront(&ev, "gemsChanged without a HUD counter: ", 35)));
    return r;
}

// 0x14044a650
std::string* sub_14044a650(std::string* r) {
    std::string k1("itemEffect|");
    std::uint32_t c1 = CountEvents(&k1);
    std::string k2("tradeItemEffect");
    if (CountEvents(&k2) + c1 != 0) {
        ::new (static_cast<void*>(r)) std::string();
        return r;
    }
    std::string ev = JoinEvents();
    ::new (static_cast<void*>(r)) std::string(std::move(*InsertFront(&ev, "no effect route reached: ", 25)));
    return r;
}

// 0x14044a990
std::string* sub_14044a990(std::string* r) {
    std::string k1("itemEffect|");
    std::uint32_t c1 = CountEvents(&k1);
    std::string k2("tradeItemEffect");
    if (CountEvents(&k2) + c1 == 0) {
        ::new (static_cast<void*>(r)) std::string();
        return r;
    }
    std::string ev = JoinEvents();
    ::new (static_cast<void*>(r)) std::string(std::move(*InsertFront(&ev, "mode 2 without an object produced an effect: ", 45)));
    return r;
}

// 0x14044acd0
std::string* sub_14044acd0(std::string* r) {
    std::string key("tradeStatus|");
    if (CountEvents(&key) == 1) {
        ::new (static_cast<void*>(r)) std::string();
        return r;
    }
    std::string ev = JoinEvents();
    ::new (static_cast<void*>(r)) std::string(std::move(*InsertFront(&ev, "expected tradeStatus: ", 22)));
    return r;
}

// ---------------------------------------------------------------------------
// checks with a captured int / string
// ---------------------------------------------------------------------------

// 0x14044afa0: ExpectOnce("rpc|OnSetPos|" + to_string(captured int))
std::string* sub_14044afa0(std::string* r, const std::int32_t* cap) {
    std::string num;
    ToStringInto(&num, *cap);
    std::string key(std::move(*InsertFront(&num, "rpc|OnSetPos|", 13)));
    ExpectOnce(r, &key);
    return r;
}

// 0x14044b340: identical lambda
std::string* sub_14044b340(std::string* r, const std::int32_t* cap) {
    std::string num;
    ToStringInto(&num, *cap);
    std::string key(std::move(*InsertFront(&num, "rpc|OnSetPos|", 13)));
    ExpectOnce(r, &key);
    return r;
}

// 0x14044b6e0: ExpectOnce("bubble|" + to_string(netID) + "|W6 dummy bubble")
std::string* sub_14044b6e0(std::string* r, const std::int32_t* cap) {
    std::string num;
    ToStringInto(&num, *cap);
    std::string a(std::move(*InsertFront(&num, "bubble|", 7)));
    std::string key(std::move(*AppendChecked(&a, "|W6 dummy bubble", 16)));
    ExpectOnce(r, &key);
    return r;
}

// 0x14044bb60: closure -> {std::string name (+0); int value (+0x20)}:
// ExpectOnce("rpc|" + name + "|" + to_string(value))
std::string* sub_14044bb60(std::string* r, Closure c) {
    std::uint8_t* cap = static_cast<std::uint8_t*>(c[0]);
    std::string num;
    ToStringInto(&num, GB_FIELD(std::int32_t, cap, 0x20));
    std::string a;
    ConcatLitStr(&a, "rpc|", 4, &GB_FIELD(const std::string, cap, 0x0));
    std::string b(std::move(*AppendChecked(&a, "|", 1)));
    // operator+(string&&, string&&)
    std::string* joined;
    const std::uint64_t size = b.size() + num.size();
    if (size > b.capacity() && size <= num.capacity())
        joined = InsertFront(&num, b.data(), b.size());
    else
        joined = AppendChecked(&b, num.data(), num.size());
    std::string key(std::move(*joined));
    ExpectOnce(r, &key);
    return r;
}

// 0x14044c1a0
std::string* sub_14044c1a0(std::string* r, Closure c) {
    ExpectOnceLit(r, "dialog|");
    ResultGuard g{r, true};
    sub_140297e00(static_cast<std::uint8_t*>(c[0]) + 0xbb38);
    g.armed = false;
    return r;
}

// 0x14044c240: identical lambda
std::string* sub_14044c240(std::string* r, Closure c) {
    ExpectOnceLit(r, "dialog|");
    ResultGuard g{r, true};
    sub_140297e00(static_cast<std::uint8_t*>(c[0]) + 0xbb38);
    g.armed = false;
    return r;
}

// 0x14044c2f0: forwards (out, closure) to the check at 0x140437200
std::string* sub_14044c2f0(std::string* r, void* closure) {
    sub_140437200(r, closure);
    return r;
}

// 0x14044c310
std::string* sub_14044c310(std::string* r, Closure c) {
    ExpectOnceLit(r, "tradeEnd");
    ResultGuard g{r, true};
    sub_1402dc080(static_cast<std::uint8_t*>(c[0]) + 0xc4f0);
    g.armed = false;
    return r;
}

// ---------------------------------------------------------------------------
// void lambdas
// ---------------------------------------------------------------------------

// 0x14044c3b0: closure -> {App* app; u32* out}
std::int32_t* sub_14044c3b0(Closure c) {
    void** cap = static_cast<void**>(c[0]);
    std::uint8_t* app = static_cast<std::uint8_t*>(cap[0]);
    GB_FIELD(std::uint32_t, app, 0xedc0) = 0;
    AppSaveSlot40(app);
    std::uint8_t* app2 = static_cast<std::uint8_t*>(cap[0]);
    GB_VCALL(void(void*), app2, 0x48)(app2);
    std::int32_t* out = static_cast<std::int32_t*>(cap[1]);
    *out = GB_FIELD(std::int32_t, static_cast<std::uint8_t*>(cap[0]), 0xedc0);
    return out;
}

// 0x14044c500: closure holds App*
std::uint64_t sub_14044c500(Closure c) {
    AppSaveSlot40(static_cast<std::uint8_t*>(c[0]));
    std::uint8_t* app = static_cast<std::uint8_t*>(c[0]);
    GB_FIELD(std::uint32_t, app, 0xa84) = 1;
    return GB_VCALL(std::uint64_t(void*), app, 0x48)(app);
}

// 0x14044c650: handler(const std::string& s) -> log "console|" + s
void sub_14044c650(Closure, const std::string* s) {
    std::string line;
    ConcatLitStr(&line, "console|", 8, s);
    LogPush(line);
}

// 0x14044c800
void sub_14044c800() {
    std::string line("reconnectRequested");
    LogPush(line);
}

// 0x14044c980: closure holds std::function<void()>*; log, then call it if set
void sub_14044c980(Closure c) {
    std::uint8_t* fn = static_cast<std::uint8_t*>(c[0]);
    {
        std::string line("killStoreMenu");
        LogPush(line);
    }
    if (GB_FIELD(void*, fn, 0x10) != nullptr) GB_FIELD(VoidInvoker, fn, 0x18)(fn);
}

// 0x14044ca60: handler(const std::string& s) -> log "overlay|" + s
void sub_14044ca60(Closure, const std::string* s) {
    std::string line;
    ConcatLitStr(&line, "overlay|", 8, s);
    LogPush(line);
}

// 0x14044cc10
void sub_14044cc10() {
    std::string line("joinFailed");
    LogPush(line);
}

}  // namespace gt::testharness

GB_HOOK(0x140449000, gt::testharness::sub_140449000)
GB_HOOK(0x140449080, gt::testharness::sub_140449080)
GB_HOOK(0x140449100, gt::testharness::sub_140449100)
GB_HOOK(0x1404491f0, gt::testharness::sub_1404491f0)
GB_HOOK(0x140449270, gt::testharness::sub_140449270)
GB_HOOK(0x1404492f0, gt::testharness::sub_1404492f0)
GB_HOOK(0x1404493a0, gt::testharness::sub_1404493a0)
GB_HOOK(0x140449450, gt::testharness::sub_140449450)
GB_HOOK(0x1404494d0, gt::testharness::sub_1404494d0)
GB_HOOK(0x140449580, gt::testharness::sub_140449580)
GB_HOOK(0x140449630, gt::testharness::sub_140449630)
GB_HOOK(0x140449710, gt::testharness::sub_140449710)
GB_HOOK(0x1404497c0, gt::testharness::sub_1404497c0)
GB_HOOK(0x140449870, gt::testharness::sub_140449870)
GB_HOOK(0x140449900, gt::testharness::sub_140449900)
GB_HOOK(0x140449990, gt::testharness::sub_140449990)
GB_HOOK(0x140449a40, gt::testharness::sub_140449a40)
GB_HOOK(0x140449ac0, gt::testharness::sub_140449ac0)
GB_HOOK(0x140449c10, gt::testharness::sub_140449c10)
GB_HOOK(0x140449d00, gt::testharness::sub_140449d00)
GB_HOOK(0x140449fc0, gt::testharness::sub_140449fc0)
GB_HOOK(0x14044a280, gt::testharness::sub_14044a280)
GB_HOOK(0x14044a650, gt::testharness::sub_14044a650)
GB_HOOK(0x14044a990, gt::testharness::sub_14044a990)
GB_HOOK(0x14044acd0, gt::testharness::sub_14044acd0)
GB_HOOK(0x14044afa0, gt::testharness::sub_14044afa0)
GB_HOOK(0x14044b340, gt::testharness::sub_14044b340)
GB_HOOK(0x14044b6e0, gt::testharness::sub_14044b6e0)
GB_HOOK(0x14044bb60, gt::testharness::sub_14044bb60)
GB_HOOK(0x14044c1a0, gt::testharness::sub_14044c1a0)
GB_HOOK(0x14044c240, gt::testharness::sub_14044c240)
GB_HOOK(0x14044c2f0, gt::testharness::sub_14044c2f0)
GB_HOOK(0x14044c310, gt::testharness::sub_14044c310)
GB_HOOK(0x14044c3b0, gt::testharness::sub_14044c3b0)
GB_HOOK(0x14044c500, gt::testharness::sub_14044c500)
GB_HOOK(0x14044c650, gt::testharness::sub_14044c650)
GB_HOOK(0x14044c800, gt::testharness::sub_14044c800)
GB_HOOK(0x14044c980, gt::testharness::sub_14044c980)
GB_HOOK(0x14044ca60, gt::testharness::sub_14044ca60)
GB_HOOK(0x14044cc10, gt::testharness::sub_14044cc10)
