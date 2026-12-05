// gt-0420 (batch index 419): 0x1406b5cb0 .. 0x1406b7389.
//
// Dialog model (test/verification harness):
//   0x1406b5cb0  close one dialog by handle when its name matches
//   0x1406b5de0  destructor of {.., string +0x10, string +0x30, std::function +0x50}
//   0x1406b5e50  format the text of a "countdown" primitive
//   0x1406b6250  register a dialog-defaults record for a scope (map emplace)
//   0x1406b71b0  current dialog defaults (last record, or built-in defaults)
//
// Translated from the disassembly (rebuild-asm/text/chunks/1406ab6d0.asm)
// with the ida-full Hex-Rays output as a guide.  The busy byte at
// model+0x140 is a guard: on reentry std::logic_error is thrown without
// touching it.  In 0x1406b6250 / 0x1406b71b0 every cleanup pad resets it; in
// 0x1406b5cb0 the original has no cleanup pad (an exception from the erase
// call leaves it set), so no RAII guard is used there.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_419_types.hpp"

using namespace gt::testharness::b419;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140aec260(void* node);                                      // _Rb_tree_increment
void* sub_140aec1b0(void* node);                                      // _Rb_tree_decrement
void sub_140aecde0(bool insert_left, void* z, void* p, void* header); // _Rb_tree_insert_and_rebalance
void sub_140aa5ba0(void* self, const char* msg);                      // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                       // ~logic_error
void sub_140ac6080(void* self, const char* msg);                      // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                       // ~invalid_argument
void sub_140aa9170(void* self, const char* msg);                      // exception ctor, typeinfo *0x140d06a50
void sub_140aa92d0(void* self);                                       // its dtor
void sub_140ac2970(void* self, const char* msg);                      // exception ctor, typeinfo *0x140d06a90
void sub_140ac2ad0(void* self);                                       // its dtor
void sub_1400883a0(void* str, const char* p, std::uint64_t n);        // string::_M_construct(p, p + n)
void sub_140075c40(void* str, const char* s, void* alloc);            // string(const char*, const allocator&)
void sub_140acf650(void* str);                                        // string::_M_dispose
void sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s, std::uint64_t n2);  // _M_replace
std::uint64_t sub_140a3ac60(const void* str, const char* s, std::uint64_t pos, std::uint64_t n);     // string::find
void sub_140001770(void* out, std::uint32_t v);                       // std::to_string(unsigned)
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                // std::__throw_out_of_range_fmt

// original code
void sub_1406ab9f0(const RawStr* scope);                              // validate scope name
void sub_1406abce0(const DialogDefaults* d);                          // validate defaults record
void sub_1406b3b70(u8* model, void* node);                            // erase dialog node
}

namespace {

template <class T>
inline T& F(const void* p, std::uintptr_t off) {
    return GB_FIELD(T, p, off);
}

// CRT imports called through their original thunks.
inline int Memcmp(const void* a, const void* b, std::size_t n) {
    return GB_FNP(int(const void*, const void*, std::size_t), 0x1409e1468)(a, b, n);
}
inline void* Memcpy(void* d, const void* s, std::size_t n) {
    return GB_FNP(void*(void*, const void*, std::size_t), 0x1409e1470)(d, s, n);
}

constexpr double kDblMax = 1.7976931348623157e308;  // 0x140c9ac90

// Frees an allocated exception if its constructor throws (cleanup pad).
struct ExcFreeGuard {
    void* e;
    ~ExcFreeGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// Resets the model busy byte on unwind (and on normal exit unless released).
struct BusyReset {
    u8* m;
    ~BusyReset() {
        if (m != nullptr) F<u8>(m, 0x140) = 0;
    }
};

// Disposes a constructed std::string on unwind.
struct StrGuard {
    RawStr* s;
    ~StrGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

[[noreturn]] void ThrowWith(void (*ctor)(void*, const char*), const char* msg, void* tinfo, void (*dtor)(void*)) {
    void* ex = sub_140af2120(0x10);
    ExcFreeGuard g{ex};
    ctor(ex, msg);
    g.e = nullptr;
    sub_140af2760(ex, tinfo, reinterpret_cast<void*>(dtor));
}

[[noreturn]] void ThrowNotReentrant() {
    ThrowWith(&sub_140aa5ba0, GB_GP(const char, 0x140c9a1fb),  // "dialog model is not reentrant"
              GB_G(void*, 0x140d06a10), &sub_140aa5e20);
}

[[noreturn]] void ThrowInvalidArg(const char* msg) {
    ThrowWith(&sub_140ac6080, msg, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

// Inline std::string destructor of the normal path.
inline void Dispose(RawStr* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// Inline std::string move construction (dst not yet constructed).
inline void MoveStr(RawStr* dst, RawStr* src, bool clear_src_len) {
    dst->ptr = dst->buf;
    u64 len = src->len;
    if (src->ptr == src->buf) {
        Memcpy(dst->buf, src->buf, len + 1);
    } else {
        dst->ptr = src->ptr;
        dst->cap = src->cap;
    }
    src->ptr = src->buf;
    src->buf[0] = 0;
    dst->len = len;
    if (clear_src_len) src->len = 0;
}

// Inline std::string copy construction.
inline void CopyStr(RawStr* dst, const RawStr* src) {
    dst->ptr = dst->buf;
    sub_1400883a0(dst, src->ptr, src->len);
}

using Node = DialogDefaultsNode;

// std::_Rb_tree::_M_get_insert_unique_pos for the u64-keyed defaults map.
// Returns the parent; *exists = true when the key is already present.
Node* GetInsertUniquePos(u8* m, u64 k, bool* insert_left, bool* exists) {
    Node* hdr = reinterpret_cast<Node*>(m + 0x68);
    Node* x = F<Node*>(m, 0x70);
    Node* y = hdr;
    bool comp = true;
    u64 jk = 0;
    while (x != nullptr) {
        y = x;
        jk = x->key;
        comp = k < jk;
        x = comp ? x->left : x->right;
    }
    if (comp) {
        if (y == F<Node*>(m, 0x78)) {
            *exists = false;
            *insert_left = true;
            return y;
        }
        jk = static_cast<Node*>(sub_140aec1b0(y))->key;
    }
    if (jk < k) {
        *exists = false;
        *insert_left = (y == hdr) ? true : (k < y->key);
        return y;
    }
    *exists = true;
    return nullptr;
}

}  // namespace

namespace gt::testharness {

// 0x1406b5cb0: close the dialog with handle `handle` if its name is `name`.
std::uint64_t DialogModel_CloseIfNamed(u8** holder, const RawStr* name, u64 handle) {
    u8* m = *holder;
    std::uint32_t r = F<u8>(m, 0x140);
    if (r != 0) ThrowNotReentrant();
    u8* x = F<u8*>(m, 0xa0);
    u8* hdr = m + 0x98;
    F<u8>(m, 0x140) = 1;
    u8* y = hdr;
    if (x != nullptr) {
        do {
            if (F<u64>(x, 0x20) < handle) {
                x = F<u8*>(x, 0x18);
            } else {
                y = x;
                x = F<u8*>(x, 0x10);
            }
        } while (x != nullptr);
        if (hdr != y && !(handle < F<u64>(y, 0x20))) {
            u64 len = F<u64>(y, 0x40);
            if (len == name->len &&
                (len == 0 || Memcmp(F<char*>(y, 0x38), name->ptr, len) == 0)) {
                r = 1;
                sub_1406b3b70(m, y);
            }
        }
    }
    F<u8>(m, 0x140) = 0;
    return r;
}

// 0x1406b5de0: destroy std::function +0x50, std::string +0x30, std::string +0x10.
void StrStrFunc_Destroy(StrStrFunc* self) {
    if (self->fn_manager != nullptr) self->fn_manager(self->fn_storage, self->fn_storage, 3);
    Dispose(&self->s30);
    Dispose(&self->s10);
}

// 0x1406b5e50: text of a countdown primitive for `*remaining_ms`.
RawStr* Countdown_FormatText(RawStr* result, const CountdownPrimitive* prim, const u32* remaining_ms) {
    if (prim->kind.len != 9 ||
        F<u64>(prim->kind.ptr, 0) != 0x776f64746e756f63ull || prim->kind.ptr[8] != 'n') {
        // "countdown formatting requires a countdown primitive"
        ThrowInvalidArg(GB_GP(const char, 0x140c9a510));
    }
    if (prim->enabled == 0) {
        CopyStr(result, &prim->disabled_text);
        return result;
    }
    if (*remaining_ms == 0) {
        CopyStr(result, &prim->done_text);
        return result;
    }
    RawStr fmt;
    RawStr secs;
    if (prim->format.len != 0) {
        CopyStr(&fmt, &prim->format);
    } else {
        sub_140075c40(&fmt, GB_GP(const char, 0x140c9a544), &secs);  // "{seconds}s remaining"
    }
    StrGuard gfmt{&fmt};
    sub_140001770(&secs, (*remaining_ms + 999u) / 1000u);
    StrGuard gsecs{&secs};
    u64 pos = 0;
    for (;;) {
        u64 p = sub_140a3ac60(&fmt, GB_GP(const char, 0x140c9a5a7), pos, 9);  // "{seconds}"
        if (p == ~0ull) break;
        u64 size = fmt.len;
        u64 n = size - p;
        if (n > 9) n = 9;
        if (size < p) {
            sub_140b99ad0(GB_GP(const char, 0x140c9a570),  // "%s: __pos (which is %zu) > this->size() (which is %zu)"
                          GB_GP(const char, 0x140c9a559), p, size);  // "basic_string::replace"
        }
        sub_140acf670(&fmt, p, n, secs.ptr, secs.len);
        pos = p + secs.len;
    }
    gsecs.s = nullptr;
    gfmt.s = nullptr;
    MoveStr(result, &fmt, false);
    Dispose(&secs);
    Dispose(&fmt);
    return result;
}

// 0x1406b6250: register defaults `d` for `scope`; returns the new handle.
u64 DialogModel_AddDefaults(u8** holder, const RawStr* scope, i64 scope_id, const DialogDefaults* d) {
    u8* m = *holder;
    if (F<u8>(m, 0x140) != 0) ThrowNotReentrant();
    F<u8>(m, 0x140) = 1;
    BusyReset busy{m};
    sub_1406ab9f0(scope);
    sub_1406abce0(d);
    double bw = d->border_width;
    if (!(__builtin_fabs(bw) <= kDblMax) || 0.0 > bw || bw > 12.0) {
        // "dialog default border_width must be finite and0..12"
        ThrowInvalidArg(GB_GP(const char, 0x140c9a5b8));
    }
    if (scope_id < 0) {
        // "dialog defaults scope exceeds signed native ID range"
        ThrowInvalidArg(GB_GP(const char, 0x140c9a5f0));
    }
    Node* hdr = reinterpret_cast<Node*>(m + 0x68);
    i64 same = 0;
    for (Node* it = F<Node*>(m, 0x78); it != hdr; it = static_cast<Node*>(sub_140aec260(it))) {
        u64 len = it->v.scope.len;
        if (len == scope->len && (len == 0 || Memcmp(it->v.scope.ptr, scope->ptr, len) == 0)) ++same;
    }
    if (same > 15 || F<u64>(m, 0x88) > 0x3f) {
        ThrowWith(&sub_140aa9170, GB_GP(const char, 0x140c9a628),  // "dialog defaults quota exceeded"
                  GB_G(void*, 0x140d06a50), &sub_140aa92d0);
    }
    u64 key = F<u64>(m, 0x128);
    if ((key >> 61) != 0) {
        ThrowWith(&sub_140ac2970, GB_GP(const char, 0x140c9a4f0),  // "dialog handles exhausted"
                  GB_G(void*, 0x140d06a90), &sub_140ac2ad0);
    }

    DialogDefaultsValue tmp;
    CopyStr(&tmp.scope, scope);
    StrGuard g1{&tmp.scope};
    tmp.scope_id = scope_id;
    tmp.d.w00 = d->w00;
    CopyStr(&tmp.d.s08, &d->s08);
    StrGuard g2{&tmp.d.s08};
    CopyStr(&tmp.d.s28, &d->s28);
    StrGuard g3{&tmp.d.s28};
    tmp.d.v48 = d->v48;
    for (int i = 0; i < 8; ++i) tmp.d.flags50[i] = d->flags50[i];
    tmp.d.v58 = d->v58;
    for (int i = 0; i < 0x20; ++i) tmp.d.block5c[i] = d->block5c[i];
    tmp.d.v7c = d->v7c;
    tmp.d.v80 = d->v80;
    tmp.d.border_width = d->border_width;

    // lower_bound(key)
    Node* y = hdr;
    for (Node* x = F<Node*>(m, 0x70); x != nullptr;) {
        if (x->key < key) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    }
    if (!(y != hdr && !(key < y->key))) {
        // emplace_hint(y, key, std::move(tmp))
        Node* z = static_cast<Node*>(sub_140af2030(0xe0));
        g3.s = nullptr;
        g2.s = nullptr;
        g1.s = nullptr;
        z->key = key;
        MoveStr(&z->v.scope, &tmp.scope, true);
        z->v.scope_id = tmp.scope_id;
        z->v.d.w00 = tmp.d.w00;
        MoveStr(&z->v.d.s08, &tmp.d.s08, true);
        MoveStr(&z->v.d.s28, &tmp.d.s28, true);
        for (int i = 0; i < 8; ++i) z->v.d.flags50[i] = tmp.d.flags50[i] & 1;
        z->v.d.v58 = tmp.d.v58;
        z->v.d.v7c = tmp.d.v7c;
        z->v.d.v80 = tmp.d.v80;
        z->v.d.v48 = tmp.d.v48;
        for (int i = 0; i < 0x20; ++i) z->v.d.block5c[i] = tmp.d.block5c[i];
        z->v.d.border_width = tmp.d.border_width;

        // _M_get_insert_hint_unique_pos(y, key)
        Node* p = nullptr;
        bool left = false;
        bool exists = false;
        if (y == hdr) {
            Node* rm = F<Node*>(m, 0x80);
            if (F<u64>(m, 0x88) != 0 && rm->key < key) {
                p = rm;
                left = false;  // rightmost != header and !(key < rightmost.key)
            } else {
                p = GetInsertUniquePos(m, key, &left, &exists);
            }
        } else if (key < y->key) {
            Node* lm = F<Node*>(m, 0x78);
            if (y == lm) {
                p = lm;
                left = true;
            } else {
                Node* before = static_cast<Node*>(sub_140aec1b0(y));
                if (before->key < key) {
                    if (before->right == nullptr) {
                        p = before;
                        left = (before == hdr) ? true : (key < before->key);
                    } else {
                        p = y;
                        left = true;
                    }
                } else {
                    p = GetInsertUniquePos(m, key, &left, &exists);
                }
            }
        } else if (y->key < key) {
            Node* rm = F<Node*>(m, 0x80);
            if (y == rm) {
                p = rm;
                left = false;
            } else {
                Node* after = static_cast<Node*>(sub_140aec260(y));
                if (key < after->key) {
                    if (y->right == nullptr) {
                        p = y;
                        left = key < y->key;
                    } else {
                        p = after;
                        left = true;
                    }
                } else {
                    p = GetInsertUniquePos(m, key, &left, &exists);
                }
            }
        } else {
            exists = true;
        }
        if (exists) {
            sub_140acf650(&z->v.d.s28);
            sub_140acf650(&z->v.d.s08);
            sub_140acf650(&z->v.scope);
            sub_140af1ff0(z, 0xe0);
        } else {
            sub_140aecde0(left, z, p, hdr);
            F<u64>(m, 0x88) += 1;
        }
    } else {
        g3.s = nullptr;
        g2.s = nullptr;
        g1.s = nullptr;
    }
    Dispose(&tmp.d.s28);
    Dispose(&tmp.d.s08);
    Dispose(&tmp.scope);
    F<u64>(m, 0x128) += 1;
    return key;
}

// 0x1406b71b0: the current dialog defaults (last registered record, or the
// built-in defaults when none is registered).
DialogDefaults* DialogModel_CurrentDefaults(DialogDefaults* result, u8** holder) {
    u8* m = *holder;
    if (F<u8>(m, 0x140) != 0) ThrowNotReentrant();
    F<u8>(m, 0x140) = 1;
    BusyReset busy{m};
    if (F<u64>(m, 0x88) == 0) {
        __builtin_memset(result, 0, sizeof(DialogDefaults));
        result->v48 = 0x1f4000003e8ull;  // 1000, 500
        result->s08.ptr = result->s08.buf;
        result->s08.buf[0] = 'b';
        result->s08.buf[1] = 'o';
        result->s08.buf[2] = 'u';
        result->s08.buf[3] = 'n';
        result->s08.buf[4] = 'c';
        result->s08.buf[5] = 'e';
        result->s28.ptr = result->s28.buf;
        result->s28.buf[0] = 'e';
        result->s28.buf[1] = 'a';
        result->s28.buf[2] = 's';
        result->s28.buf[3] = 'e';
        result->s28.buf[4] = '_';
        result->s28.buf[5] = 'i';
        result->s28.buf[6] = 'n';
        result->s08.len = 6;
        result->s28.len = 7;
        return result;
    }
    const Node* last = static_cast<const Node*>(sub_140aec1b0(m + 0x68));
    const DialogDefaults* s = &last->v.d;
    result->w00 = s->w00;
    CopyStr(&result->s08, &s->s08);
    StrGuard g1{&result->s08};
    CopyStr(&result->s28, &s->s28);
    g1.s = nullptr;
    result->v48 = s->v48;
    for (int i = 0; i < 8; ++i) result->flags50[i] = s->flags50[i];
    result->v58 = s->v58;
    for (int i = 0; i < 0x20; ++i) result->block5c[i] = s->block5c[i];
    result->v7c = s->v7c;
    result->v80 = s->v80;
    result->border_width = s->border_width;
    return result;
}

}  // namespace gt::testharness

GB_HOOK(0x1406b5cb0, gt::testharness::DialogModel_CloseIfNamed)
GB_HOOK(0x1406b5de0, gt::testharness::StrStrFunc_Destroy)
GB_HOOK(0x1406b5e50, gt::testharness::Countdown_FormatText)
GB_HOOK(0x1406b6250, gt::testharness::DialogModel_AddDefaults)
GB_HOOK(0x1406b71b0, gt::testharness::DialogModel_CurrentDefaults)
