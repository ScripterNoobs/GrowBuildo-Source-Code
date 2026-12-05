// Batch gt-0322 (index 321): gt-app functions at 0x1404d8ec0..0x1404e2fb3,
// helpers of gt::ClientLuaHUDNative (the native Lua HUD; RTTI names of its
// Sync(NativeWorldUI*, bool) lambdas are the typeinfo objects at
// 0x140c6c600..0x140c6c650).
// Translated from rebuild-asm/text/chunks/1404d8ec0.asm and the ida-full
// Hex-Rays output; LSDA call-site tables were read from .xdata to place the
// try/catch(...) regions and cleanup landing pads.
//
// ClientLuaHUDNative layout as used here (GB_FIELD offsets):
//   +0x00 void*    owner        (passed to 0x140678ea0, *owner = model state:
//                                +0x10/+0x18 shared_ptr, +0x50 arg, +0x58 "in update" flag)
//   +0x10 void*    view         (*view: +0x38 flag, +0x40 text; view+0x10/+0x18 shared_ptr)
//   +0x20 void*    target       (+0x118, +0x140, +0x1e8 float)
//   +0x28 void*    handle_28
//   +0x30 void*    handle_30
//   +0x38 connection_38, +0x48 connection_48 (released by 0x140006e40)
//   +0x60 std::map<uint64_t, HudItem> header (+0x68 root, +0x70/+0x78, +0x80 size),
//         nodes 0x80 bytes: key +0x20, std::string +0x28, floats +0x60..+0x6c,
//         flags +0x70/+0x71, +0x78 entity
//   +0x88 uint64   key passed to 0x140678ea0
//   +0x90 uint8    enabled, +0x91 uint8 action_text_set
//   +0x98 std::string action_text
//
// Skipped (see work/manifest/batch_321.json): 0x1404dcb70 (typed
// catch(const std::exception&) handler), 0x1404de8e0 (15 KB layout routine),
// 0x1404e25f0 (constructor wrapped in boost::shared_ptr adoption with a
// catch(...)/rethrow that inlines the whole model destructor).
#include <cstdint>
#include <cstring>
#include <string>
#include <utility>
#include <new>
#include <vector>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_321_types.hpp"

using gt::ui::b321::FunctionBuffer;
using gt::ui::b321::HeapFunctor20;
using gt::ui::b321::HeapFunctor28;
using gt::ui::b321::HudElem64;
using gt::ui::b321::HudElem64Vec;
using gt::ui::b321::HudPlacementQuery;
using gt::ui::b321::HudSortEntry;
using gt::ui::b321::HudStrPair72;
using gt::ui::b321::HudStrPair96;
using gt::ui::b321::NodePair;
using gt::ui::b321::RawStr;
using gt::ui::b321::SharedRef;
using gt::ui::b321::StdFunction;
using gt::ui::b321::WeakRef;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* obj);                                    // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140aa5ba0(void* self, const char* what);                 // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* self);                                   // std::logic_error::~logic_error
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
bool sub_140a847f0(const void* a, const void* b);                 // type_info equality
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                    std::uint64_t len2);                          // string::_M_replace
void sub_140ad2440(void* dst, const void* src);                   // string::_M_assign
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void sub_1400057b0(void* ctrl);                                   // std::_Sp_counted_base::_M_release
void sub_140077ce0(void* ctrl);                                   // std::_Sp_counted_base::_M_release_last_use_cold
void sub_14008c2e0(void* pn);                                     // boost sp_counted_base::weak_release

// original code
void sub_140678ea0(void* owner, const std::string* key, std::uint64_t id, std::uint64_t a4,
                   std::int32_t a5);                              // remove HUD queue entries for key
void sub_140006e40(void* connection);                             // disconnect a signal connection
void sub_1405f0840(void* a, void* b);                             // release HUD handle pair
void sub_14078c5f0(void* out, float a, float b, float c);         // build a view rect
void sub_140302bf0(void* target, void* rect, std::int32_t flags); // apply view rect
bool sub_140672e60(void* owner, void* item, std::uint64_t item_20, std::uint64_t model_50,
                   void* out);                                    // resolve HUD item placement
void sub_14023aa90(void* dst, const void* src);                   // 24-byte range operator=
void* sub_1404d7ca0(const void* first, const void* last, void* dest);  // uninitialized_copy (64-byte elems)
void sub_140665200(void* obj, SharedRef* src, StdFunction* fn, std::uint64_t* dims);  // payload ctor
void sub_1404d89c0(HudSortEntry* a, HudSortEntry* b);             // std::swap<HudSortEntry>
void sub_1404dd0c0(void* node);                                   // HUD item map _M_erase (this batch)
void sub_14065f5a0(void* node);                                   // model map _M_erase
void sub_1406474b0(void* owner, void* key, std::uint64_t handle);
void sub_140645fe0(void* owner, void* key);
}

namespace gt::ui {

namespace {

// ---------------------------------------------------------------------------
// Small shared helpers.

// The trap on counter overflow (lock xadd; cmp 0x7fffffff; jz ud2).
inline void SharedAddRefChecked(char* ctrl) {
    std::int32_t old = __atomic_fetch_add(reinterpret_cast<std::int32_t*>(ctrl + 8), 1, __ATOMIC_ACQ_REL);
    if (old == 0x7fffffff) __builtin_trap();
}

// Inlined std::_Sp_counted_base<_S_atomic>::_M_release (GCC 16 form).
inline void SharedReleaseInline(char* ctrl) {
    if (__atomic_load_n(reinterpret_cast<std::uint64_t*>(ctrl + 8), __ATOMIC_RELAXED) == 0x100000001ull) {
        GB_FIELD(std::uint64_t, ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);  // _M_dispose
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);  // _M_destroy
        return;
    }
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(ctrl + 8), 1, __ATOMIC_ACQ_REL) == 0)
        sub_140077ce0(ctrl);
}

// boost weak count add_ref with the overflow trap (lock add [pn+0xc],1; jz ud2).
inline void WeakAddRefChecked(char* pn) {
    if (__atomic_add_fetch(reinterpret_cast<std::int32_t*>(pn + 0xc), 1, __ATOMIC_ACQ_REL) == 0)
        __builtin_trap();
}

// The "hud.actions" removal call: a std::string temporary disposed on unwind.
inline void RemoveHudActions(char* hud) {
    std::string key("hud.actions");
    sub_140678ea0(GB_FIELD(void*, hud, 0x0), &key, GB_FIELD(std::uint64_t, hud, 0x88), 0, 0);
}

// Inlined body of the HUD item map erase loop at hud+0x60 (nodes 0x80 bytes).
inline void EraseItemNodes(char* node) {
    while (node != nullptr) {
        char* cur = node;
        sub_1404dd0c0(GB_FIELD(void*, cur, 0x18));
        node = GB_FIELD(char*, cur, 0x10);
        RawStr& s = GB_FIELD(RawStr, cur, 0x28);
        if (s.p != cur + 0x38) sub_140af1ff0(s.p, s.cap + 1);
        sub_140af1ff0(cur, 0x80);
    }
}

// throw std::logic_error("HUD model is not reentrant").
[[noreturn]] void ThrowNotReentrant() {
    void* ex = sub_140af2120(0x10);
    struct FreeGuard {
        void* p;
        ~FreeGuard() {
            if (p != nullptr) sub_140af2410(p);
        }
    } guard{ex};
    sub_140aa5ba0(ex, GB_GP(const char, 0x140c6bfb1));  // "HUD model is not reentrant"
    guard.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), &sub_140aa5e20);  // typeinfo for std::logic_error
}

// Body of 0x1404dd3a0 (also inlined at the start of 0x1404dd4c0 / 0x1404e2a10).
inline void ClearActionsBody(char* hud) {
    RemoveHudActions(hud);
    sub_140006e40(hud + 0x48);
    void* a = GB_FIELD(void*, hud, 0x28);
    if (a != nullptr) {
        void* b = GB_FIELD(void*, hud, 0x30);
        if (b != nullptr) sub_1405f0840(a, b);
    }
    char* node = GB_FIELD(char*, hud, 0x68);
    GB_FIELD(void*, hud, 0x30) = nullptr;
    EraseItemNodes(node);
    GB_FIELD(void*, hud, 0x68) = nullptr;
    GB_FIELD(char*, hud, 0x70) = hud + 0x60;
    GB_FIELD(char*, hud, 0x78) = hud + 0x60;
    GB_FIELD(std::uint64_t, hud, 0x80) = 0;
}

// Body of 0x1404dd4c0 (also inlined into 0x1404e2a10).
inline void ResetBody(char* hud) {
    ClearActionsBody(hud);
    sub_140006e40(hud + 0x38);
    char* target = GB_FIELD(char*, hud, 0x20);
    if (target != nullptr) {
        void* h = GB_FIELD(void*, hud, 0x28);
        if (h != nullptr) {
            void* cur = GB_FIELD(void*, target, 0x118);
            if (cur != nullptr && GB_FIELD(std::uint64_t, target, 0x140) != 0 && h == cur) {
                alignas(16) std::uint8_t rect[0x40];
                const float b = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
                const float a = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
                sub_14078c5f0(rect, a, b, GB_FIELD(float, target, 0x1e8));
                sub_140302bf0(target, rect, 0);
            }
        }
    }
    GB_FIELD(std::uint8_t, hud, 0x90) = 0;
    GB_FIELD(void*, hud, 0x20) = nullptr;
    GB_FIELD(void*, hud, 0x28) = nullptr;
}

// ---------------------------------------------------------------------------
// HudSortEntry ordering (std::sort internals instantiated for it).

inline bool EntryLess(const HudSortEntry& a, const HudSortEntry& b) {
    if (a.key != b.key) return a.key < b.key;
    if (a.s0 != b.s0) return a.s0 < b.s0;
    return a.s1 < b.s1;
}

}  // namespace

// 0x1404d8ec0: ClientLuaHUDNative - store the action text and drop the queued
// "hud.actions" entries; any exception is swallowed (catch(...)).
void ClientLuaHUDNative_SetActionText(char* hud, const char* text) {
    GB_FIELD(std::uint8_t, hud, 0x91) = 1;
    const std::uint64_t n = std::strlen(text);
    try {
        sub_140acf670(hud + 0x98, 0, GB_FIELD(std::uint64_t, hud, 0xa0), text, n);
        RemoveHudActions(hud);
    } catch (...) {
    }
}

// 0x1404d8f90: std::_Rb_tree<uint64_t, ...>::_M_get_insert_unique_pos (key at node +0x20).
NodePair* ItemMap_GetInsertUniquePos(NodePair* result, char* tree, std::uint64_t key) {
    char* x = GB_FIELD(char*, tree, 0x10);
    char* y = tree + 8;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = key < GB_FIELD(std::uint64_t, x, 0x20);
        x = comp ? GB_FIELD(char*, x, 0x10) : GB_FIELD(char*, x, 0x18);
    }
    char* j = y;
    if (comp) {
        if (j == GB_FIELD(char*, tree, 0x18)) {
            result->first = nullptr;
            result->second = y;
            return result;
        }
        j = static_cast<char*>(sub_140aec1b0(j));
    }
    if (GB_FIELD(std::uint64_t, j, 0x20) < key) {
        result->first = nullptr;
        result->second = y;
    } else {
        result->first = j;
        result->second = nullptr;
    }
    return result;
}

// 0x1404d9060: HudSortEntry operator< (key, then s0, then s1).
bool HudSortEntry_Less(const HudSortEntry* a, const HudSortEntry* b) {
    return EntryLess(*a, *b);
}

// 0x1404d91b0: std::__unguarded_linear_insert<HudSortEntry*>.
void HudSortEntry_UnguardedLinearInsert(HudSortEntry* last) {
    HudSortEntry val(std::move(*last));
    HudSortEntry* next = last - 1;
    while (EntryLess(val, *next)) {
        *last = std::move(*next);
        last = next;
        --next;
    }
    *last = std::move(val);
}

// 0x1404d9830: std::__insertion_sort<HudSortEntry*>.
void HudSortEntry_InsertionSort(HudSortEntry* first, HudSortEntry* last) {
    if (first == last) return;
    for (HudSortEntry* i = first + 1; i != last; ++i) {
        if (EntryLess(*i, *first)) {
            HudSortEntry val(std::move(*i));
            for (HudSortEntry* p = i; p != first; --p) *p = std::move(*(p - 1));
            *first = std::move(val);
        } else {
            HudSortEntry_UnguardedLinearInsert(i);
        }
    }
}

// 0x1404da0a0: std::__adjust_heap<HudSortEntry*, long long, HudSortEntry>
// (value passed by invisible reference, owned by the caller).
void HudSortEntry_AdjustHeap(HudSortEntry* first, std::int64_t hole, std::int64_t len, HudSortEntry* value) {
    const std::int64_t top = hole;
    std::int64_t child = hole;
    while (child < (len - 1) / 2) {
        child = 2 * (child + 1);
        if (EntryLess(first[child], first[child - 1])) child--;
        first[hole] = std::move(first[child]);
        hole = child;
    }
    if ((len & 1) == 0 && child == (len - 2) / 2) {
        child = 2 * (child + 1);
        first[hole] = std::move(first[child - 1]);
        hole = child - 1;
    }
    // __push_heap(first, hole, top, std::move(value))
    HudSortEntry v(std::move(*value));
    std::int64_t parent = (hole - 1) / 2;
    while (hole > top && EntryLess(first[parent], v)) {
        first[hole] = std::move(first[parent]);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    first[hole] = std::move(v);
}

namespace {

inline void PopHeap(HudSortEntry* first, HudSortEntry* last, HudSortEntry* result) {
    HudSortEntry value(std::move(*result));
    *result = std::move(*first);
    HudSortEntry_AdjustHeap(first, 0, last - first, &value);
}

inline void MoveMedianToFirst(HudSortEntry* result, HudSortEntry* a, HudSortEntry* b, HudSortEntry* c) {
    if (EntryLess(*a, *b)) {
        if (EntryLess(*b, *c))
            sub_1404d89c0(result, b);
        else if (EntryLess(*a, *c))
            sub_1404d89c0(result, c);
        else
            sub_1404d89c0(result, a);
    } else if (EntryLess(*a, *c)) {
        sub_1404d89c0(result, a);
    } else if (EntryLess(*b, *c)) {
        sub_1404d89c0(result, c);
    } else {
        sub_1404d89c0(result, b);
    }
}

inline HudSortEntry* UnguardedPartition(HudSortEntry* first, HudSortEntry* last, HudSortEntry* pivot) {
    for (;;) {
        while (EntryLess(*first, *pivot)) ++first;
        --last;
        while (EntryLess(*pivot, *last)) --last;
        if (!(first < last)) return first;
        sub_1404d89c0(first, last);
        ++first;
    }
}

}  // namespace

// 0x1404daec0: std::__introsort_loop<HudSortEntry*, long long> (threshold 16).
void HudSortEntry_IntrosortLoop(HudSortEntry* first, HudSortEntry* last, std::int64_t depth) {
    while (last - first > 16) {
        if (depth == 0) {
            // std::__partial_sort(first, last, last): __heap_select + __sort_heap.
            HudSortEntry* middle = last;
            const std::int64_t len = middle - first;
            if (len >= 2) {
                std::int64_t parent = (len - 2) / 2;
                for (;;) {
                    HudSortEntry value(std::move(first[parent]));
                    HudSortEntry_AdjustHeap(first, parent, len, &value);
                    if (parent == 0) break;
                    parent--;
                }
            }
            for (HudSortEntry* i = middle; i < last; ++i)
                if (EntryLess(*i, *first)) PopHeap(first, middle, i);
            while (middle - first > 1) {
                --middle;
                PopHeap(first, middle, middle);
            }
            return;
        }
        --depth;
        HudSortEntry* mid = first + (last - first) / 2;
        MoveMedianToFirst(first, first + 1, mid, last - 1);
        HudSortEntry* cut = UnguardedPartition(first + 1, last, first);
        HudSortEntry_IntrosortLoop(cut, last, depth);
        last = cut;
    }
}

// ---------------------------------------------------------------------------
// boost::function managers (ops: 0 clone, 1 move, 2 destroy, 3 check type,
// other: get type).

namespace {

// In-place 16-byte functor holding a boost::weak_ptr.
inline void ManageWeakInPlace(WeakRef* in, FunctionBuffer* out, std::uint32_t op, const void* tinfo) {
    if (op == 4) {
        out->obj_ptr = const_cast<void*>(tinfo);
        out->cv_flags = 0;
        return;
    }
    if (op <= 1) {
        WeakRef* dst = reinterpret_cast<WeakRef*>(out);
        *dst = *in;
        if (dst->pn != nullptr) WeakAddRefChecked(dst->pn);
        if (op == 1) {
            if (in->pn != nullptr) sub_14008c2e0(in->pn);
        }
        return;
    }
    if (op == 2) {
        char* pn = reinterpret_cast<WeakRef*>(out)->pn;
        if (pn != nullptr) {
            if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(pn + 0xc), 1, __ATOMIC_ACQ_REL) == 0)
                GB_VCALL(void(void*), pn, 0x18)(pn);  // destroy()
        }
        return;
    }
    if (op == 3) {
        const bool same = sub_140a847f0(out->obj_ptr, tinfo);
        out->obj_ptr = same ? static_cast<void*>(in) : nullptr;
        return;
    }
    out->obj_ptr = const_cast<void*>(tinfo);
    out->cv_flags = 0;
}

// Heap functor: weak_ptr followed by trivially copied captures.
template <typename F>
inline void ManageWeakHeap(F** in, FunctionBuffer* out, std::uint32_t op, const void* tinfo) {
    if (op == 4) {
        out->obj_ptr = const_cast<void*>(tinfo);
        out->cv_flags = 0;
        return;
    }
    if (op == 0) {
        F* src = *in;
        F* p = static_cast<F*>(sub_140af2030(sizeof(F)));
        p->ref = src->ref;
        if (p->ref.pn != nullptr) WeakAddRefChecked(p->ref.pn);
        for (unsigned i = 0; i < sizeof(p->cap) / sizeof(p->cap[0]); ++i) p->cap[i] = src->cap[i];
        out->obj_ptr = p;
        return;
    }
    if (op == 1) {
        out->obj_ptr = *in;
        *in = nullptr;
        return;
    }
    if (op == 2) {
        F* p = static_cast<F*>(out->obj_ptr);
        if (p != nullptr) {
            if (p->ref.pn != nullptr) sub_14008c2e0(p->ref.pn);
            sub_140af1ff0(p, sizeof(F));
        }
        out->obj_ptr = nullptr;
        return;
    }
    if (op == 3) {
        if (sub_140a847f0(out->obj_ptr, tinfo)) {
            out->obj_ptr = *in;
            return;
        }
        out->obj_ptr = nullptr;
        return;
    }
    out->obj_ptr = const_cast<void*>(tinfo);
    out->cv_flags = 0;
}

}  // namespace

// 0x1404dbef0 / 0x1404dbfd0: managers of in-place weak_ptr lambdas
// (typeinfo 0x140c6c650 / 0x140c6c640).
void SyncWeakLambda_c6c650_Manage(WeakRef* in, FunctionBuffer* out, std::uint32_t op) {
    ManageWeakInPlace(in, out, op, GB_GP(const char, 0x140c6c650));
}
void SyncWeakLambda_c6c640_Manage(WeakRef* in, FunctionBuffer* out, std::uint32_t op) {
    ManageWeakInPlace(in, out, op, GB_GP(const char, 0x140c6c640));
}

// 0x1404dc0b0 / 0x1404dc1f0 / 0x1404dc330 / 0x1404dc470: managers of
// ClientLuaHUDNative::Sync(NativeWorldUI*, bool)::{lambda(VariantList*)#1..#4}.
void Sync_VariantListLambda1_Manage(HeapFunctor20** in, FunctionBuffer* out, std::uint32_t op) {
    ManageWeakHeap(in, out, op, GB_GP(const char, 0x140c6c630));
}
void Sync_VariantListLambda2_Manage(HeapFunctor28** in, FunctionBuffer* out, std::uint32_t op) {
    ManageWeakHeap(in, out, op, GB_GP(const char, 0x140c6c620));
}
void Sync_VariantListLambda3_Manage(HeapFunctor28** in, FunctionBuffer* out, std::uint32_t op) {
    ManageWeakHeap(in, out, op, GB_GP(const char, 0x140c6c610));
}
void Sync_VariantListLambda4_Manage(HeapFunctor28** in, FunctionBuffer* out, std::uint32_t op) {
    ManageWeakHeap(in, out, op, GB_GP(const char, 0x140c6c600));
}

// 0x1404dc5b0: std::vector<HudElem64>::_M_assign_aux(first, last) (forward iterators).
void HudElem64Vec_AssignRange(HudElem64Vec* v, const HudElem64* first, const HudElem64* last) {
    HudElem64* begin = v->begin;
    const std::uint64_t n = reinterpret_cast<const char*>(last) - reinterpret_cast<const char*>(first);
    auto copy_over = [](const HudElem64* src, const HudElem64* src_end, HudElem64* dst) {
        while (src != src_end) {
            sub_140ad2440(&dst->name, &src->name);
            sub_14023aa90(&dst->range, &src->range);
            dst->i38 = src->i38;
            dst->b3c = src->b3c;
            ++src;
            ++dst;
        }
        return dst;
    };
    auto destroy = [](HudElem64* p, HudElem64* e) {
        for (; p != e; ++p) {
            if (p->range.begin != nullptr) sub_140af1ff0(p->range.begin, p->range.cap - p->range.begin);
            if (p->name.p != p->name.buf) sub_140af1ff0(p->name.p, p->name.cap + 1);
        }
    };
    if (static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) - reinterpret_cast<char*>(begin)) < n) {
        if (n > 0x7fffffffffffffc0ull)
            sub_140b99a30(GB_GP(const char, 0x140c6bf80));  // "cannot create std::vector larger than max_size()"
        HudElem64* p = static_cast<HudElem64*>(sub_140af2030(n));
        {
            struct Guard {
                void* p;
                std::uint64_t n;
                ~Guard() {
                    if (p != nullptr) sub_140af1ff0(p, n);
                }
            } guard{p, n};
            sub_1404d7ca0(first, last, p);
            guard.p = nullptr;
        }
        destroy(v->begin, v->end);
        if (v->begin != nullptr)
            sub_140af1ff0(v->begin, reinterpret_cast<char*>(v->cap) - reinterpret_cast<char*>(v->begin));
        v->begin = p;
        HudElem64* e = reinterpret_cast<HudElem64*>(reinterpret_cast<char*>(p) + n);
        v->end = e;
        v->cap = e;
        return;
    }
    HudElem64* end = v->end;
    if (static_cast<std::uint64_t>(reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin)) < n) {
        const HudElem64* mid = reinterpret_cast<const HudElem64*>(
            reinterpret_cast<const char*>(first) + (reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin)));
        copy_over(first, mid, begin);
        v->end = static_cast<HudElem64*>(sub_1404d7ca0(mid, last, v->end));
        return;
    }
    HudElem64* new_end = copy_over(first, last, begin);
    end = v->end;
    if (end != new_end) {
        destroy(new_end, end);
        v->end = new_end;
    }
}

// 0x1404dc7a0: std::__shared_count(_Sp_alloc_shared_tag, ...) for an 8-byte
// payload: allocate the 0x18-byte _Sp_counted_ptr_inplace (vtable from the
// refptr at 0x140d09100, +0x10) and construct the payload at +0x10 from a copy
// of `src`, an empty std::function and the size pair {64, 256}.
void HudPayload_MakeShared(char** out_ctrl, char** out_ptr, const SharedRef* src) {
    char* cb = static_cast<char*>(sub_140af2030(0x18));
    StdFunction fn;
    fn.data[0] = 0;
    fn.data[1] = 0;
    fn.manager = nullptr;
    fn.invoker = nullptr;
    GB_FIELD(std::uint64_t, cb, 8) = 0x100000001ull;
    GB_FIELD(char*, cb, 0) = GB_G(char*, 0x140d09100) + 0x10;
    SharedRef copy;
    copy.ptr = src->ptr;
    copy.ctrl = src->ctrl;
    if (copy.ctrl != nullptr) SharedAddRefChecked(copy.ctrl);
    std::uint64_t dims[2] = {0x40, 0x100};
    {
        struct Guard {
            SharedRef* copy;
            StdFunction* fn;
            char* cb;
            ~Guard() {
                if (cb == nullptr) return;
                if (copy->ctrl != nullptr) sub_1400057b0(copy->ctrl);
                if (fn->manager != nullptr) fn->manager(fn, fn, 3);
                sub_140af1ff0(cb, 0x18);
            }
        } guard{&copy, &fn, cb};
        sub_140665200(cb + 0x10, &copy, &fn, dims);
        guard.cb = nullptr;
    }
    if (copy.ctrl != nullptr) sub_1400057b0(copy.ctrl);
    if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);
    *out_ctrl = cb;
    *out_ptr = cb + 0x10;
}

// 0x1404dc8d0: ClientLuaHUDNative - resolve the placement of `item` (the
// value of an item-map node, node +0x28) into `out` when the HUD is bound to
// the current model; throws logic_error("HUD model is not reentrant").
bool ClientLuaHUDNative_ResolveItem(char* hud, char* item, char* out) {
    if (GB_FIELD(void*, hud, 0x28) == nullptr || GB_FIELD(void*, hud, 0x30) == nullptr) return false;
    if (GB_FIELD(std::uint8_t, hud, 0x91) != 0) return false;
    char* view = GB_FIELD(char*, hud, 0x10);
    if (GB_FIELD(std::uint8_t, GB_FIELD(char*, view, 0), 0x38) != 0) return false;
    {
        struct Local {
            void* ptr;
            char* ctrl;
            ~Local() {
                if (ctrl != nullptr) sub_1400057b0(ctrl);
            }
        } local{GB_FIELD(void*, view, 0x10), GB_FIELD(char*, view, 0x18)};
        if (local.ctrl != nullptr) SharedAddRefChecked(local.ctrl);
        char* model = GB_FIELD(char*, GB_FIELD(char*, hud, 0x0), 0);
        if (GB_FIELD(std::uint8_t, model, 0x58) != 0) ThrowNotReentrant();
        void* owner_ptr = GB_FIELD(void*, model, 0x10);
        char* owner_ctrl = GB_FIELD(char*, model, 0x18);
        bool same;
        if (owner_ctrl != nullptr) {
            SharedAddRefChecked(owner_ctrl);
            same = local.ptr == owner_ptr;
            sub_1400057b0(owner_ctrl);
        } else {
            same = local.ptr == owner_ptr;
        }
        if (!same) return false;
    }
    void* owner = GB_FIELD(void*, hud, 0x0);
    char* model = GB_FIELD(char*, owner, 0);
    if (GB_FIELD(std::uint8_t, model, 0x58) != 0) ThrowNotReentrant();
    if (!sub_140672e60(owner, item, GB_FIELD(std::uint64_t, item, 0x20), GB_FIELD(std::uint64_t, model, 0x50), out))
        return false;
    if (GB_FIELD(std::uint64_t, out, 0x8) != GB_FIELD(std::uint64_t, item, 0x28)) return false;
    const std::uint64_t v30 = GB_FIELD(std::uint64_t, item, 0x30);
    if (GB_FIELD(std::uint64_t, out, 0x20) != v30) return false;
    return GB_FIELD(std::uint64_t, out, 0x188) == v30;
}

// 0x1404dd0c0: std::_Rb_tree<uint64_t, pair<..., HudItem>>::_M_erase (node 0x80,
// std::string at +0x28).
void ItemMap_Erase(char* node) {
    while (node != nullptr) {
        ItemMap_Erase(GB_FIELD(char*, node, 0x18));
        char* left = GB_FIELD(char*, node, 0x10);
        RawStr& s = GB_FIELD(RawStr, node, 0x28);
        if (s.p != node + 0x38) sub_140af1ff0(s.p, s.cap + 1);
        sub_140af1ff0(node, 0x80);
        node = left;
    }
}

// 0x1404dd3a0: ClientLuaHUDNative - drop "hud.actions", disconnect, release
// the handle pair and clear the item map.
char* ClientLuaHUDNative_ClearActions(char* hud) {
    ClearActionsBody(hud);
    return hud + 0x60;
}

// 0x1404dd4c0: ClientLuaHUDNative - full reset (ClearActions + second
// connection + restore the target view rect when it still shows this HUD).
void ClientLuaHUDNative_Reset(char* hud) {
    ResetBody(hud);
}

// 0x1404dd670: default-initialise a HUD placement query (first 0x108 bytes).
void HudPlacementQuery_Init(char* q) {
    GB_FIELD(std::uint64_t, q, 0x20) = 0;
    GB_FIELD(char*, q, 0x28) = q + 0x38;
    GB_FIELD(char*, q, 0x60) = q + 0x70;
    GB_FIELD(char*, q, 0x88) = q + 0x98;
    GB_FIELD(char*, q, 0xa8) = q + 0xb8;
    GB_FIELD(char*, q, 0xc8) = q + 0xd8;
    std::memcpy(q + 0xb8, "friends", 8);
    GB_FIELD(std::uint64_t, q, 0xf0) = GB_G(std::uint64_t, 0x140c6c748);
    GB_FIELD(std::uint8_t, q, 0x38) = 0;
    GB_FIELD(std::uint64_t, q, 0x30) = 0;
    GB_FIELD(std::int32_t, q, 0x48) = 0;
    GB_FIELD(std::uint64_t, q, 0x50) = 0;
    GB_FIELD(std::int32_t, q, 0x58) = 0;
    GB_FIELD(std::uint8_t, q, 0x70) = 0;
    GB_FIELD(std::uint64_t, q, 0x68) = 0;
    GB_FIELD(std::int32_t, q, 0x80) = 0;
    GB_FIELD(std::uint8_t, q, 0x98) = 0;
    GB_FIELD(std::uint64_t, q, 0x90) = 0;
    GB_FIELD(std::uint64_t, q, 0xb0) = 7;
    std::memcpy(q + 0xd8, "after", 6);
    GB_FIELD(std::uint64_t, q, 0xd0) = 5;
    GB_FIELD(std::int32_t, q, 0xe8) = 0;
    GB_FIELD(std::int32_t, q, 0xf8) = -1;
    GB_FIELD(std::uint16_t, q, 0xfc) = 0x101;
    GB_FIELD(std::uint8_t, q, 0x100) = 0;
    std::memset(q, 0, 0x20);
}

// 0x1404dd790: ClientLuaHUDNative - centre of the placed HUD item `key`
// (only for visible+placed items while the HUD is enabled).
bool ClientLuaHUDNative_ItemCenter(char** self, std::uint64_t key, float* x, float* y) {
    char* hud = *self;
    char* header = hud + 0x60;
    char* node = GB_FIELD(char*, hud, 0x68);
    char* found = header;
    if (node == nullptr) return false;
    while (node != nullptr) {
        if (GB_FIELD(std::uint64_t, node, 0x20) < key) {
            node = GB_FIELD(char*, node, 0x18);
        } else {
            found = node;
            node = GB_FIELD(char*, node, 0x10);
        }
    }
    if (found == header || key < GB_FIELD(std::uint64_t, found, 0x20)) return false;
    if (GB_FIELD(std::uint8_t, found, 0x70) == 0) return false;
    if (GB_FIELD(std::uint8_t, found, 0x71) == 0) return false;
    if (GB_FIELD(std::uint8_t, hud, 0x90) == 0) return false;
    HudPlacementQuery q{.zero_00 = {},
                        .value_20 = 0,
                        .name = {},
                        .str_60 = {},
                        .str_88 = {},
                        .group = std::string("friends"),
                        .relation = std::string("after"),
                        .value_f0 = GB_G(std::uint64_t, 0x140c6c748),
                        .value_f8 = -1,
                        .value_fc = 0x101};
    const bool r = ClientLuaHUDNative_ResolveItem(*self, found + 0x28, reinterpret_cast<char*>(&q));
    if (r) {
        *x = GB_FIELD(float, found, 0x68) * 0.5f + GB_FIELD(float, found, 0x60);
        *y = 0.5f * GB_FIELD(float, found, 0x6c) + GB_FIELD(float, found, 0x64);
    }
    return r;
}

// 0x1404ddb60 / 0x1404ddbf0 / 0x1404ddc80: std::vector<T>::~vector for
// elements holding two std::strings (80 / 96 / 72 bytes).
void HudSortEntryVec_Destroy(std::vector<HudSortEntry>* v) {
    v->~vector();
}
void HudStrPair96Vec_Destroy(std::vector<HudStrPair96>* v) {
    v->~vector();
}
void HudStrPair72Vec_Destroy(std::vector<HudStrPair72>* v) {
    v->~vector();
}

// 0x1404ddd10: std::vector<HudSortEntry>::push_back(HudSortEntry&&)
// (inlined emplace_back + _M_realloc_append; elements are relocated by move
// construction + destruction, the old block freed with its capacity size).
void HudSortEntryVec_PushBack(HudSortEntry** v, HudSortEntry* value) {
    HudSortEntry* end = v[1];
    if (end != v[2]) {
        new (end) HudSortEntry(std::move(*value));
        v[1] = end + 1;
        return;
    }
    HudSortEntry* old = v[0];
    const std::uint64_t n = static_cast<std::uint64_t>(end - old);
    constexpr std::uint64_t kMax = 0x199999999999999ull;
    if (n == kMax) sub_140b99a30(GB_GP(const char, 0x140c6bf62));  // "vector::_M_realloc_append"
    std::uint64_t len = n + (n != 0 ? n : 1);
    if (len > kMax) len = kMax;
    HudSortEntry* nb = static_cast<HudSortEntry*>(sub_140af2030(len * sizeof(HudSortEntry)));
    new (nb + n) HudSortEntry(std::move(*value));
    HudSortEntry* dst = nb;
    for (HudSortEntry* src = old; src != end; ++src, ++dst) {
        new (dst) HudSortEntry(std::move(*src));
        src->~HudSortEntry();
    }
    if (old != nullptr)
        sub_140af1ff0(old, reinterpret_cast<char*>(v[2]) - reinterpret_cast<char*>(old));
    v[0] = nb;
    v[1] = dst + 1;
    v[2] = nb + len;
}

// 0x1404e2400: std::_Sp_counted_ptr<HudModel*>::_M_dispose - delete the
// 0x90-byte HUD model (unregister queued handles, free its map, std::function
// and owner shared_ptr).
void HudModelPtr_Dispose(char* self) noexcept {
    char* m = GB_FIELD(char*, self, 0x10);
    if (m == nullptr) return;
    char* header = m + 0x48;
    GB_FIELD(std::uint8_t, m, 0x88) = 1;
    for (char* n = GB_FIELD(char*, m, 0x58); n != header; n = static_cast<char*>(sub_140aec260(n))) {
        const std::uint64_t handle = GB_FIELD(std::uint64_t, n, 0x130);
        if (handle == 0) continue;
        try {
            if (GB_FIELD(std::int32_t, n, 0x70) != 0)
                sub_1406474b0(GB_FIELD(void*, m, 0), n + 0x50, handle);
            else
                sub_140645fe0(GB_FIELD(void*, m, 0), n + 0x50);
            GB_FIELD(std::uint64_t, n, 0x130) = 0;
        } catch (...) {
        }
    }
    char* node = GB_FIELD(char*, m, 0x50);
    while (node != nullptr) {
        char* cur = node;
        sub_14065f5a0(GB_FIELD(void*, cur, 0x18));
        node = GB_FIELD(char*, cur, 0x10);
        static constexpr std::uint32_t kStrings[] = {0x1b8, 0x158, 0x138, 0x88, 0x50};
        for (std::uint32_t off : kStrings) {
            RawStr& s = GB_FIELD(RawStr, cur, off);
            if (s.p != cur + off + 0x10) sub_140af1ff0(s.p, s.cap + 1);
        }
        sub_140af1ff0(cur, 0x1f0);
    }
    StdFunction& fn = GB_FIELD(StdFunction, m, 0x10);
    if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);
    char* ctrl = GB_FIELD(char*, m, 0x8);
    if (ctrl != nullptr) SharedReleaseInline(ctrl);
    sub_140af1ff0(m, 0x90);
}

// 0x1404e2a10: destroy a {ClientLuaHUDNative*, shared_ptr control} holder:
// reset the HUD (exceptions swallowed) and release the reference.
void ClientLuaHUDNative_ResetAndRelease(SharedRef* self) noexcept {
    char* hud = static_cast<char*>(self->ptr);
    try {
        ResetBody(hud);
    } catch (...) {
    }
    char* ctrl = self->ctrl;
    if (ctrl != nullptr) SharedReleaseInline(ctrl);
}

namespace {

// weak_ptr<ClientLuaHUDNative>::lock() + clear of the item map and the
// "hud.actions" entries (exceptions swallowed); `clear_handles` also zeroes
// +0x20/+0x28.
inline void WeakClear(WeakRef* self, bool clear_handles) {
    char* ctrl = self->pn;
    if (ctrl == nullptr) return;
    std::int32_t* use = reinterpret_cast<std::int32_t*>(ctrl + 8);
    std::int32_t c = *use;
    for (;;) {
        if (c == 0) return;
        if (__atomic_compare_exchange_n(use, &c, c + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) break;
    }
    if (c == 0x7fffffff) __builtin_trap();
    if (__atomic_load_n(use, __ATOMIC_RELAXED) != 0) {
        char* hud = static_cast<char*>(self->px);
        if (hud != nullptr) {
            try {
                char* node = GB_FIELD(char*, hud, 0x68);
                GB_FIELD(void*, hud, 0x30) = nullptr;
                if (clear_handles) {
                    GB_FIELD(void*, hud, 0x20) = nullptr;
                    GB_FIELD(void*, hud, 0x28) = nullptr;
                }
                EraseItemNodes(node);
                GB_FIELD(char*, hud, 0x70) = hud + 0x60;
                GB_FIELD(char*, hud, 0x78) = hud + 0x60;
                GB_FIELD(void*, hud, 0x68) = nullptr;
                GB_FIELD(std::uint64_t, hud, 0x80) = 0;
                RemoveHudActions(hud);
            } catch (...) {
            }
        }
    }
    SharedReleaseInline(ctrl);
}

}  // namespace

// 0x1404e2c40: weak ClientLuaHUDNative callback - clear items and handles.
void ClientLuaHUDNative_WeakClearAll(WeakRef* self) noexcept {
    WeakClear(self, true);
}

// 0x1404e2e00: weak ClientLuaHUDNative callback - clear items.
void ClientLuaHUDNative_WeakClearItems(WeakRef* self) noexcept {
    WeakClear(self, false);
}

}  // namespace gt::ui

GB_HOOK(0x1404d8ec0, gt::ui::ClientLuaHUDNative_SetActionText)
GB_HOOK(0x1404d8f90, gt::ui::ItemMap_GetInsertUniquePos)
GB_HOOK(0x1404d9060, gt::ui::HudSortEntry_Less)
GB_HOOK(0x1404d91b0, gt::ui::HudSortEntry_UnguardedLinearInsert)
GB_HOOK(0x1404d9830, gt::ui::HudSortEntry_InsertionSort)
GB_HOOK(0x1404da0a0, gt::ui::HudSortEntry_AdjustHeap)
GB_HOOK(0x1404daec0, gt::ui::HudSortEntry_IntrosortLoop)
GB_HOOK(0x1404dbef0, gt::ui::SyncWeakLambda_c6c650_Manage)
GB_HOOK(0x1404dbfd0, gt::ui::SyncWeakLambda_c6c640_Manage)
GB_HOOK(0x1404dc0b0, gt::ui::Sync_VariantListLambda1_Manage)
GB_HOOK(0x1404dc1f0, gt::ui::Sync_VariantListLambda2_Manage)
GB_HOOK(0x1404dc330, gt::ui::Sync_VariantListLambda3_Manage)
GB_HOOK(0x1404dc470, gt::ui::Sync_VariantListLambda4_Manage)
GB_HOOK(0x1404dc5b0, gt::ui::HudElem64Vec_AssignRange)
GB_HOOK(0x1404dc7a0, gt::ui::HudPayload_MakeShared)
GB_HOOK(0x1404dc8d0, gt::ui::ClientLuaHUDNative_ResolveItem)
GB_HOOK(0x1404dd0c0, gt::ui::ItemMap_Erase)
GB_HOOK(0x1404dd3a0, gt::ui::ClientLuaHUDNative_ClearActions)
GB_HOOK(0x1404dd4c0, gt::ui::ClientLuaHUDNative_Reset)
GB_HOOK(0x1404dd670, gt::ui::HudPlacementQuery_Init)
GB_HOOK(0x1404dd790, gt::ui::ClientLuaHUDNative_ItemCenter)
GB_HOOK(0x1404ddb60, gt::ui::HudSortEntryVec_Destroy)
GB_HOOK(0x1404ddbf0, gt::ui::HudStrPair96Vec_Destroy)
GB_HOOK(0x1404ddc80, gt::ui::HudStrPair72Vec_Destroy)
GB_HOOK(0x1404ddd10, gt::ui::HudSortEntryVec_PushBack)
GB_HOOK(0x1404e2400, gt::ui::HudModelPtr_Dispose)
GB_HOOK(0x1404e2a10, gt::ui::ClientLuaHUDNative_ResetAndRelease)
GB_HOOK(0x1404e2c40, gt::ui::ClientLuaHUDNative_WeakClearAll)
GB_HOOK(0x1404e2e00, gt::ui::ClientLuaHUDNative_WeakClearItems)
