// Batch gt-0353 (index 352): std::function / boost::function plumbing of the
// native verification harness lambdas (VerifyNativeHudCards,
// VerifyNativeWorldMenu, VerifyWorldMenuChat, VerifyNativeGemVisibility,
// gt::VerifyClientLuaUINative), plus a std::string-vector push lambda, the
// "OnUpdate" dispatcher 0x140597490 and the copy constructor 0x140597550.
// Translated from out/base.exe disassembly (out/cache/text.dis) cross-checked
// with Hex-Rays; typeinfo names come from the RTTI the managers store.
//
// The six large verification drivers of this batch (0x140590db0 ..
// 0x1405966e0) are not converted here (see the manifest).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_352_types.hpp"

extern "C" {
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");  // memcpy (CRT import thunk)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // basic_string::_M_create
void sub_140acf650(void* str);                                              // basic_string::_M_dispose
void sub_1400883a0(void* str, const char* s, std::uint64_t n);              // string construct from (ptr, len)
void* sub_140af2030(std::uint64_t size);                                    // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size) noexcept;                   // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                    // __cxa_allocate_exception
void sub_140af2410(void* e) noexcept;                                       // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);             // __cxa_throw
void sub_140abd5c0(void* self, const char* msg);                            // std::runtime_error(const char*)
void sub_140abd840(void* self);                                             // ~runtime_error
bool sub_140a847f0(const void* a, const void* b);                           // std::type_info::operator==
void sub_140088ca0(void* sig, void* variant);                               // Variant signal emit
void sub_14008a470(void* vec, const void* str);                             // vector<string>::_M_realloc_append
void sub_140b72fec(void* entry);                                            // ~Entry88
void* sub_140008d50();                                                      // GetApp()
std::uint64_t sub_1405d1960(void* p);
void sub_1405d8400(void* p);
std::uint64_t sub_1405e9590(void* self, void* name);
void sub_1402b1b10(void* p);
}

namespace gt::ui {

namespace {

using gt::b352::BoostFunctionBuffer;
using gt::b352::Entry88;
using gt::b352::RawString;
using gt::b352::Record;
using gt::b352::StringVector;

// Inlined std::string copy construction as emitted by the original
// (copies len+1 bytes including the terminator; length re-read from the
// _M_create in/out variable).
inline void CopyStr(RawString* d, const RawString* s)
{
    std::uint64_t len = s->n;
    char* dp = d->buf;
    d->p = dp;
    const char* sp = s->p;
    std::uint64_t tmp = len;
    if (len > 0xf) {
        dp = sub_140ad2550(d, &tmp, 0);
        d->p = dp;
        d->cap = tmp;
        if (tmp == 0) {
            dp[0] = sp[0];
            d->n = tmp;
            return;
        }
        std::uint64_t n = tmp + 1;
        if (n == 0) {
            d->n = ~0ull;
            return;
        }
        sub_1409e1470(dp, sp, n);
        d->n = tmp;
        return;
    }
    if (len == 0) {
        dp[0] = sp[0];
        d->n = tmp;
        return;
    }
    sub_1409e1470(dp, sp, len + 1);
    d->n = tmp;
}

struct ExcGuard {
    void* e;
    ~ExcGuard()
    {
        if (e != nullptr) sub_140af2410(e);
    }
};

struct StrGuard {
    RawString* s;
    bool armed;
    ~StrGuard()
    {
        if (armed) sub_140acf650(s);
    }
};

// Unwind cleanup of the partially copied vector in 0x140597550: destroy the
// completed elements in order, then free the storage (size from +0xd0-+0xc0).
struct VecGuard {
    Record* r;
    Entry88* first;
    Entry88* cur;
    bool armed;
    ~VecGuard()
    {
        if (!armed) return;
        for (Entry88* e = first; e != cur; ++e) sub_140b72fec(e);
        Entry88* b = r->vec_begin_c0;
        if (b != nullptr)
            sub_140af1ff0(b, static_cast<std::uint64_t>(reinterpret_cast<char*>(r->vec_cap_d0) -
                                                         reinterpret_cast<char*>(b)));
    }
};

// boost::function functor_manager for a functor stored in the small buffer.
// op: 0 clone, 1 move, 2 destroy, 3 check_functor_type, 4 get_functor_type_tag.
inline void BoostManager8(const std::uint64_t* in, BoostFunctionBuffer* out, std::uint32_t op,
                          const void* ti)
{
    if (op != 4) {
        if (op <= 1) {
            out->ptr_00 = reinterpret_cast<const void*>(*in);
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            bool eq = sub_140a847f0(out->ptr_00, ti);
            out->ptr_00 = eq ? static_cast<const void*>(in) : nullptr;
            return;
        }
    }
    out->ptr_00 = ti;
    GB_FIELD(std::uint16_t, out, 0x8) = 0;
}

}  // namespace

// std::function manager: VerifyNativeHudCards()::{lambda(unsigned, WorldUIRect const&, unsigned)#1}
// (16-byte functor stored locally).
bool sub_140596e20(std::uint64_t* dest, const std::uint64_t* src, std::int32_t op)
{
    if (op == 0) {
        *reinterpret_cast<const void**>(dest) = GB_GP(const void, 0x140c878f8);
        return false;
    }
    if (op == 1) {
        *reinterpret_cast<const void**>(dest) = src;
    } else if (op == 2) {
        dest[0] = src[0];
        dest[1] = src[1];
    }
    return false;
}

// Lambda invokers: ++(*captured int*).
void sub_140596e60(std::int32_t** functor) { ++**functor; }

// std::function manager: VerifyNativeHudCards()::{lambda()#1} (8-byte functor).
bool sub_140596e70(std::uint64_t* dest, const std::uint64_t* src, std::int32_t op)
{
    if (op == 0) {
        *reinterpret_cast<const void**>(dest) = GB_GP(const void, 0x140c878e8);
        return false;
    }
    if (op == 1) {
        *reinterpret_cast<const void**>(dest) = src;
    } else if (op == 2) {
        dest[0] = src[0];
    }
    return false;
}

void sub_140596eb0(std::int32_t** functor) { ++**functor; }
void sub_140596ec0(std::int32_t** functor) { ++**functor; }
void sub_140596ed0(std::int32_t** functor) { ++**functor; }
void sub_140596ee0(std::int32_t** functor) { ++**functor; }

// Lambda invoker (Variant*): fires the Variant's signal on first use, then
// counts the value (float at +0x10 truncated) 0 -> *cap[0], 1 -> *cap[1].
// layout: Variant +0x00 int32 type, +0x10 data, +0x40 signal holder (+0x08 sig)
void sub_140596ef0(std::int32_t** functor, void* variant)
{
    if (GB_FIELD(std::int32_t, variant, 0x0) == 0) {
        void* holder = GB_FIELD(void*, variant, 0x40);
        GB_FIELD(std::int32_t, variant, 0x0) = 1;
        GB_FIELD(std::int32_t, variant, 0x10) = 0;
        if (holder == nullptr) {
            ++*functor[0];
            return;
        }
        sub_140088ca0(GB_FIELD(void*, holder, 0x8), variant);
    }
    std::int32_t v = static_cast<std::int32_t>(GB_FIELD(float, variant, 0x10));
    if (v == 0) {
        ++*functor[0];
        return;
    }
    if (v == 1) ++*functor[1];
}

// Lambda invoker: native HUD button check (item ID must be 242), stores the
// rect and counts the call.
bool sub_140596f60(void** functor, const std::uint32_t* item_id, const std::uint64_t* rect)
{
    if (*item_id != 0xf2) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            sub_140abd5c0(e, GB_GP(const char, 0x140c859c0));  // "native HUD button supplies the configured item ID"
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
    }
    std::uint64_t* dst = static_cast<std::uint64_t*>(functor[0]);
    dst[0] = rect[0];
    dst[1] = rect[1];
    ++*static_cast<std::int32_t*>(functor[1]);
    return true;
}

// boost::function managers.
// VerifyNativeWorldMenu()::{lambda(std::string const&)#1}
void sub_140596fe0(const std::uint64_t* in, BoostFunctionBuffer* out, std::uint32_t op)
{
    BoostManager8(in, out, op, GB_GP(const void, 0x140c878d8));
}
// VerifyWorldMenuChat()::{lambda(VariantList*)#1}
void sub_140597060(const std::uint64_t* in, BoostFunctionBuffer* out, std::uint32_t op)
{
    BoostManager8(in, out, op, GB_GP(const void, 0x140c878c8));
}
// VerifyWorldMenuChat()::{lambda(VariantList*)#2} (16-byte functor)
void sub_1405970e0(const std::uint64_t* in, BoostFunctionBuffer* out, std::uint32_t op)
{
    const void* ti = GB_GP(const void, 0x140c878b8);
    if (op != 4) {
        if (op <= 1) {
            std::uint64_t* o = reinterpret_cast<std::uint64_t*>(out);
            o[0] = in[0];
            o[1] = in[1];
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            bool eq = sub_140a847f0(out->ptr_00, ti);
            out->ptr_00 = eq ? static_cast<const void*>(in) : nullptr;
            return;
        }
    }
    out->ptr_00 = ti;
    GB_FIELD(std::uint16_t, out, 0x8) = 0;
}
// VerifyNativeGemVisibility()::{lambda(std::string const&)#1}
void sub_140597160(const std::uint64_t* in, BoostFunctionBuffer* out, std::uint32_t op)
{
    BoostManager8(in, out, op, GB_GP(const void, 0x140c878a8));
}
// gt::VerifyClientLuaUINative()::{lambda(VariantList*)#1}
void sub_1405971e0(const std::uint64_t* in, BoostFunctionBuffer* out, std::uint32_t op)
{
    BoostManager8(in, out, op, GB_GP(const void, 0x140c87898));
}
// gt::VerifyClientLuaUINative()::{lambda(Variant*)#1}
void sub_140597260(const std::uint64_t* in, BoostFunctionBuffer* out, std::uint32_t op)
{
    BoostManager8(in, out, op, GB_GP(const void, 0x140c87888));
}
// gt::VerifyClientLuaUINative()::{lambda(Variant*)#2}
void sub_1405972e0(const std::uint64_t* in, BoostFunctionBuffer* out, std::uint32_t op)
{
    BoostManager8(in, out, op, GB_GP(const void, 0x140c87878));
}

// Lambda invoker (std::string const&): captured vector<string>* push_back.
void sub_140597360(StringVector** functor, const RawString* s)
{
    StringVector* v = *functor;
    RawString* d = v->end_08;
    if (d == v->cap_10) {
        sub_14008a470(v, s);
        return;
    }
    CopyStr(d, s);
    v->end_08 = v->end_08 + 1;
}

// Lambda invoker (std::string const&): counts the name "GemTouch".
void sub_140597460(std::int32_t** functor, const RawString* s)
{
    if (s->n != 8) return;
    if (GB_FIELD(std::uint64_t, s->p, 0) != 0x6863756f546d6547ull) return;  // "GemTouch"
    ++**functor;
}

// Runs the two update passes, dispatches "OnUpdate" on `self`, then
// tail-calls 0x1402b1b10(other).
void sub_140597490(void* self, void* other)
{
    void* app = sub_140008d50();
    sub_1405d1960(static_cast<char*>(app) + 0x1c0);
    void* g = GB_G(void*, 0x140d04a50);
    sub_1405d8400(g);
    app = sub_140008d50();
    sub_1405d1960(static_cast<char*>(app) + 0x1c0);
    sub_1405d8400(g);
    RawString name;
    name.p = name.buf;
    GB_FIELD(std::uint64_t, name.buf, 0) = 0x6574616470556e4full;  // "OnUpdate"
    name.buf[8] = 0;
    name.n = 8;
    {
        StrGuard sg{&name, true};
        sub_1405e9590(self, &name);
        sg.armed = false;
    }
    if (name.p != name.buf) sub_140af1ff0(name.p, name.cap + 1);
    sub_1402b1b10(other);
}

// Copy constructor of Record (see batch_352_types.hpp).
void sub_140597550(Record* d, const Record* s)
{
    d->head_00[0] = s->head_00[0];
    d->head_00[1] = s->head_00[1];
    d->s_10.p = d->s_10.buf;
    sub_1400883a0(&d->s_10, s->s_10.p, s->s_10.n);
    StrGuard g10{&d->s_10, true};
    d->s_30.p = d->s_30.buf;
    sub_1400883a0(&d->s_30, s->s_30.p, s->s_30.n);
    StrGuard g30{&d->s_30, true};
    d->flag_50 = s->flag_50;
    d->s_58.p = d->s_58.buf;
    sub_1400883a0(&d->s_58, s->s_58.p, s->s_58.n);
    StrGuard g58{&d->s_58, true};
    d->s_78.p = d->s_78.buf;
    sub_1400883a0(&d->s_78, s->s_78.p, s->s_78.n);
    StrGuard g78{&d->s_78, true};
    d->s_98.p = d->s_98.buf;
    sub_1400883a0(&d->s_98, s->s_98.p, s->s_98.n);
    StrGuard g98{&d->s_98, true};

    std::uint64_t value = s->value_b8;
    std::uint64_t bytes = static_cast<std::uint64_t>(reinterpret_cast<const char*>(s->vec_end_c8) -
                                                     reinterpret_cast<const char*>(s->vec_begin_c0));
    d->vec_begin_c0 = nullptr;
    d->vec_end_c8 = nullptr;
    d->value_b8 = value;
    d->vec_cap_d0 = nullptr;
    Entry88* mem = nullptr;
    if (bytes != 0) mem = static_cast<Entry88*>(sub_140af2030(bytes));
    d->vec_begin_c0 = mem;
    d->vec_end_c8 = mem;
    d->vec_cap_d0 = reinterpret_cast<Entry88*>(reinterpret_cast<char*>(mem) + bytes);

    const Entry88* last = s->vec_end_c8;
    const Entry88* it = s->vec_begin_c0;
    Entry88* out = mem;
    {
        VecGuard vg{d, mem, mem, true};
        for (; it != last; ++it) {
            CopyStr(&out->s_00, &it->s_00);
            StrGuard e0{&out->s_00, true};
            CopyStr(&out->s_20, &it->s_20);
            StrGuard e1{&out->s_20, true};
            CopyStr(&out->s_40, &it->s_40);
            StrGuard e2{&out->s_40, true};
            CopyStr(&out->s_60, &it->s_60);
            out->flag_80 = it->flag_80;
            e2.armed = false;
            e1.armed = false;
            e0.armed = false;
            ++out;
            vg.cur = out;
        }
        vg.armed = false;
    }
    d->vec_end_c8 = out;
    g98.armed = false;
    g78.armed = false;
    g58.armed = false;
    g30.armed = false;
    g10.armed = false;
}

}  // namespace gt::ui

GB_HOOK(0x140596e20, gt::ui::sub_140596e20)
GB_HOOK(0x140596e60, gt::ui::sub_140596e60)
GB_HOOK(0x140596e70, gt::ui::sub_140596e70)
GB_HOOK(0x140596eb0, gt::ui::sub_140596eb0)
GB_HOOK(0x140596ec0, gt::ui::sub_140596ec0)
GB_HOOK(0x140596ed0, gt::ui::sub_140596ed0)
GB_HOOK(0x140596ee0, gt::ui::sub_140596ee0)
GB_HOOK(0x140596ef0, gt::ui::sub_140596ef0)
GB_HOOK(0x140596f60, gt::ui::sub_140596f60)
GB_HOOK(0x140596fe0, gt::ui::sub_140596fe0)
GB_HOOK(0x140597060, gt::ui::sub_140597060)
GB_HOOK(0x1405970e0, gt::ui::sub_1405970e0)
GB_HOOK(0x140597160, gt::ui::sub_140597160)
GB_HOOK(0x1405971e0, gt::ui::sub_1405971e0)
GB_HOOK(0x140597260, gt::ui::sub_140597260)
GB_HOOK(0x1405972e0, gt::ui::sub_1405972e0)
GB_HOOK(0x140597360, gt::ui::sub_140597360)
GB_HOOK(0x140597460, gt::ui::sub_140597460)
GB_HOOK(0x140597490, gt::ui::sub_140597490)
GB_HOOK(0x140597550, gt::ui::sub_140597550)
