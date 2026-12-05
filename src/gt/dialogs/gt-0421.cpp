// gt-0421 (batches.json index 420): DialogModel helpers (GenericDialog / Lua
// dialog UI) and the std containers they instantiate.
//
//   0x1406b7390  DialogModel: prune entries whose image refs went stale
//   0x1406b7a70  DialogModel: remove entry (id, name)
//   0x1406b7d30  DialogModel: set image asset owner
//   0x1406b8510  DialogModel: set font owner
//   0x1406bc340/0x1406bc350  empty functions
//   0x1406bc360/0x1406bc370  operator delete(p, 0x18) thunks
//   0x1406bc380  std::map<std::string,...>::_M_get_insert_unique_pos
//   0x1406bc4d0  std::move_backward(range -> deque<Elem78>::iterator)
//   0x1406bc8a0  std::move(range -> deque<Elem78>::iterator)
//   0x1406bcc80  custom dialog: substitute primitive arguments (lambda)
//   0x1406bd5e0  DialogModel: copy pending snapshot if its predicate holds
//   0x1406bda60  DialogModel: look up entry by id and forward to 0x1406b3a80
//   0x1406bedb0/0x1406bfc80/0x1406c01b0  std::_Rb_tree::_M_erase instances
//   0x1406c0490  DialogModel: count entries (by name)
//   0x1406c05a0  std::map<std::string,...>::find
//
// Translated from the original machine code (Hex-Rays cross-checked against
// out/cache/text.dis).  Layouts: include_pending/batch_420_types.hpp.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_420_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t n);                    // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // std::logic_error::~logic_error()
void sub_140ac6080(void* e, const char* what);                    // std::invalid_argument::invalid_argument(const char*)
void sub_140ac61e0(void* e);                                      // std::invalid_argument::~invalid_argument()
void sub_140aa9170(void* e, const char* what);                    // std::length_error::length_error(const char*)
void sub_140aa92d0(void* e);                                      // std::length_error::~length_error()
void sub_140ad2440(void* dst, const void* src);                   // basic_string::_M_assign
void sub_140acf650(void* str);                                    // basic_string::_M_dispose
void sub_1400883a0(void* str, const char* src, std::uint64_t len);  // basic_string::_M_construct<true>
void* sub_140af2030(std::uint64_t n);                             // operator new(size_t)
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void* sub_140aec890(void* node, void* header);                    // _Rb_tree_rebalance_for_erase
void sub_140077ce0(void* ctrl);                                   // _Sp_counted_base::_M_release_last_use_cold
void sub_1400057b0(void* ctrl);                                   // _Sp_counted_base::_M_release
int b420_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");
void* b420_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");

// original code
void sub_140645fe0(void* owner, void* key, std::uint64_t handle);
void sub_1406474b0(void* owner, void* key, std::uint64_t handle);
bool sub_140646770(void* owner, void* key, std::uint64_t handle, std::int32_t* out, void* state);
bool sub_140647f20(void* owner, void* key, std::uint64_t handle, void* unused, void* state);
void* sub_140648050(void* result, void* owner);                   // returns a 0x78-byte state by value
void* sub_1406c2f30(void* map, const void* key, std::uint64_t len);  // std::map<string,...>::find
void sub_1402bbac0(void* vec);                                    // vector<DialogPrimitive>::~vector
void sub_1402c3ec0(void* rec);                                    // snapshot record (0x68) destructor
std::uint64_t sub_1406b3a80(void* model, void* entry_value);
}

namespace gt::dialogs {

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

template <typename T>
inline T& F(const void* base, std::uint64_t off) {
    return GB_FIELD(T, base, off);
}
inline u8* P(const void* base, std::uint64_t off) {
    return GB_FIELD(u8*, base, off);
}
inline u64 L64(const void* p) {
    u64 v;
    __builtin_memcpy(&v, p, 8);
    return v;
}
inline u32 L32(const void* p) {
    u32 v;
    __builtin_memcpy(&v, p, 4);
    return v;
}

// std::string::_M_dispose (inline form): string object at base+off.
inline void DStr(void* base, std::uint64_t off) {
    u8* s = static_cast<u8*>(base) + off;
    u8* p = F<u8*>(s, 0);
    if (p != s + 0x10) sub_140af1ff0(p, F<u64>(s, 0x10) + 1);
}

// std::shared_ptr control block release (inlined _M_release).
inline void SpRelease(u8* cb) {
    if (F<u64>(cb, 8) == 0x100000001ull) {
        F<u64>(cb, 8) = 0;
        GB_VCALL(void(void*), cb, 0x10)(cb);
        GB_VCALL(void(void*), cb, 0x18)(cb);
    } else if (__atomic_sub_fetch(&F<std::int32_t>(cb, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(cb);
    }
}

// DialogPrimitive destructor (element 0x220).
inline void DestroyPrimitive(u8* e) {
    u8* v = P(e, 0x1b8);
    if (v != nullptr) sub_140af1ff0(v, static_cast<u64>(P(e, 0x1c8) - v));
    u8* cb = P(e, 0x1b0);
    if (cb != nullptr) SpRelease(cb);
    DStr(e, 0x180);
    DStr(e, 0x160);
    DStr(e, 0x130);
    DStr(e, 0x108);
    DStr(e, 0xd0);
    DStr(e, 0x60);
    DStr(e, 0x40);
    DStr(e, 0x20);
    DStr(e, 0x00);
}

// vector<DialogPrimitive> destructor (inline form), vector at base+off.
inline void DestroyPrimitiveVec(u8* base, std::uint64_t off) {
    u8* e = P(base, off + 8);
    u8* b = P(base, off);
    if (e != b) {
        do {
            DestroyPrimitive(b);
            b += gt::b420::kPrimitiveSize;
        } while (e != b);
        b = P(base, off);
    }
    if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(P(base, off + 0x10) - b));
}

// Destroy the members of an unlinked DialogEntry node and free it.  When
// `call_vec_dtor` is set the two primitive vectors go through the original
// out-of-line vector destructor 0x1402bbac0 (as 0x1406b7a70 does).
inline void DestroyEntryNode(u8* n, bool call_vec_dtor) {
    u8* v = P(n, 0x170);
    if (v != nullptr) sub_140af1ff0(v, static_cast<u64>(P(n, 0x180) - v));
    if (call_vec_dtor) {
        sub_1402bbac0(n + 0x158);
    } else {
        DestroyPrimitiveVec(n, 0x158);
    }
    DStr(n, 0xf8);
    DStr(n, 0xd8);
    if (call_vec_dtor) {
        sub_1402bbac0(n + 0x80);
    } else {
        DestroyPrimitiveVec(n, 0x80);
    }
    DStr(n, 0x58);
    DStr(n, 0x38);
    sub_140af1ff0(n, gt::b420::kNodeSize190);
}

// Erase a (found) node of the string map at model+0x30.
inline void EraseCommandNode(u8* model, u8* node) {
    u8* n = static_cast<u8*>(sub_140aec890(node, model + 0x38));
    DStr(n, 0x20);
    sub_140af1ff0(n, 0x48);
    F<u64>(model, 0x58) -= 1;
}

// libstdc++ basic_string::compare result (memcmp on the common prefix, then
// the clamped length difference).
inline int StrCompare(const void* a, u64 alen, const void* b, u64 blen) {
    u64 n = blen <= alen ? blen : alen;
    if (n != 0) {
        int r = b420_memcmp(a, b, n);
        if (r != 0) return r;
    }
    i64 d = static_cast<i64>(alen - blen);
    if (d > 0x7fffffff) return 0x7fffffff;
    if (d < -0x80000000ll) return -0x7fffffff - 1;
    return static_cast<int>(d);
}

// Inlined std::map<std::string, ...>::find on model+0x30 (key at node+0x20).
inline u8* FindCommandInline(u8* model, const u8* key, u64 klen) {
    u8* header = model + 0x38;
    u8* x = P(model, 0x40);
    if (x == nullptr) return header;
    u8* y = header;
    while (x != nullptr) {
        if (StrCompare(P(x, 0x20), F<u64>(x, 0x28), key, klen) >= 0) {
            y = x;
            x = P(x, 0x10);
        } else {
            x = P(x, 0x18);
        }
    }
    if (y == header) return header;
    if (StrCompare(key, klen, P(y, 0x20), F<u64>(y, 0x28)) < 0) return header;
    return y;
}

struct ExcGuard420 {
    void* obj;
    ~ExcGuard420() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

[[noreturn]] __attribute__((noinline)) void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcGuard420 g{e};
        sub_140aa5ba0(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] __attribute__((noinline)) void ThrowInvalidArgument(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcGuard420 g{e};
        sub_140ac6080(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] __attribute__((noinline)) void ThrowLengthError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcGuard420 g{e};
        sub_140aa9170(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a50), reinterpret_cast<void*>(&sub_140aa92d0));
}

[[noreturn]] inline void ThrowNotReentrant() {
    ThrowLogicError(GB_GP(const char, 0x140c9a1fb));  // "dialog model is not reentrant"
}

// Landing pads of the DialogModel entry points clear the reentrancy flag
// before resuming the unwind; the normal paths clear it right before return.
struct ReentryGuard {
    u8* model;
    ~ReentryGuard() { F<u8>(model, 0x140) = 0; }
};

// Detach every image reference of an entry from the image owner at
// model+0xf8 (release for refs with the bool set, remove otherwise), then
// clear the reference vector.  Exceptions from the release are swallowed.
inline void DetachImageRefs(u8* model, u8* node) {
    void* owner = P(model, 0xf8);
    if (owner == nullptr) {
        F<u8*>(node, 0x178) = P(node, 0x170);
        return;
    }
    u8* b = P(node, 0x170);
    u8* e = P(node, 0x178);
    if (b != e) {
        for (;;) {
            u64 h = F<u64>(b, 0x08);
            if (F<u8>(b, 0x10) != 0) {
                try {
                    sub_140645fe0(owner, node + 0x38, h);
                } catch (...) {
                }
            } else {
                sub_1406474b0(owner, node + 0x38, h);
            }
            b += 0x18;
            if (e == b) break;
            owner = P(model, 0xf8);
        }
    }
    u8* nb = P(node, 0x170);
    if (nb != P(node, 0x178)) F<u8*>(node, 0x178) = nb;
}

// std::string move assignment (inline libstdc++ form), objects at d / s.
inline void StrMoveAssign(u8* d, u8* s) {
    u8* dptr = F<u8*>(d, 0);
    u8* sptr = F<u8*>(s, 0);
    u64 slen = F<u64>(s, 8);
    u8* p;
    if (dptr == d + 0x10) {
        if (s + 0x10 != sptr) {
            F<u8*>(d, 0) = sptr;
            F<u64>(d, 8) = slen;
            F<u64>(d, 0x10) = F<u64>(s, 0x10);
            F<u8*>(s, 0) = s + 0x10;
            p = s + 0x10;
            goto done;
        }
    } else if (s + 0x10 != sptr) {
        F<u8*>(d, 0) = sptr;
        u64 oldcap = F<u64>(d, 0x10);
        F<u64>(d, 8) = slen;
        F<u64>(d, 0x10) = F<u64>(s, 0x10);
        if (dptr != nullptr) {
            F<u8*>(s, 0) = dptr;
            F<u64>(s, 0x10) = oldcap;
            p = dptr;
        } else {
            F<u8*>(s, 0) = s + 0x10;
            p = s + 0x10;
        }
        goto done;
    }
    if (d == s) {
        p = sptr;
    } else {
        if (slen != 0) {
            if (slen == 1) {
                *dptr = *sptr;
            } else {
                b420_memcpy(dptr, sptr, slen);
            }
            slen = F<u64>(s, 8);
            dptr = F<u8*>(d, 0);
        }
        dptr[slen] = 0;
        p = F<u8*>(s, 0);
        F<u64>(d, 8) = slen;
    }
done:
    *p = 0;
    F<u64>(s, 8) = 0;
}

using FnManager = bool (*)(void* dst, const void* src, int op);

// std::function move assignment: function(std::move(s)).swap(d).
inline void FunctionMoveAssign(u8* d, u8* s) {
    FnManager mgr = F<FnManager>(s, 0x10);
    u64 inv = F<u64>(s, 0x18);
    alignas(16) u64 tmp[2] = {0, 0};
    if (mgr != nullptr) {
        tmp[0] = F<u64>(s, 0);
        tmp[1] = F<u64>(s, 8);
        F<u64>(s, 0x10) = 0;
        F<u64>(s, 0x18) = 0;
    }
    u64 n0 = tmp[0];
    u64 n1 = tmp[1];
    tmp[0] = F<u64>(d, 0);
    tmp[1] = F<u64>(d, 8);
    FnManager old = F<FnManager>(d, 0x10);
    F<u64>(d, 0) = n0;
    F<u64>(d, 8) = n1;
    F<FnManager>(d, 0x10) = mgr;
    F<u64>(d, 0x18) = inv;
    if (old != nullptr) old(tmp, tmp, 3);
}

// Deque element (0x78) move assignment.
inline void Elem78MoveAssign(u8* d, u8* s) {
    F<u64>(d, 0) = F<u64>(s, 0);
    F<u64>(d, 8) = F<u64>(s, 8);
    StrMoveAssign(d + 0x10, s + 0x10);
    StrMoveAssign(d + 0x30, s + 0x30);
    FunctionMoveAssign(d + 0x50, s + 0x50);
    F<u64>(d, 0x70) = F<u64>(s, 0x70);
}

inline i64 Elems78(i64 bytes) {
    return static_cast<i64>(0xeeeeeeeeeeeeeeefull * static_cast<u64>(bytes >> 3));
}

}  // namespace

// 0x1406b7390: drop every entry whose image references no longer match the
// state of the image owner (model+0xf8), detaching its images first.
void DialogModel_PruneStaleImages(u8* model) {
    u8* header = model + 0x08;
    u8* it = P(model, 0x18);
    if (it == header) return;
    while (it != header) {
        u8* b = P(it, 0x170);
        if (P(it, 0x178) == b) {
            it = static_cast<u8*>(sub_140aec260(it));
            continue;
        }
        void* owner = P(model, 0xf8);
        u8* next;
        if (owner == nullptr) {
            next = static_cast<u8*>(sub_140aec260(it));
            F<u8*>(it, 0x178) = b;
        } else {
            if (F<u64>(it, 0x188) != 0) {
                alignas(16) u8 state[0x78];
                sub_140648050(state, owner);
                if (F<u64>(state, 0x70) == F<u64>(it, 0x188)) {
                    bool stale = false;
                    u8* e = P(it, 0x178);
                    for (u8* r = P(it, 0x170); r != e; r += 0x18) {
                        void* o = P(model, 0xf8);
                        u64 h = F<u64>(r, 0x08);
                        if (F<u8>(r, 0x10) != 0) {
                            std::int32_t out;
                            if (!sub_140646770(o, it + 0x38, h, &out, state)) {
                                stale = true;
                                break;
                            }
                        } else if (!sub_140647f20(o, it + 0x38, h, nullptr, state)) {
                            stale = true;
                            break;
                        }
                    }
                    if (!stale) {
                        it = static_cast<u8*>(sub_140aec260(it));
                        continue;
                    }
                }
                next = static_cast<u8*>(sub_140aec260(it));
                if (P(model, 0xf8) == nullptr) {
                    if (P(it, 0x170) != P(it, 0x178)) F<u8*>(it, 0x178) = P(it, 0x170);
                } else if (P(it, 0x170) != P(it, 0x178)) {
                    DetachImageRefs(model, it);
                }
            } else {
                next = static_cast<u8*>(sub_140aec260(it));
                DetachImageRefs(model, it);
            }
        }
        u8* cmd = static_cast<u8*>(sub_1406c2f30(model + 0x30, P(it, 0x58), F<u64>(it, 0x60)));
        if (cmd != model + 0x38) EraseCommandNode(model, cmd);
        u8* n = static_cast<u8*>(sub_140aec890(it, header));
        DestroyEntryNode(n, false);
        F<u64>(model, 0x28) -= 1;
        it = next;
    }
}

// 0x1406b7a70: remove the entry with this id if its name matches.
std::uint32_t DialogModel_RemoveEntry(u8** self, const u8* name, u64 id) {
    u8* model = *self;
    u32 removed = F<u8>(model, 0x140);
    if (removed != 0) ThrowNotReentrant();
    F<u8>(model, 0x140) = 1;
    ReentryGuard guard{model};
    DialogModel_PruneStaleImages(model);
    u8* x = P(model, 0x10);
    if (x == nullptr) return removed;
    u8* header = model + 0x08;
    u8* y = header;
    while (x != nullptr) {
        if (F<u64>(x, 0x20) < id) {
            x = P(x, 0x18);
        } else {
            y = x;
            x = P(x, 0x10);
        }
    }
    if (header == y || id < F<u64>(y, 0x20)) return removed;
    u64 len = F<u64>(y, 0x40);
    if (len != F<u64>(name, 8)) return removed;
    if (len != 0 && b420_memcmp(P(y, 0x38), F<const u8*>(name, 0), len) != 0) return removed;
    DetachImageRefs(model, y);
    u8* cmd = static_cast<u8*>(sub_1406c2f30(model + 0x30, P(y, 0x58), F<u64>(y, 0x60)));
    if (cmd != model + 0x38) EraseCommandNode(model, cmd);
    u8* n = static_cast<u8*>(sub_140aec890(y, header));
    removed = 1;
    DestroyEntryNode(n, true);
    F<u64>(model, 0x28) -= 1;
    return removed;
}

namespace {

// Shared body of 0x1406b7d30 / 0x1406b8510: unlink an entry node, detaching
// its images and erasing its command registration.
inline void RemoveEntryNode(u8* model, u8* node) {
    DetachImageRefs(model, node);
    u8* cmd = FindCommandInline(model, P(node, 0x58), F<u64>(node, 0x60));
    if (cmd != model + 0x38) EraseCommandNode(model, cmd);
    u8* n = static_cast<u8*>(sub_140aec890(node, model + 0x08));
    DestroyEntryNode(n, false);
    F<u64>(model, 0x28) -= 1;
}

// Common prologue of the owner setters: when an image owner is set and some
// entry has image refs, the owner state is computed (result unused).
inline void ProbeImageOwner(u8* model) {
    u8* header = model + 0x08;
    void* owner = P(model, 0xf8);
    if (owner == nullptr) return;
    u8* it = P(model, 0x18);
    if (it == header) return;
    while (P(it, 0x178) == P(it, 0x170)) {
        it = static_cast<u8*>(sub_140aec260(it));
        if (it == header) return;
    }
    alignas(16) u8 state[0x78];
    sub_140648050(state, owner);
}

inline void MoveAssignSharedPtr(u8* model, std::uint64_t off, u64* src) {
    u64 p = src[0];
    u64 c = src[1];
    src[0] = 0;
    src[1] = 0;
    u8* old = P(model, off + 8);
    F<u64>(model, off) = p;
    F<u64>(model, off + 8) = c;
    if (old != nullptr) sub_1400057b0(old);
}

inline bool AnyFontRef(u8* node, std::uint64_t off) {
    u8* e = P(node, off + 8);
    for (u8* b = P(node, off); b != e; b += gt::b420::kPrimitiveSize) {
        if (F<u64>(b, 0x1a0) != 0) return true;
    }
    return false;
}

}  // namespace

// 0x1406b7d30: replace the image asset owner; every entry with image refs is
// removed (its images detached from the previous owner).
void DialogModel_SetImageAssetOwner(u8** self, u64* owner) {
    u8* model = *self;
    if (F<u8>(model, 0x140) != 0) ThrowNotReentrant();
    u64 ptr = owner[0];
    F<u8>(model, 0x140) = 1;
    ReentryGuard guard{model};
    if (ptr == 0) ThrowInvalidArgument(GB_GP(const char, 0x140c9a648));  // "dialog image asset owner is required"
    if (P(model, 0xf8) == reinterpret_cast<u8*>(ptr)) return;
    ProbeImageOwner(model);
    u8* header = model + 0x08;
    u8* it = P(model, 0x18);
    while (header != it) {
        u8* node = it;
        u8* e = P(node, 0x178);
        u8* b = P(node, 0x170);
        it = static_cast<u8*>(sub_140aec260(node));
        if (e == b) continue;
        RemoveEntryNode(model, node);
    }
    MoveAssignSharedPtr(model, 0xf8, owner);
}

// 0x1406b8510: replace the font owner; every entry with a primitive that
// references a font is removed.
void DialogModel_SetFontOwner(u8** self, u64* owner) {
    u8* model = *self;
    if (F<u8>(model, 0x140) != 0) ThrowNotReentrant();
    u64 ptr = owner[0];
    F<u8>(model, 0x140) = 1;
    ReentryGuard guard{model};
    if (ptr == 0) ThrowInvalidArgument(GB_GP(const char, 0x140c9a66d));  // "dialog font owner is required"
    if (P(model, 0x108) == reinterpret_cast<u8*>(ptr)) return;
    ProbeImageOwner(model);
    u8* header = model + 0x08;
    u8* it = P(model, 0x18);
    while (header != it) {
        if (!AnyFontRef(it, 0x80) && !AnyFontRef(it, 0x158)) {
            it = static_cast<u8*>(sub_140aec260(it));
            continue;
        }
        u8* node = it;
        it = static_cast<u8*>(sub_140aec260(node));
        RemoveEntryNode(model, node);
    }
    MoveAssignSharedPtr(model, 0x108, owner);
}

// 0x1406bc340 / 0x1406bc350: empty functions.
void Nullsub_1406bc340() {}
void Nullsub_1406bc350() {}

// 0x1406bc360 / 0x1406bc370: operator delete(p, 0x18).
void DeleteObject18_a(void* p) {
    sub_140af1ff0(p, 0x18);
}
void DeleteObject18_b(void* p) {
    sub_140af1ff0(p, 0x18);
}

// 0x1406bc380: std::_Rb_tree<std::string, ...>::_M_get_insert_unique_pos.
void** StringTree_GetInsertUniquePos(void** result, u8* tree, const u8* key, u64 klen) {
    u8* x = P(tree, 0x10);
    u8* y;
    bool comp;
    if (x == nullptr) {
        x = tree + 0x08;
        y = x;
        goto check_begin;
    }
    for (;;) {
        comp = StrCompare(key, klen, P(x, 0x20), F<u64>(x, 0x28)) < 0;
        u8* c = comp ? P(x, 0x10) : P(x, 0x18);
        if (c == nullptr) break;
        x = c;
    }
    y = x;
    if (comp) {
    check_begin:
        if (P(tree, 0x18) == y) {
            result[0] = nullptr;
            result[1] = y;
            return result;
        }
        x = static_cast<u8*>(sub_140aec1b0(y));
    }
    if (StrCompare(P(x, 0x20), F<u64>(x, 0x28), key, klen) < 0) {
        result[0] = nullptr;
        result[1] = y;
    } else {
        result[0] = x;
        result[1] = nullptr;
    }
    return result;
}

// 0x1406bc4d0: std::move_backward(first, last, deque<Elem78>::iterator).
u8** DequeMoveBackward78(u8** result, u8* first, u8* last, u8** it) {
    u8* cur = it[0];
    u8* bfirst = it[1];
    i64 bytes = last - first;
    if (bytes > 0) {
        i64 len = Elems78(bytes);
        for (;;) {
            i64 rlen = Elems78(cur - bfirst);
            i64 clen = rlen;
            u8* rend = cur;
            if (cur == bfirst) {
                clen = 4;
                rend = F<u8*>(it[3] - 8, 0) + gt::b420::kDequeBufBytes;
            }
            if (len <= clen) clen = len;
            u8* stop = last + clen * -0x78;
            if (stop != last) {
                u8* d = rend;
                u8* s = last;
                do {
                    d -= 0x78;
                    s -= 0x78;
                    Elem78MoveAssign(d, s);
                } while (s != stop);
                cur = it[0];
                bfirst = it[1];
                rlen = Elems78(cur - bfirst);
            }
            i64 off = rlen - clen;
            i64 node_off;
            if (off < 0) {
                node_off = static_cast<i64>(~(~static_cast<u64>(off) >> 2));
            } else {
                cur += clen * -0x78;
                if (off <= 3) goto advanced;
                node_off = off >> 2;
            }
            {
                u8** node = reinterpret_cast<u8**>(it[3]) + node_off;
                it[3] = reinterpret_cast<u8*>(node);
                bfirst = *node;
                it[1] = bfirst;
                it[2] = bfirst + gt::b420::kDequeBufBytes;
                cur = bfirst + (off - 4 * node_off) * 0x78;
            }
        advanced:
            len -= clen;
            it[0] = cur;
            if (len <= 0) break;
            last = stop;
        }
    }
    result[0] = cur;
    result[1] = bfirst;
    result[2] = it[2];
    result[3] = it[3];
    return result;
}

// 0x1406bc8a0: std::move(first, last, deque<Elem78>::iterator).
u8** DequeMoveForward78(u8** result, u8* first, u8* last, u8** it) {
    i64 bytes = last - first;
    u8* cur = it[0];
    u8* blast = it[2];
    u8* bfirst;
    if (bytes > 0) {
        i64 len = Elems78(bytes);
        for (;;) {
            u8* src = first;
            i64 clen = Elems78(blast - cur);
            if (clen > len) clen = len;
            i64 cbytes = 0x78 * clen;
            first += cbytes;
            if (first != src) {
                u8* d = cur;
                u8* s = src;
                do {
                    Elem78MoveAssign(d, s);
                    s += 0x78;
                    d += 0x78;
                } while (first != s);
                cur = it[0];
            }
            bfirst = it[1];
            i64 off = clen + Elems78(cur - bfirst);
            i64 node_off;
            if (off < 0) {
                node_off = static_cast<i64>(~(~static_cast<u64>(off) >> 2));
            } else if (off > 3) {
                node_off = off >> 2;
            } else {
                cur += cbytes;
                blast = it[2];
                it[0] = cur;
                goto advanced;
            }
            {
                u8** node = reinterpret_cast<u8**>(it[3]) + node_off;
                bfirst = *node;
                it[3] = reinterpret_cast<u8*>(node);
                blast = bfirst + gt::b420::kDequeBufBytes;
                it[1] = bfirst;
                it[2] = bfirst + gt::b420::kDequeBufBytes;
                cur = bfirst + (off - 4 * node_off) * 0x78;
                it[0] = cur;
            }
        advanced:
            len -= clen;
            if (len <= 0) break;
        }
    } else {
        bfirst = it[1];
    }
    result[0] = cur;
    result[1] = bfirst;
    result[2] = blast;
    result[3] = it[3];
    return result;
}

namespace {

inline const u8* ArgAt(u8* args_begin, u32 index1) {
    return args_begin + (static_cast<u64>(static_cast<u32>(index1 - 1)) << 5);
}
inline u64 ArgCount(u8** args) {
    return static_cast<u64>((args[1] - args[0]) >> 5);
}

// Timer argument: canonical decimal 0..300000.
inline u32 ParseTimerArg(const u8* s) {
    u64 slen = F<u64>(s, 8);
    if (slen == 0 || slen > 6) ThrowInvalidArgument(GB_GP(const char, 0x140c9ad98));
    const u8* p = F<const u8*>(s, 0);
    if (slen != 1 && *p == '0') ThrowInvalidArgument(GB_GP(const char, 0x140c9ad98));
    const u8* e = p + slen;
    u32 acc = 0;
    do {
        std::int32_t c = static_cast<std::int8_t>(*p);
        if (static_cast<u8>(c - 0x30) > 9) ThrowInvalidArgument(GB_GP(const char, 0x140c9add8));
        acc = static_cast<u32>(c) + acc * 10 - 0x30;
        ++p;
    } while (e != p);
    if (acc > 0x493e0) ThrowInvalidArgument(GB_GP(const char, 0x140c9ae00));
    return acc;
}

}  // namespace

// 0x1406bcc80: custom dialog lambda - substitute the positional arguments
// into every primitive and accumulate the expanded text length.
// closure: [0] = const std::vector<std::string>* args, [1] = std::uint64_t* total
void CustomDialog_ApplyPrimitiveArgs(void** closure, u8** prims) {
    u8* p = prims[0];
    u8* end = prims[1];
    if (p == end) return;
    for (;;) {
        u64 v;
        u64* tot;
        u64 len2;
        u64 len;
        const u8* data;
        u8** args = static_cast<u8**>(closure[0]);
        u64 n;
        u8* base;
        {
            u32 idx = F<u32>(p, 0x80);
            if (idx != 0) {
                if (ArgCount(args) < idx) ThrowInvalidArgument(GB_GP(const char, 0x140c9ad40));
                sub_140ad2440(p + 0x20, ArgAt(args[0], idx));
                F<u32>(p, 0x80) = 0;
            }
        }
        len = F<u64>(p, 8);
        data = P(p, 0);
        if (len == 8) {
            if (L64(data) == 0x73736572676f7270ull) goto timer;  // "progress"
            goto seed_or_total;
        }
        if (len == 9) {
            if (L64(data) == 0x776f64746e756f63ull && data[8] == 'n') goto timer;  // "countdown"
            goto after_timer;
        }
        if (len != 4) {
            if (F<u32>(p, 0x1d8) == 0) goto image_button;
            goto seed_load;
        }
        if (L32(data) == 0x6d657469u) goto item;  // "item"
    seed_or_total:
        if (F<u32>(p, 0x1d8) != 0) goto seed_load;
    total:
        {
            tot = static_cast<u64*>(closure[1]);
            v = F<u64>(p, 0x28) + *tot;
            *tot = v;
            len2 = F<u64>(p, 8);
        countdown_extra:
            if (len2 == 9) {
                const u8* d2 = P(p, 0);
                if (L64(d2) == 0x776f64746e756f63ull && d2[8] == 'n') {
                    v += F<u64>(p, 0x168) + F<u64>(p, 0x188);
                    *tot = v;
                }
            }
            if (v > 0x200) ThrowLengthError(GB_GP(const char, 0x140c9b0a8));
            goto next;
        }
    item: {
        u32 id = F<u32>(p, 0x12c);
        if (id == 0) goto after_timer;
        base = args[0];
        n = ArgCount(args);
        if (n < id) ThrowInvalidArgument(GB_GP(const char, 0x140c9ae70));
        const u8* s = ArgAt(base, id);
        u64 slen = F<u64>(s, 8);
        if (slen == 0 || slen > 5) ThrowInvalidArgument(GB_GP(const char, 0x140c9ae98));
        const u8* q = F<const u8*>(s, 0);
        if (slen != 1 && *q == '0') ThrowInvalidArgument(GB_GP(const char, 0x140c9ae98));
        const u8* qe = q + slen;
        u32 acc = 0;
        do {
            std::int32_t c = static_cast<std::int8_t>(*q);
            if (static_cast<u8>(c - 0x30) > 9) ThrowInvalidArgument(GB_GP(const char, 0x140c9aed0));
            acc = static_cast<u32>(c) + acc * 10 - 0x30;
            ++q;
        } while (qe != q);
        if (acc > 0xffff) ThrowInvalidArgument(GB_GP(const char, 0x140c9aeef));
        u32 seed = F<u32>(p, 0x1d8);
        F<u32>(p, 0x128) = acc;
        F<u32>(p, 0x12c) = 0;
        if (seed == 0) goto total;
        goto seed_parse;
    }
    timer: {
        u32 d = F<u32>(p, 0x158);
        u32 r;
        u32 remaining;
        if (d != 0) {
            base = args[0];
            n = ArgCount(args);
            if (n < d) ThrowInvalidArgument(GB_GP(const char, 0x140c9ad70));
            u32 val = ParseTimerArg(ArgAt(base, d));
            r = F<u32>(p, 0x15c);
            F<u32>(p, 0x150) = val;
            F<u32>(p, 0x158) = 0;
            if (r == 0) goto timer_load_remaining;
        } else {
            r = F<u32>(p, 0x15c);
            if (r == 0) goto timer_load_remaining;
            base = args[0];
            n = ArgCount(args);
        }
        if (n < r) ThrowInvalidArgument(GB_GP(const char, 0x140c9ad70));
        remaining = ParseTimerArg(ArgAt(base, r));
        F<u32>(p, 0x154) = remaining;
        F<u32>(p, 0x15c) = 0;
        goto timer_check;
    timer_load_remaining:
        remaining = F<u32>(p, 0x154);
    timer_check:
        if (remaining == 0 || remaining < F<u32>(p, 0x150)) {
            ThrowInvalidArgument(GB_GP(const char, 0x140c9ae28));
        }
    }
    after_timer:
        if (F<u32>(p, 0x1d8) == 0) goto countdown_default;
    seed_load:
        base = args[0];
        n = ArgCount(args);
    seed_parse: {
        u32 seed = F<u32>(p, 0x1d8);
        if (n < seed) ThrowInvalidArgument(GB_GP(const char, 0x140c9af10));
        const u8* s = ArgAt(base, seed);
        u64 slen = F<u64>(s, 8);
        if (slen == 0 || slen > 10) ThrowInvalidArgument(GB_GP(const char, 0x140c9af40));
        const u8* q = F<const u8*>(s, 0);
        if (*q == '0') ThrowInvalidArgument(GB_GP(const char, 0x140c9af40));
        const u8* qe = q + slen;
        u64 acc = 0;
        do {
            u32 c = static_cast<u32>(*q) - 0x30;
            if (static_cast<u8>(c) > 9) ThrowInvalidArgument(GB_GP(const char, 0x140c9af80));
            ++q;
            acc = static_cast<u64>(static_cast<i64>(static_cast<std::int8_t>(c))) + acc * 10;
        } while (qe != q);
        if (acc > 0x7fffffff) ThrowInvalidArgument(GB_GP(const char, 0x140c9afa8));
        F<u32>(p, 0x1d4) = static_cast<u32>(acc);
        F<u32>(p, 0x1d8) = 0;
    }
    image_button: {
        if (len != 12) goto countdown_default;
        const u8* d0 = P(p, 0);
        if (L64(d0) != 0x75625f6567616d69ull) goto total;  // "image_bu"
        if (L32(d0 + 8) != 0x6e6f7474u) goto total;       // "tton"
        u8** a = static_cast<u8**>(closure[0]);
        u32 btn = F<u32>(p, 0xfc);
        u8* ab = a[0];
        if (static_cast<u64>((a[1] - ab) >> 5) < btn) ThrowInvalidArgument(GB_GP(const char, 0x140c9afe0));
        const u8* s = ArgAt(ab, btn);
        u64 slen = F<u64>(s, 8);
        if (slen == 0 || slen > 0x40) ThrowInvalidArgument(GB_GP(const char, 0x140c9b008));
        const u8* q0 = F<const u8*>(s, 0);
        const u8* qe = q0 + slen;
        const u8* q = q0;
        do {
            u32 c = *q;
            if (static_cast<u8>((c & 0xffffffdfu) - 0x41) > 0x19) {
                u32 t = c - 0x2d;
                if (static_cast<u8>(t) > 0x32 || ((0xfffbffffffffe004ull >> (t & 63)) & 1) != 0) {
                    ThrowInvalidArgument(GB_GP(const char, 0x140c9b030));
                }
            }
            ++q;
        } while (qe != q);
        if (F<u8>(p, 0xfb) != 0) {
            if (slen != 13 || L64(q0) != 0x635f6e6f74747562ull || L64(q0 + 5) != 0x6c65636e61635f6eull) {
                ThrowInvalidArgument(GB_GP(const char, 0x140c9b070));
            }
        }
        sub_140ad2440(p + 0x108, s);
        len = F<u64>(p, 8);
    }
    countdown_default: {
        if (len != 9) goto total;
        const u8* d1 = P(p, 0);
        u64 add = F<u64>(p, 0x28);
        if (L64(d1) == 0x776f64746e756f63ull && d1[8] == 'n' && add == 0) add = 20;
        tot = static_cast<u64*>(closure[1]);
        v = *tot + add;
        *tot = v;
        len2 = F<u64>(p, 8);
        goto countdown_extra;
    }
    next:
        p += gt::b420::kPrimitiveSize;
        if (end == p) return;
    }
}

// 0x1406bda60: look up an entry by id (only while the model is idle) and
// forward its value to 0x1406b3a80; exceptions yield 0.
std::uint64_t DialogModel_ForwardEntry(u8** self, u64 id) {
    u8* model = *self;
    if (F<u8>(model, 0x140) != 0) return 0;
    u8* x = P(model, 0x10);
    u8* header = model + 0x08;
    u8* y = header;
    if (x == nullptr) return 0;
    while (x != nullptr) {
        if (F<u64>(x, 0x20) < id) {
            x = P(x, 0x18);
        } else {
            y = x;
            x = P(x, 0x10);
        }
    }
    if (y == header || id < F<u64>(y, 0x20)) return 0;
    try {
        return sub_1406b3a80(model, y + 0x28);
    } catch (...) {
    }
    return 0;
}

// 0x1406bedb0: _Rb_tree::_M_erase, node 0x100 (vector of 0x88-byte records
// with four strings at +0xe8, strings at +0xc0 +0xa0 +0x80 +0x58 +0x38).
void Tree100_Erase(u8* x) {
    while (x != nullptr) {
        Tree100_Erase(P(x, 0x18));
        u8* e = P(x, 0xf0);
        u8* left = P(x, 0x10);
        u8* b = P(x, 0xe8);
        if (e != b) {
            do {
                DStr(b, 0x60);
                DStr(b, 0x40);
                DStr(b, 0x20);
                DStr(b, 0x00);
                b += 0x88;
            } while (e != b);
            b = P(x, 0xe8);
        }
        if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(P(x, 0xf8) - b));
        DStr(x, 0xc0);
        DStr(x, 0xa0);
        DStr(x, 0x80);
        DStr(x, 0x58);
        DStr(x, 0x38);
        sub_140af1ff0(x, 0x100);
        x = left;
    }
}

// 0x1406bfc80: _Rb_tree::_M_erase, node 0xe0 (strings at +0x78 +0x58 +0x28).
void TreeE0_Erase(u8* x) {
    while (x != nullptr) {
        TreeE0_Erase(P(x, 0x18));
        u8* left = P(x, 0x10);
        DStr(x, 0x78);
        DStr(x, 0x58);
        DStr(x, 0x28);
        sub_140af1ff0(x, 0xe0);
        x = left;
    }
}

// 0x1406c01b0: _Rb_tree<std::string, ...>::_M_erase, node 0x48 (key string at +0x20).
void Tree48_Erase(u8* x) {
    while (x != nullptr) {
        Tree48_Erase(P(x, 0x18));
        u8* left = P(x, 0x10);
        DStr(x, 0x20);
        sub_140af1ff0(x, 0x48);
        x = left;
    }
}

// 0x1406c0490: number of entries (all entries for an empty name, otherwise
// those whose name equals `name`).
std::uint64_t DialogModel_CountEntries(u8** self, const u8* name) {
    u8* model = *self;
    if (F<u8>(model, 0x140) != 0) ThrowLogicError(GB_GP(const char, 0x140c9b0d5));  // "dialog model is not reentrant"
    F<u8>(model, 0x140) = 1;
    ReentryGuard guard{model};
    DialogModel_PruneStaleImages(model);
    u64 len = F<u64>(name, 8);
    u8* m = *self;
    if (len == 0) return F<u64>(m, 0x28);
    u8* header = m + 0x08;
    u8* it = P(m, 0x18);
    if (it == header) return 0;
    u64 count = 0;
    do {
        if (len == F<u64>(it, 0x40)) {
            count += b420_memcmp(P(it, 0x38), F<const u8*>(name, 0), len) == 0 ? 1 : 0;
        }
        it = static_cast<u8*>(sub_140aec260(it));
    } while (header != it);
    return count;
}

namespace {

// Dialog snapshot record (0x68): three std::string at +0x00/+0x20/+0x40 and
// a std::uint64_t at +0x60.  Copy-construct with the partial-element cleanup
// of std::__uninitialized_copy.
struct DisposeGuard420 {
    void* str;
    bool armed;
    ~DisposeGuard420() {
        if (armed) sub_140acf650(str);
    }
};

inline void ConstructElem68(u8* d, const u8* s) {
    F<u8*>(d, 0x00) = d + 0x10;
    sub_1400883a0(d, F<const char*>(s, 0x00), F<u64>(s, 0x08));
    DisposeGuard420 g1{d, true};
    F<u8*>(d, 0x20) = d + 0x30;
    sub_1400883a0(d + 0x20, F<const char*>(s, 0x20), F<u64>(s, 0x28));
    DisposeGuard420 g2{d + 0x20, true};
    F<u8*>(d, 0x40) = d + 0x50;
    sub_1400883a0(d + 0x40, F<const char*>(s, 0x40), F<u64>(s, 0x48));
    g2.armed = false;
    g1.armed = false;
    F<u64>(d, 0x60) = F<u64>(s, 0x60);
}

inline void AssignElem68(u8* d, const u8* s) {
    sub_140ad2440(d, s);
    sub_140ad2440(d + 0x20, s + 0x20);
    sub_140ad2440(d + 0x40, s + 0x40);
    F<u64>(d, 0x60) = F<u64>(s, 0x60);
}

inline void DestroyElem68Inline(u8* e) {
    DStr(e, 0x40);
    DStr(e, 0x20);
    DStr(e, 0x00);
}

// Landing pad of the construction loops: destroy [first, *cur) with the
// out-of-line element destructor, then free the new storage if requested.
struct Elem68RangeGuard {
    u8* first;
    u8* const* cur;
    bool free_storage;
    u64 bytes;
    bool armed;
    ~Elem68RangeGuard() {
        if (!armed) return;
        for (u8* p = first; p != *cur; p += 0x68) sub_1402c3ec0(p);
        if (free_storage) sub_140af1ff0(first, bytes);
    }
};

}  // namespace

// 0x1406bd5e0: if the pending-snapshot predicate (std::function at
// holder+0x40, holder = model+0xf0) returns true, copy the snapshot
// (string, flag byte, vector of 0x68-byte records) into `out`.
std::uint32_t DialogModel_CopySnapshotIfReady(u8** self, u8* out) {
    u8* model = *self;
    u32 r = F<u8>(model, 0x140);
    if (r != 0) ThrowLogicError(GB_GP(const char, 0x140c9b0d5));  // "dialog model is not reentrant"
    u8* h = P(model, 0xf0);
    F<u8>(model, 0x140) = 1;
    ReentryGuard guard{model};
    if (h == nullptr) return r;
    if (F<u64>(h, 0x50) == 0) sub_140b99cb0();
    r = F<u32 (*)(void*)>(h, 0x58)(h + 0x40);
    if (static_cast<u8>(r) == 0) return r;
    u8* src = P(model, 0xf0);
    sub_140ad2440(out, src);
    F<u8>(out, 0x20) = F<u8>(src, 0x20);
    if (src + 0x28 == out + 0x28) return r;

    u8* send = P(src, 0x30);
    u8* sb = P(src, 0x28);
    u8* db = P(out, 0x28);
    u64 nbytes = static_cast<u64>(send - sb);
    if (static_cast<u64>(P(out, 0x38) - db) < nbytes) {
        u8* mem = static_cast<u8*>(sub_140af2030(nbytes));
        u8* cur = mem;
        {
            Elem68RangeGuard g{mem, &cur, true, nbytes, true};
            for (u8* s = sb; s != send; s += 0x68) {
                ConstructElem68(cur, s);
                cur += 0x68;
            }
            g.armed = false;
        }
        u8* ob = P(out, 0x28);
        u8* oe = P(out, 0x30);
        for (u8* p = ob; p != oe; p += 0x68) DestroyElem68Inline(p);
        ob = P(out, 0x28);
        if (ob != nullptr) sub_140af1ff0(ob, static_cast<u64>(P(out, 0x38) - ob));
        F<u8*>(out, 0x28) = mem;
        F<u8*>(out, 0x38) = mem + nbytes;
        F<u8*>(out, 0x30) = mem + nbytes;
        return r;
    }
    u8* dend = P(out, 0x30);
    u64 have = static_cast<u64>(dend - db);
    if (have >= nbytes) {
        u8* d = db;
        for (u8* s = sb; s != send; s += 0x68) {
            AssignElem68(d, s);
            d += 0x68;
        }
        for (; d != dend; d += 0x68) DestroyElem68Inline(d);
        F<u8*>(out, 0x30) = nbytes + P(out, 0x28);
        return r;
    }
    u8* mid = sb + have;
    if (mid != sb) {
        u8* d = db;
        u8* s = sb;
        do {
            AssignElem68(d, s);
            s += 0x68;
            d += 0x68;
        } while (mid != s);
        dend = P(out, 0x30);
        db = P(out, 0x28);
        send = P(src, 0x30);
        mid = (dend - db) + P(src, 0x28);
    }
    if (mid == send) {
        F<u8*>(out, 0x30) = nbytes + db;
        return r;
    }
    u8* cur = dend;
    {
        Elem68RangeGuard g{dend, &cur, false, 0, true};
        for (u8* s = mid; s != send; s += 0x68) {
            ConstructElem68(cur, s);
            cur += 0x68;
        }
        g.armed = false;
    }
    F<u8*>(out, 0x30) = nbytes + P(out, 0x28);
    return r;
}

// 0x1406c05a0: std::map<std::string, ...>::find(key) -> node or header.
u8* StringTree_Find(u8* tree, const u8* key, u64 klen) {
    u8* header = tree + 0x08;
    u8* x = P(tree, 0x10);
    if (x == nullptr) return header;
    u8* y = header;
    while (x != nullptr) {
        if (StrCompare(P(x, 0x20), F<u64>(x, 0x28), key, klen) >= 0) {
            y = x;
            x = P(x, 0x10);
        } else {
            x = P(x, 0x18);
        }
    }
    if (header == y) return y;
    if (StrCompare(key, klen, P(y, 0x20), F<u64>(y, 0x28)) < 0) return header;
    return y;
}

}  // namespace gt::dialogs

GB_HOOK(0x1406b7390, gt::dialogs::DialogModel_PruneStaleImages)
GB_HOOK(0x1406b7a70, gt::dialogs::DialogModel_RemoveEntry)
GB_HOOK(0x1406b7d30, gt::dialogs::DialogModel_SetImageAssetOwner)
GB_HOOK(0x1406b8510, gt::dialogs::DialogModel_SetFontOwner)
// 0x1406bc340 / 0x1406bc350 are not hooked: only 2 bytes before the next entry point.
GB_HOOK(0x1406bc360, gt::dialogs::DeleteObject18_a)
GB_HOOK(0x1406bc370, gt::dialogs::DeleteObject18_b)
GB_HOOK(0x1406bc380, gt::dialogs::StringTree_GetInsertUniquePos)
GB_HOOK(0x1406bc4d0, gt::dialogs::DequeMoveBackward78)
GB_HOOK(0x1406bc8a0, gt::dialogs::DequeMoveForward78)
GB_HOOK(0x1406bcc80, gt::dialogs::CustomDialog_ApplyPrimitiveArgs)
GB_HOOK(0x1406bd5e0, gt::dialogs::DialogModel_CopySnapshotIfReady)
GB_HOOK(0x1406bda60, gt::dialogs::DialogModel_ForwardEntry)
GB_HOOK(0x1406bedb0, gt::dialogs::Tree100_Erase)
GB_HOOK(0x1406bfc80, gt::dialogs::TreeE0_Erase)
GB_HOOK(0x1406c01b0, gt::dialogs::Tree48_Erase)
GB_HOOK(0x1406c0490, gt::dialogs::DialogModel_CountEntries)
GB_HOOK(0x1406c05a0, gt::dialogs::StringTree_Find)
