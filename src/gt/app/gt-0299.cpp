// Batch gt-0299 (work/batches.json index 298): gt-app functions at
// 0x14044ccd0..0x14044fc8b.  Translated from
// rebuild-asm/text/chunks/140444020.asm (lines 8979..11850) and the ida-full
// Hex-Rays output (Hex-Rays was a hint only: it mis-read the event-log vector
// as a direct global although the code loads the holder pointer from
// 0x140d04af0, and it garbled the to_string digit table and the
// operator+(string&&, string&&) buffer choice).
//
// Contents: std::function / boost::function managers, invokers and helpers
// of the lambdas built in App::VerifyW6VariantNetwork() (names from the RTTI
// typeinfo strings), the std::vector<`anonymous namespace'::Arg> destructor and
// initializer_list constructor, and the std::function invokers that append
// "rpc|<Name>|<int>" style records to the global event log
// (std::vector<std::string> at *(0x140d04af0) + 0x20) before forwarding to
// the wrapped callback.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_298_types.hpp"

using gt::enet::RawStdFunction;
using gt::enet::RawString;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
void sub_140acf650(RawString* s);                                       // basic_string::_M_dispose
RawString* sub_140acf670(RawString* s, std::uint64_t pos, std::uint64_t n1, const char* src,
                         std::uint64_t n2);                             // basic_string::_M_replace
void sub_140ad2260(RawString* s, std::uint64_t n);                      // basic_string::reserve
RawString* sub_140ad2390(RawString* s, const char* src, std::uint64_t n);  // basic_string::_M_append
char* sub_140ad2550(RawString* s, std::uint64_t* cap, std::uint64_t old);  // basic_string::_M_create
void sub_1400883a0(RawString* s, const char* src, std::uint64_t n);     // basic_string::_M_construct<true>
void sub_14008a470(void* vec, const RawString* value);                  // vector<string>::_M_realloc_append
[[noreturn]] void sub_140b99a30(const char* what);                      // std::__throw_length_error
std::uint8_t sub_140a847f0(const void* self, const void* other);        // std::type_info::operator==
void* memcpy(void* d, const void* s, std::uint64_t n);                  // import

// original code
std::uint64_t sub_140435760(std::uint32_t flag, void* arg);             // lambda body (bool, X&&)
std::uint64_t sub_140434df0(std::uint32_t a, void* str, std::uint32_t b, std::uint32_t c);  // lambda(int,string const&,int,bool)#1 body
void sub_140239b00(RawStdFunction* self, const RawStdFunction* other);  // std::function copy ctor
void sub_14044d380(gt::app::W6NetArgVector* v);                         // vector<Arg>::~vector
void sub_1402e47e0(RawString* out, void* vsnprintf_fn, std::uint64_t n, const char* fmt, ...);  // __to_xstring
int sub_1402d8f40(char* buf, std::uint64_t n, const char* fmt, void* va);  // vsnprintf wrapper
}

namespace gt::app {

namespace {

template <typename T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + off);
}

constexpr std::uint64_t kStrMax = 0x7ffffffffffffffeull;

// Inline ~basic_string (the normal-path form of the original).
inline void StrDestroy(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Destroys a temporary string on scope exit (normal path and unwinding).
struct StrGuard {
    RawString* s;
    ~StrGuard() { StrDestroy(s); }
};

inline void StrInitEmpty(RawString* s) {
    s->p = s->buf;
    s->n = 0;
    s->buf[0] = 0;
}

// std::string(std::move(*src)) as inlined by the original.
inline void StrMoveConstruct(RawString* dst, RawString* src) {
    dst->p = dst->buf;
    char* local = src->buf;
    if (src->p != local) {
        dst->p = src->p;
        dst->cap = src->cap;
    } else {
        std::uint32_t cnt = static_cast<std::uint32_t>((src->n + 1) & 0x3f);
        for (std::uint32_t i = 0; i < cnt; ++i) dst->buf[i] = local[i];
    }
    dst->n = src->n;
    src->p = local;
    src->buf[0] = 0;
    src->n = 0;
}

// Inline basic_string::_M_construct<true>(src, n): copies n+1 bytes (with NUL).
inline void StrConstructInline(RawString* s, const char* src, std::uint64_t n) {
    s->p = s->buf;
    std::uint64_t len = n;
    char* p = s->buf;
    if (len > 0xf) {
        p = sub_140ad2550(s, &len, 0);
        s->p = p;
        s->cap = len;
    }
    std::uint64_t out = len;
    if (len == 0) {
        p[0] = src[0];
    } else if (len + 1 == 0) {
        out = ~0ull;
    } else {
        memcpy(p, src, len + 1);
    }
    s->n = out;
}

constexpr char kDigits[201] =
    "0001020304050607080910111213141516171819"
    "2021222324252627282930313233343536373839"
    "4041424344454647484950515253545556575859"
    "6061626364656667686970717273747576777879"
    "8081828384858687888990919293949596979899";

// std::to_string(int) (libstdc++ __resize_and_overwrite form). `out` must be
// guarded by the caller right after StrInitEmpty (reserve may throw).
inline void ToStringIntBody(RawString* out, std::int32_t value) {
    std::uint32_t neg = static_cast<std::uint32_t>(value) >> 31;
    std::uint32_t uval = neg != 0 ? 0u - static_cast<std::uint32_t>(value)
                                  : static_cast<std::uint32_t>(value);
    std::uint32_t len;
    {
        std::uint32_t v = uval;
        std::uint32_t n = 1;
        for (;;) {
            if (v <= 9) { len = n; break; }
            if (v <= 0x63) { len = n + 1; break; }
            if (v <= 0x3e7) { len = n + 2; break; }
            if (v <= 0x270f) { len = n + 3; break; }
            v /= 10000u;
            n += 4;
        }
    }
    std::uint64_t total = static_cast<std::uint64_t>(len + neg);
    sub_140ad2260(out, total);
    char* first = out->p;
    first[0] = 0x2d;  // '-'
    first += neg;
    std::uint32_t val = uval;
    std::uint32_t pos = len - 1;
    while (val >= 100) {
        std::uint32_t num = (val % 100u) * 2u;
        val /= 100u;
        first[pos] = kDigits[num + 1];
        first[pos - 1] = kDigits[num];
        pos -= 2;
    }
    if (val >= 10) {
        std::uint32_t num = val * 2u;
        first[1] = kDigits[num + 1];
        first[0] = kDigits[num];
    } else {
        first[0] = static_cast<char>(val + 0x30);
    }
    out->p[total] = 0;
    out->n = total;
}

// Event log: std::vector<std::string> at *(0x140d04af0) + 0x20; push_back(copy).
inline void EventLogPush(const RawString* s) {
    std::uint8_t* holder = GB_G(std::uint8_t*, 0x140d04af0);
    RawString* end = F<RawString*>(holder, 0x28);
    if (end == F<RawString*>(holder, 0x30)) {
        sub_14008a470(holder + 0x20, s);
        return;
    }
    end->p = end->buf;
    sub_1400883a0(end, s->p, s->n);
    F<RawString*>(holder, 0x28) = F<RawString*>(holder, 0x28) + 1;
}

// prefix + std::to_string(value) pushed into the event log.
inline void LogPrefixedInt(const char* prefix, std::uint64_t prefix_len, std::int32_t value) {
    RawString num;
    StrInitEmpty(&num);
    StrGuard g_num{&num};
    ToStringIntBody(&num, value);
    RawString* r = sub_140acf670(&num, 0, 0, prefix, prefix_len);
    RawString line;
    StrMoveConstruct(&line, r);
    StrGuard g_line{&line};
    EventLogPush(&line);
}

// boost::function functor_manager for an empty, locally stored lambda.
inline void BoostManagerEmpty(void* in, void* out, std::uint32_t op, const void* ti) {
    if (op != 4) {
        if (op <= 2) return;  // clone / move / destroy: nothing to do
        if (op == 3) {
            std::uint8_t eq = sub_140a847f0(*static_cast<void**>(out), ti);
            *static_cast<void**>(out) = eq != 0 ? in : nullptr;
            return;
        }
    }
    *static_cast<const void**>(out) = ti;
    F<std::uint16_t>(out, 0x8) = 0;
}

// Deletes a freshly allocated block when the following construction throws.
struct NewGuard {
    void* p;
    std::uint64_t size;
    bool armed;
    ~NewGuard() {
        if (armed) sub_140af1ff0(p, size);
    }
};

// std::function copy constructor (inlined form): zero, clone via manager op 2,
// then copy manager and invoker.  On a throw from the clone, ~_Function_base.
inline void StdFunctionCopy(RawStdFunction* dst, const RawStdFunction* src) {
    gt::enet::StdFunctionManager m = src->manager;
    dst->manager = nullptr;
    dst->invoker = nullptr;
    dst->storage[0] = 0;
    dst->storage[1] = 0;
    if (m == nullptr) return;
    struct Guard {
        RawStdFunction* f;
        bool armed;
        ~Guard() {
            if (armed && f->manager != nullptr) f->manager(f, f, 3);
        }
    } g{dst, true};
    m(dst, src, 2);
    dst->manager = src->manager;
    dst->invoker = src->invoker;
    g.armed = false;
}

using IntInvoker1 = std::uint64_t (*)(RawStdFunction* fn, std::int32_t* x);
using IntInvoker2 = std::uint64_t (*)(RawStdFunction* fn, std::int32_t* x, void* a);
using IntInvoker3 = std::uint64_t (*)(RawStdFunction* fn, std::int32_t* x, void* a, void* b);

// Common body of the "rpc|<Name>|<int>" invokers: the lambda captures a pointer
// to a std::function and forwards (int, arg) to it after logging.
inline std::uint64_t LogAndForward2(void** functor, std::int32_t* xp, void* a3, const char* prefix,
                                    std::uint64_t prefix_len) {
    std::int32_t x = *xp;
    RawStdFunction* cb = static_cast<RawStdFunction*>(*functor);
    LogPrefixedInt(prefix, prefix_len, x);
    std::uint64_t ret = 0;
    if (cb->manager != nullptr) {
        std::int32_t arg = x;
        ret = reinterpret_cast<IntInvoker2>(cb->invoker)(cb, &arg, a3);
    }
    return ret;
}

}  // namespace

// 0x14044ccd0: std::function _M_invoke: lambda body sub_140435760(bool(*a), b).
std::uint64_t VerifyW6_Invoke_14044ccd0(void* /*functor*/, const std::uint8_t* a, void* b) {
    return sub_140435760(*a, b);
}

// 0x14044cce0: _M_manager of App::VerifyW6VariantNetwork()::{lambda(void)#6}
// (heap-stored, captures a std::function; typeinfo 0x140c55750).
std::int64_t VerifyW6VariantNetwork_Lambda6_Manager(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(std::uint8_t, 0x140c55750);
        return 0;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        const RawStdFunction* from = static_cast<const RawStdFunction*>(*src);
        RawStdFunction* p = static_cast<RawStdFunction*>(sub_140af2030(0x20));
        NewGuard g{p, 0x20, true};
        sub_140239b00(p, from);
        g.armed = false;
        *dest = p;
    } else if (op == 3) {
        RawStdFunction* p = static_cast<RawStdFunction*>(*dest);
        if (p != nullptr) {
            if (p->manager != nullptr) p->manager(p, p, 3);
            sub_140af1ff0(p, 0x20);
        }
    }
    return 0;
}

// 0x14044cdb0: boost::function manager, {lambda(int,std::string const&,int,bool)#1} (ti 0x140c556d0).
void VerifyW6VariantNetwork_IntStrIntBool1_Manager(void* in, void* out, std::uint32_t op) {
    BoostManagerEmpty(in, out, op, GB_GP(std::uint8_t, 0x140c556d0));
}
// 0x14044ce20: boost::function manager, {lambda(int,std::string const&)#1} (ti 0x140c556c0).
void VerifyW6VariantNetwork_IntStr1_Manager(void* in, void* out, std::uint32_t op) {
    BoostManagerEmpty(in, out, op, GB_GP(std::uint8_t, 0x140c556c0));
}
// 0x14044ce90: boost::function manager, {lambda(std::string const&)#2} (ti 0x140c556b0).
void VerifyW6VariantNetwork_Str2_Manager(void* in, void* out, std::uint32_t op) {
    BoostManagerEmpty(in, out, op, GB_GP(std::uint8_t, 0x140c556b0));
}
// 0x14044cf00: boost::function manager, {lambda(std::string const&)#3} (ti 0x140c556a0).
void VerifyW6VariantNetwork_Str3_Manager(void* in, void* out, std::uint32_t op) {
    BoostManagerEmpty(in, out, op, GB_GP(std::uint8_t, 0x140c556a0));
}
// 0x14044cf70: boost::function manager, {lambda(std::string const&)#4} (ti 0x140c55690).
void VerifyW6VariantNetwork_Str4_Manager(void* in, void* out, std::uint32_t op) {
    BoostManagerEmpty(in, out, op, GB_GP(std::uint8_t, 0x140c55690));
}
// 0x14044cfe0: boost::function manager, {lambda(std::string const&)#5} (ti 0x140c55680).
void VerifyW6VariantNetwork_Str5_Manager(void* in, void* out, std::uint32_t op) {
    BoostManagerEmpty(in, out, op, GB_GP(std::uint8_t, 0x140c55680));
}
// 0x14044d050: boost::function manager, {lambda(float,unsigned int)#1} (ti 0x140c55670).
void VerifyW6VariantNetwork_FloatUint1_Manager(void* in, void* out, std::uint32_t op) {
    BoostManagerEmpty(in, out, op, GB_GP(std::uint8_t, 0x140c55670));
}
// 0x14044d0c0: boost::function manager, {lambda(void)#1} (ti 0x140c55660).
void VerifyW6VariantNetwork_Void1_Manager(void* in, void* out, std::uint32_t op) {
    BoostManagerEmpty(in, out, op, GB_GP(std::uint8_t, 0x140c55660));
}
// 0x14044d130: boost::function manager, {lambda(int,bool)#1} (ti 0x140c55650).
void VerifyW6VariantNetwork_IntBool1_Manager(void* in, void* out, std::uint32_t op) {
    BoostManagerEmpty(in, out, op, GB_GP(std::uint8_t, 0x140c55650));
}
// 0x14044d1a0: boost::function manager,
// {lambda(unsigned int,float,float,float,float)#1} (ti 0x140c55640).
void VerifyW6VariantNetwork_Uint4Float1_Manager(void* in, void* out, std::uint32_t op) {
    BoostManagerEmpty(in, out, op, GB_GP(std::uint8_t, 0x140c55640));
}

// 0x14044d210: boost void_function_obj_invoker4 for
// {lambda(int,std::string const&,int,bool)#1}: tail call into the lambda body.
std::uint64_t VerifyW6VariantNetwork_IntStrIntBool1_Invoke(void* /*buf*/, std::uint32_t a,
                                                          void* str, std::uint32_t b,
                                                          std::uint8_t c) {
    return sub_140434df0(a, str, b, c);
}

// 0x14044d230 / 0x14044d2a0 / 0x14044d310: std::function<...> copy constructors.
void StdFunction_CopyCtor_14044d230(RawStdFunction* dst, const RawStdFunction* src) {
    StdFunctionCopy(dst, src);
}
void StdFunction_CopyCtor_14044d2a0(RawStdFunction* dst, const RawStdFunction* src) {
    StdFunctionCopy(dst, src);
}
void StdFunction_CopyCtor_14044d310(RawStdFunction* dst, const RawStdFunction* src) {
    StdFunctionCopy(dst, src);
}

// 0x14044d380: std::vector<`anonymous namespace'::Arg>::~vector().
void W6NetArgVector_Destroy(W6NetArgVector* v) {
    W6NetArg* end = v->end;
    W6NetArg* it = v->begin;
    if (end != it) {
        do {
            StrDestroy(&it->text_08);
            ++it;
        } while (end != it);
        it = v->begin;
    }
    if (it != nullptr) {
        sub_140af1ff0(it, static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(v->cap) -
                                                     reinterpret_cast<std::uint8_t*>(it)));
    }
}

// 0x14044d3f0: std::vector<Arg>::vector(std::initializer_list<Arg>).
void W6NetArgVector_InitListCtor(W6NetArgVector* v, const W6NetArgInitList* il) {
    const W6NetArg* src = il->data;
    std::uint64_t count = il->count;
    v->cap = nullptr;
    v->begin = nullptr;
    v->end = nullptr;
    if (count > 0x249249249249249ull) sub_140b99a30(GB_GP(const char, 0x140c539f8));
    if (count == 0) {
        v->begin = nullptr;
        v->cap = nullptr;
        v->end = nullptr;
        return;
    }
    std::uint64_t bytes = count * 0x38;
    W6NetArg* storage = static_cast<W6NetArg*>(sub_140af2030(bytes));
    v->end = storage;
    const W6NetArg* src_end = reinterpret_cast<const W6NetArg*>(
        reinterpret_cast<const std::uint8_t*>(src) + bytes);
    v->begin = storage;
    v->cap = reinterpret_cast<W6NetArg*>(reinterpret_cast<std::uint8_t*>(storage) + bytes);
    struct Guard {
        W6NetArgVector* v;
        W6NetArg* first;
        W6NetArg** cur;
        bool armed;
        ~Guard() {
            if (!armed) return;
            for (W6NetArg* e = first; e != *cur; ++e) sub_140acf650(&e->text_08);
            W6NetArg* b = v->begin;
            if (b != nullptr) {
                sub_140af1ff0(b, static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(v->cap) -
                                                            reinterpret_cast<std::uint8_t*>(b)));
            }
        }
    };
    W6NetArg* dst = storage;
    Guard g{v, storage, &dst, true};
    do {
        dst->kind_00 = src->kind_00;
        StrConstructInline(&dst->text_08, src->text_08.p, src->text_08.n);
        dst->value_28 = src->value_28;
        dst->value_30 = src->value_30;
        ++src;
        ++dst;
    } while (src_end != src);
    g.armed = false;
    v->end = dst;
}

// 0x14044d580: _M_manager of App::VerifyW6VariantNetwork()::{lambda(std::string const&)#6}
// ::operator()(std::string const&) const::{lambda(void)#1} (heap, ti 0x140c55970).
std::int64_t VerifyW6VariantNetwork_Str6_Inner1_Manager(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(std::uint8_t, 0x140c55970);
        return 0;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        const W6StrIntCapture* from = static_cast<const W6StrIntCapture*>(*src);
        W6StrIntCapture* p = static_cast<W6StrIntCapture*>(sub_140af2030(0x28));
        NewGuard g{p, 0x28, true};
        p->text_00.p = p->text_00.buf;
        sub_1400883a0(&p->text_00, from->text_00.p, from->text_00.n);
        g.armed = false;
        std::uint32_t v = from->value_20;
        *dest = p;
        p->value_20 = v;
    } else if (op == 3) {
        W6StrIntCapture* p = static_cast<W6StrIntCapture*>(*dest);
        if (p != nullptr) {
            sub_140acf650(&p->text_00);
            sub_140af1ff0(p, 0x28);
        }
    }
    return 0;
}

// 0x14044d650: _M_manager of App::VerifyW6VariantNetwork()::{lambda(std::string const&,int,
// int,std::string const&,std::vector<Arg>,unsigned int,std::string const&,
// std::function<std::string()>)#1}::operator()(...) const::{lambda(void)#1}
// (heap, ti 0x140c55c40).
std::int64_t VerifyW6VariantNetwork_RpcCall1_Inner1_Manager(void** dest, void** src,
                                                            std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(std::uint8_t, 0x140c55c40);
        return 0;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        const W6RpcCallCapture* from = static_cast<const W6RpcCallCapture*>(*src);
        W6RpcCallCapture* p = static_cast<W6RpcCallCapture*>(sub_140af2030(0x48));
        NewGuard g_obj{p, 0x48, true};
        p->value_00 = from->value_00;
        p->value_08 = from->value_08;
        p->text_10.p = p->text_10.buf;
        sub_1400883a0(&p->text_10, from->text_10.p, from->text_10.n);
        struct StrPad {
            RawString* s;
            bool armed;
            ~StrPad() {
                if (armed) sub_140acf650(s);
            }
        } g_str{&p->text_10, true};
        std::uint64_t bytes = static_cast<std::uint64_t>(
            reinterpret_cast<std::uint8_t*>(from->args_30.end) -
            reinterpret_cast<std::uint8_t*>(from->args_30.begin));
        p->args_30.cap = nullptr;
        p->args_30.begin = nullptr;
        p->args_30.end = nullptr;
        W6NetArg* storage = nullptr;
        if (bytes != 0) storage = static_cast<W6NetArg*>(sub_140af2030(bytes));
        p->args_30.begin = storage;
        p->args_30.end = storage;
        p->args_30.cap =
            reinterpret_cast<W6NetArg*>(reinterpret_cast<std::uint8_t*>(storage) + bytes);
        W6NetArg* s_end = from->args_30.end;
        W6NetArg* s = from->args_30.begin;
        W6NetArg* d = storage;
        struct VecPad {
            W6RpcCallCapture* obj;
            W6NetArg* first;
            W6NetArg** cur;
            bool armed;
            ~VecPad() {
                if (!armed) return;
                for (W6NetArg* e = first; e != *cur; ++e) sub_140acf650(&e->text_08);
                W6NetArg* b = obj->args_30.begin;
                if (b != nullptr) {
                    sub_140af1ff0(b, static_cast<std::uint64_t>(
                                         reinterpret_cast<std::uint8_t*>(obj->args_30.cap) -
                                         reinterpret_cast<std::uint8_t*>(b)));
                }
            }
        } g_vec{p, storage, &d, true};
        for (; s_end != s; ++s) {
            d->kind_00 = s->kind_00;
            d->text_08.p = d->text_08.buf;
            sub_1400883a0(&d->text_08, s->text_08.p, s->text_08.n);
            d->value_28 = s->value_28;
            d->value_30 = s->value_30;
            ++d;
        }
        g_vec.armed = false;
        g_str.armed = false;
        g_obj.armed = false;
        p->args_30.end = d;
        *dest = p;
    } else if (op == 3) {
        W6RpcCallCapture* p = static_cast<W6RpcCallCapture*>(*dest);
        if (p != nullptr) {
            sub_14044d380(&p->args_30);
            sub_140acf650(&p->text_10);
            sub_140af1ff0(p, 0x48);
        }
    }
    return 0;
}

// 0x14044d840: std::function invoker (float): log "pinchMod|" + std::to_string(*v).
void VerifyW6_Invoke_PinchMod(void* /*functor*/, const float* v) {
    RawString num;
    sub_1402e47e0(&num, reinterpret_cast<void*>(&sub_1402d8f40), 0x3a,
                  GB_GP(const char, 0x140c53a29), static_cast<double>(*v));
    StrGuard g_num{&num};
    RawString* r = sub_140acf670(&num, 0, 0, GB_GP(const char, 0x140c53a2c), 9);
    RawString line;
    StrMoveConstruct(&line, r);
    StrGuard g_line{&line};
    EventLogPush(&line);
}

// 0x14044d9b0: std::function invoker (int): log "iapConfirmed|" + std::to_string(*v).
void VerifyW6_Invoke_IapConfirmed(void* /*functor*/, const std::int32_t* v) {
    LogPrefixedInt(GB_GP(const char, 0x140c53a36), 0xd, *v);
}

// 0x14044dd80: std::function invoker: log ("rpc|" + name + "|") + std::to_string(x),
// then forward (x, name, a4) to the captured std::function.
std::uint64_t VerifyW6_Invoke_Rpc(void** functor, std::int32_t* xp, RawString* name, void* a4) {
    std::int32_t x = *xp;
    RawStdFunction* cb = static_cast<RawStdFunction*>(*functor);
    {
        RawString num;
        StrInitEmpty(&num);
        StrGuard g_num{&num};
        ToStringIntBody(&num, x);

        std::uint64_t name_len = name->n;
        const char* name_p = name->p;
        RawString s1;
        StrInitEmpty(&s1);
        StrGuard g_s1{&s1};
        sub_140ad2260(&s1, name_len + 4);
        if (kStrMax - s1.n < 4) sub_140b99a30(GB_GP(const char, 0x140c539b3));
        sub_140ad2390(&s1, GB_GP(const char, 0x140c539d9), 4);  // "rpc|"
        if (kStrMax - s1.n < name_len) sub_140b99a30(GB_GP(const char, 0x140c539b3));
        sub_140ad2390(&s1, name_p, name_len);
        if (s1.n == kStrMax) sub_140b99a30(GB_GP(const char, 0x140c539b3));
        RawString* r = sub_140ad2390(&s1, GB_GP(const char, 0x140c539de), 1);  // "|"

        RawString s2;
        StrMoveConstruct(&s2, r);
        StrGuard g_s2{&s2};

        // operator+(std::string&& lhs = s2, std::string&& rhs = num)
        std::uint64_t size = s2.n + num.n;
        bool use_insert;
        if (s2.p == s2.buf) {
            use_insert = size > 0xf && num.p != num.buf && num.cap >= size;
        } else {
            use_insert = s2.cap < size && num.p != num.buf && num.cap >= size;
        }
        RawString* r2;
        if (use_insert) {
            r2 = sub_140acf670(&num, 0, 0, s2.p, s2.n);
        } else {
            if (kStrMax - s2.n < num.n) sub_140b99a30(GB_GP(const char, 0x140c539b3));
            r2 = sub_140ad2390(&s2, num.p, num.n);
        }
        RawString line;
        StrMoveConstruct(&line, r2);
        StrGuard g_line{&line};
        EventLogPush(&line);
    }
    std::uint64_t ret = 0;
    if (cb->manager != nullptr) {
        std::int32_t arg = x;
        ret = reinterpret_cast<IntInvoker3>(cb->invoker)(cb, &arg, name, a4);
    }
    return ret;
}

// 0x14044e490: log "rpc|OnChangeSkin|" + to_string(x), forward (x, a3).
std::uint64_t VerifyW6_Invoke_OnChangeSkin(void** functor, std::int32_t* xp, void* a3) {
    return LogAndForward2(functor, xp, a3, GB_GP(const char, 0x140c53a44), 0x11);
}

// 0x14044e890: log "rpc|OnSetPos|" + to_string(x), forward (x, a3).
std::uint64_t VerifyW6_Invoke_OnSetPos(void** functor, std::int32_t* xp, void* a3) {
    return LogAndForward2(functor, xp, a3, GB_GP(const char, 0x140c5399d), 0xd);
}

// 0x14044ec90: log "rpc|SetRespawnPos|" + to_string(x), forward (x, a3).
std::uint64_t VerifyW6_Invoke_SetRespawnPos(void** functor, std::int32_t* xp, void* a3) {
    return LogAndForward2(functor, xp, a3, GB_GP(const char, 0x140c53a56), 0x12);
}

// 0x14044f090: log "rpc|OnSetFreezeState|" + to_string(x), forward (x, a3).
std::uint64_t VerifyW6_Invoke_OnSetFreezeState(void** functor, std::int32_t* xp, void* a3) {
    return LogAndForward2(functor, xp, a3, GB_GP(const char, 0x140c53a69), 0x15);
}

// 0x14044f490: log "rpc|OnKilled|" + to_string(x), forward (x).
std::uint64_t VerifyW6_Invoke_OnKilled(void** functor, std::int32_t* xp) {
    std::int32_t x = *xp;
    RawStdFunction* cb = static_cast<RawStdFunction*>(*functor);
    LogPrefixedInt(GB_GP(const char, 0x140c53a7f), 0xd, x);
    std::uint64_t ret = 0;
    if (cb->manager != nullptr) {
        std::int32_t arg = x;
        ret = reinterpret_cast<IntInvoker1>(cb->invoker)(cb, &arg);
    }
    return ret;
}

// 0x14044f890: log "rpc|OnSetClothing|" + to_string(x), forward (x, a3).
std::uint64_t VerifyW6_Invoke_OnSetClothing(void** functor, std::int32_t* xp, void* a3) {
    return LogAndForward2(functor, xp, a3, GB_GP(const char, 0x140c53a8d), 0x12);
}

}  // namespace gt::app

GB_HOOK(0x14044ccd0, gt::app::VerifyW6_Invoke_14044ccd0)
GB_HOOK(0x14044cce0, gt::app::VerifyW6VariantNetwork_Lambda6_Manager)
GB_HOOK(0x14044cdb0, gt::app::VerifyW6VariantNetwork_IntStrIntBool1_Manager)
GB_HOOK(0x14044ce20, gt::app::VerifyW6VariantNetwork_IntStr1_Manager)
GB_HOOK(0x14044ce90, gt::app::VerifyW6VariantNetwork_Str2_Manager)
GB_HOOK(0x14044cf00, gt::app::VerifyW6VariantNetwork_Str3_Manager)
GB_HOOK(0x14044cf70, gt::app::VerifyW6VariantNetwork_Str4_Manager)
GB_HOOK(0x14044cfe0, gt::app::VerifyW6VariantNetwork_Str5_Manager)
GB_HOOK(0x14044d050, gt::app::VerifyW6VariantNetwork_FloatUint1_Manager)
GB_HOOK(0x14044d0c0, gt::app::VerifyW6VariantNetwork_Void1_Manager)
GB_HOOK(0x14044d130, gt::app::VerifyW6VariantNetwork_IntBool1_Manager)
GB_HOOK(0x14044d1a0, gt::app::VerifyW6VariantNetwork_Uint4Float1_Manager)
GB_HOOK(0x14044d210, gt::app::VerifyW6VariantNetwork_IntStrIntBool1_Invoke)
GB_HOOK(0x14044d230, gt::app::StdFunction_CopyCtor_14044d230)
GB_HOOK(0x14044d2a0, gt::app::StdFunction_CopyCtor_14044d2a0)
GB_HOOK(0x14044d310, gt::app::StdFunction_CopyCtor_14044d310)
GB_HOOK(0x14044d380, gt::app::W6NetArgVector_Destroy)
GB_HOOK(0x14044d3f0, gt::app::W6NetArgVector_InitListCtor)
GB_HOOK(0x14044d580, gt::app::VerifyW6VariantNetwork_Str6_Inner1_Manager)
GB_HOOK(0x14044d650, gt::app::VerifyW6VariantNetwork_RpcCall1_Inner1_Manager)
GB_HOOK(0x14044d840, gt::app::VerifyW6_Invoke_PinchMod)
GB_HOOK(0x14044d9b0, gt::app::VerifyW6_Invoke_IapConfirmed)
GB_HOOK(0x14044dd80, gt::app::VerifyW6_Invoke_Rpc)
GB_HOOK(0x14044e490, gt::app::VerifyW6_Invoke_OnChangeSkin)
GB_HOOK(0x14044e890, gt::app::VerifyW6_Invoke_OnSetPos)
GB_HOOK(0x14044ec90, gt::app::VerifyW6_Invoke_SetRespawnPos)
GB_HOOK(0x14044f090, gt::app::VerifyW6_Invoke_OnSetFreezeState)
GB_HOOK(0x14044f490, gt::app::VerifyW6_Invoke_OnKilled)
GB_HOOK(0x14044f890, gt::app::VerifyW6_Invoke_OnSetClothing)
