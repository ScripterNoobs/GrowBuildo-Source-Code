// gt-0547 (ENet / packet handling): std::map<std::string, JsonValue>
// emplace helpers used by the replica packet parser (0x1409896d0).
// Both are LTO clones of _Rb_tree::_M_emplace_unique<key, const JsonValue&>
// with the pair<iterator,bool> result dropped (void).
//   0x140988dd0: key given as `const char* const&` (null check -> logic_error)
//   0x140989250: key given as `const char*` (string literal, no null check)
// Layouts: ../../include_pending/batch_546_types.hpp.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_546_types.hpp"

namespace gt::enet {

struct JsonInsertPos {      // pair<_Base_ptr, _Base_ptr>
    void* x;
    void* p;
};
struct JsonUninitGuard {    // std::_UninitDestroyGuard<JsonValue*>
    JsonValue*  first;
    JsonValue** cur;
};

}  // namespace gt::enet

extern "C" {
void* sub_140af2030(std::uint64_t size);                       // operator new
void sub_140af1ff0(void* p, std::uint64_t size);               // operator delete(void*, size_t)
[[noreturn]] void sub_140b99940(const char* what);             // std::__throw_logic_error
char* sub_140ad2550(gt::enet::RawString* s, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void sub_140acf650(gt::enet::RawString* s);                    // string::_M_dispose
void sub_1400883a0(gt::enet::RawString* dst, const char* p, std::uint64_t n);  // string construct from (p, n)
void sub_140634010(gt::enet::JsonValue* dst, const gt::enet::JsonValue* src);  // JsonValue copy-ctor
void sub_140633600(gt::enet::JsonValue* v);                    // JsonValue destroy active alternative
void* sub_140633bd0(void* src_root, void* dst_header);         // map _M_copy
gt::enet::JsonInsertPos* sub_1406337b0(gt::enet::JsonInsertPos* out, void* tree,
                                       const char* key, std::uint64_t key_len);  // _M_get_insert_unique_pos
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header);    // _Rb_tree_insert_and_rebalance
void sub_140b8119e(gt::enet::JsonUninitGuard* guard);          // ~_UninitDestroyGuard
}

namespace gt::enet {

namespace {

// Copy-construct `src` into node->value (index byte already 0xff).
// Returns the source index byte (re-read after the copy, as the original does).
inline std::int8_t CopyValueInto(JsonObjectNode* node, const JsonValue* src) {
    std::int8_t tag = src->index;
    switch (static_cast<std::uint8_t>(tag)) {
    case 0:
        break;
    case 1:
        node->value.b = src->b;
        break;
    case 2:
    case 3:
        node->value.u64 = src->u64;
        break;
    case 4:
        node->value.str.p = node->value.str.buf;
        sub_1400883a0(&node->value.str, src->str.p, src->str.n);
        tag = src->index;
        break;
    case 5: {
        JsonValue* last = src->arr.end;
        JsonValue* first = src->arr.begin;
        node->value.arr.cap = nullptr;
        node->value.arr.begin = nullptr;
        node->value.arr.end = nullptr;
        const std::uint64_t bytes =
            reinterpret_cast<char*>(last) - reinterpret_cast<char*>(first);
        try {
            JsonValue* p = nullptr;
            if (bytes != 0) p = static_cast<JsonValue*>(sub_140af2030(bytes));
            node->value.arr.begin = p;
            node->value.arr.end = p;
            node->value.arr.cap = reinterpret_cast<JsonValue*>(reinterpret_cast<char*>(p) + bytes);
            JsonValue* cur = p;
            JsonUninitGuard guard{p, &cur};
            if (last != first) {
                try {
                    for (const JsonValue* s = first; s != last; ++s) {
                        sub_140634010(cur, s);
                        cur = cur + 1;
                    }
                } catch (...) {
                    sub_140b8119e(&guard);
                    throw;
                }
                tag = src->index;
            }
            node->value.arr.end = cur;
        } catch (...) {
            JsonValue* b = node->value.arr.begin;
            if (b != nullptr)
                sub_140af1ff0(b, reinterpret_cast<char*>(node->value.arr.cap) -
                                     reinterpret_cast<char*>(b));
            throw;
        }
        break;
    }
    case 6: {
        void* src_root = src->map.parent;
        void* header = &node->value.map.color;
        node->value.map.color = 0;
        node->value.map.parent = nullptr;
        node->value.map.left = header;
        node->value.map.right = header;
        node->value.map.count = 0;
        if (src_root != nullptr) {
            void* root = sub_140633bd0(src_root, header);
            void* n = root;
            void* l;
            do {
                l = n;
                n = static_cast<JsonObjectNode*>(n)->left;
            } while (n != nullptr);
            node->value.map.left = l;
            n = root;
            void* r;
            do {
                r = n;
                n = static_cast<JsonObjectNode*>(n)->right;
            } while (n != nullptr);
            const std::uint64_t cnt = src->map.count;
            node->value.map.right = r;
            node->value.map.parent = root;
            node->value.map.count = cnt;
            tag = src->index;
        }
        break;
    }
    default:
        break;
    }
    return tag;
}

void EmplaceUnique(char* tree, const char* key, const JsonValue* src, bool null_check) {
    JsonObjectNode* node = static_cast<JsonObjectNode*>(sub_140af2030(0x78));
    char* local = node->key.buf;
    node->key.p = local;
    try {
        if (null_check && key == nullptr)
            sub_140b99940(GB_GP(const char, 0x140cd9b98));  // "basic_string: construction from null is not valid"
        std::uint64_t len = std::strlen(key);
        const std::uint64_t n = len;
        char* data;
        if (len > 0xf) {
            char* p = sub_140ad2550(&node->key, &len, 0);
            node->key.p = p;
            node->key.cap = len;
            std::memcpy(p, key, n);
            data = node->key.p;
        } else {
            if (len == 1)
                node->key.buf[0] = *key;
            else if (len != 0)
                std::memcpy(local, key, n);
            data = local;
        }
        data[len] = 0;
        node->key.n = len;
        node->value.index = -1;
        std::int8_t tag;
        try {
            tag = CopyValueInto(node, src);
        } catch (...) {
            if (node->value.index != -1) sub_140633600(&node->value);
            sub_140acf650(&node->key);
            throw;
        }
        node->value.index = tag;
    } catch (...) {
        sub_140af1ff0(node, 0x78);
        throw;
    }

    const char* kp = node->key.p;
    const std::uint64_t kn = node->key.n;
    JsonInsertPos pos;
    sub_1406337b0(&pos, tree, kp, kn);
    void* parent = pos.p;
    if (parent == nullptr) {
        // Key already present: drop the node (_Auto_node destructor).
        if (node->value.index != -1) {
            sub_140633600(&node->value);
            kp = node->key.p;
        }
        if (local != kp) sub_140af1ff0(const_cast<char*>(kp), node->key.cap + 1);
        sub_140af1ff0(node, 0x78);
        return;
    }
    void* header = tree + 8;
    bool insert_left;
    if (pos.x != nullptr || header == parent) {
        insert_left = true;
    } else {
        const RawString* pk = &static_cast<JsonObjectNode*>(parent)->key;
        const std::uint64_t plen = pk->n;
        const std::uint64_t m = kn <= plen ? kn : plen;
        std::int32_t r = 0;
        if (m != 0) r = std::memcmp(kp, pk->p, m);
        if (r == 0) {
            const std::int64_t d = static_cast<std::int64_t>(kn - plen);
            if (d > 0x7fffffff)
                insert_left = false;
            else if (d < -0x80000000LL)
                insert_left = true;
            else
                insert_left = (static_cast<std::uint32_t>(d) >> 31) != 0;
        } else {
            insert_left = (static_cast<std::uint32_t>(r) >> 31) != 0;
        }
    }
    sub_140aecde0(insert_left, node, parent, header);
    ++*reinterpret_cast<std::uint64_t*>(tree + 0x28);
}

}  // namespace

// 0x140988dd0: map<string, JsonValue>::emplace(const char* const& key, const JsonValue& v)
void JsonMapEmplaceKeyRef(char* tree, const char* const* key, const JsonValue* v) {
    EmplaceUnique(tree, *key, v, true);
}

// 0x140989250: map<string, JsonValue>::emplace(const char* key, const JsonValue& v)
void JsonMapEmplaceLiteral(char* tree, const char* key, const JsonValue* v) {
    EmplaceUnique(tree, key, v, false);
}

}  // namespace gt::enet

GB_HOOK(0x140988dd0, gt::enet::JsonMapEmplaceKeyRef)
GB_HOOK(0x140989250, gt::enet::JsonMapEmplaceLiteral)
