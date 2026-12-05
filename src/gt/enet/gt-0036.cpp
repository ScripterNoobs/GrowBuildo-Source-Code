// Batch gt-0036 (index 35): std::function plumbing for small lambdas in the
// 0x1400a0ae0..0x1400a28b0 range.  30 of the 40 functions are
// std::_Function_handler<...>::_M_manager instances for locally stored,
// trivially copyable functors (one or two captured pointers); the rest are
// the matching _M_invoke bodies.  Translated 1:1 from the machine code.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>  // gt::inventory::Vec2f
#include <gt/types_options.hpp>    // gt::RbTreeHeader

namespace gt::enet {

using gt::inventory::Vec2f;

// ---------------------------------------------------------------------------
// _M_manager(_Any_data& dest, const _Any_data& src, _Manager_operation op)
//   op 0 (__get_type_info):    dest = &typeid(Functor)
//   op 1 (__get_functor_ptr):  dest = &src  (functor stored locally)
//   op 2 (__clone_functor):    copy the 8- or 16-byte functor (only in the
//                              "3op" variants; in the "2op" variants the
//                              clone is empty)
//   op 3 (__destroy_functor):  nothing
// Always returns false (xor eax,eax).
// The type_info is either referenced directly (lea, GB_TI_LEA) or loaded
// from a .refptr slot in .rdata (mov, GB_TI_PTR).
// ---------------------------------------------------------------------------
#define GB_TI_LEA(VA) (static_cast<const void*>(GB_GP(const char, VA)))
#define GB_TI_PTR(VA) (static_cast<const void*>(GB_G(void* const, VA)))

#define GB_MANAGER_3OP_8(NAME, TI)                                            \
    bool NAME(void** dest, void* const* src, std::int32_t op) {               \
        if (op == 0) {                                                        \
            *dest = const_cast<void*>(TI);                                    \
            return false;                                                     \
        }                                                                     \
        if (op == 1) {                                                        \
            *dest = const_cast<void**>(src);                                  \
            return false;                                                     \
        }                                                                     \
        if (op == 2) *dest = *src;                                            \
        return false;                                                         \
    }

#define GB_MANAGER_3OP_16(NAME, TI)                                           \
    bool NAME(void** dest, void* const* src, std::int32_t op) {               \
        if (op == 0) {                                                        \
            *dest = const_cast<void*>(TI);                                    \
            return false;                                                     \
        }                                                                     \
        if (op == 1) {                                                        \
            *dest = const_cast<void**>(src);                                  \
            return false;                                                     \
        }                                                                     \
        if (op == 2) __builtin_memcpy(dest, src, 16);                         \
        return false;                                                         \
    }

#define GB_MANAGER_2OP(NAME, TI)                                              \
    bool NAME(void** dest, void* const* src, std::int32_t op) {               \
        if (op == 0) {                                                        \
            *dest = const_cast<void*>(TI);                                    \
            return false;                                                     \
        }                                                                     \
        if (op == 1) *dest = const_cast<void**>(src);                         \
        return false;                                                         \
    }

GB_MANAGER_3OP_8(sub_1400a0ae0, GB_TI_LEA(0x140bccda8))
GB_MANAGER_3OP_8(sub_1400a0b30, GB_TI_LEA(0x140bccd98))
GB_MANAGER_3OP_8(sub_1400a0b70, GB_TI_LEA(0x140bccd88))
GB_MANAGER_3OP_8(sub_1400a0ca0, GB_TI_PTR(0x140d07b90))
GB_MANAGER_3OP_8(sub_1400a0fe0, GB_TI_PTR(0x140d07b50))
GB_MANAGER_3OP_8(sub_1400a1060, GB_TI_PTR(0x140d07bb0))
GB_MANAGER_3OP_8(sub_1400a10a0, GB_TI_PTR(0x140d07bc0))
GB_MANAGER_3OP_16(sub_1400a1810, GB_TI_PTR(0x140d07b30))
GB_MANAGER_3OP_8(sub_1400a2100, GB_TI_LEA(0x140bcc918))
GB_MANAGER_3OP_8(sub_1400a2150, GB_TI_LEA(0x140bcc908))
GB_MANAGER_3OP_8(sub_1400a21a0, GB_TI_LEA(0x140bcc8f8))
GB_MANAGER_2OP(sub_1400a21e0, GB_TI_PTR(0x140d07b20))
GB_MANAGER_2OP(sub_1400a2220, GB_TI_LEA(0x140bcc8e8))
GB_MANAGER_3OP_8(sub_1400a2250, GB_TI_LEA(0x140bcc8d8))
GB_MANAGER_3OP_8(sub_1400a2290, GB_TI_PTR(0x140d07b10))
GB_MANAGER_3OP_8(sub_1400a2340, GB_TI_LEA(0x140bcc8c8))
GB_MANAGER_2OP(sub_1400a2380, GB_TI_LEA(0x140bcc8b8))
GB_MANAGER_3OP_16(sub_1400a23b0, GB_TI_LEA(0x140bcc8a8))
GB_MANAGER_3OP_8(sub_1400a23f0, GB_TI_LEA(0x140bcc898))
GB_MANAGER_2OP(sub_1400a2430, GB_TI_LEA(0x140bcc888))
GB_MANAGER_3OP_8(sub_1400a2460, GB_TI_LEA(0x140bcc878))
GB_MANAGER_2OP(sub_1400a24c0, GB_TI_LEA(0x140bcc868))
GB_MANAGER_2OP(sub_1400a24f0, GB_TI_LEA(0x140bcc858))
GB_MANAGER_3OP_8(sub_1400a2530, GB_TI_LEA(0x140bcc848))
GB_MANAGER_3OP_8(sub_1400a2570, GB_TI_LEA(0x140bcc838))
GB_MANAGER_3OP_8(sub_1400a25f0, GB_TI_LEA(0x140bcc828))
GB_MANAGER_3OP_8(sub_1400a2630, GB_TI_LEA(0x140bcc818))
GB_MANAGER_2OP(sub_1400a2680, GB_TI_PTR(0x140d07c50))
GB_MANAGER_3OP_16(sub_1400a2830, GB_TI_LEA(0x140bcc808))
GB_MANAGER_3OP_8(sub_1400a2870, GB_TI_LEA(0x140bcc7f8))

// ---------------------------------------------------------------------------
// _M_invoke bodies.  The functor is stored in place, so `functor` points at
// the captured pointer(s).
// ---------------------------------------------------------------------------

// Inlined _M_lower_bound + key compare on a std::set<int>/std::map<int,...>
// (_Rb_tree node: left +0x10, right +0x18, key int32 +0x20).  Returns the
// node whose key equals `key`, or nullptr.
static inline const char* RbFindInt(const RbTreeHeader* header, const char* root,
                                    std::int32_t key) {
    const char* result = reinterpret_cast<const char*>(header);
    const char* node = root;
    while (node) {
        if (key > GB_FIELD(const std::int32_t, node, 0x20)) {
            node = GB_FIELD(const char* const, node, 0x18);
        } else {
            result = node;
            node = GB_FIELD(const char* const, node, 0x10);
        }
    }
    if (result == reinterpret_cast<const char*>(header)) return nullptr;
    if (key < GB_FIELD(const std::int32_t, result, 0x20)) return nullptr;
    return result;
}

// 0x1400a0b20: captured object flag byte at +0xebf4 != 0.
bool sub_1400a0b20(char* const* functor) {
    return GB_FIELD(const std::uint8_t, *functor, 0xebf4) != 0;
}

// 0x1400a20f0 / 0x1400a2190: returns the captured pointer itself.
void* sub_1400a20f0(void* const* functor) { return *functor; }
void* sub_1400a2190(void* const* functor) { return *functor; }

// 0x1400a2140: returns the float the captured pointer refers to.
float sub_1400a2140(float* const* functor) { return **functor; }

// 0x1400a2210: (float) of the int32 global reached through the .refptr slot
// at 0x140d099b0 (cvtsi2ss).
float sub_1400a2210() {
    return static_cast<float>(*GB_G(std::int32_t* const, 0x140d099b0));
}

// 0x1400a22d0: obj+0x18c enabled && set at obj+0x148 contains obj+0x188.
// Returns 0 / 1 in eax.
std::uint32_t sub_1400a22d0(char* const* functor) {
    const char* obj = *functor;
    if (GB_FIELD(const std::uint8_t, obj, 0x18c) == 0) return 0;          // layout: u8 +0x18c
    const RbTreeHeader* tree = &GB_FIELD(const RbTreeHeader, obj, 0x148);  // layout: set<int> +0x148
    const char* root = static_cast<const char*>(tree->parent);
    if (!root) return 0;
    std::int32_t key = GB_FIELD(const std::int32_t, obj, 0x188);           // layout: int32 +0x188
    return RbFindInt(tree, root, key) ? 1u : 0u;
}

// 0x1400a2520: int32 at captured+0xebe8.
std::int32_t sub_1400a2520(char* const* functor) {
    return GB_FIELD(const std::int32_t, *functor, 0xebe8);
}

// 0x1400a25b0: pos * (1.0f / obj+0x3ca0) + Vec2f at obj+0x3cc0 (returned
// packed in rax).
Vec2f sub_1400a25b0(char* const* functor, const Vec2f* pos) {
    const char* obj = *functor;
    float s = GB_G(const float, 0x140bccdc8) / GB_FIELD(const float, obj, 0x3ca0);  // 1.0f / x
    const Vec2f& off = GB_FIELD(const Vec2f, obj, 0x3cc0);
    Vec2f r;
    r.x = pos->x * s + off.x;
    r.y = pos->y * s + off.y;
    return r;
}

// 0x1400a2670: returns 0.
std::int32_t sub_1400a2670() { return 0; }

// 0x1400a26b0: functor = {a, b}.  If the byte a+0x3bd4 is set, walk the
// int vector of b (+0x170/+0x178); for the first id that is in the set of b
// (+0x148) and has an entry in the map<int, Vec2f> of a (+0x3be0) whose x is
// not 0 and whose distance to *pos is < 20.0f, store the id in *out and
// return the flag byte; otherwise return 0.
std::uint32_t sub_1400a26b0(char* const* functor, const Vec2f* pos, std::int32_t* out) {
    const char* a = functor[0];
    std::uint8_t flag = GB_FIELD(const std::uint8_t, a, 0x3bd4);               // layout: u8 +0x3bd4
    if (!flag) return 0;
    const char* b = functor[1];
    const std::int32_t* it = GB_FIELD(const std::int32_t* const, b, 0x170);    // layout: vector<int> +0x170
    const std::int32_t* end = GB_FIELD(const std::int32_t* const, b, 0x178);
    if (it == end) return 0;
    const RbTreeHeader* setB = &GB_FIELD(const RbTreeHeader, b, 0x148);        // layout: set<int> +0x148
    const char* rootB = static_cast<const char*>(setB->parent);
    if (!rootB) return 0;  // no id can be found
    const float px = pos->x;
    const float py = pos->y;
    const float limit = GB_G(const float, 0x140bccdcc);                         // 20.0f
    const RbTreeHeader* mapA = &GB_FIELD(const RbTreeHeader, a, 0x3be0);       // layout: map<int,Vec2f> +0x3be0
    for (; it != end; ++it) {
        std::int32_t id = *it;
        if (!RbFindInt(setB, rootB, id)) continue;
        const char* rootA = static_cast<const char*>(mapA->parent);
        if (!rootA) continue;
        const char* node = RbFindInt(mapA, rootA, id);
        if (!node) continue;
        float x = GB_FIELD(const float, node, 0x24);
        if (x == 0.0f) continue;  // ucomiss: NaN falls through
        float dx = px - x;
        float dy = py - GB_FIELD(const float, node, 0x28);
        dx = dx * dx;
        dy = dy * dy;
        float d = __builtin_sqrtf(dy + dx);
        if (limit > d) {
            *out = id;
            return flag;
        }
    }
    return 0;
}

}  // namespace gt::enet

GB_HOOK(0x1400a0ae0, gt::enet::sub_1400a0ae0)
GB_HOOK(0x1400a0b20, gt::enet::sub_1400a0b20)
GB_HOOK(0x1400a0b30, gt::enet::sub_1400a0b30)
GB_HOOK(0x1400a0b70, gt::enet::sub_1400a0b70)
GB_HOOK(0x1400a0ca0, gt::enet::sub_1400a0ca0)
GB_HOOK(0x1400a0fe0, gt::enet::sub_1400a0fe0)
GB_HOOK(0x1400a1060, gt::enet::sub_1400a1060)
GB_HOOK(0x1400a10a0, gt::enet::sub_1400a10a0)
GB_HOOK(0x1400a1810, gt::enet::sub_1400a1810)
GB_HOOK(0x1400a20f0, gt::enet::sub_1400a20f0)
GB_HOOK(0x1400a2100, gt::enet::sub_1400a2100)
GB_HOOK(0x1400a2140, gt::enet::sub_1400a2140)
GB_HOOK(0x1400a2150, gt::enet::sub_1400a2150)
GB_HOOK(0x1400a2190, gt::enet::sub_1400a2190)
GB_HOOK(0x1400a21a0, gt::enet::sub_1400a21a0)
GB_HOOK(0x1400a21e0, gt::enet::sub_1400a21e0)
GB_HOOK(0x1400a2210, gt::enet::sub_1400a2210)
GB_HOOK(0x1400a2220, gt::enet::sub_1400a2220)
GB_HOOK(0x1400a2250, gt::enet::sub_1400a2250)
GB_HOOK(0x1400a2290, gt::enet::sub_1400a2290)
GB_HOOK(0x1400a22d0, gt::enet::sub_1400a22d0)
GB_HOOK(0x1400a2340, gt::enet::sub_1400a2340)
GB_HOOK(0x1400a2380, gt::enet::sub_1400a2380)
GB_HOOK(0x1400a23b0, gt::enet::sub_1400a23b0)
GB_HOOK(0x1400a23f0, gt::enet::sub_1400a23f0)
GB_HOOK(0x1400a2430, gt::enet::sub_1400a2430)
GB_HOOK(0x1400a2460, gt::enet::sub_1400a2460)
GB_HOOK(0x1400a24c0, gt::enet::sub_1400a24c0)
GB_HOOK(0x1400a24f0, gt::enet::sub_1400a24f0)
GB_HOOK(0x1400a2520, gt::enet::sub_1400a2520)
GB_HOOK(0x1400a2530, gt::enet::sub_1400a2530)
GB_HOOK(0x1400a2570, gt::enet::sub_1400a2570)
GB_HOOK(0x1400a25b0, gt::enet::sub_1400a25b0)
GB_HOOK(0x1400a25f0, gt::enet::sub_1400a25f0)
GB_HOOK(0x1400a2630, gt::enet::sub_1400a2630)
// 0x1400a2670 not hooked: 3-byte entry, --check cannot patch it.
GB_HOOK(0x1400a2680, gt::enet::sub_1400a2680)
GB_HOOK(0x1400a26b0, gt::enet::sub_1400a26b0)
GB_HOOK(0x1400a2830, gt::enet::sub_1400a2830)
GB_HOOK(0x1400a2870, gt::enet::sub_1400a2870)
