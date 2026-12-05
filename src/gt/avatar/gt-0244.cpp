// Batch gt-0244 (index 243): gt-app functions at 0x140361480..0x1403676ad.
//
// Converted here: the std::function _M_manager stubs, invokers and small
// helpers that belong to the object built by the constructor at 0x140365cc0
// (the managers/invokers are stored into its std::function members), plus the
// two std::_Rb_tree helpers at 0x1403633e0 / 0x140363590.
//
// std::function manager protocol (libstdc++ _Manager_operation):
//   0 __get_type_info   -> *dest = &typeid(Functor)
//   1 __get_functor_ptr -> *dest = &source (functor stored locally)
//   2 __clone_functor   -> copy the locally stored functor (8 or 16 bytes)
//   3 __destroy_functor -> nothing (trivial functor)
// Always returns false (rax = 0).
//
// Type-info pointers: "lea" sites use the address of the type_info object in
// .rdata; "mov" sites load the type_info pointer from a data slot (typeinfo of
// a functor defined in another TU, reached through a .refptr-style slot).
//
// Translated from out/cache/text.dis (authoritative) and ida-full Hex-Rays.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" void sub_140af1ff0(void* p, std::size_t n);          // operator delete(void*, size_t)
extern "C" void* sub_140af2030(std::size_t n);                  // operator new(size_t)
extern "C" void* sub_140aec1b0(void* node);                     // std::_Rb_tree_decrement
extern "C" void* sub_140aec260(void* node);                     // std::_Rb_tree_increment
extern "C" void sub_140aecde0(bool left, void* z, void* p, void* header);  // _Rb_tree_insert_and_rebalance
extern "C" void sub_1403633e0(void* node);                      // this batch: _Rb_tree::_M_erase

namespace gt::avatar {
namespace {

template <typename T>
inline T& F(void* base, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(base) + off);
}

struct Q16 {
    std::uint64_t lo, hi;
};

}  // namespace

// ---------------------------------------------------------------------------
// std::function managers.  TI_LEA: type_info address; TI_MOV: pointer loaded
// from a data slot.  CLONE8 / CLONE16: size of the locally stored functor.
// ---------------------------------------------------------------------------
#define GB244_TI_LEA(VA) static_cast<void*>(GB_GP(char, VA))
#define GB244_TI_MOV(VA) GB_G(void*, VA)

#define GB244_MANAGER8(NAME, TI)                                              \
    std::int64_t NAME(void** dest, void** src, int op) {                      \
        if (op == 0) {                                                        \
            *dest = TI;                                                       \
            return 0;                                                         \
        }                                                                     \
        if (op == 1) {                                                        \
            *dest = static_cast<void*>(src);                                  \
        } else if (op == 2) {                                                 \
            *dest = *src;                                                     \
        }                                                                     \
        return 0;                                                             \
    }

#define GB244_MANAGER16(NAME, TI)                                             \
    std::int64_t NAME(void** dest, void** src, int op) {                      \
        if (op == 0) {                                                        \
            *dest = TI;                                                       \
            return 0;                                                         \
        }                                                                     \
        if (op == 1) {                                                        \
            *dest = static_cast<void*>(src);                                  \
        } else if (op == 2) {                                                 \
            Q16 v;                                                            \
            std::memcpy(&v, src, sizeof v);                                   \
            std::memcpy(dest, &v, sizeof v);                                  \
        }                                                                     \
        return 0;                                                             \
    }

// Empty functor: no clone step.
#define GB244_MANAGER0(NAME, TI)                                              \
    std::int64_t NAME(void** dest, void** src, int op) {                      \
        if (op == 0) {                                                        \
            *dest = TI;                                                       \
            return 0;                                                         \
        }                                                                     \
        if (op == 1) *dest = static_cast<void*>(src);                         \
        return 0;                                                             \
    }

GB244_MANAGER8(FnManager_140366e00, GB244_TI_LEA(0x140c30028))
GB244_MANAGER8(FnManager_140366e40, GB244_TI_LEA(0x140c30018))
GB244_MANAGER8(FnManager_140366e90, GB244_TI_LEA(0x140c30008))
GB244_MANAGER8(FnManager_140366ed0, GB244_TI_LEA(0x140c2fff8))
GB244_MANAGER8(FnManager_140366f10, GB244_TI_LEA(0x140c2ffe8))
GB244_MANAGER8(FnManager_140366f50, GB244_TI_MOV(0x140d07700))
GB244_MANAGER8(FnManager_140366f90, GB244_TI_MOV(0x140d07710))
GB244_MANAGER8(FnManager_140366fd0, GB244_TI_LEA(0x140c2ffd8))
GB244_MANAGER8(FnManager_140367010, GB244_TI_LEA(0x140c2ffc8))
GB244_MANAGER0(FnManager_140367080, GB244_TI_MOV(0x140d07720))
GB244_MANAGER16(FnManager_140367120, GB244_TI_LEA(0x140c2ffb8))
GB244_MANAGER16(FnManager_1403671c0, GB244_TI_LEA(0x140c2ffa8))
GB244_MANAGER8(FnManager_140367200, GB244_TI_LEA(0x140c2ff98))
GB244_MANAGER8(FnManager_140367240, GB244_TI_LEA(0x140c2ff88))
GB244_MANAGER8(FnManager_140367280, GB244_TI_LEA(0x140c2ff78))
GB244_MANAGER8(FnManager_1403672d0, GB244_TI_LEA(0x140c2ff68))
GB244_MANAGER8(FnManager_140367310, GB244_TI_LEA(0x140c2ff58))
GB244_MANAGER8(FnManager_140367350, GB244_TI_LEA(0x140c2ff48))
GB244_MANAGER8(FnManager_140367390, GB244_TI_LEA(0x140c2ff38))
GB244_MANAGER8(FnManager_1403673d0, GB244_TI_LEA(0x140c2ff28))
GB244_MANAGER16(FnManager_140367410, GB244_TI_MOV(0x140d076d0))
GB244_MANAGER8(FnManager_1403674c0, GB244_TI_LEA(0x140c2ff18))
GB244_MANAGER16(FnManager_140367500, GB244_TI_LEA(0x140c2ff08))
GB244_MANAGER8(FnManager_140367540, GB244_TI_LEA(0x140c2fee8))
GB244_MANAGER16(FnManager_140367580, GB244_TI_MOV(0x140d076f0))
GB244_MANAGER16(FnManager_1403675c0, GB244_TI_MOV(0x140d076e0))
GB244_MANAGER8(FnManager_140367600, GB244_TI_LEA(0x140c2fed8))
GB244_MANAGER16(FnManager_140367640, GB244_TI_MOV(0x140d076c0))
GB244_MANAGER0(FnManager_140367680, GB244_TI_LEA(0x140c2fec8))

// ---------------------------------------------------------------------------
// Invokers / helpers
// ---------------------------------------------------------------------------

// 0x140366e80 / 0x1403672c0: invoker of a lambda capturing one pointer;
// returns the captured pointer.
void* FnInvokeReturnCapture_140366e80(void* const* functor) { return functor[0]; }
void* FnInvokeReturnCapture_1403672c0(void* const* functor) { return functor[0]; }

// 0x140367050: zero-initialise a 0x8c-byte object, return it.
void* ZeroInit8C(void* p) {
    char* b = static_cast<char*>(p);
    const Q16 z{0, 0};
    std::memcpy(b + 0x70, &z, 16);
    std::memcpy(b + 0x00, &z, 16);
    std::memcpy(b + 0x10, &z, 16);
    std::memcpy(b + 0x20, &z, 16);
    std::memcpy(b + 0x30, &z, 16);
    std::memcpy(b + 0x40, &z, 16);
    std::memcpy(b + 0x50, &z, 16);
    std::memcpy(b + 0x60, &z, 16);
    std::memcpy(b + 0x7c, &z, 16);
    return p;
}

// Inlined std::map<uint32_t, T*>::at on owner+0x388 (header; root at +0x390,
// node key u32 at +0x20, mapped pointer at +0x28).  Returns the mapped value
// or nullptr when the key is absent (original then faults on purpose).
namespace {
inline void* MapAt388(void* owner, std::uint32_t key) {
    char* header = static_cast<char*>(owner) + 0x388;
    char* x = F<char*>(owner, 0x390);
    if (x == nullptr) return nullptr;
    char* y = header;
    do {
        char* l = F<char*>(x, 0x10);
        char* r = F<char*>(x, 0x18);
        if (F<std::uint32_t>(x, 0x20) >= key) {
            y = x;
            x = l;
        } else {
            x = r;
        }
    } while (x != nullptr);
    if (header == y || key < F<std::uint32_t>(y, 0x20)) return nullptr;
    return F<void*>(y, 0x28);
}
}  // namespace

// 0x1403670b0: lambda {owner, u32 id}(int v): map.at(id)->field_34 = v.
void* FnInvokeSetField34(void* const* functor, const std::int32_t* arg) {
    std::int32_t v = *arg;
    void* owner = functor[0];
    std::uint32_t key = *reinterpret_cast<const std::uint32_t*>(functor + 1);
    void* e = MapAt388(owner, key);
    if (e == nullptr) {
        // Original: null-based store (mov %eax,0x34) followed by ud2.
        *reinterpret_cast<volatile std::uint32_t*>(std::uintptr_t{0x34}) = 0;
        __builtin_trap();
    }
    F<std::int32_t>(e, 0x34) = v;
    return e;
}

// 0x140367160: lambda {owner, u32 id}(): return map.at(id)->field_74.
std::uint32_t FnInvokeGetField74(void* const* functor) {
    void* owner = functor[0];
    std::uint32_t key = *reinterpret_cast<const std::uint32_t*>(functor + 1);
    void* e = MapAt388(owner, key);
    if (e == nullptr) {
        // Original: load from absolute address 0x74 followed by ud2.
        (void)*reinterpret_cast<volatile std::uint32_t*>(std::uintptr_t{0x74});
        __builtin_trap();
    }
    return F<std::uint32_t>(e, 0x74);
}

// 0x140367450: lambda {map*}(u32 k): key of map.upper_bound(k), or
// 0x20000004 when there is none.
std::uint32_t FnInvokeUpperBoundKey(void* const* functor, const std::uint32_t* arg) {
    char* m = static_cast<char*>(functor[0]);
    char* x = F<char*>(m, 0x10);
    if (x == nullptr) return 0x20000004u;
    char* header = m + 8;
    std::uint32_t k = *arg;
    char* y = header;
    do {
        char* l = F<char*>(x, 0x10);
        char* r = F<char*>(x, 0x18);
        if (k < F<std::uint32_t>(x, 0x20)) {
            y = x;
            x = l;
        } else {
            x = r;
        }
    } while (x != nullptr);
    if (header == y) return 0x20000004u;
    return F<std::uint32_t>(y, 0x20);
}

// ---------------------------------------------------------------------------
// std::_Rb_tree helpers
// ---------------------------------------------------------------------------

// 0x1403633e0: _Rb_tree::_M_erase for 40-byte nodes (right child +0x18,
// left child +0x10).  The original unrolls the recursion 9 levels deep and
// re-enters itself; deletion order is identical to the canonical form.
void RbTreeErase40(void* node) {
    char* x = static_cast<char*>(node);
    while (x != nullptr) {
        sub_1403633e0(F<void*>(x, 0x18));
        char* y = F<char*>(x, 0x10);
        sub_140af1ff0(x, 40);
        x = y;
    }
}

// 0x140363590: std::map<uint64_t, T*>::_M_emplace_hint_unique(hint,
// piecewise_construct, tuple<const uint64_t&>, tuple<>).  Tree object: header
// at +8 (root +0x10, leftmost +0x18, rightmost +0x20), count +0x28.  Node is
// 48 bytes: key u64 at +0x20, value at +0x28 (zeroed).
void* RbTreeEmplaceHintU64(char* tree, char* pos, std::uint64_t* const* keyTuple) {
    char* z = static_cast<char*>(sub_140af2030(48));
    F<std::uint64_t>(z, 0x28) = 0;
    const std::uint64_t k = **keyTuple;
    F<std::uint64_t>(z, 0x20) = k;

    char* const header = tree + 8;
    auto key = [](char* n) { return F<std::uint64_t>(n, 0x20); };

    char* resX = nullptr;  // pair.first
    char* resP = nullptr;  // pair.second

    // _M_get_insert_unique_pos(k)
    auto insertUniquePos = [&]() {
        char* x = F<char*>(tree, 0x10);
        char* y = header;
        bool comp = true;
        while (x != nullptr) {
            y = x;
            comp = k < key(x);
            x = comp ? F<char*>(x, 0x10) : F<char*>(x, 0x18);
        }
        char* j = y;
        if (comp) {
            if (j == F<char*>(tree, 0x18)) {
                resX = nullptr;
                resP = y;
                return;
            }
            j = static_cast<char*>(sub_140aec1b0(j));
        }
        if (key(j) < k) {
            resX = nullptr;
            resP = y;
            return;
        }
        resX = j;
        resP = nullptr;
    };

    if (pos == header) {
        if (F<std::uint64_t>(tree, 0x28) != 0 && key(F<char*>(tree, 0x20)) < k) {
            resX = nullptr;
            resP = F<char*>(tree, 0x20);
        } else {
            insertUniquePos();
        }
    } else if (k < key(pos)) {
        char* leftmost = F<char*>(tree, 0x18);
        if (pos == leftmost) {
            resX = leftmost;
            resP = leftmost;
        } else {
            char* before = static_cast<char*>(sub_140aec1b0(pos));
            if (key(before) < k) {
                if (F<char*>(before, 0x18) == nullptr) {
                    resX = nullptr;
                    resP = before;
                } else {
                    resX = pos;
                    resP = pos;
                }
            } else {
                insertUniquePos();
            }
        }
    } else if (key(pos) < k) {
        if (pos == F<char*>(tree, 0x20)) {
            resX = nullptr;
            resP = pos;
        } else {
            char* after = static_cast<char*>(sub_140aec260(pos));
            if (k < key(after)) {
                if (F<char*>(pos, 0x18) == nullptr) {
                    resX = nullptr;
                    resP = pos;
                } else {
                    resX = after;
                    resP = after;
                }
            } else {
                insertUniquePos();
            }
        }
    } else {
        resX = pos;
        resP = nullptr;
    }

    if (resP != nullptr) {
        bool insertLeft = resX != nullptr || resP == header || k < key(resP);
        sub_140aecde0(insertLeft, z, resP, header);
        ++F<std::uint64_t>(tree, 0x28);
        return z;
    }
    sub_140af1ff0(z, 48);
    return resX;
}

}  // namespace gt::avatar

GB_HOOK(0x140366e00, gt::avatar::FnManager_140366e00)
GB_HOOK(0x140366e40, gt::avatar::FnManager_140366e40)
GB_HOOK(0x140366e90, gt::avatar::FnManager_140366e90)
GB_HOOK(0x140366ed0, gt::avatar::FnManager_140366ed0)
GB_HOOK(0x140366f10, gt::avatar::FnManager_140366f10)
GB_HOOK(0x140366f50, gt::avatar::FnManager_140366f50)
GB_HOOK(0x140366f90, gt::avatar::FnManager_140366f90)
GB_HOOK(0x140366fd0, gt::avatar::FnManager_140366fd0)
GB_HOOK(0x140367010, gt::avatar::FnManager_140367010)
GB_HOOK(0x140367080, gt::avatar::FnManager_140367080)
GB_HOOK(0x140367120, gt::avatar::FnManager_140367120)
GB_HOOK(0x1403671c0, gt::avatar::FnManager_1403671c0)
GB_HOOK(0x140367200, gt::avatar::FnManager_140367200)
GB_HOOK(0x140367240, gt::avatar::FnManager_140367240)
GB_HOOK(0x140367280, gt::avatar::FnManager_140367280)
GB_HOOK(0x1403672d0, gt::avatar::FnManager_1403672d0)
GB_HOOK(0x140367310, gt::avatar::FnManager_140367310)
GB_HOOK(0x140367350, gt::avatar::FnManager_140367350)
GB_HOOK(0x140367390, gt::avatar::FnManager_140367390)
GB_HOOK(0x1403673d0, gt::avatar::FnManager_1403673d0)
GB_HOOK(0x140367410, gt::avatar::FnManager_140367410)
GB_HOOK(0x1403674c0, gt::avatar::FnManager_1403674c0)
GB_HOOK(0x140367500, gt::avatar::FnManager_140367500)
GB_HOOK(0x140367540, gt::avatar::FnManager_140367540)
GB_HOOK(0x140367580, gt::avatar::FnManager_140367580)
GB_HOOK(0x1403675c0, gt::avatar::FnManager_1403675c0)
GB_HOOK(0x140367600, gt::avatar::FnManager_140367600)
GB_HOOK(0x140367640, gt::avatar::FnManager_140367640)
GB_HOOK(0x140367680, gt::avatar::FnManager_140367680)
GB_HOOK(0x140366e80, gt::avatar::FnInvokeReturnCapture_140366e80)
GB_HOOK(0x1403672c0, gt::avatar::FnInvokeReturnCapture_1403672c0)
GB_HOOK(0x140367050, gt::avatar::ZeroInit8C)
GB_HOOK(0x1403670b0, gt::avatar::FnInvokeSetField34)
GB_HOOK(0x140367160, gt::avatar::FnInvokeGetField74)
GB_HOOK(0x140367450, gt::avatar::FnInvokeUpperBoundKey)
GB_HOOK(0x1403633e0, gt::avatar::RbTreeErase40)
GB_HOOK(0x140363590, gt::avatar::RbTreeEmplaceHintU64)
