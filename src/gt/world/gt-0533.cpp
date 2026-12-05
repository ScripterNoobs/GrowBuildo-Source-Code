// gt-0533 (batch index 532): std::_Rb_tree<...>::_M_erase instantiations.
//
// Each function is libstdc++'s
//     void _M_erase(_Link_type x) {
//         while (x) { _M_erase(_S_right(x)); _Link_type y = _S_left(x); _M_drop_node(x); x = y; }
//     }
// with the recursion partially inlined (8 levels) by GCC. The inlined levels
// perform exactly the same sequence of loads, recursive calls and frees as the
// plain loop below, so the loop form is a faithful translation.
// Node layout (_Rb_tree_node_base): +0x10 left, +0x18 right, value at +0x20.
// Free = operator delete(void*, size_t) (sub_140af1ff0) with the node size.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void sub_14092def0(void* x);
void sub_14092e0a0(void* x);
void sub_14092e250(void* x);
void sub_14092e400(void* x);
void sub_14092e5b0(void* x);
void sub_14092e760(void* x);
}

namespace gt::world {

namespace {
inline void* RbLeft(void* n)  { return *reinterpret_cast<void**>(static_cast<char*>(n) + 0x10); }
inline void* RbRight(void* n) { return *reinterpret_cast<void**>(static_cast<char*>(n) + 0x18); }
}  // namespace

// Node size 0x68 (104), trivially destructible value.
void RbTreeErase_14092def0(void* x) {
    while (x != nullptr) {
        sub_14092def0(RbRight(x));
        void* y = RbLeft(x);
        sub_140af1ff0(x, 0x68);
        x = y;
    }
}

// Node size 0x38 (56), trivially destructible value.
void RbTreeErase_14092e0a0(void* x) {
    while (x != nullptr) {
        sub_14092e0a0(RbRight(x));
        void* y = RbLeft(x);
        sub_140af1ff0(x, 0x38);
        x = y;
    }
}

// Node size 0x30 (48), trivially destructible value.
void RbTreeErase_14092e250(void* x) {
    while (x != nullptr) {
        sub_14092e250(RbRight(x));
        void* y = RbLeft(x);
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}

// Node size 0x30 (48), trivially destructible value.
void RbTreeErase_14092e400(void* x) {
    while (x != nullptr) {
        sub_14092e400(RbRight(x));
        void* y = RbLeft(x);
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}

// Node size 0x48 (72), trivially destructible value.
void RbTreeErase_14092e5b0(void* x) {
    while (x != nullptr) {
        sub_14092e5b0(RbRight(x));
        void* y = RbLeft(x);
        sub_140af1ff0(x, 0x48);
        x = y;
    }
}

// Node size 0x70 (112); value holds a std::function at node+0x30
// (_M_manager at node+0x40). Destroy = manager(&f, &f, __destroy_functor=3).
// Order as in the binary: recurse right, load manager, load left, call
// manager if non-null, free node.
void RbTreeErase_14092e760(void* x) {
    using Manager = void (*)(void*, void*, int);
    while (x != nullptr) {
        sub_14092e760(RbRight(x));
        char* n = static_cast<char*>(x);
        Manager mgr = *reinterpret_cast<Manager*>(n + 0x40);
        void* y = RbLeft(x);
        if (mgr != nullptr) mgr(n + 0x30, n + 0x30, 3);
        sub_140af1ff0(x, 0x70);
        x = y;
    }
}

}  // namespace gt::world

GB_HOOK(0x14092def0, gt::world::RbTreeErase_14092def0)
GB_HOOK(0x14092e0a0, gt::world::RbTreeErase_14092e0a0)
GB_HOOK(0x14092e250, gt::world::RbTreeErase_14092e250)
GB_HOOK(0x14092e400, gt::world::RbTreeErase_14092e400)
GB_HOOK(0x14092e5b0, gt::world::RbTreeErase_14092e5b0)
GB_HOOK(0x14092e760, gt::world::RbTreeErase_14092e760)
