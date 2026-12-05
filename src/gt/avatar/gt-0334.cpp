// Batch gt-0334 (index 333): sized-delete helpers, std::function managers and
// invokers of lambdas from gt::ClientLuaCostumeDrawNative /
// NativeWorldView::VerifyLuaAvatarNative (typeinfo names from RTTI), and the
// costume part drawing lambda 0x140528a30.
//
// Managers are libstdc++ std::function _M_manager instances of heap-stored
// functors: op 0 stores &typeid, op 1 the stored functor pointer, op 2 clones
// (operator new + copy), op 3 destroys (sized delete).  They always return 0.
// Throw paths go through the original runtime (__cxa_allocate_exception, the
// original std::*_error constructors, __cxa_throw); the cleanup landing pad
// that frees the exception if the constructor throws is kept as a guard.
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_333_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call
[[noreturn]] void sub_140b99840();                                    // std::__throw_bad_alloc
[[noreturn]] void sub_140b99880();                                    // std::__throw_bad_array_new_length
void sub_140abd5c0(void* exc, const char* what);                      // std::runtime_error(const char*)
void sub_140abd840(void* exc);                                        // ~runtime_error()
void sub_140aa5ba0(void* exc, const char* what);                      // std::logic_error(const char*)
void sub_140aa5e20(void* exc);                                        // ~logic_error()
void sub_140aa9330(void* exc, const char* what);                      // std::out_of_range(const char*)
void sub_140aa9490(void* exc);                                        // ~out_of_range()
void sub_140a71b40(gt::avatar::b333::NeedRehash* result, void* policy, std::uint64_t n_bkt,
                   std::uint64_t n_elt, std::uint64_t n_ins);         // _Prime_rehash_policy::_M_need_rehash
void sub_1409e1690(float x, float* s, float* c);                      // sincosf (mingw libm)
void sub_1409e16d0(double x, double* s, double* c);                   // sincos (mingw libm)

// game code
char* sub_140008d50();                                                // app singleton getter
std::uint32_t sub_14075d7d0(void* a, void* b, void* c, std::uint32_t d, void* fn1, void* fn2);
void sub_140530950();                                                 // std::function invoker (address only)
void* sub_14079bfb0(std::uint32_t a, std::uint64_t b, void* c, std::uint32_t d, std::uint32_t e);
std::uint64_t sub_1401fad30(void* a, void* b, void* c, std::uint32_t d, std::uint32_t e, std::uint32_t f);
std::uint64_t sub_1401f9a00(void* a, void* b, void* c, std::uint32_t d, std::uint32_t e, std::uint32_t f);
std::uint64_t sub_1405d4b90(void* p, std::uint32_t flag);
void sub_1404ccf50(void* ctx, std::uint64_t a, void* b, void* corners, std::int32_t c, std::int32_t flip,
                   std::int32_t zero);
void sub_1406a9de0(void* a, void* b, std::uint64_t c, double x, double y, std::int32_t count);
gt::avatar::b333::EmitNode* sub_14069b480(void* ht, std::uint64_t bkt, gt::avatar::b333::EmitNode* prev,
                                          gt::avatar::b333::EmitNode* n);  // _Hashtable::_M_erase
}

namespace gt::avatar {

using namespace gt::avatar::b333;

namespace {

template <class T>
inline T& At(const void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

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

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140aa5ba0(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140aa9330(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// Heap-stored functor manager (sizes 0x18/0x30/0x38).
inline bool HeapManager(void** dest, void* const* source, int op, void* typeinfo, std::uint64_t size) {
    if (op == 0) {
        *dest = typeinfo;
        return false;
    }
    if (op == 1) {
        *dest = *source;
    } else if (op == 2) {
        const void* src = *source;
        void* p = sub_140af2030(size);
        std::memcpy(p, src, size);
        *dest = p;
    } else if (op == 3) {
        void* p = *dest;
        if (p != nullptr) sub_140af1ff0(p, size);
    }
    return false;
}

// Number of 0x118-byte elements of a std::vector (begin at +8, end at +0x10),
// computed exactly as the binary does (sar 3, imul by the inverse of 35).
inline std::uint64_t Count280(const char* vec_owner) {
    const char* b = At<const char*>(vec_owner, 8);
    const char* e = At<const char*>(vec_owner, 0x10);
    std::int64_t diff = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(e) -
                                                  reinterpret_cast<std::uintptr_t>(b));
    return static_cast<std::uint64_t>(diff >> 3) * 0xaf8af8af8af8af8bull;
}

// Pointer to element idx (0x118 bytes) when 0 <= idx < size, else null.
inline const char* Element280(char* const* a1, const std::uint32_t* a2) {
    std::uint32_t v = *a2;
    if (static_cast<std::int32_t>(v) < 0) return nullptr;
    const char* owner = *a1;
    const char* b = At<const char*>(owner, 8);
    if (static_cast<std::uint64_t>(v) >= Count280(owner)) return nullptr;
    // integer arithmetic: the original tests the sum for zero (add / jz)
    return reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(b) +
                                         static_cast<std::uint64_t>(v) * 0x118);
}

// float -> int32 truncation saturated to the int32 range, NaN -> 0, converted
// back to float (cvttss2si / cvtsi2ss with the 2^31 limits at 0x140c78f60/64).
inline float SatTrunc(float x) {
    if (x != x) return 0.0f;
    if (x >= 2147483648.0f) return 2147483648.0f;
    if (-2147483648.0f >= x) return -2147483648.0f;
    return static_cast<float>(static_cast<std::int32_t>(x));
}

}  // namespace

// 0x140527f50 / 0x140527f60: sized delete of a 0x18-byte object.
void Delete18_140527f50(void* p) { sub_140af1ff0(p, 0x18); }
void Delete18_140527f60(void* p) { sub_140af1ff0(p, 0x18); }

// 0x140527f70: index valid in the 0x118-byte element vector and element non-null.
bool sub_140527f70(char* const* a1, const std::uint32_t* a2) {
    std::uint32_t v = *a2;
    if (static_cast<std::int32_t>(v) < 0) return false;
    const char* owner = *a1;
    const char* b = At<const char*>(owner, 8);
    if (static_cast<std::uint64_t>(v) >= Count280(owner)) return false;
    // integer arithmetic: the original tests the sum for zero (add / setnz)
    return reinterpret_cast<std::uintptr_t>(b) + static_cast<std::uint64_t>(v) * 0x118 != 0;
}

// 0x140527fc0: destroys an owned 0x48-byte object (string at +8, owned 0x148-byte
// object at +0 with strings at +0xb8, +0x40, +0x20) held at a1+0x10.
void sub_140527fc0(char* a1) {
    char* x = At<char*>(a1, 0x10);
    if (x == nullptr) return;
    char* s = At<char*>(x, 8);
    if (s != x + 0x18) sub_140af1ff0(s, At<std::uint64_t>(x, 0x18) + 1);
    char* y = At<char*>(x, 0);
    if (y != nullptr) {
        char* s1 = At<char*>(y, 0xb8);
        if (s1 != y + 0xc8) sub_140af1ff0(s1, At<std::uint64_t>(y, 0xc8) + 1);
        char* s2 = At<char*>(y, 0x40);
        if (s2 != y + 0x50) sub_140af1ff0(s2, At<std::uint64_t>(y, 0x50) + 1);
        char* s3 = At<char*>(y, 0x20);
        if (s3 != y + 0x30) sub_140af1ff0(s3, At<std::uint64_t>(y, 0x30) + 1);
        sub_140af1ff0(y, 0x148);
    }
    sub_140af1ff0(x, 0x48);
}

std::uint64_t Manager_1405280a0(void** d, void* const* s, int op) {
    return HeapManager(d, s, op, GB_GP(void, 0x140c78ed8), 0x18);
}
std::uint64_t Manager_140528130(void** d, void* const* s, int op) {
    return HeapManager(d, s, op, GB_GP(void, 0x140c78ec8), 0x30);
}
std::uint64_t Manager_1405281d0(void** d, void* const* s, int op) {
    return HeapManager(d, s, op, GB_GP(void, 0x140c78eb8), 0x38);
}
// typeinfo: ClientLuaCostumeDrawNative ctor lambda(AvatarCostumePart, AvatarCostumeAnchor const&)#1
std::uint64_t Manager_140528270(void** d, void* const* s, int op) {
    return HeapManager(d, s, op, GB_GP(void, 0x140c78d90), 0x30);
}
// typeinfo: NativeWorldView::VerifyLuaAvatarNative() lambda(gt::WorldUIRect const&)#1
std::uint64_t Manager_140528310(void** d, void* const* s, int op) {
    return HeapManager(d, s, op, GB_GP(void, 0x140c78cf8), 0x18);
}
// typeinfo: NativeWorldView::VerifyLuaAvatarNative() lambda(int,float,float,float,float,float,int)#1
std::uint64_t Manager_1405283a0(void** d, void* const* s, int op) {
    return HeapManager(d, s, op, GB_GP(void, 0x140c78ce8), 0x18);
}

// 0x140528430: counts a call, requires a sound path (a2+8), counts again.
std::int32_t* sub_140528430(void** a1, const char* a2) {
    void* p = At<void*>(a2, 8);
    ++**static_cast<std::int32_t**>(a1[0]);
    if (p == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c76d30));  // "native effect sound path missing"
    std::int32_t* r = static_cast<std::int32_t*>(a1[1]);
    ++*r;
    return r;
}

// 0x1405284a0: counts a call, throws runtime_error(msg) when cond is false.
void sub_1405284a0(std::int32_t* a1, bool cond, const char* msg) {
    ++*a1;
    if (!cond) ThrowRuntimeError(msg);
}

// 0x140528500
std::uint32_t sub_140528500(void* const* a1, const std::uint32_t* a2, const std::int32_t* a3,
                            const std::uint8_t* a4, std::uint32_t* a5) {
    std::uint8_t sel = *a4;
    std::uint32_t v2 = *a2;
    const char* p0 = static_cast<const char*>(a1[0]);
    const std::uint32_t* p1 = static_cast<const std::uint32_t*>(a1[1]);
    std::uint32_t v3 = static_cast<std::uint32_t>(*a3);
    void* c = At<void*>(p1, 8);
    a5[1] = At<std::uint32_t>(p0, 0x38);
    a5[2] = At<std::uint32_t>(p0, 0x3c);
    char* r = static_cast<char*>(sub_14079bfb0(p1[0], p1[1], c, v2, v3));
    if (r == nullptr) return 0;
    std::uint16_t w = At<std::uint16_t>(r, 0x16);
    if (sel == 0) w = At<std::uint16_t>(r, 0x14);
    a5[0] = w;
    return 1;
}

namespace {
struct FnHolder {
    FnRaw f;
    ~FnHolder() {
        if (f.manager != nullptr)
            reinterpret_cast<bool (*)(void*, void*, int)>(f.manager)(&f, &f, 3);
    }
};
}  // namespace

// 0x140528570
std::uint32_t sub_140528570(void* const* const* a1) {
    void* const* cap = *a1;
    void* first = cap[0];
    FnHolder f2{{{0, 0}, GB_G(void*, 0x140c78f58), reinterpret_cast<void*>(&sub_140530950)}};
    FnHolder f1{{{0, 0}, nullptr, nullptr}};
    std::uint32_t v;
    if (sub_140008d50()[0x1e4] != 0)
        v = At<std::uint32_t>(sub_140008d50(), 0x1cc);
    else
        v = At<std::uint32_t>(sub_140008d50(), 0x1d4);
    return sub_14075d7d0(first, cap[1], cap[2], v, &f1.f, &f2.f);
}

// 0x140528690
std::uint64_t sub_140528690(void* const* const* a1) {
    void* const* c = *a1;
    ++*static_cast<std::int32_t*>(c[0]);
    return sub_1401fad30(c[1], c[2], c[3], *static_cast<std::uint32_t*>(c[4]),
                         *static_cast<std::uint32_t*>(c[5]), 8);
}

// 0x1405286d0
std::uint64_t sub_1405286d0(void* const* const* a1) {
    void* const* c = *a1;
    ++*static_cast<std::int32_t*>(c[0]);
    std::uint32_t* idx = static_cast<std::uint32_t*>(c[3]);
    char* obj = static_cast<char*>(c[2]);
    std::uint64_t slot = static_cast<std::uint32_t>(*idx + 0x100u);
    std::uint16_t w = At<std::uint16_t>(At<char*>(obj, 0x68) + slot * 0xf8, 0x14);
    ++**static_cast<std::int32_t**>(c[1]);
    if (w == 0) ThrowRuntimeError(GB_GP(const char, 0x140c76d58));  // "destruction effect must precede source mutation"
    return sub_1401f9a00(c[4], obj, c[5], *static_cast<std::uint32_t*>(c[6]), *idx, 8);
}

// 0x140528790 / 0x1405287e0: u32 fields +4 / +8 of element *a2, 0 if invalid.
std::uint32_t sub_140528790(char* const* a1, const std::uint32_t* a2) {
    const char* e = Element280(a1, a2);
    if (e == nullptr) return 0;
    return At<std::uint32_t>(e, 4);
}
std::uint32_t sub_1405287e0(char* const* a1, const std::uint32_t* a2) {
    const char* e = Element280(a1, a2);
    if (e == nullptr) return 0;
    return At<std::uint32_t>(e, 8);
}

// 0x140528830: r = fnA(); return fnB(&r)  (std::function members at +0x40/+0x60)
std::uint64_t sub_140528830(char* const* a1) {
    char* o = *a1;
    FnRaw& fa = At<FnRaw>(o, 0x40);
    if (fa.manager == nullptr) sub_140b99cb0();
    std::int32_t r = reinterpret_cast<std::int32_t (*)(void*)>(fa.invoker)(&fa);
    FnRaw& fb = At<FnRaw>(o, 0x60);
    if (fb.manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<std::uint64_t (*)(void*, std::int32_t*)>(fb.invoker)(&fb, &r);
}

// 0x140528870: return fnB(&1)
std::uint64_t sub_140528870(char* const* a1) {
    char* o = *a1;
    std::int32_t r = 1;
    FnRaw& fb = At<FnRaw>(o, 0x60);
    if (fb.manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<std::uint64_t (*)(void*, std::int32_t*)>(fb.invoker)(&fb, &r);
}

// 0x1405288a0: portrait hair metadata element for id *a2.
char* sub_1405288a0(char* const* a1, const std::uint32_t* a2) {
    char* m = *a1;
    std::uint32_t id = *a2;
    std::uint32_t base = At<std::uint32_t>(m, 0);
    char* v;
    if (id < base) ThrowOutOfRange(GB_GP(const char, 0x140c76d88));  // "portrait hair metadata is unavailable"
    std::uint32_t d = id - base;
    if (d % 232u != 0) ThrowOutOfRange(GB_GP(const char, 0x140c76d88));
    v = At<char*>(m, 8);
    if (v == nullptr) ThrowOutOfRange(GB_GP(const char, 0x140c76d88));
    std::uint64_t n = static_cast<std::uint64_t>(d) / 232u;
    char* b = At<char*>(v, 8);
    std::uint64_t size = Count280(v);
    if (n >= size)
        sub_140b99ad0(GB_GP(const char, 0x140c76db0), n, size);  // vector::_M_range_check
    return b + n * 0x118;
}

// 0x140528960: portrait hat texture lookup in std::map<uint32, T*> at +0x388.
std::uint64_t sub_140528960(char* const* a1, const std::uint32_t* a2, const std::uint8_t* a3) {
    char* o = *a1;
    char* x = At<char*>(o, 0x390);
    char* header = o + 0x388;
    char* y = header;
    if (x != nullptr) {
        std::uint32_t k = *a2;
        while (x != nullptr) {
            char* l = At<char*>(x, 0x10);
            char* r = At<char*>(x, 0x18);
            if (At<std::uint32_t>(x, 0x20) >= k) {
                y = x;
                x = l;
            } else {
                x = r;
            }
        }
        if (header != y && k >= At<std::uint32_t>(y, 0x20)) {
            void* t = At<void*>(y, 0x28);
            if (t != nullptr) return sub_1405d4b90(t, *a3);
        }
    }
    ThrowOutOfRange(GB_GP(const char, 0x140c76e00));  // "portrait hat texture is unavailable"
}

namespace {

struct BusyGuard {
    char* model;
    ~BusyGuard() { model[0x60] = 0; }
};

// Rehash landing pad: restore _M_next_resize, free the new node.
struct RehashGuard {
    EmitRecord* rec;
    std::uint64_t saved;
    EmitNode* node;
    bool armed;
    ~RehashGuard() {
        if (armed) {
            rec->next_resize = saved;
            sub_140af1ff0(node, 0x20);
        }
    }
};

inline std::uint64_t HashBkt(std::int32_t key, std::uint64_t bc) {
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(key)) % bc;
}

// _M_find_before_node within bucket bkt (count != 0 case); null if absent.
inline EmitNode* FindBeforeInBucket(EmitNode** buckets, std::uint64_t bc, std::uint64_t bkt, std::int32_t key) {
    EmitNode* prev = buckets[bkt];
    if (prev == nullptr) return nullptr;
    EmitNode* p = prev->next;
    for (;;) {
        if (key == p->key) return prev;
        EmitNode* q = p->next;
        if (q == nullptr) return nullptr;
        if (HashBkt(q->key, bc) != bkt) return nullptr;
        prev = p;
        p = q;
    }
}

inline bool ListContains(EmitNode* p, std::int32_t key) {
    for (; p != nullptr; p = p->next)
        if (key == p->key) return true;
    return false;
}

// Inlined _M_insert_unique_node for a new key (node allocated here).
void InsertNew(EmitRecord* rec, std::int32_t key, std::uint64_t bkt, std::uint64_t count, std::uint64_t now) {
    EmitNode* node = static_cast<EmitNode*>(sub_140af2030(0x20));
    node->key = key;
    node->next = nullptr;
    node->tick = now;
    node->accum = 0.0;
    std::uint64_t saved = rec->next_resize;
    NeedRehash r;
    sub_140a71b40(&r, &rec->max_load_factor, rec->bucket_count, count, 1);
    if (r.first) {
        RehashGuard guard{rec, saved, node, true};
        std::uint64_t n = r.second;
        EmitNode** nb;
        if (n == 1) {
            rec->single_bucket = nullptr;
            nb = &rec->single_bucket;
        } else {
            if ((n >> 60) != 0) {
                if ((n >> 61) != 0) sub_140b99880();
                sub_140b99840();
            }
            nb = static_cast<EmitNode**>(sub_140af2030(n * 8));
            std::memset(nb, 0, n * 8);
        }
        EmitNode* bb = reinterpret_cast<EmitNode*>(&rec->before_begin);
        EmitNode* p = rec->before_begin;
        rec->before_begin = nullptr;
        std::uint64_t bbegin_bkt = 0;
        while (p != nullptr) {
            EmitNode* next = p->next;
            std::uint64_t b = HashBkt(p->key, n);
            if (nb[b] != nullptr) {
                p->next = nb[b]->next;
                nb[b]->next = p;
            } else {
                p->next = rec->before_begin;
                rec->before_begin = p;
                nb[b] = bb;
                if (p->next != nullptr) nb[bbegin_bkt] = p;
                bbegin_bkt = b;
            }
            p = next;
        }
        if (rec->buckets != &rec->single_bucket) sub_140af1ff0(rec->buckets, rec->bucket_count * 8);
        rec->bucket_count = n;
        rec->buckets = nb;
        bkt = static_cast<std::uint64_t>(static_cast<std::uint32_t>(key)) % n;
        guard.armed = false;
    }
    EmitNode** buckets = rec->buckets;
    EmitNode** slot = &buckets[bkt];
    if (*slot != nullptr) {
        node->next = (*slot)->next;
        (*slot)->next = node;
    } else {
        node->next = rec->before_begin;
        rec->before_begin = node;
        if (node->next != nullptr) buckets[HashBkt(node->next->key, rec->bucket_count)] = node;
        *slot = reinterpret_cast<EmitNode*>(&rec->before_begin);
    }
    ++rec->element_count;
}

}  // namespace

// 0x140528a30: draws costume part *a2 once (first part), then feeds the
// per-element emitters of the costume model (second part).
void sub_140528a30(CostumeDrawCaptures* const* a1, const std::int32_t* a2, const Placement* a3) {
    CostumeDrawCaptures* c = *a1;
    std::int64_t idx = *a2;
    char* obj = c->object;
    std::int32_t key = static_cast<std::int32_t>(idx);
    if (obj[idx + 0xbf0] != 0) return;
    std::uint64_t count = At<std::uint64_t>(obj, 0xb98);
    obj[idx + 0xbf0] = 1;

    for (std::uint64_t i = 0; i < count;) {
        char* e = obj + i * 0xb8;
        if (key != At<std::int32_t>(e, 0x18)) {
            ++i;
            continue;
        }
        void* ctx = c->ctx_10;
        std::uint8_t flip = a3->flip;
        std::int32_t v28 = c->value_28;
        float* r = c->rect;
        float s, co;
        sub_1409e1690(GB_G(float, 0x140c78f68) * a3->angle_deg, &s, &co);  // deg -> rad
        float w = static_cast<float>(static_cast<std::int64_t>(At<std::uint32_t>(e, 0xc0)));
        float h = static_cast<float>(static_cast<std::int64_t>(At<std::uint32_t>(e, 0xc4)));
        float f24 = At<float>(e, 0x24);
        float f1c = At<float>(e, 0x1c);
        if (flip != 0) {
            f1c = -f1c;
            f24 = 1.0f - f24;
        }
        float r0 = r[0], r1 = r[1], r2 = r[2], r3 = r[3], r4 = r[4], r5 = r[5];
        float x0 = f1c - f24 * w;
        float x1 = w + x0;
        float xs0 = x0 * a3->scale_x;
        float y0 = At<float>(e, 0x20) - At<float>(e, 0x28) * h;
        float sy = a3->scale_y;
        float y1 = h + y0;
        float ys0 = y0 * sy;
        float A = s * ys0;
        float B = ys0 * co;
        float P = co * xs0 + a3->x;
        float Q = xs0 * s + a3->y;
        float corners[4][2];
        corners[0][0] = SatTrunc((((P - A) - r0) + r4) * r2);
        corners[0][1] = SatTrunc((((B + Q) - r1) + r5) * r3);
        float xs1 = x1 * a3->scale_x;
        float P1 = co * xs1 + a3->x;
        float Q1 = xs1 * s + a3->y;
        corners[1][0] = SatTrunc((((P1 - A) - r0) + r4) * r2);
        corners[1][1] = SatTrunc((((B + Q1) - r1) + r5) * r3);
        float ys1 = y1 * sy;
        float A1 = s * ys1;
        float B1 = ys1 * co;
        corners[2][0] = SatTrunc((((P1 - A1) - r0) + r4) * r2);
        corners[2][1] = SatTrunc((((Q1 + B1) - r1) + r5) * r3);
        float c3y = (((B1 + Q) - r1) + r5) * r3;
        float c3x = (((P - A1) - r0) + r4) * r2;
        corners[3][0] = SatTrunc(c3x);
        corners[3][1] = SatTrunc(c3y);
        sub_1404ccf50(ctx, At<std::uint64_t>(e, 0x80), e + 0xb8, corners, v28, flip, 0);
        ++i;
        obj = c->object;
        count = At<std::uint64_t>(obj, 0xb98);
    }

    if (c->skip_24 != 0) return;

    char** model_pp = c->model_pp;
    std::uint8_t flip = a3->flip;
    float pa = a3->angle_deg, psy = a3->scale_y, psx = a3->scale_x, py = a3->y, px = a3->x;
    char* model = *model_pp;
    std::uint8_t flag2c = c->flag_2c;
    std::int32_t k = c->key_20;
    std::uint64_t okey = At<std::uint64_t>(obj, 0);
    if (model[0x60] != 0) ThrowLogicError(GB_GP(const char, 0x140c76e28));  // "costume model is not reentrant"
    model[0x60] = 1;
    BusyGuard busy{model};

    if (k < 0) return;
    const float kMax = 3.4028234663852886e38f;
    if (!(kMax >= std::fabs(px))) return;
    if (!(kMax >= std::fabs(py))) return;
    if (!(kMax >= std::fabs(psx))) return;
    if (!(kMax >= std::fabs(psy))) return;
    if (!(kMax >= std::fabs(pa))) return;

    char* x = At<char*>(model, 0x30);
    if (x == nullptr) return;
    char* header = model + 0x28;
    char* y = header;
    while (x != nullptr) {
        char* l = At<char*>(x, 0x10);
        char* rr = At<char*>(x, 0x18);
        if (At<std::uint64_t>(x, 0x20) < okey) {
            x = rr;
        } else {
            y = x;
            x = l;
        }
    }
    if (header == y) return;
    if (okey < At<std::uint64_t>(y, 0x20)) return;
    char* val = At<char*>(y, 0x28);
    if (At<char*>(val, 0x78) == At<char*>(val, 0x80)) return;

    std::uint64_t i = 0;
    do {
        EmitElement* el = reinterpret_cast<EmitElement*>(At<char*>(val, 0x78)) + i;
        EmitRecord* rec = reinterpret_cast<EmitRecord*>(val + 0x690) + i;
        if (key == el->key) {
            void* ht = &rec->buckets;
            std::uint64_t cnt = rec->element_count;
            if (el->mode != 1 || flag2c != 0) {
                // ---- update / insert ----
                EmitNode* found = nullptr;
                std::uint64_t ins_bkt = 0, ins_count = 0;
                bool do_insert = false;
                if (cnt == 0) {
                    EmitNode* head = rec->before_begin;
                    if (head == nullptr) {
                        ins_count = 0;
                        ins_bkt = static_cast<std::uint64_t>(static_cast<std::uint32_t>(k)) % rec->bucket_count;
                        do_insert = true;
                    } else {
                        EmitNode* prev = reinterpret_cast<EmitNode*>(&rec->before_begin);
                        EmitNode* p = head;
                        for (;;) {
                            if (k == p->key) {
                                found = prev->next;
                                break;
                            }
                            EmitNode* q = p->next;
                            prev = p;
                            if (q == nullptr) break;
                            p = q;
                        }
                        if (found == nullptr) {
                            if (!ListContains(head, k)) {
                                ins_count = 0;
                                ins_bkt = static_cast<std::uint64_t>(static_cast<std::uint32_t>(k)) % rec->bucket_count;
                                do_insert = true;
                            }
                        }
                    }
                } else {
                    std::uint64_t bc = rec->bucket_count;
                    std::uint64_t bkt = static_cast<std::uint64_t>(static_cast<std::uint32_t>(k)) % bc;
                    EmitNode** buckets = rec->buckets;
                    EmitNode* prev = FindBeforeInBucket(buckets, bc, bkt, k);
                    if (prev != nullptr) {
                        found = prev->next;
                    } else if (cnt == 256) {
                        EmitNode* n2 = rec->before_begin;
                        if (n2 != nullptr) {
                            do {
                                if (At<std::uint64_t>(model, 0x58) - n2->tick > 0xfa) {
                                    std::uint64_t b = HashBkt(n2->key, rec->bucket_count);
                                    EmitNode* pr = rec->buckets[b];
                                    EmitNode* pp;
                                    do {
                                        pp = pr;
                                        pr = pr->next;
                                    } while (pr != n2);
                                    n2 = sub_14069b480(ht, b, pp, n2);
                                } else {
                                    n2 = n2->next;
                                }
                            } while (n2 != nullptr);
                            std::uint64_t c2 = rec->element_count;
                            if (c2 != 256) {
                                if (c2 == 0) {
                                    if (!ListContains(rec->before_begin, k)) {
                                        ins_count = 0;
                                        ins_bkt = static_cast<std::uint64_t>(static_cast<std::uint32_t>(k)) %
                                                  rec->bucket_count;
                                        do_insert = true;
                                    }
                                } else {
                                    std::uint64_t bc2 = rec->bucket_count;
                                    std::uint64_t b2 = static_cast<std::uint64_t>(static_cast<std::uint32_t>(k)) % bc2;
                                    if (FindBeforeInBucket(rec->buckets, bc2, b2, k) == nullptr) {
                                        ins_count = c2;
                                        ins_bkt = b2;
                                        do_insert = true;
                                    }
                                }
                            }
                        }
                    } else {
                        if (FindBeforeInBucket(buckets, bc, bkt, k) == nullptr) {
                            ins_count = cnt;
                            ins_bkt = bkt;
                            do_insert = true;
                        }
                    }
                }
                        if (do_insert) {
                    InsertNew(rec, k, ins_bkt, ins_count, At<std::uint64_t>(model, 0x58));
                } else if (found != nullptr) {
                    std::uint64_t now = At<std::uint64_t>(model, 0x58);
                    std::uint64_t d = now - found->tick;
                    found->tick = now;
                    if (d > 0xfa) {
                        found->accum = 0.0;
                    } else {
                        std::uint64_t m = 100;
                        if (d <= m) m = d;
                        double acc = static_cast<double>(static_cast<std::int64_t>(m)) * el->rate / 1000.0 +
                                     found->accum;
                        std::int64_t t = static_cast<std::int64_t>(acc);
                        std::uint32_t t32 = static_cast<std::uint32_t>(t);
                        found->accum = acc - static_cast<double>(static_cast<std::int64_t>(t32));
                        std::uint32_t used, cap;
                        if (now == rec->last_tick) {
                            used = rec->emitted;
                            cap = 64u - used;
                        } else {
                            rec->last_tick = now;
                            used = 0;
                            cap = 64u;
                        }
                        std::uint32_t n = t32;
                        if (cap <= n) n = cap;
                        rec->emitted = used + n;
                        if (n != 0) {
                            double sn, cs;
                            sub_1409e16d0(static_cast<double>(pa) * GB_G(double, 0x140c78fa0), &sn, &cs);
                            float u = flip != 0 ? -psx : psx;
                            u = u * el->scale_x;
                            float v = el->scale_y * psy;
                            double du = u, dv = v;
                            double X = (cs * du + static_cast<double>(px)) - sn * dv;
                            if (1048576.0 >= std::fabs(X)) {
                                double Y = (du * sn + static_cast<double>(py)) + cs * dv;
                                if (1048576.0 >= std::fabs(Y))
                                    sub_1406a9de0(At<void*>(model, 0x10), val + 0x10, rec->value_00, X, Y,
                                                  static_cast<std::int32_t>(n));
                            }
                        }
                    }
                }
            } else {
                // ---- erase key k ----
                EmitNode* prev = nullptr;
                if (cnt != 0) {
                    std::uint64_t bc = rec->bucket_count;
                    std::uint64_t bkt = static_cast<std::uint64_t>(static_cast<std::uint32_t>(k)) % bc;
                    prev = FindBeforeInBucket(rec->buckets, bc, bkt, k);
                } else {
                    EmitNode* p = rec->before_begin;
                    EmitNode* pr = reinterpret_cast<EmitNode*>(&rec->before_begin);
                    while (p != nullptr) {
                        if (k == p->key) {
                            prev = pr;
                            break;
                        }
                        pr = p;
                        p = p->next;
                    }
                }
                if (prev != nullptr) {
                    EmitNode* n = prev->next;
                    std::uint64_t b = HashBkt(n->key, rec->bucket_count);
                    sub_14069b480(ht, b, prev, n);
                }
            }
        }
        ++i;
    } while (i < static_cast<std::uint64_t>(
                     static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(At<char*>(val, 0x80)) -
                                               reinterpret_cast<std::uintptr_t>(At<char*>(val, 0x78))) >> 7));
}

}  // namespace gt::avatar

GB_HOOK(0x140527f50, gt::avatar::Delete18_140527f50)
GB_HOOK(0x140527f60, gt::avatar::Delete18_140527f60)
GB_HOOK(0x140527f70, gt::avatar::sub_140527f70)
GB_HOOK(0x140527fc0, gt::avatar::sub_140527fc0)
GB_HOOK(0x1405280a0, gt::avatar::Manager_1405280a0)
GB_HOOK(0x140528130, gt::avatar::Manager_140528130)
GB_HOOK(0x1405281d0, gt::avatar::Manager_1405281d0)
GB_HOOK(0x140528270, gt::avatar::Manager_140528270)
GB_HOOK(0x140528310, gt::avatar::Manager_140528310)
GB_HOOK(0x1405283a0, gt::avatar::Manager_1405283a0)
GB_HOOK(0x140528430, gt::avatar::sub_140528430)
GB_HOOK(0x1405284a0, gt::avatar::sub_1405284a0)
GB_HOOK(0x140528500, gt::avatar::sub_140528500)
GB_HOOK(0x140528570, gt::avatar::sub_140528570)
GB_HOOK(0x140528690, gt::avatar::sub_140528690)
GB_HOOK(0x1405286d0, gt::avatar::sub_1405286d0)
GB_HOOK(0x140528790, gt::avatar::sub_140528790)
GB_HOOK(0x1405287e0, gt::avatar::sub_1405287e0)
GB_HOOK(0x140528830, gt::avatar::sub_140528830)
GB_HOOK(0x140528870, gt::avatar::sub_140528870)
GB_HOOK(0x1405288a0, gt::avatar::sub_1405288a0)
GB_HOOK(0x140528960, gt::avatar::sub_140528960)
GB_HOOK(0x140528a30, gt::avatar::sub_140528a30)
