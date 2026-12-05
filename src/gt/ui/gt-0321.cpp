// Batch gt-0321 (index 320): gt-app functions at 0x1404d7750 .. 0x1404d89c0.
//
// Pre-conversion pass. Translated from the ida-full Hex-Rays output and the
// objdump listing out/cache/text.dis (the chunk file prologues in
// text/chunks/1404ccf50.asm are misaligned for 0x1404d7b80).
//
//   0x1404d7750/60/70/80  operator delete(p, 0x18) thunks (sized deleters)
//   0x1404d7790           _Rb_tree<string, pair<const string, string>>::_M_erase
//                         (node size 0x60; GCC unrolled 8 recursion levels)
//   0x1404d7b80           std::function invoker of a native item-draw callback
//                         (manager 0x140c6bf00, installed at 0x1404d5441)
//   0x1404d7ca0           std::__do_uninit_copy for {string, vector<uint8_t>,
//                         int, byte} (stride 0x40) with _UninitDestroyGuard
//   0x1404d7e10           vector<{string, string, int}>::emplace_back(T&&)
//                         (stride 0x48, _M_realloc_append inlined)
//   0x1404d89c0           std::swap of {string, string, int, int, int, float}
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_320_types.hpp"

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void sub_140abd5c0(void* exc, const char* what);                      // runtime_error(const char*)
void sub_140abd840(void* exc);                                        // ~runtime_error()
[[noreturn]] void sub_140b99a30(const char* what);                    // std::__throw_length_error
char* sub_140ad2550(void* str, std::uint64_t* capacity, std::uint64_t old_capacity);  // basic_string::_M_create
void sub_140acf650(void* str);                                        // basic_string::_M_dispose

// game code
void sub_1404d7790(void* node);
void sub_1405d5f60();                                                 // address only (devirtualisation guard)
void sub_1405d6610(void* self, const float* rect, const void* color, void** extra);
void sub_140b7fe3c(void* elem);                                       // ~StrBytesElem()
}

namespace gt::ui {

using b320::RawStr;
using b320::StrBytesElem;
using b320::StrStrIntElem;
using b320::StrStrNode;
using b320::StrStrQuad;

namespace {

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140abd5c0(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

inline void DisposeStr(RawStr* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// basic_string move construction as inlined in 0x1404d7e10: the SSO buffer
// is copied with (uint32)(len + 1) bytes.
inline void MoveConstructStrU32(RawStr* dst, RawStr* src) {
    dst->p = dst->buf;
    if (src->p != src->buf) {
        dst->p = src->p;
        dst->cap = src->cap;
    } else {
        std::uint32_t n = static_cast<std::uint32_t>(src->len + 1);
        if (n != 0) std::memcpy(dst->buf, src->buf, n);
    }
    dst->len = src->len;
}

inline void ResetStr(RawStr* s) {
    s->p = s->buf;
    s->buf[0] = 0;
    s->len = 0;
}

// basic_string move construction as inlined in 0x1404d89c0: the SSO buffer
// is copied byte by byte, (len + 1) & 0x3f bytes.
inline void MoveConstructStrMasked(RawStr* dst, RawStr* src) {
    dst->p = dst->buf;
    std::uint64_t len = src->len;
    if (src->p == src->buf) {
        std::uint32_t n = static_cast<std::uint32_t>(len + 1) & 0x3fu;
        for (std::uint32_t i = 0; i < n; ++i) dst->buf[i] = src->buf[i];
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
    }
    dst->len = len;
    src->p = src->buf;
    src->buf[0] = 0;
    src->len = 0;
}

// basic_string::operator=(basic_string&&)
inline void MoveAssignStr(RawStr* dst, RawStr* src) {
    if (src->p == src->buf) {
        if (src != dst) {
            std::uint64_t n = src->len;
            if (n != 0) {
                if (n == 1)
                    dst->p[0] = src->buf[0];
                else
                    std::memcpy(dst->p, src->p, n);
            }
            dst->p[n] = 0;
            dst->len = n;
        }
    } else {
        char* data = nullptr;
        std::uint64_t capacity = 0;
        if (dst->p != dst->buf) {
            data = dst->p;
            capacity = dst->cap;
        }
        dst->p = src->p;
        dst->len = src->len;
        dst->cap = src->cap;
        if (data != nullptr) {
            src->p = data;
            src->cap = capacity;
        } else {
            src->p = src->buf;
        }
    }
    src->p[0] = 0;
    src->len = 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1404d7750 .. 0x1404d7780: operator delete(p, 0x18)

void sub_1404d7750(void* p) { sub_140af1ff0(p, 0x18); }
void sub_1404d7760(void* p) { sub_140af1ff0(p, 0x18); }
void sub_1404d7770(void* p) { sub_140af1ff0(p, 0x18); }
void sub_1404d7780(void* p) { sub_140af1ff0(p, 0x18); }

// ---------------------------------------------------------------------------
// 0x1404d7790: _Rb_tree<string, pair<const string, string>>::_M_erase

void StrStrTree_M_erase(StrStrNode* x) {
    while (x != nullptr) {
        sub_1404d7790(x->right);
        StrStrNode* y = x->left;
        DisposeStr(&x->value);
        DisposeStr(&x->key);
        sub_140af1ff0(x, 0x60);
        x = y;
    }
}

// ---------------------------------------------------------------------------
// 0x1404d7b80: std::function invoker. Captures: [0] int* call counter,
// [1] draw target object (virtual slot +0x20 draws a rect with a colour).

std::int32_t NativeItemCallback_Invoke(void* const* functor, const std::int32_t* id,
                                       const float* quad, const std::int32_t* rgba) {
    bool id_ok = *id == 0xf2;
    bool rgba_ok = *rgba == -1;
    ++*GB_G(std::int32_t*, 0x140d04ed0);
    if (!(id_ok & rgba_ok))
        ThrowRuntimeError(GB_GP(const char, 0x140c6bf20));  // "native item callback receives only exact ID, screen quad and RGBA"

    std::int32_t* counter = static_cast<std::int32_t*>(functor[0]);
    void* obj = functor[1];
    ++*counter;
    alignas(16) float rect[4] = {quad[0], quad[1], quad[4], quad[5]};
    alignas(16) unsigned char color[16];
    std::memcpy(color, GB_GP(const unsigned char, 0x140c6c730), sizeof color);
    void* extra = nullptr;
    void* fn = GB_FIELD(void*, *static_cast<void**>(obj), 0x20);
    if (fn == reinterpret_cast<void*>(&sub_1405d5f60)) {
        sub_1405d6610(obj, rect, color, &extra);
    } else {
        using Fn = void (*)(void*, const float*, const void*, std::uint32_t, std::int32_t, void**);
        reinterpret_cast<Fn>(fn)(obj, rect, color, 0xffffffffu, 0, &extra);
    }
    return 1;
}

// ---------------------------------------------------------------------------
// 0x1404d7ca0: std::__do_uninit_copy(first, last, dest)

namespace {
struct UninitDestroyGuard {
    StrBytesElem* first;
    StrBytesElem** cur;
    bool armed;
    ~UninitDestroyGuard() {
        if (!armed) return;
        sub_140acf650(*cur);
        for (StrBytesElem* p = first; p != *cur; ++p) sub_140b7fe3c(p);
    }
};
}  // namespace

StrBytesElem* StrBytesElem_UninitCopy(const StrBytesElem* first, const StrBytesElem* last,
                                      StrBytesElem* dest) {
    StrBytesElem* cur = dest;
    UninitDestroyGuard guard{dest, &cur, true};
    for (const StrBytesElem* s = first; s != last; ++s, ++cur) {
        // string copy constructor
        std::uint64_t len = s->name.len;
        char* buf = cur->name.buf;
        cur->name.p = buf;
        const char* src = s->name.p;
        std::uint64_t cap = len;
        std::uint64_t out_len;
        if (len > 0xf) {
            buf = sub_140ad2550(&cur->name, &cap, 0);
            cur->name.p = buf;
            cur->name.cap = cap;
            if (cap == 0) {
                buf[0] = src[0];
                out_len = cap;
            } else {
                std::uint64_t n = cap + 1;
                if (n == 0) {
                    out_len = ~std::uint64_t{0};
                } else {
                    std::memcpy(buf, src, n);
                    out_len = cap;
                }
            }
        } else if (len == 0) {
            buf[0] = src[0];
            out_len = cap;
        } else {
            std::memcpy(buf, src, len + 1);
            out_len = cap;
        }
        cur->name.len = out_len;

        // vector<uint8_t> copy constructor
        std::int64_t bytes = s->bytes.end - s->bytes.begin;
        cur->bytes.cap = nullptr;
        cur->bytes.begin = nullptr;
        cur->bytes.end = nullptr;
        char* p = bytes != 0 ? static_cast<char*>(sub_140af2030(static_cast<std::uint64_t>(bytes))) : nullptr;
        cur->bytes.begin = p;
        cur->bytes.end = p;
        cur->bytes.cap = p + bytes;
        char* sb = s->bytes.begin;
        std::int64_t n = s->bytes.end - sb;
        if (n > 0) cur->bytes.end = static_cast<char*>(std::memcpy(p, sb, static_cast<std::size_t>(n))) + n;

        cur->value_38 = s->value_38;
        cur->flag_3c = s->flag_3c;
    }
    guard.armed = false;
    return cur;
}

// ---------------------------------------------------------------------------
// 0x1404d7e10: vector<StrStrIntElem>::emplace_back(StrStrIntElem&&)

void StrStrIntVec_EmplaceBack(b320::RawVec* v, StrStrIntElem* src) {
    StrStrIntElem* end = reinterpret_cast<StrStrIntElem*>(v->end);
    if (v->end != v->cap) {
        MoveConstructStrU32(&end->s0, &src->s0);
        ResetStr(&src->s0);
        MoveConstructStrU32(&end->s1, &src->s1);
        src->s1.p = src->s1.buf;
        src->s1.len = 0;
        src->s1.buf[0] = 0;
        end->value_40 = src->value_40;
        v->end += 0x48;
        return;
    }

    StrStrIntElem* old_begin = reinterpret_cast<StrStrIntElem*>(v->begin);
    std::int64_t used = v->end - v->begin;
    std::uint64_t size = static_cast<std::uint64_t>(used >> 3) * 0x8e38e38e38e38e39ull;
    if (size == 0x1c71c71c71c71c7ull) sub_140b99a30(GB_GP(const char, 0x140c6bf62));  // "vector::_M_realloc_append"
    std::uint64_t grow = size != 0 ? size : 1;
    std::uint64_t new_cap = size + grow;
    if (new_cap > 0x1c71c71c71c71c7ull) new_cap = 0x1c71c71c71c71c7ull;
    std::uint64_t new_bytes = new_cap * 0x48;
    char* new_begin = static_cast<char*>(sub_140af2030(new_bytes));

    StrStrIntElem* slot = reinterpret_cast<StrStrIntElem*>(new_begin + used);
    MoveConstructStrU32(&slot->s0, &src->s0);
    ResetStr(&src->s0);
    MoveConstructStrU32(&slot->s1, &src->s1);
    src->s1.p = src->s1.buf;
    src->s1.buf[0] = 0;
    src->s1.len = 0;
    slot->value_40 = src->value_40;

    StrStrIntElem* d = reinterpret_cast<StrStrIntElem*>(new_begin);
    for (StrStrIntElem* s = old_begin; s != end; ++s, ++d) {
        MoveConstructStrU32(&d->s0, &s->s0);
        ResetStr(&s->s0);
        MoveConstructStrU32(&d->s1, &s->s1);
        d->value_40 = s->value_40;
        DisposeStr(&s->s0);
    }
    ++d;
    if (old_begin != nullptr)
        sub_140af1ff0(old_begin, static_cast<std::uint64_t>(v->cap - reinterpret_cast<char*>(old_begin)));
    v->begin = new_begin;
    v->end = reinterpret_cast<char*>(d);
    v->cap = new_begin + new_bytes;
}

// ---------------------------------------------------------------------------
// 0x1404d89c0: std::swap(StrStrQuad&, StrStrQuad&)

void StrStrQuad_Swap(StrStrQuad* a, StrStrQuad* b) {
    RawStr t0;
    RawStr t1;
    MoveConstructStrMasked(&t0, &a->s0);
    MoveConstructStrMasked(&t1, &a->s1);
    std::uint64_t q40;
    std::uint64_t q48;
    std::memcpy(&q40, &a->i40, 8);
    std::memcpy(&q48, &a->i48, 8);

    MoveAssignStr(&a->s0, &b->s0);
    MoveAssignStr(&a->s1, &b->s1);
    a->i40 = b->i40;
    a->i44 = b->i44;
    a->i48 = b->i48;
    a->f4c = b->f4c;

    MoveAssignStr(&b->s0, &t0);
    MoveAssignStr(&b->s1, &t1);
    std::memcpy(&b->i40, &q40, 8);
    std::memcpy(&b->i48, &q48, 8);

    DisposeStr(&t1);
    DisposeStr(&t0);
}

}  // namespace gt::ui

GB_HOOK(0x1404d7750, gt::ui::sub_1404d7750)
GB_HOOK(0x1404d7760, gt::ui::sub_1404d7760)
GB_HOOK(0x1404d7770, gt::ui::sub_1404d7770)
GB_HOOK(0x1404d7780, gt::ui::sub_1404d7780)
GB_HOOK(0x1404d7790, gt::ui::StrStrTree_M_erase)
GB_HOOK(0x1404d7b80, gt::ui::NativeItemCallback_Invoke)
GB_HOOK(0x1404d7ca0, gt::ui::StrBytesElem_UninitCopy)
GB_HOOK(0x1404d7e10, gt::ui::StrStrIntVec_EmplaceBack)
GB_HOOK(0x1404d89c0, gt::ui::StrStrQuad_Swap)
