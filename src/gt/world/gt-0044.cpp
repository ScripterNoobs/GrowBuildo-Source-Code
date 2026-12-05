// Batch gt-0044 (index 43): gt-app functions 0x1400b4440..0x1400b8b7b,
// translated from the original disassembly (rebuild-asm/text/chunks/1400b4440.asm,
// out/cache/text.dis) with the ida-full Hex-Rays output as a guide.
//
// All functions are boost::signals2 / boost::function / boost::make_shared
// template instances that LTO placed in the game image:
//
//   0x1400b4440 .. 0x1400b5160 (8x)  grouped_list copy constructor
//       (std::list<shared_ptr<connection_body>> at +0, std::map<group_key,
//       list::iterator> at +0x18; the _Rb_tree::_M_copy instance differs).
//   0x1400b5340  boost::make_shared<connection_body<...>>(slot, mutex)
//   0x1400b5580  grouped_list::erase(group_key const&, iterator const&)
//   0x1400b5b00, 0x1400b5e80, 0x1400b6250, 0x1400b65d0, 0x1400b6950,
//   0x1400b6cd0, 0x1400b7050  boost::make_shared<invocation_state>(other,
//       connection list) (copies the grouped_list into a new heap object).
//   0x1400b61f0  _Rb_tree::_M_erase, 72-byte node with a std::string at +0x28
//   0x1400b73d0  slot_call_iterator_t::lock_next_callable()
//   0x1400b7c80  signal_impl::nolock_cleanup_connections_from(lock, true, begin, count)
//   0x1400b8380, 0x1400b8390, 0x1400b83a0  boost::function invokers of small
//       lambdas (store through the captured pointer)
//   0x1400b83b0, 0x1400b83d0  invokers of boost::bind(&T::f, obj)
//   0x1400b83f0  auto_buffer<variant 24 B, store_n_objects<10>>::deallocate
//   0x1400b8410 .. 0x1400b8b00  boost::function functor managers (op 0 clone,
//       1 move, 2 destroy, 3 check type, 4 get type), typeinfos of
//       App::Init(void) lambdas etc.
//
// group_key compare (group_key_less, grouped_slots == 1): keys are
// {int group @+0, optional flag @+4, int value @+8}; a<b iff a.group<b.group,
// or both groups are 1 and a.value<b.value.
//
// Exception landing pads: the list copy (grouped_list copy constructor) and
// the garbage_collecting_lock / locked-object / auto_buffer reserve pads of
// lock_next_callable are reproduced with unwind-only guards.  The
// make_shared / shared_ptr constructor catch(...) blocks of 0x1400b5340 and
// the invocation_state makers (reachable only when operator new throws) are
// reduced to releasing what the pads release (see notes in the manifest).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void sub_140ae6730(void* node, void* position);                  // _List_node_base::_M_hook
void sub_140ae6750(void* node);                                  // _List_node_base::_M_unhook
void* sub_140aec260(void* node);                                 // _Rb_tree_increment
void* sub_140aec1b0(void* node);                                 // _Rb_tree_decrement
void sub_140aecde0(bool insert_left, void* z, void* p, void* header);  // _Rb_tree_insert_and_rebalance
void* sub_140aec890(void* z, void* header);                      // _Rb_tree_rebalance_for_erase
bool sub_140a847f0(const void* self, const void* other);         // std::type_info::operator==
void sub_140001a90(void* count);                                 // sp_counted_base::release
void sub_1400014a0(void* count);                                 // sp_counted_base::destroy (default)
[[noreturn]] void sub_140b99880();                               // throw bad_array_new_length
[[noreturn]] void sub_140b99840();                               // throw bad_alloc

// _Rb_tree::_M_copy<_Alloc_node> instances (src root, parent) -> new root
void* sub_1400d3a10(void* src, void* parent);
void* sub_1400d3b20(void* src, void* parent);
void* sub_1400d3c30(void* src, void* parent);
void* sub_1400d3d40(void* src, void* parent);
void* sub_1400d3e50(void* src, void* parent);
void* sub_1400d4070(void* src, void* parent);
void* sub_1400d4180(void* src, void* parent);
void* sub_1400d4290(void* src, void* parent);
void* sub_1400d2d50(void* src, void* parent);
void* sub_1400dcaa0(void* src, void* parent);
void* sub_1400d3900(void* src, void* parent);
void* sub_1400d35d0(void* src, void* parent);
void* sub_1400d37f0(void* src, void* parent);
void* sub_1400d43a0(void* src, void* parent);

// _Rb_tree::_M_get_insert_unique_pos(key) (hidden pair result, tree, key)
void* sub_1400d0940(void* result, void* tree, const void* key);
void* sub_1400d0ec0(void* result, void* tree, const void* key);

char* sub_1400dcdb0(void* control_block);                        // sp_ms_deleter storage address
void sub_1400bd9e0(void* dst_slot, const void* src_slot);        // slot_base copy (tracked objects)
void sub_1400888e0(void* body, void* lock);                      // connection_body::dec_slot_refcount
void sub_140077da0(void* lock, void* body);                      // garbage_collecting_lock ctor
void sub_140001bd0(void* lock);                                  // garbage_collecting_lock dtor
void sub_1400bd3b0(void* buffer, std::uint64_t n, std::uint64_t n2);  // auto_buffer destroy_back_n
void sub_140088500(void* variant);                               // void_shared_ptr_variant dtor
void sub_1400b83f0(void* self, void* p, std::uint64_t n);        // auto_buffer deallocate
void sub_1400b61f0(void* node);                                  // recursion of 0x1400b61f0
}

namespace gt::world {
namespace {

using u64 = std::uint64_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using TreeCopyFn = void* (*)(void*, void*);
using InsertPosFn = void* (*)(void*, void*, const void*);

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, const_cast<void*>(base), off);
}

inline void AddRef(void* count) {  // lock add dword [count+8], 1
    __atomic_add_fetch(&F<i32>(count, 0x8), 1, __ATOMIC_SEQ_CST);
}

// Inlined boost::detail::sp_counted_base::release() with the devirtualised
// destroy() check against the default implementation 0x1400014a0.
inline void ReleaseInline(void* c) {
    if (__atomic_sub_fetch(&F<i32>(c, 0x8), 1, __ATOMIC_SEQ_CST) != 0) return;
    GB_VCALL(void(void*), c, 0x10)(c);  // dispose()
    if (__atomic_sub_fetch(&F<i32>(c, 0xc), 1, __ATOMIC_SEQ_CST) != 0) return;
    auto destroy = GB_VCALL(void(void*), c, 0x18);
    if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0)) {
        GB_VCALL(void(void*), c, 0x8)(c);  // deleting destructor
    } else {
        destroy(c);
    }
}

// The original's "which == which >> 31" test (cdq; cmp): alternative 0 or
// its backup encoding.
inline bool WhichIsFirst(i32 w) { return w == (w >> 31); }
inline i32 WhichNorm(i32 w) { return w ^ (w >> 31); }

// ---------------------------------------------------------------- list ----

// std::list node destruction as in the cold pad 0x140b6e68e.
inline void ListNodeDestroy(void* n) {
    void* c = F<void*>(n, 0x18);
    if (c != nullptr) ReleaseInline(c);
    sub_140af1ff0(n, 0x20);
}

struct ListClearOnUnwind {
    void* list;
    bool armed = true;
    ~ListClearOnUnwind() {
        if (!armed) return;
        void* n = F<void*>(list, 0);
        while (n != list) {
            void* next = F<void*>(n, 0);
            ListNodeDestroy(n);
            n = next;
        }
    }
};

// grouped_list copy constructor body (dst list must be at dst+0).
void GroupedListCopy(void* dst, void* src, TreeCopyFn copy_tree) {
    F<void*>(dst, 0x0) = dst;
    void* s = F<void*>(src, 0x0);
    F<void*>(dst, 0x8) = dst;
    F<u64>(dst, 0x10) = 0;
    ListClearOnUnwind guard{dst};
    while (src != s) {
        void* node = sub_140af2030(0x20);
        void* px = F<void*>(s, 0x10);
        void* pn = F<void*>(s, 0x18);
        F<void*>(node, 0x10) = px;
        F<void*>(node, 0x18) = pn;
        if (pn != nullptr) AddRef(pn);
        sub_140ae6730(node, dst);
        s = F<void*>(s, 0x0);
        F<u64>(dst, 0x10) += 1;
    }

    // std::map copy
    F<u64>(dst, 0x28) = 0;
    void* src_root = F<void*>(src, 0x28);
    char* this_map = reinterpret_cast<char*>(dst) + 0x20;  // header
    F<u32>(dst, 0x20) = 0;
    F<void*>(dst, 0x30) = this_map;
    F<void*>(dst, 0x38) = this_map;
    F<u64>(dst, 0x40) = 0;
    if (src_root != nullptr) {
        void* root = copy_tree(src_root, this_map);
        void* x = root;
        void* leftmost;
        do {
            leftmost = x;
            x = F<void*>(x, 0x10);
        } while (x != nullptr);
        F<void*>(dst, 0x30) = leftmost;
        this_map = static_cast<char*>(leftmost);
        x = root;
        void* rightmost;
        do {
            rightmost = x;
            x = F<void*>(x, 0x18);
        } while (x != nullptr);
        u64 count = F<u64>(src, 0x40);
        F<void*>(dst, 0x38) = rightmost;
        F<void*>(dst, 0x28) = root;
        F<u64>(dst, 0x40) = count;
    }
    guard.armed = false;

    // fix up the copied map's list iterators
    void* other_map = F<void*>(src, 0x30);
    void* other_end = reinterpret_cast<char*>(src) + 0x20;
    if (other_map == other_end) return;
    void* this_list = F<void*>(dst, 0x0);
    for (;;) {
        F<void*>(this_map, 0x30) = this_list;
        void* other_list = F<void*>(other_map, 0x30);
        other_map = sub_140aec260(other_map);
        void* other_next_list;
        if (other_map == other_end) {
            if (other_list == src) return;
            other_next_list = src;
        } else {
            other_next_list = F<void*>(other_map, 0x30);
            if (other_list == other_next_list) goto next_map;
        }
        do {
            other_list = F<void*>(other_list, 0x0);
            this_list = F<void*>(this_list, 0x0);
        } while (other_list != other_next_list);
        if (other_map == other_end) return;
    next_map:
        this_map = static_cast<char*>(sub_140aec260(this_map));
    }
}

// ----------------------------------------------------------- group map ----

// key = {i32 group @0, optional flag @4, i32 value @8}
inline bool KeyLess(i32 ag, i32 av, i32 bg, i32 bv) {
    if (ag != bg) return ag < bg;
    if (ag != 1) return false;
    return av < bv;
}
inline bool NodeLessKey(void* node, const void* key) {
    return KeyLess(F<i32>(node, 0x20), F<i32>(node, 0x28), F<i32>(key, 0), F<i32>(key, 8));
}
inline bool KeyLessNode(const void* key, void* node) {
    return KeyLess(F<i32>(key, 0), F<i32>(key, 8), F<i32>(node, 0x20), F<i32>(node, 0x28));
}

inline void* MapLowerBound(void* gl, const void* key) {
    void* y = reinterpret_cast<char*>(gl) + 0x20;
    void* x = F<void*>(gl, 0x28);
    while (x != nullptr) {
        if (!NodeLessKey(x, key)) {
            y = x;
            x = F<void*>(x, 0x10);
        } else {
            x = F<void*>(x, 0x18);
        }
    }
    return y;
}

inline void* MapUpperBound(void* gl, const void* key) {
    void* y = reinterpret_cast<char*>(gl) + 0x20;
    void* x = F<void*>(gl, 0x28);
    while (x != nullptr) {
        if (KeyLessNode(key, x)) {
            y = x;
            x = F<void*>(x, 0x10);
        } else {
            x = F<void*>(x, 0x18);
        }
    }
    return y;
}

// map::emplace_hint(pos, piecewise_construct, key, ()) as inlined by
// operator[]: node creation, _M_get_insert_hint_unique_pos, _M_insert_node.
void* MapEmplaceHint(void* gl, void* pos, const void* key, InsertPosFn insert_pos) {
    void* header = reinterpret_cast<char*>(gl) + 0x20;
    void* z = sub_140af2030(0x38);
    F<void*>(z, 0x30) = nullptr;
    F<u64>(z, 0x20) = F<u64>(key, 0);
    F<i32>(z, 0x28) = F<i32>(key, 8);
    void* zkey = reinterpret_cast<char*>(z) + 0x20;

    void* first;
    void* second;
    auto unique_pos = [&]() {
        void* res[2];
        insert_pos(res, reinterpret_cast<char*>(gl) + 0x18, zkey);
        first = res[0];
        second = res[1];
    };
    if (pos == header) {
        void* rightmost = F<void*>(gl, 0x38);
        if (F<u64>(gl, 0x40) != 0 && NodeLessKey(rightmost, zkey)) {
            first = nullptr;
            second = rightmost;
        } else {
            unique_pos();
        }
    } else if (KeyLessNode(zkey, pos)) {
        if (pos == F<void*>(gl, 0x30)) {
            first = pos;
            second = pos;
        } else {
            void* before = sub_140aec1b0(pos);
            if (NodeLessKey(before, zkey)) {
                if (F<void*>(before, 0x18) == nullptr) {
                    first = nullptr;
                    second = before;
                } else {
                    first = pos;
                    second = pos;
                }
            } else {
                unique_pos();
            }
        }
    } else if (NodeLessKey(pos, zkey)) {
        if (pos == F<void*>(gl, 0x38)) {
            first = nullptr;
            second = pos;
        } else {
            void* after = sub_140aec260(pos);
            if (KeyLessNode(zkey, after)) {
                if (F<void*>(pos, 0x18) == nullptr) {
                    first = nullptr;
                    second = pos;
                } else {
                    first = after;
                    second = after;
                }
            } else {
                unique_pos();
            }
        }
    } else {
        first = pos;
        second = nullptr;
    }

    if (second != nullptr) {
        bool insert_left = first != nullptr || second == header || KeyLessNode(zkey, second);
        sub_140aecde0(insert_left, z, second, header);
        F<u64>(gl, 0x40) += 1;
        return z;
    }
    sub_140af1ff0(z, 0x38);
    return first;
}

// Map part of grouped_list::erase(key, it).
void GroupedMapErase(void* gl, const void* key, void* it, InsertPosFn insert_pos) {
    void* header = reinterpret_cast<char*>(gl) + 0x20;
    void* map_it = MapLowerBound(gl, key);
    if (F<void*>(map_it, 0x30) != it) return;  // header reads gl+0x50 like the original
    void* next = F<void*>(it, 0x0);
    void* ub = MapUpperBound(gl, key);
    void* ub_list = gl;
    if (header != ub) ub_list = F<void*>(ub, 0x30);
    if (ub_list == next) {
        void* n = sub_140aec890(map_it, header);
        sub_140af1ff0(n, 0x38);
        F<u64>(gl, 0x40) -= 1;
        return;
    }
    // _group_map[key] = next
    void* pos = MapLowerBound(gl, key);
    if (header == pos || KeyLessNode(key, pos)) pos = MapEmplaceHint(gl, pos, key, insert_pos);
    F<void*>(pos, 0x30) = next;
}

// ------------------------------------------------- invocation_state maker ----

void** MakeInvocationState(void** result, void* other, void* connections, void* outer_vtable,
                           char* (*storage_address)(void*), void* inner_vtable, TreeCopyFn copy_tree) {
    void* cb = sub_140af2030(0x40);
    F<u64>(cb, 0x8) = 0x100000001ull;
    F<u64>(cb, 0x10) = 0;
    F<std::uint8_t>(cb, 0x18) = 0;
    F<void*>(cb, 0x0) = outer_vtable;
    char* st = storage_address(cb);
    void* gl = sub_140af2030(0x50);
    {
        // landing pad: list nodes (inside GroupedListCopy), then the
        // grouped_list object and the control block are released.
        struct Pad {
            void* gl;
            void* cb;
            bool armed = true;
            ~Pad() {
                if (!armed) return;
                sub_140af1ff0(gl, 0x50);
                sub_140001a90(cb);
            }
        } pad{gl, cb};
        GroupedListCopy(gl, connections, copy_tree);
        pad.armed = false;
    }
    F<void*>(st, 0x8) = gl;
    F<u64>(st, 0x10) = 0;
    void* pi = sub_140af2030(0x18);
    F<void*>(pi, 0x10) = gl;
    F<u64>(pi, 0x8) = 0x100000001ull;
    F<void*>(pi, 0x0) = inner_vtable;
    F<void*>(st, 0x10) = pi;
    F<void*>(st, 0x18) = F<void*>(other, 0x10);
    void* c = F<void*>(other, 0x18);
    F<void*>(st, 0x20) = c;
    if (c != nullptr) AddRef(c);
    F<std::uint8_t>(st, 0x0) = 1;
    result[0] = st + 8;
    result[1] = cb;
    AddRef(cb);
    ReleaseInline(cb);
    return result;
}

// Variant with the vtable loaded through a .refptr slot: vtable = *slot + 0x10,
// storage address = (*slot)[+0x40](cb).
inline void** MakeInvocationStateRef(void** result, void* other, void* connections, char* outer_base,
                                     char* inner_base, TreeCopyFn copy_tree) {
    auto addr_fn = F<char* (*)(void*)>(outer_base, 0x40);
    return MakeInvocationState(result, other, connections, outer_base + 0x10, addr_fn, inner_base + 0x10,
                               copy_tree);
}

// ----------------------------------------------------- function managers ----

template <std::size_t N>
inline void ManagerTrivial(void* in, void* out, u32 op, const void* ti) {
    if (op == 4) goto get_type;
    if (op <= 1) {
        if constexpr (N == 8) {
            F<u64>(out, 0) = F<u64>(in, 0);
        } else {
            F<u64>(out, 0) = F<u64>(in, 0);
            F<u64>(out, 8) = F<u64>(in, 8);
            F<u64>(out, 16) = F<u64>(in, 16);
        }
        return;
    }
    if (op == 2) return;
    if (op == 3) {
        bool eq = sub_140a847f0(F<void*>(out, 0), ti);
        F<const void*>(out, 0) = eq ? in : nullptr;
        return;
    }
get_type:
    F<const void*>(out, 0) = ti;
    F<std::uint16_t>(out, 8) = 0;
}

}  // namespace

// ============================================================== hooks ====

// 0x1400b4440..0x1400b5160: grouped_list copy constructors.
void GroupedListCopy_1400b4440(void* dst, void* src) { GroupedListCopy(dst, src, sub_1400d3a10); }
void GroupedListCopy_1400b4620(void* dst, void* src) { GroupedListCopy(dst, src, sub_1400d3b20); }
void GroupedListCopy_1400b4800(void* dst, void* src) { GroupedListCopy(dst, src, sub_1400d3c30); }
void GroupedListCopy_1400b49e0(void* dst, void* src) { GroupedListCopy(dst, src, sub_1400d3d40); }
void GroupedListCopy_1400b4bc0(void* dst, void* src) { GroupedListCopy(dst, src, sub_1400d3e50); }
void GroupedListCopy_1400b4da0(void* dst, void* src) { GroupedListCopy(dst, src, sub_1400d4070); }
void GroupedListCopy_1400b4f80(void* dst, void* src) { GroupedListCopy(dst, src, sub_1400d4180); }
void GroupedListCopy_1400b5160(void* dst, void* src) { GroupedListCopy(dst, src, sub_1400d4290); }

// 0x1400b5340: boost::make_shared<connection_body<...>>(slot, mutex shared_ptr).
void** MakeConnectionBody_1400b5340(void** result, void* slot, void** mutex_sp) {
    void* cb = sub_140af2030(0x70);
    F<u64>(cb, 0x8) = 0x100000001ull;
    F<void*>(cb, 0x0) = GB_GP(void, 0x140bce278);
    F<u64>(cb, 0x10) = 0;
    F<std::uint8_t>(cb, 0x18) = 0;
    char* st = sub_1400dcdb0(cb);
    F<u64>(st, 0x18) = 0;
    F<u64>(st, 0x20) = 0x100000001ull;
    F<void*>(st, 0x8) = GB_GP(void, 0x140bce308);
    F<u64>(st, 0x10) = 0;
    void* s = sub_140af2030(0x38);
    sub_1400bd9e0(s, slot);
    u64 vt = F<u64>(slot, 0x18);
    if (vt != 0) {
        F<u64>(s, 0x18) = vt;
        if ((vt & 1) != 0) {
            F<u64>(s, 0x20) = F<u64>(slot, 0x20);
            F<u64>(s, 0x28) = F<u64>(slot, 0x28);
            F<u64>(s, 0x30) = F<u64>(slot, 0x30);
        } else {
            auto manager = *reinterpret_cast<void (**)(void*, void*, u32)>(vt & ~u64{1});
            manager(reinterpret_cast<char*>(slot) + 0x20, reinterpret_cast<char*>(s) + 0x20, 0);
        }
    } else {
        F<u64>(s, 0x18) = 0;
    }
    F<void*>(st, 0x28) = s;
    F<u64>(st, 0x30) = 0;
    void* pi = sub_140af2030(0x18);
    F<void*>(st, 0x30) = pi;
    F<u64>(pi, 0x8) = 0x100000001ull;
    F<void*>(pi, 0x0) = GB_GP(void, 0x140bce2c0);
    F<void*>(pi, 0x10) = s;
    F<void*>(st, 0x38) = mutex_sp[0];
    void* c = mutex_sp[1];
    F<void*>(st, 0x40) = c;
    if (c != nullptr) AddRef(c);
    F<u32>(st, 0x48) = 0;
    F<std::uint8_t>(st, 0x4c) = 0;
    F<std::uint8_t>(st, 0x0) = 1;
    result[0] = st + 8;
    result[1] = cb;
    AddRef(cb);
    ReleaseInline(cb);
    return result;
}

// 0x1400b5580: grouped_list::erase(group_key const& key, iterator const& it)
// -> iterator following it.
void* GroupedListErase_1400b5580(void* gl, const void* key, void** itp) {
    GroupedMapErase(gl, key, *itp, sub_1400d0940);
    void* it = *itp;
    void* next = F<void*>(it, 0x0);
    F<u64>(gl, 0x10) -= 1;
    sub_140ae6750(it);
    void* c = F<void*>(it, 0x18);
    if (c != nullptr) sub_140001a90(c);
    sub_140af1ff0(it, 0x20);
    return next;
}

// 0x1400b5b00 .. 0x1400b7050: make_shared<invocation_state>(other, connections).
void** MakeInvocationState_1400b5b00(void** r, void* other, void* conns) {
    return MakeInvocationStateRef(r, other, conns, GB_G(char*, 0x140d085a0), GB_G(char*, 0x140d083c0),
                                  sub_1400d2d50);
}
void** MakeInvocationState_1400b5e80(void** r, void* other, void* conns) {
    return MakeInvocationState(r, other, conns, GB_GP(void, 0x140bce1e8), sub_1400dcdb0,
                               GB_GP(void, 0x140bce230), sub_1400dcaa0);
}
void** MakeInvocationState_1400b6250(void** r, void* other, void* conns) {
    return MakeInvocationStateRef(r, other, conns, GB_G(char*, 0x140d08610), GB_G(char*, 0x140d08430),
                                  sub_1400d3900);
}
void** MakeInvocationState_1400b65d0(void** r, void* other, void* conns) {
    return MakeInvocationStateRef(r, other, conns, GB_G(char*, 0x140d08600), GB_G(char*, 0x140d08420),
                                  sub_1400d35d0);
}
void** MakeInvocationState_1400b6950(void** r, void* other, void* conns) {
    return MakeInvocationStateRef(r, other, conns, GB_G(char*, 0x140d085d0), GB_G(char*, 0x140d083f0),
                                  sub_1400d37f0);
}
void** MakeInvocationState_1400b6cd0(void** r, void* other, void* conns) {
    return MakeInvocationStateRef(r, other, conns, GB_G(char*, 0x140d08650), GB_G(char*, 0x140d08470),
                                  sub_1400d4180);
}
void** MakeInvocationState_1400b7050(void** r, void* other, void* conns) {
    return MakeInvocationStateRef(r, other, conns, GB_G(char*, 0x140d085c0), GB_G(char*, 0x140d083e0),
                                  sub_1400d43a0);
}

// 0x1400b61f0: _Rb_tree::_M_erase, node 72 bytes, std::string at +0x28.
void RbTreeErase_1400b61f0(void* node) {
    while (node != nullptr) {
        void* x = node;
        sub_1400b61f0(F<void*>(x, 0x18));
        char* str = F<char*>(x, 0x28);
        node = F<void*>(x, 0x10);
        if (str != reinterpret_cast<char*>(x) + 0x38) sub_140af1ff0(str, F<u64>(x, 0x38) + 1);
        sub_140af1ff0(x, 0x48);
    }
}

namespace {

// garbage_collecting_lock<connection_body_base> (0xC0 bytes):
// auto_buffer<shared_ptr<void>, store_n_objects<10>> + unique_lock (mutex ref).
struct GcLock {
    std::uint8_t storage[0xa0];  // +0x00
    u64 capacity;                // +0xa0
    void* buffer;                // +0xa8
    u64 size;                    // +0xb0
    void* mutex;                 // +0xb8
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, mutex) == 0xb8);

// void_shared_ptr_variant (24 bytes): which, storage
struct LockedVariant {
    i32 which;  // +0x00
    i32 pad;
    void* a;    // +0x08 px / foreign impl
    void* b;    // +0x10 pn
};
static_assert(sizeof(LockedVariant) == 0x18);

struct LockDtorOnUnwind {
    GcLock* lock;
    bool armed = true;
    ~LockDtorOnUnwind() {
        if (armed) sub_140001bd0(lock);
    }
};
struct VariantDtorOnUnwind {
    LockedVariant* v;
    bool armed = false;
    ~VariantDtorOnUnwind() {
        if (armed) sub_140088500(v);
    }
};
struct ForeignTmpOnUnwind {
    void** p;
    bool armed = true;
    ~ForeignTmpOnUnwind() {
        if (armed && *p != nullptr) GB_VCALL(void(void*), *p, 0x8)(*p);
    }
};
struct ReserveOnUnwind {
    void* inline_storage;
    char* new_buf;
    char** dst;
    u64 new_cap;
    bool armed = true;
    ~ReserveOnUnwind() {
        if (!armed) return;
        for (char* p = new_buf; p != *dst; p += 0x18) sub_140088500(p);
        sub_1400b83f0(inline_storage, new_buf, new_cap);
    }
};

// Copy-construct a void_shared_ptr_variant element into dst; returns the
// normalised which stored.
inline void VariantCopyTo(char* dst, i32 which, void* a, void* b) {
    i32 w;
    if (WhichIsFirst(which)) {
        F<void*>(dst, 0x8) = a;
        F<void*>(dst, 0x10) = b;
        w = 0;
        if (b != nullptr) {
            AddRef(b);
            w = WhichNorm(which);
        }
    } else {
        F<void*>(dst, 0x8) = GB_VCALL(void*(void*), a, 0x10)(a);  // clone()
        w = WhichNorm(which);
    }
    F<i32>(dst, 0x0) = w;
}

inline void VariantDestroyInline(i32 which, void* a, void* b) {
    if (WhichIsFirst(which)) {
        if (b != nullptr) ReleaseInline(b);
    } else if (a != nullptr) {
        GB_VCALL(void(void*), a, 0x8)(a);
    }
}

// cache->set_active_slot(lock, s)
inline void SetActiveSlot(char* cache, GcLock* lock, void* s) {
    void* active = F<void*>(cache, 0x120);
    if (active != nullptr) sub_1400888e0(active, lock);
    F<void*>(cache, 0x120) = s;
    if (s != nullptr) F<i32>(s, 0x1c) += 1;
}

}  // namespace

// 0x1400b73d0: slot_call_iterator_t::lock_next_callable().
// it = {iter @0, end @8, cache @0x10, callable_iter @0x18}; cache:
// tracked_ptrs auto_buffer (storage +0x8, capacity +0xf8, buffer +0x100,
// size +0x108), connected_slot_count +0x118, disconnected +0x11c,
// active_slot +0x120.
void LockNextCallable_1400b73d0(void** it) {
    GcLock lock;
    void* iter = it[0];
    if (it[3] == iter) return;
    if (iter == it[1]) goto tail_lock;

    for (;;) {
        {
            char* cache = static_cast<char*>(it[2]);
            u64 n = F<u64>(cache, 0x108);
            if (n != 0) {
                sub_1400bd3b0(F<void*>(cache, 0x100), n, n);
                F<u64>(cache, 0x108) -= n;
                iter = it[0];
            }
        }
        {
            void* mutex = F<void*>(iter, 0x10);
            lock.capacity = 10;
            lock.size = 0;
            lock.buffer = lock.storage;
            lock.mutex = mutex;
            GB_VCALL(void(void*), mutex, 0x18)(mutex);  // lock()
        }
        LockDtorOnUnwind lock_guard{&lock};

        char* cache = static_cast<char*>(it[2]);
        char* body = F<char*>(it[0], 0x10);
        char* slot = F<char*>(body, 0x20);
        if (slot != nullptr && F<char*>(slot, 0x0) != F<char*>(slot, 0x8)) {
            char* t = F<char*>(slot, 0x0);
            for (;;) {
                LockedVariant lo;
                VariantDtorOnUnwind lo_guard{&lo};
                i32 w = WhichNorm(F<i32>(t, 0x0));
                if (w == 1) {
                    void* c = F<void*>(t, 0x10);
                    void* px = nullptr;
                    void* pn = nullptr;
                    if (c != nullptr) {
                        i32* use = &F<i32>(c, 0x8);
                        i32 v = *use;
                        for (;;) {
                            if (v == 0) break;
                            if (__atomic_compare_exchange_n(use, &v, v + 1, false, __ATOMIC_SEQ_CST,
                                                            __ATOMIC_SEQ_CST)) {
                                px = F<void*>(t, 0x8);
                                pn = c;
                                break;
                            }
                        }
                    }
                    lo.a = px;
                    lo.b = pn;
                    lo.which = 0;
                } else if (w == 2) {
                    void* impl = F<void*>(t, 0x8);
                    void* tmp;
                    GB_VCALL(void(void**, void*), impl, 0x10)(&tmp, impl);  // lock()
                    ForeignTmpOnUnwind tmp_guard{&tmp};
                    lo.a = GB_VCALL(void*(void*), tmp, 0x10)(tmp);       // clone()
                    lo.which = 1;
                    tmp_guard.armed = false;
                    if (tmp != nullptr) GB_VCALL(void(void*), tmp, 0x8)(tmp);
                } else {
                    lo.which = 0;
                    lo.a = nullptr;
                    lo.b = nullptr;
                }
                lo_guard.armed = true;

                bool expired;
                i32 w2 = WhichNorm(F<i32>(t, 0x0));
                if (w2 != 1 && w2 == 2) {
                    void* impl = F<void*>(t, 0x8);
                    expired = GB_VCALL(bool(void*), impl, 0x18)(impl);
                } else {
                    void* c = F<void*>(t, 0x10);
                    expired = c == nullptr || F<i32>(c, 0x8) == 0;
                }

                if (expired) {
                    if (F<std::uint8_t>(body, 0x18) != 0) {
                        F<std::uint8_t>(body, 0x18) = 0;
                        sub_1400888e0(body, &lock);
                    }
                    lo_guard.armed = false;
                    if (WhichIsFirst(lo.which)) {
                        if (lo.b != nullptr) sub_140001a90(lo.b);
                    } else if (lo.a != nullptr) {
                        GB_VCALL(void(void*), lo.a, 0x8)(lo.a);
                    }
                    break;
                }

                // tracked_ptrs.push_back(lo)
                u64 size = F<u64>(cache, 0x108);
                char* buf;
                if (size != F<u64>(cache, 0xf8)) {
                    buf = F<char*>(cache, 0x100);
                } else if (size < size + 1) {
                    u64 want = size + 1;
                    u64 new_cap = size * 4;
                    if (new_cap < want) new_cap = want;
                    char* nb = cache + 0x8;
                    if (new_cap > 10) {
                        if (new_cap > 0x555555555555555ull) {
                            if (new_cap > 0xaaaaaaaaaaaaaaaull) sub_140b99880();
                            sub_140b99840();
                        }
                        nb = static_cast<char*>(sub_140af2030(new_cap * 0x18));
                    }
                    char* src = F<char*>(cache, 0x100);
                    char* src_end = src + size * 0x18;
                    if (src != src_end) {
                        char* dst = nb;
                        ReserveOnUnwind reserve_guard{cache + 0x8, nb, &dst, new_cap};
                        do {
                            VariantCopyTo(dst, F<i32>(src, 0x0), F<void*>(src, 0x8), F<void*>(src, 0x10));
                            src += 0x18;
                            dst += 0x18;
                        } while (src_end != src);
                        reserve_guard.armed = false;
                        src = F<char*>(cache, 0x100);
                        size = F<u64>(cache, 0x108);
                    }
                    if (src != nullptr) {
                        if (size != 0) {
                            std::uintptr_t p = reinterpret_cast<std::uintptr_t>(src) + (3 * size - 3) * 8;
                            std::uintptr_t stop = reinterpret_cast<std::uintptr_t>(src) - 0x18;
                            if (stop < p) {
                                do {
                                    char* e = reinterpret_cast<char*>(p);
                                    VariantDestroyInline(F<i32>(e, 0x0), F<void*>(e, 0x8), F<void*>(e, 0x10));
                                    p -= 0x18;
                                } while (stop < p);
                                src = F<char*>(cache, 0x100);
                            }
                        }
                        u64 cap = F<u64>(cache, 0xf8);
                        if (cap > 10) sub_140af1ff0(src, cap * 0x18);
                        size = F<u64>(cache, 0x108);
                    }
                    F<char*>(cache, 0x100) = nb;
                    F<u64>(cache, 0xf8) = new_cap;
                    buf = nb;
                } else {
                    buf = F<char*>(cache, 0x100);
                }
                VariantCopyTo(buf + size * 0x18, lo.which, lo.a, lo.b);
                F<u64>(cache, 0x108) = F<u64>(cache, 0x108) + 1;

                lo_guard.armed = false;
                VariantDestroyInline(lo.which, lo.a, lo.b);
                t += 0x18;
                if (F<char*>(F<char*>(body, 0x20), 0x8) == t) break;
            }
            cache = static_cast<char*>(it[2]);
            body = F<char*>(it[0], 0x10);
        }

        if (F<std::uint8_t>(body, 0x18) == 0) {
            F<i32>(cache, 0x11c) += 1;
        } else {
            void* blocker = F<void*>(body, 0x10);
            F<i32>(cache, 0x118) += 1;
            if (blocker == nullptr || F<i32>(blocker, 0x8) == 0) {
                // set_callable_iter(lock, iter)
                void* cur = it[0];
                it[3] = cur;
                char* c2 = static_cast<char*>(it[2]);
                if (cur == it[1]) {
                    void* active = F<void*>(c2, 0x120);
                    if (active != nullptr) sub_1400888e0(active, &lock);
                    F<void*>(c2, 0x120) = nullptr;
                } else {
                    SetActiveSlot(c2, &lock, F<void*>(cur, 0x10));
                }
                lock_guard.armed = false;
                sub_140001bd0(&lock);
                if (it[0] != it[1]) return;
                goto tail_check;
            }
        }

        // ~garbage_collecting_lock (inlined)
        lock_guard.armed = false;
        GB_VCALL(void(void*), lock.mutex, 0x20)(lock.mutex);  // unlock()
        if (lock.buffer != nullptr) {
            char* b = static_cast<char*>(lock.buffer);
            if (lock.size != 0) {
                std::uintptr_t stop = reinterpret_cast<std::uintptr_t>(b) - 0x10;
                std::uintptr_t p = reinterpret_cast<std::uintptr_t>(b) + (lock.size - 1) * 0x10;
                if (stop < p) {
                    do {
                        void* c = F<void*>(reinterpret_cast<void*>(p), 0x8);
                        if (c != nullptr) ReleaseInline(c);
                        p -= 0x10;
                    } while (stop < p);
                    b = static_cast<char*>(lock.buffer);
                }
            }
            if (lock.capacity > 10) sub_140af1ff0(b, lock.capacity * 0x10);
        }
        iter = F<void*>(it[0], 0x0);
        it[0] = iter;
        if (iter == it[1]) goto tail_check;
    }

tail_check:
    if (it[1] == it[3]) return;
tail_lock: {
    sub_140077da0(&lock, F<void*>(it[3], 0x10));
    LockDtorOnUnwind tail_guard{&lock};
    it[3] = it[1];
    char* cache = static_cast<char*>(it[2]);
    void* active = F<void*>(cache, 0x120);
    if (active != nullptr) sub_1400888e0(active, &lock);
    F<void*>(cache, 0x120) = nullptr;
    tail_guard.armed = false;
    sub_140001bd0(&lock);
}
}

// 0x1400b7c80: signal_impl::nolock_cleanup_connections_from(lock, grab_tracked
// = true, begin, count != 0 ? 2 : unlimited).  self: +0 shared_state px,
// +0x10 _garbage_collector_it.  Returns rax = *self like the original.
void* NolockCleanupConnectionsFrom_1400b7c80(void** self, void* lock, void* begin, i32 count_flag) {
    void* it = begin;
    char* gl = F<char*>(self[0], 0x0);
    if (it != gl) {
        u32 i = 0;
        u32 limit = count_flag == 0 ? 0xffffffffu : 1u;
        do {
            char* body = F<char*>(it, 0x10);
            char* slot = F<char*>(body, 0x20);
            if (slot != nullptr && F<char*>(slot, 0x0) != F<char*>(slot, 0x8)) {
                char* t = F<char*>(slot, 0x0);
                for (;;) {
                    bool expired;
                    if (WhichNorm(F<i32>(t, 0x0)) == 2) {
                        void* impl = F<void*>(t, 0x8);
                        expired = GB_VCALL(bool(void*), impl, 0x18)(impl);
                    } else {
                        void* c = F<void*>(t, 0x10);
                        expired = c == nullptr || F<i32>(c, 0x8) == 0;
                    }
                    if (expired) {
                        if (F<std::uint8_t>(body, 0x18) != 0) {
                            F<std::uint8_t>(body, 0x18) = 0;
                            sub_1400888e0(body, lock);
                        }
                        break;
                    }
                    t += 0x18;
                    if (F<char*>(slot, 0x8) == t) break;
                }
                gl = F<char*>(self[0], 0x0);
                body = F<char*>(it, 0x10);
            }
            if (F<std::uint8_t>(body, 0x18) != 0) {
                it = F<void*>(it, 0x0);
            } else {
                GroupedMapErase(gl, body + 0x40, it, sub_1400d0ec0);
                void* next = F<void*>(it, 0x0);
                F<u64>(gl, 0x10) -= 1;
                sub_140ae6750(it);
                void* c = F<void*>(it, 0x18);
                if (c != nullptr) ReleaseInline(c);
                sub_140af1ff0(it, 0x20);
                it = next;
                gl = F<char*>(self[0], 0x0);
            }
            if (gl == it) break;
            ++i;
        } while (limit >= i);
    }
    F<void*>(self, 0x10) = it;
    return self[0];
}

// 0x1400b8380 / 0x1400b8390 / 0x1400b83a0: boost::function invokers of
// lambdas capturing one pointer (rax = captured pointer).
void* Invoke_1400b8380(void** buf) {
    void* p = buf[0];
    F<u64>(p, 0x0) = 0;
    return p;
}
void* Invoke_1400b8390(void** buf) {
    void* p = buf[0];
    F<std::uint8_t>(p, 0x28) = 1;
    return p;
}
void* Invoke_1400b83a0(void** buf) {
    void* p = buf[0];
    F<std::uint8_t>(p, 0x28) = 0;
    return p;
}

namespace {
// boost::bind(&T::f, obj) invoker: rcx = rdx = adjusted object, tail call.
// r8/r9 are forwarded unchanged like the original's jmp.
inline u64 InvokeBoundMemFn(void* buf, void* a3, void* a4) {
    std::uintptr_t fn = F<std::uintptr_t>(buf, 0x0);
    char* obj = F<char*>(buf, 0x8) + F<std::uintptr_t>(buf, 0x10);
    if ((fn & 1) != 0) fn = F<std::uintptr_t>(F<char*>(obj, 0x0) + fn - 1, 0x0);
    return reinterpret_cast<u64 (*)(void*, void*, void*, void*)>(fn)(obj, obj, a3, a4);
}
}  // namespace

u64 Invoke_1400b83b0(void* buf, void* /*rdx*/, void* a3, void* a4) { return InvokeBoundMemFn(buf, a3, a4); }
u64 Invoke_1400b83d0(void* buf, void* /*rdx*/, void* a3, void* a4) { return InvokeBoundMemFn(buf, a3, a4); }

// 0x1400b83f0: auto_buffer<24-byte element, store_n_objects<10>>::deallocate.
void AutoBufferDeallocate_1400b83f0(void* /*self*/, void* p, u64 n) {
    if (n > 10) sub_140af1ff0(p, n * 24);
}

// 0x1400b8410: functor manager, functor = shared_ptr (px, pn).
void FunctionManager_1400b8410(void** in, void** out, u32 op) {
    const void* ti = GB_GP(void, 0x140bcef20);
    if (op == 4) goto get_type;
    if (op <= 1) {
        void* px = in[0];
        void* pn = in[1];
        out[0] = px;
        out[1] = pn;
        if (pn != nullptr) AddRef(pn);
        if (op != 1) return;
        void* c = in[1];
        if (c == nullptr) return;
        sub_140001a90(c);
        return;
    }
    if (op == 2) {
        void* c = out[1];
        if (c == nullptr) return;
        sub_140001a90(c);
        return;
    }
    if (op == 3) {
        bool eq = sub_140a847f0(out[0], ti);
        out[0] = eq ? static_cast<void*>(in) : nullptr;
        return;
    }
get_type:
    out[0] = const_cast<void*>(ti);
    F<std::uint16_t>(out, 8) = 0;
}

// 8-byte trivially copyable functors.
void FunctionManager_1400b84e0(void* in, void* out, u32 op) { ManagerTrivial<8>(in, out, op, GB_GP(void, 0x140bcef10)); }
void FunctionManager_1400b8560(void* in, void* out, u32 op) { ManagerTrivial<8>(in, out, op, GB_GP(void, 0x140bcef00)); }
void FunctionManager_1400b85e0(void* in, void* out, u32 op) { ManagerTrivial<8>(in, out, op, GB_GP(void, 0x140bceef0)); }
// typeinfo for App::Init(void)::{lambda(void)#1}
void FunctionManager_1400b8660(void* in, void* out, u32 op) { ManagerTrivial<8>(in, out, op, GB_GP(void, 0x140bceee0)); }
// typeinfo for App::Init(void)::{lambda(float,unsigned int)#1}
void FunctionManager_1400b86e0(void* in, void* out, u32 op) { ManagerTrivial<8>(in, out, op, GB_GP(void, 0x140bceed0)); }
// 24-byte functor (boost::bind with member pointer)
void FunctionManager_1400b8760(void* in, void* out, u32 op) { ManagerTrivial<24>(in, out, op, GB_GP(void, 0x140bceec0)); }
// typeinfo for App::Init(void)::{lambda(std::string const&)#1}
void FunctionManager_1400b87f0(void* in, void* out, u32 op) { ManagerTrivial<8>(in, out, op, GB_GP(void, 0x140bceeb0)); }
// typeinfo for App::Init(void)::{lambda(float,float,std::string const&)#1}
void FunctionManager_1400b8870(void* in, void* out, u32 op) { ManagerTrivial<8>(in, out, op, GB_GP(void, 0x140bceea0)); }
// typeinfo for App::Init(void)::{lambda(std::string const&)#2}
void FunctionManager_1400b88f0(void* in, void* out, u32 op) { ManagerTrivial<8>(in, out, op, GB_GP(void, 0x140bcee90)); }
// typeinfo for App::Init(void)::{lambda(std::string const&,int)#1}
void FunctionManager_1400b8970(void* in, void* out, u32 op) { ManagerTrivial<8>(in, out, op, GB_GP(void, 0x140bcee80)); }
// 24-byte functor
void FunctionManager_1400b89f0(void* in, void* out, u32 op) { ManagerTrivial<24>(in, out, op, GB_GP(void, 0x140bcee70)); }
// typeinfo for App::Init(void)::{lambda(int,std::string const&,int,bool)#1}
void FunctionManager_1400b8a80(void* in, void* out, u32 op) { ManagerTrivial<8>(in, out, op, GB_GP(void, 0x140bcee60)); }
// typeinfo for App::Init(void)::{lambda(int,std::string const&)#2}
void FunctionManager_1400b8b00(void* in, void* out, u32 op) { ManagerTrivial<8>(in, out, op, GB_GP(void, 0x140bcee50)); }

}  // namespace gt::world

GB_HOOK(0x1400b4440, gt::world::GroupedListCopy_1400b4440)
GB_HOOK(0x1400b4620, gt::world::GroupedListCopy_1400b4620)
GB_HOOK(0x1400b4800, gt::world::GroupedListCopy_1400b4800)
GB_HOOK(0x1400b49e0, gt::world::GroupedListCopy_1400b49e0)
GB_HOOK(0x1400b4bc0, gt::world::GroupedListCopy_1400b4bc0)
GB_HOOK(0x1400b4da0, gt::world::GroupedListCopy_1400b4da0)
GB_HOOK(0x1400b4f80, gt::world::GroupedListCopy_1400b4f80)
GB_HOOK(0x1400b5160, gt::world::GroupedListCopy_1400b5160)
GB_HOOK(0x1400b5340, gt::world::MakeConnectionBody_1400b5340)
GB_HOOK(0x1400b5580, gt::world::GroupedListErase_1400b5580)
GB_HOOK(0x1400b5b00, gt::world::MakeInvocationState_1400b5b00)
GB_HOOK(0x1400b5e80, gt::world::MakeInvocationState_1400b5e80)
GB_HOOK(0x1400b61f0, gt::world::RbTreeErase_1400b61f0)
GB_HOOK(0x1400b6250, gt::world::MakeInvocationState_1400b6250)
GB_HOOK(0x1400b65d0, gt::world::MakeInvocationState_1400b65d0)
GB_HOOK(0x1400b6950, gt::world::MakeInvocationState_1400b6950)
GB_HOOK(0x1400b6cd0, gt::world::MakeInvocationState_1400b6cd0)
GB_HOOK(0x1400b7050, gt::world::MakeInvocationState_1400b7050)
GB_HOOK(0x1400b73d0, gt::world::LockNextCallable_1400b73d0)
GB_HOOK(0x1400b7c80, gt::world::NolockCleanupConnectionsFrom_1400b7c80)
GB_HOOK(0x1400b8380, gt::world::Invoke_1400b8380)
GB_HOOK(0x1400b8390, gt::world::Invoke_1400b8390)
GB_HOOK(0x1400b83a0, gt::world::Invoke_1400b83a0)
GB_HOOK(0x1400b83b0, gt::world::Invoke_1400b83b0)
GB_HOOK(0x1400b83d0, gt::world::Invoke_1400b83d0)
GB_HOOK(0x1400b83f0, gt::world::AutoBufferDeallocate_1400b83f0)
GB_HOOK(0x1400b8410, gt::world::FunctionManager_1400b8410)
GB_HOOK(0x1400b84e0, gt::world::FunctionManager_1400b84e0)
GB_HOOK(0x1400b8560, gt::world::FunctionManager_1400b8560)
GB_HOOK(0x1400b85e0, gt::world::FunctionManager_1400b85e0)
GB_HOOK(0x1400b8660, gt::world::FunctionManager_1400b8660)
GB_HOOK(0x1400b86e0, gt::world::FunctionManager_1400b86e0)
GB_HOOK(0x1400b8760, gt::world::FunctionManager_1400b8760)
GB_HOOK(0x1400b87f0, gt::world::FunctionManager_1400b87f0)
GB_HOOK(0x1400b8870, gt::world::FunctionManager_1400b8870)
GB_HOOK(0x1400b88f0, gt::world::FunctionManager_1400b88f0)
GB_HOOK(0x1400b8970, gt::world::FunctionManager_1400b8970)
GB_HOOK(0x1400b89f0, gt::world::FunctionManager_1400b89f0)
GB_HOOK(0x1400b8a80, gt::world::FunctionManager_1400b8a80)
GB_HOOK(0x1400b8b00, gt::world::FunctionManager_1400b8b00)
