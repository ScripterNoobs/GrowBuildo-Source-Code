// Batch gt-0455 (index 454): gt-app functions 0x140787650..0x14078e1fc.
//
// Contents (translated from out/cache/text.dis and the ida-full Hex-Rays
// output; every function with Hex-Rays warnings was re-read in assembly):
//   * std::stable_sort machinery over the 4-byte inventory entry vector
//     ({u16 item id, u8 count, u8 flags}) with the item-ordering lambda
//     (category key from 0x140786610, then the item name string, field 16 of
//     the item record's std::map<u32, std::string> at +0xf0): merge with
//     resize (0x140787650), insertion sort (0x14078a830), in-place stable
//     sort (0x14078ac60), merge sort with buffer (0x14078b460), adaptive
//     resize (0x14078c340) and the stable_sort entry (0x14078c440).  LTO
//     inlined the comparator in three different ways (out-of-line string
//     helper 0x14073ec30, _M_construct 0x1400883a0, inline copy
//     constructor); each call site keeps its own variant.
//   * HSV->RGB with saturating float->int (0x140787fe0), render-layer
//     records (40 bytes) for pets / items: 0x1407882f0, 0x140788a50
//     (_M_realloc_append), 0x140788bb0 (push helper), 0x140788c90 (item layer
//     builder), pet renderer texture loading (0x140788650).
//   * inventory display metrics (0x14078a120), quick-slot fill (0x14078a730),
//     inventory payload parser (0x14078d390), weight label (0x14078cfa0).
//   * display-scale helpers (0x14078c5f0, 0x14078c7b0, 0x14078c940),
//     _putenv_s("GT_LUA_FISHING_VERIFY", "1") (0x14078cac0), absolute-path
//     test (0x14078cb00), realpath via GetFinalPathNameByHandleA
//     (0x14078cb50).
//   * std::function managers / invokers of gt::BattlePetDefList,
//     gt::TileExtra and gt::AvatarClothingOwner lambdas, the 48-bit LCG,
//     bounded RNG, pet registry teardown (0x14078daa0) and weighted pet
//     selection (0x14078dd10), NetAvatar raw +0x1150 accessors.
//
// Exception landing pads (exception-object release, local std::string /
// std::vector / std::function destruction, result-object destruction) are
// reproduced with RAII guards in the original order.
#include <climits>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_454_types.hpp"

using gt::inventory::b454::FnManager;
using gt::inventory::b454::RenderLayer;
using gt::inventory::b454::StdFunctionRep;
using gt::inventory::b454::StdStringRep;
using gt::inventory::b454::VecRep;

extern "C" {
// ---- runtime (original instances)
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
void* sub_140af20a0(std::uint64_t size, const void* nothrow_tag);       // operator new(size_t, nothrow_t const&)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* ex);                                           // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);       // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                        // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                         // ~invalid_argument
void sub_140aa9330(void* self, const char* msg);                        // std::out_of_range(const char*)
void sub_140aa9490(void* self);                                         // ~out_of_range
[[noreturn]] void sub_140b99cb0();                                      // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);                      // std::__throw_length_error
void sub_140acf650(void* str);                                          // string::_M_dispose
char* sub_140ad2550(void* str, std::uint64_t* capacity, std::uint64_t old_capacity);  // string::_M_create
void sub_1400883a0(void* str, const char* data, std::uint64_t len);     // string::_M_construct<true>
void sub_140ad2260(void* str, std::uint64_t n);                         // string::reserve
void* sub_140ad0ee0(void* str, const char* s);                          // string::append(const char*)
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);         // string::_M_append
void* sub_140ad3540(void* dst, void* src);                              // string::operator=(string&&)
void* sub_140085a30(void* out, const char* lhs, const void* rhs);       // operator+(const char*, const string&)
void* sub_140a3af40(void* out, const void* str, std::uint64_t pos, std::uint64_t n);  // string::substr
void* sub_140ad1580(void* str, std::uint64_t pos, const char* s);       // string::insert(pos, const char*)
void* sub_140ad27c0(void* out, void* src);                              // string move constructor
void* sub_140ad0e60(void* str, std::uint64_t pos, std::uint64_t n);     // string::erase
void* sub_140158c50(void* out, const char* s);                          // string(const char*)
std::int32_t sub_140158f90(const char* data, std::uint64_t size, std::uint64_t pos, std::uint64_t n,
                           const char* s);                              // compare(pos, n, s)
void* sub_1404b57f0(void* vec, std::uint64_t n);                        // vector<char>::resize
void sub_14009cd40(void* vec, const void* elem);                        // vector<u32>::_M_realloc_append
void sub_140b71360(void* fns);                                          // destroys the 4 std::function locals

// ---- game
std::uint8_t sub_14073eb40(const void* rec, std::uint64_t off);         // item record byte field
std::uint32_t sub_14073eba0(const void* rec, std::uint64_t off);        // item record u32 field
void* sub_14073ec30(void* out, const void* rec, std::uint32_t key);     // item record string field
std::uint32_t sub_14073e870(const void* p);                             // unaligned u32 read
std::int32_t sub_140786610(const void* rec);                            // item category sort key
bool sub_140786a50(void* comp, std::uint16_t a, std::uint16_t b);       // item ordering lambda
std::uint32_t* sub_1407862c0(std::uint32_t* first, std::uint32_t* middle, std::uint32_t* last);  // std::rotate
void sub_140786c00(std::uint32_t* first, std::uint32_t* middle, std::uint32_t* last, std::int64_t len1,
                   std::int64_t len2, std::uint32_t* buffer, void* comp);  // __merge_adaptive
void sub_140786fc0(std::uint32_t* first, std::uint32_t* middle, std::uint32_t* last, std::int64_t len1,
                   std::int64_t len2, void* comp);                       // __merge_without_buffer
void* sub_1407926c0(void* out, void* in, void* provider);               // resolve resource path
std::int32_t sub_140781900(std::uint32_t item_id);

// std::function managers / invokers (address only)
void sub_1407864a0();
void sub_1407864b0();
void sub_140786490();
void sub_1407864f0();
void sub_140786480();
void sub_140786530();
void sub_140786470();
void sub_140786570();

// ---- this batch (through the original entries)
void sub_140787650(std::uint32_t* first, std::uint32_t* middle, std::uint32_t* last, std::int64_t len1,
                   std::int64_t len2, std::uint32_t* buffer, std::int64_t buffer_size, void* comp);
std::int32_t sub_140787fe0(float h, float s, float v, std::int32_t* r, std::int32_t* g, std::int32_t* b);
VecRep* sub_1407882f0(VecRep* out, void* db, std::int32_t id, float scale, float* y, float x,
                      std::int32_t flag);
void sub_140788a50(VecRep* v, const RenderLayer* e);
void sub_140788bb0(VecRep* v, float* px, float* py, float* pz, std::uint8_t* pflag, std::int32_t a,
                   std::int32_t b, std::int32_t c, std::uint32_t color, float dx, float dy,
                   std::uint8_t use_flag, std::uint8_t flag24);
void* sub_14078a730(void* inv, void* db);
void sub_14078a830(std::uint32_t* first, std::uint32_t* last, void* comp);
void sub_14078ac60(std::uint32_t* first, std::uint32_t* last, void* comp);
void sub_14078b460(std::uint32_t* first, std::uint32_t* last, std::uint32_t* buffer, void* comp);
void sub_14078c340(std::uint32_t* first, std::uint32_t* last, std::uint32_t* buffer,
                   std::int64_t buffer_size, void* comp);
float sub_14078c7b0(void* fns);
bool sub_14078d900(void* dest, const void* src, std::int32_t op);
std::uint64_t sub_14078d930(const void* functor);

// ---- Win32 / CRT imports (original IAT)
__declspec(dllimport) void* __stdcall CreateFileA(const char* name, unsigned long access, unsigned long share,
                                                  void* sa, unsigned long disposition, unsigned long flags,
                                                  void* tmpl);
__declspec(dllimport) unsigned long __stdcall GetFinalPathNameByHandleA(void* h, char* path, unsigned long cch,
                                                                        unsigned long flags);
__declspec(dllimport) unsigned long __stdcall GetLastError(void);
__declspec(dllimport) int __stdcall CloseHandle(void* h);
__declspec(dllimport) int _putenv_s(const char* name, const char* value);
__declspec(dllimport) int* _errno(void);
}

namespace gt::inventory {
namespace {

using u32p = std::uint32_t*;

// ---------------------------------------------------------------- helpers

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa9330(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

inline void StrDispose(StdStringRep* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// Disposes a local std::string on every exit while armed.
struct StrGuard {
    StdStringRep* s;
    ~StrGuard() {
        if (s != nullptr) StrDispose(s);
    }
};

// Destroys a std::function (manager op 3) on unwind while armed.
struct FnGuard {
    StdFunctionRep* f;
    ~FnGuard() {
        if (f != nullptr && f->manager != nullptr) reinterpret_cast<FnManager>(f->manager)(f, f, 3);
    }
};

// Frees a vector's storage on unwind while armed.
struct VecGuard {
    VecRep* v;
    ~VecGuard() {
        if (v != nullptr && v->begin != nullptr)
            sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
    }
};

// Number of 280-byte item records in the item database (vector at +8).
inline std::uint64_t ItemCount(const void* db) {
    const char* b = GB_FIELD(char* const, db, 0x8);
    const char* e = GB_FIELD(char* const, db, 0x10);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(e - b) >> 3) * 0xaf8af8af8af8af8bull;
}

inline char* ItemRec(const void* db, std::uint64_t id) {
    return GB_FIELD(char* const, db, 0x8) + 280 * id;
}

inline std::uint16_t SlotId(const std::uint32_t* p) {
    return *reinterpret_cast<const std::uint16_t*>(p);
}

// libstdc++ basic_string::compare.
std::int32_t StrCompare(const StdStringRep* a, const StdStringRep* b) {
    std::uint64_t la = a->size;
    std::uint64_t lb = b->size;
    std::uint64_t n = la <= lb ? la : lb;
    if (n != 0) {
        std::int32_t r = std::memcmp(a->ptr, b->ptr, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(la - lb);
    if (d > 0x7fffffffll) return INT_MAX;
    if (d < -0x80000000ll) return INT_MIN;
    return static_cast<std::int32_t>(d);
}

// Node of the item record's std::map<u32, std::string> (header +0xf0,
// root +0xf8) holding key 16, or nullptr.
const char* Key16Node(const char* rec) {
    const char* header = rec + 0xf0;
    const char* node = GB_FIELD(char* const, rec, 0xf8);
    const char* cand = header;
    while (node != nullptr) {
        if (GB_FIELD(const std::uint32_t, node, 0x20) > 15u) {
            cand = node;
            node = GB_FIELD(char* const, node, 0x10);
        } else {
            node = GB_FIELD(char* const, node, 0x18);
        }
    }
    if (cand == header || GB_FIELD(const std::uint32_t, cand, 0x20) > 16u) return nullptr;
    return cand;
}

enum class StrMode { kOutOfLine, kConstruct, kCopy };

template <StrMode M>
void MakeKey16String(StdStringRep* s, const char* rec) {
    if constexpr (M == StrMode::kOutOfLine) {
        sub_14073ec30(s, rec, 16);
    } else {
        const char* node = Key16Node(rec);
        s->ptr = s->buf;
        if (node == nullptr) {
            s->buf[0] = 0;
            s->size = 0;
            return;
        }
        const char* src = GB_FIELD(char* const, node, 0x28);
        std::uint64_t len = GB_FIELD(const std::uint64_t, node, 0x30);
        if constexpr (M == StrMode::kConstruct) {
            sub_1400883a0(s, src, len);
        } else {
            // inline copy constructor: copies the terminator with the data
            std::uint64_t cap = len;
            char* p = s->buf;
            if (len > 15) {
                p = sub_140ad2550(s, &cap, 0);
                s->ptr = p;
                s->capacity = cap;
            }
            if (cap == 0)
                p[0] = src[0];
            else if (cap != ~0ull)
                std::memcpy(p, src, cap + 1);
            s->size = cap;
        }
    }
}

// The item ordering lambda (captures the item database).
template <StrMode M>
bool ItemLess(void* db, std::uint16_t a, std::uint16_t b) {
    std::uint64_t n = ItemCount(db);
    std::uint64_t m = a >= b ? a : b;
    if (m >= n) return a < b;
    char* base = GB_FIELD(char*, db, 0x8);
    char* ra = base + 280ull * a;
    char* rb = base + 280ull * b;
    std::int32_t ka = sub_140786610(ra);
    std::int32_t kb = sub_140786610(rb);
    if (ka != kb) return ka < kb;
    StdStringRep sb;
    MakeKey16String<M>(&sb, rb);
    StrGuard gb{&sb};
    StdStringRep sa;
    MakeKey16String<M>(&sa, ra);
    StrGuard ga{&sa};
    return StrCompare(&sa, &sb) < 0;
}

// std::move / std::move_backward on the trivially copyable 4-byte entries.
inline u32p MoveFwd(u32p dst, u32p first, u32p last) {
    std::int64_t n = last - first;
    if (n > 1)
        std::memmove(dst, first, static_cast<std::uint64_t>(n) * 4);
    else if (n == 1)
        *dst = *first;
    return dst + n;
}

inline u32p MoveBwd(u32p first, u32p last, u32p dlast) {
    std::int64_t n = last - first;
    if (n > 1)
        std::memmove(dlast - n, first, static_cast<std::uint64_t>(n) * 4);
    else if (n == 1)
        *(dlast - 1) = *first;
    return dlast - n;
}

inline void PushLayer(VecRep* v, const RenderLayer* e) {
    if (v->end == v->cap) {
        sub_140788a50(v, e);
        return;
    }
    *reinterpret_cast<RenderLayer*>(v->end) = *e;
    v->end += sizeof(RenderLayer);
}

}  // namespace

// ============================================================ sort machinery

// 0x140787650: std::__merge_adaptive_resize for the inventory entries.
void MergeAdaptiveResize(u32p first, u32p middle, u32p last, std::int64_t len1, std::int64_t len2, u32p buffer,
                         std::int64_t buffer_size, void* comp) {
    for (;;) {
        std::int64_t shorter = len1 <= len2 ? len1 : len2;
        if (buffer_size >= shorter) {
            sub_140786c00(first, middle, last, len1, len2, buffer, comp);
            return;
        }
        u32p first_cut;
        u32p second_cut;
        std::int64_t len11;
        std::int64_t len22;
        if (len1 > len2) {
            len11 = len1 / 2;
            first_cut = first + len11;
            second_cut = middle;
            std::int64_t len = last - middle;
            while (len > 0) {
                std::int64_t half = len >> 1;
                u32p mid = second_cut + half;
                if (ItemLess<StrMode::kOutOfLine>(comp, SlotId(mid), SlotId(first_cut))) {
                    second_cut = mid + 1;
                    len = len - half - 1;
                } else {
                    len = half;
                }
            }
            len22 = second_cut - middle;
        } else {
            len22 = len2 / 2;
            second_cut = middle + len22;
            first_cut = first;
            std::int64_t len = middle - first;
            while (len > 0) {
                std::int64_t half = len >> 1;
                u32p mid = first_cut + half;
                if (ItemLess<StrMode::kOutOfLine>(comp, SlotId(second_cut), SlotId(mid))) {
                    len = half;
                } else {
                    first_cut = mid + 1;
                    len = len - half - 1;
                }
            }
            len11 = first_cut - first;
        }
        // __rotate_adaptive(first_cut, middle, second_cut, len1 - len11, len22, buffer, buffer_size)
        std::int64_t rl1 = len1 - len11;
        u32p new_middle;
        if (rl1 > len22 && len22 <= buffer_size) {
            if (len22 != 0) {
                u32p buffer_end = MoveFwd(buffer, middle, second_cut);
                MoveBwd(first_cut, middle, second_cut);
                new_middle = MoveFwd(first_cut, buffer, buffer_end);
            } else {
                new_middle = first_cut;
            }
        } else if (rl1 <= buffer_size) {
            if (rl1 != 0) {
                u32p buffer_end = MoveFwd(buffer, first_cut, middle);
                MoveFwd(first_cut, middle, second_cut);
                new_middle = MoveBwd(buffer, buffer_end, second_cut);
            } else {
                new_middle = second_cut;
            }
        } else {
            new_middle = sub_1407862c0(first_cut, middle, second_cut);
        }
        sub_140787650(first, first_cut, new_middle, len11, len22, buffer, buffer_size, comp);
        first = new_middle;
        middle = second_cut;
        len1 = rl1;
        len2 = len2 - len22;
    }
}

// 0x14078a830: std::__insertion_sort (out-of-line ordering call against the
// first element, inlined ordering in the unguarded linear insert).
void InsertionSort(u32p first, u32p last, void* comp) {
    if (first == last) return;
    u32p i = first + 1;
    if (i == last) return;
    for (; i != last; ++i) {
        bool lt = sub_140786a50(comp, SlotId(i), SlotId(first));
        std::uint16_t hi = reinterpret_cast<std::uint16_t*>(i)[1];
        std::uint16_t lo = SlotId(i);
        if (lt) {
            MoveBwd(first, i, i + 1);
            reinterpret_cast<std::uint16_t*>(first)[0] = lo;
            reinterpret_cast<std::uint16_t*>(first)[1] = hi;
        } else {
            u32p p = i;
            while (ItemLess<StrMode::kConstruct>(comp, lo, SlotId(p - 1))) {
                *p = *(p - 1);
                --p;
            }
            reinterpret_cast<std::uint16_t*>(p)[0] = lo;
            reinterpret_cast<std::uint16_t*>(p)[1] = hi;
        }
    }
}

// 0x14078ac60: std::__inplace_stable_sort.
void InplaceStableSort(u32p first, u32p last, void* comp) {
    if (last - first < 15) {
        sub_14078a830(first, last, comp);
        return;
    }
    u32p middle = first + (last - first) / 2;
    sub_14078ac60(first, middle, comp);
    sub_14078ac60(middle, last, comp);
    sub_140786fc0(first, middle, last, middle - first, last - middle, comp);
}

namespace {

// std::__move_merge; kInline selects the inlined ordering (copy-constructed
// name strings) used by the full-pair loops, otherwise the out-of-line call.
template <bool kInline>
u32p MoveMerge(u32p f1, u32p l1, u32p f2, u32p l2, u32p out, void* comp) {
    while (f1 != l1 && f2 != l2) {
        bool lt = kInline ? ItemLess<StrMode::kCopy>(comp, SlotId(f2), SlotId(f1))
                          : sub_140786a50(comp, SlotId(f2), SlotId(f1));
        if (lt) {
            *out = *f2;
            ++f2;
        } else {
            *out = *f1;
            ++f1;
        }
        ++out;
    }
    out = MoveFwd(out, f1, l1);
    return MoveFwd(out, f2, l2);
}

// std::__merge_sort_loop.
void MergeSortLoop(u32p first, u32p last, u32p result, std::int64_t step, void* comp) {
    std::int64_t two_step = 2 * step;
    while (last - first >= two_step) {
        result = MoveMerge<true>(first, first + step, first + step, first + two_step, result, comp);
        first += two_step;
    }
    std::int64_t rem = last - first;
    if (rem > step) rem = step;
    MoveMerge<false>(first, first + rem, first + rem, last, result, comp);
}

}  // namespace

// 0x14078b460: std::__merge_sort_with_buffer (chunk size 7).
void MergeSortWithBuffer(u32p first, u32p last, u32p buffer, void* comp) {
    std::int64_t len = last - first;
    u32p buffer_last = buffer + len;
    {
        u32p f = first;
        while (last - f >= 7) {
            sub_14078a830(f, f + 7, comp);
            f += 7;
        }
        sub_14078a830(f, last, comp);
    }
    std::int64_t step = 7;
    while (step < len) {
        MergeSortLoop(first, last, buffer, step, comp);
        step *= 2;
        MergeSortLoop(buffer, buffer_last, first, step, comp);
        step *= 2;
    }
}

// 0x14078c340: std::__stable_sort_adaptive_resize.
void StableSortAdaptiveResize(u32p first, u32p last, u32p buffer, std::int64_t buffer_size, void* comp) {
    std::int64_t len = (last - first + 1) / 2;
    u32p middle = first + len;
    if (len > buffer_size) {
        sub_14078c340(first, middle, buffer, buffer_size, comp);
        sub_14078c340(middle, last, buffer, buffer_size, comp);
        sub_140787650(first, middle, last, middle - first, last - middle, buffer, buffer_size, comp);
    } else {
        sub_14078b460(first, middle, buffer, comp);
        sub_14078b460(middle, last, buffer, comp);
        sub_140786c00(first, middle, last, middle - first, last - middle, buffer, comp);
    }
}

namespace {
struct TempBufGuard {
    void* p;
    std::uint64_t bytes;
    bool armed;
    ~TempBufGuard() {
        if (armed) sub_140af1ff0(p, bytes);
    }
};
}  // namespace

// 0x14078c440: std::stable_sort of the inventory entry vector (+8) with a
// _Temporary_buffer.
void StableSortEntries(char* inv, void* comp) {
    u32p last = GB_FIELD(u32p, inv, 0x10);
    u32p first = GB_FIELD(u32p, inv, 0x8);
    if (first == last) return;
    std::int64_t bytes = reinterpret_cast<char*>(last) - reinterpret_cast<char*>(first);
    std::int64_t len = bytes >> 2;
    std::int64_t req = (len + 1) / 2;
    u32p buf = nullptr;
    std::int64_t n = 0;
    if (bytes > 0) {
        std::int64_t try_n = req;
        for (;;) {
            std::uint8_t nothrow_tag;
            buf = static_cast<u32p>(sub_140af20a0(static_cast<std::uint64_t>(try_n) * 4, &nothrow_tag));
            if (buf != nullptr) {
                n = try_n;
                break;
            }
            if (try_n == 1) break;
            try_n = (try_n + 1) >> 1;
        }
    }
    std::uint64_t buf_bytes = static_cast<std::uint64_t>(n) * 4;
    TempBufGuard bg{buf, buf_bytes, true};
    if (buf != nullptr) {
        buf[0] = *first;
        for (std::int64_t i = 1; i < n; ++i) buf[i] = buf[i - 1];
        *first = buf[n - 1];
        if (n == req) {
            u32p mid = first + n;
            sub_14078b460(first, mid, buf, comp);
            sub_14078b460(mid, last, buf, comp);
            sub_140786c00(first, mid, last, n, last - mid, buf, comp);
        } else {
            sub_14078c340(first, last, buf, n, comp);
        }
    } else if (req == 0) {
        sub_14078b460(first, first, nullptr, comp);
        sub_14078b460(first, last, nullptr, comp);
        sub_140786c00(first, first, last, 0, last - first, nullptr, comp);
    } else {
        sub_14078ac60(first, last, comp);
    }
    bg.armed = false;
    sub_140af1ff0(buf, buf_bytes);
}

// ============================================================ render layers

namespace {
inline std::int32_t SatF2I(float x) {
    if (__builtin_isnan(x)) return 0;
    if (x >= 2147483648.0f) return INT_MAX;
    if (-2147483648.0f >= x) return INT_MIN;
    return static_cast<std::int32_t>(x);
}
}  // namespace

// 0x140787fe0: HSV (h in degrees) -> RGB 0..255 with saturating conversion.
std::int32_t HsvToRgb(float h, float s, float v, std::int32_t* r, std::int32_t* g, std::int32_t* b) {
    if (0.0f >= s) {
        std::int32_t c = SatF2I(v * 255.0f);
        *b = c;
        *g = c;
        *r = c;
        return c;
    }
    float p = (1.0f - s) * v;
    float rr;
    float gg;
    float bb;
    if (360.0f > h) {
        float hh = h / 60.0f;
        if (-2147483648.0f >= hh) {
            rr = v;
            gg = p;
            bb = (1.0f - (hh + 2147483648.0f) * s) * v;
        } else {
            std::int32_t i = static_cast<std::int32_t>(hh);
            float f = hh - static_cast<float>(i);
            float q = (1.0f - s * f) * v;
            float t = (1.0f - (1.0f - f) * s) * v;
            switch (static_cast<std::uint32_t>(i)) {
                case 0:
                    rr = v;
                    gg = t;
                    bb = p;
                    break;
                case 1:
                    rr = q;
                    gg = v;
                    bb = p;
                    break;
                case 2:
                    rr = p;
                    gg = v;
                    bb = t;
                    break;
                case 3:
                    rr = p;
                    gg = q;
                    bb = v;
                    break;
                case 4:
                    rr = t;
                    gg = p;
                    bb = v;
                    break;
                default:
                    rr = v;
                    gg = p;
                    bb = q;
                    break;
            }
        }
    } else {
        if (__builtin_isnan(h)) {
            std::int32_t ri = SatF2I(v * 255.0f);
            *r = ri;
            *g = 0;
            std::int32_t bi = SatF2I(255.0f * p);
            *b = bi;
            return bi;
        }
        rr = v;
        gg = p;
        bb = p;
    }
    std::int32_t ri = SatF2I(rr * 255.0f);
    std::int32_t gi = SatF2I(gg * 255.0f);
    *r = ri;
    *g = gi;
    std::int32_t bi = SatF2I(255.0f * bb);
    *b = bi;
    return bi;
}

// 0x1407882f0: four render layers of the pet sprite that follows item id
// (record id + 1); empty vector when that record is absent.
VecRep* BuildPetSpriteLayers(VecRep* out, void* db, std::int32_t id, float scale, float* y, float x,
                             std::int32_t flag) {
    std::int32_t next = id + 1;
    char* rec = nullptr;
    bool ok = false;
    if (next >= 0) {
        std::uint64_t idx = static_cast<std::uint32_t>(next);
        char* base = GB_FIELD(char*, db, 0x8);
        if (idx < ItemCount(db)) {
            rec = base + 280 * idx;
            ok = rec != nullptr;
        }
    }
    if (!ok) {
        out->cap = nullptr;
        out->begin = nullptr;
        out->end = nullptr;
        return out;
    }
    std::int32_t c = 0x80;
    std::int32_t c2 = 0x80;
    if (flag == 0) {
        c = static_cast<std::int32_t>(sub_14073eba0(rec, 0x48));
        c2 = -1;
    }
    std::int32_t r10 = id - 3952;
    float s = scale * 0.75f;
    float ny = -2.0f * s + *y;
    std::int32_t a = (r10 / 2) % 4;
    std::int32_t bsel = (r10 / 8) % 4;
    *y = ny;
    float ty;
    float tx;
    if (static_cast<std::uint32_t>(a) <= 3) {
        ty = GB_GP(const float, 0x140caa8a0)[a];
        tx = GB_GP(const float, 0x140caa890)[a];
    } else {
        tx = 0.0f;
        ty = 0.0f;
    }
    float py = ty * s + ny;
    float px = tx * s + x;
    std::int32_t a0 = a == 0 ? 1 : 0;

    RenderLayer e[4];
    e[0].a = -3;
    e[0].b = a0;
    e[0].c = a;
    e[0].x = ny;
    e[0].y = x;
    e[0].z = s;
    e[0].color = static_cast<std::uint32_t>(c);
    e[0].flag_1c = 0;
    e[0].value_20 = 2;
    e[0].flag_24 = 0;

    e[1].a = -3;
    e[1].b = a0 + 3;
    e[1].c = a;
    e[1].x = ny;
    e[1].y = x;
    e[1].z = s;
    e[1].color = static_cast<std::uint32_t>(c2);
    e[1].flag_1c = 0;
    e[1].value_20 = 2;
    e[1].flag_24 = 0;

    e[2].a = -3;
    e[2].b = 6;
    e[2].c = bsel;
    e[2].x = py;
    e[2].y = px;
    e[2].z = s;
    e[2].color = static_cast<std::uint32_t>(c);
    e[2].flag_1c = 0;
    e[2].value_20 = 1;
    e[2].flag_24 = 0;

    e[3].a = -3;
    e[3].b = 7;
    e[3].c = bsel;
    e[3].x = py;
    e[3].y = px;
    e[3].z = s;
    e[3].color = static_cast<std::uint32_t>(c2);
    e[3].flag_1c = 0;
    e[3].value_20 = 1;
    e[3].flag_24 = 0;

    char* p = static_cast<char*>(sub_140af2030(160));
    out->begin = p;
    out->cap = p + 160;
    out->end = p + 160;
    for (int i = 0; i < 4; ++i) reinterpret_cast<RenderLayer*>(p)[i] = e[i];
    return out;
}

namespace {

void ConstructLongLiteral(StdStringRep* s, const char* lit, std::uint64_t n) {
    std::uint64_t cap = n;
    s->ptr = s->buf;
    char* p = sub_140ad2550(s, &cap, 0);
    s->ptr = p;
    s->capacity = cap;
    std::memcpy(p, lit, n);
    s->ptr[cap] = 0;
    s->size = cap;
}

using InvokeNoArg = void* (*)(void* functor);
using InvokeTexLoad = std::int32_t (*)(void* functor, StdStringRep* path, std::uint8_t* flag);
using InvokeIdFlag = void (*)(void* functor, std::int32_t* id, std::uint8_t* flag);
using InvokeIdWH = void (*)(void* functor, std::int32_t* id, std::int32_t* w, std::int32_t* h);

// One texture load of 0x140788650; tex_fn / provider already validated.
std::int32_t LoadPetTexture(StdFunctionRep* tex_fn, void* provider, const char* lit, std::uint64_t n) {
    StdStringRep path;
    ConstructLongLiteral(&path, lit, n);
    StrGuard gp{&path};
    StdStringRep resolved;
    sub_1407926c0(&resolved, &path, provider);
    StrGuard gr{&resolved};
    std::uint8_t flag = 0;
    if (tex_fn->manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<InvokeTexLoad>(tex_fn->invoker)(tex_fn, &resolved, &flag);
}

}  // namespace

// 0x140788650: loads game/ld_back.rttex and game/ld_parts.rttex through the
// pet renderer owner callbacks (std::function array at owners +0x00..+0x80).
void LoadPetRendererTextures(char* out, char* owners, const char* src) {
    std::uint64_t v;
    std::memcpy(&v, src + 4, 8);
    GB_FIELD(std::uint32_t, out, 0) = 0x51bc80;
    std::memcpy(out + 4, &v, 8);
    auto* fns = reinterpret_cast<StdFunctionRep*>(owners);
    if (fns[4].manager != nullptr)
        reinterpret_cast<void (*)(void*, void*)>(fns[4].invoker)(&fns[4], out);
    if (fns[0].manager == nullptr || fns[1].manager == nullptr || fns[2].manager == nullptr ||
        fns[3].manager == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140caa570));  // "Pet renderer owners unavailable"

    // back texture
    {
        auto* tex = static_cast<StdFunctionRep*>(reinterpret_cast<InvokeNoArg>(fns[0].invoker)(&fns[0]));
        if (fns[1].manager == nullptr) sub_140b99cb0();
        void* provider = reinterpret_cast<InvokeNoArg>(fns[1].invoker)(&fns[1]);
        if (tex->manager == nullptr || GB_FIELD(void*, provider, 0x58) == nullptr)
            ThrowInvalidArgument(GB_GP(const char, 0x140caa590));  // "...resource/file providers unavailable"
        GB_FIELD(std::int32_t, out, 4) = LoadPetTexture(tex, provider, "game/ld_back.rttex", 18);
        std::int32_t id = GB_FIELD(std::int32_t, out, 4);
        std::uint8_t b = 0;
        if (fns[2].manager == nullptr) sub_140b99cb0();
        reinterpret_cast<InvokeIdFlag>(fns[2].invoker)(&fns[2], &id, &b);
        std::int32_t id2 = GB_FIELD(std::int32_t, out, 4);
        std::int32_t w = 0x80;
        std::int32_t h = 0x20;
        if (fns[3].manager == nullptr) sub_140b99cb0();
        reinterpret_cast<InvokeIdWH>(fns[3].invoker)(&fns[3], &id2, &w, &h);
    }
    // parts texture
    {
        if (fns[0].manager == nullptr) sub_140b99cb0();
        auto* tex = static_cast<StdFunctionRep*>(reinterpret_cast<InvokeNoArg>(fns[0].invoker)(&fns[0]));
        if (fns[1].manager == nullptr) sub_140b99cb0();
        void* provider = reinterpret_cast<InvokeNoArg>(fns[1].invoker)(&fns[1]);
        if (tex->manager == nullptr || GB_FIELD(void*, provider, 0x58) == nullptr)
            ThrowInvalidArgument(GB_GP(const char, 0x140caa590));
        GB_FIELD(std::int32_t, out, 8) = LoadPetTexture(tex, provider, "game/ld_parts.rttex", 19);
        std::int32_t id = GB_FIELD(std::int32_t, out, 8);
        std::uint8_t b = 0;
        if (fns[2].manager == nullptr) sub_140b99cb0();
        reinterpret_cast<InvokeIdFlag>(fns[2].invoker)(&fns[2], &id, &b);
        std::int32_t id2 = GB_FIELD(std::int32_t, out, 8);
        std::int32_t w = 0x28;
        std::int32_t h = 0x20;
        if (fns[3].manager == nullptr) sub_140b99cb0();
        reinterpret_cast<InvokeIdWH>(fns[3].invoker)(&fns[3], &id2, &w, &h);
    }
}

// 0x140788a50: std::vector<RenderLayer>::_M_realloc_append.
void LayerReallocAppend(VecRep* v, const RenderLayer* e) {
    char* old_finish = v->end;
    char* old_start = v->begin;
    std::int64_t bytes = old_finish - old_start;
    std::uint64_t n = static_cast<std::uint64_t>(bytes >> 3) * 0xcccccccccccccccdull;
    if (n == 0x333333333333333ull) sub_140b99a30(GB_GP(const char, 0x140caa5c1));  // "vector::_M_realloc_append"
    std::uint64_t grow = n != 0 ? n : 1;
    std::uint64_t len = n + grow;
    if (len > 0x333333333333333ull) len = 0x333333333333333ull;
    std::uint64_t nbytes = len * 40;
    char* p = static_cast<char*>(sub_140af2030(nbytes));
    *reinterpret_cast<RenderLayer*>(p + bytes) = *e;
    char* d = p;
    for (char* s = old_start; s != old_finish; s += 40, d += 40)
        *reinterpret_cast<RenderLayer*>(d) = *reinterpret_cast<const RenderLayer*>(s);
    char* nf = p + bytes + 40;
    if (old_start != nullptr) sub_140af1ff0(old_start, static_cast<std::uint64_t>(v->cap - old_start));
    v->begin = p;
    v->end = nf;
    v->cap = p + nbytes;
}

// 0x140788bb0: push_back of one render layer positioned at (*px + dx, *py + dy).
void PushRenderLayer(VecRep* v, float* px, float* py, float* pz, std::uint8_t* pflag, std::int32_t a,
                     std::int32_t b, std::int32_t c, std::uint32_t color, float dx, float dy, std::uint8_t use_flag,
                     std::uint8_t flag24) {
    RenderLayer e;
    e.a = a;
    e.b = b;
    e.c = c;
    e.x = dx + *px;
    e.y = dy + *py;
    e.z = *pz;
    e.color = color;
    e.flag_1c = use_flag != 0 ? *pflag : use_flag;
    e.value_20 = 0;
    e.flag_24 = flag24;
    if (v->end == v->cap) {
        sub_140788a50(v, &e);
        return;
    }
    *reinterpret_cast<RenderLayer*>(v->end) = e;
    v->end += sizeof(RenderLayer);
}

namespace {

inline std::uint32_t SubSat(std::uint32_t v, std::uint32_t inv) {
    std::int32_t d = static_cast<std::int32_t>(v) - static_cast<std::int32_t>(inv);
    return d < 0 ? 0u : static_cast<std::uint32_t>(d);
}

// channel 0 goes through cvtsi2ss / cvttss2si in the original
inline std::uint32_t Ch0(std::uint32_t d) {
    return static_cast<std::uint32_t>(static_cast<std::int64_t>(static_cast<float>(static_cast<std::int32_t>(d))));
}

struct InvColor {
    std::uint32_t i0, i1, i2, i3;
};

inline InvColor Invert(std::uint32_t color) {
    InvColor r;
    r.i0 = ~color & 0xffu;
    r.i1 = ((color >> 8) & 0xffu) ^ 0xffu;
    r.i2 = ~(color >> 16) & 0xffu;
    r.i3 = (color >> 24) ^ 0xffu;
    return r;
}

inline std::uint32_t Tint(std::uint32_t src, const InvColor& inv) {
    std::uint32_t r = Ch0(SubSat(src & 0xffu, inv.i0)) | (SubSat(src >> 24, inv.i3) << 24);
    r |= SubSat((src >> 8) & 0xffu, inv.i1) << 8;
    r |= SubSat((src >> 16) & 0xffu, inv.i2) << 16;
    return r;
}

inline std::uint32_t Tint06(std::uint32_t src, const InvColor& inv) {
    float f = static_cast<float>(static_cast<std::int32_t>(SubSat(src & 0xffu, inv.i0))) * 0.6f;
    std::uint32_t r = static_cast<std::uint32_t>(static_cast<std::int64_t>(f)) | (SubSat((src >> 8) & 0xffu, inv.i1) << 8);
    r |= SubSat(src >> 24, inv.i3) << 24;
    r |= SubSat((src >> 16) & 0xffu, inv.i2) << 16;
    return r;
}

struct OutVecGuard {
    VecRep* v;
    bool armed;
    ~OutVecGuard() {
        if (armed && v->begin != nullptr) sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
    }
};

struct TmpVecGuard {
    char* first;
    char* cap;
    bool armed;
    ~TmpVecGuard() {
        if (armed && first != nullptr) sub_140af1ff0(first, static_cast<std::uint64_t>(cap - first));
    }
};

}  // namespace

// 0x140788c90: render layers of an item (frame overlay, base sprite, tinted
// sub-layers, pet sprite range, decorations).
VecRep* BuildItemLayers(VecRep* out, void* db, std::uint32_t id, float px, float py, float scale, std::uint32_t color,
                        std::uint32_t frame, std::uint32_t flags, std::uint32_t tint, std::int32_t count, float hue,
                        std::uint8_t opt13, std::uint8_t opt14) {
    out->begin = nullptr;
    out->end = nullptr;
    out->cap = nullptr;
    if (!(id < ItemCount(db))) return out;
    OutVecGuard og{out, true};
    char* rec = GB_FIELD(char*, db, 0x8) + 280ull * id;
    std::uint32_t type = sub_14073eba0(rec, 4);
    std::uint32_t kind = sub_14073eba0(rec, 0x1c);
    std::uint8_t flag = static_cast<std::uint8_t>((flags >> 4) & 1u);
    std::uint32_t cur_id = id;
    std::uint32_t layer = 0;
    std::uint32_t sub = 0;

    if (frame <= 9) {
        float off = -4.0f * scale;
        RenderLayer e;
        e.a = -2;
        e.b = static_cast<std::int32_t>(frame % 3);
        e.c = static_cast<std::int32_t>(frame / 3);
        e.x = px + off;
        e.y = py + off;
        e.z = scale;
        e.color = 0xffffffffu;
        e.flag_1c = 0;
        e.value_20 = 0;
        e.flag_24 = 0;
        PushLayer(out, &e);
    }
    if (id == 0) {
        og.armed = false;
        return out;
    }
    switch (sub_14073eba0(rec, 0x28)) {
        case 3:
        case 7:
        case 8:
        case 9:
            layer = sub_14073eb40(rec, 0x24) + 3u;
            sub = sub_14073eb40(rec, 0x25);
            break;
        case 1:
        case 6:
            layer = sub_14073eb40(rec, 0x24);
            sub = sub_14073eb40(rec, 0x25);
            break;
        case 2:
        case 5:
            layer = sub_14073eb40(rec, 0x24) + 4u;
            sub = sub_14073eb40(rec, 0x25) + 1u;
            break;
        case 4:
            layer = sub_14073eb40(rec, 0x24) + 4u;
            sub = sub_14073eb40(rec, 0x25);
            break;
        default:
            sub = 0;
            layer = 0;
            break;
    }

    if (type == 20) {
        std::uint32_t v = sub_14073eba0(rec, 0x40);
        sub = v == 3 ? sub * 2 : sub;
        goto L368;
    }
    if (type == 4) {
        if (count == 1) {
            sub = 1;
            layer = 22;
        } else if (count == 5) {
            sub = 1;
            layer = 23;
        } else if (count == 10) {
            sub = 1;
            layer = 24;
        } else {
            sub = 1;
            if (count == 50)
                layer = 25;
            else
                layer = 22u + 4u * (count == 100 ? 1u : 0u);
        }
        goto L368;
    }
    if (type != 19) goto L368;
    if (id == 611 || id == 4455) {
        if (kind == 6) goto L730;
        if (kind == 30) {
            layer += 1;
            goto Lmain;
        }
        goto L38b;
    }
    {
        // decoration with two tinted sub-layers
        float s8 = 8.0f * scale;
        std::uint32_t c48 = sub_14073eba0(rec, 0x48);
        InvColor inv = Invert(color);
        std::uint32_t col1 = Tint(c48, inv);
        std::uint8_t b1 = sub_14073eb40(rec, 0x44);
        sub_140788bb0(out, &px, &py, &scale, &flag, -1, b1, 0, col1, s8, s8, 1, 0);
        std::uint32_t c4c = sub_14073eba0(rec, 0x4c);
        std::uint32_t col2 = Tint06(c4c, inv);
        std::uint8_t b2 = sub_14073eb40(rec, 0x45);
        sub_140788bb0(out, &px, &py, &scale, &flag, -1, b2, 1, col2, s8, s8, 1, 0);
        goto L120;
    }

L368:
    if (kind == 6) goto L730;
    if (kind == 30) {
        layer += 1;
        goto Lmain;
    }
    layer += (id == 3200) ? 1u : 0u;
L38b:
    if (kind == 14) {
        if (tint != 0 || opt14 != 0) {
            InvColor inv = Invert(color);
            std::uint32_t c = SubSat((tint >> 8) & 0xffu, inv.i1) << 8;
            c |= SubSat((tint >> 16) & 0xffu, inv.i2) << 16;
            c |= Ch0(SubSat(tint & 0xffu, inv.i0));
            color = (SubSat(tint >> 24, inv.i3) << 24) | c;
        }
        goto Lmain;
    }
    if (kind == 36) {
        std::uint64_t idx = static_cast<std::uint32_t>(id + 1u);
        char* base = GB_FIELD(char*, db, 0x8);
        if (idx < ItemCount(db))
            color = sub_14073eba0(base + 280 * idx, 0x4c);
        else
            color = 0;
        goto Lmain;
    }
    if (kind == 25) {
        while (hue >= 360.0f) hue = hue - 360.0f;
        std::int32_t hr;
        std::int32_t hg;
        std::int32_t hb;
        sub_140787fe0(hue, 1.0f, 1.0f, &hr, &hg, &hb);
        std::uint32_t hsv = (static_cast<std::uint32_t>(hg) << 16) + (static_cast<std::uint32_t>(hr) << 8) +
                            (static_cast<std::uint32_t>(hb) << 24);
        std::uint32_t c = SubSat((hsv >> 16) & 0xffu, ~(color >> 16) & 0xffu) << 16;
        c |= SubSat((hsv >> 8) & 0xffu, ((color ^ 0xff00u) >> 8) & 0xffu) << 8;
        c |= Ch0(color & 0xffu);
        color = (SubSat(hsv >> 24, (color >> 24) ^ 0xffu) << 24) | c;
        goto Lmain;
    }
    {
        std::uint32_t k = kind - 20u;
        if (k > 19u) goto Lmain;
        if (((0xc0085u >> k) & 1u) == 0) {
            if (kind == 26)
                sub_140788bb0(out, &px, &py, &scale, &flag, static_cast<std::int32_t>(cur_id),
                              static_cast<std::int32_t>(layer), static_cast<std::int32_t>(sub + 1u), color, 0.0f,
                              0.0f, 1, 1);
            goto Lmain;
        }
        std::uint64_t idx = static_cast<std::uint32_t>(id + 1u);
        std::uint32_t src1 = 0;
        if (idx < ItemCount(db)) src1 = sub_14073eba0(GB_FIELD(char*, db, 0x8) + 280 * idx, 0x48);
        InvColor inv = Invert(color);
        std::uint32_t col1 = Tint(src1, inv);
        sub_140788bb0(out, &px, &py, &scale, &flag, static_cast<std::int32_t>(cur_id),
                      static_cast<std::int32_t>(layer), static_cast<std::int32_t>(sub), col1, 0.0f, 0.0f, 1, 1);
        std::uint32_t src2 = 0;
        if (idx < ItemCount(db)) src2 = sub_14073eba0(GB_FIELD(char*, db, 0x8) + 280 * idx, 0x4c);
        std::uint32_t col2 = Tint(src2, inv);
        if (kind == 27) {
            if (tint != 0 || opt14 != 0) {
                std::uint32_t c = SubSat((tint >> 16) & 0xffu, inv.i2) << 16;
                c |= SubSat((tint >> 8) & 0xffu, inv.i1) << 8;
                c |= Ch0(SubSat(tint & 0xffu, inv.i0));
                col2 = (SubSat(tint >> 24, inv.i3) << 24) | c;
            }
        } else if (kind - 38u <= 1u) {
            col2 = color;
        }
        sub_140788bb0(out, &px, &py, &scale, &flag, static_cast<std::int32_t>(cur_id),
                      static_cast<std::int32_t>(layer + 1u), static_cast<std::int32_t>(sub), col2, 0.0f, 0.0f, 1, 1);
        goto L5ae;
    }

L730:
    if (sub_14073eba0(rec, 0x6c) == 25 || sub_14073eba0(rec, 0x6c) == 26) {
        // pet sprite layers appended as a range
        float y0 = 16.0f * scale + px;
        float x6 = 32.0f * scale + py;
        VecRep tmp;
        sub_1407882f0(&tmp, db, static_cast<std::int32_t>(cur_id), scale, &y0, x6, 0);
        char* first = tmp.begin;
        char* last = tmp.end;
        char* tcap = tmp.cap;
        TmpVecGuard tg{first, tcap, true};
        if (first != last) {
            std::int64_t n = last - first;
            char* fin = out->end;
            if (static_cast<std::uint64_t>(out->cap - fin) >= static_cast<std::uint64_t>(n)) {
                if (n > 0) {
                    std::memcpy(fin, first, static_cast<std::uint64_t>(n));
                    out->end += n;
                } else {
                    out->end = fin + n;
                }
            } else {
                char* start = out->begin;
                char* ocap = out->cap;
                std::uint64_t ne = static_cast<std::uint64_t>(n >> 3) * 0xcccccccccccccccdull;
                std::uint64_t old = static_cast<std::uint64_t>((fin - start) >> 3) * 0xcccccccccccccccdull;
                if (0x333333333333333ull - old < ne)
                    sub_140b99a30(GB_GP(const char, 0x140caa5db));  // "vector::_M_range_insert"
                std::uint64_t sum = old + (ne < old ? old : ne);
                std::uint64_t len = sum <= 0x333333333333333ull ? sum : 0x333333333333333ull;
                std::uint64_t bytes = len * 40;
                char* p = sum != 0 ? static_cast<char*>(sub_140af2030(bytes)) : nullptr;
                char* d = p;
                for (char* s = start; s != fin; s += 40, d += 40)
                    *reinterpret_cast<RenderLayer*>(d) = *reinterpret_cast<const RenderLayer*>(s);
                char* nf = static_cast<char*>(std::memcpy(d, first, static_cast<std::uint64_t>(n))) + n;
                if (start != nullptr) sub_140af1ff0(start, static_cast<std::uint64_t>(ocap - start));
                out->begin = p;
                out->end = nf;
                out->cap = p + bytes;
            }
        }
        tg.armed = false;
        if (first != nullptr) sub_140af1ff0(first, static_cast<std::uint64_t>(tcap - first));
        goto L120;
    }
    layer += (id == 3200) ? 1u : 0u;
    goto Lmain;

Lmain: {
    RenderLayer e;
    e.a = static_cast<std::int32_t>(cur_id);
    e.b = static_cast<std::int32_t>(layer);
    e.c = static_cast<std::int32_t>(sub);
    e.x = px + 0.0f;
    e.y = py + 0.0f;
    e.z = scale;
    e.color = color;
    e.flag_1c = flag;
    e.value_20 = 0;
    e.flag_24 = 1;
    PushLayer(out, &e);
}
    if (type == 20) {
        if (sub_14073eba0(rec, 0x40) == 6 && (sub_14073eb40(rec, 0x37) & 0x20) != 0)
            sub_140788bb0(out, &px, &py, &scale, &flag, static_cast<std::int32_t>(cur_id),
                          static_cast<std::int32_t>(layer + 1u), static_cast<std::int32_t>(sub), color, 0.0f, 0.0f, 1,
                          1);
        goto L120;
    }
L5ae:
    if ((type & ~2u) == 0x45) {
        sub_140788bb0(out, &px, &py, &scale, &flag, 3260, 12, 1, color, 0.0f, 0.0f, 1, 0);
    } else if (type == 0x4a && opt13 != 0) {
        sub_140788bb0(out, &px, &py, &scale, &flag, -4, 0, 0, color, scale * 12.0f, 3.0f * scale, 0, 0);
    }

L120:
    if ((flags & 8u) != 0) {
        RenderLayer e;
        e.a = 298;
        e.b = 14;
        e.c = 2;
        e.x = px + 0.0f;
        e.y = py + 0.0f;
        e.z = scale;
        e.color = 128;
        e.flag_1c = 0;
        e.value_20 = 0;
        e.flag_24 = 0;
        PushLayer(out, &e);
    }
    if (sub_14073eb40(rec, 0x62) != 0) {
        if ((flags & 1u) != 0) {
            float s4 = 4.0f * scale;
            sub_140788bb0(out, &px, &py, &scale, &flag, 18, 20, 1, 0xffffffffu, s4, s4, 1, 0);
        }
        if ((flags & 0x20u) != 0) {
            float s4 = 4.0f * scale;
            sub_140788bb0(out, &px, &py, &scale, &flag, 4830, 7, 11, 0xffffffffu, s4, s4, 1, 0);
        }
    }
    og.armed = false;
    return out;
}

// ============================================================ inventory

// 0x14078a120: inventory display metrics for a w x h screen at the given dpi.
float* ComputeInventoryDisplay(float* out, std::int32_t w, std::int32_t h, std::int32_t dpi, std::uint8_t tablet) {
    if (h <= 0 || dpi <= 0 || w <= 0)
        ThrowInvalidArgument(GB_GP(const char, 0x140caa61c));  // "Invalid inventory display"
    char* o = reinterpret_cast<char*>(out);
    GB_FIELD(std::uint32_t, o, 0x44) = 0;
    std::memset(o + 4, 0, 0x40);
    bool bl = (w > 0x3ff) || (h > 0x3ff);
    const bool huge = w > 0x9c4;
    float mult;
    if (bl && dpi > 0x111) {
        mult = 1.0f;
        bl = huge;
    } else if (((w > 0x1e0) || (h > 0x1e0)) && !(dpi > 0x111)) {
        mult = 2.0f;
    } else {
        mult = 1.0f;
    }
    float s = (static_cast<float>(dpi) / 132.0f) * mult;
    float x0, x3, x4, x5, x7, x8, x9, x10, x11, x12;
    if (w <= 999) {
        bool w320 = w == 320;
        out[0] = s < 2.0f ? s : 2.0f;
        if ((h == 240 && w320) || (w == 240 && h == 320)) goto P2;
        if ((h == 480 && w320) || (w == 480 && h == 320)) goto P3;
        if (w == 768 && h == 1024) goto P1;
        goto P4;
    }
    if (w > 0x9c4) {
        out[0] = tablet != 0 ? 4.5f : 3.5f;
        goto P4;
    }
    out[0] = s;
    if (w == 1024 && h == 768) goto P1;
    goto P4;

P1:
    x5 = 16.0f;
    x0 = 80.0f;
    out[0] = 2.0f;
    x4 = 64.0f;
    x3 = 38.4f;
    x10 = 16.0f;
    x7 = 3.0f;
    x11 = 80.0f;
    x12 = 304.0f;
    x8 = 30.0f;
    x9 = 0.6f;
    goto Common;
P2:
    out[0] = 0.75f;
    x8 = 30.0f;
    x3 = GB_G(const float, 0x140caa930);  // 14.4000006f (not the nearest float to 14.4)
    x4 = 24.0f;
    x7 = 3.0f;
    x0 = 30.0f;
    x12 = 114.0f;
    x11 = 30.0f;
    x10 = 6.0f;
    x5 = 16.0f;
    x9 = 0.6f;
    goto Common;
P3:
    x0 = 40.0f;
    out[0] = 1.0f;
    x3 = 19.2f;
    x4 = 32.0f;
    x12 = 152.0f;
    x7 = 3.0f;
    x11 = 40.0f;
    x10 = 8.0f;
    x5 = 16.0f;
    x8 = 30.0f;
    x9 = 0.6f;
    goto Common;
P4: {
    float sc = out[0];
    x4 = 32.0f * sc;
    x7 = 3.0f;
    x5 = 16.0f;
    x9 = 0.6f;
    x10 = sc * 8.0f;
    x8 = 30.0f;
    x12 = 4.0f * x4;
    x3 = x4 * 0.6f;
    x11 = x4 + x10;
    x0 = x10 * 3.0f;
    x12 = x12 + x0;
    x0 = 1.25f * x4;
}
Common: {
    out[2] = x4;
    out[1] = x10;
    float x2;
    float x6;
    float x13;
    if (bl) {
        x2 = 18.0f;
        x13 = 36.0f;
        x6 = x2;
    } else {
        x6 = 6.0f;
        x2 = 18.0f;
        x13 = 12.0f;
    }
    x12 = x12 + x13;
    x4 = x4 + x13;
    float fw = static_cast<float>(w);
    float x14 = fw * 0.5f - 0.5f * x12;
    out[3] = x6;
    out[4] = x12;
    out[5] = x4;
    out[6] = x14;
    float r = 0.83f * fw;
    if (((static_cast<std::uint32_t>(w) - 0x702u) & ~2u) != 0) {
        if (w == 1080) {
            if (((static_cast<std::uint32_t>(h) - 0x702u) & ~2u) == 0) r = 961.2f;
        } else if (w > 0x9c4) {
            r = 0.82f * fw;
        }
    } else if (h == 1080) {
        r = 0.89f * fw;
    }
    r = r - x10;
    out[15] = x0;
    float x1 = fw * x8;
    out[16] = x3;
    x1 = x1 * 0.0009765625f;
    r = r / x11;
    std::int32_t n = static_cast<std::int32_t>(r);
    float x4b = static_cast<float>(h) * x9;
    if (n <= 0) n = 1;
    float x6b = static_cast<float>(n);
    GB_FIELD(std::int32_t, o, 0x44) = n;
    x5 = x5 + x4b;
    x6b = x6b * x11;
    x6b = x6b + x10;
    float x9b = 20.0f + x6b;
    float x9c = x9b + x1;
    out[7] = x1;
    out[8] = x9b;
    out[9] = x5;
    out[10] = x6b;
    out[11] = x4b;
    out[12] = x9c;
    if (tablet != 1 && huge) {
        x0 = x0 * 1.5f;
        x3 = x3 * 1.5f;
        out[15] = x0;
        out[16] = x3;
    }
    x3 = x3 + x2;
    x7 = x7 * x3;
    out[13] = x2 + (x0 + 18.0f);
    out[14] = x7 + (x3 + 18.0f);
}
    return out;
}

// 0x14078a730: fills empty quick slots (+0x32..+0x3a, 4 x u16) with the
// next eligible inventory entries; returns the entry iterator.
std::uint32_t* FillQuickSlots(char* inv, void* db) {
    u32p it = GB_FIELD(u32p, inv, 0x8);
    auto* slot = reinterpret_cast<std::uint16_t*>(inv + 0x32);
    auto* slot_end = reinterpret_cast<std::uint16_t*>(inv + 0x3a);
    for (;;) {
        if (*slot == 0) {
            u32p end = GB_FIELD(u32p, inv, 0x10);
            if (it == end) return it;
            char* base = GB_FIELD(char*, db, 0x8);
            std::uint64_t n = ItemCount(db);
            for (;;) {
                std::uint16_t id = SlotId(it);
                bool skip;
                if (id != 0xffff && id < n) {
                    std::uint32_t t = GB_FIELD(std::uint32_t, base + 280ull * id, 4);
                    if (t <= 0x2c)
                        skip = ((0x100000100003ull >> t) & 1u) != 0;
                    else
                        skip = t == 0x6b;
                    if (!skip) {
                        const auto* s = reinterpret_cast<const std::uint16_t*>(inv + 0x32);
                        skip = s[0] == id || id == s[1] || id == s[2] || id == s[3];
                    }
                } else {
                    skip = true;
                }
                ++it;
                if (!skip) {
                    *slot = id;
                    if (it == end) return it;
                    break;
                }
                if (it == end) return it;
            }
        }
        ++slot;
        if (slot == slot_end) return it;
    }
}

namespace {
struct InvVecGuard {
    char* inv;
    bool armed;
    ~InvVecGuard() {
        if (!armed) return;
        char* b = GB_FIELD(char*, inv, 0x8);
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(GB_FIELD(char*, inv, 0x18) - b));
    }
};

void ClearMissingQuickSlots(char* inv) {
    auto* slot = reinterpret_cast<std::uint16_t*>(inv + 0x32);
    auto* slot_end = reinterpret_cast<std::uint16_t*>(inv + 0x3a);
    for (; slot != slot_end; ++slot) {
        std::uint16_t v = *slot;
        if (v == 0) continue;
        u32p b = GB_FIELD(u32p, inv, 0x8);
        u32p e = GB_FIELD(u32p, inv, 0x10);
        u32p p = b;
        while (p != e && SlotId(p) != v) ++p;
        if (p == e) *slot = 0;
    }
}
}  // namespace

// 0x14078d390: parses an inventory payload ({u8 version, u32 capacity,
// u8 count, count x {u16 id, u8 amount, u8 flags}}) into inv.
char* ParseInventory(char* inv, const char* prev, VecRep* data, void* db, StdFunctionRep* hook) {
    const auto* d = reinterpret_cast<const std::uint8_t*>(data->begin);
    std::int64_t size = data->end - data->begin;
    if (size <= 5) ThrowInvalidArgument(GB_GP(const char, 0x140caa67f));  // "Truncated inventory header"
    std::uint8_t n = d[5];
    if (static_cast<std::uint64_t>(size - 6) >> 2 < n)
        ThrowInvalidArgument(GB_GP(const char, 0x140caa6a0));  // "Truncated inventory entry list"
    inv[0] = 0;
    GB_FIELD(std::uint32_t, inv, 4) = 0;
    GB_FIELD(std::uint64_t, inv, 0x18) = 0;
    GB_FIELD(std::uint16_t, inv, 0x30) = 0;
    {
        std::uint64_t q = 18;
        std::memcpy(inv + 0x32, &q, 8);
    }
    std::memset(inv + 0x8, 0, 16);
    std::memset(inv + 0x20, 0, 16);
    inv[0] = static_cast<char>(d[0]);
    GB_FIELD(std::uint32_t, inv, 4) = sub_14073e870(d + 1);
    {
        std::uint64_t q;
        std::memcpy(&q, prev + 0x32, 8);
        std::memcpy(inv + 0x32, &q, 8);
    }
    InvVecGuard vg{inv, true};
    std::uint64_t off = 6;
    for (std::uint64_t i = 0; i != n; ++i, off += 4) {
        if (i != 0) d = reinterpret_cast<const std::uint8_t*>(data->begin);
        std::uint8_t entry[4];
        std::uint16_t id = static_cast<std::uint16_t>(d[off] | (d[off + 1] << 8));
        std::memcpy(entry, &id, 2);
        std::uint8_t cnt = d[off + 2];
        entry[2] = cnt;
        std::uint8_t fl = d[off + 3];
        entry[3] = fl;
        if (id == 0) continue;
        char* base = GB_FIELD(char*, db, 0x8);
        if (!(id < ItemCount(db))) continue;
        if (cnt == 0) continue;
        entry[2] = (id == 18 || id == 32) ? 1 : cnt;
        if ((fl & 1) != 0) {
            if (static_cast<std::uint8_t>(sub_14073eba0(base + 280ull * id, 4)) == 20) {
                std::uint32_t bp = sub_14073eba0(GB_FIELD(char*, db, 0x8) + 280ull * id, 0x40);
                if (bp > 8) ThrowInvalidArgument(GB_GP(const char, 0x140caa6bf));  // "Invalid clothing body part"
                GB_FIELD(std::uint16_t, inv, 0x20 + 2ull * bp) = id;
            }
        }
        char* vend = GB_FIELD(char*, inv, 0x10);
        if (vend != GB_FIELD(char*, inv, 0x18)) {
            std::memcpy(vend, entry, 4);
            GB_FIELD(char*, inv, 0x10) = vend + 4;
        } else {
            sub_14009cd40(inv + 0x8, entry);
        }
    }
    ClearMissingQuickSlots(inv);
    GB_FIELD(std::uint16_t, inv, 0x32) = 18;
    if (inv[0] != 0 || GB_FIELD(std::uint32_t, inv, 4) > 0x1000u ||
        static_cast<std::uint64_t>(data->end - data->begin) != static_cast<std::uint32_t>(4u * n + 6u))
        ThrowInvalidArgument(GB_GP(const char, 0x140caa6da));  // "Unsupported inventory payload"
    if (hook->manager == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, void*, void*)>(hook->invoker)(hook, inv, db);
    ClearMissingQuickSlots(inv);
    sub_14078a730(inv, db);
    vg.armed = false;
    return inv;
}

namespace {
constexpr char kDigits2[] =
    "0001020304050607080910111213141516171819"
    "2021222324252627282930313233343536373839"
    "4041424344454647484950515253545556575859"
    "6061626364656667686970717273747576777879"
    "8081828384858687888990919293949596979899";

struct OutStrGuard {
    StdStringRep* s;
    bool armed;
    ~OutStrGuard() {
        if (armed) StrDispose(s);
    }
};
}  // namespace

// 0x14078cfa0: std::to_string(value), with the "lb" weight suffix ("`2" +
// value + "lb``" once the value reaches the item's threshold) for type 64.
StdStringRep* FormatItemAmount(StdStringRep* out, const void* rec, std::int32_t value) {
    std::uint32_t uval = value < 0 ? 0u - static_cast<std::uint32_t>(value) : static_cast<std::uint32_t>(value);
    std::uint32_t neg = static_cast<std::uint32_t>(value) >> 31;
    std::uint32_t len = 1;
    {
        std::uint32_t v = uval;
        for (;;) {
            if (v < 10) break;
            if (v < 100) {
                len += 1;
                break;
            }
            if (v < 1000) {
                len += 2;
                break;
            }
            if (v < 10000) {
                len += 3;
                break;
            }
            v /= 10000;
            len += 4;
        }
    }
    out->ptr = out->buf;
    out->buf[0] = 0;
    out->size = 0;
    OutStrGuard og{out, true};
    std::uint64_t total = static_cast<std::uint32_t>(len + neg);
    sub_140ad2260(out, total);
    char* p = out->ptr;
    p[0] = '-';
    p += neg;
    {
        std::uint32_t pos = len - 1;
        std::uint32_t v = uval;
        while (v >= 100) {
            std::uint32_t num = (v % 100) * 2;
            v /= 100;
            p[pos] = kDigits2[num + 1];
            p[pos - 1] = kDigits2[num];
            pos -= 2;
        }
        if (v >= 10) {
            std::uint32_t num = v * 2;
            p[1] = kDigits2[num + 1];
            p[0] = kDigits2[num];
        } else {
            p[0] = static_cast<char>('0' + v);
        }
    }
    out->ptr[total] = 0;
    out->size = total;
    if (sub_14073eba0(rec, 4) != 64) {
        og.armed = false;
        return out;
    }
    std::uint32_t item = sub_14073eba0(rec, 0);
    if (sub_140781900(item) > value) {
        sub_140ad0ee0(out, GB_GP(const char, 0x140caa67c));  // "lb"
        og.armed = false;
        return out;
    }
    StdStringRep tmp;
    sub_140085a30(&tmp, GB_GP(const char, 0x140caa65f), out);  // "`2" + out
    StrGuard gt{&tmp};
    if (tmp.size + 0x8000000000000005ull <= 3) sub_140b99a30(GB_GP(const char, 0x140caa662));  // "basic_string::append"
    auto* r = static_cast<StdStringRep*>(sub_140ad2390(&tmp, GB_GP(const char, 0x140caa677), 4));  // "lb``"
    StdStringRep t2;
    t2.ptr = t2.buf;
    if (r->ptr == r->buf) {
        std::uint32_t cnt = static_cast<std::uint32_t>(r->size + 1) & 0x3fu;
        for (std::uint32_t i = 0; i < cnt; ++i) t2.buf[i] = r->buf[i];
    } else {
        t2.ptr = r->ptr;
        t2.capacity = r->capacity;
    }
    t2.size = r->size;
    r->ptr = r->buf;
    r->buf[0] = 0;
    r->size = 0;
    sub_140ad3540(out, &t2);
    StrDispose(&t2);
    gt.s = nullptr;
    StrDispose(&tmp);
    og.armed = false;
    return out;
}

// ============================================================ display / platform

// 0x14078c5f0: UI panel rectangles for a w x h viewport with right inset x.
float* ComputePanelRects(float* out, float w, float h, float x) {
    float m = (w * 10.0f) * 0.0009765625f;
    float a = (10.0f * h) / 768.0f;
    float b = (h * 20.0f) / 768.0f;
    float c = (w - x) - m;
    float d = (w - x) - (m + m);
    float e = ((d * 0.9787234f) / 46.0f) * 46.0f;
    float f = (b + e) + a;
    float g = ((0.9787234f * c) / 46.0f) * 46.0f;
    float hh = 0.5f * m + x;
    float i = x + m;
    float k = ((0.7794118f * c) / 53.0f) * 53.0f;
    float j = (d / 47.0f) * 47.0f;
    float l = (b + k) + f;
    float nn = (b + g) + l;
    float o = (c / 47.0f) * 47.0f;
    float p = (c / 68.0f) * 68.0f;
    out[0] = i;
    out[1] = a;
    out[2] = j;
    out[3] = e;
    out[12] = w - m;
    out[13] = nn;
    out[8] = hh;
    out[9] = l;
    out[10] = o;
    out[11] = g;
    out[4] = hh;
    out[5] = f;
    out[6] = p;
    out[7] = k;
    return out;
}

// 0x14078c7b0: UI scale from {width(), height(), dpi(), diagonal()} callbacks.
float UiScaleFromProviders(StdFunctionRep* fns) {
    using IntFn = std::int32_t (*)(void*);
    using FloatFn = float (*)(void*);
    auto call_i = [](StdFunctionRep* f) -> std::int32_t {
        if (f->manager == nullptr) sub_140b99cb0();
        return reinterpret_cast<IntFn>(f->invoker)(f);
    };
    float s;
    if (call_i(&fns[0]) == 320 && call_i(&fns[1]) == 480) {
        s = 1.0f;
    } else if (call_i(&fns[0]) == 480 && call_i(&fns[1]) == 320) {
        s = 1.0f;
    } else {
        s = 2.0f;
    }
    if (call_i(&fns[2]) > 300) s = 2.0f;
    if (fns[3].manager == nullptr) sub_140b99cb0();
    if (reinterpret_cast<FloatFn>(fns[3].invoker)(&fns[3]) > 1600.0f) s = 4.0f;
    if (call_i(&fns[0]) == 320 && call_i(&fns[1]) == 240) return 0.8f;
    if (call_i(&fns[0]) == 240 && call_i(&fns[1]) == 320) return 0.8f;
    return s;
}

namespace {
struct FnArrayGuard {
    StdFunctionRep* f;
    ~FnArrayGuard() {
        if (f != nullptr) sub_140b71360(f);
    }
};

inline void InitIntFunctor(StdFunctionRep* f, std::int32_t v, void* mgr, void* inv) {
    std::memset(f->storage, 0, 16);
    std::memcpy(f->storage, &v, 4);
    f->manager = mgr;
    f->invoker = inv;
}
}  // namespace

// 0x14078c940: UI scale for constant (w, h, dpi) values.
float UiScaleFromValues(std::int32_t w, std::int32_t h, std::int32_t dpi) {
    StdFunctionRep fns[4];
    InitIntFunctor(&fns[0], w, reinterpret_cast<void*>(&sub_1407864b0), reinterpret_cast<void*>(&sub_1407864a0));
    InitIntFunctor(&fns[1], h, reinterpret_cast<void*>(&sub_1407864f0), reinterpret_cast<void*>(&sub_140786490));
    InitIntFunctor(&fns[2], dpi, reinterpret_cast<void*>(&sub_140786530), reinterpret_cast<void*>(&sub_140786480));
    InitIntFunctor(&fns[3], w, reinterpret_cast<void*>(&sub_140786570), reinterpret_cast<void*>(&sub_140786470));
    FnArrayGuard g{fns};
    float r = sub_14078c7b0(fns);
    g.f = nullptr;
    for (int i = 3; i >= 0; --i)
        if (fns[i].manager != nullptr) reinterpret_cast<FnManager>(fns[i].manager)(&fns[i], &fns[i], 3);
    return r;
}

// 0x14078cac0: _putenv_s("GT_LUA_FISHING_VERIFY", "1"), errno on failure.
std::int32_t SetLuaFishingVerifyEnv() {
    std::int32_t r = _putenv_s(GB_GP(const char, 0x140caa638), GB_GP(const char, 0x140caa636));
    if (r == 0) return r;
    std::int32_t* e = _errno();
    *e = r;
    return static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(e));
}

// 0x14078cb00: "\\x" / "/x" UNC-or-root prefix pair or drive "X:\" / "X:/".
bool IsAbsolutePath(const char* p) {
    if (p == nullptr) return false;
    char c = p[0];
    if (c == 0) return false;
    bool sep = c == '/' || c == '\\';
    char n;
    if (sep) {
        n = p[1];
    } else {
        if (static_cast<std::uint8_t>((c & 0xdf) - 0x41) > 0x19) return sep;
        if (p[1] != ':') return sep;
        n = p[2];
    }
    return n == '\\' || n == '/';
}

namespace {
std::int32_t MapWin32Error(unsigned long e) {
    if (e == 32) return 13;
    if (e > 32) return e == 206 ? 38 : 5;
    if (e > 3) return e == 5 ? 13 : 5;
    return e < 2 ? 5 : 2;
}

struct CharVecGuard {
    VecRep* v;
    bool armed;
    ~CharVecGuard() {
        if (armed && v->begin != nullptr) sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
    }
};
}  // namespace

// 0x14078cb50: realpath() through GetFinalPathNameByHandleA, stripping the
// "\\?\" / "\\?\UNC\" prefixes; result copied into resolved (max 0x104).
char* RealPath(const char* path, char* resolved) {
    void* h = CreateFileA(path, 0x80, 7, nullptr, 3, 0x02000000, nullptr);
    if (h == reinterpret_cast<void*>(~static_cast<std::uintptr_t>(0))) {
        unsigned long e = GetLastError();
        std::int32_t m = MapWin32Error(e);
        *_errno() = m;
        return nullptr;
    }
    unsigned long n = GetFinalPathNameByHandleA(h, nullptr, 0, 0);
    VecRep buf{nullptr, nullptr, nullptr};
    CharVecGuard bg{&buf, true};
    sub_1404b57f0(&buf, static_cast<std::uint32_t>(n + 1));
    char* begin = buf.begin;
    char* cap = buf.cap;
    char* result = resolved;
    unsigned long err;
    if (n == 0) {
        err = GetLastError();
        CloseHandle(h);
        goto fail;
    }
    {
        std::uint64_t size = static_cast<std::uint64_t>(buf.end - begin);
        unsigned long m = GetFinalPathNameByHandleA(h, begin, static_cast<unsigned long>(size), 0);
        err = GetLastError();
        CloseHandle(h);
        if (m == 0 || static_cast<std::uint64_t>(m) >= size) goto fail;

        StdStringRep s;
        sub_140158c50(&s, begin);
        StrGuard sg{&s};
        std::uint64_t len = s.size;
        bool unc = false;
        if (len != 0) {
            std::uint64_t k = len <= 8 ? len : 8;
            std::int32_t r = std::memcmp(s.ptr, GB_GP(const char, 0x140caa64e), k);  // "\\\\?\\UNC\\"
            unc = (static_cast<std::uint32_t>(k - 8) | static_cast<std::uint32_t>(r)) == 0;
        }
        if (unc) {
            StdStringRep t1;
            sub_140a3af40(&t1, &s, 8, ~0ull);
            StrGuard g1{&t1};
            void* ins = sub_140ad1580(&t1, 0, GB_GP(const char, 0x140caa657));  // "\\\\"
            StdStringRep t2;
            sub_140ad27c0(&t2, ins);
            // s = std::move(t2)
            char* sp = s.ptr;
            if (t2.ptr == t2.buf) {
                std::uint64_t cn = t2.size;
                if (cn != 0) {
                    if (cn == 1)
                        s.ptr[0] = t2.buf[0];
                    else
                        std::memcpy(s.ptr, t2.ptr, cn);
                }
                s.ptr[cn] = 0;
                s.size = cn;
            } else if (sp == s.buf) {
                s.ptr = t2.ptr;
                s.size = t2.size;
                s.capacity = t2.capacity;
                t2.ptr = t2.buf;
            } else {
                std::uint64_t old_cap = s.capacity;
                s.ptr = t2.ptr;
                s.size = t2.size;
                s.capacity = t2.capacity;
                if (sp != nullptr) {
                    t2.ptr = sp;
                    t2.capacity = old_cap;
                } else {
                    t2.ptr = t2.buf;
                }
            }
            t2.ptr[0] = 0;
            t2.size = 0;
            sub_140acf650(&t2);
            g1.s = nullptr;
            sub_140acf650(&t1);
            len = s.size;
        } else if (sub_140158f90(s.ptr, len, 0, 4, GB_GP(const char, 0x140caa65a)) == 0) {  // "\\\\?\\"
            sub_140ad0e60(&s, 0, 4);
            len = s.size;
        }
        if (len > 0x103) {
            *_errno() = 38;
            result = nullptr;
        } else {
            std::memcpy(resolved, s.ptr, len + 1);
        }
        sg.s = nullptr;
        StrDispose(&s);
        goto done;
    }
fail:
    *_errno() = MapWin32Error(err);
    result = nullptr;
done:
    bg.armed = false;
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(cap - begin));
    return result;
}

// ============================================================ std::function plumbing

namespace {
inline bool ManageEmptyLambda(void** dest, const void* src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return false;
    }
    if (op == 1) *dest = const_cast<void*>(src);
    return false;
}

inline bool ManagePtrLambda(void** dest, void* const* src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return false;
    }
    if (op == 1)
        *dest = const_cast<void**>(src);
    else if (op == 2)
        *dest = *src;
    return false;
}

inline std::uint64_t Lcg48() {
    std::uint64_t* seed = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (0x5deece66dull * *seed + 11) & 0xffffffffffffull;
    *seed = v;
    return v >> 17;
}
}  // namespace

// 0x14078d900: manager of gt::BattlePetDefList::SelectRandomPet(...)::{lambda()#1}
bool ManageSelectRandomPetLambda(void** dest, const void* src, std::int32_t op) {
    return ManageEmptyLambda(dest, src, op, GB_GP(void, 0x140cac7e8));
}
// 0x14078d930 / 0x14078d960 / 0x14078dfb0: drand48-style default RNG invokers.
std::uint64_t DefaultRngInvoke1(const void*) { return Lcg48(); }
std::uint64_t DefaultRngInvoke2(const void*) { return Lcg48(); }
std::uint64_t DefaultRngInvoke3(const void*) { return Lcg48(); }
// 0x14078d990: manager of gt::BattlePetDefList::SetupPetTrainer(...)::{lambda()#1}
bool ManageSetupPetTrainerLambda(void** dest, const void* src, std::int32_t op) {
    return ManageEmptyLambda(dest, src, op, GB_GP(void, 0x140cac7d8));
}
// 0x14078d9c0: manager of gt::BattlePetDefList::SetupPetTrainer(...)::{lambda(int)#1}
bool ManageSetupPetTrainerIntLambda(void** dest, void* const* src, std::int32_t op) {
    return ManagePtrLambda(dest, src, op, GB_GP(void, 0x140cac7c8));
}

// 0x14078da00: invoker of the {lambda(int)#1} capturing a std::function<int()>
// RNG by reference: rng() % n, 0 for n == 0.
std::int32_t RngModuloInvoke(void** closure, const std::int32_t* n_ptr) {
    std::int32_t n = *n_ptr;
    if (n == 0) return 0;
    auto* rng = static_cast<StdFunctionRep*>(*closure);
    if (rng->manager == nullptr) sub_140b99cb0();
    std::int32_t v = reinterpret_cast<std::int32_t (*)(void*)>(rng->invoker)(rng);
    if (n == -1 && v == INT_MIN) ThrowInvalidArgument(GB_GP(const char, 0x140caaaa0));  // "Malformed RNG provider"
    return v % n;
}

// 0x14078daa0: destructor of the global pet definition vector (0x128-byte
// records with seven std::string members).
void DestroyPetDefinitions() {
    auto* vec = GB_G(VecRep*, 0x140d05030);
    static constexpr std::uint32_t kStrOffs[7] = {0x100, 0xe0, 0x88, 0x68, 0x48, 0x28, 0x08};
    char* first = vec->begin;
    char* last = vec->end;
    if (first != last) {
        for (char* e = first; e != last; e += 0x128) {
            for (std::uint32_t off : kStrOffs) {
                auto* s = reinterpret_cast<StdStringRep*>(e + off);
                // std::string tmp = std::move(*s); destroyed immediately
                StdStringRep tmp;
                tmp.buf[0] = 0;
                char* p = s->ptr;
                if (p != s->buf) {
                    std::uint64_t c = s->capacity;
                    s->ptr = s->buf;
                    s->buf[0] = 0;
                    tmp.capacity = c;
                    s->size = 0;
                    sub_140af1ff0(p, tmp.capacity + 1);
                } else if (s->size != 0) {
                    std::uint32_t cnt = static_cast<std::uint32_t>(s->size + 1) & 0x3fu;
                    for (std::uint32_t i = 0; i < cnt; ++i) tmp.buf[i] = s->buf[i];
                    s->buf[0] = 0;
                    s->size = 0;
                } else {
                    s->size = 0;
                }
            }
        }
        char* b = vec->end;
        char* a = vec->begin;
        first = a;
        if (b != a) {
            for (char* e = a; e != b; e += 0x128)
                for (std::uint32_t off : kStrOffs) StrDispose(reinterpret_cast<StdStringRep*>(e + off));
            first = vec->begin;
        }
    }
    if (first != nullptr) sub_140af1ff0(first, static_cast<std::uint64_t>(vec->cap - first));
}

// 0x14078dd10: weighted selection over the owned pet registry (0x128-byte
// records: weight at +4, owned flag at +0x120) using rng or the default LCG.
std::int32_t SelectOwnedPet(VecRep* pets, StdFunctionRep* rng) {
    StdFunctionRep f;
    f.storage[0] = nullptr;
    f.storage[1] = nullptr;
    f.manager = nullptr;
    f.invoker = nullptr;
    FnGuard fg{&f};
    std::int32_t total;
    if (rng->manager != nullptr) {
        reinterpret_cast<FnManager>(rng->manager)(&f, rng, 2);
        f.invoker = rng->invoker;
        f.manager = rng->manager;
        total = GB_G(std::int32_t, 0x140df0f00);
    } else {
        total = GB_G(std::int32_t, 0x140df0f00);
        f.manager = reinterpret_cast<void*>(&sub_14078d900);
        f.invoker = reinterpret_cast<void*>(&sub_14078d930);
    }
    std::int32_t target = total;
    if (total != 0) {
        if (f.manager == nullptr) sub_140b99cb0();
        std::int32_t v = reinterpret_cast<std::int32_t (*)(void*)>(f.invoker)(&f);
        if (total == -1 && v == INT_MIN) ThrowInvalidArgument(GB_GP(const char, 0x140caaaa0));
        target = v % total;
    }
    fg.f = nullptr;
    if (f.manager != nullptr) reinterpret_cast<FnManager>(f.manager)(&f, &f, 3);

    char* begin = pets->begin;
    char* end = pets->end;
    std::int32_t sel = target;
    std::int64_t bytes = end - begin;
    if (bytes == 0) {
        sel = 0;
    } else {
        std::uint64_t cnt = static_cast<std::uint64_t>(bytes >> 3) * 0x14c1bacf914c1badull;
        std::int32_t acc = 0;
        std::uint64_t i = 0;
        do {
            char* e = begin + i * 0x128;
            if (e[0x120] != 0) {
                acc += GB_FIELD(std::int32_t, e, 4);
                if (acc > target) {
                    sel = static_cast<std::int32_t>(i);
                    break;
                }
            }
            ++i;
        } while (i < cnt);
        std::int64_t si = sel;
        if (sel < 0 || !(static_cast<std::uint64_t>(si) < cnt))
            sel = 0;
        else if (begin[si * 0x128 + 0x120] == 0)
            sel = 0;
    }
    if (begin == end) ThrowOutOfRange(GB_GP(const char, 0x140cac688));  // "Pet selection outside owned registry"
    return sel;
}

// 0x14078df80: manager of gt::TileExtra::Init(...)::{lambda()#1}
bool ManageTileExtraInitLambda(void** dest, const void* src, std::int32_t op) {
    return ManageEmptyLambda(dest, src, op, GB_GP(void, 0x140cad718));
}
// 0x14078dfe0: manager of gt::TileExtra::Init(...)::{lambda(int)#1}
bool ManageTileExtraInitIntLambda(void** dest, void* const* src, std::int32_t op) {
    return ManagePtrLambda(dest, src, op, GB_GP(void, 0x140cad708));
}
// 0x14078e020: manager of gt::AvatarClothingOwner::RenderObjectOwner(...)::{lambda()#1}
bool ManageRenderObjectOwnerLambda(void** dest, void* const* src, std::int32_t op) {
    return ManagePtrLambda(dest, src, op, GB_GP(void, 0x140cad6b8));
}
// 0x14078e060: manager of gt::AvatarClothingOwner::RenderObjectOwner(...)::{lambda(unsigned int)#1}
bool ManageRenderObjectOwnerU32Lambda(void** dest, void* const* src, std::int32_t op) {
    return ManagePtrLambda(dest, src, op, GB_GP(void, 0x140cad6a8));
}
// 0x14078e0a0: manager of gt::AvatarClothingOwner::BindModifierFlags(...)::{lambda()#1}
bool ManageBindModifierFlagsLambda(void** dest, void* const* src, std::int32_t op) {
    return ManagePtrLambda(dest, src, op, GB_GP(void, 0x140cad698));
}
// 0x14078e0e0: manager of gt::AvatarClothingOwner::BindModifierFlags(...)::{lambda(unsigned int)#1}
bool ManageBindModifierFlagsU32Lambda(void** dest, void* const* src, std::int32_t op) {
    return ManagePtrLambda(dest, src, op, GB_GP(void, 0x140cad688));
}

// 0x14078e120: empty function (not hooked, see below).
void Nullsub97() {}

// 0x14078e130: std::function<uint32()> invoker - u32 at raw +0x1150 of the
// owner's NetAvatar record (+0x1470, redirect at +0x1200), byte-wise.
std::uint32_t AvatarRawField1150Get(void** closure) {
    char* owner = static_cast<char*>(*closure);
    char* rec = GB_FIELD(char*, owner, 0x1470);
    char* r = GB_FIELD(char*, rec, 0x1200);
    if (r == nullptr) r = rec;
    const auto* b = reinterpret_cast<const std::uint8_t*>(r);
    return static_cast<std::uint32_t>(b[0x1150]) | (static_cast<std::uint32_t>(b[0x1152]) << 16) |
           (static_cast<std::uint32_t>(b[0x1151]) << 8) | (static_cast<std::uint32_t>(b[0x1153]) << 24);
}

// 0x14078e180: std::function<void(uint32)> invoker - writes raw +0x1150
// byte-wise and caches the value at owner +0x1548.
void* AvatarRawField1150Set(void** closure, const std::uint32_t* value) {
    char* owner = static_cast<char*>(*closure);
    std::uint32_t v = *value;
    char* rec = GB_FIELD(char*, owner, 0x1470);
    char* t = GB_FIELD(char*, rec, 0x1200);
    if (t == nullptr) t = rec;
    t[0x1150] = static_cast<char>(v);
    t = GB_FIELD(char*, rec, 0x1200);
    if (t == nullptr) t = rec;
    t[0x1151] = static_cast<char>(v >> 8);
    t = GB_FIELD(char*, rec, 0x1200);
    if (t == nullptr) t = rec;
    t[0x1152] = static_cast<char>(v >> 16);
    t = GB_FIELD(char*, rec, 0x1200);
    if (t == nullptr) t = rec;
    t[0x1153] = static_cast<char>(v >> 24);
    char* o2 = static_cast<char*>(*closure);
    GB_FIELD(std::uint32_t, o2, 0x1548) = v;
    return o2;
}

}  // namespace gt::inventory

GB_HOOK(0x140787650, gt::inventory::MergeAdaptiveResize)
GB_HOOK(0x140787fe0, gt::inventory::HsvToRgb)
GB_HOOK(0x1407882f0, gt::inventory::BuildPetSpriteLayers)
GB_HOOK(0x140788650, gt::inventory::LoadPetRendererTextures)
GB_HOOK(0x140788a50, gt::inventory::LayerReallocAppend)
GB_HOOK(0x140788bb0, gt::inventory::PushRenderLayer)
GB_HOOK(0x140788c90, gt::inventory::BuildItemLayers)
GB_HOOK(0x14078a120, gt::inventory::ComputeInventoryDisplay)
GB_HOOK(0x14078a730, gt::inventory::FillQuickSlots)
GB_HOOK(0x14078a830, gt::inventory::InsertionSort)
GB_HOOK(0x14078ac60, gt::inventory::InplaceStableSort)
GB_HOOK(0x14078b460, gt::inventory::MergeSortWithBuffer)
GB_HOOK(0x14078c340, gt::inventory::StableSortAdaptiveResize)
GB_HOOK(0x14078c440, gt::inventory::StableSortEntries)
GB_HOOK(0x14078c5f0, gt::inventory::ComputePanelRects)
GB_HOOK(0x14078c7b0, gt::inventory::UiScaleFromProviders)
GB_HOOK(0x14078c940, gt::inventory::UiScaleFromValues)
GB_HOOK(0x14078cac0, gt::inventory::SetLuaFishingVerifyEnv)
GB_HOOK(0x14078cb00, gt::inventory::IsAbsolutePath)
GB_HOOK(0x14078cb50, gt::inventory::RealPath)
GB_HOOK(0x14078cfa0, gt::inventory::FormatItemAmount)
GB_HOOK(0x14078d390, gt::inventory::ParseInventory)
GB_HOOK(0x14078d900, gt::inventory::ManageSelectRandomPetLambda)
GB_HOOK(0x14078d930, gt::inventory::DefaultRngInvoke1)
GB_HOOK(0x14078d960, gt::inventory::DefaultRngInvoke2)
GB_HOOK(0x14078d990, gt::inventory::ManageSetupPetTrainerLambda)
GB_HOOK(0x14078d9c0, gt::inventory::ManageSetupPetTrainerIntLambda)
GB_HOOK(0x14078da00, gt::inventory::RngModuloInvoke)
GB_HOOK(0x14078daa0, gt::inventory::DestroyPetDefinitions)
GB_HOOK(0x14078dd10, gt::inventory::SelectOwnedPet)
GB_HOOK(0x14078df80, gt::inventory::ManageTileExtraInitLambda)
GB_HOOK(0x14078dfb0, gt::inventory::DefaultRngInvoke3)
GB_HOOK(0x14078dfe0, gt::inventory::ManageTileExtraInitIntLambda)
GB_HOOK(0x14078e020, gt::inventory::ManageRenderObjectOwnerLambda)
GB_HOOK(0x14078e060, gt::inventory::ManageRenderObjectOwnerU32Lambda)
GB_HOOK(0x14078e0a0, gt::inventory::ManageBindModifierFlagsLambda)
GB_HOOK(0x14078e0e0, gt::inventory::ManageBindModifierFlagsU32Lambda)
// 0x14078e120 (nullsub_97, 1-byte `ret`) is not hooked: --check cannot patch a 1-byte function.
GB_HOOK(0x14078e130, gt::inventory::AvatarRawField1150Get)
GB_HOOK(0x14078e180, gt::inventory::AvatarRawField1150Set)
