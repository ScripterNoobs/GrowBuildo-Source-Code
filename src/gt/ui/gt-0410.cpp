// Batch gt-0410 (work/batches.json index 409): client UI ("HUD model") data
// helpers - tagged JSON value accessors that throw on type mismatch, the
// deque<96-byte entry> move helpers (libstdc++ __copy_move[_backward]_a1 into
// a _Deque_iterator, 5 elements per 480-byte node), the HUD model "remove
// widgets by name" pass with its reentrancy guard, and the client UI scope
// check.  Translated from rebuild-asm/text/chunks/140672250.asm lines
// 9168-10620 (Hex-Rays used as a hint; landing pads taken from the LSDA at
// 0x140db1508).
//
//   0x14067c9e0  HudModel_RemoveByName(Model** pm, const StrRef* name)
//   0x14067d020  UiValue_ExpectObject
//   0x14067d080  UiValue_GetNonNegativeInt
//   0x14067d0f0  UiValue_GetColor (nonnegative, must fit uint32)
//   0x14067d180  UiValue_GetNumber (double; int64 converted)
//   0x14067d200  UiValue_GetBool
//   0x14067d260  UiValue_GetString (copy-constructs std::string)
//   0x14067d360  move_backward(Elem*, Elem*, deque iterator)
//   0x14067d6e0  move_backward(deque iterator, deque iterator, deque iterator)  (ISRA: 12 scalars)
//   0x14067d810  move(Elem*, Elem*, deque iterator)
//   0x14067db70  UiObject_CheckScope
//   0x14067dc40  lambda invoker -> 0x14067c9e0
//   0x14067dc50  lambda invoker -> 0x140677940
//   0x14067dc70  HudModel_GetFlags (32-byte result)
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_409_types.hpp"

using gt::ui::b409::RawStr;
using gt::ui::b409::RbNode;
using gt::ui::b409::StrRef;
using gt::ui::b409::UiDequeElem;
using gt::ui::b409::UiDequeIter;
using gt::ui::b409::UiFlagsResult;
using gt::ui::b409::UiValue;

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                             // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                     // __cxa_allocate_exception
void sub_140af2410(void* ex);                                                // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);             // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                             // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                              // ~logic_error
void sub_140ac2970(void* self, const char* msg);                             // exception ctor (typeinfo slot 0x140d06a90)
void sub_140ac2ad0(void* self);                                              // its dtor
void sub_140ac6080(void* self, const char* msg);                             // exception ctor (typeinfo slot 0x140d06aa0)
void sub_140ac61e0(void* self);                                              // its dtor
[[noreturn]] void sub_140b99a80(const char* what);                           // std::__throw_out_of_range
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);   // string::_M_create
void* sub_140aec260(void* node);                                             // _Rb_tree_increment
void* sub_140aec890(void* node, void* header);                               // _Rb_tree_rebalance_for_erase
// original code
void sub_14066df40(void* model, std::int32_t a2);
void sub_140645fe0(void* owner, void* entry, std::uint64_t handle);
void sub_1406474b0(void* owner, void* entry);
void sub_140077ce0(void* ctrl);                                              // shared_ptr _M_release_last_use (cold)
void sub_1406707a0(void* model);
std::uint8_t sub_140675a20(void* pm);
void* sub_140666100(void* obj, const char* key, std::uint64_t len);         // object find(key) -> node
void* sub_14067c9e0(void* pm, void* name);
std::int64_t sub_140677940(void* pm, void* a2, std::uint64_t a3);
UiDequeIter* sub_14067d360(UiDequeIter* out, UiDequeElem* first, UiDequeElem* last, UiDequeIter* res);
}

namespace gt::ui {
namespace {

inline char* ldp(const void* p, std::uintptr_t off) { return GB_FIELD(char*, p, off); }
inline std::uint64_t ld64(const void* p, std::uintptr_t off) { return GB_FIELD(std::uint64_t, p, off); }

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// throw <exception type at 0x140d06aa0>(msg)   (std::invalid_argument-like, 16 bytes)
[[noreturn]] void ThrowUiError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// throw std::logic_error("HUD model is not reentrant")
[[noreturn]] void ThrowNotReentrant() {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, GB_GP(const char, 0x140c96a00));
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// throw <exception type at 0x140d06a90>("UI revision exhausted")
[[noreturn]] void ThrowRevisionExhausted() {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac2970(ex, GB_GP(const char, 0x140c96a42));
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a90), reinterpret_cast<void*>(&sub_140ac2ad0));
}

// Clears the model's busy byte (+0x58) on scope exit (landing pad 0x14067d00f
// and the normal return path).
struct BusyGuard {
    char* model;
    ~BusyGuard() { GB_FIELD(std::uint8_t, model, 0x58) = 0; }
};

// std::string::_M_dispose with sized delete.
inline void DisposeStr(char* node, std::uintptr_t off) {
    char* p = ldp(node, off);
    if (p != node + off + 0x10) sub_140af1ff0(p, ld64(node, off + 0x10) + 1);
}

// _Rb_tree::lower_bound on the 64-bit key at node +0x20.
inline RbNode* LowerBound(RbNode* x, RbNode* header, std::uint64_t k) {
    RbNode* y = header;
    while (x != nullptr) {
        if (x->key >= k) {
            y = x;
            x = x->left;
        } else {
            x = x->right;
        }
    }
    return y;
}

// Inline __cxx11::basic_string move assignment (dst = std::move(src)).
inline void MoveStr(RawStr* dst, RawStr* src) {
    char* d = dst->ptr;
    std::uint64_t slen = src->len;
    char* sbuf = src->buf;
    char* sp = src->ptr;
    if (d == dst->buf) {
        if (sbuf != sp) {
            dst->ptr = sp;
            dst->len = slen;
            dst->cap = src->cap;
            src->ptr = sbuf;
            d = sbuf;
            goto done;
        }
    } else if (sbuf != sp) {
        dst->ptr = sp;
        std::uint64_t old_cap = dst->cap;
        dst->len = slen;
        dst->cap = src->cap;
        if (d != nullptr) {
            src->ptr = d;
            src->cap = old_cap;
        } else {
            src->ptr = sbuf;
            d = sbuf;
        }
        goto done;
    }
    if (src == dst) {
        d = src->ptr;
    } else {
        if (slen != 0) {
            if (slen == 1)
                *d = *sp;
            else
                std::memcpy(d, sp, slen);
            slen = src->len;
            d = dst->ptr;
        }
        d[slen] = 0;
        d = src->ptr;
        dst->len = slen;
    }
done:
    *d = 0;
    src->len = 0;
}

inline void MoveElem(UiDequeElem* dst, UiDequeElem* src) {
    MoveStr(&dst->s0, &src->s0);
    MoveStr(&dst->s1, &src->s1);
    dst->w40 = src->w40;
    dst->w48 = src->w48;
    dst->w50 = src->w50;
    dst->w58 = src->w58;
}

// _Deque_iterator::operator+=(n) for 5 elements per node, after the move.
inline void DequeAdvance(UiDequeIter* it, std::int64_t n) {
    std::int64_t off = (it->cur - it->first) + n;
    if (off >= 0 && off <= 4) {
        it->cur += n;
        return;
    }
    std::int64_t node_off = off > 0 ? off / 5 : -static_cast<std::int64_t>(
                                                     static_cast<std::uint64_t>(-off - 1) / 5u) - 1;
    UiDequeElem** node = it->node + node_off;
    UiDequeElem* f = *node;
    it->node = node;
    it->first = f;
    it->last = f + 5;
    it->cur = f + (off - node_off * 5);
}

}  // namespace

// 0x14067c9e0: erase every entry of the model's id map (+0x80) whose name
// (node +0x40) equals `name`, together with its id in the set at +0x130 and
// its record in the map at +0x28; bumps the UI revision (+0x2c0) once.
void* HudModel_RemoveByName(char** pm, const StrRef* name) {
    char* m = *pm;
    std::uint8_t erased = GB_FIELD(std::uint8_t, m, 0x58);
    char* saved = m;
    if (erased != 0) ThrowNotReentrant();
    std::uint64_t plen = ld64(m, 0x280);  // layout: model +0x278 std::string (pending name)
    if (plen != 0 && plen == name->len && std::memcmp(ldp(m, 0x278), name->ptr, plen) == 0) {
        sub_14066df40(m, 1);
        char* a = *pm;
        *ldp(a, 0x278) = 0;
        m = *pm;
        GB_FIELD(std::uint64_t, a, 0x280) = 0;
        saved = m;
        GB_FIELD(std::uint8_t, m, 0x2b1) = 0;
        if (GB_FIELD(std::uint8_t, m, 0x58) != 0) ThrowNotReentrant();
    }
    RbNode* x = GB_FIELD(RbNode*, m, 0x90);  // leftmost of the map at +0x80
    GB_FIELD(std::uint8_t, m, 0x58) = 1;
    BusyGuard guard{saved};
    if (x != reinterpret_cast<RbNode*>(m + 0x80)) {
        for (;;) {
            // find the next node whose name matches
            for (;;) {
                std::uint64_t n = ld64(x, 0x48);
                if (n == name->len && (n == 0 || std::memcmp(ldp(x, 0x40), name->ptr, n) == 0)) break;
                x = static_cast<RbNode*>(sub_140aec260(x));
                if (x == reinterpret_cast<RbNode*>(m + 0x80)) goto finish;
            }
            if (erased == 0) {
                std::int64_t rev = GB_FIELD(std::int64_t, m, 0x2c0);
                if (rev == 0x7fffffffffffffffLL) ThrowRevisionExhausted();
                GB_FIELD(std::int64_t, m, 0x2c0) = rev + 1;
            }
            // erase id from the set at +0x130 (node size 0x28)
            {
                RbNode* hdr = reinterpret_cast<RbNode*>(m + 0x130);
                RbNode* root = GB_FIELD(RbNode*, m, 0x138);
                if (root != nullptr) {
                    std::uint64_t k = x->key;
                    RbNode* y = LowerBound(root, hdr, k);
                    if (hdr != y && k >= y->key) {
                        void* n = sub_140aec890(y, hdr);
                        sub_140af1ff0(n, 0x28);
                        GB_FIELD(std::uint64_t, m, 0x150) -= 1;
                        m = *pm;
                    }
                }
            }
            char* mm = m;
            if (ld64(m, 0x2c8) == x->key) {
                GB_FIELD(std::uint64_t, m, 0x2c8) = 0;
                GB_FIELD(std::uint64_t, m, 0x2d8) = 0;
            }
            if (ld64(m, 0x2d0) == x->key) GB_FIELD(std::uint64_t, m, 0x2d0) = 0;
            // erase the record from the map at +0x28 (node size 0x1a8)
            {
                RbNode* root = GB_FIELD(RbNode*, m, 0x30);
                if (root != nullptr) {
                    RbNode* hdr = reinterpret_cast<RbNode*>(m + 0x28);
                    std::uint64_t k = x->key;
                    RbNode* y = LowerBound(root, hdr, k);
                    if (hdr != y && k >= y->key) {
                        char* yc = reinterpret_cast<char*>(y);
                        std::uint64_t handle = ld64(yc, 0x130);
                        if (handle != 0) {
                            char* owner = ldp(m, 0x10);
                            if (owner != nullptr) {
                                if (GB_FIELD(std::int32_t, yc, 0x70) != 0)
                                    sub_1406474b0(owner, yc + 0x50);
                                else
                                    sub_140645fe0(owner, yc + 0x50, handle);
                                GB_FIELD(std::uint64_t, yc, 0x130) = 0;
                                mm = *pm;
                                hdr = reinterpret_cast<RbNode*>(mm + 0x28);
                            }
                        }
                        char* n = static_cast<char*>(sub_140aec890(y, hdr));
                        DisposeStr(n, 0x160);
                        DisposeStr(n, 0x140);
                        DisposeStr(n, 0xf0);
                        DisposeStr(n, 0xd0);
                        DisposeStr(n, 0xb0);
                        DisposeStr(n, 0x88);
                        DisposeStr(n, 0x50);
                        sub_140af1ff0(n, 0x1a8);
                        GB_FIELD(std::uint64_t, mm, 0x48) -= 1;
                        mm = *pm;
                    }
                }
            }
            // erase the node itself from the map at +0x80 (node size 0x1c0)
            RbNode* next = static_cast<RbNode*>(sub_140aec260(x));
            char* n = static_cast<char*>(sub_140aec890(x, mm + 0x80));
            char* ctrl = ldp(n, 0x1b8);  // shared_ptr control block
            if (ctrl != nullptr) {
                if (ld64(ctrl, 8) == 0x100000001ULL) {
                    GB_FIELD(std::uint64_t, ctrl, 8) = 0;
                    GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
                    GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
                } else if (__atomic_sub_fetch(&GB_FIELD(std::int32_t, ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0) {
                    sub_140077ce0(ctrl);
                }
            }
            DisposeStr(n, 0x188);
            DisposeStr(n, 0x100);
            DisposeStr(n, 0xe0);
            DisposeStr(n, 0xc0);
            DisposeStr(n, 0xa0);
            DisposeStr(n, 0x80);
            DisposeStr(n, 0x60);
            DisposeStr(n, 0x40);
            x = next;
            sub_140af1ff0(n, 0x1c0);
            m = *pm;
            GB_FIELD(std::uint64_t, mm, 0xa0) -= 1;
            erased = 1;
            if (x == reinterpret_cast<RbNode*>(m + 0x80)) break;
        }
    }
finish:
    sub_1406707a0(m);
    return saved;  // guard clears saved->busy
}

UiValue* UiValue_ExpectObject(UiValue* v) {
    if (v->tag != 6) ThrowUiError(GB_GP(const char, 0x140c97060));  // "client UI request must be an object"
    return v;
}

std::int64_t UiValue_GetNonNegativeInt(const UiValue* v) {
    if (v->tag != 2 || v->i < 0)
        ThrowUiError(GB_GP(const char, 0x140c97088));  // "client UI integer must be nonnegative"
    return v->i;
}

std::uint64_t UiValue_GetColor(const UiValue* v) {
    if (v->tag != 2 || v->i < 0)
        ThrowUiError(GB_GP(const char, 0x140c97088));  // "client UI integer must be nonnegative"
    std::uint64_t r = static_cast<std::uint64_t>(v->i);
    if ((r >> 32) != 0)
        ThrowUiError(GB_GP(const char, 0x140c970b0));  // "client UI color must fit uint32 RGBA"
    return r;
}

double UiValue_GetNumber(const UiValue* v) {
    std::uint8_t t = v->tag;
    if (t == 3) return v->d;
    if (t != 2)
        ThrowUiError(GB_GP(const char, 0x140c970d8));  // "client UI numeric field has the wrong type"
    return static_cast<double>(v->i);
}

std::uint32_t UiValue_GetBool(const UiValue* v) {
    if (v->tag != 1)
        ThrowUiError(GB_GP(const char, 0x140c97108));  // "client UI boolean field has the wrong type"
    return v->b;
}

RawStr* UiValue_GetString(RawStr* out, const UiValue* v) {
    if (v->tag != 4)
        ThrowUiError(GB_GP(const char, 0x140c97138));  // "client UI string field has the wrong type"
    std::uint64_t len = v->s.len;
    char* d = out->buf;
    out->ptr = d;
    const char* src = v->s.ptr;
    std::uint64_t cap = len;
    std::uint64_t n;
    if (len <= 0xf) {
        n = len + 1;
        if (len == 0) goto one;
    } else {
        d = sub_140ad2550(out, &cap, 0);
        out->ptr = d;
        out->cap = cap;
        if (cap == 0) goto one;
        n = cap + 1;
        if (n == 0) {
            out->len = static_cast<std::uint64_t>(-1);
            return out;
        }
    }
    std::memcpy(d, src, n);
    out->len = cap;
    return out;
one:
    *d = *src;
    out->len = cap;
    return out;
}

UiDequeIter* UiDeque_MoveBackwardFromArray(UiDequeIter* out, UiDequeElem* first, UiDequeElem* last,
                                           UiDequeIter* res) {
    std::int64_t len = last - first;
    while (len > 0) {
        UiDequeElem* rend = res->cur;
        std::int64_t rlen = res->cur - res->first;
        if (res->cur == res->first) {
            rlen = 5;
            rend = *(res->node - 1) + 5;
        }
        std::int64_t clen = len <= rlen ? len : rlen;
        UiDequeElem* stop = last - clen;
        while (last != stop) {
            --rend;
            --last;
            MoveElem(rend, last);
        }
        DequeAdvance(res, -clen);
        len -= clen;
    }
    *out = *res;
    return out;
}

UiDequeIter* UiDeque_MoveBackward(UiDequeIter* out, UiDequeElem* f_cur, UiDequeElem* /*f_first*/,
                                  UiDequeElem* f_last, UiDequeElem** f_node, UiDequeElem* l_cur,
                                  UiDequeElem* l_first, UiDequeElem* /*l_last*/, UiDequeElem** l_node,
                                  UiDequeElem* r_cur, UiDequeElem* r_first, UiDequeElem* r_last,
                                  UiDequeElem** r_node) {
    if (l_node == f_node) {
        UiDequeIter r{r_cur, r_first, r_last, r_node};
        sub_14067d360(out, f_cur, l_cur, &r);
        return out;
    }
    UiDequeIter r{r_cur, r_first, r_last, r_node};
    UiDequeIter tmp;
    UiDequeElem* s_first = l_first;
    UiDequeElem* s_last = l_cur;
    UiDequeElem** n = l_node;
    for (;;) {
        --n;
        sub_14067d360(&tmp, s_first, s_last, &r);
        if (f_node == n) break;
        s_first = *n;
        r = tmp;
        s_last = s_first + 5;
    }
    sub_14067d360(out, f_cur, f_last, &tmp);
    return out;
}

UiDequeIter* UiDeque_MoveFromArray(UiDequeIter* out, UiDequeElem* first, UiDequeElem* last, UiDequeIter* res) {
    std::int64_t len = last - first;
    while (len > 0) {
        std::int64_t rlen = res->last - res->cur;
        std::int64_t clen = rlen > len ? len : rlen;
        UiDequeElem* src = first;
        UiDequeElem* dst = res->cur;
        first += clen;
        while (src != first) {
            MoveElem(dst, src);
            ++src;
            ++dst;
        }
        DequeAdvance(res, clen);
        len -= clen;
    }
    *out = *res;
    return out;
}

void* UiObject_CheckScope(void* obj, std::int64_t scope) {
    char key[16];
    std::memcpy(key, "scope", 6);
    char* node = static_cast<char*>(sub_140666100(obj, key, 5));
    if (node == static_cast<char*>(obj) + 8) return node;
    const UiValue* v = reinterpret_cast<const UiValue*>(node + 0x40);
    if (v->tag != 2 || v->i < 0)
        ThrowUiError(GB_GP(const char, 0x140c97088));  // "client UI integer must be nonnegative"
    if (scope != v->i)
        ThrowUiError(GB_GP(const char, 0x140c97168));  // "client UI scope differs from the validated runtime scope"
    return reinterpret_cast<void*>(v->i);
}

void* UiLambda_RemoveByName(char** closure) {
    char* p = *closure;
    return sub_14067c9e0(*reinterpret_cast<void**>(p), p + 0x10);
}

std::int64_t UiLambda_Invoke677940(char** closure, std::uint64_t* arg) {
    char* p = *closure;
    return sub_140677940(*reinterpret_cast<void**>(p), p + 0x10, *arg);
}

UiFlagsResult* HudModel_GetFlags(UiFlagsResult* out, char** pm, const StrRef* name) {
    char* m = *pm;
    std::uint64_t len = name->len;
    std::uint64_t id = ld64(m, 0x2c8);
    if (len != 0) {
        RbNode* hdr = reinterpret_cast<RbNode*>(m + 0x80);
        RbNode* root;
        if (id == 0) {
            if (sub_140675a20(pm) == 0) goto fill;
            root = GB_FIELD(RbNode*, m, 0x88);
            if (root == nullptr) sub_140b99a80(GB_GP(const char, 0x140c971a1));  // "map::at"
        } else {
            root = GB_FIELD(RbNode*, m, 0x88);
            if (root == nullptr) sub_140b99a80(GB_GP(const char, 0x140c971a1));
            RbNode* y = LowerBound(root, hdr, id);
            if (y == hdr || id < y->key) sub_140b99a80(GB_GP(const char, 0x140c971a1));
            if (len != ld64(y, 0x48)) goto zero;
            if (std::memcmp(ldp(y, 0x40), name->ptr, len) != 0) goto zero;
            if (sub_140675a20(pm) == 0) goto fill;
        }
        {
            std::uint64_t k = ld64(m, 0x2d0);
            RbNode* y = LowerBound(root, hdr, k);
            if (hdr == y || k < y->key) sub_140b99a80(GB_GP(const char, 0x140c971a1));
            if (len == ld64(y, 0x48) && std::memcmp(ldp(y, 0x40), name->ptr, len) == 0) goto fill;
        }
    zero:
        std::memset(out, 0, sizeof(UiFlagsResult));
        return out;
    }
fill: {
    std::uint8_t b0 = GB_FIELD(std::uint8_t, m, 0x158);
    std::uint8_t b1 = GB_FIELD(std::uint8_t, m, 0x159);
    std::uint8_t b2 = GB_FIELD(std::uint8_t, m, 0x15a);
    std::uint8_t b3 = GB_FIELD(std::uint8_t, m, 0x15b);
    std::uint8_t b4 = GB_FIELD(std::uint8_t, m, 0x15c);
    std::uint8_t b5 = GB_FIELD(std::uint8_t, m, 0x15d);
    std::uint8_t b6 = GB_FIELD(std::uint8_t, m, 0x15e);
    std::uint8_t b7 = GB_FIELD(std::uint8_t, m, 0x15f);
    std::uint8_t blob[16];
    std::memcpy(blob, m + 0x160, 16);
    if (id != 0) id = ld64(m, 0x2d8);
    if (b0 != 0) {
        b1 = b1 != 0 ? 1 : GB_FIELD(std::uint8_t, m, 0x179);
        b2 = b2 != 0 ? 1 : GB_FIELD(std::uint8_t, m, 0x17a);
        b3 = b3 != 0 ? 1 : GB_FIELD(std::uint8_t, m, 0x17b);
        b4 = b4 != 0 ? 1 : GB_FIELD(std::uint8_t, m, 0x17c);
        b5 = b5 != 0 ? 1 : GB_FIELD(std::uint8_t, m, 0x17d);
        b6 = b6 != 0 ? 1 : GB_FIELD(std::uint8_t, m, 0x17e);
        b7 = b7 != 0 ? 1 : GB_FIELD(std::uint8_t, m, 0x17f);
    }
    out->flags[0] = b0;
    out->flags[1] = b1;
    out->flags[2] = b2;
    out->flags[3] = b3;
    out->flags[4] = b4;
    out->flags[5] = b5;
    out->flags[6] = b6;
    out->flags[7] = b7;
    out->id = id;
    std::memcpy(out->blob, blob, 16);
    return out;
}
}

}  // namespace gt::ui

GB_HOOK(0x14067c9e0, gt::ui::HudModel_RemoveByName)
GB_HOOK(0x14067d020, gt::ui::UiValue_ExpectObject)
GB_HOOK(0x14067d080, gt::ui::UiValue_GetNonNegativeInt)
GB_HOOK(0x14067d0f0, gt::ui::UiValue_GetColor)
GB_HOOK(0x14067d180, gt::ui::UiValue_GetNumber)
GB_HOOK(0x14067d200, gt::ui::UiValue_GetBool)
GB_HOOK(0x14067d260, gt::ui::UiValue_GetString)
GB_HOOK(0x14067d360, gt::ui::UiDeque_MoveBackwardFromArray)
GB_HOOK(0x14067d6e0, gt::ui::UiDeque_MoveBackward)
GB_HOOK(0x14067d810, gt::ui::UiDeque_MoveFromArray)
GB_HOOK(0x14067db70, gt::ui::UiObject_CheckScope)
GB_HOOK(0x14067dc40, gt::ui::UiLambda_RemoveByName)
GB_HOOK(0x14067dc50, gt::ui::UiLambda_Invoke677940)
GB_HOOK(0x14067dc70, gt::ui::HudModel_GetFlags)
