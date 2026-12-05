// Batch gt-0247 (index 246): gt-app functions at 0x1403741d0..0x140376d1f.
//
// Contents (identified from RTTI type_info names, strings and machine code):
//   * std::function _M_manager stubs of NativeAvatarRenderFrame lambdas
//     (constructor lambdas, Bind(AvatarRenderClothingContext&),
//     Bind(AvatarRendererBackpackContext&), Bind(AvatarRendererFrontArmContext&),
//     Bind(AvatarRendererTheaterContext&), OnRender(std::array<float,2> const&)),
//   * NativeAvatarRenderFrame::Bind(gt::AvatarRenderClothingContext&)
//     (0x140374520) which stores four std::function members of the context,
//   * lambda invokers (forwarders through std::function members of the frame,
//     owner checks that throw std::out_of_range),
//   * an SSE floor() lambda (0x140374450),
//   * libstdc++ red-black tree internals: _M_emplace_hint_unique for a
//     map<uint64, uint64>, _M_copy<_Reuse_or_alloc_node> for maps with 8, 16
//     and 24 byte values and the matching _Rb_tree::operator= bodies,
//   * the retained-metadata 32-bit reader (0x140376b10).
//
// Translated from out/cache/text.dis (authoritative) and the ida-full Hex-Rays
// output.  Owners are not identified as shared structs yet, fields are reached
// with the observed offsets.
//
// Tree layout (GCC): impl +0x00 compare, +0x08 header (color, parent=root
// +0x10, left=leftmost +0x18, right=rightmost +0x20), +0x28 node count;
// node: color +0x00, parent +0x08, left +0x10, right +0x18, value +0x20.
// std::function: storage[16] +0x00, manager +0x10, invoker +0x18.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::size_t n);                                           // operator new(size_t)
void sub_140af1ff0(void* p, std::size_t n);                                   // operator delete(void*, size_t)
void* sub_140aec1b0(void* node);                                              // std::_Rb_tree_decrement
void* sub_140aec260(void* node);                                              // std::_Rb_tree_increment
void sub_140aecde0(bool left, void* z, void* p, void* header);               // _Rb_tree_insert_and_rebalance
void* sub_140af2120(std::uint64_t size);                                      // __cxa_allocate_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140af2410(void* obj);                                                // __cxa_free_exception
void sub_140abd5c0(void* self, const char* what);                             // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* self);                                               // std::runtime_error::~runtime_error
void sub_140aa9330(void* self, const char* what);                             // std::out_of_range::out_of_range(const char*)
void sub_140aa9490(void* self);                                               // std::out_of_range::~out_of_range
[[noreturn]] void sub_140b99cb0();                                            // std::__throw_bad_function_call

// original code
std::uint64_t sub_140370670(void* ctx, void* src);
std::uint64_t sub_140370dc0(void* functor, void* a2, float a3, float a4, std::int32_t a5,
                            std::int32_t a6, std::int32_t a7);
std::uint64_t sub_140374810(void* functor);  // invoker, Bind(Clothing) lambda(void)#1
std::uint64_t sub_140374860(void* functor);  // invoker, Bind(Clothing) lambda(void)#2
std::uint64_t sub_140377130(void* functor);  // invoker, Bind(Clothing) lambda(unsigned,bool)#1
std::uint64_t sub_140382110(void* functor);  // invoker stored at context +0x1d0

// _M_copy<_Reuse_or_alloc_node> instances (this batch; recursion enters the
// original entries) and the _M_erase routines used by their landing pads.
void* sub_140374de0(void* x, void* p, void* gen);
void* sub_140375020(void* x, void* p, void* gen);
void* sub_140375260(void* x, void* p, void* gen);
void* sub_140375610(void* x, void* p, void* gen);
void* sub_140375850(void* x, void* p, void* gen);
void* sub_140375c00(void* x, void* p, void* gen);
void* sub_140375e40(void* x, void* p, void* gen);
void* sub_140376080(void* x, void* p, void* gen);
void* sub_1403762c0(void* x, void* p, void* gen);
void* sub_140376670(void* x, void* p, void* gen);
void* sub_1403768d0(void* x, void* p, void* gen);
void sub_14009c910(void* node);
void sub_1402446d0(void* node);
void sub_140244be0(void* node);
void sub_1402420a0(void* node);
void sub_140243e60(void* node);
void sub_140244370(void* node);
void sub_1402441c0(void* node);
void sub_140244880(void* node);
void sub_140244010(void* node);
void sub_140241d40(void* node);
void sub_140241ef0(void* node);
}

namespace gt::avatar {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

#define F(T, B, O) GB_FIELD(T, B, O)

using FnManager = u64 (*)(void* dst, const void* src, i32 op);
using CopyFn = void* (*)(void* x, void* p, void* gen);
using EraseFn = void (*)(void* node);
using IntFn = i32 (*)(void*);
using UseIntFn = u64 (*)(void*, i32*);

// Frees an allocated exception object if its constructor throws.
struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

[[noreturn]] void ThrowOutOfRange(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExceptionAllocGuard g{e};
        sub_140aa9330(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), &sub_140aa9490);
}

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExceptionAllocGuard g{e};
        sub_140abd5c0(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), &sub_140abd840);
}

inline char*& Left(char* n) { return F(char*, n, 0x10); }
inline char*& Right(char* n) { return F(char*, n, 0x18); }
inline char*& Parent(char* n) { return F(char*, n, 0x08); }
inline u64 Key(char* n) { return F(u64, n, 0x20); }

// std::_Rb_tree<...>::_Reuse_or_alloc_node
struct ReuseOrAlloc {
    char* root;
    char* nodes;
    char* tree;
};

// _Reuse_or_alloc_node::_M_extract
inline char* Extract(ReuseOrAlloc* g) {
    char* node = g->nodes;
    if (node == nullptr) return nullptr;
    char* par = Parent(node);
    g->nodes = par;
    if (par != nullptr) {
        if (Right(par) == node) {
            Right(par) = nullptr;
            char* l = Left(par);
            if (l != nullptr) {
                while (Right(l) != nullptr) l = Right(l);
                g->nodes = l;
                if (Left(l) != nullptr) g->nodes = Left(l);
            }
        } else {
            Left(par) = nullptr;
        }
    } else {
        g->root = nullptr;
    }
    return node;
}

// _M_clone_node: reuse or allocate (0x20 + VS bytes), copy the trivially
// copyable value, color, null children.
template <std::size_t VS>
inline char* CloneNode(ReuseOrAlloc* g, char* x) {
    char* n = Extract(g);
    if (n == nullptr) n = static_cast<char*>(sub_140af2030(0x20 + VS));
    std::memcpy(n + 0x20, x + 0x20, VS);
    F(u32, n, 0x00) = F(u32, x, 0x00);
    Right(n) = nullptr;
    Left(n) = nullptr;
    return n;
}

// _Rb_tree::_M_copy<false, _Reuse_or_alloc_node>(x, p, gen)
template <std::size_t VS>
void* CopyReuse(char* x, char* p, ReuseOrAlloc* g, CopyFn self, EraseFn erase) {
    char* top = CloneNode<VS>(g, x);
    Parent(top) = p;
    try {
        if (Right(x) != nullptr) Right(top) = static_cast<char*>(self(Right(x), top, g));
        char* pp = top;
        char* xx = Left(x);
        while (xx != nullptr) {
            char* y = CloneNode<VS>(g, xx);
            Left(pp) = y;
            Parent(y) = pp;
            if (Right(xx) != nullptr) Right(y) = static_cast<char*>(self(Right(xx), y, g));
            pp = y;
            xx = Left(xx);
        }
    } catch (...) {
        erase(top);
        throw;
    }
    return top;
}

// ~_Reuse_or_alloc_node on the exceptional path (cleanup landing pad).
struct ReuseGuard {
    ReuseOrAlloc* g;
    EraseFn erase;
    bool active;
    ~ReuseGuard() {
        if (active && g->root != nullptr) erase(g->root);
    }
};

// _Rb_tree::operator=(const _Rb_tree&) with _Reuse_or_alloc_node.
template <std::size_t NS>
void TreeAssign(char* self, char* other, CopyFn copy, EraseFn erase) {
    if (self == other) return;
    char* header = self + 8;
    ReuseOrAlloc g;
    g.root = F(char*, self, 0x10);
    g.nodes = F(char*, self, 0x20);
    g.tree = self;
    if (g.root != nullptr) {
        char* l = Left(g.nodes);
        Parent(g.root) = nullptr;
        if (l != nullptr) g.nodes = l;
    } else {
        g.nodes = nullptr;
    }
    F(char*, self, 0x10) = nullptr;
    F(char*, self, 0x18) = header;
    F(char*, self, 0x20) = header;
    F(u64, self, 0x28) = 0;
    {
        ReuseGuard guard{&g, erase, true};
        char* src_root = F(char*, other, 0x10);
        if (src_root != nullptr) {
            char* nr = static_cast<char*>(copy(src_root, header, &g));
            char* t;
            char* m = nr;
            do {
                t = m;
                m = Left(m);
            } while (m != nullptr);
            F(char*, self, 0x18) = t;
            m = nr;
            do {
                t = m;
                m = Right(m);
            } while (m != nullptr);
            u64 cnt = F(u64, other, 0x28);
            F(char*, self, 0x20) = t;
            F(char*, self, 0x10) = nr;
            F(u64, self, 0x28) = cnt;
        }
        guard.active = false;
    }
    // Inlined _M_erase of the nodes that were not reused.
    char* x = g.root;
    while (x != nullptr) {
        erase(Right(x));
        char* y = x;
        x = Left(x);
        sub_140af1ff0(y, NS);
    }
}

// std::function::operator=(Functor&&) for a functor of one pointer capture:
// function(f).swap(*this); destroy the temporary.  Returns the raw rax of
// the original (manager result, or 0 when the old manager was empty).
struct alignas(16) FnTemp {
    void* data[2];
    FnManager manager;
    void* invoker;
};

inline u64 AssignFunction(char* fn, void* cap, FnManager mgr, void* inv, FnManager skip) {
    FnTemp tmp;
    std::memcpy(tmp.data, fn, 16);
    F(void*, fn, 0x00) = cap;
    F(void*, fn, 0x08) = nullptr;
    tmp.manager = F(FnManager, fn, 0x10);
    tmp.invoker = F(void*, fn, 0x18);
    F(FnManager, fn, 0x10) = mgr;
    F(void*, fn, 0x18) = inv;
    if (tmp.manager == nullptr) return 0;
    if (skip != nullptr && tmp.manager == skip) return reinterpret_cast<u64>(tmp.manager);
    return tmp.manager(&tmp, &tmp, 3);
}

// Forwarder through the frame's std::function members:
//   int v = frame->fn_168(); return frame->fn_188(v);
inline u64 ForwardThroughFrame(void* const* functor) {
    char* fr = static_cast<char*>(functor[0]);
    if (F(void*, fr, 0x178) == nullptr) sub_140b99cb0();
    i32 v = F(IntFn, fr, 0x180)(fr + 0x168);
    if (F(void*, fr, 0x198) == nullptr) sub_140b99cb0();
    return F(UseIntFn, fr, 0x1a0)(fr + 0x188, &v);
}

// frame->fn_188(1)
inline u64 ForwardOne(void* const* functor) {
    char* fr = static_cast<char*>(functor[0]);
    i32 v = 1;
    if (F(void*, fr, 0x198) == nullptr) sub_140b99cb0();
    return F(UseIntFn, fr, 0x1a0)(fr + 0x188, &v);
}

// Element count of a vector of 0x118-byte records (exact division by 35).
inline u64 RecordCount(char* store, char* begin) {
    u64 diff = static_cast<u64>(F(char*, store, 0x10) - begin);
    return static_cast<u64>(static_cast<i64>(diff) >> 3) * 0xaf8af8af8af8af8bull;
}

// Byte at metadata index idx (already token - 0x10000000, zero-extended).
inline u32 MetadataByte(char* begin, u64 count, u64 idx) {
    u64 q = idx / 0xe8;
    if (q >= count) ThrowOutOfRange(GB_GP(const char, 0x140c30130));  // "avatar retained metadata outside owner"
    return F(u8, begin + q * 0x118, idx - q * 0xe8);
}

[[noreturn]] void ThrowTokenUnavailable() {
    ThrowOutOfRange(GB_GP(const char, 0x140c30100));  // "avatar retained metadata token unavailable"
}

}  // namespace

// ---------------------------------------------------------------------------
// std::function managers (locally stored 8-byte functor, trivial destroy).
//   0 __get_type_info   -> *dest = &typeid(lambda)
//   1 __get_functor_ptr -> *dest = src
//   2 __clone_functor   -> *dest = *src
// Always returns false.
// ---------------------------------------------------------------------------
#define GB247_MANAGER(NAME, TI_VA)                                            \
    u64 NAME(void** dest, void** src, i32 op) {                               \
        if (op == 0) {                                                        \
            *dest = static_cast<void*>(GB_GP(char, TI_VA));                   \
            return 0;                                                         \
        }                                                                     \
        if (op == 1) {                                                        \
            *dest = static_cast<void*>(src);                                  \
        } else if (op == 2) {                                                 \
            *dest = *src;                                                     \
        }                                                                     \
        return 0;                                                             \
    }

GB247_MANAGER(FrameCtorLambdaVoid6_Manager, 0x140c31788)          // ctor lambda(void)#6
GB247_MANAGER(FrameCtorLambdaU32_5_Manager, 0x140c31778)          // ctor lambda(unsigned)#5
GB247_MANAGER(FrameCtorLambdaU32_6_Manager, 0x140c31748)          // ctor lambda(unsigned)#6
GB247_MANAGER(BindClothingLambdaVoid1_Manager, 0x140c31738)       // Bind(Clothing) lambda(void)#1
GB247_MANAGER(BindClothingLambdaVoid2_Manager, 0x140c31728)       // Bind(Clothing) lambda(void)#2
GB247_MANAGER(BindClothingLambdaU32Bool1_Manager, 0x140c31718)    // Bind(Clothing) lambda(unsigned,bool)#1
GB247_MANAGER(BindBackpackLambdaVoid1_Manager, 0x140c31708)       // Bind(Backpack) lambda(void)#1
GB247_MANAGER(BindFrontArmLambdaU32_1_Manager, 0x140c31868)       // Bind(FrontArm) lambda(unsigned)#1
GB247_MANAGER(BindFrontArmLambdaVoid1_Manager, 0x140c316f8)       // Bind(FrontArm) lambda(void)#1
GB247_MANAGER(BindFrontArmLambdaU32_2_Manager, 0x140c316e8)       // Bind(FrontArm) lambda(unsigned)#2
GB247_MANAGER(BindTheaterLambdaU32_1_Manager, 0x140c316c8)        // Bind(Theater) lambda(unsigned)#1
GB247_MANAGER(OnRenderLambdaU32U32_1_Manager, 0x140c316b8)        // OnRender lambda(unsigned,unsigned)#1

#undef GB247_MANAGER

// 0x140374450: floor() of *x in SSE form: values with |x| >= 2^23 (and NaN)
// are returned unchanged; otherwise trunc, minus 1.0 when trunc > x, with
// the sign bit of x or'ed in (keeps -0.0).
float FloorLambda_Invoke(void* /*functor*/, const float* px) {
    float x = *px;
    u32 xb;
    std::memcpy(&xb, &x, 4);
    u32 ab = xb & 0x7fffffffu;
    float ax;
    std::memcpy(&ax, &ab, 4);
    if (!(8388608.0f > ax)) return x;
    i32 i = static_cast<i32>(x);
    float t = static_cast<float>(i);
    u32 mb = (t > x) ? 0x3f800000u : 0u;
    float m;
    std::memcpy(&m, &mb, 4);
    t = t - m;
    u32 tb;
    std::memcpy(&tb, &t, 4);
    tb |= xb & 0x80000000u;
    float r;
    std::memcpy(&r, &tb, 4);
    return r;
}

// 0x140374520: NativeAvatarRenderFrame::Bind(gt::AvatarRenderClothingContext&)
u64 NativeAvatarRenderFrame_BindClothing(char* frame, char* ctx) {
    sub_140370670(ctx, frame + 0x128);
    AssignFunction(ctx + 0x180, frame, GB_G(FnManager, 0x140c318b0),  // lambda(void)#1 manager
                   reinterpret_cast<void*>(&sub_140374810), nullptr);
    AssignFunction(ctx + 0x160, frame, GB_G(FnManager, 0x140c318b8),  // lambda(void)#2 manager
                   reinterpret_cast<void*>(&sub_140374860), nullptr);
    AssignFunction(ctx + 0x1d0, F(void*, frame, 0x15a90), GB_G(FnManager, 0x140c318a8),
                   reinterpret_cast<void*>(&sub_140382110), GB_G(FnManager, 0x140d05940));
    return AssignFunction(ctx + 0x1f0, frame, GB_G(FnManager, 0x140c318c0),  // lambda(unsigned,bool)#1
                          reinterpret_cast<void*>(&sub_140377130), nullptr);
}

// Lambda invokers forwarding frame->fn_168() into frame->fn_188(int).
u64 FrameForward_Invoke_140374730(void* const* functor) { return ForwardThroughFrame(functor); }
u64 FrameForward_Invoke_140374780(void* const* functor) { return ForwardThroughFrame(functor); }
// 0x140374810: Bind(Clothing) lambda(void)#1
u64 BindClothingLambdaVoid1_Invoke(void* const* functor) { return ForwardThroughFrame(functor); }
u64 FrameForward_Invoke_1403748a0(void* const* functor) { return ForwardThroughFrame(functor); }
// frame->fn_188(1)
u64 FrameForwardOne_Invoke_1403747d0(void* const* functor) { return ForwardOne(functor); }
// 0x140374860: Bind(Clothing) lambda(void)#2
u64 BindClothingLambdaVoid2_Invoke(void* const* functor) { return ForwardOne(functor); }

// 0x1403748f0: invoker that dereferences the float/int arguments and tail
// calls the lambda body 0x140370dc0 (second argument passed unchanged).
u64 FrameLambda_Invoke_1403748f0(void* functor, void* a2, const float* a3, const float* a4,
                                 const i32* a5, const i32* a6, const i32* a7) {
    return sub_140370dc0(functor, a2, *a3, *a4, *a5, *a6, *a7);
}

// 0x140374920: tile id of a native avatar tile.
u32 NativeAvatarTile_Invoke(void* /*functor*/, const std::uint16_t* const* tile) {
    const std::uint16_t* t = *tile;
    if (t == nullptr) ThrowOutOfRange(GB_GP(const char, 0x140c30060));  // "native avatar tile unavailable"
    return *t;
}

// 0x140374980: front-arm owner record (owner + 0x12e8) for a matching id.
char* FrontArmOwner_Invoke(void* const* functor, const u32* id) {
    char* owner = F(char*, functor[0], 0x15a98);
    if (*id != F(u32, owner, 0x15c8)) {
        ThrowOutOfRange(GB_GP(const char, 0x140c30080));  // "native front-arm owner unavailable"
    }
    return owner + 0x12e8;
}

// 0x1403749f0: _Rb_tree<uint64, pair<const uint64, uint64>>::
// _M_emplace_hint_unique(hint, piecewise_construct, tuple<const uint64&>, tuple<>)
char* MapU64EmplaceHint(char* tree, char* pos, const u64* const* key_tuple) {
    char* z = static_cast<char*>(sub_140af2030(0x30));
    F(u64, z, 0x28) = 0;
    u64 k = **key_tuple;
    F(u64, z, 0x20) = k;
    char* header = tree + 8;
    char* res_x = nullptr;
    char* res_p = nullptr;
    bool unique = false;
    if (pos == header) {
        if (F(u64, tree, 0x28) != 0 && Key(F(char*, tree, 0x20)) < k) {
            res_x = nullptr;
            res_p = F(char*, tree, 0x20);
        } else {
            unique = true;
        }
    } else if (k < Key(pos)) {
        if (pos == F(char*, tree, 0x18)) {
            res_x = pos;
            res_p = pos;
        } else {
            char* before = static_cast<char*>(sub_140aec1b0(pos));
            if (Key(before) < k) {
                if (Right(before) == nullptr) {
                    res_x = nullptr;
                    res_p = before;
                } else {
                    res_x = pos;
                    res_p = pos;
                }
            } else {
                unique = true;
            }
        }
    } else if (Key(pos) < k) {
        if (pos == F(char*, tree, 0x20)) {
            res_x = nullptr;
            res_p = pos;
        } else {
            char* after = static_cast<char*>(sub_140aec260(pos));
            if (k < Key(after)) {
                if (Right(pos) == nullptr) {
                    res_x = nullptr;
                    res_p = pos;
                } else {
                    res_x = after;
                    res_p = after;
                }
            } else {
                unique = true;
            }
        }
    } else {
        res_x = pos;
        res_p = nullptr;
    }
    if (unique) {
        // _M_get_insert_unique_pos(k)
        char* x = F(char*, tree, 0x10);
        char* y = header;
        bool comp = true;
        while (x != nullptr) {
            y = x;
            comp = k < Key(x);
            x = comp ? Left(x) : Right(x);
        }
        char* j = y;
        bool done = false;
        if (comp) {
            if (j == F(char*, tree, 0x18)) {
                res_x = nullptr;
                res_p = y;
                done = true;
            } else {
                j = static_cast<char*>(sub_140aec1b0(j));
            }
        }
        if (!done) {
            if (Key(j) < k) {
                res_x = nullptr;
                res_p = y;
            } else {
                res_x = j;
                res_p = nullptr;
            }
        }
    }
    if (res_p != nullptr) {
        bool left = res_x != nullptr || res_p == header || k < Key(res_p);
        sub_140aecde0(left, z, res_p, header);
        ++F(u64, tree, 0x28);
        return z;
    }
    sub_140af1ff0(z, 0x30);
    return res_x;
}

// 0x140374d20: team-constructor owner flag (byte +0x1ba) for a matching id.
u32 TeamConstructorOwner_Invoke(void* const* functor, const u32* id) {
    u32 want = *id;
    char* app = F(char*, functor[0], 0x15a98);
    char* owner = F(char*, app, 0x12b8);
    if (owner != nullptr) {
        char* a = F(char*, app, 0x1470);
        char* b = F(char*, a, 0x1200);
        if (b == nullptr) b = a;
        u32 v = static_cast<u32>(F(u8, b, 0x111d)) << 8;
        v |= static_cast<u32>(F(u8, b, 0x111e)) << 16;
        v |= F(u8, b, 0x111c);
        v |= static_cast<u32>(F(u8, b, 0x111f)) << 24;
        if (v == want) return F(u8, owner, 0x1ba);
    }
    ThrowOutOfRange(GB_GP(const char, 0x140c300a8));  // "native team constructor owner unavailable"
}

// _M_copy<_Reuse_or_alloc_node> instances.
#define GB247_COPY(NAME, VS, SELF, ERASE)                                     \
    void* NAME(char* x, char* p, ReuseOrAlloc* g) {                           \
        return CopyReuse<VS>(x, p, g, &SELF, &ERASE);                         \
    }
GB247_COPY(MapCopyReuse_140374de0, 16, sub_140374de0, sub_14009c910)
GB247_COPY(MapCopyReuse_140375020, 16, sub_140375020, sub_1402446d0)
GB247_COPY(MapCopyReuse_140375260, 16, sub_140375260, sub_140244be0)
GB247_COPY(MapCopyReuse_140375610, 16, sub_140375610, sub_1402420a0)
GB247_COPY(MapCopyReuse_140375850, 8, sub_140375850, sub_140243e60)
GB247_COPY(MapCopyReuse_140375c00, 16, sub_140375c00, sub_140244370)
GB247_COPY(MapCopyReuse_140375e40, 16, sub_140375e40, sub_1402441c0)
GB247_COPY(MapCopyReuse_140376080, 16, sub_140376080, sub_140244880)
GB247_COPY(MapCopyReuse_1403762c0, 16, sub_1403762c0, sub_140244010)
GB247_COPY(MapCopyReuse_140376670, 24, sub_140376670, sub_140241d40)
GB247_COPY(MapCopyReuse_1403768d0, 16, sub_1403768d0, sub_140241ef0)
#undef GB247_COPY

// _Rb_tree::operator= instances.
void MapAssign_1403754a0(char* self, char* other) {
    TreeAssign<0x30>(self, other, &sub_140375260, &sub_140244be0);
}
void MapAssign_140375a90(char* self, char* other) {
    TreeAssign<0x28>(self, other, &sub_140375850, &sub_140243e60);
}
void MapAssign_140376500(char* self, char* other) {
    TreeAssign<0x30>(self, other, &sub_1403762c0, &sub_140244010);
}

// 0x140376b10: read four consecutive retained metadata bytes (little endian).
u32 ReadRetainedMetadataU32_140376b10(void* const* cap, const u32* token) {
    u32 t = *token;
    char* owner = F(char*, cap[0], 0x15a90);
    char* store = F(char*, owner, 0x120);
    char* begin = F(char*, store, 0x8);
    if (F(char*, owner, 0x128) != begin) {
        ThrowRuntimeError(GB_GP(const char, 0x140c300d8));  // "avatar resource metadata owner replaced"
    }
    if (t <= 0xfffffffu) ThrowTokenUnavailable();
    u64 count = RecordCount(store, begin);
    u32 b0 = MetadataByte(begin, count, static_cast<u32>(t - 0x10000000u));
    if (static_cast<u32>(t + 1u) <= 0xfffffffu) ThrowTokenUnavailable();
    u32 b1 = MetadataByte(begin, count, static_cast<u32>(t - 0xfffffffu));
    if (static_cast<u32>(t + 2u) <= 0xfffffffu) ThrowTokenUnavailable();
    u32 b2 = MetadataByte(begin, count, static_cast<u32>(t - 0xffffffeu));
    u32 lo = (b2 << 16) | (b1 << 8) | b0;
    if (static_cast<u32>(t + 3u) <= 0xfffffffu) ThrowTokenUnavailable();
    u32 b3 = MetadataByte(begin, count, static_cast<u32>(t - 0xffffffdu));
    return (b3 << 24) | lo;
}

#undef F

}  // namespace gt::avatar

GB_HOOK(0x1403741d0, gt::avatar::FrameCtorLambdaVoid6_Manager)
GB_HOOK(0x140374210, gt::avatar::FrameCtorLambdaU32_5_Manager)
GB_HOOK(0x140374250, gt::avatar::FrameCtorLambdaU32_6_Manager)
GB_HOOK(0x140374290, gt::avatar::BindClothingLambdaVoid1_Manager)
GB_HOOK(0x1403742d0, gt::avatar::BindClothingLambdaVoid2_Manager)
GB_HOOK(0x140374310, gt::avatar::BindClothingLambdaU32Bool1_Manager)
GB_HOOK(0x140374350, gt::avatar::BindBackpackLambdaVoid1_Manager)
GB_HOOK(0x140374390, gt::avatar::BindFrontArmLambdaU32_1_Manager)
GB_HOOK(0x1403743d0, gt::avatar::BindFrontArmLambdaVoid1_Manager)
GB_HOOK(0x140374410, gt::avatar::BindFrontArmLambdaU32_2_Manager)
GB_HOOK(0x140374450, gt::avatar::FloorLambda_Invoke)
GB_HOOK(0x1403744a0, gt::avatar::BindTheaterLambdaU32_1_Manager)
GB_HOOK(0x1403744e0, gt::avatar::OnRenderLambdaU32U32_1_Manager)
GB_HOOK(0x140374520, gt::avatar::NativeAvatarRenderFrame_BindClothing)
GB_HOOK(0x140374730, gt::avatar::FrameForward_Invoke_140374730)
GB_HOOK(0x140374780, gt::avatar::FrameForward_Invoke_140374780)
GB_HOOK(0x1403747d0, gt::avatar::FrameForwardOne_Invoke_1403747d0)
GB_HOOK(0x140374810, gt::avatar::BindClothingLambdaVoid1_Invoke)
GB_HOOK(0x140374860, gt::avatar::BindClothingLambdaVoid2_Invoke)
GB_HOOK(0x1403748a0, gt::avatar::FrameForward_Invoke_1403748a0)
GB_HOOK(0x1403748f0, gt::avatar::FrameLambda_Invoke_1403748f0)
GB_HOOK(0x140374920, gt::avatar::NativeAvatarTile_Invoke)
GB_HOOK(0x140374980, gt::avatar::FrontArmOwner_Invoke)
GB_HOOK(0x1403749f0, gt::avatar::MapU64EmplaceHint)
GB_HOOK(0x140374d20, gt::avatar::TeamConstructorOwner_Invoke)
GB_HOOK(0x140374de0, gt::avatar::MapCopyReuse_140374de0)
GB_HOOK(0x140375020, gt::avatar::MapCopyReuse_140375020)
GB_HOOK(0x140375260, gt::avatar::MapCopyReuse_140375260)
GB_HOOK(0x1403754a0, gt::avatar::MapAssign_1403754a0)
GB_HOOK(0x140375610, gt::avatar::MapCopyReuse_140375610)
GB_HOOK(0x140375850, gt::avatar::MapCopyReuse_140375850)
GB_HOOK(0x140375a90, gt::avatar::MapAssign_140375a90)
GB_HOOK(0x140375c00, gt::avatar::MapCopyReuse_140375c00)
GB_HOOK(0x140375e40, gt::avatar::MapCopyReuse_140375e40)
GB_HOOK(0x140376080, gt::avatar::MapCopyReuse_140376080)
GB_HOOK(0x1403762c0, gt::avatar::MapCopyReuse_1403762c0)
GB_HOOK(0x140376500, gt::avatar::MapAssign_140376500)
GB_HOOK(0x140376670, gt::avatar::MapCopyReuse_140376670)
GB_HOOK(0x1403768d0, gt::avatar::MapCopyReuse_1403768d0)
GB_HOOK(0x140376b10, gt::avatar::ReadRetainedMetadataU32_140376b10)
