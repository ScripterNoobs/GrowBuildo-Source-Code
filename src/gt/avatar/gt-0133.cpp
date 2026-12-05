// Batch gt-0133 (index 132): gt-app functions 0x1402428b0..0x140247bb2.
//
// Every function in this batch is a std::map / std::_Rb_tree instantiation
// (libstdc++, GCC __cxx11 ABI), translated from the disassembly
// (rebuild-asm/text/chunks/1402428b0.asm) with Hex-Rays as a guide:
//
//   * _M_erase(_Link_type x) for maps whose value is trivially destructible
//     (30 functions, 428 bytes each, identical code; they differ only in the
//     node size passed to sized operator delete).  GCC unrolled the recursion
//     eight levels deep; the recursive form below performs the same sequence
//     of reads, self calls and deletes.  Hex-Rays shows a `double` return,
//     which is just the stale xmm0; the functions return nothing.
//   * _M_erase for map<std::string, std::vector<T>> (node 0x58) and
//     map<8-byte key, std::string> (node 0x48).
//   * _M_emplace_hint_unique(const_iterator hint, piecewise_construct_t,
//     tuple<const Key&>, tuple<>) - i.e. the body of map::operator[] - for
//     u64, int32 (signed jg/jl compares) and u32 (jc/jnc) keys with
//     value-initialised (zeroed) mapped types.
//
// _Rb_tree layout (this = tree impl):  +0x00 compare (empty)
//   +0x08 header._M_color, +0x10 header._M_parent (root),
//   +0x18 header._M_left (leftmost), +0x20 header._M_right (rightmost),
//   +0x28 _M_node_count.
// Node: +0x00 color, +0x08 parent, +0x10 left, +0x18 right, +0x20 value.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);          // operator new(size_t)
void* sub_140aec1b0(void* node);                  // _Rb_tree_decrement
void* sub_140aec260(void* node);                  // _Rb_tree_increment
void sub_140aecde0(bool insert_left, void* z, void* p, void* header);  // _Rb_tree_insert_and_rebalance
}

namespace gt::avatar {

namespace {

struct RbNode {
    std::uint32_t color;
    std::uint32_t pad_04;
    RbNode* parent;
    RbNode* left;
    RbNode* right;
};
static_assert(offsetof(RbNode, parent) == 0x08);
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(offsetof(RbNode, right) == 0x18);

struct RbTree {
    std::uint8_t compare_00[8];
    RbNode header;  // +0x08
    std::uint64_t node_count;
};
static_assert(offsetof(RbTree, header) == 0x08);
static_assert(offsetof(RbTree, node_count) == 0x28);

template <typename K>
inline K& NodeKey(RbNode* n) {
    return *reinterpret_cast<K*>(reinterpret_cast<char*>(n) + 0x20);
}

// _M_erase for a value type with no destructor work.
template <std::uint64_t NodeSize>
inline void EraseTrivial(void* xp, void (*self)(void*)) {
    RbNode* x = static_cast<RbNode*>(xp);
    while (x != nullptr) {
        self(x->right);
        RbNode* y = x->left;
        sub_140af1ff0(x, NodeSize);
        x = y;
    }
}

// _M_emplace_hint_unique(hint, piecewise_construct, tuple<const K&>, tuple<>).
// `init` value-initialises the mapped part of the freshly allocated node.
template <typename K, std::uint64_t NodeSize, typename Init>
inline RbNode* EmplaceHintUnique(RbTree* t, RbNode* pos, const K* const* key_tuple, Init init) {
    RbNode* z = static_cast<RbNode*>(sub_140af2030(NodeSize));
    const K k = **key_tuple;
    init(reinterpret_cast<char*>(z));
    NodeKey<K>(z) = k;

    RbNode* const header = &t->header;
    RbNode* res_x = nullptr;  // _M_get_insert_*_pos .first
    RbNode* res_p = nullptr;  // .second; null => key already present at res_x

    auto get_insert_unique_pos = [&]() {
        RbNode* x = t->header.parent;
        RbNode* y = header;
        bool comp = true;
        while (x != nullptr) {
            y = x;
            comp = k < NodeKey<K>(x);
            x = comp ? x->left : x->right;
        }
        RbNode* j = y;
        if (comp) {
            if (j == t->header.left) {
                res_x = nullptr;
                res_p = y;
                return;
            }
            j = static_cast<RbNode*>(sub_140aec1b0(j));
        }
        if (NodeKey<K>(j) < k) {
            res_x = nullptr;
            res_p = y;
            return;
        }
        res_x = j;
        res_p = nullptr;
    };

    if (pos == header) {
        if (t->node_count != 0 && NodeKey<K>(t->header.right) < k) {
            res_x = nullptr;
            res_p = t->header.right;
        } else {
            get_insert_unique_pos();
        }
    } else if (k < NodeKey<K>(pos)) {
        RbNode* leftmost = t->header.left;
        if (pos == leftmost) {
            res_x = leftmost;
            res_p = leftmost;
        } else {
            RbNode* before = static_cast<RbNode*>(sub_140aec1b0(pos));
            if (NodeKey<K>(before) < k) {
                if (before->right == nullptr) {
                    res_x = nullptr;
                    res_p = before;
                } else {
                    res_x = pos;
                    res_p = pos;
                }
            } else {
                get_insert_unique_pos();
            }
        }
    } else if (NodeKey<K>(pos) < k) {
        if (pos == t->header.right) {
            res_x = nullptr;
            res_p = t->header.right;
        } else {
            RbNode* after = static_cast<RbNode*>(sub_140aec260(pos));
            if (k < NodeKey<K>(after)) {
                if (pos->right == nullptr) {
                    res_x = nullptr;
                    res_p = pos;
                } else {
                    res_x = after;
                    res_p = after;
                }
            } else {
                get_insert_unique_pos();
            }
        }
    } else {
        res_x = pos;
        res_p = nullptr;
    }

    if (res_p != nullptr) {
        // _M_insert_node
        bool insert_left = res_x != nullptr || res_p == header || k < NodeKey<K>(res_p);
        sub_140aecde0(insert_left, z, res_p, header);
        ++t->node_count;
        return z;
    }
    // _M_drop_node (mapped value is trivially destructible here)
    sub_140af1ff0(z, NodeSize);
    return res_x;
}

inline void Zero(char* p, std::size_t off, std::size_t n) {
    for (std::size_t i = 0; i < n; i += 4) *reinterpret_cast<std::uint32_t*>(p + off + i) = 0;
}

}  // namespace

// ---- trivially destructible _M_erase instantiations -----------------------
#define GT0133_ERASE(VA, SIZE) \
    void sub_##VA(void* x) { EraseTrivial<SIZE>(x, &sub_##VA); }

GT0133_ERASE(140242c00, 0x40)
GT0133_ERASE(140242db0, 0x30)
GT0133_ERASE(140242f60, 0x28)
GT0133_ERASE(140243e60, 0x28)
GT0133_ERASE(140244010, 0x30)
GT0133_ERASE(1402441c0, 0x30)
GT0133_ERASE(140244370, 0x30)
GT0133_ERASE(140244520, 0x30)
GT0133_ERASE(1402446d0, 0x30)
GT0133_ERASE(140244880, 0x30)
GT0133_ERASE(140244a30, 0x30)
GT0133_ERASE(140244be0, 0x30)
GT0133_ERASE(140244d90, 0x30)
GT0133_ERASE(140244f40, 0x30)
GT0133_ERASE(140245420, 0x30)
GT0133_ERASE(1402455d0, 0x30)
GT0133_ERASE(140245ac0, 0x30)
GT0133_ERASE(140245c70, 0x30)
GT0133_ERASE(140245e20, 0x30)
GT0133_ERASE(140245fd0, 0x30)
GT0133_ERASE(140246180, 0x30)
GT0133_ERASE(140246330, 0x30)
GT0133_ERASE(140246b60, 0x30)
GT0133_ERASE(140246d10, 0x30)
GT0133_ERASE(140246ec0, 0x30)
GT0133_ERASE(140247070, 0x58)
GT0133_ERASE(140247220, 0x40)
GT0133_ERASE(1402473d0, 0x48)
GT0133_ERASE(140247580, 0x50)
GT0133_ERASE(140247730, 0x38)
#undef GT0133_ERASE

// ---- map<std::string, std::vector<T>>::_M_erase (node 0x58) ----------------
// value: +0x20 std::string (SSO buffer +0x30), +0x40 vector begin/end/cap.
void sub_140243760(void* xp) {
    RbNode* x = static_cast<RbNode*>(xp);
    while (x != nullptr) {
        sub_140243760(x->right);
        char* n = reinterpret_cast<char*>(x);
        char* vbegin = GB_FIELD(char*, n, 0x40);
        RbNode* y = x->left;
        if (vbegin != nullptr)
            sub_140af1ff0(vbegin, static_cast<std::uint64_t>(GB_FIELD(char*, n, 0x50) - vbegin));
        char* sdata = GB_FIELD(char*, n, 0x20);
        if (sdata != n + 0x30) sub_140af1ff0(sdata, GB_FIELD(std::uint64_t, n, 0x30) + 1);
        sub_140af1ff0(x, 0x58);
        x = y;
    }
}

// ---- map<8-byte key, std::string>::_M_erase (node 0x48) --------------------
// value: +0x20 key, +0x28 std::string (SSO buffer +0x38).
void sub_1402478e0(void* xp) {
    RbNode* x = static_cast<RbNode*>(xp);
    while (x != nullptr) {
        sub_1402478e0(x->right);
        char* n = reinterpret_cast<char*>(x);
        char* sdata = GB_FIELD(char*, n, 0x28);
        RbNode* y = x->left;
        if (sdata != n + 0x38) sub_140af1ff0(sdata, GB_FIELD(std::uint64_t, n, 0x38) + 1);
        sub_140af1ff0(x, 0x48);
        x = y;
    }
}

// ---- _M_emplace_hint_unique instantiations ---------------------------------
// map<uint64_t, 16-byte value>  (node 0x38)
void* sub_1402428b0(void* t, void* hint, const std::uint64_t* const* key) {
    return EmplaceHintUnique<std::uint64_t, 0x38>(
        static_cast<RbTree*>(t), static_cast<RbNode*>(hint), key,
        [](char* z) { Zero(z, 0x28, 0x10); });
}
// map<int32_t, 24-byte value>  (node 0x40)
void* sub_140243110(void* t, void* hint, const std::int32_t* const* key) {
    return EmplaceHintUnique<std::int32_t, 0x40>(
        static_cast<RbTree*>(t), static_cast<RbNode*>(hint), key,
        [](char* z) { Zero(z, 0x24, 0x18); });
}
// map<int32_t, 48-byte value>  (node 0x58)
void* sub_140243430(void* t, void* hint, const std::int32_t* const* key) {
    return EmplaceHintUnique<std::int32_t, 0x58>(
        static_cast<RbTree*>(t), static_cast<RbNode*>(hint), key,
        [](char* z) { Zero(z, 0x24, 0x30); });
}
// map<uint32_t, uint32_t>  (node 0x28)
void* sub_140243b20(void* t, void* hint, const std::uint32_t* const* key) {
    return EmplaceHintUnique<std::uint32_t, 0x28>(
        static_cast<RbTree*>(t), static_cast<RbNode*>(hint), key,
        [](char* z) { Zero(z, 0x24, 0x4); });
}
void* sub_1402450f0(void* t, void* hint, const std::uint32_t* const* key) {
    return EmplaceHintUnique<std::uint32_t, 0x28>(
        static_cast<RbTree*>(t), static_cast<RbNode*>(hint), key,
        [](char* z) { Zero(z, 0x24, 0x4); });
}
// map<uint32_t, 8-byte value>  (node 0x30)
void* sub_140245780(void* t, void* hint, const std::uint32_t* const* key) {
    return EmplaceHintUnique<std::uint32_t, 0x30>(
        static_cast<RbTree*>(t), static_cast<RbNode*>(hint), key,
        [](char* z) { Zero(z, 0x28, 0x8); });
}
void* sub_1402464e0(void* t, void* hint, const std::uint32_t* const* key) {
    return EmplaceHintUnique<std::uint32_t, 0x30>(
        static_cast<RbTree*>(t), static_cast<RbNode*>(hint), key,
        [](char* z) { Zero(z, 0x28, 0x8); });
}
void* sub_140246820(void* t, void* hint, const std::uint32_t* const* key) {
    return EmplaceHintUnique<std::uint32_t, 0x30>(
        static_cast<RbTree*>(t), static_cast<RbNode*>(hint), key,
        [](char* z) { Zero(z, 0x28, 0x8); });
}

}  // namespace gt::avatar

GB_HOOK(0x1402428b0, gt::avatar::sub_1402428b0)
GB_HOOK(0x140242c00, gt::avatar::sub_140242c00)
GB_HOOK(0x140242db0, gt::avatar::sub_140242db0)
GB_HOOK(0x140242f60, gt::avatar::sub_140242f60)
GB_HOOK(0x140243110, gt::avatar::sub_140243110)
GB_HOOK(0x140243430, gt::avatar::sub_140243430)
GB_HOOK(0x140243760, gt::avatar::sub_140243760)
GB_HOOK(0x140243b20, gt::avatar::sub_140243b20)
GB_HOOK(0x140243e60, gt::avatar::sub_140243e60)
GB_HOOK(0x140244010, gt::avatar::sub_140244010)
GB_HOOK(0x1402441c0, gt::avatar::sub_1402441c0)
GB_HOOK(0x140244370, gt::avatar::sub_140244370)
GB_HOOK(0x140244520, gt::avatar::sub_140244520)
GB_HOOK(0x1402446d0, gt::avatar::sub_1402446d0)
GB_HOOK(0x140244880, gt::avatar::sub_140244880)
GB_HOOK(0x140244a30, gt::avatar::sub_140244a30)
GB_HOOK(0x140244be0, gt::avatar::sub_140244be0)
GB_HOOK(0x140244d90, gt::avatar::sub_140244d90)
GB_HOOK(0x140244f40, gt::avatar::sub_140244f40)
GB_HOOK(0x1402450f0, gt::avatar::sub_1402450f0)
GB_HOOK(0x140245420, gt::avatar::sub_140245420)
GB_HOOK(0x1402455d0, gt::avatar::sub_1402455d0)
GB_HOOK(0x140245780, gt::avatar::sub_140245780)
GB_HOOK(0x140245ac0, gt::avatar::sub_140245ac0)
GB_HOOK(0x140245c70, gt::avatar::sub_140245c70)
GB_HOOK(0x140245e20, gt::avatar::sub_140245e20)
GB_HOOK(0x140245fd0, gt::avatar::sub_140245fd0)
GB_HOOK(0x140246180, gt::avatar::sub_140246180)
GB_HOOK(0x140246330, gt::avatar::sub_140246330)
GB_HOOK(0x1402464e0, gt::avatar::sub_1402464e0)
GB_HOOK(0x140246820, gt::avatar::sub_140246820)
GB_HOOK(0x140246b60, gt::avatar::sub_140246b60)
GB_HOOK(0x140246d10, gt::avatar::sub_140246d10)
GB_HOOK(0x140246ec0, gt::avatar::sub_140246ec0)
GB_HOOK(0x140247070, gt::avatar::sub_140247070)
GB_HOOK(0x140247220, gt::avatar::sub_140247220)
GB_HOOK(0x1402473d0, gt::avatar::sub_1402473d0)
GB_HOOK(0x140247580, gt::avatar::sub_140247580)
GB_HOOK(0x140247730, gt::avatar::sub_140247730)
GB_HOOK(0x1402478e0, gt::avatar::sub_1402478e0)
