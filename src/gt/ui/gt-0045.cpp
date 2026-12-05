// Batch gt-0045 (index 44): gt-app functions 0x1400b8b80..0x1400bdc61
// ("world / tiles / rendering", "menus / HUD / GUI components"), translated
// from the original disassembly (out/cache/text.dis) with the ida-full
// Hex-Rays output as a guide.
//
//   0x1400b8b80 .. 0x1400b8e70  boost::detail::function::functor_manager<F>::manage
//                for small in-place functors (App::Init() lambdas).  Operation codes:
//                0 clone, 1 move, 2 destroy, 3 check_functor_type, 4 get_functor_type
//                (any other value is treated like 4).  0x1400b8c00 manages an empty
//                functor (clone/move copy nothing).
//   0x1400b8ef0 .. 0x1400b93d0  boost::function invokers of App lambdas capturing
//                one pointer (the App object, or an object holding a std::function).
//   0x1400b94c0 .. 0x1400bd030  (16 instantiations, 881 bytes each) boost::make_shared
//                of a boost::signals2 signal_impl::invocation_state copy:
//                    invocation_state(const invocation_state& other,
//                                     const connection_list_type& connections)
//                      : _connection_bodies(new connection_list_type(connections)),
//                        _combiner(other._combiner) {}
//                connection_list_type = grouped_list (std::list<shared_ptr<body>> +
//                std::map<group_key, list iterator>).  Instantiations differ only in the
//                sp_counted_impl_pd / sp_counted_impl_p vtables, the map _M_copy clone and
//                the cold helpers used by the landing pads.
//   0x1400bc5c0  signal_impl::nolock_cleanup_connections_from (grab_tracked = true,
//                disconnect_expired_slot / grouped_list::erase inlined).
//   0x1400bd3b0  destroy n elements (backwards) of a
//                variant<shared_ptr<void>, foreign_void_shared_ptr> buffer.
//   0x1400bd460  grouped_list::erase(group_key, iterator) (one more instantiation of
//                the template already found in gt-0046).
//   0x1400bd9e0  std::vector<variant<weak_ptr<...>, weak_ptr<void>, foreign_void_weak_ptr>>
//                copy constructor.
//   0x1400bdb10, 0x1400bdbc0  _Rb_tree::_M_insert_unique (void context) on a
//                map<group_key, 8-byte value>.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

// ---------------------------------------------------------------------------
// Library layouts (libstdc++ / boost), local to this batch.

struct MapKey {               // boost::signals2 group_key: {slot_meta_group, optional<int>}
    std::int32_t kind;        // +0x00
    std::uint8_t unknown_04[4];
    std::int32_t value;       // +0x08
    std::uint8_t unknown_0c[4];
};
static_assert(offsetof(MapKey, kind) == 0x00);
static_assert(offsetof(MapKey, value) == 0x08);
static_assert(sizeof(MapKey) == 0x10);

struct MapNode {              // _Rb_tree_node<pair<const group_key, list iterator>>, 0x38 bytes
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

struct SpCounted {            // boost::detail::sp_counted_base
    void** vtbl;              // +0x00
    std::int32_t use;         // +0x08
    std::int32_t weak;        // +0x0c
};
static_assert(offsetof(SpCounted, use) == 0x08);
static_assert(offsetof(SpCounted, weak) == 0x0c);

struct ListNode {             // _List_node<boost::shared_ptr<T>>, 0x20 bytes
    ListNode* next;           // +0x00
    ListNode* prev;           // +0x08
    void* px;                 // +0x10
    SpCounted* pn;            // +0x18
};
static_assert(offsetof(ListNode, px) == 0x10);
static_assert(offsetof(ListNode, pn) == 0x18);
static_assert(sizeof(ListNode) == 0x20);

// boost::signals2::detail::grouped_list (0x50 bytes).
struct ListIndex {
    ListNode* list_next;          // +0x00  list header
    ListNode* list_prev;          // +0x08
    std::uint64_t list_size;      // +0x10
    std::uint8_t map_18[8];       // +0x18  std::map object (empty comparator)
    std::int32_t header_color;    // +0x20  map header
    std::uint8_t unknown_24[4];
    MapNode* root;                // +0x28
    MapNode* leftmost;            // +0x30
    MapNode* rightmost;           // +0x38
    std::uint64_t node_count;     // +0x40
    std::uint8_t unknown_48[8];
};
static_assert(offsetof(ListIndex, list_size) == 0x10);
static_assert(offsetof(ListIndex, map_18) == 0x18);
static_assert(offsetof(ListIndex, header_color) == 0x20);
static_assert(offsetof(ListIndex, root) == 0x28);
static_assert(offsetof(ListIndex, leftmost) == 0x30);
static_assert(offsetof(ListIndex, rightmost) == 0x38);
static_assert(offsetof(ListIndex, node_count) == 0x40);
static_assert(sizeof(ListIndex) == 0x50);

inline MapNode* Header(ListIndex* s) { return reinterpret_cast<MapNode*>(&s->header_color); }

// _Rb_tree object used by the insert_unique functions (map at +0, header +8).
struct SetTree {
    std::uint8_t compare_00[8];
    std::uint8_t header_08[0x20];
    std::uint64_t node_count;     // +0x28
};
static_assert(offsetof(SetTree, header_08) == 0x08);
static_assert(offsetof(SetTree, node_count) == 0x28);

// boost::function_buffer as seen by functor_manager::manage.
struct FunctionBuffer {
    const void* ptr;              // +0x00  obj_ptr / type.type
    std::uint16_t qualifiers;     // +0x08  type.const_qualified, type.volatile_qualified
};
static_assert(offsetof(FunctionBuffer, qualifiers) == 0x08);

// std::function<...> (libstdc++).
struct StdFunction {
    void* data0;                  // +0x00  _Any_data
    void* data1;                  // +0x08
    void (*manager)(StdFunction*, StdFunction*, int);   // +0x10
    void* invoker;                // +0x18
};
static_assert(offsetof(StdFunction, manager) == 0x10);
static_assert(offsetof(StdFunction, invoker) == 0x18);

struct RawString {                // std::__cxx11::string
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

struct RawVector {                // std::vector<T> (begin, end, end_of_storage)
    char* begin;
    char* end;
    char* cap;
};
static_assert(sizeof(RawVector) == 0x18);

// boost::variant element of the tracked-object containers (24 bytes).
struct TrackedVariant {
    std::int32_t which;           // +0x00 (negative: backup index)
    std::uint8_t unknown_04[4];
    void* p8;                     // +0x08  px / foreign impl pointer
    SpCounted* pn;                // +0x10
};
static_assert(offsetof(TrackedVariant, p8) == 0x08);
static_assert(offsetof(TrackedVariant, pn) == 0x10);
static_assert(sizeof(TrackedVariant) == 0x18);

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
void sub_140ae6730(ListNode* node, ListNode* pos);        // _List_node_base::_M_hook
void sub_140ae6750(ListNode* node);                       // _List_node_base::_M_unhook
void sub_140001a90(SpCounted* pn);                        // sp_counted_base::release
void sub_140acf650(RawString* s);                         // std::string::_M_dispose
[[noreturn]] void sub_140b99cb0();                        // std::__throw_bad_function_call
bool sub_140a847f0(const void* a, const void* b);         // typeinfo equality
void sub_140088ca0(void* a, void* b);
void sub_140088570(TrackedVariant* v);                    // variant destructor
void sub_1400888e0(void* body, void* lock);               // connection_body::dec_slot_refcount
void sub_140305160(const char* fmt, ...);                 // log to stderr
void sub_1401e2770(void* self, float a, std::uint32_t b);
void sub_1401ed840(void* self, float a, float b);
RawVector* sub_14073e8b0(RawVector* out, int kind, void* a);
void sub_1405bd990(void* self, void* pos, RawVector* v, std::uint32_t n);
void sub_1401fb680(void* a, void* b, StdFunction* fn);
void sub_1401fc2c0(void* a, void* b, std::uint32_t c, void* d, void* e);
void sub_1401dd540(void* a, void* b, void* c);
void sub_14029e240(void* a, void* b, void* c, void* d);
bool sub_140754e00(void* self, float x, float y, std::int32_t* out);
void sub_1402ac9c0(void* self, std::int32_t v);
void sub_1405eea60(void* self, RawString* name, void* value, int a, int b, int c);
// _M_get_insert_unique_pos(const key_type&) (pair returned via hidden pointer)
NodePair* sub_1400cc520(NodePair* out, void* tree, const void* key);
NodePair* sub_1400cc680(NodePair* out, void* tree, const void* key);
NodePair* sub_1400d2620(NodePair* out, void* tree, const void* key);
// _Rb_tree::_M_copy clones (root, parent) -> new root
MapNode* sub_1400d36e0(MapNode* x, MapNode* p);
MapNode* sub_1400d32a0(MapNode* x, MapNode* p);
MapNode* sub_1400d2f70(MapNode* x, MapNode* p);
MapNode* sub_1400d3080(MapNode* x, MapNode* p);
MapNode* sub_1400d44b0(MapNode* x, MapNode* p);
MapNode* sub_1400d45c0(MapNode* x, MapNode* p);
MapNode* sub_1400d46d0(MapNode* x, MapNode* p);
MapNode* sub_1400d47e0(MapNode* x, MapNode* p);
MapNode* sub_1400d4070(MapNode* x, MapNode* p);
MapNode* sub_1400d2e60(MapNode* x, MapNode* p);
MapNode* sub_1400d48f0(MapNode* x, MapNode* p);
MapNode* sub_1400d3d40(MapNode* x, MapNode* p);
MapNode* sub_1400d3c30(MapNode* x, MapNode* p);
MapNode* sub_1400d3f60(MapNode* x, MapNode* p);
MapNode* sub_1400d3a10(MapNode* x, MapNode* p);
MapNode* sub_1400d3b20(MapNode* x, MapNode* p);
// boost::checked_delete(grouped_list*) (cold landing-pad helpers)
void sub_140b6fa4a(ListIndex* p);
void sub_140b6f75e(ListIndex* p);
void sub_140b6f52d(ListIndex* p);
void sub_140b6f5e8(ListIndex* p);
void sub_140b703d3(ListIndex* p);
void sub_140b7048e(ListIndex* p);
void sub_140b70549(ListIndex* p);
void sub_140b70604(ListIndex* p);
void sub_140b700e7(ListIndex* p);
void sub_140b6f472(ListIndex* p);
void sub_140b706bf(ListIndex* p);
void sub_140b6feb6(ListIndex* p);
void sub_140b6fdfb(ListIndex* p);
void sub_140b7002c(ListIndex* p);
void sub_140b6fc7b(ListIndex* p);
void sub_140b6fd40(ListIndex* p);
// list node destroy (release + delete 0x20) (cold landing-pad helpers)
void sub_140b6e53c(ListNode* n);
void sub_140b6e48c(ListNode* n);
void sub_140b6e33a(ListNode* n);
void sub_140b6e434(ListNode* n);
void sub_140b6eeb6(ListNode* n);
void sub_140b6ef0e(ListNode* n);
void sub_140b6ef66(ListNode* n);
void sub_140b6efbe(ListNode* n);
void sub_140b6ebc8(ListNode* n);
void sub_140b6e240(ListNode* n);
void sub_140b6f016(ListNode* n);
void sub_140b6e97c(ListNode* n);
void sub_140b6e882(ListNode* n);
void sub_140b6eb70(ListNode* n);
void sub_140b6e68e(ListNode* n);
void sub_140b6e788(ListNode* n);
}

namespace {

using SpFn = void (*)(SpCounted*);

// boost::detail::sp_counted_base::release() as inlined in the original:
// the destroy() slot is devirtualised when it is the default (0x1400014a0).
inline void SpReleaseInline(SpCounted* p) {
    if (__atomic_sub_fetch(&p->use, 1, __ATOMIC_SEQ_CST) == 0) {
        reinterpret_cast<SpFn>(p->vtbl[2])(p);  // dispose()
        if (__atomic_sub_fetch(&p->weak, 1, __ATOMIC_SEQ_CST) == 0) {
            void** vt = p->vtbl;
            SpFn destroy = reinterpret_cast<SpFn>(vt[3]);
            if (destroy == GB_FNP(void(SpCounted*), 0x1400014a0)) {
                reinterpret_cast<SpFn>(vt[1])(p);  // deleting destructor
            } else {
                destroy(p);
            }
        }
    }
}

using GetInsertUniquePos = NodePair* (*)(NodePair*, void*, const void*);

// grouped_list::erase(const group_key&, const iterator&) (see gt-0046).
template <GetInsertUniquePos kGetPos, bool kInlineRelease>
ListNode* ListIndexErase(ListIndex* self, const MapKey* key, ListNode** it) {
    MapNode* header = Header(self);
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
    if (cur->pn != nullptr) {
        if (kInlineRelease) SpReleaseInline(cur->pn);
        else sub_140001a90(cur->pn);
    }
    sub_140af1ff0(cur, 0x20);
    return result;
}

// _Rb_tree::_M_insert_unique(const value_type&) in void context (24-byte value).
template <GetInsertUniquePos kGetPos>
void RbTreeInsertUnique(SetTree* tree, const MapKey* value) {
    NodePair res;
    kGetPos(&res, tree, value);
    if (res.second == nullptr) return;
    MapNode* header = reinterpret_cast<MapNode*>(tree->header_08);
    bool insert_left = res.first != nullptr || res.second == header ||
                       KeyLess(value, &res.second->key);
    MapNode* z = static_cast<MapNode*>(sub_140af2030(0x38));
    std::memcpy(&z->key, value, 0x18);  // key (16 bytes) + mapped value (8 bytes)
    sub_140aecde0(insert_left, z, res.second, header);
    tree->node_count += 1;
}

// functor_manager<F>::manage for a functor stored in place in the buffer.
template <std::uint64_t kTypeInfoVa, bool kCopy>
void FunctorManage(const void* const* in, FunctionBuffer* out, std::uint32_t op) {
    const void* ti = GB_GP(const char, kTypeInfoVa);
    if (op != 4) {
        if (op <= 1) {
            if (kCopy) out->ptr = *in;
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            const void* cur = out->ptr;
            bool same = sub_140a847f0(cur, ti);
            out->ptr = same ? static_cast<const void*>(in) : nullptr;
            return;
        }
    }
    out->ptr = ti;
    out->qualifiers = 0;
}

// ---------------------------------------------------------------------------
// make_shared<invocation_state>(other, connections)

struct MsStorage {                 // sp_ms_deleter<invocation_state> (from get_untyped_deleter)
    bool initialized;              // +0x00
    std::uint8_t unknown_01[7];
    ListIndex* bodies_px;          // +0x08  invocation_state::_connection_bodies
    SpCounted* bodies_pn;          // +0x10
    void* combiner_px;             // +0x18  invocation_state::_combiner
    SpCounted* combiner_pn;        // +0x20
};
static_assert(offsetof(MsStorage, bodies_px) == 0x08);
static_assert(offsetof(MsStorage, bodies_pn) == 0x10);
static_assert(offsetof(MsStorage, combiner_px) == 0x18);
static_assert(offsetof(MsStorage, combiner_pn) == 0x20);

struct SpCountedPd {               // sp_counted_impl_pd<invocation_state*, sp_ms_deleter>, 0x40
    void** vtbl;                   // +0x00
    std::uint64_t counts;          // +0x08  use = 1, weak = 1
    void* ptr;                     // +0x10
    bool del_initialized;          // +0x18
};
static_assert(offsetof(SpCountedPd, counts) == 0x08);
static_assert(offsetof(SpCountedPd, ptr) == 0x10);
static_assert(offsetof(SpCountedPd, del_initialized) == 0x18);

struct SpCountedP {                // sp_counted_impl_p<grouped_list>, 0x18
    void** vtbl;                   // +0x00
    std::uint64_t counts;          // +0x08
    ListIndex* px;                 // +0x10
};
static_assert(offsetof(SpCountedP, px) == 0x10);

struct InvocationStateRef {        // invocation_state (argument "other")
    std::uint8_t unknown_00[0x10];
    void* combiner_px;             // +0x10
    SpCounted* combiner_pn;        // +0x18
};
static_assert(offsetof(InvocationStateRef, combiner_px) == 0x10);
static_assert(offsetof(InvocationStateRef, combiner_pn) == 0x18);

struct SharedPtr {
    void* px;
    SpCounted* pn;
};

using MapCopyFn = MapNode* (*)(MapNode*, MapNode*);
using CheckedDeleteFn = void (*)(ListIndex*);
using NodeDestroyFn = void (*)(ListNode*);

// Landing pad: release the make_shared control block.
struct PdGuard {
    SpCounted* pd;
    bool armed = true;
    ~PdGuard() {
        if (armed) sub_140001a90(pd);
    }
};

// Landing pad of `new grouped_list(other)`: destroy the copied list nodes and
// free the 0x50-byte object.
template <NodeDestroyFn kNodeDestroy>
struct NewListGuard {
    ListIndex* gl;
    bool armed = true;
    ~NewListGuard() {
        if (!armed) return;
        ListNode* n = gl->list_next;
        while (n != reinterpret_cast<ListNode*>(gl)) {
            ListNode* cur = n;
            n = n->next;
            kNodeDestroy(cur);
        }
        sub_140af1ff0(gl, 0x50);
    }
};

// Landing pad after the shared_count(p) catch block: destroy the
// _connection_bodies member (its count pointer is still null there).
struct BodiesGuard {
    MsStorage* st;
    bool armed = true;
    ~BodiesGuard() {
        if (armed && st->bodies_pn != nullptr) sub_140001a90(st->bodies_pn);
    }
};

template <std::uint64_t kPdVtblRef, MapCopyFn kMapCopy, std::uint64_t kPVtblRef,
          CheckedDeleteFn kCheckedDelete, NodeDestroyFn kNodeDestroy>
SharedPtr* MakeInvocationState(SharedPtr* result, const InvocationStateRef* other,
                               ListIndex* conns) {
    SpCountedPd* pd = static_cast<SpCountedPd*>(sub_140af2030(0x40));
    pd->counts = 0x100000001ull;
    pd->ptr = nullptr;
    pd->del_initialized = false;
    void** vt = GB_G(void**, kPdVtblRef);
    pd->vtbl = vt + 2;
    SpCounted* pdc = reinterpret_cast<SpCounted*>(pd);
    // get_untyped_deleter() (devirtualised call through the vtable)
    MsStorage* st = reinterpret_cast<MsStorage* (*)(SpCountedPd*)>(vt[8])(pd);

    PdGuard pd_guard{pdc};

    // new grouped_list(*conns)
    ListIndex* gl = static_cast<ListIndex*>(sub_140af2030(0x50));
    gl->list_prev = reinterpret_cast<ListNode*>(gl);
    gl->list_next = reinterpret_cast<ListNode*>(gl);
    gl->list_size = 0;
    MapNode* header = Header(gl);
    MapNode* this_map_it;
    {
        NewListGuard<kNodeDestroy> list_guard{gl};
        ListNode* src_end = reinterpret_cast<ListNode*>(conns);
        for (ListNode* src = conns->list_next; src != src_end; src = src->next) {
            ListNode* node = static_cast<ListNode*>(sub_140af2030(0x20));
            node->px = src->px;
            node->pn = src->pn;
            if (node->pn != nullptr) __atomic_fetch_add(&node->pn->use, 1, __ATOMIC_SEQ_CST);
            sub_140ae6730(node, reinterpret_cast<ListNode*>(gl));
            gl->list_size += 1;
        }
        this_map_it = header;
        gl->header_color = 0;
        gl->root = nullptr;
        gl->leftmost = header;
        gl->rightmost = header;
        gl->node_count = 0;
        if (conns->root != nullptr) {
            MapNode* root = kMapCopy(conns->root, header);
            MapNode* x = root;
            do {
                this_map_it = x;
                x = x->left;
            } while (x != nullptr);
            gl->leftmost = this_map_it;
            MapNode* r;
            x = root;
            do {
                r = x;
                x = x->right;
            } while (x != nullptr);
            gl->rightmost = r;
            gl->root = root;
            gl->node_count = conns->node_count;
        }
        list_guard.armed = false;
    }

    // Re-point the copied map entries at the copied list nodes.
    MapNode* other_end = Header(conns);
    MapNode* other_map_it = conns->leftmost;
    if (other_map_it != other_end) {
        ListNode* this_list_it = gl->list_next;
        ListNode* other_list_end = reinterpret_cast<ListNode*>(conns);
        for (;;) {
            this_map_it->mapped = this_list_it;
            ListNode* other_list_it = static_cast<ListNode*>(other_map_it->mapped);
            other_map_it = sub_140aec260(other_map_it);
            ListNode* stop;
            bool advance = true;
            if (other_map_it == other_end) {
                if (other_list_it == other_list_end) break;
                stop = other_list_end;
            } else {
                stop = static_cast<ListNode*>(other_map_it->mapped);
                if (other_list_it == stop) advance = false;
            }
            if (advance) {
                do {
                    other_list_it = other_list_it->next;
                    this_list_it = this_list_it->next;
                } while (other_list_it != stop);
                if (other_map_it == other_end) break;
            }
            this_map_it = sub_140aec260(this_map_it);
        }
    }

    // _connection_bodies = shared_ptr<grouped_list>(gl)
    st->bodies_px = gl;
    st->bodies_pn = nullptr;
    SpCountedP* c;
    {
        BodiesGuard bodies_guard{st};
        try {
            c = static_cast<SpCountedP*>(sub_140af2030(0x18));
        } catch (...) {
            kCheckedDelete(gl);
            throw;
        }
        bodies_guard.armed = false;
    }
    void** pvt = GB_G(void**, kPVtblRef);
    c->px = gl;
    c->counts = 0x100000001ull;
    c->vtbl = pvt + 2;
    st->bodies_pn = reinterpret_cast<SpCounted*>(c);

    // _combiner(other._combiner)
    st->combiner_px = other->combiner_px;
    st->combiner_pn = other->combiner_pn;
    if (st->combiner_pn != nullptr) __atomic_fetch_add(&st->combiner_pn->use, 1, __ATOMIC_SEQ_CST);
    st->initialized = true;
    pd_guard.armed = false;

    result->px = reinterpret_cast<char*>(st) + 8;
    result->pn = pdc;
    __atomic_fetch_add(&pdc->use, 1, __ATOMIC_SEQ_CST);
    SpReleaseInline(pdc);
    return result;
}

// ---------------------------------------------------------------------------
// signal_impl::nolock_cleanup_connections_from

struct ConnectionBody {
    std::uint8_t unknown_00[0x18];
    bool connected;                // +0x18
    std::uint8_t unknown_19[7];
    TrackedVariant** slot;         // +0x20  slot px; tracked objects vector at +0 (begin, end)
    std::uint8_t unknown_28[0x18];
    MapKey group_key;              // +0x40
};
static_assert(offsetof(ConnectionBody, connected) == 0x18);
static_assert(offsetof(ConnectionBody, slot) == 0x20);
static_assert(offsetof(ConnectionBody, group_key) == 0x40);

struct SignalImpl {
    ListIndex** shared_state;      // +0x00  invocation_state*, _connection_bodies.px at +0
    std::uint8_t unknown_08[8];
    ListNode* garbage_collector_it;  // +0x10
};
static_assert(offsetof(SignalImpl, garbage_collector_it) == 0x10);

inline std::int32_t VariantIndex(std::int32_t w) { return w ^ (w >> 31); }

}  // namespace

namespace gt::ui {

// 0x1400b8b80 .. 0x1400b8e70: boost functor_manager<...>::manage
void FunctorManage_1400b8b80(const void* const* in, FunctionBuffer* out, std::uint32_t op) {
    FunctorManage<0x140bcee40, true>(in, out, op);  // App::Init()::{lambda()#17}
}
void FunctorManage_1400b8c00(const void* const* in, FunctionBuffer* out, std::uint32_t op) {
    FunctorManage<0x140bcee30, false>(in, out, op);
}
void FunctorManage_1400b8c70(const void* const* in, FunctionBuffer* out, std::uint32_t op) {
    FunctorManage<0x140bcedf0, true>(in, out, op);  // App::Init()::{lambda(std::string const&)#3}
}
void FunctorManage_1400b8cf0(const void* const* in, FunctionBuffer* out, std::uint32_t op) {
    FunctorManage<0x140bcede0, true>(in, out, op);
}
void FunctorManage_1400b8d70(const void* const* in, FunctionBuffer* out, std::uint32_t op) {
    FunctorManage<0x140bcedd0, true>(in, out, op);
}
void FunctorManage_1400b8df0(const void* const* in, FunctionBuffer* out, std::uint32_t op) {
    FunctorManage<0x140bcedc0, true>(in, out, op);
}
void FunctorManage_1400b8e70(const void* const* in, FunctionBuffer* out, std::uint32_t op) {
    FunctorManage<0x140bcedb0, true>(in, out, op);
}

// 0x1400b8ef0: lambda invoker; captured object holds a std::function<void(float&)>
// at +8.  The argument object caches a float at +0x58 (valid flag +0x48).
void LambdaInvoke_1400b8ef0(char* const* buf, char* arg) {
    char* cap = *buf;
    StdFunction* fn = reinterpret_cast<StdFunction*>(cap + 8);
    if (fn->manager == nullptr) return;
    using Inv = void (*)(StdFunction*, float*);
    float v;
    if (GB_FIELD(std::int32_t, arg, 0x48) != 0) {
        v = GB_FIELD(float, arg, 0x58);
    } else {
        char* p = GB_FIELD(char*, arg, 0x88);
        GB_FIELD(std::int32_t, arg, 0x48) = 1;
        GB_FIELD(std::int32_t, arg, 0x58) = 0;
        if (p != nullptr) {
            sub_140088ca0(GB_FIELD(void*, p, 8), arg + 0x48);
            v = GB_FIELD(float, arg, 0x58);
            if (fn->manager == nullptr) sub_140b99cb0();
        } else {
            v = 0.0f;
        }
    }
    reinterpret_cast<Inv>(fn->invoker)(fn, &v);
}

// 0x1400b8fa0: delete the texture id at +0x112e4 of the captured object.
void LambdaInvoke_1400b8fa0(char* const* buf) {
    char* obj = *buf;
    if (GB_FIELD(std::uint32_t, obj, 0x112e4) != 0) {
        using DelTex = void __stdcall(int, const std::uint32_t*);
        GB_G(DelTex*, 0x140df4dd0)(1, &GB_FIELD(std::uint32_t, obj, 0x112e4));  // glDeleteTextures (IAT)
        GB_FIELD(std::uint32_t, obj, 0x112e4) = 0;
    }
}

// 0x1400b8fe0
void LambdaInvoke_1400b8fe0(char* const* buf, float a, std::uint32_t b) {
    sub_1401e2770(*buf + 0x2220, a, b);
}

// 0x1400b8ff0: map<int, ...> at +0xed78 looked up with the int at +0xedb8; the
// flag at +0xca09 is cleared unless the entry's floats at +0x50/+0x54 equal (a, b).
void LambdaInvoke_1400b8ff0(char* const* buf, float a, float b) {
    char* obj = *buf;
    if (GB_FIELD(std::uint8_t, obj, 0xca08) != 0) {
        char* x = GB_FIELD(char*, obj, 0xed80);
        if (x == nullptr) goto clear;
        {
            char* header = obj + 0xed78;
            std::int32_t key = GB_FIELD(std::int32_t, obj, 0xedb8);
            char* lb = header;
            do {
                char* l = GB_FIELD(char*, x, 0x10);
                char* r = GB_FIELD(char*, x, 0x18);
                if (key > GB_FIELD(std::int32_t, x, 0x20)) {
                    x = r;
                } else {
                    lb = x;
                    x = l;
                }
            } while (x != nullptr);
            if (header == lb) goto clear;
            if (GB_FIELD(std::int32_t, lb, 0x20) > key) goto clear;
            if (!(a == GB_FIELD(float, lb, 0x50))) goto clear;
            if (!(b == GB_FIELD(float, lb, 0x54))) goto clear;
        }
    }
    sub_1401ed840(obj + 0x2220, a, b);
    return;
clear:
    GB_FIELD(std::uint8_t, obj, 0xca09) = 0;
    sub_1401ed840(obj + 0x2220, a, b);
}

namespace {
struct VecGuard {
    RawVector* v;
    bool armed = true;
    ~VecGuard() {
        if (armed && v->begin != nullptr)
            sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
    }
};
struct StdFunctionGuard {
    StdFunction* f;
    bool armed = true;
    ~StdFunctionGuard() {
        if (armed && f->manager != nullptr) f->manager(f, f, 3);
    }
};
struct StrGuard {
    RawString* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};
}  // namespace

// 0x1400b9090: "type-3 world command" handler.
void LambdaInvoke_1400b9090(char* const* buf, void* a) {
    char* obj = *buf;
    std::uint8_t authenticated = GB_FIELD(std::uint8_t, obj, 0x10ea6);
    std::int32_t stage = GB_FIELD(std::int32_t, obj, 0xe628);
    if (authenticated == 0 || stage != 6) {
        sub_140305160(GB_GP(const char, 0x140bce5c0), static_cast<std::uint32_t>(authenticated), stage);
        return;
    }
    RawVector v;
    sub_14073e8b0(&v, 3, a);
    {
        VecGuard g{&v};
        sub_1405bd990(obj + 0xeb40, GB_FIELD(void*, obj, 0xeb48), &v, 1);
        g.armed = false;
    }
    if (v.begin != nullptr) sub_140af1ff0(v.begin, static_cast<std::uint64_t>(v.cap - v.begin));
}

// 0x1400b9170
void LambdaInvoke_1400b9170(char* const* buf, std::int32_t a, void* str, std::int32_t c, char d) {
    char* obj = *buf;
    char d_local = d;
    std::int32_t a_local = a;
    std::int32_t c_local = c;
    char* x = GB_FIELD(char*, obj, 0xed80);
    if (x == nullptr) return;
    char* header = obj + 0xed78;
    char* lb = header;
    do {
        char* l = GB_FIELD(char*, x, 0x10);
        char* r = GB_FIELD(char*, x, 0x18);
        if (a <= GB_FIELD(std::int32_t, x, 0x20)) {
            lb = x;
            x = l;
        } else {
            x = r;
        }
    } while (x != nullptr);
    if (header == lb) return;
    if (a < GB_FIELD(std::int32_t, lb, 0x20)) return;
    if (GB_FIELD(std::uint8_t, obj, 0xedbc) == 0) return;
    if (GB_FIELD(std::uint64_t, str, 8) == 0) return;

    char* self = obj + 0x2220;
    StdFunction fn;
    fn.data1 = nullptr;
    void** lambda = static_cast<void**>(sub_140af2030(0x28));
    lambda[1] = &a_local;
    lambda[3] = &c_local;
    lambda[4] = &d_local;
    lambda[0] = self;
    lambda[2] = str;
    fn.data0 = lambda;
    fn.manager = GB_G(decltype(fn.manager), 0x140bcef30);  // _M_manager = 0x14024d9c0
    fn.invoker = GB_GP(char, 0x14024f8f0);                 // _M_invoker
    {
        StdFunctionGuard g{&fn};
        sub_1401fb680(self, obj + 0xec30, &fn);
        g.armed = false;
    }
    if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);
}

// 0x1400b92e0
void LambdaInvoke_1400b92e0(char* const* buf, std::uint32_t a, void* b) {
    char* obj = *buf;
    sub_1401fc2c0(obj + 0x2220, obj + 0xec30, a, b, obj + 0xeb80);
}

// 0x1400b9320
void LambdaInvoke_1400b9320(char* const* buf) {
    char* obj = *buf;
    sub_1401dd540(obj + 0x2220, obj + 0xec30, obj + 0xeb80);
}

// 0x1400b9340
void LambdaInvoke_1400b9340(char* const* buf, void* a, void* b) {
    char* obj = *buf;
    sub_14029e240(obj + 0xbb38, a, b, obj + 0xeb80);
}

// 0x1400b9360: screen point -> world, then act on the hit tile.
void LambdaInvoke_1400b9360(char* const* buf, const float* pt) {
    char* obj = *buf;
    float s = GB_G(float, 0x140bcef38) / GB_FIELD(float, obj, 0x3ca0);
    float y = pt[1] * s;
    float x = s * pt[0];
    y = y + GB_FIELD(float, obj, 0x3cc4);
    x = x + GB_FIELD(float, obj, 0x3cc0);
    std::int32_t out;
    if (!sub_140754e00(obj + 0xec30, x, y, &out)) return;
    sub_1402ac9c0(obj + 0xbb38, out);
}

// 0x1400b93d0
void LambdaInvoke_1400b93d0(char* const* buf, std::uint8_t v) {
    char* obj = *buf;
    GB_FIELD(std::uint8_t, obj, 0xc361) = v;
    if (GB_FIELD(void*, obj, 0xc298) == nullptr) return;
    std::uint8_t hidden = v ^ 1;
    GB_FIELD(std::uint8_t, obj, 0xc360) = hidden;
    float pos = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    if (hidden != 0) {
        GB_FIELD(std::uint8_t, obj, 0xc4a8) = 0;
    } else {
        float lim = GB_FIELD(float, obj, 0xc35c);
        pos = (pos < lim) ? pos : lim;  // minss
    }
    struct {
        std::int32_t x;
        float y;
    } value;
    RawString name;
    value.x = 0;
    name.ptr = name.buf;
    std::memcpy(name.buf, "pos2d", 6);
    name.len = 5;
    value.y = pos;
    {
        StrGuard g{&name};
        sub_1405eea60(GB_FIELD(void*, obj, 0xc2a8), &name, &value, 500, 1, 0);
        g.armed = false;
    }
    if (name.ptr != name.buf) sub_140af1ff0(name.ptr, name.cap + 1);
}

// 0x1400b94c0 .. 0x1400bd030: make_shared<invocation_state>(other, connections)
#define GB_MAKE_STATE(VA, PDREF, COPY, PREF, CDEL, NDES)                                   \
    SharedPtr* MakeInvocationState_##VA(SharedPtr* r, const InvocationStateRef* o,         \
                                        ListIndex* c) {                                    \
        return MakeInvocationState<PDREF, &COPY, PREF, &CDEL, &NDES>(r, o, c);             \
    }
GB_MAKE_STATE(1400b94c0, 0x140d085b0, sub_1400d36e0, 0x140d083d0, sub_140b6fa4a, sub_140b6e53c)
GB_MAKE_STATE(1400b9840, 0x140d08510, sub_1400d32a0, 0x140d08330, sub_140b6f75e, sub_140b6e48c)
GB_MAKE_STATE(1400b9bc0, 0x140d085e0, sub_1400d2f70, 0x140d08400, sub_140b6f52d, sub_140b6e33a)
GB_MAKE_STATE(1400b9f40, 0x140d086a0, sub_1400d3080, 0x140d084c0, sub_140b6f5e8, sub_140b6e434)
GB_MAKE_STATE(1400ba2c0, 0x140d08570, sub_1400d44b0, 0x140d08390, sub_140b703d3, sub_140b6eeb6)
GB_MAKE_STATE(1400ba640, 0x140d08590, sub_1400d45c0, 0x140d083b0, sub_140b7048e, sub_140b6ef0e)
GB_MAKE_STATE(1400ba9c0, 0x140d08670, sub_1400d46d0, 0x140d08490, sub_140b70549, sub_140b6ef66)
GB_MAKE_STATE(1400bad40, 0x140d08640, sub_1400d47e0, 0x140d08460, sub_140b70604, sub_140b6efbe)
GB_MAKE_STATE(1400bb0c0, 0x140d08560, sub_1400d4070, 0x140d08380, sub_140b700e7, sub_140b6ebc8)
GB_MAKE_STATE(1400bb440, 0x140d08620, sub_1400d2e60, 0x140d08440, sub_140b6f472, sub_140b6e240)
GB_MAKE_STATE(1400bb7c0, 0x140d08660, sub_1400d48f0, 0x140d08480, sub_140b706bf, sub_140b6f016)
GB_MAKE_STATE(1400bbb40, 0x140d086c0, sub_1400d3d40, 0x140d084e0, sub_140b6feb6, sub_140b6e97c)
GB_MAKE_STATE(1400bbec0, 0x140d08580, sub_1400d3c30, 0x140d083a0, sub_140b6fdfb, sub_140b6e882)
GB_MAKE_STATE(1400bc240, 0x140d086b0, sub_1400d3f60, 0x140d084d0, sub_140b7002c, sub_140b6eb70)
GB_MAKE_STATE(1400bccb0, 0x140d08690, sub_1400d3a10, 0x140d084b0, sub_140b6fc7b, sub_140b6e68e)
GB_MAKE_STATE(1400bd030, 0x140d08680, sub_1400d3b20, 0x140d084a0, sub_140b6fd40, sub_140b6e788)
#undef GB_MAKE_STATE

// 0x1400bc5c0: signal_impl::nolock_cleanup_connections_from(lock, true, begin, count)
void CleanupConnectionsFrom_1400bc5c0(SignalImpl* self, void* lock, ListNode* it,
                                      std::uint32_t count) {
    ListIndex* end = *self->shared_state;
    if (it != reinterpret_cast<ListNode*>(end)) {
        std::uint32_t limit = (count < 1) ? 0xffffffffu : 1u;
        std::uint32_t i = 0;
        for (;;) {
            ConnectionBody* body = static_cast<ConnectionBody*>(it->px);
            TrackedVariant** slot = body->slot;
            if (slot != nullptr) {
                TrackedVariant* t = slot[0];
                if (t != slot[1]) {
                    bool expired;
                    for (;;) {
                        std::int32_t w = VariantIndex(t->which);
                        if (w != 1 && w == 2) {
                            void* f = t->p8;
                            if (GB_VCALL(bool(void*), f, 0x18)(f)) { expired = true; break; }
                        } else {
                            SpCounted* pn = t->pn;
                            if (pn == nullptr || pn->use == 0) { expired = true; break; }
                        }
                        ++t;
                        if (slot[1] == t) { expired = false; break; }
                    }
                    if (expired && body->connected) {
                        body->connected = false;
                        sub_1400888e0(body, lock);
                    }
                    end = *self->shared_state;
                    body = static_cast<ConnectionBody*>(it->px);
                }
            }
            if (body->connected) {
                it = it->next;
            } else {
                ListNode* cur = it;
                it = ListIndexErase<&sub_1400d2620, true>(end, &body->group_key, &cur);
                end = *self->shared_state;
            }
            if (it == reinterpret_cast<ListNode*>(end)) break;
            ++i;
            if (!(limit >= i)) break;
        }
    }
    self->garbage_collector_it = it;
}

// 0x1400bd3b0: destroy `n` variant<shared_ptr<void>, foreign_void_shared_ptr>
// elements backwards, starting at element index `size - 1`.
void DestroyTrackedBack_1400bd3b0(TrackedVariant* base, std::int64_t size, std::int64_t n) {
    TrackedVariant* p = reinterpret_cast<TrackedVariant*>(
        reinterpret_cast<char*>(base) + (size * 3 - 3) * 8);
    TrackedVariant* stop = reinterpret_cast<TrackedVariant*>(
        reinterpret_cast<char*>(p) - n * 0x18);
    if (!(reinterpret_cast<std::uintptr_t>(stop) < reinterpret_cast<std::uintptr_t>(p))) return;
    do {
        std::int32_t w = p->which;
        if (w == (w >> 31)) {
            SpCounted* pn = p->pn;
            if (pn != nullptr) SpReleaseInline(pn);
        } else {
            void* f = p->p8;
            if (f != nullptr) GB_VCALL(void(void*), f, 0x8)(f);
        }
        p = reinterpret_cast<TrackedVariant*>(reinterpret_cast<char*>(p) - 0x18);
    } while (reinterpret_cast<std::uintptr_t>(stop) < reinterpret_cast<std::uintptr_t>(p));
}

// 0x1400bd460: grouped_list::erase(const group_key&, const iterator&)
ListNode* ListIndexErase_1400bd460(ListIndex* s, const MapKey* k, ListNode** it) {
    return ListIndexErase<&sub_1400cc520, false>(s, k, it);
}

namespace {
struct VariantVecGuard {
    RawVector* dst;
    TrackedVariant** cur;
    bool armed = true;
    ~VariantVecGuard() {
        if (!armed) return;
        TrackedVariant* b = reinterpret_cast<TrackedVariant*>(dst->begin);
        while (b != *cur) {
            TrackedVariant* e = b;
            ++b;
            sub_140088570(e);
        }
        if (dst->begin != nullptr)
            sub_140af1ff0(dst->begin, static_cast<std::uint64_t>(dst->cap - dst->begin));
    }
};
}  // namespace

// 0x1400bd9e0: vector<variant<weak_ptr<..>, weak_ptr<void>, foreign_void_weak_ptr>> copy ctor
void TrackedVectorCopy_1400bd9e0(RawVector* dst, const RawVector* src) {
    char* mem = nullptr;
    std::int64_t bytes = src->end - src->begin;
    if (bytes != 0) mem = static_cast<char*>(sub_140af2030(static_cast<std::size_t>(bytes)));
    dst->begin = mem;
    dst->end = mem;
    dst->cap = mem + bytes;
    TrackedVariant* s_end = reinterpret_cast<TrackedVariant*>(src->end);
    TrackedVariant* s = reinterpret_cast<TrackedVariant*>(src->begin);
    TrackedVariant* d = reinterpret_cast<TrackedVariant*>(mem);
    {
        VariantVecGuard g{dst, &d};
        while (s != s_end) {
            std::int32_t w = VariantIndex(s->which);
            if (w == 2) {
                void* f = s->p8;
                void* clone = GB_VCALL(void*(void*), f, 0x20)(f);
                std::int32_t w2 = s->which;
                d->p8 = clone;
                ++s;
                ++d;
                (d - 1)->which = VariantIndex(w2);
                continue;
            }
            std::int32_t stored;
            if (w == 1) {
                d->p8 = s->p8;
                d->pn = s->pn;
                stored = w;
                if (d->pn != nullptr) {
                    __atomic_fetch_add(&d->pn->weak, 1, __ATOMIC_SEQ_CST);
                    stored = VariantIndex(s->which);
                }
            } else {
                stored = 0;
                SpCounted* pn = s->pn;
                d->p8 = s->p8;
                d->pn = pn;
                if (pn != nullptr) {
                    __atomic_fetch_add(&pn->weak, 1, __ATOMIC_SEQ_CST);
                    stored = VariantIndex(s->which);
                }
            }
            ++s;
            d->which = stored;
            ++d;
        }
        g.armed = false;
    }
    dst->end = reinterpret_cast<char*>(d);
}

// 0x1400bdb10, 0x1400bdbc0: _Rb_tree::_M_insert_unique (void context)
void RbTreeInsertUnique_1400bdb10(SetTree* tree, const MapKey* value) {
    RbTreeInsertUnique<&sub_1400cc520>(tree, value);
}
void RbTreeInsertUnique_1400bdbc0(SetTree* tree, const MapKey* value) {
    RbTreeInsertUnique<&sub_1400cc680>(tree, value);
}

}  // namespace gt::ui

GB_HOOK(0x1400b8b80, gt::ui::FunctorManage_1400b8b80)
GB_HOOK(0x1400b8c00, gt::ui::FunctorManage_1400b8c00)
GB_HOOK(0x1400b8c70, gt::ui::FunctorManage_1400b8c70)
GB_HOOK(0x1400b8cf0, gt::ui::FunctorManage_1400b8cf0)
GB_HOOK(0x1400b8d70, gt::ui::FunctorManage_1400b8d70)
GB_HOOK(0x1400b8df0, gt::ui::FunctorManage_1400b8df0)
GB_HOOK(0x1400b8e70, gt::ui::FunctorManage_1400b8e70)
GB_HOOK(0x1400b8ef0, gt::ui::LambdaInvoke_1400b8ef0)
GB_HOOK(0x1400b8fa0, gt::ui::LambdaInvoke_1400b8fa0)
GB_HOOK(0x1400b8fe0, gt::ui::LambdaInvoke_1400b8fe0)
GB_HOOK(0x1400b8ff0, gt::ui::LambdaInvoke_1400b8ff0)
GB_HOOK(0x1400b9090, gt::ui::LambdaInvoke_1400b9090)
GB_HOOK(0x1400b9170, gt::ui::LambdaInvoke_1400b9170)
GB_HOOK(0x1400b92e0, gt::ui::LambdaInvoke_1400b92e0)
GB_HOOK(0x1400b9320, gt::ui::LambdaInvoke_1400b9320)
GB_HOOK(0x1400b9340, gt::ui::LambdaInvoke_1400b9340)
GB_HOOK(0x1400b9360, gt::ui::LambdaInvoke_1400b9360)
GB_HOOK(0x1400b93d0, gt::ui::LambdaInvoke_1400b93d0)
GB_HOOK(0x1400b94c0, gt::ui::MakeInvocationState_1400b94c0)
GB_HOOK(0x1400b9840, gt::ui::MakeInvocationState_1400b9840)
GB_HOOK(0x1400b9bc0, gt::ui::MakeInvocationState_1400b9bc0)
GB_HOOK(0x1400b9f40, gt::ui::MakeInvocationState_1400b9f40)
GB_HOOK(0x1400ba2c0, gt::ui::MakeInvocationState_1400ba2c0)
GB_HOOK(0x1400ba640, gt::ui::MakeInvocationState_1400ba640)
GB_HOOK(0x1400ba9c0, gt::ui::MakeInvocationState_1400ba9c0)
GB_HOOK(0x1400bad40, gt::ui::MakeInvocationState_1400bad40)
GB_HOOK(0x1400bb0c0, gt::ui::MakeInvocationState_1400bb0c0)
GB_HOOK(0x1400bb440, gt::ui::MakeInvocationState_1400bb440)
GB_HOOK(0x1400bb7c0, gt::ui::MakeInvocationState_1400bb7c0)
GB_HOOK(0x1400bbb40, gt::ui::MakeInvocationState_1400bbb40)
GB_HOOK(0x1400bbec0, gt::ui::MakeInvocationState_1400bbec0)
GB_HOOK(0x1400bc240, gt::ui::MakeInvocationState_1400bc240)
GB_HOOK(0x1400bc5c0, gt::ui::CleanupConnectionsFrom_1400bc5c0)
GB_HOOK(0x1400bccb0, gt::ui::MakeInvocationState_1400bccb0)
GB_HOOK(0x1400bd030, gt::ui::MakeInvocationState_1400bd030)
GB_HOOK(0x1400bd3b0, gt::ui::DestroyTrackedBack_1400bd3b0)
GB_HOOK(0x1400bd460, gt::ui::ListIndexErase_1400bd460)
GB_HOOK(0x1400bd9e0, gt::ui::TrackedVectorCopy_1400bd9e0)
GB_HOOK(0x1400bdb10, gt::ui::RbTreeInsertUnique_1400bdb10)
GB_HOOK(0x1400bdbc0, gt::ui::RbTreeInsertUnique_1400bdbc0)
