// Batch gt-0249 (index 248): gt-app functions 0x140377a20..0x140381700
// ("avatar / players / pets" subsystem).
//
// Converted here (translated from rebuild-asm/text/chunks/140377a20.asm, with
// Hex-Rays as a guide and libstdc++ (GCC __cxx11) upstream as the structure):
//
//   * std::_Rb_tree<...>::operator=(const _Rb_tree&) with _Reuse_or_alloc_node
//     (6 instantiations, 355 bytes each, identical code; they differ only in
//     the _M_copy and _M_erase callees).  Node size 0x30.
//   * std::_Rb_tree<...>::_M_copy<false, _Reuse_or_alloc_node>(x, p, gen)
//     (3 instantiations, 572 bytes each; `this` was dropped by IPA).  Node
//     size 0x30, value = 16 trivially copyable bytes at +0x20.  The original
//     has a catch(...) { _M_erase(top); throw; } handler.
//   * std::_Rb_tree<...>::_M_get_insert_hint_unique_pos for a u64 key and a
//     u32 key (unsigned compares, jc/jnc).  pair<Base_ptr,Base_ptr> is
//     returned through a hidden result pointer.
//   * 0x140380e90: lookup of a per-id entry: calls a std::function stored at
//     this+0x15b90 that yields a shared_ptr<X>, then does
//     map<uint32_t, unique_ptr<Entry>>::operator[](id) on the tree at
//     this+0x165c8 and (re)creates the Entry when it does not refer to the
//     same X.  Throws std::out_of_range when the function is empty or yields
//     null.
//   * std::function _M_invoke / _M_manager thunks for lambdas that use
//     0x140380e90, the singleton getter 0x140381390, and empty/one-pointer
//     lambda managers (NativeWorldParticles ctor lambdas among them).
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
// --- declarations used by the owner constructor 0x14037d6d0 ---
extern "C" {
void sub_14036bd80(void* self);            // base / first-member constructor
void sub_14002e7a0(void* p);               // member constructor (nothrow)
void sub_140249520(void* root);            // _M_erase of the map at +0x165c0
void sub_1401b6a30(void* p);               // member destructors used by the
void sub_1401b51f0(void* p);               //   constructor's landing pad
void sub_140244be0(void* root);
void sub_1401b4ba0(void* p);
void sub_1401b6c20(void* self);            // base destructor
void* sub_140791270(void* ctl, void* p, std::int32_t flag);
void sub_1403609f0(void* result, void* a, void* b, void* c, std::uint32_t d, void* e);
void sub_14036fb30(void* self, void* obj);
void sub_1401b4f30(void* obj);
void* sub_14037b1b0(void* result, void* tree, void* hint, std::uint32_t key);
[[noreturn]] void sub_140b99cb0();         // std::__throw_bad_function_call
void* sub_1403749f0(void* map, void* hint, void* keyref);
void* sub_140363590(void* map, void* hint, void* keyref);
void sub_140378b20(void* dst, const void* src);
void sub_140375a90(void* dst, const void* src);
void sub_1403796d0(void* dst, const void* src);
void sub_14023a930(void* dst, const void* src);
void sub_140379fc0(void* owner, void* dst);
void sub_14037b910(void* dst, void* src);
}

// --- declarations for the second pass (std::function wiring / copy routines) ---
extern "C" {
// copy-assignments of members (dst, src)
void sub_140159020(void* dst, const void* src);
void sub_140239b70(void* dst, const void* src);
void sub_1403327a0(void* dst, const void* src);
void sub_140370670(void* dst, const void* src);
void sub_1403720a0(void* dst, const void* src);
void sub_140372740(void* dst, const void* src);
void sub_140372900(void* dst, const void* src);
void sub_140376500(void* dst, const void* src);
void* sub_1403754a0(void* dst, const void* src);
void sub_14035dab0(void* dst, const void* src);
void* sub_140360940(void* dst, const void* src);
void sub_140360370(void* dst, void* src);  // move-assign of an 8 x std::function block
void sub_140378c90(void* dst, const void* src);
void sub_140378e00(void* dst, const void* src);
void sub_140379840(void* dst, const void* src);
void sub_14037ab10(void* dst, const void* src);
// _M_copy / _M_erase of the trees copied inline by 0x140379fc0
void* sub_140376670(void* x, void* p, void* gen);
void* sub_1403768d0(void* x, void* p, void* gen);
void sub_140241d40(void* x);
void sub_140241ef0(void* x);
// returns a block of 8 std::function objects (hidden result pointer)
void* sub_14035c6e0(void* result, void* src);
void sub_140191460(void* block);  // destructor of that block
// wiring routines of this batch, called from each other
void sub_140374520(void* owner, void* dst);
void sub_1403799b0(void* owner, void* dst);
void sub_140378f70(void* owner, void* dst);
void* sub_140377a20(void* owner, void* obj, void* arg3, void* ctx);
void* sub_140377790(void* obj);  // destructor of the 0x2d8-byte callback object
void sub_140b7eb20(void* ctx);    // destructor of the ctx block (3 std::function)
void* sub_1407cda80(void* p);
void sub_1407ce4b0(void* p, void* a, void* b, std::uint32_t id, float f, void* obj);
void sub_1407908c0(void* p);
// std::logic_error(const char*) / ~logic_error, std::runtime_error(const char*) / ~runtime_error
void sub_140aa5ba0(void* self, const char* msg);
void sub_140aa5e20(void* self);
void sub_140abd5c0(void* self, const char* msg);
void sub_140abd840(void* self);
}

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140aa9330(void* self, const char* msg);                  // std::out_of_range(const char*)
void sub_140aa9490(void* self);                                   // ~out_of_range
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);            // std::__throw_out_of_range_fmt
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void sub_140aecde0(bool insert_left, void* z, void* p, void* header);  // _Rb_tree_insert_and_rebalance
void sub_1400057b0(void* ctrl);                                   // _Sp_counted_base::_M_release

// _Rb_tree::_M_copy<false, _Reuse_or_alloc_node>(x, p, gen) instantiations
void* sub_140374de0(void* x, void* p, void* gen);
void* sub_140375020(void* x, void* p, void* gen);
void* sub_140375610(void* x, void* p, void* gen);
void* sub_140375c00(void* x, void* p, void* gen);
void* sub_140375e40(void* x, void* p, void* gen);
void* sub_140376080(void* x, void* p, void* gen);
void* sub_14037af70(void* x, void* p, void* gen);
void* sub_14037b490(void* x, void* p, void* gen);
void* sub_14037b6d0(void* x, void* p, void* gen);

// _Rb_tree::_M_erase(_Link_type) instantiations
void sub_14009c910(void* x);
void sub_1402446d0(void* x);
void sub_1402420a0(void* x);
void sub_140244370(void* x);
void sub_1402441c0(void* x);
void sub_140244880(void* x);
void sub_14009cac0(void* x);
void sub_140244520(void* x);
void sub_140244a30(void* x);

void* sub_140380e90(void* self, std::uint32_t id);  // converted below
void sub_1400111d0(void* self);                     // constructor of the 0x115f0-byte singleton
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

inline RbNode*& Root(RbTree* t) { return t->header.parent; }
inline RbNode*& Leftmost(RbTree* t) { return t->header.left; }
inline RbNode*& Rightmost(RbTree* t) { return t->header.right; }

template <typename K>
inline K& NodeKey(RbNode* n) {
    return *reinterpret_cast<K*>(reinterpret_cast<char*>(n) + 0x20);
}

// _Rb_tree::_Reuse_or_alloc_node: {_M_root, _M_nodes, _M_t}; only the first
// two are used by the binary (_M_t was dropped).
struct ReuseOrAlloc {
    RbNode* root;
    RbNode* nodes;
};
static_assert(offsetof(ReuseOrAlloc, nodes) == 0x08);

constexpr std::uint64_t kNodeSize = 0x30;

// _Rb_tree::operator=(const _Rb_tree&) (copy assignment, node size 0x30).
template <void* (*Copy)(void*, void*, void*), void (*Erase)(void*)>
inline void TreeCopyAssign(RbTree* self, const RbTree* src) {
    if (self == src) return;

    // ~_Reuse_or_alloc_node: _M_t._M_erase(_M_root) (also on unwind).
    struct Roan {
        ReuseOrAlloc g;
        ~Roan() {
            RbNode* x = g.root;
            while (x != nullptr) {
                Erase(x->right);
                RbNode* y = x->left;
                sub_140af1ff0(x, kNodeSize);
                x = y;
            }
        }
    } roan;

    RbNode* header = &self->header;
    roan.g.root = Root(self);
    roan.g.nodes = Rightmost(self);
    if (roan.g.root != nullptr) {
        RbNode* l = roan.g.nodes->left;
        roan.g.root->parent = nullptr;
        if (l != nullptr) roan.g.nodes = l;
    } else {
        roan.g.nodes = nullptr;
    }
    // _M_impl._M_reset()
    Root(self) = nullptr;
    Leftmost(self) = header;
    Rightmost(self) = header;
    self->node_count = 0;

    RbNode* src_root = const_cast<RbTree*>(src)->header.parent;
    if (src_root != nullptr) {
        RbNode* r = static_cast<RbNode*>(Copy(src_root, header, &roan.g));
        RbNode* m = r;
        RbNode* n;
        do {
            n = m;
            m = m->left;
        } while (m != nullptr);
        Leftmost(self) = n;
        m = r;
        do {
            n = m;
            m = m->right;
        } while (m != nullptr);
        Rightmost(self) = n;
        Root(self) = r;
        self->node_count = src->node_count;
    }
}

// _Reuse_or_alloc_node::_M_extract()
inline RbNode* Extract(ReuseOrAlloc* gen) {
    RbNode* node = gen->nodes;
    if (node == nullptr) return nullptr;
    RbNode* p = node->parent;
    gen->nodes = p;
    if (p != nullptr) {
        if (p->right == node) {
            RbNode* l = p->left;
            p->right = nullptr;
            if (l != nullptr) {
                RbNode* r = l->right;
                while (r != nullptr) {
                    l = r;
                    r = r->right;
                }
                RbNode* ll = l->left;
                gen->nodes = l;
                if (ll != nullptr) gen->nodes = ll;
            }
        } else {
            p->left = nullptr;
        }
    } else {
        gen->root = nullptr;
    }
    return node;
}

struct Value16 {
    std::uint64_t lo;
    std::uint64_t hi;
};

// _M_clone_node(x, gen): reuse or allocate a node and copy the value.
inline RbNode* CloneNode(RbNode* x, ReuseOrAlloc* gen) {
    RbNode* n = Extract(gen);
    if (n == nullptr) n = static_cast<RbNode*>(sub_140af2030(kNodeSize));
    NodeKey<Value16>(n) = NodeKey<Value16>(x);
    n->right = nullptr;
    n->left = nullptr;
    n->color = x->color;
    return n;
}

// _Rb_tree::_M_copy<false, _Reuse_or_alloc_node>(x, p, gen), value 16 bytes POD.
template <void* (*Self)(void*, void*, void*), void (*Erase)(void*)>
inline RbNode* TreeCopy(RbNode* x, RbNode* p, ReuseOrAlloc* gen) {
    RbNode* top = CloneNode(x, gen);
    top->parent = p;
    try {
        if (x->right != nullptr) top->right = static_cast<RbNode*>(Self(x->right, top, gen));
        p = top;
        x = x->left;
        while (x != nullptr) {
            RbNode* y = CloneNode(x, gen);
            p->left = y;
            y->parent = p;
            if (x->right != nullptr) y->right = static_cast<RbNode*>(Self(x->right, y, gen));
            p = y;
            x = x->left;
        }
    } catch (...) {
        Erase(top);
        throw;
    }
    return top;
}

struct InsertPos {
    RbNode* first;
    RbNode* second;
};

// _M_get_insert_unique_pos(k)
template <typename K>
inline InsertPos GetInsertUniquePos(RbTree* t, K k) {
    RbNode* x = Root(t);
    RbNode* y = &t->header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < NodeKey<K>(x);
        x = comp ? x->left : x->right;
    }
    RbNode* j = y;
    if (comp) {
        if (j == Leftmost(t)) return InsertPos{nullptr, y};
        j = static_cast<RbNode*>(sub_140aec1b0(j));
    }
    if (NodeKey<K>(j) < k) return InsertPos{nullptr, y};
    return InsertPos{j, nullptr};
}

// _M_get_insert_hint_unique_pos(hint, k)
template <typename K>
inline InsertPos GetInsertHintUniquePos(RbTree* t, RbNode* pos, K k) {
    if (pos == &t->header) {
        if (t->node_count != 0 && NodeKey<K>(Rightmost(t)) < k)
            return InsertPos{nullptr, Rightmost(t)};
        return GetInsertUniquePos<K>(t, k);
    }
    if (k < NodeKey<K>(pos)) {
        if (pos == Leftmost(t)) return InsertPos{Leftmost(t), Leftmost(t)};
        RbNode* before = static_cast<RbNode*>(sub_140aec1b0(pos));
        if (NodeKey<K>(before) < k) {
            if (before->right == nullptr) return InsertPos{nullptr, before};
            return InsertPos{pos, pos};
        }
        return GetInsertUniquePos<K>(t, k);
    }
    if (NodeKey<K>(pos) < k) {
        if (pos == Rightmost(t)) return InsertPos{nullptr, Rightmost(t)};
        RbNode* after = static_cast<RbNode*>(sub_140aec260(pos));
        if (k < NodeKey<K>(after)) {
            if (pos->right == nullptr) return InsertPos{nullptr, pos};
            return InsertPos{after, after};
        }
        return GetInsertUniquePos<K>(t, k);
    }
    return InsertPos{pos, nullptr};
}

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa9330(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// shared_ptr<X> local: release on scope exit (normal and unwind).
struct SharedPtrLocal {
    void* ptr;
    void* ctrl;
    ~SharedPtrLocal() {
        if (ctrl != nullptr) sub_1400057b0(ctrl);
    }
};
static_assert(sizeof(SharedPtrLocal) == 0x10);

}  // namespace

// ---------------------------------------------------------------------------
// _Rb_tree::operator= instantiations
void TreeAssign_140378b20(RbTree* self, const RbTree* src) {
    TreeCopyAssign<sub_140374de0, sub_14009c910>(self, src);
}
void TreeAssign_140378c90(RbTree* self, const RbTree* src) {
    TreeCopyAssign<sub_140375020, sub_1402446d0>(self, src);
}
void TreeAssign_140378e00(RbTree* self, const RbTree* src) {
    TreeCopyAssign<sub_140375610, sub_1402420a0>(self, src);
}
void TreeAssign_1403796d0(RbTree* self, const RbTree* src) {
    TreeCopyAssign<sub_140375c00, sub_140244370>(self, src);
}
void TreeAssign_140379840(RbTree* self, const RbTree* src) {
    TreeCopyAssign<sub_140375e40, sub_1402441c0>(self, src);
}
void TreeAssign_14037ab10(RbTree* self, const RbTree* src) {
    TreeCopyAssign<sub_140376080, sub_140244880>(self, src);
}

// _Rb_tree::_M_copy instantiations
RbNode* TreeCopy_14037af70(RbNode* x, RbNode* p, ReuseOrAlloc* gen) {
    return TreeCopy<sub_14037af70, sub_14009cac0>(x, p, gen);
}
RbNode* TreeCopy_14037b490(RbNode* x, RbNode* p, ReuseOrAlloc* gen) {
    return TreeCopy<sub_14037b490, sub_140244520>(x, p, gen);
}
RbNode* TreeCopy_14037b6d0(RbNode* x, RbNode* p, ReuseOrAlloc* gen) {
    return TreeCopy<sub_14037b6d0, sub_140244a30>(x, p, gen);
}

// _M_get_insert_hint_unique_pos, u64 and u32 keys
InsertPos* TreeHintPos_u64_14037ac80(InsertPos* result, RbTree* t, RbNode* hint, std::uint64_t k) {
    *result = GetInsertHintUniquePos<std::uint64_t>(t, hint, k);
    return result;
}
InsertPos* TreeHintPos_u32_14037b1b0(InsertPos* result, RbTree* t, RbNode* hint, std::uint32_t k) {
    *result = GetInsertHintUniquePos<std::uint32_t>(t, hint, k);
    return result;
}

// ---------------------------------------------------------------------------
// 0x140380e90
//
// layout: owner +0x15b90 std::function<shared_ptr<X>(unsigned)> (_M_functor),
//         +0x15ba0 _M_manager, +0x15ba8 _M_invoker;
//         +0x165c8 std::map<uint32_t, std::unique_ptr<Entry>> (_Rb_tree impl
//         starts at +0x165c0, header at +0x165c8).
// Entry (0x30 bytes): +0x00 X* ptr, +0x08 ctrl (shared_ptr), +0x10 u16 0,
//         +0x12 u8 0, +0x18 ptr+0x11d, +0x20 ptr+0x11e, +0x28 ptr+0x12c.
struct EntryRef {
    void* ptr;
    void* ctrl;
    std::uint16_t value_10;
    std::uint8_t value_12;
    std::uint8_t unknown_13[5];
    char* ptr_11d;
    char* ptr_11e;
    char* ptr_12c;
};
static_assert(offsetof(EntryRef, value_10) == 0x10);
static_assert(offsetof(EntryRef, value_12) == 0x12);
static_assert(offsetof(EntryRef, ptr_11d) == 0x18);
static_assert(offsetof(EntryRef, ptr_11e) == 0x20);
static_assert(offsetof(EntryRef, ptr_12c) == 0x28);
static_assert(sizeof(EntryRef) == 0x30);

EntryRef* GetEntry_140380e90(char* self, std::uint32_t id) {
    SharedPtrLocal sp{nullptr, nullptr};
    if (GB_FIELD(void*, self, 0x15ba0) == nullptr) {
        ThrowOutOfRange(GB_GP(const char, 0x140c30220));
    }
    std::uint32_t arg = id;
    using Invoker = void (*)(SharedPtrLocal*, void*, std::uint32_t*);
    GB_FIELD(Invoker, self, 0x15ba8)(&sp, self + 0x15b90, &arg);
    if (sp.ptr == nullptr) {
        ThrowOutOfRange(GB_GP(const char, 0x140c30220));
    }

    // std::map<uint32_t, unique_ptr<EntryRef>>::operator[](id)
    RbTree* t = reinterpret_cast<RbTree*>(self + 0x165c0);
    RbNode* header = &t->header;
    RbNode* x = Root(t);
    RbNode* it = header;
    while (x != nullptr) {
        if (NodeKey<std::uint32_t>(x) < id) {
            x = x->right;
        } else {
            it = x;
            x = x->left;
        }
    }
    if (it == header || id < NodeKey<std::uint32_t>(it)) {
        RbNode* z = static_cast<RbNode*>(sub_140af2030(kNodeSize));
        NodeKey<std::uint32_t>(z) = id;
        GB_FIELD(EntryRef*, z, 0x28) = nullptr;
        InsertPos res = GetInsertHintUniquePos<std::uint32_t>(t, it, id);
        if (res.second != nullptr) {
            bool insert_left = res.first != nullptr || res.second == header ||
                               id < NodeKey<std::uint32_t>(res.second);
            sub_140aecde0(insert_left, z, res.second, header);
            ++t->node_count;
            it = z;
        } else {
            sub_140af1ff0(z, kNodeSize);
            it = res.first;
        }
    }

    EntryRef*& slot = GB_FIELD(EntryRef*, it, 0x28);
    EntryRef* old = slot;
    if (old != nullptr && old->ptr == sp.ptr) return slot;

    EntryRef* e = static_cast<EntryRef*>(sub_140af2030(sizeof(EntryRef)));
    char* p = static_cast<char*>(sp.ptr);
    e->value_10 = 0;
    e->value_12 = 0;
    e->ptr = sp.ptr;
    e->ctrl = sp.ctrl;
    e->ptr_11d = p + 0x11d;
    e->ptr_11e = p + 0x11e;
    e->ptr_12c = p + 0x12c;
    sp.ptr = nullptr;
    sp.ctrl = nullptr;
    slot = e;
    if (old == nullptr) return e;
    if (old->ctrl != nullptr) sub_1400057b0(old->ctrl);
    sub_140af1ff0(old, sizeof(EntryRef));
    return slot;
}

// ---------------------------------------------------------------------------
// std::function _M_invoke thunks for lambdas capturing the owner pointer.
inline char* OwnerOf(void* functor) { return *static_cast<char**>(functor); }

std::uint32_t Invoke_EntryByte_bb_140381280(void* functor, std::uint32_t* id) {
    EntryRef* e = static_cast<EntryRef*>(sub_140380e90(OwnerOf(functor), *id));
    return GB_FIELD(std::uint8_t, e->ptr, 0xbb);
}

void* Invoke_EntryPlus10_1403812a0(void* functor, std::uint32_t* id) {
    return reinterpret_cast<char*>(sub_140380e90(OwnerOf(functor), *id)) + 0x10;
}

std::uint32_t Invoke_EntryDword_a8_1403812c0(void* functor, std::uint32_t* id) {
    EntryRef* e = static_cast<EntryRef*>(sub_140380e90(OwnerOf(functor), *id));
    return GB_FIELD(std::uint32_t, e->ptr, 0xa8);
}

std::uint32_t Invoke_EntryDwordAt_1403812e0(void* functor, std::uint32_t* id, std::uint32_t* index) {
    std::uint32_t i = *index;
    EntryRef* e = static_cast<EntryRef*>(sub_140380e90(OwnerOf(functor), *id));
    char* base = static_cast<char*>(e->ptr);
    if (i > 0x14fc) ThrowOutOfRange(GB_GP(const char, 0x140c30242));
    return GB_FIELD(std::uint32_t, base, static_cast<std::uint64_t>(i));
}

std::uint32_t Invoke_EntryByteAt_140381350(void* functor, std::uint32_t* id, std::uint32_t* index) {
    std::uint32_t i = *index;
    EntryRef* e = static_cast<EntryRef*>(sub_140380e90(OwnerOf(functor), *id));
    char* base = static_cast<char*>(e->ptr);
    if (i > 0x14ff) {
        // std::array<uint8_t, 0x1500>::at
        sub_140b99ad0(GB_GP(const char, 0x140c30260), static_cast<std::uint64_t>(i),
                      static_cast<std::uint64_t>(0x1500));
    }
    return GB_FIELD(std::uint8_t, base, static_cast<std::uint64_t>(i));
}

std::uint64_t Invoke_Owner15aa8_140381480(void* functor) {
    return GB_FIELD(std::uint64_t, OwnerOf(functor), 0x15aa8);
}

std::uint64_t Invoke_Owner708_140381690(void* functor) {
    return GB_FIELD(std::uint64_t, OwnerOf(functor), 0x708);
}

// Singleton getter: lazily constructs a 0x115f0-byte object.
void** Singleton_140381390() {
    void** g = GB_G(void**, 0x140d04b70);
    if (*g != nullptr) return g;
    struct DeleteGuard {
        void* p;
        ~DeleteGuard() {
            if (p != nullptr) sub_140af1ff0(p, 0x115f0);
        }
    } guard{sub_140af2030(0x115f0)};
    void* obj = guard.p;
    sub_1400111d0(obj);
    guard.p = nullptr;
    g = GB_G(void**, 0x140d04b70);
    *g = obj;
    return g;
}

// ---------------------------------------------------------------------------
// std::function _M_manager for locally stored one-pointer functors:
// op 0 __get_type_info, 1 __get_functor_ptr, 2 __clone_functor, 3 destroy.
namespace {
inline std::uint32_t ManagerPtrFunctor(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// Same for empty (capture-less) functors: clone and destroy do nothing.
inline std::uint32_t ManagerEmptyFunctor(void** dest, void* src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}
}  // namespace

std::uint32_t Manager_140381400(void** d, void** s, std::int32_t op) {
    return ManagerPtrFunctor(d, s, op, GB_G(void*, 0x140d07790));
}
std::uint32_t Manager_140381440(void** d, void** s, std::int32_t op) {
    return ManagerPtrFunctor(d, s, op, GB_G(void*, 0x140d07780));
}
std::uint32_t Manager_140381490(void** d, void** s, std::int32_t op) {
    return ManagerPtrFunctor(d, s, op, GB_GP(char, 0x140c33748));
}
std::uint32_t Manager_1403814d0(void** d, void** s, std::int32_t op) {
    return ManagerPtrFunctor(d, s, op, GB_GP(char, 0x140c33738));
}
std::uint32_t Manager_140381510(void** d, void** s, std::int32_t op) {
    return ManagerPtrFunctor(d, s, op, GB_GP(char, 0x140c33728));
}
std::uint32_t Manager_140381550(void** d, void** s, std::int32_t op) {
    return ManagerPtrFunctor(d, s, op, GB_G(void*, 0x140d07770));
}
std::uint32_t Manager_140381590(void** d, void** s, std::int32_t op) {
    return ManagerPtrFunctor(d, s, op, GB_GP(char, 0x140c33718));
}
std::uint32_t Manager_1403815d0(void** d, void** s, std::int32_t op) {
    return ManagerPtrFunctor(d, s, op, GB_G(void*, 0x140d076b0));
}
std::uint32_t Manager_140381610(void** d, void** s, std::int32_t op) {
    return ManagerPtrFunctor(d, s, op, GB_G(void*, 0x140d076a0));
}
std::uint32_t Manager_140381650(void** d, void** s, std::int32_t op) {
    return ManagerPtrFunctor(d, s, op, GB_G(void*, 0x140d07690));
}
// NativeWorldParticles::NativeWorldParticles(...)::{lambda(int,int)#1}
std::uint32_t Manager_1403816a0(void** d, void* s, std::int32_t op) {
    return ManagerEmptyFunctor(d, s, op, GB_GP(char, 0x140c334b0));
}
// NativeWorldParticles::NativeWorldParticles(...)::{lambda(int)#1}
std::uint32_t Manager_1403816d0(void** d, void* s, std::int32_t op) {
    return ManagerEmptyFunctor(d, s, op, GB_GP(char, 0x140c334c0));
}
// NativeWorldParticles::NativeWorldParticles(...)::{lambda()#7}
std::uint32_t Manager_140381700(void** d, void* s, std::int32_t op) {
    return ManagerEmptyFunctor(d, s, op, GB_GP(char, 0x140c334d0));
}


// ===========================================================================
// Second pass: std::function wiring / member-wise copy routines.
//
// libstdc++ std::function (GCC __cxx11): +0x00 _M_functor (16 bytes),
// +0x10 _M_manager, +0x18 _M_invoker.  Manager ops: 2 __clone_functor,
// 3 __destroy_functor.  The original inlines
//   f = g;              ->  function(g).swap(f)             (FnCopyAssign)
//   f = std::move(g);   ->  function(std::move(g)).swap(f)  (FnMoveAssign)
//   f = lambda;         ->  function(lambda).swap(f)        (FnSetLambda)
// and destroys the temporary right after the swap.  Where GCC speculatively
// devirtualised the temporary's destructor, the destroy call is skipped when
// the old manager equals a known no-op manager; that comparison is kept
// (`skip`).  The temporary is an RAII object, which gives the same unwind
// behaviour as the original landing pads (a clone that throws leaves the
// temporary with a null manager, so nothing is destroyed).  Managers and
// invokers stored into functions are the ORIGINAL entry addresses (the
// original loads them from .rdata slots / lea), so manager comparisons made
// elsewhere keep working.
namespace {

using FnManager = bool (*)(void* dest, const void* src, std::int32_t op);

struct StdFunction {
    std::uint64_t functor[2];
    FnManager manager;
    void* invoker;
};
static_assert(offsetof(StdFunction, manager) == 0x10);
static_assert(offsetof(StdFunction, invoker) == 0x18);
static_assert(sizeof(StdFunction) == 0x20);

#define ORIG_FN(VA) reinterpret_cast<FnManager>(GB_GP(char, VA))
#define ORIG_INV(VA) static_cast<void*>(GB_GP(char, VA))

struct FnTemp {
    StdFunction f;
    FnManager skip;
    ~FnTemp() {
        if (f.manager != nullptr && f.manager != skip) f.manager(&f, &f, 3);
    }
};

inline void FnSwap(StdFunction* dst, StdFunction* t) {
    StdFunction old = *dst;
    *dst = *t;
    *t = old;
}

inline void FnCopyAssign(StdFunction* dst, const StdFunction* src, FnManager skip) {
    FnTemp t{{{0, 0}, nullptr, nullptr}, skip};
    if (src->manager != nullptr) {
        src->manager(&t.f, src, 2);
        t.f.manager = src->manager;
        t.f.invoker = src->invoker;
    }
    FnSwap(dst, &t.f);
}

inline void FnMoveAssign(StdFunction* dst, StdFunction* src, FnManager skip) {
    FnTemp t{{{0, 0}, nullptr, src->invoker}, skip};
    if (src->manager != nullptr) {
        t.f.functor[0] = src->functor[0];
        t.f.functor[1] = src->functor[1];
        t.f.manager = src->manager;
        src->manager = nullptr;
        src->invoker = nullptr;
    }
    FnSwap(dst, &t.f);
}

inline void FnSetLambda(StdFunction* dst, std::uint64_t cap0, FnManager mgr, void* inv,
                        FnManager skip) {
    FnTemp t{{{cap0, 0}, mgr, inv}, skip};
    FnSwap(dst, &t.f);
}

inline StdFunction* FnAt(void* base, std::uint64_t off) {
    return reinterpret_cast<StdFunction*>(static_cast<char*>(base) + off);
}
inline RbTree* TreeAt(void* base, std::uint64_t off) {
    return reinterpret_cast<RbTree*>(static_cast<char*>(base) + off);
}
inline std::uint64_t Addr(const void* p) { return reinterpret_cast<std::uint64_t>(p); }

// _Rb_tree::operator=(const _Rb_tree&) as inlined into the routines below:
// identical to TreeCopyAssign except that ~_Reuse_or_alloc_node calls the
// out-of-line _M_erase(_M_root) once.
template <void* (*Copy)(void*, void*, void*), void (*Erase)(void*)>
inline void TreeCopyAssignErase(RbTree* self, const RbTree* src) {
    if (self == src) return;
    struct Roan {
        ReuseOrAlloc g;
        ~Roan() {
            if (g.root != nullptr) Erase(g.root);
        }
    } roan;
    RbNode* header = &self->header;
    roan.g.root = Root(self);
    roan.g.nodes = Rightmost(self);
    if (roan.g.root != nullptr) {
        RbNode* l = roan.g.nodes->left;
        roan.g.root->parent = nullptr;
        if (l != nullptr) roan.g.nodes = l;
    } else {
        roan.g.nodes = nullptr;
    }
    Root(self) = nullptr;
    Leftmost(self) = header;
    Rightmost(self) = header;
    self->node_count = 0;
    RbNode* src_root = const_cast<RbTree*>(src)->header.parent;
    if (src_root != nullptr) {
        RbNode* r = static_cast<RbNode*>(Copy(src_root, header, &roan.g));
        RbNode* m = r;
        RbNode* n;
        do {
            n = m;
            m = m->left;
        } while (m != nullptr);
        Leftmost(self) = n;
        m = r;
        do {
            n = m;
            m = m->right;
        } while (m != nullptr);
        Rightmost(self) = n;
        Root(self) = r;
        self->node_count = src->node_count;
    }
}

// Block of 8 std::function returned by 0x14035c6e0 (destroyed by 0x140191460).
struct FnBlock8 {
    StdFunction f[8];
};
static_assert(sizeof(FnBlock8) == 0x100);

}  // namespace

// ---------------------------------------------------------------------------
// 0x140377a20: fills the 0x2d8-byte callback object `obj` (and the ctx block
// `ctx`: +0x00 ptr, +0x08/+0x28/+0x48 std::function) from the owner.
void* WireCallbacks_140377a20(char* owner, char* obj, void* arg3, char* ctx) {
    FnCopyAssign(FnAt(obj, 0x00), FnAt(owner, 0x15b70), nullptr);
    FnSetLambda(FnAt(obj, 0x20), Addr(owner), ORIG_FN(0x1403814d0), ORIG_INV(0x140381ef0), nullptr);
    FnCopyAssign(FnAt(obj, 0x40), FnAt(owner, 0x15b50), nullptr);
    FnCopyAssign(FnAt(obj, 0x60), FnAt(owner, 0x15cb8), ORIG_FN(0x14038b600));
    FnCopyAssign(FnAt(obj, 0x1e0), FnAt(owner, 0x15b30), nullptr);
    FnSetLambda(FnAt(obj, 0x200), Addr(owner), ORIG_FN(0x140381510), ORIG_INV(0x140381f20), nullptr);
    sub_1403327a0(obj + 0x240, owner + 0xa0);
    sub_1403327a0(obj + 0x260, owner + 0xc0);
    FnCopyAssign(FnAt(obj, 0x80), FnAt(owner, 0xd2d0), nullptr);
    FnCopyAssign(FnAt(obj, 0xa0), FnAt(owner, 0xd2f0), nullptr);
    FnCopyAssign(FnAt(obj, 0xc0), FnAt(owner, 0xd310), nullptr);
    FnCopyAssign(FnAt(obj, 0xe0), FnAt(owner, 0xd330), nullptr);
    sub_140159020(obj + 0x100, owner + 0xd350);
    FnCopyAssign(FnAt(obj, 0x120), FnAt(owner, 0xd370), nullptr);
    FnCopyAssign(FnAt(obj, 0x140), FnAt(owner, 0xd390), nullptr);
    FnCopyAssign(FnAt(obj, 0x160), FnAt(owner, 0xd3b0), nullptr);
    sub_14035dab0(obj + 0x180, owner + 0xd3d0);
    sub_140360940(obj + 0x1a0, owner + 0xd3f0);
    FnCopyAssign(FnAt(obj, 0x1c0), FnAt(owner, 0xd410), nullptr);
    {
        FnTemp t{{{Addr(owner), 0}, ORIG_FN(0x140381550), ORIG_INV(0x140381c60)},
                 ORIG_FN(0x140381550)};
        GB_FIELD(void*, obj, 0x2a8) = arg3;
        GB_FIELD(char*, obj, 0x2a0) = GB_FIELD(char*, owner, 0x15a90) + 0x20;
        FnSwap(FnAt(obj, 0x2b0), &t.f);
    }
    FnSetLambda(FnAt(obj, 0x280), Addr(owner), ORIG_FN(0x140381590), ORIG_INV(0x140381fb0), nullptr);
    FnCopyAssign(FnAt(ctx, 0x08), FnAt(obj, 0x20), nullptr);
    sub_14035dab0(ctx + 0x28, owner + 0xe0);
    void* r = sub_140360940(ctx + 0x48, owner + 0x100);
    GB_FIELD(char*, obj, 0x2d0) = ctx;
    return r;
}

// ---------------------------------------------------------------------------
// 0x140378640: builds the callback object, then hands it to the native pet
// renderer.
struct PetRenderCtx {
    char* ptr;
    StdFunction f[3];
};
static_assert(offsetof(PetRenderCtx, f) == 0x08);
static_assert(sizeof(PetRenderCtx) == 0x68);

void* RenderPet_140378640(char* self, std::uint32_t id, float value) {
    alignas(16) std::uint8_t obj[0x2d8] = {};
    PetRenderCtx ctx{};
    ctx.ptr = GB_FIELD(char*, self, 0x15a90) + 0x20;

    // Unwind: ~ctx (0x140b7eb20), ~obj (0x140377790).
    struct Cleanup {
        PetRenderCtx* ctx;
        void* obj;
        bool armed;
        ~Cleanup() {
            if (armed) {
                sub_140b7eb20(ctx);
                sub_140377790(obj);
            }
        }
    } cleanup{&ctx, obj, true};

    sub_140377a20(self, obj, self, &ctx);
    char* res = GB_FIELD(char*, self, 0x15a90);
    if (GB_FIELD(std::uint64_t, res, 0x128) !=
        GB_FIELD(std::uint64_t, GB_FIELD(char*, res, 0x120), 0x8)) {
        void* ex = sub_140af2120(16);
        ExFreeGuard g{ex};
        sub_140abd5c0(ex, GB_GP(const char, 0x140c300d8));  // "avatar resource metadata owner replaced"
        g.p = nullptr;
        sub_140af2760(ex, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
    }
    char* r = static_cast<char*>(sub_1407cda80(res + 0x20));
    if (GB_FIELD(std::uint8_t, r, 0x20) == 0) {
        void* ex = sub_140af2120(16);
        sub_140aa5ba0(ex, GB_GP(const char, 0x140c30200));  // "native pet renderer unavailable"
        sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    char* ctl = GB_FIELD(char*, self, 0x15a98);
    sub_1407ce4b0(r + 0x24, GB_FIELD(void*, GB_FIELD(char*, ctl, 0x1478), 0x88),
                  GB_FIELD(void*, ctl, 0x1470), id, value, obj);
    sub_1407908c0(GB_FIELD(void*, self, 0x15a98));

    cleanup.armed = false;
    for (int i = 2; i >= 0; --i) {
        if (ctx.f[i].manager != nullptr) ctx.f[i].manager(&ctx.f[i], &ctx.f[i], 3);
    }
    return sub_140377790(obj);
}

// ---------------------------------------------------------------------------
// 0x140378f70
void Wire_140378f70(char* owner, char* dst) {
    sub_1403754a0(dst + 0x620, owner + 0x15da8);
    sub_140370670(dst + 0x2f8, owner + 0x15dd8);
    sub_140378c90(dst + 0x458, owner + 0x15f38);
    FnCopyAssign(FnAt(dst, 0x488), FnAt(owner, 0x15f68), ORIG_FN(0x140373f80));
    sub_140378e00(dst + 0x4a8, owner + 0x15f88);
    FnCopyAssign(FnAt(dst, 0x4d8), FnAt(owner, 0x15fb8), nullptr);
    GB_FIELD(std::uint64_t, dst, 0x4f8) = GB_FIELD(std::uint64_t, owner, 0x15fd8);
    FnBlock8 block;
    sub_14035c6e0(&block, GB_FIELD(char*, owner, 0x15a90) + 0x240);
    for (int i = 0; i < 8; ++i) {
        FnManager skip = nullptr;
        if (i == 6) skip = ORIG_FN(0x140366f50);
        if (i == 7) skip = ORIG_FN(0x140366f90);
        FnMoveAssign(FnAt(dst, 0x500 + 0x20 * i), &block.f[i], skip);
    }
    sub_140191460(&block);
    FnSetLambda(FnAt(dst, 0x600), Addr(owner), ORIG_FN(0x140374350), ORIG_INV(0x1403748a0), nullptr);
    FnSetLambda(FnAt(dst, 0x680), GB_FIELD(std::uint64_t, owner, 0x15a90), ORIG_FN(0x1403815d0),
                ORIG_INV(0x140382090), ORIG_FN(0x1403815d0));
}

// ---------------------------------------------------------------------------
// 0x1403799b0
void Wire_1403799b0(char* owner, char* dst) {
    FnSetLambda(FnAt(dst, 0x630), Addr(owner), ORIG_FN(0x140374390), ORIG_INV(0x140374980),
                ORIG_FN(0x140374390));
    sub_140379840(dst + 0x650, owner + 0x2c8);
    sub_140374520(owner, dst + 0x420);
    FnSetLambda(FnAt(dst, 0x9c8), GB_FIELD(std::uint64_t, owner, 0x15a90), ORIG_FN(0x1403815d0),
                ORIG_INV(0x140382090), ORIG_FN(0x1403815d0));
    FnCopyAssign(FnAt(dst, 0xcd0), FnAt(owner, 0x15f68), ORIG_FN(0x140373f80));
    FnCopyAssign(FnAt(dst, 0xd20), FnAt(owner, 0x15fb8), nullptr);
    FnSetLambda(FnAt(dst, 0xd40), Addr(owner), ORIG_FN(0x1403743d0), ORIG_INV(0x140373e80), nullptr);
    FnCopyAssign(FnAt(dst, 0xda0), FnAt(owner, 0x15cd8), nullptr);
    FnCopyAssign(FnAt(dst, 0xdc0), FnAt(owner, 0x15cf8), nullptr);
    sub_140376500(dst + 0xf68, owner + 0x15d18);
    FnCopyAssign(FnAt(dst, 0xf48), FnAt(owner, 0x15d48), ORIG_FN(0x1407fcd80));
    StdFunction* f = FnAt(dst, 0xf48);
    if (f->manager == nullptr) {
        // still empty: the default lambda is stored directly (the empty old
        // value needs no destruction)
        f->functor[0] = Addr(owner);
        f->functor[1] = 0;
        f->manager = ORIG_FN(0x140374410);
        f->invoker = ORIG_INV(0x140374d20);
    }
}

// ---------------------------------------------------------------------------
// 0x140379fc0
void* Wire_140379fc0(char* owner, char* dst) {
    FnSetLambda(FnAt(dst, 0x22d0), 0, ORIG_FN(0x140373e90), ORIG_INV(0x140374450), nullptr);
    FnCopyAssign(FnAt(dst, 0x2350), FnAt(owner, 0x15f68), ORIG_FN(0x140373f80));
    sub_140372900(dst + 0x5f0, owner + 0x15fe0);
    FnSetLambda(FnAt(dst, 0x9c8), GB_FIELD(std::uint64_t, owner, 0x15a90), ORIG_FN(0x1403815d0),
                ORIG_INV(0x140382090), ORIG_FN(0x1403815d0));
    sub_140374520(owner, dst + 0xd00);
    FnSetLambda(FnAt(dst, 0x1258), GB_FIELD(std::uint64_t, owner, 0x15a90), ORIG_FN(0x1403815d0),
                ORIG_INV(0x140382090), ORIG_FN(0x1403815d0));
    sub_1403799b0(owner, dst + 0x1298);
    sub_140378f70(owner, dst + 0x2370);
    sub_140378f70(owner, dst + 0x2a30);
    sub_140374520(owner, dst + 0x33e8);
    sub_1403754a0(dst + 0x3858, owner + 0x15da8);
    {
        FnBlock8 block;
        sub_14035c6e0(&block, GB_FIELD(char*, owner, 0x15a90) + 0x240);
        sub_140360370(dst + 0x3758, &block);
        sub_140191460(&block);
    }
    FnSetLambda(FnAt(dst, 0x3888), Addr(owner), ORIG_FN(0x1403744a0), ORIG_INV(0x140376e50), nullptr);
    sub_140370670(dst + 0x3bc0, owner + 0x15dd8);
    sub_140378c90(dst + 0x3d20, owner + 0x15f38);
    FnCopyAssign(FnAt(dst, 0x3d50), FnAt(owner, 0x15f68), ORIG_FN(0x140373f80));
    sub_140378e00(dst + 0x3d70, owner + 0x15f88);
    FnCopyAssign(FnAt(dst, 0x3da0), FnAt(owner, 0x15fb8), nullptr);
    GB_FIELD(std::uint64_t, dst, 0x3dc0) = GB_FIELD(std::uint64_t, owner, 0x15fd8);
    sub_140370670(dst + 0x3dc8, owner + 0x15dd8);
    sub_140378c90(dst + 0x3f28, owner + 0x15f38);
    FnCopyAssign(FnAt(dst, 0x3f58), FnAt(owner, 0x15f68), ORIG_FN(0x140373f80));
    sub_140378e00(dst + 0x3f78, owner + 0x15f88);
    FnCopyAssign(FnAt(dst, 0x3fa8), FnAt(owner, 0x15fb8), nullptr);
    GB_FIELD(std::uint64_t, dst, 0x3fc8) = GB_FIELD(std::uint64_t, owner, 0x15fd8);
    {
        FnBlock8 block;
        sub_14035c6e0(&block, GB_FIELD(char*, owner, 0x15a90) + 0x240);
        sub_140360370(dst + 0x3fd0, &block);
        sub_140191460(&block);
    }
    FnCopyAssign(FnAt(dst, 0x40d0), FnAt(owner, 0x15c00), nullptr);
    TreeCopyAssignErase<sub_140376670, sub_140241d40>(TreeAt(dst, 0x40f0), TreeAt(owner, 0x15c20));
    TreeCopyAssignErase<sub_1403768d0, sub_140241ef0>(TreeAt(dst, 0x4120), TreeAt(owner, 0x15c50));
    sub_140378e00(dst + 0x4150, owner + 0x15c80);
    GB_FIELD(std::uint64_t, dst, 0x4180) = GB_FIELD(std::uint64_t, owner, 0x15cb0);
    return sub_1403754a0(dst + 0x4188, owner + 0x15da8);  // tail call in the original
}

// ---------------------------------------------------------------------------
// 0x14037b910: member-wise copy assignment (self = src, same layout).
void CopyAssign_14037b910(char* self, char* src) {
    sub_140372740(self + 0x0, src + 0x0);
    sub_140372740(self + 0x2f8, src + 0x2f8);
    sub_140372900(self + 0x5f0, src + 0x5f0);
    sub_14037ab10(self + 0x998, src + 0x998);
    FnCopyAssign(FnAt(self, 0x9c8), FnAt(src, 0x9c8), ORIG_FN(0x1403815d0));
    FnCopyAssign(FnAt(self, 0x9e8), FnAt(src, 0x9e8), nullptr);
    sub_140372740(self + 0xa08, src + 0xa08);
    sub_140370670(self + 0xd00, src + 0xd00);
    sub_140159020(self + 0xe60, src + 0xe60);
    sub_140159020(self + 0xe80, src + 0xe80);
    TreeCopyAssignErase<sub_14037b6d0, sub_140244a30>(TreeAt(self, 0xea0), TreeAt(src, 0xea0));
    FnCopyAssign(FnAt(self, 0xed0), FnAt(src, 0xed0), ORIG_FN(0x140381650));
    FnCopyAssign(FnAt(self, 0xef0), FnAt(src, 0xef0), nullptr);
    FnCopyAssign(FnAt(self, 0xf10), FnAt(src, 0xf10), nullptr);
    sub_140372740(self + 0xf30, src + 0xf30);
    sub_14037ab10(self + 0x1228, src + 0x1228);
    FnCopyAssign(FnAt(self, 0x1258), FnAt(src, 0x1258), ORIG_FN(0x1403815d0));
    FnCopyAssign(FnAt(self, 0x1278), FnAt(src, 0x1278), nullptr);
    sub_140372740(self + 0x1298, src + 0x1298);
    sub_1403720a0(self + 0x1590, src + 0x1590);
    sub_140370670(self + 0x16b8, src + 0x16b8);
    sub_140159020(self + 0x1818, src + 0x1818);
    sub_140159020(self + 0x1838, src + 0x1838);
    TreeCopyAssignErase<sub_14037b6d0, sub_140244a30>(TreeAt(self, 0x1858), TreeAt(src, 0x1858));
    FnCopyAssign(FnAt(self, 0x1888), FnAt(src, 0x1888), ORIG_FN(0x140381650));
    FnCopyAssign(FnAt(self, 0x18a8), FnAt(src, 0x18a8), nullptr);
    FnCopyAssign(FnAt(self, 0x18c8), FnAt(src, 0x18c8), ORIG_FN(0x140374390));
    sub_140379840(self + 0x18e8, src + 0x18e8);
    FnCopyAssign(FnAt(self, 0x1918), FnAt(src, 0x1918), nullptr);
    sub_140372740(self + 0x1938, src + 0x1938);
    sub_14037ab10(self + 0x1c30, src + 0x1c30);
    FnCopyAssign(FnAt(self, 0x1c60), FnAt(src, 0x1c60), ORIG_FN(0x1403815d0));
    FnCopyAssign(FnAt(self, 0x1c80), FnAt(src, 0x1c80), nullptr);
    FnCopyAssign(FnAt(self, 0x1ca0), FnAt(src, 0x1ca0), nullptr);
    FnCopyAssign(FnAt(self, 0x1cc0), FnAt(src, 0x1cc0), nullptr);
    sub_1403720a0(self + 0x1ce0, src + 0x1ce0);
    sub_140370670(self + 0x1e08, src + 0x1e08);
    sub_140239b70(self + 0x1f68, src + 0x1f68);
    sub_140378e00(self + 0x1f88, src + 0x1f88);
    FnCopyAssign(FnAt(self, 0x1fb8), FnAt(src, 0x1fb8), nullptr);
    FnCopyAssign(FnAt(self, 0x1fd8), FnAt(src, 0x1fd8), nullptr);
    FnCopyAssign(FnAt(self, 0x1ff8), FnAt(src, 0x1ff8), nullptr);
    FnCopyAssign(FnAt(self, 0x2018), FnAt(src, 0x2018), nullptr);
    FnCopyAssign(FnAt(self, 0x2038), FnAt(src, 0x2038), nullptr);
    FnCopyAssign(FnAt(self, 0x2058), FnAt(src, 0x2058), nullptr);
    sub_1403720a0(self + 0x2078, src + 0x2078);
    FnCopyAssign(FnAt(self, 0x21a0), FnAt(src, 0x21a0), nullptr);
    FnCopyAssign(FnAt(self, 0x21c0), FnAt(src, 0x21c0), nullptr);
    FnCopyAssign(FnAt(self, 0x21e0), FnAt(src, 0x21e0), ORIG_FN(0x1407fcd80));
    sub_140376500(self + 0x2200, src + 0x2200);
    FnCopyAssign(FnAt(self, 0x2230), FnAt(src, 0x2230), nullptr);
    FnCopyAssign(FnAt(self, 0x2250), FnAt(src, 0x2250), nullptr);
    FnCopyAssign(FnAt(self, 0x2270), FnAt(src, 0x2270), nullptr);
    FnCopyAssign(FnAt(self, 0x2290), FnAt(src, 0x2290), nullptr);
    FnCopyAssign(FnAt(self, 0x22b0), FnAt(src, 0x22b0), nullptr);
    sub_1403327a0(self + 0x22d0, src + 0x22d0);
    FnCopyAssign(FnAt(self, 0x22f0), FnAt(src, 0x22f0), nullptr);
    FnCopyAssign(FnAt(self, 0x2310), FnAt(src, 0x2310), nullptr);
    FnCopyAssign(FnAt(self, 0x2330), FnAt(src, 0x2330), nullptr);
}


// ---------------------------------------------------------------------------
// 0x14037d6d0: constructor of the owner object (`self`, > 0x165f0 bytes).
// Base/first member is built by 0x14036bd80; members +0x15ab0.. are
// move-constructed from the config block a8 or default-initialised (all of
// that is nothrow in the original: no call site before the first
// copy-assignment has an LSDA entry), then the body wires the std::function
// callbacks.  Every throwing call site of the body unwinds through one landing
// pad that destroys the members in reverse order and finally the base
// (0x1401b6c20) - reproduced by OwnerCtorCleanup.  Temporaries live at
// [rsp+0x80] in the original and are destroyed before that cleanup, which the
// FnTemp scopes reproduce.
namespace {

#define Q(B, OFF) GB_FIELD(std::uint64_t, B, OFF)
#define D(B, OFF) GB_FIELD(std::uint32_t, B, OFF)
inline std::uint64_t U(const void* p) { return reinterpret_cast<std::uint64_t>(p); }
inline std::uint64_t U(std::uint64_t v) { return v; }
inline void Zero16(char* b, std::uint64_t off) {
    Q(b, off) = 0;
    Q(b, off + 8) = 0;
}

// std::function move constructor (libstdc++): invoker copied unconditionally.
inline void FnMoveConstruct(StdFunction* dst, StdFunction* src) {
    dst->functor[0] = 0;
    dst->functor[1] = 0;
    dst->manager = nullptr;
    dst->invoker = src->invoker;
    FnManager m = src->manager;
    if (m != nullptr) {
        std::uint64_t f0 = src->functor[0];
        std::uint64_t f1 = src->functor[1];
        dst->manager = m;
        src->manager = nullptr;
        src->invoker = nullptr;
        dst->functor[0] = f0;
        dst->functor[1] = f1;
    }
}

// _Rb_tree move constructor (_Rb_tree_header(_Rb_tree_header&&)); the empty
// comparator at +0 is not touched.
inline void TreeMoveConstruct(RbTree* dst, RbTree* src) {
    RbNode* root = src->header.parent;
    RbNode* hdr = &dst->header;
    if (root != nullptr) {
        dst->header.color = src->header.color;
        dst->header.parent = root;
        dst->header.left = src->header.left;
        dst->header.right = src->header.right;
        root->parent = hdr;
        dst->node_count = src->node_count;
        src->header.parent = nullptr;
        src->header.left = &src->header;
        src->header.right = &src->header;
        src->node_count = 0;
    } else {
        dst->header.color = 0;
        dst->header.parent = nullptr;
        dst->header.left = hdr;
        dst->header.right = hdr;
        dst->node_count = 0;
    }
}

// Inline `_M_erase(_M_begin())` of a 0x30-node tree whose root is given.
inline void EraseTreeRoot(RbNode* x, void (*erase)(void*)) {
    while (x != nullptr) {
        erase(x->right);
        RbNode* y = x->left;
        sub_140af1ff0(x, kNodeSize);
        x = y;
    }
}

inline void FnDestroy(char* self, std::uint64_t off) {
    StdFunction* f = FnAt(self, off);
    if (f->manager != nullptr) f->manager(f, f, 3);
}

// Landing pad 0x1403808d6: members in reverse order, then the base.
struct OwnerCtorCleanup {
    char* self;
    bool armed;
    ~OwnerCtorCleanup() {
        if (!armed) return;
        sub_140249520(GB_FIELD(void*, self, 0x165d0));
        FnDestroy(self, 0x165a0);
        sub_1401b6a30(self + 0x16388);
        sub_1401b51f0(self + 0x15fe0);
        FnDestroy(self, 0x15fb8);
        EraseTreeRoot(GB_FIELD(RbNode*, self, 0x15f98), sub_1402420a0);
        FnDestroy(self, 0x15f68);
        EraseTreeRoot(GB_FIELD(RbNode*, self, 0x15f48), sub_1402446d0);
        FnDestroy(self, 0x15f18);
        FnDestroy(self, 0x15ef8);
        FnDestroy(self, 0x15ed8);
        EraseTreeRoot(GB_FIELD(RbNode*, self, 0x15eb8), sub_14009cac0);
        FnDestroy(self, 0x15e88);
        EraseTreeRoot(GB_FIELD(RbNode*, self, 0x15e68), sub_14009c910);
        FnDestroy(self, 0x15e38);
        FnDestroy(self, 0x15e18);
        FnDestroy(self, 0x15df8);
        FnDestroy(self, 0x15dd8);
        sub_140244be0(GB_FIELD(void*, self, 0x15db8));
        FnDestroy(self, 0x15d88);
        sub_1401b4ba0(self + 0x15ab0);
        sub_1401b6c20(self);
    }
};

// for (node : map<u64,u64> at +0x15da8) dst[node.key] = node.value, where
// dst is a map<u64, X> whose insertion is done out of line by `emplace`
// (_M_emplace_hint_unique(hint, piecewise_construct, {key}, {})).
// kind 0: emplace(map, hint, &keyptr) with keyptr = &node.key  (0x1403749f0)
// kind 1: emplace(map, hint, &keyptr) with keyptr = &copy_of_key (0x140363590)
template <int Kind>
inline void CopyMapEntries(char* self, std::uint64_t dst_tree,
                           void* (*emplace)(void* map, void* hint, void* keyref)) {
    RbNode* end = reinterpret_cast<RbNode*>(self + 0x15db0);
    RbNode* hdr = reinterpret_cast<RbNode*>(self + dst_tree + 8);
    for (RbNode* it = GB_FIELD(RbNode*, self, 0x15dc0); it != end;
         it = static_cast<RbNode*>(sub_140aec260(it))) {
        std::uint64_t key = NodeKey<std::uint64_t>(it);
        std::uint64_t value = GB_FIELD(std::uint64_t, it, 0x28);
        std::uint64_t key_copy = key;
        RbNode* x = hdr->parent;
        RbNode* pos = hdr;
        if (x != nullptr) {
            while (x != nullptr) {
                if (NodeKey<std::uint64_t>(x) < key) {
                    x = x->right;
                } else {
                    pos = x;
                    x = x->left;
                }
            }
            if (pos != hdr && !(key < NodeKey<std::uint64_t>(pos))) {
                GB_FIELD(std::uint64_t, pos, 0x28) = value;
                continue;
            }
        }
        if (Kind == 0) {
            std::uint64_t* keyptr = &NodeKey<std::uint64_t>(it);
            pos = static_cast<RbNode*>(emplace(self + dst_tree, pos, &keyptr));
        } else {
            std::uint64_t* keyptr = &key_copy;
            pos = static_cast<RbNode*>(emplace(self + dst_tree, pos, &keyptr));
        }
        GB_FIELD(std::uint64_t, pos, 0x28) = value;
    }
}

}  // namespace

void ConstructOwner_14037d6d0(char* self, void* a2, void* a3, std::uint64_t a4, void* a5,
                              std::uint64_t a6, char* a7, char* a8) {
    sub_14036bd80(self);
    GB_FIELD(void*, self, 0x15a90) = a2;
    GB_FIELD(void*, self, 0x15a98) = a3;
    GB_FIELD(std::uint64_t, self, 0x15aa8) = a6;
    GB_FIELD(void*, self, 0x15aa0) = a5;

    FnMoveConstruct(FnAt(self, 0x15ab0), FnAt(a8, 0x00));
    FnMoveConstruct(FnAt(self, 0x15ad0), FnAt(a8, 0x20));
    FnMoveConstruct(FnAt(self, 0x15af0), FnAt(a8, 0x40));
    FnMoveConstruct(FnAt(self, 0x15b10), FnAt(a8, 0x60));
    FnMoveConstruct(FnAt(self, 0x15b30), FnAt(a8, 0x80));
    FnMoveConstruct(FnAt(self, 0x15b50), FnAt(a8, 0xa0));
    FnMoveConstruct(FnAt(self, 0x15b70), FnAt(a8, 0xc0));
    FnMoveConstruct(FnAt(self, 0x15b90), FnAt(a8, 0xe0));
    FnMoveConstruct(FnAt(self, 0x15bb0), FnAt(a8, 0x100));
    TreeMoveConstruct(TreeAt(self, 0x15bd0), TreeAt(a8, 0x120));
    FnMoveConstruct(FnAt(self, 0x15c00), FnAt(a8, 0x150));
    TreeMoveConstruct(TreeAt(self, 0x15c20), TreeAt(a8, 0x170));
    TreeMoveConstruct(TreeAt(self, 0x15c50), TreeAt(a8, 0x1a0));
    TreeMoveConstruct(TreeAt(self, 0x15c80), TreeAt(a8, 0x1d0));
    Q(self, 0x15cb0) = Q(a8, 0x200);
    FnMoveConstruct(FnAt(self, 0x15cb8), FnAt(a8, 0x208));
    FnMoveConstruct(FnAt(self, 0x15cd8), FnAt(a8, 0x228));
    FnMoveConstruct(FnAt(self, 0x15cf8), FnAt(a8, 0x248));
    TreeMoveConstruct(TreeAt(self, 0x15d18), TreeAt(a8, 0x268));
    FnMoveConstruct(FnAt(self, 0x15d48), FnAt(a8, 0x298));
    Q(self, 0x15d70) = 0;
    Q(self, 0x15d98) = 0;
    Q(self, 0x15d68) = U(Q(a8, 0x2b8));
    Q(self, 0x15da0) = 0;
    D(self, 0x15db0) = 0;
    Q(self, 0x15db8) = 0;
    Q(self, 0x15dc0) = U(self + 0x15db0);
    Q(self, 0x15dc8) = U(self + 0x15db0);
    Q(self, 0x15dd0) = 0;
    Zero16(self, 0x15d78);
    Zero16(self, 0x15d88);
    sub_14002e7a0(self + 0x15dd8);
    D(self, 0x15f40) = 0;
    Q(self, 0x15fa0) = U(self + 0x15f90);
    Q(self, 0x15fa8) = U(self + 0x15f90);
    Q(self, 0x15f48) = 0;
    Q(self, 0x15f50) = U(self + 0x15f40);
    Q(self, 0x15f58) = U(self + 0x15f40);
    Q(self, 0x15f60) = 0;
    Q(self, 0x15f78) = 0;
    Q(self, 0x15f80) = 0;
    D(self, 0x15f90) = 0;
    Q(self, 0x15f98) = 0;
    Q(self, 0x15fb0) = 0;
    Q(self, 0x15fc8) = 0;
    Q(self, 0x15fd0) = 0;
    Q(self, 0x15fd8) = 0;
    Zero16(self, 0x15f68);
    Zero16(self, 0x15fb8);
    sub_14002e7a0(self + 0x15fe0);
    Q(self, 0x16150) = 0;
    Q(self, 0x16288) = U(self + 0x16278);
    Q(self, 0x16158) = 0;
    Q(self, 0x16170) = 0;
    Q(self, 0x16178) = 0;
    Q(self, 0x16190) = 0;
    Q(self, 0x16198) = 0;
    Q(self, 0x161b0) = 0;
    Q(self, 0x161b8) = 0;
    Q(self, 0x161d0) = 0;
    Q(self, 0x161d8) = 0;
    Q(self, 0x161f0) = 0;
    Q(self, 0x161f8) = 0;
    Q(self, 0x16210) = 0;
    Q(self, 0x16218) = 0;
    Q(self, 0x16230) = 0;
    Q(self, 0x16238) = 0;
    D(self, 0x16248) = 0;
    Q(self, 0x16250) = 0;
    Q(self, 0x16258) = U(self + 0x16248);
    Q(self, 0x16260) = U(self + 0x16248);
    Q(self, 0x16268) = 0;
    D(self, 0x16278) = 0;
    Q(self, 0x16280) = 0;
    Zero16(self, 0x16140);
    Zero16(self, 0x16160);
    Zero16(self, 0x16180);
    Zero16(self, 0x161a0);
    Zero16(self, 0x161c0);
    Zero16(self, 0x161e0);
    Zero16(self, 0x16200);
    Zero16(self, 0x16220);
    Q(self, 0x16290) = U(self + 0x16278);
    Q(self, 0x162d8) = U(self + 0x162c8);
    Q(self, 0x162e0) = U(self + 0x162c8);
    Q(self, 0x16328) = U(self + 0x16318);
    Q(self, 0x16330) = U(self + 0x16318);
    Q(self, 0x16298) = 0;
    Q(self, 0x162b0) = 0;
    Q(self, 0x162b8) = 0;
    D(self, 0x162c8) = 0;
    Q(self, 0x162d0) = 0;
    Q(self, 0x162e8) = 0;
    Q(self, 0x16300) = 0;
    Q(self, 0x16308) = 0;
    D(self, 0x16318) = 0;
    Q(self, 0x16320) = 0;
    Q(self, 0x16338) = 0;
    Q(self, 0x16350) = 0;
    Q(self, 0x16358) = 0;
    Q(self, 0x16370) = 0;
    Q(self, 0x16378) = 0;
    Q(self, 0x16380) = 0xf4240;
    Q(self, 0x16398) = 0;
    Q(self, 0x163a0) = 0;
    Q(self, 0x163b8) = 0;
    Q(self, 0x163c0) = 0;
    Zero16(self, 0x162a0);
    Zero16(self, 0x162f0);
    Zero16(self, 0x16340);
    Zero16(self, 0x16360);
    Zero16(self, 0x16388);
    Zero16(self, 0x163a8);
    Zero16(self, 0x163c8);
    Q(self, 0x163d8) = 0;
    Q(self, 0x164a0) = U(self + 0x16490);
    Q(self, 0x164a8) = U(self + 0x16490);
    Q(self, 0x164d0) = U(self + 0x164c0);
    Q(self, 0x164d8) = U(self + 0x164c0);
    Q(self, 0x163e0) = 0;
    Q(self, 0x163f8) = 0;
    Q(self, 0x16400) = 0;
    Q(self, 0x16418) = 0;
    Q(self, 0x16420) = 0;
    Q(self, 0x16438) = 0;
    Q(self, 0x16440) = 0;
    Q(self, 0x16458) = 0;
    Q(self, 0x16460) = 0;
    Q(self, 0x16478) = 0;
    Q(self, 0x16480) = 0;
    D(self, 0x16490) = 0;
    Q(self, 0x16498) = 0;
    Q(self, 0x164b0) = 0;
    D(self, 0x164c0) = 0;
    Q(self, 0x164c8) = 0;
    Q(self, 0x164e0) = 0;
    Q(self, 0x164f8) = 0;
    Q(self, 0x16500) = 0;
    D(self, 0x16510) = 0;
    Q(self, 0x16518) = 0;
    Q(self, 0x16520) = U(self + 0x16510);
    Zero16(self, 0x163e8);
    Zero16(self, 0x16408);
    Zero16(self, 0x16428);
    Zero16(self, 0x16448);
    Zero16(self, 0x16468);
    Zero16(self, 0x164e8);
    Q(self, 0x16528) = U(self + 0x16510);
    Q(self, 0x16530) = 0;
    Q(self, 0x16548) = 0;
    Q(self, 0x16550) = 0;
    Q(self, 0x16568) = 0;
    Q(self, 0x16570) = 0;
    Q(self, 0x16588) = 0;
    Q(self, 0x16590) = 0;
    D(self, 0x16598) = 0;
    Q(self, 0x165b0) = 0;
    Q(self, 0x165b8) = 0;
    D(self, 0x165c8) = 0;
    Q(self, 0x165d0) = 0;
    Q(self, 0x165d8) = U(self + 0x165c8);
    Q(self, 0x165e0) = U(self + 0x165c8);
    Q(self, 0x165e8) = 0;
    Zero16(self, 0x16538);
    Zero16(self, 0x16558);
    Zero16(self, 0x16578);
    Zero16(self, 0x165a0);

    OwnerCtorCleanup cleanup{self, true};

    if (GB_FIELD(FnManager, self, 0x15bc0) != nullptr) {
        sub_140159020(self + 0x165a0, self + 0x15bb0);
        FnSetLambda(FnAt(self, 0x15ab0), U(self), ORIG_FN(0x140373ec0), ORIG_INV(0x140373e70), nullptr);
    }
    if (GB_FIELD(FnManager, self, 0x15ba0) != nullptr) {
        FnSetLambda(FnAt(self, 0x15ad0), U(self), ORIG_FN(0x140373f00), ORIG_INV(0x1403812a0),
                    ORIG_FN(0x140373f00));
        FnSetLambda(FnAt(self, 0x15af0), U(self), ORIG_FN(0x140373f40), ORIG_INV(0x1403812c0), nullptr);
    }
    char* r15 = static_cast<char*>(
        sub_140791270(GB_FIELD(void*, self, 0x15a98), GB_FIELD(char*, self, 0x15a90) + 0x440, 1));
    {
        // object built by 0x1403609f0, consumed by 0x14036fb30, destroyed by
        // 0x1401b4f30 (not destroyed on unwind, as in the original)
        alignas(16) std::uint8_t tmp[0x300];
        char* ctl = GB_FIELD(char*, self, 0x15a98);
        sub_1403609f0(tmp, GB_FIELD(void*, self, 0x15a90), r15, GB_FIELD(void*, ctl, 0x1470),
                      GB_FIELD(std::uint32_t, ctl, 0x15c8), a7);
        sub_14036fb30(self, tmp);
        sub_1401b4f30(tmp);
    }
    char* a5c = static_cast<char*>(a5);
    GB_FIELD(std::uint64_t, self, 0x15a88) = GB_FIELD(std::uint64_t, self, 0x15d68);
    GB_FIELD(char*, self, 0x15d78) = a5c + 0x68;
    GB_FIELD(std::uint64_t, self, 0x15d70) = GB_FIELD(std::uint64_t, a5c, 0x38);
    sub_140370670(self + 0x15dd8, self + 0x128);
    FnSetLambda(FnAt(self, 0x15f68), U(self), ORIG_FN(0x140373f80), ORIG_INV(0x140373e60),
                ORIG_FN(0x140373f80));

    // std::map<uint32_t, uint64_t> at +0x15f38: operator[](r15->+0xdc) = a4
    {
        RbTree* t = TreeAt(self, 0x15f38);
        RbNode* hdr = &t->header;
        RbNode* x = hdr->parent;
        RbNode* pos = hdr;
        bool found = false;
        if (x != nullptr) {
            std::uint32_t key = GB_FIELD(std::uint32_t, r15, 0xdc);
            while (x != nullptr) {
                if (NodeKey<std::uint32_t>(x) < key) {
                    x = x->right;
                } else {
                    pos = x;
                    x = x->left;
                }
            }
            found = pos != hdr && !(key < NodeKey<std::uint32_t>(pos));
        }
        if (!found) {
            RbNode* z = static_cast<RbNode*>(sub_140af2030(kNodeSize));
            std::uint32_t key = GB_FIELD(std::uint32_t, r15, 0xdc);
            GB_FIELD(std::uint64_t, z, 0x28) = 0;
            NodeKey<std::uint32_t>(z) = key;
            InsertPos res;
            sub_14037b1b0(&res, t, pos, key);
            if (res.second != nullptr) {
                bool left = res.first != nullptr || res.second == hdr;
                if (!left) left = key < NodeKey<std::uint32_t>(res.second);
                sub_140aecde0(left, z, res.second, hdr);
                ++t->node_count;
                pos = z;
            } else {
                sub_140af1ff0(z, kNodeSize);
                pos = res.first;
            }
        }
        GB_FIELD(std::uint64_t, pos, 0x28) = a4;
    }

    FnSetLambda(FnAt(self, 0x15fb8), 0, ORIG_FN(0x140373e30), ORIG_INV(0x140374920), nullptr);
    sub_140370670(self + 0x15fe0, self + 0x128);
    {
        FnBlock8 block;
        sub_14035c6e0(&block, GB_FIELD(char*, self, 0x15a90) + 0x240);
        sub_140360370(self + 0x16140, &block);
        sub_140191460(&block);
    }
    sub_140239b70(self + 0x162f0, self + 0x15f68);
    FnCopyAssign(FnAt(self, 0x16340), FnAt(self, 0x15fb8), nullptr);
    sub_140378c90(self + 0x162c0, self + 0x15f38);
    FnSetLambda(FnAt(self, 0x16360), U(self), ORIG_FN(0x140373fc0), ORIG_INV(0x140374730), nullptr);

    // value = (self->fn_1d8)()  (std::function<uint64_t()>::operator())
    if (GB_FIELD(FnManager, self, 0x1e8) == nullptr) {
        // The original's pad here also destroys the [rsp+0x80] temporary if
        // its manager slot is set; it holds the old value of +0x16360, which
        // was empty (zero-initialised above), so nothing is destroyed.
        sub_140b99cb0();  // std::__throw_bad_function_call()
    }
    using Invoke0 = std::uint64_t (*)(void* functor);
    std::uint64_t v = GB_FIELD(Invoke0, self, 0x1f0)(self + 0x1d8);
    FnSetLambda(FnAt(self, 0x162a0), v, ORIG_FN(0x140374000), ORIG_INV(0x140377060), nullptr);
    sub_1403754a0(self + 0x15da8, GB_FIELD(char*, self, 0x15a90) + 0x4a0);
    FnSetLambda(FnAt(self, 0x268), U(self), ORIG_FN(0x140374080), ORIG_INV(0x1403748f0),
                ORIG_FN(0x140374080));
    CopyMapEntries<0>(self, 0x16240, sub_1403749f0);
    {
        FnBlock8 block;
        sub_14035c6e0(&block, GB_FIELD(char*, self, 0x15a90) + 0x240);
        sub_140360370(self + 0x16388, &block);
        sub_140191460(&block);
    }
    sub_140378b20(self + 0x16488, self + 0x1a8);
    sub_140375a90(self + 0x164b8, self + 0x15bd0);
    FnSetLambda(FnAt(self, 0x16538), U(self), ORIG_FN(0x140373fc0), ORIG_INV(0x140374730), nullptr);
    FnSetLambda(FnAt(self, 0x16558), U(self), ORIG_FN(0x1403740c0), ORIG_INV(0x1403747d0), nullptr);
    FnCopyAssign(FnAt(self, 0x16578), FnAt(self, 0x15b10), nullptr);
    if (GB_FIELD(FnManager, self, 0x15ba0) != nullptr) {
        FnSetLambda(FnAt(self, 0x164e8), U(self), ORIG_FN(0x140374100), ORIG_INV(0x140381280),
                    ORIG_FN(0x1407fcd80));
    }
    CopyMapEntries<0>(self, 0x16508, sub_1403749f0);
    FnCopyAssign(FnAt(self, 0x44d0), FnAt(self, 0x16388), nullptr);
    FnCopyAssign(FnAt(self, 0x44f0), FnAt(self, 0x163a8), nullptr);
    FnCopyAssign(FnAt(self, 0x4510), FnAt(self, 0x163c8), nullptr);
    FnCopyAssign(FnAt(self, 0x4530), FnAt(self, 0x163e8), nullptr);
    FnCopyAssign(FnAt(self, 0x4550), FnAt(self, 0x16408), nullptr);
    FnCopyAssign(FnAt(self, 0x4570), FnAt(self, 0x16428), nullptr);
    FnCopyAssign(FnAt(self, 0x4590), FnAt(self, 0x16448), ORIG_FN(0x140366f50));
    FnCopyAssign(FnAt(self, 0x45b0), FnAt(self, 0x16468), ORIG_FN(0x140366f90));
    sub_140378b20(self + 0x45d0, self + 0x16488);
    sub_140375a90(self + 0x4600, self + 0x164b8);
    FnCopyAssign(FnAt(self, 0x4630), FnAt(self, 0x164e8), ORIG_FN(0x1407fcd80));
    sub_1403796d0(self + 0x4650, self + 0x16508);
    sub_140159020(self + 0x4680, self + 0x16538);
    sub_140159020(self + 0x46a0, self + 0x16558);
    FnCopyAssign(FnAt(self, 0x46c0), FnAt(self, 0x16578), nullptr);
    {
        FnTemp t{{{0, 0}, ORIG_FN(0x140373e00), ORIG_INV(0x140374140)}, nullptr};
        D(self, 0x4710) = 0x30000000;
        FnSwap(FnAt(self, 0x4718), &t.f);
    }
    CopyMapEntries<1>(self, 0x46e0, sub_140363590);
    sub_140379fc0(self, self + 0x2f8);
    sub_140379fc0(self, self + 0x6ed0);
    sub_140379fc0(self, self + 0x118b0);
    sub_14037b910(self + 0x47b8, self + 0x6ed0);
    FnSetLambda(FnAt(self, 0xb0a8), U(self), ORIG_FN(0x140374190), ORIG_INV(0x140373df0), nullptr);
    sub_1403327a0(self + 0xb210, self + 0x4718);
    FnSetLambda(FnAt(self, 0x6e00), U(self), ORIG_FN(0x1403741d0), ORIG_INV(0x140373de0), nullptr);
    sub_1403327a0(self + 0x6e70, self + 0x4718);
    FnSetLambda(FnAt(self, 0x6e50), Q(self, 0x15a90), ORIG_FN(0x1403815d0), ORIG_INV(0x140382090),
                ORIG_FN(0x1403815d0));
    sub_140378f70(self, self + 0xb528);
    FnSetLambda(FnAt(self, 0xc228), Q(self, 0x15a90), ORIG_FN(0x1403815d0), ORIG_INV(0x140382090),
                ORIG_FN(0x1403815d0));
    FnCopyAssign(FnAt(self, 0xc390), FnAt(self, 0x15ab0), nullptr);
    FnCopyAssign(FnAt(self, 0xc3b0), FnAt(self, 0x15ad0), ORIG_FN(0x140373f00));
    FnSetLambda(FnAt(self, 0xc450), U(self), ORIG_FN(0x140374210), ORIG_INV(0x140376b10), nullptr);
    sub_140378f70(self, self + 0xdf90);
    sub_140374520(self, self + 0xdad0);
    sub_1403754a0(self + 0xdf40, self + 0x15da8);
    {
        FnBlock8 block;
        sub_14035c6e0(&block, GB_FIELD(char*, self, 0x15a90) + 0x240);
        sub_140360370(self + 0xde40, &block);
        sub_140191460(&block);
    }
    FnSetLambda(FnAt(self, 0xdf70), U(self), ORIG_FN(0x140374210), ORIG_INV(0x140376b10), nullptr);
    FnSetLambda(FnAt(self, 0xd7b8), U(self), ORIG_FN(0x140374210), ORIG_INV(0x140376b10), nullptr);
    FnSetLambda(FnAt(self, 0xd480), Q(self, 0x15a90), ORIG_FN(0x140381610), ORIG_INV(0x140382190),
                ORIG_FN(0x140381610));
    sub_140374520(self, self + 0xcd58);
    FnSetLambda(FnAt(self, 0xcf98), Q(self, 0x15a90), ORIG_FN(0x140381610), ORIG_INV(0x140382190),
                ORIG_FN(0x140381610));
    FnSetLambda(FnAt(self, 0xd4a0), 0, ORIG_FN(0x140373d80), ORIG_INV(0x140377120), nullptr);
    FnSetLambda(FnAt(self, 0xcfb8), 0, ORIG_FN(0x140373d80), ORIG_INV(0x140377120), nullptr);
    FnCopyAssign(FnAt(self, 0xd430), FnAt(self, 0x15cb8), ORIG_FN(0x14038b600));
    FnCopyAssign(FnAt(self, 0xd2d0), FnAt(self, 0x40), nullptr);
    FnCopyAssign(FnAt(self, 0xd2f0), FnAt(self, 0x60), nullptr);
    FnCopyAssign(FnAt(self, 0xd310), FnAt(self, 0x80), nullptr);
    sub_14035dab0(self + 0xd3d0, a7);
    sub_140360940(self + 0xd3f0, a7 + 0x20);
    FnSetLambda(FnAt(self, 0xd330), 0, ORIG_FN(0x140373db0), ORIG_INV(0x140381390), nullptr);
    sub_140159020(self + 0xd350, self + 0x168);
    sub_14023a930(self + 0xd370, self + 0x188);
    FnCopyAssign(FnAt(self, 0xd3b0), FnAt(self, 0x2a8), nullptr);
    sub_140372900(self + 0xef58, self + 0x15fe0);
    FnSetLambda(FnAt(self, 0xf330), Q(self, 0x15a90), ORIG_FN(0x1403815d0), ORIG_INV(0x140382090),
                ORIG_FN(0x1403815d0));
    sub_140374520(self, self + 0xf668);
    FnSetLambda(FnAt(self, 0xf898), U(self), ORIG_FN(0x140374250), ORIG_INV(0x140376d20),
                ORIG_FN(0x1407fcd80));
    FnSetLambda(FnAt(self, 0x10f70), U(self), ORIG_FN(0x140374210), ORIG_INV(0x140376b10), nullptr);
    FnSetLambda(FnAt(self, 0x10f30), Q(self, 0x15a90), ORIG_FN(0x1403815d0), ORIG_INV(0x140382090),
                ORIG_FN(0x1403815d0));
    sub_1403799b0(self, self + 0xfbd0);
    sub_1403327a0(self + 0x11850, self + 0x4718);
    FnCopyAssign(FnAt(self, 0x11890), FnAt(self, 0x15af0), nullptr);
    FnSetLambda(FnAt(self, 0x11830), Q(self, 0x15a90), ORIG_FN(0x1403815d0), ORIG_INV(0x140382090),
                ORIG_FN(0x1403815d0));
    sub_140374520(self, self + 0x11580);
    FnSetLambda(FnAt(self, 0x117c0), Q(self, 0x15a90), ORIG_FN(0x140381610), ORIG_INV(0x140382190),
                ORIG_FN(0x140381610));
    FnSetLambda(FnAt(self, 0x117e0), 0, ORIG_FN(0x140373d80), ORIG_INV(0x140377120), nullptr);
    cleanup.armed = false;
}

#undef Q
#undef D

}  // namespace gt::avatar

GB_HOOK(0x140378b20, gt::avatar::TreeAssign_140378b20)
GB_HOOK(0x140378c90, gt::avatar::TreeAssign_140378c90)
GB_HOOK(0x140378e00, gt::avatar::TreeAssign_140378e00)
GB_HOOK(0x1403796d0, gt::avatar::TreeAssign_1403796d0)
GB_HOOK(0x140379840, gt::avatar::TreeAssign_140379840)
GB_HOOK(0x14037ab10, gt::avatar::TreeAssign_14037ab10)
GB_HOOK(0x14037af70, gt::avatar::TreeCopy_14037af70)
GB_HOOK(0x14037b490, gt::avatar::TreeCopy_14037b490)
GB_HOOK(0x14037b6d0, gt::avatar::TreeCopy_14037b6d0)
GB_HOOK(0x14037ac80, gt::avatar::TreeHintPos_u64_14037ac80)
GB_HOOK(0x14037b1b0, gt::avatar::TreeHintPos_u32_14037b1b0)
GB_HOOK(0x140380e90, gt::avatar::GetEntry_140380e90)
GB_HOOK(0x140381280, gt::avatar::Invoke_EntryByte_bb_140381280)
GB_HOOK(0x1403812a0, gt::avatar::Invoke_EntryPlus10_1403812a0)
GB_HOOK(0x1403812c0, gt::avatar::Invoke_EntryDword_a8_1403812c0)
GB_HOOK(0x1403812e0, gt::avatar::Invoke_EntryDwordAt_1403812e0)
GB_HOOK(0x140381350, gt::avatar::Invoke_EntryByteAt_140381350)
GB_HOOK(0x140381390, gt::avatar::Singleton_140381390)
GB_HOOK(0x140381400, gt::avatar::Manager_140381400)
GB_HOOK(0x140381440, gt::avatar::Manager_140381440)
GB_HOOK(0x140381480, gt::avatar::Invoke_Owner15aa8_140381480)
GB_HOOK(0x140381490, gt::avatar::Manager_140381490)
GB_HOOK(0x1403814d0, gt::avatar::Manager_1403814d0)
GB_HOOK(0x140381510, gt::avatar::Manager_140381510)
GB_HOOK(0x140381550, gt::avatar::Manager_140381550)
GB_HOOK(0x140381590, gt::avatar::Manager_140381590)
GB_HOOK(0x1403815d0, gt::avatar::Manager_1403815d0)
GB_HOOK(0x140381610, gt::avatar::Manager_140381610)
GB_HOOK(0x140381650, gt::avatar::Manager_140381650)
GB_HOOK(0x140381690, gt::avatar::Invoke_Owner708_140381690)
GB_HOOK(0x1403816a0, gt::avatar::Manager_1403816a0)
GB_HOOK(0x1403816d0, gt::avatar::Manager_1403816d0)
GB_HOOK(0x140381700, gt::avatar::Manager_140381700)
GB_HOOK(0x140377a20, gt::avatar::WireCallbacks_140377a20)
GB_HOOK(0x140378640, gt::avatar::RenderPet_140378640)
GB_HOOK(0x140378f70, gt::avatar::Wire_140378f70)
GB_HOOK(0x1403799b0, gt::avatar::Wire_1403799b0)
GB_HOOK(0x140379fc0, gt::avatar::Wire_140379fc0)
GB_HOOK(0x14037b910, gt::avatar::CopyAssign_14037b910)
GB_HOOK(0x14037d6d0, gt::avatar::ConstructOwner_14037d6d0)
