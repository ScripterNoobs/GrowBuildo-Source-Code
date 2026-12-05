// gt-0454 (batch 453): std::function plumbing of
// gt::GetBestWorldZoomForThisScreenSize(int,int,int) / gt::GetRandomPart(...)
// lambdas, a 48-bit LCG (lrand48 state), and a std::stable_sort instantiation
// over 4-byte entries (low u16 = index into a vector of 0x118-byte records):
//   0x140786610  record sort key
//   0x140786a50  comparator (key, then name string)
//   0x140786c00  std::__merge_adaptive
//   0x140786fc0  std::__merge_without_buffer
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_453_types.hpp"

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void sub_140acf650(void* str);                    // basic_string::_M_dispose (landing pads)
int gb453_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");    // import thunk 0x1409e1468
void* gb453_memmove(void* d, const void* s, std::uint64_t n) __asm__("memmove");    // import thunk 0x1409e1478

// game
std::uint32_t sub_14073eba0(void* obj, std::uint64_t field);
std::uint32_t sub_14073ead0(void* obj, std::uint64_t field);
void* sub_1408285d0(void* out_str, void* record, std::int32_t which);   // returns std::string
void* sub_14073ec30(void* out_str, void* record, std::int32_t which);   // returns std::string
std::int32_t sub_140786610(void* record);
bool sub_140786a50(void* owner, std::uint16_t a, std::uint16_t b);
std::uint32_t* sub_1407862c0(std::uint32_t* first, std::uint32_t* middle, std::uint32_t* last);  // std::rotate
}

namespace gt::avatar {
namespace {

using gt::enet::RawString;

// Landing pad of a local std::string (calls the original _M_dispose on unwind).
struct StrGuard453 {
    RawString* s;
    bool armed;
    ~StrGuard453() {
        if (armed) sub_140acf650(s);
    }
};

inline void DisposeInline(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// bt with a 32-bit register operand: bit offset modulo 32.
inline bool Bt32(std::uint32_t mask, std::uint32_t bit) { return ((mask >> (bit & 31u)) & 1u) != 0; }
// bt with a 64-bit register operand: bit offset modulo 64.
inline bool Bt64(std::uint64_t mask, std::uint64_t bit) { return ((mask >> (bit & 63u)) & 1u) != 0; }

inline std::uint64_t RecordCount(const ItemSortOwner453* o) {
    std::int64_t bytes = o->items_end - o->items_begin;
    return static_cast<std::uint64_t>(bytes >> 3) * 0xaf8af8af8af8af8bull;
}

}  // namespace

// ---------------------------------------------------------------------------
// std::function invokers (lambda captures an int)

// 0x140786470
float ZoomLambda_InvokeFloat(const std::int32_t* cap) { return static_cast<float>(*cap); }
// 0x140786480 (not hooked: 3-byte entry, build cannot patch)
std::uint32_t ZoomLambda_InvokeInt_480(const std::uint32_t* cap) { return *cap; }
// 0x140786490 (not hooked: 3-byte entry, build cannot patch)
std::uint32_t ZoomLambda_InvokeInt_490(const std::uint32_t* cap) { return *cap; }
// 0x1407864a0 (not hooked: 3-byte entry, build cannot patch)
std::uint32_t ZoomLambda_InvokeInt_4a0(const std::uint32_t* cap) { return *cap; }

// ---------------------------------------------------------------------------
// std::_Function_handler<...>::_M_manager for the four
// GetBestWorldZoomForThisScreenSize lambdas (int capture, stored locally).
namespace {
inline bool IntLambdaManager(void** dest, std::uint32_t* src, std::int32_t op, void* typeinfo) {
    if (op == 0) {
        *dest = typeinfo;  // __get_type_info
        return false;
    }
    if (op == 1) {
        *dest = src;  // __get_functor_ptr
    } else if (op == 2) {
        *reinterpret_cast<std::uint32_t*>(dest) = *src;  // __clone_functor
    }
    return false;
}
}  // namespace

// 0x1407864b0
bool ZoomLambda1_Manager(void** dest, std::uint32_t* src, std::int32_t op) {
    return IntLambdaManager(dest, src, op, GB_GP(char, 0x140caa878));
}
// 0x1407864f0
bool ZoomLambda2_Manager(void** dest, std::uint32_t* src, std::int32_t op) {
    return IntLambdaManager(dest, src, op, GB_GP(char, 0x140caa868));
}
// 0x140786530
bool ZoomLambda3_Manager(void** dest, std::uint32_t* src, std::int32_t op) {
    return IntLambdaManager(dest, src, op, GB_GP(char, 0x140caa858));
}
// 0x140786570
bool ZoomLambda4_Manager(void** dest, std::uint32_t* src, std::int32_t op) {
    return IntLambdaManager(dest, src, op, GB_GP(char, 0x140caa848));
}

// 0x1407865b0: 48-bit LCG step (lrand48 algorithm) on the state at *[0x140d04bc0].
std::uint64_t Lrand48Step() {
    std::uint64_t* st = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (0x5deece66dull * *st + 0xb) & 0xffffffffffffull;
    *st = v;
    return v >> 17;
}

// 0x1407865e0: _M_manager of gt::GetRandomPart[abi:cxx11](std::function<int(int)> const&)::{lambda()#1}
// (empty lambda: clone/destroy are no-ops).
bool RandomPartLambda1_Manager(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140caa838);
        return false;
    }
    if (op == 1) *dest = src;
    return false;
}

// ---------------------------------------------------------------------------
// 0x140786610: sort key of one 0x118-byte record.
std::int32_t RecordSortKey(char* rec) {
    std::uint32_t v2 = sub_14073eba0(rec, 0);   // ebp
    std::int32_t v3 = static_cast<std::int32_t>(sub_14073eba0(rec, 4));  // r12d
    RawString name;
    sub_1408285d0(&name, rec, 1);
    StrGuard453 guard{&name, true};
    std::int32_t result;   // ebx
    std::int32_t esi;

    std::uint64_t len = name.n;
    if (len == 0) goto L730;
    {
        std::uint64_t n10 = len <= 10 ? len : 10;
        std::int32_t cmp10 = gb453_memcmp(name.p, GB_GP(const char, 0x140caa540), n10);  // "Superpower"
        if (cmp10 == 0 && static_cast<std::int32_t>(n10) == 10) {
            if (v2 == 0xa44) { result = 0x4606; goto done; }
            if (v2 > 0xa44) {
                result = 0x4607;
                if (v2 == 0xaa6) goto done;
                goto L7a8;
            }
            result = 0x4605;
            if (v2 == 0x98e) goto done;
            if (v2 == 0x9d6) { result = 0x4606; goto done; }
        L7a8: {
                std::int32_t t = static_cast<std::int32_t>(v2 - 0x8f4);
                result = t / 2 + 0x45ec;
                goto done;
            }
        }
        std::uint64_t n12 = len > 12 ? 12 : len;
        std::uint32_t rest = static_cast<std::uint32_t>(n12 - 12);
        std::uint32_t cmp12 = static_cast<std::uint32_t>(
            gb453_memcmp(name.p, GB_GP(const char, 0x140caa54b), n12));  // "Cosmic Power"
        if ((cmp12 | rest) == 0) {
            std::int32_t t = static_cast<std::int32_t>(v2 - 0xc4c);
            result = t / 2 + 0x4646;
            goto done;
        }
    }

L730:
    if (v3 == 0x2c) { esi = 0x3e9; goto L75f; }
    esi = v3 * 1000;
    if (v3 > 0x44) goto L7e0;
    if ((v3 & ~8) != 0x15) goto L9dc;
    esi = 0x4268;
L75f:
    if (v2 == 0x263) goto L8e0;
    if (v3 == 0x38) goto L8e0;
    if (v3 != 0x26) goto L9a6;
    esi = 0x2af8;
L784:
    result = static_cast<std::int32_t>(sub_14073ead0(rec, 0x60) + static_cast<std::uint32_t>(esi));
    goto done;

L7e0:
    if (v3 <= 0x5a) goto L810;
    if (v3 != 0x5d) goto L8ea;
    if (v2 == 0x263) goto L8e0;
    {
        std::uint64_t bit = 2;
        esi = 0x3e80;
        if (Bt64(0xdf3, bit)) goto L910;
        goto L964;
    }

L810:
    if (!Bt32(0x202485, static_cast<std::uint32_t>(v3 - 0x45))) goto L8b0;
    if (v3 == 0x46) goto L8c0;
    esi = 0x4268;
L832: {
        std::uint32_t t = static_cast<std::uint32_t>(v3 - 0x1a);
        if (t > 0x3a) goto L75f;
        if (!Bt64(0x400000000020001ull, t)) goto L75f;
    }
    if (v2 == 0x263) goto L8e0;
    esi = 0x7d0;
    if (v3 == 0x1a) goto L784;
L86f:
    if (Bt64(0x404561df0e08d331ull, static_cast<std::uint32_t>(v3 - 0x1b))) {
        v3 -= 0x21;
        esi = 0x2ee0;
        if (static_cast<std::uint32_t>(v3) > 0x19) goto L910;
        goto L897;
    }
    goto L944;
L897:
    if (Bt32(0x243c003, static_cast<std::uint32_t>(v3))) esi = 0x2710;
    goto L784;

L8b0:
    if (v3 > 0x49) goto L920;
    if (v3 != 0x46) goto L75f;
L8c0:
    esi = 0x3e80;
    if (v2 != 0x263) goto L784;
L8e0:
    result = 0x4a37;
    goto done;

L8ea:
    if (v2 == 0x263) goto L8e0;
    {
        std::uint32_t t = static_cast<std::uint32_t>(v3 - 0x5b);
        if (t > 0xb) goto L784;
        if (!Bt64(0xdf3, t)) goto L964;
    }
L910:
    esi = 0x2ee0;
    goto L784;

L920:
    if (v3 > 0x56) goto L832;
    if (Bt32(0x1801, static_cast<std::uint32_t>(v3 - 0x4a))) esi = 0x4268;
    goto L832;

L944:
    if (v3 > 0x1c) goto L954;
    esi = 0x4650;
    goto L784;
L954:
    if (v3 == 0x40) { esi = 0x9088; goto L784; }
    if (v3 <= 0x20) goto L784;
L964:
    if (v3 > 0x3a) goto L978;
    v3 -= 0x21;
    goto L897;
L978:
    v3 -= 0x53;
    if (static_cast<std::uint32_t>(v3) > 5) goto L784;
    if (Bt32(0x31, static_cast<std::uint32_t>(v3))) esi = 0x2710;
    goto L784;

L9a6:
    if (static_cast<std::uint32_t>(v3) > 0x59) goto L784;
    if (static_cast<std::uint32_t>(v3) > 0x1a) goto L86f;
L9ba:
    if (Bt32(0x10c00000, static_cast<std::uint32_t>(v3))) esi = 0x4650;
    if (v3 == 0x14) esi = 0x1a5e0;
    goto L784;

L9dc:
    if (v3 == 0x2d) {
        if (v2 == 0x263) goto L8e0;
        esi = 0x1770;
        goto L86f;
    }
    if (v3 == 0x19) {
        if (v2 == 0x263) goto L8e0;
        esi = 0x3e80;
        goto L9ba;
    }
    if (v3 != 0x18) goto L832;
    if (v2 == 0x263) goto L8e0;
    esi = 0x1b58;
    goto L784;

done:
    guard.armed = false;
    DisposeInline(&name);
    return result;
}

// Comparator body (0x140786a50 without the call): records a/b by index.
// Inlined copies of this exist in 0x140786c00 and 0x140786fc0.
static bool RecordLess(ItemSortOwner453* owner, std::uint16_t a, std::uint16_t b) {
    std::uint64_t ua = a, ub = b;
    std::uint64_t mx = ua >= ub ? ua : ub;
    if (!(mx < RecordCount(owner))) return a < b;
    char* base = owner->items_begin;
    char* ra = base + ua * 0x118;
    char* rb = base + ub * 0x118;
    std::int32_t ka = sub_140786610(ra);
    std::int32_t kb = sub_140786610(rb);
    if (ka != kb) return ka < kb;
    RawString sb;
    sub_14073ec30(&sb, rb, 0x10);
    StrGuard453 g{&sb, true};
    RawString sa;
    sub_14073ec30(&sa, ra, 0x10);
    g.armed = false;
    std::uint64_t la = sa.n, lb = sb.n;
    std::uint64_t n = la <= lb ? la : lb;
    bool less;
    std::int32_t r = 0;
    if (n != 0) r = gb453_memcmp(sa.p, sb.p, n);
    if (r != 0) {
        less = (static_cast<std::uint32_t>(r) >> 31) != 0;
    } else {
        std::int64_t d = static_cast<std::int64_t>(la - lb);
        if (d > 0x7fffffffll) less = false;
        else if (d < -0x80000000ll) less = true;
        else less = static_cast<std::int32_t>(d) < 0;
    }
    DisposeInline(&sa);
    DisposeInline(&sb);
    return less;
}

// 0x140786a50
bool RecordIndexLess(ItemSortOwner453* owner, std::uint16_t a, std::uint16_t b) {
    return RecordLess(owner, a, b);
}

namespace {
inline std::uint16_t Idx(const std::uint32_t* p) { return *reinterpret_cast<const std::uint16_t*>(p); }

// std::move / std::move_backward of trivially copyable 4-byte elements.
inline void MoveRange(std::uint32_t* dst, std::uint32_t* first, std::uint32_t* last) {
    std::int64_t n = reinterpret_cast<char*>(last) - reinterpret_cast<char*>(first);
    if (n > 4) gb453_memmove(dst, first, static_cast<std::uint64_t>(n));
    else if (n == 4) *dst = *first;
}
}  // namespace

// 0x140786c00: std::__merge_adaptive(first, middle, last, len1, len2, buffer, comp)
void MergeAdaptive(std::uint32_t* first, std::uint32_t* middle, std::uint32_t* last, std::int64_t len1,
                   std::int64_t len2, std::uint32_t* buffer, ItemSortOwner453* comp) {
    if (len1 <= len2) {
        std::int64_t n = reinterpret_cast<char*>(middle) - reinterpret_cast<char*>(first);
        std::uint32_t* buf_end;
        if (n > 4) {
            buf_end = reinterpret_cast<std::uint32_t*>(reinterpret_cast<char*>(buffer) + n);
            gb453_memmove(buffer, first, static_cast<std::uint64_t>(n));
        } else if (n == 4) {
            buf_end = buffer + 1;
            *buffer = *first;
        } else {
            return;
        }
        // std::__move_merge_adaptive(buffer, buf_end, middle, last, first, comp)
        std::uint32_t* f1 = buffer;
        std::uint32_t* f2 = middle;
        std::uint32_t* res = first;
        while (f2 != last) {
            if (sub_140786a50(comp, Idx(f2), Idx(f1))) {
                *res = *f2;
                ++f2;
            } else {
                *res = *f1;
                ++f1;
                if (f1 == buf_end) return;
            }
            ++res;
        }
        if (f1 != buf_end) MoveRange(res, f1, buf_end);
        return;
    }

    std::int64_t n = reinterpret_cast<char*>(last) - reinterpret_cast<char*>(middle);
    std::uint32_t* buf_end;
    if (n > 4) {
        gb453_memmove(buffer, middle, static_cast<std::uint64_t>(n));
        if (first == middle) {
            gb453_memmove(reinterpret_cast<char*>(last) - n, buffer, static_cast<std::uint64_t>(n));
            return;
        }
        buf_end = reinterpret_cast<std::uint32_t*>(reinterpret_cast<char*>(buffer) + n);
    } else {
        if (n != 4) return;
        std::uint32_t v = *middle;
        buf_end = buffer + 1;
        *buffer = v;
        if (first == middle) {
            last[-1] = v;
            return;
        }
    }
    // std::__move_merge_adaptive_backward(first, middle, buffer, buf_end, last, comp)
    std::uint32_t* last1 = middle - 1;
    std::uint32_t* last2 = buf_end - 1;
    std::uint32_t* res = last;
    for (;;) {
        if (RecordLess(comp, Idx(last2), Idx(last1))) {
            *--res = *last1;
            if (last1 == first) {
                std::uint32_t* e = last2 + 1;
                std::int64_t m = reinterpret_cast<char*>(e) - reinterpret_cast<char*>(buffer);
                std::uint32_t* dst = reinterpret_cast<std::uint32_t*>(reinterpret_cast<char*>(res) - m);
                if (m > 4) gb453_memmove(dst, buffer, static_cast<std::uint64_t>(m));
                else if (m == 4) *dst = *buffer;
                return;
            }
            --last1;
        } else {
            *--res = *last2;
            if (buffer == last2) return;
            --last2;
        }
    }
}

// 0x140786fc0: std::__merge_without_buffer(first, middle, last, len1, len2, comp)
// (tail recursion turned into a loop, as in the binary).
void MergeWithoutBuffer(std::uint32_t* first, std::uint32_t* middle, std::uint32_t* last, std::int64_t len1,
                        std::int64_t len2, ItemSortOwner453* comp) {
    if (len1 == 0 || len2 == 0) return;
    while (len1 + len2 != 2) {
        std::uint32_t* first_cut;
        std::uint32_t* second_cut;
        std::int64_t len11, len22;
        if (len2 < len1) {
            len11 = len1 / 2;
            first_cut = first + len11;
            // std::__lower_bound(middle, last, *first_cut, comp)
            second_cut = middle;
            std::int64_t len = (reinterpret_cast<char*>(last) - reinterpret_cast<char*>(middle)) >> 2;
            if (reinterpret_cast<char*>(last) - reinterpret_cast<char*>(middle) > 0) {
                while (len > 0) {
                    std::int64_t half = len >> 1;
                    std::uint32_t* mid = second_cut + half;
                    if (RecordLess(comp, Idx(mid), Idx(first_cut))) {
                        second_cut = mid + 1;
                        len = len - half - 1;
                    } else {
                        len = half;
                    }
                }
                len22 = (reinterpret_cast<char*>(second_cut) - reinterpret_cast<char*>(middle)) >> 2;
            } else {
                len22 = 0;
            }
        } else {
            len22 = len2 / 2;
            second_cut = middle + len22;
            // std::__upper_bound(first, middle, *second_cut, comp)
            first_cut = first;
            if (reinterpret_cast<char*>(middle) - reinterpret_cast<char*>(first) > 0) {
                std::int64_t len = (reinterpret_cast<char*>(middle) - reinterpret_cast<char*>(first)) >> 2;
                while (len > 0) {
                    std::int64_t half = len >> 1;
                    std::uint32_t* mid = first_cut + half;
                    if (RecordLess(comp, Idx(second_cut), Idx(mid))) {
                        len = half;
                    } else {
                        first_cut = mid + 1;
                        len = len - half - 1;
                    }
                }
                len11 = (reinterpret_cast<char*>(first_cut) - reinterpret_cast<char*>(first)) >> 2;
            } else {
                len11 = 0;
            }
        }
        bool done2 = len2 == len22;
        len2 -= len22;
        bool done1 = len1 == len11;
        len1 -= len11;
        std::uint32_t* new_middle = sub_1407862c0(first_cut, middle, second_cut);
        MergeWithoutBuffer(first, first_cut, new_middle, len11, len22, comp);
        first = new_middle;
        if (done1 || done2) return;
        middle = second_cut;
    }
    if (sub_140786a50(comp, Idx(middle), Idx(first))) {
        std::uint32_t t = *first;
        *first = *middle;
        *middle = t;
    }
}

}  // namespace gt::avatar

GB_HOOK(0x140786470, gt::avatar::ZoomLambda_InvokeFloat)
GB_HOOK(0x1407864b0, gt::avatar::ZoomLambda1_Manager)
GB_HOOK(0x1407864f0, gt::avatar::ZoomLambda2_Manager)
GB_HOOK(0x140786530, gt::avatar::ZoomLambda3_Manager)
GB_HOOK(0x140786570, gt::avatar::ZoomLambda4_Manager)
GB_HOOK(0x1407865b0, gt::avatar::Lrand48Step)
GB_HOOK(0x1407865e0, gt::avatar::RandomPartLambda1_Manager)
GB_HOOK(0x140786610, gt::avatar::RecordSortKey)
GB_HOOK(0x140786a50, gt::avatar::RecordIndexLess)
GB_HOOK(0x140786c00, gt::avatar::MergeAdaptive)
GB_HOOK(0x140786fc0, gt::avatar::MergeWithoutBuffer)
