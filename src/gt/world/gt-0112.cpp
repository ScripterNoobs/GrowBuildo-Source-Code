// Batch gt-0112 (index 111): world / tiles / rendering.
//
// Translated from the original machine code (out/cache/text.dis) with the
// Hex-Rays output (ida-full) as a hint.  The batch is dominated by
// compiler-generated special members of large aggregates of std::function
// and std::map members (destructors 0x1401bc670/be750/be7c0/bdf50/bf1c0/
// c0660, copy constructors 0x1401be910/bee80/bf4f0) plus small std::map
// lookups on the world's net-id -> object map at +0x1b18.
//
// Layout notes (all offsets observed in this batch):
//   std::function (libstdc++): 32 bytes, _M_manager at +0x10, _M_invoker at
//     +0x18 (gt::enet::RawStdFunction).  Manager op 2 = clone, 3 = destroy.
//   std::map/_Rb_tree: header at +8 of the map object: color(int) +0,
//     root +8, leftmost +0x10, rightmost +0x18, node count +0x20.  Nodes:
//     left +0x10, right +0x18, key +0x20, value +0x28.
//   world+0x1b18: std::map<int, Obj*> header (net id -> object).
//   world+0x1940: optional sub-object pointer (also read by pilot StatCC8).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

// ---- original functions --------------------------------------------------
extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);               // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                        // __cxa_allocate_exception
void sub_140af2410(void* e);                                    // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99a80(const char* what);              // std::__throw_out_of_range
[[noreturn]] void sub_140b99cb0();                              // std::__throw_bad_function_call
void sub_140aa9330(void* self, const char* what);               // out_of_range ctor
void sub_140aa9490(void* self);                                 // out_of_range dtor
void sub_140aa5ba0(void* self, const char* what);               // logic_error ctor
void sub_140aa5e20(void* self);                                 // logic_error dtor
void* sub_140aec260(void* node);                                // _Rb_tree_increment
void sub_1400057b0(void* counted);                              // _Sp_counted_base::_M_release
void sub_140077ce0(void* counted);                              // _M_release_last_use_cold
std::uint32_t sub_14073e870(const void* p);                     // returns *(u32*)p
std::uint32_t sub_1407a7e70(void* obj, std::uint64_t off);
void sub_140305160(const char* fmt, ...);                       // log
std::uint64_t sub_1401bbb00(void* a, void* b, void* c, void* fn);
void sub_1401a7660(void* out, void* world);
void sub_1401a7440(void* self);
void sub_1401be910(void* dst, const void* src);
void sub_140240b60();
void sub_140241090();
// sub-object / tree helpers
void sub_14002e760(void*);
void sub_14002e8e0(void*);
void sub_140191460(void*);
void sub_1401b4ba0(void*);
void sub_1401b5420(void*);
void sub_1401b6c20(void*);
void sub_1401be750(void*);
void sub_1401bf1c0(void*);
void sub_14009c910(void*);
void sub_14009cac0(void*);
void sub_140241d40(void*);
void sub_1402420a0(void*);
void sub_140243e60(void*);
void sub_140244370(void*);
void sub_140244520(void*);
void sub_1402446d0(void*);
void sub_140244a30(void*);
void sub_140244be0(void*);
void sub_140245420(void*);
void sub_140245ac0(void*);
void sub_140245c70(void*);
void sub_140245e20(void*);
void sub_140245fd0(void*);
void sub_140246180(void*);
void sub_140246330(void*);
void sub_140249520(void*);
// _Rb_tree::_M_copy (constprop): (source root, destination header) -> new root
void* sub_1402836e0(void*, void*);
void* sub_1402837e0(void*, void*);
void* sub_1402838e0(void*, void*);
void* sub_1402839e0(void*, void*);
void* sub_140283ae0(void*, void*);
void* sub_140283be0(void*, void*);
void* sub_140283ce0(void*, void*);
void* sub_140283de0(void*, void*);
void* sub_140283ee0(void*, void*);
void* sub_140283fe0(void*, void*);
}

namespace gt::world {
namespace {

using gt::enet::RawStdFunction;

template <class T>
inline T& F(const void* p, std::size_t off) {
    return *reinterpret_cast<T*>(const_cast<char*>(static_cast<const char*>(p)) + off);
}

// ~std::function
inline void FnDestroy(void* p) {
    auto* f = static_cast<RawStdFunction*>(p);
    if (auto m = f->manager) m(f, f, 3);
}

// std::function copy constructor (in place).
inline void FnCopy(void* d, const void* s) {
    auto* D = static_cast<RawStdFunction*>(d);
    auto* S = static_cast<const RawStdFunction*>(s);
    D->manager = nullptr;
    D->invoker = nullptr;
    D->storage[0] = 0;
    D->storage[1] = 0;
    if (auto m = S->manager) {
        m(D, S, 2);
        D->manager = S->manager;
        D->invoker = S->invoker;
    }
}

// _Rb_tree::_M_erase loop as inlined by the original: erase right subtree,
// step left, free the node.
template <void (*Erase)(void*), std::uint64_t NodeSize>
inline void EraseTree(void* n) {
    while (n != nullptr) {
        Erase(F<void*>(n, 0x18));
        void* next = F<void*>(n, 0x10);
        sub_140af1ff0(n, NodeSize);
        n = next;
    }
}

// std::map copy constructor (in place); hdr = offset of the tree header.
inline void MapCopy(void* d, const void* s, std::size_t hdr, void* (*copy)(void*, void*)) {
    char* H = static_cast<char*>(d) + hdr;
    F<void*>(H, 8) = nullptr;
    void* src_root = F<void*>(s, hdr + 8);
    F<std::int32_t>(H, 0) = 0;
    F<void*>(H, 0x10) = H;
    F<void*>(H, 0x18) = H;
    F<std::uint64_t>(H, 0x20) = 0;
    if (src_root != nullptr) {
        void* root = copy(src_root, H);
        void* x = root;
        void* l;
        do { l = x; x = F<void*>(x, 0x10); } while (x != nullptr);
        F<void*>(H, 0x10) = l;
        x = root;
        void* r;
        do { r = x; x = F<void*>(x, 0x18); } while (x != nullptr);
        F<void*>(H, 0x18) = r;
        F<void*>(H, 8) = root;
        F<std::uint64_t>(H, 0x20) = F<std::uint64_t>(s, hdr + 0x20);
    }
}

// Cleanup stack for the copy constructors: on unwinding, the completed (and
// the in-progress std::function) members are destroyed in reverse order,
// exactly like the original landing pads.  Completed sub-objects collapse to
// one entry that calls the sub-object's destructor.
struct CopyUndo {
    struct Action {
        std::uint8_t kind;  // 0 = ~function(p), 1 = erase(*(void**)p), 2 = dtor(p)
        void* p;
        void (*fn)(void*);
    };
    Action a[16];
    int n = 0;
    bool committed = false;

    void Fn(void* p) { a[n++] = Action{0, p, nullptr}; }
    void Erase(void* root_slot, void (*f)(void*)) { a[n++] = Action{1, root_slot, f}; }
    void Dtor(void* p, void (*f)(void*)) { a[n++] = Action{2, p, f}; }
    void Collapse(int keep, void* p, void (*f)(void*)) {
        n = keep;
        Dtor(p, f);
    }
    ~CopyUndo() {
        if (committed) return;
        while (n > 0) {
            Action& x = a[--n];
            switch (x.kind) {
                case 0: FnDestroy(x.p); break;
                case 1: x.fn(*static_cast<void**>(x.p)); break;
                default: x.fn(x.p); break;
            }
        }
    }
};

inline void UFn(CopyUndo& u, char* d, const char* s, std::size_t off) {
    u.Fn(d + off);
    FnCopy(d + off, s + off);
}
inline void UMap(CopyUndo& u, char* d, const char* s, std::size_t hdr, void* (*copy)(void*, void*),
                 void (*erase)(void*)) {
    MapCopy(d, s, hdr, copy);
    u.Erase(d + hdr + 8, erase);
}

// lower_bound on a std::map<int, ...>.
inline char* LowerBoundI(char* hdr, std::int32_t key) {
    char* res = hdr;
    char* x = F<char*>(hdr, 8);
    while (x != nullptr) {
        if (F<std::int32_t>(x, 0x20) < key) {
            x = F<char*>(x, 0x18);
        } else {
            res = x;
            x = F<char*>(x, 0x10);
        }
    }
    return res;
}
// lower_bound on a std::map<unsigned, ...>.
inline char* LowerBoundU(char* hdr, std::uint32_t key) {
    char* res = hdr;
    char* x = F<char*>(hdr, 8);
    while (x != nullptr) {
        if (F<std::uint32_t>(x, 0x20) < key) {
            x = F<char*>(x, 0x18);
        } else {
            res = x;
            x = F<char*>(x, 0x10);
        }
    }
    return res;
}

struct FreeExceptionGuard {
    void* e;
    ~FreeExceptionGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

struct LocalFunction {
    RawStdFunction f;
    ~LocalFunction() { FnDestroy(&f); }
};

}  // namespace

// 0x1401bc550: fills a 0x18-byte result {-1.0f, 0, 0, (float)w, (float)h,
// active count}, then runs 0x1401bbb00 with a std::function whose functor
// captures {a2, result} (manager 0x140240b60, invoker 0x140241090).
float* sub_1401bc550(float* out, char* a2, char* a3, void* a4) {
    std::uint32_t w = F<std::uint32_t>(a2, 0x950);
    F<std::uint64_t>(out, 4) = 0;
    F<std::uint64_t>(out, 0xc) = 0;
    std::uint32_t h = F<std::uint32_t>(a2, 0x954);
    char* end = F<char*>(a3, 0x70);
    F<std::uint32_t>(out, 0x14) = 0;
    out[0] = -1.0f;
    char* it = F<char*>(a3, 0x68);
    out[3] = static_cast<float>(static_cast<std::int64_t>(w));
    out[4] = static_cast<float>(static_cast<std::int64_t>(h));
    if (end != it) {
        float sum = 0.0f;
        bool any = false;
        do {
            if (F<std::uint16_t>(it, 0x16) != 0 && F<float>(it, 0xd4) != 0.0f) {
                sum = sum + 1.0f;
                any = true;
            }
            it += 0xf8;
        } while (it != end);
        if (any) out[5] = sum;
    }
    LocalFunction fn;
    fn.f.storage[0] = reinterpret_cast<std::uint64_t>(a2);
    fn.f.storage[1] = reinterpret_cast<std::uint64_t>(out);
    fn.f.manager = reinterpret_cast<gt::enet::StdFunctionManager>(&sub_140240b60);
    fn.f.invoker = reinterpret_cast<void*>(&sub_140241090);
    sub_1401bbb00(a2, a3, a4, &fn.f);
    return out;
}

// 0x1401bc670: destructor of a struct of five std::function members.
void sub_1401bc670(char* self) {
    FnDestroy(self + 0x80);
    FnDestroy(self + 0x60);
    FnDestroy(self + 0x40);
    FnDestroy(self + 0x20);
    FnDestroy(self + 0x00);
}

// 0x1401bcf40: lambda body (captures the world pointer): finds the object
// whose record +0xec equals `id` and that has a door controller at +0x12e0,
// clears the controller's flag +0xc and forwards its value +4 through the
// callback table built by 0x1401a7660 (entries 0 and 9).
void sub_1401bcf40(void** closure, std::int32_t id) {
    char* world = static_cast<char*>(*closure);
    char* end = world + 0x1b18;
    char* it = F<char*>(world, 0x1b28);
    for (;;) {
        if (it == end) {
            void* e = sub_140af2120(0x10);
            {
                FreeExceptionGuard g{e};
                sub_140aa5ba0(e, GB_GP(const char, 0x140beacc8));  // "door controller owner unavailable"
                g.e = nullptr;
            }
            sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
        }
        char* obj = F<char*>(it, 0x28);
        if (id == F<std::int32_t>(F<char*>(obj, 0x12b8), 0xec) && F<void*>(obj, 0x12e0) != nullptr) break;
        it = static_cast<char*>(sub_140aec260(it));
    }
    RawStdFunction table[18];
    sub_1401a7660(table, world);
    struct TableGuard {
        RawStdFunction* t;
        bool armed;
        ~TableGuard() {
            if (armed) sub_1401a7440(t);
        }
    } guard{table, true};
    char* ctrl = F<char*>(F<char*>(it, 0x28), 0x12e0);
    F<std::uint8_t>(ctrl, 0xc) = 0;
    std::int32_t arg = F<std::int32_t>(ctrl, 4);
    if (table[0].manager == nullptr) sub_140b99cb0();
    void* r = reinterpret_cast<void* (*)(void*, std::int32_t*)>(table[0].invoker)(&table[0], &arg);
    arg = 0;
    if (table[9].manager == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, void*, std::int32_t*)>(table[9].invoker)(&table[9], r, &arg);
    guard.armed = false;
    for (int i = 17; i >= 0; --i) FnDestroy(&table[i]);
}

// 0x1401bde50: world.objects.at(id) (throws out_of_range "punch target actor
// unavailable"), returns the 8 bytes at +0xe90 of the actor's active record.
std::uint64_t sub_1401bde50(char* world, std::int32_t id) {
    char* hdr = world + 0x1b18;
    char* n = LowerBoundI(hdr, id);
    if (n == hdr || id < F<std::int32_t>(n, 0x20)) {
        void* e = sub_140af2120(0x10);
        {
            FreeExceptionGuard g{e};
            sub_140aa9330(e, GB_GP(const char, 0x140beadb8));  // "punch target actor unavailable"
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
    }
    char* base = F<char*>(F<char*>(n, 0x28), 0x1470);
    char* rec = F<char*>(base, 0x1200);
    if (rec == nullptr) rec = base;
    std::uint32_t lo = F<std::uint32_t>(rec, 0xe90);
    std::uint32_t hi = static_cast<std::uint32_t>(F<std::uint16_t>(rec, 0xe94)) |
                       (static_cast<std::uint32_t>(F<std::uint8_t>(rec, 0xe96)) << 16) |
                       (static_cast<std::uint32_t>(F<std::uint8_t>(rec, 0xe97)) << 24);
    return (static_cast<std::uint64_t>(hi) << 32) | lo;
}

// 0x1401bdf50: destructor (map/function members from +0x165d0 down to
// +0x15ab0, then tail call to the base destructor 0x1401b6c20).
void sub_1401bdf50(char* self) {
    for (char* n = F<char*>(self, 0x165d0); n != nullptr;) {
        sub_140249520(F<void*>(n, 0x18));
        char* v = F<char*>(n, 0x28);
        char* next = F<char*>(n, 0x10);
        if (v != nullptr) {
            if (void* c = F<void*>(v, 8)) sub_1400057b0(c);
            sub_140af1ff0(v, 0x30);
        }
        sub_140af1ff0(n, 0x30);
        n = next;
    }
    FnDestroy(self + 0x165a0);
    FnDestroy(self + 0x16578);
    FnDestroy(self + 0x16558);
    FnDestroy(self + 0x16538);
    EraseTree<sub_140244370, 0x30>(F<void*>(self, 0x16518));
    FnDestroy(self + 0x164e8);
    EraseTree<sub_140243e60, 0x28>(F<void*>(self, 0x164c8));
    EraseTree<sub_14009c910, 0x30>(F<void*>(self, 0x16498));
    sub_140191460(self + 0x16388);
    FnDestroy(self + 0x16360);
    FnDestroy(self + 0x16340);
    EraseTree<sub_1402420a0, 0x30>(F<void*>(self, 0x16320));
    FnDestroy(self + 0x162f0);
    EraseTree<sub_1402446d0, 0x30>(F<void*>(self, 0x162d0));
    FnDestroy(self + 0x162a0);
    EraseTree<sub_140244520, 0x30>(F<void*>(self, 0x16280));
    EraseTree<sub_140244370, 0x30>(F<void*>(self, 0x16250));
    sub_140191460(self + 0x16140);
    sub_14002e8e0(self + 0x15fe0);
    FnDestroy(self + 0x15fb8);
    EraseTree<sub_1402420a0, 0x30>(F<void*>(self, 0x15f98));
    FnDestroy(self + 0x15f68);
    EraseTree<sub_1402446d0, 0x30>(F<void*>(self, 0x15f48));
    sub_14002e8e0(self + 0x15dd8);
    EraseTree<sub_140244be0, 0x30>(F<void*>(self, 0x15db8));
    FnDestroy(self + 0x15d88);
    sub_1401b4ba0(self + 0x15ab0);
    sub_1401b6c20(self);
}

// 0x1401be310: number of entries in the object's container at +0x15a0 whose
// (record +0x160 or self) first byte is non-zero; 0 if `id` is unknown.
std::uint32_t sub_1401be310(char* world, std::int32_t id) {
    char* hdr = world + 0x1b18;
    char* n = LowerBoundI(hdr, id);
    if (n == hdr || id < F<std::int32_t>(n, 0x20)) return 0;
    char* obj = F<char*>(n, 0x28);
    char* it = F<char*>(obj, 0x15b0);
    char* end = obj + 0x15a0;
    if (end == it) return 0;
    std::uint32_t count = 0;
    do {
        char* v = F<char*>(it, 0x28);
        char* p = F<char*>(v, 0x160);
        if (p == nullptr) p = v;
        count += (*reinterpret_cast<std::uint8_t*>(p) != 0) ? 1u : 0u;
        it = static_cast<char*>(sub_140aec260(it));
    } while (end != it);
    return count;
}

// 0x1401be3d0: looks the object up by `id`, then its key +0x15c8 in the map
// at (world+0x1940)+0xc70, then key 0x8000000 in that entry's map; returns
// field 0x60 of the found record (0x1407a7e70) or 0.
std::uint32_t sub_1401be3d0(char* world, std::int32_t id) {
    char* hdr = world + 0x1b18;
    char* n = LowerBoundI(hdr, id);
    if (n == hdr || id < F<std::int32_t>(n, 0x20)) return 0;
    char* sub = F<char*>(world, 0x1940);
    if (sub == nullptr) return 0;
    if (F<void*>(sub, 0xc78) == nullptr) return 0;
    char* hdr2 = sub + 0xc70;
    std::uint32_t key = F<std::uint32_t>(F<char*>(n, 0x28), 0x15c8);
    char* n2 = LowerBoundU(hdr2, key);
    if (hdr2 == n2 || key < F<std::uint32_t>(n2, 0x20)) return 0;
    if (F<void*>(n2, 0x38) == nullptr) return 0;
    char* hdr3 = n2 + 0x30;
    char* n3 = LowerBoundU(hdr3, 0x8000000u);
    if (n3 == hdr3 || F<std::uint32_t>(n3, 0x20) > 0x8000000u) return 0;
    char* v = F<char*>(n3, 0x28);
    char* p = F<char*>(v, 0x160);
    if (p == nullptr) p = v;
    if (*reinterpret_cast<std::uint8_t*>(p) == 0) return 0;
    return sub_1407a7e70(v, 0x60);
}

// 0x1401be500: objects.at(id).items.at(key) -> u32 at +0x60 of the active
// record (0 when its first byte is 0); throws out_of_range("map::at").
std::uint32_t sub_1401be500(char* world, std::int32_t id, std::uint32_t key) {
    char* hdr = world + 0x1b18;
    char* n = LowerBoundI(hdr, id);
    if (n != hdr && F<std::int32_t>(n, 0x20) <= id) {
        char* obj = F<char*>(n, 0x28);
        char* hdr2 = obj + 0x15a0;
        char* n2 = LowerBoundU(hdr2, key);
        if (hdr2 != n2 && key >= F<std::uint32_t>(n2, 0x20)) {
            char* v = F<char*>(n2, 0x28);
            char* p = F<char*>(v, 0x160);
            if (p != nullptr) {
                if (*reinterpret_cast<std::uint8_t*>(p) == 0) return 0;
            } else {
                if (*reinterpret_cast<std::uint8_t*>(v) == 0) return 0;
                p = v;
            }
            return F<std::uint32_t>(p, 0x60);
        }
    }
    sub_140b99a80(GB_GP(const char, 0x140beac9e));  // "map::at"
}

// 0x1401be5f0: counts the pointers in the vector at (world+0x1940)+0x7e0
// whose target's +0x140 equals `value` (value 0: counts non-zero ones).
std::uint32_t sub_1401be5f0(char* world, std::uint32_t value) {
    char* sub = F<char*>(world, 0x1940);
    if (sub == nullptr) return 0;
    char** it = F<char**>(sub, 0x7e0);
    char** end = F<char**>(sub, 0x7e8);
    if (it == end) return 0;
    std::uint32_t count = 0;
    if (value != 0) {
        do {
            count += (F<std::uint32_t>(*it, 0x140) == value) ? 1u : 0u;
            ++it;
        } while (end != it);
        return count;
    }
    do {
        count += (F<std::uint32_t>(*it, 0x140) != 0) ? 1u : 0u;
        ++it;
    } while (end != it);
    return count;
}

// 0x1401be680: (world+0x1940): key 0 -> +0xd00, else map at +0xd18 lookup
// returning the u32 stored at node +0x24, 0 when absent.
std::uint32_t sub_1401be680(char* world, std::uint32_t key) {
    char* sub = F<char*>(world, 0x1940);
    if (sub == nullptr) return 0;
    if (key == 0) return F<std::uint32_t>(sub, 0xd00);
    if (F<void*>(sub, 0xd20) == nullptr) return 0;
    char* hdr = sub + 0xd18;
    char* n = LowerBoundU(hdr, key);
    if (hdr == n || key < F<std::uint32_t>(n, 0x20)) return 0;
    return F<std::uint32_t>(n, 0x24);
}

// 0x1401be750: destructor {function +0, function +0x20, map +0x48}.
void sub_1401be750(char* self) {
    EraseTree<sub_140245420, 0x30>(F<void*>(self, 0x50));
    FnDestroy(self + 0x20);
    FnDestroy(self + 0x00);
}

// 0x1401be7c0: destructor of a struct of eleven std::function members.
void sub_1401be7c0(char* self) {
    FnDestroy(self + 0x180);
    FnDestroy(self + 0x160);
    FnDestroy(self + 0x140);
    FnDestroy(self + 0x110);
    FnDestroy(self + 0xe8);
    FnDestroy(self + 0xc8);
    FnDestroy(self + 0xa8);
    FnDestroy(self + 0x88);
    FnDestroy(self + 0x68);
    FnDestroy(self + 0x40);
    FnDestroy(self + 0x00);
}

// 0x1401be910: copy constructor of the 0x160-byte callback set (destructor
// 0x14002e8e0).  Members 0x100/0x120 form a sub-object (destructor
// 0x14002e760).
void sub_1401be910(char* d, const char* s) {
    CopyUndo u;
    UFn(u, d, s, 0x00);
    UFn(u, d, s, 0x20);
    UFn(u, d, s, 0x40);
    UFn(u, d, s, 0x60);
    UMap(u, d, s, 0x88, sub_1402837e0, sub_14009c910);
    UFn(u, d, s, 0xb0);
    UMap(u, d, s, 0xd8, sub_1402838e0, sub_14009cac0);
    int mark = u.n;
    UFn(u, d, s, 0x100);
    UFn(u, d, s, 0x120);
    u.Collapse(mark, d + 0x100, sub_14002e760);
    UFn(u, d, s, 0x140);
    u.committed = true;
}

// 0x1401bee80: copy constructor of the derived set ending at +0x210
// (base 0x1401be910 / 0x14002e8e0).
void sub_1401bee80(char* d, const char* s) {
    ::sub_1401be910(d, s);
    CopyUndo u;
    u.Dtor(d, sub_14002e8e0);
    UFn(u, d, s, 0x160);
    UFn(u, d, s, 0x180);
    UMap(u, d, s, 0x1a8, sub_1402839e0, sub_140244a30);
    UFn(u, d, s, 0x1d0);
    UFn(u, d, s, 0x1f0);
    u.committed = true;
}

// 0x1401bf1c0: destructor of the 0x380-byte callback set.
void sub_1401bf1c0(char* self) {
    FnDestroy(self + 0x360);
    EraseTree<sub_140245fd0, 0x30>(F<void*>(self, 0x340));
    EraseTree<sub_140245e20, 0x30>(F<void*>(self, 0x310));
    EraseTree<sub_140245c70, 0x30>(F<void*>(self, 0x2e0));
    EraseTree<sub_140245ac0, 0x30>(F<void*>(self, 0x2b0));
    FnDestroy(self + 0x280);
    EraseTree<sub_140245420, 0x30>(F<void*>(self, 0x260));
    FnDestroy(self + 0x230);
    FnDestroy(self + 0x210);
    FnDestroy(self + 0x1f0);
    FnDestroy(self + 0x1d0);
    EraseTree<sub_140244a30, 0x30>(F<void*>(self, 0x1b0));
    FnDestroy(self + 0x180);
    FnDestroy(self + 0x160);
    FnDestroy(self + 0x140);
    FnDestroy(self + 0x120);
    FnDestroy(self + 0x100);
    EraseTree<sub_14009cac0, 0x30>(F<void*>(self, 0xe0));
    FnDestroy(self + 0xb0);
    EraseTree<sub_14009c910, 0x30>(F<void*>(self, 0x90));
    FnDestroy(self + 0x60);
    FnDestroy(self + 0x40);
    FnDestroy(self + 0x20);
    FnDestroy(self + 0x00);
}

// 0x1401bf4f0: copy constructor of the 0x568-byte callback set (destructor
// 0x1401c0660).  Nested sub-objects as seen in the landing pads:
// [0,0x210) destructor 0x1401b5420, [0x210,0x280) destructor 0x1401be750,
// [0,0x380) destructor 0x1401bf1c0.
void sub_1401bf4f0(char* d, const char* s) {
    ::sub_1401be910(d, s);
    CopyUndo u;
    u.Dtor(d, sub_14002e8e0);
    UFn(u, d, s, 0x160);
    UFn(u, d, s, 0x180);
    UMap(u, d, s, 0x1a8, sub_1402839e0, sub_140244a30);
    UFn(u, d, s, 0x1d0);
    UFn(u, d, s, 0x1f0);
    u.Collapse(0, d, sub_1401b5420);
    int mark = u.n;
    UFn(u, d, s, 0x210);
    UFn(u, d, s, 0x230);
    UMap(u, d, s, 0x258, sub_1402836e0, sub_140245420);
    u.Collapse(mark, d + 0x210, ::sub_1401be750);
    UFn(u, d, s, 0x280);
    UMap(u, d, s, 0x2a8, sub_140283ae0, sub_140245ac0);
    UMap(u, d, s, 0x2d8, sub_140283be0, sub_140245c70);
    UMap(u, d, s, 0x308, sub_140283ce0, sub_140245e20);
    UMap(u, d, s, 0x338, sub_140283de0, sub_140245fd0);
    UFn(u, d, s, 0x360);
    u.Collapse(0, d, ::sub_1401bf1c0);
    F<std::int32_t>(d, 0x380) = F<std::int32_t>(s, 0x380);
    UMap(u, d, s, 0x390, sub_140283ee0, sub_140246180);
    UFn(u, d, s, 0x3b8);
    UFn(u, d, s, 0x3d8);
    UFn(u, d, s, 0x3f8);
    UFn(u, d, s, 0x418);
    UFn(u, d, s, 0x438);
    UFn(u, d, s, 0x458);
    UFn(u, d, s, 0x478);
    UFn(u, d, s, 0x498);
    UFn(u, d, s, 0x4b8);
    UFn(u, d, s, 0x4d8);
    UMap(u, d, s, 0x500, sub_140283fe0, sub_140246330);
    UFn(u, d, s, 0x528);
    UFn(u, d, s, 0x548);
    u.committed = true;
}

// 0x1401c0660: destructor of the 0x568-byte callback set (tail call to the
// base destructor 0x14002e8e0).
void sub_1401c0660(char* self) {
    FnDestroy(self + 0x548);
    FnDestroy(self + 0x528);
    EraseTree<sub_140246330, 0x30>(F<void*>(self, 0x508));
    FnDestroy(self + 0x4d8);
    FnDestroy(self + 0x4b8);
    FnDestroy(self + 0x498);
    FnDestroy(self + 0x478);
    FnDestroy(self + 0x458);
    FnDestroy(self + 0x438);
    FnDestroy(self + 0x418);
    FnDestroy(self + 0x3f8);
    FnDestroy(self + 0x3d8);
    FnDestroy(self + 0x3b8);
    EraseTree<sub_140246180, 0x30>(F<void*>(self, 0x398));
    FnDestroy(self + 0x360);
    EraseTree<sub_140245fd0, 0x30>(F<void*>(self, 0x340));
    EraseTree<sub_140245e20, 0x30>(F<void*>(self, 0x310));
    EraseTree<sub_140245c70, 0x30>(F<void*>(self, 0x2e0));
    EraseTree<sub_140245ac0, 0x30>(F<void*>(self, 0x2b0));
    FnDestroy(self + 0x280);
    EraseTree<sub_140245420, 0x30>(F<void*>(self, 0x260));
    FnDestroy(self + 0x230);
    FnDestroy(self + 0x210);
    FnDestroy(self + 0x1f0);
    FnDestroy(self + 0x1d0);
    EraseTree<sub_140244a30, 0x30>(F<void*>(self, 0x1b0));
    FnDestroy(self + 0x180);
    FnDestroy(self + 0x160);
    sub_14002e8e0(self);
}

// 0x1401c0a30: Wind95 motion check.  Looks the object up by net id
// (objects.at), takes a shared_ptr copy of its motion record (+0x12b8/+0x12c0)
// and returns 1 when the record's centre/extent match (x, y) and an event of
// type 95 (0x5f) for this net id with the expected particle position exists
// in the 0x200-entry event table at world+0x1f10.  Otherwise, if
// `log_mismatch`, logs the first three type-95 events.
std::uint32_t sub_1401c0a30(char* world, std::int32_t net, float x, float y, std::uint8_t log_mismatch) {
    char* hdr = world + 0x1b18;
    char* n = LowerBoundI(hdr, net);
    if (hdr == n || F<std::int32_t>(n, 0x20) > net) {
        sub_140b99a80(GB_GP(const char, 0x140beac9e));  // "map::at"
    }
    char* obj = F<char*>(n, 0x28);
    char* cnt = F<char*>(obj, 0x12c0);
    char* p = F<char*>(obj, 0x12b8);
    if (cnt != nullptr) {
        if (__atomic_fetch_add(&F<std::int32_t>(cnt, 8), 1, __ATOMIC_ACQ_REL) == 0x7fffffff) __builtin_trap();
    }
    struct ReleaseGuard {
        char* c;
        ~ReleaseGuard() {
            if (c != nullptr) sub_1400057b0(c);
        }
    } guard{cnt};

    std::uint32_t result = 0;
    bool matched = false;
    {
        const float half = 0.5f;
        float w = F<float>(p, 0xc8);
        float cx = F<float>(p, 0xbc);
        float hw = w * half;
        if (hw + x == cx) {
            float h = F<float>(p, 0xd8);
            float cy = F<float>(p, 0xcc);
            float hh = half * h;
            if (y + hh == cy) {
                float r1 = __builtin_bit_cast(float, sub_14073e870(p + 0xc4));
                if (w + x == r1) {
                    float r2 = __builtin_bit_cast(float, sub_14073e870(p + 0xd4));
                    const float k = 0.4f;
                    float dx = (cx - hw) * k;
                    float dy = (cy - hh) * k;
                    if (h + y == r2) {
                        for (char* e = world + 0x1f10; e != world + 0x8f10; e += 0x38) {
                            if (F<std::int32_t>(e, 0) == 0x5f && F<std::int32_t>(e, 0x30) == net &&
                                dx == F<float>(e, 0xc) && dy == F<float>(e, 0x10)) {
                                matched = true;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    if (matched) {
        result = 1;
    } else if (log_mismatch != 0) {
        std::uint32_t seen = 0;
        for (char* e = world + 0x1f10; e != world + 0x8f10; e += 0x38) {
            if (F<std::int32_t>(e, 0) != 0x5f) continue;
            std::uint32_t next = seen + 1;
            if (seen <= 2) {
                sub_140305160(GB_GP(const char, 0x140beadd8),  // "Wind95 motion: net%d owner%u ..."
                              net, F<std::uint32_t>(e, 0x30),
                              static_cast<double>(F<float>(e, 0xc)), static_cast<double>(F<float>(e, 0x10)),
                              static_cast<double>(x), static_cast<double>(y),
                              F<std::uint32_t>(p, 0xbc), F<std::uint32_t>(p, 0xcc),
                              F<std::uint32_t>(p, 0xc8), F<std::uint32_t>(p, 0xd8));
            }
            seen = next;
        }
    }

    guard.c = nullptr;
    if (cnt != nullptr) {
        if (__atomic_load_n(&F<std::uint64_t>(cnt, 8), __ATOMIC_RELAXED) == 0x100000001ull) {
            F<std::uint64_t>(cnt, 8) = 0;
            GB_VCALL(void(void*), cnt, 0x10)(cnt);
            GB_VCALL(void(void*), cnt, 0x18)(cnt);
        } else if (__atomic_sub_fetch(&F<std::int32_t>(cnt, 8), 1, __ATOMIC_ACQ_REL) == 0) {
            sub_140077ce0(cnt);
        }
    }
    return result;
}

}  // namespace gt::world

GB_HOOK(0x1401bc550, gt::world::sub_1401bc550)
GB_HOOK(0x1401bc670, gt::world::sub_1401bc670)
GB_HOOK(0x1401bcf40, gt::world::sub_1401bcf40)
GB_HOOK(0x1401bde50, gt::world::sub_1401bde50)
GB_HOOK(0x1401bdf50, gt::world::sub_1401bdf50)
GB_HOOK(0x1401be310, gt::world::sub_1401be310)
GB_HOOK(0x1401be3d0, gt::world::sub_1401be3d0)
GB_HOOK(0x1401be500, gt::world::sub_1401be500)
GB_HOOK(0x1401be5f0, gt::world::sub_1401be5f0)
GB_HOOK(0x1401be680, gt::world::sub_1401be680)
GB_HOOK(0x1401be750, gt::world::sub_1401be750)
GB_HOOK(0x1401be7c0, gt::world::sub_1401be7c0)
GB_HOOK(0x1401be910, gt::world::sub_1401be910)
GB_HOOK(0x1401bee80, gt::world::sub_1401bee80)
GB_HOOK(0x1401bf1c0, gt::world::sub_1401bf1c0)
GB_HOOK(0x1401bf4f0, gt::world::sub_1401bf4f0)
GB_HOOK(0x1401c0660, gt::world::sub_1401c0660)
GB_HOOK(0x1401c0a30, gt::world::sub_1401c0a30)
