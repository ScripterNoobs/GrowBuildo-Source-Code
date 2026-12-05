// Batch gt-0132 (index 131) — std::map<int, ...> instantiations (libstdc++ _Rb_tree).
//
// 0x140241d40 / 0x140241ef0 / 0x1402420a0: _Rb_tree::_M_erase for three map
//   instantiations (node sizes 56, 48, 48). The original is the recursive
//   _M_erase with GCC's recursion unrolled 9 levels deep; the delete order is
//   exactly that of the plain recursion written here.
// 0x140242250 / 0x140242580: _Rb_tree::_M_emplace_hint_unique(hint,
//   piecewise_construct, tuple<const int&>, tuple<>) for map<int, int32_t>
//   (node 40) and map<int, T12> with a 12-byte value-initialised T (node 48).
//
// Node layout (_Rb_tree_node_base): +0 color, +8 parent, +0x10 left,
// +0x18 right, +0x20 value (int key first). Tree object: +0 comparator,
// +8 header, +0x10 root, +0x18 leftmost, +0x20 rightmost, +0x28 node count.

#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                                      // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                              // operator delete(void*, size_t)
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header); // _Rb_tree_insert_and_rebalance
void* sub_140aec1b0(void* node);                                              // _Rb_tree_decrement
void* sub_140aec260(void* node);                                              // _Rb_tree_increment
}

namespace gt::avatar {
namespace {

using u8p = std::uint8_t*;

inline u8p NodeLeft(u8p n) { return *reinterpret_cast<u8p*>(n + 0x10); }
inline u8p NodeRight(u8p n) { return *reinterpret_cast<u8p*>(n + 0x18); }
inline std::int32_t NodeKey(u8p n) { return *reinterpret_cast<std::int32_t*>(n + 0x20); }

struct InsertPos {
    u8p first;   // x
    u8p second;  // parent (nullptr: key already present at first)
};

// _M_get_insert_unique_pos(k)
inline InsertPos GetInsertUniquePos(u8p tree, std::int32_t k) {
    u8p header = tree + 8;
    u8p x = *reinterpret_cast<u8p*>(tree + 0x10);
    u8p y = header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < NodeKey(x);
        x = comp ? NodeLeft(x) : NodeRight(x);
    }
    u8p j = y;
    if (comp) {
        if (j == *reinterpret_cast<u8p*>(tree + 0x18))
            return {x, y};
        j = static_cast<u8p>(sub_140aec1b0(j));
    }
    if (NodeKey(j) < k)
        return {x, y};
    return {j, nullptr};
}

// _M_get_insert_hint_unique_pos(pos, k)
inline InsertPos GetInsertHintUniquePos(u8p tree, u8p pos, std::int32_t k) {
    u8p header = tree + 8;
    u8p leftmost = *reinterpret_cast<u8p*>(tree + 0x18);
    u8p rightmost = *reinterpret_cast<u8p*>(tree + 0x20);
    if (pos == header) {
        if (*reinterpret_cast<std::uint64_t*>(tree + 0x28) != 0 && NodeKey(rightmost) < k)
            return {nullptr, rightmost};
        return GetInsertUniquePos(tree, k);
    }
    if (k < NodeKey(pos)) {
        if (pos == leftmost)
            return {leftmost, leftmost};
        u8p before = static_cast<u8p>(sub_140aec1b0(pos));
        if (NodeKey(before) < k) {
            if (NodeRight(before) == nullptr)
                return {nullptr, before};
            return {pos, pos};
        }
        return GetInsertUniquePos(tree, k);
    }
    if (NodeKey(pos) < k) {
        if (pos == rightmost)
            return {nullptr, rightmost};
        u8p after = static_cast<u8p>(sub_140aec260(pos));
        if (k < NodeKey(after)) {
            if (NodeRight(pos) == nullptr)
                return {nullptr, pos};
            return {after, after};
        }
        return GetInsertUniquePos(tree, k);
    }
    return {pos, nullptr};
}

// Tail of _M_emplace_hint_unique once the node z is constructed.
inline void* EmplaceHintFinish(u8p tree, u8p pos, u8p z, std::uint64_t node_size) {
    InsertPos r = GetInsertHintUniquePos(tree, pos, NodeKey(z));
    if (r.second != nullptr) {
        u8p header = tree + 8;
        bool insert_left = r.first != nullptr || r.second == header || NodeKey(z) < NodeKey(r.second);
        sub_140aecde0(insert_left, z, r.second, header);
        ++*reinterpret_cast<std::uint64_t*>(tree + 0x28);
        return z;
    }
    sub_140af1ff0(z, node_size);
    return r.first;
}

}  // namespace

// 0x140241d40: _Rb_tree<int, ...>::_M_erase, node size 56.
void RbTreeErase_Node56(void* node) {
    u8p x = static_cast<u8p>(node);
    while (x != nullptr) {
        RbTreeErase_Node56(NodeRight(x));
        u8p y = NodeLeft(x);
        sub_140af1ff0(x, 56);
        x = y;
    }
}

// 0x140241ef0: _Rb_tree<int, ...>::_M_erase, node size 48.
void RbTreeErase_Node48_A(void* node) {
    u8p x = static_cast<u8p>(node);
    while (x != nullptr) {
        RbTreeErase_Node48_A(NodeRight(x));
        u8p y = NodeLeft(x);
        sub_140af1ff0(x, 48);
        x = y;
    }
}

// 0x1402420a0: _Rb_tree<int, ...>::_M_erase, node size 48 (another instantiation).
void RbTreeErase_Node48_B(void* node) {
    u8p x = static_cast<u8p>(node);
    while (x != nullptr) {
        RbTreeErase_Node48_B(NodeRight(x));
        u8p y = NodeLeft(x);
        sub_140af1ff0(x, 48);
        x = y;
    }
}

// 0x140242250: map<int, int32_t>::_M_emplace_hint_unique(hint, piecewise, {key}, {}).
void* MapIntInt_EmplaceHintUnique(void* tree, void* hint, const std::int32_t* const* key_tuple) {
    u8p z = static_cast<u8p>(sub_140af2030(40));
    *reinterpret_cast<std::int32_t*>(z + 0x24) = 0;
    *reinterpret_cast<std::int32_t*>(z + 0x20) = **key_tuple;
    return EmplaceHintFinish(static_cast<u8p>(tree), static_cast<u8p>(hint), z, 40);
}

// 0x140242580: map<int, T12>::_M_emplace_hint_unique(hint, piecewise, {key}, {}),
// T12 a 12-byte value-initialised (zeroed) mapped type.
void* MapIntT12_EmplaceHintUnique(void* tree, void* hint, const std::int32_t* const* key_tuple) {
    u8p z = static_cast<u8p>(sub_140af2030(48));
    *reinterpret_cast<std::uint64_t*>(z + 0x24) = 0;
    std::int32_t k = **key_tuple;
    *reinterpret_cast<std::int32_t*>(z + 0x2c) = 0;
    *reinterpret_cast<std::int32_t*>(z + 0x20) = k;
    return EmplaceHintFinish(static_cast<u8p>(tree), static_cast<u8p>(hint), z, 48);
}

}  // namespace gt::avatar

GB_HOOK(0x140241d40, gt::avatar::RbTreeErase_Node56)
GB_HOOK(0x140241ef0, gt::avatar::RbTreeErase_Node48_A)
GB_HOOK(0x1402420a0, gt::avatar::RbTreeErase_Node48_B)
GB_HOOK(0x140242250, gt::avatar::MapIntInt_EmplaceHintUnique)
GB_HOOK(0x140242580, gt::avatar::MapIntT12_EmplaceHintUnique)
