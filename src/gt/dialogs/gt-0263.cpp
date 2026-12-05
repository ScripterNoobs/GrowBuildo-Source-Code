// Batch gt-0263 (batch index 262): gt-app functions 0x1403b9e00..0x1403c2700
// (dialogs / GenericDialog area, weak subsystem attribution).
//
// Contents (translated from text/chunks/1403b9e00.asm, Hex-Rays as a hint):
//   0x1403b9e00  std::function invoker: records a pending dialog request on
//                the active dialog object (App+0xe490 -> ... ) when it matches.
//   0x1403ba550  std::function invoker: refreshes the shared_ptr at
//                App+0xb778 and forwards to 0x14039d4f0.
//   0x1403ba680 / 0x1403ba6a0 / 0x1403ba6c0  lambda invokers forwarding to a
//                std::function member of the captured object.
//   0x1403ba6e0..0x1403ba7a0  std::function _M_manager of locally stored
//                lambdas (capture = one pointer).
//   0x1403ba7e0 / 0x1403ba800  boost::function invokers of
//                bind_t<void, mf1<void,T,VariantList*>, ...>.
//   0x1403ba820  dialog request filter (builds five std::function guards;
//                logs "Ignoring dialog request").
//   0x1403baaf0..0x1403bac80  boost::function functor managers (in-place).
//   0x1403bad10  lambda invoker building a vector of 0x70-byte records.
//   0x1403badf0  std::vector<std::pair<std::string,std::string>>::push_back(&&).
//   (more functions further below)
#include <cstddef>
#include <cstdint>
#include <initializer_list>

#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>
#include <gt/types_platform.hpp>

extern "C" {
// runtime / std helpers (original instances)
void* sub_140af2030(std::uint64_t n);                                  // operator new
void sub_140af1ff0(void* p, std::uint64_t n);                          // operator delete(sized)
[[noreturn]] void sub_140b99a30(const char* what);                     // __throw_length_error
[[noreturn]] void sub_140b99cb0();                                     // __throw_bad_function_call
void sub_140075c40(gt::enet::RawString* s, const char* src, void* alloc);  // string(const char*)
void sub_1400883a0(gt::enet::RawString* s, const char* src, std::uint64_t len);  // _M_construct
void sub_140acf650(gt::enet::RawString* s);                            // _M_dispose
void sub_140ad3540(gt::enet::RawString* dst, gt::enet::RawString* src);  // string move-assign
bool sub_140089620(const gt::enet::RawString* a, const gt::enet::RawString* b);  // string ==
bool sub_140a847f0(const void* a, const void* b);                      // type_info equality
void sub_140077ce0(void* ctrl);                                        // _Sp_counted_base::_M_release_last_use
void sub_1400057b0(void* ctrl);                                        // _Sp_counted_base::_M_release

// game code
std::uint64_t sub_14039d4f0(void* p, void* a);
bool sub_1403acf10(void* fn);
bool sub_1403acf70(void* fn);
void sub_1403acff0(void* fn);
void sub_1403ad1f0(void* fn, void* s);
std::uint64_t sub_1403ba550(void* fn, void* a);
void sub_1406888a0(void* vec, void* a, std::uint32_t flag);
void sub_1403a9e20(void* obj, void* vec);
void sub_1400826c0(void* vec);
char* sub_140ad2550(gt::enet::RawString* s, std::uint64_t* cap, std::uint64_t old);  // _M_create
void* sub_1405cff00(void* fnmap, gt::enet::RawString* name);                     // Entity::GetFunction
void sub_1400ab140(void* src_fn, void* dst_fn);                                  // boost::function move-assign
void sub_140078310(void* slot);                                                  // slot tracked vector dtor
void sub_1400040b0(void* slot);                                                  // slot dtor
void sub_14009f950(void* conn, void* impl, void* lock, void* slot);              // signal nolock_connect
void sub_140088b80(void* lock);                                                  // garbage_collecting_lock dtor
void sub_140b6df20(void* lock);                                                  // its auto_buffer dtor
void sub_1403c00b0(void* self, void* vl);
void sub_1405faf30(float* out, void* ent, void* off);
void sub_140061ac0(void* p, float x, float y);
void sub_1405d3270(std::int32_t a, float x, float y, void* d);
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
void sub_1405c0d60(const char* fmt, ...);                                        // log printf
void sub_140305160(const char* fmt, ...);                                        // printf
int fflush(void* f);
__declspec(dllimport) void* __acrt_iob_func(unsigned i);
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                           // __throw_out_of_range_fmt
void sub_14009cc70(void* vec, std::uint32_t* v);                                 // vector<u32>::_M_realloc_append
std::uint64_t sub_140a3ac60(const gt::enet::RawString* s, const char* n, std::uint64_t pos, std::uint64_t len);  // string::find
std::int64_t sub_140acb700();                                                    // steady_clock::now
void sub_140077e00(void* dst_pn, void* src_pn);                                  // shared_count copy
void sub_14009ef10(void* p, void* a);
void sub_140088ca0(void* sig, void* variant);                                    // Variant onChanged signal
std::uint32_t sub_1405bf190();                                                   // tick count (ms)
char* sub_140008d50();                                                           // app singleton
void sub_1405f3ae0(void* p, int a, int b, int c, std::uint32_t d);
void sub_1405f1340(void* p);
void sub_1404616a0(void* p);
char* getenv(const char* name);
void* sub_1400786b0(void* players, std::uint32_t id);                           // local character
std::int32_t sub_140744440(void* inventory, std::int32_t item);                  // item count
bool sub_1407939e0(std::uint32_t fg, std::uint32_t flags, std::uint32_t extra);
void sub_14077da30(gt::enet::RawString* out, void* msg);
std::uint64_t sub_140a3ae40(const gt::enet::RawString* s, const char* p, std::uint64_t pos, std::uint64_t n);
void sub_1400ed0b0(void* app, float x, float y);                                 // pointer release
void sub_1400ed050(float x, float y, std::uint32_t flag, void* extra);           // pointer press
void sub_1402ce100(float* out, void* p);
void sub_1402ce160(float* out, void* p);
void sub_1402cdf80(float* out, void* p, std::uint64_t idx);
float sub_1402cdf50(void* p);
void sub_1402ce470(void* p);
void sub_1402ce540(void* p);
void sub_1402ce2a0(void* p, std::int32_t item);
void sub_1402d0690(void* p);
void sub_140089660(void* p);
void sub_140073d80(void* app);
void sub_14006c8d0(void* app);
bool sub_140201cd0(void* p);
bool sub_140202540(void* p);
std::int32_t sub_1402eed80(void* p);
bool sub_1402ad230(void* p);
std::int32_t sub_14073eba0(void* p, std::uint64_t n);
std::uint64_t sub_1403bbee0(void* ctx, std::int32_t key);
void sub_140ad2260(gt::enet::RawString* s, std::uint64_t n);                     // basic_string::reserve
gt::enet::RawString* sub_140ad2390(gt::enet::RawString* s, const char* p, std::uint64_t n);  // _M_append
gt::enet::RawString* sub_140acf670(gt::enet::RawString* s, std::uint64_t pos, std::uint64_t n1,
                                   const char* p, std::uint64_t n2);            // _M_replace
void sub_14015d8b0(void* vec, gt::enet::RawString* s);                           // vector<string>::emplace_back(&&)
void sub_140001520(gt::enet::RawString* out, std::int32_t v);                    // std::to_string(int)
void sub_140001770(gt::enet::RawString* out, std::uint32_t v);                   // std::to_string(unsigned)
int sub_1403bece0(gt::enet::RawString* a, gt::enet::RawString* b);
void sub_1405ec2b0(void* ent, gt::enet::RawString* fn, void* vl, gt::enet::RawString* key);
void sub_1405e9390(void* ent, gt::enet::RawString* fn, void* vl);                // Entity::CallFunctionRecursively-like
void sub_1403c23a0(void* st);
void sub_1408fe580(void* out_state, void* tracker);
void* sub_1405e9310(void* ent, const void* name);                                // Entity::GetEntityByName
void sub_1405ea620(void* ent, gt::enet::RawString* name);                        // Entity::Entity(name)
void sub_140ae6730(void* node, void* list);                                      // _List_node_base::_M_hook
void* sub_1405cfad0(void* vardb, gt::enet::RawString* key);                      // VariantDB::GetVar
void sub_1400a9470(void* conn, void* impl, void* lock, std::int32_t* group, void* slot);
void sub_1403c1910(void* st, void* vl);
void sub_1408ffbe0(void* tracker, std::uint64_t ms);
void sub_140ad2440(void* dst, const void* src);                                  // basic_string::_M_assign
void sub_140ad1160(void* s, const char* lit);                                    // basic_string::assign(const char*)
void sub_1403c10e0(void* st);
void sub_1403c0380(void* st);
void sub_1403bb940(void* st);
void sub_140006e40(void* p);
void sub_1405f0550(void* ent);
void sub_1408f8fd0(void* tracker, double sx, double sy);
std::int32_t sub_1408ff920(void* tracker, double x, double y);
void sub_1408ffe20(void* tracker, double x, double y, std::uint64_t ms);
void sub_140622750(void* variant);                                               // Variant dtor
void sub_1405ec030(void* ent, gt::enet::RawString* fn, void* vl, gt::enet::RawString* key);
}

namespace gt::dialogs {

using gt::enet::RawString;

namespace {

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// std::string local (SSO buffer initially), disposed with the original
// _M_dispose, also during unwinding.
struct LocalStr {
    RawString s;
    LocalStr() { s.p = s.buf; }
    ~LocalStr() { sub_140acf650(&s); }
    LocalStr(const LocalStr&) = delete;
    LocalStr& operator=(const LocalStr&) = delete;
};

// Releases a shared_ptr control block like the inlined
// _Sp_counted_base::_M_release (use+weak == 1+1 fast path).
inline void SpRelease(void* ctrl) {
    if (F<std::uint64_t>(ctrl, 8) == 0x100000001ull) {
        F<std::uint64_t>(ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

inline void SpAddRef(void* ctrl) {
    if (__atomic_fetch_add(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0x7fffffff)
        __builtin_trap();
}

// Out-of-line release on the unwinding path (original landing pads call
// 0x1400057b0).
struct SpUnwindGuard {
    void* c;
    ~SpUnwindGuard() {
        if (c != nullptr) sub_1400057b0(c);
    }
};

// Moves an std::string (libstdc++ inline move constructor): local buffer is
// copied with len+1 bytes, heap storage is stolen.
inline void MoveConstructStr(RawString* d, RawString* s) {
    d->p = d->buf;
    if (s->p == s->buf) {
        __builtin_memcpy(d->buf, s->buf, static_cast<std::uint32_t>(s->n + 1));
    } else {
        d->p = s->p;
        d->cap = s->cap;
    }
    d->n = s->n;
}

inline void ResetStr(RawString* s) {
    s->p = s->buf;
    s->buf[0] = 0;
    s->n = 0;
}

// std::function on the stack: destroyed through its manager (op 3).
using FnManager = void (*)(void* dest, void* src, int op);
struct StackFn {
    std::uint64_t s0;
    std::uint64_t s1;
    FnManager mgr;
    void* inv;
    ~StackFn() {
        if (mgr != nullptr) mgr(this, this, 3);
    }
};

}  // namespace

// ---------------------------------------------------------------------------
// 0x1403b9e00 (1869 bytes): std::function<void(A&, size_t&, std::string&,
// T&)> invoker; capture = App*.  If App+0xe490 holds a dialog host whose
// current dialog (shared_ptr at host+0xf8/+0x100) is open and matches the
// request, stores the request (two strings, ids) and marks it pending.
void sub_1403b9e00(void** fn, std::uint64_t* req, std::uint64_t* index_p, RawString* name,
                   std::uint64_t* value_p) {
    char* host_p = F<char*>(*fn, 0xe490);
    if (host_p == nullptr) return;
    char* host = *reinterpret_cast<char**>(host_p);
    std::uint64_t value = *value_p;
    std::uint64_t index = *index_p;
    void* ctrl = F<void*>(host, 0x100);
    char** sp = F<char**>(host, 0xf8);
    if (ctrl == nullptr) {
        if (sp == nullptr) return;
        char* s = *sp;
        if (F<std::uint8_t>(s, 0xd8) == 0 || F<std::uint8_t>(s, 0xd9) != 0 ||
            F<std::uint8_t>(s, 0xda) == 0 || F<std::uint64_t>(s, 0xf0) == 0)
            return;
    } else {
        SpAddRef(ctrl);
    }
    SpUnwindGuard guard{ctrl};
    if (sp != nullptr) {
        char* s = *sp;
        std::uint64_t id0;
        if (F<std::uint8_t>(s, 0xd8) != 0 && F<std::uint8_t>(s, 0xd9) == 0 &&
            F<std::uint8_t>(s, 0xda) != 0 && (id0 = F<std::uint64_t>(s, 0xf0)) != 0 &&
            F<std::uint8_t>(s, 0xdc) != 0 && F<std::uint8_t>(s, 0x1e0) != 0 &&
            F<std::uint8_t>(s, 0x320) == 0 && req[0] == id0 &&
            sub_140089620(reinterpret_cast<RawString*>(s + 0x110),
                          reinterpret_cast<RawString*>(req + 23))) {
            std::uint64_t id1 = F<std::uint64_t>(s, 0xe0);
            if (req[1] == id1 && req[2] == F<std::uint64_t>(s, 0x140)) {
                char* ebeg = F<char*>(s, 0x258);
                char* eend = F<char*>(s, 0x260);
                std::uint64_t count = static_cast<std::uint64_t>((eend - ebeg) >> 3) *
                                      0x86bca1af286bca1bull;
                if (index < count) {
                    char* nbeg = F<char*>(s, 0x80);
                    char* nend = F<char*>(s, 0x88);
                    char* it = nbeg;
                    while (it != nend && !sub_140089620(reinterpret_cast<RawString*>(it), name))
                        it += 0x48;
                    if (it != nend) {
                        char* e = ebeg + 0x98 * index;
                        std::uint64_t elen = F<std::uint64_t>(e, 0x80);
                        if (elen != 0) {
                            bool store;
                            if (F<std::uint64_t>(e, 0x8) != 0) {
                                store = sub_140089620(reinterpret_cast<RawString*>(e), name);
                            } else {
                                char* j = ebeg;
                                while (j != eend &&
                                       !sub_140089620(reinterpret_cast<RawString*>(j), name))
                                    j += 0x98;
                                store = (j == eend);
                            }
                            if (store) {
                                std::uint64_t v2d8 = F<std::uint64_t>(s, 0xf8);
                                LocalStr t1;
                                sub_1400883a0(&t1.s, F<const char*>(e, 0x78), elen);
                                LocalStr t2;
                                sub_1400883a0(&t2.s, name->p, name->n);
                                F<std::uint64_t>(s, 0x2d8) = v2d8;
                                F<std::uint64_t>(s, 0x2c8) = id0;
                                F<std::uint64_t>(s, 0x2d0) = id1;
                                sub_140ad3540(reinterpret_cast<RawString*>(s + 0x2e0), &t1.s);
                                sub_140ad3540(reinterpret_cast<RawString*>(s + 0x300), &t2.s);
                            }
                            if (store) {
                                F<std::uint8_t>(s, 0x320) = 1;
                                F<std::uint64_t>(s, 0x328) = value;
                            }
                        }
                    }
                }
            }
        }
    }
    guard.c = nullptr;
    if (ctrl != nullptr) SpRelease(ctrl);
}

// 0x1403ba550 (248 bytes): copies the shared_ptr at host+0xe8/+0xf0 of the
// dialog host (App+0xe490) into App+0xb778/+0xb780 and calls 0x14039d4f0.
std::uint64_t sub_1403ba550(void** fn, void* a) {
    char* app = static_cast<char*>(*fn);
    char* host_p = F<char*>(app, 0xe490);
    std::uint64_t p = 0;
    void* nctrl = nullptr;
    if (host_p != nullptr) {
        char* host = *reinterpret_cast<char**>(host_p);
        p = F<std::uint64_t>(host, 0xe8);
        nctrl = F<void*>(host, 0xf0);
        if (nctrl != nullptr) SpAddRef(nctrl);
    }
    void* old = F<void*>(app, 0xb780);
    F<std::uint64_t>(app, 0xb778) = p;
    F<void*>(app, 0xb780) = nctrl;
    if (old != nullptr) SpRelease(old);
    return sub_14039d4f0(static_cast<char*>(*fn) + 0xb578, a);
}

// 0x1403ba680 (30 bytes): calls the std::function at obj+0x60 (obj captured
// in the functor); returns 1 when it is empty.
std::uint64_t sub_1403ba680(void** fn, void* a, void* b, void* c) {
    char* obj = static_cast<char*>(*fn);
    if (F<std::uint64_t>(obj, 0x70) != 0)
        return F<std::uint64_t (*)(void*, void*, void*, void*)>(obj, 0x78)(obj + 0x60, a, b, c);
    return 1;
}

// 0x1403ba6a0 (25 bytes): calls the std::function at obj+0x40 when set.
void sub_1403ba6a0(void** fn, void* a, void* b, void* c) {
    char* obj = static_cast<char*>(*fn);
    if (F<std::uint64_t>(obj, 0x50) != 0)
        F<void (*)(void*, void*, void*, void*)>(obj, 0x58)(obj + 0x40, a, b, c);
}

// 0x1403ba6c0 (17 bytes): calls the std::function at obj+0x0 when set.
void sub_1403ba6c0(void** fn, void* a, void* b, void* c) {
    char* obj = static_cast<char*>(*fn);
    if (F<std::uint64_t>(obj, 0x10) != 0) F<void (*)(void*, void*, void*, void*)>(obj, 0x18)(obj, a, b, c);
}

// std::function _M_manager for a lambda stored in place (one pointer).
namespace {
template <std::uint64_t TypeInfoVa>
inline bool LocalLambdaManager(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, TypeInfoVa);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}
}  // namespace

bool sub_1403ba6e0(void** d, void** s, std::int32_t op) { return LocalLambdaManager<0x140c3bcb0>(d, s, op); }
bool sub_1403ba720(void** d, void** s, std::int32_t op) { return LocalLambdaManager<0x140c3bca0>(d, s, op); }
bool sub_1403ba760(void** d, void** s, std::int32_t op) { return LocalLambdaManager<0x140c3bc90>(d, s, op); }
bool sub_1403ba7a0(void** d, void** s, std::int32_t op) { return LocalLambdaManager<0x140c3bc80>(d, s, op); }

// 0x1403ba7e0 / 0x1403ba800 (29 bytes): boost::function invoker of
// bind_t<void, mf1<void,T,A*>, list2<value<T*>, arg<1>>>; buffer =
// {pmf ptr, pmf adj, T*}.  The argument registers are forwarded.
namespace {
inline void InvokeBoundMf1(std::uint64_t* buf, void* a, void* b, void* c) {
    std::uint64_t fp = buf[0];
    char* self = reinterpret_cast<char*>(buf[1] + buf[2]);
    if (fp & 1) fp = *reinterpret_cast<std::uint64_t*>(*reinterpret_cast<char**>(self) + fp - 1);
    reinterpret_cast<void (*)(void*, void*, void*, void*)>(fp)(self, a, b, c);
}
}  // namespace

void sub_1403ba7e0(std::uint64_t* buf, void* a, void* b, void* c) { InvokeBoundMf1(buf, a, b, c); }
void sub_1403ba800(std::uint64_t* buf, void* a, void* b, void* c) { InvokeBoundMf1(buf, a, b, c); }

// 0x1403ba820 (715 bytes): dialog request filter.  Five std::function
// objects (captured App*) are built on the stack; when the first predicate is
// false and the second true, "Ignoring dialog request" goes to the log
// functor, otherwise (second false) the request is forwarded to 0x1403ba550.
void sub_1403ba820(void** fn, void* request) {
    void* app = *fn;
    StackFn f0{reinterpret_cast<std::uint64_t>(app), 0, GB_G(FnManager, 0x140c3bcf0),
               reinterpret_cast<void*>(&sub_1403acf10)};
    StackFn f1{reinterpret_cast<std::uint64_t>(app), 0, GB_G(FnManager, 0x140c3bcf8),
               reinterpret_cast<void*>(&sub_1403acf70)};
    StackFn f2{0, 0, GB_G(FnManager, 0x140c3bd00), reinterpret_cast<void*>(&sub_1403acff0)};
    StackFn f3{reinterpret_cast<std::uint64_t>(app), 0, GB_G(FnManager, 0x140c3bd08),
               reinterpret_cast<void*>(&::sub_1403ba550)};
    StackFn f4{0, 0, GB_G(FnManager, 0x140c3bd10), reinterpret_cast<void*>(&sub_1403ad1f0)};
    if (sub_1403acf10(&f0)) return;
    if (!sub_1403acf70(&f1)) {
        ::sub_1403ba550(&f3, request);
        return;
    }
    LocalStr msg;
    char alloc;
    sub_140075c40(&msg.s, GB_GP(const char, 0x140c3a620), &alloc);
    if (f4.mgr == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, RawString*)>(f4.inv)(&f4, &msg.s);
}

// boost::function functor_manager for small in-place functors.
// op: 0 clone, 1 move, 2 destroy, 3 check_functor_type, other get_type.
namespace {
template <std::uint64_t TypeInfoVa, int Words>
inline void BoostSmallManager(std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    if (op != 4) {
        if (op <= 1) {
            for (int i = 0; i < Words; ++i) out[i] = in[i];
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            bool eq = sub_140a847f0(reinterpret_cast<void*>(out[0]), GB_GP(void, TypeInfoVa));
            out[0] = eq ? reinterpret_cast<std::uint64_t>(in) : 0;
            return;
        }
    }
    auto* ti = reinterpret_cast<gt::platform::BoostFunctionTypeInfo*>(out);
    ti->type = GB_GP(void, TypeInfoVa);
    *reinterpret_cast<std::uint16_t*>(&ti->const_q) = 0;
}
}  // namespace

// App::InitStore()::{lambda(std::string const&)#6} and siblings.
void sub_1403baaf0(std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BoostSmallManager<0x140c3bce0, 1>(in, out, op);
}
void sub_1403bab70(std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BoostSmallManager<0x140c3bcd0, 1>(in, out, op);
}
// bind_t<void, mf1<void,NativeStorePopup,VariantList*>, ...> and sibling.
void sub_1403babf0(std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BoostSmallManager<0x140c3bc70, 3>(in, out, op);
}
void sub_1403bac80(std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BoostSmallManager<0x140c3bc50, 3>(in, out, op);
}

// 0x1403bad10 (223 bytes): lambda invoker; builds a vector of 0x70-byte
// records (three std::string at +0x8/+0x28/+0x48) with 0x1406888a0, hands it
// to 0x1403a9e20 and destroys it (out-of-line 0x1400826c0 when unwinding).
void sub_1403bad10(void** fn, void* arg) {
    char* app = static_cast<char*>(*fn);
    std::uint32_t flag = 0;
    if (F<std::uint64_t>(app, 0xb980) != 0) flag = static_cast<std::uint8_t>(F<std::uint8_t>(app, 0xb988) ^ 1);
    struct Vec {
        char* b;
        char* e;
        char* c;
    } v;
    sub_1406888a0(&v, arg, flag);
    struct Guard {
        Vec* v;
        ~Guard() {
            if (v != nullptr) sub_1400826c0(v);
        }
    } g{&v};
    sub_1403a9e20(app, &v);
    g.v = nullptr;
    char* end = v.e;
    char* it = v.b;
    for (; it != end; it += 0x70) {
        for (std::uintptr_t off : {std::uintptr_t{0x48}, std::uintptr_t{0x28}, std::uintptr_t{0x8}}) {
            auto* s = reinterpret_cast<RawString*>(it + off);
            if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
        }
    }
    if (v.b != nullptr) sub_140af1ff0(v.b, static_cast<std::uint64_t>(v.c - v.b));
}

// 0x1403badf0 (2889 bytes): std::vector<std::pair<std::string,
// std::string>>::push_back(value_type&&) (element 0x40 bytes).
void sub_1403badf0(char** vec, RawString* val) {
    char* end = vec[1];
    if (end != vec[2]) {
        auto* d = reinterpret_cast<RawString*>(end);
        MoveConstructStr(&d[0], &val[0]);
        ResetStr(&val[0]);
        MoveConstructStr(&d[1], &val[1]);
        ResetStr(&val[1]);
        vec[1] += 0x40;
        return;
    }
    char* begin = vec[0];
    std::int64_t used = end - begin;
    std::int64_t n = used >> 6;
    if (n == 0x1ffffffffffffffll) sub_140b99a30(GB_GP(const char, 0x140c3a638));
    std::uint64_t grow = n != 0 ? static_cast<std::uint64_t>(n) : 1;
    std::uint64_t len = grow + static_cast<std::uint64_t>(n);
    if (len > 0x1ffffffffffffffull) len = 0x1ffffffffffffffull;
    std::uint64_t bytes = len << 6;
    char* nb = static_cast<char*>(sub_140af2030(bytes));
    auto* ne = reinterpret_cast<RawString*>(nb + used);
    MoveConstructStr(&ne[0], &val[0]);
    ResetStr(&val[0]);
    MoveConstructStr(&ne[1], &val[1]);
    ResetStr(&val[1]);
    char* out = nb;
    for (char* src = begin; src != end; src += 0x40, out += 0x40) {
        auto* s = reinterpret_cast<RawString*>(src);
        auto* d = reinterpret_cast<RawString*>(out);
        MoveConstructStr(&d[0], &s[0]);
        ResetStr(&s[0]);
        MoveConstructStr(&d[1], &s[1]);
        if (s[0].p != s[0].buf) sub_140af1ff0(s[0].p, s[0].cap + 1);
    }
    out += 0x40;
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(vec[2] - begin));
    vec[0] = nb;
    vec[1] = out;
    vec[2] = nb + bytes;
}

namespace {

// Guard that disposes a RawString with the original _M_dispose on unwinding.
struct StrUnwindGuard {
    RawString* s;
    ~StrUnwindGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

inline void InlineStrFree(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// boost::detail::sp_counted_base::weak_release with destroy() devirtualised
// against the default implementation `def` (then the deleting dtor is used).
inline void WeakRelease(char* cnt, const void* def) {
    if (__atomic_sub_fetch(&F<std::int32_t>(cnt, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
        void** vt = F<void**>(cnt, 0);
        if (vt[3] == def)
            reinterpret_cast<void (*)(void*)>(vt[1])(cnt);
        else
            reinterpret_cast<void (*)(void*)>(vt[3])(cnt);
    }
}

}  // namespace

// 0x1403bb940 (536 bytes): moves the pending event name out of self+0x148
// and, when it is "OnStoreBuyConfirm" and the std::function at self+0x0 is
// set, calls a copy of that function with the name.
void sub_1403bb940(char* self) {
    RawString tmp;
    tmp.buf[0] = 0;
    tmp.p = tmp.buf;
    std::uint64_t len = F<std::uint64_t>(self, 0x150);
    if (len == 0) return;
    auto* src = reinterpret_cast<RawString*>(self + 0x148);
    if (src->p == src->buf) {
        if (len == 1)
            tmp.buf[0] = src->buf[0];
        else
            __builtin_memcpy(tmp.buf, src->p, len);
        tmp.buf[len] = 0;
        tmp.n = len;
    } else {
        tmp.p = src->p;
        tmp.n = len;
        tmp.cap = src->cap;
        src->p = src->buf;
    }
    char* sp = src->p;
    src->buf[0] = 0;
    *sp = 0;
    src->n = 0;
    StrUnwindGuard g{&tmp};
    if (tmp.n == 17) {
        const char* c = tmp.p;
        if (((*reinterpret_cast<const std::uint64_t*>(c) ^ 0x4265726f74536e4full) |
             (*reinterpret_cast<const std::uint64_t*>(c + 8) ^ 0x7269666e6f437975ull)) == 0 &&
            c[16] == 0x6d && F<FnManager>(self, 0x10) != nullptr) {
            FnManager m = F<FnManager>(self, 0x10);
            StackFn copy{0, 0, nullptr, nullptr};
            m(&copy, self, 2);
            copy.mgr = F<FnManager>(self, 0x10);
            copy.inv = F<void*>(self, 0x18);
            if (copy.mgr == nullptr) sub_140b99cb0();
            reinterpret_cast<void (*)(void*, RawString*)>(copy.inv)(&copy, &tmp);
        }
    }
    g.s = nullptr;
    InlineStrFree(&tmp);
}

// 0x1403bbb60 (891 bytes): connects the "OnButtonSelected" signal of the
// entity *pent to boost::bind(&T::fn_1403c00b0, captured object, _1)
// (boost::signals2 connect inlined: garbage_collecting_lock + nolock_connect).
void sub_1403bbb60(void** fn, void** pent) {
    char* ent = static_cast<char*>(*pent);
    RawString name;
    name.p = name.buf;
    {
        std::uint64_t cap = 16;
        name.p = sub_140ad2550(&name, &cap, 0);
        name.cap = cap;
        __builtin_memcpy(name.p, GB_GP(const char, 0x140c3bd20), 16);  // "OnButtonSelected"
        name.p[cap] = 0;
        name.n = cap;
    }
    StrUnwindGuard g_name{&name};
    char* fo = static_cast<char*>(sub_1405cff00(ent + 0x78, &name));
    void* obj = *fn;

    // signals2::slot: tracked vector (+0x0..+0x18), boost::function (+0x18).
    alignas(16) std::uint64_t slot[8];
    slot[0] = slot[1] = slot[2] = slot[3] = 0;
    struct SlotGuard {
        std::uint64_t* s;
        int phase;  // 1: function being assigned, 2: complete slot
        ~SlotGuard() {
            if (phase == 2) {
                sub_1400040b0(s);
            } else if (phase == 1) {
                std::uint64_t vt = s[3];
                if (vt != 0 && (vt & 1) == 0) {
                    FnManager m = *reinterpret_cast<FnManager*>(vt & ~1ull);
                    if (m != nullptr) m(s + 4, s + 4, 2);
                }
                sub_140078310(s);
            }
        }
    } g_slot{slot, 1};
    {
        alignas(16) std::uint64_t f[4];
        f[3] = reinterpret_cast<std::uint64_t>(obj);
        f[1] = reinterpret_cast<std::uint64_t>(&::sub_1403c00b0);
        f[2] = 0;
        f[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c3bcc0)) | 1;
        struct FnGuard {
            std::uint64_t* f;
            ~FnGuard() {
                std::uint64_t vt = f[0];
                if (vt != 0 && (vt & 1) == 0) {
                    FnManager m = *reinterpret_cast<FnManager*>(vt & ~1ull);
                    if (m != nullptr) m(f + 1, f + 1, 2);
                }
            }
        } g_fn{f};
        sub_1400ab140(f, slot + 3);
    }
    g_slot.phase = 2;
    char* impl = F<char*>(fo, 0x18);
    // garbage_collecting_lock: auto_buffer<shared_ptr<void>, store_n_objects<10>>
    // (inline storage +0x0, capacity +0xa0, buffer +0xa8, size +0xb0) and the
    // mutex (+0xb8).
    alignas(16) std::uint8_t lock[0xc0];
    F<void*>(lock, 0xa8) = lock;
    F<std::uint64_t>(lock, 0xa0) = 10;
    F<std::uint64_t>(lock, 0xb0) = 0;
    F<void*>(lock, 0xb8) = F<void*>(impl, 0x18);
    alignas(16) std::uint64_t conn[2];
    {
        struct LockGuard {
            std::uint8_t* l;
            int phase;  // 1: locked, 2: unlocked (buffer only)
            ~LockGuard() {
                if (phase == 1)
                    sub_140088b80(l);
                else if (phase == 2 && F<void*>(l, 0xa8) != nullptr)
                    sub_140b6df20(l);
            }
        } g_lock{lock, 0};
        EnterCriticalSection(F<void*>(lock, 0xb8));
        g_lock.phase = 1;
        sub_14009f950(conn, impl, lock, slot);
        g_lock.phase = 2;
        LeaveCriticalSection(F<void*>(lock, 0xb8));
        char* buf = F<char*>(lock, 0xa8);
        if (buf != nullptr) {
            std::uint64_t size = F<std::uint64_t>(lock, 0xb0);
            if (size != 0) {
                char* lo = buf - 0x10;
                char* p = buf + ((size - 1) << 4);
                while (lo < p) {
                    char* cnt = F<char*>(p, 0x8);
                    if (cnt != nullptr &&
                        __atomic_sub_fetch(&F<std::int32_t>(cnt, 0x8), 1, __ATOMIC_SEQ_CST) == 0) {
                        GB_VCALL(void(void*), cnt, 0x10)(cnt);
                        WeakRelease(cnt, GB_G(void*, 0x140d05610));
                    }
                    p -= 0x10;
                }
                buf = F<char*>(lock, 0xa8);
            }
            g_lock.phase = 0;
            std::uint64_t cap = F<std::uint64_t>(lock, 0xa0);
            if (cap > 10) sub_140af1ff0(buf, cap << 4);
        }
        g_lock.phase = 0;
    }
    char* ccnt = reinterpret_cast<char*>(conn[1]);
    if (ccnt != nullptr) WeakRelease(ccnt, GB_GP(char, 0x1400014a0));
    g_slot.phase = 0;
    sub_1400040b0(slot);
    g_name.s = nullptr;
    InlineStrFree(&name);
}

// 0x1403bbee0 (274 bytes): if `key` equals one of the four u16 key codes at
// (*ctx)+0x32..+0x38, opens the popup anchored at the matching entity
// (ctx[1]+0xc2d0 + 8*i) offset by half of ctx[1]+0xc310 and returns 1.
std::uint64_t sub_1403bbee0(char** ctx, std::int32_t key) {
    char* keys = ctx[0];
    std::int64_t i;
    if (key == F<std::uint16_t>(keys, 0x32))
        i = 0;
    else if (key == F<std::uint16_t>(keys, 0x34))
        i = 1;
    else if (key == F<std::uint16_t>(keys, 0x36))
        i = 2;
    else if (static_cast<std::int32_t>(F<std::uint16_t>(keys, 0x38)) == key)
        i = 3;
    else
        return 0;
    char* app = ctx[1];
    float k = GB_G(float, 0x140c3bd30) * F<float>(app, 0xc310);
    void* ent = F<void*>(app, i * 8 + 0xc2d0);
    std::uint64_t zero = 0;
    float pos[2];
    sub_1405faf30(pos, ent, &zero);
    float y = pos[1] + k;
    float x = k + pos[0];
    sub_140061ac0(ctx[1], x, y);
    F<std::uint8_t>(ctx[1], 0x11448) = 0;
    sub_1405d3270(1, x, y, nullptr);
    return 1;
}


// 0x1403bf8a0 (113 bytes): logs a failed live consumable use (global state
// at 0x140deec00) and prints every collected "LIVE seen" line, then flushes
// stdout (tail call).
int sub_1403bf8a0(void* msg) {
    sub_1405c0d60(GB_GP(const char, 0x140c3b868), GB_G(std::uint32_t, 0x140deec0c),
                  GB_G(std::uint32_t, 0x140deec14), GB_G(std::uint32_t, 0x140deec18), msg);
    char* it = GB_G(char*, 0x140deec38);
    char* end = GB_G(char*, 0x140deec40);
    while (it != end) {
        const char* s = *reinterpret_cast<const char**>(it);
        it += 0x20;
        sub_140305160(GB_GP(const char, 0x140c3b8a3), s);
    }
    return fflush(__acrt_iob_func(1));
}

// 0x1403bf920 (334 bytes): returns (by value) the 9x7 neighbourhood of tile
// values ((fg << 16) | bg) around (*c[0], *c[1]) of the world map c[2];
// tiles outside the map yield 0.  Tiles: vector at map+0x68, stride 0xf8.
std::uint32_t** sub_1403bf920(std::uint32_t** out, void** c) {
    out[2] = nullptr;
    out[0] = nullptr;
    out[1] = nullptr;
    struct Guard {
        std::uint32_t** v;
        ~Guard() {
            if (v != nullptr && v[0] != nullptr)
                sub_140af1ff0(v[0], reinterpret_cast<char*>(v[2]) - reinterpret_cast<char*>(v[0]));
        }
    } g{out};
    for (std::int32_t dy = -3; dy != 4; ++dy) {
        for (std::int32_t dx = -4; dx != 5; ++dx) {
            std::uint32_t x = static_cast<std::uint32_t>(*static_cast<std::int32_t*>(c[0]) + dx);
            std::uint32_t y = static_cast<std::uint32_t>(*static_cast<std::int32_t*>(c[1]) + dy);
            std::uint32_t val = 0;
            char* map = static_cast<char*>(c[2]);
            std::int32_t w;
            if (static_cast<std::int32_t>(x | y) >= 0 &&
                (w = F<std::int32_t>(map, 0x38)) > static_cast<std::int32_t>(x) &&
                F<std::int32_t>(map, 0x3c) > static_cast<std::int32_t>(y)) {
                std::uint64_t idx = static_cast<std::uint64_t>(y) * static_cast<std::uint32_t>(w) + x;
                char* tb = F<char*>(map, 0x68);
                std::uint64_t n = static_cast<std::uint64_t>((F<char*>(map, 0x70) - tb) >> 3) *
                                  0xef7bdef7bdef7bdfull;
                if (idx >= n) sub_140b99ad0(GB_GP(const char, 0x140c3a680), idx, n);
                char* t = tb + idx * 0xf8;
                val = (static_cast<std::uint32_t>(F<std::uint16_t>(t, 0x14)) << 16) |
                      F<std::uint16_t>(t, 0x16);
            }
            std::uint32_t tmp = val;
            if (out[1] == out[2]) {
                sub_14009cc70(out, &tmp);
            } else {
                *out[1] = tmp;
                out[1] += 1;
            }
        }
    }
    g.v = nullptr;
    return out;
}

// 0x1403bfa70 (213 bytes): true when the collected live log (0x140deec38)
// contains "Frozen`` mod added" and no later-or-equal "Frozen`` mod removed"
// (removed index == npos or below the added index).
bool sub_1403bfa70() {
    if (GB_G(char*, 0x140deec40) == GB_G(char*, 0x140deec38)) return false;
    std::uint64_t removed = ~0ull;
    std::uint64_t added = ~0ull;
    std::uint64_t i = 0;
    do {
        std::uint64_t off = i << 5;
        if (sub_140a3ac60(reinterpret_cast<RawString*>(GB_G(char*, 0x140deec38) + off),
                          GB_GP(const char, 0x140c3b8b1), 0, 0x12) != ~0ull)
            added = i;
        if (sub_140a3ac60(reinterpret_cast<RawString*>(GB_G(char*, 0x140deec38) + off),
                          GB_GP(const char, 0x140c3b8c4), 0, 0x14) != ~0ull)
            removed = i;
        ++i;
    } while (i < static_cast<std::uint64_t>((GB_G(char*, 0x140deec40) - GB_G(char*, 0x140deec38)) >> 5));
    if (added == ~0ull) return false;
    return (removed == ~0ull) | (removed < added);
}

// 0x1403bfb50 (83 bytes): foreground id (u16 at +0x14) of tile (*x, *y)
// with vector::at range check.
std::uint32_t sub_1403bfb50(char* map, std::uint32_t* y, std::uint32_t* x) {
    std::uint64_t idx = static_cast<std::uint64_t>(*y) * F<std::uint32_t>(map, 0x38) + *x;
    char* tb = F<char*>(map, 0x68);
    std::uint64_t n = static_cast<std::uint64_t>((F<char*>(map, 0x70) - tb) >> 3) * 0xef7bdef7bdef7bdfull;
    if (idx >= n) sub_140b99ad0(GB_GP(const char, 0x140c3a680), idx, n);
    return F<std::uint16_t>(tb + idx * 0xf8, 0x14);
}

// 0x1403bfbb0 (95 bytes): tile (x, *y) is empty (foreground and background 0).
std::uint32_t sub_1403bfbb0(char* map, std::int32_t* y, std::int32_t x) {
    std::uint64_t idx = static_cast<std::uint32_t>(*y * F<std::int32_t>(map, 0x38) + x);
    char* tb = F<char*>(map, 0x68);
    std::uint64_t n = static_cast<std::uint64_t>((F<char*>(map, 0x70) - tb) >> 3) * 0xef7bdef7bdef7bdfull;
    if (idx >= n) sub_140b99ad0(GB_GP(const char, 0x140c3a680), idx, n);
    char* t = tb + idx * 0xf8;
    std::uint32_t r = 0;
    if (F<std::uint16_t>(t, 0x14) == 0) r = F<std::uint16_t>(t, 0x16) == 0;
    return r;
}

// 0x1403bfc10 (1170 bytes): std::function invoker (capture App*).  When the
// app is in state 6 and the predicate std::function at App+0xb668 accepts,
// a pending dialog request (see 0x1403b9e00) of the current dialog whose id
// matches App+0xb708 is consumed: the request is reset to its default value
// and, if it is at most 5000 ms old, App+0xbaa0 is raised around
// 0x14009ef10(App+0xdf00, arg).
void sub_1403bfc10(void** fn, void* arg, void* arg2) {
    char* app = static_cast<char*>(*fn);
    if (F<std::int32_t>(app, 0xe08) != 6 || F<std::uint64_t>(app, 0xb6e8) == 0 ||
        F<std::uint8_t>(app, 0xb938) != 0 || F<std::uint64_t>(app, 0xb738) == 0)
        return;
    if (F<std::uint64_t>(app, 0xb678) == 0) sub_140b99cb0();
    if (!F<bool (*)(void*, void*, void*)>(app, 0xb680)(app + 0xb668, arg, arg2)) return;
    char* host_p = F<char*>(*fn, 0xe490);
    std::uint64_t sp[2];  // shared_ptr copy {px, pn}
    std::int64_t now;
    if (host_p == nullptr) {
        sp[0] = 0;
        sp[1] = 0;
        now = sub_140acb700();
    } else {
        char* host = *reinterpret_cast<char**>(host_p);
        sp[0] = F<std::uint64_t>(host, 0xf8);
        sub_140077e00(&sp[1], host + 0x100);
        now = sub_140acb700();
    }
    struct Guard {
        std::uint64_t* pn;
        ~Guard() {
            if (pn != nullptr && *pn != 0) sub_1400057b0(reinterpret_cast<void*>(*pn));
        }
    } g{&sp[1]};
    char** px = reinterpret_cast<char**>(sp[0]);
    if (px != nullptr) {
        char* s = *px;
        if (F<std::uint8_t>(s, 0xd8) != 0 && F<std::uint8_t>(s, 0xd9) == 0 &&
            F<std::uint8_t>(s, 0xda) != 0 && F<std::uint64_t>(s, 0xf0) != 0 &&
            F<std::uint8_t>(s, 0xdc) != 0 && F<std::uint8_t>(s, 0x1e0) != 0) {
            std::uint8_t fresh = F<std::uint8_t>(s, 0x320);
            if (fresh == 0 && F<std::uint64_t>(s, 0x2c8) != 0 &&
                F<std::uint64_t>(*fn, 0xb708) == F<std::uint64_t>(s, 0xe0)) {
                std::uint64_t ms = static_cast<std::uint64_t>(now / 1000000);
                std::uint64_t at = F<std::uint64_t>(s, 0x328);
                if (ms >= at) fresh = (ms - at) <= 0x1388;
                // pending = {} (inlined move-assign of a default request;
                // both strings keep their storage and become empty)
                F<std::uint64_t>(s, 0x2d8) = 0;
                F<std::uint64_t>(s, 0x2c8) = 0;
                F<std::uint64_t>(s, 0x2d0) = 0;
                auto* s1 = reinterpret_cast<RawString*>(s + 0x2e0);
                s1->p[0] = 0;
                s1->n = 0;
                auto* s2 = reinterpret_cast<RawString*>(s + 0x300);
                s2->p[0] = 0;
                s2->n = 0;
                F<std::uint8_t>(s, 0x320) = 0;
                F<std::uint64_t>(s, 0x328) = 0;
                if (fresh) {
                    char* a = static_cast<char*>(*fn);
                    F<std::uint8_t>(a, 0xbaa0) = 1;
                    sub_14009ef10(F<void*>(a, 0xdf00), arg);
                    a = static_cast<char*>(*fn);
                    std::uint64_t* q = F<std::uint64_t*>(a, 0xbd30);
                    if (q == nullptr || *q == 0 || F<std::uint8_t>(a, 0xbd70) != 0)
                        F<std::uint8_t>(a, 0xbaa0) = 0;
                }
            }
        }
    }
    g.pn = nullptr;
    if (sp[1] != 0) sub_1400057b0(reinterpret_cast<void*>(sp[1]));
}

// 0x1403c00b0 (716 bytes): OnButtonSelected handler bound by 0x1403bbb60
// (self, VariantList*).  Takes the selected entity (Variant[1]), copies its
// name, starts the close animation (+0x90/+0x98) and calls the "url"
// callback (std::function at +0x20 with self+0xc8) or, unless the name is
// "cancel", the result callback (std::function at +0x0 with the name).
void sub_1403c00b0(char* self, char* vl) {
    char* d = F<char*>(self, 0x80);
    bool take;
    if (d != nullptr && F<std::uint8_t>(d, 0x1b9) != 0 && F<std::uint8_t>(d, 0x1ba) != 0)
        take = true;
    else
        take = F<std::uint64_t>(self, 0x88) != 0 && F<std::uint8_t>(self, 0xa0) == 0;
    if (!take) return;
    char* ent;
    if (F<std::int32_t>(vl, 0x48) != 0) {
        ent = F<char*>(vl, 0x50);
        if (ent == nullptr) return;
    } else {
        char* sig = F<char*>(vl, 0x88);
        F<std::int32_t>(vl, 0x48) = 6;
        F<void*>(vl, 0x50) = nullptr;
        if (sig == nullptr) return;
        sub_140088ca0(F<void*>(sig, 0x8), vl + 0x48);
        ent = F<char*>(vl, 0x50);
        if (ent == nullptr) return;
    }
    RawString name;
    name.p = name.buf;
    StrUnwindGuard g1{&name};
    sub_1400883a0(&name, F<const char*>(ent, 0x28), F<std::uint64_t>(ent, 0x30));
    std::uint64_t n = name.n;
    const char* p = name.p;
    bool is_url;
    bool call_result;
    if (n == 3) {
        is_url = *reinterpret_cast<const std::uint16_t*>(p) == 0x7275 && p[2] == 0x6c;
        call_result = !is_url;
    } else {
        is_url = false;
        call_result = true;
        if (n == 6 && *reinterpret_cast<const std::uint32_t*>(p) == 0x636e6163 &&
            *reinterpret_cast<const std::uint16_t*>(p + 4) == 0x6c65)
            call_result = false;
    }
    RawString copy;
    copy.p = copy.buf;
    sub_1400883a0(&copy, p, n);
    g1.s = nullptr;
    InlineStrFree(&name);
    StrUnwindGuard g2{&copy};
    F<std::uint8_t>(self, 0xa0) = 1;
    F<std::uint32_t>(self, 0xa8) = sub_1405bf190();
    char* app = sub_140008d50();
    std::int32_t base = F<std::uint32_t>(self, 0xa8) != 0 ? F<std::int32_t>(app, 0x1d4) : F<std::int32_t>(app, 0x1cc);
    F<std::int32_t>(self, 0xa4) = base + 500;
    std::uint32_t t = sub_1405bf190();
    sub_1405f3ae0(F<void*>(self, 0x90), 1, 300, 0, t);
    sub_1405f1340(F<void*>(self, 0x90));
    sub_1404616a0(F<void*>(self, 0x98));
    F<void*>(self, 0x98) = nullptr;
    if (is_url && F<std::uint64_t>(self, 0x30) != 0)
        F<void (*)(void*, void*)>(self, 0x38)(self + 0x20, self + 0xc8);
    if (call_result && F<std::uint64_t>(self, 0x10) != 0)
        F<void (*)(void*, RawString*)>(self, 0x18)(self, &copy);
    g2.s = nullptr;
    InlineStrFree(&copy);
}


// 0x1403c1610 (471 bytes): when the dialog state (+0x80) has an active,
// confirmable request (+0x1bc/+0x1bd), records the result name, resets the
// state, closes the input (0x1403c10e0) and destroys the dialog's entities.
// Returns the +0x1bc / +0x1bd flag (0 when nothing was done).
std::uint32_t sub_1403c1610(char* self, RawString* name) {
    std::uint32_t r = 0;
    char* st = F<char*>(self, 0x80);
    if (st == nullptr) return r;
    std::int64_t now = sub_140acb700();
    r = F<std::uint8_t>(st, 0x1bc);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    r = F<std::uint8_t>(st, 0x1bd);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    sub_1408ffbe0(st + 0x60, static_cast<std::uint64_t>(now / 1000000));
    std::uint8_t was_open = F<std::uint8_t>(st, 0x1b9);
    sub_140ad2440(st + 0x128, name);
    std::uint64_t keep = 0;
    F<char*>(st, 0x148)[0] = 0;
    F<std::uint64_t>(st, 0x150) = 0;
    F<std::uint8_t>(st, 0x1bb) = 0;
    F<std::uint16_t>(st, 0x1b9) = 0x101;
    F<std::uint8_t>(st, 0x1bd) = 0;
    if (was_open != 0) keep = F<std::uint64_t>(st, 0x178);
    F<std::uint8_t>(st, 0x1bf) = 0;
    F<std::int32_t>(st, 0x1c0) = -1;
    F<std::uint64_t>(st, 0x178) = keep;
    for (std::uintptr_t o = 0x190; o < 0x1b0; o += 8) F<std::uint64_t>(st, o) = 0;
    ::sub_1403c10e0(st);
    sub_140006e40(self + 0xe8);
    void* e = F<void*>(self, 0x88);
    F<void*>(self, 0x88) = nullptr;
    if (e != nullptr) {
        sub_1405f0550(e);
        sub_140af1ff0(e, 0xf8);
    }
    char* b = F<char*>(self, 0xb0);
    char* end = F<char*>(self, 0xb8);
    if (b != end) {
        for (char* it = b; it != end; it += 0x10) {
            void* q = *reinterpret_cast<void**>(it);
            if (q != nullptr) {
                sub_1405f0550(q);
                sub_140af1ff0(q, 0xf8);
            }
        }
        F<char*>(self, 0xb8) = b;
    }
    F<std::uint8_t>(self, 0xa0) = 0;
    F<std::uint64_t>(self, 0xa4) = 0x100000000ull;
    F<std::uint64_t>(self, 0x90) = 0;
    F<std::uint64_t>(self, 0x98) = 0;
    F<char*>(self, 0xc8)[0] = 0;
    F<std::uint64_t>(self, 0xd0) = 0;
    return r;
}


// 0x1403c17f0 (282 bytes): key handler of the dialog state: refreshes the
// "input allowed" flag (+0x1be) from the predicate std::function at +0x40
// and, for Escape (27), cancels an open request ("cancel").
std::uint32_t sub_1403c17f0(char* st, std::int32_t key) {
    std::uint32_t r = F<std::uint8_t>(st, 0x1b9);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    if (F<std::uint64_t>(st, 0x50) == 0 ||
        F<bool (*)(void*, std::int64_t)>(st, 0x58)(st + 0x40, key)) {
        F<std::uint8_t>(st, 0x1be) = 1;
        if (key != 0x1b) return r;
    } else {
        std::uint64_t m1 = GB_G(std::uint64_t, 0x140c3bdd8);  // -1.0
        F<std::int32_t>(st, 0x1c0) = -1;
        F<std::uint16_t>(st, 0x1be) = 0;
        F<std::uint64_t>(st, 0x180) = m1;
        F<std::uint64_t>(st, 0x188) = m1;
        if (key != 0x1b) return r;
    }
    std::int64_t now = sub_140acb700();
    if (F<std::uint8_t>(st, 0x1b9) != 0 && F<std::uint8_t>(st, 0x1ba) != 0 && F<std::uint8_t>(st, 0x1be) != 0) {
        sub_140ad1160(st + 0x148, GB_GP(const char, 0x140c3b8dd));  // "cancel"
        F<std::uint16_t>(st, 0x1bc) = 0;
        sub_1408ffbe0(st + 0x60, static_cast<std::uint64_t>(now / 1000000));
        F<std::uint8_t>(st, 0x1ba) = 0;
        F<std::uint8_t>(st, 0x1bf) = 0;
        F<std::int32_t>(st, 0x1c0) = -1;
    }
    F<std::int32_t>(st, 0x3b8) = -1;
    ::sub_1403c0380(st);
    ::sub_1403bb940(st);
    return r;
}

// 0x1403c1910 (907 bytes): pointer handler of the dialog state
// (VariantList: [0] float mode 0..3, [1] vec2 position, [2] uint32 button
// index 0..11).  Drives the touch tracker at +0x60 and the per-button
// pressed flags (App+0x9b8, stride 40).
void sub_1403c1910(char* st, char* vl) {
    if (F<std::uint8_t>(st, 0x1b9) == 0) return;
    if (F<std::uint64_t>(st, 0x50) != 0 && !F<bool (*)(void*, void*)>(st, 0x58)(st + 0x40, vl)) {
        std::uint64_t m1 = GB_G(std::uint64_t, 0x140c3bdd8);  // -1.0
        F<std::int32_t>(st, 0x1c0) = -1;
        F<std::uint16_t>(st, 0x1be) = 0;
        F<std::int32_t>(st, 0x3b8) = -1;
        F<std::uint64_t>(st, 0x180) = m1;
        F<std::uint64_t>(st, 0x188) = m1;
        ::sub_1403c0380(st);
        return;
    }
    std::int32_t type0 = F<std::int32_t>(vl, 0x0);
    F<std::uint8_t>(st, 0x1be) = 1;
    std::int32_t mode;
    bool have_mode = true;
    if (type0 == 0) {
        void* sig = F<void*>(vl, 0x40);
        F<std::int32_t>(vl, 0x0) = 1;
        F<std::uint32_t>(vl, 0x10) = 0;
        if (sig == nullptr) {
            mode = 0;
            have_mode = false;
        } else {
            sub_140088ca0(F<void*>(sig, 0x8), vl);
        }
    }
    if (have_mode) {
        mode = _mm_cvtt_ss2si(_mm_load_ss(&F<float>(vl, 0x10)));
        if (static_cast<std::uint32_t>(mode) > 3) return;
    }
    std::int32_t btn;
    std::uint64_t boff;
    if (F<std::int32_t>(vl, 0x90) == 0) {
        void* sig = F<void*>(vl, 0xd0);
        F<std::int32_t>(vl, 0x90) = 5;
        F<std::uint32_t>(vl, 0xa0) = 0;
        if (sig == nullptr) {
            btn = 0;
            boff = 0;
            goto have_btn;
        }
        sub_140088ca0(F<void*>(sig, 0x8), vl + 0x90);
    }
    {
        std::uint32_t idx = F<std::uint32_t>(vl, 0xa0);
        if (idx > 0xb) return;
        btn = static_cast<std::int32_t>(idx);
        boff = static_cast<std::uint64_t>(idx) * 40;
    }
have_btn:
    char* app = sub_140008d50();
    char* flag = F<char*>(app, 0x9b8) + boff;
    float pos[2];
    if (F<std::int32_t>(vl, 0x48) != 0) {
        __builtin_memcpy(pos, vl + 0x58, 8);
    } else {
        void* sig = F<void*>(vl, 0x88);
        F<std::int32_t>(vl, 0x48) = 3;
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        F<std::uint64_t>(vl, 0x58) = 0;
        if (sig != nullptr) {
            sub_140088ca0(F<void*>(sig, 0x8), vl + 0x48);
            __builtin_memcpy(pos, vl + 0x58, 8);
        }
    }
    std::int64_t now = sub_140acb700();
    std::uint64_t ms = static_cast<std::uint64_t>(now / 1000000);
    double sy = static_cast<double>(static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)));
    double sx = static_cast<double>(static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)));
    sub_1408f8fd0(st + 0x60, sx, sy);
    std::int32_t cur = F<std::int32_t>(st, 0x3b8);
    if (mode == 0) {
        if (cur < 0 && flag[0] == 0) {
            sub_1408ffbe0(st + 0x60, ms);
            if (F<std::uint8_t>(st, 0x1b9) != 0 && F<std::uint8_t>(st, 0x1be) != 0) {
                double x = static_cast<double>(pos[0]);
                double y = static_cast<double>(pos[1]);
                F<std::uint8_t>(st, 0x1bf) = 1;
                F<double>(st, 0x180) = x;
                F<double>(st, 0x188) = y;
                std::int32_t id = sub_1408ff920(st + 0x60, x, y);
                F<std::int32_t>(st, 0x3b8) = btn;
                F<std::int32_t>(st, 0x1c0) = id;
            }
        }
    } else if (mode == 1) {
        if (btn == cur) {
            sub_1408ffe20(st + 0x60, static_cast<double>(pos[0]), static_cast<double>(pos[1]), ms);
            F<std::int32_t>(st, 0x3b8) = -1;
        }
    } else if (btn == cur) {
        sub_1408ffbe0(st + 0x60, ms);
        if (F<std::uint8_t>(st, 0x1be) != 0) {
            F<double>(st, 0x180) = static_cast<double>(pos[0]);
            F<double>(st, 0x188) = static_cast<double>(pos[1]);
        }
    } else {
        if (cur < 0 && F<std::uint8_t>(st, 0x1be) != 0) {
            F<double>(st, 0x180) = static_cast<double>(pos[0]);
            F<double>(st, 0x188) = static_cast<double>(pos[1]);
        }
        goto tail;
    }
    flag[0] = 1;
    F<std::uint64_t>(flag, 0x18) = F<std::uint64_t>(st, 0x3a0);
tail:
    ::sub_1403c0380(st);
    ::sub_1403bb940(st);
}

// 0x1403c1ca0 (534 bytes): forwards "OnInput" (key "pos2d") with a copy of
// the first 8 Variants of the VariantList to the dialog root entity (+0x88)
// while the dialog accepts input.
void sub_1403c1ca0(char* self, char* vl) {
    char* st = F<char*>(self, 0x80);
    bool go;
    if (st != nullptr && F<std::uint8_t>(st, 0x1b9) != 0 && F<std::uint8_t>(st, 0x1ba) != 0)
        go = true;
    else
        go = F<std::uint64_t>(self, 0x88) != 0 && F<std::uint8_t>(self, 0xa0) == 0;
    if (!go) return;
    alignas(16) char vars[8 * 0x48];
    struct VarsGuard {
        char* base;
        int count;
        RawString* partial;
        ~VarsGuard() {
            if (partial != nullptr) sub_140acf650(partial);
            for (int i = count; i > 0; --i) sub_140622750(base + (i - 1) * 0x48);
        }
    } gv{vars, 0, nullptr};
    char* src = vl;
    for (int i = 0; i < 8; ++i, src += 0x48) {
        char* d = vars + i * 0x48;
        std::uint64_t v0 = F<std::uint64_t>(src, 0x10);
        std::uint64_t v1 = F<std::uint64_t>(src, 0x18);
        auto* ds = reinterpret_cast<RawString*>(d + 0x20);
        ds->buf[0] = 0;
        ds->p = ds->buf;
        ds->n = 0;
        F<std::int32_t>(d, 0x0) = F<std::int32_t>(src, 0x0);
        F<std::uint64_t>(d, 0x40) = 0;
        F<std::uint64_t>(d, 0x8) = F<std::uint64_t>(src, 0x8);
        F<std::uint64_t>(d, 0x10) = v0;
        F<std::uint64_t>(d, 0x18) = v1;
        gv.partial = ds;
        sub_140ad2440(ds, src + 0x20);
        gv.partial = nullptr;
        gv.count = i + 1;
        void* sig = F<void*>(d, 0x40);
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 0x8), d);
    }
    void* root = F<void*>(self, 0x88);
    RawString key;
    key.p = key.buf;
    __builtin_memcpy(key.buf, "pos2d", 6);
    key.n = 5;
    StrUnwindGuard gk{&key};
    RawString fname;
    fname.p = fname.buf;
    __builtin_memcpy(fname.buf, "OnInput", 8);
    fname.n = 7;
    StrUnwindGuard gf{&fname};
    sub_1405ec030(root, &fname, vars, &key);
    gf.s = nullptr;
    InlineStrFree(&fname);
    gk.s = nullptr;
    InlineStrFree(&key);
    gv.count = 0;
    for (char* p = vars + 8 * 0x48; p != vars;) {
        p -= 0x48;
        sub_140622750(p);
    }
}


namespace {

// libstdc++ basic_string::operator=(basic_string&&) as inlined in the
// original (allocators always equal): steal / swap heap storage or copy the
// local buffer, then clear the source.
inline void MoveAssignStr(RawString* d, RawString* s) {
    char* dp = d->p;
    if (dp == d->buf) {
        if (s->p != s->buf) {
            d->p = s->p;
            d->n = s->n;
            d->cap = s->cap;
            s->p = s->buf;
            s->p[0] = 0;
            s->n = 0;
            return;
        }
    } else if (s->p != s->buf) {
        std::uint64_t oldcap = d->cap;
        d->p = s->p;
        d->n = s->n;
        d->cap = s->cap;
        if (dp != nullptr) {
            s->p = dp;
            s->cap = oldcap;
        } else {
            s->p = s->buf;
        }
        s->p[0] = 0;
        s->n = 0;
        return;
    }
    std::uint64_t n = s->n;
    if (n != 0) {
        if (n == 1)
            d->p[0] = s->p[0];
        else
            __builtin_memcpy(d->p, s->p, n);
        n = s->n;
    }
    d->p[n] = 0;
    d->n = n;
    s->p[0] = 0;
    s->n = 0;
}

// Element of the button-layout vector (0x70 bytes): name std::string (+0x0),
// second std::string (+0x20), position (+0x40) and size (+0x50) as doubles.
inline void DestroyLayoutElems(char* b, char* e) {
    for (char* it = b; it != e; it += 0x70) {
        InlineStrFree(reinterpret_cast<RawString*>(it + 0x20));
        InlineStrFree(reinterpret_cast<RawString*>(it));
    }
}

// Sets the Variant `var` to a vec2 (type 3) converted from two doubles and
// fires its onChanged signal.
inline void SetVariantVec2(char* var, const double* v) {
    void* sig = F<void*>(var, 0x40);
    F<std::int32_t>(var, 0x0) = 3;
    F<float>(var, 0x10) = static_cast<float>(v[0]);
    F<float>(var, 0x14) = static_cast<float>(v[1]);
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 0x8), var);
}

}  // namespace

// 0x1403c0380 (3420 bytes): copies the current touch-tracker state
// (0x1408fe580(tracker +0x60), 0x1d8 bytes) into st+0x1c8 (inlined move
// assignment) and, when the owner entity (+0x3a0) exists, creates/updates
// one child entity per layout element with "pos2d" / "size2d".
void sub_1403c0380(char* st) {
    alignas(16) char tmp[0x1d8];
    sub_1408fe580(tmp, st + 0x60);
    F<std::uint64_t>(st, 0x1d0) = F<std::uint64_t>(tmp, 0x8);
    F<std::uint16_t>(st, 0x1c8) = F<std::uint16_t>(tmp, 0x0);
    for (std::uintptr_t o = 0x10; o < 0xb0; o += 8) F<std::uint64_t>(st, 0x1c8 + o) = F<std::uint64_t>(tmp, o);
    auto S = [](char* base, std::uintptr_t off) { return reinterpret_cast<RawString*>(base + off); };
    MoveAssignStr(S(st, 0x278), S(tmp, 0xb0));
    MoveAssignStr(S(st, 0x298), S(tmp, 0xd0));
    MoveAssignStr(S(st, 0x2b8), S(tmp, 0xf0));
    MoveAssignStr(S(st, 0x2d8), S(tmp, 0x110));
    F<std::uint64_t>(st, 0x2f8) = F<std::uint64_t>(tmp, 0x130);
    F<std::uint64_t>(st, 0x300) = F<std::uint64_t>(tmp, 0x138);
    F<std::uint64_t>(st, 0x308) = F<std::uint64_t>(tmp, 0x140);
    MoveAssignStr(S(st, 0x310), S(tmp, 0x148));
    F<std::uint32_t>(st, 0x330) = F<std::uint32_t>(tmp, 0x168);
    F<std::uint64_t>(st, 0x338) = F<std::uint64_t>(tmp, 0x170);
    F<std::uint64_t>(st, 0x340) = F<std::uint64_t>(tmp, 0x178);
    MoveAssignStr(S(st, 0x348), S(tmp, 0x180));
    MoveAssignStr(S(st, 0x368), S(tmp, 0x1a0));
    {
        char* ob = F<char*>(st, 0x388);
        char* oe = F<char*>(st, 0x390);
        char* oc = F<char*>(st, 0x398);
        F<std::uint64_t>(st, 0x388) = F<std::uint64_t>(tmp, 0x1c0);
        F<std::uint64_t>(st, 0x390) = F<std::uint64_t>(tmp, 0x1c8);
        F<std::uint64_t>(st, 0x398) = F<std::uint64_t>(tmp, 0x1d0);
        F<std::uint64_t>(tmp, 0x1c0) = 0;
        F<std::uint64_t>(tmp, 0x1c8) = 0;
        F<std::uint64_t>(tmp, 0x1d0) = 0;
        DestroyLayoutElems(ob, oe);
        if (ob != nullptr) sub_140af1ff0(ob, static_cast<std::uint64_t>(oc - ob));
    }
    // ~state() of the moved-from temporary
    {
        char* tb = F<char*>(tmp, 0x1c0);
        DestroyLayoutElems(tb, F<char*>(tmp, 0x1c8));
        tb = F<char*>(tmp, 0x1c0);
        if (tb != nullptr) sub_140af1ff0(tb, static_cast<std::uint64_t>(F<char*>(tmp, 0x1d0) - tb));
        for (std::uintptr_t o : {std::uintptr_t{0x1a0}, std::uintptr_t{0x180}, std::uintptr_t{0x148},
                                 std::uintptr_t{0x110}, std::uintptr_t{0xf0}, std::uintptr_t{0xd0},
                                 std::uintptr_t{0xb0}})
            InlineStrFree(S(tmp, o));
    }
    char* owner = F<char*>(st, 0x3a0);
    if (owner == nullptr) return;
    char* it = F<char*>(st, 0x388);
    char* end = F<char*>(st, 0x390);
    if (it == end) return;
    for (;;) {
        char* child = static_cast<char*>(sub_1405e9310(owner, it));
        if (child == nullptr) {
            child = static_cast<char*>(sub_140af2030(0xf8));
            RawString name;
            name.p = name.buf;
            struct ChildGuard {
                char* child;
                RawString* name;
                bool del;
                ~ChildGuard() {
                    if (name != nullptr) sub_140acf650(name);
                    if (del) sub_140af1ff0(child, 0xf8);
                }
            } g{child, nullptr, true};
            sub_1400883a0(&name, F<const char*>(it, 0x0), F<std::uint64_t>(it, 0x8));
            g.name = &name;
            sub_1405ea620(child, &name);  // Entity::Entity(name)
            g.del = false;
            F<char*>(child, 0xd0) = owner;
            char* node = static_cast<char*>(sub_140af2030(0x18));
            F<char*>(node, 0x10) = child;
            sub_140ae6730(node, owner + 0x48);  // std::list hook into the children
            F<std::uint64_t>(owner, 0x58) += 1;
            g.name = nullptr;
            InlineStrFree(&name);
        }
        char* vars = child + 0x78;
        {
            RawString key;
            key.p = key.buf;
            __builtin_memcpy(key.buf, "pos2d", 6);
            key.n = 5;
            StrUnwindGuard gk{&key};
            char* var = static_cast<char*>(sub_1405cfad0(vars, &key));
            SetVariantVec2(var, reinterpret_cast<const double*>(it + 0x40));
            gk.s = nullptr;
            InlineStrFree(&key);
        }
        {
            RawString key;
            key.p = key.buf;
            __builtin_memcpy(key.buf, "size2d", 7);
            key.n = 6;
            StrUnwindGuard gk{&key};
            char* var = static_cast<char*>(sub_1405cfad0(vars, &key));
            SetVariantVec2(var, reinterpret_cast<const double*>(it + 0x50));
            gk.s = nullptr;
            InlineStrFree(&key);
        }
        it += 0x70;
        if (end == it) return;
        owner = F<char*>(st, 0x3a0);
    }
}

// 0x1403c10e0 (1314 bytes): (re)creates the "CustomStorePopupOwner" entity
// (+0x3a0), resets the tracker, and connects 0x1403c1910 (pointer handler)
// to the app's input signal (App+0x10), storing the connection at +0x3a8.
void sub_1403c10e0(char* st) {
    F<std::int32_t>(st, 0x3b8) = -1;
    if (F<std::uint64_t>(st, 0x3a0) != 0) {
        for (std::uint64_t off = 0; off != 0x1e0; off += 0x28) {
            char* app = sub_140008d50();
            char* f = F<char*>(app, 0x9b8) + off;
            if (F<std::uint64_t>(f, 0x18) == F<std::uint64_t>(st, 0x3a0)) {
                F<std::uint64_t>(f, 0x18) = 0;
                f[0] = 1;
            }
        }
        void* e = F<void*>(st, 0x3a0);
        F<void*>(st, 0x3a0) = nullptr;
        if (e != nullptr) {
            sub_1405f0550(e);
            sub_140af1ff0(e, 0xf8);
        }
    }
    {
        char* ent = static_cast<char*>(sub_140af2030(0xf8));
        struct EntGuard {
            char* e;
            ~EntGuard() {
                if (e != nullptr) sub_140af1ff0(e, 0xf8);
            }
        } ge{ent};
        RawString name;
        name.p = name.buf;
        std::uint64_t cap = 0x15;
        name.p = sub_140ad2550(&name, &cap, 0);
        name.cap = cap;
        __builtin_memcpy(name.p, GB_GP(const char, 0x140c3bdc0), 16);  // "CustomStorePopupOwner"
        __builtin_memcpy(name.p + 0xd, "pupOwner", 8);
        name.p[cap] = 0;
        name.n = cap;
        {
            StrUnwindGuard gn{&name};
            sub_1405ea620(ent, &name);
            gn.s = nullptr;
        }
        ge.e = nullptr;
        void* old = F<void*>(st, 0x3a0);
        F<void*>(st, 0x3a0) = ent;
        if (old != nullptr) {
            sub_1405f0550(old);
            sub_140af1ff0(old, 0xf8);
        }
        InlineStrFree(&name);
    }
    double sy = static_cast<double>(static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)));
    double sx = static_cast<double>(static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)));
    sub_1408f8fd0(st + 0x60, sx, sy);
    if (F<std::uint64_t>(st, 0x50) != 0 && !F<bool (*)(void*)>(st, 0x58)(st + 0x40)) {
        std::uint64_t m1 = GB_G(std::uint64_t, 0x140c3bdd8);  // -1.0
        F<std::int32_t>(st, 0x1c0) = -1;
        F<std::uint16_t>(st, 0x1be) = 0;
        F<std::uint64_t>(st, 0x180) = m1;
        F<std::uint64_t>(st, 0x188) = m1;
    } else {
        F<std::uint8_t>(st, 0x1be) = 1;
    }
    sub_140006e40(st + 0x3a8);
    char* app = sub_140008d50();

    alignas(16) std::uint64_t slot[8];
    slot[0] = slot[1] = slot[2] = slot[3] = 0;
    struct SlotGuard {
        std::uint64_t* s;
        int phase;
        ~SlotGuard() {
            if (phase == 2) {
                sub_1400040b0(s);
            } else if (phase == 1) {
                std::uint64_t vt = s[3];
                if (vt != 0 && (vt & 1) == 0) {
                    FnManager m = *reinterpret_cast<FnManager*>(vt & ~1ull);
                    if (m != nullptr) m(s + 4, s + 4, 2);
                }
                sub_140078310(s);
            }
        }
    } g_slot{slot, 1};
    {
        alignas(16) std::uint64_t f[4];
        f[1] = reinterpret_cast<std::uint64_t>(&::sub_1403c1910);
        f[3] = reinterpret_cast<std::uint64_t>(st);
        f[2] = 0;
        f[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c3bc60)) | 1;
        struct FnGuard {
            std::uint64_t* f;
            ~FnGuard() {
                std::uint64_t vt = f[0];
                if (vt != 0 && (vt & 1) == 0) {
                    FnManager m = *reinterpret_cast<FnManager*>(vt & ~1ull);
                    if (m != nullptr) m(f + 1, f + 1, 2);
                }
            }
        } g_fn{f};
        sub_1400ab140(f, slot + 3);
    }
    g_slot.phase = 2;
    char* impl = F<char*>(app, 0x10);
    std::int32_t group = -1;
    alignas(16) std::uint8_t lock[0xc0];
    F<void*>(lock, 0xa8) = lock;
    F<std::uint64_t>(lock, 0xa0) = 10;
    F<std::uint64_t>(lock, 0xb0) = 0;
    F<void*>(lock, 0xb8) = F<void*>(impl, 0x18);
    alignas(16) std::uint64_t conn[2];
    {
        struct LockGuard {
            std::uint8_t* l;
            int phase;
            ~LockGuard() {
                if (phase == 1)
                    sub_140088b80(l);
                else if (phase == 2 && F<void*>(l, 0xa8) != nullptr)
                    sub_140b6df20(l);
            }
        } g_lock{lock, 0};
        EnterCriticalSection(F<void*>(lock, 0xb8));
        g_lock.phase = 1;
        sub_1400a9470(conn, impl, lock, &group, slot);
        g_lock.phase = 2;
        LeaveCriticalSection(F<void*>(lock, 0xb8));
        char* buf = F<char*>(lock, 0xa8);
        if (buf != nullptr) {
            std::uint64_t size = F<std::uint64_t>(lock, 0xb0);
            if (size != 0) {
                char* lo = buf - 0x10;
                char* p = buf + ((size - 1) << 4);
                while (lo < p) {
                    char* cnt = F<char*>(p, 0x8);
                    if (cnt != nullptr &&
                        __atomic_sub_fetch(&F<std::int32_t>(cnt, 0x8), 1, __ATOMIC_SEQ_CST) == 0) {
                        GB_VCALL(void(void*), cnt, 0x10)(cnt);
                        WeakRelease(cnt, GB_G(void*, 0x140d05610));
                    }
                    p -= 0x10;
                }
                buf = F<char*>(lock, 0xa8);
            }
            g_lock.phase = 0;
            std::uint64_t cap = F<std::uint64_t>(lock, 0xa0);
            if (cap > 10) sub_140af1ff0(buf, cap << 4);
        }
        g_lock.phase = 0;
    }
    sub_140006e40(st + 0x3a8);
    char* oldc = F<char*>(st, 0x3b0);
    F<std::uint64_t>(st, 0x3a8) = conn[0];
    F<std::uint64_t>(st, 0x3b0) = conn[1];
    if (oldc != nullptr) WeakRelease(oldc, GB_GP(char, 0x1400014a0));
    g_slot.phase = 0;
    sub_1400040b0(slot);
    ::sub_1403c0380(st);
}


namespace {

// Proton VariantList on the stack: 8 Variants of 0x48 bytes (type +0x0,
// m_pVoid +0x8, m_var +0x10, std::string +0x20, onChanged signal +0x40),
// destroyed in reverse order with the original Variant destructor.
struct StackVariantList {
    alignas(16) char v[8 * 0x48];
    bool live = false;
    void InitEmpty() {
        for (int i = 0; i < 8; ++i) {
            char* d = v + i * 0x48;
            auto* s = reinterpret_cast<RawString*>(d + 0x20);
            s->p = s->buf;
            s->buf[0] = 0;
            s->n = 0;
            F<std::int32_t>(d, 0x0) = 0;
            F<std::uint64_t>(d, 0x40) = 0;
        }
        live = true;
    }
    ~StackVariantList() {
        if (!live) return;
        for (char* p = v + 8 * 0x48; p != v;) {
            p -= 0x48;
            sub_140622750(p);
        }
    }
};

inline void InitLocalStr8(RawString* s, const char* lit8) {
    s->p = s->buf;
    __builtin_memcpy(s->buf, lit8, 8);
    s->buf[8] = 0;
    s->n = 8;
}

}  // namespace

// 0x1403c1ec0 (1247 bytes): sends "OnRender" (key "pos2d", VariantList with
// a zero vec2) to every button entity (+0xb0 vector, 16-byte elements) and
// to the dialog root (+0x88), then hands the state snapshot (+0x1c8) of the
// dialog state (+0x80) to its render callback (std::function at +0x20).
void sub_1403c1ec0(char* self) {
    // Variant(CL_Vec2f(0, 0)); m_pVoid and the upper half of m_var are
    // uninitialised stack bytes in the original, zero here.
    alignas(16) char tmp[0x48];
    auto* ts = reinterpret_cast<RawString*>(tmp + 0x20);
    ts->buf[0] = 0;
    ts->p = ts->buf;
    F<std::int32_t>(tmp, 0x0) = 3;
    F<std::uint64_t>(tmp, 0x8) = 0;
    F<std::uint64_t>(tmp, 0x10) = 0;
    F<std::uint64_t>(tmp, 0x18) = 0;
    ts->n = 0;
    F<std::uint64_t>(tmp, 0x40) = 0;
    struct TmpGuard {
        char* t;
        ~TmpGuard() {
            if (t != nullptr) sub_140622750(t);
        }
    } gt{tmp};
    StackVariantList vl;
    vl.InitEmpty();
    {
        char* d = vl.v;
        F<std::int32_t>(d, 0x0) = 3;
        F<std::uint64_t>(d, 0x8) = F<std::uint64_t>(tmp, 0x8);
        F<std::uint64_t>(d, 0x10) = F<std::uint64_t>(tmp, 0x10);
        F<std::uint64_t>(d, 0x18) = F<std::uint64_t>(tmp, 0x18);
        sub_140ad2440(d + 0x20, ts);
        void* sig = F<void*>(d, 0x40);
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 0x8), d);
    }
    gt.t = nullptr;
    sub_140622750(tmp);
    char* it = F<char*>(self, 0xb0);
    char* end = F<char*>(self, 0xb8);
    for (; it != end; it += 0x10) {
        void* ent = *reinterpret_cast<void**>(it);
        RawString key;
        key.p = key.buf;
        __builtin_memcpy(key.buf, "pos2d", 6);
        key.n = 5;
        StrUnwindGuard gk{&key};
        RawString fn;
        InitLocalStr8(&fn, "OnRender");
        StrUnwindGuard gf{&fn};
        sub_1405ec2b0(ent, &fn, vl.v, &key);
        gf.s = nullptr;
        InlineStrFree(&fn);
        gk.s = nullptr;
        InlineStrFree(&key);
    }
    void* root = F<void*>(self, 0x88);
    if (root != nullptr) {
        RawString key;
        key.p = key.buf;
        __builtin_memcpy(key.buf, "pos2d", 6);
        key.n = 5;
        StrUnwindGuard gk{&key};
        RawString fn;
        InitLocalStr8(&fn, "OnRender");
        StrUnwindGuard gf{&fn};
        sub_1405ec2b0(root, &fn, vl.v, &key);
        gf.s = nullptr;
        InlineStrFree(&fn);
        gk.s = nullptr;
        InlineStrFree(&key);
    }
    char* st = F<char*>(self, 0x80);
    if (st != nullptr && F<std::uint8_t>(st, 0x1b9) != 0 && F<std::uint64_t>(st, 0x30) != 0) {
        ::sub_1403c0380(st);
        if (F<std::uint64_t>(st, 0x30) == 0) sub_140b99cb0();
        F<void (*)(void*, void*)>(st, 0x38)(st + 0x20, st + 0x1c8);
    }
}

// 0x1403c23a0 (857 bytes): releases the button press slots owned by the
// popup owner entity (+0x3a0) in App+0x9b8 (12 slots, stride 40) and
// destroys that entity.  (App accessor inlined in the original.)
void sub_1403c23a0(char* st) {
    if (F<std::uint64_t>(st, 0x3a0) == 0) return;
    char* app = sub_140008d50();
    char* slots = F<char*>(app, 0x9b8);
    for (std::uint64_t i = 0; i < 12; ++i) {
        char* f = slots + i * 40;
        if (F<std::uint64_t>(st, 0x3a0) == F<std::uint64_t>(f, 0x18)) {
            F<std::uint64_t>(f, 0x18) = 0;
            f[0] = 1;
        }
    }
    void* e = F<void*>(st, 0x3a0);
    F<void*>(st, 0x3a0) = nullptr;
    if (e != nullptr) {
        sub_1405f0550(e);
        sub_140af1ff0(e, 0xf8);
    }
}

// 0x1403c2700 (1695 bytes): per-frame update of the store popup: refreshes
// the dialog state (+0x80), sends "OnUpdate" to the button entities (+0xb0,
// erasing the ones whose expiry tick has passed) and to the root (+0x88),
// and destroys the root when its close timer (+0xa4) has elapsed.
void sub_1403c2700(char* self) {
    char* st = F<char*>(self, 0x80);
    if (st != nullptr && F<std::uint8_t>(st, 0x1b9) != 0) {
        if (F<std::uint64_t>(st, 0x50) == 0 || F<bool (*)(void*)>(st, 0x58)(st + 0x40)) {
            double sy = static_cast<double>(static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)));
            double sx = static_cast<double>(static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)));
            sub_1408f8fd0(st + 0x60, sx, sy);
            F<std::uint8_t>(st, 0x1be) = 1;
        } else {
            double sx = static_cast<double>(static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)));
            F<std::int32_t>(st, 0x3b8) = -1;
            double sy = static_cast<double>(static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)));
            sub_1408f8fd0(st + 0x60, sx, sy);
            std::uint64_t m1 = GB_G(std::uint64_t, 0x140c3bdd8);  // -1.0
            F<std::uint16_t>(st, 0x1be) = 0;
            F<std::int32_t>(st, 0x1c0) = -1;
            F<std::uint64_t>(st, 0x180) = m1;
            F<std::uint64_t>(st, 0x188) = m1;
        }
        std::int64_t now = sub_140acb700();
        sub_1408ffbe0(st + 0x60, static_cast<std::uint64_t>(now / 1000000));
        ::sub_1403c0380(st);
        if (F<std::uint8_t>(st, 0x1b9) == 0) {
            sub_140006e40(st + 0x3a8);
            ::sub_1403c23a0(st);
            F<std::int32_t>(st, 0x3b8) = -1;
        }
        ::sub_1403bb940(st);
    }
    StackVariantList vl;
    vl.InitEmpty();
    char* it = F<char*>(self, 0xb0);
    while (it != F<char*>(self, 0xb8)) {
        {
            RawString key;
            InitLocalStr8(&key, "OnUpdate");
            StrUnwindGuard gk{&key};
            sub_1405e9390(*reinterpret_cast<void**>(it), &key, vl.v);
            gk.s = nullptr;
            InlineStrFree(&key);
        }
        std::uint32_t t = F<std::uint32_t>(it, 0x8);
        char* app = sub_140008d50();
        std::uint32_t cur = F<std::uint32_t>(it, 0xc) != 0 ? F<std::uint32_t>(app, 0x1d4) : F<std::uint32_t>(app, 0x1cc);
        if (cur < t) {
            it += 0x10;
            continue;
        }
        // vector<{unique_ptr<Entity>, u32, u32}>::erase(it)
        char* vend = F<char*>(self, 0xb8);
        for (char* p = it + 0x10; p != vend; p += 0x10) {
            void* mv = *reinterpret_cast<void**>(p);
            void* old = *reinterpret_cast<void**>(p - 0x10);
            *reinterpret_cast<void**>(p) = nullptr;
            *reinterpret_cast<void**>(p - 0x10) = mv;
            if (old != nullptr) {
                sub_1405f0550(old);
                sub_140af1ff0(old, 0xf8);
            }
            F<std::uint64_t>(p, -0x8) = F<std::uint64_t>(p, 0x8);
        }
        char* last = F<char*>(self, 0xb8) - 0x10;
        void* e = *reinterpret_cast<void**>(last);
        F<char*>(self, 0xb8) = last;
        if (e != nullptr) {
            sub_1405f0550(e);
            sub_140af1ff0(e, 0xf8);
        }
    }
    void* root = F<void*>(self, 0x88);
    if (root == nullptr) return;
    {
        RawString key;
        InitLocalStr8(&key, "OnUpdate");
        StrUnwindGuard gk{&key};
        sub_1405e9390(root, &key, vl.v);
        gk.s = nullptr;
        InlineStrFree(&key);
    }
    if (F<std::uint8_t>(self, 0xa0) == 0) return;
    std::uint32_t t = F<std::uint32_t>(self, 0xa4);
    char* app = sub_140008d50();
    std::uint32_t cur = F<std::uint32_t>(self, 0xa8) != 0 ? F<std::uint32_t>(app, 0x1d4) : F<std::uint32_t>(app, 0x1cc);
    if (cur < t) return;
    sub_140006e40(self + 0xe8);
    void* e = F<void*>(self, 0x88);
    F<void*>(self, 0x88) = nullptr;
    if (e != nullptr) {
        sub_1405f0550(e);
        sub_140af1ff0(e, 0xf8);
    }
    F<std::uint8_t>(self, 0xa0) = 0;
    F<std::uint64_t>(self, 0xa4) = 0x100000000ull;
    F<std::uint64_t>(self, 0x90) = 0;
    F<std::uint64_t>(self, 0x98) = 0;
    F<char*>(self, 0xc8)[0] = 0;
    F<std::uint64_t>(self, 0xd0) = 0;
}


namespace {

inline void CheckAppend(std::uint64_t cur, std::uint64_t add) {
    if (0x7ffffffffffffffeull - cur < add) sub_140b99a30(GB_GP(const char, 0x140c3b82c));  // "basic_string::append"
}

// Move-constructs *d from the string returned by reference (inlined
// basic_string(basic_string&&): local buffer copied with (len+1) & 0x3f
// bytes).
inline void MoveFromRef(RawString* d, RawString* r) {
    d->p = d->buf;
    if (r->p == r->buf) {
        std::uint32_t k = static_cast<std::uint32_t>(r->n + 1) & 0x3f;
        for (std::uint32_t i = 0; i < k; ++i) d->buf[i] = r->buf[i];
    } else {
        d->p = r->p;
        d->cap = r->cap;
    }
    std::uint64_t n = r->n;
    r->p = r->buf;
    r->buf[0] = 0;
    r->n = 0;
    d->n = n;
}

// operator+(std::string&&, std::string&&) (libstdc++): insert lhs at the
// front of rhs when only rhs has the capacity, else append rhs to lhs.
inline void ConcatMove(RawString* out, RawString* lhs, RawString* rhs) {
    std::uint64_t size = lhs->n + rhs->n;
    std::uint64_t lcap = lhs->p == lhs->buf ? 15 : lhs->cap;
    RawString* r;
    if (size > lcap && rhs->p != rhs->buf && rhs->cap >= size) {
        r = sub_140acf670(rhs, 0, 0, lhs->p, lhs->n);
    } else {
        CheckAppend(lhs->n, rhs->n);
        r = sub_140ad2390(lhs, rhs->p, rhs->n);
    }
    MoveFromRef(out, r);
}

// Owned local std::string: disposed with the original _M_dispose when
// unwinding, freed inline (Release) on the normal path.
struct OwnedStr {
    RawString s;
    bool armed = true;
    OwnedStr() {
        s.p = s.buf;
        s.buf[0] = 0;
        s.n = 0;
    }
    ~OwnedStr() {
        if (armed) sub_140acf650(&s);
    }
    void Release() {
        armed = false;
        InlineStrFree(&s);
    }
};

}  // namespace

// 0x1403bece0 (488 bytes): appends "<a>|<b>" to the live log vector
// (0x140deec38) and prints "LIVE rx %s: %s", then flushes stdout.
int sub_1403bece0(RawString* a, RawString* b) {
    std::uint64_t an = a->n;
    const char* ap = a->p;
    OwnedStr s;
    sub_140ad2260(&s.s, an + 1);
    CheckAppend(s.s.n, an);
    sub_140ad2390(&s.s, ap, an);
    if (s.s.n == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140c3b82c));
    sub_140ad2390(&s.s, GB_GP(const char, 0x140c3b841), 1);  // "|"
    CheckAppend(s.s.n, b->n);
    RawString* r = sub_140ad2390(&s.s, b->p, b->n);
    {
        OwnedStr t;
        MoveFromRef(&t.s, r);
        sub_14015d8b0(GB_GP(void, 0x140deec38), &t.s);
        t.Release();
    }
    s.Release();
    sub_140305160(GB_GP(const char, 0x140c3b843), a->p, b->p);  // "LIVE rx %s: %s"
    return fflush(__acrt_iob_func(1));
}

// 0x1403beed0 (2500 bytes): logs a live "effect" record
// (rec[0] "|item" rec[1] "|count" rec[2] "|net" rec[3]) through 0x1403bece0.
// The std::to_string calls run right to left as in the original.
void sub_1403beed0(std::uint32_t* rec) {
    OwnedStr s_net;
    sub_140001520(&s_net.s, static_cast<std::int32_t>(rec[3]));
    OwnedStr s_count;
    sub_140001770(&s_count.s, rec[2]);
    OwnedStr s_item;
    sub_140001770(&s_item.s, rec[1]);
    OwnedStr s0;
    sub_140001520(&s0.s, static_cast<std::int32_t>(rec[0]));
    OwnedStr t1;
    CheckAppend(s0.s.n, 5);
    MoveFromRef(&t1.s, sub_140ad2390(&s0.s, GB_GP(const char, 0x140c3b852), 5));  // "|item"
    OwnedStr t2;
    ConcatMove(&t2.s, &t1.s, &s_item.s);
    OwnedStr t3;
    CheckAppend(t2.s.n, 6);
    MoveFromRef(&t3.s, sub_140ad2390(&t2.s, GB_GP(const char, 0x140c3b858), 6));  // "|count"
    OwnedStr t4;
    ConcatMove(&t4.s, &t3.s, &s_count.s);
    OwnedStr t5;
    CheckAppend(t4.s.n, 4);
    MoveFromRef(&t5.s, sub_140ad2390(&t4.s, GB_GP(const char, 0x140c3b85f), 4));  // "|net"
    OwnedStr t6;
    ConcatMove(&t6.s, &t5.s, &s_net.s);
    OwnedStr tag;
    __builtin_memcpy(tag.s.buf, "effect", 7);
    tag.s.n = 6;
    ::sub_1403bece0(&tag.s, &t6.s);
    tag.Release();
    t6.Release();
    t5.Release();
    t4.Release();
    t3.Release();
    t2.Release();
    t1.Release();
    s0.Release();
    s_item.Release();
    s_count.Release();
    s_net.Release();
}


namespace {

// World tiles: vector at App+0xec98 (stride 0xf8: fg +0x14, bg +0x16,
// flags +0x1a, +0x1c, +0xc0, +0xf2), map width App+0xec68.
inline std::uint64_t TileCount(char* a) {
    return static_cast<std::uint64_t>((F<char*>(a, 0xeca0) - F<char*>(a, 0xec98)) >> 3) * 0xef7bdef7bdef7bdfull;
}
inline char* TileAt(char* a, std::uint32_t idx) {
    return F<char*>(a, 0xec98) + static_cast<std::uint64_t>(idx) * 0xf8;
}
inline char* TileAtChecked(char* a, std::uint32_t idx) {
    std::uint64_t n = TileCount(a);
    if (idx >= n) sub_140b99ad0(GB_GP(const char, 0x140c3a680), static_cast<std::uint64_t>(idx), n);
    return TileAt(a, idx);
}
inline std::uint16_t Fg(const char* t) { return F<std::uint16_t>(t, 0x14); }
inline std::uint16_t Bg(const char* t) { return F<std::uint16_t>(t, 0x16); }
inline std::uint32_t MapW(char* a) { return F<std::uint32_t>(a, 0xec68); }

// Tile centre to screen coordinates (camera App+0x3cc0/+0x3cc4, zoom +0x3ca0).
inline void TileToScreen(char* a, std::uint32_t tx, std::uint32_t ty, float* xs, float* ys) {
    float zoom = F<float>(a, 0x3ca0);
    *ys = ((static_cast<float>(ty) * 32.0f + 16.0f) - F<float>(a, 0x3cc4)) * zoom;
    *xs = ((static_cast<float>(tx) * 32.0f + 16.0f) - F<float>(a, 0x3cc0)) * zoom;
}

inline std::int64_t Trunc64(float f) { return _mm_cvttss_si64(_mm_set_ss(f)); }

}  // namespace

// 0x1403bc000 (11478 bytes): offline verification state machine for world
// interaction (lock breaking, placement admission, live placement and its
// regressions, permissions, Cave placement).  Selected by the
// GT_VERIFY_LOCK_BREAK / GT_VERIFY_PLACEMENT_ADMISSION environment variables
// (otherwise the live placement script runs).  Phase counters live in the
// App (+0xd1b8 main phase, +0xd1bc phase tick, +0xd1c0/+0xd1c4 target tile,
// +0xd1cc regression step, +0xd1d8 permission step).  Returns 0 while
// running, 1 on PASS / done, -1 on failure (after printing the reason).
std::int32_t sub_1403bc000(char* a) {
    const char* const kLockFail = GB_GP(const char, 0x140c3a750);   // "Native lock breaking failed: %s"
    const char* const kAdmFail = GB_GP(const char, 0x140c3a9f0);    // "Native placement admission failed: %s"
    const char* const kVerFail = GB_GP(const char, 0x140c3ad98);    // "Native placement verification failed: %s"
    auto fail = [](const char* fmt, std::uint64_t msg_va_off) -> std::int32_t {
        sub_140305160(fmt, gb_image_base + msg_va_off);
        return -1;
    };
#define GBMSG(VA) (static_cast<std::uint64_t>(VA) - GB_IMAGE_BASE)
    const float kNeg100 = GB_G(float, 0x140c3bd7c);  // -100.0f

    if (getenv(GB_GP(const char, 0x140c3a664)) != nullptr) {  // "GT_VERIFY_LOCK_BREAK"
        std::uint32_t tick = F<std::uint32_t>(a, 0x1cc);
        char* ch = static_cast<char*>(sub_1400786b0(a + 0xed70, F<std::uint32_t>(a, 0xedb8)));
        std::uint32_t phase = F<std::uint32_t>(a, 0xd1b8);
        static constexpr std::int32_t kItems[5] = {0xc, 0x14, 0x66, 4, 0xf2};
        static constexpr std::int32_t kOffs[5][2] = {{1, 0}, {0, -1}, {1, -1}, {0, -2}, {0, 0}};
        std::uint32_t k;
        std::uint32_t x;
        std::uint32_t y;
        std::uint32_t fg;
        if (phase == 0) {
            if (tick - F<std::uint32_t>(a, 0xd2f0) <= 0x5db) return 0;
            if (F<std::uint8_t>(ch, 0x2c9) == 0) return 0;
            float fx = F<float>(ch, 0x28) * 0.03125f;
            float fy = 0.03125f * F<float>(ch, 0x2c);
            std::uint32_t w = MapW(a);
            std::int64_t ix = Trunc64(fx);
            std::int64_t iy = Trunc64(fy);
            std::uint32_t x1 = static_cast<std::uint32_t>(ix) + 1;
            F<std::uint32_t>(a, 0xd1c4) = static_cast<std::uint32_t>(iy);
            std::uint32_t row = static_cast<std::uint32_t>(iy) * w;
            F<std::uint32_t>(a, 0xd1c0) = x1;
            std::uint16_t any = Fg(TileAtChecked(a, row + static_cast<std::uint32_t>(ix) + 2));
            std::uint32_t row1 = row - w;
            any |= Fg(TileAtChecked(a, x1 + row1));
            any |= Fg(TileAtChecked(a, row1 + static_cast<std::uint32_t>(ix) + 2));
            std::uint32_t row2 = row1 - w;
            any |= Fg(TileAtChecked(a, row2 + x1));
            any |= Fg(TileAtChecked(a, x1 + row));
            if (any == 0) {
                if (F<std::int32_t>(a, 0xed18) < 0 &&
                    sub_140a3ae40(reinterpret_cast<RawString*>(ch + 0x38), GB_GP(const char, 0x140c3a6ca), 0, 2) != 0) {
                    sub_140305160(GB_GP(const char, 0x140c3a6d0));  // cold restart PASS
                    return 1;
                }
                return fail(kLockFail, GBMSG(0x140c3a731));  // "cold unlock registration/name"
            }
            if (F<std::int32_t>(a, 0xebe8) != 0x12) {
                float v[2];
                sub_1402ce100(v, a + 0xc038);
                sub_140061ac0(a, v[0], v[1]);
                sub_1400ed0b0(a, v[0], v[1]);
                return 0;
            }
            F<std::uint32_t>(a, 0xd1b8) = 1;
            x = static_cast<std::uint32_t>(ix) + 2;
            y = static_cast<std::uint32_t>(iy);
            fg = Fg(TileAtChecked(a, static_cast<std::uint32_t>(iy) * w + x));
            k = 0;
        } else {
            std::uint32_t p = phase - 1;
            if (p > 9) {
                if (F<std::int32_t>(a, 0xed18) < 0 &&
                    sub_140a3ae40(reinterpret_cast<RawString*>(ch + 0x38), GB_GP(const char, 0x140c3a6ca), 0, 2) != 0) {
                    std::int32_t c = sub_140744440(a + 0xeba8, 0xf2);
                    if (c == 1) {
                        sub_140305160(GB_GP(const char, 0x140c3a7c8));  // held Fist clicks PASS
                        return c;
                    }
                    return fail(kLockFail, GBMSG(0x140c3a790));  // "World Lock was not returned ..."
                }
                return fail(kLockFail, GBMSG(0x140c3a770));  // "live unlock registration/name"
            }
            k = p >> 1;
            y = static_cast<std::uint32_t>(kOffs[k][1]) + F<std::uint32_t>(a, 0xd1c4);
            x = static_cast<std::uint32_t>(kOffs[k][0]) + F<std::uint32_t>(a, 0xd1c0);
            char* t = TileAtChecked(a, y * MapW(a) + x);
            fg = Fg(t);
            if (p & 1) {
                if (fg != 0) {
                    if (F<std::uint8_t>(t, 0xc0) != 0) GB_G(std::uint8_t, 0x140deec9c) = 1;
                    if (tick - F<std::uint32_t>(a, 0xd1bc) > 0x4650)
                        return fail(kLockFail, GBMSG(0x140c3a888));  // "held Fist did not destroy target"
                    return 0;
                }
                std::uint32_t item = static_cast<std::uint32_t>(kItems[k]);
                if (item == 0xf2 && GB_G(std::uint8_t, 0x140deec9c) == 0)
                    return fail(kLockFail, GBMSG(0x140c3a8b0));  // "World Lock damage packets ..."
                sub_1400ed0b0(a, kNeg100, kNeg100);
                if (F<std::uint8_t>(t, 0x1c) != 0) return fail(kLockFail, GBMSG(0x140c3a8e5));  // "destroyed extra retained"
                sub_140305160(GB_GP(const char, 0x140c3a900), item, x, y);  // "... confirmed: item%u tile%u/%u"
                F<std::uint32_t>(a, 0xd1b8) += 1;
                return 0;
            }
        }
        GB_G(std::uint8_t, 0x140deec9c) = 0;
        if (static_cast<std::uint32_t>(kItems[k]) != fg)
            return fail(kLockFail, GBMSG(0x140c3a867));  // "placed break target missing"
        float xs, ys;
        TileToScreen(a, x, y, &xs, &ys);
        sub_140061ac0(a, xs, ys);
        F<std::uint32_t>(a, 0xd1b8) += 1;
        F<std::uint32_t>(a, 0xd1bc) = tick;
        return 0;
    }

    std::uint32_t phase = F<std::uint32_t>(a, 0xd1b8);
    if (getenv(GB_GP(const char, 0x140c3a931)) != nullptr) {  // "GT_VERIFY_PLACEMENT_ADMISSION"
        std::uint32_t tick = F<std::uint32_t>(a, 0x1cc);
        char* ch = static_cast<char*>(sub_1400786b0(a + 0xed70, F<std::uint32_t>(a, 0xedb8)));
        static constexpr std::int32_t kItems[5] = {0xf2, 0xc, 0x14, 0x66, 4};
        static constexpr std::int32_t kOffs[5][2] = {{0, 0}, {1, 0}, {0, -1}, {1, -1}, {0, -2}};
        if (phase == 0) {
            if (tick - F<std::uint32_t>(a, 0xd2f0) <= 0x4af) return 0;
            if (F<std::uint8_t>(ch, 0x2c9) == 0) return 0;
            float fx = F<float>(ch, 0x28) * 0.03125f;
            float fy = 0.03125f * F<float>(ch, 0x2c);
            std::uint32_t w = MapW(a);
            std::int64_t ix = Trunc64(fx);
            std::int64_t iy = Trunc64(fy);
            std::uint32_t x1 = static_cast<std::uint32_t>(ix) + 1;
            F<std::uint32_t>(a, 0xd1c4) = static_cast<std::uint32_t>(iy);
            std::uint32_t row = static_cast<std::uint32_t>(iy) * w;
            F<std::uint32_t>(a, 0xd1c0) = x1;
            bool ok = Fg(TileAtChecked(a, x1 + row)) == 0xf2;
            bool b = Fg(TileAtChecked(a, row + static_cast<std::uint32_t>(ix) + 2)) == 0xc;
            row -= w;
            ok &= b;
            ok &= Fg(TileAtChecked(a, x1 + row)) == 0x14;
            bool c66 = Fg(TileAtChecked(a, row + static_cast<std::uint32_t>(ix) + 2)) == 0x66;
            row -= w;
            if (Fg(TileAtChecked(a, row + x1)) == 4 && (c66 & ok)) {
                if (sub_140a3ae40(reinterpret_cast<RawString*>(ch + 0x38), GB_GP(const char, 0x140c3a6ca), 0, 2) == 0 &&
                    F<std::int32_t>(a, 0xed18) >= 0) {
                    sub_140305160(GB_GP(const char, 0x140c3a950));  // map reload PASS
                    return 1;
                }
                return fail(kAdmFail, GBMSG(0x140c3a9c8));  // "persisted owner color/lock registration"
            }
            F<std::uint32_t>(a, 0xd1b8) = 1;
            sub_1402ce470(a + 0xc038);
            F<std::uint32_t>(a, 0xd1b8) += 1;
            F<std::uint32_t>(a, 0xd1bc) = tick;
            return 0;
        }
        std::uint32_t p = phase - 1;
        if (p > 0x18) {
            std::uint32_t c[6];
            __builtin_memcpy(c, a + 0xb438, 24);
            if (c[0] != 0 && c[1] != 0 && c[2] != 0 && c[3] != 0 && c[4] != 0 && c[5] != 0) {
                sub_140305160(GB_GP(const char, 0x140c3aa18), c[0], c[1], c[2], c[3], c[4], c[5]);
                if (sub_140a3ae40(reinterpret_cast<RawString*>(ch + 0x38), GB_GP(const char, 0x140c3a6ca), 0, 2) == 0 &&
                    F<std::int32_t>(a, 0xed18) >= 0) {
                    sub_140305160(GB_GP(const char, 0x140c3aac0));  // real inventory PASS
                    return 1;
                }
                return fail(kAdmFail, GBMSG(0x140c3ab70));  // "live green owner/lock registration"
            }
            return fail(kAdmFail, GBMSG(0x140c3aa80));  // "achievement/level-up packets ..."
        }
        std::uint32_t k = p / 5;
        std::uint32_t m = p % 5;
        if (m == 0) {
            sub_1402ce470(a + 0xc038);
            F<std::uint32_t>(a, 0xd1b8) += 1;
            F<std::uint32_t>(a, 0xd1bc) = tick;
            return 0;
        }
        std::uint32_t item = static_cast<std::uint32_t>(kItems[k]);
        if (m == 1) {
            if (tick - F<std::uint32_t>(a, 0xd1bc) <= 0x257) return 0;
            float f = sub_1402cdf50(a + 0xc038);
            float thr = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) - GB_G(float, 0x140c3bdb0) * F<float>(a, 0xc31c);
            float v[2];
            if (f > thr) {
                sub_1402ce160(v, a + 0xc038);
                sub_140061ac0(a, v[0], v[1]);
                sub_1400ed0b0(a, v[0], v[1]);
                F<std::uint32_t>(a, 0xd1bc) = tick;
                return 0;
            }
            char* e = F<char*>(a, 0xebb8);
            char* b = F<char*>(a, 0xebb0);
            char* it = b;
            while (it != e && F<std::uint16_t>(it, 0) != item) it += 4;
            if (it == e) {
                sub_140305160(kAdmFail, GB_GP(const char, 0x140c3ab98));  // "seeded block missing ..."
                return -1;
            }
            sub_1402cdf80(v, a + 0xc038, static_cast<std::uint64_t>((it - b) >> 2));
            sub_140061ac0(a, v[0], v[1]);
            sub_1400ed0b0(a, v[0], v[1]);
            F<std::uint32_t>(a, 0xd1b8) += 1;
            F<std::uint32_t>(a, 0xd1bc) = tick;
            return 0;
        }
        if (m == 2) {
            if (tick - F<std::uint32_t>(a, 0xd1bc) <= 0x15d) return 0;
            if (F<std::uint32_t>(a, 0xebe8) == item && F<std::uint32_t>(a, 0xc350) == item) {
                sub_1402ce540(a + 0xc038);
                F<std::uint32_t>(a, 0xd1b8) += 1;
                F<std::uint32_t>(a, 0xd1bc) = tick;
                return 0;
            }
            return fail(kAdmFail, GBMSG(0x140c3abc8));  // "actual inventory cell selection"
        }
        std::uint32_t x = static_cast<std::uint32_t>(kOffs[k][0]) + F<std::uint32_t>(a, 0xd1c0);
        std::uint32_t y = static_cast<std::uint32_t>(kOffs[k][1]) + F<std::uint32_t>(a, 0xd1c4);
        if (m == 3) {
            if (tick - F<std::uint32_t>(a, 0xd1bc) <= 0x257) return 0;
            GB_G(std::uint32_t, 0x140deec98) = F<std::uint32_t>(ch, 0x334);
            float xs, ys;
            TileToScreen(a, x, y, &xs, &ys);
            sub_140061ac0(a, xs, ys);
            F<std::uint32_t>(a, 0xd1b8) += 1;
            F<std::uint32_t>(a, 0xd1bc) = tick;
            return 0;
        }
        char* t = TileAtChecked(a, MapW(a) * y + x);
        std::uint32_t dt = tick - F<std::uint32_t>(a, 0xd1bc);
        if (Fg(t) != item) {
            if (dt <= 0x2328) return 0;
            return fail(kAdmFail, GBMSG(0x140c3abe8));  // "physical click was not confirmed"
        }
        if (dt <= 0x2ed) return 0;
        if (F<std::uint32_t>(ch, 0x334) != GB_G(std::uint32_t, 0x140deec98))
            return fail(kAdmFail, GBMSG(0x140c3ac10));  // "last-item placement continued as a Fist punch"
        sub_1400ed0b0(a, kNeg100, kNeg100);
        std::int32_t cnt = sub_140744440(a + 0xeba8, static_cast<std::int32_t>(item));
        if (cnt != 0) return fail(kAdmFail, GBMSG(0x140c3ac40));  // "confirmed inventory did not consume exactly once"
        if (item == 0xf2) {
            // std::map<uint32_t, {u32 x6}> at App+0xb3e0: lower_bound(y * w + x)
            std::uint32_t key = MapW(a) * y + x;
            char* hdr = a + 0xb3e0;
            char* cand = hdr;
            std::uint32_t l[6];
            char* node = F<char*>(a, 0xb3e8);
            if (node == nullptr) {
                for (auto& v : l) v = 0;
            } else {
                while (node != nullptr) {
                    char* left = F<char*>(node, 0x10);
                    char* right = F<char*>(node, 0x18);
                    if (F<std::uint32_t>(node, 0x20) < key) {
                        node = right;
                    } else {
                        cand = node;
                        node = left;
                    }
                }
                if (cand != hdr && key >= F<std::uint32_t>(cand, 0x20))
                    __builtin_memcpy(l, cand + 0x24, 24);
                else
                    for (auto& v : l) v = 0;
            }
            if (l[5] == 0 || l[4] != 3 || l[1] * l[2] + l[0] != l[3] + 3)
                return fail(kAdmFail, GBMSG(0x140c3acc1));  // "actual owner lock atlas frame"
            sub_140305160(GB_GP(const char, 0x140c3ac78), l[0], l[1], l[2]);  // lock texture PASS
        }
        char* t2 = TileAtChecked(a, MapW(a) * y + x);
        sub_140305160(GB_GP(const char, 0x140c3ace0), item, x, y, static_cast<std::uint32_t>(F<std::uint8_t>(t2, 0x1c)));
        F<std::uint32_t>(a, 0xd1b8) += 1;
        return cnt;
    }

    if (phase == 7) {
        // Reentry check after the live placement script.
        if (F<std::int32_t>(a, 0xd2b8) != 3) return 1;
        std::uint32_t w = MapW(a);
        std::uint32_t row = F<std::uint32_t>(a, 0xd1c4) * w;
        std::uint32_t tx = F<std::uint32_t>(a, 0xd1c0);
        char* t = TileAt(a, tx + row);
        bool bad = Fg(t) != 2 || Bg(t) != 0xe ||
                   sub_1407939e0(2, F<std::uint16_t>(t, 0x1a), F<std::uint16_t>(t, 0xf2));
        if (!bad) {
            t = TileAt(a, tx + row + 1);
            bad = Fg(t) != 2 || Bg(t) != 0xe || sub_1407939e0(2, F<std::uint16_t>(t, 0x1a), F<std::uint16_t>(t, 0xf2));
        }
        if (!bad) {
            t = TileAt(a, row - w + tx);
            bad = Fg(t) != 2 || Bg(t) != 0 || sub_1407939e0(2, F<std::uint16_t>(t, 0x1a), F<std::uint16_t>(t, 0xf2));
        }
        if (bad) {
            sub_140305160(GB_GP(const char, 0x140c3ad20));  // "Native placement reentry failed"
            return -1;
        }
        t = TileAt(a, tx + row - 2);
        if (Fg(t) == 0xdec && Bg(t) == 0xde4 && F<std::uint16_t>(t, 0x1a) == F<std::uint32_t>(a, 0xd1c8) &&
            !sub_1407939e0(0xdec, F<std::uint16_t>(t, 0x1a), F<std::uint16_t>(t, 0xf2)))
            return 1;
        sub_140305160(GB_GP(const char, 0x140c3ad40));  // "Native Cave placement reentry failed"
        return -1;
    }

    // Live placement script.
    char* ch = static_cast<char*>(sub_1400786b0(a + 0xed70, F<std::uint32_t>(a, 0xedb8)));
    std::uint32_t tick = F<std::uint32_t>(a, 0x1cc);
    char* inv = a + 0xeba8;
    void* kctx[2] = {inv, a};  // context of 0x1403bbee0 (key codes, App)
    auto tx = [a] { return F<std::uint32_t>(a, 0xd1c0); };
    auto ty = [a] { return F<std::uint32_t>(a, 0xd1c4); };
    auto screen_move = [a](std::uint32_t x, std::uint32_t y) {
        float xs, ys;
        TileToScreen(a, x, y, &xs, &ys);
        sub_140061ac0(a, xs, ys);
    };

    if (phase != 0) {
        std::uint32_t dt = tick - F<std::uint32_t>(a, 0xd1bc);
        if (dt > 0xbb8) {
            std::uint32_t freeze = F<std::uint32_t>(ch, 0x2e8);
            double cooldown = static_cast<double>(F<float>(ch, 0x34c));
            std::uint32_t flags = F<std::uint32_t>(ch, 0x90);
            std::int32_t count = sub_140744440(inv, 2);
            std::uint32_t y = ty();
            std::uint32_t x = tx();
            std::uint32_t build = F<std::uint32_t>(ch, 0x330);
            std::uint32_t fgv = Fg(TileAt(a, MapW(a) * y + x));
            std::uint32_t active = F<std::uint32_t>(a, 0xebe8);
            std::uint32_t held = F<std::uint8_t>(a, 0xcc06);
            sub_140305160(GB_GP(const char, 0x140c3b2a8), phase, build, held, active, x, y, fgv, count, freeze,
                          flags, cooldown);
            return fail(kVerFail, GBMSG(0x140c3b322));  // "placement reply timeout"
        }
        switch (phase) {
        case 1: {
            std::uint32_t y = ty();
            std::uint32_t x = tx();
            char* t = TileAt(a, y * MapW(a) + x);
            if (Fg(t) != 2) return 0;
            if (sub_140744440(inv, 2) != 2 || sub_1407939e0(2, F<std::uint16_t>(t, 0x1a), F<std::uint16_t>(t, 0xf2)))
                return fail(kVerFail, GBMSG(0x140c3b3d8));  // "foreground receipt count/checksum"
            if (dt <= 0x12b) return 0;
            if (F<std::uint32_t>(ch, 0x330) != F<std::uint32_t>(a, 0xd1d0) + 1)
                return fail(kVerFail, GBMSG(0x140c3b400));  // "stationary held placement repeated"
            float xs, ys;
            TileToScreen(a, x + 1, y, &xs, &ys);
            sub_1400ed050(xs, ys, 1, nullptr);
            F<std::uint32_t>(a, 0xd1bc) = tick;
            F<std::uint32_t>(a, 0xd1b8) = 2;
            return 0;
        }
        case 2: {
            std::uint32_t y = ty();
            std::uint32_t x = tx();
            char* t = TileAt(a, x + MapW(a) * y + 1);
            if (Fg(t) != 2) return 0;
            if (dt <= 0x77) return 0;
            if (sub_140744440(inv, 2) != 1) return fail(kVerFail, GBMSG(0x140c3b423));  // "drag placement count"
            float xs, ys;
            TileToScreen(a, x, y - 1, &xs, &ys);
            sub_1400ed050(xs, ys, 1, nullptr);
            F<std::uint32_t>(a, 0xd1bc) = tick;
            F<std::uint32_t>(a, 0xd1b8) = 3;
            return 0;
        }
        case 3: {
            char* t = TileAt(a, (ty() - 1) * MapW(a) + tx());
            if (Fg(t) != 2) return 0;
            if (dt <= 0x18f) return 0;
            std::int32_t c = sub_140744440(inv, 2);
            if (c != 0 || F<std::uint16_t>(a, 0xebda) != 0x12 || F<std::uint32_t>(a, 0xebe8) != 0x12 ||
                F<std::uint32_t>(a, 0xc350) != 0x12)
                return fail(kVerFail, GBMSG(0x140c3b438));  // "last block/fist first slot and visible selection"
            if (F<std::uint8_t>(a, 0xcc06) != 0 || F<std::uint32_t>(a, 0xcc08) != 0 ||
                F<std::uint32_t>(ch, 0x334) != F<std::uint32_t>(a, 0xd1d4) || F<std::uint8_t>(t, 0xc0) != 0)
                return fail(kVerFail, GBMSG(0x140c3b470));  // "last foreground retained gesture ..."
            sub_1400ed0b0(a, kNeg100, kNeg100);
            if (!::sub_1403bbee0(kctx, 0x12) || !::sub_1403bbee0(kctx, 0xe))
                return fail(kVerFail, GBMSG(0x140c3b4a8));  // "real wrench toggle/background selection"
            screen_move(tx(), ty());
            F<std::uint32_t>(a, 0xd1bc) = tick;
            F<std::uint32_t>(a, 0xd1b8) = 4;
            return c;
        }
        case 4: {
            char* t = TileAt(a, ty() * MapW(a) + tx());
            if (Bg(t) != 0xe) return 0;
            if (Fg(t) != 2 || sub_140744440(inv, 0xe) != 1)
                return fail(kVerFail, GBMSG(0x140c3b4d0));  // "background over foreground"
            if (F<std::uint16_t>(a, 0xebda) != 0x20 || F<std::uint32_t>(a, 0xc350) != 0xe)
                return fail(kVerFail, GBMSG(0x140c3b4f0));  // "real wrench first slot retained ..."
            if (dt <= 0x12b) return 0;
            sub_1400ed0b0(a, kNeg100, kNeg100);
            screen_move(tx(), ty());
            F<std::uint32_t>(a, 0xd1bc) = tick;
            F<std::uint32_t>(a, 0xd1b8) = 5;
            return 0;
        }
        case 5: {
            if (dt <= 0x12b) return 0;
            if (sub_140744440(inv, 0xe) != 1) return fail(kVerFail, GBMSG(0x140c3b529));  // "same background consumed item"
            sub_1400ed0b0(a, kNeg100, kNeg100);
            std::uint32_t y = ty();
            screen_move(tx() + 1, y);
            F<std::uint32_t>(a, 0xd1bc) = tick;
            F<std::uint32_t>(a, 0xd1b8) = 6;
            return 0;
        }
        case 6: {
            std::uint32_t w = MapW(a);
            std::uint32_t x = tx();
            std::uint32_t row = w * ty();
            std::uint32_t i0 = row + x;
            char* t1 = TileAt(a, i0 + 1);
            if (Bg(t1) != 0xe) return 0;
            if (dt <= 0x18f) return 0;
            std::int32_t c = sub_140744440(inv, 0xe);
            if (c != 0 || F<std::uint16_t>(a, 0xebda) != 0x20 || F<std::uint32_t>(a, 0xebe8) != 0x20 ||
                F<std::uint32_t>(a, 0xc350) != 0x20)
                return fail(kVerFail, GBMSG(0x140c3b548));  // "last background/wrench visible selection/checksums"
            char* t0 = TileAt(a, i0);
            if (sub_1407939e0(Fg(t0), F<std::uint16_t>(t0, 0x1a), F<std::uint16_t>(t0, 0xf2)) ||
                sub_1407939e0(Fg(t1), F<std::uint16_t>(t1, 0x1a), F<std::uint16_t>(t1, 0xf2)))
                return fail(kVerFail, GBMSG(0x140c3b548));
            char* t2 = TileAt(a, row - w + x);
            if (sub_1407939e0(Fg(t2), F<std::uint16_t>(t2, 0x1a), F<std::uint16_t>(t2, 0xf2)))
                return fail(kVerFail, GBMSG(0x140c3b548));
            if (F<std::uint8_t>(a, 0xcc06) != 0 || F<std::uint32_t>(a, 0xcc08) != 0 ||
                F<std::uint32_t>(ch, 0x334) != F<std::uint32_t>(a, 0xd1d4))
                return fail(kVerFail, GBMSG(0x140c3b580));  // "last background retained gesture ..."
            sub_1400ed0b0(a, kNeg100, kNeg100);
            if (F<std::uint32_t>(ch, 0x330) != F<std::uint32_t>(a, 0xd1d0) + 5 || F<std::uint32_t>(a, 0x3c6c) == 0)
                return fail(kVerFail, GBMSG(0x140c3b6b0));  // "placement animation/sound notification"
            sub_140305160(GB_GP(const char, 0x140c3b5c0));  // live placement PASS
            if (sub_140744440(inv, 0xdec) != 2 || sub_140744440(inv, 0xde4) != 2)
                return fail(kVerFail, GBMSG(0x140c3b6d8));  // "explicit Cave inventory inputs"
            char* t3 = TileAt(a, ty() * MapW(a) + tx() - 2);
            if (Fg(t3) != 0 || Bg(t3) != 0) return fail(kVerFail, GBMSG(0x140c3b6f7));  // "Cave target must be empty"
            F<std::uint32_t>(a, 0xebe8) = 0xdec;
            sub_140089660(F<void*>(a, 0xdfa8));
            sub_1402ce2a0(a + 0xc038, 0xdec);
            std::uint32_t y = ty();
            screen_move(tx() - 2, y);
            F<std::uint32_t>(a, 0xd1bc) = tick;
            F<std::uint32_t>(a, 0xd1b8) = 10;
            return c;
        }
        case 8: {
            if (dt <= 0x95) return 0;
            if (F<std::uint32_t>(a, 0xc350) != 2 || F<std::uint32_t>(a, 0xebe8) != 2)
                return fail(kVerFail, GBMSG(0x140c3b340));  // "real quick-slot dirt selection"
            char* msg = nullptr;
            char* hdr = a + 0x4040;
            for (char* n = F<char*>(a, 0x4040); n != hdr; n = *reinterpret_cast<char**>(n)) {
                if (F<std::uint32_t>(ch, 0x20) == F<std::uint32_t>(n, 0x10)) {
                    msg = n + 0x10;
                    break;
                }
            }
            if (Fg(TileAt(a, ty() * MapW(a) + tx())) != 0 || sub_140744440(inv, 2) != 3 ||
                F<std::uint32_t>(ch, 0x330) != F<std::uint32_t>(a, 0xd1d0) || msg == nullptr)
                return fail(kVerFail, GBMSG(0x140c3b378));  // "original frozen-character caller gate and bubble"
            RawString s;
            sub_14077da30(&s, msg);
            std::uint64_t pos = sub_140a3ac60(&s, GB_GP(const char, 0x140c3b35f), 0, 0x16);  // "Can't, you are frozen!"
            sub_140acf650(&s);
            if (pos == ~0ull) return fail(kVerFail, GBMSG(0x140c3b378));
            sub_1400ed0b0(a, kNeg100, kNeg100);
            F<std::uint32_t>(ch, 0x90) = F<std::uint32_t>(a, 0xd288);
            F<std::int32_t>(a, 0xedc4) = -2;
            screen_move(tx(), ty());
            F<std::uint32_t>(a, 0xd1bc) = tick;
            F<std::uint32_t>(a, 0xd1b8) = 9;
            return 0;
        }
        case 9: {
            if (dt <= 0x95) return 0;
            if (Fg(TileAt(a, ty() * MapW(a) + tx())) != 0 || sub_140744440(inv, 2) != 3 ||
                F<std::uint32_t>(ch, 0x330) != F<std::uint32_t>(a, 0xd1d0))
                return fail(kVerFail, GBMSG(0x140c3b3b0));  // "character-provided zero build range"
            sub_1400ed0b0(a, kNeg100, kNeg100);
            F<std::uint32_t>(a, 0xedc4) = F<std::uint32_t>(a, 0xd28c);
            screen_move(tx(), ty());
            F<std::uint32_t>(a, 0xd1bc) = tick;
            F<std::uint32_t>(a, 0xd1b8) = 1;
            return 0;
        }
        case 10: {
            char* t = TileAt(a, ty() * MapW(a) + tx() - 2);
            if (Fg(t) != 0xdec) return 0;
            if (dt <= 0x18f) return 0;
            if (sub_140744440(inv, 0xdec) != 1 || Bg(t) != 0)
                return fail(kVerFail, GBMSG(0x140c3b718));  // "Cave Dirt count/flags/checksum"
            std::uint32_t fl = F<std::uint16_t>(t, 0x1a);
            if ((fl & 0xffbf) != 0 || sub_1407939e0(0xdec, fl, F<std::uint16_t>(t, 0xf2)))
                return fail(kVerFail, GBMSG(0x140c3b718));
            F<std::uint32_t>(a, 0xd1c8) = fl;
            sub_1400ed0b0(a, kNeg100, kNeg100);
            F<std::uint32_t>(a, 0xebe8) = 0xde4;
            sub_140089660(F<void*>(a, 0xdfa8));
            sub_1402ce2a0(a + 0xc038, 0xde4);
            std::uint32_t y = ty();
            screen_move(tx() - 2, y);
            F<std::uint32_t>(a, 0xd1bc) = tick;
            F<std::uint32_t>(a, 0xd1b8) = 0xb;
            return 0;
        }
        case 11: {
            char* t = TileAt(a, ty() * MapW(a) + tx() - 2);
            if (Bg(t) != 0xde4) return 0;
            if (dt <= 0x18f) return 0;
            if (Fg(t) != 0xdec) return fail(kVerFail, GBMSG(0x140c3b7c8));  // "Dark Cave Background ..."
            std::int32_t c = sub_140744440(inv, 0xde4);
            if (c != 1) return fail(kVerFail, GBMSG(0x140c3b7c8));
            std::uint32_t fl = F<std::uint16_t>(t, 0x1a);
            if ((fl & 0xfebf) != 0 || (fl & 0x40) != F<std::uint32_t>(a, 0xd1c8) ||
                sub_1407939e0(0xdec, fl, F<std::uint16_t>(t, 0xf2)))
                return fail(kVerFail, GBMSG(0x140c3b7c8));
            F<std::uint32_t>(a, 0xd1c8) = fl;
            sub_1400ed0b0(a, kNeg100, kNeg100);
            sub_140305160(GB_GP(const char, 0x140c3b738));  // live Cave placement PASS
            F<std::uint32_t>(a, 0xd1b8) = 7;
            return c;
        }
        default:  // 0, 7 and > 11
            return 1;
        }
    }

    if (tick - F<std::uint32_t>(a, 0xd2f0) <= 0x3e7) return 0;
    std::uint32_t perm = F<std::uint32_t>(a, 0xd1d8);
    if (perm == 0 && F<std::uint32_t>(a, 0xd1cc) == 0) {
        if (!sub_140201cd0(a + 0xeb80)) return fail(kVerFail, GBMSG(0x140c3ad68));  // "seed/crystal visual event ..."
        perm = F<std::uint32_t>(a, 0xd1d8);
        if (perm == 0 && F<std::uint32_t>(a, 0xd1cc) == 0) {
            if (!sub_140202540(a + 0xeb80)) return fail(kVerFail, GBMSG(0x140c3adc8));  // "crystal tile renderer ..."
            perm = F<std::uint32_t>(a, 0xd1d8);
        }
    }
    if (perm > 2) {
        std::uint32_t step = F<std::uint32_t>(a, 0xd1cc);
        if (step > 6) {
            if (sub_140744440(inv, 2) != 3 || sub_140744440(inv, 0xe) != 2)
                return fail(kVerFail, GBMSG(0x140c3b160));  // "explicit dummy inventory provider"
            std::uint32_t x = static_cast<std::uint32_t>(Trunc64(F<float>(ch, 0x28) * 0.03125f)) + 1;
            std::uint32_t y = static_cast<std::uint32_t>(Trunc64(0.03125f * F<float>(ch, 0x2c))) - 1;
            F<std::uint32_t>(a, 0xd1c0) = x;
            F<std::uint32_t>(a, 0xd1c4) = y;
            char* t = TileAt(a, y * MapW(a) + x);
            if (Fg(t) != 0 || Bg(t) != 0) return fail(kVerFail, GBMSG(0x140c3b188));  // "fixture placement target not empty"
            if (F<std::uint16_t>(a, 0xebda) != 0x12 || !::sub_1403bbee0(kctx, 2))
                return fail(kVerFail, GBMSG(0x140c3b1b0));  // "dummy fist first slot or dirt quick slot"
            F<std::uint32_t>(a, 0xd1d4) = F<std::uint32_t>(ch, 0x334);
            F<std::uint32_t>(a, 0xd288) = F<std::uint32_t>(ch, 0x90);
            F<std::uint32_t>(a, 0xd28c) = F<std::uint32_t>(a, 0xedc4);
            F<std::uint32_t>(ch, 0x90) |= 0x800;
            float xs, ys;
            TileToScreen(a, tx(), ty(), &xs, &ys);
            sub_140061ac0(a, xs, ys);
            if (Fg(TileAt(a, ty() * MapW(a) + tx())) == 0 && sub_140744440(inv, 2) == 3) {
                F<std::uint32_t>(a, 0xd1bc) = tick;
                F<std::uint32_t>(a, 0xd1b8) = 8;
                return 0;
            }
            std::uint8_t* pz = F<std::uint8_t**>(a, 0xbab8) != nullptr ? *F<std::uint8_t**>(a, 0xbab8) : nullptr;
            std::uint8_t dialog = sub_1402ad230(a + 0xbb38) ? 1 : 0;
            std::uint8_t* hp = F<std::uint8_t*>(a, 0x9b8);
            double cooldown = static_cast<double>(F<float>(ch, 0x34c));
            std::uint32_t active = F<std::uint32_t>(a, 0xebe8);
            std::uint32_t build = F<std::uint32_t>(ch, 0x330);
            std::uint32_t handled = *hp;
            std::int32_t type = sub_14073eba0(F<char*>(a, 0xeb88) + 0x230, 4);
            sub_140305160(GB_GP(const char, 0x140c3b1e0), static_cast<double>(xs), static_cast<double>(ys),
                          static_cast<double>(F<float>(ch, 0x28)), static_cast<double>(F<float>(ch, 0x2c)), tx(), ty(),
                          type, active, build, cooldown, handled, static_cast<std::uint32_t>(dialog),
                          static_cast<std::uint32_t>(pz != nullptr));
            return fail(kVerFail, GBMSG(0x140c3b268));  // "optimistic map/inventory mutation ..."
        }
        if (step == 0) {
            F<std::uint64_t>(a, 0xebda) = 0xa000e00020012ull;
            sub_1402d0690(a + 0xc038);
            void* q = F<void*>(a, 0xdfa8);
            F<std::uint32_t>(a, 0xebe8) = 2;
            sub_140089660(q);
            F<std::uint32_t>(a, 0xd1cc) += 1;
            F<std::uint32_t>(a, 0xd1bc) = tick;
            return 0;
        }
        if (tick - F<std::uint32_t>(a, 0xd1bc) <= 0x4f) return 0;
        if (step == 1) {
            if (F<std::uint32_t>(a, 0x2b88) == 0 || F<std::uint8_t>(a, 0x32e4) != 0)
                return fail(kVerFail, GBMSG(0x140c3af68));  // "foreground highlight must exclude own tiles"
            void* q = F<void*>(a, 0xdfa8);
            F<std::uint32_t>(a, 0xebe8) = 0xe;
            sub_140089660(q);
            step = F<std::uint32_t>(a, 0xd1cc);
        }
        if (step == 2) {
            if (F<std::uint32_t>(a, 0x2b88) == 0 || F<std::uint8_t>(a, 0x32e4) == 0)
                return fail(kVerFail, GBMSG(0x140c3af98));  // "background highlight includes own tiles"
            void* q = F<void*>(a, 0xdfa8);
            F<std::uint32_t>(a, 0xebe8) = 0x20;
            sub_140089660(q);
            step = F<std::uint32_t>(a, 0xd1cc);
        }
        if (step == 3) {
            if (F<std::uint32_t>(a, 0x2b88) != 0)
                return fail(kVerFail, GBMSG(0x140c3afc0));  // "wrench highlighted noneditable default terrain"
            if (sub_140744440(inv, 10) != 1) return fail(kVerFail, GBMSG(0x140c3afef));  // "explicit airborne rock input"
            F<std::uint32_t>(a, 0xebe8) = 10;
            sub_140089660(F<void*>(a, 0xdfa8));
            F<std::uint32_t>(a, 0xd1e8) = F<std::uint32_t>(ch, 0x330);
            sub_140073d80(a);
            step = F<std::uint32_t>(a, 0xd1cc);
        }
        if (step == 4) {
            if (F<std::uint8_t>(ch, 0x2c9) != 0) return fail(kVerFail, GBMSG(0x140c3b00c));  // "rapid-place jump did not rise"
            std::uint32_t x0 = static_cast<std::uint32_t>(Trunc64(F<float>(ch, 0x28) * 0.03125f));
            float fy = (GB_G(float, 0x140c3bd30) * F<float>(ch, 0x34) + F<float>(ch, 0x2c)) * 0.03125f;
            F<std::uint32_t>(a, 0xd1e0) = x0;
            std::uint32_t y0 = static_cast<std::uint32_t>(Trunc64(fy));
            F<std::uint32_t>(a, 0xd1e4) = y0;
            float xs, ys;
            TileToScreen(a, x0, y0, &xs, &ys);
            sub_140061ac0(a, xs, ys);
            sub_1400ed0b0(a, xs, ys);
            sub_14006c8d0(a);
            step = F<std::uint32_t>(a, 0xd1cc);
        }
        if (step == 5) {
            if (F<std::uint32_t>(ch, 0x330) != F<std::uint32_t>(a, 0xd1e8) + 1)
                return fail(kVerFail, GBMSG(0x140c3b030));  // "airborne placement request did not animate"
            std::int32_t c = sub_140744440(inv, 10);
            if (c > 1) return fail(kVerFail, GBMSG(0x140c3b060));  // "airborne placement reply/inventory mismatch"
            std::uint32_t fgv = Fg(TileAt(a, F<std::uint32_t>(a, 0xd1e4) * MapW(a) + F<std::uint32_t>(a, 0xd1e0)));
            std::uint32_t expect = (static_cast<std::uint32_t>(c) < 1 ? 0xffffffffu : 0u) & 0xa;
            if (fgv != expect) return fail(kVerFail, GBMSG(0x140c3b060));
        } else if (step == 6) {
            if (F<std::uint8_t>(ch, 0x2c9) == 0) return 0;
            std::uint32_t y = F<std::uint32_t>(a, 0xd1e4);
            std::uint32_t x = F<std::uint32_t>(a, 0xd1e0);
            if (Fg(TileAt(a, y * MapW(a) + x)) != 0) {
                float px = F<float>(ch, 0x28);
                if (static_cast<float>((x + 1) << 5) > px && px + F<float>(ch, 0x30) > static_cast<float>(x << 5)) {
                    float py = F<float>(ch, 0x2c);
                    if (static_cast<float>((y + 1) << 5) > py && py + F<float>(ch, 0x34) > static_cast<float>(y << 5))
                        return fail(kVerFail, GBMSG(0x140c3b090));  // "stale airborne placement left player inside block"
                }
            }
            F<std::uint32_t>(a, 0xebe8) = 2;
            sub_140089660(F<void*>(a, 0xdfa8));
            F<std::uint32_t>(a, 0xd1d0) = F<std::uint32_t>(ch, 0x330);
            sub_140305160(GB_GP(const char, 0x140c3b0c8));  // live placement regressions PASS
        }
        F<std::uint32_t>(a, 0xd1cc) += 1;
        F<std::uint32_t>(a, 0xd1bc) = tick;
        return 0;
    }

    // Permission steps 0..2 (target: one tile right/up of the avatar).
    std::int64_t ix = Trunc64(F<float>(ch, 0x28) * 0.03125f);
    std::int64_t iy = Trunc64(0.03125f * F<float>(ch, 0x2c));
    std::uint32_t ty1 = static_cast<std::uint32_t>(iy) - 1;
    char* t = TileAt(a, ty1 * MapW(a) + static_cast<std::uint32_t>(ix) + 1);
    float xs, ys;
    TileToScreen(a, static_cast<std::uint32_t>(ix) + 1, ty1, &xs, &ys);
    std::uint32_t item;
    if (perm == 0) {
        if (sub_140744440(inv, 0x101c) != 1 || sub_140744440(inv, 0x6fe) != 1 || Fg(t) != 0)
            return fail(kVerFail, GBMSG(0x140c3adf0));  // "explicit permission item/empty-tile inputs"
        void* q = F<void*>(a, 0xdfa8);
        F<std::uint32_t>(a, 0xebe8) = 0x101c;
        sub_140089660(q);
        item = 0x101c;
    } else {
        if (tick - F<std::uint32_t>(a, 0xd1bc) <= 0x12b) return 0;
        if (Fg(t) != 0 || sub_140744440(inv, 0x101c) != 1 || sub_140744440(inv, 0x6fe) != 1)
            return fail(kVerFail, GBMSG(0x140c3ae20));  // "permission refusal mutated inventory/map"
        if (perm != 1) {
            std::int32_t c = sub_1402eed80(a + 0xc778);
            if (F<std::int32_t>(a, 0xd1dc) + 1 == c) {
                sub_140305160(GB_GP(const char, 0x140c3aed8));  // permissions PASS
                F<std::uint32_t>(a, 0xd1d8) += 1;
                return 0;
            }
            return fail(kVerFail, GBMSG(0x140c3aeb0));  // "real owner-only permission overlay"
        }
        std::uint32_t id = F<std::uint32_t>(ch, 0x20);
        char* hdr = a + 0x4040;
        char* n = F<char*>(a, 0x4040);
        while (n != hdr && F<std::uint32_t>(n, 0x10) != id) n = *reinterpret_cast<char**>(n);
        if (n == hdr) return fail(kVerFail, GBMSG(0x140c3ae88));  // "real WorldLock permission bubble"
        RawString s;
        sub_14077da30(&s, n + 0x10);
        std::uint64_t pos = sub_140a3ac60(&s, GB_GP(const char, 0x140c3ae50), 0, 0x32);
        sub_140acf650(&s);
        if (pos == ~0ull) return fail(kVerFail, GBMSG(0x140c3ae88));
        std::int32_t c = sub_1402eed80(a + 0xc778);
        void* q = F<void*>(a, 0xdfa8);
        F<std::uint32_t>(a, 0xebe8) = 0x6fe;
        F<std::int32_t>(a, 0xd1dc) = c;
        sub_140089660(q);
        item = 0x6fe;
    }
    sub_1402ce2a0(a + 0xc038, item);
    sub_140061ac0(a, xs, ys);
    sub_1400ed0b0(a, xs, ys);
    F<std::uint32_t>(a, 0xd1d8) += 1;
    F<std::uint32_t>(a, 0xd1bc) = tick;
    return 0;
#undef GBMSG
}

}  // namespace gt::dialogs

GB_HOOK(0x1403b9e00, gt::dialogs::sub_1403b9e00)
GB_HOOK(0x1403ba550, gt::dialogs::sub_1403ba550)
GB_HOOK(0x1403ba680, gt::dialogs::sub_1403ba680)
GB_HOOK(0x1403ba6a0, gt::dialogs::sub_1403ba6a0)
GB_HOOK(0x1403ba6c0, gt::dialogs::sub_1403ba6c0)
GB_HOOK(0x1403ba6e0, gt::dialogs::sub_1403ba6e0)
GB_HOOK(0x1403ba720, gt::dialogs::sub_1403ba720)
GB_HOOK(0x1403ba760, gt::dialogs::sub_1403ba760)
GB_HOOK(0x1403ba7a0, gt::dialogs::sub_1403ba7a0)
GB_HOOK(0x1403ba7e0, gt::dialogs::sub_1403ba7e0)
GB_HOOK(0x1403ba800, gt::dialogs::sub_1403ba800)
GB_HOOK(0x1403ba820, gt::dialogs::sub_1403ba820)
GB_HOOK(0x1403baaf0, gt::dialogs::sub_1403baaf0)
GB_HOOK(0x1403bab70, gt::dialogs::sub_1403bab70)
GB_HOOK(0x1403babf0, gt::dialogs::sub_1403babf0)
GB_HOOK(0x1403bac80, gt::dialogs::sub_1403bac80)
GB_HOOK(0x1403bad10, gt::dialogs::sub_1403bad10)
GB_HOOK(0x1403badf0, gt::dialogs::sub_1403badf0)
GB_HOOK(0x1403bb940, gt::dialogs::sub_1403bb940)
GB_HOOK(0x1403bbb60, gt::dialogs::sub_1403bbb60)
GB_HOOK(0x1403bbee0, gt::dialogs::sub_1403bbee0)
GB_HOOK(0x1403bf8a0, gt::dialogs::sub_1403bf8a0)
GB_HOOK(0x1403bf920, gt::dialogs::sub_1403bf920)
GB_HOOK(0x1403bfa70, gt::dialogs::sub_1403bfa70)
GB_HOOK(0x1403bfb50, gt::dialogs::sub_1403bfb50)
GB_HOOK(0x1403bfbb0, gt::dialogs::sub_1403bfbb0)
GB_HOOK(0x1403bfc10, gt::dialogs::sub_1403bfc10)
GB_HOOK(0x1403c00b0, gt::dialogs::sub_1403c00b0)
GB_HOOK(0x1403c1610, gt::dialogs::sub_1403c1610)
GB_HOOK(0x1403c17f0, gt::dialogs::sub_1403c17f0)
GB_HOOK(0x1403c1910, gt::dialogs::sub_1403c1910)
GB_HOOK(0x1403c1ca0, gt::dialogs::sub_1403c1ca0)
GB_HOOK(0x1403c0380, gt::dialogs::sub_1403c0380)
GB_HOOK(0x1403c10e0, gt::dialogs::sub_1403c10e0)
GB_HOOK(0x1403c1ec0, gt::dialogs::sub_1403c1ec0)
GB_HOOK(0x1403c23a0, gt::dialogs::sub_1403c23a0)
GB_HOOK(0x1403c2700, gt::dialogs::sub_1403c2700)
GB_HOOK(0x1403bece0, gt::dialogs::sub_1403bece0)
GB_HOOK(0x1403beed0, gt::dialogs::sub_1403beed0)
GB_HOOK(0x1403bc000, gt::dialogs::sub_1403bc000)
