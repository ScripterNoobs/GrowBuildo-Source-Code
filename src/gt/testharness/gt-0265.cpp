// Batch gt-0265 (index 264): 26 gt-app functions 0x1403c5a80..0x1403cbb30
// (live test harness: inventory item selection step, "LIVE rx" event log
// lambdas, boost::function managers of empty functors, static destructors,
// tile description string, GT_FISHING_BAIT, live tile break driver).
//
// Globals used here (all owned by original code, reached through GB_G):
//   0x140deee54 u32 select-step state, 0x140deee58 u32 retry count,
//   0x140deee5c u32 step timestamp (ms)
//   0x140deeea0 std::vector<std::string> "LIVE rx" history (end 0x...ea8, cap 0x...eb0)
//   0x140deeed0 std::vector<std::string> sound history
//   0x140deee70 std::string last dialog text
//   0x140deeebc / 0x140deeec0 / 0x140deeec8 u32 event counters
//
// Exception landing pads follow the decoded LSDA call-site tables
// (gb-analysis-scratch/tools/lsda.py): local std::string objects are guard
// objects that run the original _M_dispose on unwinding; calls that lie
// outside the original call-site table (std::to_string, reserve) are kept in
// noexcept helpers (terminate on throw, as in the original).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime / imports
void sub_140af1ff0(void* p, std::uint64_t size);                         // operator delete(void*, size_t)
void sub_140acf650(void* s);                                              // basic_string::_M_dispose
void sub_140ad2260(void* s, std::uint64_t n);                             // basic_string::reserve
void* sub_140ad2390(void* s, const char* p, std::uint64_t n);             // basic_string::_M_append
void* sub_140acf670(void* s, std::uint64_t pos, std::uint64_t n1, const char* p,
                    std::uint64_t n2);                                    // basic_string::_M_replace
char* sub_140ad2550(void* s, std::uint64_t* cap, std::uint64_t old);      // basic_string::_M_create
void sub_140ad2440(void* dst, const void* src);                           // basic_string::_M_assign
void sub_1400883a0(void* s, const char* p, std::uint64_t n);              // basic_string::_M_construct
void sub_14008a470(void* vec, const void* s);                             // vector<string>::_M_realloc_append(const&)
void sub_14015d8b0(void* vec, void* s);                                   // vector<string>::emplace_back(&&)
void sub_140001520(void* out, std::int32_t v);                            // std::to_string(int)
void sub_140001770(void* out, std::uint32_t v);                           // std::to_string(unsigned)
[[noreturn]] void sub_140b99a30(const char* msg);                         // __throw_length_error
[[noreturn]] void sub_140b99a80(const char* msg);                         // __throw_out_of_range
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                    // __throw_out_of_range_fmt
bool sub_140a847f0(const void* a, const void* b);                         // type_info equality
std::uint64_t sub_140a3ac60(const void* s, const char* p, std::uint64_t pos,
                            std::uint64_t n);                             // string::find
int sub_140af2500(void* guard);                                           // __cxa_guard_acquire
void sub_140af2630(void* guard);                                          // __cxa_guard_release
void* __acrt_iob_func(unsigned idx);
int fflush(void* f);
char* getenv(const char* name);
int atoi(const char* s);
void sub_140305160(const char* fmt, ...);                                 // printf-like log

// original game code
std::int32_t sub_140744440(void* inventory, std::int32_t item);           // item count
void sub_140089660(void* p);
void sub_1402ce470(void* p);
void sub_1402ce540(void* p);
float sub_1402cdf50(void* p);
void sub_1402ce160(float* out, void* p);
void sub_1402cdf80(float* out, void* p, std::uint64_t idx);
void sub_140061ac0(void* app, float x, float y);                          // pointer press
void sub_1400ed0b0(void* app, float x, float y);                          // pointer release
void sub_1403bece0(void* tag, void* msg);                                 // LIVE rx log
void sub_1403beed0(void* rec);
void sub_1403c7aa0(std::int32_t a, std::uint32_t b, std::uint32_t c, std::uint8_t destroyed);
void sub_140006e40(void* conn);                                           // signals2 connection::disconnect
void sub_1400014a0(void* cnt);                                            // sp_counted_base::destroy (default)
}

namespace gt::testharness {

namespace {

template <typename T>
inline T& F(const void* base, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

constexpr std::uint64_t kMaxSize = 0x7ffffffffffffffeull;

// std::__cxx11::string layout
struct RawStr {
    char* p;
    std::uint64_t n;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawStr) == 32);
static_assert(offsetof(RawStr, buf) == 0x10);

// Local std::string; disposed with the original _M_dispose (also during
// unwinding).
struct LocalStr {
    RawStr s;
    LocalStr() {
        s.p = s.buf;
        s.n = 0;
        s.buf[0] = 0;
    }
    ~LocalStr() { sub_140acf650(&s); }
    LocalStr(const LocalStr&) = delete;
    LocalStr& operator=(const LocalStr&) = delete;
};

inline std::uint64_t Capacity(const RawStr* s) { return s->p == s->buf ? 15 : s->cap; }

// Inline move constructor (local buffer copied with len+1 bytes, heap
// storage stolen); the source is reset to empty.
inline void MoveFrom(RawStr* d, RawStr* s) {
    d->p = d->buf;
    if (s->p == s->buf) {
        __builtin_memcpy(d->buf, s->buf, s->n + 1);
    } else {
        d->p = s->p;
        d->cap = s->cap;
    }
    d->n = s->n;
    s->buf[0] = 0;
    s->p = s->buf;
    s->n = 0;
}

[[noreturn]] inline void ThrowAppend() { sub_140b99a30(GB_GP(const char, 0x140c3bf46)); }

// out = std::move(s) + lit   (operator+(string&&, const char*))
inline void AppendMove(RawStr* out, RawStr* s, const char* lit, std::uint64_t len) {
    if (kMaxSize - s->n < len) ThrowAppend();
    MoveFrom(out, static_cast<RawStr*>(sub_140ad2390(s, lit, len)));
}

// out = lit + std::move(s)   (operator+(const char*, string&&))
inline void PrependMove(RawStr* out, RawStr* s, const char* lit, std::uint64_t len) {
    MoveFrom(out, static_cast<RawStr*>(sub_140acf670(s, 0, 0, lit, len)));
}

// out = std::move(lhs) + std::move(rhs)   (libstdc++ operator+(&&, &&))
inline void ConcatMove(RawStr* out, RawStr* lhs, RawStr* rhs) {
    std::uint64_t size = lhs->n + rhs->n;
    RawStr* r;
    if (size > Capacity(lhs) && size <= Capacity(rhs)) {
        r = static_cast<RawStr*>(sub_140acf670(rhs, 0, 0, lhs->p, lhs->n));
    } else {
        if (kMaxSize - lhs->n < rhs->n) ThrowAppend();
        r = static_cast<RawStr*>(sub_140ad2390(lhs, rhs->p, rhs->n));
    }
    MoveFrom(out, r);
}

// std::string(src.data(), min(src.size(), maxn)) built inline.
inline void CopyPrefix(RawStr* d, const RawStr* src, std::uint64_t maxn) {
    std::uint64_t srcn = src->n;
    const char* sp = src->p;
    std::uint64_t n = srcn < maxn ? srcn : maxn;
    d->p = d->buf;
    if (srcn > 15) {
        std::uint64_t cap = n;
        char* p = sub_140ad2550(d, &cap, 0);
        d->p = p;
        d->cap = cap;
        n = cap;
    }
    if (n == 1)
        d->p[0] = sp[0];
    else if (n != 0)
        __builtin_memcpy(d->p, sp, n);
    d->n = n;
    d->p[n] = 0;
}

constexpr char kDigits[201] =
    "0001020304050607080910111213141516171819"
    "2021222324252627282930313233343536373839"
    "4041424344454647484950515253545556575859"
    "6061626364656667686970717273747576777879"
    "8081828384858687888990919293949596979899";

inline std::uint32_t DigitCount(std::uint32_t v) {
    std::uint32_t n = 1;
    for (;;) {
        if (v < 10) return n;
        if (v < 100) return n + 1;
        if (v < 1000) return n + 2;
        if (v < 10000) return n + 3;
        v /= 10000u;
        n += 4;
    }
}

inline void WriteDigits(char* first, std::uint32_t len, std::uint32_t val) {
    std::uint32_t pos = len - 1;
    while (val >= 100) {
        std::uint32_t num = (val % 100) * 2;
        val /= 100;
        first[pos] = kDigits[num + 1];
        first[pos - 1] = kDigits[num];
        pos -= 2;
    }
    if (val >= 10) {
        std::uint32_t num = val * 2;
        first[1] = kDigits[num + 1];
        first[0] = kDigits[num];
    } else {
        first[0] = static_cast<char>('0' + val);
    }
}

// Inlined std::to_string(int) (reserve, '-' at [0], digits, terminator).
// Outside the original call-site table: noexcept.
inline void ToStringInt(RawStr* s, std::int32_t v) noexcept {
    std::uint32_t neg = static_cast<std::uint32_t>(v) >> 31;
    std::uint32_t uval = v < 0 ? 0u - static_cast<std::uint32_t>(v) : static_cast<std::uint32_t>(v);
    std::uint32_t len = DigitCount(uval);
    std::uint64_t total = static_cast<std::uint64_t>(len) + neg;
    sub_140ad2260(s, total);
    s->p[0] = '-';
    WriteDigits(s->p + neg, len, uval);
    s->p[total] = 0;
    s->n = total;
}

// Inlined std::to_string(unsigned).  Outside the call-site table: noexcept.
inline void ToStringU(RawStr* s, std::uint32_t v) noexcept {
    std::uint32_t len = DigitCount(v);
    sub_140ad2260(s, len);
    WriteDigits(s->p, len, v);
    s->p[len] = 0;
    s->n = len;
}

inline void ToStringIntOrig(RawStr* s, std::int32_t v) noexcept { sub_140001520(s, v); }
inline void ToStringUOrig(RawStr* s, std::uint32_t v) noexcept { sub_140001770(s, v); }

// "LIVE rx" history vector<string> at 0x140deeea0: push_back(const&).
inline void PushLiveRx(const RawStr* s) {
    RawStr* end = GB_G(RawStr*, 0x140deeea8);
    if (end == GB_G(RawStr*, 0x140deeeb0)) {
        sub_14008a470(GB_GP(void, 0x140deeea0), s);
    } else {
        end->p = end->buf;
        sub_1400883a0(end, s->p, s->n);
        GB_G(std::uint64_t, 0x140deeea8) += 0x20;
    }
}

inline void LogLiveRx(const RawStr* s) {
    sub_140305160(GB_GP(const char, 0x140c3bf86), s->p);  // "LIVE rx %s"
    fflush(__acrt_iob_func(1));
}

// boost::detail::sp_counted_base::weak_release with destroy() devirtualised
// against the default implementation (then the deleting dtor is used).
inline void WeakRelease(char* cnt) {
    if (cnt == nullptr) return;
    if (__atomic_sub_fetch(&F<std::int32_t>(cnt, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
        void** vt = F<void**>(cnt, 0);
        if (vt[3] == reinterpret_cast<void*>(&sub_1400014a0))
            reinterpret_cast<void (*)(void*)>(vt[1])(cnt);
        else
            reinterpret_cast<void (*)(void*)>(vt[3])(cnt);
    }
}

// ~vector<std::string> on raw storage (begin, end, cap).
inline void DestroyStrVec(RawStr* b, RawStr* e, RawStr* cap_end) {
    for (RawStr* it = b; it != e; ++it)
        if (it->p != it->buf) sub_140af1ff0(it->p, it->cap + 1);
    if (b != nullptr)
        sub_140af1ff0(b, static_cast<std::uint64_t>(reinterpret_cast<char*>(cap_end) -
                                                    reinterpret_cast<char*>(b)));
}

// boost::function functor manager of an empty functor stored in place
// (manage_small with trivially copyable empty object): only
// check_functor_type (3) and get_functor_type (4, and any larger op) act.
inline void EmptyFunctorManager(void* in, void** out, std::uint32_t op, const void* ti) {
    if (op <= 2) return;
    if (op == 3) {
        out[0] = sub_140a847f0(out[0], ti) ? in : nullptr;
        return;
    }
    out[0] = const_cast<void*>(ti);
    F<std::uint16_t>(out, 8) = 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1403c5a80 (1003 bytes): "select inventory item" step of the live
// harness.  cap = {u64* ready, App* app, u32* now}.  Returns 0 while
// in progress, 1 when done, -1 (0xffffffff) on failure.
std::uint32_t SelectItemStep(void** cap, std::int32_t item) {
    char* app;
    if (*static_cast<std::uint64_t*>(cap[0]) != 0) {
        app = static_cast<char*>(cap[1]);
        if (sub_140744440(app + 0xeba8, item) == 0) return 0xffffffffu;
        if (F<std::int32_t>(app, 0xebe8) == item)
            return (*static_cast<std::uint32_t*>(cap[2]) - GB_G(std::uint32_t, 0x140deee5c)) > 0x12b;
        F<std::int32_t>(app, 0xebe8) = item;
        sub_140089660(F<void*>(app, 0xdfa8));
        GB_G(std::uint32_t, 0x140deee5c) = *static_cast<std::uint32_t*>(cap[2]);
        return 0;
    }
    std::uint32_t state = GB_G(std::uint32_t, 0x140deee54);
    if (state == 0) {
        sub_1402ce470(static_cast<char*>(cap[1]) + 0xc038);
        std::uint32_t now = *static_cast<std::uint32_t*>(cap[2]);
        GB_G(std::uint32_t, 0x140deee54) = 1;
        GB_G(std::uint32_t, 0x140deee5c) = now;
        return 0;
    }
    std::uint32_t* now_p = static_cast<std::uint32_t*>(cap[2]);
    std::uint32_t elapsed = *now_p - GB_G(std::uint32_t, 0x140deee5c);
    if (state == 1) {
        if (elapsed <= 0x257) return 0;
        float pos = sub_1402cdf50(static_cast<char*>(cap[1]) + 0xc038);
        app = static_cast<char*>(cap[1]);
        float limit = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) -
                      GB_G(float, 0x140c3dc00) * F<float>(app, 0xc31c);
        if (pos > limit) {
            float xy[2];
            sub_1402ce160(xy, app + 0xc038);
            float x = xy[0];
            float y = xy[1];
            sub_140061ac0(cap[1], x, y);
            sub_1400ed0b0(cap[1], x, y);
            GB_G(std::uint32_t, 0x140deee5c) = *static_cast<std::uint32_t*>(cap[2]);
            return 0;
        }
        std::uint16_t* end = F<std::uint16_t*>(app, 0xebb8);
        std::uint16_t* begin = F<std::uint16_t*>(app, 0xebb0);
        std::uint64_t count = 0;
        if (begin != end) {
            std::uint16_t* it = begin;
            while (it != end && static_cast<std::int32_t>(*it) != item) it += 2;
            if (it != end) {
                float xy[2];
                sub_1402cdf80(xy, app + 0xc038,
                              static_cast<std::uint64_t>(reinterpret_cast<char*>(it) -
                                                         reinterpret_cast<char*>(begin)) >> 2);
                float x = xy[0];
                float y = xy[1];
                sub_140061ac0(cap[1], x, y);
                sub_1400ed0b0(cap[1], x, y);
                std::uint32_t t = *static_cast<std::uint32_t*>(cap[2]);
                GB_G(std::uint32_t, 0x140deee54) = 2;
                GB_G(std::uint32_t, 0x140deee5c) = t;
                return 0;
            }
            count = static_cast<std::uint64_t>(static_cast<std::int64_t>(
                reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin)) >> 2);
        }
        // "SELECT FAIL id%u: not among %zu inventory entries"
        sub_140305160(GB_GP(const char, 0x140c3bed0), item, count);
        return 0xffffffffu;
    }
    if (state != 2) {
        if (elapsed > 0x257) {
            GB_G(std::uint64_t, 0x140deee54) = 0;
            return 1;
        }
        return 0;
    }
    if (elapsed <= 0x15d) return 0;
    app = static_cast<char*>(cap[1]);
    std::int32_t active = F<std::int32_t>(app, 0xebe8);
    if (active == item && F<std::int32_t>(app, 0xc350) == active) {
        sub_1402ce540(app + 0xc038);
        std::uint32_t t = *static_cast<std::uint32_t*>(cap[2]);
        GB_G(std::uint32_t, 0x140deee54) = 3;
        GB_G(std::uint32_t, 0x140deee5c) = t;
        return 0;
    }
    std::uint32_t retries = GB_G(std::uint32_t, 0x140deee58);
    if (retries <= 3) {
        GB_G(std::uint32_t, 0x140deee54) = 1;
        GB_G(std::uint32_t, 0x140deee58) = retries + 1;
        GB_G(std::uint32_t, 0x140deee5c) = *now_p;
        return 0;
    }
    std::uint64_t entries = static_cast<std::uint64_t>(
        (F<std::int64_t>(app, 0xebb8) - F<std::int64_t>(app, 0xebb0)) >> 2);
    // "SELECT FAIL id%u: active=%u selected=%u entries=%zu"
    sub_140305160(GB_GP(const char, 0x140c3bf08), item, active, F<std::uint32_t>(app, 0xc350),
                  entries);
    return 0xffffffffu;
}

// 0x1403c5e70 (112 bytes): std::map<u32, T>::at on the static map at
// 0x140deef90 (header) - returns &value (node+0x28).
void* StaticMapAt(std::uint32_t key) {
    char* header = GB_GP(char, 0x140deef90);
    char* x = GB_G(char*, 0x140deef98);
    if (x != nullptr) {
        char* y = header;
        while (x != nullptr) {
            char* l = F<char*>(x, 0x10);
            char* r = F<char*>(x, 0x18);
            if (F<std::uint32_t>(x, 0x20) < key) {
                x = r;
            } else {
                y = x;
                x = l;
            }
        }
        if (y != header && !(key < F<std::uint32_t>(y, 0x20))) return y + 0x28;
    }
    sub_140b99a80(GB_GP(const char, 0x140c3bf3c));  // "map::at"
}

// 0x1403c5ee0 (108 bytes): std::function<void(const std::string&)> invoker:
// logs msg with tag "console".
void LogConsole(void* /*functor*/, void* msg) {
    LocalStr tag;
    __builtin_memcpy(tag.s.buf, "console", 8);
    tag.s.n = 7;
    sub_1403bece0(&tag.s, msg);
}

// 0x1403c5f50 (108 bytes): same with tag "overlay".
void LogOverlay(void* /*functor*/, void* msg) {
    LocalStr tag;
    __builtin_memcpy(tag.s.buf, "overlay", 8);
    tag.s.n = 7;
    sub_1403bece0(&tag.s, msg);
}

// 0x1403c5fc0 (676 bytes): logs the first 200 chars of msg with tag "dialog".
void LogDialog(void* /*functor*/, const RawStr* msg) {
    LocalStr copy;
    CopyPrefix(&copy.s, msg, 200);
    LocalStr tag;
    __builtin_memcpy(tag.s.buf, "dialog", 7);
    tag.s.n = 6;
    sub_1403bece0(&tag.s, &copy.s);
}

// 0x1403c6270..0x1403c6510: boost::function managers of empty functors
// (typeinfo at the given original address).
void EmptyManager_c3daa0(void* in, void** out, std::uint32_t op) {
    EmptyFunctorManager(in, out, op, GB_GP(void, 0x140c3daa0));
}
void EmptyManager_c3da90(void* in, void** out, std::uint32_t op) {
    EmptyFunctorManager(in, out, op, GB_GP(void, 0x140c3da90));
}
void EmptyManager_c3da80(void* in, void** out, std::uint32_t op) {
    EmptyFunctorManager(in, out, op, GB_GP(void, 0x140c3da80));
}
void EmptyManager_c3da70(void* in, void** out, std::uint32_t op) {
    EmptyFunctorManager(in, out, op, GB_GP(void, 0x140c3da70));
}
void EmptyManager_c3da28(void* in, void** out, std::uint32_t op) {
    EmptyFunctorManager(in, out, op, GB_GP(void, 0x140c3da28));
}
void EmptyManager_c3da18(void* in, void** out, std::uint32_t op) {
    EmptyFunctorManager(in, out, op, GB_GP(void, 0x140c3da18));
}
void EmptyManager_c3da08(void* in, void** out, std::uint32_t op) {
    EmptyFunctorManager(in, out, op, GB_GP(void, 0x140c3da08));
}

// 0x1403c6580 (1234 bytes): logs to_string(value) + "|" + text with tag
// "bubble".
void LogBubble(void* /*functor*/, std::int32_t value, RawStr* text) {
    LocalStr num;
    ToStringInt(&num.s, value);
    LocalStr t1;
    MoveFrom(&t1.s, static_cast<RawStr*>(sub_140ad2390(&num.s, GB_GP(const char, 0x140c3bf44), 1)));
    LocalStr t2;
    AppendMove(&t2.s, &t1.s, text->p, text->n);
    LocalStr tag;
    __builtin_memcpy(tag.s.buf, "bubble", 7);
    tag.s.n = 6;
    sub_1403bece0(&tag.s, &t2.s);
}

// 0x1403c6a60 (8 bytes): forwards the record to 0x1403beed0.
void ForwardEffect(void* /*functor*/, void* rec) { sub_1403beed0(rec); }

// 0x1403c6a70 (356 bytes): atexit destructor of the static object pointed to
// by 0x140d04b80: four signals2 connections and a vector<string>.
void StaticDtor_d04b80() {
    char* o = GB_G(char*, 0x140d04b80);
    sub_140006e40(o + 0x88);
    WeakRelease(F<char*>(o, 0x90));
    sub_140006e40(o + 0x78);
    WeakRelease(F<char*>(o, 0x80));
    sub_140006e40(o + 0x68);
    WeakRelease(F<char*>(o, 0x70));
    sub_140006e40(o + 0x58);
    WeakRelease(F<char*>(o, 0x60));
    DestroyStrVec(F<RawStr*>(o, 0x38), F<RawStr*>(o, 0x40), F<RawStr*>(o, 0x48));
}

// 0x1403c6be0 (460 bytes): atexit destructor of the live-log statics at
// 0x140deee40..0x140deef18.
void StaticDtor_deee40() {
    sub_140006e40(GB_GP(void, 0x140deef08));
    WeakRelease(GB_G(char*, 0x140deef10));
    sub_140006e40(GB_GP(void, 0x140deeef8));
    WeakRelease(GB_G(char*, 0x140deef00));
    sub_140006e40(GB_GP(void, 0x140deeee8));
    WeakRelease(GB_G(char*, 0x140deeef0));
    DestroyStrVec(GB_G(RawStr*, 0x140deeed0), GB_G(RawStr*, 0x140deeed8), GB_G(RawStr*, 0x140deeee0));
    DestroyStrVec(GB_G(RawStr*, 0x140deeea0), GB_G(RawStr*, 0x140deeea8), GB_G(RawStr*, 0x140deeeb0));
    char* s = GB_G(char*, 0x140deee70);
    if (s != GB_GP(char, 0x140deee80)) sub_140af1ff0(s, GB_G(std::uint64_t, 0x140deee80) + 1);
}

// 0x1403c6db0 (3014 bytes): returns "fg" + fg + "/bg" + bg for the tile at
// (x, y) (u16 fields +0x14 / +0x16 of the 0xf8-byte tile).
RawStr* TileFgBgString(RawStr* result, char** grid_p, std::int32_t x, std::int32_t y) {
    char* grid = *grid_p;
    char* tiles = F<char*>(grid, 0x68);
    std::uint64_t idx = static_cast<std::uint32_t>(F<std::int32_t>(grid, 0x38) * y + x);
    std::uint64_t n = static_cast<std::uint64_t>((F<char*>(grid, 0x70) - tiles) >> 3) *
                      0xef7bdef7bdef7bdfull;
    if (idx >= n) sub_140b99ad0(GB_GP(const char, 0x140c3be80), idx, n);
    char* tile = tiles + idx * 0xf8;
    LocalStr bg;
    ToStringU(&bg.s, F<std::uint16_t>(tile, 0x16));
    LocalStr fg;
    ToStringU(&fg.s, F<std::uint16_t>(tile, 0x14));
    LocalStr t1;
    PrependMove(&t1.s, &fg.s, GB_GP(const char, 0x140c3bf5b), 2);  // "fg"
    LocalStr t2;
    AppendMove(&t2.s, &t1.s, GB_GP(const char, 0x140c3bf5e), 3);  // "/bg"
    ConcatMove(result, &t2.s, &bg.s);
    return result;
}

// 0x1403c7980 (119 bytes): static int = getenv("GT_FISHING_BAIT") ?
// atoi(...) : 2914.
std::int32_t FishingBaitId() {
    if (__atomic_load_n(GB_GP(std::uint8_t, 0x140def028), __ATOMIC_ACQUIRE) == 0 &&
        sub_140af2500(GB_GP(void, 0x140def028)) != 0) {
        std::int32_t v = 2914;
        if (getenv(GB_GP(const char, 0x140c3bf62)) != nullptr)
            v = atoi(getenv(GB_GP(const char, 0x140c3bf62)));
        GB_G(std::int32_t, 0x140def020) = v;
        sub_140af2630(GB_GP(void, 0x140def028));
    }
    return GB_G(std::int32_t, 0x140def020);
}

// 0x1403c7a00 (90 bytes): true when any string of the vector at 0x140deecf0
// contains `needle`.
std::uint32_t AnyLogContains(const RawStr* needle) {
    RawStr* end = GB_G(RawStr*, 0x140deecf8);
    RawStr* it = GB_G(RawStr*, 0x140deecf0);
    for (; it != end; ++it)
        if (sub_140a3ac60(it, needle->p, 0, needle->n) != ~0ull) return 1;
    return 0;
}

// 0x1403c7a60 (58 bytes)
std::uint32_t LiveFlagReady() {
    std::uint8_t f = GB_G(std::uint8_t, 0x140deed88);
    if (f == 0) return 0;
    if (GB_G(std::int32_t, 0x140deeca8) != 40) return 0;
    if (!(GB_G(double, 0x140deedb0) >= GB_G(double, 0x140c3dce0))) return 0;
    return GB_G(std::uint8_t, 0x140deed8a);
}

// 0x1403c7aa0 (2473 bytes): logs a tile hit event
// ("destroyed|" or "damaged|") + a + "|" + b + "|" + c.
void LogTileHit(std::int32_t a, std::uint32_t b, std::uint32_t c, std::uint8_t destroyed) {
    std::uint64_t pre_len;
    const char* pre;
    if (destroyed != 0) {
        GB_G(std::uint32_t, 0x140deeec0) += 1;
        pre_len = 10;
        pre = GB_GP(const char, 0x140c3bf7b);  // "destroyed|"
    } else {
        GB_G(std::uint32_t, 0x140deeebc) += 1;
        pre_len = 8;
        pre = GB_GP(const char, 0x140c3bf72);  // "damaged|"
    }
    LocalStr sc;
    ToStringUOrig(&sc.s, c);
    LocalStr sb;
    ToStringUOrig(&sb.s, b);
    LocalStr sa;
    ToStringIntOrig(&sa.s, a);
    LocalStr p;
    __builtin_memcpy(p.s.buf, pre, pre_len);
    p.s.buf[pre_len] = 0;
    p.s.n = pre_len;
    LocalStr t1;
    ConcatMove(&t1.s, &p.s, &sa.s);
    LocalStr t2;
    AppendMove(&t2.s, &t1.s, GB_GP(const char, 0x140c3bf44), 1);  // "|"
    LocalStr t3;
    ConcatMove(&t3.s, &t2.s, &sb.s);
    LocalStr t4;
    AppendMove(&t4.s, &t3.s, GB_GP(const char, 0x140c3bf44), 1);
    LocalStr t5;
    ConcatMove(&t5.s, &t4.s, &sc.s);
    PushLiveRx(&t5.s);
    LogLiveRx(&t5.s);
}

// 0x1403c8450 (19 bytes): std::function invoker forwarding to 0x1403c7aa0.
void LogTileHitInvoker(void* /*functor*/, std::int32_t a, std::uint32_t b, std::uint32_t c,
                       std::uint8_t destroyed) {
    sub_1403c7aa0(a, b, c, destroyed);
}

// 0x1403c8470 (1878 bytes): sound event: name + "|" + tile x + "|" + tile y
// into the sound history (0x140deeed0), then "sound|" + that line into the
// LIVE rx history.
void LogSound(void* /*functor*/, float x, float y, const RawStr* name) {
    {
        LocalStr sy;
        ToStringIntOrig(&sy.s, static_cast<std::int32_t>(y * GB_G(float, 0x140c3dd20)));
        LocalStr sx;
        ToStringIntOrig(&sx.s, static_cast<std::int32_t>(x * GB_G(float, 0x140c3dd20)));
        std::uint64_t nlen = name->n;
        const char* np = name->p;
        LocalStr s;
        sub_140ad2260(&s.s, nlen + 1);
        if (kMaxSize - s.s.n < nlen) ThrowAppend();
        sub_140ad2390(&s.s, np, nlen);
        if (s.s.n == kMaxSize) ThrowAppend();
        sub_140ad2390(&s.s, GB_GP(const char, 0x140c3bf44), 1);  // "|"
        LocalStr t1;
        ConcatMove(&t1.s, &s.s, &sx.s);
        LocalStr t2;
        AppendMove(&t2.s, &t1.s, GB_GP(const char, 0x140c3bf44), 1);
        LocalStr t3;
        ConcatMove(&t3.s, &t2.s, &sy.s);
        sub_14015d8b0(GB_GP(void, 0x140deeed0), &t3.s);
    }
    RawStr* last = GB_G(RawStr*, 0x140deeed8) - 1;
    std::uint64_t llen = last->n;
    const char* lp = last->p;
    LocalStr line;
    sub_140ad2260(&line.s, llen + 6);
    if (kMaxSize - line.s.n < 6) ThrowAppend();
    sub_140ad2390(&line.s, GB_GP(const char, 0x140c3bf91), 6);  // "sound|"
    if (kMaxSize - line.s.n < llen) ThrowAppend();
    sub_140ad2390(&line.s, lp, llen);
    PushLiveRx(&line.s);
    LogLiveRx(&line.s);
}

// 0x1403c8bd0 (913 bytes): dialog event: remembers the text in 0x140deee70
// and logs "dialog|" + first 160 chars.
void LogDialogEvent(void* /*functor*/, const RawStr* text) {
    GB_G(std::uint32_t, 0x140deeec8) += 1;
    sub_140ad2440(GB_GP(void, 0x140deee70), text);
    LocalStr copy;
    CopyPrefix(&copy.s, text, 160);
    LocalStr line;
    PrependMove(&line.s, &copy.s, GB_GP(const char, 0x140c3bf98), 7);  // "dialog|"
    PushLiveRx(&line.s);
    LogLiveRx(&line.s);
}

}  // namespace gt::testharness

GB_HOOK(0x1403c5a80, gt::testharness::SelectItemStep)
GB_HOOK(0x1403c5e70, gt::testharness::StaticMapAt)
GB_HOOK(0x1403c5ee0, gt::testharness::LogConsole)
GB_HOOK(0x1403c5f50, gt::testharness::LogOverlay)
GB_HOOK(0x1403c5fc0, gt::testharness::LogDialog)
GB_HOOK(0x1403c6270, gt::testharness::EmptyManager_c3daa0)
GB_HOOK(0x1403c62e0, gt::testharness::EmptyManager_c3da90)
GB_HOOK(0x1403c6350, gt::testharness::EmptyManager_c3da80)
GB_HOOK(0x1403c63c0, gt::testharness::EmptyManager_c3da70)
GB_HOOK(0x1403c6430, gt::testharness::EmptyManager_c3da28)
GB_HOOK(0x1403c64a0, gt::testharness::EmptyManager_c3da18)
GB_HOOK(0x1403c6510, gt::testharness::EmptyManager_c3da08)
GB_HOOK(0x1403c6580, gt::testharness::LogBubble)
GB_HOOK(0x1403c6a60, gt::testharness::ForwardEffect)
GB_HOOK(0x1403c6a70, gt::testharness::StaticDtor_d04b80)
GB_HOOK(0x1403c6be0, gt::testharness::StaticDtor_deee40)
GB_HOOK(0x1403c6db0, gt::testharness::TileFgBgString)
GB_HOOK(0x1403c7980, gt::testharness::FishingBaitId)
GB_HOOK(0x1403c7a00, gt::testharness::AnyLogContains)
GB_HOOK(0x1403c7a60, gt::testharness::LiveFlagReady)
GB_HOOK(0x1403c7aa0, gt::testharness::LogTileHit)
GB_HOOK(0x1403c8450, gt::testharness::LogTileHitInvoker)
GB_HOOK(0x1403c8470, gt::testharness::LogSound)
GB_HOOK(0x1403c8bd0, gt::testharness::LogDialogEvent)
