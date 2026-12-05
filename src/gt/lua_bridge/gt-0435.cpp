// Batch gt-0435 (index 434): gt-app functions at 0x140712cc0..0x14071cfb2.
//
// Helpers of gt::lua::ClientLuaHost (names from the typeinfo symbols of
// gt::lua::ClientLuaHost::StartImpl(std::vector<gt::lua::PackageSource>,
// unsigned long long, bool) lambda(unsigned long long)#1 and lambda()#1).
// Translated from the disassembly (rebuild-asm chunk 140712cc0.asm) with the
// ida-full Hex-Rays output as a hint:
//   * three std::function _M_manager instances for locally stored empty
//     lambdas and their empty invokers (single `ret`);
//   * std::map<uint64_t, ...>::_M_get_insert_unique_pos;
//   * _Sp_counted_ptr_inplace<Container> _M_destroy (two instances) and
//     _M_dispose (inlined _M_erase of the entry map);
//   * a forwarding lambda that calls the host's std::function at +0x90;
//   * the clear / remove-by-key / remove-by-value lambdas of the entry map;
//   * an exception class destructor pair (vtable from refptr 0x140d08000);
//   * the Record destructor and the recursive _M_erase of a string-keyed map.
// The three large functions of the batch (StartImpl, the replica baseline
// reader and the Lua release asset verifier) are not converted in this pass.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_434_types.hpp"

using gt::b434::Container;
using gt::b434::ContainerInplace;
using gt::b434::Entry;
using gt::b434::EntryHolder;
using gt::b434::EntryNode;
using gt::b434::ForwardCapture;
using gt::b434::InsertPos;
using gt::b434::RbHeader;
using gt::b434::RbNode;
using gt::b434::Record;
using gt::b434::RemoveCapture;
using gt::b434::String;
using gt::b434::StringNode;
using gt::b434::StringView;
using gt::b434::Value;
using gt::b434::ValueNode;

extern "C" {
void sub_140af1ff0(void* p, std::size_t n);                          // operator delete(void*, size_t)
RbNode* sub_140aec1b0(RbNode* x);                                    // _Rb_tree_decrement
RbNode* sub_140aec260(RbNode* x);                                    // _Rb_tree_increment
RbNode* sub_140aec890(RbNode* z, RbHeader* header);                  // _Rb_tree_rebalance_for_erase
void sub_14070df90(void* tree, RbNode* x);                           // entry map _M_erase
void sub_14097f7d0(RbNode* x);                                       // value map _M_erase
void sub_140633600(Value* v);                                        // Value: destroy active alternative
void sub_140633530(Value* v);
void sub_1406336a0(std::uint64_t root);                              // nested map _M_erase
void sub_140706fa0(void* owner, StringView* name, std::uint64_t key, RbHeader* header);
void sub_140709ba0(void* self, std::uint64_t value);
std::uint64_t sub_140abd840(void* self);                             // exception base destructor
}

namespace gt::lua_bridge {
namespace {

inline void DisposeString(String* s) {
    if (s->data != reinterpret_cast<char*>(&s->capacity)) sub_140af1ff0(s->data, s->capacity + 1);
}

// Inlined Value destructor, switch form (0x14071afd0 / 0x14071cc10):
// movsx index; skip 0xff; unsigned compare of the sign-extended index.
inline void DestroyValueSwitch(Value* v) {
    std::uint8_t raw = v->index;
    std::uint64_t k = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int8_t>(raw)));
    if (raw == 0xff) return;
    if (k <= 3) return;
    if (k == 5) {
        sub_140633530(v);
    } else if (k == 6) {
        sub_1406336a0(v->words[2]);
    } else {
        DisposeString(reinterpret_cast<String*>(v));
    }
}

// Inlined value-map _M_erase loop, variant reset through sub_140633600.
inline void EraseValueNodesReset(RbNode* x) {
    while (x != nullptr) {
        ValueNode* n = reinterpret_cast<ValueNode*>(x);
        sub_14097f7d0(x->right);
        x = x->left;
        if (n->record.value.index != 0xff) sub_140633600(&n->record.value);
        DisposeString(&n->record.name);
        sub_140af1ff0(n, 0x130);
    }
}

// Inlined value-map _M_erase loop, switch form of the variant destructor.
inline void EraseValueNodesSwitch(RbNode* x) {
    while (x != nullptr) {
        ValueNode* n = reinterpret_cast<ValueNode*>(x);
        sub_14097f7d0(x->right);
        x = x->left;
        DestroyValueSwitch(&n->record.value);
        DisposeString(&n->record.name);
        sub_140af1ff0(n, 0x130);
    }
}

inline void ResetHeader(RbHeader* h) {
    h->root = nullptr;
    h->leftmost = reinterpret_cast<RbNode*>(h);
    h->rightmost = reinterpret_cast<RbNode*>(h);
    h->count = 0;
}

// Entry reset shared by the remove lambdas (reset-form variant destructor).
inline void ResetEntryReset(Entry* e) {
    RbNode* x = e->map_88.root;
    e->state_e0 = 0x100;
    EraseValueNodesReset(x);
    x = e->map_b8.root;
    ResetHeader(&e->map_88);
    EraseValueNodesReset(x);
    e->flag_78 = 0;
    ResetHeader(&e->map_b8);
}

// Holder + entry destruction calling the out-of-line value-map erase.
inline void DeleteHolderErased(EntryHolder* h) {
    if (h != nullptr) {
        Entry* e = h->entry;
        if (e != nullptr) {
            sub_14097f7d0(e->map_b8.root);
            sub_14097f7d0(e->map_88.root);
            DisposeString(&e->str_40);
            DisposeString(&e->str_20);
            sub_140af1ff0(e, 0xe8);
        }
        sub_140af1ff0(h, 0x8);
    }
}

// Holder + entry destruction with the value maps erased inline.
inline void DeleteHolderInline(EntryHolder* h) {
    if (h != nullptr) {
        Entry* e = h->entry;
        if (e != nullptr) {
            EraseValueNodesReset(e->map_b8.root);
            EraseValueNodesReset(e->map_88.root);
            DisposeString(&e->str_40);
            DisposeString(&e->str_20);
            sub_140af1ff0(e, 0xe8);
        }
        sub_140af1ff0(h, 0x8);
    }
}

// Manager of a locally stored empty lambda: 0 type_info, 1 functor pointer,
// 2 clone / 3 destroy are no-ops; always returns 0 (xor eax,eax).
inline std::uint64_t EmptyLambdaManager(void** dest, void* source, int op, void* type_info) {
    if (op == 0) {
        *dest = type_info;
        return 0;
    }
    if (op == 1) *dest = source;
    return 0;
}

void EraseStringMap(StringNode* x) {
    while (x != nullptr) {
        EraseStringMap(reinterpret_cast<StringNode*>(x->base.right));
        StringNode* y = reinterpret_cast<StringNode*>(x->base.left);
        DisposeString(&x->key);
        sub_140af1ff0(x, 0x40);
        x = y;
    }
}

}  // namespace

// 0x14071ac40: _M_manager of a locally stored empty lambda (typeinfo pointer
// read from the refptr at 0x140d07b00).
std::uint64_t EmptyLambda_Manager_ac40(void** dest, void* source, int op) {
    return EmptyLambdaManager(dest, source, op, GB_G(void*, 0x140d07b00));
}

// 0x14071ac70: invoker of that lambda (empty body).
void EmptyLambda_Invoke_ac70() {}

// 0x14071ac80: _M_manager of StartImpl(...)::{lambda(unsigned long long)#1}.
std::uint64_t StartImpl_LambdaU64_Manager(void** dest, void* source, int op) {
    return EmptyLambdaManager(dest, source, op, GB_GP(char, 0x140ca00e0));
}

// 0x14071acb0: invoker of StartImpl(...)::{lambda(unsigned long long)#1} (empty body).
void StartImpl_LambdaU64_Invoke() {}

// 0x14071acc0: _M_manager of StartImpl(...)::{lambda()#1}.
std::uint64_t StartImpl_LambdaVoid_Manager(void** dest, void* source, int op) {
    return EmptyLambdaManager(dest, source, op, GB_GP(char, 0x140ca00d0));
}

// 0x14071acf0: invoker of StartImpl(...)::{lambda()#1} (empty body).
void StartImpl_LambdaVoid_Invoke() {}

// 0x14071ad00: std::map<uint64_t, ...>::_M_get_insert_unique_pos(key),
// result {first, second} returned through the hidden pointer.
InsertPos* EntryMap_GetInsertUniquePos(InsertPos* result, Container* tree, std::uint64_t key) {
    RbNode* header = reinterpret_cast<RbNode*>(&tree->header);
    RbNode* x = tree->header.root;
    RbNode* y = header;
    RbNode* j;
    std::uint64_t jkey = 0;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        jkey = reinterpret_cast<EntryNode*>(y)->key;
        comp = key < jkey;
        x = comp ? y->left : y->right;
    }
    j = y;
    if (comp) {
        if (y == tree->header.leftmost) {
            result->second = y;
            result->first = nullptr;
            return result;
        }
        j = sub_140aec1b0(y);
        jkey = reinterpret_cast<EntryNode*>(j)->key;
    }
    if (jkey < key) {
        result->second = y;
        result->first = nullptr;
    } else {
        result->second = nullptr;
        result->first = j;
    }
    return result;
}

// 0x14071adc0: _Sp_counted_ptr_inplace<Container>::_M_destroy (delete 0x50).
void ContainerInplace_Destroy_adc0(void* self) {
    sub_140af1ff0(self, 0x50);
}

// 0x14071add0: second identical _M_destroy instance (delete 0x50).
void ContainerInplace_Destroy_add0(void* self) {
    sub_140af1ff0(self, 0x50);
}

// 0x14071ade0: lambda invoker forwarding (str_08, str_28, arg) as string_views
// to the host's std::function at +0x90 when it is non-empty; returns the
// callee's rax, or the capture pointer when the function is empty.
std::uint64_t ForwardLambda_Invoke(ForwardCapture** functor, StringView* arg) {
    ForwardCapture* c = *functor;
    char* host = static_cast<char*>(c->host);
    if (GB_FIELD(void*, host, 0xa0) == nullptr) return reinterpret_cast<std::uint64_t>(c);
    StringView a;
    StringView b;
    StringView d;
    d.length = arg->length;
    d.data = arg->data;
    b.length = c->str_28.length;
    b.data = c->str_28.data;
    a.length = c->str_08.length;
    a.data = c->str_08.data;
    using Invoker = std::uint64_t (*)(void*, StringView*, StringView*, StringView*);
    Invoker inv = GB_FIELD(Invoker, host, 0xa8);
    return inv(host + 0x90, &a, &b, &d);
}

// 0x14071ae50: _Sp_counted_ptr_inplace<Container>::_M_dispose (inlined
// _M_erase of the entry map; value maps erased inline).
void ContainerInplace_Dispose(ContainerInplace* self) {
    RbNode* x = self->object.header.root;
    while (x != nullptr) {
        EntryNode* n = reinterpret_cast<EntryNode*>(x);
        sub_14070df90(&self->object, x->right);
        EntryHolder* h = n->holder;
        x = x->left;
        DeleteHolderInline(h);
        sub_140af1ff0(n, 0x58);
    }
}

// 0x14071afd0: clear lambda: reset every entry, then erase the entry map.
void ClearLambda_Invoke(Container*** functor) {
    Container* c = **functor;
    RbNode* header = reinterpret_cast<RbNode*>(&c->header);
    RbNode* it = c->header.leftmost;
    while (it != header) {
        Entry* e = reinterpret_cast<EntryNode*>(it)->holder->entry;
        RbNode* x = e->map_88.root;
        e->state_e0 = 0x100;
        EraseValueNodesSwitch(x);
        x = e->map_b8.root;
        ResetHeader(&e->map_88);
        EraseValueNodesSwitch(x);
        e->flag_78 = 0;
        ResetHeader(&e->map_b8);
        it = sub_140aec260(it);
    }
    RbNode* x = c->header.root;
    while (x != nullptr) {
        EntryNode* n = reinterpret_cast<EntryNode*>(x);
        sub_14070df90(c, x->right);
        EntryHolder* h = n->holder;
        x = x->left;
        DeleteHolderErased(h);
        sub_140af1ff0(n, 0x58);
    }
    c->header.root = nullptr;
    c->header.leftmost = header;
    c->header.rightmost = header;
    c->header.count = 0;
    c->current_30 = 0;
}

// 0x14071b2f0: calls sub_140709ba0(self, *value) and returns self.
void* sub_14071b2f0(void* self, std::uint64_t* value) {
    sub_140709ba0(self, *value);
    return self;
}

// 0x14071b310: remove-by-key lambda; returns 1 when the key was found.
std::uint64_t RemoveLambda_Invoke(RemoveCapture** functor, std::uint64_t* key_ptr) {
    RemoveCapture* c = *functor;
    Container* tree = c->container;
    RbNode* x = tree->header.root;
    if (x == nullptr) return 0;
    RbHeader* header = &tree->header;
    std::uint64_t key = *key_ptr;
    RbNode* y = reinterpret_cast<RbNode*>(header);
    do {
        RbNode* l = x->left;
        RbNode* r = x->right;
        if (reinterpret_cast<EntryNode*>(x)->key < key) {
            x = r;
        } else {
            y = x;
            x = l;
        }
    } while (x != nullptr);
    if (reinterpret_cast<RbNode*>(header) == y) return 0;
    if (key < reinterpret_cast<EntryNode*>(y)->key) return 0;

    StringView name;
    name.length = c->name.length;
    name.data = c->name.data;
    sub_140706fa0(c->owner, &name, key, header);

    ResetEntryReset(reinterpret_cast<EntryNode*>(y)->holder->entry);
    Container* t2 = c->container;
    RbNode* n = sub_140aec890(y, &t2->header);
    DeleteHolderErased(reinterpret_cast<EntryNode*>(n)->holder);
    sub_140af1ff0(n, 0x58);
    t2->header.count -= 1;
    return 1;
}

// 0x14071b580: remove-by-value lambda: drops every entry whose value_30
// equals *value_ptr, then clears current_30 if it matched.
void RemoveByValueLambda_Invoke(Container*** functor, std::uint64_t* value_ptr) {
    Container* c = **functor;
    std::uint64_t value = *value_ptr;
    RbNode* header = reinterpret_cast<RbNode*>(&c->header);
    RbNode* it = c->header.leftmost;
    while (it != header) {
        if (value != reinterpret_cast<EntryNode*>(it)->value_30) {
            it = sub_140aec260(it);
            continue;
        }
        ResetEntryReset(reinterpret_cast<EntryNode*>(it)->holder->entry);
        RbNode* next = sub_140aec260(it);
        RbNode* n = sub_140aec890(it, &c->header);
        DeleteHolderInline(reinterpret_cast<EntryNode*>(n)->holder);
        sub_140af1ff0(n, 0x58);
        c->header.count -= 1;
        it = next;
    }
    if (value == c->current_30) c->current_30 = 0;
}

// 0x14071b880: destructor of an exception class (vtable = *0x140d08000 + 0x10).
std::uint64_t ExceptionClass_Dtor(void** self) {
    *self = GB_G(char*, 0x140d08000) + 0x10;
    return sub_140abd840(self);
}

// 0x14071b8a0: deleting destructor of the same class (0x10 bytes).
void ExceptionClass_DeletingDtor(void** self) {
    *self = GB_G(char*, 0x140d08000) + 0x10;
    sub_140abd840(self);
    sub_140af1ff0(self, 0x10);
}

// 0x14071cc10: Record destructor: value variant, then the name string.
void Record_Dtor(Record* self) {
    DestroyValueSwitch(&self->value);
    DisposeString(&self->name);
}

// 0x14071cce0: _M_erase of a std::map<std::string, ...> with 0x40-byte nodes
// (the original unrolls the recursion eight levels deep; same visiting and
// freeing order).
void StringMap_Erase(StringNode* x) { EraseStringMap(x); }

}  // namespace gt::lua_bridge

GB_HOOK(0x14071ac40, gt::lua_bridge::EmptyLambda_Manager_ac40)
// 0x14071ac70 not hooked: 1-byte ret, --check: no room before the next function
GB_HOOK(0x14071ac80, gt::lua_bridge::StartImpl_LambdaU64_Manager)
// 0x14071acb0 not hooked: 1-byte ret, --check: no room before the next function
GB_HOOK(0x14071acc0, gt::lua_bridge::StartImpl_LambdaVoid_Manager)
// 0x14071acf0 not hooked: 1-byte ret, --check: no room before the next function
GB_HOOK(0x14071ad00, gt::lua_bridge::EntryMap_GetInsertUniquePos)
GB_HOOK(0x14071adc0, gt::lua_bridge::ContainerInplace_Destroy_adc0)
GB_HOOK(0x14071add0, gt::lua_bridge::ContainerInplace_Destroy_add0)
GB_HOOK(0x14071ade0, gt::lua_bridge::ForwardLambda_Invoke)
GB_HOOK(0x14071ae50, gt::lua_bridge::ContainerInplace_Dispose)
GB_HOOK(0x14071afd0, gt::lua_bridge::ClearLambda_Invoke)
GB_HOOK(0x14071b2f0, gt::lua_bridge::sub_14071b2f0)
GB_HOOK(0x14071b310, gt::lua_bridge::RemoveLambda_Invoke)
GB_HOOK(0x14071b580, gt::lua_bridge::RemoveByValueLambda_Invoke)
GB_HOOK(0x14071b880, gt::lua_bridge::ExceptionClass_Dtor)
GB_HOOK(0x14071b8a0, gt::lua_bridge::ExceptionClass_DeletingDtor)
GB_HOOK(0x14071cc10, gt::lua_bridge::Record_Dtor)
GB_HOOK(0x14071cce0, gt::lua_bridge::StringMap_Erase)
