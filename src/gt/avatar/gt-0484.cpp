// Batch gt-0484 (index 483): 0x140805c50 .. 0x140809520 (avatar / players / pets).
// gt::NativePetBattleRender / NativePetBattleOwners std::function managers and
// invokers (typeinfo names from RTTI), the pet battle storage lookups that throw
// std::out_of_range / std::logic_error, a map<u64,...> _M_get_insert_unique_pos,
// pet slot / string slot resets and a 0x48-byte object destructor pair.
// Translated from the assembly (out/cache/text.dis), cross-checked with Hex-Rays.
#include <cstddef>
#include <cstdint>
#include <utility>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_483_types.hpp"

using gt::enet::RawStdFunction;
using gt::enet::RawString;
using gt::enet::SpCountedBase;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                      // std::__throw_bad_function_call
void sub_140aa9330(void* exc, const char* what);                        // std::out_of_range(const char*)
void sub_140aa9490(void* exc);                                          // ~out_of_range()
void sub_140aa5ba0(void* exc, const char* what);                        // std::logic_error(const char*)
void sub_140aa5e20(void* exc);                                          // ~logic_error()
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
void* sub_140aec1b0(void* node);                                        // _Rb_tree_decrement

// game code
std::uint64_t sub_1407fcaa0(void* data, std::uint32_t value);
std::uint64_t sub_140804f20(void* p);
std::uint64_t sub_1407f4020(void* p, std::uint64_t a2, std::uint32_t a3);
void sub_1407fc280(void* p);
void sub_1407f6a80(void* self, void* a2, std::uint32_t a3, void* a4);  // 0x1c0-byte object ctor
void sub_140284ee0(void* p);
void sub_1407c7e80(void* p, std::uint64_t a2, std::uint32_t a3);
void sub_1407c73b0(void* p);                                            // pet object deleting dtor (vtable slot 1)
void sub_14080f950(void* p);                                            // 0xc0-byte object deleting dtor
void sub_1400014a0(void* p);                                            // _Sp_counted_base::_M_destroy default
}

namespace gt::avatar {

namespace {

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// throw std::out_of_range(msg)   (typeinfo pointer read from 0x140d06a60)
[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa9330(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// throw std::logic_error(msg)   (typeinfo pointer read from 0x140d06a10)
[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa5ba0(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

inline const char* kMsgStringSlot() { return GB_GP(const char, 0x140cba7c0); }    // "pet battle player string slot"
inline const char* kMsgRendererSide() { return GB_GP(const char, 0x140cba7de); }  // "pet battle renderer side"
inline const char* kMsgNotConstructed() { return GB_GP(const char, 0x140cba7f8); }  // "pet battle storage was not constructed by the native owners"
inline const char* kMsgRendererNotConstructed() { return GB_GP(const char, 0x140cba838); }  // "pet battle renderer is not constructed"
inline const char* kMsgStringOffset() { return GB_GP(const char, 0x140cba85f); }  // "pet battle string offset"
inline const char* kMsgPlayerWord() { return GB_GP(const char, 0x140cba878); }    // "battle player word"
inline const char* kMsgPetOffset() { return GB_GP(const char, 0x140cba909); }     // "pet battle player pet offset"

// lower_bound on the storage map (header at owner+0x1488, root at owner+0x1490);
// nullptr when the key is absent.
inline PbMapNode* FindStorage(std::uint8_t* owner, std::uint64_t key) {
    PbMapNode* x = GB_FIELD(PbMapNode*, owner, 0x1490);
    if (x == nullptr) return nullptr;
    PbMapNode* hdr = reinterpret_cast<PbMapNode*>(owner + 0x1488);
    PbMapNode* y = hdr;
    do {
        while (true) {
            PbMapNode* l = x->left;
            PbMapNode* r = x->right;
            if (x->key >= key) {
                y = x;
                x = l;
                break;
            }
            x = r;
            if (r == nullptr) goto done;
        }
    } while (x != nullptr);
done:
    if (hdr == y || key < y->key) return nullptr;
    return y;
}

// Player string slot selected by a field offset (0, 0xc, 0x26c, 0x16bc).
inline RawString* PlayerStringSlot(std::uint8_t* base, std::uint32_t k) {
    if (k == 0x26c) return reinterpret_cast<RawString*>(base + 0x40);
    if (k > 0x26c) {
        if (k != 0x16bc) ThrowOutOfRange(kMsgStringSlot());
        return reinterpret_cast<RawString*>(base + 0x60);
    }
    if (k != 0) {
        if (k != 0xc) ThrowOutOfRange(kMsgStringSlot());
        return reinterpret_cast<RawString*>(base + 0x20);
    }
    if (base == nullptr) ThrowOutOfRange(kMsgStringSlot());
    return reinterpret_cast<RawString*>(base);
}

// Local-storage functor manager: op 0 -> typeinfo, 1 -> pointer to functor,
// 2 -> copy N bytes, 3 -> nothing.
template <std::uint64_t kTypeinfo, int kBytes>
inline std::uint64_t LocalManager(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_GP(char, kTypeinfo);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        if (kBytes == 16) {
            dest[0] = src[0];
            dest[1] = src[1];
        } else {
            dest[0] = src[0];
        }
    }
    return 0;
}

// Heap-stored trivially copyable functor manager.
template <std::uint64_t kTypeinfo, int kBytes>
inline std::uint64_t HeapPodManager(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_GP(char, kTypeinfo);
        return 0;
    }
    switch (op) {
    case 1:
        *dest = *src;
        break;
    case 2: {
        std::uint64_t* s = static_cast<std::uint64_t*>(*src);
        std::uint64_t* n = static_cast<std::uint64_t*>(sub_140af2030(kBytes));
        for (int i = 0; i < kBytes / 8; ++i) n[i] = s[i];
        *dest = n;
        break;
    }
    case 3: {
        void* p = *dest;
        if (p != nullptr) sub_140af1ff0(p, kBytes);
        break;
    }
    default:
        break;
    }
    return 0;
}

// Destroys a partly constructed PbScopeFunctor if the wrapped manager's clone throws.
struct ScopeCloneGuard {
    PbScopeFunctor* n;
    ~ScopeCloneGuard() {
        if (n != nullptr) {
            if (n->fn.manager != nullptr) n->fn.manager(&n->fn, &n->fn, 3);
            sub_140af1ff0(n, 0x28);
        }
    }
};

// Manager of the heap-stored {owner, std::function} functor.
template <std::uint64_t kTypeinfo>
inline std::uint64_t ScopeManager(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_GP(char, kTypeinfo);
        return 0;
    }
    switch (op) {
    case 1:
        *dest = *src;
        break;
    case 2: {
        PbScopeFunctor* s = static_cast<PbScopeFunctor*>(*src);
        PbScopeFunctor* n = static_cast<PbScopeFunctor*>(sub_140af2030(0x28));
        n->fn.manager = nullptr;
        n->fn.invoker = nullptr;
        n->owner = s->owner;
        n->fn.storage[0] = 0;
        n->fn.storage[1] = 0;
        if (s->fn.manager != nullptr) {
            ScopeCloneGuard guard{n};
            s->fn.manager(&n->fn, &s->fn, 2);
            guard.n = nullptr;
            n->fn.manager = s->fn.manager;
            n->fn.invoker = s->fn.invoker;
        }
        *dest = n;
        break;
    }
    case 3: {
        PbScopeFunctor* p = static_cast<PbScopeFunctor*>(*dest);
        if (p != nullptr) {
            if (p->fn.manager != nullptr) p->fn.manager(&p->fn, &p->fn, 3);
            sub_140af1ff0(p, 0x28);
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

// Scope<Args...> lambda: owner->current_storage(+0x1350) = &storage; fn(storage, args...).
// All Args are 4-byte values (int / ePetStatusType / float bits) copied to locals.
template <std::size_t... I, class... A>
inline std::uint64_t ScopeInvokeImpl(std::index_sequence<I...>, void* const* data, void* storage,
                                     A*... args) {
    PbScopeFunctor* f = static_cast<PbScopeFunctor*>(*data);
    std::uint32_t v[sizeof...(A)] = {*args...};
    GB_FIELD(void*, f->owner, 0x1350) = storage;
    if (f->fn.manager == nullptr) sub_140b99cb0();
    using Inv = std::uint64_t (*)(void*, void*, decltype(&v[I])...);
    return reinterpret_cast<Inv>(f->fn.invoker)(&f->fn, storage, &v[I]...);
}

template <class... A>
inline std::uint64_t ScopeInvoke(void* const* data, void* storage, A*... args) {
    return ScopeInvokeImpl(std::index_sequence_for<A...>{}, data, storage, args...);
}

using U32 = std::uint32_t;
using VoidFn = void (*)(void*);

}  // namespace

// ---- NativePetBattleRender::RenderHUD lambdas: std::function managers (local storage) ----

// RenderHUD(...)::{lambda(unsigned int)#1}  (16-byte functor)
std::uint64_t sub_140805c50(void** dest, void** src, int op) {
    return LocalManager<0x140cbbd40, 16>(dest, src, op);
}
// RenderHUD(...)::{lambda(void)#2}
std::uint64_t sub_140805c90(void** dest, void** src, int op) {
    return LocalManager<0x140cbbd30, 8>(dest, src, op);
}
// RenderHUD(...)::{lambda(unsigned int)#3}
std::uint64_t sub_140805cd0(void** dest, void** src, int op) {
    return LocalManager<0x140cbbd20, 8>(dest, src, op);
}
// RenderHUD(...)::{lambda(unsigned int, unsigned int)#1}
std::uint64_t sub_140805d10(void** dest, void** src, int op) {
    return LocalManager<0x140cbbd10, 8>(dest, src, op);
}

// Clears the player string slot selected by *key (std::string::clear()).
// Returns the slot pointer (the value left in rax by the original).
std::uint64_t sub_140805d50(std::uint8_t** data, const std::uint32_t* key) {
    RawString* s = PlayerStringSlot(*data, *key);
    s->p[0] = 0;
    s->n = 0;
    return reinterpret_cast<std::uint64_t>(s);
}

// Renderer of side *side (0/1) of the storage keyed by key.
std::uint64_t sub_140805e00(std::uint8_t** data, std::uint64_t key, const std::uint32_t* side) {
    std::uint32_t s = *side;
    std::uint8_t* owner = *data;
    if (s > 1) ThrowOutOfRange(kMsgRendererSide());
    PbMapNode* node = FindStorage(owner, key);
    if (node == nullptr) ThrowOutOfRange(kMsgNotConstructed());
    std::uint64_t* r = GB_FIELD(std::uint64_t*, node->value + static_cast<std::uint64_t>(s) * 0x1e0, 0xa0);
    if (r == nullptr) ThrowLogicError(kMsgRendererNotConstructed());
    return *r;
}

// Storage(key)->+0x3d0
std::uint64_t sub_140805f30(std::uint8_t** data, std::uint64_t key) {
    PbMapNode* node = FindStorage(*data, key);
    if (node == nullptr) ThrowOutOfRange(kMsgNotConstructed());
    return GB_FIELD(std::uint64_t, node->value, 0x3d0);
}

// Address of the player string selected by a storage field offset.
std::uint64_t sub_140805ff0(std::uint8_t** data, std::uint64_t key, const std::uint32_t* offset) {
    std::uint32_t off = *offset;
    std::uint8_t* owner = *data;
    if (off <= 0x13) ThrowOutOfRange(kMsgStringOffset());
    PbMapNode* node = FindStorage(owner, key);
    if (node == nullptr) ThrowOutOfRange(kMsgNotConstructed());
    std::uint32_t k = off - 0x14 - (off >= 0x16d8 ? 0x16c4u : 0u);
    std::uint64_t adj = off > 0x16d7 ? 0 : 0xfffffffffffffe20ull;
    std::uint64_t base = reinterpret_cast<std::uint64_t>(node->value);
    if (k == 0x26c) return base + adj + 0x230;
    if (k > 0x26c) {
        if (k != 0x16bc) ThrowOutOfRange(kMsgStringOffset());
        return base + adj + 0x250;
    }
    if (k != 0) {
        if (k == 0xc) return base + adj + 0x210;
        ThrowOutOfRange(kMsgStringOffset());
    }
    return base + adj + 0x1f0;
}

// ---- Scope<...> lambda invokers ----

// Scope<>: fn(storage)
std::uint64_t sub_1408061c0(void* const* data, void* storage) {
    PbScopeFunctor* f = static_cast<PbScopeFunctor*>(*data);
    GB_FIELD(void*, f->owner, 0x1350) = storage;
    if (f->fn.manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<std::uint64_t (*)(void*, void*)>(f->fn.invoker)(&f->fn, storage);
}

std::uint64_t sub_1408061f0(void* const* data, void* storage, U32* a, U32* b, U32* c, U32* d) {
    return ScopeInvoke(data, storage, a, b, c, d);
}

std::uint64_t sub_140806270(void* const* data, void* storage, U32* a, U32* b, U32* c, U32* d,
                            U32* e, U32* f) {
    return ScopeInvoke(data, storage, a, b, c, d, e, f);
}

std::uint64_t sub_140806320(void* const* data, void* storage, U32* a, U32* b, U32* c, U32* d) {
    return ScopeInvoke(data, storage, a, b, c, d);
}

std::uint64_t sub_1408063a0(void* const* data, void* storage, U32* a, U32* b) {
    return ScopeInvoke(data, storage, a, b);
}

std::uint64_t sub_1408063f0(void* const* data, void* storage, U32* a, U32* b, U32* c, U32* d,
                            U32* e) {
    return ScopeInvoke(data, storage, a, b, c, d, e);
}

std::uint64_t sub_140806490(void* const* data, void* storage, U32* a, U32* b) {
    return ScopeInvoke(data, storage, a, b);
}

// last argument is a float (copied with movss; bit pattern preserved)
std::uint64_t sub_1408064e0(void* const* data, void* storage, U32* a, U32* b, U32* c, U32* d,
                            U32* e) {
    return ScopeInvoke(data, storage, a, b, c, d, e);
}

// Stores a 32-bit word at byte offset `offset` of the battle player buffer
// (self+0x1740, or self itself), then calls arg->fn(offset).
std::uint64_t sub_140806580(std::uint8_t* self, PbWordArg* arg, std::uint32_t offset) {
    std::uint32_t value = arg->value;
    std::uint64_t size = GB_FIELD(std::uint64_t, self, 0x1748);
    if (size - 4 < static_cast<std::uint64_t>(offset)) ThrowOutOfRange(kMsgPlayerWord());
    std::uint8_t* buf = GB_FIELD(std::uint8_t*, self, 0x1740);
    if (buf == nullptr) buf = self;
    buf[offset] = static_cast<std::uint8_t>(value);
    buf[offset + 1] = static_cast<std::uint8_t>(value >> 8);
    buf[offset + 2] = static_cast<std::uint8_t>(value >> 16);
    buf[offset + 3] = static_cast<std::uint8_t>(value >> 24);
    std::uint32_t off_copy = offset;
    if (arg->fn.manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<std::uint64_t (*)(void*, std::uint32_t*)>(arg->fn.invoker)(&arg->fn, &off_copy);
}

// NativePetBattleOwners::ConstructPlayer(unsigned int)::{lambda(void)#1}  (heap, 32 bytes)
std::uint64_t sub_140806640(void** dest, void** src, int op) {
    return HeapPodManager<0x140cbbea8, 0x20>(dest, src, op);
}

// NativePetBattleOwners::Bind(PetBattleEventServices&)::{lambda(int, const unsigned char*, unsigned long long)#1}
std::uint64_t sub_1408066d0(void** dest, void** src, int op) { return ScopeManager<0x140cbbe40>(dest, src, op); }
// Scope<>
std::uint64_t sub_140806810(void** dest, void** src, int op) { return ScopeManager<0x140cbbe00>(dest, src, op); }
// Scope<int,int,int,int>
std::uint64_t sub_140806950(void** dest, void** src, int op) { return ScopeManager<0x140cbbdf0>(dest, src, op); }
// Scope<int,int,int,int,int,int>
std::uint64_t sub_140806a90(void** dest, void** src, int op) { return ScopeManager<0x140cbbde0>(dest, src, op); }
// Scope<int,ePetStatusType,int,int>
std::uint64_t sub_140806bd0(void** dest, void** src, int op) { return ScopeManager<0x140cbbdd0>(dest, src, op); }
// Scope<int,ePetStatusType>
std::uint64_t sub_140806d10(void** dest, void** src, int op) { return ScopeManager<0x140cbbdc0>(dest, src, op); }
// Scope<int,int,int,int,int>
std::uint64_t sub_140806e50(void** dest, void** src, int op) { return ScopeManager<0x140cbbdb0>(dest, src, op); }
// Scope<ePetStatusType,int>
std::uint64_t sub_140806f90(void** dest, void** src, int op) { return ScopeManager<0x140cbbda0>(dest, src, op); }
// Scope<int,int,int,int,float>
std::uint64_t sub_1408070d0(void** dest, void** src, int op) { return ScopeManager<0x140cbbd90>(dest, src, op); }

// NativePetBattleRender::RenderWorld(bool, int, const std::function<...>&)
//   ::{lambda(unsigned int, unsigned int, unsigned int, bool, float)#1}  (heap, 24 bytes)
std::uint64_t sub_140807210(void** dest, void** src, int op) {
    return HeapPodManager<0x140cbbd50, 0x18>(dest, src, op);
}

std::uint64_t sub_1408072a0(void* data, const std::uint32_t* value) {
    return sub_1407fcaa0(data, *value);
}

// std::_Rb_tree<u64, ...>::_M_get_insert_unique_pos(const u64&)
PbNodePair* sub_1408072b0(PbNodePair* result, PbMapTree* tree, std::uint64_t key) {
    PbMapNode* x = tree->header.parent; // root (+0x10)
    PbMapNode* y;
    PbMapNode* j;
    std::uint64_t jkey;
    if (x != nullptr) {
        bool comp;
        do {
            y = x;
            jkey = y->key;
            comp = key < jkey;
            x = comp ? y->left : y->right;
        } while (x != nullptr);
        j = y;
        if (!comp) goto check;
    } else {
        y = &tree->header;
    }
    if (y == tree->header.left) {       // leftmost (+0x18)
        result->second = y;
        result->first = nullptr;
        return result;
    }
    j = static_cast<PbMapNode*>(sub_140aec1b0(y));
    jkey = j->key;
check:
    if (jkey < key) {
        result->second = y;
        result->first = nullptr;
    } else {
        result->second = nullptr;
        result->first = j;
    }
    return result;
}

std::uint64_t sub_140808860(void** data) {
    return sub_140804f20(*data);
}

// player string slot = std::string()   (move-assign of an empty string)
void sub_140808870(std::uint8_t** data, const std::uint32_t* key) {
    RawString* s = PlayerStringSlot(*data, *key);
    char* p = s->p;
    std::uint64_t tmp_cap;
    reinterpret_cast<char*>(&tmp_cap)[0] = 0;
    char* tmp = reinterpret_cast<char*>(&tmp_cap);
    if (p == s->buf) {
        if (s->n != 0) {
            s->buf[0] = 0;
            s->n = 0;
            return;
        }
        p = tmp;
    } else {
        std::uint64_t cap = s->cap;
        s->buf[0] = 0;
        s->p = s->buf;
        tmp_cap = cap;
    }
    s->n = 0;
    if (p != tmp) sub_140af1ff0(p, tmp_cap + 1);
}

// Releases the pet pointer of the player (offset 0x24 -> +0x80, 0x284 -> +0x88).
void sub_140808980(std::uint8_t** data, const std::uint32_t* offset) {
    std::uint32_t off = *offset;
    std::uint8_t* base = *data;
    bool second = off != 0x24;
    if (off != 0x284 && second) ThrowOutOfRange(kMsgPetOffset());
    std::uint8_t** slot = reinterpret_cast<std::uint8_t**>(base + 0x80 + 8 * static_cast<std::uint64_t>(second));
    std::uint8_t* pet = *slot;
    *slot = nullptr;
    if (pet == nullptr) return;
    void* dtor = GB_FIELD(void*, GB_FIELD(void*, pet, 0), 0x8);
    if (dtor != reinterpret_cast<void*>(&sub_1407c73b0)) {
        reinterpret_cast<void (*)(void*)>(dtor)(pet);
        return;
    }
    std::uint8_t* d = GB_FIELD(std::uint8_t*, pet, 0x238);
    if (d == nullptr) d = pet + 8;
    d[0] = 0x30;
    d = GB_FIELD(std::uint8_t*, pet, 0x238);
    if (d == nullptr) d = pet + 8;
    d[1] = 0xc1;
    d = GB_FIELD(std::uint8_t*, pet, 0x238);
    if (d == nullptr) d = pet + 8;
    d[2] = 0x51;
    d = GB_FIELD(std::uint8_t*, pet, 0x238);
    if (d == nullptr) d = pet + 8;
    d[3] = 0;
    char* sp = GB_FIELD(char*, pet, 0x248);
    if (sp != reinterpret_cast<char*>(pet + 0x258)) sub_140af1ff0(sp, GB_FIELD(std::uint64_t, pet, 0x258) + 1);
    sub_140af1ff0(pet, 0x268);
}

// lambda: sub_1407fc280(captured->+0); fn(int, u64, u64)
std::uint64_t sub_1408092b0(void* const* data, const std::int32_t* a, const std::uint64_t* b,
                            const std::uint64_t* c) {
    PbScopeFunctor* f = static_cast<PbScopeFunctor*>(*data);
    std::uint64_t vc = *c;
    std::uint64_t vb = *b;
    std::int32_t va = *a;
    sub_1407fc280(f->owner);
    std::int32_t ca = va;
    std::uint64_t cb = vb;
    std::uint64_t cc = vc;
    if (f->fn.manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<std::uint64_t (*)(void*, std::int32_t*, std::uint64_t*, std::uint64_t*)>(
        f->fn.invoker)(&f->fn, &ca, &cb, &cc);
}

std::uint64_t sub_140809310(void** data, std::uint64_t a2, const std::uint32_t* a3) {
    return sub_1407f4020(*data, a2, *a3);
}

namespace {

// Shared body of the 0x48-byte object destructor (vtable 0x140cbbd00).
inline void Obj48Destroy(std::uint8_t* self, bool deleting) {
    GB_FIELD(void*, self, 0) = GB_GP(char, 0x140cbbd00);
    *GB_FIELD(std::uint32_t*, self, 0x18) = 0x51bcf8;
    std::uint8_t* owned = GB_FIELD(std::uint8_t*, self, 0x40);
    if (owned != nullptr) {
        std::uint8_t* o38 = GB_FIELD(std::uint8_t*, self, 0x38);
        if (GB_FIELD(void*, o38, 0xb0) != nullptr)
            GB_FIELD(VoidFn, o38, 0xb8)(o38 + 0xa0);
        void* dtor = GB_FIELD(void*, GB_FIELD(void*, owned, 0), 0x8);
        if (dtor == reinterpret_cast<void*>(&sub_14080f950)) {
            GB_FIELD(void*, owned, 0) = GB_G(char*, 0x140d08060) + 0x10;
            void* member = owned + 8;
            GB_VCALL(void(void*), member, 0x0)(member);
            sub_140af1ff0(owned, 0xc0);
        } else {
            reinterpret_cast<void (*)(void*)>(dtor)(owned);
        }
    }
    std::uint8_t* o30 = GB_FIELD(std::uint8_t*, self, 0x30);
    if (GB_FIELD(void*, o30, 0xd0) != nullptr)
        GB_FIELD(VoidFn, o30, 0xd8)(o30 + 0xc0);
    SpCountedBase* c = GB_FIELD(SpCountedBase*, self, 0x10);
    if (c != nullptr && __atomic_sub_fetch(&c->use_count, 1, __ATOMIC_ACQ_REL) == 0) {
        GB_VCALL(void(void*), c, 0x10)(c);
        if (__atomic_sub_fetch(&c->weak_count, 1, __ATOMIC_ACQ_REL) == 0) {
            void* destroy = reinterpret_cast<void*>(c->vtable[3]);
            if (destroy == reinterpret_cast<void*>(&sub_1400014a0))
                GB_VCALL(void(void*), c, 0x8)(c);
            else
                reinterpret_cast<void (*)(void*)>(destroy)(c);
        }
    }
    if (deleting) sub_140af1ff0(self, 0x48);
}

// Destroys the 0x1c0-byte object (left in its holder) if its ctor throws.
struct Obj1c0Guard {
    void* p;
    ~Obj1c0Guard() {
        if (p != nullptr) sub_140af1ff0(p, 0x1c0);
    }
};

}  // namespace

// destructor (vtable 0x140cbbd00)
void sub_140809320(std::uint8_t* self) { Obj48Destroy(self, false); }

// deleting destructor (vtable 0x140cbbd00)
void sub_140809420(std::uint8_t* self) { Obj48Destroy(self, true); }

// lambda: holder->+0x90 = new Obj1c0(y+0x1750, u32, x+0x1e0); destroy the old one.
void sub_140809520(std::uint8_t** data) {
    std::uint8_t* cap = *data;
    std::uint32_t a3 = GB_FIELD(std::uint32_t, cap, 0x18);
    std::uint8_t* a4 = GB_FIELD(std::uint8_t*, cap, 0x0) + 0x1e0;
    std::uint8_t* a2 = GB_FIELD(std::uint8_t*, cap, 0x10) + 0x1750;
    void* obj = sub_140af2030(0x1c0);
    {
        Obj1c0Guard guard{obj};
        sub_1407f6a80(obj, a2, a3, a4);
        guard.p = nullptr;
    }
    std::uint8_t* holder = GB_FIELD(std::uint8_t*, cap, 0x8);
    std::uint8_t* old = GB_FIELD(std::uint8_t*, holder, 0x90);
    GB_FIELD(void*, holder, 0x90) = obj;
    if (old == nullptr) return;
    sub_140284ee0(GB_FIELD(void*, old, 0x190));
    void* v120 = GB_FIELD(void*, old, 0x120);
    if (v120 != nullptr)
        sub_140af1ff0(v120, GB_FIELD(std::uint64_t, old, 0x130) - reinterpret_cast<std::uint64_t>(v120));
    void* vb8 = GB_FIELD(void*, old, 0xb8);
    if (vb8 != nullptr) sub_140af1ff0(vb8, 0xc0);
    RawStdFunction* f98 = reinterpret_cast<RawStdFunction*>(old + 0x98);
    if (f98->manager != nullptr) f98->manager(f98, f98, 3);
    std::uint8_t* pet = GB_FIELD(std::uint8_t*, old, 0x90);
    if (pet != nullptr) {
        void* dtor = GB_FIELD(void*, GB_FIELD(void*, pet, 0), 0x8);
        if (dtor == reinterpret_cast<void*>(&sub_1407c73b0)) {
            GB_FIELD(void*, pet, 0) = GB_G(char*, 0x140d08070) + 0x10;
            sub_1407c7e80(pet, 0, 0x51c130);
            char* sp = GB_FIELD(char*, pet, 0x248);
            if (sp != reinterpret_cast<char*>(pet + 0x258))
                sub_140af1ff0(sp, GB_FIELD(std::uint64_t, pet, 0x258) + 1);
            sub_140af1ff0(pet, 0x268);
        } else {
            reinterpret_cast<void (*)(void*)>(dtor)(pet);
        }
    }
    for (std::uint64_t off : {0x68ull, 0x48ull, 0x28ull, 0x08ull}) {
        RawStdFunction* f = reinterpret_cast<RawStdFunction*>(old + off);
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
    sub_140af1ff0(old, 0x1c0);
}

}  // namespace gt::avatar

GB_HOOK(0x140805c50, gt::avatar::sub_140805c50)
GB_HOOK(0x140805c90, gt::avatar::sub_140805c90)
GB_HOOK(0x140805cd0, gt::avatar::sub_140805cd0)
GB_HOOK(0x140805d10, gt::avatar::sub_140805d10)
GB_HOOK(0x140805d50, gt::avatar::sub_140805d50)
GB_HOOK(0x140805e00, gt::avatar::sub_140805e00)
GB_HOOK(0x140805f30, gt::avatar::sub_140805f30)
GB_HOOK(0x140805ff0, gt::avatar::sub_140805ff0)
GB_HOOK(0x1408061c0, gt::avatar::sub_1408061c0)
GB_HOOK(0x1408061f0, gt::avatar::sub_1408061f0)
GB_HOOK(0x140806270, gt::avatar::sub_140806270)
GB_HOOK(0x140806320, gt::avatar::sub_140806320)
GB_HOOK(0x1408063a0, gt::avatar::sub_1408063a0)
GB_HOOK(0x1408063f0, gt::avatar::sub_1408063f0)
GB_HOOK(0x140806490, gt::avatar::sub_140806490)
GB_HOOK(0x1408064e0, gt::avatar::sub_1408064e0)
GB_HOOK(0x140806580, gt::avatar::sub_140806580)
GB_HOOK(0x140806640, gt::avatar::sub_140806640)
GB_HOOK(0x1408066d0, gt::avatar::sub_1408066d0)
GB_HOOK(0x140806810, gt::avatar::sub_140806810)
GB_HOOK(0x140806950, gt::avatar::sub_140806950)
GB_HOOK(0x140806a90, gt::avatar::sub_140806a90)
GB_HOOK(0x140806bd0, gt::avatar::sub_140806bd0)
GB_HOOK(0x140806d10, gt::avatar::sub_140806d10)
GB_HOOK(0x140806e50, gt::avatar::sub_140806e50)
GB_HOOK(0x140806f90, gt::avatar::sub_140806f90)
GB_HOOK(0x1408070d0, gt::avatar::sub_1408070d0)
GB_HOOK(0x140807210, gt::avatar::sub_140807210)
GB_HOOK(0x1408072a0, gt::avatar::sub_1408072a0)
GB_HOOK(0x1408072b0, gt::avatar::sub_1408072b0)
GB_HOOK(0x140808860, gt::avatar::sub_140808860)
GB_HOOK(0x140808870, gt::avatar::sub_140808870)
GB_HOOK(0x140808980, gt::avatar::sub_140808980)
GB_HOOK(0x1408092b0, gt::avatar::sub_1408092b0)
GB_HOOK(0x140809310, gt::avatar::sub_140809310)
GB_HOOK(0x140809320, gt::avatar::sub_140809320)
GB_HOOK(0x140809420, gt::avatar::sub_140809420)
GB_HOOK(0x140809520, gt::avatar::sub_140809520)
