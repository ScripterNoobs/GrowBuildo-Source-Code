// Batch gt-0444 (work/batches.json index 443): gt-app functions at
// 0x14074b510..0x14074cac5 (world / tiles parsing helpers).
//
// Translated from text/chunks/140741220.asm (lines 8939..10400) and
// out/cache/text.dis, with ida-full Hex-Rays as a hint.
//   * 0x14074b510  look up "<key>|" in a text and return the value up to the
//                  first of "\r\n\0" (std::string helpers inlined).
//   * 0x14074b940  same, parsed with strtoll(…, 10) and clamped to int32.
//   * 0x14074b9e0  per-item extra parser: builds a 0xd0-byte extra object,
//                  skips/reads the item's extra payload by kind (jump table
//                  0x140ca3b70) and copies the consumed bytes into the
//                  record's byte vector at +0xa8.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_443_types.hpp"

using gt::world::b443::ByteVec;
using gt::world::b443::ExtraD0;
using gt::world::b443::LStr;
using gt::world::b443::Reader;
using gt::world::b443::SpInplaceD0;
using gt::world::b443::StdFunction;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                 // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                         // operator delete(void*, size_t)
void sub_140acf650(LStr* s);                                             // string::_M_dispose
char* sub_140ad2550(LStr* s, std::uint64_t* cap, std::uint64_t old);    // string::_M_create
LStr* sub_140ad2390(LStr* s, const char* p, std::uint64_t n);            // string::_M_append
void sub_140ad3540(void* dst, LStr* src);                                // string::operator=(string&&)
std::uint64_t sub_140a3ac60(const LStr* s, const char* p, std::uint64_t pos, std::uint64_t n);  // find
std::uint64_t sub_140a3ad40(const LStr* s, char c, std::uint64_t pos);                         // find(char)
std::uint64_t sub_140a3a820(const LStr* s, const char* p, std::uint64_t pos, std::uint64_t n);  // find_first_of
[[noreturn]] void sub_140b99a30(const char* what);                       // std::__throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                   // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99cb0();                                       // std::__throw_bad_function_call
void* sub_140af2120(std::uint64_t size);                                 // __cxa_allocate_exception
void sub_140af2410(void* e);                                             // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void* dtor);       // __cxa_throw
void sub_140ac6080(void* e, const char* what);                           // std::invalid_argument(const char*)
void sub_140ac61e0(void* e);                                             // its destructor
void sub_1400057b0(void* ctrl);                                          // _Sp_counted_base::_M_release
void sub_1400883a0(LStr* s, const char* p, std::uint64_t n);             // string construct from (p, n)
// CRT import thunks
std::uint64_t gb_strlen(const char* s) __asm__("strlen");
void* gb_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");
void* gb_memmove(void* d, const void* s, std::uint64_t n) __asm__("memmove");
long long gb_strtoll(const char* s, char** end, int base) __asm__("strtoll");
// original code
std::uint32_t sub_14074b510(const LStr* text, const char* key, LStr* out);
void sub_14074b200(Reader* rd, std::uint64_t n);          // skip n bytes ("truncated world")
LStr* sub_14074b280(LStr* out, Reader* rd);               // read string
void sub_140747c70(Reader* rd);
std::uint8_t sub_140846850(std::uint32_t kind);
std::int32_t sub_140820f10(std::uint16_t id, std::uint8_t kind, std::uint8_t flag);
void sub_140796f10(ExtraD0* obj, std::uint32_t kind, StdFunction* a4, void* a5);
void sub_1407953a0(ExtraD0* obj, StdFunction* a4);
void sub_1407cd330(ExtraD0* obj, ByteVec* vec, std::uint32_t* pos, StdFunction* a4, void* rec);
void sub_1401d0260(ExtraD0* obj);                         // ~ExtraD0 (non-deleting)
}

namespace gt::world {
namespace {

using VoidInvoker = void (*)(StdFunction*);
using IntInvoker = std::int32_t (*)(StdFunction*);

inline void InlineDispose(LStr* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

struct StrUnwindGuard {
    LStr* s;
    ~StrUnwindGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

struct ExtraGuard {  // ~ExtraD0 at scope exit (normal and unwind)
    ExtraD0* o;
    ~ExtraGuard() { sub_1401d0260(o); }
};

struct SpGuard {  // shared_ptr<ExtraD0> release at scope exit
    SpInplaceD0* c;
    ~SpGuard() {
        if (c != nullptr) sub_1400057b0(c);
    }
};

// Cleanup of the partially built copy in the kind 72/78 path.
struct CopyGuard {
    SpInplaceD0* blk;
    int strings;  // constructed strings
    bool armed;
    ~CopyGuard() {
        if (!armed) return;
        if (strings > 2) sub_140acf650(&blk->obj.s50);
        if (strings > 1) sub_140acf650(&blk->obj.s30);
        if (strings > 0) sub_140acf650(&blk->obj.s10);
        sub_140af1ff0(blk, 0xe0);
    }
};

[[noreturn]] inline void ThrowInvalidArgument(const char* msg) {
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e};
        sub_140ac6080(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// Inlined std::vector<std::uint8_t>::assign(first, last) on the record.
inline void AssignBytes(ByteVec* v, const std::uint8_t* first, const std::uint8_t* last) {
    std::int64_t n = last - first;
    std::uint8_t* begin = v->begin;
    std::uint64_t capb = static_cast<std::uint64_t>(v->cap - begin);
    if (capb >= static_cast<std::uint64_t>(n)) {
        std::uint8_t* end = v->end;
        std::int64_t sz = end - begin;
        if (static_cast<std::uint64_t>(sz) >= static_cast<std::uint64_t>(n)) {
            std::uint8_t* ne = begin;
            if (n > 1) {
                ne = begin + n;
                gb_memmove(begin, first, static_cast<std::uint64_t>(n));
            } else if (n == 1) {
                *begin = *first;
                ne = begin + 1;
            }
            if (ne != v->end) v->end = ne;
        } else {
            const std::uint8_t* mid = first + sz;
            if (sz > 1) {
                gb_memmove(begin, first, static_cast<std::uint64_t>(sz));
            } else if (sz == 1) {
                *begin = *first;
            }
            std::uint8_t* e = v->end;
            std::int64_t rest = last - mid;
            if (rest > 0) {
                e = static_cast<std::uint8_t*>(gb_memcpy(e, mid, static_cast<std::uint64_t>(rest))) + rest;
            }
            v->end = e;
        }
    } else {
        if (n < 0) sub_140b99a30(GB_GP(const char, 0x140ca3b10));  // "cannot create std::vector larger than max_size()"
        std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(static_cast<std::uint64_t>(n)));
        gb_memcpy(p, first, static_cast<std::uint64_t>(n));
        if (begin != nullptr) sub_140af1ff0(begin, capb);
        v->begin = p;
        v->end = p + n;
        v->cap = p + n;
    }
}

inline void ReleaseField(char* rec, std::uint32_t off) {
    void* c = GB_FIELD(void*, rec, off + 8);
    GB_FIELD(void*, rec, off) = nullptr;
    GB_FIELD(void*, rec, off + 8) = nullptr;
    if (c != nullptr) sub_1400057b0(c);
}

}  // namespace

// 0x14074b510: find "<key>|" in text (before the first NUL) and copy the value
// up to the first of "\r\n\0" into *out.  Returns 1 when found, 0 otherwise.
std::uint32_t sub_14074b510(const LStr* text, const char* key, LStr* out) {
    LStr tmp;
    tmp.p = tmp.buf;
    StrUnwindGuard tmp_guard{&tmp};
    std::uint64_t len = gb_strlen(key);
    std::uint64_t capv = len;
    if (len > 0xf) {
        tmp.p = sub_140ad2550(&tmp, &capv, 0);
        tmp.cap = capv;
        gb_memcpy(tmp.p, key, len);
    } else if (len == 1) {
        tmp.buf[1] = 0;
        tmp.n = 1;
        tmp.buf[0] = key[0];
        goto append;
    } else if (len == 0) {
        tmp.buf[0] = 0;
        tmp.n = 0;
        goto append;
    } else {
        gb_memcpy(tmp.buf, key, len);
    }
    tmp.p[capv] = 0;
    tmp.n = capv;
    if (capv == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140ca3927));  // "basic_string::append"
append:
    LStr* r = sub_140ad2390(&tmp, GB_GP(const char, 0x140ca393c), 1);  // "|"
    LStr tok;
    tok.p = tok.buf;
    char* rbuf = r->buf;
    std::uint64_t tn;
    if (r->p == rbuf) {
        tn = r->n;
        std::uint32_t cnt = static_cast<std::uint32_t>(tn + 1) & 0x3f;
        if (cnt != 0) {
            std::uint32_t i = 0;
            do {
                std::uint64_t k = i;
                ++i;
                tok.buf[k] = rbuf[k];
            } while (i < cnt);
            tn = r->n;
        }
    } else {
        tok.p = r->p;
        tok.cap = r->cap;
        tn = r->n;
    }
    tok.n = tn;
    r->p = rbuf;
    r->buf[0] = 0;
    r->n = 0;
    tmp_guard.s = nullptr;
    InlineDispose(&tmp);
    StrUnwindGuard tok_guard{&tok};

    std::uint32_t result;
    std::uint64_t pos = sub_140a3ac60(text, tok.p, 0, tok.n);
    std::uint64_t nul = sub_140a3ad40(text, 0, 0);
    if (pos == ~0ull || (nul != ~0ull && pos >= nul)) {
        result = 0;
    } else {
        pos += tok.n;
        LStr seps;
        seps.p = seps.buf;
        seps.buf[0] = '\r';
        seps.buf[1] = '\n';
        seps.buf[2] = 0;
        seps.buf[3] = 0;
        seps.n = 3;
        std::uint64_t end = sub_140a3a820(text, seps.p, pos, 3);
        InlineDispose(&seps);
        std::uint64_t sub = (end != ~0ull) ? pos : 0;
        std::uint64_t cnt = end - sub;
        std::uint64_t size = text->n;
        if (size < pos)
            sub_140b99ad0(GB_GP(const char, 0x140ca38f0), GB_GP(const char, 0x140ca38db), pos, size);
        const char* src = text->p + pos;
        std::uint64_t avail = size - pos;
        if (avail <= cnt) cnt = avail;
        LStr s;
        s.p = s.buf;
        std::uint64_t scap = cnt;
        std::uint64_t sl = cnt;
        if (cnt > 0xf) {
            s.p = sub_140ad2550(&s, &scap, 0);
            s.cap = scap;
            gb_memcpy(s.p, src, sl);
            sl = scap;
        } else if (cnt == 1) {
            s.buf[0] = src[0];
        } else if (cnt != 0) {
            gb_memcpy(s.buf, src, sl);
            sl = scap;
        }
        s.p[sl] = 0;
        s.n = sl;
        // out = std::move(s)
        char* op = out->p;
        char* clr;
        if (op == out->buf) {
            if (s.p != s.buf) {
                out->p = s.p;
                out->n = sl;
                out->cap = s.cap;
                s.p = s.buf;
                clr = s.buf;
            } else {
                goto copy;
            }
        } else if (s.p == s.buf) {
            goto copy;
        } else {
            std::uint64_t ocap = out->cap;
            out->p = s.p;
            out->n = sl;
            out->cap = s.cap;
            if (op == nullptr) {
                s.p = s.buf;
                clr = s.buf;
            } else {
                s.p = op;
                s.cap = ocap;
                clr = op;
            }
        }
        goto done;
    copy:
        if (sl != 0) {
            if (sl == 1)
                *op = s.buf[0];
            else
                gb_memcpy(op, s.buf, sl);
            sl = s.n;
            op = out->p;
        }
        op[sl] = 0;
        clr = s.p;
        out->n = sl;
    done:
        *clr = 0;
        InlineDispose(&s);
        result = 1;
    }
    tok_guard.s = nullptr;
    InlineDispose(&tok);
    return result;
}

// 0x14074b940: integer variant of 0x14074b510 (strtoll base 10, clamped).
std::uint32_t sub_14074b940(const LStr* text, const char* key, std::int32_t* out) {
    LStr s;
    s.buf[0] = 0;
    s.p = s.buf;
    s.n = 0;
    StrUnwindGuard g{&s};
    std::uint32_t r = ::sub_14074b510(text, key, &s);
    if (static_cast<std::uint8_t>(r) != 0) {
        long long v = gb_strtoll(s.p, nullptr, 10);
        if (v < -0x80000000ll) v = -0x80000000ll;
        if (v > 0x7fffffffll) v = 0x7fffffffll;
        *out = static_cast<std::int32_t>(v);
    }
    g.s = nullptr;
    InlineDispose(&s);
    return r;
}

// 0x14074b9e0: parse the extra payload of one item record.
//   rd   byte reader, rec the item record, kind the item's extra kind,
//   a4/a6 std::function objects, a5 forwarded to 0x140796f10.
void sub_14074b9e0(Reader* rd, char* rec, std::uint32_t kind, StdFunction* a4, void* a5, StdFunction* a6) {
    if (kind == 38) {
        SpInplaceD0* blk = static_cast<SpInplaceD0*>(sub_140af2030(0xe0));
        SpGuard sp{blk};
        blk->counts = 0x100000001ull;
        ExtraD0* o = &blk->obj;
        blk->vtable = GB_GP(void, 0x140ca3e38);
        {
            std::uint8_t* z = reinterpret_cast<std::uint8_t*>(o);
            for (std::uint32_t i = 0; i < 0xd0; ++i) z[i] = 0;
        }
        o->wcc = 0;
        o->i0c = -1;
        o->vtable = GB_G(char*, 0x140d082a0) + 0x10;
        o->s10.p = o->s10.buf;
        o->s30.p = o->s30.buf;
        o->s50.p = o->s50.buf;
        o->ib8 = -1;
        o->vtable_b0 = GB_G(char*, 0x140d07ff0) + 0x10;
        sub_140796f10(o, 38, a4, a5);
        GB_FIELD(std::uint8_t, rec, 0xa0) = 1;
        GB_FIELD(std::uint8_t, rec, 0x1c) = static_cast<std::uint8_t>(o->w08);
        if (a6->manager != nullptr) reinterpret_cast<VoidInvoker>(a6->invoker)(a6);
        std::uint64_t pos0 = rd->pos;
        std::uint32_t p32 = static_cast<std::uint32_t>(pos0);
        sub_1407cd330(o, rd->vec, &p32, a4, rec);
        rd->pos = p32;
        std::uint8_t t = static_cast<std::uint8_t>(o->w08);
        GB_FIELD(std::uint32_t, rec, 0x20) = o->u88;
        GB_FIELD(std::uint8_t, rec, 0x1c) = t;
        GB_FIELD(std::uint32_t, rec, 0x58) = o->u8c;
        if (t == 9) {
            void* old = GB_FIELD(void*, rec, 0x30);
            GB_FIELD(void*, rec, 0x28) = o;
            GB_FIELD(void*, rec, 0x30) = blk;
            sp.c = nullptr;
            if (old != nullptr) sub_1400057b0(old);
        }
        std::uint8_t* data = rd->vec->begin;
        AssignBytes(&GB_FIELD(ByteVec, rec, 0xa8), data + pos0, data + rd->pos);
        if (GB_FIELD(std::uint8_t, rec, 0x1c) == 0) {
            void* c = GB_FIELD(void*, rec, 0x30);
            GB_FIELD(std::uint16_t, rec, 0x1a) &= 0xfffe;
            GB_FIELD(std::uint8_t, rec, 0xa0) = 0;
            GB_FIELD(void*, rec, 0x28) = nullptr;
            GB_FIELD(void*, rec, 0x30) = nullptr;
            if (c != nullptr) sub_1400057b0(c);
        }
        return;  // sp releases the local reference
    }

    ExtraD0 L;
    L.b0a = 0;
    L.i0c = -1;
    L.vtable = GB_G(char*, 0x140d082a0) + 0x10;
    L.w08 = 0;
    L.s10.p = L.s10.buf;
    L.s30.p = L.s30.buf;
    L.s50.p = L.s50.buf;
    L.s10.buf[0] = 0;
    L.s10.n = 0;
    L.s30.buf[0] = 0;
    L.s30.n = 0;
    L.s50.buf[0] = 0;
    L.s50.n = 0;
    L.v70_cap = nullptr;
    L.u88 = 0;
    L.u8c = 0;
    L.u90 = 0;
    L.w94 = 0;
    L.ua8 = 0;
    L.bac = 0;
    L.vtable_b0 = GB_G(char*, 0x140d07ff0) + 0x10;
    L.ib8 = -1;
    L.wcc = 0;
    L.wce = 0;
    L.v70_begin = nullptr;
    L.v70_end = nullptr;
    for (int i = 0; i < 16; ++i) L.x98[i] = 0;
    for (int i = 0; i < 16; ++i) L.xbc[i] = 0;
    ExtraGuard lg{&L};

    bool unresolved;  // r14
    std::uint8_t t;
    if (kind == 15) {
        if (GB_FIELD(std::uint16_t, rec, 0x14) == 0xeb0) goto construct;
        GB_FIELD(std::uint8_t, rec, 0xa0) = 1;
        GB_FIELD(std::uint8_t, rec, 0x1c) = 0;
        if (a6->manager == nullptr) {
            unresolved = true;
            goto parse;
        }
        reinterpret_cast<VoidInvoker>(a6->invoker)(a6);
        goto check;
    }
    if (sub_140846850(kind) != 0) goto construct;
    t = 0;
    goto set;
construct:
    sub_140796f10(&L, kind, a4, a5);
    t = static_cast<std::uint8_t>(L.w08);
set:
    GB_FIELD(std::uint8_t, rec, 0xa0) = 1;
    GB_FIELD(std::uint8_t, rec, 0x1c) = t;
    if (a6->manager != nullptr) reinterpret_cast<VoidInvoker>(a6->invoker)(a6);
check:
    if (kind <= 0x2b && ((0x80004002404ull >> kind) & 1) != 0) {
        sub_1407953a0(&L, a4);
        unresolved = false;
        GB_FIELD(std::uint32_t, rec, 0x20) = L.u88;
        GB_FIELD(std::uint32_t, rec, 0x58) = L.u8c;
    } else {
        unresolved = true;
    }
parse:
    std::uint64_t pos0 = rd->pos;
    sub_14074b200(rd, 1);
    std::uint8_t k = rd->vec->begin[pos0];
    GB_FIELD(std::uint8_t, rec, 0x1c) = k;
    bool resolve;
    if (static_cast<std::uint8_t>(L.w94 >> 8) != 0)
        resolve = (k != 0x1f);
    else
        resolve = (k != 0x1f && k != 0x35 && unresolved);
    if (resolve) {
        sub_1407953a0(&L, a4);
        GB_FIELD(std::uint32_t, rec, 0x20) = L.u88;
        GB_FIELD(std::uint32_t, rec, 0x58) = L.u8c;
    }
    ReleaseField(rec, 0x38);
    ReleaseField(rec, 0x48);

    if (kind == 0x48 || kind == 0x4e) {
        SpInplaceD0* blk = static_cast<SpInplaceD0*>(sub_140af2030(0xe0));
        CopyGuard cg{blk, 0, true};
        ExtraD0* o = &blk->obj;
        blk->counts = 0x100000001ull;
        blk->vtable = GB_GP(void, 0x140ca3e38);
        o->vtable = GB_G(char*, 0x140d082a0) + 0x10;
        o->w08 = L.w08;
        o->b0a = L.b0a;
        o->i0c = L.i0c;
        o->s10.p = o->s10.buf;
        sub_1400883a0(&o->s10, L.s10.p, L.s10.n);
        cg.strings = 1;
        o->s30.p = o->s30.buf;
        sub_1400883a0(&o->s30, L.s30.p, L.s30.n);
        cg.strings = 2;
        o->s50.p = o->s50.buf;
        sub_1400883a0(&o->s50, L.s50.p, L.s50.n);
        cg.strings = 3;
        const std::uint8_t* vb = L.v70_begin;
        std::uint64_t vn = static_cast<std::uint64_t>(L.v70_end - vb);
        o->v70_cap = nullptr;
        o->v70_begin = nullptr;
        o->v70_end = nullptr;
        std::uint8_t* ve;
        if (vn == 0) {
            o->v70_begin = nullptr;
            ve = nullptr;
            o->v70_cap = nullptr;
        } else {
            std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(vn));
            o->v70_begin = p;
            o->v70_end = p;
            ve = p + vn;
            o->v70_cap = ve;
            gb_memcpy(p, vb, vn);
        }
        cg.armed = false;
        void* old = GB_FIELD(void*, rec, 0x40);
        o->v70_end = ve;
        GB_FIELD(void*, rec, 0x40) = blk;
        o->u88 = L.u88;
        o->u8c = L.u8c;
        for (int i = 0; i < 16; ++i) o->x98[i] = L.x98[i];
        o->u90 = L.u90;
        for (int i = 0; i < 16; ++i) o->xbc[i] = L.xbc[i];
        o->w94 = L.w94;
        o->ua8 = L.ua8;
        o->bac = L.bac;
        o->vtable_b0 = GB_G(char*, 0x140d07ff0) + 0x10;
        o->ib8 = L.ib8;
        o->wcc = L.wcc;
        o->wce = L.wce;
        GB_FIELD(void*, rec, 0x38) = o;
        if (old != nullptr) sub_1400057b0(old);
    }

    LStr tmp;
    switch (GB_FIELD(std::uint8_t, rec, 0x1c)) {
    case 0x01:
        sub_14074b280(&tmp, rd);
        sub_140ad3540(rec + 0x60, &tmp);
        sub_140acf650(&tmp);
        sub_14074b200(rd, 1);
        break;
    case 0x02: {
        sub_14074b280(&tmp, rd);
        StrUnwindGuard g{&tmp};
        if (sub_140820f10(GB_FIELD(std::uint16_t, rec, 0x14), GB_FIELD(std::uint8_t, rec, 0x1c),
                          GB_FIELD(std::uint8_t, rec, 0xa0)) != 0)
            sub_140ad3540(rec + 0x80, &tmp);
        else
            sub_140ad3540(rec + 0x60, &tmp);
        sub_14074b200(rd, 4);
        g.s = nullptr;
        sub_140acf650(&tmp);
        break;
    }
    case 0x03:
    case 0x2c:
        sub_14074b200(rd, 5);
        sub_140747c70(rd);
        break;
    case 0x04:
    case 0x0a:
    case 0x12:
    case 0x1a:
    case 0x1e:
    case 0x3c:
        sub_14074b200(rd, 5);
        break;
    case 0x06:
    case 0x07:
    case 0x0c:
    case 0x0d:
        sub_14074b280(&tmp, rd);
        sub_140acf650(&tmp);
        sub_14074b280(&tmp, rd);
        sub_140ad3540(rec + 0x60, &tmp);
        sub_140acf650(&tmp);
        sub_14074b280(&tmp, rd);
        sub_140ad3540(rec + 0x80, &tmp);
        sub_140acf650(&tmp);
        sub_14074b200(rd, 1);
        GB_FIELD(std::uint32_t, rec, 0x20) = 0;
        break;
    case 0x08:
    case 0x10:
    case 0x2a:
        sub_14074b200(rd, 1);
        break;
    case 0x09:
        sub_14074b200(rd, static_cast<std::uint64_t>(GB_FIELD(std::uint16_t, rec, 0x14) == 0x14c6) * 4 + 4);
        break;
    case 0x0b:
        sub_14074b200(rd, 4);
        sub_14074b280(&tmp, rd);
        sub_140ad3540(rec + 0x60, &tmp);
        sub_140acf650(&tmp);
        break;
    case 0x0e:
        sub_14074b280(&tmp, rd);
        sub_140ad3540(rec + 0x60, &tmp);
        sub_140acf650(&tmp);
        sub_14074b200(rd, 0x17);
        break;
    case 0x0f:
    case 0x1b:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x32:
    case 0x39:
        sub_14074b200(rd, 4);
        break;
    case 0x13:
        sub_14074b200(rd, 0x12);
        if (a4->manager == nullptr) sub_140b99cb0();
        GB_FIELD(std::int32_t, rec, 0x20) = reinterpret_cast<IntInvoker>(a4->invoker)(a4);
        break;
    case 0x21:
        if (GB_FIELD(std::uint16_t, rec, 0x14) != 0xd42) break;
        [[fallthrough]];
    case 0x14:
        sub_14074b280(&tmp, rd);
        sub_140acf650(&tmp);
        break;
    case 0x15:
    case 0x2f:
        sub_14074b280(&tmp, rd);
        sub_140acf650(&tmp);
        sub_14074b200(rd, 5);
        break;
    case 0x17:
        sub_14074b200(rd, 4);
        GB_FIELD(std::uint32_t, rec, 0x20) = 0;
        break;
    case 0x18:
        sub_14074b200(rd, 8);
        break;
    case 0x19:
        sub_14074b200(rd, 1);
        sub_140747c70(rd);
        break;
    case 0x1c:
        sub_14074b200(rd, 6);
        break;
    case 0x1d:
        if (a4->manager == nullptr) sub_140b99cb0();
        GB_FIELD(std::int32_t, rec, 0x20) = reinterpret_cast<IntInvoker>(a4->invoker)(a4);
        GB_FIELD(std::uint32_t, rec, 0x58) = 600;
        break;
    case 0x1f: {
        if (static_cast<std::uint8_t>(L.w94 >> 8) == 0)
            ThrowInvalidArgument(GB_GP(const char, 0x140ca3b48));  // "Missing original Tamagotchi timer owner"
        std::uint32_t p32 = static_cast<std::uint32_t>(pos0);
        sub_1407cd330(&L, rd->vec, &p32, a4, nullptr);
        rd->pos = p32;
        GB_FIELD(std::uint32_t, rec, 0x20) = L.u88;
        break;
    }
    case 0x20:
        sub_140747c70(rd);
        break;
    case 0x23:
        sub_14074b200(rd, 4);
        sub_14074b280(&tmp, rd);
        sub_140acf650(&tmp);
        break;
    case 0x24:
        sub_14074b280(&tmp, rd);
        sub_140acf650(&tmp);
        sub_14074b200(rd, 0xc);
        break;
    case 0x25: {
        sub_14074b280(&tmp, rd);
        sub_140acf650(&tmp);
        ByteVec* v = rd->vec;
        std::uint64_t p = rd->pos;
        const std::uint8_t* b = v->begin;
        if (static_cast<std::uint64_t>(v->end - b) - p <= 3)
            ThrowInvalidArgument(GB_GP(const char, 0x140ca38a0));  // "truncated world"
        rd->pos = p + 4;
        std::uint32_t count = static_cast<std::uint32_t>(b[p + 2]) << 16 | static_cast<std::uint32_t>(b[p + 1]) << 8 |
                              static_cast<std::uint32_t>(b[p]) | static_cast<std::uint32_t>(b[p + 3]) << 24;
        sub_14074b200(rd, 4);
        v = rd->vec;
        if ((static_cast<std::uint64_t>(v->end - v->begin) - rd->pos) >> 2 < count)
            ThrowInvalidArgument(GB_GP(const char, 0x140ca38b0));  // "world list size"
        sub_14074b200(rd, static_cast<std::uint64_t>(count) << 2);
        break;
    }
    case 0x2b:
        sub_14074b200(rd, 0x10);
        break;
    case 0x30:
        sub_14074b280(&tmp, rd);
        sub_140acf650(&tmp);
        sub_14074b200(rd, 0x16);
        break;
    case 0x31:
        sub_14074b200(rd, 9);
        break;
    case 0x35: {
        std::uint32_t p32 = static_cast<std::uint32_t>(pos0);
        sub_1407cd330(&L, rd->vec, &p32, a4, nullptr);
        rd->pos = p32;
        GB_FIELD(std::uint32_t, rec, 0x20) = L.u88;
        GB_FIELD(std::uint32_t, rec, 0x58) = L.u8c;
        break;
    }
    case 0x36:
        sub_14074b280(&tmp, rd);
        sub_140acf650(&tmp);
        GB_FIELD(std::uint32_t, rec, 0x20) = 0;
        break;
    case 0x37:
        sub_14074b200(rd, 4);
        sub_140747c70(rd);
        sub_14074b200(rd, 4);
        break;
    case 0x38:
        sub_14074b280(&tmp, rd);
        sub_140acf650(&tmp);
        sub_14074b200(rd, 4);
        break;
    default:
        break;
    }

    std::uint8_t* data = rd->vec->begin;
    AssignBytes(&GB_FIELD(ByteVec, rec, 0xa8), data + pos0, data + rd->pos);
    if (GB_FIELD(std::uint8_t, rec, 0x1c) == 0) {
        void* c = GB_FIELD(void*, rec, 0x40);
        GB_FIELD(std::uint16_t, rec, 0x1a) &= 0xfffe;
        GB_FIELD(std::uint8_t, rec, 0xa0) = 0;
        GB_FIELD(void*, rec, 0x38) = nullptr;
        GB_FIELD(void*, rec, 0x40) = nullptr;
        if (c != nullptr) sub_1400057b0(c);
        ReleaseField(rec, 0x48);
    }
    // lg destroys L (0x1401d0260)
}

}  // namespace gt::world

GB_HOOK(0x14074b510, gt::world::sub_14074b510)
GB_HOOK(0x14074b940, gt::world::sub_14074b940)
GB_HOOK(0x14074b9e0, gt::world::sub_14074b9e0)
