// Batch gt-0123 (world / tiles / rendering, weak attribution).
// Translated from text/chunks/140209770.asm + ida-full Hex-Rays output.
//
// The objects here are opaque (layout not yet owned by a types header), so
// fields are accessed with GB_FIELD at the observed offsets.  std::function
// members are the GCC layout: 16 bytes functor storage, +0x10 _M_manager,
// +0x18 _M_invoker; op 3 == __destroy_functor.
// std::map/_Rb_tree headers: +0x00 color, +0x08 root, +0x10 leftmost,
// +0x18 rightmost, +0x20 node count; node +0x10 left, +0x18 right.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void sub_1400057b0(void* counted);                 // shared_ptr control block release
void sub_140247070(void* node);
void sub_140247220(void* node);
void sub_140248280(void* node);
void sub_140249370(void* node);
void sub_1402473d0(void* node);
void sub_140249ab0(void* node);
void sub_140249e10(void* node);
void sub_140249c60(void* node);
void sub_140249860(void* node);
void sub_14009e270(void* node);
void sub_14009d8d0(void* node);
void sub_14038a790(void* obj);
void sub_140284ee0(void* node);
void sub_1407c7e80(void* obj, std::uint64_t a2, std::uint64_t a3);
}

namespace gt::world {
namespace {

using Manager = std::uint64_t (*)(void* dst, void* src, int op);

inline std::uintptr_t Addr(void* p) { return reinterpret_cast<std::uintptr_t>(p); }

// Destroy the std::function stored at obj+off (op 3); returns the manager's rax.
inline std::uint64_t DestroyFunction(void* obj, std::uintptr_t off) {
    Manager m = GB_FIELD(Manager, obj, off + 0x10);
    if (m != nullptr) {
        void* f = reinterpret_cast<void*>(Addr(obj) + off);
        return m(f, f, 3);
    }
    return 0;
}

// _Rb_tree::_M_erase(root) inlined: recursive helper on the right subtree,
// iterate down the left spine, delete each node with the given size.
inline void EraseNodes(void* x, void (*erase_right)(void*), std::uint64_t node_size) {
    while (x != nullptr) {
        erase_right(GB_FIELD(void*, x, 0x18));
        void* y = x;
        x = GB_FIELD(void*, x, 0x10);
        sub_140af1ff0(y, node_size);
    }
}

// Reset an _Rb_tree header at obj+hdr to the empty state.
inline void ResetHeader(void* obj, std::uintptr_t hdr) {
    void* h = reinterpret_cast<void*>(Addr(obj) + hdr);
    GB_FIELD(void*, obj, hdr + 0x08) = nullptr;
    GB_FIELD(void*, obj, hdr + 0x10) = h;
    GB_FIELD(void*, obj, hdr + 0x18) = h;
    GB_FIELD(std::uint64_t, obj, hdr + 0x20) = 0;
}

inline void ClearTree(void* obj, std::uintptr_t hdr, void (*erase_right)(void*),
                      std::uint64_t node_size) {
    EraseNodes(GB_FIELD(void*, obj, hdr + 0x08), erase_right, node_size);
    ResetHeader(obj, hdr);
}

inline void ClearTreeRec(void* obj, std::uintptr_t hdr, void (*erase)(void*)) {
    erase(GB_FIELD(void*, obj, hdr + 0x08));
    ResetHeader(obj, hdr);
}

}  // namespace

// 0x14020bf30: clears the world's per-session containers (maps, shared_ptrs,
// a std::function at +0x9030) and the map at +0x1b18 whose nodes own 0x15e0
// byte objects.  Returns the address of that map header (rax in the original).
void* sub_14020bf30(void* self) {
    void* root;

    root = GB_FIELD(void*, self, 0x2b0);
    GB_FIELD(std::uint64_t, self, 0xe0) = 0;
    GB_FIELD(std::int32_t, self, 0xe8) = -1;
    EraseNodes(root, sub_140247070, 0x58);
    ResetHeader(self, 0x2a8);

    ClearTree(self, 0x2e8, sub_140247220, 0x40);
    ClearTreeRec(self, 0x318, sub_14009e270);
    ClearTree(self, 0x6a0, sub_140248280, 0x30);
    ClearTree(self, 0x1328, sub_140248280, 0x30);
    ClearTree(self, 0x1358, sub_140249370, 0x30);
    ClearTreeRec(self, 0x12c8, sub_14009e270);
    ClearTree(self, 0x12f8, sub_140248280, 0x30);
    ClearTree(self, 0x420, sub_1402473d0, 0x48);

    {
        void* ctl = GB_FIELD(void*, self, 0x1b48);
        GB_FIELD(std::uint64_t, self, 0x1b40) = 0;
        GB_FIELD(std::uint64_t, self, 0x1b48) = 0;
        if (ctl != nullptr) sub_1400057b0(ctl);
    }
    GB_FIELD(std::uint64_t, self, 0x1b70) = 0;

    ClearTree(self, 0x1b80, sub_140249ab0, 0x40);
    ClearTree(self, 0x1390, sub_140248280, 0x30);
    GB_FIELD(std::int32_t, self, 0x1380) = -1;
    ClearTree(self, 0x1c78, sub_140249e10, 0x30);
    ClearTreeRec(self, 0x1c18, sub_14009e270);
    ClearTreeRec(self, 0x1c48, sub_14009e270);
    ClearTree(self, 0x1bb0, sub_140249c60, 0x38);

    {
        void* p = GB_FIELD(void*, self, 0x1940);
        GB_FIELD(void*, self, 0x1940) = nullptr;
        if (p != nullptr) {
            sub_14038a790(p);
            sub_140af1ff0(p, 0xe28);
        }
    }

    {
        Manager m = GB_FIELD(Manager, self, 0x9040);
        if (m != nullptr) {
            void* f = reinterpret_cast<void*>(Addr(self) + 0x9030);
            m(f, f, 3);
            GB_FIELD(std::uint64_t, self, 0x9040) = 0;
            GB_FIELD(std::uint64_t, self, 0x9048) = 0;
        }
    }

    ClearTreeRec(self, 0x860, sub_14009d8d0);
    sub_14009d8d0(GB_FIELD(void*, self, 0x898));
    ResetHeader(self, 0x890);
    GB_FIELD(std::int32_t, self, 0x1258) = 0;
    ClearTreeRec(self, 0x1268, sub_14009d8d0);
    ClearTreeRec(self, 0x1298, sub_14009d8d0);
    GB_FIELD(std::uint64_t, self, 0x13b8) = 0;
    GB_FIELD(std::uint8_t, self, 0x13c0) = 0;

    // map<int, Obj*> at +0x1b18, node size 0x30, value owned (0x15e0 bytes).
    void* x = GB_FIELD(void*, self, 0x1b20);
    while (x != nullptr) {
        void* node = x;
        sub_140249860(GB_FIELD(void*, x, 0x18));
        void* obj = GB_FIELD(void*, node, 0x28);
        x = GB_FIELD(void*, x, 0x10);
        if (obj != nullptr) {
            sub_140284ee0(GB_FIELD(void*, obj, 0x15a8));
            if (void* v = GB_FIELD(void*, obj, 0x14f0); v != nullptr)
                sub_140af1ff0(v, GB_FIELD(std::uint64_t, obj, 0x1500) - Addr(v));
            if (void* v = GB_FIELD(void*, obj, 0x1480); v != nullptr) sub_140af1ff0(v, 0xc0);
            if (void* v = GB_FIELD(void*, obj, 0x1458); v != nullptr)
                sub_140af1ff0(v, GB_FIELD(std::uint64_t, obj, 0x1468) - Addr(v));
            DestroyFunction(obj, 0x13e8);
            DestroyFunction(obj, 0x13c8);
            if (void* v = GB_FIELD(void*, obj, 0x12e0); v != nullptr) sub_140af1ff0(v, 0x28);
            if (void* v = GB_FIELD(void*, obj, 0x12d8); v != nullptr) sub_1400057b0(v);
            if (void* v = GB_FIELD(void*, obj, 0x12c0); v != nullptr) sub_1400057b0(v);
            DestroyFunction(obj, 0x1298);
            if (void* poly = GB_FIELD(void*, obj, 0x1290); poly != nullptr) {
                using Dtor = void (*)(void*);
                Dtor d = GB_VCALL(void(void*), poly, 0x8);
                if (d == GB_FNP(void(void*), 0x1407c73b0)) {
                    // Devirtualised deleting destructor of the 0x268-byte object.
                    GB_FIELD(void*, poly, 0) = GB_G(char*, 0x140d08070) + 0x10;
                    sub_1407c7e80(poly, 0, 0x51c130);
                    char* s = GB_FIELD(char*, poly, 0x248);
                    if (s != reinterpret_cast<char*>(Addr(poly) + 0x258))
                        sub_140af1ff0(s, GB_FIELD(std::uint64_t, poly, 0x258) + 1);
                    sub_140af1ff0(poly, 0x268);
                } else {
                    d(poly);
                }
            }
            DestroyFunction(obj, 0x1268);
            DestroyFunction(obj, 0x1248);
            DestroyFunction(obj, 0x1228);
            DestroyFunction(obj, 0x1208);
            sub_140af1ff0(obj, 0x15e0);
        }
        sub_140af1ff0(node, 0x30);
    }
    ResetHeader(self, 0x1b18);
    GB_FIELD(std::uint64_t, self, 0x958) = 0;
    return reinterpret_cast<void*>(Addr(self) + 0x1b18);
}

// 0x14020d520: destroys 17 consecutive std::function members (+0x200 down to
// +0x0).  rax is whatever the last executed manager returned (or 0).
std::uint64_t sub_14020d520(void* self) {
    for (std::uintptr_t off = 0x200; off != 0; off -= 0x20) DestroyFunction(self, off);
    return DestroyFunction(self, 0);
}

// 0x14020d720: destroys 21 consecutive std::function members (+0x288 down to
// +0x8).
std::uint64_t sub_14020d720(void* self) {
    for (std::uintptr_t off = 0x288; off != 0x8; off -= 0x20) DestroyFunction(self, off);
    return DestroyFunction(self, 0x8);
}

}  // namespace gt::world

GB_HOOK(0x14020bf30, gt::world::sub_14020bf30)
GB_HOOK(0x14020d520, gt::world::sub_14020d520)
GB_HOOK(0x14020d720, gt::world::sub_14020d720)
