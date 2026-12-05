// Batch gt-0041 (index 40): gt-app functions at 0x1400a8470..0x1400aa49d.
// Mostly std::function invokers / managers of lambdas that capture the large
// application object (singleton at *[0x140d04b70] == 0x140dec030, 0x115f0
// bytes, constructed by sub_1400111d0), plus one boost::signals2
// signal_impl::nolock_connect instantiation (0x1400a9470).
//
// Translated from text/chunks/1400a8470.asm, out/cache/text.dis and the
// ida-full Hex-Rays output.  The owner objects are not identified yet, so
// every field is reached through GB_FIELD with the observed offset.
// std::function objects built on the stack are reproduced in the libstdc++
// layout (storage[2], manager, invoker) and call the ORIGINAL lambda
// managers/invokers; landing pads are reproduced with RAII guards.
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void sub_140acf650(void* str);                            // string::_M_dispose
void sub_140ad2260(void* str, std::uint64_t n);           // string::reserve
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                    std::uint64_t len2);                  // string::_M_replace
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);  // string::_M_append
[[noreturn]] void sub_140b99a30(const char* what);        // std::__throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);    // std::__throw_out_of_range_fmt
void* sub_140af2120(std::uint64_t size);                  // __cxa_allocate_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140af2410(void* obj);                            // __cxa_free_exception
void sub_140aa5ba0(void* self, const char* what);         // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* self);                           // std::logic_error::~logic_error
void sub_140abd5c0(void* self, const char* what);         // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* self);                           // std::runtime_error::~runtime_error
void sub_140ae6730(void* node, void* pos);                // _List_node_base::_M_hook
void* sub_140aec890(void* node, void* header);            // _Rb_tree_rebalance_for_erase

// original code
void sub_1400111d0(void* app);                            // application object constructor
std::uint64_t sub_140754e00(void* p, float x, float y, std::int32_t* out);
void sub_1400625a0(void* app, void* vec2, std::uint8_t flag);
std::uint64_t sub_1402f6f80(void* p, std::uint8_t v);
std::uint64_t sub_140134fd0(void* p);
void* sub_140097c50(void* functor);                       // lambda invoker (devirtualized call)
std::uint64_t sub_14079bfb0(std::uint32_t a, std::uint64_t b, void* c, std::int32_t x,
                            std::int32_t y);
void sub_1401bd2c0(void* p, void* obj, void* a3, void* a4, std::int32_t zero, void* fn_pair,
                   void* fn);
void sub_140017490(void* fn_pair);                        // destroys 2 std::function
std::int32_t sub_14081ea00(std::uint32_t id, void* a2, void* fns);
void sub_14002c3e0(void* fns5);                           // destroys 5 std::function
void sub_14073e8b0(void* out_vec, std::int32_t kind, void* str);
void sub_1405bd990(void* p, void* q, void* vec, std::uint32_t one);
void sub_1400b3510(void* out_sp, void* state, void* list);
void sub_1400b2d50(void* out_sp, void* slot, void* mutex);
void* sub_1400b2f90(void* list, void* key, void* it);
void sub_1400888e0(void* body, void* lock);
void sub_1400bdbc0(void* map, void* value);
void sub_140001a90(void* ctrl);                           // sp_counted_base::release
void sub_1400014a0(void* ctrl);                           // sp_counted_base::destroy (default)
void sub_14009da80(void* node);                           // map<string,...>::_M_erase
void sub_14038a790(void* p);
void sub_140365cc0(void* p, void* a, void* b);
void sub_14024b2a0(void* p);
std::uint64_t sub_1407cda80(void* p);
void* sub_1405cf700(void* cfg, void* key, void* variant);  // VariantDB::GetVarWithDefault
void sub_140088ca0(void* sig, void* variant);
void sub_140622750(void* variant);                        // Variant destructor

// lambda managers / invokers (original)
bool sub_1400a2fb0(void* dst, const void* src, int op);
void sub_1400a2f90();
void sub_1400a2bf0();
void sub_1400a35b0();
void sub_140099df0();
}

namespace gt::app {
namespace {

#define F(T, B, OFF) GB_FIELD(T, B, OFF)

using Manager = bool (*)(void* dst, const void* src, int op);

// libstdc++ std::function layout.
struct Fn {
    void* storage[2];
    Manager mgr;
    void* inv;
};
static_assert(sizeof(Fn) == 0x20);

struct FnGuard {
    Fn* f;
    bool armed = true;
    ~FnGuard() {
        if (armed && f->mgr != nullptr) f->mgr(f, f, 3);
    }
};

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

struct StrGuard {
    RawString* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

inline void StrInitEmpty(RawString* s) {
    s->buf[0] = 0;
    s->len = 0;
    s->ptr = s->buf;
}

inline void StrDispose(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// Inline basic_string move constructor (dst uninitialized), as emitted.
inline void StrMoveConstruct(RawString* dst, RawString* src) {
    dst->ptr = dst->buf;
    if (src->ptr != src->buf) {
        dst->ptr = src->ptr;
        dst->cap = src->cap;
    } else {
        std::uint32_t n = static_cast<std::uint32_t>(src->len + 1) & 0x3f;
        for (std::uint32_t i = 0; i < n; ++i) dst->buf[i] = src->buf[i];
    }
    dst->len = src->len;
    src->ptr = src->buf;
    src->buf[0] = 0;
    src->len = 0;
}

// Frees an allocation if the constructor running on it unwinds.
struct DeleteGuard {
    void* p;
    std::uint64_t size;
    ~DeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, size);
    }
};

struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

// Lazily constructed application singleton (pointer variable reached through
// the .refptr slot at 0x140d04b70).
inline char* App() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        {
            DeleteGuard g{app, 0x115f0};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

inline std::int32_t CvtTrunc(float v) { return _mm_cvttss_si32(_mm_set_ss(v)); }

}  // namespace

// ---------------------------------------------------------------------------
// 0x1400a8470: predicate. cap[0] -> **owner with vector<record[0x118]> at +8;
// index = u16 at cap[1]+0x14; true when record +0x36 has bit 1 set.
std::uint32_t RecordFlag2Set(void* const* cap) {
    char* owner = *static_cast<char**>(cap[0]);
    std::uint64_t idx = F(std::uint16_t, cap[1], 0x14);
    std::uintptr_t begin = F(std::uintptr_t, owner, 0x8);
    std::uintptr_t end = F(std::uintptr_t, owner, 0x10);
    std::uint64_t count =
        static_cast<std::uint64_t>(static_cast<std::int64_t>(end - begin) >> 3) * 0xaf8af8af8af8af8bull;
    if (idx >= count) return 0;
    std::uintptr_t rec = idx * 0x118 + begin;
    if (rec == 0) return 0;
    return (*reinterpret_cast<const std::uint8_t*>(rec + 0x36) >> 1) & 1;
}

// 0x1400a84d0: invoker (const vec2&, int&) -> bool.
std::uint64_t QueryAtPoint(void* const* cap, const float* pos, std::int32_t* out) {
    std::int32_t tmp;
    std::uint64_t r = sub_140754e00(cap[0], pos[0], pos[1], &tmp);
    if (static_cast<std::uint8_t>(r) != 0) *out = tmp;
    return r;
}

// 0x1400a8500: std::array<uint16_t, 9>::at on app+0xebc8.
std::uint32_t ArrayAtU16(void* const* cap, const std::int32_t* idx) {
    std::int64_t i = *idx;
    char* app = static_cast<char*>(cap[0]);
    if (static_cast<std::uint64_t>(i) > 8) {
        sub_140b99ad0(GB_GP(const char, 0x140bca788), static_cast<std::uint64_t>(i), 9);
    }
    return *reinterpret_cast<const std::uint16_t*>(app + i * 2 + 0xebc8);
}

// 0x1400a8530: send "action|wrench\n|netid|<id>\n" when connected (state 6).
void SendWrenchNetId(void* const* cap, const std::int32_t* netid) {
    char* app = static_cast<char*>(cap[0]);
    std::int32_t value = *netid;
    std::uint32_t uval = value < 0 ? 0u - static_cast<std::uint32_t>(value) : static_cast<std::uint32_t>(value);
    std::uint32_t neg = static_cast<std::uint32_t>(value) >> 31;

    static constexpr char kDigits[201] =
        "0001020304050607080910111213141516171819"
        "2021222324252627282930313233343536373839"
        "4041424344454647484950515253545556575859"
        "6061626364656667686970717273747576777879"
        "8081828384858687888990919293949596979899";

    RawString num;  // std::to_string(value)
    std::uint64_t total;
    if (uval <= 9) {
        total = neg + 1;
        StrInitEmpty(&num);
        sub_140ad2260(&num, total);
        num.ptr[0] = '-';
        char* first = num.ptr + neg;
        first[0] = static_cast<char>(uval + '0');
        num.ptr[total] = 0;
    } else {
        std::uint32_t len;
        std::uint32_t i = 1;
        std::uint32_t v = uval;
        for (;;) {
            if (v <= 99) { len = i + 1; break; }
            if (v <= 999) { len = i + 2; break; }
            if (v <= 9999) { len = i + 3; break; }
            if (v <= 99999) { len = i + 4; break; }
            v /= 10000;
            i += 4;
        }
        total = static_cast<std::uint64_t>(len + neg);
        StrInitEmpty(&num);
        sub_140ad2260(&num, total);
        num.ptr[0] = '-';
        char* first = num.ptr + neg;
        std::uint32_t pos = len - 1;
        std::uint32_t val = uval;
        bool single = false;
        if (val > 99) {
            for (;;) {
                std::uint32_t q = val / 100;
                std::uint32_t d = (val - q * 100) * 2;
                std::uint32_t old = val;
                val = q;
                first[pos] = kDigits[d + 1];
                first[pos - 1] = kDigits[d];
                pos -= 2;
                if (old <= 9999) {
                    single = old <= 999;
                    break;
                }
            }
        }
        if (single) {
            first[0] = static_cast<char>(val + '0');
        } else {
            std::memcpy(first, &kDigits[val * 2], 2);
        }
        num.ptr[total] = 0;
    }
    num.len = total;

    StrGuard g_num{&num};
    RawString* r1 = static_cast<RawString*>(
        sub_140acf670(&num, 0, 0, GB_GP(const char, 0x140bca7bc), 0x15));
    RawString s1;
    StrMoveConstruct(&s1, r1);
    StrGuard g_s1{&s1};
    if (s1.len == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140bca7d2));
    RawString* r2 = static_cast<RawString*>(sub_140ad2390(&s1, GB_GP(const char, 0x140bca7e7), 1));
    RawString msg;
    StrMoveConstruct(&msg, r2);
    StrGuard g_msg{&msg};
    g_s1.armed = false;
    StrDispose(&s1);
    g_num.armed = false;
    StrDispose(&num);

    if (F(std::uint8_t, app, 0x10ea6) != 0 && F(std::int32_t, app, 0xe628) == 6) {
        struct Vec {
            char* begin;
            char* end;
            char* cap;
        } pkt;
        sub_14073e8b0(&pkt, 2, &msg);
        char* b = pkt.begin;
        char* c = pkt.cap;
        struct VecGuard {
            char* b;
            char* c;
            bool armed = true;
            ~VecGuard() {
                if (armed && b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(c - b));
            }
        } g_pkt{b, c};
        sub_1405bd990(app + 0xeb40, F(void*, app, 0xeb48), &pkt, 1);
        g_pkt.armed = false;
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(c - b));
    }
    g_msg.armed = false;
    StrDispose(&msg);
}

// 0x1400a8a30: invoker (const vec2&, bool) capturing {app, int*}.
void* SetPendingPositionAction(void* const* cap, const std::uint64_t* pos, const std::uint8_t* flag) {
    std::uint64_t p = *pos;
    std::uint8_t fl = *flag;
    char* app = static_cast<char*>(cap[0]);
    std::int32_t id = *static_cast<const std::int32_t*>(cap[1]);
    std::memcpy(app + 0xd26c, &p, 8);
    std::uint64_t local = p;
    F(std::int32_t, app, 0xcc0c) = id;
    sub_1400625a0(app, &local, fl);
    app = static_cast<char*>(cap[0]);
    if (F(std::uint8_t, app, 0xcc06) == 0) F(std::int32_t, app, 0xcc0c) = -1;
    return app;
}

// 0x1400a8a80: tail call on app+0xc778.
std::uint64_t ForwardFlagC778(void* const* cap, const std::uint8_t* v) {
    return sub_1402f6f80(static_cast<char*>(cap[0]) + 0xc778, *v);
}

// 0x1400a8aa0: tail call on app+0xdc00.
std::uint64_t ForwardDC00(void* const* cap) { return sub_140134fd0(static_cast<char*>(cap[0]) + 0xdc00); }

// 0x1400a8ab0: does the tile under the centre of rect(cap[0]+0x28..0x34)
// equal cap[2]?
bool CenterTileIs(void* const* const* pcap) {
    void* const* cap = *pcap;
    Fn fn{{cap[1], nullptr}, GB_G(Manager, 0x140bccfd8), reinterpret_cast<void*>(&sub_140097c50)};
    FnGuard g{&fn};
    const char* r = static_cast<const char*>(cap[0]);
    float a = F(float, r, 0x28);
    float x = (((F(float, r, 0x30) + a) - a) * 0.5f) + a;
    bool result;
    if (0.0f > x) {
        result = cap[2] == nullptr;
        g.armed = false;
        GB_G(Manager, 0x140bccfd8)(&fn, &fn, 3);
        return result;
    }
    float b = F(float, r, 0x2c);
    float y = (((F(float, r, 0x34) + b) - b) * 0.5f) + b;
    if (0.0f > y) {
        result = cap[2] == nullptr;
        g.armed = false;
        GB_G(Manager, 0x140bccfd8)(&fn, &fn, 3);
        return result;
    }
    char* info = static_cast<char*>(sub_140097c50(&fn));
    std::uint32_t c0 = F(std::uint32_t, info, 0x0);
    std::uint32_t c1 = F(std::uint32_t, info, 0x4);
    void* c2 = F(void*, info, 0x8);
    float xs = x * 0.03125f;
    std::int32_t xi = 0;
    if (!(xs != xs)) {
        xi = 0x7fffffff;
        if (!(xs >= 2147483648.0f)) xi = CvtTrunc(xs);
    }
    float ys = y * 0.03125f;
    std::int32_t yi = 0;
    if (!(ys != ys)) {
        yi = 0x7fffffff;
        if (!(ys >= 2147483648.0f)) yi = CvtTrunc(ys);
    }
    std::uint64_t t = sub_14079bfb0(c0, c1, c2, xi, yi);
    result = reinterpret_cast<std::uint64_t>(cap[2]) == t;
    g.armed = false;
    if (fn.mgr != nullptr) fn.mgr(&fn, &fn, 3);
    return result;
}

// 0x1400a8c30: touch a door owned by the local avatar.
void TouchDoor(void* const* const* pcap) {
    void* const* cap = *pcap;
    Fn pair[2];
    pair[0] = Fn{{cap[0], nullptr}, GB_G(Manager, 0x140bccfe0), reinterpret_cast<void*>(&sub_1400a2bf0)};
    pair[1] = Fn{{cap[0], nullptr}, GB_G(Manager, 0x140bccfe8), reinterpret_cast<void*>(&sub_1400a35b0)};
    struct PairGuard {
        Fn* p;
        bool armed = true;
        ~PairGuard() {
            if (armed) sub_140017490(p);
        }
    } g_pair{pair};
    char* app = static_cast<char*>(cap[0]);
    Fn f3{{app, nullptr}, GB_G(Manager, 0x140bccff0), reinterpret_cast<void*>(&sub_140099df0)};
    FnGuard g_f3{&f3};

    // std::map<int, Owner*> at app+0x3d38 (header), root at +0x3d40.
    char* node = F(char*, app, 0x3d40);
    void* obj = nullptr;
    if (node != nullptr) {
        char* header = app + 0x3d38;
        char* lb = header;
        std::int32_t key = F(std::int32_t, cap[2], 0x20);
        do {
            if (key > F(std::int32_t, node, 0x20)) {
                node = F(char*, node, 0x18);
            } else {
                lb = node;
                node = F(char*, node, 0x10);
            }
        } while (node != nullptr);
        if (header != lb && key >= F(std::int32_t, lb, 0x20)) {
            obj = F(void*, F(char*, lb, 0x28), 0x12b8);
        }
    }
    if (obj == nullptr) {
        void* exc = sub_140af2120(16);
        {
            ExceptionAllocGuard ge{exc};
            sub_140aa5ba0(exc, GB_GP(const char, 0x140bca7f0));  // "touch door local avatar owner unavailable"
            ge.obj = nullptr;
        }
        sub_140af2760(exc, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
    }
    sub_1401bd2c0(app + 0x2220, obj, cap[1], cap[3], 0, pair, &f3);
    g_f3.armed = false;
    if (f3.mgr != nullptr) f3.mgr(&f3, &f3, 3);
    g_pair.armed = false;
    if (pair[1].mgr != nullptr) pair[1].mgr(&pair[1], &pair[1], 3);
    if (pair[0].mgr != nullptr) pair[0].mgr(&pair[0], &pair[0], 3);
}

// 0x1400a8e90: hit test of a world object against a target rectangle.
bool HitTestObject(void* const* const* pcap, const std::uint32_t* idp) {
    void* const* cap = *pcap;
    std::uint32_t id = *idp;
    if (*static_cast<const std::int32_t*>(cap[0]) != 2) {
        return sub_14081ea00(id, cap[2], cap[1]) == 1;
    }
    Fn* src = static_cast<Fn*>(cap[1]);
    Fn fns[5];
    struct Fns5Guard {
        Fn* f;
        int n = 0;
        bool whole = false;
        ~Fns5Guard() {
            if (whole) {
                sub_14002c3e0(f);
                return;
            }
            for (int i = n - 1; i >= 0; --i)
                if (f[i].mgr != nullptr) f[i].mgr(&f[i], &f[i], 3);
        }
    } guard{fns};
    for (int i = 0; i < 4; ++i) {
        fns[i] = Fn{{nullptr, nullptr}, nullptr, nullptr};
        guard.n = i + 1;
        if (src[i].mgr != nullptr) {
            src[i].mgr(&fns[i], &src[i], 2);
            fns[i].mgr = src[i].mgr;
            fns[i].inv = src[i].inv;
        }
    }
    alignas(16) float rect[4];
    std::uint8_t found;
    Manager lam_mgr = GB_G(Manager, 0x140bcd018);
    void* lam_inv = reinterpret_cast<void*>(&sub_1400a2f90);
    fns[4] = Fn{{nullptr, nullptr}, nullptr, nullptr};
    guard.n = 5;
    if (src[4].mgr != nullptr) {
        src[4].mgr(&fns[4], &src[4], 2);
        Fn tmp{{fns[4].storage[0], fns[4].storage[1]}, src[4].mgr, src[4].inv};
        found = 0;
        std::memset(rect, 0, sizeof(rect));
        fns[4] = Fn{{rect, &found}, lam_mgr, lam_inv};
        if (tmp.mgr != nullptr && tmp.mgr != &sub_1400a2fb0) tmp.mgr(&tmp, &tmp, 3);
    } else {
        found = 0;
        std::memset(rect, 0, sizeof(rect));
        fns[4] = Fn{{rect, &found}, lam_mgr, lam_inv};
    }
    guard.whole = true;
    std::int32_t r = sub_14081ea00(id, nullptr, fns);
    bool result;
    if (r == 1) {
        result = true;
    } else if (r == 0) {
        result = found != 0;
        if (result) {
            result = false;
            const char* o = static_cast<const char*>(cap[0]);
            if (*reinterpret_cast<const std::int32_t*>(o) == 2) {
                double d0 = F(double, o, 0x18);
                if (__builtin_fabs(d0) <= 1.7976931348623157e308) {
                    double d1 = F(double, o, 0x20);
                    if (__builtin_fabs(d1) <= 1.7976931348623157e308) {
                        double d2 = F(double, o, 0x28);
                        if (__builtin_fabs(d2) <= 1.7976931348623157e308) {
                            double d3 = F(double, o, 0x30);
                            if (__builtin_fabs(d3) <= 1.7976931348623157e308 && d2 > 0.0 && d3 > 0.0 &&
                                __builtin_fabsf(rect[0]) <= 3.4028235e38f &&
                                __builtin_fabsf(rect[1]) <= 3.4028235e38f &&
                                __builtin_fabsf(rect[2]) <= 3.4028235e38f &&
                                __builtin_fabsf(rect[3]) <= 3.4028235e38f && rect[0] < rect[2] &&
                                rect[1] < rect[3] && static_cast<double>(rect[2]) > d0 &&
                                d0 + d2 > static_cast<double>(rect[0]) &&
                                static_cast<double>(rect[3]) > d1) {
                                result = d1 + d3 > static_cast<double>(rect[1]);
                            }
                        }
                    }
                }
            }
        }
    } else {
        result = false;
    }
    guard.whole = false;
    guard.n = 0;
    sub_14002c3e0(fns);
    return result;
}

// 0x1400a9470: boost::signals2::detail::signal_impl<...>::nolock_connect
// (garbage_collecting_lock&, const group_type&, const slot_type&, at_back).
// self: +0 shared_ptr<invocation_state> {px, pn}, +0x10 _garbage_collector_it,
// +0x18 _mutex.  invocation_state +0 -> grouped_list: std::list at +0
// (size +0x10), std::map<group_key, list_iterator> at +0x18 (header +0x20,
// root +0x28, count +0x40).  connection_body: +0x18 _connected, +0x20 slot
// (tracked-object vector), +0x40 group_key {int meta, bool set, int group}.
namespace {

bool SlotExpired(char* body) {
    char* vec = F(char*, body, 0x20);
    if (vec == nullptr) return false;
    char* it = F(char*, vec, 0x0);
    if (it == F(char*, vec, 0x8)) return false;
    for (;;) {
        std::int32_t w = F(std::int32_t, it, 0x0);
        std::int32_t which = w ^ (w >> 31);
        bool expired;
        if (which != 1 && which == 2) {
            void* fw = F(void*, it, 0x8);
            expired = GB_VCALL(bool(void*), fw, 0x18)(fw);
        } else {
            char* ctrl = F(char*, it, 0x10);
            expired = ctrl == nullptr || F(std::int32_t, ctrl, 0x8) == 0;
        }
        if (expired) return true;
        it += 0x18;
        if (F(char*, vec, 0x8) == it) return false;
    }
}

// One step of nolock_cleanup_connections_from; returns the next iterator.
char* CleanupStep(char* self, char* node, void* lock) {
    char* body = F(char*, node, 0x10);
    if (SlotExpired(body) && F(std::uint8_t, body, 0x18) != 0) {
        F(std::uint8_t, body, 0x18) = 0;
        sub_1400888e0(body, lock);
    }
    char* list = *F(char**, self, 0x0);
    body = F(char*, node, 0x10);
    if (F(std::uint8_t, body, 0x18) == 0) {
        void* it = node;
        return static_cast<char*>(sub_1400b2f90(list, body + 0x40, &it));
    }
    return F(char*, node, 0x0);
}

inline char* ListOf(char* self) { return *F(char**, self, 0x0); }

struct SpReleaseGuard {
    void* ctrl;
    ~SpReleaseGuard() {
        if (ctrl != nullptr) sub_140001a90(ctrl);
    }
};

}  // namespace

void* SignalNolockConnect(void* result, char* self, void* lock, const std::int32_t* group, void* slot) {
    char* it;
    char* ctrl0 = F(char*, self, 0x8);
    if (ctrl0 != nullptr && F(std::int32_t, ctrl0, 0x8) == 1) {
        // nolock_cleanup_connections(lock, true, 2)
        char* list = ListOf(self);
        it = F(char*, self, 0x10);
        bool run = true;
        if (list == it) {
            it = F(char*, list, 0x0);
            if (list == it) run = false;
        }
        if (run) {
            int remaining = 2;
            for (;;) {
                it = CleanupStep(self, it, lock);
                if (it == ListOf(self)) break;
                if (remaining == 1) break;
                remaining = 1;
            }
        }
    } else {
        // _shared_state.reset(new invocation_state(*_shared_state, connection_bodies()))
        alignas(16) void* sp[2];
        void* st = F(void*, self, 0x0);
        sub_1400b3510(sp, st, *static_cast<void**>(st));
        void* old = F(void*, self, 0x8);
        F(void*, self, 0x0) = sp[0];
        F(void*, self, 0x8) = sp[1];
        if (old != nullptr) sub_140001a90(old);
        // nolock_cleanup_connections_from(lock, true, begin(), 0)
        char* list = ListOf(self);
        it = F(char*, list, 0x0);
        while (it != list) {
            it = CleanupStep(self, it, lock);
            list = ListOf(self);
        }
        it = list;
    }
    F(char*, self, 0x10) = it;

    void* conn[2];
    sub_1400b2d50(conn, slot, self + 0x18);
    char* body = static_cast<char*>(conn[0]);
    char* ctrl = static_cast<char*>(conn[1]);
    SpReleaseGuard g_conn{ctrl};
    std::int32_t grp = *group;
    char* gl = ListOf(self);
    F(std::int32_t, body, 0x40) = 1;
    F(std::uint8_t, body, 0x44) = 1;
    F(std::int32_t, body, 0x48) = grp;

    // map upper_bound(key)
    char* header = gl + 0x20;
    char* ub = header;
    for (char* n = F(char*, gl, 0x28); n != nullptr;) {
        bool key_less;
        if (F(std::int32_t, n, 0x20) == 1)
            key_less = grp < F(std::int32_t, n, 0x28);
        else
            key_less = F(std::int32_t, n, 0x20) > 1;
        if (key_less) {
            ub = n;
            n = F(char*, n, 0x10);
        } else {
            n = F(char*, n, 0x18);
        }
    }
    void* list_it = header == ub ? static_cast<void*>(gl) : F(void*, ub, 0x30);

    char* lnode = static_cast<char*>(sub_140af2030(0x20));
    F(void*, lnode, 0x10) = body;
    F(void*, lnode, 0x18) = ctrl;
    if (ctrl != nullptr) __atomic_add_fetch(&F(std::int32_t, ctrl, 0x8), 1, __ATOMIC_SEQ_CST);
    sub_140ae6730(lnode, list_it);
    F(std::uint64_t, gl, 0x10) += 1;

    if (header != ub && F(std::int32_t, ub, 0x20) == 1 && !(grp < F(std::int32_t, ub, 0x28)) &&
        !(grp > F(std::int32_t, ub, 0x28))) {
        void* dead = sub_140aec890(ub, header);
        sub_140af1ff0(dead, 0x38);
        F(std::uint64_t, gl, 0x40) -= 1;
    }

    // map lower_bound(key)
    char* lb = header;
    for (char* n = F(char*, gl, 0x28); n != nullptr;) {
        bool node_less;
        if (F(std::int32_t, n, 0x20) == 1)
            node_less = grp > F(std::int32_t, n, 0x28);
        else
            node_less = F(std::int32_t, n, 0x20) <= 0;
        if (node_less) {
            n = F(char*, n, 0x18);
        } else {
            lb = n;
            n = F(char*, n, 0x10);
        }
    }
    if (header == lb || F(std::int32_t, lb, 0x20) != 1 || grp > F(std::int32_t, lb, 0x28) ||
        grp < F(std::int32_t, lb, 0x28)) {
        alignas(8) std::uint8_t value[0x18];
        value[4] = 1;
        F(std::int32_t, value, 0x0) = 1;
        F(std::int32_t, value, 0x8) = grp;
        F(void*, value, 0x10) = lnode;
        sub_1400bdbc0(gl + 0x18, value);
    }

    if (ctrl == nullptr) {
        F(void*, result, 0x0) = body;
        F(void*, result, 0x8) = nullptr;
        return result;
    }
    std::int32_t* weak = &F(std::int32_t, ctrl, 0xc);
    __atomic_add_fetch(weak, 1, __ATOMIC_SEQ_CST);
    F(void*, result, 0x0) = body;
    F(void*, result, 0x8) = ctrl;
    __atomic_add_fetch(weak, 1, __ATOMIC_SEQ_CST);
    if (__atomic_sub_fetch(weak, 1, __ATOMIC_SEQ_CST) == 0) {
        using Destroy = void (*)(void*);
        Destroy d = GB_VCALL(void(void*), ctrl, 0x18);
        if (d == &sub_1400014a0)
            GB_VCALL(void(void*), ctrl, 0x8)(ctrl);
        else
            d(ctrl);
    }
    g_conn.ctrl = nullptr;
    sub_140001a90(ctrl);
    return result;
}

// ---------------------------------------------------------------------------
// Application-singleton accessors (std::function invokers; functor unused).
void* AppField_A98(void*) { return App() + 0xa98; }                     // 0x1400a9930
void* AppField_EB48(void*) { return F(void*, App(), 0xeb48); }          // 0x1400a99a0 / bf0 / c60 / cd0
void* AppField_EB48_b(void*) { return F(void*, App(), 0xeb48); }
void* AppField_EB48_c(void*) { return F(void*, App(), 0xeb48); }
void* AppField_EB48_d(void*) { return F(void*, App(), 0xeb48); }
std::uint32_t AppField_1CC(void*) { return F(std::uint32_t, App(), 0x1cc); }  // 0x1400a9a10 / b00
std::uint32_t AppField_1CC_b(void*) { return F(std::uint32_t, App(), 0x1cc); }
std::uint32_t AppSelect_1CC_1D4(void*) {                                 // 0x1400a9a80 / b70 / ed0
    char* app = App();
    return F(std::uint8_t, app, 0x1e4) != 0 ? F(std::uint32_t, app, 0x1cc) : F(std::uint32_t, app, 0x1d4);
}
std::uint32_t AppSelect_1CC_1D4_b(void*) {
    char* app = App();
    return F(std::uint8_t, app, 0x1e4) != 0 ? F(std::uint32_t, app, 0x1cc) : F(std::uint32_t, app, 0x1d4);
}
std::uint32_t AppSelect_1CC_1D4_c(void*) {
    char* app = App();
    return F(std::uint8_t, app, 0x1e4) != 0 ? F(std::uint32_t, app, 0x1cc) : F(std::uint32_t, app, 0x1d4);
}
// 0x1400a9d40
std::uint32_t AppSelectByArg(void*, const std::int32_t* which) {
    std::int32_t w = *which;
    char* app = App();
    return w != 0 ? F(std::uint32_t, app, 0x1d4) : F(std::uint32_t, app, 0x1cc);
}
// 0x1400a9dd0
void* AppInstance(void*) { return App(); }
// 0x1400a9e40: 40-byte table at app[0x9b8]; index > 11 uses entry +0x1b8.
std::uint64_t AppTableEntry(void*, const std::int32_t* idxp) {
    std::int32_t idx = *idxp;
    char* app = App();
    char* base = F(char*, app, 0x9b8);
    char* e = base + 0x1b8;
    if (idx <= 11) e = base + static_cast<std::int64_t>(idx) * 40;
    return F(std::uint64_t, e, 0x4);
}

// 0x1400a9f50: rebuild avatar resource metadata owner.
std::uint64_t RebuildAvatarResourceOwner(void* const* cap) {
    char* app = static_cast<char*>(cap[0]);
    // std::map<std::string, X> at app+0x3cd8: _M_erase(root)
    char* node = F(char*, app, 0x3ce0);
    while (node != nullptr) {
        char* cur = node;
        sub_14009da80(F(void*, node, 0x18));
        char* sptr = F(char*, cur, 0x20);
        node = F(char*, node, 0x10);
        if (sptr != cur + 0x30) sub_140af1ff0(sptr, F(std::uint64_t, cur, 0x30) + 1);
        sub_140af1ff0(cur, 0x48);
    }
    char* owner = F(char*, app, 0x3b20);
    F(void*, app, 0x3ce0) = nullptr;
    F(char*, app, 0x3ce8) = app + 0x3cd8;
    F(char*, app, 0x3cf0) = app + 0x3cd8;
    F(std::uint64_t, app, 0x3cf8) = 0;
    char* key = app + 0xeb80;
    char* meta;
    void* expect;
    if (owner != nullptr && F(char*, owner, 0x120) == key) {
        meta = key;
        expect = F(void*, app, 0xeb88);
        F(void*, owner, 0x128) = expect;
    } else {
        char* old = F(char*, app, 0x3b60);
        F(void*, app, 0x3b60) = nullptr;
        if (old != nullptr) {
            sub_14038a790(old);
            sub_140af1ff0(old, 0xe28);
        }
        owner = static_cast<char*>(sub_140af2030(0x4f0));
        {
            DeleteGuard g{owner, 0x4f0};
            sub_140365cc0(owner, key, app + 0x3c38);
            g.p = nullptr;
        }
        char* prev = F(char*, app, 0x3b20);
        F(char*, app, 0x3b20) = owner;
        if (prev != nullptr) {
            sub_14024b2a0(prev);
            sub_140af1ff0(prev, 0x4f0);
            owner = F(char*, app, 0x3b20);
        }
        F(std::uint8_t, app, 0x3bb8) = 0;
        meta = F(char*, owner, 0x120);
        expect = F(void*, owner, 0x128);
    }
    if (F(void*, meta, 0x8) != expect) {
        void* exc = sub_140af2120(16);
        {
            ExceptionAllocGuard ge{exc};
            sub_140abd5c0(exc, GB_GP(const char, 0x140bca820));  // "avatar resource metadata owner replaced"
            ge.obj = nullptr;
        }
        sub_140af2760(exc, GB_G(void*, 0x140d06a80), &sub_140abd840);
    }
    return sub_1407cda80(owner + 0x20);
}

// 0x1400aa110: VariantDB uint32 "Client" (default 0).
std::uint32_t GetClientVar(void* const* cap) {
    void* cfg = cap[0];
    alignas(16) std::uint8_t var[0x48];  // Variant(uint32 0)
    F(std::uint8_t, var, 0x30) = 0;
    F(std::uint64_t, var, 0x28) = 0;
    F(void*, var, 0x20) = var + 0x30;
    F(std::uint64_t, var, 0x40) = 0;
    F(std::int32_t, var, 0x0) = 5;
    F(std::int32_t, var, 0x10) = 0;
    struct VarGuard {
        void* v;
        ~VarGuard() { sub_140622750(v); }
    } g_var{var};
    RawString key;
    key.ptr = key.buf;
    std::memcpy(key.buf, "Client", 7);
    key.len = 6;
    StrGuard g_key{&key};
    char* r = static_cast<char*>(sub_1405cf700(cfg, &key, var));
    std::uint32_t v = F(std::uint32_t, r, 0x0);
    bool load = true;
    if (v == 0) {
        char* sig = F(char*, r, 0x40);
        F(std::int32_t, r, 0x0) = 5;
        F(std::int32_t, r, 0x10) = 0;
        if (sig == nullptr) {
            load = false;
        } else {
            sub_140088ca0(F(void*, sig, 0x8), r);
        }
    }
    if (load) v = F(std::uint32_t, r, 0x10);
    g_key.armed = false;
    StrDispose(&key);
    return v;  // g_var destroys the local Variant
}

// ---------------------------------------------------------------------------
// std::function _M_manager instances for locally stored lambdas:
// op 0 __get_type_info, 1 __get_functor_ptr, 2 __clone_functor, 3 destroy.
namespace {
template <std::uint64_t TI, int kClone>
bool LocalManager(void* dst, void* src, int op) {
    if (op == 0) {
        *static_cast<void**>(dst) = GB_GP(void, TI);
    } else if (op == 1) {
        *static_cast<void**>(dst) = src;
    } else if (op == 2) {
        if constexpr (kClone == 16) {
            std::memcpy(dst, src, 16);
        } else if constexpr (kClone == 8) {
            *static_cast<void**>(dst) = *static_cast<void**>(src);
        }
    }
    return false;
}
}  // namespace

bool Manager_aa220(void* d, void* s, int op) { return LocalManager<0x140bcd650, 16>(d, s, op); }
bool Manager_aa260(void* d, void* s, int op) { return LocalManager<0x140bcd640, 16>(d, s, op); }
bool Manager_aa2a0(void* d, void* s, int op) { return LocalManager<0x140bcd620, 0>(d, s, op); }
bool Manager_aa2e0(void* d, void* s, int op) { return LocalManager<0x140bcd610, 8>(d, s, op); }
bool Manager_aa320(void* d, void* s, int op) { return LocalManager<0x140bcd5f0, 0>(d, s, op); }
bool Manager_aa350(void* d, void* s, int op) { return LocalManager<0x140bcd5d0, 0>(d, s, op); }
bool Manager_aa390(void* d, void* s, int op) { return LocalManager<0x140bcd5c0, 0>(d, s, op); }
bool Manager_aa3c0(void* d, void* s, int op) { return LocalManager<0x140bcd5b0, 0>(d, s, op); }
bool Manager_aa400(void* d, void* s, int op) { return LocalManager<0x140bcd5a0, 8>(d, s, op); }
bool Manager_aa460(void* d, void* s, int op) { return LocalManager<0x140bcd590, 16>(d, s, op); }

// 0x1400aa2d0: invoker returning (*cap)+0x20 qword.
std::uint64_t CapField20(void* const* cap) { return F(std::uint64_t, cap[0], 0x20); }
// 0x1400aa380: invoker (functor, Obj* const&) -> byte +0x68.
std::uint32_t ArgByte68(void*, void* const* arg) { return F(std::uint8_t, arg[0], 0x68); }
// 0x1400aa3f0: invoker returning the captured pointer.
void* CapPtr(void* const* cap) { return cap[0]; }
// 0x1400aa440: cap[0] when cap[1]+0x11bc is set, else null.
void* CapIfEnabled(void* const* cap) {
    void* r = nullptr;
    if (F(std::uint8_t, cap[1], 0x11bc) != 0) r = cap[0];
    return r;
}

#undef F

}  // namespace gt::app

GB_HOOK(0x1400a8470, gt::app::RecordFlag2Set)
GB_HOOK(0x1400a84d0, gt::app::QueryAtPoint)
GB_HOOK(0x1400a8500, gt::app::ArrayAtU16)
GB_HOOK(0x1400a8530, gt::app::SendWrenchNetId)
GB_HOOK(0x1400a8a30, gt::app::SetPendingPositionAction)
GB_HOOK(0x1400a8a80, gt::app::ForwardFlagC778)
GB_HOOK(0x1400a8aa0, gt::app::ForwardDC00)
GB_HOOK(0x1400a8ab0, gt::app::CenterTileIs)
GB_HOOK(0x1400a8c30, gt::app::TouchDoor)
GB_HOOK(0x1400a8e90, gt::app::HitTestObject)
GB_HOOK(0x1400a9470, gt::app::SignalNolockConnect)
GB_HOOK(0x1400a9930, gt::app::AppField_A98)
GB_HOOK(0x1400a99a0, gt::app::AppField_EB48)
GB_HOOK(0x1400a9a10, gt::app::AppField_1CC)
GB_HOOK(0x1400a9a80, gt::app::AppSelect_1CC_1D4)
GB_HOOK(0x1400a9b00, gt::app::AppField_1CC_b)
GB_HOOK(0x1400a9b70, gt::app::AppSelect_1CC_1D4_b)
GB_HOOK(0x1400a9bf0, gt::app::AppField_EB48_b)
GB_HOOK(0x1400a9c60, gt::app::AppField_EB48_c)
GB_HOOK(0x1400a9cd0, gt::app::AppField_EB48_d)
GB_HOOK(0x1400a9d40, gt::app::AppSelectByArg)
GB_HOOK(0x1400a9dd0, gt::app::AppInstance)
GB_HOOK(0x1400a9e40, gt::app::AppTableEntry)
GB_HOOK(0x1400a9ed0, gt::app::AppSelect_1CC_1D4_c)
GB_HOOK(0x1400a9f50, gt::app::RebuildAvatarResourceOwner)
GB_HOOK(0x1400aa110, gt::app::GetClientVar)
GB_HOOK(0x1400aa220, gt::app::Manager_aa220)
GB_HOOK(0x1400aa260, gt::app::Manager_aa260)
GB_HOOK(0x1400aa2a0, gt::app::Manager_aa2a0)
GB_HOOK(0x1400aa2d0, gt::app::CapField20)
GB_HOOK(0x1400aa2e0, gt::app::Manager_aa2e0)
GB_HOOK(0x1400aa320, gt::app::Manager_aa320)
GB_HOOK(0x1400aa350, gt::app::Manager_aa350)
GB_HOOK(0x1400aa380, gt::app::ArgByte68)
GB_HOOK(0x1400aa390, gt::app::Manager_aa390)
GB_HOOK(0x1400aa3c0, gt::app::Manager_aa3c0)
GB_HOOK(0x1400aa3f0, gt::app::CapPtr)
GB_HOOK(0x1400aa400, gt::app::Manager_aa400)
GB_HOOK(0x1400aa440, gt::app::CapIfEnabled)
GB_HOOK(0x1400aa460, gt::app::Manager_aa460)
