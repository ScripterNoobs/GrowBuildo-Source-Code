// gt-0408 (batch index 407): 0x1406707a0 .. 0x140672245.
//
// HUD model (test/verification harness):
//   0x1406707a0  drop queued events the keep-predicate (0x140670220) rejects
//                (std::remove_if + deque erase-to-end)
//   0x140670b20  queue an event (dedupe by key/kind, capacity eviction of the
//                oldest non-"release" event, std::deque push_back by move)
//   0x140671620  copy the backend shared_ptr out of the model
//   0x1406716b0  advance the HUD clock
//   0x140671750  look up an entry by key + name and copy it out
//   0x140671950  remove an entry by key + name (bumps the UI revision)
//   0x140671d10  snapshot all entries into a std::vector
//
// Translated from the disassembly (rebuild-asm chunk 140666370.asm, objdump
// out/cache/text.dis) with the ida-full Hex-Rays output as a guide. The busy
// byte at model+0x58 is a guard: on reentry std::logic_error is thrown
// without touching the byte; once set, every cleanup pad of the guarded body
// resets it. Exception objects are freed when their constructor throws.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_407_types.hpp"

using namespace gt::testharness::b407;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140aec260(void* node);                                      // _Rb_tree_increment
void* sub_140aec890(void* node, void* header);                        // _Rb_tree_rebalance_for_erase
void sub_140aa5ba0(void* self, const char* msg);                      // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                       // ~logic_error
void sub_140ac6080(void* self, const char* msg);                      // exception ctor (const char*), typeinfo *0x140d06aa0
void sub_140ac61e0(void* self);                                       // its dtor
void sub_140ac2970(void* self, const char* msg);                      // exception ctor (const char*), typeinfo *0x140d06a90
void sub_140ac2ad0(void* self);                                       // its dtor
[[noreturn]] void sub_140b99a30(const char* msg);                     // std::__throw_length_error
void sub_140acf650(void* str);                                        // basic_string::_M_dispose
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // basic_string::_M_create
void sub_140ad2440(void* dst, const void* src);                       // basic_string::_M_assign
void* sub_140ad27c0(void* dst, void* src);                            // basic_string(basic_string&&)
int memcmp(const void* a, const void* b, std::size_t n);              // import (thunk 0x1409e1468)
void* memcpy(void* dst, const void* src, std::size_t n);              // import (thunk 0x1409e1470)
void* memmove(void* dst, const void* src, std::size_t n);             // import (thunk 0x1409e1478)

// original code
bool sub_140670220(u8* model, HudEvent* e);                           // keep-predicate
void* sub_14067f670(void* result, void* deque, HudEvent* cur, HudEvent* first, HudEvent* last,
                    HudEvent** node, HudEventIter* end);              // deque erase(first, end)
void* sub_14067ef20(void* result, void* deque, HudEventIter* pos);    // deque erase(pos)
void* sub_1406707a0(u8* model);
void sub_14066fce0(u8* model);
std::uint64_t sub_1406474b0(void* backend, void* name, std::uint64_t handle);
std::uint64_t sub_140645fe0(void* backend, void* name, std::uint64_t handle);
void sub_1403d7940(void* p);
void sub_1404c1210(void* p);
void sub_1404c12a0(RawVector* v);                                     // vector<HudEntry>::~vector
void sub_14056e880(RawVector* v, const u8* entry);                    // vector<HudEntry>::_M_realloc_append
}

namespace {

template <class T>
inline T& F(const void* p, std::uintptr_t off) {
    return GB_FIELD(T, p, off);
}

constexpr std::uint64_t kOverflow = 0x776f6c667265766full;  // "overflow"
constexpr std::uint64_t kRestored = 0x6465726f74736572ull;  // "restored"
constexpr std::uint32_t kClic = 0x63696c63u;                // "clic"
constexpr std::uint32_t kRele = 0x656c6572u;                // "rele"
constexpr std::uint32_t kEase = 0x65736165u;                // "ease"
constexpr std::uint64_t kAaab = 0xaaaaaaaaaaaaaaabull;

// Frees an allocated exception if its constructor throws (cleanup pad).
struct ExcFreeGuard {
    void* e;
    ~ExcFreeGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// Resets the model busy byte (cleanup pads and normal exit).
struct BusyReset {
    u8* m;
    ~BusyReset() { F<u8>(m, 0x58) = 0; }
};

[[noreturn]] void ThrowNotReentrant() {
    void* ex = sub_140af2120(0x10);
    ExcFreeGuard g{ex};
    sub_140aa5ba0(ex, GB_GP(const char, 0x140c96a00));  // "HUD model is not reentrant"
    g.e = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

inline std::uint32_t Dw(const void* p, std::uintptr_t off) { return F<std::uint32_t>(p, off); }

// basic_string move-assignment as inlined in 0x1406707a0.
inline void StrMoveAssign(RawStr* d, RawStr* s) {
    char* dp = d->ptr;
    char* sp = s->ptr;
    char* slocal = s->buf;
    u64 len = s->len;
    if (dp == d->buf) {
        if (slocal != sp) {
            d->ptr = sp;
            d->len = len;
            d->cap = s->cap;
            s->ptr = slocal;
            dp = slocal;
            goto done;
        }
    } else if (slocal != sp) {
        d->ptr = sp;
        u64 oldcap = d->cap;
        d->len = len;
        d->cap = s->cap;
        if (dp != nullptr) {
            s->ptr = dp;
            s->cap = oldcap;
        } else {
            s->ptr = slocal;
            dp = slocal;
        }
        goto done;
    }
    // source uses its local buffer: copy
    if (s == d) {
        dp = sp;
    } else {
        if (len != 0) {
            if (len == 1)
                *dp = s->buf[0];
            else
                memcpy(dp, slocal, len);
            len = s->len;
            dp = d->ptr;
        }
        dp[len] = 0;
        dp = s->ptr;
        d->len = len;
    }
done:
    *dp = 0;
    s->len = 0;
}

// basic_string move-construction as inlined in 0x140670b20 (fast path).
inline void StrMoveConstruct(RawStr* d, RawStr* s) {
    d->ptr = d->buf;
    u64 len;
    if (s->ptr != s->buf) {
        d->ptr = s->ptr;
        d->cap = s->cap;
        len = s->len;
    } else {
        len = s->len;
        std::uint32_t n = static_cast<std::uint32_t>(len + 1);
        if (n != 0) {
            memcpy(d->buf, s->buf, n);
            len = s->len;
        }
    }
    d->len = len;
    s->ptr = s->buf;
    s->buf[0] = 0;
    s->len = 0;
}

// basic_string copy-construction as inlined in 0x140671d10.
inline void StrCopyConstruct(RawStr* d, const RawStr* s) {
    char* p = d->buf;
    d->ptr = p;
    const char* src = s->ptr;
    u64 len = s->len;
    if (len > 0xf) {
        p = sub_140ad2550(d, &len, 0);
        d->ptr = p;
        d->cap = len;
    }
    if (len == 0)
        *p = *src;
    else if (len + 1 != 0)
        memcpy(p, src, len + 1);
    d->len = len;
}

struct StrDisposeGuard {
    void* s;
    ~StrDisposeGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

struct VecGuard {
    RawVector* v;
    ~VecGuard() {
        if (v != nullptr) sub_1404c12a0(v);
    }
};

// std::map<u64, ...>::lower_bound (key at node+0x20).
inline u8* LowerBound(u8* node, u8* header, u64 key) {
    u8* best = header;
    while (node != nullptr) {
        u8* l = F<u8*>(node, 0x10);
        u8* r = F<u8*>(node, 0x18);
        if (F<u64>(node, 0x20) < key) {
            node = r;
        } else {
            best = node;
            node = l;
        }
    }
    return best;
}

inline u64 DequeSize(u8* m, HudEvent* finishCur) {
    i64 finNode = F<i64>(m, 0x120);
    u64 n = static_cast<u64>((finNode - F<i64>(m, 0x100)) >> 3) - 1 + (finNode == 0 ? 1 : 0);
    n = n * 5;
    n += static_cast<u64>((reinterpret_cast<i64>(finishCur) - F<i64>(m, 0x110)) >> 5) * kAaab;
    n += static_cast<u64>((F<i64>(m, 0xf8) - F<i64>(m, 0xe8)) >> 5) * kAaab;
    return n;
}

enum Act { kNext, kErase, kReturn1 };

// Dedupe decision for queued event e against the new event a (same key).
Act Classify(const HudEvent* e, const HudEvent* a) {
    u64 el = e->kind.len;
    u64 al = a->kind.len;
    int c;
    if (el == 5) {
        const char* ep = e->kind.ptr;
        c = 1;
        if (Dw(ep, 0) == kClic && static_cast<u8>(ep[4]) == 0x6b) c = 0;
        if (al == 5) {
            const char* ap = a->kind.ptr;
            if (Dw(ap, 0) == kClic && static_cast<u8>(ap[4]) == 0x6b) {
                if (c == 0) return kReturn1;
                return kNext;
            }
            return c != 1 ? kNext : kErase;
        }
        if (al == 8) {
            u64 av = F<u64>(a->kind.ptr, 0);
            if (av == kOverflow || av == kRestored) return kNext;
        }
        return c == 0 ? kNext : kErase;
    }
    if (el != 8) {
        if (al == 5) {
            c = 1;
            goto click_check;
        }
        if (al != 8) return kErase;
        u64 av = F<u64>(a->kind.ptr, 0);
        if (av == kOverflow || av == kRestored) return kNext;
        return kErase;
    }
    {
        u64 ev = F<u64>(e->kind.ptr, 0);
        if (ev == kOverflow) {
            if (al == 5) {
                c = 2;
                goto click_check;
            }
            if (al != 8) return kNext;
            u64 av = F<u64>(a->kind.ptr, 0);
            if (av == ev) return kErase;
            return av == kRestored ? kErase : kNext;
        }
        if (ev == kRestored) {
            if (al == 5) return kNext;
            if (al != 8) return kNext;
            u64 av = F<u64>(a->kind.ptr, 0);
            if (av == kOverflow) return kErase;
            return av == ev ? kErase : kNext;
        }
        if (al != 5) {
            if (al != 8) return kErase;
            u64 av = F<u64>(a->kind.ptr, 0);
            if (av == kOverflow || av == kRestored) return kNext;
            return kErase;
        }
        c = 1;
    }
click_check : {
    const char* ap = a->kind.ptr;
    if (Dw(ap, 0) == kClic && static_cast<u8>(ap[4]) == 0x6b) return kNext;
    return c != 1 ? kNext : kErase;
}
}

// std::deque<HudEvent>::_M_reallocate_map(1, false) followed by the node
// allocation and construction of _M_push_back_aux.
void PushBackAux(u8* m, HudEvent* a, HudEvent* finishCur) {
    u8* finNode = F<u8*>(m, 0x120);
    u8* startNode = F<u8*>(m, 0x100);
    i64 span = finNode - startNode;
    i64 oldm1 = span >> 3;
    u64 sz = static_cast<u64>(oldm1) - 1 + (finNode == nullptr ? 1 : 0);
    sz = sz * 5;
    sz += static_cast<u64>((reinterpret_cast<i64>(finishCur) - F<i64>(m, 0x110)) >> 5) * kAaab;
    sz += static_cast<u64>((F<i64>(m, 0xf8) - F<i64>(m, 0xe8)) >> 5) * kAaab;
    if (sz == 0x2aaaaaaaaaaaaaaull)
        sub_140b99a30(GB_GP(const char, 0x140c969d0));  // "cannot create std::deque larger than max_size()"
    u8* map = F<u8*>(m, 0xd8);
    u64 mapSize = F<u64>(m, 0xe0);
    if (mapSize - static_cast<u64>((finNode - map) >> 3) <= 1) {
        u64 newNum = static_cast<u64>(oldm1) + 2;
        i64 bytes = (finNode + 8) - startNode;
        u8* nstart;
        if (newNum * 2 < mapSize) {
            nstart = map + ((mapSize - newNum) >> 1) * 8;
            if (nstart < startNode) {
                if (bytes > 8)
                    nstart = static_cast<u8*>(memmove(nstart, startNode, static_cast<u64>(bytes)));
                else if (bytes == 8)
                    F<u64>(nstart, 0) = F<u64>(startNode, 0);
            } else {
                u8* dst = nstart + static_cast<u64>(span + 8) + static_cast<u64>(bytes) * 0x1fffffffffffffffull;
                if (bytes > 8)
                    memmove(dst, startNode, static_cast<u64>(bytes));
                else if (bytes == 8)
                    F<u64>(dst, 0) = F<u64>(startNode, 0);
            }
        } else {
            u64 grow = mapSize != 0 ? mapSize : 1;
            u64 base = mapSize + grow;
            u64 newSize = base + 2;
            u8* newMap = static_cast<u8*>(sub_140af2030(newSize * 8));
            nstart = newMap + ((base - static_cast<u64>(oldm1)) >> 1) * 8;
            if (bytes > 8)
                nstart = static_cast<u8*>(memmove(nstart, startNode, static_cast<u64>(bytes)));
            else if (bytes == 8)
                F<u64>(nstart, 0) = F<u64>(startNode, 0);
            sub_140af1ff0(map, mapSize * 8);
            F<u8*>(m, 0xd8) = newMap;
            F<u64>(m, 0xe0) = newSize;
        }
        u8* first = F<u8*>(nstart, 0);
        finNode = nstart + span;
        F<u8*>(m, 0x100) = nstart;
        F<u8*>(m, 0x120) = finNode;
        F<u8*>(m, 0xf0) = first;
        F<u8*>(m, 0xf8) = first + 0x1e0;
        u8* ff = F<u8*>(finNode, 0);
        F<u8*>(m, 0x110) = ff;
        F<u8*>(m, 0x118) = ff + 0x1e0;
    }
    F<void*>(finNode, 8) = sub_140af2030(0x1e0);
    HudEvent* d = F<HudEvent*>(m, 0x108);
    sub_140ad27c0(&d->name, &a->name);
    sub_140ad27c0(&d->kind, &a->kind);
    u64 v50 = a->value_50, v58 = a->value_58;
    u64 k40 = a->key, v48 = a->value_48;
    u8* fn = F<u8*>(m, 0x120);
    d->key = k40;
    d->value_48 = v48;
    u8* nf = F<u8*>(fn, 8);
    d->value_50 = v50;
    d->value_58 = v58;
    F<u8*>(m, 0x120) = fn + 8;
    F<u8*>(m, 0x110) = nf;
    F<u8*>(m, 0x118) = nf + 0x1e0;
    F<u8*>(m, 0x108) = nf;
}

}  // namespace

namespace gt::testharness {

// 0x1406707a0: erase every queued event the keep-predicate rejects.
void* HudModel_PruneEvents(u8* m) {
    HudEvent** finNode = F<HudEvent**>(m, 0x120);
    HudEvent* last = F<HudEvent*>(m, 0x108);
    HudEvent* cur = F<HudEvent*>(m, 0xe8);
    HudEvent** node = F<HudEvent**>(m, 0x100);
    if (cur != last) {
        HudEvent* nodeEnd = F<HudEvent*>(m, 0xf8);
        for (;;) {
            if (!sub_140670220(m, cur)) break;
            ++cur;
            if (cur == nodeEnd) {
                cur = node[1];
                ++node;
                if (cur == last) goto done;
                nodeEnd = cur + 5;
                continue;
            }
            if (cur == last) goto done;
        }
        if (cur != last) {
            HudEvent* first = cur + 1;
            HudEvent** fnode = node;
            HudEvent* fend = nodeEnd;
            if (first == nodeEnd) {
                first = node[1];
                fnode = node + 1;
                fend = first + 5;
            }
            for (;;) {
                if (first == last) goto done;
                if (sub_140670220(m, first)) {
                    StrMoveAssign(&cur->name, &first->name);
                    StrMoveAssign(&cur->kind, &first->kind);
                    cur->key = first->key;
                    cur->value_48 = first->value_48;
                    cur->value_50 = first->value_50;
                    cur->value_58 = first->value_58;
                    ++cur;
                    if (cur == nodeEnd) {
                        cur = node[1];
                        ++node;
                        nodeEnd = cur + 5;
                    }
                }
                ++first;
                if (first == fend) {
                    first = fnode[1];
                    if (first == last) goto done;
                    ++fnode;
                    fend = first + 5;
                }
            }
        }
    }
done:
    HudEventIter endIt;
    HudEvent* ff = *finNode;
    endIt.cur = last;
    endIt.first = ff;
    endIt.last = ff + 5;
    endIt.node = finNode;
    alignas(16) u8 tmp[32];
    HudEvent* nf = *node;
    return sub_14067f670(tmp, m + 0xd8, cur, nf, nf + 5, node, &endIt);
}

// 0x140670b20: queue event a (moved from).
std::uint32_t HudModel_QueueEvent(u8* m, HudEvent* a) {
    sub_1406707a0(m);
    HudEvent* it = F<HudEvent*>(m, 0xe8);
    HudEvent* fin = F<HudEvent*>(m, 0x108);
    HudEvent* nodeEnd = F<HudEvent*>(m, 0xf8);
    HudEvent** node = F<HudEvent**>(m, 0x100);
    if (it != fin) {
        for (;;) {
            if (it->key == a->key) {
                Act act = Classify(it, a);
                if (act == kReturn1) return 1;
                if (act == kErase) {
                    HudEventIter pos{it, *node, *node + 5, node};
                    HudEventIter res;
                    sub_14067ef20(&res, m + 0xd8, &pos);
                    it = res.cur;
                    nodeEnd = res.last;
                    fin = F<HudEvent*>(m, 0x108);
                    node = res.node;
                    if (fin != it) continue;
                    break;
                }
            }
            ++it;
            if (it == nodeEnd) {
                it = node[1];
                ++node;
                nodeEnd = it + 5;
            }
            if (fin == it) break;
        }
    }
    HudEvent* scan = F<HudEvent*>(m, 0xe8);
    HudEvent* scanEnd = F<HudEvent*>(m, 0xf8);
    HudEvent** scanNode = F<HudEvent**>(m, 0x100);
    if (DequeSize(m, it) >= F<u64>(m, 0x70)) {
        if (a->kind.len != 7) return 0;
        const char* k = a->kind.ptr;
        if (Dw(k, 0) != kRele || Dw(k, 3) != kEase) return 0;
        // find the oldest event that is not a "release"
        if (scan == it) return 0;
        for (;;) {
            if (scan->kind.len == 7) {
                const char* sk = scan->kind.ptr;
                if (Dw(sk, 0) == kRele && Dw(sk, 3) == kEase) {
                    ++scan;
                    if (scan == scanEnd) {
                        scan = scanNode[1];
                        if (scan == it) return 0;
                        ++scanNode;
                        scanEnd = scan + 5;
                        continue;
                    }
                    if (scan == it) return 0;
                    continue;
                }
            }
            break;
        }
        if (scan == it) return 0;
        HudEventIter pos{scan, *scanNode, *scanNode + 5, scanNode};
        HudEventIter res;
        sub_14067ef20(&res, m + 0xd8, &pos);
    }
    HudEvent* d = F<HudEvent*>(m, 0x108);
    if (d == F<HudEvent*>(m, 0x118) - 1) {
        PushBackAux(m, a, d);
        return 1;
    }
    StrMoveConstruct(&d->name, &a->name);
    StrMoveConstruct(&d->kind, &a->kind);
    u64 v50 = a->value_50, v58 = a->value_58;
    u64 k40 = a->key, v48 = a->value_48;
    d->key = k40;
    d->value_48 = v48;
    d->value_50 = v50;
    d->value_58 = v58;
    F<HudEvent*>(m, 0x108) = d + 1;
    return 1;
}

// 0x140671620: copy of the backend shared_ptr (model+0x10).
RawSharedPtr* HudModel_GetBackend(RawSharedPtr* out, u8** holder) {
    u8* m = *holder;
    if (F<u8>(m, 0x58) != 0) ThrowNotReentrant();
    RawSharedPtr sp = F<RawSharedPtr>(m, 0x10);
    *out = sp;
    if (sp.ctrl != nullptr) {
        std::int32_t old = __atomic_fetch_add(reinterpret_cast<std::int32_t*>(sp.ctrl + 8), 1, __ATOMIC_ACQ_REL);
        if (old == 0x7fffffff) __builtin_trap();
    }
    return out;
}

// 0x1406716b0: advance the HUD clock.
u8* HudModel_SetClock(u8** holder, i64 t) {
    u8* m = *holder;
    if (F<u8>(m, 0x58) != 0) ThrowNotReentrant();
    if (t >= 0 && static_cast<u64>(t) >= F<u64>(m, 0x50)) {
        F<i64>(m, 0x50) = t;
        return m;
    }
    void* ex = sub_140af2120(0x10);
    ExcFreeGuard g{ex};
    sub_140ac6080(ex, GB_GP(const char, 0x140c96a20));  // "HUD clock decreased or overflowed"
    g.e = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// 0x140671750: copy the entry with (key, name) to out; true when found.
std::uint32_t HudModel_GetEntry(u8** holder, RawStr* name, u64 key, u8* out) {
    u8* m = *holder;
    std::uint32_t r = F<u8>(m, 0x58);
    if (static_cast<u8>(r) != 0) ThrowNotReentrant();
    F<u8>(m, 0x58) = 1;
    BusyReset br{m};
    sub_14066fce0(m);
    u8* mm = *holder;
    u8* root = F<u8*>(mm, 0x30);
    u8* header = mm + 0x28;
    if (root == nullptr) return r;
    u8* n = LowerBound(root, header, key);
    if (header == n || key < F<u64>(n, 0x20)) return r;
    u64 len = F<u64>(n, 0x58);
    if (len != name->len) return r;
    if (len != 0 && memcmp(F<void*>(n, 0x50), name->ptr, len) != 0) return r;
    F<u64>(out, 0x00) = F<u64>(n, 0x28);
    F<u64>(out, 0x08) = F<u64>(n, 0x30);
    F<u64>(out, 0x10) = F<u64>(n, 0x38);
    F<u64>(out, 0x18) = F<u64>(n, 0x40);
    F<u64>(out, 0x20) = F<u64>(n, 0x48);
    sub_140ad2440(out + 0x28, n + 0x50);
    F<std::uint32_t>(out, 0x48) = F<std::uint32_t>(n, 0x70);
    F<u64>(out, 0x50) = F<u64>(n, 0x78);
    F<std::uint32_t>(out, 0x58) = F<std::uint32_t>(n, 0x80);
    sub_140ad2440(out + 0x60, n + 0x88);
    F<std::uint32_t>(out, 0x80) = F<std::uint32_t>(n, 0xa8);
    sub_140ad2440(out + 0x88, n + 0xb0);
    sub_140ad2440(out + 0xa8, n + 0xd0);
    sub_140ad2440(out + 0xc8, n + 0xf0);
    std::uint32_t v110 = F<std::uint32_t>(n, 0x110);
    u64 v118 = F<u64>(n, 0x118);
    r = 1;
    F<std::uint32_t>(out, 0xe8) = v110;
    std::uint32_t v120 = F<std::uint32_t>(n, 0x120);
    F<u64>(out, 0xf0) = v118;
    F<std::uint32_t>(out, 0xf8) = v120;
    F<u8>(out, 0xfc) = F<u8>(n, 0x124);
    F<u8>(out, 0xfd) = F<u8>(n, 0x125);
    F<u8>(out, 0x100) = F<u8>(n, 0x128);
    return r;
}

// 0x140671950: remove the entry with (key, name); true when found.
std::uint32_t HudModel_RemoveEntry(u8** holder, RawStr* name, u64 key) {
    u8* m = *holder;
    std::uint32_t r = F<u8>(m, 0x58);
    if (static_cast<u8>(r) != 0) ThrowNotReentrant();
    F<u8>(m, 0x58) = 1;
    BusyReset br{m};
    sub_14066fce0(m);
    u8* mm = *holder;
    u8* root = F<u8*>(mm, 0x30);
    if (root == nullptr) return r;
    u8* header = mm + 0x28;
    u8* n = LowerBound(root, header, key);
    if (header == n || key < F<u64>(n, 0x20)) return r;
    u64 len = F<u64>(n, 0x58);
    if (len != name->len) return r;
    if (len != 0 && memcmp(F<void*>(n, 0x50), name->ptr, len) != 0) return r;
    i64 rev = F<i64>(mm, 0x2c0);
    if (rev == 0x7fffffffffffffffll) {
        void* ex = sub_140af2120(0x10);
        ExcFreeGuard g{ex};
        sub_140ac2970(ex, GB_GP(const char, 0x140c96a42));  // "UI revision exhausted"
        g.e = nullptr;
        sub_140af2760(ex, GB_G(void*, 0x140d06a90), reinterpret_cast<void*>(&sub_140ac2ad0));
    }
    F<i64>(mm, 0x2c0) = rev + 1;
    u8* e = LowerBound(root, header, key);
    if (header != e && !(key < F<u64>(e, 0x20))) {
        u64 handle = F<u64>(e, 0x130);
        if (handle != 0) {
            void* backend = F<void*>(mm, 0x10);
            if (backend != nullptr) {
                if (F<std::uint32_t>(e, 0x70) != 0)
                    sub_1406474b0(backend, e + 0x50, handle);
                else
                    sub_140645fe0(backend, e + 0x50, handle);
                F<u64>(e, 0x130) = 0;
            }
        }
        u8* sroot = F<u8*>(mm, 0x138);
        if (sroot != nullptr) {
            u8* sh = mm + 0x130;
            u8* s = LowerBound(sroot, sh, key);
            if (sh != s && !(key < F<u64>(s, 0x20))) {
                void* x = sub_140aec890(s, sh);
                sub_140af1ff0(x, 0x28);
                F<u64>(mm, 0x150) -= 1;
            }
        }
        u8* proot = F<u8*>(mm, 0x88);
        if (proot != nullptr) {
            u8* ph = mm + 0x80;
            u8* p = LowerBound(proot, ph, key);
            if (p != ph && !(key < F<u64>(p, 0x20))) {
                u8* x = static_cast<u8*>(sub_140aec890(p, ph));
                sub_1403d7940(x + 0x60);
                if (F<u8*>(x, 0x40) != x + 0x50) sub_140af1ff0(F<u8*>(x, 0x40), F<u64>(x, 0x50) + 1);
                sub_140af1ff0(x, 0x1c0);
                F<u64>(mm, 0xa0) -= 1;
            }
        }
        u8* x = static_cast<u8*>(sub_140aec890(e, header));
        if (F<u8*>(x, 0x160) != x + 0x170) sub_140af1ff0(F<u8*>(x, 0x160), F<u64>(x, 0x170) + 1);
        if (F<u8*>(x, 0x140) != x + 0x150) sub_140af1ff0(F<u8*>(x, 0x140), F<u64>(x, 0x150) + 1);
        sub_1404c1210(x + 0x70);
        if (F<u8*>(x, 0x50) != x + 0x60) sub_140af1ff0(F<u8*>(x, 0x50), F<u64>(x, 0x60) + 1);
        sub_140af1ff0(x, 0x1a8);
        F<u64>(mm, 0x48) -= 1;
        mm = *holder;
    }
    sub_1406707a0(mm);
    return 1;
}

// 0x140671d10: snapshot of every entry (std::vector<HudEntry>, 0x108-byte elements).
RawVector* HudModel_ListEntries(RawVector* out, u8** holder) {
    u8* m = *holder;
    if (F<u8>(m, 0x58) != 0) ThrowNotReentrant();
    F<u8>(m, 0x58) = 1;
    BusyReset br{m};
    sub_14066fce0(m);
    out->cap = nullptr;
    out->begin = nullptr;
    out->end = nullptr;
    VecGuard vg{out};
    u8* mm = *holder;
    u8* it = F<u8*>(mm, 0x38);
    u8* header = mm + 0x28;
    while (it != header) {
        u8* d = out->end;
        if (out->cap == d) {
            sub_14056e880(out, it + 0x28);
        } else {
            F<u64>(d, 0x00) = F<u64>(it, 0x28);
            F<u64>(d, 0x08) = F<u64>(it, 0x30);
            F<u64>(d, 0x10) = F<u64>(it, 0x38);
            F<u64>(d, 0x18) = F<u64>(it, 0x40);
            F<u64>(d, 0x20) = F<u64>(it, 0x48);
            StrCopyConstruct(reinterpret_cast<RawStr*>(d + 0x28), reinterpret_cast<RawStr*>(it + 0x50));
            StrDisposeGuard g1{d + 0x28};
            F<std::uint32_t>(d, 0x48) = F<std::uint32_t>(it, 0x70);
            F<u64>(d, 0x50) = F<u64>(it, 0x78);
            F<std::uint32_t>(d, 0x58) = F<std::uint32_t>(it, 0x80);
            StrCopyConstruct(reinterpret_cast<RawStr*>(d + 0x60), reinterpret_cast<RawStr*>(it + 0x88));
            StrDisposeGuard g2{d + 0x60};
            F<std::uint32_t>(d, 0x80) = F<std::uint32_t>(it, 0xa8);
            StrCopyConstruct(reinterpret_cast<RawStr*>(d + 0x88), reinterpret_cast<RawStr*>(it + 0xb0));
            StrDisposeGuard g3{d + 0x88};
            StrCopyConstruct(reinterpret_cast<RawStr*>(d + 0xa8), reinterpret_cast<RawStr*>(it + 0xd0));
            StrDisposeGuard g4{d + 0xa8};
            StrCopyConstruct(reinterpret_cast<RawStr*>(d + 0xc8), reinterpret_cast<RawStr*>(it + 0xf0));
            g4.s = nullptr;
            g3.s = nullptr;
            g2.s = nullptr;
            g1.s = nullptr;
            F<std::uint32_t>(d, 0xe8) = F<std::uint32_t>(it, 0x110);
            F<u64>(d, 0xf0) = F<u64>(it, 0x118);
            F<std::uint32_t>(d, 0xf8) = F<std::uint32_t>(it, 0x120);
            F<std::uint16_t>(d, 0xfc) = F<std::uint16_t>(it, 0x124);
            F<u8>(d, 0x100) = F<u8>(it, 0x128);
            out->end = d + 0x108;
        }
        it = static_cast<u8*>(sub_140aec260(it));
    }
    vg.v = nullptr;
    return out;
}

}  // namespace gt::testharness

GB_HOOK(0x1406707a0, gt::testharness::HudModel_PruneEvents)
GB_HOOK(0x140670b20, gt::testharness::HudModel_QueueEvent)
GB_HOOK(0x140671620, gt::testharness::HudModel_GetBackend)
GB_HOOK(0x1406716b0, gt::testharness::HudModel_SetClock)
GB_HOOK(0x140671750, gt::testharness::HudModel_GetEntry)
GB_HOOK(0x140671950, gt::testharness::HudModel_RemoveEntry)
GB_HOOK(0x140671d10, gt::testharness::HudModel_ListEntries)
