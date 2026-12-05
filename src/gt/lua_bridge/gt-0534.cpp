// Batch gt-0534 (index 533): client Lua scripting / test-harness helpers at
// 0x14092ea40..0x140938f87 (gt::lua::PackageRuntime, per the RTTI typeinfo
// name "gt::lua::PackageRuntime::Implementation::BindBlockScope(
// gt::lua::BlockSnapshot const&)::{lambda()#1}" at 0x140cd6878).
//
// Converted here: the small libstdc++ container instantiations (rb-tree
// _M_erase / erase(key) / _M_get_insert_unique_pos / emplace helpers, a
// vector<variant> destructor), the std::function manager of the BindBlockScope
// lambda, the Lua error message handler, the reentrancy guard thrower, the
// load-callback setter, a shared_ptr getter and a unique_ptr deleter.
// The large functions of the batch are listed as skipped in the manifest.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_533_types.hpp"

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);          // operator new(size_t)
void* sub_140af2120(std::uint64_t size);          // __cxa_allocate_exception
void sub_140af2410(void* e);                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);    // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                      // std::logic_error::~logic_error()
// std::_Rb_tree_rebalance_for_erase(node, header)
gt::lua_bridge::B533RbNode* sub_140aec890(gt::lua_bridge::B533RbNode* node,
                                          gt::lua_bridge::B533RbNode* header);
// std::_Rb_tree_decrement(node)
gt::lua_bridge::B533RbNode* sub_140aec1b0(gt::lua_bridge::B533RbNode* node);
void sub_1409317e0(void* node);                    // _M_erase of the inner tree (0x48-byte nodes)
const char* sub_1409807b0(void* L, int idx);       // lua_tolstring constprop (len == NULL)
void sub_140988640(void* L, void* L1, const char* msg);  // luaL_traceback constprop (level 1)
void sub_140077e00(void* dst, const void* src);    // shared_ptr control-block copy (dst+8 <- src)
void* sub_140932c90(void* tree, gt::lua_bridge::B533RbNode* hint, std::uint64_t key, void* value);
std::uint64_t sub_140933030(void* impl);
void sub_1409335e0(void* impl);
}

namespace gt::lua_bridge {
namespace {

inline void DisposeString(B533String* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

inline B533String* StrAt(void* base, std::uintptr_t off) {
    return reinterpret_cast<B533String*>(static_cast<char*>(base) + off);
}

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10) /*typeinfo for std::logic_error*/,
                  reinterpret_cast<void*>(&sub_140aa5e20));
}

}  // namespace

// 0x14092ea40: _Rb_tree::_M_erase for 0xb0-byte nodes whose value holds four
// std::strings at +0x20, +0x40, +0x60, +0x80 (destroyed in reverse order).
void RbEraseFourStrings_14092ea40(B533RbNode* x) {
    while (x != nullptr) {
        B533RbNode* n = x;
        RbEraseFourStrings_14092ea40(x->right);
        x = x->left;
        DisposeString(StrAt(n, 0x80));
        DisposeString(StrAt(n, 0x60));
        DisposeString(StrAt(n, 0x40));
        DisposeString(StrAt(n, 0x20));
        sub_140af1ff0(n, 0xb0);
    }
}

// 0x140931500: lua_CFunction error handler: message = string at index 1 when
// it is a Lua string (type tag & 0xf == 4), otherwise "non-string Lua error";
// pushes luaL_traceback(L, L, msg, 1) and returns 1.  The index-1 address is
// computed inline (ci->func + 1, or the nil object at G(L)+0x50 when beyond
// the top) exactly as the original does.
int LuaErrorHandler_140931500(void* L) {
    // layout: lua_State +0x10 top, +0x18 l_G, +0x20 ci (ci->func at +0)
    std::uintptr_t o = GB_FIELD(std::uintptr_t, GB_FIELD(std::uintptr_t, L, 0x20), 0x0) + 0x10;
    if (!(o < GB_FIELD(std::uintptr_t, L, 0x10))) o = GB_FIELD(std::uintptr_t, L, 0x18) + 0x50;
    const char* msg = GB_GP(const char, 0x140cd62c9);  // "non-string Lua error"
    if ((GB_FIELD(std::uint8_t, o, 0x8) & 0xf) == 4) msg = sub_1409807b0(L, 1);
    sub_140988640(L, L, msg);
    return 1;
}

namespace {
struct LambdaStorageGuard {
    B533BindBlockScopeLambda* p;
    ~LambdaStorageGuard() {
        if (p != nullptr) {
            if (p->fn.manager != nullptr) p->fn.manager(p, p, 3);
            sub_140af1ff0(p, 0x38);
        }
    }
};
}  // namespace

// 0x140931560: std::function _M_manager of the heap-stored BindBlockScope
// lambda (0x38 bytes: a std::function + 24 bytes of captures).
int BindBlockScopeLambdaManager_140931560(void** dest, void** src, int op) {
    switch (op) {
        case 0:  // __get_type_info
            *dest = GB_GP(char, 0x140cd6878);
            break;
        case 1:  // __get_functor_ptr
            *dest = *src;
            break;
        case 2: {  // __clone_functor
            auto* s = static_cast<B533BindBlockScopeLambda*>(*src);
            auto* d = static_cast<B533BindBlockScopeLambda*>(sub_140af2030(0x38));
            d->fn.manager = nullptr;
            d->fn.invoker = nullptr;
            d->fn.storage[0] = 0;
            d->fn.storage[1] = 0;
            if (s->fn.manager != nullptr) {
                LambdaStorageGuard g{d};
                s->fn.manager(d, s, 2);
                g.p = nullptr;
                d->fn.manager = s->fn.manager;
                d->fn.invoker = s->fn.invoker;
            }
            std::uint64_t a = s->data_20[0], b = s->data_20[1], c = s->data_20[2];
            *dest = d;
            d->data_20[2] = c;
            d->data_20[0] = a;
            d->data_20[1] = b;
            break;
        }
        case 3: {  // __destroy_functor
            auto* p = static_cast<B533BindBlockScopeLambda*>(*dest);
            if (p != nullptr) {
                if (p->fn.manager != nullptr) p->fn.manager(p, p, 3);
                sub_140af1ff0(p, 0x38);
            }
            break;
        }
        default:
            break;
    }
    return 0;
}

// 0x140931ac0: _Rb_tree::_M_erase for 0x98-byte nodes: value holds strings at
// +0x20/+0x40 and an inner map (root at +0x78) of 0x48-byte nodes with a
// string at +0x20 (its right subtrees erased by 0x1409317e0).
void RbEraseNested_140931ac0(B533RbNode* x) {
    while (x != nullptr) {
        B533RbNode* n = x;
        RbEraseNested_140931ac0(x->right);
        B533RbNode* in = GB_FIELD(B533RbNode*, n, 0x78);
        x = x->left;
        while (in != nullptr) {
            B533RbNode* m = in;
            sub_1409317e0(in->right);
            in = in->left;
            DisposeString(StrAt(m, 0x20));
            sub_140af1ff0(m, 0x48);
        }
        DisposeString(StrAt(n, 0x40));
        DisposeString(StrAt(n, 0x20));
        sub_140af1ff0(n, 0x98);
    }
}

// 0x140931b80: reentrancy guard: throws std::logic_error("Lua runtime entry
// is not reentrant") when either flag is set.
void CheckNotReentrant_140931b80(bool a, bool b) {
    if (b || a) ThrowLogicError(GB_GP(const char, 0x140cd62e0));
}

// 0x140931be0: installs a load callback (std::function moved from fn into the
// implementation at +0x378) and stores the 16-bit value at +0x398.
void* SetLoadCallback_140931be0(void** self, B533Function* fn, std::uint16_t value) {
    char* impl = static_cast<char*>(*self);
    if (GB_FIELD(std::uint8_t, impl, 0x639) != 0 || GB_FIELD(std::uint8_t, impl, 0x63a) != 0)
        ThrowLogicError(GB_GP(const char, 0x140cd62e0));  // "Lua runtime entry is not reentrant"
    if (GB_FIELD(std::int32_t, impl, 0x5f8) != 0 || GB_FIELD(std::uint64_t, impl, 0x5f0) != 0)
        ThrowLogicError(GB_GP(const char, 0x140cd6308));  // "network services must be bound before loading"

    auto mgr = fn->manager;
    void* inv = fn->invoker;
    B533Function tmp;
    tmp.storage[0] = 0;
    tmp.storage[1] = 0;
    tmp.manager = nullptr;
    if (mgr != nullptr) {
        std::uint64_t s0 = fn->storage[0], s1 = fn->storage[1];
        fn->manager = nullptr;
        fn->invoker = nullptr;
        tmp.storage[0] = s0;
        tmp.storage[1] = s1;
    }
    auto* dst = reinterpret_cast<B533Function*>(impl + 0x378);
    std::uint64_t n0 = tmp.storage[0], n1 = tmp.storage[1];
    std::uint64_t o0 = dst->storage[0], o1 = dst->storage[1];
    auto omgr = dst->manager;
    void* oinv = dst->invoker;
    dst->manager = mgr;
    dst->invoker = inv;
    tmp.manager = omgr;
    tmp.invoker = oinv;
    tmp.storage[0] = o0;
    tmp.storage[1] = o1;
    dst->storage[0] = n0;
    dst->storage[1] = n1;
    if (omgr != nullptr) omgr(&tmp, &tmp, 3);
    char* impl2 = static_cast<char*>(*self);
    GB_FIELD(std::uint16_t, impl2, 0x398) = value;
    return impl2;
}

// 0x140932160: returns (by hidden pointer) a shared_ptr copy of the object at
// impl+0x438/+0x440 when impl+0x5f8 == 1, otherwise an empty shared_ptr.
void** GetBoundService_140932160(void** result, void** self) {
    char* impl = static_cast<char*>(*self);
    if (GB_FIELD(std::int32_t, impl, 0x5f8) == 1) {
        result[0] = GB_FIELD(void*, impl, 0x438);
        sub_140077e00(result + 1, impl + 0x440);
    } else {
        result[0] = nullptr;
        result[1] = nullptr;
    }
    return result;
}

// 0x1409322d0: std::vector<0x68-byte element> destructor.  Each element has a
// std::string at +0x10 and a variant at +0x40 (index byte at +0x60, -1 =
// valueless); alternative 1 is a std::string at +0x40.
void DestroyEntryVector_1409322d0(std::uintptr_t* vec) {
    const std::uintptr_t end = vec[1];
    std::uintptr_t it = vec[0];
    if (end != it) {
        do {
            const std::int64_t idx = GB_FIELD(std::int8_t, it, 0x60);
            if (static_cast<std::uint8_t>(idx) != 0xff) {
                if (static_cast<std::uint64_t>(idx) != 2) {
                    if (static_cast<std::uint64_t>(idx) > 2) goto next;
                    if (idx != 0) DisposeString(reinterpret_cast<B533String*>(it + 0x40));
                }
                DisposeString(reinterpret_cast<B533String*>(it + 0x10));
            }
        next:
            it += 0x68;
        } while (end != it);
        it = vec[0];
    }
    if (it != 0) sub_140af1ff0(reinterpret_cast<void*>(it), vec[2] - it);
}

// 0x140932380: map<pair<u64,u64>, ...>::erase(key) (0x30-byte nodes).
void EraseByPairKey_140932380(B533RbTree* t, const std::uint64_t* key) {
    B533RbNode* x = t->header.parent;
    if (x == nullptr) return;
    B533RbNode* hdr = &t->header;
    const std::uint64_t k0 = key[0];
    B533RbNode* y = hdr;
    do {
        const std::uint64_t nk0 = GB_FIELD(std::uint64_t, x, 0x20);
        bool less;  // node < key
        if (nk0 != k0)
            less = nk0 < k0;
        else
            less = GB_FIELD(std::uint64_t, x, 0x28) < key[1];
        if (less) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    } while (x != nullptr);
    if (hdr == y) return;
    const std::uint64_t yk0 = GB_FIELD(std::uint64_t, y, 0x20);
    if (k0 == yk0) {
        if (!(key[1] >= GB_FIELD(std::uint64_t, y, 0x28))) return;
    } else if (k0 < yk0) {
        return;
    }
    B533RbNode* n = sub_140aec890(y, hdr);
    sub_140af1ff0(n, 0x30);
    --t->node_count;
}

// 0x140932410: map<u64, ...>::erase(key) (0x38-byte nodes).
void EraseByKey_140932410(B533RbTree* t, std::uint64_t key) {
    B533RbNode* x = t->header.parent;
    if (x == nullptr) return;
    B533RbNode* hdr = &t->header;
    B533RbNode* y = hdr;
    do {
        B533RbNode* l = x->left;
        B533RbNode* r = x->right;
        if (GB_FIELD(std::uint64_t, x, 0x20) >= key) {
            y = x;
            x = l;
        } else {
            x = r;
        }
    } while (x != nullptr);
    if (hdr == y || key < GB_FIELD(std::uint64_t, y, 0x20)) return;
    B533RbNode* n = sub_140aec890(y, hdr);
    sub_140af1ff0(n, 0x38);
    --t->node_count;
}

namespace {
// _Rb_tree<u64,...>::_M_get_insert_unique_pos, shared by three instantiations.
B533InsertPos* GetInsertUniquePos(B533InsertPos* result, B533RbTree* t, std::uint64_t k) {
    B533RbNode* x = t->header.parent;
    B533RbNode* j;
    B533RbNode* y;
    std::uint64_t jk;
    if (x != nullptr) {
        bool comp;
        for (;;) {
            jk = GB_FIELD(std::uint64_t, x, 0x20);
            comp = k < jk;
            B533RbNode* next = comp ? x->left : x->right;
            if (next == nullptr) break;
            x = next;
        }
        y = x;
        j = x;
        if (!comp) goto check;
    } else {
        x = &t->header;
    }
    // y = x; if (j == begin()) return {0, y}; else --j;
    if (x == t->header.left) {
        result->second = t->header.left;
        result->first = nullptr;
        return result;
    }
    y = x;
    j = sub_140aec1b0(x);
    jk = GB_FIELD(std::uint64_t, j, 0x20);
check:
    if (jk < k) {
        j = nullptr;   // {0, y}
    } else {
        y = nullptr;   // {j, 0}
    }
    result->second = y;
    result->first = j;
    return result;
}
}  // namespace

// 0x1409328f0 / 0x1409329c0 / 0x140932a80: three identical instantiations of
// _Rb_tree<u64, ...>::_M_get_insert_unique_pos.
B533InsertPos* GetInsertUniquePos_1409328f0(B533InsertPos* r, B533RbTree* t, std::uint64_t k) {
    return GetInsertUniquePos(r, t, k);
}
B533InsertPos* GetInsertUniquePos_1409329c0(B533InsertPos* r, B533RbTree* t, std::uint64_t k) {
    return GetInsertUniquePos(r, t, k);
}
B533InsertPos* GetInsertUniquePos_140932a80(B533InsertPos* r, B533RbTree* t, std::uint64_t k) {
    return GetInsertUniquePos(r, t, k);
}

// 0x140932fc0: map<u64, 16-byte value>::emplace-if-absent: lower_bound(key);
// when absent calls the hinted insert 0x140932c90 with a stack copy of the
// 16-byte value.  Returns that call's rax, or 0 when the key exists (the
// original leaves the exhausted traversal pointer, always null, in rax).
void* EmplaceIfAbsent_140932fc0(B533RbTree* t, const std::uint64_t* key, const std::uint64_t* value) {
    B533RbNode* x = t->header.parent;
    B533RbNode* hdr = &t->header;
    const std::uint64_t k = *key;
    B533RbNode* y = hdr;
    if (x != nullptr) {
        do {
            B533RbNode* l = x->left;
            B533RbNode* r = x->right;
            if (GB_FIELD(std::uint64_t, x, 0x20) < k) {
                x = r;
            } else {
                y = x;
                x = l;
            }
        } while (x != nullptr);
        if (hdr != y && !(k < GB_FIELD(std::uint64_t, y, 0x20))) return nullptr;
    }
    alignas(16) std::uint64_t copy[2] = {value[0], value[1]};
    return sub_140932c90(t, y, k, copy);
}

// 0x1409341e0: std::unique_ptr<PackageRuntime::Implementation> deleter path:
// calls 0x140933030(impl), then destroys (0x1409335e0) and frees the
// 0x868-byte implementation if still non-null.
void DestroyImplementation_1409341e0(void** holder) {
    sub_140933030(*holder);
    void* impl = *holder;
    if (impl != nullptr) {
        sub_1409335e0(impl);
        sub_140af1ff0(impl, 0x868);
    }
}

}  // namespace gt::lua_bridge

GB_HOOK(0x14092ea40, gt::lua_bridge::RbEraseFourStrings_14092ea40)
GB_HOOK(0x140931500, gt::lua_bridge::LuaErrorHandler_140931500)
GB_HOOK(0x140931560, gt::lua_bridge::BindBlockScopeLambdaManager_140931560)
GB_HOOK(0x140931ac0, gt::lua_bridge::RbEraseNested_140931ac0)
GB_HOOK(0x140931b80, gt::lua_bridge::CheckNotReentrant_140931b80)
GB_HOOK(0x140931be0, gt::lua_bridge::SetLoadCallback_140931be0)
GB_HOOK(0x140932160, gt::lua_bridge::GetBoundService_140932160)
GB_HOOK(0x1409322d0, gt::lua_bridge::DestroyEntryVector_1409322d0)
GB_HOOK(0x140932380, gt::lua_bridge::EraseByPairKey_140932380)
GB_HOOK(0x140932410, gt::lua_bridge::EraseByKey_140932410)
GB_HOOK(0x1409328f0, gt::lua_bridge::GetInsertUniquePos_1409328f0)
GB_HOOK(0x1409329c0, gt::lua_bridge::GetInsertUniquePos_1409329c0)
GB_HOOK(0x140932a80, gt::lua_bridge::GetInsertUniquePos_140932a80)
GB_HOOK(0x140932fc0, gt::lua_bridge::EmplaceIfAbsent_140932fc0)
GB_HOOK(0x1409341e0, gt::lua_bridge::DestroyImplementation_1409341e0)
