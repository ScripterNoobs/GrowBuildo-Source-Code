// Batch gt-0331 (index 330): gt-app functions at 0x140511c80 .. 0x140517c30.
//
// Pre-conversion pass. Translated from rebuild-asm/text/chunks/14050d910.asm
// (asm_line 3436 .. 8073) and the ida-full Hex-Rays output.
//
// The batch is native test-harness code (typeinfo of
// gt::(anonymous namespace)::Fixture::Fixture()::{lambda(std::string const&)#1}
// at 0x140c75350, "native laser FullTileUpdate rejected" at 0x140c731b8):
// string concatenation helpers, the expectation check that bumps the counter
// at 0x140defd30 and throws std::runtime_error(msg), std::vector growth paths
// (12- and 40-byte elements), a fixture-state constructor, a boost::function
// manager, and accessors of the application singleton (*[0x140d04b70],
// 0x115f0 bytes, ctor sub_1400111d0).
//
// Exceptions go through the original runtime; the landing pads (string
// dispose, vector storage free, singleton delete, exception free) are
// reproduced with RAII guards in the original order.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_330_types.hpp"

using gt::testharness::b330::Blk16;
using gt::testharness::b330::Elem12;
using gt::testharness::b330::Elem40;
using gt::testharness::b330::RawStr;
using gt::testharness::b330::RawVec;
using gt::testharness::b330::SharedFunctor;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                   // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                           // operator delete(void*, size_t)
void* sub_1409e1470(void* dst, const void* src, std::uint64_t n) __asm__("memcpy");  // memcpy (CRT import thunk 0x1409e1470)
RawStr* sub_140ad2390(RawStr* s, const char* src, std::uint64_t n);        // string::_M_append
char* sub_140ad2550(RawStr* s, std::uint64_t* cap, std::uint64_t old_cap); // string::_M_create
void sub_140acf650(RawStr* s);                                             // string::_M_dispose
[[noreturn]] void sub_140b99a30(const char* what);                         // std::__throw_length_error
void* sub_140af2120(std::uint64_t size);                                   // __cxa_allocate_exception
void sub_140af2410(void* e);                                               // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void* dtor);         // __cxa_throw
void sub_140abd5c0(void* e, const char* what);                             // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* e);                                               // std::runtime_error::~runtime_error
bool sub_140a847f0(const void* self, const void* other);                   // std::type_info::operator==
void sub_1400057b0(void* ctrl);                                            // _Sp_counted_base::_M_release

// game
RawStr* sub_14030a6a0(RawStr* out);  // returns a std::string by value
std::uint64_t sub_14008a470(RawVec* vec, const RawStr* s);  // vector<string>::_M_realloc_append
std::uint64_t sub_140088ca0(void* sig, void* arg);
std::uint64_t sub_140511b30(RawVec* vec, const void* first, const void* last, std::uint64_t n);
void sub_140512570(RawVec* vec, const Elem40* value);  // this file
void sub_1403a68f0(void* self);
void sub_1404a7190(void* p);
std::uint64_t sub_1402b39b0(void* p);
void sub_1400111d0(void* app);
void sub_1405d1960(void* p);
void sub_1405d8400(void* p);
void* sub_140008d50();
std::uint64_t sub_14039c890(void* p);
}

namespace gt::testharness {
namespace {

// Disposes a std::string temporary when an exception leaves the scope
// (original landing pad: string::_M_dispose, _Unwind_Resume).
struct StrDisposeGuard {
    RawStr* s;
    ~StrDisposeGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

// Frees a vector's storage when its range constructor throws.
struct VecStorageGuard {
    RawVec* v;
    ~VecStorageGuard() {
        if (v != nullptr && v->begin != nullptr)
            sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
    }
};

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

struct AppDeleteGuard {
    void* p;
    ~AppDeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, 0x115f0);
    }
};

struct FixtureStateGuard {
    void* self;
    ~FixtureStateGuard() {
        if (self != nullptr) sub_1403a68f0(self);
    }
};

// Move-construct *dst from the rvalue string *src (inline libstdc++ code).
inline void MoveConstruct(RawStr* dst, RawStr* src) {
    dst->p = dst->buf;
    std::uint64_t len;
    if (src->p != src->buf) {
        dst->p = src->p;
        dst->cap = src->cap;
        len = src->len;
    } else {
        len = src->len;
        __builtin_memcpy(dst->buf, src->buf, static_cast<std::uint32_t>(len + 1));
        len = src->len;
    }
    dst->len = len;
    src->p = src->buf;
    src->buf[0] = 0;
    src->len = 0;
}

// Shared body of 0x140511c80 / 0x140511ed0:
//   return sub_14030a6a0() + *suffix;
RawStr* ConcatWithBase(RawStr* result, const RawStr* suffix) {
    RawStr tmp;
    sub_14030a6a0(&tmp);
    {
        StrDisposeGuard g{&tmp};
        const std::uint64_t n = suffix->len;
        if (0x7ffffffffffffffeull - tmp.len < n)
            sub_140b99a30(GB_GP(const char, 0x140c73171));  // "basic_string::append"
        RawStr* r = sub_140ad2390(&tmp, suffix->p, n);
        g.s = nullptr;
        MoveConstruct(result, r);
    }
    if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, tmp.cap + 1);
    return result;
}

inline void* App() {
    void** slot = GB_G(void**, 0x140d04b70);
    return *slot;
}

}  // namespace

// 0x140511c80: std::string by value (hidden result in rcx); rdx unused.
RawStr* ConcatBasePath_140511c80(RawStr* result, void* /*unused*/, const RawStr* suffix) {
    return ConcatWithBase(result, suffix);
}

// 0x140511ed0: identical second instance.
RawStr* ConcatBasePath_140511ed0(RawStr* result, void* /*unused*/, const RawStr* suffix) {
    return ConcatWithBase(result, suffix);
}

// 0x140512120: expectation check. Bumps the check counter, throws
// std::runtime_error(msg) when the condition is false.
void Expect_140512120(bool ok, const char* msg) {
    GB_G(std::int32_t, 0x140defd30) += 1;
    if (ok) return;
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140abd5c0(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// 0x140512210: lambda capturing a std::vector<std::string>* : push_back(str)
// (copy-construct in place, or _M_realloc_append when full).
std::uint64_t PushBackString_140512210(RawVec* const* closure, const RawStr* str) {
    RawVec* vec = *closure;
    RawStr* d = reinterpret_cast<RawStr*>(vec->end);
    if (vec->end == vec->cap) {
        return sub_14008a470(vec, str);  // tail call
    }
    std::uint64_t len = str->len;
    char* dst = d->buf;
    d->p = dst;
    const char* src = str->p;
    std::uint64_t n;
    if (len <= 0xf) {
        n = len + 1;
        if (len == 0) {
            *dst = *src;
            d->len = len;
            vec->end += 0x20;
            return len;
        }
    } else {
        dst = sub_140ad2550(d, &len, 0);
        d->p = dst;
        d->cap = len;
        if (len == 0) {
            *dst = *src;
            d->len = len;
            vec->end += 0x20;
            return len;
        }
        n = len + 1;
        if (n == 0) {
            d->len = ~0ull;
            vec->end += 0x20;
            return ~0ull;
        }
    }
    sub_1409e1470(dst, src, n);
    d->len = len;
    vec->end += 0x20;
    return len;
}

// 0x140512310: lambda: when the captured object's flag +0x18 is set, set the
// variant at +0xd8 to type 5 / value 1 and fire its signal (+0x118).
std::uint64_t SetVariantTrue_140512310(std::uint8_t* const* closure, std::uint8_t* obj) {
    std::uint8_t* cap = *closure;
    if (cap[0x18] == 0) return reinterpret_cast<std::uint64_t>(cap);
    std::uint8_t* sig = GB_FIELD(std::uint8_t*, obj, 0x118);
    GB_FIELD(std::uint32_t, obj, 0xd8) = 5;
    GB_FIELD(std::uint32_t, obj, 0xe8) = 1;
    if (sig == nullptr) return 0;
    return sub_140088ca0(GB_FIELD(void*, sig, 0x8), obj + 0xd8);
}

// 0x140512360: vector<T (0x220 bytes)> from {ptr, count}.
std::uint64_t VectorFromList_140512360(RawVec* out, const std::uint64_t* list) {
    const std::uint8_t* first = reinterpret_cast<const std::uint8_t*>(list[0]);
    out->begin = nullptr;
    out->end = nullptr;
    const std::uint64_t n = list[1];
    out->cap = nullptr;
    VecStorageGuard g{out};
    std::uint64_t r = sub_140511b30(out, first, first + n * 0x220, n);
    g.v = nullptr;
    return r;
}

// 0x1405123c0: vector<T (0x220 bytes)> from three elements at *src.
std::uint64_t VectorFrom3_1405123c0(RawVec* out, const std::uint64_t* src) {
    const std::uint8_t* first = reinterpret_cast<const std::uint8_t*>(src[0]);
    out->cap = nullptr;
    out->begin = nullptr;
    out->end = nullptr;
    VecStorageGuard g{out};
    std::uint64_t r = sub_140511b30(out, first, first + 0x660, 3);
    g.v = nullptr;
    return r;
}

// 0x140512420: vector<T (0x220 bytes)> from one element at *src.
std::uint64_t VectorFrom1_140512420(RawVec* out, const std::uint64_t* src) {
    const std::uint8_t* first = reinterpret_cast<const std::uint8_t*>(src[0]);
    out->cap = nullptr;
    out->begin = nullptr;
    out->end = nullptr;
    VecStorageGuard g{out};
    std::uint64_t r = sub_140511b30(out, first, first + 0x220, 1);
    g.v = nullptr;
    return r;
}

// 0x140512480: std::vector<Elem12>::_M_realloc_append(const Elem12&).
void ReallocAppend12_140512480(RawVec* vec, const Elem12* value) {
    std::uint8_t* old_begin = vec->begin;
    const std::int64_t bytes = vec->end - old_begin;
    const std::uint64_t size = static_cast<std::uint64_t>(bytes >> 2) * 0xaaaaaaaaaaaaaaabull;
    if (size == 0xaaaaaaaaaaaaaaaull)
        sub_140b99a30(GB_GP(const char, 0x140c7319c));  // "vector::_M_realloc_append"
    std::uint64_t grow = size != 0 ? size : 1;
    std::uint64_t len = grow + size;
    if (len > 0xaaaaaaaaaaaaaaaull) len = 0xaaaaaaaaaaaaaaaull;
    const std::uint64_t alloc = len * 12;
    std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(alloc));
    GB_FIELD(std::uint64_t, p + bytes, 0) = value->q0;
    GB_FIELD(std::uint32_t, p + bytes, 8) = value->d8;
    if (bytes != 0) sub_1409e1470(p, old_begin, static_cast<std::uint64_t>(bytes));
    std::uint8_t* new_end = p + bytes + 12;
    if (old_begin != nullptr)
        sub_140af1ff0(old_begin, static_cast<std::uint64_t>(vec->cap - old_begin));
    vec->begin = p;
    vec->end = new_end;
    vec->cap = p + alloc;
}

// 0x140512560: _M_deallocate of a vector<Elem12>.
void Deallocate12_140512560(void* p, std::uint64_t n) {
    sub_140af1ff0(p, n * 12);
}

// 0x140512570: std::vector<Elem40>::_M_realloc_append(const Elem40&).
void ReallocAppend40_140512570(RawVec* vec, const Elem40* value) {
    std::uint8_t* old_end = vec->end;
    std::uint8_t* old_begin = vec->begin;
    const std::int64_t bytes = old_end - old_begin;
    const std::uint64_t size = static_cast<std::uint64_t>(bytes >> 3) * 0xcccccccccccccccdull;
    if (size == 0x333333333333333ull)
        sub_140b99a30(GB_GP(const char, 0x140c7319c));  // "vector::_M_realloc_append"
    std::uint64_t grow = size != 0 ? size : 1;
    std::uint64_t len = grow + size;
    if (len > 0x333333333333333ull) len = 0x333333333333333ull;
    const std::uint64_t alloc = len * 40;
    std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(alloc));
    *reinterpret_cast<Elem40*>(p + bytes) = *value;
    std::uint8_t* last;
    if (old_begin == old_end) {
        last = p;
    } else {
        const std::uint8_t* s = old_begin;
        std::uint8_t* d = p;
        do {
            *reinterpret_cast<Elem40*>(d) = *reinterpret_cast<const Elem40*>(s);
            s += 40;
            d += 40;
        } while (old_end != s);
        std::uint64_t k = (static_cast<std::uint64_t>((old_end - 40) - old_begin) >> 3) * 0xccccccccccccccdull;
        k &= 0x1fffffffffffffffull;
        last = p + (k * 5 + 5) * 8;
    }
    std::uint8_t* new_end = last + 40;
    if (old_begin != nullptr)
        sub_140af1ff0(old_begin, static_cast<std::uint64_t>(vec->cap - old_begin));
    vec->begin = p;
    vec->end = new_end;
    vec->cap = p + alloc;
}

// 0x1405126f0: constructor of a fixture-state object (layout: opaque, see
// field comments).  Fills scalar/double blocks from .rdata, then appends
// eight 40-byte records {Blk16 a, Blk16 b, u64 index} to the vector at +0x98.
void* FixtureStateInit_1405126f0(std::uint8_t* self, std::uint64_t arg) {
    const Blk16 z{0, 0};
    GB_FIELD(Blk16, self, 0x98) = z;
    GB_FIELD(Blk16, self, 0xd8) = z;
    GB_FIELD(Blk16, self, 0xe8) = z;
    GB_FIELD(Blk16, self, 0xf8) = z;
    GB_FIELD(Blk16, self, 0x108) = z;
    GB_FIELD(Blk16, self, 0x118) = z;
    GB_FIELD(Blk16, self, 0x128) = z;
    GB_FIELD(Blk16, self, 0x148) = z;
    const std::uint64_t d4d0 = GB_G(std::uint64_t, 0x140c754d0);
    GB_FIELD(std::uint8_t*, self, 0xb8) = self + 0xc8;  // std::string at +0xb8
    GB_FIELD(std::uint64_t, self, 0x8) = arg;
    GB_FIELD(Blk16, self, 0x18) = Blk16{d4d0, d4d0};
    GB_FIELD(std::uint64_t, self, 0xa8) = 0;
    GB_FIELD(Blk16, self, 0x28) = GB_G(Blk16, 0x140c754c0);
    GB_FIELD(std::uint8_t, self, 0xb0) = 0;
    GB_FIELD(Blk16, self, 0x38) = GB_G(Blk16, 0x140c754d0);
    GB_FIELD(std::uint8_t, self, 0xc8) = 0;
    GB_FIELD(Blk16, self, 0x48) = GB_G(Blk16, 0x140c754e0);
    GB_FIELD(std::uint64_t, self, 0xc0) = 0;
    GB_FIELD(Blk16, self, 0x58) = GB_G(Blk16, 0x140c754f0);
    GB_FIELD(std::uint64_t, self, 0x138) = 0;
    const Blk16 c500 = GB_G(Blk16, 0x140c75500);
    GB_FIELD(Blk16, self, 0x68) = c500;
    GB_FIELD(std::uint64_t, self, 0x140) = 0x10400000003ull;
    GB_FIELD(std::uint64_t, self, 0x0) = 7;
    GB_FIELD(std::uint64_t, self, 0x10) = 1;
    GB_FIELD(Blk16, self, 0x78) = GB_G(Blk16, 0x140c75510);
    GB_FIELD(Blk16, self, 0x88) = c500;

    RawVec* vec = reinterpret_cast<RawVec*>(self + 0x98);
    const Blk16 c530 = GB_G(Blk16, 0x140c75530);
    // Temporary record on the stack, reused between the slow-path appends.
    Elem40 tmp;
    const Blk16 c520 = GB_G(Blk16, 0x140c75520);
    tmp.q[0] = c520.lo;
    tmp.q[1] = c520.hi;
    tmp.q[2] = c530.lo;
    tmp.q[3] = c530.hi;
    tmp.q[4] = 1;

    FixtureStateGuard guard{self};
    sub_140512570(vec, &tmp);

    static constexpr std::uint64_t kConst[7] = {0x140c75540, 0x140c75550, 0x140c75560, 0x140c75570,
                                                0x140c75580, 0x140c75590, 0x140c755a0};
    std::uint8_t* end = vec->end;
    for (int i = 0; i < 7; ++i) {
        const std::uint64_t index = static_cast<std::uint64_t>(i + 2);
        const Blk16 c = *GB_GP(const Blk16, kConst[i]);
        if (end == vec->cap) {
            if (i == 0) {
                // Only the low qword of the first block is replaced; the rest
                // of the temporary keeps the previous record's bytes.
                tmp.q[4] = index;
                tmp.q[0] = c.lo;
            } else {
                tmp.q[0] = c.lo;
                tmp.q[1] = c.hi;
                tmp.q[4] = index;
                tmp.q[2] = c530.lo;
                tmp.q[3] = c530.hi;
            }
            sub_140512570(vec, &tmp);
            end = vec->end;
        } else {
            Elem40* e = reinterpret_cast<Elem40*>(end);
            e->q[4] = index;
            e->q[0] = c.lo;
            e->q[1] = c.hi;
            e->q[2] = c530.lo;
            e->q[3] = c530.hi;
            end += 40;
            vec->end = end;
        }
    }
    guard.self = nullptr;
    return self;
}

// 0x140512d00: boost::function functor manager of
// gt::(anonymous namespace)::Fixture::Fixture()::{lambda(std::string const&)#1}
// (stored in place: a std::shared_ptr).
void FixtureLambdaManager_140512d00(SharedFunctor* in, void* out, std::uint32_t op) {
    if (op != 4) {
        if (op <= 1) {
            SharedFunctor* o = static_cast<SharedFunctor*>(out);
            const SharedFunctor v = *in;
            *o = v;
            if (v.ctrl != nullptr) {
                if (__atomic_fetch_add(&GB_FIELD(std::int32_t, v.ctrl, 0x8), 1, __ATOMIC_ACQ_REL) ==
                    0x7fffffff)
                    __builtin_trap();  // ud2
            }
            if (op != 1) return;
            std::uint8_t* c = in->ctrl;
            if (c == nullptr) return;
            sub_1400057b0(c);
            return;
        }
        if (op == 2) {
            std::uint8_t* c = static_cast<SharedFunctor*>(out)->ctrl;
            if (c == nullptr) return;
            sub_1400057b0(c);
            return;
        }
        if (op == 3) {
            void** o = static_cast<void**>(out);
            const bool same = sub_140a847f0(*o, GB_GP(const void, 0x140c75350));
            *o = same ? static_cast<void*>(in) : nullptr;
            return;
        }
    }
    void** o = static_cast<void**>(out);
    o[0] = GB_GP(void, 0x140c75350);
    GB_FIELD(std::uint16_t, out, 0x8) = 0;
}

// 0x1405139b0: lambda: sub_1404a7190(**closure[0]); sub_1402b39b0(closure[1]).
std::uint64_t Lambda_1405139b0(void** closure) {
    sub_1404a7190(*static_cast<void**>(closure[0]));
    return sub_1402b39b0(closure[1]);
}

// 0x140517530: pump the application twice, then sub_14039c890(*closure).
std::uint64_t PumpApp_140517530(void** closure) {
    void** slot = GB_G(void**, 0x140d04b70);
    std::uint8_t* app = static_cast<std::uint8_t*>(*slot);
    if (app == nullptr) {
        app = static_cast<std::uint8_t*>(sub_140af2030(0x115f0));
        {
            AppDeleteGuard g{app};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    sub_1405d1960(app + 0x1c0);
    void* q = GB_G(void*, 0x140d04a50);
    sub_1405d8400(q);
    std::uint8_t* app2 = static_cast<std::uint8_t*>(sub_140008d50());
    sub_1405d1960(app2 + 0x1c0);
    sub_1405d8400(q);
    return sub_14039c890(closure[0]);
}

// 0x1405175d0 (noexcept): reset the input-state record at app+0x9b8.
std::uint8_t* ResetInputState_1405175d0() noexcept {
    void** slot = GB_G(void**, 0x140d04b70);
    std::uint8_t* app = static_cast<std::uint8_t*>(*slot);
    if (app == nullptr) {
        app = static_cast<std::uint8_t*>(sub_140af2030(0x115f0));
        {
            AppDeleteGuard g{app};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    std::uint8_t* st = GB_FIELD(std::uint8_t*, app, 0x9b8);
    const float m = GB_G(float, 0x140c75690);  // -1.0f
    GB_FIELD(float, st, 0x4) = m;
    GB_FIELD(float, st, 0x8) = m;
    GB_FIELD(float, st, 0xc) = m;
    GB_FIELD(float, st, 0x10) = m;
    GB_FIELD(std::uint8_t, st, 0x2) = 0;
    GB_FIELD(std::uint16_t, st, 0x0) = 0;
    GB_FIELD(Blk16, st, 0x18) = Blk16{0, 0};
    return st;
}

}  // namespace gt::testharness

GB_HOOK(0x140511c80, gt::testharness::ConcatBasePath_140511c80)
GB_HOOK(0x140511ed0, gt::testharness::ConcatBasePath_140511ed0)
GB_HOOK(0x140512120, gt::testharness::Expect_140512120)
GB_HOOK(0x140512210, gt::testharness::PushBackString_140512210)
GB_HOOK(0x140512310, gt::testharness::SetVariantTrue_140512310)
GB_HOOK(0x140512360, gt::testharness::VectorFromList_140512360)
GB_HOOK(0x1405123c0, gt::testharness::VectorFrom3_1405123c0)
GB_HOOK(0x140512420, gt::testharness::VectorFrom1_140512420)
GB_HOOK(0x140512480, gt::testharness::ReallocAppend12_140512480)
GB_HOOK(0x140512560, gt::testharness::Deallocate12_140512560)
GB_HOOK(0x140512570, gt::testharness::ReallocAppend40_140512570)
GB_HOOK(0x1405126f0, gt::testharness::FixtureStateInit_1405126f0)
GB_HOOK(0x140512d00, gt::testharness::FixtureLambdaManager_140512d00)
GB_HOOK(0x1405139b0, gt::testharness::Lambda_1405139b0)
GB_HOOK(0x140517530, gt::testharness::PumpApp_140517530)
GB_HOOK(0x1405175d0, gt::testharness::ResetInputState_1405175d0)
