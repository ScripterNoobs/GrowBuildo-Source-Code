// Batch gt-0412 (index 411): 0x140688480 .. 0x14068903d.
//
// Three libstdc++ instantiations used by the store/inventory code:
//   0x140688480  _Rb_tree<std::string, ...>::_M_get_insert_unique_pos
//                (.isra clone: the key is passed as data pointer + length)
//   0x1406885d0  std::vector<Rec70>::vector(std::initializer_list<Rec70>)
//                (Rec70 = int + three std::string + int, dtor 0x1400ab650)
//   0x1406888a0  builds a vector<Rec70> of two records {2, name} and {4, ""}
//                when the flag is set (called by the lambda invoker 0x1403bad10)
//
// Translated from Hex-Rays and cross-checked with the assembly
// (rebuild-asm/text/chunks/14067dfe0.asm, lines 8815..9560), including the
// landing pads (cleanup order of partially built strings/records/storage).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_411_types.hpp"

using gt::b411::RawString;
using gt::b411::RbStrNode;
using gt::b411::RbStrTree;
using gt::b411::RbPosPair;
using gt::b411::Rec70;
using gt::b411::Rec70Vec;
using gt::b411::Rec70InitList;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void sub_140acf650(void* str);                                          // string::_M_dispose
void* sub_140ad2440(void* dst, const void* src);                        // string::_M_assign / operator=
[[noreturn]] void sub_140b99a30(const char* what);                      // std::__throw_length_error
RbStrNode* sub_140aec1b0(RbStrNode* node);                              // _Rb_tree_decrement

// game code
void sub_1400ab650(Rec70* rec);                                         // Rec70 destructor
}

namespace gt::inventory {

namespace {

// std::string::compare result (memcmp of the common prefix, then the clamped
// length difference, like std::string::_S_compare).
inline std::int32_t CompareStr(const char* a, std::uint64_t alen, const char* b, std::uint64_t blen) {
    std::uint64_t n = alen;
    if (blen <= alen) n = blen;
    if (n != 0) {
        std::int32_t r = std::memcmp(a, b, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(alen - blen);
    if (d > 0x7fffffffLL) return 0x7fffffff;
    if (d < -0x80000000LL) return static_cast<std::int32_t>(0x80000000u);
    return static_cast<std::int32_t>(d);
}

// Inlined std::string copy constructor as emitted in this batch:
// SSO pointer, _M_create for > 15 chars, then memcpy of len + 1 bytes
// (terminator included) or a single byte copy for an empty source.
inline void CopyStr(RawString* dst, const char* src, std::uint64_t n) {
    char* p = dst->buf;
    dst->p = p;
    std::uint64_t len = n;
    if (len > 0xf) {
        p = sub_140ad2550(dst, &len, 0);
        dst->p = p;
        dst->cap = len;
        if (len == 0) {
            *p = *src;
        } else if (len + 1 != 0) {
            std::memcpy(p, src, len + 1);
        }
    } else if (len == 0) {
        *p = *src;
    } else {
        std::memcpy(p, src, len + 1);
    }
    dst->n = len;
}

inline void InitEmptyStr(RawString* s) {
    s->p = s->buf;
    s->n = 0;
    s->buf[0] = 0;
}

// Inlined _M_dispose of the normal path (operator delete with capacity + 1).
inline void DisposeInline(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Landing-pad state of the inlined __uninitialized_copy_a + vector storage:
// dispose the strings of the record under construction (latest first),
// destroy the finished records, free the storage, then resume unwinding.
struct VecBuildGuard {
    Rec70Vec* vec;
    Rec70* first;
    Rec70* cur;
    int strings;   // number of fully constructed strings in *cur
    bool active;
    ~VecBuildGuard() {
        if (!active) return;
        if (strings >= 2) sub_140acf650(&cur->s_28);
        if (strings >= 1) sub_140acf650(&cur->s_08);
        for (Rec70* p = first; p != cur;) {
            Rec70* q = p;
            ++p;
            sub_1400ab650(q);
        }
        if (vec->begin != nullptr)
            sub_140af1ff0(vec->begin, reinterpret_cast<char*>(vec->cap) - reinterpret_cast<char*>(vec->begin));
    }
};

// Copy-constructs one record at dst; the guard tracks partial strings.
inline void CopyRec(Rec70* dst, const Rec70* src, VecBuildGuard* g) {
    g->cur = dst;
    g->strings = 0;
    dst->kind_00 = src->kind_00;
    CopyStr(&dst->s_08, src->s_08.p, src->s_08.n);
    g->strings = 1;
    CopyStr(&dst->s_28, src->s_28.p, src->s_28.n);
    g->strings = 2;
    CopyStr(&dst->s_48, src->s_48.p, src->s_48.n);
    g->strings = 0;
    dst->value_68 = src->value_68;
}

}  // namespace

// 0x140688480: _Rb_tree<std::string, ...>::_M_get_insert_unique_pos(key)
RbPosPair* RbStr_GetInsertUniquePos(RbPosPair* result, RbStrTree* tree, const char* kdata,
                                    std::uint64_t klen) {
    RbStrNode* header = reinterpret_cast<RbStrNode*>(reinterpret_cast<char*>(tree) + 8);
    RbStrNode* x = tree->root;
    RbStrNode* y;
    RbStrNode* j;
    if (x == nullptr) {
        y = header;
    } else {
        bool comp;
        for (;;) {
            y = x;
            comp = CompareStr(kdata, klen, x->key.p, x->key.n) < 0;
            x = comp ? x->left : x->right;
            if (x == nullptr) break;
        }
        if (!comp) {
            j = y;
            goto check;
        }
    }
    if (tree->leftmost == y) {
        result->first = nullptr;
        result->second = y;
        return result;
    }
    j = sub_140aec1b0(y);
check:
    if (CompareStr(j->key.p, j->key.n, kdata, klen) < 0) {
        result->first = nullptr;
        result->second = y;
    } else {
        result->first = j;
        result->second = nullptr;
    }
    return result;
}

// 0x1406885d0: std::vector<Rec70>::vector(std::initializer_list<Rec70>)
void Rec70Vec_InitList(Rec70Vec* self, const Rec70InitList* il) {
    const Rec70* src = il->data;
    std::uint64_t count = il->count;
    self->cap = nullptr;
    self->begin = nullptr;
    self->end = nullptr;
    if (count > 0x124924924924924ULL)
        sub_140b99a30(GB_GP(const char, 0x140c97aa0));  // "cannot create std::vector larger than max_size()"
    Rec70* cur;
    if (count != 0) {
        std::uint64_t bytes = count * 0x70;
        Rec70* mem = static_cast<Rec70*>(sub_140af2030(bytes));
        self->end = mem;
        self->begin = mem;
        self->cap = reinterpret_cast<Rec70*>(reinterpret_cast<char*>(mem) + bytes);
        const Rec70* last = reinterpret_cast<const Rec70*>(reinterpret_cast<const char*>(src) + bytes);
        cur = mem;
        VecBuildGuard g{self, mem, mem, 0, true};
        do {
            CopyRec(cur, src, &g);
            ++src;
            ++cur;
        } while (last != src);
        g.active = false;
    } else {
        self->begin = nullptr;
        cur = nullptr;
        self->cap = nullptr;
    }
    self->end = cur;
}

namespace {

// Landing-pad state of 0x1406888a0's local initializer array and the
// temporary empty string used for the second record.
struct ArrGuard {
    Rec70* arr;
    RawString* tmp;
    int stage;
    ~ArrGuard() {
        switch (stage) {
        case 1:  // assigning the name to arr[0]
            sub_1400ab650(&arr[0]);
            break;
        case 2:  // assigning the temporary to arr[1]
            sub_1400ab650(&arr[1]);
            sub_140acf650(tmp);
            sub_1400ab650(&arr[0]);
            break;
        case 3:  // building the vector
            sub_1400ab650(&arr[1]);
            sub_1400ab650(&arr[0]);
            sub_140acf650(tmp);
            break;
        default:
            break;
        }
    }
};

}  // namespace

// 0x1406888a0: returns {Rec70{2, name}, Rec70{4, ""}} when flag is set,
// an empty vector otherwise.
Rec70Vec* BuildRec70Pair(Rec70Vec* out, const RawString* name, bool flag) {
    if (!flag) {
        out->cap = nullptr;
        out->begin = nullptr;
        out->end = nullptr;
        return out;
    }
    Rec70 arr[2];
    RawString tmp;
    InitEmptyStr(&arr[0].s_08);
    InitEmptyStr(&arr[0].s_28);
    InitEmptyStr(&arr[0].s_48);
    arr[0].value_68 = 0;
    arr[0].kind_00 = 2;
    {
        ArrGuard ag{arr, &tmp, 1};
        sub_140ad2440(&arr[0].s_08, name);
        arr[0].value_68 = 0;
        InitEmptyStr(&tmp);
        InitEmptyStr(&arr[1].s_08);
        InitEmptyStr(&arr[1].s_28);
        InitEmptyStr(&arr[1].s_48);
        arr[1].value_68 = 0;
        arr[1].kind_00 = 4;
        ag.stage = 2;
        sub_140ad2440(&arr[1].s_08, &tmp);
        ag.stage = 3;
        out->cap = nullptr;
        out->begin = nullptr;
        out->end = nullptr;
        arr[1].value_68 = 0;
        Rec70* mem = static_cast<Rec70*>(sub_140af2030(0xe0));
        out->begin = mem;
        out->end = mem;
        out->cap = mem + 2;
        {
            VecBuildGuard g{out, mem, mem, 0, true};
            CopyRec(&mem[0], &arr[0], &g);
            CopyRec(&mem[1], &arr[1], &g);
            g.active = false;
        }
        out->end = mem + 2;
        ag.stage = 0;
    }
    for (Rec70* p = &arr[2]; p != &arr[0];) {
        --p;
        DisposeInline(&p->s_48);
        DisposeInline(&p->s_28);
        DisposeInline(&p->s_08);
    }
    DisposeInline(&tmp);
    return out;
}

}  // namespace gt::inventory

GB_HOOK(0x140688480, gt::inventory::RbStr_GetInsertUniquePos)
GB_HOOK(0x1406885d0, gt::inventory::Rec70Vec_InitList)
GB_HOOK(0x1406888a0, gt::inventory::BuildRec70Pair)
