// Batch gt-0111 (index 110): one gt-app function, translated from the
// assembly at rebuild-asm/text/chunks/1401ad240.asm:8838 (Hex-Rays had 13
// warnings; the stack layout below follows the machine code).
//
// 0x1401b7700: looks up an object by int key in a std::map<int, T*> at
// owner+0x1b18 (std::map::at semantics, throws "map::at"), takes a copy of
// the shared_ptr held at T+0x12b8/+0x12c0, optionally copies position-like
// fields from the source record (a3) into the NetAvatar-style field block
// (accessors 0x14078f240 / 0x14078f310, "NetAvatar construction field"),
// then builds a bundle of std::function callbacks plus an empty
// std::map and passes it to 0x1407965b0, destroying the bundle afterwards.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_14073e880(void* dst, std::uint32_t value);                    // *dst = value
std::uint32_t sub_14078f240(void* fields, std::uint32_t offset);       // read u32 field
std::uint32_t sub_14078f310(void* fields, std::uint32_t offset, std::uint32_t value);
void sub_1407965b0(void* target, void* bundle);
void sub_140242c00(void* node);                                        // _Rb_tree::_M_erase
void sub_140af1ff0(void* p, std::uint64_t size);                       // sized operator delete
void sub_1401b19a0(void* bundle);                                      // bundle destructor
void sub_1400057b0(void* ctrl);                                        // _Sp_counted_base::_M_release
[[noreturn]] void sub_140b99a80(const char* what);                     // std::__throw_out_of_range
void sub_14025f850();
void sub_14025f8a0();
void sub_1402625a0();
void sub_140263150();
void sub_140268cb0();
}

namespace gt::world {
namespace {

using FnManager = void (*)(void* dst, void* src, int op);

// libstdc++ std::function<...> layout (32 bytes).
struct FnSlot {
    std::uint64_t storage[2];
    FnManager manager;
    void* invoker;
};
static_assert(sizeof(FnSlot) == 0x20);

struct RbNode {
    std::int32_t color;
    std::uint32_t pad_4;
    RbNode* parent;
    RbNode* left;
    RbNode* right;
    std::int32_t key;  // +0x20
    std::uint32_t pad_24;
    void* value;       // +0x28
};
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(offsetof(RbNode, right) == 0x18);
static_assert(offsetof(RbNode, key) == 0x20);
static_assert(offsetof(RbNode, value) == 0x28);

// Bundle at [rsp+0x90] passed to 0x1407965b0 (0xf0 bytes).
struct CallbackBundle {
    FnSlot fn_00;
    FnSlot fn_20;
    std::uint64_t map_compare_40;  // empty comparator, not written
    std::int32_t map_color_48;
    std::uint32_t pad_4c;
    RbNode* map_root_50;
    void* map_left_58;
    void* map_right_60;
    std::uint64_t map_count_68;
    FnSlot fn_70;
    FnSlot fn_90;
    FnSlot fn_b0;
    FnSlot fn_d0;
};
static_assert(offsetof(CallbackBundle, map_color_48) == 0x48);
static_assert(offsetof(CallbackBundle, map_root_50) == 0x50);
static_assert(offsetof(CallbackBundle, map_count_68) == 0x68);
static_assert(offsetof(CallbackBundle, fn_70) == 0x70);
static_assert(offsetof(CallbackBundle, fn_d0) == 0xd0);
static_assert(sizeof(CallbackBundle) == 0xf0);

inline void DestroyFn(FnSlot& f) {
    if (f.manager != nullptr) f.manager(&f, &f, 3);
}

inline std::uint32_t FloatBits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}
inline float BitsFloat(std::uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

// Exception path of the original (landing pad at 0x1401b7ba0): destroy the
// bundle through 0x1401b19a0, then release the shared_ptr copy.
struct UnwindGuard {
    CallbackBundle* bundle;
    void* ctrl;
    bool armed;
    ~UnwindGuard() {
        if (armed) {
            sub_1401b19a0(bundle);
            if (ctrl != nullptr) sub_1400057b0(ctrl);
        }
    }
};

}  // namespace

void sub_1401b7700(std::uint8_t* self, std::uint8_t* source, std::uint8_t* record) {
    // std::map<int, T*>::at(record->+0x20)
    RbNode* node = GB_FIELD(RbNode*, self, 0x1b20);
    if (node != nullptr) {
        RbNode* header = reinterpret_cast<RbNode*>(self + 0x1b18);
        RbNode* found = header;
        const std::int32_t key = GB_FIELD(std::int32_t, record, 0x20);
        do {
            RbNode* l = node->left;
            RbNode* r = node->right;
            if (key <= node->key) {
                found = node;
                node = l;
                if (l == nullptr) break;
            } else {
                node = r;
                if (r == nullptr) break;
            }
        } while (true);
        if (header != found && !(key < found->key)) {
            std::uint8_t* target = static_cast<std::uint8_t*>(found->value);
            std::uint8_t* ctrl = GB_FIELD(std::uint8_t*, target, 0x12c0);
            std::uint8_t* fields = GB_FIELD(std::uint8_t*, target, 0x12b8);
            if (ctrl != nullptr) {
                if (__atomic_fetch_add(reinterpret_cast<std::int32_t*>(ctrl + 8), 1, __ATOMIC_ACQ_REL) ==
                    0x7fffffff)
                    __builtin_trap();
            }
            if (GB_FIELD(std::uint8_t, record, 0x78) != 0) {
                std::uint32_t v2c = GB_FIELD(std::uint32_t, record, 0x2c);
                sub_14073e880(fields + 4, GB_FIELD(std::uint32_t, record, 0x28));
                sub_14073e880(fields + 8, v2c);
                if (GB_FIELD(std::uint8_t, record, 0x78) != 0) {
                    fields[0x85] = record[0x2c8];
                    fields[0xb8] = record[0x2c9];
                    const float half = GB_G(float, 0x140beaa54);
                    float base = GB_FIELD(float, record, 0xd0);
                    float v = BitsFloat(sub_14078f240(fields, 0xc8));
                    sub_14073e880(fields + 0xbc, FloatBits(half * v + base));
                    sub_14078f310(fields, 0xc4, FloatBits(v + base));
                    base = GB_FIELD(float, record, 0xd4);
                    v = BitsFloat(sub_14078f240(fields, 0xd8));
                    sub_14073e880(fields + 0xcc, FloatBits(half * v + base));
                    sub_14078f310(fields, 0xd4, FloatBits(v + base));
                }
            }

            // Captures of the second callback: {source->+0x38, source+0x68}.
            void* capture[2];
            capture[0] = GB_FIELD(void*, source, 0x38);
            capture[1] = source + 0x68;

            CallbackBundle b;
            b.fn_00 = FnSlot{{0, 0}, nullptr, nullptr};
            b.fn_20.storage[0] = reinterpret_cast<std::uint64_t>(&capture[0]);
            b.fn_20.storage[1] = 0;
            b.fn_20.manager = GB_G(FnManager, 0x140beab20);
            b.fn_20.invoker = reinterpret_cast<void*>(&sub_14025f850);
            b.map_color_48 = 0;
            b.map_root_50 = nullptr;
            b.map_left_58 = &b.map_color_48;
            b.map_right_60 = &b.map_color_48;
            b.map_count_68 = 0;
            b.fn_70 = FnSlot{{0, 0}, GB_G(FnManager, 0x140beab30), reinterpret_cast<void*>(&sub_140268cb0)};
            b.fn_90 = FnSlot{{0, 0}, GB_G(FnManager, 0x140beab38), reinterpret_cast<void*>(&sub_1402625a0)};
            b.fn_b0 = FnSlot{{reinterpret_cast<std::uint64_t>(self), 0}, GB_G(FnManager, 0x140beab40),
                             reinterpret_cast<void*>(&sub_140263150)};
            b.fn_d0 = FnSlot{{0, 0}, GB_G(FnManager, 0x140beab28), reinterpret_cast<void*>(&sub_14025f8a0)};

            UnwindGuard guard{&b, ctrl, true};
            sub_1407965b0(target, &b);
            guard.armed = false;

            DestroyFn(b.fn_d0);
            DestroyFn(b.fn_b0);
            DestroyFn(b.fn_90);
            DestroyFn(b.fn_70);
            for (RbNode* n = b.map_root_50; n != nullptr;) {
                sub_140242c00(n->right);
                RbNode* next = n->left;
                sub_140af1ff0(n, 0x40);
                n = next;
            }
            DestroyFn(b.fn_20);
            DestroyFn(b.fn_00);
            if (ctrl != nullptr) sub_1400057b0(ctrl);
            return;
        }
    }
    sub_140b99a80(GB_GP(const char, 0x140bea360));
}

}  // namespace gt::world

GB_HOOK(0x1401b7700, gt::world::sub_1401b7700)
