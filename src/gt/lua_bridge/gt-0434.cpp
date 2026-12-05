// Batch gt-0434 (index 433): gt-app functions in 0x140709ba0..0x1407127b8
// (client Lua scripting: gt::lua::ClientLuaHost and the std::function /
// std::_Rb_tree / std::deque instantiations emitted next to it).
//
//   0x14070cb30  builds a ClientLuaHost (ctor 0x14070baa0, 8-byte pimpl) from
//                a copy of the 0x90-byte config with empty hooks, then starts it
//                with the moved std::vector<gt::lua::PackageSource> (0x1407017a0)
//   0x14070d240/d280/d450  invokers of ClientLuaHost::StartImpl lambdas
//   0x14070d410/d590/d5d0  their std::function managers (typeinfo returned by op 0)
//   0x14070d610  std::deque<..>::_M_initialize_map(0) (0x200-byte nodes)
//   0x14070df90/f9e0/fd90/1407100d0/1407104a0  _Rb_tree::_M_erase instantiations
//   0x14070f140  unique_ptr<unique_ptr<Impl>> deleter (Impl 0xe8 bytes)
//   0x14070fb90  set<std::string_view>::_M_insert_unique
//   0x1407108a0  map<std::string, ..>::_M_get_insert_unique_pos(string_view)
//
// Translated from text/chunks/140709ba0.asm (Hex-Rays used as a hint only).
// GCC unrolled the recursive _M_erase bodies 8 levels deep; they are written
// here as the canonical recursion, which performs the same calls on the same
// nodes in the same order.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_433_types.hpp"

using gt::lua_bridge::Deque433;
using gt::lua_bridge::RbInsertResult433;
using gt::lua_bridge::RbNode433;
using gt::lua_bridge::RbPosPair433;
using gt::lua_bridge::RbTree433;
using gt::lua_bridge::StdFunction433;
using gt::lua_bridge::Vec433;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void sub_140acf650(void* str);                                    // std::string::_M_dispose
RbNode433* sub_140aec1b0(RbNode433* x);                           // _Rb_tree_decrement
void sub_140aecde0(bool insert_left, RbNode433* x, RbNode433* p, RbNode433* header);  // _Rb_tree_insert_and_rebalance
// original code
void sub_14070baa0(void* host, void* config, StdFunction433* hook0, StdFunction433* hooks);  // ClientLuaHost ctor
void sub_1407092c0(void* host);                                   // ~ClientLuaHost
void sub_1406ddcd0(StdFunction433* hooks);                        // destroys the 6 std::function hooks
void* sub_1407017a0(void* result, std::uint8_t* first, std::uint8_t* last, const void* config);
void sub_1406303a0(Vec433* v);                                    // ~vector<PackageSource>
bool sub_1408fa370(std::uint64_t value);
void sub_14097f7d0(RbNode433* root);                              // _Rb_tree::_M_erase (Value map)
void sub_140633600(void* value);                                  // gt::lua::Value: destroy active alternative
void sub_14062eb40(void* value);
void sub_14071cce0(RbNode433* root);                              // _Rb_tree::_M_erase
}

namespace gt::lua_bridge {

namespace {

inline void StrDispose(std::uint8_t* base, std::uint64_t off) {
    char* p = GB_FIELD(char*, base, off);
    if (p != reinterpret_cast<char*>(base + off + 0x10))
        sub_140af1ff0(p, GB_FIELD(std::uint64_t, base, off + 0x10) + 1);
}

inline void VecFree(std::uint8_t* base, std::uint64_t off) {
    std::uint8_t* p = GB_FIELD(std::uint8_t*, base, off);
    if (p != nullptr)
        sub_140af1ff0(p, static_cast<std::uint64_t>(GB_FIELD(std::uint8_t*, base, off + 0x10) - p));
}

inline void FnDestroy(StdFunction433* f) {
    if (f->manager != nullptr)
        reinterpret_cast<void (*)(StdFunction433*, StdFunction433*, int)>(f->manager)(f, f, 3);
}

// std::function manager of a lambda stored locally: 0 get type_info,
// 1 get functor pointer, 2 clone (copy 'Size' bytes), 3 destroy (nothing).
template <unsigned Size>
inline std::uint64_t LocalManager(void** dest, void** source, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        std::memcpy(dest, source, Size);
    }
    return 0;
}

// basic_string_view / basic_string compare (char_traits::compare, then
// _S_compare of the length difference clamped to int).
inline int SvCompare(const char* p1, std::uint64_t n1, const char* p2, std::uint64_t n2) {
    std::uint64_t n = n1;
    if (n2 <= n1) n = n2;
    if (n != 0) {
        int r = std::memcmp(p1, p2, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(n1 - n2);
    if (d > 0x7fffffffLL) return 0x7fffffff;
    if (d < -0x80000000LL) return static_cast<int>(-0x7fffffff - 1);
    return static_cast<int>(d);
}

// find_if over the host's tracked entries (vector at +0x1f8, stride 0x1d0)
// for the one whose +0xe8 equals key; returns end when none matches.
inline std::uint8_t* FindEntry(std::uint8_t* host, const void* key) {
    std::uint8_t* end = GB_FIELD(std::uint8_t*, host, 0x200);
    std::uint8_t* it = GB_FIELD(std::uint8_t*, host, 0x1f8);
    for (; it != end; it += 0x1d0)
        if (GB_FIELD(const void*, it, 0xe8) == key) break;
    return it;
}

// Inline ~PackageSource (stride 0x158) as emitted at 0x14070ce00.
inline void DestroyPackageSource(std::uint8_t* e) {
    {
        std::uint8_t* end = GB_FIELD(std::uint8_t*, e, 0x148);
        for (std::uint8_t* c = GB_FIELD(std::uint8_t*, e, 0x140); end != c; c += 0x58) {
            VecFree(c, 0x40);
            StrDispose(c, 0x20);
            StrDispose(c, 0x00);
        }
        VecFree(e, 0x140);
    }
    {
        std::uint8_t* end = GB_FIELD(std::uint8_t*, e, 0x130);
        for (std::uint8_t* c = GB_FIELD(std::uint8_t*, e, 0x128); end != c; c += 0x60) {
            StrDispose(c, 0x40);
            StrDispose(c, 0x20);
            StrDispose(c, 0x00);
        }
        VecFree(e, 0x128);
    }
    StrDispose(e, 0x108);
    StrDispose(e, 0xe8);
    {
        std::uint8_t* end = GB_FIELD(std::uint8_t*, e, 0xd8);
        for (std::uint8_t* c = GB_FIELD(std::uint8_t*, e, 0xd0); end != c; c += 0x40) {
            StrDispose(c, 0x20);
            StrDispose(c, 0x00);
        }
        VecFree(e, 0xd0);
    }
    {
        std::uint8_t* end = GB_FIELD(std::uint8_t*, e, 0xc0);
        for (std::uint8_t* c = GB_FIELD(std::uint8_t*, e, 0xb8); end != c; c += 0x40) {
            StrDispose(c, 0x20);
            StrDispose(c, 0x00);
        }
        VecFree(e, 0xb8);
    }
    StrDispose(e, 0x98);
    {
        std::uint8_t* end = GB_FIELD(std::uint8_t*, e, 0x88);
        for (std::uint8_t* c = GB_FIELD(std::uint8_t*, e, 0x80); end != c; c += 0x40) {
            StrDispose(c, 0x20);
            StrDispose(c, 0x00);
        }
        VecFree(e, 0x80);
    }
    {
        std::uint8_t* end = GB_FIELD(std::uint8_t*, e, 0x70);
        for (std::uint8_t* c = GB_FIELD(std::uint8_t*, e, 0x68); end != c; c += 0x20) StrDispose(c, 0x00);
        VecFree(e, 0x68);
    }
    StrDispose(e, 0x48);
    StrDispose(e, 0x20);
    StrDispose(e, 0x00);
}

// Value-map erase inlined into 0x14070f140 (node 0x130, gt::lua::Value at
// +0xc0 with index byte +0xf0, key string at +0x50).
inline void EraseValueMapInline(RbNode433* x) {
    while (x != nullptr) {
        RbNode433* n = x;
        sub_14097f7d0(x->right);
        x = x->left;
        std::uint8_t* b = reinterpret_cast<std::uint8_t*>(n);
        if (b[0xf0] != 0xff) sub_140633600(b + 0xc0);
        StrDispose(b, 0x50);
        sub_140af1ff0(n, 0x130);
    }
}

}  // namespace

// ---------------------------------------------------------------- 0x14070cb30
// result = start of a ClientLuaHost created from 'config' (0x90 bytes) with
// the moved std::vector<gt::lua::PackageSource> 'sources'.
void* sub_14070cb30(void* result, Vec433* sources, const std::uint8_t* config) {
    std::uint8_t config_copy[0x90];
    StdFunction433 hook0;
    StdFunction433 hooks[6];
    void* host;
    std::memcpy(config_copy, config, 0x90);
    std::memset(hooks, 0, sizeof(hooks));
    std::memset(&hook0, 0, sizeof(hook0));
    try {
        sub_14070baa0(&host, config_copy, &hook0, hooks);
    } catch (...) {
        FnDestroy(&hook0);
        sub_1406ddcd0(hooks);
        throw;
    }
    FnDestroy(&hook0);
    FnDestroy(&hooks[5]);
    FnDestroy(&hooks[4]);
    FnDestroy(&hooks[3]);
    FnDestroy(&hooks[2]);
    FnDestroy(&hooks[1]);
    FnDestroy(&hooks[0]);

    Vec433 v = *sources;
    sources->begin = nullptr;
    sources->end = nullptr;
    sources->cap = nullptr;
    std::uint8_t* const first = v.begin;
    std::uint8_t* const last = v.end;
    std::uint8_t* const cap = v.cap;
    try {
        sub_1407017a0(result, first, last, config);
    } catch (...) {
        sub_1406303a0(&v);
        sub_1407092c0(&host);
        throw;
    }
    for (std::uint8_t* e = first; e != last; e += 0x158) DestroyPackageSource(e);
    if (first != nullptr) sub_140af1ff0(first, static_cast<std::uint64_t>(cap - first));
    sub_1407092c0(&host);
    return result;
}

// ---------------------------------------------------------------- 0x14070d240
// StartImpl lambda invoker: 16-byte optional-like result {u64 0, engaged +8};
// engaged when arg->+0x20 is 0, or when the host's current id (+0x228, valid
// flag +0x250) equals it.
void* sub_14070d240(void* result, std::uint8_t** functor, void* /*unused*/, const std::uint8_t* arg) {
    std::uint8_t* out = static_cast<std::uint8_t*>(result);
    std::uint64_t id = GB_FIELD(std::uint64_t, arg, 0x20);
    if (id != 0) {
        std::uint8_t* host = *functor;
        if (host[0x250] == 0 || id != GB_FIELD(std::uint64_t, host, 0x228)) {
            std::memset(out, 0, 0x10);
            return result;
        }
    }
    std::memset(out, 0, 0x10);
    out[8] = 1;
    return result;
}

// ---------------------------------------------------------------- 0x14070d280
void* sub_14070d280(void* result, std::uint8_t** functor, std::uint64_t* key, const std::uint8_t* arg) {
    std::uint8_t* out = static_cast<std::uint8_t*>(result);
    std::uint64_t id = GB_FIELD(std::uint64_t, arg, 0x20);
    if (id == 0) {
        std::memset(out, 0, 0x10);
        out[8] = 1;
        return result;
    }
    std::uint8_t* host = *functor;
    if (host[0x250] != 0 && id == GB_FIELD(std::uint64_t, host, 0x228)) {
        std::uint8_t* end = GB_FIELD(std::uint8_t*, host, 0x200);
        std::uint8_t* e = FindEntry(host, key);
        if (e != end && e[0x128] != 0 && id == GB_FIELD(std::uint64_t, e, 0x100) &&
            GB_FIELD(std::uint64_t, e, 0xf8) != 0) {
            if (sub_1408fa370(*key)) {
                std::uint64_t v = GB_FIELD(std::uint64_t, e, 0xf8);
                out[8] = 1;
                GB_FIELD(std::uint64_t, out, 0) = v;
                return result;
            }
        }
    }
    std::memset(out, 0, 0x10);
    return result;
}

// ---------------------------------------------------------------- 0x14070d410
std::uint64_t sub_14070d410(void** dest, void** source, std::int32_t op) {
    return LocalManager<8>(dest, source, op, GB_GP(void, 0x140c9f110));
}

// ---------------------------------------------------------------- 0x14070d450
// StartImpl lambda #2 invoker (capture {host, key}): 0x28-byte result, zero
// except +0x20 = the matching entry's +0x130 when its flag +0x158 is set,
// otherwise the host's current id (+0x228 when +0x250 is set, else 0).
void* sub_14070d450(void* result, std::uint8_t** functor) {
    std::uint8_t* out = static_cast<std::uint8_t*>(result);
    std::uint8_t* host = functor[0];
    std::uint8_t* end = GB_FIELD(std::uint8_t*, host, 0x200);
    if (GB_FIELD(std::uint8_t*, host, 0x1f8) != end) {
        std::uint8_t* e = FindEntry(host, functor[1]);
        if (e != end && e[0x158] != 0) {
            std::uint64_t v = GB_FIELD(std::uint64_t, e, 0x130);
            std::memset(out, 0, 0x20);
            GB_FIELD(std::uint64_t, out, 0x20) = v;
            return result;
        }
    }
    std::memset(out, 0, 0x20);
    std::uint64_t v = 0;
    if (host[0x250] != 0) v = GB_FIELD(std::uint64_t, host, 0x228);
    GB_FIELD(std::uint64_t, out, 0x20) = v;
    return result;
}

// ---------------------------------------------------------------- 0x14070d590
// manager of ClientLuaHost::StartImpl(...)::{lambda(unsigned long long)#2}
std::uint64_t sub_14070d590(void** dest, void** source, std::int32_t op) {
    return LocalManager<16>(dest, source, op, GB_GP(void, 0x140c9f100));
}

// ---------------------------------------------------------------- 0x14070d5d0
std::uint64_t sub_14070d5d0(void** dest, void** source, std::int32_t op) {
    return LocalManager<8>(dest, source, op, GB_GP(void, 0x140c9f0f0));
}

// ---------------------------------------------------------------- 0x14070d610
// std::_Deque_base<T>::_M_initialize_map(0): 8-slot map, one 0x200-byte node.
void sub_14070d610(Deque433* d) {
    d->map_size = 8;
    void** map = static_cast<void**>(sub_140af2030(0x40));
    d->map = map;
    void** node = map + 3;
    void* buf;
    try {
        try {
            buf = sub_140af2030(0x200);  // _M_create_nodes
        } catch (...) {
            throw;  // _M_destroy_nodes(nstart, cur): nothing created yet
        }
    } catch (...) {
        sub_140af1ff0(d->map, d->map_size * 8);
        d->map = nullptr;
        d->map_size = 0;
        throw;
    }
    void* last = static_cast<std::uint8_t*>(buf) + 0x200;
    map[3] = buf;
    d->start.node = node;
    d->start.first = buf;
    d->start.last = last;
    d->finish.node = node;
    d->finish.first = buf;
    d->finish.last = last;
    d->start.cur = buf;
    d->finish.cur = buf;
}

// ---------------------------------------------------------------- 0x14070df90
// _Rb_tree<K, pair<const K, unique_ptr<unique_ptr<Impl>>>>::_M_erase (node
// 0x58, value pointer at +0x28; Impl 0xe8 bytes: Value maps rooted at
// +0xc0/+0x90, strings at +0x40/+0x20).
void sub_14070df90(void* tree, RbNode433* x) {
    while (x != nullptr) {
        sub_14070df90(tree, x->right);
        std::uint8_t** holder = GB_FIELD(std::uint8_t**, x, 0x28);
        RbNode433* left = x->left;
        if (holder != nullptr) {
            std::uint8_t* impl = *holder;
            if (impl != nullptr) {
                sub_14097f7d0(GB_FIELD(RbNode433*, impl, 0xc0));
                sub_14097f7d0(GB_FIELD(RbNode433*, impl, 0x90));
                sub_140acf650(impl + 0x40);
                sub_140acf650(impl + 0x20);
                sub_140af1ff0(impl, 0xe8);
            }
            sub_140af1ff0(holder, 8);
        }
        sub_140af1ff0(x, 0x58);
        x = left;
    }
}

// ---------------------------------------------------------------- 0x14070f140
// ~unique_ptr<unique_ptr<Impl>> (Impl as above, its Value maps erased inline).
void sub_14070f140(std::uint8_t*** self) {
    std::uint8_t** holder = *self;
    if (holder == nullptr) return;
    std::uint8_t* impl = *holder;
    if (impl != nullptr) {
        EraseValueMapInline(GB_FIELD(RbNode433*, impl, 0xc0));
        EraseValueMapInline(GB_FIELD(RbNode433*, impl, 0x90));
        StrDispose(impl, 0x40);
        StrDispose(impl, 0x20);
        sub_140af1ff0(impl, 0xe8);
    }
    sub_140af1ff0(holder, 8);
}

// ---------------------------------------------------------------- 0x14070f9e0
// _Rb_tree<..trivially destructible value..>::_M_erase (node 0x30).
void sub_14070f9e0(RbNode433* x) {
    while (x != nullptr) {
        sub_14070f9e0(x->right);
        RbNode433* left = x->left;
        sub_140af1ff0(x, 0x30);
        x = left;
    }
}

// ---------------------------------------------------------------- 0x14070fb90
// std::set<std::string_view>::_M_insert_unique(string_view&&)
// (node 0x30, key {size +0x20, data +0x28}).
RbInsertResult433* sub_14070fb90(RbInsertResult433* result, RbTree433* tree, const std::uint64_t* key) {
    const std::uint64_t klen = key[0];
    const char* const kptr = reinterpret_cast<const char*>(key[1]);
    RbNode433* const header = &tree->header;
    RbNode433* x = tree->header.parent;
    RbNode433* y = header;
    RbNode433* j;
    bool comp = true;
    bool insert_left;
    RbNode433* z;
    while (x != nullptr) {
        y = x;
        comp = SvCompare(kptr, klen, GB_FIELD(const char*, x, 0x28), GB_FIELD(std::uint64_t, x, 0x20)) < 0;
        x = comp ? x->left : x->right;
    }
    j = y;
    if (comp) {
        if (j == tree->header.left) goto insert;
        j = sub_140aec1b0(j);
    }
    if (SvCompare(GB_FIELD(const char*, j, 0x28), GB_FIELD(std::uint64_t, j, 0x20), kptr, klen) < 0)
        goto insert;
    result->inserted = false;
    result->node = j;
    return result;
insert:
    insert_left = true;
    if (y != header)
        insert_left = SvCompare(kptr, klen, GB_FIELD(const char*, y, 0x28), GB_FIELD(std::uint64_t, y, 0x20)) < 0;
    z = static_cast<RbNode433*>(sub_140af2030(0x30));
    GB_FIELD(std::uint64_t, z, 0x20) = klen;
    GB_FIELD(const char*, z, 0x28) = kptr;
    sub_140aecde0(insert_left, z, y, header);
    ++tree->count;
    result->inserted = true;
    result->node = z;
    return result;
}

// ---------------------------------------------------------------- 0x14070fd90
// _Rb_tree<std::string, pair<const std::string, V>>::_M_erase (node 0x198,
// key string at +0x20, value at +0x40 destroyed by 0x14062eb40).
void sub_14070fd90(RbNode433* x) {
    while (x != nullptr) {
        sub_14070fd90(x->right);
        std::uint8_t* b = reinterpret_cast<std::uint8_t*>(x);
        RbNode433* left = x->left;
        sub_14062eb40(b + 0x40);
        StrDispose(b, 0x20);
        sub_140af1ff0(x, 0x198);
        x = left;
    }
}

// ---------------------------------------------------------------- 0x1407100d0
// _Rb_tree<.., pair<const K, {std::string +0x28, std::function +0x48}>>::_M_erase
// (node 0x68).
void sub_1407100d0(RbNode433* x) {
    while (x != nullptr) {
        sub_1407100d0(x->right);
        std::uint8_t* b = reinterpret_cast<std::uint8_t*>(x);
        RbNode433* left = x->left;
        FnDestroy(reinterpret_cast<StdFunction433*>(b + 0x48));
        StrDispose(b, 0x28);
        sub_140af1ff0(x, 0x68);
        x = left;
    }
}

// ---------------------------------------------------------------- 0x1407104a0
// _Rb_tree<std::string, pair<const std::string, optional<map<..>>>>::_M_erase
// (node 0x88, key string +0x20, optional map root +0x60, engaged flag +0x80).
void sub_1407104a0(RbNode433* x) {
    while (x != nullptr) {
        sub_1407104a0(x->right);
        std::uint8_t* b = reinterpret_cast<std::uint8_t*>(x);
        RbNode433* left = x->left;
        if (b[0x80] != 0) {
            b[0x80] = 0;
            sub_14071cce0(GB_FIELD(RbNode433*, b, 0x60));
        }
        StrDispose(b, 0x20);
        sub_140af1ff0(x, 0x88);
        x = left;
    }
}

// ---------------------------------------------------------------- 0x1407108a0
// std::map<std::string, ..>::_M_get_insert_unique_pos(string_view key)
// (key string {data +0x20, size +0x28}).
RbPosPair433* sub_1407108a0(RbPosPair433* result, RbTree433* tree, const char* kptr, std::uint64_t klen) {
    RbNode433* x = tree->header.parent;
    RbNode433* y = &tree->header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = SvCompare(kptr, klen, GB_FIELD(const char*, x, 0x20), GB_FIELD(std::uint64_t, x, 0x28)) < 0;
        x = comp ? x->left : x->right;
    }
    RbNode433* j = y;
    if (comp) {
        if (j == tree->header.left) {
            result->first = nullptr;
            result->second = y;
            return result;
        }
        j = sub_140aec1b0(j);
    }
    if (SvCompare(GB_FIELD(const char*, j, 0x20), GB_FIELD(std::uint64_t, j, 0x28), kptr, klen) < 0) {
        result->first = nullptr;
        result->second = y;
        return result;
    }
    result->first = j;
    result->second = nullptr;
    return result;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x14070cb30, gt::lua_bridge::sub_14070cb30)
GB_HOOK(0x14070d240, gt::lua_bridge::sub_14070d240)
GB_HOOK(0x14070d280, gt::lua_bridge::sub_14070d280)
GB_HOOK(0x14070d410, gt::lua_bridge::sub_14070d410)
GB_HOOK(0x14070d450, gt::lua_bridge::sub_14070d450)
GB_HOOK(0x14070d590, gt::lua_bridge::sub_14070d590)
GB_HOOK(0x14070d5d0, gt::lua_bridge::sub_14070d5d0)
GB_HOOK(0x14070d610, gt::lua_bridge::sub_14070d610)
GB_HOOK(0x14070df90, gt::lua_bridge::sub_14070df90)
GB_HOOK(0x14070f140, gt::lua_bridge::sub_14070f140)
GB_HOOK(0x14070f9e0, gt::lua_bridge::sub_14070f9e0)
GB_HOOK(0x14070fb90, gt::lua_bridge::sub_14070fb90)
GB_HOOK(0x14070fd90, gt::lua_bridge::sub_14070fd90)
GB_HOOK(0x1407100d0, gt::lua_bridge::sub_1407100d0)
GB_HOOK(0x1407104a0, gt::lua_bridge::sub_1407104a0)
GB_HOOK(0x1407108a0, gt::lua_bridge::sub_1407108a0)
