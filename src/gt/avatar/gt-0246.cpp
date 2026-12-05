// Batch gt-0246 (index 245): gt-app functions at 0x14036bd80..0x1403741cc.
//
// Mostly NativeAvatarRenderFrame machinery: the copy/move assignment helpers
// of the frame's callback bundles (structs made of std::function members,
// std::map members and a few plain qwords), the unrolled
// std::_Rb_tree<..., shared_ptr<...>>::_M_erase at 0x140373390, and the
// std::function _M_manager / _M_invoker stubs of the constructor lambdas
// (type_info names from Hex-Rays, e.g.
// NativeAvatarRenderFrame::NativeAvatarRenderFrame(...)::{lambda(float)#1}).
//
// std::function layout: +0x00 _Any_data[16], +0x10 _M_manager, +0x18 _M_invoker.
// Manager protocol: 0 get_type_info, 1 get_functor_ptr, 2 clone, 3 destroy.
//
// Copy assignment as compiled (function(src).swap(dst), temporary destroyed):
//   tmp = {0}; if (src.mgr) src.mgr(&tmp, &src, 2);
//   swap tmp/dst data, dst.mgr/inv = src.mgr/inv (re-read after the clone),
//   destroy the old dst functor through its manager unless it is a known
//   trivially destructible functor (the compiler folded that manager call away).
//   The landing pads destroy tmp (whose manager is still 0 if the clone threw).
// Move assignment: same, but the src functor is stolen and src.mgr/inv zeroed.
//
// Translated from out/cache/text.dis (authoritative) with ida-full Hex-Rays as
// a hint.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* self, const char* what);                 // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
void sub_140077ce0(void* ctrl);   // _Sp_counted_base::_M_release_last_use_cold
void sub_1400057b0(void* ctrl);   // _Sp_counted_base::_M_release

// game
void* sub_140008d50();                           // GetApp()
void* sub_14030d300();                           // singleton accessor
void sub_1400111d0(void* app);                   // application object ctor (0x115f0 bytes)
std::uint64_t sub_1405d58c0(void* p, void* a, std::uint32_t b);
std::uint64_t sub_14035cbb0(void* obj, std::uint64_t key);

// _Rb_tree helpers
void sub_1403633e0(void* node);                  // _Rb_tree::_M_erase (node size 0x28)
void sub_14009c910(void* node);                  // _Rb_tree::_M_erase
void sub_14009cac0(void* node);                  // _Rb_tree::_M_erase
void sub_1402441c0(void* node);                  // _Rb_tree::_M_erase
void sub_140244520(void* node);                  // _Rb_tree::_M_erase
void* sub_14037af70(void* src, void* parent, void* roan);  // _Rb_tree::_M_copy<false, _Reuse_or_alloc_node>
void* sub_14037b490(void* src, void* parent, void* roan);  // _Rb_tree::_M_copy<false, _Reuse_or_alloc_node>

// member assignment helpers of other sub-objects
void sub_140373390(void* tree, void* node);      // this batch (unrolled _M_erase)
void sub_1403720a0(void* dst, void* src);        // this batch
void sub_140370670(void* dst, void* src);        // this batch
void sub_140378b20(void* dst, void* src);
void sub_140378c90(void* dst, void* src);
void sub_140378e00(void* dst, void* src);
void sub_1403796d0(void* dst, void* src);
std::uint64_t sub_140379840(void* dst, void* src);
void sub_140159020(void* dst, void* src);

// trivially destructible functor managers whose destroy call was folded away
std::int64_t sub_140367640(void*, void*, int);
std::int64_t sub_140366f50(void*, void*, int);
std::int64_t sub_140366f90(void*, void*, int);
std::int64_t sub_140373f80(void*, void*, int);
std::int64_t sub_140374080(void*, void*, int);
std::int64_t sub_140374040(void*, void*, int);
std::uint64_t sub_140374780(void*);

// used by 0x140370dc0
void sub_140aa9330(void* self, const char* what);  // std::out_of_range(const char*)
void sub_140aa9490(void* self);                    // ~out_of_range
void sub_140ac6080(void* self, const char* what);  // exception ctor (typeinfo via 0x140d06aa0)
void sub_140ac61e0(void* self);                    // its dtor
[[noreturn]] void sub_140b99cb0();                 // std::__throw_bad_function_call
void sub_14035c6e0(void* out, void* src);          // builds 8 std::functions (0x100 bytes)
void sub_140191460(void* fns);                     // destroys 8 std::functions
std::uint64_t sub_14002e8e0(void* obj);            // dtor of the 0x140370670 bundle
void sub_1402420a0(void* node);                    // _Rb_tree::_M_erase
void sub_1402446d0(void* node);                    // _Rb_tree::_M_erase
std::uint32_t sub_14073e870(void* p);
std::uint8_t sub_14073eb40(void* p, std::uint32_t id);
void sub_14085a170(void* p, std::uint32_t id);
void sub_1407a73c0(void* p, std::uint32_t id, std::uint32_t z, void* ctx);
void* sub_1407a72e0(void* ctx);
void* sub_1407a7190(void* p, void* ctx);
void* sub_1407a76f0(std::uint32_t id, void* ctx);
void sub_1407a75f0(void* ctx);
void* sub_1407a7250(void* a, void* b, std::uint32_t c);
void sub_1407a7670(void* p, float x, float y, std::int32_t n, std::uint32_t b,
                   std::uint32_t a6, std::uint32_t flag, void* ctx);
void sub_14079ce00(void* p, std::uint32_t id, std::uint32_t bits);

// used by 0x14036bd80
void sub_14035fc30(void* bundle);                   // ctor of a 0x2f8-byte callback bundle
std::uint64_t sub_1403685c0(void* obj);             // ctor of another member block
}

namespace gt::avatar {
namespace {

template <typename T>
inline T& F(void* base, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(base) + off);
}
inline char* At(void* base, std::ptrdiff_t off) { return static_cast<char*>(base) + off; }

using Manager = std::int64_t (*)(void*, void*, int);

struct FnTmp {
    std::uint64_t d0, d1;
    Manager mgr;
    void* inv;
    // Landing pad / end of scope: destroy the temporary through its manager.
    ~FnTmp() {
        if (mgr != nullptr) mgr(this, this, 3);
    }
};

// std::function copy assignment (see header comment).  `skip` is the manager of
// a trivially destructible functor whose destroy call the original omits.
inline void FnCopyAssign(void* dst, void* src, Manager skip = nullptr) {
    FnTmp t{0, 0, nullptr, nullptr};
    Manager m = F<Manager>(src, 0x10);
    Manager new_mgr = nullptr;
    void* new_inv = nullptr;
    if (m != nullptr) {
        m(&t, src, 2);
        new_mgr = F<Manager>(src, 0x10);
        new_inv = F<void*>(src, 0x18);
    }
    std::uint64_t o0 = F<std::uint64_t>(dst, 0), o1 = F<std::uint64_t>(dst, 8);
    F<std::uint64_t>(dst, 0) = t.d0;
    F<std::uint64_t>(dst, 8) = t.d1;
    Manager old_mgr = F<Manager>(dst, 0x10);
    void* old_inv = F<void*>(dst, 0x18);
    t.d0 = o0;
    t.d1 = o1;
    t.inv = old_inv;
    F<Manager>(dst, 0x10) = new_mgr;
    F<void*>(dst, 0x18) = new_inv;
    t.mgr = (old_mgr == skip) ? nullptr : old_mgr;  // destroyed by ~FnTmp
}

// std::function move assignment (see header comment).
inline void FnMoveAssign(void* dst, void* src, Manager skip = nullptr) {
    void* inv = F<void*>(src, 0x18);
    Manager m = F<Manager>(src, 0x10);
    std::uint64_t n0 = 0, n1 = 0;
    if (m != nullptr) {
        n0 = F<std::uint64_t>(src, 0);
        n1 = F<std::uint64_t>(src, 8);
        F<Manager>(src, 0x10) = nullptr;
        F<void*>(src, 0x18) = nullptr;
    }
    FnTmp t{F<std::uint64_t>(dst, 0), F<std::uint64_t>(dst, 8), nullptr, nullptr};
    F<std::uint64_t>(dst, 0) = n0;
    F<std::uint64_t>(dst, 8) = n1;
    Manager old_mgr = F<Manager>(dst, 0x10);
    t.inv = F<void*>(dst, 0x18);
    F<Manager>(dst, 0x10) = m;
    F<void*>(dst, 0x18) = inv;
    t.mgr = (old_mgr == skip) ? nullptr : old_mgr;
}

// std::map move assignment (equal allocators): erase dst, steal src.
// `hdr` is the offset of the _Rb_tree_header (color +0, root +8, leftmost
// +0x10, rightmost +0x18, node_count +0x20).
inline void MapMoveAssign(void* dst, void* src, std::ptrdiff_t hdr, void (*erase)(void*)) {
    erase(F<void*>(dst, hdr + 8));
    char* dh = At(dst, hdr);
    F<void*>(dst, hdr + 8) = nullptr;
    F<void*>(dst, hdr + 0x10) = dh;
    F<void*>(dst, hdr + 0x18) = dh;
    F<std::uint64_t>(dst, hdr + 0x20) = 0;
    void* root = F<void*>(src, hdr + 8);
    if (root != nullptr) {
        char* sh = At(src, hdr);
        F<std::int32_t>(dst, hdr) = F<std::int32_t>(src, hdr);
        F<void*>(dst, hdr + 8) = root;
        F<void*>(dst, hdr + 0x10) = F<void*>(src, hdr + 0x10);
        F<void*>(dst, hdr + 0x18) = F<void*>(src, hdr + 0x18);
        F<void*>(root, 8) = dh;
        F<std::uint64_t>(dst, hdr + 0x20) = F<std::uint64_t>(src, hdr + 0x20);
        F<void*>(src, hdr + 8) = nullptr;
        F<void*>(src, hdr + 0x10) = sh;
        F<void*>(src, hdr + 0x18) = sh;
        F<std::uint64_t>(src, hdr + 0x20) = 0;
    }
}

// _Rb_tree::_Reuse_or_alloc_node as laid out on the original stack.
struct ReuseOrAllocNode {
    void* root;
    void* nodes;
    void* tree;
    void (*erase)(void*);  // not part of the original object (static callee)
    ~ReuseOrAllocNode() {
        if (root != nullptr) erase(root);
    }
};

// std::map copy assignment (libstdc++ _Rb_tree::operator= with node reuse).
// `tree` is the offset of the _Rb_tree object (header at tree + 8).
inline void MapCopyAssign(void* dst, void* src, std::ptrdiff_t tree,
                          void* (*copy)(void*, void*, void*), void (*erase)(void*)) {
    if (At(dst, tree) == At(src, tree)) return;
    char* dh = At(dst, tree + 8);
    void* root = F<void*>(dst, tree + 0x10);
    void* right = F<void*>(dst, tree + 0x20);
    ReuseOrAllocNode roan{root, right, At(dst, tree), erase};
    if (root != nullptr) {
        void* l = F<void*>(right, 0x10);
        F<void*>(root, 8) = nullptr;
        if (l != nullptr) roan.nodes = l;
    } else {
        roan.nodes = nullptr;
    }
    F<void*>(dst, tree + 0x10) = nullptr;
    void* sroot = F<void*>(src, tree + 0x10);
    F<void*>(dst, tree + 0x18) = dh;
    F<void*>(dst, tree + 0x20) = dh;
    F<std::uint64_t>(dst, tree + 0x28) = 0;
    if (sroot != nullptr) {
        char* r = static_cast<char*>(copy(sroot, dh, &roan));
        char* x = r;
        char* y;
        do {
            y = x;
            x = F<char*>(x, 0x10);
        } while (x != nullptr);
        F<void*>(dst, tree + 0x18) = y;
        x = r;
        do {
            y = x;
            x = F<char*>(x, 0x18);
        } while (x != nullptr);
        std::uint64_t cnt = F<std::uint64_t>(src, tree + 0x28);
        F<void*>(dst, tree + 0x10) = r;
        F<void*>(dst, tree + 0x20) = y;
        F<std::uint64_t>(dst, tree + 0x28) = cnt;
    }
}

// _Sp_counted_base<_S_atomic>::_M_release (inlined fast path).
inline void SpRelease(void* ctrl) {
    if (F<std::uint64_t>(ctrl, 8) == 0x100000001ull) {
        F<std::uint64_t>(ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

struct DeleteGuard {
    void* p;
    std::uint64_t n;
    ~DeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, n);
    }
};

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// Lazily constructed application singleton (pointer reached through the
// .refptr slot at 0x140d04b70).
inline char* App() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        {
            DeleteGuard g{app, 0x115f0};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

// Unrolled levels of 0x140373390: level 0/1 release inline, deeper levels call
// the out-of-line _M_release, level 8 recurses through the original entry.
template <int L>
void EraseLevel(void* tree, char* x) {
    for (;;) {
        if constexpr (L == 8) {
            ::sub_140373390(tree, F<void*>(x, 0x18));
        } else {
            char* r = F<char*>(x, 0x18);
            if (r != nullptr) EraseLevel<L + 1>(tree, r);
        }
        void* ctrl = F<void*>(x, 0x30);
        char* next = F<char*>(x, 0x10);
        if (ctrl != nullptr) {
            if constexpr (L < 2) {
                SpRelease(ctrl);
            } else {
                sub_1400057b0(ctrl);
            }
        }
        sub_140af1ff0(x, 0x38);
        if (next == nullptr) return;
        x = next;
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x14036bd80: constructor of a large NativeAvatarRenderFrame state block
// (0x15a90 bytes touched): constructs the embedded callback bundles via
// sub_14035fc30 / sub_1403685c0 and value-initialises the std::function,
// std::map (empty header: left/right point at the header) and scalar members
// in between.  The original is a straight-line sequence of stores between the
// 32 constructor calls (no landing pads); the stores of each call-free run are
// reproduced exactly (zero runs as memset, header self-pointers and the two
// 1000000 constants as typed stores), in the same position relative to the calls.
std::uint64_t sub_14036bd80(void* self) {
    char* b = static_cast<char*>(self);
    std::uint64_t last;
    ::sub_14035fc30(b + 0x0);
    ::sub_1403685c0(b + 0x2f8);
    std::memset(b + 0x44d0, 0, 0x100);
    std::memset(b + 0x45d8, 0, 0x4);
    std::memset(b + 0x45e0, 0, 0x8);
    std::memset(b + 0x45f8, 0, 0x8);
    std::memset(b + 0x4608, 0, 0x4);
    std::memset(b + 0x4610, 0, 0x8);
    std::memset(b + 0x4628, 0, 0x28);
    std::memset(b + 0x4658, 0, 0x4);
    std::memset(b + 0x4660, 0, 0x8);
    std::memset(b + 0x4678, 0, 0x68);
    std::memset(b + 0x46e8, 0, 0x4);
    std::memset(b + 0x46f0, 0, 0x8);
    std::memset(b + 0x4708, 0, 0xc);
    std::memset(b + 0x4718, 0, 0xa0);
    F<void*>(b, 0x45e8) = b + 0x45d8;
    F<void*>(b, 0x45f0) = b + 0x45d8;
    F<void*>(b, 0x4618) = b + 0x4608;
    F<void*>(b, 0x4620) = b + 0x4608;
    F<void*>(b, 0x4668) = b + 0x4658;
    F<void*>(b, 0x4670) = b + 0x4658;
    F<void*>(b, 0x46f8) = b + 0x46e8;
    F<void*>(b, 0x4700) = b + 0x46e8;
    ::sub_14035fc30(b + 0x47b8);
    ::sub_14035fc30(b + 0x4ab0);
    std::memset(b + 0x4da8, 0, 0x80);
    std::memset(b + 0x4e30, 0, 0x4);
    std::memset(b + 0x4e38, 0, 0x8);
    std::memset(b + 0x4e50, 0, 0x28);
    std::memset(b + 0x4e80, 0, 0x4);
    std::memset(b + 0x4e88, 0, 0x8);
    std::memset(b + 0x4ea0, 0, 0x168);
    std::memset(b + 0x5010, 0, 0x4);
    std::memset(b + 0x5018, 0, 0x8);
    std::memset(b + 0x5030, 0, 0x8);
    std::memset(b + 0x5040, 0, 0x4);
    std::memset(b + 0x5048, 0, 0x8);
    std::memset(b + 0x5060, 0, 0x28);
    std::memset(b + 0x5090, 0, 0x4);
    std::memset(b + 0x5098, 0, 0x8);
    std::memset(b + 0x50b0, 0, 0x28);
    std::memset(b + 0x50e0, 0, 0x4);
    std::memset(b + 0x50e8, 0, 0x8);
    std::memset(b + 0x5100, 0, 0x48);
    std::memset(b + 0x5158, 0, 0x4);
    std::memset(b + 0x5160, 0, 0x8);
    std::memset(b + 0x5178, 0, 0x48);
    F<void*>(b, 0x4e40) = b + 0x4e30;
    F<void*>(b, 0x4e48) = b + 0x4e30;
    F<void*>(b, 0x4e90) = b + 0x4e80;
    F<void*>(b, 0x4e98) = b + 0x4e80;
    F<void*>(b, 0x5020) = b + 0x5010;
    F<void*>(b, 0x5028) = b + 0x5010;
    F<void*>(b, 0x5050) = b + 0x5040;
    F<void*>(b, 0x5058) = b + 0x5040;
    F<void*>(b, 0x50a0) = b + 0x5090;
    F<void*>(b, 0x50a8) = b + 0x5090;
    F<void*>(b, 0x50f0) = b + 0x50e0;
    F<void*>(b, 0x50f8) = b + 0x50e0;
    F<void*>(b, 0x5168) = b + 0x5158;
    F<void*>(b, 0x5170) = b + 0x5158;
    F<std::uint64_t>(b, 0x5148) = 0xf4240;
    ::sub_14035fc30(b + 0x51c0);
    std::memset(b + 0x54b8, 0, 0x80);
    std::memset(b + 0x5540, 0, 0x4);
    std::memset(b + 0x5548, 0, 0x8);
    std::memset(b + 0x5560, 0, 0x28);
    std::memset(b + 0x5590, 0, 0x4);
    std::memset(b + 0x5598, 0, 0x8);
    std::memset(b + 0x55b0, 0, 0xa8);
    std::memset(b + 0x5660, 0, 0x4);
    std::memset(b + 0x5668, 0, 0x8);
    std::memset(b + 0x5680, 0, 0x68);
    F<void*>(b, 0x5550) = b + 0x5540;
    F<void*>(b, 0x5558) = b + 0x5540;
    F<void*>(b, 0x55a0) = b + 0x5590;
    F<void*>(b, 0x55a8) = b + 0x5590;
    F<void*>(b, 0x5670) = b + 0x5660;
    F<void*>(b, 0x5678) = b + 0x5660;
    ::sub_14035fc30(b + 0x56e8);
    std::memset(b + 0x59e8, 0, 0x4);
    std::memset(b + 0x59f0, 0, 0x8);
    std::memset(b + 0x5a08, 0, 0x48);
    F<void*>(b, 0x59f8) = b + 0x59e8;
    F<void*>(b, 0x5a00) = b + 0x59e8;
    ::sub_14035fc30(b + 0x5a50);
    std::memset(b + 0x5d48, 0, 0x1a8);
    std::memset(b + 0x5ef8, 0, 0x4);
    std::memset(b + 0x5f00, 0, 0x8);
    std::memset(b + 0x5f18, 0, 0x28);
    std::memset(b + 0x5f48, 0, 0x4);
    std::memset(b + 0x5f50, 0, 0x8);
    std::memset(b + 0x5f68, 0, 0xa8);
    std::memset(b + 0x6018, 0, 0x4);
    std::memset(b + 0x6020, 0, 0x8);
    std::memset(b + 0x6038, 0, 0x68);
    std::memset(b + 0x60a8, 0, 0x4);
    std::memset(b + 0x60b0, 0, 0x8);
    std::memset(b + 0x60c8, 0, 0x28);
    F<void*>(b, 0x5f08) = b + 0x5ef8;
    F<void*>(b, 0x5f10) = b + 0x5ef8;
    F<void*>(b, 0x5f58) = b + 0x5f48;
    F<void*>(b, 0x5f60) = b + 0x5f48;
    F<void*>(b, 0x6028) = b + 0x6018;
    F<void*>(b, 0x6030) = b + 0x6018;
    F<void*>(b, 0x60b8) = b + 0x60a8;
    F<void*>(b, 0x60c0) = b + 0x60a8;
    ::sub_14035fc30(b + 0x60f0);
    std::memset(b + 0x63f0, 0, 0x4);
    std::memset(b + 0x63f8, 0, 0x8);
    std::memset(b + 0x6410, 0, 0x230);
    std::memset(b + 0x6648, 0, 0x4);
    std::memset(b + 0x6650, 0, 0x8);
    std::memset(b + 0x6668, 0, 0x28);
    std::memset(b + 0x6698, 0, 0x4);
    std::memset(b + 0x66a0, 0, 0x8);
    std::memset(b + 0x66b8, 0, 0x88);
    std::memset(b + 0x6748, 0, 0x4);
    std::memset(b + 0x6750, 0, 0x8);
    std::memset(b + 0x6768, 0, 0x250);
    std::memset(b + 0x69c0, 0, 0x4);
    std::memset(b + 0x69c8, 0, 0x8);
    std::memset(b + 0x69e0, 0, 0x128);
    F<void*>(b, 0x6400) = b + 0x63f0;
    F<void*>(b, 0x6408) = b + 0x63f0;
    F<void*>(b, 0x6658) = b + 0x6648;
    F<void*>(b, 0x6660) = b + 0x6648;
    F<void*>(b, 0x66a8) = b + 0x6698;
    F<void*>(b, 0x66b0) = b + 0x6698;
    F<void*>(b, 0x6758) = b + 0x6748;
    F<void*>(b, 0x6760) = b + 0x6748;
    F<void*>(b, 0x69d0) = b + 0x69c0;
    F<void*>(b, 0x69d8) = b + 0x69c0;
    ::sub_14035fc30(b + 0x6b08);
    std::memset(b + 0x6e00, 0, 0x20);
    std::memset(b + 0x6e28, 0, 0x4);
    std::memset(b + 0x6e30, 0, 0x8);
    std::memset(b + 0x6e48, 0, 0x88);
    F<void*>(b, 0x6e38) = b + 0x6e28;
    F<void*>(b, 0x6e40) = b + 0x6e28;
    ::sub_1403685c0(b + 0x6ed0);
    std::memset(b + 0xb0a8, 0, 0x188);
    ::sub_14035fc30(b + 0xb230);
    ::sub_14035fc30(b + 0xb528);
    std::memset(b + 0xb820, 0, 0x80);
    std::memset(b + 0xb8a8, 0, 0x4);
    std::memset(b + 0xb8b0, 0, 0x8);
    std::memset(b + 0xb8c8, 0, 0x28);
    std::memset(b + 0xb8f8, 0, 0x4);
    std::memset(b + 0xb900, 0, 0x8);
    std::memset(b + 0xb918, 0, 0x68);
    std::memset(b + 0xb988, 0, 0x4);
    std::memset(b + 0xb990, 0, 0x8);
    std::memset(b + 0xb9a8, 0, 0x28);
    std::memset(b + 0xb9d8, 0, 0x4);
    std::memset(b + 0xb9e0, 0, 0x8);
    std::memset(b + 0xb9f8, 0, 0x150);
    std::memset(b + 0xbb50, 0, 0x4);
    std::memset(b + 0xbb58, 0, 0x8);
    std::memset(b + 0xbb70, 0, 0x8);
    std::memset(b + 0xbb80, 0, 0x4);
    std::memset(b + 0xbb88, 0, 0x8);
    std::memset(b + 0xbba0, 0, 0x48);
    F<void*>(b, 0xb8b8) = b + 0xb8a8;
    F<void*>(b, 0xb8c0) = b + 0xb8a8;
    F<void*>(b, 0xb908) = b + 0xb8f8;
    F<void*>(b, 0xb910) = b + 0xb8f8;
    F<void*>(b, 0xb998) = b + 0xb988;
    F<void*>(b, 0xb9a0) = b + 0xb988;
    F<void*>(b, 0xb9e8) = b + 0xb9d8;
    F<void*>(b, 0xb9f0) = b + 0xb9d8;
    F<void*>(b, 0xbb60) = b + 0xbb50;
    F<void*>(b, 0xbb68) = b + 0xbb50;
    F<void*>(b, 0xbb90) = b + 0xbb80;
    F<void*>(b, 0xbb98) = b + 0xbb80;
    ::sub_14035fc30(b + 0xbbe8);
    std::memset(b + 0xbee0, 0, 0x20);
    ::sub_14035fc30(b + 0xbf00);
    std::memset(b + 0xc200, 0, 0x4);
    std::memset(b + 0xc208, 0, 0x8);
    std::memset(b + 0xc220, 0, 0x250);
    F<void*>(b, 0xc210) = b + 0xc200;
    F<void*>(b, 0xc218) = b + 0xc200;
    ::sub_14035fc30(b + 0xc470);
    ::sub_14035fc30(b + 0xc768);
    ::sub_14035fc30(b + 0xca60);
    std::memset(b + 0xcd58, 0, 0x80);
    std::memset(b + 0xcde0, 0, 0x4);
    std::memset(b + 0xcde8, 0, 0x8);
    std::memset(b + 0xce00, 0, 0x28);
    std::memset(b + 0xce30, 0, 0x4);
    std::memset(b + 0xce38, 0, 0x8);
    std::memset(b + 0xce50, 0, 0xa8);
    std::memset(b + 0xcf00, 0, 0x4);
    std::memset(b + 0xcf08, 0, 0x8);
    std::memset(b + 0xcf20, 0, 0x48);
    std::memset(b + 0xcf70, 0, 0x4);
    std::memset(b + 0xcf78, 0, 0x8);
    std::memset(b + 0xcf90, 0, 0x48);
    F<void*>(b, 0xcdf0) = b + 0xcde0;
    F<void*>(b, 0xcdf8) = b + 0xcde0;
    F<void*>(b, 0xce40) = b + 0xce30;
    F<void*>(b, 0xce48) = b + 0xce30;
    F<void*>(b, 0xcf10) = b + 0xcf00;
    F<void*>(b, 0xcf18) = b + 0xcf00;
    F<void*>(b, 0xcf80) = b + 0xcf70;
    F<void*>(b, 0xcf88) = b + 0xcf70;
    ::sub_14035fc30(b + 0xcfd8);
    std::memset(b + 0xd2d0, 0, 0x180);
    std::memset(b + 0xd458, 0, 0x4);
    std::memset(b + 0xd460, 0, 0x8);
    std::memset(b + 0xd478, 0, 0x48);
    F<void*>(b, 0xd468) = b + 0xd458;
    F<void*>(b, 0xd470) = b + 0xd458;
    ::sub_14035fc30(b + 0xd4c0);
    std::memset(b + 0xd7b8, 0, 0x20);
    ::sub_14035fc30(b + 0xd7d8);
    std::memset(b + 0xdad0, 0, 0x80);
    std::memset(b + 0xdb58, 0, 0x4);
    std::memset(b + 0xdb60, 0, 0x8);
    std::memset(b + 0xdb78, 0, 0x28);
    std::memset(b + 0xdba8, 0, 0x4);
    std::memset(b + 0xdbb0, 0, 0x8);
    std::memset(b + 0xdbc8, 0, 0xa8);
    std::memset(b + 0xdc78, 0, 0x4);
    std::memset(b + 0xdc80, 0, 0x8);
    std::memset(b + 0xdc98, 0, 0xc8);
    std::memset(b + 0xdd68, 0, 0x4);
    std::memset(b + 0xdd70, 0, 0x8);
    std::memset(b + 0xdd88, 0, 0x28);
    std::memset(b + 0xddb8, 0, 0x4);
    std::memset(b + 0xddc0, 0, 0x8);
    std::memset(b + 0xddd8, 0, 0x168);
    std::memset(b + 0xdf48, 0, 0x4);
    std::memset(b + 0xdf50, 0, 0x8);
    std::memset(b + 0xdf68, 0, 0x28);
    F<void*>(b, 0xdb68) = b + 0xdb58;
    F<void*>(b, 0xdb70) = b + 0xdb58;
    F<void*>(b, 0xdbb8) = b + 0xdba8;
    F<void*>(b, 0xdbc0) = b + 0xdba8;
    F<void*>(b, 0xdc88) = b + 0xdc78;
    F<void*>(b, 0xdc90) = b + 0xdc78;
    F<void*>(b, 0xdd78) = b + 0xdd68;
    F<void*>(b, 0xdd80) = b + 0xdd68;
    F<void*>(b, 0xddc8) = b + 0xddb8;
    F<void*>(b, 0xddd0) = b + 0xddb8;
    F<void*>(b, 0xdf58) = b + 0xdf48;
    F<void*>(b, 0xdf60) = b + 0xdf48;
    ::sub_14035fc30(b + 0xdf90);
    std::memset(b + 0xe288, 0, 0x80);
    std::memset(b + 0xe310, 0, 0x4);
    std::memset(b + 0xe318, 0, 0x8);
    std::memset(b + 0xe330, 0, 0x28);
    std::memset(b + 0xe360, 0, 0x4);
    std::memset(b + 0xe368, 0, 0x8);
    std::memset(b + 0xe380, 0, 0x68);
    std::memset(b + 0xe3f0, 0, 0x4);
    std::memset(b + 0xe3f8, 0, 0x8);
    std::memset(b + 0xe410, 0, 0x28);
    std::memset(b + 0xe440, 0, 0x4);
    std::memset(b + 0xe448, 0, 0x8);
    std::memset(b + 0xe460, 0, 0x150);
    std::memset(b + 0xe5b8, 0, 0x4);
    std::memset(b + 0xe5c0, 0, 0x8);
    std::memset(b + 0xe5d8, 0, 0x8);
    std::memset(b + 0xe5e8, 0, 0x4);
    std::memset(b + 0xe5f0, 0, 0x8);
    std::memset(b + 0xe608, 0, 0x48);
    F<void*>(b, 0xe320) = b + 0xe310;
    F<void*>(b, 0xe328) = b + 0xe310;
    F<void*>(b, 0xe370) = b + 0xe360;
    F<void*>(b, 0xe378) = b + 0xe360;
    F<void*>(b, 0xe400) = b + 0xe3f0;
    F<void*>(b, 0xe408) = b + 0xe3f0;
    F<void*>(b, 0xe450) = b + 0xe440;
    F<void*>(b, 0xe458) = b + 0xe440;
    F<void*>(b, 0xe5c8) = b + 0xe5b8;
    F<void*>(b, 0xe5d0) = b + 0xe5b8;
    F<void*>(b, 0xe5f8) = b + 0xe5e8;
    F<void*>(b, 0xe600) = b + 0xe5e8;
    ::sub_14035fc30(b + 0xe650);
    ::sub_14035fc30(b + 0xe948);
    std::memset(b + 0xec40, 0, 0x20);
    ::sub_14035fc30(b + 0xec60);
    std::memset(b + 0xef58, 0, 0x80);
    std::memset(b + 0xefe0, 0, 0x4);
    std::memset(b + 0xefe8, 0, 0x8);
    std::memset(b + 0xf000, 0, 0x28);
    std::memset(b + 0xf030, 0, 0x4);
    std::memset(b + 0xf038, 0, 0x8);
    std::memset(b + 0xf050, 0, 0x168);
    std::memset(b + 0xf1c0, 0, 0x4);
    std::memset(b + 0xf1c8, 0, 0x8);
    std::memset(b + 0xf1e0, 0, 0x8);
    std::memset(b + 0xf1f0, 0, 0x4);
    std::memset(b + 0xf1f8, 0, 0x8);
    std::memset(b + 0xf210, 0, 0x28);
    std::memset(b + 0xf240, 0, 0x4);
    std::memset(b + 0xf248, 0, 0x8);
    std::memset(b + 0xf260, 0, 0x28);
    std::memset(b + 0xf290, 0, 0x4);
    std::memset(b + 0xf298, 0, 0x8);
    std::memset(b + 0xf2b0, 0, 0x48);
    std::memset(b + 0xf308, 0, 0x4);
    std::memset(b + 0xf310, 0, 0x8);
    std::memset(b + 0xf328, 0, 0x48);
    F<void*>(b, 0xeff0) = b + 0xefe0;
    F<void*>(b, 0xeff8) = b + 0xefe0;
    F<void*>(b, 0xf040) = b + 0xf030;
    F<void*>(b, 0xf048) = b + 0xf030;
    F<void*>(b, 0xf1d0) = b + 0xf1c0;
    F<void*>(b, 0xf1d8) = b + 0xf1c0;
    F<void*>(b, 0xf200) = b + 0xf1f0;
    F<void*>(b, 0xf208) = b + 0xf1f0;
    F<void*>(b, 0xf250) = b + 0xf240;
    F<void*>(b, 0xf258) = b + 0xf240;
    F<void*>(b, 0xf2a0) = b + 0xf290;
    F<void*>(b, 0xf2a8) = b + 0xf290;
    F<void*>(b, 0xf318) = b + 0xf308;
    F<void*>(b, 0xf320) = b + 0xf308;
    F<std::uint64_t>(b, 0xf2f8) = 0xf4240;
    ::sub_14035fc30(b + 0xf370);
    std::memset(b + 0xf668, 0, 0x80);
    std::memset(b + 0xf6f0, 0, 0x4);
    std::memset(b + 0xf6f8, 0, 0x8);
    std::memset(b + 0xf710, 0, 0x28);
    std::memset(b + 0xf740, 0, 0x4);
    std::memset(b + 0xf748, 0, 0x8);
    std::memset(b + 0xf760, 0, 0xa8);
    std::memset(b + 0xf810, 0, 0x4);
    std::memset(b + 0xf818, 0, 0x8);
    std::memset(b + 0xf830, 0, 0xa8);
    F<void*>(b, 0xf700) = b + 0xf6f0;
    F<void*>(b, 0xf708) = b + 0xf6f0;
    F<void*>(b, 0xf750) = b + 0xf740;
    F<void*>(b, 0xf758) = b + 0xf740;
    F<void*>(b, 0xf820) = b + 0xf810;
    F<void*>(b, 0xf828) = b + 0xf810;
    ::sub_14035fc30(b + 0xf8d8);
    ::sub_14035fc30(b + 0xfbd0);
    std::memset(b + 0xfec8, 0, 0x1a8);
    std::memset(b + 0x10078, 0, 0x4);
    std::memset(b + 0x10080, 0, 0x8);
    std::memset(b + 0x10098, 0, 0x28);
    std::memset(b + 0x100c8, 0, 0x4);
    std::memset(b + 0x100d0, 0, 0x8);
    std::memset(b + 0x100e8, 0, 0xa8);
    std::memset(b + 0x10198, 0, 0x4);
    std::memset(b + 0x101a0, 0, 0x8);
    std::memset(b + 0x101b8, 0, 0x68);
    std::memset(b + 0x10228, 0, 0x4);
    std::memset(b + 0x10230, 0, 0x8);
    std::memset(b + 0x10248, 0, 0x28);
    F<void*>(b, 0x10088) = b + 0x10078;
    F<void*>(b, 0x10090) = b + 0x10078;
    F<void*>(b, 0x100d8) = b + 0x100c8;
    F<void*>(b, 0x100e0) = b + 0x100c8;
    F<void*>(b, 0x101a8) = b + 0x10198;
    F<void*>(b, 0x101b0) = b + 0x10198;
    F<void*>(b, 0x10238) = b + 0x10228;
    F<void*>(b, 0x10240) = b + 0x10228;
    ::sub_14035fc30(b + 0x10270);
    std::memset(b + 0x10570, 0, 0x4);
    std::memset(b + 0x10578, 0, 0x8);
    std::memset(b + 0x10590, 0, 0x230);
    std::memset(b + 0x107c8, 0, 0x4);
    std::memset(b + 0x107d0, 0, 0x8);
    std::memset(b + 0x107e8, 0, 0x28);
    std::memset(b + 0x10818, 0, 0x4);
    std::memset(b + 0x10820, 0, 0x8);
    std::memset(b + 0x10838, 0, 0x88);
    std::memset(b + 0x108c8, 0, 0x4);
    std::memset(b + 0x108d0, 0, 0x8);
    std::memset(b + 0x108e8, 0, 0x250);
    std::memset(b + 0x10b40, 0, 0x4);
    std::memset(b + 0x10b48, 0, 0x8);
    std::memset(b + 0x10b60, 0, 0xa8);
    F<void*>(b, 0x10580) = b + 0x10570;
    F<void*>(b, 0x10588) = b + 0x10570;
    F<void*>(b, 0x107d8) = b + 0x107c8;
    F<void*>(b, 0x107e0) = b + 0x107c8;
    F<void*>(b, 0x10828) = b + 0x10818;
    F<void*>(b, 0x10830) = b + 0x10818;
    F<void*>(b, 0x108d8) = b + 0x108c8;
    F<void*>(b, 0x108e0) = b + 0x108c8;
    F<void*>(b, 0x10b50) = b + 0x10b40;
    F<void*>(b, 0x10b58) = b + 0x10b40;
    ::sub_14035fc30(b + 0x10c08);
    std::memset(b + 0x10f08, 0, 0x4);
    std::memset(b + 0x10f10, 0, 0x8);
    std::memset(b + 0x10f28, 0, 0x68);
    F<void*>(b, 0x10f18) = b + 0x10f08;
    F<void*>(b, 0x10f20) = b + 0x10f08;
    ::sub_14035fc30(b + 0x10f90);
    ::sub_14035fc30(b + 0x11288);
    std::memset(b + 0x11580, 0, 0x80);
    std::memset(b + 0x11608, 0, 0x4);
    std::memset(b + 0x11610, 0, 0x8);
    std::memset(b + 0x11628, 0, 0x28);
    std::memset(b + 0x11658, 0, 0x4);
    std::memset(b + 0x11660, 0, 0x8);
    std::memset(b + 0x11678, 0, 0xa8);
    std::memset(b + 0x11728, 0, 0x4);
    std::memset(b + 0x11730, 0, 0x8);
    std::memset(b + 0x11748, 0, 0x48);
    std::memset(b + 0x11798, 0, 0x4);
    std::memset(b + 0x117a0, 0, 0x8);
    std::memset(b + 0x117b8, 0, 0x48);
    std::memset(b + 0x11808, 0, 0x4);
    std::memset(b + 0x11810, 0, 0x8);
    std::memset(b + 0x11828, 0, 0x88);
    F<void*>(b, 0x11618) = b + 0x11608;
    F<void*>(b, 0x11620) = b + 0x11608;
    F<void*>(b, 0x11668) = b + 0x11658;
    F<void*>(b, 0x11670) = b + 0x11658;
    F<void*>(b, 0x11738) = b + 0x11728;
    F<void*>(b, 0x11740) = b + 0x11728;
    F<void*>(b, 0x117a8) = b + 0x11798;
    F<void*>(b, 0x117b0) = b + 0x11798;
    F<void*>(b, 0x11818) = b + 0x11808;
    F<void*>(b, 0x11820) = b + 0x11808;
    last = ::sub_1403685c0(b + 0x118b0);
    std::memset(b + 0x15a88, 0, 0x8);
    return last;
}

// ---------------------------------------------------------------------------
// 0x14036fb30: move assignment of a callback bundle (std::function members,
// a qword at +0x120 and three std::map members).  Returns rax as compiled.
std::uint64_t sub_14036fb30(void* dst, void* src) {
    FnMoveAssign(At(dst, 0x00), At(src, 0x00), &::sub_140367640);
    FnMoveAssign(At(dst, 0x20), At(src, 0x20));
    FnMoveAssign(At(dst, 0x40), At(src, 0x40));
    FnMoveAssign(At(dst, 0x60), At(src, 0x60));
    FnMoveAssign(At(dst, 0x80), At(src, 0x80));
    FnMoveAssign(At(dst, 0xa0), At(src, 0xa0));
    FnMoveAssign(At(dst, 0xc0), At(src, 0xc0));
    FnMoveAssign(At(dst, 0xe0), At(src, 0xe0));
    FnMoveAssign(At(dst, 0x100), At(src, 0x100));
    F<std::uint64_t>(dst, 0x120) = F<std::uint64_t>(src, 0x120);
    FnMoveAssign(At(dst, 0x128), At(src, 0x128));
    FnMoveAssign(At(dst, 0x148), At(src, 0x148));
    FnMoveAssign(At(dst, 0x168), At(src, 0x168));
    FnMoveAssign(At(dst, 0x188), At(src, 0x188));
    MapMoveAssign(dst, src, 0x1b0, &sub_14009c910);
    FnMoveAssign(At(dst, 0x1d8), At(src, 0x1d8));
    MapMoveAssign(dst, src, 0x200, &sub_14009cac0);
    FnMoveAssign(At(dst, 0x228), At(src, 0x228));
    FnMoveAssign(At(dst, 0x248), At(src, 0x248));
    FnMoveAssign(At(dst, 0x268), At(src, 0x268), &::sub_140374080);
    FnMoveAssign(At(dst, 0x288), At(src, 0x288));
    FnMoveAssign(At(dst, 0x2a8), At(src, 0x2a8));
    bool moved = F<void*>(src, 0x2d8) != nullptr;
    MapMoveAssign(dst, src, 0x2d0, &sub_1402441c0);
    return reinterpret_cast<std::uint64_t>(moved ? At(src, 0x2d0) : At(dst, 0x2d0));
}

// 0x140370670: copy assignment of a callback bundle (std::function members,
// a sub-object at +0x80 and a std::map at +0xd0).
void sub_140370670(void* dst, void* src) {
    FnCopyAssign(At(dst, 0x00), At(src, 0x00));
    FnCopyAssign(At(dst, 0x20), At(src, 0x20));
    FnCopyAssign(At(dst, 0x40), At(src, 0x40));
    FnCopyAssign(At(dst, 0x60), At(src, 0x60));
    ::sub_140378b20(At(dst, 0x80), At(src, 0x80));
    FnCopyAssign(At(dst, 0xb0), At(src, 0xb0));
    MapCopyAssign(dst, src, 0xd0, &sub_14037af70, &sub_14009cac0);
    FnCopyAssign(At(dst, 0x100), At(src, 0x100));
    FnCopyAssign(At(dst, 0x120), At(src, 0x120));
    FnCopyAssign(At(dst, 0x140), At(src, 0x140), &::sub_140374080);
}

// 0x1403720a0: copy assignment of nine std::function members plus a qword.
std::uint64_t sub_1403720a0(void* dst, void* src) {
    FnCopyAssign(At(dst, 0x00), At(src, 0x00), &::sub_140367640);
    FnCopyAssign(At(dst, 0x20), At(src, 0x20));
    FnCopyAssign(At(dst, 0x40), At(src, 0x40));
    FnCopyAssign(At(dst, 0x60), At(src, 0x60));
    FnCopyAssign(At(dst, 0x80), At(src, 0x80));
    FnCopyAssign(At(dst, 0xa0), At(src, 0xa0));
    FnCopyAssign(At(dst, 0xc0), At(src, 0xc0));
    FnCopyAssign(At(dst, 0xe0), At(src, 0xe0));
    FnCopyAssign(At(dst, 0x100), At(src, 0x100));
    std::uint64_t v = F<std::uint64_t>(src, 0x120);
    F<std::uint64_t>(dst, 0x120) = v;
    return v;
}

// 0x140372740: copy assignment of the composite (0x1403720a0 part, 0x140370670
// part at +0x128, two std::functions, tail call for the member at +0x2c8).
std::uint64_t sub_140372740(void* dst, void* src) {
    ::sub_1403720a0(dst, src);
    ::sub_140370670(At(dst, 0x128), At(src, 0x128));
    FnCopyAssign(At(dst, 0x288), At(src, 0x288));
    FnCopyAssign(At(dst, 0x2a8), At(src, 0x2a8));
    return sub_140379840(At(dst, 0x2c8), At(src, 0x2c8));
}

// 0x140372900: copy assignment of the larger composite (0x140370670 part first).
std::uint64_t sub_140372900(void* dst, void* src) {
    ::sub_140370670(dst, src);
    FnCopyAssign(At(dst, 0x160), At(src, 0x160));
    FnCopyAssign(At(dst, 0x180), At(src, 0x180));
    FnCopyAssign(At(dst, 0x1a0), At(src, 0x1a0));
    FnCopyAssign(At(dst, 0x1c0), At(src, 0x1c0));
    FnCopyAssign(At(dst, 0x1e0), At(src, 0x1e0));
    FnCopyAssign(At(dst, 0x200), At(src, 0x200));
    FnCopyAssign(At(dst, 0x220), At(src, 0x220), &::sub_140366f50);
    FnCopyAssign(At(dst, 0x240), At(src, 0x240), &::sub_140366f90);
    ::sub_1403796d0(At(dst, 0x260), At(src, 0x260));
    MapCopyAssign(dst, src, 0x290, &sub_14037b490, &sub_140244520);
    FnCopyAssign(At(dst, 0x2c0), At(src, 0x2c0));
    ::sub_140378c90(At(dst, 0x2e0), At(src, 0x2e0));
    FnCopyAssign(At(dst, 0x310), At(src, 0x310), &::sub_140373f80);
    ::sub_140378e00(At(dst, 0x330), At(src, 0x330));
    FnCopyAssign(At(dst, 0x360), At(src, 0x360));
    ::sub_140159020(At(dst, 0x380), At(src, 0x380));
    std::uint64_t v = F<std::uint64_t>(src, 0x3a0);
    F<std::uint64_t>(dst, 0x3a0) = v;
    return v;
}

namespace {
inline void FnDestroy(void* f) {
    Manager m = F<Manager>(f, 0x10);
    if (m != nullptr) m(f, f, 3);
}
// _Rb_tree::~_Rb_tree -> _M_erase(root) unrolled one level (node size 0x30).
inline void MapErase(void* root_field, void (*erase)(void*)) {
    char* x = F<char*>(root_field, 0);
    while (x != nullptr) {
        erase(F<void*>(x, 0x18));
        char* cur = x;
        x = F<char*>(x, 0x10);
        sub_140af1ff0(cur, 0x30);
    }
}

// Exception-path destruction of the 0x140370dc0 local (members in reverse).
struct AccessoryLocalGuard {
    char* l;
    ~AccessoryLocalGuard() {
        if (l == nullptr) return;
        for (std::ptrdiff_t off = 0x308; off >= 0x208; off -= 0x20) FnDestroy(l + off);
        FnDestroy(l + 0x1e0);
        MapErase(l + 0x1c0, &sub_1402420a0);
        FnDestroy(l + 0x190);
        MapErase(l + 0x170, &sub_1402446d0);
        FnDestroy(l + 0x140);
        FnDestroy(l + 0x120);
        FnDestroy(l + 0x100);
        MapErase(l + 0xe0, &sub_14009cac0);
        FnDestroy(l + 0xb0);
        MapErase(l + 0x90, &sub_14009c910);
        FnDestroy(l + 0x60);
        FnDestroy(l + 0x40);
        FnDestroy(l + 0x20);
        FnDestroy(l + 0x00);
    }
};

inline void InitMapHeader(char* l, std::ptrdiff_t hdr) {
    F<void*>(l, hdr + 0x10) = l + hdr;
    F<void*>(l, hdr + 0x18) = l + hdr;
}

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa9330(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}
}  // namespace

// 0x140370dc0: applies a native accessory to the chest owner registered under
// `key` in the map at (*cap)+0x15db0 (throws out_of_range "native accessory
// chest owner unavailable").  Builds a local callback bundle (copy of the
// bundle at (*cap)+0x15dd8, the eight callbacks made by sub_14035c6e0 and a
// lambda capturing *cap), then drives the item/attribute calls.
std::uint64_t sub_140370dc0(void** cap, std::uint64_t key, float a3, float a4,
                            std::uint64_t /*a5*/, std::uint32_t a6) {
    char* base = static_cast<char*>(cap[0]);
    char* hdr = base + 0x15db0;
    char* x = F<char*>(base, 0x15db8);
    if (x == nullptr) ThrowOutOfRange(GB_GP(const char, 0x140c2ef68));
    char* y = hdr;
    do {
        char* left = F<char*>(x, 0x10);
        char* right = F<char*>(x, 0x18);
        if (F<std::uint64_t>(x, 0x20) < key) {
            x = right;
        } else {
            y = x;
            x = left;
        }
    } while (x != nullptr);
    if (y == hdr || key < F<std::uint64_t>(y, 0x20) || F<void*>(y, 0x28) == nullptr)
        ThrowOutOfRange(GB_GP(const char, 0x140c2ef68));

    // Local bundle L (0x328 bytes at rsp+0x170 in the original).
    alignas(16) char l[0x328];
    std::memset(l, 0, sizeof l);
    InitMapHeader(l, 0x88);
    InitMapHeader(l, 0xd8);
    InitMapHeader(l, 0x168);
    InitMapHeader(l, 0x1b8);
    AccessoryLocalGuard guard{l};

    char* s = base + 0x15dd8;
    ::sub_140370670(l, s);
    ::sub_140378c90(l + 0x160, s + 0x160);
    FnCopyAssign(l + 0x190, s + 0x190, &::sub_140373f80);
    ::sub_140378e00(l + 0x1b0, s + 0x1b0);
    FnCopyAssign(l + 0x1e0, s + 0x1e0);
    F<std::uint64_t>(l, 0x200) = F<std::uint64_t>(s, 0x200);

    {
        alignas(16) char t[0x100];
        sub_14035c6e0(t, At(F<void*>(static_cast<char*>(cap[0]), 0x15a90), 0x240));
        FnMoveAssign(l + 0x208, t + 0x00);
        FnMoveAssign(l + 0x228, t + 0x20);
        FnMoveAssign(l + 0x248, t + 0x40);
        FnMoveAssign(l + 0x268, t + 0x60);
        FnMoveAssign(l + 0x288, t + 0x80);
        FnMoveAssign(l + 0x2a8, t + 0xa0);
        FnMoveAssign(l + 0x2c8, t + 0xc0, &::sub_140366f50);
        FnMoveAssign(l + 0x2e8, t + 0xe0, &::sub_140366f90);
        sub_140191460(t);
    }
    {
        alignas(16) char fn[0x20];
        F<void*>(fn, 0x00) = cap[0];
        F<std::uint64_t>(fn, 0x08) = 0;
        F<Manager>(fn, 0x10) = &::sub_140374040;
        F<void*>(fn, 0x18) = reinterpret_cast<void*>(&::sub_140374780);
        FnMoveAssign(l + 0x308, fn);
    }

    using OwnerFn = char* (*)(void*);
    char* obj = F<char*>(y, 0x28);
    if (sub_14073e870(obj) != 0x51ca28) {
        sub_14085a170(obj, 0x58);
    } else {
        if (F<Manager>(l, 0x10) == nullptr) {
            void* ex = sub_140af2120(16);
            ExFreeGuard g{ex};
            sub_140ac6080(ex, GB_GP(const char, 0x140c2ef98));
            g.p = nullptr;
            sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
        }
        if (F<std::int32_t>(F<OwnerFn>(l, 0x18)(l), 8) > 32) {
            sub_1407a73c0(obj, 0x1450, 0, l);
            char* rsi = static_cast<char*>(sub_1407a72e0(l));
            void* r15 = nullptr;
            std::uint32_t r12 = sub_14073e870(obj + 0x10);
            std::uint32_t b6 = sub_14073e870(obj + 0x54);
            std::uint32_t b7 = sub_14073e870(obj + 0x58);
            float x6, x7;
            std::memcpy(&x6, &b6, 4);
            std::memcpy(&x7, &b7, 4);
            char* rdi = F<char*>(rsi, 8);
            if (rdi != nullptr) r15 = F<void*>(rdi, 8);
            bool adjust = true;
            if (static_cast<std::uint8_t>(a6) > 0xe0) {
                char* st = static_cast<char*>(sub_1407a7190(obj, l));
                adjust = false;
                if (F<std::uint32_t>(st, 0x130) != 0) {
                    a6 = F<std::uint32_t>(st, 0x134);
                    adjust = !(static_cast<std::uint8_t>(a6) > 0xe0);
                }
            }
            if (adjust) {
                const float c = GB_G(float, 0x140c30040);
                x7 = x7 + c;
                x6 = x6 - c;
            }
            if (F<Manager>(l, 0x10) == nullptr) sub_140b99cb0();
            std::int32_t v = F<std::int32_t>(F<OwnerFn>(l, 0x18)(l), 0x78);
            char* st = static_cast<char*>(sub_1407a7190(obj, l));
            std::uint32_t id = F<std::uint32_t>(st, 0xdc);
            std::uint8_t bp = F<std::uint8_t>(st, 0x13a);
            bool skip = false;
            if (id != 0) {
                char* it = static_cast<char*>(sub_1407a76f0(id, l));
                if (it != nullptr) {
                    char* st2 = static_cast<char*>(sub_1407a7190(obj, l));
                    std::uint16_t dx = F<std::uint16_t>(it, 0x14);
                    if (F<std::uint8_t>(st2, 0x138) == 9 && (dx == 0x118 || dx == 0x4e8)) {
                        skip = true;
                    } else if (F<std::uint8_t>(st2, 0x139) != 0) {
                        if (dx == 0x644) {
                            skip = true;
                        } else {
                            std::uint32_t ab3, ab4;
                            std::memcpy(&ab3, &a3, 4);
                            std::memcpy(&ab4, &a4, 4);
                            sub_14079ce00(obj, 0x54, ab3);
                            sub_14079ce00(obj, 0x58, ab4);
                            x7 = a4;
                            x6 = a3;
                        }
                    }
                }
            }
            if (!skip) {
                std::int32_t half = (v / 160) % 2;
                sub_1407a75f0(l);
                std::uint32_t f1 = bp != 0 ? 1u : 0u;
                std::uint8_t r1 = sub_14073eb40(sub_1407a7250(rdi, r15, r12), 0x25);
                sub_1407a7670(obj, x6, x7, half + 1, r1, a6, f1, l);
                const float c2 = bp != 0 ? GB_G(float, 0x140c30038) : GB_G(float, 0x140c3003c);
                x6 = x6 + c2;
                sub_1407a75f0(l);
                std::uint32_t f2 = bp == 0 ? 1u : 0u;
                std::uint8_t r2 = sub_14073eb40(sub_1407a7250(rdi, r15, r12), 0x25);
                sub_1407a7670(obj, x6, x7, 2 - half, r2, a6, f2, l);
            }
        }
    }

    // Normal-path destruction as compiled (partly through out-of-line dtors).
    guard.l = nullptr;
    FnDestroy(l + 0x308);
    sub_140191460(l + 0x208);
    FnDestroy(l + 0x1e0);
    MapErase(l + 0x1c0, &sub_1402420a0);
    FnDestroy(l + 0x190);
    MapErase(l + 0x170, &sub_1402446d0);
    return sub_14002e8e0(l);
}

// 0x140373390: std::_Rb_tree<K, pair<const K, shared_ptr<T>>>::_M_erase
// (node size 0x38, control block at +0x30), unrolled nine levels deep.
void sub_140373390(void* tree, void* node) {
    if (node == nullptr) return;
    EraseLevel<0>(tree, static_cast<char*>(node));
}

// 0x140373690: invoker; argument must equal 0x20000000, else logic_error.
// Clears the shared_ptr map behind cap[0] and the map at cap[1].
void* sub_140373690(void** cap, std::int32_t* arg) {
    if (*arg != 0x20000000) {
        void* ex = sub_140af2120(16);
        ExFreeGuard g{ex};
        sub_140aa5ba0(ex, GB_GP(const char, 0x140c2efb8));
        g.p = nullptr;
        sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    char* t = *static_cast<char**>(cap[0]);
    char* x = F<char*>(t, 0x10);
    while (x != nullptr) {
        ::sub_140373390(t, F<void*>(x, 0x18));
        void* ctrl = F<void*>(x, 0x30);
        char* next = F<char*>(x, 0x10);
        if (ctrl != nullptr) SpRelease(ctrl);
        sub_140af1ff0(x, 0x38);
        x = next;
    }
    char* m = static_cast<char*>(cap[1]);
    F<void*>(t, 0x10) = nullptr;
    F<void*>(t, 0x18) = t + 8;
    char* y = F<char*>(m, 0x10);
    F<void*>(t, 0x20) = t + 8;
    F<std::uint64_t>(t, 0x28) = 0;
    while (y != nullptr) {
        sub_1403633e0(F<void*>(y, 0x18));
        char* cur = y;
        y = F<char*>(y, 0x10);
        sub_140af1ff0(cur, 0x28);
    }
    F<void*>(m, 0x10) = nullptr;
    F<void*>(m, 0x18) = m + 8;
    F<void*>(m, 0x20) = m + 8;
    F<std::uint64_t>(m, 0x28) = 0;
    return m + 8;
}

// 0x140373800: invoker (a, bool) -> sub_14035cbb0(cap0, sub_1405d58c0(app+0x810, a, b)).
std::uint64_t sub_140373800(void** cap, void* a, std::uint8_t* b) {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    std::uint32_t flag = *b;
    void* obj = cap[0];
    if (app == nullptr) app = App();
    std::uint64_t key = sub_1405d58c0(app + 0x810, a, flag);
    return sub_14035cbb0(obj, key);
}

namespace {
// Shared body of the 0x140373890.. invokers: refresh render-state fields of
// the captured object from the app / settings and return a member address.
inline char* RefreshRenderState(void** cap, std::ptrdiff_t ret_off) {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    char* o = static_cast<char*>(cap[0]);
    if (app == nullptr) app = App();
    F<std::uint32_t>(o, 0x1a8) = F<std::uint32_t>(app, 0x1cc);
    F<std::uint8_t>(o, 0x146) = F<std::uint8_t>(sub_140008d50(), 0xe570);
    F<std::uint32_t>(o, 0x138) = F<std::uint32_t>(sub_140008d50(), 0xe598);
    F<std::uint8_t>(o, 0x145) = F<std::uint8_t>(sub_14030d300(), 0x90);
    return o + ret_off;
}
}  // namespace

void* sub_140373890(void** cap) { return RefreshRenderState(cap, 0x130); }
void* sub_140373940(void** cap) { return RefreshRenderState(cap, 0x140); }
void* sub_1403739f0(void** cap) { return RefreshRenderState(cap, 0x140); }
void* sub_140373aa0(void** cap) { return RefreshRenderState(cap, 0x130); }
void* sub_140373be0(void** cap) { return RefreshRenderState(cap, 0x130); }

// 0x140373b50: invoker (int which) -> app +0x1cc (which == 0) or +0x1d4.
std::uint32_t sub_140373b50(void** /*cap*/, std::int32_t* which) {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    std::int32_t w = *which;
    if (app == nullptr) app = App();
    if (w == 0) return F<std::uint32_t>(app, 0x1cc);
    return F<std::uint32_t>(app, 0x1d4);
}

// 0x140373c90: invoker; *(u32*)(cap0 + 0x200) = app +0x1cc.
void* sub_140373c90(void** cap) {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) app = App();
    char* p = static_cast<char*>(cap[0]) + 0x200;
    F<std::uint32_t>(p, 0) = F<std::uint32_t>(app, 0x1cc);
    return p;
}

// 0x140373d10: invoker; returns !app[0x1e4].
std::uint32_t sub_140373d10() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) app = App();
    return static_cast<std::uint8_t>(F<std::uint8_t>(app, 0x1e4) ^ 1);
}

// ---------------------------------------------------------------------------
// Managers of capture-less lambdas (clone/destroy are no-ops).
#define GB246_MANAGER0(NAME, TIVA)                                \
    std::int64_t NAME(void** dest, void* src, int op) {           \
        if (op == 0) {                                            \
            *dest = static_cast<void*>(GB_GP(char, TIVA));        \
            return 0;                                             \
        }                                                         \
        if (op == 1) *dest = src;                                 \
        return 0;                                                 \
    }

// Managers of lambdas capturing one pointer (clone copies 8 bytes).
#define GB246_MANAGER8(NAME, TI)                                  \
    std::int64_t NAME(void** dest, void** src, int op) {          \
        if (op == 0) {                                            \
            *dest = TI;                                           \
            return 0;                                             \
        }                                                         \
        if (op == 1) {                                            \
            *dest = static_cast<void*>(src);                      \
        } else if (op == 2) {                                     \
            *dest = *src;                                         \
        }                                                         \
        return 0;                                                 \
    }
#define GB246_TI_LEA(VA) static_cast<void*>(GB_GP(char, VA))
#define GB246_TI_MOV(VA) GB_G(void*, VA)

GB246_MANAGER0(sub_140373d80, 0x140c31768)  // {lambda(std::string const&)#1}
GB246_MANAGER0(sub_140373db0, 0x140c31758)  // {lambda(void)#7}
GB246_MANAGER0(sub_140373e00, 0x140c317a8)  // {lambda(float)#1}
GB246_MANAGER0(sub_140373e30, 0x140c31808)  // {lambda(gt::WorldTileData const*)#1}
GB246_MANAGER0(sub_140373e90, 0x140c316d8)

GB246_MANAGER8(sub_140373ec0, GB246_TI_LEA(0x140c31828))
GB246_MANAGER8(sub_140373f00, GB246_TI_LEA(0x140c31848))
GB246_MANAGER8(sub_140373f40, GB246_TI_LEA(0x140c31818))
GB246_MANAGER8(sub_140373f80, GB246_TI_MOV(0x140d077b0))
GB246_MANAGER8(sub_140373fc0, GB246_TI_LEA(0x140c317f8))
GB246_MANAGER8(sub_140374000, GB246_TI_LEA(0x140c317e8))
GB246_MANAGER8(sub_140374040, GB246_TI_LEA(0x140c317d8))
GB246_MANAGER8(sub_140374080, GB246_TI_MOV(0x140d077a0))
GB246_MANAGER8(sub_1403740c0, GB246_TI_LEA(0x140c317c8))
GB246_MANAGER8(sub_140374100, GB246_TI_LEA(0x140c317b8))
GB246_MANAGER8(sub_140374190, GB246_TI_LEA(0x140c31798))

// Getters through the captured object pointer.
std::uint64_t sub_140373de0(void** cap) { return F<std::uint64_t>(cap[0], 0x15aa8); }
std::uint64_t sub_140373df0(void** cap) { return F<std::uint64_t>(cap[0], 0x15aa0); }
void* sub_140373e60(void** cap) { return At(cap[0], 0x15d70); }
void* sub_140373e70(void** cap) { return At(cap[0], 0x16598); }
std::uint64_t sub_140373e80(void** cap) { return F<std::uint64_t>(cap[0], 0x15aa8); }

// 0x140374140: invoker (float x) -> floorf(x), inlined SSE2 sequence:
// |x| < 2^23 ? (t = (float)(int)x, t - (t > x ? 1 : 0)) | sign(x) : x.
float sub_140374140(void* /*cap*/, const float* px) {
    const std::uint32_t abs_mask = GB_G(std::uint32_t, 0x140c318a0);
    const float two23 = GB_G(float, 0x140c31898);
    const float one = GB_G(float, 0x140c3189c);
    float x = *px;
    std::uint32_t xb;
    std::memcpy(&xb, &x, 4);
    std::uint32_t ab = xb & abs_mask;
    float ax;
    std::memcpy(&ax, &ab, 4);
    if (!(two23 > ax)) return x;  // ucomiss + jbe (also taken when unordered)
    std::int32_t i = static_cast<std::int32_t>(x);  // cvttss2si
    float t = static_cast<float>(i);
    float sub = !(t <= x) ? one : 0.0f;  // cmpnless
    t = t - sub;
    std::uint32_t tb;
    std::memcpy(&tb, &t, 4);
    tb |= (xb & ~abs_mask);  // andnps + orps
    std::memcpy(&t, &tb, 4);
    return t;
}

}  // namespace gt::avatar

GB_HOOK(0x14036bd80, gt::avatar::sub_14036bd80)
GB_HOOK(0x14036fb30, gt::avatar::sub_14036fb30)
GB_HOOK(0x140370670, gt::avatar::sub_140370670)
GB_HOOK(0x140370dc0, gt::avatar::sub_140370dc0)
GB_HOOK(0x1403720a0, gt::avatar::sub_1403720a0)
GB_HOOK(0x140372740, gt::avatar::sub_140372740)
GB_HOOK(0x140372900, gt::avatar::sub_140372900)
GB_HOOK(0x140373390, gt::avatar::sub_140373390)
GB_HOOK(0x140373690, gt::avatar::sub_140373690)
GB_HOOK(0x140373800, gt::avatar::sub_140373800)
GB_HOOK(0x140373890, gt::avatar::sub_140373890)
GB_HOOK(0x140373940, gt::avatar::sub_140373940)
GB_HOOK(0x1403739f0, gt::avatar::sub_1403739f0)
GB_HOOK(0x140373aa0, gt::avatar::sub_140373aa0)
GB_HOOK(0x140373b50, gt::avatar::sub_140373b50)
GB_HOOK(0x140373be0, gt::avatar::sub_140373be0)
GB_HOOK(0x140373c90, gt::avatar::sub_140373c90)
GB_HOOK(0x140373d10, gt::avatar::sub_140373d10)
GB_HOOK(0x140373d80, gt::avatar::sub_140373d80)
GB_HOOK(0x140373db0, gt::avatar::sub_140373db0)
GB_HOOK(0x140373de0, gt::avatar::sub_140373de0)
GB_HOOK(0x140373df0, gt::avatar::sub_140373df0)
GB_HOOK(0x140373e00, gt::avatar::sub_140373e00)
GB_HOOK(0x140373e30, gt::avatar::sub_140373e30)
GB_HOOK(0x140373e60, gt::avatar::sub_140373e60)
GB_HOOK(0x140373e70, gt::avatar::sub_140373e70)
GB_HOOK(0x140373e80, gt::avatar::sub_140373e80)
GB_HOOK(0x140373e90, gt::avatar::sub_140373e90)
GB_HOOK(0x140373ec0, gt::avatar::sub_140373ec0)
GB_HOOK(0x140373f00, gt::avatar::sub_140373f00)
GB_HOOK(0x140373f40, gt::avatar::sub_140373f40)
GB_HOOK(0x140373f80, gt::avatar::sub_140373f80)
GB_HOOK(0x140373fc0, gt::avatar::sub_140373fc0)
GB_HOOK(0x140374000, gt::avatar::sub_140374000)
GB_HOOK(0x140374040, gt::avatar::sub_140374040)
GB_HOOK(0x140374080, gt::avatar::sub_140374080)
GB_HOOK(0x1403740c0, gt::avatar::sub_1403740c0)
GB_HOOK(0x140374100, gt::avatar::sub_140374100)
GB_HOOK(0x140374140, gt::avatar::sub_140374140)
GB_HOOK(0x140374190, gt::avatar::sub_140374190)
