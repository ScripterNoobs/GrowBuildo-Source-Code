// Batch gt-0155 (index 154): world / tiles / rendering helpers.
//
//  0x140266190  std::function invoker: GT_VERIFY_AVATAR_GEOMETRY self-test
//               (actual Hover Platform raw offset vs retained producer).
//  0x140266520  std::function invoker: per-frame render stage counters into
//               std::map<int, ...> at world+0x538/+0x5f8 and the
//               GT_VERIFY_RENDER_FRAME self-test.
//  0x140266900  std::_Rb_tree<...>::_M_copy<_Reuse_or_alloc_node> (48-byte node,
//  0x140266e30  16-byte value), two instantiations (different _M_erase).
//  0x140266b40  std::_Rb_tree<uint32,...>::_M_get_insert_hint_unique_pos
//               (key passed by value).
//  0x140268250  std::function manager for NativeWorldView::DrawOwnedAvatar(...)
//               ::{lambda()#8} (heap-stored 0x78-byte functor: std::string + POD).
//  0x140268360  std::function invoker: draws up to 5 attached item sprites.
//  0x140268b30..0x140268f40  App singleton (refptr 0x140d04b70 -> 0x140dec030,
//               0x115f0 bytes, constructor 0x1400111d0) accessors.
//
// Not converted in this pass: 0x140267070 (see manifest).
//
// Function-local static std::set<uint32_t> objects (guards 0x140dee288 /
// 0x140dee280, refptrs 0x140d095f0 / 0x140d09600) use the libstdc++
// _Rb_tree layout: +0x08 header {color,parent,left,right}, +0x28 count.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* msg);                    // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // ~logic_error
int sub_140af2500(void* guard);                                   // __cxa_guard_acquire
void sub_140af2630(void* guard);                                  // __cxa_guard_release
int sub_140001460(void (*fn)());                                  // atexit
void sub_140acf650(void* str);                                    // string::_M_dispose
void sub_1400883a0(void* str, const char* s, std::uint64_t n);   // string::_M_construct<true>
std::uint64_t sub_140a3ad40(const void* str, char c, std::uint64_t pos);  // string::find(char, size_t)
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
void* memcpy(void* d, const void* s, std::uint64_t n);            // CRT import
char* getenv(const char* name);                                   // CRT import

// game / engine
void sub_1400111d0(void* app);                                    // App constructor (0x115f0 bytes)
void* sub_140008d50();                                            // App singleton getter
void* sub_14030d300();                                            // audio manager singleton
void sub_140305160(const char* fmt, ...);                         // self-test logger
std::uint32_t sub_1407ca770(void* obj, std::uint32_t id);         // raw 32-bit stage value
void* sub_14079cd50(void* a, void* b, void* c);
void* sub_1401d0950(void* p);
void sub_1407907d0(void* p);
void* sub_140265e90(void* set, void* hint, std::uint32_t key);    // set<uint32>::insert at hint
void* sub_140243110(void* map, void* hint, void* key_tuple);      // map<int,..>::emplace_hint
void* sub_140243430(void* map, void* hint, void* key_tuple);      // map<int,..>::emplace_hint
void sub_1401b03c0();                                             // static set dtor (atexit)
void sub_1401b0400();                                             // static set dtor (atexit)
void sub_140245420(void* node);                                   // _Rb_tree::_M_erase
void sub_140245ac0(void* node);                                   // _Rb_tree::_M_erase
void* sub_140266900(void* x, void* p, void* gen);
void* sub_140266e30(void* x, void* p, void* gen);
std::int32_t sub_140792010(void* obj, std::uint32_t slot, void* db);
std::uint8_t sub_14073eb40(void* item, std::uint64_t key);
bool sub_1407495d0(void* str);
void* sub_1401943f0(void* self, void* name);
void sub_1405e01a0(void* obj, float x, float y, std::int32_t a4, std::int32_t a5, void* scale,
                   std::int32_t a7, std::int32_t a8, float a9, void* pos, bool a11, bool a12,
                   std::int64_t a13, void* a14);
}

// Functions returning std::string through the hidden result pointer.
std::string gb_sub_14073ed60(void* item) asm("sub_14073ed60");
std::string gb_sub_140085a30(const char* lhs, const std::string* rhs) asm("sub_140085a30");

namespace gt::world {
namespace {

template <typename T>
inline T& At(const void* p, std::uint64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(p) + off);
}

inline float Bits(std::uint32_t v) {
    float f;
    std::memcpy(&f, &v, sizeof f);
    return f;
}

// App singleton through the original refptr slot (0x140d04b70 -> 0x140dec030).
struct AppAllocGuard {
    void* p;
    ~AppAllocGuard() {
        if (p != nullptr) sub_140af1ff0(p, 0x115f0);
    }
};
inline char* App() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        AppAllocGuard g{app};
        sub_1400111d0(app);
        g.p = nullptr;
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

struct ExceptionGuard {
    void* e;
    ~ExceptionGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// Function-local static std::set<uint32_t>: construct the empty tree.
inline void InitStaticSet(char* set) {
    char* hdr = set + 8;
    At<std::uint32_t>(set, 0x08) = 0;
    At<char*>(set, 0x20) = hdr;
    At<std::uint64_t>(set, 0x28) = 0;
    At<char*>(set, 0x10) = nullptr;
    At<char*>(set, 0x18) = hdr;
}

// lower_bound on a set<uint32_t>; returns true when `key` is already present.
inline bool StaticSetFind(char* set, std::uint32_t key, char** hint) {
    char* y = set + 8;
    char* x = At<char*>(set, 0x10);
    if (x == nullptr) {
        *hint = y;
        return false;
    }
    while (x != nullptr) {
        if (At<std::uint32_t>(x, 0x20) < key) {
            x = At<char*>(x, 0x18);
        } else {
            y = x;
            x = At<char*>(x, 0x10);
        }
    }
    *hint = y;
    if (y == set + 8) return false;
    return !(key < At<std::uint32_t>(y, 0x20));
}

inline char* StageOwner(char* holder) {
    char* r = At<char*>(holder, 0x1470);
    char* o = At<char*>(r, 0x1200);
    if (o == nullptr) o = r;
    return o;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140266190: GT_VERIFY_AVATAR_GEOMETRY check (std::function invoker).
void sub_140266190(void*** closure) {
    void** c = *closure;
    if (getenv(GB_GP(const char, 0x140c01ae5)) == nullptr) return;
    char* w = static_cast<char*>(c[0]);
    if (At<std::uint8_t>(StageOwner(w), 0xe08) == 0) return;
    if (At<std::uint8_t>(c[1], 0x78) == 0) return;
    char* p2 = static_cast<char*>(c[2]);
    if (!(At<float>(p2, 0x124c) != 0.0f || At<float>(p2, 0x1250) != 0.0f)) return;
    char* p3 = static_cast<char*>(c[3]);
    char* t = static_cast<char*>(sub_14079cd50(At<void*>(w, 0x12b8), p3 + 0xc0, p3 + 0x8));
    if (t == nullptr) return;
    if (At<std::uint16_t>(t, 0x14) != 0x11c2) return;

    p2 = static_cast<char*>(c[2]);
    char* zoom = static_cast<char*>(sub_1401d0950(p2));
    const float wx = At<float>(p2, 0x124c);
    const float zx = wx / At<float>(zoom, 0x8);
    float zy = 2.0f + At<float>(p2, 0x1250);
    zy = zy / At<float>(zoom, 0xc);
    const float ox = Bits(sub_1407ca770(At<void*>(w, 0x1470), 0xdfc));
    bool ok = zx == ox;
    if (ok) {
        const float oy = Bits(sub_1407ca770(At<void*>(w, 0x1470), 0xe00));
        ok = zy == oy;
    }
    if (!ok) {
        void* e = sub_140af2120(0x10);
        {
            ExceptionGuard g{e};
            sub_140aa5ba0(e, GB_GP(const char, 0x140c01b00));
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }

    if (GB_G(std::uint8_t, 0x140dee288) == 0) {
        if (sub_140af2500(GB_GP(void, 0x140dee288)) != 0) {
            InitStaticSet(GB_G(char*, 0x140d095f0));
            sub_140001460(&sub_1401b03c0);
            sub_140af2630(GB_GP(void, 0x140dee288));
        }
    }
    char* set = GB_G(char*, 0x140d095f0);
    const std::uint32_t key =
        sub_1407ca770(At<void*>(static_cast<char*>(c[0]), 0x1470), 0x111c);
    char* hint;
    if (StaticSetFind(set, key, &hint)) return;
    sub_140265e90(set, hint, key);

    const double oy = static_cast<double>(Bits(sub_1407ca770(At<void*>(w, 0x1470), 0xe00)));
    const double ox2 = static_cast<double>(Bits(sub_1407ca770(At<void*>(w, 0x1470), 0xdfc)));
    char* p2c = static_cast<char*>(c[2]);
    const double zoomx = static_cast<double>(At<float>(zoom, 0x8));
    const double wy = static_cast<double>(At<float>(p2c, 0x1250));
    const double zoomy = static_cast<double>(At<float>(zoom, 0xc));
    const double wxd = static_cast<double>(At<float>(p2c, 0x124c));
    const std::uint32_t flag = At<std::uint8_t>(StageOwner(static_cast<char*>(c[0])), 0xe08);
    sub_140305160(GB_GP(const char, 0x140c01b50), flag, wxd, wy, zoomx, zoomy, ox2, oy);
}

// ---------------------------------------------------------------------------
// 0x140266520: render-frame stage counters + GT_VERIFY_RENDER_FRAME check.
namespace {
template <std::uint64_t kHdr, std::uint64_t kBase>
inline char* StageMapEntry(char* c0, char* c3, void* (*emplace)(void*, void*, void*)) {
    char* hdr = c0 + kHdr;
    char* x = At<char*>(c0, kHdr + 8);
    char* y = hdr;
    if (x != nullptr) {
        const std::int32_t k = At<std::int32_t>(c3, 0x20);
        while (x != nullptr) {
            if (k > At<std::int32_t>(x, 0x20)) {
                x = At<char*>(x, 0x18);
            } else {
                y = x;
                x = At<char*>(x, 0x10);
            }
        }
        if (y != hdr && !(k < At<std::int32_t>(y, 0x20))) return y;
    }
    void* key_ref = c3 + 0x20;
    return static_cast<char*>(emplace(c0 + kBase, y, &key_ref));
}
}  // namespace

void sub_140266520(void*** closure) {
    void** c = *closure;
    {
        const std::uint8_t v = *static_cast<std::uint8_t*>(c[1]);
        void* p = c[2];
        At<std::uint8_t>(c[0], 0x850) = v;
        sub_1407907d0(p);
    }
    {
        char* c2 = static_cast<char*>(c[2]);
        char* c3 = static_cast<char*>(c[3]);
        char* a = At<char*>(c2, 0x12b8);
        char* b = At<char*>(c2, 0x1488);
        At<std::uint8_t>(c3, 0x2c8) = At<std::uint8_t>(a, 0x85) != 0;
        At<std::uint8_t>(c3, 0x2ca) = At<std::uint8_t>(b, 0x74);
    }
    std::int32_t action = *static_cast<std::int32_t*>(c[4]);
    if (action == 8) {
        char* n = StageMapEntry<0x540, 0x538>(static_cast<char*>(c[0]), static_cast<char*>(c[3]),
                                             &sub_140243110);
        At<std::int32_t>(n, 0x24) += 1;
        char* s = At<char*>(c[2], 0x1470);
        char* o = At<char*>(s, 0x1200);
        if (o == nullptr) o = s;
        At<std::uint32_t>(n, 0x28) = At<std::uint8_t>(o, 0xe24);
        At<std::uint32_t>(n, 0x2c) = sub_1407ca770(s, 0xe54);
        At<std::uint32_t>(n, 0x30) = sub_1407ca770(At<void*>(c[2], 0x1470), 0xe58);
        action = *static_cast<std::int32_t*>(c[4]);
    }
    if (action == 0x13) {
        char* n = StageMapEntry<0x600, 0x5f8>(static_cast<char*>(c[0]), static_cast<char*>(c[3]),
                                             &sub_140243430);
        At<std::int32_t>(n, 0x3c) += 1;
        char* s = At<char*>(c[2], 0x1470);
        char* o = At<char*>(s, 0x1200);
        if (o == nullptr) o = s;
        At<std::uint32_t>(n, 0x40) = At<std::uint8_t>(o, 0xe24);
        At<std::uint32_t>(n, 0x44) = sub_1407ca770(s, 0xe54);
        At<std::uint32_t>(n, 0x48) = sub_1407ca770(At<void*>(c[2], 0x1470), 0xe58);
    }
    if (getenv(GB_GP(const char, 0x140c01bd7)) == nullptr) return;
    if (GB_G(std::uint8_t, 0x140dee280) == 0) {
        if (sub_140af2500(GB_GP(void, 0x140dee280)) != 0) {
            InitStaticSet(GB_G(char*, 0x140d09600));
            sub_140001460(&sub_1401b0400);
            sub_140af2630(GB_GP(void, 0x140dee280));
        }
    }
    char* set = GB_G(char*, 0x140d09600);
    const std::uint32_t key = sub_1407ca770(At<void*>(c[2], 0x1470), 0x111c);
    char* hint;
    if (StaticSetFind(set, key, &hint)) return;
    sub_140265e90(set, hint, key);

    char* c0 = static_cast<char*>(c[0]);
    const double wy = static_cast<double>(At<float>(c0, 0x1250));
    const double wx = static_cast<double>(At<float>(c0, 0x124c));
    const std::uint32_t timer = sub_1407ca770(At<void*>(c[2], 0x1470), 0xe64);
    const std::uint32_t act = *static_cast<std::uint32_t*>(c[4]);
    const std::uint32_t ea8 = sub_1407ca770(At<void*>(c[2], 0x1470), 0xea8);
    const std::int32_t net = At<std::int32_t>(c[3], 0x20);
    sub_140305160(GB_GP(const char, 0x140c01bf0), net, ea8, act, timer, wx, wy);
}

// ---------------------------------------------------------------------------
// 0x140266900 / 0x140266e30: _Rb_tree::_M_copy<false, _Reuse_or_alloc_node>.
namespace {
struct RbNode48 {
    std::int32_t color;     // +0x00
    std::uint32_t pad_04;
    RbNode48* parent;       // +0x08
    RbNode48* left;         // +0x10
    RbNode48* right;        // +0x18
    std::uint8_t value[16]; // +0x20
};
static_assert(offsetof(RbNode48, parent) == 0x08);
static_assert(offsetof(RbNode48, left) == 0x10);
static_assert(offsetof(RbNode48, right) == 0x18);
static_assert(offsetof(RbNode48, value) == 0x20);
static_assert(sizeof(RbNode48) == 0x30);

struct ReuseOrAllocNode {
    RbNode48* root;   // +0x00
    RbNode48* nodes;  // +0x08
};

// _Reuse_or_alloc_node::operator(): reuse a detached node or allocate one.
inline RbNode48* CloneNode(const RbNode48* src, ReuseOrAllocNode* gen) {
    RbNode48* n = gen->nodes;
    if (n != nullptr) {
        RbNode48* p = n->parent;
        gen->nodes = p;
        if (p != nullptr) {
            if (n == p->right) {
                RbNode48* l = p->left;
                p->right = nullptr;
                if (l != nullptr) {
                    while (l->right != nullptr) l = l->right;
                    gen->nodes = l;
                    if (l->left != nullptr) gen->nodes = l->left;
                }
            } else {
                p->left = nullptr;
            }
        } else {
            gen->root = nullptr;
        }
    } else {
        n = static_cast<RbNode48*>(sub_140af2030(0x30));
    }
    std::memcpy(n->value, src->value, 16);
    return n;
}

inline RbNode48* RbCopy(const RbNode48* x, RbNode48* p, ReuseOrAllocNode* gen,
                        void* (*self)(void*, void*, void*), void (*erase)(void*)) {
    RbNode48* top = CloneNode(x, gen);
    top->right = nullptr;
    top->left = nullptr;
    top->parent = p;
    top->color = x->color;
    try {
        if (x->right != nullptr)
            top->right = static_cast<RbNode48*>(self(const_cast<RbNode48*>(x->right), top, gen));
        p = top;
        x = x->left;
        while (x != nullptr) {
            RbNode48* y = CloneNode(x, gen);
            y->color = x->color;
            y->right = nullptr;
            y->left = nullptr;
            p->left = y;
            y->parent = p;
            if (x->right != nullptr)
                y->right = static_cast<RbNode48*>(self(const_cast<RbNode48*>(x->right), y, gen));
            x = x->left;
            p = y;
        }
    } catch (...) {
        erase(top);
        throw;
    }
    return top;
}
}  // namespace

void* sub_140266900(void* x, void* p, void* gen) {
    return RbCopy(static_cast<RbNode48*>(x), static_cast<RbNode48*>(p),
                  static_cast<ReuseOrAllocNode*>(gen), &::sub_140266900, &sub_140245420);
}

void* sub_140266e30(void* x, void* p, void* gen) {
    return RbCopy(static_cast<RbNode48*>(x), static_cast<RbNode48*>(p),
                  static_cast<ReuseOrAllocNode*>(gen), &::sub_140266e30, &sub_140245ac0);
}

// ---------------------------------------------------------------------------
// 0x140266b40: _Rb_tree<uint32,...>::_M_get_insert_hint_unique_pos(pos, key).
// Tree: +0x08 header, +0x10 root, +0x18 leftmost, +0x20 rightmost, +0x28 count.
namespace {
struct NodePair {
    void* first;
    void* second;
};
inline std::uint32_t Key(void* n) { return At<std::uint32_t>(n, 0x20); }

inline NodePair* InsertUniquePos(NodePair* r, char* tree, std::uint32_t k) {
    char* hdr = tree + 8;
    char* x = At<char*>(tree, 0x10);
    char* y = hdr;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < Key(x);
        x = comp ? At<char*>(x, 0x10) : At<char*>(x, 0x18);
    }
    void* j = y;
    if (comp) {
        if (j == At<void*>(tree, 0x18)) {
            r->first = nullptr;
            r->second = y;
            return r;
        }
        j = sub_140aec1b0(j);
    }
    if (Key(j) < k) {
        r->first = nullptr;
        r->second = y;
    } else {
        r->first = j;
        r->second = nullptr;
    }
    return r;
}
}  // namespace

NodePair* sub_140266b40(NodePair* r, char* tree, char* pos, std::uint32_t k) {
    if (pos == tree + 8) {
        if (At<std::uint64_t>(tree, 0x28) != 0) {
            char* rm = At<char*>(tree, 0x20);
            if (Key(rm) < k) {
                r->first = nullptr;
                r->second = rm;
                return r;
            }
        }
        return InsertUniquePos(r, tree, k);
    }
    if (k < Key(pos)) {
        char* lm = At<char*>(tree, 0x18);
        if (pos == lm) {
            r->first = lm;
            r->second = lm;
            return r;
        }
        void* before = sub_140aec1b0(pos);
        if (Key(before) < k) {
            if (At<void*>(before, 0x18) == nullptr) {
                r->first = nullptr;
                r->second = before;
            } else {
                r->first = pos;
                r->second = pos;
            }
            return r;
        }
        return InsertUniquePos(r, tree, k);
    }
    if (Key(pos) < k) {
        char* rm = At<char*>(tree, 0x20);
        if (pos == rm) {
            r->first = nullptr;
            r->second = rm;
            return r;
        }
        void* after = sub_140aec260(pos);
        if (k < Key(after)) {
            if (At<void*>(pos, 0x18) == nullptr) {
                r->first = nullptr;
                r->second = pos;
            } else {
                r->first = after;
                r->second = after;
            }
            return r;
        }
        return InsertUniquePos(r, tree, k);
    }
    r->first = pos;
    r->second = nullptr;
    return r;
}

// ---------------------------------------------------------------------------
// 0x140268250: std::function manager, DrawOwnedAvatar(...)::{lambda()#8}.
// Functor (heap, 0x78 bytes): std::string +0x00, u8 +0x20, 16 bytes +0x24,
// 0x40 bytes +0x38 (bytes +0x34..+0x37 are not copied).
namespace {
struct NodeAllocGuard {
    void* p;
    ~NodeAllocGuard() {
        if (p != nullptr) sub_140af1ff0(p, 0x78);
    }
};
}  // namespace

bool sub_140268250(void** dest, void* const* src, std::int32_t op) {
    switch (op) {
    case 0:
        *dest = GB_GP(void, 0x140c05e18);  // typeinfo for the lambda
        break;
    case 1:
        *dest = *src;
        break;
    case 2: {
        char* from = static_cast<char*>(*src);
        char* f = static_cast<char*>(sub_140af2030(0x78));
        At<char*>(f, 0) = f + 0x10;
        {
            NodeAllocGuard g{f};
            sub_1400883a0(f, At<const char*>(from, 0), At<std::uint64_t>(from, 8));
            g.p = nullptr;
        }
        At<std::uint8_t>(f, 0x20) = At<std::uint8_t>(from, 0x20);
        std::memcpy(f + 0x24, from + 0x24, 8);
        std::memcpy(f + 0x2c, from + 0x2c, 8);
        std::memcpy(f + 0x38, from + 0x38, 0x40);
        *dest = f;
        break;
    }
    case 3: {
        void* f = *dest;
        if (f != nullptr) {
            sub_140acf650(f);
            sub_140af1ff0(f, 0x78);
        }
        break;
    }
    default:
        break;
    }
    return false;
}

// ---------------------------------------------------------------------------
// 0x140268360: std::function invoker drawing up to five attached sprites.
namespace {
struct SpriteEntry {
    std::uint32_t item_id;  // +0x00
    float x;                // +0x04
    float y;                // +0x08
    float scale;            // +0x0c
};
static_assert(sizeof(SpriteEntry) == 0x10);
struct Vec2 {
    float x, y;
};
// Inlined std::vector<SpriteEntry> {begin, end, cap}; frees its buffer on unwind.
struct SpriteVec {
    SpriteEntry* begin = nullptr;
    SpriteEntry* end = nullptr;
    SpriteEntry* cap = nullptr;
    ~SpriteVec() {
        if (begin != nullptr)
            sub_140af1ff0(begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) -
                                                            reinterpret_cast<char*>(begin)));
    }
    // push_back with libstdc++ _M_realloc_append growth.
    void PushBack(const SpriteEntry& v) {
        if (cap != end) {
            *end = v;
            ++end;
            return;
        }
        const std::int64_t bytes = reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin);
        const std::uint64_t len = static_cast<std::uint64_t>(bytes >> 4);
        if (len == 0x7ffffffffffffffull) sub_140b99a30("vector::_M_realloc_append");
        std::uint64_t grow = len != 0 ? len : 1;
        std::uint64_t ncap = len + grow;
        if (ncap > 0x7ffffffffffffffull) ncap = 0x7ffffffffffffffull;
        const std::uint64_t nbytes = ncap << 4;
        char* nb = static_cast<char*>(sub_140af2030(nbytes));
        *reinterpret_cast<SpriteEntry*>(nb + bytes) = v;
        if (bytes != 0) nb = static_cast<char*>(memcpy(nb, begin, static_cast<std::uint64_t>(bytes)));
        SpriteEntry* nend = reinterpret_cast<SpriteEntry*>(nb + bytes + 0x10);
        if (begin != nullptr)
            sub_140af1ff0(begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) -
                                                            reinterpret_cast<char*>(begin)));
        begin = reinterpret_cast<SpriteEntry*>(nb);
        end = nend;
        cap = reinterpret_cast<SpriteEntry*>(nb + nbytes);
    }
};
}  // namespace

void sub_140268360(void*** closure) {
    void** c = *closure;
    char* db = *static_cast<char**>(c[0]);
    if (db == nullptr) return;
    if (*static_cast<void**>(c[1]) == nullptr) return;
    char* owner = static_cast<char*>(c[2]);
    if (At<std::uint8_t>(owner, 0x78) == 0) return;
    const float* size = static_cast<const float*>(c[4]);
    const float* base = static_cast<const float*>(c[3]);
    char* slots = owner + 0x2f8;
    const float w = size[0];
    const float h = size[1];
    std::int32_t count = 0;
    for (std::uint32_t i = 0; i != 5; ++i) count += sub_140792010(slots, i, db) != -1;
    if (count == 0) return;

    float t = 0.03125f * h;
    const float scale = t * 1.2f;
    const float s32 = scale * 32.0f;
    const float step = 1.2f * s32;
    float x = static_cast<float>(static_cast<std::int64_t>(static_cast<std::uint32_t>(count - 1)));
    x = x * s32;
    x = x * -0.6f;
    float bx = w * 0.5f;
    bx = bx + base[0];
    x = x + bx;
    const float y = base[1] - h;

    SpriteVec entries;
    for (std::uint32_t i = 0; i != 5; ++i) {
        if (sub_140792010(slots, i, db) == -1) continue;
        const std::int64_t idx = sub_140792010(slots, i, db);
        const std::uint32_t id = At<std::uint16_t>(At<char*>(db, 0x68) + idx * 0xf8, 0x14);
        entries.PushBack(SpriteEntry{id, x, y, scale});
        x = x + step;
    }

    for (SpriteEntry* e = entries.begin, *end = entries.end; e != end; ++e) {
        char* tbl = *static_cast<char**>(c[1]);
        const std::uint64_t id = e->item_id;
        char* items = At<char*>(tbl, 8);
        const std::uint64_t n =
            static_cast<std::uint64_t>((At<char*>(tbl, 0x10) - items) >> 3) * 0xaf8af8af8af8af8bull;
        if (id >= n) continue;
        char* item = items + id * 0x118;
        std::string s = gb_sub_14073ed60(item);
        if (s.size() == 0 || !sub_1407495d0(&s)) continue;
        if (sub_140a3ad40(&s, '/', 0) == static_cast<std::uint64_t>(-1))
            s = gb_sub_140085a30(GB_GP(const char, 0x140c01d2c), &s);
        void* r = sub_1401943f0(c[6], &s);
        if (r == nullptr) continue;
        const float sc = e->scale;
        const std::uint8_t a = sub_14073eb40(item, 0x25);
        const std::uint8_t b = sub_14073eb40(item, 0x24);
        Vec2 pos{e->x + 0.0f, e->y + 0.0f};
        Vec2 scl{sc, sc};
        alignas(16) std::uint8_t zero16[16] = {};
        sub_1405e01a0(r, e->x, e->y, b, a, &scl, 1, -1, 0.0f, &pos, false, false, 0, zero16);
        At<std::int32_t>(c[6], 0x13f8) += 1;
    }
}

// ---------------------------------------------------------------------------
// 0x140268b30..0x140268f40: App singleton accessors.
void* sub_140268b30() { return App(); }

std::uint32_t sub_140268ba0(void* /*unused*/, const std::int32_t* which) {
    const std::int32_t v = *which;
    char* app = App();
    if (v != 0) return At<std::uint32_t>(app, 0x1d4);
    return At<std::uint32_t>(app, 0x1cc);
}

float sub_140268c30() {
    char* app = App();
    if (At<std::uint8_t>(app, 0x1e4) != 0) return 0.0f;
    return At<float>(app, 0x1ec);
}

std::uint32_t sub_140268cb0() {
    char* app = App();
    if (At<std::uint8_t>(app, 0x1e4) != 0)
        return At<std::uint32_t>(sub_140008d50(), 0x1cc);
    return At<std::uint32_t>(sub_140008d50(), 0x1d4);
}

std::uint32_t sub_140268d40() { return At<std::uint32_t>(App(), 0x1cc); }
std::uint32_t sub_140268db0() { return At<std::uint32_t>(App(), 0x1d4); }
std::uint32_t sub_140268e20() { return At<std::uint32_t>(App(), 0x1cc); }

void* sub_140268e90(void** self) {
    char* v = At<char*>(*self, 0x1900);
    char* app = App();
    At<std::uint32_t>(v, 0x1a8) = At<std::uint32_t>(app, 0x1cc);
    At<std::uint8_t>(v, 0x146) = At<std::uint8_t>(sub_140008d50(), 0xe570);
    At<std::uint32_t>(v, 0x138) = At<std::uint32_t>(sub_140008d50(), 0xe598);
    At<std::uint8_t>(v, 0x145) = At<std::uint8_t>(sub_14030d300(), 0x90);
    return v + 0x130;
}

std::uint32_t sub_140268f40() {
    char* app = App();
    if (At<std::uint8_t>(app, 0x1e4) != 0) return At<std::uint32_t>(app, 0x1cc);
    return At<std::uint32_t>(app, 0x1d4);
}

}  // namespace gt::world

GB_HOOK(0x140266190, gt::world::sub_140266190)
GB_HOOK(0x140266520, gt::world::sub_140266520)
GB_HOOK(0x140266900, gt::world::sub_140266900)
GB_HOOK(0x140266b40, gt::world::sub_140266b40)
GB_HOOK(0x140266e30, gt::world::sub_140266e30)
GB_HOOK(0x140268250, gt::world::sub_140268250)
GB_HOOK(0x140268360, gt::world::sub_140268360)
GB_HOOK(0x140268b30, gt::world::sub_140268b30)
GB_HOOK(0x140268ba0, gt::world::sub_140268ba0)
GB_HOOK(0x140268c30, gt::world::sub_140268c30)
GB_HOOK(0x140268cb0, gt::world::sub_140268cb0)
GB_HOOK(0x140268d40, gt::world::sub_140268d40)
GB_HOOK(0x140268db0, gt::world::sub_140268db0)
GB_HOOK(0x140268e20, gt::world::sub_140268e20)
GB_HOOK(0x140268e90, gt::world::sub_140268e90)
GB_HOOK(0x140268f40, gt::world::sub_140268f40)
