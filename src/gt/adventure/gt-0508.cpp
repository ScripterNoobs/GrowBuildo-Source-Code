// Batch gt-0508 (index 507): gt-app functions at 0x14088bf60..0x14088d870
// (adventure / minigames / events, world / tiles / rendering).  Translated from
// rebuild-asm/text/chunks/140881c70.asm and the ida-full Hex-Rays output.
//
// The functions take a context object `ctx` that holds many std::function
// members (libstdc++ layout: 16 bytes storage, +0x10 _M_manager, +0x18
// _M_invoker).  A call to std::function F at ctx+off is
//   if (*(ctx+off+0x10) == 0) std::__throw_bad_function_call();
//   (*(ctx+off+0x18))(ctx+off, &args...)
// This pass converts the three small leaf bodies; the large bodies are listed
// as skipped in work/manifest/batch_507.json.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
[[noreturn]] void sub_140b99cb0();                                       // std::__throw_bad_function_call
void* sub_140af2120(std::uint64_t size);                                 // __cxa_allocate_exception
void sub_140af2410(void* exc);                                           // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);     // __cxa_throw
void sub_140ac6080(void* exc, const char* what);                         // exception ctor (const char*)
void sub_140ac61e0(void* exc);                                           // exception dtor
}

namespace gt::adventure {

namespace {

template <typename T>
inline T& F(void* base, std::size_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

// std::function at ctx+off: check _M_manager (+0x10), return _M_invoker (+0x18)
template <typename Sig>
inline Sig* Invoker(void* ctx, std::size_t off) {
    if (F<void*>(ctx, off + 0x10) == nullptr) sub_140b99cb0();
    return F<Sig*>(ctx, off + 0x18);
}

inline bool HasManager(void* ctx, std::size_t off) {
    return F<void*>(ctx, off + 0x10) != nullptr;
}

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// throw <exception type, typeinfo pointer read from 0x140d06aa0>(msg)
[[noreturn]] void ThrowError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140ac6080(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

}  // namespace

// 0x14088c4d0: index = (uint8)index_lo + self->u32[0x70]; table = ctx.fn@0x120();
// optional notify ctx.fn@0x140(index); returns &table->records[index] (0x118-byte
// records in a vector at table+8), throwing on a negative/out-of-range index.
void* sub_14088c4d0(void* self, std::uint8_t index_lo, void* ctx) {
    using GetTable = void*(void*);
    using Notify = void(void*, std::int32_t*);
    if (!HasManager(ctx, 0x120)) sub_140b99cb0();
    std::uint32_t index = index_lo;
    void* table = F<GetTable*>(ctx, 0x138)(static_cast<char*>(ctx) + 0x120);
    index += F<std::uint32_t>(self, 0x70);
    if (HasManager(ctx, 0x140)) {
        std::int32_t arg = static_cast<std::int32_t>(index);
        F<Notify*>(ctx, 0x158)(static_cast<char*>(ctx) + 0x140, &arg);
    }
    if (static_cast<std::int32_t>(index) >= 0) {
        char* begin = F<char*>(table, 0x8);
        char* end = F<char*>(table, 0x10);
        std::uint64_t count = static_cast<std::uint64_t>(static_cast<std::int64_t>(end - begin) >> 3) *
                              0xaf8af8af8af8af8bull;
        if (static_cast<std::uint64_t>(index) < count) {
            char* rec = begin + static_cast<std::uint64_t>(index) * 0x118;
            if (rec != nullptr) return rec;
        }
    }
    ThrowError("Original pineapple invalid color metadata dereference");
}

// 0x14088c5b0: ctx.fn@0x220(); if the float at *value differs from self+0x1c or
// self+0x20 (NaN counts as different), store it in both and set
// self+0x78 = (float)ctx.fn@0x60() / k + same.
void sub_14088c5b0(void* self, const float* value, void* ctx) {
    using Fn0 = void(void*);
    using FnI = std::int32_t(void*);
    if (HasManager(ctx, 0x220)) F<Fn0*>(ctx, 0x238)(static_cast<char*>(ctx) + 0x220);
    float v = *value;
    if (v != F<float>(self, 0x1c) || v != F<float>(self, 0x20)) {
        F<float>(self, 0x1c) = v;
        F<std::uint32_t>(self, 0x20) = *reinterpret_cast<const std::uint32_t*>(value);
        std::int32_t ms = Invoker<FnI>(ctx, 0x60)(static_cast<char*>(ctx) + 0x60);
        float t = static_cast<float>(ms) / GB_G(const float, 0x140cc8600);
        F<float>(self, 0x78) = t + t;
    }
}

namespace {
// argument record built on the stack by 0x14088d7b0 (rsp+0x20..0x5c)
struct D7b0Args {
    std::uint64_t q_00;     // a7
    std::uint32_t u_08;     // a8
    std::uint32_t u_0c;     // a9
    std::uint32_t f_10[4];  // {*a1, *a2, *a3, *a3}
    std::uint32_t one_20;   // 1
    std::uint32_t u_24;     // a10
    std::uint32_t f_28[2];  // {*a4, *a1}
    std::uint32_t f_30;     // *a2
    std::uint32_t flag_34;  // *a5 != 0
    std::uint32_t zero_38;  // 0
    std::uint32_t unset_3c;
};
static_assert(offsetof(D7b0Args, one_20) == 0x20);
static_assert(offsetof(D7b0Args, flag_34) == 0x34);
static_assert(offsetof(D7b0Args, zero_38) == 0x38);
}  // namespace

// 0x14088d7b0: builds an argument record from four float pointers, a bool
// pointer and four scalars and passes it to ctx.fn@0x1b0.
std::uint64_t sub_14088d7b0(const std::uint32_t* a1, const std::uint32_t* a2, const std::uint32_t* a3,
                            const std::uint32_t* a4, const std::uint8_t* a5, void* ctx, std::uint64_t a7,
                            std::uint32_t a8, std::uint32_t a9, std::uint32_t a10) {
    using Fn = std::uint64_t(void*, D7b0Args*);
    D7b0Args r;
    std::uint32_t x2 = *a2;
    std::uint32_t x1 = *a1;
    std::uint32_t x3 = *a3;
    r.u_24 = a10;
    r.q_00 = a7;
    r.u_08 = a8;
    bool nz = *a5 != 0;
    std::uint32_t x4 = *a4;
    r.one_20 = 1;
    r.f_10[0] = x1;
    r.f_10[1] = x2;
    r.f_10[2] = x3;
    r.f_10[3] = x3;
    r.zero_38 = 0;
    r.u_0c = a9;
    r.flag_34 = nz ? 1u : 0u;
    r.f_28[0] = x4;
    r.f_28[1] = x1;
    r.f_30 = x2;
    return Invoker<Fn>(ctx, 0x1b0)(static_cast<char*>(ctx) + 0x1b0, &r);
}

}  // namespace gt::adventure

GB_HOOK(0x14088c4d0, gt::adventure::sub_14088c4d0)
GB_HOOK(0x14088c5b0, gt::adventure::sub_14088c5b0)
GB_HOOK(0x14088d7b0, gt::adventure::sub_14088d7b0)
