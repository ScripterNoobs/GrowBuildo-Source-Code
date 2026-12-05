// Batch gt-0046 (index 45): gt-app functions 0x1400bdc70..0x1400c039a
// ("menus / HUD / GUI components"), translated from the original disassembly
// (out/cache/text.dis) with the ida-full Hex-Rays output as a guide.
//
// All eight functions are LTO-inlined libstdc++ red-black-tree code over a
// std::map / std::set whose key is
//     struct { int32 kind; pad[4]; int32 value; pad[4]; }      (node +0x20)
// ordered by
//     a < b  <=>  a.kind < b.kind  ||  (a.kind == b.kind && a.kind == 1 && a.value < b.value)
// (signed compares).
//
//   0x1400bdc70  _Rb_tree::_M_insert_unique(const value_type&) used in void
//                context: key + 8-byte mapped value (24 bytes copied), node 0x38.
//                get_insert_unique_pos = 0x1400d0670, tree object at +0 of arg1
//                (header +0x08, node_count +0x28).
//
//   0x1400bdd20, 0x1400be2a0, 0x1400be820, 0x1400beda0, 0x1400bf320,
//   0x1400bf8a0, 0x1400bfe20 : seven instantiations of one container method,
//                identical except for the out-of-line _M_get_insert_unique_pos
//                they call (0x1400d07e0, d0aa0, d0c00, d0d60, d1020, d1180, d12e0).
//                The container is
//                    +0x00 std::list<boost::shared_ptr<T>> (node 0x20: next, prev, px, pn)
//                    +0x10 list size
//                    +0x18 std::map<Key, list iterator> (header +0x20, root +0x28,
//                          leftmost +0x30, rightmost +0x38, node_count +0x40)
//                The method erases one list element `*it` and keeps the map
//                pointing at the first element of each key's run:
//                    auto lb = map.lower_bound(key);
//                    if (*it == lb->second) {           // also read for lb == end()
//                        next = std::next(*it);
//                        auto ub = map.upper_bound(key);
//                        if ((ub == end ? list.end() : ub->second) == next) map.erase(lb);
//                        else map[key] = next;          // lower_bound + emplace_hint
//                    }
//                    return list.erase(*it);
//                The header's "mapped value" read (this+0x50) for lb == end() is
//                reproduced as in the binary.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

struct MapKey {
    std::int32_t kind;        // +0x00
    std::uint8_t unknown_04[4];
    std::int32_t value;       // +0x08
    std::uint8_t unknown_0c[4];
};
static_assert(offsetof(MapKey, kind) == 0x00);
static_assert(offsetof(MapKey, value) == 0x08);
static_assert(sizeof(MapKey) == 0x10);

struct MapNode {              // _Rb_tree_node<pair<const MapKey, void*>>, 0x38 bytes
    std::int32_t color;       // +0x00
    std::uint8_t unknown_04[4];
    MapNode* parent;          // +0x08
    MapNode* left;            // +0x10
    MapNode* right;           // +0x18
    MapKey key;               // +0x20
    void* mapped;             // +0x30
};
static_assert(offsetof(MapNode, parent) == 0x08);
static_assert(offsetof(MapNode, left) == 0x10);
static_assert(offsetof(MapNode, right) == 0x18);
static_assert(offsetof(MapNode, key) == 0x20);
static_assert(offsetof(MapNode, mapped) == 0x30);
static_assert(sizeof(MapNode) == 0x38);

struct NodePair {             // pair<_Rb_tree_node_base*, _Rb_tree_node_base*>
    MapNode* first;
    MapNode* second;
};

struct ListNode {             // _List_node<boost::shared_ptr<T>>, 0x20 bytes
    ListNode* next;           // +0x00
    ListNode* prev;           // +0x08
    void* px;                 // +0x10
    void* pn;                 // +0x18  boost::detail::sp_counted_base*
};
static_assert(offsetof(ListNode, px) == 0x10);
static_assert(offsetof(ListNode, pn) == 0x18);

// 0x1400bdc70 argument: the _Rb_tree object itself.
struct SetTree {
    std::uint8_t compare_00[8];   // empty comparator + padding
    std::uint8_t header_08[0x20]; // _Rb_tree_header node part
    std::uint64_t node_count;     // +0x28
};
static_assert(offsetof(SetTree, header_08) == 0x08);
static_assert(offsetof(SetTree, node_count) == 0x28);

// Owner of the list + map (0x1400bdd20 family).
struct ListIndex {
    ListNode* list_next;          // +0x00  list header
    ListNode* list_prev;          // +0x08
    std::uint64_t list_size;      // +0x10
    std::uint8_t map_18[8];       // +0x18  std::map object (empty comparator)
    std::uint8_t header_20[0x10]; // +0x20  header: color, root
    MapNode* leftmost;            // +0x30
    MapNode* rightmost;           // +0x38
    std::uint64_t node_count;     // +0x40
};
static_assert(offsetof(ListIndex, list_size) == 0x10);
static_assert(offsetof(ListIndex, map_18) == 0x18);
static_assert(offsetof(ListIndex, header_20) == 0x20);
static_assert(offsetof(ListIndex, leftmost) == 0x30);
static_assert(offsetof(ListIndex, rightmost) == 0x38);
static_assert(offsetof(ListIndex, node_count) == 0x40);

inline bool KeyLess(const MapKey* a, const MapKey* b) {
    if (a->kind != b->kind) return a->kind < b->kind;
    if (a->kind != 1) return false;
    return a->value < b->value;
}

}  // namespace

extern "C" {
void* sub_140af2030(std::size_t size);                    // operator new
void sub_140af1ff0(void* p, std::size_t size);            // operator delete (sized)
void sub_140aecde0(bool insert_left, MapNode* x, MapNode* p, MapNode* header);  // _Rb_tree_insert_and_rebalance
MapNode* sub_140aec890(MapNode* z, MapNode* header);      // _Rb_tree_rebalance_for_erase
MapNode* sub_140aec260(MapNode* x);                       // _Rb_tree_increment
MapNode* sub_140aec1b0(MapNode* x);                       // _Rb_tree_decrement
void sub_140ae6750(ListNode* node);                       // _List_node_base::_M_unhook
void sub_140001a90(void* pn);                             // boost sp_counted_base::release
// _M_get_insert_unique_pos(const key_type&) (pair returned via hidden pointer)
NodePair* sub_1400d0670(NodePair* out, void* tree, const void* key);
NodePair* sub_1400d07e0(NodePair* out, void* tree, const void* key);
NodePair* sub_1400d0aa0(NodePair* out, void* tree, const void* key);
NodePair* sub_1400d0c00(NodePair* out, void* tree, const void* key);
NodePair* sub_1400d0d60(NodePair* out, void* tree, const void* key);
NodePair* sub_1400d1020(NodePair* out, void* tree, const void* key);
NodePair* sub_1400d1180(NodePair* out, void* tree, const void* key);
NodePair* sub_1400d12e0(NodePair* out, void* tree, const void* key);
}

namespace gt::ui {

// 0x1400bdc70
void RbTreeInsertUnique_1400bdc70(SetTree* tree, const MapKey* value) {
    NodePair res;
    sub_1400d0670(&res, tree, value);
    if (res.second == nullptr) return;
    MapNode* header = reinterpret_cast<MapNode*>(tree->header_08);
    bool insert_left = res.first != nullptr || res.second == header ||
                       KeyLess(value, &res.second->key);
    MapNode* z = static_cast<MapNode*>(sub_140af2030(0x38));
    std::memcpy(&z->key, value, 0x18);  // key (16 bytes) + mapped value (8 bytes)
    sub_140aecde0(insert_left, z, res.second, header);
    tree->node_count += 1;
}

namespace {

using GetInsertUniquePos = NodePair* (*)(NodePair*, void*, const void*);

template <GetInsertUniquePos kGetPos>
ListNode* ListIndexErase(ListIndex* self, const MapKey* key, ListNode** it) {
    MapNode* header = reinterpret_cast<MapNode*>(self->header_20);
    MapNode* root = header->parent;

    // lower_bound(key)
    MapNode* lb = header;
    for (MapNode* x = root; x != nullptr;) {
        if (!KeyLess(&x->key, key)) { lb = x; x = x->left; }
        else x = x->right;
    }

    ListNode* cur = *it;
    if (cur == lb->mapped) {
        ListNode* next = cur->next;

        // upper_bound(key)
        MapNode* ub = header;
        for (MapNode* x = root; x != nullptr;) {
            if (KeyLess(key, &x->key)) { ub = x; x = x->left; }
            else x = x->right;
        }
        void* ub_val = (ub == header) ? static_cast<void*>(self) : ub->mapped;

        if (ub_val == next) {
            // map.erase(lb)
            MapNode* n = sub_140aec890(lb, header);
            sub_140af1ff0(n, 0x38);
            self->node_count -= 1;
        } else {
            // map[key] = next
            MapNode* pos = header;
            for (MapNode* x = root; x != nullptr;) {
                if (!KeyLess(&x->key, key)) { pos = x; x = x->left; }
                else x = x->right;
            }
            if (pos == header || KeyLess(key, &pos->key)) {
                // _M_emplace_hint_unique(pos, piecewise_construct, (key), ())
                MapNode* z = static_cast<MapNode*>(sub_140af2030(0x38));
                z->mapped = nullptr;
                std::memcpy(&z->key, key, 8);
                z->key.value = key->value;

                NodePair res;
                if (pos == header) {
                    if (self->node_count != 0 && KeyLess(&self->rightmost->key, &z->key)) {
                        res.first = nullptr;
                        res.second = self->rightmost;
                    } else {
                        kGetPos(&res, self->map_18, &z->key);
                    }
                } else if (KeyLess(&z->key, &pos->key)) {
                    if (pos == self->leftmost) {
                        res.first = pos;
                        res.second = pos;
                    } else {
                        MapNode* before = sub_140aec1b0(pos);
                        if (KeyLess(&before->key, &z->key)) {
                            if (before->right == nullptr) {
                                res.first = nullptr;
                                res.second = before;
                            } else {
                                res.first = pos;
                                res.second = pos;
                            }
                        } else {
                            kGetPos(&res, self->map_18, &z->key);
                        }
                    }
                } else if (KeyLess(&pos->key, &z->key)) {
                    if (pos == self->rightmost) {
                        res.first = nullptr;
                        res.second = pos;
                    } else {
                        MapNode* after = sub_140aec260(pos);
                        if (KeyLess(&z->key, &after->key)) {
                            if (pos->right == nullptr) {
                                res.first = nullptr;
                                res.second = pos;
                            } else {
                                res.first = after;
                                res.second = after;
                            }
                        } else {
                            kGetPos(&res, self->map_18, &z->key);
                        }
                    }
                } else {
                    res.first = pos;
                    res.second = nullptr;
                }

                if (res.second != nullptr) {
                    bool insert_left = res.first != nullptr || res.second == header ||
                                       KeyLess(&z->key, &res.second->key);
                    sub_140aecde0(insert_left, z, res.second, header);
                    self->node_count += 1;
                    pos = z;
                } else {
                    sub_140af1ff0(z, 0x38);
                    pos = res.first;
                }
            }
            pos->mapped = next;
        }
        cur = *it;
    }

    // list.erase(cur)
    ListNode* result = cur->next;
    self->list_size -= 1;
    sub_140ae6750(cur);
    if (cur->pn != nullptr) sub_140001a90(cur->pn);
    sub_140af1ff0(cur, 0x20);
    return result;
}

}  // namespace

ListNode* ListIndexErase_1400bdd20(ListIndex* s, const MapKey* k, ListNode** it) {
    return ListIndexErase<&sub_1400d07e0>(s, k, it);
}
ListNode* ListIndexErase_1400be2a0(ListIndex* s, const MapKey* k, ListNode** it) {
    return ListIndexErase<&sub_1400d0aa0>(s, k, it);
}
ListNode* ListIndexErase_1400be820(ListIndex* s, const MapKey* k, ListNode** it) {
    return ListIndexErase<&sub_1400d0c00>(s, k, it);
}
ListNode* ListIndexErase_1400beda0(ListIndex* s, const MapKey* k, ListNode** it) {
    return ListIndexErase<&sub_1400d0d60>(s, k, it);
}
ListNode* ListIndexErase_1400bf320(ListIndex* s, const MapKey* k, ListNode** it) {
    return ListIndexErase<&sub_1400d1020>(s, k, it);
}
ListNode* ListIndexErase_1400bf8a0(ListIndex* s, const MapKey* k, ListNode** it) {
    return ListIndexErase<&sub_1400d1180>(s, k, it);
}
ListNode* ListIndexErase_1400bfe20(ListIndex* s, const MapKey* k, ListNode** it) {
    return ListIndexErase<&sub_1400d12e0>(s, k, it);
}

}  // namespace gt::ui

GB_HOOK(0x1400bdc70, gt::ui::RbTreeInsertUnique_1400bdc70)
GB_HOOK(0x1400bdd20, gt::ui::ListIndexErase_1400bdd20)
GB_HOOK(0x1400be2a0, gt::ui::ListIndexErase_1400be2a0)
GB_HOOK(0x1400be820, gt::ui::ListIndexErase_1400be820)
GB_HOOK(0x1400beda0, gt::ui::ListIndexErase_1400beda0)
GB_HOOK(0x1400bf320, gt::ui::ListIndexErase_1400bf320)
GB_HOOK(0x1400bf8a0, gt::ui::ListIndexErase_1400bf8a0)
GB_HOOK(0x1400bfe20, gt::ui::ListIndexErase_1400bfe20)
