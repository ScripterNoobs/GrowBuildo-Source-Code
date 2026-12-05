// Batch pr-0364 (index 363), Proton SDK: std::_Rb_tree helpers instantiated in
// this region (owner class not identified from strings/RTTI).
//
//  * 0x1405cd790  std::map<std::string, ...>::_M_get_insert_unique_pos with the
//                 key string split into (pointer, length) by IPA-SRA. Node key
//                 string at +0x20 (ptr) / +0x28 (len).
//  * 0x1405ce8c0  std::map<unsigned int, bool>::_M_emplace_hint_unique
//                 (piecewise_construct, tuple<const unsigned&>, tuple<>); node
//                 size 0x28, key at +0x20, value byte at +0x24.
// Tree header layout: +0x08 header node (color), +0x10 root, +0x18 leftmost,
//   +0x20 rightmost, +0x28 node count.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_363_types.hpp"

extern "C" {
int memcmp(const void* a, const void* b, std::size_t n);
void* sub_140aec1b0(void* node);  // std::_Rb_tree_decrement
void* sub_140aec260(void* node);  // std::_Rb_tree_increment
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
}

namespace proton {

using b363::At;

namespace {

// std::char_traits compare result + basic_string::_S_compare on the length diff
inline bool KeyLess(const char* a, std::uint64_t alen, const char* b, std::uint64_t blen, int* out) {
    std::uint64_t n = blen <= alen ? blen : alen;
    if (n != 0) {
        int r = memcmp(a, b, n);
        if (r != 0) {
            *out = r;
            return true;
        }
    }
    std::int64_t d = static_cast<std::int64_t>(alen - blen);
    if (d > 0x7fffffff) {
        *out = 1;
        return true;
    }
    if (d < -0x80000000ll) {
        *out = -1;
        return true;
    }
    *out = static_cast<std::int32_t>(d);
    return true;
}

}  // namespace

// 0x1405cd790
void** StringMap_GetInsertUniquePos(void** result, void* tree, const char* key, std::uint64_t klen)
{
    void* x = At<void*>(tree, 0x10);
    void* header = static_cast<std::uint8_t*>(tree) + 8;
    bool comp = true;
    void* j;
    void* y;
    if (x == nullptr) {
        x = header;
    } else {
        for (;;) {
            int c;
            KeyLess(key, klen, At<const char*>(x, 0x20), At<std::uint64_t>(x, 0x28), &c);
            void* next;
            if (c < 0) {
                next = At<void*>(x, 0x10);
                comp = true;
            } else {
                next = At<void*>(x, 0x18);
                comp = false;
            }
            if (next == nullptr) break;
            x = next;
        }
    }
    y = x;
    j = x;
    if (comp) {
        if (At<void*>(tree, 0x18) == x) {
            result[0] = nullptr;
            result[1] = x;
            return result;
        }
        j = sub_140aec1b0(x);
    }
    int c;
    KeyLess(At<const char*>(j, 0x20), At<std::uint64_t>(j, 0x28), key, klen, &c);
    if (c < 0) {
        result[0] = nullptr;
        result[1] = y;
    } else {
        result[0] = j;
        result[1] = nullptr;
    }
    return result;
}

namespace {

struct Pos {
    void* first;
    void* second;
};

inline std::uint32_t NodeKey(void* n) { return At<std::uint32_t>(n, 0x20); }

inline Pos GetInsertUniquePosU32(void* tree, std::uint32_t k) {
    void* header = static_cast<std::uint8_t*>(tree) + 8;
    void* x = At<void*>(tree, 0x10);
    void* y = header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < NodeKey(x);
        x = comp ? At<void*>(x, 0x10) : At<void*>(x, 0x18);
    }
    void* j = y;
    if (comp) {
        if (j == At<void*>(tree, 0x18)) return Pos{nullptr, y};
        j = sub_140aec1b0(j);
    }
    if (NodeKey(j) < k) return Pos{nullptr, y};
    return Pos{j, nullptr};
}

}  // namespace

// 0x1405ce8c0
void* UIntBoolMap_EmplaceHintUnique(void* tree, void* hint, std::uint32_t** keyTuple)
{
    void* z = sub_140af2030(0x28);
    void* header = static_cast<std::uint8_t*>(tree) + 8;
    At<std::uint8_t>(z, 0x24) = 0;
    std::uint32_t k = **keyTuple;
    At<std::uint32_t>(z, 0x20) = k;

    Pos res;
    if (hint == header) {
        if (At<std::uint64_t>(tree, 0x28) != 0 && NodeKey(At<void*>(tree, 0x20)) < k)
            res = Pos{nullptr, At<void*>(tree, 0x20)};
        else
            res = GetInsertUniquePosU32(tree, k);
    } else if (k < NodeKey(hint)) {
        void* leftmost = At<void*>(tree, 0x18);
        if (hint == leftmost) {
            res = Pos{leftmost, leftmost};
        } else {
            void* before = sub_140aec1b0(hint);
            if (NodeKey(before) < k) {
                if (At<void*>(before, 0x18) == nullptr)
                    res = Pos{nullptr, before};
                else
                    res = Pos{hint, hint};
            } else {
                res = GetInsertUniquePosU32(tree, k);
            }
        }
    } else if (NodeKey(hint) < k) {
        if (hint == At<void*>(tree, 0x20)) {
            res = Pos{nullptr, hint};
        } else {
            void* after = sub_140aec260(hint);
            if (k < NodeKey(after)) {
                if (At<void*>(hint, 0x18) == nullptr)
                    res = Pos{nullptr, hint};
                else
                    res = Pos{after, after};
            } else {
                res = GetInsertUniquePosU32(tree, k);
            }
        }
    } else {
        res = Pos{hint, nullptr};
    }

    if (res.second != nullptr) {
        bool left = res.first != nullptr || res.second == header || k < NodeKey(res.second);
        sub_140aecde0(left, z, res.second, header);
        At<std::uint64_t>(tree, 0x28) += 1;
        return z;
    }
    sub_140af1ff0(z, 0x28);
    return res.first;
}

}  // namespace proton

GB_HOOK(0x1405cd790, proton::StringMap_GetInsertUniquePos)
GB_HOOK(0x1405ce8c0, proton::UIntBoolMap_EmplaceHintUnique)
