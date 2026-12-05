// gt-0544 (batch 543) — client Lua scripting: Lua <-> value-tree helpers.
//
// Converted here (the others of the batch are listed as skipped in the
// manifest):
//   0x140972a80  GetBoundedIntField   t[key] as integer in [1, max]
//   0x140972b60  EraseNodes28         std::_Rb_tree::_M_erase, 0x28-byte nodes
//   0x140972d10  EraseIntValueNodes   _M_erase of std::map<int64, Value>
//   0x140972fb0  IntValueMapEmplaceHintUnique
//                                     std::map<int64, Value>::_M_emplace_hint_unique
//                                     (key, Value&&)
//   0x1409735e0  ParseDataScope       "scope" = package/player/world/server
//   0x140973c70  CountOperations      dense 1..32 array of operation tables
//   0x140974d80  ValidateValueLimits  depth/node/string limits of a value tree
//
// Lua 5.4 API macros were inlined by the original (lua_pushstring of a
// TString, luaC_checkGC, lua_pop through luaF_close); they are written out
// against the lua_State fields in batch_543_types.hpp.  Callees:
//   0x14099daa0 luaS_new           0x140995210 luaC_step
//   0x140996e20 luaF_close (clone: L, level, status) -> new top
//   0x140980160 lua_type           0x140981060 lua_getmetatable
//   0x140980a30 lua_pushstring     0x140980db0 lua_gettable
//   0x1409805f0 lua_tolstring      0x140980380 lua_tointegerx (clone, no isnum)
//   0x140983050 lua_next (clone)   0x14097ff40 lua_pop(L, 1) (clone)
//   0x140b979f8 / 0x140b97ad4      throw "<prefix>: <msg>" (string_view by ref)
//   0x140b97ab0 / 0x140b97bf4 / 0x140b97c18 / 0x140b97b88 / 0x140b97bac
//                                  fixed-message throw stubs (no arguments)
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_543_types.hpp"

using gt::lua_bridge::b543::ErrText;
using gt::lua_bridge::b543::GCHeader;
using gt::lua_bridge::b543::IntValueNode;
using gt::lua_bridge::b543::KeyList;
using gt::lua_bridge::b543::LuaState;
using gt::lua_bridge::b543::RawStr;
using gt::lua_bridge::b543::RbNode;
using gt::lua_bridge::b543::RbTree;
using gt::lua_bridge::b543::ScopeTarget;
using gt::lua_bridge::b543::StrValueNode;
using gt::lua_bridge::b543::TValue;
using gt::lua_bridge::b543::Value;
using gt::lua_bridge::b543::ValueLimits;

extern "C" {
void* sub_140af2030(std::uint64_t size);                         // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
char* sub_140ad2550(RawStr* s, std::uint64_t* cap, std::uint64_t old_cap);  // basic_string::_M_create
void sub_140acf650(RawStr* s);                                   // basic_string::_M_dispose
RbNode* sub_140aec1b0(RbNode* x);                                // _Rb_tree_decrement
RbNode* sub_140aec260(RbNode* x);                                // _Rb_tree_increment
void sub_140aecde0(bool insert_left, RbNode* z, RbNode* p, RbNode* header);  // _Rb_tree_insert_and_rebalance
void sub_140633600(Value* v);                                    // Value: destroy active alternative
[[noreturn]] void sub_140b71110();                               // __throw_logic_error (string from null)
[[noreturn]] void sub_140b99a30(const char* what);               // __throw_length_error

GCHeader* sub_14099daa0(LuaState* L, const char* s);             // luaS_new
void sub_140995210(LuaState* L);                                 // luaC_step
TValue* sub_140996e20(LuaState* L, TValue* level, int status);   // luaF_close (clone)
int sub_140980160(LuaState* L, int idx);                         // lua_type
int sub_140981060(LuaState* L, int idx);                         // lua_getmetatable
const char* sub_140980a30(LuaState* L, const char* s);           // lua_pushstring
int sub_140980db0(LuaState* L, int idx);                         // lua_gettable
const char* sub_1409805f0(LuaState* L, int idx, std::uint64_t* len);  // lua_tolstring
std::int64_t sub_140980380(LuaState* L, int idx);                // lua_tointegerx (clone)
int sub_140983050(LuaState* L, int idx);                         // lua_next (clone)
void sub_14097ff40(LuaState* L);                                 // lua_pop(L, 1) (clone)
void sub_14096c750(LuaState* L, int idx, const KeyList* keys);   // check table keys (multi)
void sub_14096c580(LuaState* L, int idx, const KeyList* keys);   // check table keys (single)

[[noreturn]] void sub_140b979f8(const ErrText* msg);
[[noreturn]] void sub_140b97ad4(const ErrText* msg);
[[noreturn]] void sub_140b97ab0();
[[noreturn]] void sub_140b97bf4();
[[noreturn]] void sub_140b97c18();
[[noreturn]] void sub_140b97b88();
[[noreturn]] void sub_140b97bac();
}

namespace gt::lua_bridge {

namespace {

[[noreturn]] inline void Throw9f8(std::uint64_t len, const char* text) {
    ErrText t{len, text};
    sub_140b979f8(&t);
}

[[noreturn]] inline void ThrowAd4(std::uint64_t len, const char* text) {
    ErrText t{len, text};
    sub_140b97ad4(&t);
}

// lua_pop(L, 1) as inlined by the original (lua_settop with tbc check).
inline void PopOne(LuaState* L) {
    TValue* newtop = L->top - 1;
    if (L->tbclist >= newtop) newtop = sub_140996e20(L, newtop, 0);
    L->top = newtop;
}

}  // namespace

// 0x140972a80: push key (luaS_new + setsvalue2s + luaC_checkGC), gettable at
// idx; the field must be an integer (LUA_VNUMINT) in [1, max]; pop it.
std::int64_t GetBoundedIntField(LuaState* L, int idx, const char* key, std::uint64_t max) {
    GCHeader* ts = sub_14099daa0(L, key);
    TValue* top = L->top;
    top->value = reinterpret_cast<std::uint64_t>(ts);
    top->tt = static_cast<std::uint8_t>(ts->tt | 0x40);
    L->top = top + 1;
    if (L->l_G->gc_debt > 0) sub_140995210(L);
    sub_140980db0(L, idx);
    if (L->top[-1].tt != 3) sub_140b97ab0();
    std::int64_t v = sub_140980380(L, -1);
    if (v <= 0 || max < static_cast<std::uint64_t>(v)) Throw9f8(20, "integer out of range");
    PopOne(L);
    return v;
}

// 0x140972b60: _Rb_tree::_M_erase for 0x28-byte nodes with trivial values.
void EraseNodes28(RbNode* x) {
    while (x != nullptr) {
        EraseNodes28(x->right);
        RbNode* y = x->left;
        sub_140af1ff0(x, 0x28);
        x = y;
    }
}

// 0x140972d10: _Rb_tree::_M_erase of std::map<std::int64_t, Value>.
void EraseIntValueNodes(IntValueNode* x) {
    while (x != nullptr) {
        EraseIntValueNodes(reinterpret_cast<IntValueNode*>(x->base.right));
        IntValueNode* y = reinterpret_cast<IntValueNode*>(x->base.left);
        if (static_cast<std::uint8_t>(x->value.index) != 0xff) sub_140633600(&x->value);
        sub_140af1ff0(x, 0x60);
        x = y;
    }
}

// 0x140972fb0: std::map<std::int64_t, Value>::_M_emplace_hint_unique(hint,
// key, Value&&).  Returns the inserted node, or the existing node with an
// equal key (the new node is destroyed then).
IntValueNode* IntValueMapEmplaceHintUnique(RbTree* self, RbNode* hint, std::int64_t key, Value* src) {
    IntValueNode* z = static_cast<IntValueNode*>(sub_140af2030(0x60));
    z->key = key;
    Value* dst = &z->value;
    std::int64_t idx = src->index;
    if (static_cast<std::uint64_t>(idx) > 6) {
        idx = -1;
    } else {
        switch (idx) {
        case 0:
            break;
        case 1:
            dst->b = src->b;
            break;
        case 2:
            dst->i64 = src->i64;
            break;
        case 3:
            dst->f64 = src->f64;
            break;
        case 4: {  // std::string move
            dst->str.p = dst->str.buf;
            std::uint64_t len;
            if (src->str.p == src->str.buf) {
                len = src->str.len;
                std::memcpy(dst->str.buf, src->str.buf, static_cast<std::uint32_t>(len + 1));
            } else {
                dst->str.p = src->str.p;
                dst->str.cap = src->str.cap;
                len = src->str.len;
            }
            dst->str.len = len;
            src->str.p = src->str.buf;
            src->str.buf[0] = 0;
            src->str.len = 0;
            break;
        }
        case 5: {  // std::vector move
            Value* b = src->arr.begin;
            Value* e = src->arr.end;
            Value* c = src->arr.cap;
            src->arr.cap = nullptr;
            dst->arr.begin = b;
            dst->arr.end = e;
            dst->arr.cap = c;
            src->arr.begin = nullptr;
            src->arr.end = nullptr;
            break;
        }
        case 6: {  // std::map move
            RbNode* root = src->map.header.parent;
            if (root != nullptr) {
                dst->map.header.color = src->map.header.color;
                dst->map.header.parent = root;
                dst->map.header.left = src->map.header.left;
                dst->map.header.right = src->map.header.right;
                root->parent = &dst->map.header;
                src->map.header.parent = nullptr;
                idx = src->index;
                dst->map.count = src->map.count;
                src->map.header.left = &src->map.header;
                src->map.header.right = &src->map.header;
                src->map.count = 0;
            } else {
                dst->map.header.color = 0;
                dst->map.header.parent = nullptr;
                dst->map.header.left = &dst->map.header;
                dst->map.header.right = &dst->map.header;
                dst->map.count = 0;
            }
            break;
        }
        }
    }
    dst->index = static_cast<std::int8_t>(idx);

    RbNode* header = &self->header;
    auto node_key = [](RbNode* n) { return reinterpret_cast<IntValueNode*>(n)->key; };

    // _M_get_insert_hint_unique_pos -> (x, p); p == nullptr means "equal key at x".
    RbNode* pos_x = nullptr;
    RbNode* pos_p = nullptr;
    bool need_unique = false;
    RbNode* pos = hint;
    if (pos == header) {
        if (self->count != 0 && node_key(header->right) < key) {
            pos_x = nullptr;
            pos_p = header->right;
        } else {
            need_unique = true;
        }
    } else if (key < node_key(pos)) {
        if (pos == header->left) {
            pos_x = header->left;
            pos_p = header->left;
        } else {
            RbNode* before = sub_140aec1b0(pos);
            if (node_key(before) < key) {
                if (before->right == nullptr) {
                    pos_x = nullptr;
                    pos_p = before;
                } else {
                    pos_x = pos;
                    pos_p = pos;
                }
            } else {
                need_unique = true;
            }
        }
    } else if (node_key(pos) < key) {
        if (pos == header->right) {
            pos_x = nullptr;
            pos_p = header->right;
        } else {
            RbNode* after = sub_140aec260(pos);
            if (key < node_key(after)) {
                if (pos->right == nullptr) {
                    pos_x = nullptr;
                    pos_p = pos;
                } else {
                    pos_x = after;
                    pos_p = after;
                }
            } else {
                need_unique = true;
            }
        }
    } else {
        pos_x = pos;
        pos_p = nullptr;
    }

    if (need_unique) {  // _M_get_insert_unique_pos(key)
        RbNode* x = header->parent;
        RbNode* y = header;
        bool comp = true;
        while (x != nullptr) {
            y = x;
            comp = key < node_key(x);
            x = comp ? x->left : x->right;
        }
        RbNode* j = y;
        bool done = false;
        if (comp) {
            if (j == header->left) {
                pos_x = nullptr;
                pos_p = y;
                done = true;
            } else {
                j = sub_140aec1b0(j);
            }
        }
        if (!done) {
            if (node_key(j) < key) {
                pos_x = nullptr;
                pos_p = y;
            } else {
                pos_x = j;
                pos_p = nullptr;
            }
        }
    }

    if (pos_p != nullptr) {
        bool insert_left = pos_x != nullptr || pos_p == header || key < node_key(pos_p);
        sub_140aecde0(insert_left, &z->base, pos_p, header);
        ++self->count;
        return z;
    }
    IntValueNode* existing = reinterpret_cast<IntValueNode*>(pos_x);
    if (static_cast<std::uint8_t>(z->value.index) != 0xff) sub_140633600(&z->value);
    sub_140af1ff0(z, 0x60);
    return existing;
}

namespace {

// std::string temporary of 0x1409735e0: disposed by the landing pad when a
// call throws while it is alive (original: _M_dispose, then _Unwind_Resume).
struct ScopeStringGuard {
    RawStr* s;
    ~ScopeStringGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

}  // namespace

// 0x1409735e0: reads the "scope" string field of the table at idx and
// validates the scope-specific keys.  Returns 1 package, 2 player, 3 world,
// 4 server.
std::uint32_t ParseDataScope(LuaState* L, int idx, ScopeTarget* target, std::uint8_t* player_seen) {
    if (sub_140980160(L, idx) != 5) sub_140b97c18();
    if (sub_140981060(L, idx) != 0) {
        sub_14097ff40(L);
        Throw9f8(20, "metatables forbidden");
    }
    sub_140980a30(L, "scope");
    sub_140980db0(L, idx);
    if (sub_140980160(L, -1) != 4) sub_140b97bf4();
    std::uint64_t n = 0;
    const char* src = sub_1409805f0(L, -1, &n);
    const std::uint64_t len = n;
    if (len - 1 > 0xf) Throw9f8(26, "string byte bound exceeded");

    RawStr str;
    str.p = str.buf;
    if (src == nullptr) sub_140b71110();
    if (len == 16) {
        str.p = sub_140ad2550(&str, &n, 0);
        str.cap = n;
        std::memcpy(str.p, src, static_cast<std::uint32_t>(len));
    } else if (len == 1) {
        str.buf[0] = src[0];
    } else {
        std::memcpy(str.buf, src, static_cast<std::uint32_t>(len));
    }
    str.p[n] = 0;
    str.len = n;
    ScopeStringGuard guard{&str};

    sub_14097ff40(L);

    std::uint32_t result;
    const char* p = str.p;
    std::uint32_t w0;
    std::memcpy(&w0, p, 4);
    if (str.len == 7) {
        std::uint32_t w3;
        std::memcpy(&w3, p + 3, 4);
        if (w0 != 0x6b636170u || w3 != 0x6567616bu)  // "package"
            Throw9f8(18, "unknown data scope");
        const ErrText keys[1] = {{5, "scope"}};
        KeyList list{keys, 1};
        sub_14096c580(L, idx, &list);
        result = 1;
    } else if (str.len == 6) {
        std::uint16_t w4;
        std::memcpy(&w4, p + 4, 2);
        if (w0 == 0x76726573u && w4 == 0x7265) {  // "server"
            const ErrText keys[1] = {{5, "scope"}};
            KeyList list{keys, 1};
            sub_14096c580(L, idx, &list);
            result = 4;
        } else if (w0 == 0x79616c70u && w4 == 0x7265) {  // "player"
            const ErrText keys[3] = {{5, "scope"}, {5, "owner"}, {7, "session"}};
            KeyList list{keys, 3};
            sub_14096c750(L, idx, &list);
            *player_seen = 1;
            std::int64_t owner = GetBoundedIntField(L, idx, "owner", 0x7fffffffffffffffull);
            std::int64_t session = GetBoundedIntField(L, idx, "session", 0x7fffffffffffffffull);
            if (target->has_player == 0 || target->player_owner != owner ||
                target->player_session != session)
                Throw9f8(41, "player target differs from request player");
            result = 2;
        } else {
            Throw9f8(18, "unknown data scope");
        }
    } else if (str.len == 5 && w0 == 0x6c726f77u && p[4] == 'd') {  // "world"
        const ErrText keys[3] = {{5, "scope"}, {5, "owner"}, {2, "id"}};
        KeyList list{keys, 3};
        sub_14096c750(L, idx, &list);
        std::int64_t owner = GetBoundedIntField(L, idx, "owner", 0x7fffffffffffffffull);
        std::int64_t id = GetBoundedIntField(L, idx, "id", 0x7fffffffffffffffull);
        if (target->has_world == 0) {
            target->world_owner = owner;
            target->world_id = id;
            target->has_world = 1;
        } else if (target->world_owner != owner || target->world_id != id) {
            Throw9f8(34, "multiple world handles unsupported");
        }
        result = 3;
    } else {
        Throw9f8(18, "unknown data scope");
    }

    guard.s = nullptr;
    if (str.p != str.buf) sub_140af1ff0(str.p, str.cap + 1);
    return result;
}

// 0x140973c70: the table at idx must be a dense array 1..N (N <= 32) of
// operation tables; returns N.
std::uint64_t CountOperations(LuaState* L, int idx) {
    if (sub_140980160(L, idx) != 5) sub_140b97c18();
    if (sub_140981060(L, idx) != 0) {
        sub_14097ff40(L);
        Throw9f8(20, "metatables forbidden");
    }
    TValue* top = L->top;
    std::uint64_t max_key = 0;
    std::uint64_t count = 0;
    top->tt = 0;  // lua_pushnil
    TValue* newtop = top + 1;
    for (;;) {
        L->top = newtop;
        if (sub_140983050(L, idx) == 0) break;
        ++count;
        if (count == 33) Throw9f8(19, "too many operations");
        TValue* t = L->top;
        if (t[-2].tt != 3) sub_140b97ab0();
        std::uint64_t k = t[-2].value;
        if (k - 1 > 0x1f) Throw9f8(20, "integer out of range");
        std::uint8_t vt = t[-1].tt & 0xf;
        if (vt == 0) Throw9f8(24, "operation table required");
        newtop = t - 1;
        if (max_key < k) max_key = k;
        if (vt != 5) Throw9f8(24, "operation table required");
        if (L->tbclist >= newtop) newtop = sub_140996e20(L, newtop, 0);
    }
    if (count == 0 || count != max_key) Throw9f8(39, "operations must be dense nonempty array");
    return count;
}

namespace {

struct WorkItem {
    const Value* value;
    std::uint64_t depth;
};

// The explicit DFS stack of 0x140974d80 (std::vector<WorkItem>); freed by
// the landing pad when a check throws.
struct WorkStack {
    WorkItem* begin;
    WorkItem* end;
    WorkItem* cap;
    ~WorkStack() {
        if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) - reinterpret_cast<char*>(begin)));
    }

    // emplace_back with the inlined _M_realloc_append.
    void Push(const Value* v, std::uint64_t depth) {
        if (end != cap) {
            end->value = v;
            end->depth = depth;
            ++end;
            return;
        }
        const std::uint64_t max = 0x7ffffffffffffffull;
        std::uint64_t old_bytes = static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) - reinterpret_cast<char*>(begin));
        std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(old_bytes) >> 4);
        if (n == max) sub_140b99a30("vector::_M_realloc_append");
        std::uint64_t grow = n != 0 ? n : 1;
        std::uint64_t newcap = n + grow;
        if (newcap > max) newcap = max;
        std::uint64_t bytes = newcap << 4;
        char* mem = static_cast<char*>(sub_140af2030(bytes));
        WorkItem* slot = reinterpret_cast<WorkItem*>(mem + old_bytes);
        slot->value = v;
        slot->depth = depth;
        if (old_bytes != 0) mem = static_cast<char*>(std::memcpy(mem, begin, old_bytes));
        WorkItem* new_end = reinterpret_cast<WorkItem*>(mem + old_bytes + 16);
        if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) - reinterpret_cast<char*>(begin)));
        begin = reinterpret_cast<WorkItem*>(mem);
        end = new_end;
        cap = reinterpret_cast<WorkItem*>(mem + bytes);
    }
};

}  // namespace

// 0x140974d80: walks a value tree iteratively and enforces depth, node
// count, per-string and total string byte limits; nil only at the root.
void ValidateValueLimits(const Value* root, const ValueLimits* limits) {
    const std::uint64_t max_depth = limits->max_depth;
    const std::uint64_t max_total = limits->max_total_bytes;
    const std::uint64_t max_nodes = limits->max_nodes;
    const std::uint64_t max_string = limits->max_string_bytes;
    if (max_depth == 0 || max_nodes == 0 || max_string == 0 || max_total == 0)
        ThrowAd4(27, "all limits must be positive");

    WorkItem* first = static_cast<WorkItem*>(sub_140af2030(16));
    first->value = root;
    first->depth = 1;
    WorkStack stack{first, first + 1, first + 1};
    std::uint64_t total = 0;
    std::uint64_t nodes = 1;

    while (stack.begin != stack.end) {
        --stack.end;
        const Value* v = stack.end->value;
        const std::uint64_t depth = stack.end->depth;
        const std::uint8_t index = static_cast<std::uint8_t>(v->index);
        if (index == 0xff) {
            ThrowAd4(17, "valueless variant");
        } else if (index == 3) {
            if (!(__builtin_fabs(v->f64) <= 1.7976931348623157e308)) ThrowAd4(17, "non-finite number");
        } else if (index == 4) {
            std::uint64_t len = v->str.len;
            if (max_string < len) sub_140b97b88();
            if (max_total - total < len) ThrowAd4(27, "total string limit exceeded");
            total += len;
        } else if (index == 5) {
            const Value* end = v->arr.end;
            const Value* it = v->arr.begin;
            if (end == it) continue;
            if (depth >= max_depth) ThrowAd4(20, "depth limit exceeded");
            const std::uint64_t child = depth + 1;
            if (max_depth < child) sub_140b97bac();
            do {
                if (nodes >= max_nodes) ThrowAd4(19, "node limit exceeded");
                if (child != 1 && it->index == 0) ThrowAd4(31, "nil is only allowed at the root");
                stack.Push(it, child);
                ++it;
                ++nodes;
            } while (end != it);
        } else if (index == 6) {
            if (v->map.count != 0 && depth >= max_depth) ThrowAd4(20, "depth limit exceeded");
            RbNode* n = v->map.header.left;
            const RbNode* header = &v->map.header;
            const std::uint64_t child = depth + 1;
            if (header == n) continue;
            do {
                const StrValueNode* sn = reinterpret_cast<const StrValueNode*>(n);
                std::uint64_t len = sn->key.len;
                if (max_string < len) sub_140b97b88();
                if (max_total - total < len) ThrowAd4(27, "total string limit exceeded");
                if (max_depth < child) sub_140b97bac();
                if (nodes >= max_nodes) ThrowAd4(19, "node limit exceeded");
                if (child > 1 && sn->value.index == 0) ThrowAd4(31, "nil is only allowed at the root");
                stack.Push(&sn->value, child);
                total += len;
                ++nodes;
                n = sub_140aec260(n);
            } while (header != n);
        }
    }
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140972a80, gt::lua_bridge::GetBoundedIntField)
GB_HOOK(0x140972b60, gt::lua_bridge::EraseNodes28)
GB_HOOK(0x140972d10, gt::lua_bridge::EraseIntValueNodes)
GB_HOOK(0x140972fb0, gt::lua_bridge::IntValueMapEmplaceHintUnique)
GB_HOOK(0x1409735e0, gt::lua_bridge::ParseDataScope)
GB_HOOK(0x140973c70, gt::lua_bridge::CountOperations)
GB_HOOK(0x140974d80, gt::lua_bridge::ValidateValueLimits)
