// Batch gt-0051 (0x1400d36e0 .. 0x1400d4bb0): 19 instantiations of
// libstdc++ std::_Rb_tree<...>::_M_copy<_Alloc_node>(_Link_type __x, _Base_ptr __p)
// for maps whose node value is 24 trivially-copyable bytes (node size 0x38:
// color int32 +0x00, parent +0x08, left +0x10, right +0x18, value +0x20..+0x38).
// All 19 bodies are byte-identical except for the recursive self call and the
// _M_erase instantiation called from the catch(...) landing pad.
//
// Original structure (bits/stl_tree.h):
//   top = clone(x); top->parent = p;
//   try { if (x->right) top->right = _M_copy(x->right, top);
//         p = top; x = x->left;
//         while (x) { y = clone(x); p->left = y; y->parent = p;
//                     if (x->right) y->right = _M_copy(x->right, y);
//                     p = y; x = x->left; } }
//   catch (...) { _M_erase(top); throw; }
// _M_clone_node: operator new(0x38), copy value, copy color, left = right = 0.
// Recursive calls go through the original entry (sub_<va>) as per CONVENTIONS §6.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

struct RbNode24 {
    std::int32_t color;       // +0x00 _M_color
    std::uint8_t unknown_04[4];
    RbNode24* parent;         // +0x08
    RbNode24* left;           // +0x10
    RbNode24* right;          // +0x18
    std::uint64_t value[3];   // +0x20 (24-byte value_type)
};
static_assert(offsetof(RbNode24, color) == 0x00);
static_assert(offsetof(RbNode24, parent) == 0x08);
static_assert(offsetof(RbNode24, left) == 0x10);
static_assert(offsetof(RbNode24, right) == 0x18);
static_assert(offsetof(RbNode24, value) == 0x20);
static_assert(sizeof(RbNode24) == 0x38);  // operator new(0x38)

}  // namespace

extern "C" {
void* sub_140af2030(std::uint64_t size);  // operator new(size_t)
RbNode24* sub_1400d36e0(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d37f0(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d3900(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d3a10(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d3b20(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d3c30(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d3d40(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d3e50(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d3f60(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d4070(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d4180(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d4290(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d43a0(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d44b0(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d45c0(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d46d0(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d47e0(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d48f0(RbNode24* x, RbNode24* p);
RbNode24* sub_1400d4bb0(RbNode24* x, RbNode24* p);
void sub_1400ac290(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400ac440(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400ac5f0(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400ac7a0(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400ac950(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400acb00(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400accb0(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400ace60(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400ad010(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400ad1c0(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400ad370(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400ad520(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400ad6d0(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400ad880(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400ada30(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400adbe0(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400add90(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400adf40(RbNode24* top);  // _Rb_tree::_M_erase
void sub_1400d2ba0(RbNode24* top);  // _Rb_tree::_M_erase
}

namespace gt::avatar {
namespace {

inline RbNode24* CloneNode(const RbNode24* x) {
    RbNode24* n = static_cast<RbNode24*>(sub_140af2030(0x38));
    n->value[0] = x->value[0];
    n->value[1] = x->value[1];
    n->value[2] = x->value[2];
    n->color = x->color;
    n->left = nullptr;
    n->right = nullptr;
    return n;
}

template <RbNode24* (*Self)(RbNode24*, RbNode24*), void (*Erase)(RbNode24*)>
inline RbNode24* RbCopy(RbNode24* x, RbNode24* p) {
    RbNode24* top = CloneNode(x);
    top->parent = p;
    try {
        if (x->right != nullptr)
            top->right = Self(x->right, top);
        p = top;
        x = x->left;
        while (x != nullptr) {
            RbNode24* y = CloneNode(x);
            p->left = y;
            y->parent = p;
            if (x->right != nullptr)
                y->right = Self(x->right, y);
            p = y;
            x = x->left;
        }
    } catch (...) {
        Erase(top);
        throw;
    }
    return top;
}

}  // namespace

RbNode24* RbTreeCopy_1400d36e0(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d36e0, sub_1400ac290>(x, p); }
RbNode24* RbTreeCopy_1400d37f0(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d37f0, sub_1400ac440>(x, p); }
RbNode24* RbTreeCopy_1400d3900(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d3900, sub_1400ac5f0>(x, p); }
RbNode24* RbTreeCopy_1400d3a10(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d3a10, sub_1400ac7a0>(x, p); }
RbNode24* RbTreeCopy_1400d3b20(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d3b20, sub_1400ac950>(x, p); }
RbNode24* RbTreeCopy_1400d3c30(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d3c30, sub_1400acb00>(x, p); }
RbNode24* RbTreeCopy_1400d3d40(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d3d40, sub_1400accb0>(x, p); }
RbNode24* RbTreeCopy_1400d3e50(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d3e50, sub_1400ace60>(x, p); }
RbNode24* RbTreeCopy_1400d3f60(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d3f60, sub_1400ad010>(x, p); }
RbNode24* RbTreeCopy_1400d4070(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d4070, sub_1400ad1c0>(x, p); }
RbNode24* RbTreeCopy_1400d4180(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d4180, sub_1400ad370>(x, p); }
RbNode24* RbTreeCopy_1400d4290(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d4290, sub_1400ad520>(x, p); }
RbNode24* RbTreeCopy_1400d43a0(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d43a0, sub_1400ad6d0>(x, p); }
RbNode24* RbTreeCopy_1400d44b0(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d44b0, sub_1400ad880>(x, p); }
RbNode24* RbTreeCopy_1400d45c0(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d45c0, sub_1400ada30>(x, p); }
RbNode24* RbTreeCopy_1400d46d0(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d46d0, sub_1400adbe0>(x, p); }
RbNode24* RbTreeCopy_1400d47e0(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d47e0, sub_1400add90>(x, p); }
RbNode24* RbTreeCopy_1400d48f0(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d48f0, sub_1400adf40>(x, p); }
RbNode24* RbTreeCopy_1400d4bb0(RbNode24* x, RbNode24* p) { return RbCopy<sub_1400d4bb0, sub_1400d2ba0>(x, p); }

}  // namespace gt::avatar

GB_HOOK(0x1400d36e0, gt::avatar::RbTreeCopy_1400d36e0)
GB_HOOK(0x1400d37f0, gt::avatar::RbTreeCopy_1400d37f0)
GB_HOOK(0x1400d3900, gt::avatar::RbTreeCopy_1400d3900)
GB_HOOK(0x1400d3a10, gt::avatar::RbTreeCopy_1400d3a10)
GB_HOOK(0x1400d3b20, gt::avatar::RbTreeCopy_1400d3b20)
GB_HOOK(0x1400d3c30, gt::avatar::RbTreeCopy_1400d3c30)
GB_HOOK(0x1400d3d40, gt::avatar::RbTreeCopy_1400d3d40)
GB_HOOK(0x1400d3e50, gt::avatar::RbTreeCopy_1400d3e50)
GB_HOOK(0x1400d3f60, gt::avatar::RbTreeCopy_1400d3f60)
GB_HOOK(0x1400d4070, gt::avatar::RbTreeCopy_1400d4070)
GB_HOOK(0x1400d4180, gt::avatar::RbTreeCopy_1400d4180)
GB_HOOK(0x1400d4290, gt::avatar::RbTreeCopy_1400d4290)
GB_HOOK(0x1400d43a0, gt::avatar::RbTreeCopy_1400d43a0)
GB_HOOK(0x1400d44b0, gt::avatar::RbTreeCopy_1400d44b0)
GB_HOOK(0x1400d45c0, gt::avatar::RbTreeCopy_1400d45c0)
GB_HOOK(0x1400d46d0, gt::avatar::RbTreeCopy_1400d46d0)
GB_HOOK(0x1400d47e0, gt::avatar::RbTreeCopy_1400d47e0)
GB_HOOK(0x1400d48f0, gt::avatar::RbTreeCopy_1400d48f0)
GB_HOOK(0x1400d4bb0, gt::avatar::RbTreeCopy_1400d4bb0)
