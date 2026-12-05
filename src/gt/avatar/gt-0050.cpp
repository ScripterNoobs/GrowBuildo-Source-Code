// Batch gt-0050 (index 49, 0x1400cbfa0 .. 0x1400d35d0), "avatar / players / pets".
//
// Contents:
//  * 0x1400cbfa0  erase one entry of an LRU-style container: a std::list of
//                 shared_ptr<T> (node 0x20) indexed by a
//                 std::map<Key12, list_iterator> (node 0x38).  Erases the
//                 list node and re-points / erases the map entry that refers
//                 to it.  std::map::operator[] / _M_emplace_hint_unique /
//                 _M_get_insert_hint_unique_pos are inlined.
//  * 0x1400cc7e0  avatar-side reset: boost::signals2::connection::disconnect()
//                 (weak_ptr lock, garbage_collecting_lock with auto_buffer<
//                 shared_ptr<void>, store_n_objects<10>>) inlined, followed by
//                 a series of member resets.
//  * 0x1400ccb40  "Native item resources" retained avatar renderer LoadResources.
//  * 29 byte-identical instantiations of
//                 std::_Rb_tree<Key12, ...>::_M_get_insert_unique_pos(const Key12&)
//                 (hidden struct return), comparator below.
//  * 8 byte-identical instantiations of _Rb_tree::_M_copy<_Alloc_node> for
//                 24-byte trivially copyable values (node 0x38), differing only
//                 in the recursive call and the _M_erase of the catch(...) pad.
//
// Key12 comparator (from the assembly of all instances):
//   less(a, b) = a.k0 == b.k0 ? (a.k0 == 1 && a.k2 < b.k2) : a.k0 < b.k0
// (signed 32-bit compares; key at node+0x20: k0 +0x20, k1 +0x24, k2 +0x28).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

struct Key12 {
    std::int32_t k0;  // +0x00
    std::int32_t k1;  // +0x04 (not compared)
    std::int32_t k2;  // +0x08
};
static_assert(sizeof(Key12) == 12);

// _Rb_tree_node<pair<const Key12, X>> with an 8-byte mapped value (node 0x38).
struct KeyNode {
    std::int32_t color;       // +0x00
    std::uint8_t unknown_04[4];
    KeyNode* parent;          // +0x08
    KeyNode* left;            // +0x10
    KeyNode* right;           // +0x18
    Key12 key;                // +0x20
    std::uint8_t unknown_2c[4];
    void* value;              // +0x30
};
static_assert(offsetof(KeyNode, parent) == 0x08);
static_assert(offsetof(KeyNode, left) == 0x10);
static_assert(offsetof(KeyNode, right) == 0x18);
static_assert(offsetof(KeyNode, key) == 0x20);
static_assert(offsetof(KeyNode, value) == 0x30);
static_assert(sizeof(KeyNode) == 0x38);  // operator new(0x38)

// std::_Rb_tree impl as seen from the tree pointer (comparator is empty).
struct KeyTree {
    std::uint8_t compare_00[8];  // +0x00 (empty std::less-like functor)
    KeyNode header;              // +0x08 color, +0x10 root, +0x18 leftmost, +0x20 rightmost
};
static_assert(offsetof(KeyTree, header) == 0x08);
// header.parent == root (+0x10), header.left == leftmost (+0x18),
// header.right == rightmost (+0x20); node_count overlays header.key (+0x28).

struct RbPair {
    KeyNode* first;
    KeyNode* second;
};
static_assert(sizeof(RbPair) == 0x10);

// std::_List_node<std::shared_ptr<T>> (node 0x20).
struct SpListNode {
    SpListNode* next;   // +0x00
    SpListNode* prev;   // +0x08
    void* sp_ptr;       // +0x10
    void* sp_ctrl;      // +0x18 _Sp_counted_base*
};
static_assert(offsetof(SpListNode, sp_ctrl) == 0x18);
static_assert(sizeof(SpListNode) == 0x20);  // operator delete(p, 0x20)

// The container erased from by 0x1400cbfa0.
struct LruIndex {
    SpListNode* list_next;       // +0x00 std::list header _M_next
    SpListNode* list_prev;       // +0x08 std::list header _M_prev
    std::uint64_t list_size;     // +0x10
    std::uint8_t map_cmp_18[8];  // +0x18 std::map (tree pointer for _M_get_insert_unique_pos)
    std::int32_t map_color_20;   // +0x20 header
    std::uint8_t unknown_24[4];
    KeyNode* map_root;           // +0x28
    KeyNode* map_leftmost;       // +0x30
    KeyNode* map_rightmost;      // +0x38
    std::uint64_t map_count;     // +0x40
};
static_assert(offsetof(LruIndex, list_size) == 0x10);
static_assert(offsetof(LruIndex, map_cmp_18) == 0x18);
static_assert(offsetof(LruIndex, map_color_20) == 0x20);
static_assert(offsetof(LruIndex, map_root) == 0x28);
static_assert(offsetof(LruIndex, map_leftmost) == 0x30);
static_assert(offsetof(LruIndex, map_rightmost) == 0x38);
static_assert(offsetof(LruIndex, map_count) == 0x40);

// _Rb_tree node with 24-byte value (node 0x38) for the _M_copy instances.
struct RbNode24 {
    std::int32_t color;
    std::uint8_t unknown_04[4];
    RbNode24* parent;
    RbNode24* left;
    RbNode24* right;
    std::uint64_t value[3];
};
static_assert(offsetof(RbNode24, value) == 0x20);
static_assert(sizeof(RbNode24) == 0x38);

// boost::signals2::detail::garbage_collecting_lock<connection_body_base>
// (auto_buffer<shared_ptr<void>, store_n_objects<10>> + mutex reference).
struct SpVoid {
    void* ptr;
    void* ctrl;  // _Sp_counted_base*
};
struct GcLock {
    SpVoid storage[10];       // +0x00
    std::uint64_t capacity;   // +0xa0
    SpVoid* buffer;           // +0xa8
    std::uint64_t size;       // +0xb0
    void* mutex;              // +0xb8 connection_body_base& (lock/unlock vslots 0x18/0x20)
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, mutex) == 0xb8);

}  // namespace

extern "C" {
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
KeyNode* sub_140aec1b0(KeyNode* x);                       // std::_Rb_tree_decrement
KeyNode* sub_140aec260(KeyNode* x);                       // std::_Rb_tree_increment
KeyNode* sub_140aec890(KeyNode* z, KeyNode* header);      // std::_Rb_tree_rebalance_for_erase
void sub_140aecde0(bool insert_left, KeyNode* x, KeyNode* p, KeyNode* header);  // _Rb_tree_insert_and_rebalance
void sub_140ae6750(SpListNode* n);                        // std::__detail::_List_node_base::_M_unhook
void sub_140001a90(void* ctrl);                           // _Sp_counted_base::_M_release
RbPair* sub_1400d28e0(RbPair* out, void* tree, const Key12* k);  // _M_get_insert_unique_pos

// 0x1400cc7e0 callees
void sub_14000de10(void* p);
void sub_1407f4180(void* p);
void sub_1403c5240(void* p);
void sub_1400888e0(void* body, GcLock* lock);             // connection_body::dec_slot_refcount
void sub_140b6df20(GcLock* lock);                         // ~auto_buffer (landing pad)
void sub_140001bd0(GcLock* lock);                         // ~garbage_collecting_lock (landing pad)
void sub_1405f0550(void* p);
void sub_14039eef0(void* p);
void sub_1402af2d0(void* p, std::uint64_t a, std::uint64_t b, std::uint64_t c);
void sub_1402dc080(void* p);
void sub_14028e3c0(void* p);
void sub_140105c90(void* p);
void sub_1402fa4f0(void* p);
void sub_1402d2350(void* p);
void sub_1400032c0(void* p);
void sub_14006d8d0(void* p);
std::uint64_t sub_140001e60(void* p);

// 0x1400ccb40 callees
void sub_14009da80(void* node);                           // _Rb_tree<..., std::string>::_M_erase
void sub_14038a790(void* p);
void sub_140365cc0(void* self, void* a, void* b);
void sub_14024b2a0(void* p);
void* sub_1407cda80(void* p);
void sub_1407ca3f0(void* a, void* b);
std::uint64_t sub_140305160(const char* msg);
void* sub_140af2120(std::uint64_t size);                  // __cxa_allocate_exception
void sub_140af2410(void* e);                              // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140abd5c0(void* e, const char* msg);             // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* e);                              // std::runtime_error::~runtime_error
void sub_140aa5ba0(void* e, const char* msg);             // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                              // std::logic_error::~logic_error

// _M_copy instances and the _M_erase of their landing pads
RbNode24* sub_1400d2e60(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d2f70(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d3080(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d3190(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d32a0(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d33b0(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d34c0(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d35d0(RbNode24* x, RbNode24* p);
void sub_1400ab4a0(RbNode24* top);
void sub_1400ab6c0(RbNode24* top);
void sub_1400ab870(RbNode24* top);
void sub_1400aba20(RbNode24* top);
void sub_1400abbd0(RbNode24* top);
void sub_1400abd80(RbNode24* top);
void sub_1400abf30(RbNode24* top);
void sub_1400ac0e0(RbNode24* top);
}

namespace gt::avatar {
namespace {

inline bool KeyLess(const Key12& a, const Key12& b) {
    if (a.k0 == b.k0) return a.k0 == 1 && a.k2 < b.k2;
    return a.k0 < b.k0;
}

// std::_Rb_tree<Key12,...>::_M_get_insert_unique_pos (bits/stl_tree.h)
inline RbPair* GetInsertUniquePos(RbPair* out, KeyTree* tree, const Key12* k) {
    KeyNode* header = &tree->header;
    KeyNode* x = header->parent;  // root
    KeyNode* y = header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = KeyLess(*k, x->key);
        x = comp ? x->left : x->right;
    }
    KeyNode* j = y;
    if (comp) {
        if (j == header->left) {  // begin()
            out->first = nullptr;
            out->second = y;
            return out;
        }
        j = sub_140aec1b0(j);
    }
    if (KeyLess(j->key, *k)) {
        out->first = nullptr;
        out->second = y;
        return out;
    }
    out->first = j;
    out->second = nullptr;
    return out;
}

inline KeyNode* MapEnd(LruIndex* self) {
    return reinterpret_cast<KeyNode*>(&self->map_color_20);
}

}  // namespace

RbPair* RbGetInsertUniquePos(RbPair* out, KeyTree* tree, const Key12* k) {
    return GetInsertUniquePos(out, tree, k);
}

// 0x1400cbfa0: erase list element *it (key k) and fix the map index.
// Returns the iterator following the erased list node.
SpListNode* LruIndexErase(LruIndex* self, const Key12* k, SpListNode** it) {
    KeyNode* end = MapEnd(self);
    // lower_bound(k)
    KeyNode* y = end;
    for (KeyNode* x = self->map_root; x != nullptr;) {
        if (!KeyLess(x->key, *k)) {
            y = x;
            x = x->left;
        } else {
            x = x->right;
        }
    }
    SpListNode* cur = *it;
    if (cur == y->value) {
        SpListNode* next = cur->next;
        // upper_bound(k)
        KeyNode* u = end;
        for (KeyNode* x = self->map_root; x != nullptr;) {
            if (KeyLess(*k, x->key)) {
                u = x;
                x = x->left;
            } else {
                x = x->right;
            }
        }
        void* following = (u == end) ? static_cast<void*>(self) : u->value;
        if (following == next) {
            // map.erase(y)
            KeyNode* n = sub_140aec890(y, end);
            sub_140af1ff0(n, 0x38);
            --self->map_count;
        } else {
            // map[k] = next
            KeyNode* lb = end;
            for (KeyNode* x = self->map_root; x != nullptr;) {
                if (!KeyLess(x->key, *k)) {
                    lb = x;
                    x = x->left;
                } else {
                    x = x->right;
                }
            }
            if (lb == end || KeyLess(*k, lb->key)) {
                // _M_emplace_hint_unique(lb, piecewise_construct, tuple<const Key12&>(k), tuple<>())
                KeyNode* z = static_cast<KeyNode*>(sub_140af2030(0x38));
                z->value = nullptr;
                *reinterpret_cast<std::uint64_t*>(&z->key) = *reinterpret_cast<const std::uint64_t*>(k);
                z->key.k2 = k->k2;
                // _M_get_insert_hint_unique_pos(lb, z->key)
                KeyNode* pos = lb;
                RbPair r;
                bool have = false;
                if (pos == end) {
                    if (self->map_count != 0 && KeyLess(self->map_rightmost->key, z->key)) {
                        r.first = nullptr;
                        r.second = self->map_rightmost;
                        have = true;
                    }
                } else if (KeyLess(z->key, pos->key)) {
                    if (pos == self->map_leftmost) {
                        r.first = self->map_leftmost;
                        r.second = self->map_leftmost;
                        have = true;
                    } else {
                        KeyNode* before = sub_140aec1b0(pos);
                        if (KeyLess(before->key, z->key)) {
                            if (before->right == nullptr) {
                                r.first = nullptr;
                                r.second = before;
                            } else {
                                r.first = pos;
                                r.second = pos;
                            }
                            have = true;
                        }
                    }
                } else if (KeyLess(pos->key, z->key)) {
                    if (pos == self->map_rightmost) {
                        r.first = nullptr;
                        r.second = self->map_rightmost;
                        have = true;
                    } else {
                        KeyNode* after = sub_140aec260(pos);
                        if (KeyLess(z->key, after->key)) {
                            if (pos->right == nullptr) {
                                r.first = nullptr;
                                r.second = pos;
                            } else {
                                r.first = after;
                                r.second = after;
                            }
                            have = true;
                        }
                    }
                } else {
                    r.first = pos;
                    r.second = nullptr;
                    have = true;
                }
                if (!have) {
                    RbPair tmp;
                    sub_1400d28e0(&tmp, &self->map_cmp_18, &z->key);
                    r = tmp;
                }
                if (r.second != nullptr) {
                    bool insert_left = r.first != nullptr || r.second == end || KeyLess(z->key, r.second->key);
                    sub_140aecde0(insert_left, z, r.second, end);
                    ++self->map_count;
                    lb = z;
                } else {
                    sub_140af1ff0(z, 0x38);
                    lb = r.first;
                }
            }
            lb->value = next;
        }
        cur = *it;
    }
    // list.erase(cur)
    SpListNode* ret = cur->next;
    --self->list_size;
    sub_140ae6750(cur);
    if (cur->sp_ctrl != nullptr) sub_140001a90(cur->sp_ctrl);
    sub_140af1ff0(cur, 0x20);
    return ret;
}

namespace {

// Inlined ~shared_ptr<void> release (destructor context: noexcept).
inline void SpReleaseInline(void* ctrl) noexcept {
    auto* cnt = static_cast<char*>(ctrl);
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(cnt + 8), 1, __ATOMIC_ACQ_REL) != 0) return;
    GB_VCALL(void(void*), ctrl, 0x10)(ctrl);  // _M_dispose
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(cnt + 0xc), 1, __ATOMIC_ACQ_REL) != 0) return;
    auto destroy = GB_VCALL(void(void*), ctrl, 0x18);
    if (reinterpret_cast<void*>(destroy) == GB_G(void*, 0x140d05610)) {
        GB_VCALL(void(void*), ctrl, 0x08)(ctrl);  // devirtualised default _M_destroy -> deleting dtor
    } else {
        destroy(ctrl);
    }
}

// ~garbage_collecting_lock: unlock, then ~auto_buffer (destructor: noexcept).
inline void GcLockRelease(GcLock* lk) noexcept {
    GB_VCALL(void(void*), lk->mutex, 0x20)(lk->mutex);
    SpVoid* buf = lk->buffer;
    if (buf != nullptr) {
        if (lk->size != 0) {
            SpVoid* first = buf - 1;
            SpVoid* p = buf + (lk->size - 1);
            while (first < p) {
                if (p->ctrl != nullptr) SpReleaseInline(p->ctrl);
                --p;
            }
            buf = lk->buffer;
        }
        if (lk->capacity > 10) sub_140af1ff0(buf, lk->capacity << 4);
    }
}

}  // namespace

// 0x1400cc7e0
std::uint64_t AvatarReset_1400cc7e0(char** self) {
    sub_14000de10(*self);
    sub_1407f4180(*self + 0xf168);
    sub_1403c5240(*self + 0xb9a8);
    char* s = *self;
    void* ctrl = GB_FIELD(void*, s, 0xb9a0);
    if (ctrl != nullptr) {
        // weak_ptr<connection_body_base>::lock()
        std::int32_t* use = reinterpret_cast<std::int32_t*>(static_cast<char*>(ctrl) + 8);
        std::int32_t c = *use;
        while (c != 0) {
            if (__atomic_compare_exchange_n(use, &c, c + 1, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) break;
        }
        if (c != 0) {
            void* body = GB_FIELD(void*, s, 0xb998);
            if (body != nullptr) {
                // connection_body_base::disconnect()
                GcLock lk;
                lk.mutex = body;
                lk.buffer = lk.storage;
                lk.capacity = 10;
                lk.size = 0;
                try {
                    GB_VCALL(void(void*), body, 0x18)(body);  // lock()
                } catch (...) {
                    if (lk.buffer != nullptr) sub_140b6df20(&lk);
                    sub_140001a90(ctrl);
                    throw;
                }
                if (GB_FIELD(std::uint8_t, body, 0x18) != 0) {
                    GB_FIELD(std::uint8_t, body, 0x18) = 0;
                    try {
                        sub_1400888e0(body, &lk);
                    } catch (...) {
                        sub_140001bd0(&lk);
                        sub_140001a90(ctrl);
                        throw;
                    }
                }
                GcLockRelease(&lk);
            }
            sub_140001a90(ctrl);
        }
    }
    void* p = GB_FIELD(void*, s, 0xb980);
    GB_FIELD(void*, s, 0xb980) = nullptr;
    if (p != nullptr) {
        sub_1405f0550(p);
        sub_140af1ff0(p, 0xf8);
    }
    GB_FIELD(std::uint8_t, s, 0xb988) = 0;
    GB_FIELD(std::uint64_t, s, 0xb98c) = 0x100000000ull;
    sub_14039eef0(*self + 0xb578);
    sub_1402af2d0(*self + 0xbb38, 0, 1, 0);
    sub_1402dc080(*self + 0xc4f0);
    sub_14028e3c0(*self + 0xbaa8);
    char* c1 = *self;
    if (GB_FIELD(std::uint8_t, c1, 0xca00) != 0) {
        sub_140105c90(c1 + 0xd4e0);
        c1 = *self;
        GB_FIELD(std::uint8_t, c1, 0xca00) = 0;
    }
    sub_1402fa4f0(c1 + 0xc778);
    sub_1402d2350(*self + 0xc038);
    char* d = *self;
    void* q = GB_FIELD(void*, d, 0xc698);
    char* c2 = d;
    GB_FIELD(void*, d, 0xc698) = nullptr;
    if (q != nullptr) {
        sub_1405f0550(q);
        sub_140af1ff0(q, 0xf8);
        c2 = *self;
    }
    GB_FIELD(std::uint32_t, d, 0xc6e8) = 0;
    GB_FIELD(std::uint32_t, d, 0xc724) = 0x3f800000u;  // 1.0f
    GB_FIELD(std::uint32_t, d, 0xc730) = 100;
    sub_1400032c0(c2 + 0x2220);
    sub_14006d8d0(*self);
    return sub_140001e60(*self + 0xca34);
}

// 0x1400ccb40: retained avatar renderer LoadResources
std::uint64_t ItemAvatarLoadResources_1400ccb40(char** self) {
    char* d = *self;
    // std::map<?, std::string>::clear() (_M_erase inlined at the top level)
    char* x = GB_FIELD(char*, d, 0x3ce0);
    while (x != nullptr) {
        char* n = x;
        sub_14009da80(GB_FIELD(void*, x, 0x18));
        char* str = GB_FIELD(char*, n, 0x20);
        x = GB_FIELD(char*, x, 0x10);
        if (str != n + 0x30) sub_140af1ff0(str, GB_FIELD(std::uint64_t, n, 0x30) + 1);
        sub_140af1ff0(n, 0x48);
    }
    char* r = GB_FIELD(char*, d, 0x3b20);
    GB_FIELD(void*, d, 0x3ce0) = nullptr;
    GB_FIELD(char*, d, 0x3ce8) = d + 0x3cd8;
    GB_FIELD(char*, d, 0x3cf0) = d + 0x3cd8;
    GB_FIELD(std::uint64_t, d, 0x3cf8) = 0;
    char* owner;
    std::uint64_t v;
    if (r != nullptr && GB_FIELD(char*, r, 0x120) == d + 0xeb80) {
        owner = GB_FIELD(char*, r, 0x120);
        v = GB_FIELD(std::uint64_t, d, 0xeb88);
        GB_FIELD(std::uint64_t, r, 0x128) = v;
    } else {
        void* u = GB_FIELD(void*, d, 0x3b60);
        GB_FIELD(void*, d, 0x3b60) = nullptr;
        if (u != nullptr) {
            sub_14038a790(u);
            sub_140af1ff0(u, 0xe28);
        }
        r = static_cast<char*>(sub_140af2030(0x4f0));
        try {
            sub_140365cc0(r, d + 0xeb80, d + 0x3c38);
        } catch (...) {
            sub_140af1ff0(r, 0x4f0);
            throw;
        }
        char* old = GB_FIELD(char*, d, 0x3b20);
        GB_FIELD(char*, d, 0x3b20) = r;
        if (old != nullptr) {
            sub_14024b2a0(old);
            sub_140af1ff0(old, 0x4f0);
            r = GB_FIELD(char*, d, 0x3b20);
        }
        GB_FIELD(std::uint8_t, d, 0x3bb8) = 0;
        owner = GB_FIELD(char*, r, 0x120);
        v = GB_FIELD(std::uint64_t, r, 0x128);
    }
    if (GB_FIELD(std::uint64_t, owner, 8) != v) {
        void* e = sub_140af2120(0x10);
        try {
            sub_140abd5c0(e, GB_GP(const char, 0x140bcf250));  // "avatar resource metadata owner replaced"
        } catch (...) {
            sub_140af2410(e);
            throw;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
    }
    void* res = sub_1407cda80(r + 0x20);
    char* cur = GB_FIELD(char*, d, 0x3b20);
    if (cur == nullptr || GB_FIELD(void*, cur, 0xe0) != res) {
        void* e = sub_140af2120(0x10);
        try {
            sub_140aa5ba0(e, GB_GP(const char, 0x140bcf2c0));  // "Item avatar renderer owner unavailable"
        } catch (...) {
            sub_140af2410(e);
            throw;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    sub_1407ca3f0(GB_FIELD(void*, cur, 0xe0), cur + 0x20);
    // "Native item resources: retained avatar renderer LoadResources complete"
    return sub_140305160(GB_GP(const char, 0x140bcf278));
}

namespace {

inline RbNode24* CloneNode(const RbNode24* x) {
    RbNode24* n = static_cast<RbNode24*>(sub_140af2030(0x38));
    n->value[0] = x->value[0];
    n->value[1] = x->value[1];
    n->value[2] = x->value[2];
    n->right = nullptr;
    n->left = nullptr;
    n->color = x->color;
    return n;
}

template <RbNode24* (*Self)(RbNode24*, RbNode24*), void (*Erase)(RbNode24*)>
inline RbNode24* RbCopy(RbNode24* x, RbNode24* p) {
    RbNode24* top = CloneNode(x);
    top->parent = p;
    try {
        if (x->right != nullptr) top->right = Self(x->right, top);
        p = top;
        x = x->left;
        while (x != nullptr) {
            RbNode24* y = CloneNode(x);
            p->left = y;
            y->parent = p;
            if (x->right != nullptr) y->right = Self(x->right, y);
            p = y;
            x = x->left;
        }
    } catch (...) {
        Erase(top);
        throw;
    }
    return top;
}

}  // namespace

RbNode24* RbTreeCopy_1400d2e60(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d2e60, sub_1400ab4a0>(x, p); }
RbNode24* RbTreeCopy_1400d2f70(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d2f70, sub_1400ab6c0>(x, p); }
RbNode24* RbTreeCopy_1400d3080(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d3080, sub_1400ab870>(x, p); }
RbNode24* RbTreeCopy_1400d3190(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d3190, sub_1400aba20>(x, p); }
RbNode24* RbTreeCopy_1400d32a0(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d32a0, sub_1400abbd0>(x, p); }
RbNode24* RbTreeCopy_1400d33b0(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d33b0, sub_1400abd80>(x, p); }
RbNode24* RbTreeCopy_1400d34c0(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d34c0, sub_1400abf30>(x, p); }
RbNode24* RbTreeCopy_1400d35d0(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d35d0, sub_1400ac0e0>(x, p); }

// One distinct function per instance (each needs its own hook record).
#define GB_B49_POS(VA)                                                         \
    RbPair* RbGetInsertUniquePos_##VA(RbPair* out, KeyTree* tree, const Key12* k) { \
        return GetInsertUniquePos(out, tree, k);                               \
    }
GB_B49_POS(1400cc520)
GB_B49_POS(1400cc680)
GB_B49_POS(1400d0670)
GB_B49_POS(1400d07e0)
GB_B49_POS(1400d0940)
GB_B49_POS(1400d0aa0)
GB_B49_POS(1400d0c00)
GB_B49_POS(1400d0d60)
GB_B49_POS(1400d0ec0)
GB_B49_POS(1400d1020)
GB_B49_POS(1400d1180)
GB_B49_POS(1400d12e0)
GB_B49_POS(1400d1440)
GB_B49_POS(1400d15a0)
GB_B49_POS(1400d1700)
GB_B49_POS(1400d1860)
GB_B49_POS(1400d19c0)
GB_B49_POS(1400d1b20)
GB_B49_POS(1400d1c80)
GB_B49_POS(1400d1de0)
GB_B49_POS(1400d1f40)
GB_B49_POS(1400d20a0)
GB_B49_POS(1400d2200)
GB_B49_POS(1400d2360)
GB_B49_POS(1400d24c0)
GB_B49_POS(1400d2620)
GB_B49_POS(1400d2780)
GB_B49_POS(1400d28e0)
GB_B49_POS(1400d2a40)
#undef GB_B49_POS

}  // namespace gt::avatar

GB_HOOK(0x1400cbfa0, gt::avatar::LruIndexErase)
GB_HOOK(0x1400cc7e0, gt::avatar::AvatarReset_1400cc7e0)
GB_HOOK(0x1400ccb40, gt::avatar::ItemAvatarLoadResources_1400ccb40)

GB_HOOK(0x1400cc520, gt::avatar::RbGetInsertUniquePos_1400cc520)
GB_HOOK(0x1400cc680, gt::avatar::RbGetInsertUniquePos_1400cc680)
GB_HOOK(0x1400d0670, gt::avatar::RbGetInsertUniquePos_1400d0670)
GB_HOOK(0x1400d07e0, gt::avatar::RbGetInsertUniquePos_1400d07e0)
GB_HOOK(0x1400d0940, gt::avatar::RbGetInsertUniquePos_1400d0940)
GB_HOOK(0x1400d0aa0, gt::avatar::RbGetInsertUniquePos_1400d0aa0)
GB_HOOK(0x1400d0c00, gt::avatar::RbGetInsertUniquePos_1400d0c00)
GB_HOOK(0x1400d0d60, gt::avatar::RbGetInsertUniquePos_1400d0d60)
GB_HOOK(0x1400d0ec0, gt::avatar::RbGetInsertUniquePos_1400d0ec0)
GB_HOOK(0x1400d1020, gt::avatar::RbGetInsertUniquePos_1400d1020)
GB_HOOK(0x1400d1180, gt::avatar::RbGetInsertUniquePos_1400d1180)
GB_HOOK(0x1400d12e0, gt::avatar::RbGetInsertUniquePos_1400d12e0)
GB_HOOK(0x1400d1440, gt::avatar::RbGetInsertUniquePos_1400d1440)
GB_HOOK(0x1400d15a0, gt::avatar::RbGetInsertUniquePos_1400d15a0)
GB_HOOK(0x1400d1700, gt::avatar::RbGetInsertUniquePos_1400d1700)
GB_HOOK(0x1400d1860, gt::avatar::RbGetInsertUniquePos_1400d1860)
GB_HOOK(0x1400d19c0, gt::avatar::RbGetInsertUniquePos_1400d19c0)
GB_HOOK(0x1400d1b20, gt::avatar::RbGetInsertUniquePos_1400d1b20)
GB_HOOK(0x1400d1c80, gt::avatar::RbGetInsertUniquePos_1400d1c80)
GB_HOOK(0x1400d1de0, gt::avatar::RbGetInsertUniquePos_1400d1de0)
GB_HOOK(0x1400d1f40, gt::avatar::RbGetInsertUniquePos_1400d1f40)
GB_HOOK(0x1400d20a0, gt::avatar::RbGetInsertUniquePos_1400d20a0)
GB_HOOK(0x1400d2200, gt::avatar::RbGetInsertUniquePos_1400d2200)
GB_HOOK(0x1400d2360, gt::avatar::RbGetInsertUniquePos_1400d2360)
GB_HOOK(0x1400d24c0, gt::avatar::RbGetInsertUniquePos_1400d24c0)
GB_HOOK(0x1400d2620, gt::avatar::RbGetInsertUniquePos_1400d2620)
GB_HOOK(0x1400d2780, gt::avatar::RbGetInsertUniquePos_1400d2780)
GB_HOOK(0x1400d28e0, gt::avatar::RbGetInsertUniquePos_1400d28e0)
GB_HOOK(0x1400d2a40, gt::avatar::RbGetInsertUniquePos_1400d2a40)

GB_HOOK(0x1400d2e60, gt::avatar::RbTreeCopy_1400d2e60)
GB_HOOK(0x1400d2f70, gt::avatar::RbTreeCopy_1400d2f70)
GB_HOOK(0x1400d3080, gt::avatar::RbTreeCopy_1400d3080)
GB_HOOK(0x1400d3190, gt::avatar::RbTreeCopy_1400d3190)
GB_HOOK(0x1400d32a0, gt::avatar::RbTreeCopy_1400d32a0)
GB_HOOK(0x1400d33b0, gt::avatar::RbTreeCopy_1400d33b0)
GB_HOOK(0x1400d34c0, gt::avatar::RbTreeCopy_1400d34c0)
GB_HOOK(0x1400d35d0, gt::avatar::RbTreeCopy_1400d35d0)
