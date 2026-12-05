// Batch gt-0134 (index 133): gt-app functions 0x140247bc0..0x14024bc6b
// ("world / tiles / rendering (weak)"), translated from the original
// disassembly (out/cache/text.dis) with the ida-full Hex-Rays output as a guide.
//
// Contents (owner classes are not identified by RTTI; NativeWorldView appears in
// the std::function typeinfo names of the managers at the end):
//   * std::_Rb_tree<...>::_M_erase instantiations.  GCC unrolled the recursion
//     eight levels deep; the translation keeps the canonical libstdc++ form
//     (erase right subtree, remember left, destroy node, continue left), which
//     performs the same calls with the same arguments in the same order.
//   * _M_emplace_hint_unique instantiations (map<int,...>, map<unsigned,...>,
//     map<std::string,...>) written after libstdc++ 16's stl_tree.h, which is
//     what the binary matches instruction for instruction.
//   * two destructors of large objects (std::function members, vectors, maps,
//     shared_ptr releases), an App-singleton accessor family, and std::function
//     _M_manager / _M_invoke thunks of NativeWorldView lambdas.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <xmmintrin.h>
#include <emmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime (original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void sub_1400883a0(void* str, const char* s, std::uint64_t n);    // basic_string::_M_construct<true>(const char*, size_t)
void sub_1400057b0(void* ctrl);                                   // _Sp_counted_base::_M_release (out of line)
void sub_140077ce0(void* ctrl);                                   // _Sp_counted_base::_M_release_last_use_cold

// game code
void sub_14009d8d0(void* node);                                   // _Rb_tree::_M_erase (node 0x28)
void sub_140006e40(void* p);                                      // member release at +0x658/+0x648 (not identified)
void sub_14061faf0(void* p);                                      // member destructor (+0x550)
void sub_1405cd950(void* p);                                      // base destructor of 0x88-byte elements
void sub_140284ee0(void* node);                                   // _Rb_tree::_M_erase
void sub_1407c7e80(void* obj, std::uint64_t a, std::uint64_t b);  // called from the inlined dtor below
void sub_140244be0(char* node);                                   // _Rb_tree::_M_erase
void sub_140284bb0(char* node);                                   // _Rb_tree::_M_erase
void sub_140253260(char* node);                                   // _Rb_tree::_M_erase
void sub_1402848d0(void* node);                                   // _Rb_tree::_M_erase
void sub_140284500(void* node);                                   // _Rb_tree::_M_erase
void sub_140284350(char* node);                                   // _Rb_tree::_M_erase
void sub_1402841a0(char* node);                                   // _Rb_tree::_M_erase
void sub_140191460(void* p);                                      // member destructor (+0x240)
void sub_1400111d0(void* app);                                    // App constructor (0x115f0 bytes)
void* sub_140008d50();                                            // GetApp()
}

namespace gt::world {
namespace {

using FnManager = void (*)(void* dst, void* src, std::uint64_t op);

// libstdc++ _Rb_tree_node_base: color +0, parent +8, left +0x10, right +0x18;
// the value starts at +0x20.  _Rb_tree: compare +0, header +8, count +0x28.
inline char* rb_left(const char* n) { return *reinterpret_cast<char* const*>(n + 0x10); }
inline char* rb_right(const char* n) { return *reinterpret_cast<char* const*>(n + 0x18); }

// std::string at p: ptr +0, size +8, local buffer / capacity +0x10.
inline void string_dispose(char* s) {
    char* ptr = *reinterpret_cast<char**>(s);
    if (ptr != s + 0x10) sub_140af1ff0(ptr, *reinterpret_cast<std::uint64_t*>(s + 0x10) + 1);
}

// std::function at f: storage +0, manager +0x10.  Destructor = manager(f, f, 3).
inline void function_destroy(char* f) {
    FnManager m = *reinterpret_cast<FnManager*>(f + 0x10);
    if (m != nullptr) m(f, f, 3);
}

// std::vector storage release: begin +0, end_of_storage +0x10.
inline void vector_deallocate(char* begin, char* cap) {
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(cap - begin));
}

// Generic single-node-size erase: destroy(node) frees the node itself.
template <void (*Self)(char*), std::uint64_t NodeSize>
inline void rb_erase_plain(char* x) {
    while (x != nullptr) {
        Self(rb_right(x));
        char* y = rb_left(x);
        sub_140af1ff0(x, NodeSize);
        x = y;
    }
}

// libstdc++ shared_ptr control block release (inlined form, GCC 16):
// both counts at +8 (use) / +0xc (weak).
inline void sp_release_inline(char* ctrl) {
    if (__atomic_load_n(reinterpret_cast<std::int64_t*>(ctrl + 8), __ATOMIC_ACQUIRE) == 0x100000001ll) {
        *reinterpret_cast<std::int64_t*>(ctrl + 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);  // _M_dispose
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);  // _M_destroy
    } else if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(ctrl + 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

// vector<shared_ptr<T>> destructor: begin/end/cap at base+0/+8/+0x10.
inline void vector_shared_ptr_destroy(char* v) {
    char* end = *reinterpret_cast<char**>(v + 8);
    char* it = *reinterpret_cast<char**>(v);
    for (; it != end; it += 0x10) {
        char* ctrl = *reinterpret_cast<char**>(it + 8);
        if (ctrl != nullptr) sp_release_inline(ctrl);
    }
    vector_deallocate(*reinterpret_cast<char**>(v), *reinterpret_cast<char**>(v + 0x10));
}

// libstdc++ _M_get_insert_hint_unique_pos + _M_insert_node / _M_drop_node.
// less(a, b): key of node a < key of node b.  Returns the resulting iterator.
struct InsPos {
    char* first;
    char* second;
};

template <class Less>
inline InsPos rb_get_insert_unique_pos(char* tree, char* z, Less less) {
    char* header = tree + 8;
    char* x = *reinterpret_cast<char**>(tree + 0x10);  // root
    char* y = header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = less(z, x);
        x = comp ? rb_left(x) : rb_right(x);
    }
    char* j = y;
    if (comp) {
        if (j == *reinterpret_cast<char**>(tree + 0x18))  // begin()
            return {x, y};
        j = static_cast<char*>(sub_140aec1b0(j));
    }
    if (less(j, z)) return {x, y};
    return {j, nullptr};
}

template <class Less>
inline InsPos rb_get_insert_hint_unique_pos(char* tree, char* pos, char* z, Less less) {
    char* header = tree + 8;
    char*& leftmost = *reinterpret_cast<char**>(tree + 0x18);
    char*& rightmost = *reinterpret_cast<char**>(tree + 0x20);
    std::uint64_t count = *reinterpret_cast<std::uint64_t*>(tree + 0x28);
    if (pos == header) {
        if (count > 0 && less(rightmost, z)) return {nullptr, rightmost};
        return rb_get_insert_unique_pos(tree, z, less);
    } else if (less(z, pos)) {
        if (pos == leftmost) return {leftmost, leftmost};
        char* before = static_cast<char*>(sub_140aec1b0(pos));
        if (less(before, z)) {
            if (rb_right(before) == nullptr) return {nullptr, before};
            return {pos, pos};
        }
        return rb_get_insert_unique_pos(tree, z, less);
    } else if (less(pos, z)) {
        if (pos == rightmost) return {nullptr, rightmost};
        char* after = static_cast<char*>(sub_140aec260(pos));
        if (less(z, after)) {
            if (rb_right(pos) == nullptr) return {nullptr, pos};
            return {after, after};
        }
        return rb_get_insert_unique_pos(tree, z, less);
    }
    return {pos, nullptr};
}

template <class Less>
inline char* rb_insert_node(char* tree, InsPos res, char* z, Less less) {
    char* header = tree + 8;
    bool insert_left = res.first != nullptr || res.second == header || less(z, res.second);
    sub_140aecde0(insert_left, z, res.second, header);
    ++*reinterpret_cast<std::uint64_t*>(tree + 0x28);
    return z;
}

inline bool less_i32(const char* a, const char* b) {
    return *reinterpret_cast<const std::int32_t*>(a + 0x20) < *reinterpret_cast<const std::int32_t*>(b + 0x20);
}
inline bool less_u32(const char* a, const char* b) {
    return *reinterpret_cast<const std::uint32_t*>(a + 0x20) < *reinterpret_cast<const std::uint32_t*>(b + 0x20);
}

// std::string::compare(...) < 0 on the keys at node+0x20.
inline int string_s_compare(std::uint64_t n1, std::uint64_t n2) {
    const std::int64_t d = static_cast<std::int64_t>(n1 - n2);
    if (d > 0x7fffffffll) return 0x7fffffff;
    if (d < -0x80000000ll) return static_cast<int>(-0x80000000ll);
    return static_cast<int>(d);
}
inline bool less_string(const char* a, const char* b) {
    const char* ap = *reinterpret_cast<char* const*>(a + 0x20);
    std::uint64_t an = *reinterpret_cast<const std::uint64_t*>(a + 0x28);
    const char* bp = *reinterpret_cast<char* const*>(b + 0x20);
    std::uint64_t bn = *reinterpret_cast<const std::uint64_t*>(b + 0x28);
    std::uint64_t n = an <= bn ? an : bn;
    int r = 0;
    if (n != 0) r = std::memcmp(ap, bp, n);
    if (r == 0) r = string_s_compare(an, bn);
    return r < 0;
}

// App singleton (0x115f0 bytes) behind the pointer slot whose address is held
// in 0x140d04b70 (.refptr to 0x140dec030).
struct AppNewGuard {
    void* p;
    ~AppNewGuard() {
        if (p != nullptr) sub_140af1ff0(p, 0x115f0);
    }
};
inline char* app_singleton() {
    char* p = *GB_G(char**, 0x140d04b70);
    if (p == nullptr) {
        p = static_cast<char*>(sub_140af2030(0x115f0));
        AppNewGuard g{p};
        sub_1400111d0(p);
        g.p = nullptr;
        *GB_G(char**, 0x140d04b70) = p;
    }
    return p;
}

}  // namespace

// ---------------------------------------------------------------------------
// _Rb_tree::_M_erase instantiations whose node destroy is just the deallocation.
void sub_140247bc0(char* x);
void sub_140247d70(char* x);
void sub_140247f20(char* x);
void sub_1402480d0(char* x);
void sub_140248280(char* x);
void sub_140248730(char* x);
void sub_140248c20(char* x);
void sub_140248dd0(char* x);
void sub_140249370(char* x);
void sub_140249ab0(char* x);
void sub_140249c60(char* x);
void sub_140249e10(char* x);
void sub_140249fc0(char* x);
void sub_14024a170(char* x);
void sub_14024a320(char* x);

void sub_140247bc0(char* x) { rb_erase_plain<sub_140247bc0, 0x40>(x); }
void sub_140247d70(char* x) { rb_erase_plain<sub_140247d70, 0x38>(x); }
void sub_140247f20(char* x) { rb_erase_plain<sub_140247f20, 0x50>(x); }
void sub_1402480d0(char* x) { rb_erase_plain<sub_1402480d0, 0x58>(x); }
void sub_140248280(char* x) { rb_erase_plain<sub_140248280, 0x30>(x); }
void sub_140248730(char* x) { rb_erase_plain<sub_140248730, 0x30>(x); }
void sub_140248c20(char* x) { rb_erase_plain<sub_140248c20, 0x30>(x); }
void sub_140248dd0(char* x) { rb_erase_plain<sub_140248dd0, 0x30>(x); }
void sub_140249370(char* x) { rb_erase_plain<sub_140249370, 0x30>(x); }
void sub_140249ab0(char* x) { rb_erase_plain<sub_140249ab0, 0x40>(x); }
void sub_140249c60(char* x) { rb_erase_plain<sub_140249c60, 0x38>(x); }
void sub_140249e10(char* x) { rb_erase_plain<sub_140249e10, 0x30>(x); }
void sub_140249fc0(char* x) { rb_erase_plain<sub_140249fc0, 0x48>(x); }
void sub_14024a170(char* x) { rb_erase_plain<sub_14024a170, 0x30>(x); }
void sub_14024a320(char* x) { rb_erase_plain<sub_14024a320, 0x38>(x); }

// 0x140248430: map<K, map<K2, V2>> erase (node 0x58).  The inner map's root is
// at node+0x38; its nodes are 0x28 bytes and their right subtrees are erased by
// sub_14009d8d0 (the inner map's own _M_erase).
void sub_140248430(char* x) {
    while (x != nullptr) {
        sub_140248430(rb_right(x));
        char* y = rb_left(x);
        char* in = *reinterpret_cast<char**>(x + 0x38);
        while (in != nullptr) {
            sub_14009d8d0(rb_right(in));
            char* in_l = rb_left(in);
            sub_140af1ff0(in, 0x28);
            in = in_l;
        }
        sub_140af1ff0(x, 0x58);
        x = y;
    }
}

// 0x140248f80: map erase, node 0x110 holding std::strings at +0x30 and +0x58.
void sub_140248f80(char* x) {
    while (x != nullptr) {
        sub_140248f80(rb_right(x));
        char* y = rb_left(x);
        string_dispose(x + 0x58);
        string_dispose(x + 0x30);
        sub_140af1ff0(x, 0x110);
        x = y;
    }
}

// 0x140249520: map<K, unique_ptr<T>> erase (node 0x30); T is 0x30 bytes with a
// shared_ptr control block at +8 released out of line.
void sub_140249520(char* x) {
    while (x != nullptr) {
        sub_140249520(rb_right(x));
        char* obj = *reinterpret_cast<char**>(x + 0x28);
        char* y = rb_left(x);
        if (obj != nullptr) {
            char* ctrl = *reinterpret_cast<char**>(obj + 8);
            if (ctrl != nullptr) sub_1400057b0(ctrl);
            sub_140af1ff0(obj, 0x30);
        }
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}

// 0x140249860: map<K, unique_ptr<T>> erase (node 0x30); T is 0x15e0 bytes and
// its destructor is inlined.
void sub_140249860(char* x) {
    while (x != nullptr) {
        sub_140249860(rb_right(x));
        char* o = *reinterpret_cast<char**>(x + 0x28);
        char* y = rb_left(x);
        if (o != nullptr) {
            sub_140284ee0(*reinterpret_cast<char**>(o + 0x15a8));
            vector_deallocate(*reinterpret_cast<char**>(o + 0x14f0), *reinterpret_cast<char**>(o + 0x1500));
            if (void* p = *reinterpret_cast<void**>(o + 0x1480)) sub_140af1ff0(p, 0xc0);
            vector_deallocate(*reinterpret_cast<char**>(o + 0x1458), *reinterpret_cast<char**>(o + 0x1468));
            function_destroy(o + 0x13e8);
            function_destroy(o + 0x13c8);
            if (void* p = *reinterpret_cast<void**>(o + 0x12e0)) sub_140af1ff0(p, 0x28);
            if (void* c = *reinterpret_cast<void**>(o + 0x12d8)) sub_1400057b0(c);
            if (void* c = *reinterpret_cast<void**>(o + 0x12c0)) sub_1400057b0(c);
            function_destroy(o + 0x1298);
            char* s = *reinterpret_cast<char**>(o + 0x1290);
            if (s != nullptr) {
                // unique_ptr<Base>: devirtualized deleting destructor when the
                // dynamic type's slot 1 is 0x1407c73b0.
                auto del = GB_VCALL(void(void*), s, 0x8);
                if (reinterpret_cast<const void*>(del) == GB_GP(const void, 0x1407c73b0)) {
                    *reinterpret_cast<char**>(s) = *GB_G(char**, 0x140d08070) + 0x10;
                    sub_1407c7e80(s, 0, 0x51c130);
                    string_dispose(s + 0x248);
                    sub_140af1ff0(s, 0x268);
                } else {
                    del(s);
                }
            }
            function_destroy(o + 0x1268);
            function_destroy(o + 0x1248);
            function_destroy(o + 0x1228);
            function_destroy(o + 0x1208);
            sub_140af1ff0(o, 0x15e0);
        }
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}

// 0x1402488e0: destructor of an unidentified object (members in reverse order).
void sub_1402488e0(char* self) {
    // shared/weak control blocks at +0x660 and +0x650 (weak count at +0xc).
    for (int i = 0; i < 2; ++i) {
        const std::size_t off = i == 0 ? 0x658 : 0x648;
        sub_140006e40(self + off);
        char* ctrl = *reinterpret_cast<char**>(self + off + 8);
        if (ctrl != nullptr && __atomic_sub_fetch(reinterpret_cast<std::int32_t*>(ctrl + 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
            auto destroy = GB_VCALL(void(void*), ctrl, 0x18);
            if (reinterpret_cast<const void*>(destroy) == GB_GP(const void, 0x1400014a0))
                GB_VCALL(void(void*), ctrl, 0x8)(ctrl);  // default _M_destroy -> deleting dtor
            else
                destroy(ctrl);
        }
    }
    function_destroy(self + 0x628);
    // vector<std::string> at +0x608
    {
        char* end = *reinterpret_cast<char**>(self + 0x610);
        char* it = *reinterpret_cast<char**>(self + 0x608);
        for (; it != end; it += 0x20) string_dispose(it);
        vector_deallocate(*reinterpret_cast<char**>(self + 0x608), *reinterpret_cast<char**>(self + 0x618));
    }
    sub_14061faf0(self + 0x550);
    // heap array of 4 elements (0x88 bytes each) at *(self+0x540), then the
    // inline array of 7 elements at +0x188..+0x540; each element's derived
    // destructor stores its vtable and calls the base destructor.
    char* arr = *reinterpret_cast<char**>(self + 0x540);
    char* vtbl = *GB_G(char**, 0x140d07e20) + 0x10;
    if (arr != nullptr) {
        char* e = arr + 0x220;
        do {
            e -= 0x88;
            *reinterpret_cast<char**>(e) = vtbl;
            sub_1405cd950(e);
        } while (arr != e);
        sub_140af1ff0(arr, 0x220);
    }
    {
        char* e = self + 0x540;
        do {
            e -= 0x88;
            *reinterpret_cast<char**>(e) = vtbl;
            sub_1405cd950(e);
        } while (self + 0x188 != e);
    }
    char* p = *reinterpret_cast<char**>(self + 0x180);
    if (p != nullptr) {
        vector_deallocate(*reinterpret_cast<char**>(p + 0x40), *reinterpret_cast<char**>(p + 0x50));
        sub_140af1ff0(p, 0xb0);
    }
    for (std::size_t off = 0x160;; off -= 0x20) {
        function_destroy(self + off);
        if (off == 0) break;
    }
}

// 0x14024a4d0: map<int, V>::_M_emplace_hint_unique(hint, piecewise_construct,
// tuple<const int&>, tuple<>) with a 0x110-byte node.
char* sub_14024a4d0(char* tree, char* hint, const std::int32_t* const* key_tuple) {
    char* z = static_cast<char*>(sub_140af2030(0x110));
    std::int32_t key = **key_tuple;
    std::memset(z + 0xd0, 0, 0x40);
    *reinterpret_cast<std::int32_t*>(z + 0x20) = key;
    std::memset(z + 0x28, 0, 0xc0);
    *reinterpret_cast<std::int64_t*>(z + 0xd0) = -1;
    *reinterpret_cast<char**>(z + 0x30) = z + 0x40;
    *reinterpret_cast<char**>(z + 0x58) = z + 0x68;
    *reinterpret_cast<std::uint16_t*>(z + 0x9c) = 0;
    std::memset(z + 0x8c, 0, 0x10);
    InsPos res = rb_get_insert_hint_unique_pos(tree, hint, z, less_i32);
    if (res.second != nullptr) return rb_insert_node(tree, res, z, less_i32);
    sub_140af1ff0(z, 0x110);
    return res.first;
}

// 0x14024a880: map<unsigned, V>::_M_emplace_hint_unique, node 0x30, value
// (8 bytes, zeroed) at +0x24.
char* sub_14024a880(char* tree, char* hint, const std::uint32_t* const* key_tuple) {
    char* z = static_cast<char*>(sub_140af2030(0x30));
    std::uint32_t key = **key_tuple;
    std::memset(z + 0x24, 0, 8);
    *reinterpret_cast<std::uint32_t*>(z + 0x20) = key;
    InsPos res = rb_get_insert_hint_unique_pos(tree, hint, z, less_u32);
    if (res.second != nullptr) return rb_insert_node(tree, res, z, less_u32);
    sub_140af1ff0(z, 0x30);
    return res.first;
}

// 0x14024abc0: same with the 8-byte value at +0x28.
char* sub_14024abc0(char* tree, char* hint, const std::uint32_t* const* key_tuple) {
    char* z = static_cast<char*>(sub_140af2030(0x30));
    std::uint32_t key = **key_tuple;
    *reinterpret_cast<std::uint64_t*>(z + 0x28) = 0;
    *reinterpret_cast<std::uint32_t*>(z + 0x20) = key;
    InsPos res = rb_get_insert_hint_unique_pos(tree, hint, z, less_u32);
    if (res.second != nullptr) return rb_insert_node(tree, res, z, less_u32);
    sub_140af1ff0(z, 0x30);
    return res.first;
}

// 0x14024af00: map<std::string, V>::_M_emplace_hint_unique(hint,
// piecewise_construct, tuple<const std::string&>, tuple<>), node 0x48, value
// (8 bytes, zeroed) at +0x40.
char* sub_14024af00(char* tree, char* hint, char* const* key_tuple) {
    char* z = static_cast<char*>(sub_140af2030(0x48));
    const char* src = key_tuple[0];
    *reinterpret_cast<char**>(z + 0x20) = z + 0x30;
    try {
        sub_1400883a0(z + 0x20, *reinterpret_cast<char* const*>(src), *reinterpret_cast<const std::uint64_t*>(src + 8));
    } catch (...) {
        sub_140af1ff0(z, 0x48);  // _M_create_node: put the node back and rethrow
        throw;
    }
    *reinterpret_cast<std::uint64_t*>(z + 0x40) = 0;
    InsPos res = rb_get_insert_hint_unique_pos(tree, hint, z, less_string);
    if (res.second != nullptr) return rb_insert_node(tree, res, z, less_string);
    string_dispose(z + 0x20);
    sub_140af1ff0(z, 0x48);
    return res.first;
}

// 0x14024b2a0: destructor of an unidentified object (members in reverse order).
void sub_14024b2a0(char* self) {
    vector_shared_ptr_destroy(self + 0x4d0);
    rb_erase_plain<sub_140244be0, 0x30>(*reinterpret_cast<char**>(self + 0x4b0));
    rb_erase_plain<sub_140284bb0, 0x30>(*reinterpret_cast<char**>(self + 0x480));
    rb_erase_plain<sub_140253260, 0x30>(*reinterpret_cast<char**>(self + 0x450));
    for (char* x = *reinterpret_cast<char**>(self + 0x420); x != nullptr;) {
        sub_1402848d0(rb_right(x));
        char* y = rb_left(x);
        string_dispose(x + 0x30);
        sub_140af1ff0(x, 0x58);
        x = y;
    }
    for (char* x = *reinterpret_cast<char**>(self + 0x3f0); x != nullptr;) {
        sub_140284500(rb_right(x));
        char* y = rb_left(x);
        function_destroy(x + 0x50);
        function_destroy(x + 0x30);
        sub_140af1ff0(x, 0x70);
        x = y;
    }
    rb_erase_plain<sub_140284350, 0x30>(*reinterpret_cast<char**>(self + 0x3c0));
    rb_erase_plain<sub_1402841a0, 0x30>(*reinterpret_cast<char**>(self + 0x390));
    function_destroy(self + 0x360);
    function_destroy(self + 0x340);
    sub_140191460(self + 0x240);
    vector_shared_ptr_destroy(self + 0x228);
    if (void* c = *reinterpret_cast<void**>(self + 0x220)) sub_1400057b0(c);
    function_destroy(self + 0x188);
    string_dispose(self + 0x168);
    string_dispose(self + 0x148);
    // vector<unique_ptr<T>> (T = 0xa8 bytes, trivially destructible) at +0x108
    {
        char* end = *reinterpret_cast<char**>(self + 0x110);
        char* it = *reinterpret_cast<char**>(self + 0x108);
        for (; it != end; it += 8) {
            void* p = *reinterpret_cast<void**>(it);
            if (p != nullptr) sub_140af1ff0(p, 0xa8);
        }
        vector_deallocate(*reinterpret_cast<char**>(self + 0x108), *reinterpret_cast<char**>(self + 0x118));
    }
    function_destroy(self + 0xe8);
    function_destroy(self + 0xc0);
    function_destroy(self + 0xa0);
    function_destroy(self + 0x80);
    function_destroy(self + 0x60);
    function_destroy(self + 0x40);
    function_destroy(self + 0x20);
    function_destroy(self + 0x00);
}

// 0x14024b790 / 0x14024b820: ensure the App singleton exists, then read one of
// two u32 fields of GetApp() depending on the byte at App+0x1e4.
std::uint32_t sub_14024b790() {
    char* app = app_singleton();
    if (app[0x1e4] == 0) return *reinterpret_cast<std::uint32_t*>(static_cast<char*>(sub_140008d50()) + 0x1d4);
    return *reinterpret_cast<std::uint32_t*>(static_cast<char*>(sub_140008d50()) + 0x1cc);
}
std::uint32_t sub_14024b820() {
    char* app = app_singleton();
    if (app[0x1e4] == 0) return *reinterpret_cast<std::uint32_t*>(static_cast<char*>(sub_140008d50()) + 0x1d4);
    return *reinterpret_cast<std::uint32_t*>(static_cast<char*>(sub_140008d50()) + 0x1cc);
}

// 0x14024b8b0 / 0x14024b920 / 0x14024b990: u32 at App+0x1e8.
std::uint32_t sub_14024b8b0() { return *reinterpret_cast<std::uint32_t*>(app_singleton() + 0x1e8); }
std::uint32_t sub_14024b920() { return *reinterpret_cast<std::uint32_t*>(app_singleton() + 0x1e8); }
std::uint32_t sub_14024b990() { return *reinterpret_cast<std::uint32_t*>(app_singleton() + 0x1e8); }

// 0x14024ba00 / 0x14024bb00: std::function _M_invoke of a lambda capturing one
// pointer `o`; fills an 8-float record at o+0x9b8 and returns its address:
//   {o[0x1aa0], o[0x1aa4], a, a, 0, 0, float(A)/a, float(B)/a}
// with (a, b) = floats at o+0x1a80, A/B = ints at *(0x140d099a0)/*(0x140d099b0).
// Lane-exact SSE translation (the original divides four lanes).
char* sub_14024ba00(char* const* functor) {
    const std::int32_t* pb = *GB_G(const std::int32_t* const*, 0x140d099b0);
    char* o = *functor;
    __m128 x1 = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(o + 0x1a80)));
    __m128 x3 = _mm_load_ss(reinterpret_cast<const float*>(o + 0x1aa4));
    *reinterpret_cast<std::uint64_t*>(o + 0x9c8) = 0;
    char* r = o + 0x9b8;
    __m128 x0 = _mm_load_ss(reinterpret_cast<const float*>(r + 0x10e8));
    __m128 x2 = x1;
    x1 = _mm_shuffle_ps(x1, x1, 0xe0);
    x1 = _mm_loadh_pi(x1, GB_GP(const __m64, 0x140bfc2b8));
    x0 = _mm_unpacklo_ps(x0, x3);
    x2 = _mm_shuffle_ps(x2, x2, 0xe0);
    x0 = _mm_movelh_ps(x0, x2);
    __m128i i2 = _mm_cvtsi32_si128(*pb);
    const std::int32_t* pa = *GB_G(const std::int32_t* const*, 0x140d099a0);
    _mm_storeu_ps(reinterpret_cast<float*>(r), x0);
    __m128i i0 = _mm_cvtsi32_si128(*pa);
    i0 = _mm_unpacklo_epi32(i0, i2);
    i0 = _mm_move_epi64(i0);
    __m128 f0 = _mm_cvtepi32_ps(i0);
    f0 = _mm_castsi128_ps(_mm_move_epi64(_mm_castps_si128(f0)));
    f0 = _mm_div_ps(f0, x1);
    _mm_storel_pi(reinterpret_cast<__m64*>(r + 0x18), f0);
    return r;
}
char* sub_14024bb00(char* const* functor) {
    const std::int32_t* pb = *GB_G(const std::int32_t* const*, 0x140d099b0);
    char* o = *functor;
    __m128 x1 = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(o + 0x1a80)));
    __m128 x3 = _mm_load_ss(reinterpret_cast<const float*>(o + 0x1aa4));
    *reinterpret_cast<std::uint64_t*>(o + 0x9c8) = 0;
    char* r = o + 0x9b8;
    __m128 x0 = _mm_load_ss(reinterpret_cast<const float*>(r + 0x10e8));
    __m128 x2 = x1;
    x1 = _mm_shuffle_ps(x1, x1, 0xe0);
    x1 = _mm_loadh_pi(x1, GB_GP(const __m64, 0x140bfc2b8));
    x0 = _mm_unpacklo_ps(x0, x3);
    x2 = _mm_shuffle_ps(x2, x2, 0xe0);
    x0 = _mm_movelh_ps(x0, x2);
    __m128i i2 = _mm_cvtsi32_si128(*pb);
    const std::int32_t* pa = *GB_G(const std::int32_t* const*, 0x140d099a0);
    _mm_storeu_ps(reinterpret_cast<float*>(r), x0);
    __m128i i0 = _mm_cvtsi32_si128(*pa);
    i0 = _mm_unpacklo_epi32(i0, i2);
    i0 = _mm_move_epi64(i0);
    __m128 f0 = _mm_cvtepi32_ps(i0);
    f0 = _mm_castsi128_ps(_mm_move_epi64(_mm_castps_si128(f0)));
    f0 = _mm_div_ps(f0, x1);
    _mm_storel_pi(reinterpret_cast<__m64*>(r + 0x18), f0);
    return r;
}

// std::function _M_manager for locally stored functors (op: 0 get_type_info,
// 1 get_functor_ptr, 2 clone, 3 destroy = no-op).  Returns false.
namespace {
template <std::uint64_t TypeInfoVA>
inline bool manager8(void** dst, void** src, std::int32_t op) {
    if (op == 0) {
        *dst = GB_GP(void, TypeInfoVA);
    } else if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return false;
}
}  // namespace

// typeinfo for NativeWorldView::FishOwner()::{lambda()#5}::operator()() const::{lambda()#1}
bool sub_14024ba80(void** dst, void** src, std::int32_t op) { return manager8<0x140bfc2a8>(dst, src, op); }
// typeinfo for NativeWorldView::FishWorldLoaded(...)::{lambda(gt::NativeWorldFish&)#1} (16-byte functor)
bool sub_14024bac0(void** dst, void** src, std::int32_t op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140bfc298);
    } else if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(dst), _mm_loadu_si128(reinterpret_cast<const __m128i*>(src)));
    }
    return false;
}
// typeinfo for NativeWorldView::BackgroundOwner()::{lambda()#1}
bool sub_14024bb80(void** dst, void** src, std::int32_t op) { return manager8<0x140bfc278>(dst, src, op); }
// typeinfo for NativeWorldView::BackgroundOwner()::{lambda()#2}
bool sub_14024bbd0(void** dst, void** src, std::int32_t op) { return manager8<0x140bfc268>(dst, src, op); }
// typeinfo for NativeWorldView::BackgroundOwner()::{lambda()#3}
bool sub_14024bc20(void** dst, void** src, std::int32_t op) { return manager8<0x140bfc258>(dst, src, op); }

// _M_invoke thunks: field reads through the captured pointer.
float sub_14024bbc0(char* const* functor) { return *reinterpret_cast<const float*>(*functor + 0x13fc); }
std::uint64_t sub_14024bc10(char* const* functor) { return *reinterpret_cast<const std::uint64_t*>(*functor + 0x1a10); }
std::uint64_t sub_14024bc60(char* const* functor) { return *reinterpret_cast<const std::uint64_t*>(*functor + 0x1900); }

}  // namespace gt::world

GB_HOOK(0x140247bc0, gt::world::sub_140247bc0)
GB_HOOK(0x140247d70, gt::world::sub_140247d70)
GB_HOOK(0x140247f20, gt::world::sub_140247f20)
GB_HOOK(0x1402480d0, gt::world::sub_1402480d0)
GB_HOOK(0x140248280, gt::world::sub_140248280)
GB_HOOK(0x140248430, gt::world::sub_140248430)
GB_HOOK(0x140248730, gt::world::sub_140248730)
GB_HOOK(0x1402488e0, gt::world::sub_1402488e0)
GB_HOOK(0x140248c20, gt::world::sub_140248c20)
GB_HOOK(0x140248dd0, gt::world::sub_140248dd0)
GB_HOOK(0x140248f80, gt::world::sub_140248f80)
GB_HOOK(0x140249370, gt::world::sub_140249370)
GB_HOOK(0x140249520, gt::world::sub_140249520)
GB_HOOK(0x140249860, gt::world::sub_140249860)
GB_HOOK(0x140249ab0, gt::world::sub_140249ab0)
GB_HOOK(0x140249c60, gt::world::sub_140249c60)
GB_HOOK(0x140249e10, gt::world::sub_140249e10)
GB_HOOK(0x140249fc0, gt::world::sub_140249fc0)
GB_HOOK(0x14024a170, gt::world::sub_14024a170)
GB_HOOK(0x14024a320, gt::world::sub_14024a320)
GB_HOOK(0x14024a4d0, gt::world::sub_14024a4d0)
GB_HOOK(0x14024a880, gt::world::sub_14024a880)
GB_HOOK(0x14024abc0, gt::world::sub_14024abc0)
GB_HOOK(0x14024af00, gt::world::sub_14024af00)
GB_HOOK(0x14024b2a0, gt::world::sub_14024b2a0)
GB_HOOK(0x14024b790, gt::world::sub_14024b790)
GB_HOOK(0x14024b820, gt::world::sub_14024b820)
GB_HOOK(0x14024b8b0, gt::world::sub_14024b8b0)
GB_HOOK(0x14024b920, gt::world::sub_14024b920)
GB_HOOK(0x14024b990, gt::world::sub_14024b990)
GB_HOOK(0x14024ba00, gt::world::sub_14024ba00)
GB_HOOK(0x14024ba80, gt::world::sub_14024ba80)
GB_HOOK(0x14024bac0, gt::world::sub_14024bac0)
GB_HOOK(0x14024bb00, gt::world::sub_14024bb00)
GB_HOOK(0x14024bb80, gt::world::sub_14024bb80)
GB_HOOK(0x14024bbc0, gt::world::sub_14024bbc0)
GB_HOOK(0x14024bbd0, gt::world::sub_14024bbd0)
GB_HOOK(0x14024bc10, gt::world::sub_14024bc10)
GB_HOOK(0x14024bc20, gt::world::sub_14024bc20)
GB_HOOK(0x14024bc60, gt::world::sub_14024bc60)
