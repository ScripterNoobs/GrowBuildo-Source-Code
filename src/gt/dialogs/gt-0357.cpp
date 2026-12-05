// Batch gt-0357 (index 356): 0x1405ac520 .. 0x1405ac9a0.
//
// 0x1405ac520 / 0x1405ac5a0 / 0x1405ac620 / 0x1405ac6a0
//              std::function _M_manager of local lambdas in
//              gt::(anonymous)::VerifyDialogFractionalText (lambda #1, #2),
//              VerifyDialogInsertionHandoff and VerifyPageTransitions
//              (typeinfo objects 0x140c8ba20 / ba10 / ba00 / b9f0).
//              op 4 and op > 4 store the typeinfo address and clear the word
//              at +8; op 0/1 copy the first qword of src; op 2 does nothing;
//              op 3 compares typeinfo through 0x140a847f0.
// 0x1405ac7a0 / 0x1405ac8a0  lambda(std::string const&) invokers: push a copy
//              of the string into the captured std::vector<std::string>
//              (inline copy-construct; full vector -> tail call 0x14008a470
//              _M_realloc_append). The return value mirrors rax.
// 0x1405ac9a0  std::vector<Rec88>::_M_assign_aux(first, last) (forward
//              iterators); element = 4 std::string + 1 byte (stride 0x88).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_356_types.hpp"

using gt::dialogs::RawString;
using gt::dialogs::RawVector;
using gt::dialogs::Rec88;

extern "C" {
bool sub_140a847f0(const void* a, const void* b);                          // typeinfo equality
std::uint64_t sub_14008a470(RawVector<RawString>* v, const RawString* s);  // _M_realloc_append
char* sub_140ad2550(RawString* self, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void* memcpy(void* d, const void* s, std::size_t n);                       // import thunk 0x1409e1470
void sub_140ad2440(RawString* self, const RawString* other);               // string::_M_assign
Rec88* sub_1405ac220(const Rec88* first, const Rec88* last, Rec88* dest);  // uninitialized_copy
void sub_140af1ff0(void* p, std::size_t size);                             // operator delete(p, n)
void* sub_140af2030(std::size_t size);                                     // operator new(n)
[[noreturn]] void sub_140b99a30(const char* msg);                          // __throw_length_error
}

namespace gt::dialogs {

namespace {
inline void ManagerCommon(std::uint64_t* src, std::uint64_t* dest, std::uint32_t op,
                          const void* ti) {
    if (op == 4) {
        *reinterpret_cast<const void**>(dest) = ti;
        *reinterpret_cast<std::uint16_t*>(dest + 1) = 0;
        return;
    }
    if (op <= 1) {
        *dest = *src;
        return;
    }
    if (op == 2) return;
    if (op != 3) {
        *reinterpret_cast<const void**>(dest) = ti;
        *reinterpret_cast<std::uint16_t*>(dest + 1) = 0;
        return;
    }
    bool eq = sub_140a847f0(reinterpret_cast<const void*>(*dest), ti);
    *reinterpret_cast<std::uint64_t**>(dest) = eq ? src : nullptr;
}

inline std::uint64_t PushStringCopy(RawVector<RawString>** closure, const RawString* s) {
    RawVector<RawString>* v = *closure;
    RawString* e = v->end;
    if (e == v->cap) return sub_14008a470(v, s);
    std::uint64_t len = s->n;
    char* dst = e->buf;
    e->p = dst;
    const char* src = s->p;
    std::uint64_t n = len;
    if (len > 0xf) {
        dst = sub_140ad2550(e, &n, 0);
        e->p = dst;
        e->cap = n;
        if (n == 0) {
            *dst = *src;
            e->n = n;
            v->end = v->end + 1;
            return n;
        }
        if (n + 1 == 0) {
            e->n = 0xffffffffffffffffull;
            v->end = v->end + 1;
            return 0xffffffffffffffffull;
        }
        memcpy(dst, src, n + 1);
    } else if (len == 0) {
        *dst = *src;
        e->n = n;
        v->end = v->end + 1;
        return n;
    } else {
        memcpy(dst, src, len + 1);
    }
    e->n = n;
    v->end = v->end + 1;
    return n;
}

inline void DestroyString(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

inline void DestroyRec(Rec88* r) {
    DestroyString(&r->s60);
    DestroyString(&r->s40);
    DestroyString(&r->s20);
    DestroyString(&r->s0);
}

inline void AssignRec(Rec88* d, const Rec88* s) {
    sub_140ad2440(&d->s0, &s->s0);
    sub_140ad2440(&d->s20, &s->s20);
    sub_140ad2440(&d->s40, &s->s40);
    sub_140ad2440(&d->s60, &s->s60);
    d->flag_80 = s->flag_80;
}

// Cleanup pad of the original: frees the new storage if the copy throws,
// then resumes unwinding.
struct AllocGuard {
    void* p;
    std::size_t n;
    ~AllocGuard() {
        if (p) sub_140af1ff0(p, n);
    }
};
}  // namespace

void sub_1405ac520(std::uint64_t* src, std::uint64_t* dest, std::uint32_t op) {
    ManagerCommon(src, dest, op, GB_GP(const char, 0x140c8ba20));
}
void sub_1405ac5a0(std::uint64_t* src, std::uint64_t* dest, std::uint32_t op) {
    ManagerCommon(src, dest, op, GB_GP(const char, 0x140c8ba10));
}
void sub_1405ac620(std::uint64_t* src, std::uint64_t* dest, std::uint32_t op) {
    ManagerCommon(src, dest, op, GB_GP(const char, 0x140c8ba00));
}
void sub_1405ac6a0(std::uint64_t* src, std::uint64_t* dest, std::uint32_t op) {
    ManagerCommon(src, dest, op, GB_GP(const char, 0x140c8b9f0));
}

std::uint64_t sub_1405ac7a0(RawVector<RawString>** closure, const RawString* s) {
    return PushStringCopy(closure, s);
}
std::uint64_t sub_1405ac8a0(RawVector<RawString>** closure, const RawString* s) {
    return PushStringCopy(closure, s);
}

void Rec88Vector_AssignAux(RawVector<Rec88>* v, const Rec88* first, const Rec88* last) {
    Rec88* cur = v->begin;
    std::size_t bytes =
        reinterpret_cast<const char*>(last) - reinterpret_cast<const char*>(first);
    if (static_cast<std::size_t>(reinterpret_cast<char*>(v->cap) -
                                 reinterpret_cast<char*>(cur)) < bytes) {
        if (bytes > 0x7fffffffffffff80ull) sub_140b99a30(GB_GP(const char, 0x140c89db8));
        Rec88* mem = static_cast<Rec88*>(sub_140af2030(bytes));
        {
            AllocGuard g{mem, bytes};
            sub_1405ac220(first, last, mem);
            g.p = nullptr;
        }
        Rec88* e = v->end;
        for (Rec88* r = v->begin; e != r; ++r) DestroyRec(r);
        Rec88* b = v->begin;
        if (b) sub_140af1ff0(b, reinterpret_cast<char*>(v->cap) - reinterpret_cast<char*>(b));
        v->begin = mem;
        Rec88* ne = reinterpret_cast<Rec88*>(reinterpret_cast<char*>(mem) + bytes);
        v->end = ne;
        v->cap = ne;
        return;
    }
    Rec88* fin = v->end;
    std::size_t sz = reinterpret_cast<char*>(fin) - reinterpret_cast<char*>(cur);
    if (sz < bytes) {
        const Rec88* mid =
            reinterpret_cast<const Rec88*>(reinterpret_cast<const char*>(first) + sz);
        if (first != mid) {
            const Rec88* s = first;
            do {
                AssignRec(cur, s);
                ++s;
                ++cur;
            } while (mid != s);
            fin = v->end;
        }
        v->end = sub_1405ac220(mid, last, fin);
        return;
    }
    if (last != first) {
        const Rec88* s = first;
        do {
            AssignRec(cur, s);
            ++s;
            ++cur;
        } while (last != s);
        fin = v->end;
    }
    if (fin != cur) {
        for (Rec88* r = cur; fin != r; ++r) DestroyRec(r);
        v->end = cur;
    }
}

}  // namespace gt::dialogs

GB_HOOK(0x1405ac520, gt::dialogs::sub_1405ac520)
GB_HOOK(0x1405ac5a0, gt::dialogs::sub_1405ac5a0)
GB_HOOK(0x1405ac620, gt::dialogs::sub_1405ac620)
GB_HOOK(0x1405ac6a0, gt::dialogs::sub_1405ac6a0)
GB_HOOK(0x1405ac7a0, gt::dialogs::sub_1405ac7a0)
GB_HOOK(0x1405ac8a0, gt::dialogs::sub_1405ac8a0)
GB_HOOK(0x1405ac9a0, gt::dialogs::Rec88Vector_AssignAux)
