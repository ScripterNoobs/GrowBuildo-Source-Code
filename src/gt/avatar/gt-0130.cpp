// Batch gt-0130 (index 129): avatar / players / pets part.
// Translated from text/chunks/1402369c0.asm + ida-full Hex-Rays output; every
// function re-checked against out/cache/text.dis.
//
// These are LTO-specialised libstdc++ instantiations used by the avatar code:
//  * std::function (GCC layout, 0x20 bytes): +0x00 16 bytes functor storage,
//    +0x10 _M_manager(dst, src, op), +0x18 _M_invoker; op 2 == clone,
//    op 3 == destroy.
//  * std::map/_Rb_tree header: +0x00 compare/color, +0x08 header node
//    (+0x08 color, +0x10 root, +0x18 leftmost, +0x20 rightmost), +0x28 count.
//    Node: +0x08 parent, +0x10 left, +0x18 right, +0x20 key.
//  * std::vector: +0x00 start, +0x08 finish, +0x10 end_of_storage.
//  * std::deque<std::string>: +0x00 map, +0x08 map_size, +0x10 start
//    iterator (cur, first, last, node), +0x30 finish iterator.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                    // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                            // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a80(const char* what);                          // std::__throw_out_of_range
[[noreturn]] void sub_140b99a30(const char* what);                          // std::__throw_length_error
void sub_140aecde0(bool insert_left, void* z, void* p, void* header);     // _Rb_tree_insert_and_rebalance
void* sub_140aec1b0(void* node);                                            // _Rb_tree_decrement
void* sub_140aec260(void* node);                                            // _Rb_tree_increment

// original code (specialised _Rb_tree members)
void* sub_14024af00(void* tree, void* hint, void* key_tuple);   // map<string,...>::_M_emplace_hint_unique
void* sub_140241b60(void* tree, void* hint, void* key_tuple);   // map<int,...>::_M_emplace_hint_unique
void* sub_140242250(void* tree, void* hint, void* key_tuple);
void* sub_140242580(void* tree, void* hint, void* key_tuple);
void* sub_140243110(void* tree, void* hint, void* key_tuple);
void* sub_140243430(void* tree, void* hint, void* key_tuple);
void* sub_140243b20(void* tree, void* hint, void* key_tuple);
void* sub_140266900(void* src_root, void* parent, void* node_gen);  // _M_copy<false, _Reuse_or_alloc_node>
void sub_140245420(void* node);                                     // _M_erase (subtree)
struct GbPosPair;
void sub_140270fb0(GbPosPair* out, void* tree, void* hint, std::uint32_t key);  // _M_get_insert_hint_unique_pos
std::uint64_t sub_140373f80(void* dst, void* src, int op);          // trivial std::function manager
void sub_140077ce0(void* ctrl);                                     // _Sp_counted_base::_M_release_last_use_cold
}

struct GbPosPair {
    char* first;
    char* second;
};

namespace gt::avatar {
namespace {

using Manager = std::uint64_t (*)(void* dst, const void* src, int op);

struct Fn {
    std::uint64_t store[2];
    Manager mgr;
    void* inv;
};
static_assert(sizeof(Fn) == 0x20);

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

// std::function copy constructor body (dst is fresh memory).
inline std::uint64_t FnCopyConstruct(Fn* dst, const Fn* src) {
    Manager m = src->mgr;
    dst->mgr = nullptr;
    dst->inv = nullptr;
    dst->store[0] = 0;
    dst->store[1] = 0;
    std::uint64_t r = 0;
    if (m != nullptr) {
        r = m(dst, src, 2);
        dst->mgr = src->mgr;
        dst->inv = src->inv;
    }
    return r;
}

// function(src).swap(*self); returns the old manager's destroy result (or the
// old manager value when no destroy call happens), like the original rax.
inline std::uint64_t FnCopyAssign(Fn* self, const Fn* src, Manager skip_destroy, bool* called) {
    Fn tmp;
    tmp.store[0] = 0;
    tmp.store[1] = 0;
    tmp.mgr = nullptr;
    tmp.inv = nullptr;
    Manager nm = nullptr;
    void* ni = nullptr;
    Manager m = src->mgr;
    if (m != nullptr) {
        m(&tmp, src, 2);
        nm = src->mgr;
        ni = src->inv;
    }
    std::uint64_t s0 = self->store[0];
    std::uint64_t s1 = self->store[1];
    self->store[0] = tmp.store[0];
    self->store[1] = tmp.store[1];
    tmp.store[0] = s0;
    tmp.store[1] = s1;
    Manager om = self->mgr;
    tmp.mgr = om;
    tmp.inv = self->inv;
    self->mgr = nm;
    self->inv = ni;
    *called = false;
    if (om != nullptr && om != skip_destroy) {
        *called = true;
        return om(&tmp, &tmp, 3);
    }
    return reinterpret_cast<std::uint64_t>(om);
}

// std::string::compare core (libstdc++ _S_compare clamp).
inline int StrCmp(const char* a, std::uint64_t na, const char* b, std::uint64_t nb) {
    std::uint64_t n = nb < na ? nb : na;
    if (n != 0) {
        int r = std::memcmp(a, b, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(na - nb);
    if (d > 0x7fffffffLL) return 0x7fffffff;
    if (d < -0x80000000LL) return -0x7fffffff - 1;
    return static_cast<int>(d);
}

// lower_bound for std::map<int, ...> (signed key at node +0x20).
inline char* LowerBoundI32(char* tree, std::int32_t key) {
    char* x = F<char*>(tree, 0x10);
    char* y = tree + 8;
    while (x != nullptr) {
        if (F<std::int32_t>(x, 0x20) < key) {
            x = F<char*>(x, 0x18);
        } else {
            y = x;
            x = F<char*>(x, 0x10);
        }
    }
    return y;
}

inline char* LowerBoundU32(char* tree, std::uint32_t key) {
    char* x = F<char*>(tree, 0x10);
    char* y = tree + 8;
    while (x != nullptr) {
        if (F<std::uint32_t>(x, 0x20) < key) {
            x = F<char*>(x, 0x18);
        } else {
            y = x;
            x = F<char*>(x, 0x10);
        }
    }
    return y;
}

using EmplaceFn = void* (*)(void*, void*, void*);

// map<int, 4-byte value>::operator[](const int&) -> node + 0x24.
inline char* IndexI32(char* tree, const std::int32_t* key, EmplaceFn emplace) {
    char* y;
    if (F<char*>(tree, 0x10) == nullptr) {
        y = tree + 8;
    } else {
        std::int32_t k = *key;
        y = LowerBoundI32(tree, k);
        if (tree + 8 != y && !(k < F<std::int32_t>(y, 0x20))) return y + 0x24;
    }
    const std::int32_t* tup = key;
    y = static_cast<char*>(emplace(tree, y, &tup));
    return y + 0x24;
}

inline char* IndexU32(char* tree, const std::uint32_t* key, EmplaceFn emplace) {
    char* y;
    if (F<char*>(tree, 0x10) == nullptr) {
        y = tree + 8;
    } else {
        std::uint32_t k = *key;
        y = LowerBoundU32(tree, k);
        if (tree + 8 != y && !(k < F<std::uint32_t>(y, 0x20))) return y + 0x24;
    }
    const std::uint32_t* tup = key;
    y = static_cast<char*>(emplace(tree, y, &tup));
    return y + 0x24;
}

// ---- std::map<std::pair<int, unsigned>, int>::operator[] helpers ----------
inline bool PairLess(std::int32_t a1, std::uint32_t a2, std::int32_t b1, std::uint32_t b2) {
    return a1 < b1 || (a1 == b1 && a2 < b2);
}
inline bool KeyLessNode(std::int32_t k1, std::uint32_t k2, const char* n) {
    return PairLess(k1, k2, F<std::int32_t>(n, 0x20), F<std::uint32_t>(n, 0x24));
}
inline bool NodeLessKey(const char* n, std::int32_t k1, std::uint32_t k2) {
    return PairLess(F<std::int32_t>(n, 0x20), F<std::uint32_t>(n, 0x24), k1, k2);
}

struct Pos {
    char* x;
    char* p;
};

inline Pos GetInsertUniquePos(char* tree, std::int32_t k1, std::uint32_t k2) {
    char* header = tree + 8;
    char* x = F<char*>(tree, 0x10);
    char* y = header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = KeyLessNode(k1, k2, x);
        x = comp ? F<char*>(x, 0x10) : F<char*>(x, 0x18);
    }
    char* j = y;
    if (comp) {
        if (j == F<char*>(tree, 0x18)) return Pos{nullptr, y};
        j = static_cast<char*>(sub_140aec1b0(j));
    }
    if (NodeLessKey(j, k1, k2)) return Pos{nullptr, y};
    return Pos{j, nullptr};
}

inline Pos GetInsertHintUniquePos(char* tree, char* pos, std::int32_t k1, std::uint32_t k2) {
    char* header = tree + 8;
    if (pos == header) {
        if (F<std::uint64_t>(tree, 0x28) != 0 && NodeLessKey(F<char*>(tree, 0x20), k1, k2))
            return Pos{nullptr, F<char*>(tree, 0x20)};
        return GetInsertUniquePos(tree, k1, k2);
    }
    if (KeyLessNode(k1, k2, pos)) {
        char* leftmost = F<char*>(tree, 0x18);
        if (pos == leftmost) return Pos{leftmost, leftmost};
        char* before = static_cast<char*>(sub_140aec1b0(pos));
        if (NodeLessKey(before, k1, k2)) {
            if (F<char*>(before, 0x18) == nullptr) return Pos{nullptr, before};
            return Pos{pos, pos};
        }
        return GetInsertUniquePos(tree, k1, k2);
    }
    if (NodeLessKey(pos, k1, k2)) {
        char* rightmost = F<char*>(tree, 0x20);
        if (pos == rightmost) return Pos{nullptr, rightmost};
        char* after = static_cast<char*>(sub_140aec260(pos));
        if (KeyLessNode(k1, k2, after)) {
            if (F<char*>(pos, 0x18) == nullptr) return Pos{nullptr, pos};
            return Pos{after, after};
        }
        return GetInsertUniquePos(tree, k1, k2);
    }
    return Pos{pos, nullptr};
}

}  // namespace

// 0x1402393d0: std::function copy constructor.
std::uint64_t sub_1402393d0(Fn* dst, const Fn* src) { return FnCopyConstruct(dst, src); }

// 0x140239440: std::map<std::string, T>::operator[](const std::string&) -> node + 0x40.
char* sub_140239440(char* tree, const std::uint64_t* key) {
    char* x = F<char*>(tree, 0x10);
    char* header = tree + 8;
    char* y = header;
    if (x != nullptr) {
        const char* kd = reinterpret_cast<const char*>(key[0]);
        std::uint64_t kn = key[1];
        do {
            if (StrCmp(F<const char*>(x, 0x20), F<std::uint64_t>(x, 0x28), kd, kn) >= 0) {
                y = x;
                x = F<char*>(x, 0x10);
            } else {
                x = F<char*>(x, 0x18);
            }
        } while (x != nullptr);
        if (header != y &&
            StrCmp(kd, kn, F<const char*>(y, 0x20), F<std::uint64_t>(y, 0x28)) >= 0)
            return y + 0x40;
    }
    const std::uint64_t* tup = key;
    y = static_cast<char*>(sub_14024af00(tree, y, &tup));
    return y + 0x40;
}

// 0x140239550: std::vector<char>(istreambuf_iterator<char> first, last).
// a2/a3 point at the iterators' streambuf pointers; streambuf: +0x10 gptr,
// +0x18 egptr, vtable +0x48 underflow, +0x50 uflow.
void sub_140239550(char** v, void* const* first, void* const* last) {
    char* s = static_cast<char*>(*first);
    char* e = static_cast<char*>(*last);
    v[2] = nullptr;
    v[0] = nullptr;
    v[1] = nullptr;
    struct Dealloc {
        char** v;
        bool armed = true;
        ~Dealloc() {
            if (armed && v[0] != nullptr) sub_140af1ff0(v[0], static_cast<std::uint64_t>(v[2] - v[0]));
        }
    } dealloc{v};
    try {
        int c;
        bool first_eof;
        if (s == nullptr) {
            if (e == nullptr) goto done;
            c = -1;
            if (F<char*>(e, 0x10) >= F<char*>(e, 0x18)) {
                first_eof = true;
                goto check_last;
            }
            goto push;
        }
    top:
        if (F<char*>(s, 0x10) >= F<char*>(s, 0x18)) {
            c = GB_VCALL(int(void*), s, 0x48)(s);
            if (c == -1) {
                if (e == nullptr) goto done;
                s = nullptr;
                if (F<char*>(e, 0x10) < F<char*>(e, 0x18)) goto push;
                first_eof = true;
                goto check_last;
            }
            if (e != nullptr) goto last_buf;
            goto deref;
        }
        if (e == nullptr) {
            c = static_cast<unsigned char>(*F<char*>(s, 0x10));
            goto push;
        }
    last_buf:
        if (F<char*>(e, 0x10) < F<char*>(e, 0x18)) goto done;
        first_eof = false;
    check_last: {
        int r = GB_VCALL(int(void*), e, 0x48)(e);
        bool last_eof = (r == -1);
        if (last_eof) e = nullptr;
        if (last_eof == first_eof) goto done;
        if (s == nullptr) {
            c = -1;
            goto push;
        }
    }
    deref: {
        char* g = F<char*>(s, 0x10);
        if (g >= F<char*>(s, 0x18)) {
            c = GB_VCALL(int(void*), s, 0x48)(s);
            if (c == -1) s = nullptr;
        } else {
            c = static_cast<unsigned char>(*g);
        }
    }
    push: {
        char* fin = v[1];
        char* eos = v[2];
        if (fin != eos) {
            *fin = static_cast<char>(c);
            v[1] = fin + 1;
        } else {
            char* old = v[0];
            std::uint64_t n = static_cast<std::uint64_t>(fin - old);
            if (n == 0x7fffffffffffffffULL) sub_140b99a30(GB_GP(const char, 0x140bf6820));
            std::uint64_t grow = n != 0 ? n : 1;
            std::uint64_t cap = n + grow;
            if (cap > 0x7fffffffffffffffULL) cap = 0x7fffffffffffffffULL;
            char* p = static_cast<char*>(sub_140af2030(cap));
            p[n] = static_cast<char>(c);
            char* q = p;
            if (n != 0) q = static_cast<char*>(std::memcpy(p, old, n));
            char* nf = q + n + 1;
            if (old != nullptr) sub_140af1ff0(old, static_cast<std::uint64_t>(eos - old));
            v[0] = q;
            v[1] = nf;
            v[2] = q + cap;
        }
        char* g = F<char*>(s, 0x10);
        if (g < F<char*>(s, 0x18)) {
            F<char*>(s, 0x10) = g + 1;
        } else {
            GB_VCALL(int(void*), s, 0x50)(s);
        }
        goto top;
    }
    done:;
    } catch (...) {
        if (v[0] != v[1]) v[1] = v[0];
        throw;
    }
    dealloc.armed = false;
}

// 0x1402397d0: std::map<int, T>::at(int) -> node + 0x28.
char* sub_1402397d0(char* tree, std::int32_t key) {
    if (F<char*>(tree, 0x10) != nullptr) {
        char* y = LowerBoundI32(tree, key);
        if (tree + 8 != y && !(key < F<std::int32_t>(y, 0x20))) return y + 0x28;
    }
    sub_140b99a80(GB_GP(const char, 0x140bf683a));  // "map::at"
}

// 0x140239850: std::map<int, T>::operator[] for the constant key 7 (constprop);
// keyp points at that key. -> node + 0x28.
char* sub_140239850(char* tree, const std::int32_t* keyp) {
    char* y = tree + 8;
    if (F<char*>(tree, 0x10) != nullptr) {
        y = LowerBoundI32(tree, 7);
        if (tree + 8 != y && !(7 < F<std::int32_t>(y, 0x20))) return y + 0x28;
    }
    const std::int32_t* tup = keyp;
    y = static_cast<char*>(sub_140241b60(tree, y, &tup));
    return y + 0x28;
}

// 0x1402398d0 / 0x140239960 / 0x140239c30 / 0x140239cc0: std::map<int, int-sized>::operator[].
char* sub_1402398d0(char* tree, const std::int32_t* key) { return IndexI32(tree, key, &sub_140242250); }
char* sub_140239960(char* tree, const std::int32_t* key) { return IndexI32(tree, key, &sub_140242580); }
char* sub_140239c30(char* tree, const std::int32_t* key) { return IndexI32(tree, key, &sub_140243110); }
char* sub_140239cc0(char* tree, const std::int32_t* key) { return IndexI32(tree, key, &sub_140243430); }
// 0x140239d40: same with an unsigned key.
char* sub_140239d40(char* tree, const std::uint32_t* key) { return IndexU32(tree, key, &sub_140243b20); }

// 0x1402399e0: std::map<unsigned, T>::at(unsigned) -> node + 0x28.
char* sub_1402399e0(char* tree, std::uint32_t key) {
    if (F<char*>(tree, 0x10) != nullptr) {
        char* y = LowerBoundU32(tree, key);
        if (tree + 8 != y && !(key < F<std::uint32_t>(y, 0x20))) return y + 0x28;
    }
    sub_140b99a80(GB_GP(const char, 0x140bf683a));  // "map::at"
}

// 0x140239a50 / 0x14023a1d0 / 0x14023a880: std::function::operator=(const function&).
std::uint64_t sub_140239a50(Fn* self, const Fn* src) {
    bool called;
    return FnCopyAssign(self, src, nullptr, &called);
}
std::uint64_t sub_14023a1d0(Fn* self, const Fn* src) {
    bool called;
    return FnCopyAssign(self, src, nullptr, &called);
}
std::uint64_t sub_14023a880(Fn* self, const Fn* src) {
    bool called;
    return FnCopyAssign(self, src, nullptr, &called);
}
// 0x14023a930: same, returns *this.
Fn* sub_14023a930(Fn* self, const Fn* src) {
    bool called;
    FnCopyAssign(self, src, nullptr, &called);
    return self;
}
// 0x140239b70: same, the destroy call of the trivial manager 0x140373f80 is elided.
std::uint64_t sub_140239b70(Fn* self, const Fn* src) {
    bool called;
    return FnCopyAssign(self, src, reinterpret_cast<Manager>(&sub_140373f80), &called);
}

// 0x140239b00 / 0x14023a3f0: std::function copy constructors.
std::uint64_t sub_140239b00(Fn* dst, const Fn* src) { return FnCopyConstruct(dst, src); }
std::uint64_t sub_14023a3f0(Fn* dst, const Fn* src) { return FnCopyConstruct(dst, src); }

// 0x140239dc0: std::map<std::pair<int, unsigned>, int>::operator[] -> node + 0x28.
char* sub_140239dc0(char* tree, const std::int32_t* key) {
    char* header = tree + 8;
    char* pos = header;
    if (F<char*>(tree, 0x10) != nullptr) {
        std::int32_t k1 = key[0];
        std::uint32_t k2 = static_cast<std::uint32_t>(key[1]);
        char* x = F<char*>(tree, 0x10);
        do {
            if (NodeLessKey(x, k1, k2)) {
                x = F<char*>(x, 0x18);
            } else {
                pos = x;
                x = F<char*>(x, 0x10);
            }
        } while (x != nullptr);
        if (header != pos && !KeyLessNode(k1, k2, pos)) return pos + 0x28;
    }
    char* z = static_cast<char*>(sub_140af2030(48));
    F<std::int32_t>(z, 0x28) = 0;
    F<std::uint64_t>(z, 0x20) = *reinterpret_cast<const std::uint64_t*>(key);
    std::int32_t k1 = F<std::int32_t>(z, 0x20);
    std::uint32_t k2 = F<std::uint32_t>(z, 0x24);
    Pos r = GetInsertHintUniquePos(tree, pos, k1, k2);
    if (r.p != nullptr) {
        bool left = r.x != nullptr || r.p == header || KeyLessNode(k1, k2, r.p);
        sub_140aecde0(left, z, r.p, header);
        ++F<std::uint64_t>(tree, 0x28);
        return z + 0x28;
    }
    sub_140af1ff0(z, 48);
    return r.x + 0x28;
}

// 0x14023a280: std::map<K, V> (48-byte nodes) copy assignment with
// _Reuse_or_alloc_node.
void sub_14023a280(char* self, const char* other) {
    if (self == other) return;
    struct ReuseOrAlloc {
        char* root;
        char* nodes;
        char* tree;
    } roan;
    char* header = self + 8;
    char* root = F<char*>(self, 0x10);
    char* nodes = F<char*>(self, 0x20);
    roan.tree = self;
    roan.root = root;
    roan.nodes = nodes;
    if (root != nullptr) {
        char* l = F<char*>(nodes, 0x10);
        F<char*>(root, 0x08) = nullptr;
        if (l != nullptr) roan.nodes = l;
    } else {
        roan.nodes = nullptr;
    }
    F<char*>(self, 0x10) = nullptr;
    F<char*>(self, 0x18) = header;
    F<char*>(self, 0x20) = header;
    F<std::uint64_t>(self, 0x28) = 0;
    char* src_root = F<char*>(other, 0x10);
    if (src_root != nullptr) {
        char* nr = static_cast<char*>(sub_140266900(src_root, header, &roan));
        char* m = nr;
        char* t;
        do {
            t = m;
            m = F<char*>(m, 0x10);
        } while (m != nullptr);
        F<char*>(self, 0x18) = t;
        m = nr;
        do {
            t = m;
            m = F<char*>(m, 0x18);
        } while (m != nullptr);
        std::uint64_t cnt = F<std::uint64_t>(other, 0x28);
        F<char*>(self, 0x20) = t;
        F<char*>(self, 0x10) = nr;
        F<std::uint64_t>(self, 0x28) = cnt;
    }
    char* x = roan.root;
    while (x != nullptr) {
        sub_140245420(F<char*>(x, 0x18));
        char* y = x;
        x = F<char*>(x, 0x10);
        sub_140af1ff0(y, 48);
    }
}

// 0x14023a460 / 0x14023a5b0: std::map<unsigned, 36-byte value>::operator[] -> node + 0x24.
namespace {
inline char* IndexU32Big(char* tree, const std::uint32_t* key) {
    char* header = tree + 8;
    char* y = header;
    if (F<char*>(tree, 0x10) != nullptr) {
        y = LowerBoundU32(tree, *key);
        if (header != y && !(*key < F<std::uint32_t>(y, 0x20))) return y + 0x24;
    }
    char* z = static_cast<char*>(sub_140af2030(0x48));
    F<std::uint32_t>(z, 0x24) = 0;
    std::uint32_t k = *key;
    std::memset(z + 0x28, 0, 16);
    std::memset(z + 0x34, 0, 16);
    F<std::uint32_t>(z, 0x20) = k;
    GbPosPair r;
    sub_140270fb0(&r, tree, y, k);
    if (r.second != nullptr) {
        bool left = r.first != nullptr || header == r.second;
        if (!left) left = k < F<std::uint32_t>(r.second, 0x20);
        sub_140aecde0(left, z, r.second, header);
        ++F<std::uint64_t>(tree, 0x28);
        return z + 0x24;
    }
    sub_140af1ff0(z, 0x48);
    return r.first + 0x24;
}
}  // namespace
char* sub_14023a460(char* tree, const std::uint32_t* key) { return IndexU32Big(tree, key); }
char* sub_14023a5b0(char* tree, const std::uint32_t* key) { return IndexU32Big(tree, key); }

// 0x14023a6f0: std::deque<std::string>::~deque().
namespace {
inline void StrDestroy(std::uint64_t* s) {
    if (reinterpret_cast<std::uint64_t*>(s[0]) != s + 2) sub_140af1ff0(reinterpret_cast<void*>(s[0]), s[2] + 1);
}
}  // namespace
void sub_14023a6f0(std::uint64_t* d) {
    std::uint64_t** fin_node = reinterpret_cast<std::uint64_t**>(d[9]);
    std::uint64_t* fin_cur = reinterpret_cast<std::uint64_t*>(d[6]);
    std::uint64_t* fin_first = reinterpret_cast<std::uint64_t*>(d[7]);
    std::uint64_t* st_cur = reinterpret_cast<std::uint64_t*>(d[2]);
    std::uint64_t* st_last = reinterpret_cast<std::uint64_t*>(d[4]);
    std::uint64_t** st_node = reinterpret_cast<std::uint64_t**>(d[5]);
    std::uint64_t** n = st_node + 1;
    if (n < fin_node) {
        do {
            std::uint64_t* s = *n;
            std::uint64_t* e = reinterpret_cast<std::uint64_t*>(reinterpret_cast<char*>(*n) + 512);
            do {
                StrDestroy(s);
                s += 4;
            } while (e != s);
            ++n;
        } while (n < fin_node);
    }
    if (n < fin_node || st_node != fin_node) {
        for (; st_last != st_cur; st_cur += 4) StrDestroy(st_cur);
        for (; fin_cur != fin_first; fin_first += 4) StrDestroy(fin_first);
    } else {
        for (; st_cur != fin_cur; st_cur += 4) StrDestroy(st_cur);
    }
    void* map = reinterpret_cast<void*>(d[0]);
    if (map != nullptr) {
        std::uint64_t** p = reinterpret_cast<std::uint64_t**>(d[5]);
        std::uint64_t** end = reinterpret_cast<std::uint64_t**>(d[9] + 8);
        if (p < end) {
            do {
                std::uint64_t* b = *p++;
                sub_140af1ff0(b, 512);
            } while (p < end);
            map = reinterpret_cast<void*>(d[0]);
        }
        sub_140af1ff0(map, 8 * d[1]);
    }
}

// 0x14023a9e0: std::vector<char>(const char* p, std::size_t n) from a {ptr, len} pair.
void sub_14023a9e0(char** v, const std::int64_t* src) {
    std::int64_t n = src[1];
    const char* p = reinterpret_cast<const char*>(src[0]);
    v[2] = nullptr;
    v[0] = nullptr;
    v[1] = nullptr;
    if (n < 0) sub_140b99a30(GB_GP(const char, 0x140bf6848));
    if (n != 0) {
        char* m = static_cast<char*>(sub_140af2030(static_cast<std::uint64_t>(n)));
        v[1] = m;
        v[0] = m;
        v[2] = m + n;
        std::memcpy(m, p, static_cast<std::uint64_t>(n));
        v[1] = m + n;
    } else {
        v[0] = nullptr;
        v[2] = nullptr;
        v[1] = nullptr;
    }
}

// 0x14023aa90: std::vector<4-byte T>::operator=(const vector&).
void sub_14023aa90(char** self, char* const* other) {
    if (other == self) return;
    char* sf = other[1];
    char* dst = self[0];
    char* ss = other[0];
    std::int64_t n = sf - ss;
    std::uint64_t cap = static_cast<std::uint64_t>(self[2] - dst);
    char* res;
    if (cap < static_cast<std::uint64_t>(n)) {
        char* p = static_cast<char*>(sub_140af2030(static_cast<std::uint64_t>(n)));
        char* q = static_cast<char*>(std::memcpy(p, ss, static_cast<std::uint64_t>(n)));
        if (dst != nullptr) sub_140af1ff0(dst, cap);
        self[0] = q;
        self[2] = q + n;
        res = q + n;
    } else {
        std::int64_t sz = self[1] - dst;
        if (static_cast<std::uint64_t>(sz) < static_cast<std::uint64_t>(n)) {
            char* fin = self[1];
            if (sz > 4) {
                std::memmove(dst, ss, static_cast<std::uint64_t>(sz));
                fin = self[1];
                dst = self[0];
                sz = fin - dst;
                sf = other[1];
                ss = other[0];
            } else if (sz == 4) {
                *reinterpret_cast<std::uint32_t*>(dst) = *reinterpret_cast<const std::uint32_t*>(ss);
            }
            const char* from = ss + sz;
            std::int64_t rest = sf - from;
            res = dst + n;
            if (rest > 0) {
                std::memcpy(fin, from, static_cast<std::uint64_t>(rest));
                res = self[0] + n;
            }
        } else if (n > 4) {
            std::memmove(dst, ss, static_cast<std::uint64_t>(n));
            res = self[0] + n;
        } else {
            res = dst + n;
            if (n == 4) *reinterpret_cast<std::uint32_t*>(dst) = *reinterpret_cast<const std::uint32_t*>(ss);
        }
    }
    self[1] = res;
}

// 0x14023abe0: std::vector<gt::WorldTileData>::resize(n) (element 0xf8 bytes:
// shared_ptrs {+0x28,+0x30} {+0x38,+0x40} {+0x48,+0x50}, std::string +0x60
// and +0x80, std::vector +0xa8, default word +0xf2 from 0x140b9b000).
namespace {
inline void SpRelease(char* c) {
    if (c == nullptr) return;
    if (F<std::uint64_t>(c, 8) == 0x100000001ull) {
        F<std::uint64_t>(c, 8) = 0;
        GB_VCALL(void(void*), c, 0x10)(c);
        GB_VCALL(void(void*), c, 0x18)(c);
    } else if (__atomic_sub_fetch(&F<std::int32_t>(c, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(c);
    }
}
inline void StrFree(char* s) {
    char* p = F<char*>(s, 0);
    if (p != s + 0x10) sub_140af1ff0(p, F<std::uint64_t>(s, 0x10) + 1);
}
inline void TileDestroy(char* t) {
    char* v = F<char*>(t, 0xa8);
    if (v != nullptr) sub_140af1ff0(v, static_cast<std::uint64_t>(F<char*>(t, 0xb8) - v));
    StrFree(t + 0x80);
    StrFree(t + 0x60);
    SpRelease(F<char*>(t, 0x50));
    SpRelease(F<char*>(t, 0x40));
    SpRelease(F<char*>(t, 0x30));
}
inline void TileDefault(char* t, std::uint16_t w) {
    std::memset(t, 0, 0xf8);
    F<std::uint16_t>(t, 0xf2) = w;
    F<char*>(t, 0x60) = t + 0x70;
    F<char*>(t, 0x80) = t + 0x90;
}
inline void StrMove(char* d, char* s) {
    F<char*>(d, 0) = d + 0x10;
    char* sp = F<char*>(s, 0);
    if (sp != s + 0x10) {
        F<char*>(d, 0) = sp;
        F<std::uint64_t>(d, 0x10) = F<std::uint64_t>(s, 0x10);
    } else {
        std::memcpy(d + 0x10, s + 0x10, static_cast<std::uint32_t>(F<std::uint64_t>(s, 8) + 1));
    }
    F<std::uint64_t>(d, 8) = F<std::uint64_t>(s, 8);
    F<char*>(s, 0) = s + 0x10;
    F<char>(s, 0x10) = 0;
    F<std::uint64_t>(s, 8) = 0;
}
inline void TileMove(char* d, char* s) {
    F<std::uint32_t>(d, 0x00) = F<std::uint32_t>(s, 0x00);
    std::memcpy(d + 4, s + 4, 16);
    F<std::uint64_t>(d, 0x14) = F<std::uint64_t>(s, 0x14);
    F<std::uint8_t>(d, 0x1c) = F<std::uint8_t>(s, 0x1c);
    F<std::uint32_t>(d, 0x20) = F<std::uint32_t>(s, 0x20);
    for (std::uintptr_t o = 0x28; o <= 0x50; o += 8) {
        F<std::uint64_t>(d, o) = F<std::uint64_t>(s, o);
        F<std::uint64_t>(s, o) = 0;
    }
    F<std::uint32_t>(d, 0x58) = F<std::uint32_t>(s, 0x58);
    StrMove(d + 0x60, s + 0x60);
    StrMove(d + 0x80, s + 0x80);
    F<std::uint8_t>(d, 0xa0) = F<std::uint8_t>(s, 0xa0);
    std::memcpy(d + 0xa8, s + 0xa8, 16);
    F<std::uint64_t>(d, 0xb8) = F<std::uint64_t>(s, 0xb8);
    F<std::uint64_t>(s, 0xb8) = 0;
    F<std::uint64_t>(s, 0xa8) = 0;
    F<std::uint8_t>(d, 0xc0) = F<std::uint8_t>(s, 0xc0);
    std::memcpy(d + 0xc2, s + 0xc2, 4);
    F<std::uint32_t>(d, 0xc8) = F<std::uint32_t>(s, 0xc8);
    F<std::uint8_t>(d, 0xcc) = F<std::uint8_t>(s, 0xcc);
    F<std::uint64_t>(d, 0xd0) = F<std::uint64_t>(s, 0xd0);
    F<std::uint8_t>(d, 0xd8) = F<std::uint8_t>(s, 0xd8);
    std::memcpy(d + 0xdc, s + 0xdc, 8);
    F<std::uint8_t>(d, 0xe4) = F<std::uint8_t>(s, 0xe4);
    F<std::uint64_t>(d, 0xe8) = F<std::uint64_t>(s, 0xe8);
    F<std::uint8_t>(d, 0xf0) = F<std::uint8_t>(s, 0xf0);
    F<std::uint16_t>(d, 0xf2) = F<std::uint16_t>(s, 0xf2);
}
}  // namespace

void sub_14023abe0(char** v, std::uint64_t n) {
    char* fin = v[1];
    char* start = v[0];
    std::int64_t bytes = fin - start;
    std::uint64_t size = static_cast<std::uint64_t>(bytes >> 3) * 0xef7bdef7bdef7bdfull;
    if (size >= n) {
        if (n < size) {
            char* ne = start + n * 0xf8;
            if (ne != fin) {
                for (char* t = ne; t != fin; t += 0xf8) TileDestroy(t);
                v[1] = ne;
            }
        }
        return;
    }
    char* eos = v[2];
    std::uint64_t add = n - size;
    if (static_cast<std::uint64_t>((eos - fin) >> 3) * 0xef7bdef7bdef7bdfull >= add) {
        std::uint16_t w = *GB_G(std::uint16_t*, 0x140d055c0);
        char* t = v[1];
        std::uint64_t k = add;
        do {
            TileDefault(t, w);
            t += 0xf8;
        } while (--k != 0);
        v[1] = fin + add * 0xf8;
        return;
    }
    if (0x84210842108421ull - size < add) sub_140b99a30(GB_GP(const char, 0x140bf6879));  // "vector::_M_default_append"
    std::uint64_t grow = size >= add ? size : add;
    std::uint64_t cap_bytes = (size + grow) * 0xf8;
    char* nb = static_cast<char*>(sub_140af2030(cap_bytes));
    std::uint16_t w = *GB_G(std::uint16_t*, 0x140d055c0);
    char* t = nb + bytes;
    char* te = t + add * 0xf8;
    do {
        TileDefault(t, w);
        t += 0xf8;
    } while (t != te);
    if (fin != start) {
        char* d = nb;
        for (char* s = start;; s += 0xf8, d += 0xf8) {
            TileMove(d, s);
            TileDestroy(s);
            if (fin == s + 0xf8) break;
        }
        eos = v[2];
    }
    if (start != nullptr) sub_140af1ff0(start, static_cast<std::uint64_t>(eos - start));
    v[0] = nb;
    v[2] = nb + cap_bytes;
    v[1] = nb + n * 0xf8;
}

}  // namespace gt::avatar

GB_HOOK(0x1402393d0, gt::avatar::sub_1402393d0)
GB_HOOK(0x140239440, gt::avatar::sub_140239440)
GB_HOOK(0x140239550, gt::avatar::sub_140239550)
GB_HOOK(0x1402397d0, gt::avatar::sub_1402397d0)
GB_HOOK(0x140239850, gt::avatar::sub_140239850)
GB_HOOK(0x1402398d0, gt::avatar::sub_1402398d0)
GB_HOOK(0x140239960, gt::avatar::sub_140239960)
GB_HOOK(0x1402399e0, gt::avatar::sub_1402399e0)
GB_HOOK(0x140239a50, gt::avatar::sub_140239a50)
GB_HOOK(0x140239b00, gt::avatar::sub_140239b00)
GB_HOOK(0x140239b70, gt::avatar::sub_140239b70)
GB_HOOK(0x140239c30, gt::avatar::sub_140239c30)
GB_HOOK(0x140239cc0, gt::avatar::sub_140239cc0)
GB_HOOK(0x140239d40, gt::avatar::sub_140239d40)
GB_HOOK(0x140239dc0, gt::avatar::sub_140239dc0)
GB_HOOK(0x14023a1d0, gt::avatar::sub_14023a1d0)
GB_HOOK(0x14023a280, gt::avatar::sub_14023a280)
GB_HOOK(0x14023a3f0, gt::avatar::sub_14023a3f0)
GB_HOOK(0x14023a460, gt::avatar::sub_14023a460)
GB_HOOK(0x14023a5b0, gt::avatar::sub_14023a5b0)
GB_HOOK(0x14023a6f0, gt::avatar::sub_14023a6f0)
GB_HOOK(0x14023a880, gt::avatar::sub_14023a880)
GB_HOOK(0x14023a930, gt::avatar::sub_14023a930)
GB_HOOK(0x14023a9e0, gt::avatar::sub_14023a9e0)
GB_HOOK(0x14023aa90, gt::avatar::sub_14023aa90)
GB_HOOK(0x14023abe0, gt::avatar::sub_14023abe0)
