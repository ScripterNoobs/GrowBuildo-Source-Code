// gt-0416 (index 415): client Lua nameplates registry (gt::ClientLuaNameplates,
// see the MakeClientLuaNameplateBindings lambdas in gt-0440).
//   0x14069ee20  insert a nameplate: validate package/style/scope, allocate a
//                handle from the global counter 0x140b9c668 and emplace it
//                into std::map<uint64_t, NameplateEntry> (hint = lower_bound)
//   0x14069f610  replace the style of an existing (handle, package) entry
//   0x14069f740  erase an existing (handle, package) entry
// arg0 points to a qword holding the registry pointer (re-read where the
// original re-reads it).  Map internals are the inlined libstdc++
// _Rb_tree code: lower_bound, _M_get_insert_hint_unique_pos,
// _M_get_insert_unique_pos, _M_insert_node and _M_erase_aux, calling the
// original _Rb_tree_increment/decrement/insert_and_rebalance/
// rebalance_for_erase.  The SSO move of the package string into the node is
// the inline basic_string(basic_string&&) body (local buffer copied with
// count = (u32)(len + 1)).
// Landing pads reproduced: exception object freed if its constructor
// throws (all throws), temporary package string disposed if
// operator new(0x98) throws.
// Layouts: ../../include_pending/batch_415_types.hpp.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_415_types.hpp"

using gt::lua_bridge::b415::NameplateNode;
using gt::lua_bridge::b415::NameplateRegistry;
using gt::lua_bridge::b415::NameplateStyle;
using gt::lua_bridge::b415::RbNode;
using gt::lua_bridge::b415::Str;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                     // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);             // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                     // __cxa_allocate_exception
void sub_140af2410(void* ex);                                // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);             // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                              // ~invalid_argument
void sub_140ac2970(void* self, const char* msg);             // runtime_error-derived ctor (vtbl 0x140d13690)
void sub_140ac2ad0(void* self);                              // its destructor
void sub_140aa9170(void* self, const char* msg);             // logic_error-derived ctor (vtbl 0x140d12fd0)
void sub_140aa92d0(void* self);                              // its destructor
std::int64_t sub_140a3ad40(const void* str, char c, std::uint64_t pos);  // string::find(char, pos)
void sub_1400883a0(Str* s, const char* p, std::uint64_t n);  // string::_M_construct(p, n)
void sub_140acf650(Str* s);                                  // string::_M_dispose
int sub_1409e1468(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");  // memcmp (import thunk)
RbNode* sub_140aec1b0(RbNode* x);                            // _Rb_tree_decrement
RbNode* sub_140aec260(RbNode* x);                            // _Rb_tree_increment
void sub_140aecde0(bool insert_left, RbNode* z, RbNode* p, RbNode* header);  // _Rb_tree_insert_and_rebalance
RbNode* sub_140aec890(RbNode* z, RbNode* header);            // _Rb_tree_rebalance_for_erase

// original code
double sub_140699ca0(const NameplateStyle* style);           // nameplate style validator (throws)
}

namespace gt::lua_bridge {

namespace {

struct ExFreeGuard415 {
    void* p;
    ~ExFreeGuard415() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowInvalidArgument415(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard415 g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowHandlesExhausted415() {
    void* ex = sub_140af2120(16);
    ExFreeGuard415 g{ex};
    sub_140ac2970(ex, GB_GP(const char, 0x140c9845a));  // "nameplate handles exhausted"
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a90), reinterpret_cast<void*>(&sub_140ac2ad0));
}

[[noreturn]] void ThrowQuotaExceeded415() {
    void* ex = sub_140af2120(16);
    ExFreeGuard415 g{ex};
    sub_140aa9170(ex, GB_GP(const char, 0x140c98478));  // "nameplate resource quota exceeded"
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a50), reinterpret_cast<void*>(&sub_140aa92d0));
}

// Disposes the temporary string only while armed (landing pad of
// operator new(0x98)).
struct StrDisposeGuard415 {
    Str* s;
    ~StrDisposeGuard415() {
        if (s != nullptr) sub_140acf650(s);
    }
};

inline std::uint64_t KeyOf(const RbNode* n) {
    return reinterpret_cast<const NameplateNode*>(n)->key;
}

inline void CopyBytes415(char* dst, const char* src, std::uint32_t count) {
    for (std::uint32_t i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

// map::find on the registry tree: lower_bound, then exact-key check.
inline NameplateNode* FindExact415(NameplateRegistry* reg, std::uint64_t k) {
    RbNode* hdr = &reg->header;
    RbNode* y = hdr;
    RbNode* x = hdr->parent;
    if (x == nullptr) return nullptr;
    while (x != nullptr) {
        if (KeyOf(x) < k) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    }
    if (y == hdr) return nullptr;
    if (k < KeyOf(y)) return nullptr;
    return reinterpret_cast<NameplateNode*>(y);
}

// _M_get_insert_unique_pos: returns the parent, nullptr for an existing key.
// *force_left is set when the libstdc++ pair has a non-null first member.
inline RbNode* GetInsertUniquePos415(RbNode* hdr, std::uint64_t k, bool* force_left) {
    RbNode* x = hdr->parent;
    RbNode* y = hdr;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < KeyOf(x);
        x = comp ? x->left : x->right;
    }
    RbNode* j = y;
    if (comp) {
        if (j == hdr->left) {
            *force_left = false;
            return y;
        }
        j = sub_140aec1b0(j);
    }
    if (KeyOf(j) < k) {
        *force_left = false;
        return y;
    }
    return nullptr;
}

// _M_get_insert_hint_unique_pos.
inline RbNode* GetInsertHintUniquePos415(NameplateRegistry* reg, RbNode* pos, std::uint64_t k,
                                         bool* force_left) {
    RbNode* hdr = &reg->header;
    if (pos == hdr) {
        if (reg->count != 0 && KeyOf(hdr->right) < k) {
            *force_left = false;
            return hdr->right;
        }
        return GetInsertUniquePos415(hdr, k, force_left);
    }
    if (k < KeyOf(pos)) {
        if (pos == hdr->left) {
            *force_left = true;
            return pos;
        }
        RbNode* before = sub_140aec1b0(pos);
        if (KeyOf(before) < k) {
            if (before->right == nullptr) {
                *force_left = false;
                return before;
            }
            *force_left = true;
            return pos;
        }
        return GetInsertUniquePos415(hdr, k, force_left);
    }
    if (KeyOf(pos) < k) {
        if (pos == hdr->right) {
            *force_left = false;
            return pos;
        }
        RbNode* after = sub_140aec260(pos);
        if (k < KeyOf(after)) {
            if (pos->right == nullptr) {
                *force_left = false;
                return pos;
            }
            *force_left = true;
            return after;
        }
        return GetInsertUniquePos415(hdr, k, force_left);
    }
    return nullptr;
}

}  // namespace

// 0x14069ee20
std::uint64_t NameplateRegistry_Insert(NameplateRegistry** self, const Str* package,
                                       std::int64_t world_scope, const NameplateStyle* style) {
    std::uint64_t len = package->n;
    if (len == 0 || len > 0x80 || sub_140a3ad40(package, '.', 0) == -1) {
        ThrowInvalidArgument415(GB_GP(const char, 0x140c983d8));  // "nameplate requires a qualified package"
    }
    const unsigned char* c = reinterpret_cast<const unsigned char*>(package->p);
    const unsigned char* end = c + len;
    do {
        std::uint32_t ch = *c;
        if (static_cast<std::uint8_t>((ch & 0xdfu) - 0x41u) > 0x19u) {
            std::uint8_t d = static_cast<std::uint8_t>(ch - 0x2du);
            if (d > 0x32u || ((0xfffbffffffffe004ull >> d) & 1u) != 0) {
                ThrowInvalidArgument415(GB_GP(const char, 0x140c98400));  // "nameplate package has invalid characters"
            }
        }
        ++c;
    } while (c != end);

    sub_140699ca0(style);
    if (world_scope <= 0) {
        ThrowInvalidArgument415(GB_GP(const char, 0x140c98430));  // "nameplate requires a positive world scope"
    }

    NameplateRegistry* reg = *self;
    if (reg->value_48 == 0) return 0;
    std::uint64_t n = reg->count;
    if (n > 0x3f) ThrowQuotaExceeded415();
    std::uint64_t plen = package->n;
    if (plen != 0) {
        RbNode* hdr = &reg->header;
        RbNode* it = hdr->left;
        if (it != hdr) {
            n = 0;
            do {
                NameplateNode* e = reinterpret_cast<NameplateNode*>(it);
                if (plen == e->package.n) {
                    n += sub_1409e1468(e->package.p, package->p, plen) == 0 ? 1u : 0u;
                }
                it = sub_140aec260(it);
            } while (it != hdr);
            if (n > 0xf) ThrowQuotaExceeded415();
        }
    } else if (n > 0xf) {
        ThrowQuotaExceeded415();
    }

    // handle = counter++ (lock cmpxchg loop, bounded by 0x3fffffffffffffff)
    std::uint64_t* counter = GB_GP(std::uint64_t, 0x140b9c668);
    std::uint64_t handle = *reinterpret_cast<volatile std::uint64_t*>(counter);
    for (;;) {
        if (handle > 0x3fffffffffffffffull) ThrowHandlesExhausted415();
        if (__atomic_compare_exchange_n(counter, &handle, handle + 1, false, __ATOMIC_SEQ_CST,
                                        __ATOMIC_SEQ_CST)) {
            break;
        }
    }

    reg = *self;
    std::uint64_t value_38 = reg->value_48;
    RbNode* hdr = &reg->header;
    Str tmp;
    tmp.p = tmp.buf;
    sub_1400883a0(&tmp, package->p, package->n);
    NameplateStyle st = *style;

    // lower_bound(handle)
    RbNode* pos = hdr;
    for (RbNode* x = hdr->parent; x != nullptr;) {
        if (KeyOf(x) < handle) {
            x = x->right;
        } else {
            pos = x;
            x = x->left;
        }
    }

    if (pos == hdr || handle < KeyOf(pos)) {
        NameplateNode* node;
        {
            StrDisposeGuard415 guard{&tmp};
            node = static_cast<NameplateNode*>(sub_140af2030(0x98));
            guard.s = nullptr;
        }
        node->key = handle;
        node->handle = handle;
        node->world_scope = world_scope;
        node->value_38 = value_38;
        node->package.p = node->package.buf;
        if (tmp.p != tmp.buf) {
            node->package.p = tmp.p;
            node->package.cap = tmp.cap;
        } else {
            CopyBytes415(node->package.buf, tmp.buf, static_cast<std::uint32_t>(tmp.n) + 1u);
        }
        node->package.n = tmp.n;
        tmp.p = tmp.buf;
        node->style = st;
        tmp.buf[0] = 0;
        tmp.n = 0;

        bool force_left = false;
        RbNode* parent = GetInsertHintUniquePos415(reg, pos, handle, &force_left);
        if (parent == nullptr) {
            sub_140acf650(&node->package);
            sub_140af1ff0(node, 0x98);
        } else {
            bool insert_left = force_left || parent == hdr || handle < KeyOf(parent);
            sub_140aecde0(insert_left, &node->base, parent, hdr);
            reg->count = reg->count + 1;
        }
    }

    if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, tmp.cap + 1);
    return handle;
}

// 0x14069f610
std::uint32_t NameplateRegistry_SetStyle(NameplateRegistry** self, const Str* package,
                                         std::uint64_t handle, const NameplateStyle* style) {
    NameplateNode* node = FindExact415(*self, handle);
    if (node == nullptr) return 0;
    std::uint64_t n = node->package.n;
    if (n != package->n) return 0;
    if (n != 0 && sub_1409e1468(node->package.p, package->p, n) != 0) return 0;
    sub_140699ca0(style);
    if (style->net_id != node->style.net_id) {
        ThrowInvalidArgument415(GB_GP(const char, 0x140c984a0));  // "nameplate selector is immutable"
    }
    // 0x32 bytes: three 16-byte blocks and the u16 at +0x30
    const unsigned char* src = reinterpret_cast<const unsigned char*>(style);
    unsigned char* dst = reinterpret_cast<unsigned char*>(&node->style);
    for (int i = 0; i < 0x30; ++i) dst[i] = src[i];
    node->style.value_30 = style->value_30;
    return 1;
}

// 0x14069f740
std::uint32_t NameplateRegistry_Erase(NameplateRegistry** self, const Str* package, std::uint64_t handle) {
    NameplateRegistry* reg = *self;
    RbNode* hdr = &reg->header;
    NameplateNode* node = FindExact415(reg, handle);
    if (node == nullptr) return 0;
    std::uint64_t n = node->package.n;
    if (n != package->n) return 0;
    if (n != 0 && sub_1409e1468(node->package.p, package->p, n) != 0) return 0;
    NameplateNode* z = reinterpret_cast<NameplateNode*>(sub_140aec890(&node->base, hdr));
    if (z->package.p != z->package.buf) sub_140af1ff0(z->package.p, z->package.cap + 1);
    sub_140af1ff0(z, 0x98);
    reg->count = reg->count - 1;
    return 1;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x14069ee20, gt::lua_bridge::NameplateRegistry_Insert)
GB_HOOK(0x14069f610, gt::lua_bridge::NameplateRegistry_SetStyle)
GB_HOOK(0x14069f740, gt::lua_bridge::NameplateRegistry_Erase)
