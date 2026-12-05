// Batch gt-0397 (index 396): gt-app functions at 0x14062d020..0x14062f60a
// (native test-fixture helpers).
//
// Translated from the disassembly (rebuild-asm chunk 140623a30.asm and
// out/cache/text.dis) with the ida-full Hex-Rays output as a hint.  Contents:
//   * boost::_mfi member-pointer invokers, std::function / boost::function
//     managers of the lambdas of gt::PrepareNativeCraftingFixture,
//     gt::PrepareNativeDailycaseFixture, gt::TrackNativeFontEntity and of the
//     InputTextRenderComponent boost::bind objects (typeinfo addresses taken
//     from the original);
//   * a counting allocator (16-byte size header) with catch(...) around the
//     user callbacks;
//   * the global std::set<uint64_t> of tracked entities at *0x140d04f20
//     (erase, insert + signals2 connect, _M_erase, _M_copy, clear);
//   * the PNG chunk validator (IHDR/IDAT/IEND/PLTE/tRNS rules, CRC, limits,
//     Adam7 filtered-size computation);
//   * Lua fixture config copy-ctor / destructors and runtime guards.
// Exceptions go through the original runtime; landing pads that free the
// exception object, destroy partial strings/vectors or run the guard objects
// are reproduced with RAII guards in the original order.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_396_types.hpp"

using gt::b396::BoostFunction;
using gt::b396::BoostSlot;
using gt::b396::CountingAllocator;
using gt::b396::FixtureConfig;
using gt::b396::FixtureConfigEx;
using gt::b396::PngInfo;
using gt::b396::PngLimits;
using gt::b396::RawString;
using gt::b396::StdFunctionRaw;
using gt::b396::StringPair;
using gt::b396::StringPairBuf;
using gt::b396::StringTriple;
using gt::b396::U64Set;
using gt::b396::U64SetNode;

// CRT imports (bound to the original import thunks); asm labels keep GCC
// from applying builtin malloc/memcpy semantics.
extern "C" void* gb396_malloc(std::size_t n) __asm__("malloc");
extern "C" void gb396_free(void* p) __asm__("free");
extern "C" void* gb396_memcpy(void* d, const void* s, std::size_t n) __asm__("memcpy");

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                   // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                           // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                   // __cxa_allocate_exception
void sub_140af2410(void* obj);                                             // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                         // std::__throw_bad_function_call
bool sub_140a847f0(const void* a, const void* b);                          // std::type_info::operator==
void sub_140aa5ba0(void* self, const char* what);                          // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                            // std::logic_error::~logic_error
void sub_140aa9170(void* self, const char* what);                          // exception ctor (const char*)
void sub_140aa92d0(void* self);                                            // its dtor
void sub_140ac6080(void* self, const char* what);                          // exception ctor (const char*)
void sub_140ac61e0(void* self);                                            // its dtor
void sub_140abd6b0(void* self, const RawString* what);                     // std::runtime_error(const string&)
void sub_140abd840(void* self);                                            // std::runtime_error::~runtime_error
void sub_140ac9a80(void* self);                                            // base destructor
// std::string
void sub_140acf650(RawString* s);                                          // string::_M_dispose
void* sub_1400883a0(RawString* s, const char* p, std::uint64_t n);         // string::_M_construct(p, n)
char* sub_140ad2550(RawString* s, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void sub_140075c40(RawString* s, const char* p, const void* alloc);        // string(const char*, alloc)
// rb-tree
U64SetNode* sub_140aec890(U64SetNode* z, U64SetNode* header);              // _Rb_tree_rebalance_for_erase
U64SetNode* sub_140aec1b0(U64SetNode* x);                                  // _Rb_tree_decrement
void sub_140aecde0(bool left, U64SetNode* x, U64SetNode* p, U64SetNode* header);  // _Rb_tree_insert_and_rebalance
void sub_14062dc60(U64SetNode* x);                                         // this file: _M_erase
// boost::function / signals2
void sub_1400aaf90(BoostFunction* src, BoostFunction* dst);                // function assign/move
void sub_14008a020(void* result, void* signal, BoostSlot* slot);           // signal::connect
void sub_140078310(BoostSlot* slot);                                       // slot_base cleanup
void sub_140003e80(BoostSlot* slot);                                       // slot destructor
void sub_1400014a0(void* counted);                                         // sp_counted_base::destroy (default)
// zlib
std::uint32_t sub_140b052b0(std::uint32_t crc, const std::uint8_t* buf, std::uint32_t len);  // crc32
// check helper: throws when !ok
void sub_140493710(std::uint32_t ok, const char* msg);
// Lua runtime
void sub_140933030(void* rt, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4);
void sub_1409335e0(void* rt);
// container destructors / guards used by the copy constructor
void sub_1400776c0(void* vec);          // ~vector<string>
void sub_140b80e30(void* vec);          // ~vector<pair<string,string>>
void sub_140b80f4a(void* vec);          // ~vector<pair<string,string>>
void sub_140b80ea6(void* guard);        // _UninitDestroyGuard<pair<string,string>*>::~
void sub_140b8107a(void* guard);        // _UninitDestroyGuard<pair<string,string>*>::~
// this file
void sub_14062e910(FixtureConfig* self);
}

namespace gt::testharness {

namespace {

struct ExcFreeGuard {
    void* obj;
    bool on = true;
    ~ExcFreeGuard() {
        if (on) sub_140af2410(obj);
    }
};

struct StrDisposeGuard {
    RawString* s;
    bool on = true;
    ~StrDisposeGuard() {
        if (on) sub_140acf650(s);
    }
};

struct CallGuard {
    void (*fn)(void*);
    void* arg;
    bool on = true;
    ~CallGuard() {
        if (on) fn(arg);
    }
};

inline const char* OrigStr(std::uint64_t va) { return GB_GP(const char, va); }

[[noreturn]] void ThrowExcA(const char* msg) {  // ctor 0x140ac6080, typeinfo *0x140d06aa0
    void* e = sub_140af2120(0x10);
    {
        ExcFreeGuard g{e};
        sub_140ac6080(e, msg);
        g.on = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

[[noreturn]] void ThrowExcB(const char* msg) {  // ctor 0x140aa9170, typeinfo *0x140d06a50
    void* e = sub_140af2120(0x10);
    {
        ExcFreeGuard g{e};
        sub_140aa9170(e, msg);
        g.on = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a50), &sub_140aa92d0);
}

// Inlined basic_string copy as emitted for vector element copies: copies
// len+1 bytes (terminator included) from the source.
inline void CopyStringInl(RawString* d, const RawString* s) {
    std::uint64_t len = s->n;
    char* dst = d->buf;
    d->p = dst;
    const char* src = s->p;
    std::uint64_t size;
    if (len > 0xf) {
        dst = sub_140ad2550(d, &len, 0);
        d->p = dst;
        d->cap = len;
        if (len == 0) {
            *dst = *src;
            size = len;
        } else {
            size = ~0ull;
            if (len + 1 != 0) {
                gb396_memcpy(dst, src, len + 1);
                size = len;
            }
        }
    } else if (len == 0) {
        *dst = *src;
        size = len;
    } else {
        gb396_memcpy(dst, src, len + 1);
        size = len;
    }
    d->n = size;
}

inline void BoostFunctionDestroy(BoostFunction* f) {
    std::uint64_t vt = f->vtable;
    if (vt != 0 && (vt & 1) == 0) {
        auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~1ull);
        if (mgr != nullptr) mgr(f->buffer, f->buffer, 2);
    }
}

inline U64Set* TrackedSet() { return GB_G(U64Set*, 0x140d04f20); }

}  // namespace

// ---------------------------------------------------------------------------
// boost::_mfi::mf1 invokers (bind_t<void, mf1<void,T,A*>, list2<value<T*>,arg<1>>>)
struct MemFnBind {
    std::uint64_t fn;    // +0x00 function pointer or (vtable offset + 1)
    std::int64_t adj;    // +0x08 this adjustment
    char* obj;           // +0x10 bound object
};

std::uint64_t BindMf1Invoke_14062d020(MemFnBind* b, void* a0) {
    std::uint64_t fn = b->fn;
    char* self = b->obj + b->adj;
    if (fn & 1) fn = *reinterpret_cast<std::uint64_t*>(*reinterpret_cast<char**>(self) + fn - 1);
    return reinterpret_cast<std::uint64_t (*)(void*, void*)>(fn)(self, a0);
}
GB_HOOK(0x14062d020, gt::testharness::BindMf1Invoke_14062d020)

std::uint64_t BindMf1Invoke_14062d040(MemFnBind* b, void* a0) {
    std::uint64_t fn = b->fn;
    char* self = b->obj + b->adj;
    if (fn & 1) fn = *reinterpret_cast<std::uint64_t*>(*reinterpret_cast<char**>(self) + fn - 1);
    return reinterpret_cast<std::uint64_t (*)(void*, void*)>(fn)(self, a0);
}
GB_HOOK(0x14062d040, gt::testharness::BindMf1Invoke_14062d040)

// std::function _M_manager for the empty lambda
// gt::PrepareNativeCraftingFixture(...)::{lambda(gt::lua::NetworkSendRequest const&)#1}
std::uint64_t CraftingFixtureSendLambdaManager(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c93408);
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}
GB_HOOK(0x14062d060, gt::testharness::CraftingFixtureSendLambdaManager)

std::uint64_t ReturnOne_14062d0a0() { return 1; }
GB_HOOK(0x14062d0a0, gt::testharness::ReturnOne_14062d0a0)

// 0x14062d0b0 (nullsub_93, a lone `ret`) is not hooked: the 1-byte entry cannot be patched.

// Lambda body: accepts (a2 in [0,99], a3 in [0,59]) and clears 13 bytes at out.
std::uint64_t sub_14062d0c0(void* /*closure*/, const std::int32_t* a2, const std::int32_t* a3, std::uint8_t* out) {
    std::int32_t v3 = *a3;
    std::int32_t v2 = *a2;
    if ((v3 | v2) < 0) return 0;
    if (v2 > 99) return 0;
    if (v3 > 59) return 0;
    *reinterpret_cast<std::uint64_t*>(out) = 0;
    *reinterpret_cast<std::uint64_t*>(out + 5) = 0;
    return 1;
}
GB_HOOK(0x14062d0c0, gt::testharness::sub_14062d0c0)

// std::function _M_manager: PrepareNativeDailycaseFixture lambda(int,int,ClientLuaSceneTile&)
std::uint64_t DailycaseTileLambdaManager(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c93390);
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}
GB_HOOK(0x14062d100, gt::testharness::DailycaseTileLambdaManager)

// std::function _M_manager: PrepareNativeDailycaseFixture lambda(NetworkSendRequest const&)
// (pointer-sized functor stored locally)
std::uint64_t DailycaseSendLambdaManager(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c93380);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}
GB_HOOK(0x14062d130, gt::testharness::DailycaseSendLambdaManager)

// boost::detail::function::functor_manager<bind_t<...InputTextRenderComponent...>>::manage
namespace {
inline void BoostSmallFunctorManage(std::uint64_t* in, std::uint64_t* out, std::uint32_t op, const void* ti) {
    if (op != 4) {
        if (op <= 1) {
            out[0] = in[0];
            out[1] = in[1];
            out[2] = in[2];
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            bool same = sub_140a847f0(reinterpret_cast<const void*>(out[0]), ti);
            std::uint64_t r = 0;
            if (same) r = reinterpret_cast<std::uint64_t>(in);
            out[0] = r;
            return;
        }
    }
    out[0] = reinterpret_cast<std::uint64_t>(ti);
    *reinterpret_cast<std::uint16_t*>(out + 1) = 0;
}
}  // namespace

void InputTextBindVariantListManage(std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BoostSmallFunctorManage(in, out, op, GB_GP(void, 0x140c935b0));
}
GB_HOOK(0x14062d170, gt::testharness::InputTextBindVariantListManage)

void InputTextBindVariantManage(std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    BoostSmallFunctorManage(in, out, op, GB_GP(void, 0x140c935a0));
}
GB_HOOK(0x14062d200, gt::testharness::InputTextBindVariantManage)

// boost functor_manager for the empty lambda gt::TrackNativeFontEntity(Entity*)::{lambda(Entity*)#1}
void TrackNativeFontEntityLambdaManage(std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    const void* ti = GB_GP(void, 0x140c93578);
    if (op != 4) {
        if (op <= 2) return;
        if (op == 3) {
            bool same = sub_140a847f0(reinterpret_cast<const void*>(out[0]), ti);
            std::uint64_t r = 0;
            if (same) r = reinterpret_cast<std::uint64_t>(in);
            out[0] = r;
            return;
        }
    }
    out[0] = reinterpret_cast<std::uint64_t>(ti);
    *reinterpret_cast<std::uint16_t*>(out + 1) = 0;
}
GB_HOOK(0x14062d290, gt::testharness::TrackNativeFontEntityLambdaManage)

void DeletingDtor18_14062d300(void* self) { sub_140af1ff0(self, 0x18); }
GB_HOOK(0x14062d300, gt::testharness::DeletingDtor18_14062d300)

void DeletingDtor18_14062d310(void* self) { sub_140af1ff0(self, 0x18); }
GB_HOOK(0x14062d310, gt::testharness::DeletingDtor18_14062d310)

// tracked-set erase(key)
void TrackedSetErase(void* /*unused*/, std::uint64_t key) {
    U64Set* s = TrackedSet();
    U64SetNode* x = s->header.parent;
    if (x == nullptr) return;
    U64SetNode* y = &s->header;
    for (;;) {
        U64SetNode* l = x->left;
        U64SetNode* r = x->right;
        if (x->key < key) {
            x = r;
            if (x == nullptr) break;
        } else {
            y = x;
            x = l;
            if (x == nullptr) break;
        }
    }
    if (y == &s->header) return;
    if (key < y->key) return;
    U64SetNode* n = sub_140aec890(y, &s->header);
    sub_140af1ff0(n, 0x28);
    *reinterpret_cast<std::uint64_t*>(reinterpret_cast<char*>(s) + 0x28) -= 1;
}
GB_HOOK(0x14062d320, gt::testharness::TrackedSetErase)

// counting allocator: allocate n*size bytes (+16-byte header)
void* CountingAllocatorAlloc(CountingAllocator* a, std::uint32_t n, std::uint32_t size) {
    std::uint64_t bytes = static_cast<std::uint64_t>(n) * static_cast<std::uint64_t>(size);
    if (bytes == 0) return nullptr;
    if (a->limit < bytes) return nullptr;
    std::uint64_t rem = a->limit - bytes;
    if (rem <= 0xf) return nullptr;
    if (rem - 0x10 < a->used) return nullptr;
    std::uint64_t total = bytes + 0x10;
    char* p;
    try {
        auto fn = a->alloc_fn;
        if (fn != nullptr)
            p = static_cast<char*>(fn(a->user, total));
        else
            p = static_cast<char*>(gb396_malloc(total));
    } catch (...) {
        return nullptr;
    }
    if (p == nullptr) return p;
    if ((reinterpret_cast<std::uintptr_t>(p) & 0xf) == 0) {
        *reinterpret_cast<std::uint64_t*>(p) = total;
        std::uint64_t peak = a->peak;
        std::uint64_t used = a->used + total;
        a->used = used;
        if (peak < used) peak = used;
        a->peak = peak;
        return p + 0x10;
    }
    try {
        auto ff = a->free_fn;
        if (ff != nullptr)
            ff(a->user, p);
        else
            gb396_free(p);
    } catch (...) {
        a->free_failed = 1;
    }
    return nullptr;
}
GB_HOOK(0x14062d3b0, gt::testharness::CountingAllocatorAlloc)

void CountingAllocatorFree(CountingAllocator* a, char* p) {
    if (p == nullptr) return;
    auto ff = a->free_fn;
    std::uint64_t sz = *reinterpret_cast<std::uint64_t*>(p - 0x10);
    try {
        if (ff != nullptr)
            ff(a->user, p - 0x10);
        else
            gb396_free(p - 0x10);
    } catch (...) {
        a->free_failed = 1;
        return;
    }
    a->used -= sz;
}
GB_HOOK(0x14062d4a0, gt::testharness::CountingAllocatorFree)

// Dispatch on key prefix: "hud." -> function at +0x00, "dialog." -> +0x60,
// otherwise +0xc0.  Struct return through `result`.
struct KeyView {
    std::uint64_t len;
    const char* ptr;
};

void* DispatchByKeyPrefix(void* result, char** owner, const KeyView* key, const std::uint64_t* value, std::uint64_t a5) {
    using Invoker = void (*)(void*, void*, KeyView*, std::uint64_t*, std::uint64_t);
    char* obj = *owner;
    std::uint64_t len = key->len;
    std::uint64_t val = *value;
    const char* p = key->ptr;
    std::uint64_t fn_off = 0xc0;
    if (len > 3) {
        if (*reinterpret_cast<const std::uint32_t*>(p) == 0x2e647568u) {
            fn_off = 0x00;
        } else if (len > 6 && *reinterpret_cast<const std::uint32_t*>(p) == 0x6c616964u &&
                   *reinterpret_cast<const std::uint32_t*>(p + 3) == 0x2e676f6cu) {
            fn_off = 0x60;
        }
    }
    KeyView kv{len, p};
    std::uint64_t v = val;
    StdFunctionRaw* f = reinterpret_cast<StdFunctionRaw*>(obj + fn_off);
    if (f->manager == nullptr) sub_140b99cb0();
    reinterpret_cast<Invoker>(f->invoker)(result, f, &kv, &v, a5);
    return result;
}
GB_HOOK(0x14062d4f0, gt::testharness::DispatchByKeyPrefix)

// Call three std::function<void(T)> members (+0x20, +0x80, +0xe0) with *arg.
std::uint64_t InvokeThreeWithArg(char** owner, const std::uint64_t* arg) {
    using Invoker = std::uint64_t (*)(void*, std::uint64_t*);
    std::uint64_t v = *arg;
    char* obj = *owner;
    std::uint64_t c0 = v;
    StdFunctionRaw* f0 = reinterpret_cast<StdFunctionRaw*>(obj + 0x20);
    if (f0->manager == nullptr) sub_140b99cb0();
    reinterpret_cast<Invoker>(f0->invoker)(f0, &c0);
    std::uint64_t c1 = v;
    StdFunctionRaw* f1 = reinterpret_cast<StdFunctionRaw*>(obj + 0x80);
    if (f1->manager == nullptr) sub_140b99cb0();
    reinterpret_cast<Invoker>(f1->invoker)(f1, &c1);
    std::uint64_t c2 = v;
    StdFunctionRaw* f2 = reinterpret_cast<StdFunctionRaw*>(obj + 0xe0);
    if (f2->manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<Invoker>(f2->invoker)(f2, &c2);
}
GB_HOOK(0x14062d610, gt::testharness::InvokeThreeWithArg)

// Call three std::function<void()> members (+0x40, +0xa0, +0x100).
std::uint64_t InvokeThree(char** owner) {
    using Invoker = std::uint64_t (*)(void*);
    char* obj = *owner;
    StdFunctionRaw* f0 = reinterpret_cast<StdFunctionRaw*>(obj + 0x40);
    if (f0->manager == nullptr) sub_140b99cb0();
    reinterpret_cast<Invoker>(f0->invoker)(f0);
    StdFunctionRaw* f1 = reinterpret_cast<StdFunctionRaw*>(obj + 0xa0);
    if (f1->manager == nullptr) sub_140b99cb0();
    reinterpret_cast<Invoker>(f1->invoker)(f1);
    StdFunctionRaw* f2 = reinterpret_cast<StdFunctionRaw*>(obj + 0x100);
    if (f2->manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<Invoker>(f2->invoker)(f2);
}
GB_HOOK(0x14062d690, gt::testharness::InvokeThree)

// Lua runtime holder teardown: rejects re-entrant use, finishes the runtime,
// marks state 3 and destroys the holder.
void LuaRuntimeShutdown(char* self, std::uint64_t a2, std::uint64_t a3, std::uint64_t a4) {
    char** holder = *reinterpret_cast<char***>(self + 0x10);
    if (holder == nullptr) return;
    char* rt = *holder;
    if (*reinterpret_cast<std::uint8_t*>(rt + 0x639) != 0 || *reinterpret_cast<std::uint8_t*>(rt + 0x63a) != 0) {
        void* e = sub_140af2120(0x10);
        {
            ExcFreeGuard g{e};
            sub_140aa5ba0(e, OrigStr(0x140c921e8));  // "Lua runtime entry is not reentrant"
            g.on = false;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
    }
    sub_140933030(rt, a2, a3, a4);
    char** h2 = *reinterpret_cast<char***>(self + 0x10);
    *reinterpret_cast<std::int32_t*>(*holder + 0x5f8) = 3;
    if (h2 == nullptr) return;
    sub_140933030(*h2, a2, a3, a4);
    char* r2 = *h2;
    if (r2 != nullptr) {
        sub_1409335e0(r2);
        sub_140af1ff0(r2, 0x868);
    }
    sub_140af1ff0(h2, 8);
}
GB_HOOK(0x14062d6f0, gt::testharness::LuaRuntimeShutdown)

void ExceptionDtor_14062d7d0(void** self) {
    *self = GB_GP(void, 0x140c93480);
    sub_140ac9a80(self);
}
GB_HOOK(0x14062d7d0, gt::testharness::ExceptionDtor_14062d7d0)

void ExceptionDeletingDtor_14062d7e0(void** self) {
    *self = GB_GP(void, 0x140c93480);
    sub_140ac9a80(self);
    sub_140af1ff0(self, 0x20);
}
GB_HOOK(0x14062d7e0, gt::testharness::ExceptionDeletingDtor_14062d7e0)

// Allocator-hook style lookups through the globals at *0x140d04f40/df0/f50/ea0.
namespace {
using SlotHook = char* (*)(std::uint64_t, char*, std::uint64_t, void*);
inline void SetHookState(char* base) {
    *GB_G(char**, 0x140d04f40) = base;
    *GB_G(std::int32_t*, 0x140d04df0) = 3;
}
}  // namespace

char* SlotLookup_14062d850(std::uint64_t index, char* base) {
    SetHookState(base);
    SlotHook fn = *GB_G(SlotHook*, 0x140d04f50);
    if (fn != nullptr) {
        char* r = fn(index, base, 3, *GB_G(void**, 0x140d04ea0));
        if (r != nullptr) return r;
    }
    std::uint32_t i = static_cast<std::uint32_t>(index);
    char* r = base + static_cast<std::uint64_t>(i) * 0x1a8;
    if (i >= 3) r = base;
    return r;
}
GB_HOOK(0x14062d850, gt::testharness::SlotLookup_14062d850)

char* SlotLookup_14062d8d0(std::uint64_t index, char* base) {
    SetHookState(base);
    SlotHook fn = *GB_G(SlotHook*, 0x140d04f50);
    if (fn != nullptr) {
        char* r = fn(index, base, 3, *GB_G(void**, 0x140d04ea0));
        if (r != nullptr) return r;
    }
    std::uint32_t i = static_cast<std::uint32_t>(index);
    char* r = base + static_cast<std::uint64_t>(i) * 0x1a8;
    if (i >= 3) r = base;
    return r;
}
GB_HOOK(0x14062d8d0, gt::testharness::SlotLookup_14062d8d0)

char* SlotLookup1_14062d950(char* base) {
    SetHookState(base);
    SlotHook fn = *GB_G(SlotHook*, 0x140d04f50);
    if (fn != nullptr) {
        char* r = fn(1, base, 3, *GB_G(void**, 0x140d04ea0));
        if (r != nullptr) return r;
    }
    return base + 0x1a8;
}
GB_HOOK(0x14062d950, gt::testharness::SlotLookup1_14062d950)

char* SlotLookup0_14062d9c0(char* base) {
    SetHookState(base);
    SlotHook fn = *GB_G(SlotHook*, 0x140d04f50);
    char* r = base;
    if (fn != nullptr) {
        r = fn(0, base, 3, *GB_G(void**, 0x140d04ea0));
        if (r == nullptr) r = base;
    }
    return r;
}
GB_HOOK(0x14062d9c0, gt::testharness::SlotLookup0_14062d9c0)

// Insert an entity into the tracked set; on first insertion connect a slot to
// the signal at entity+0x18.
void TrackedSetInsert(char* ent) {
    if (ent == nullptr) return;
    U64Set* s = TrackedSet();
    U64SetNode* const header = &s->header;
    std::uint64_t key = reinterpret_cast<std::uint64_t>(ent);
    U64SetNode* p = s->header.parent;
    bool left;
    if (p != nullptr) {
        bool lt;
        std::uint64_t pk;
        for (;;) {
            pk = p->key;
            U64SetNode* nx = p->right;
            lt = key < pk;
            if (lt) nx = p->left;
            if (nx == nullptr) break;
            p = nx;
        }
        if (lt) {
            if (s->header.left == p) goto do_insert;
        } else {
            if (pk >= key) return;
            goto do_insert;
        }
    } else {
        p = s->header.left;
        if (p == header) {
            left = true;
            goto alloc;
        }
        p = header;
    }
    {
        U64SetNode* prev = sub_140aec1b0(p);
        if (prev->key >= key) return;
    }
do_insert:
    left = true;
    if (p != header) left = key < p->key;
alloc : {
    U64SetNode* node = static_cast<U64SetNode*>(sub_140af2030(0x28));
    node->key = key;
    sub_140aecde0(left, node, p, header);
    *reinterpret_cast<std::uint64_t*>(reinterpret_cast<char*>(s) + 0x28) += 1;
}
    {
        BoostFunction tmp;
        tmp.vtable = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c93590)) | 1;
        BoostSlot slot;
        slot.tracked[0] = 0;
        slot.tracked[1] = 0;
        slot.tracked[2] = 0;
        slot.function.vtable = 0;
        {
            struct Pad1 {
                BoostFunction* tmp;
                BoostSlot* slot;
                bool on;
                ~Pad1() {
                    if (!on) return;
                    BoostFunctionDestroy(tmp);
                    BoostFunctionDestroy(&slot->function);
                    sub_140078310(slot);
                }
            } pad1{&tmp, &slot, true};
            sub_1400aaf90(&tmp, &slot.function);
            pad1.on = false;
        }
        BoostFunctionDestroy(&tmp);
        {
            struct Pad2 {
                BoostSlot* slot;
                bool on;
                ~Pad2() {
                    if (on) sub_140003e80(slot);
                }
            } pad2{&slot, true};
            sub_14008a020(&tmp, *reinterpret_cast<void**>(ent + 0x18), &slot);
            pad2.on = false;
        }
        // connection (weak_ptr) release: counted base at tmp+8
        char* cnt = reinterpret_cast<char*>(tmp.buffer[0]);
        if (cnt != nullptr &&
            __atomic_sub_fetch(reinterpret_cast<std::int32_t*>(cnt + 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
            void** vt = *reinterpret_cast<void***>(cnt);
            auto destroy = reinterpret_cast<void (*)(void*)>(vt[3]);
            if (destroy == &sub_1400014a0)
                reinterpret_cast<void (*)(void*)>(vt[1])(cnt);
            else
                destroy(cnt);
        }
        sub_140003e80(&slot);
    }
}
GB_HOOK(0x14062da20, gt::testharness::TrackedSetInsert)

// std::_Rb_tree<uint64_t>::_M_erase
void TrackedSetEraseSubtree(U64SetNode* x) {
    while (x != nullptr) {
        TrackedSetEraseSubtree(x->right);
        U64SetNode* y = x->left;
        sub_140af1ff0(x, 0x28);
        x = y;
    }
}
GB_HOOK(0x14062dc60, gt::testharness::TrackedSetEraseSubtree)

// tracked-set destructor body (frees all nodes)
void TrackedSetDestroy() {
    U64SetNode* x = TrackedSet()->header.parent;
    while (x != nullptr) {
        sub_14062dc60(x->right);
        U64SetNode* y = x->left;
        sub_140af1ff0(x, 0x28);
        x = y;
    }
}
GB_HOOK(0x14062de10, gt::testharness::TrackedSetDestroy)

// std::_Rb_tree<uint64_t>::_M_copy(x, parent)
U64SetNode* TrackedSetCopy(const U64SetNode* x, U64SetNode* parent) {
    U64SetNode* top = static_cast<U64SetNode*>(sub_140af2030(0x28));
    top->right = nullptr;
    top->key = x->key;
    top->left = nullptr;
    top->color = x->color;
    top->parent = parent;
    try {
        if (x->right != nullptr) top->right = TrackedSetCopy(x->right, top);
        U64SetNode* p = top;
        const U64SetNode* xs = x->left;
        while (xs != nullptr) {
            U64SetNode* y = static_cast<U64SetNode*>(sub_140af2030(0x28));
            y->key = xs->key;
            y->right = nullptr;
            y->left = nullptr;
            y->color = xs->color;
            p->left = y;
            y->parent = p;
            if (xs->right != nullptr) y->right = TrackedSetCopy(xs->right, y);
            p = y;
            xs = xs->left;
        }
    } catch (...) {
        sub_14062dc60(top);
        throw;
    }
    return top;
}
GB_HOOK(0x14062de50, gt::testharness::TrackedSetCopy)

// ---------------------------------------------------------------------------
// PNG validator
namespace {
inline std::uint32_t Ld32(const std::uint8_t* p) { return *reinterpret_cast<const std::uint32_t*>(p); }
inline bool IsAsciiLetter(std::uint8_t c) { return static_cast<std::uint8_t>((c & 0xdf) - 0x41) <= 0x19; }
constexpr std::uint32_t kIHDR = 0x52444849u, kIDAT = 0x54414449u, kIEND = 0x444e4549u;
constexpr std::uint32_t kPLTE = 0x45544c50u, kTRNS = 0x534e5274u;
constexpr std::uint32_t kACTL = 0x4c546361u, kFCTL = 0x4c546366u, kFDAT = 0x54416466u;
inline void ZeroPngInfo(PngInfo* o) {
    std::uint64_t* q = reinterpret_cast<std::uint64_t*>(o);
    q[6] = 0;
    q[0] = 0;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    q[4] = 0;
    q[5] = 0;
}
}  // namespace

PngInfo* ValidatePng(PngInfo* out, const std::uint8_t* data, std::uint64_t size, const PngLimits* lim) {
    std::uint32_t ok0 = 0;
    if (lim->max_output != 0) ok0 = lim->value_20 != 0;
    sub_140493710(ok0, OrigStr(0x140c9220b));
    if (lim->max_encoded < size) ThrowExcB(OrigStr(0x140c92228));
    if (data == nullptr || size <= 0x2c) {
        sub_140493710(0, OrigStr(0x140c92248));
        ZeroPngInfo(out);
        if (size <= 8) {
            sub_140493710(0, OrigStr(0x140c92265));
            return out;
        }
    } else {
        sub_140493710(*reinterpret_cast<const std::uint64_t*>(data) == 0x0a1a0a0d474e5089ull,
                      OrigStr(0x140c92248));
        ZeroPngInfo(out);
    }

    std::uint8_t trns = 0, plte = 0, idat = 0, after_idat = 0, iend = 0;
    std::uint32_t ihdr = 0;
    std::uint64_t pos = 8;
    do {
        std::uint64_t rem = size - pos;
        if (rem <= 0xb) ThrowExcA(OrigStr(0x140c92274));
        std::uint32_t raw = Ld32(data + pos);
        std::uint32_t len = __builtin_bswap32(raw);
        if (static_cast<std::int32_t>(len) < 0 || rem - 0xc < static_cast<std::uint64_t>(len))
            ThrowExcA(OrigStr(0x140c9228f));
        const std::uint8_t* name = data + pos + 4;
        if (!IsAsciiLetter(name[0]) || !IsAsciiLetter(name[1]) || !IsAsciiLetter(name[2]) ||
            !IsAsciiLetter(name[3]))
            ThrowExcA(OrigStr(0x140c922a8));
        if (name[2] & 0x20) ThrowExcA(OrigStr(0x140c922c0));
        std::uint32_t crc = sub_140b052b0(0, nullptr, 0);
        crc = sub_140b052b0(crc, name, len + 4);
        if (crc != __builtin_bswap32(Ld32(name + 4 + static_cast<std::uint64_t>(len))))
            ThrowExcA(OrigStr(0x140c922df));

        std::uint32_t tag = Ld32(name);
        if (tag == kIHDR) {
            std::uint32_t ok = (ihdr ^ 1) & static_cast<std::uint32_t>(pos == 8) &
                               static_cast<std::uint32_t>(raw == 0x0d000000u);
            sub_140493710(ok, OrigStr(0x140c922f6));
            std::uint32_t wr = Ld32(name + 4);
            std::uint32_t hr = Ld32(name + 8);
            std::uint32_t w = __builtin_bswap32(wr);
            std::uint32_t h = __builtin_bswap32(hr);
            out->width = w;
            out->height = h;
            std::uint64_t pixels;
            if (wr == 0) {
                sub_140493710(0, OrigStr(0x140c92308));
                if (lim->max_dimension < h) ThrowExcB(OrigStr(0x140c92328));
                pixels = 0;
            } else if (hr == 0) {
                sub_140493710(0, OrigStr(0x140c92308));
                if (lim->max_dimension < w) ThrowExcB(OrigStr(0x140c92328));
                pixels = 0;
            } else {
                sub_140493710(1, OrigStr(0x140c92308));
                std::uint32_t m = lim->max_dimension;
                if (m < w) ThrowExcB(OrigStr(0x140c92328));
                if (m < h) ThrowExcB(OrigStr(0x140c92328));
                pixels = static_cast<std::uint64_t>(h) * static_cast<std::uint64_t>(w);
                if (lim->max_pixels < pixels) ThrowExcB(OrigStr(0x140c92328));
            }
            std::uint32_t fmt = 0;
            if (name[0xc] == 8 && static_cast<std::uint8_t>(name[0xd] & 0xfb) == 2 && name[0xe] == 0 &&
                name[0xf] == 0)
                fmt = name[0x10] <= 1;
            sub_140493710(fmt, OrigStr(0x140c92350));
            out->channels = static_cast<std::uint32_t>(name[0xd] != 2) + 3;
            out->interlace = name[0x10];
            if ((pixels >> 62) != 0) ThrowExcB(OrigStr(0x140c92397));
            std::uint64_t ob = pixels * 4;
            if (lim->max_output < ob) ThrowExcB(OrigStr(0x140c923b8));
            out->output_bytes = ob;
            pos = static_cast<std::uint64_t>(len) + pos + 0xc;
            ihdr = 1;
            continue;
        }
        std::uint64_t next = pos + 0xc;
        if (tag == kIDAT) {
            std::uint32_t c = (iend ^ 1u) & ihdr;
            if (c != 0) c = (after_idat ^ 1u) & static_cast<std::uint32_t>(raw != 0);
            sub_140493710(c, OrigStr(0x140c923d7));
            if (idat == 0) out->idat_first = pos;
            pos = next + len;
            idat = 1;
            out->idat_end = pos;
            continue;
        }
        if (tag == kIEND) {
            std::uint32_t c = idat & ihdr;
            if (c != 0)
                c = (iend ^ 1u) & static_cast<std::uint32_t>(raw == 0) & static_cast<std::uint32_t>(size == next);
            sub_140493710(c, OrigStr(0x140c923f8));
            pos = next + len;
            iend = 1;
            continue;
        }
        {
            std::uint32_t c = (iend ^ 1u) & ihdr & static_cast<std::uint32_t>(tag != kACTL) &
                              static_cast<std::uint32_t>(tag != kFCTL) & static_cast<std::uint32_t>(tag != kFDAT);
            sub_140493710(c, OrigStr(0x140c92417));
            std::uint32_t c2 = 1;
            if ((name[0] & 0x20) == 0) c2 = Ld32(name) == kPLTE;
            sub_140493710(c2, OrigStr(0x140c92438));
        }
        pos = next + len;
        tag = Ld32(name);
        std::uint8_t sil;
        if (tag == kPLTE) {
            if ((plte | trns) == 0) {
                std::uint8_t dl = static_cast<std::uint8_t>((idat ^ 1) & static_cast<std::uint8_t>(raw != 0));
                plte = dl;
                if (dl != 0) {
                    if (len > 0x300) {
                        sub_140493710(0, OrigStr(0x140c92458));
                        if (Ld32(name) == kTRNS) {
                            sil = 0;
                            goto trns_check;
                        }
                    } else if (static_cast<std::uint32_t>(len * 0xaaaaaaabu) > 0x55555555u) {
                        sub_140493710(0, OrigStr(0x140c92458));
                        if (Ld32(name) == kTRNS) goto trns_fresh;
                    } else {
                        sub_140493710(1, OrigStr(0x140c92458));
                        if (Ld32(name) == kTRNS) goto trns_fresh;
                    }
                    trns = 0;
                    idat = 0;
                    continue;
                }
            }
            sub_140493710(0, OrigStr(0x140c92458));
            plte = 1;
            if (Ld32(name) != kTRNS) goto tail;
            goto trns_entry;
        }
        if (tag == kTRNS) goto trns_entry;
        goto tail;

    trns_entry:
        if (trns != 0 || idat != 0) {
            sil = 0;
            goto trns_check;
        }
    trns_fresh:
        sil = static_cast<std::uint8_t>(static_cast<std::uint8_t>(out->channels == 3) &
                                        static_cast<std::uint8_t>(raw == 0x06000000u));
        if (sil != 0) {
            if (name[4] != 0 || name[6] != 0)
                sil = 0;
            else
                sil = name[8] == 0;
        }
    trns_check : {
        sub_140493710(sil, OrigStr(0x140c92479));
        std::uint8_t b7 = name[7];
        std::uint8_t b9 = name[9];
        out->has_trns = 1;
        std::uint8_t b5 = name[5];
        trns = 1;
        out->trns_3 = b7;
        out->trns_1 = b5;
        out->trns_5 = b9;
    }
    tail:
        if (idat != 0) after_idat = idat;
    } while (pos < size);

    std::uint32_t fin = ihdr & idat & iend;
    std::uint32_t interlace = out->interlace;
    std::uint32_t w = out->width;
    std::uint32_t h = out->height;
    std::uint64_t ch = out->channels;
    sub_140493710(fin & 0xff, OrigStr(0x140c92265));
    std::uint64_t total;
    if (interlace == 0) {
        if (h == 0 || w == 0) return out;
        unsigned __int128 prod = static_cast<unsigned __int128>(static_cast<std::uint64_t>(w) * ch + 1) * h;
        if (static_cast<std::uint64_t>(prod >> 64) != 0) ThrowExcB(OrigStr(0x140c92397));
        total = static_cast<std::uint64_t>(prod);
    } else {
        const std::uint32_t* xs_t = GB_G(const std::uint32_t*, 0x140d05290);
        const std::uint32_t* ys_t = GB_G(const std::uint32_t*, 0x140d052a0);
        const std::uint32_t* yd_t = GB_G(const std::uint32_t*, 0x140d05280);
        const std::uint32_t* xd_t = GB_G(const std::uint32_t*, 0x140d05270);
        std::uint32_t wm1 = w - 1;
        std::uint32_t hm1 = h - 1;
        bool any = false;
        total = 0;
        for (int i = 0; i < 7; ++i) {
            std::uint32_t xs = xs_t[i];
            if (xs >= w) continue;
            std::uint32_t ys = ys_t[i];
            if (ys >= h) continue;
            std::uint32_t rows = (hm1 - ys) / yd_t[i];
            std::uint32_t cols = (wm1 - xs) / xd_t[i];
            std::uint64_t rowbytes = static_cast<std::uint64_t>(cols + 1) * ch + 1;
            unsigned __int128 prod = static_cast<unsigned __int128>(static_cast<std::uint32_t>(rows + 1)) * rowbytes;
            if (static_cast<std::uint64_t>(prod >> 64) != 0) ThrowExcB(OrigStr(0x140c92397));
            std::uint64_t lo = static_cast<std::uint64_t>(prod);
            std::uint64_t sum = total + lo;
            if (sum < total) ThrowExcB(OrigStr(0x140c92496));
            total = sum;
            any = true;
        }
        if (!any) return out;
    }
    out->filtered_size = total;
    return out;
}
GB_HOOK(0x14062dfe0, gt::testharness::ValidatePng)

// ---------------------------------------------------------------------------
// FixtureConfig destructor
namespace {
inline void DisposeStr(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}
template <class T>
inline void FreeVecStorage(gt::b396::RawVec<T>* v) {
    T* b = v->begin;
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) - reinterpret_cast<char*>(b)));
}
inline void DestroyPairVec(gt::b396::RawVec<StringPair>* v) {
    StringPair* e = v->end;
    StringPair* it = v->begin;
    if (e != it) {
        do {
            DisposeStr(&it->second);
            DisposeStr(&it->first);
            ++it;
        } while (e != it);
    }
    FreeVecStorage(v);
}
}  // namespace

void FixtureConfigDestroy(FixtureConfig* c) {
    DestroyPairVec(&c->pairs_d0);
    DestroyPairVec(&c->pairs_b8);
    DisposeStr(&c->s_98);
    DestroyPairVec(&c->pairs_80);
    {
        RawString* e = c->strings_68.end;
        RawString* it = c->strings_68.begin;
        if (e != it) {
            do {
                DisposeStr(it);
                ++it;
            } while (e != it);
        }
        FreeVecStorage(&c->strings_68);
    }
    DisposeStr(&c->s_48);
    DisposeStr(&c->s_20);
    DisposeStr(&c->s_00);
}
GB_HOOK(0x14062e910, gt::testharness::FixtureConfigDestroy)

void FixtureConfigExDestroy(FixtureConfigEx* c) {
    {
        StringPairBuf* e = c->items_140.end;
        StringPairBuf* it = c->items_140.begin;
        if (e != it) {
            do {
                std::uint8_t* d = it->data.begin;
                if (d != nullptr)
                    sub_140af1ff0(d, static_cast<std::uint64_t>(it->data.cap - d));
                DisposeStr(&it->b);
                DisposeStr(&it->a);
                ++it;
            } while (e != it);
        }
        FreeVecStorage(&c->items_140);
    }
    {
        StringTriple* e = c->triples_128.end;
        StringTriple* it = c->triples_128.begin;
        if (e != it) {
            do {
                DisposeStr(&it->c);
                DisposeStr(&it->b);
                DisposeStr(&it->a);
                ++it;
            } while (e != it);
        }
        FreeVecStorage(&c->triples_128);
    }
    DisposeStr(&c->s_108);
    DisposeStr(&c->s_e8);
    sub_14062e910(&c->base);
}
GB_HOOK(0x14062eb40, gt::testharness::FixtureConfigExDestroy)

// Throws std::runtime_error unless the native crafting Lua runtime is in
// state 1; the message is the last recorded error or "native crafting Lua
// unavailable".
void* RequireNativeCraftingLua(char** owner) {
    char* rt = *owner;
    if (*reinterpret_cast<std::int32_t*>(rt + 0x5f8) == 1) return rt;
    void* e = sub_140af2120(0x10);
    ExcFreeGuard fg{e};
    char* o = *owner;
    RawString* end = *reinterpret_cast<RawString**>(o + 0x7e0);
    RawString tmp;
    if (*reinterpret_cast<RawString**>(o + 0x7d8) == end) {
        char alloc_tag;
        sub_140075c40(&tmp, OrigStr(0x140c924b8), &alloc_tag);  // "native crafting Lua unavailable"
    } else {
        tmp.p = tmp.buf;
        sub_1400883a0(&tmp, end[-1].p, end[-1].n);
    }
    {
        StrDisposeGuard sg{&tmp};
        sub_140abd6b0(e, &tmp);
        sg.on = false;
    }
    sub_140acf650(&tmp);
    fg.on = false;
    sub_140af2760(e, GB_G(void*, 0x140d06a80), &sub_140abd840);
}
GB_HOOK(0x14062ecc0, gt::testharness::RequireNativeCraftingLua)

// FixtureConfig copy constructor
namespace {
template <class T>
inline T* AllocVec(gt::b396::RawVec<T>* d, std::uint64_t bytes) {
    d->cap = nullptr;
    d->begin = nullptr;
    d->end = nullptr;
    T* p = nullptr;
    if (bytes != 0) p = static_cast<T*>(sub_140af2030(bytes));
    d->begin = p;
    d->end = p;
    d->cap = reinterpret_cast<T*>(reinterpret_cast<char*>(p) + bytes);
    return p;
}
inline std::uint64_t VecBytes(const void* b, const void* e) {
    return static_cast<std::uint64_t>(static_cast<const char*>(e) - static_cast<const char*>(b));
}
struct UninitGuard {      // layout of the original _UninitDestroyGuard
    StringPair* first;
    StringPair** cur;
};
}  // namespace

void FixtureConfigCopy(FixtureConfig* d, const FixtureConfig* s) {
    d->s_00.p = d->s_00.buf;
    sub_1400883a0(&d->s_00, s->s_00.p, s->s_00.n);
    StrDisposeGuard g_s00{&d->s_00};
    d->s_20.p = d->s_20.buf;
    sub_1400883a0(&d->s_20, s->s_20.p, s->s_20.n);
    StrDisposeGuard g_s20{&d->s_20};
    d->value_40 = s->value_40;
    d->s_48.p = d->s_48.buf;
    sub_1400883a0(&d->s_48, s->s_48.p, s->s_48.n);
    StrDisposeGuard g_s48{&d->s_48};

    // vector<string> at +0x68
    {
        RawString* start = AllocVec(&d->strings_68, VecBytes(s->strings_68.begin, s->strings_68.end));
        RawString* cur = start;
        struct Pad {
            FixtureConfig* d;
            RawString* start;
            RawString** cur;
            bool on;
            ~Pad() {
                if (!on) return;
                for (RawString* it = start; it != *cur; ++it) sub_140acf650(it);
                FreeVecStorage(&d->strings_68);
            }
        } pad{d, start, &cur, true};
        for (const RawString* it = s->strings_68.begin; it != s->strings_68.end; ++it) {
            CopyStringInl(cur, it);
            ++cur;
        }
        pad.on = false;
        d->strings_68.end = cur;
    }
    CallGuard g_v68{&sub_1400776c0, &d->strings_68};

    // vector<pair<string,string>> at +0x80 (_UninitDestroyGuard 0x140b8107a)
    {
        StringPair* start = AllocVec(&d->pairs_80, VecBytes(s->pairs_80.begin, s->pairs_80.end));
        StringPair* cur = start;
        UninitGuard ug{start, &cur};
        struct Pad {
            FixtureConfig* d;
            UninitGuard* ug;
            StringPair** cur;
            bool first_done;
            bool on;
            ~Pad() {
                if (!on) return;
                if (first_done) sub_140acf650(&(*cur)->first);
                sub_140b8107a(ug);
                FreeVecStorage(&d->pairs_80);
            }
        } pad{d, &ug, &cur, false, true};
        for (const StringPair* it = s->pairs_80.begin; it != s->pairs_80.end; ++it) {
            CopyStringInl(&cur->first, &it->first);
            pad.first_done = true;
            CopyStringInl(&cur->second, &it->second);
            pad.first_done = false;
            ++cur;
        }
        pad.on = false;
        d->pairs_80.end = cur;
    }
    CallGuard g_v80{&sub_140b80e30, &d->pairs_80};

    d->s_98.p = d->s_98.buf;
    sub_1400883a0(&d->s_98, s->s_98.p, s->s_98.n);
    StrDisposeGuard g_s98{&d->s_98};

    // vector<pair<string,string>> at +0xb8 (manual cleanup)
    {
        StringPair* start = AllocVec(&d->pairs_b8, VecBytes(s->pairs_b8.begin, s->pairs_b8.end));
        StringPair* cur = start;
        struct Pad {
            FixtureConfig* d;
            StringPair* start;
            StringPair** cur;
            bool first_done;
            bool on;
            ~Pad() {
                if (!on) return;
                if (first_done) sub_140acf650(&(*cur)->first);
                for (StringPair* it = start; it != *cur; ++it) {
                    sub_140acf650(&it->second);
                    sub_140acf650(&it->first);
                }
                FreeVecStorage(&d->pairs_b8);
            }
        } pad{d, start, &cur, false, true};
        for (const StringPair* it = s->pairs_b8.begin; it != s->pairs_b8.end; ++it) {
            CopyStringInl(&cur->first, &it->first);
            pad.first_done = true;
            CopyStringInl(&cur->second, &it->second);
            pad.first_done = false;
            ++cur;
        }
        pad.on = false;
        d->pairs_b8.end = cur;
    }
    CallGuard g_vb8{&sub_140b80f4a, &d->pairs_b8};

    // vector<pair<string,string>> at +0xd0 (_UninitDestroyGuard 0x140b80ea6)
    {
        StringPair* start = AllocVec(&d->pairs_d0, VecBytes(s->pairs_d0.begin, s->pairs_d0.end));
        StringPair* cur = start;
        UninitGuard ug{start, &cur};
        struct Pad {
            FixtureConfig* d;
            UninitGuard* ug;
            StringPair** cur;
            bool first_done;
            bool on;
            ~Pad() {
                if (!on) return;
                if (first_done) sub_140acf650(&(*cur)->first);
                sub_140b80ea6(ug);
                FreeVecStorage(&d->pairs_d0);
            }
        } pad{d, &ug, &cur, false, true};
        for (const StringPair* it = s->pairs_d0.begin; it != s->pairs_d0.end; ++it) {
            CopyStringInl(&cur->first, &it->first);
            pad.first_done = true;
            CopyStringInl(&cur->second, &it->second);
            pad.first_done = false;
            ++cur;
        }
        pad.on = false;
        d->pairs_d0.end = cur;
    }
    g_vb8.on = false;
    g_s98.on = false;
    g_v80.on = false;
    g_v68.on = false;
    g_s48.on = false;
    g_s20.on = false;
    g_s00.on = false;
}
GB_HOOK(0x14062eda0, gt::testharness::FixtureConfigCopy)

}  // namespace gt::testharness
