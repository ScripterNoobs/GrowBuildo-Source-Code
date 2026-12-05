// Batch gt-0312 (work/batches.json index 311): 0x14049e950 .. 0x1404aa781.
// Translated from rebuild-asm/text/chunks/14049e950.asm and the ida-full
// Hex-Rays output (hint only; landing pads and exact store order taken from
// the assembly / out/cache/text.dis).
//
//   0x14049fbb0  std::set<std::string>::_M_insert_unique(const string&)
//                (node 0x40 = rb header 0x20 + string; try/catch around the
//                key copy deletes the node and rethrows)
//   0x14049fd00  default constructor of a 0x220-byte text/progress widget
//                settings record ("text", "small", "left", "stretch",
//                "Finishing...", "Ready")
//   0x14049ff60  copy constructor of the same record
//   0x1404a0350  shared ownership factory: 0x18-byte counted block (vtable
//                0x140c65428) + 0x2e0-byte object with a std::deque (map 8,
//                node 0x1e0); out1 = control block, out2 = &block->ptr
//   0x1404a0c30  same pattern: block vtable 0x140c653f0, 0x148-byte object
//                with five rb-trees and an inner counted block (0x140c653b8)
//   0x1404a7190  builds VariantList(Variant(Vector2(0,0))) and calls
//                sub_1405ec2b0(entity, "OnRender", vlist, "pos2d"), then
//                sub_1405e3160()
#include <cstddef>
// 0x1404a7190 copies the uninitialised m_pVoid / m_var tail of a Variant
// exactly like the original; silence the intended warning.
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_311_types.hpp"

using gt::world::b311::Cleanup;
using gt::world::b311::F;
using gt::world::b311::InsertResult;
using gt::world::b311::ProtonVariantRaw;
using gt::world::b311::RawString;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t n);                                     // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t n);                             // operator delete(void*, size_t)
void sub_1400883a0(void* str, const char* s, std::uint64_t n);            // basic_string::_M_construct<true>
void sub_140acf650(void* str);                                            // basic_string::_M_dispose
void sub_140ad2440(void* dst, const void* src);                           // basic_string::_M_assign
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void sub_1400057b0(void* ctrl);                                           // _Sp_counted_base::_M_release
int sub_1409e1468(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");    // CRT import thunk
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");        // CRT import thunk

// original code
void sub_14016dbe0(void* out_pos, void* tree, const char* key, std::uint64_t len);  // _M_get_insert_unique_pos
void sub_14067e6e0(void* root);   // _Rb_tree::_M_erase (map at obj+0xa8)
void sub_14067e3a0(void* root);   // _Rb_tree::_M_erase (map at obj+0x78)
void sub_14067e270(void* root);   // _Rb_tree::_M_erase (map at obj+0x20)
void sub_140b81b90(void* p);      // destructor of the member at obj+0xf0 (0x1404a0c30 object)
void sub_1406c2670(void* root);   // _Rb_tree::_M_erase
void sub_1406bedb0(void* root);   // _Rb_tree::_M_erase
void sub_1406bfc80(void* root);   // _Rb_tree::_M_erase
void sub_1406c01b0(void* root);   // _Rb_tree::_M_erase
void sub_1406c2580(void* root);   // _Rb_tree::_M_erase
void sub_140622750(void* variant);                    // Variant::~Variant
void sub_140088ca0(void* sig_impl, void* variant);    // boost::signal<void(Variant*)>::operator()
void sub_1405ec2b0(void* entity, RawString* func_name, void* vlist, RawString* var_name);
void sub_1405e3160();
}

namespace gt::world {

namespace {

inline std::uint8_t* U8(void* p) { return static_cast<std::uint8_t*>(p); }

// Inline std::string default init (SSO, empty).
inline void StrInitEmpty(void* s) {
    F<void*>(s, 0x0) = U8(s) + 0x10;
    F<std::uint64_t>(s, 0x8) = 0;
    F<std::uint8_t>(s, 0x10) = 0;
}

// Inline normal-path ~basic_string.
inline void StrDestroyInline(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

}  // namespace

// 0x14049fbb0: std::set<std::string>::_M_insert_unique(const std::string&).
InsertResult* StringSet_InsertUnique(InsertResult* out, void* tree, const RawString* key) {
    const std::uint64_t len = key->n;   // r12
    const char* ptr = key->p;           // r13
    struct {
        void* x;
        void* p;
    } pos;
    sub_14016dbe0(&pos, tree, ptr, len);
    void* parent = pos.p;  // rbp
    if (parent == nullptr) {
        out->node = pos.x;
        out->ok = 0;
        return out;
    }
    bool left;
    if (pos.x != nullptr) {
        left = true;
    } else if (parent == U8(tree) + 0x8) {
        left = true;
    } else {
        const std::uint64_t plen = F<std::uint64_t>(parent, 0x28);
        const std::uint64_t n = len > plen ? plen : len;
        int c = 0;
        bool decided = false;
        if (n != 0) {
            c = sub_1409e1468(ptr, F<const char*>(parent, 0x20), n);
            if (c != 0) decided = true;
        }
        if (decided) {
            left = c < 0;
        } else {
            const std::int64_t d = static_cast<std::int64_t>(len - plen);
            if (d > 0x7fffffffLL)
                left = false;
            else if (d < -0x80000000LL)
                left = true;
            else
                left = static_cast<std::int32_t>(d) < 0;
        }
    }
    void* node = sub_140af2030(0x40);
    F<void*>(node, 0x20) = U8(node) + 0x30;
    try {
        sub_1400883a0(U8(node) + 0x20, ptr, len);
    } catch (...) {
        sub_140af1ff0(node, 0x40);
        throw;
    }
    sub_140aecde0(left, node, parent, U8(tree) + 0x8);
    F<std::uint64_t>(tree, 0x28) += 1;
    out->node = node;
    out->ok = 1;
    return out;
}

// 0x14049fd00: default constructor (0x220-byte settings record).
void TextWidgetSettings_Construct(void* self) {
    const double one = GB_G(double, 0x140c654b0);
    std::uint8_t z16[16] = {};
    __builtin_memcpy(U8(self) + 0x88, z16, 16);
    F<void*>(self, 0x0) = U8(self) + 0x10;
    F<void*>(self, 0x20) = U8(self) + 0x30;
    F<void*>(self, 0x40) = U8(self) + 0x50;
    F<void*>(self, 0x60) = U8(self) + 0x70;
    F<std::uint64_t>(self, 0xa8) = 0xffffffffull;
    F<void*>(self, 0xd0) = U8(self) + 0xe0;
    F<void*>(self, 0x108) = U8(self) + 0x118;
    F<std::uint32_t>(self, 0x10) = 0x74786574u;  // "text"
    F<std::uint8_t>(self, 0x14) = 0;
    F<std::uint64_t>(self, 0x8) = 4;
    F<std::uint8_t>(self, 0x30) = 0;
    F<std::uint64_t>(self, 0x28) = 0;
    F<std::uint32_t>(self, 0x50) = 0x6c616d73u;  // "smal"
    F<std::uint8_t>(self, 0x54) = 0x6c;          // "l"
    F<std::uint8_t>(self, 0x55) = 0;
    F<std::uint64_t>(self, 0x48) = 5;
    F<std::uint32_t>(self, 0x70) = 0x7466656cu;  // "left"
    F<std::uint8_t>(self, 0x74) = 0;
    F<std::uint64_t>(self, 0x68) = 4;
    F<std::uint32_t>(self, 0x80) = 0;
    F<std::uint64_t>(self, 0xb0) = 0;
    F<std::uint32_t>(self, 0xb8) = 0;
    F<std::uint64_t>(self, 0xc0) = 0;
    F<std::uint32_t>(self, 0xc8) = 0;
    F<std::uint8_t>(self, 0xe0) = 0;
    F<std::uint64_t>(self, 0xd8) = 0;
    F<std::uint32_t>(self, 0xf0) = 0;
    F<std::uint32_t>(self, 0xf8) = 0x10000;
    F<std::uint64_t>(self, 0xfc) = 0;
    F<double>(self, 0x98) = one;
    F<double>(self, 0xa0) = one;
    F<std::uint8_t>(self, 0x118) = 0;
    F<void*>(self, 0x130) = U8(self) + 0x140;
    F<void*>(self, 0x160) = U8(self) + 0x170;
    __builtin_memcpy(U8(self) + 0x150, z16, 16);
    __builtin_memcpy(U8(self) + 0x1a8, z16, 16);
    __builtin_memcpy(U8(self) + 0x1b8, z16, 16);
    __builtin_memcpy(U8(self) + 0x1e0, z16, 16);
    F<void*>(self, 0x180) = U8(self) + 0x190;
    F<std::uint32_t>(self, 0x140) = 0x65727473u;  // "stre"
    F<std::uint64_t>(self, 0x110) = 0;
    F<std::uint64_t>(self, 0x128) = 0;
    F<std::uint32_t>(self, 0x143) = 0x68637465u;  // "etch"
    F<std::uint8_t>(self, 0x147) = 0;
    F<std::uint64_t>(self, 0x138) = 7;
    F<std::uint64_t>(self, 0x170) = 0x6e696873696e6946ull;  // "Finishin"
    F<std::uint32_t>(self, 0x178) = 0x2e2e2e67u;            // "g..."
    F<std::uint8_t>(self, 0x17c) = 0;
    F<std::uint64_t>(self, 0x168) = 0xc;
    F<std::uint32_t>(self, 0x190) = 0x64616552u;  // "Read"
    F<std::uint8_t>(self, 0x194) = 0x79;          // "y"
    F<std::uint8_t>(self, 0x195) = 0;
    F<std::uint64_t>(self, 0x188) = 5;
    F<std::uint64_t>(self, 0x1a0) = 0;
    F<std::uint64_t>(self, 0x1c8) = 0;
    F<std::uint64_t>(self, 0x1d0) = 0;
    F<std::uint32_t>(self, 0x1d8) = 0;
    F<std::uint8_t>(self, 0x1f0) = 0;
    F<std::uint64_t>(self, 0x1f4) = 0x8bb9cbff132b32ffull;
    F<std::uint64_t>(self, 0x210) = 0;
    F<std::uint32_t>(self, 0x218) = 0;
    __builtin_memcpy(U8(self) + 0x200, GB_GP(const std::uint8_t, 0x140c654c0), 16);
}

// 0x14049ff60: copy constructor of the 0x220-byte record.
void TextWidgetSettings_CopyConstruct(void* self, const void* other) {
    auto copy_str = [&](std::uint64_t off) {
        F<void*>(self, off) = U8(self) + off + 0x10;
        sub_1400883a0(U8(self) + off, F<const char*>(other, off), F<std::uint64_t>(other, off + 8));
    };
    auto dispose = [&](std::uint64_t off) { sub_140acf650(U8(self) + off); };

    copy_str(0x0);
    Cleanup g00([&] { dispose(0x0); });
    copy_str(0x20);
    Cleanup g20([&] { dispose(0x20); });
    copy_str(0x40);
    Cleanup g40([&] { dispose(0x40); });
    copy_str(0x60);
    Cleanup g60([&] { dispose(0x60); });

    F<std::uint32_t>(self, 0x80) = F<std::uint32_t>(other, 0x80);
    __builtin_memcpy(U8(self) + 0x98, U8(const_cast<void*>(other)) + 0x98, 16);
    F<std::uint64_t>(self, 0xa8) = F<std::uint64_t>(other, 0xa8);
    __builtin_memcpy(U8(self) + 0x88, U8(const_cast<void*>(other)) + 0x88, 16);
    F<std::uint32_t>(self, 0xb8) = F<std::uint32_t>(other, 0xb8);
    F<std::uint64_t>(self, 0xb0) = F<std::uint64_t>(other, 0xb0);  // movsd (bit copy)
    F<std::uint64_t>(self, 0xc0) = F<std::uint64_t>(other, 0xc0);
    F<std::uint32_t>(self, 0xc8) = F<std::uint32_t>(other, 0xc8);
    copy_str(0xd0);
    Cleanup gd0([&] { dispose(0xd0); });

    F<std::uint32_t>(self, 0xf0) = F<std::uint32_t>(other, 0xf0);
    F<std::uint32_t>(self, 0xf8) = F<std::uint32_t>(other, 0xf8);
    F<std::uint64_t>(self, 0xfc) = F<std::uint64_t>(other, 0xfc);
    copy_str(0x108);
    Cleanup g108([&] { dispose(0x108); });

    F<std::uint64_t>(self, 0x128) = F<std::uint64_t>(other, 0x128);
    copy_str(0x130);
    Cleanup g130([&] { dispose(0x130); });

    __builtin_memcpy(U8(self) + 0x150, U8(const_cast<void*>(other)) + 0x150, 16);
    copy_str(0x160);
    Cleanup g160([&] { dispose(0x160); });
    copy_str(0x180);
    Cleanup g180([&] { dispose(0x180); });

    F<std::uint64_t>(self, 0x1a0) = F<std::uint64_t>(other, 0x1a0);
    F<std::uint64_t>(self, 0x1a8) = F<std::uint64_t>(other, 0x1a8);
    void* ctrl = F<void*>(other, 0x1b0);
    F<void*>(self, 0x1b0) = ctrl;
    if (ctrl != nullptr) {
        // _Sp_counted_base::_M_add_ref_copy (overflow check traps, ud2)
        if (__atomic_fetch_add(&F<std::int32_t>(ctrl, 0x8), 1, __ATOMIC_ACQ_REL) == 0x7fffffff)
            __builtin_trap();
    }
    Cleanup gsp([&] {
        void* c = F<void*>(self, 0x1b0);
        if (c != nullptr) sub_1400057b0(c);
    });

    // std::vector<uint8_t> copy at +0x1b8
    std::uint64_t n = static_cast<std::uint64_t>(F<std::uint8_t*>(other, 0x1c0) - F<std::uint8_t*>(other, 0x1b8));
    F<std::uint64_t>(self, 0x1c8) = 0;
    F<std::uint64_t>(self, 0x1b8) = 0;
    F<std::uint64_t>(self, 0x1c0) = 0;
    std::uint8_t* p = nullptr;
    if (n != 0) p = static_cast<std::uint8_t*>(sub_140af2030(n));
    F<std::uint8_t*>(self, 0x1b8) = p;
    F<std::uint8_t*>(self, 0x1c0) = p;
    F<std::uint8_t*>(self, 0x1c8) = p + n;
    const std::uint8_t* sb = F<std::uint8_t*>(other, 0x1b8);
    std::int64_t cnt = F<std::uint8_t*>(other, 0x1c0) - sb;
    if (cnt > 0) p = static_cast<std::uint8_t*>(sub_1409e1470(p, sb, static_cast<std::uint64_t>(cnt))) + cnt;
    F<std::uint8_t*>(self, 0x1c0) = p;

    gsp.armed = false;
    g180.armed = false;
    g160.armed = false;
    g130.armed = false;
    g108.armed = false;
    gd0.armed = false;
    g60.armed = false;
    g40.armed = false;
    g20.armed = false;
    g00.armed = false;

    __builtin_memcpy(U8(self) + 0x1e0, U8(const_cast<void*>(other)) + 0x1e0, 16);
    F<std::uint64_t>(self, 0x1d0) = F<std::uint64_t>(other, 0x1d0);
    __builtin_memcpy(U8(self) + 0x1f0, U8(const_cast<void*>(other)) + 0x1f0, 16);
    F<std::uint32_t>(self, 0x1d8) = F<std::uint32_t>(other, 0x1d8);
    __builtin_memcpy(U8(self) + 0x200, U8(const_cast<void*>(other)) + 0x200, 16);
    __builtin_memcpy(U8(self) + 0x210, U8(const_cast<void*>(other)) + 0x210, 16);
}

// 0x1404a0350: allocate counted block + 0x2e0-byte object.
void SharedObject2e0_Create(void** out_ctrl, void** out_ptr_slot) {
    void* ctrl = sub_140af2030(0x18);
    F<std::uint64_t>(ctrl, 0x8) = 0x100000001ull;
    F<void*>(ctrl, 0x0) = GB_GP(void, 0x140c65428);
    F<void*>(ctrl, 0x10) = nullptr;
    // Landing pad 0x1404a06ab: if ctrl->ptr is set, the full object
    // destructor runs first; ctrl->ptr is only assigned after the last call
    // that can throw, so only the block is freed here.
    Cleanup gctrl([&] { sub_140af1ff0(ctrl, 0x18); });

    std::uint8_t* o = static_cast<std::uint8_t*>(sub_140af2030(0x2e0));
    std::uint8_t z16[16] = {};
    F<std::uint32_t>(o, 0x28) = 0;
    __builtin_memcpy(o + 0x0, z16, 16);
    __builtin_memcpy(o + 0x10, z16, 16);
    F<std::uint64_t>(o, 0x30) = 0;
    F<void*>(o, 0x38) = o + 0x28;
    F<void*>(o, 0x40) = o + 0x28;
    F<void*>(o, 0x90) = o + 0x80;
    F<void*>(o, 0x98) = o + 0x80;
    F<std::uint8_t>(o, 0x58) = 0;
    F<std::uint64_t>(o, 0x70) = 0x80;
    F<std::uint32_t>(o, 0x80) = 0;
    F<std::uint64_t>(o, 0x88) = 0;
    F<std::uint64_t>(o, 0xa0) = 0;
    F<std::uint32_t>(o, 0xb0) = 0;
    F<std::uint64_t>(o, 0xb8) = 0;
    F<void*>(o, 0xc0) = o + 0xb0;
    F<void*>(o, 0xc8) = o + 0xb0;
    F<std::uint64_t>(o, 0xd0) = 0;
    F<std::uint64_t>(o, 0xd8) = 0;
    F<std::uint64_t>(o, 0xe0) = 8;
    __builtin_memcpy(o + 0x48, z16, 16);
    __builtin_memcpy(o + 0x60, GB_GP(const std::uint8_t, 0x140c654d0), 16);
    __builtin_memcpy(o + 0xe8, z16, 16);
    __builtin_memcpy(o + 0xf8, z16, 16);
    __builtin_memcpy(o + 0x108, z16, 16);
    __builtin_memcpy(o + 0x118, z16, 16);
    // Landing pad 0x1404a0b0e/0x1404a0b11: destroy the members constructed so
    // far, free the object, then the block.
    Cleanup gobj([&] {
        sub_14067e6e0(F<void*>(o, 0xb8));
        sub_14067e3a0(F<void*>(o, 0x88));
        sub_14067e270(F<void*>(o, 0x30));
        if (F<void*>(o, 0x18) != nullptr) sub_1400057b0(F<void*>(o, 0x18));
        if (F<void*>(o, 0x8) != nullptr) sub_1400057b0(F<void*>(o, 0x8));
        sub_140af1ff0(o, 0x2e0);
    });

    // std::deque::_M_initialize_map(0): map of 8, one node of 0x1e0 bytes.
    std::uint8_t* map = static_cast<std::uint8_t*>(sub_140af2030(0x40));
    F<void*>(o, 0xd8) = map;
    std::uint8_t* start_slot = map + 0x18;
    std::uint8_t* nodep;
    try {
        try {
            nodep = static_cast<std::uint8_t*>(sub_140af2030(0x1e0));
        } catch (...) {
            throw;  // _M_create_nodes: nothing created yet
        }
    } catch (...) {
        sub_140af1ff0(F<void*>(o, 0xd8), F<std::uint64_t>(o, 0xe0) * 8);
        F<std::uint64_t>(o, 0xd8) = 0;
        F<std::uint64_t>(o, 0xe0) = 0;
        throw;
    }
    F<void*>(map, 0x18) = nodep;
    F<void*>(o, 0xf0) = nodep;
    F<void*>(o, 0x110) = nodep;
    F<void*>(o, 0xe8) = nodep;
    F<void*>(o, 0x108) = nodep;
    F<void*>(o, 0x140) = o + 0x130;
    F<void*>(o, 0x148) = o + 0x130;
    __builtin_memcpy(o + 0x160, z16, 16);
    F<std::uint64_t>(o, 0x1b8) = GB_G(std::uint64_t, 0x140c654b0);
    F<void*>(o, 0x1f0) = o + 0x200;
    __builtin_memcpy(o + 0x180, z16, 16);
    __builtin_memcpy(o + 0x1a8, z16, 16);
    __builtin_memcpy(o + 0x1c8, z16, 16);
    __builtin_memcpy(o + 0x1d8, z16, 16);
    F<void*>(o, 0x100) = start_slot;
    F<void*>(o, 0xf8) = nodep + 0x1e0;
    F<void*>(o, 0x120) = start_slot;
    F<void*>(o, 0x118) = nodep + 0x1e0;
    F<std::uint32_t>(o, 0x130) = 0;
    F<std::uint64_t>(o, 0x138) = 0;
    F<std::uint64_t>(o, 0x150) = 0;
    F<std::uint64_t>(o, 0x158) = 0;
    F<std::uint64_t>(o, 0x170) = 0;
    F<std::uint64_t>(o, 0x178) = 0;
    F<std::uint64_t>(o, 0x190) = 0;
    F<std::uint8_t>(o, 0x198) = 0;
    F<std::uint64_t>(o, 0x1a0) = 0;
    F<std::uint8_t>(o, 0x1c0) = 0;
    F<std::uint64_t>(o, 0x1e8) = 0;
    F<std::uint8_t>(o, 0x200) = 0;
    F<std::uint64_t>(o, 0x1f8) = 0;
    F<void*>(o, 0x210) = o + 0x220;
    F<void*>(o, 0x230) = o + 0x240;
    F<void*>(o, 0x278) = o + 0x288;
    F<std::uint8_t>(o, 0x220) = 0;
    F<void*>(ctrl, 0x10) = o;
    F<std::uint64_t>(o, 0x218) = 0;
    F<std::uint8_t>(o, 0x240) = 0;
    F<std::uint64_t>(o, 0x238) = 0;
    F<std::uint16_t>(o, 0x250) = 0;
    F<std::uint64_t>(o, 0x254) = 0;
    F<std::uint64_t>(o, 0x270) = 0;
    F<std::uint8_t>(o, 0x288) = 0;
    F<std::uint64_t>(o, 0x280) = 0;
    F<std::uint64_t>(o, 0x2a8) = 0;
    F<std::uint16_t>(o, 0x2b0) = 0;
    F<std::uint64_t>(o, 0x2d8) = 0;
    gobj.armed = false;
    gctrl.armed = false;
    *out_ctrl = ctrl;
    *out_ptr_slot = static_cast<std::uint8_t*>(ctrl) + 0x10;
    __builtin_memcpy(o + 0x260, z16, 16);
    __builtin_memcpy(o + 0x298, z16, 16);
    F<std::uint64_t>(o, 0x2b8) = 1;
    F<std::uint64_t>(o, 0x2c0) = 1;
    __builtin_memcpy(o + 0x2c8, z16, 16);
}

// 0x1404a0c30: allocate counted block + 0x148-byte object.  Returns the
// inner counted block (left in rax by the original).
void* SharedObject148_Create(void** out_ctrl, void** out_ptr_slot) {
    constexpr std::uint64_t kCounts = 0x100000001ull;
    void* ctrl = sub_140af2030(0x18);
    F<std::uint64_t>(ctrl, 0x8) = kCounts;
    F<void*>(ctrl, 0x0) = GB_GP(void, 0x140c653f0);
    Cleanup gctrl([&] { sub_140af1ff0(ctrl, 0x18); });

    std::uint8_t* o = static_cast<std::uint8_t*>(sub_140af2030(0x148));
    std::uint8_t z16[16] = {};
    F<std::uint32_t>(o, 0x8) = 0;
    F<std::uint64_t>(o, 0x10) = 0;
    F<void*>(o, 0x18) = o + 0x8;
    F<void*>(o, 0x20) = o + 0x8;
    F<void*>(o, 0x48) = o + 0x38;
    F<void*>(o, 0x50) = o + 0x38;
    F<void*>(o, 0x78) = o + 0x68;
    F<void*>(o, 0x80) = o + 0x68;
    F<void*>(o, 0xa8) = o + 0x98;
    F<void*>(o, 0xb0) = o + 0x98;
    F<std::uint64_t>(o, 0x28) = 0;
    F<std::uint32_t>(o, 0x38) = 0;
    F<std::uint64_t>(o, 0x40) = 0;
    F<std::uint64_t>(o, 0x58) = 0;
    F<std::uint32_t>(o, 0x68) = 0;
    F<std::uint64_t>(o, 0x70) = 0;
    F<std::uint64_t>(o, 0x88) = 0;
    F<std::uint32_t>(o, 0x98) = 0;
    F<std::uint64_t>(o, 0xa0) = 0;
    F<std::uint64_t>(o, 0xb8) = 0;
    F<std::uint32_t>(o, 0xc8) = 0;
    F<std::uint64_t>(o, 0xd0) = 0;
    F<void*>(o, 0xd8) = o + 0xc8;
    F<void*>(o, 0xe0) = o + 0xc8;
    F<std::uint64_t>(o, 0xe8) = 0;
    F<std::uint64_t>(o, 0xf0) = 0;
    __builtin_memcpy(o + 0xf8, z16, 16);
    __builtin_memcpy(o + 0x108, z16, 16);
    // Landing pad: destroy members, free object (0x148), then the block.
    Cleanup gobj([&] {
        sub_140b81b90(o + 0xf0);
        sub_1406c2670(F<void*>(o, 0xd0));
        sub_1406bedb0(F<void*>(o, 0xa0));
        sub_1406bfc80(F<void*>(o, 0x70));
        sub_1406c01b0(F<void*>(o, 0x40));
        sub_1406c2580(F<void*>(o, 0x10));
        sub_140af1ff0(o, 0x148);
    });

    void* inner = sub_140af2030(0x18);
    F<std::uint64_t>(inner, 0x8) = kCounts;
    F<void*>(inner, 0x0) = GB_GP(void, 0x140c653b8);
    F<std::uint32_t>(inner, 0x10) = 0;
    F<void*>(o, 0x118) = static_cast<std::uint8_t*>(inner) + 0x10;
    F<void*>(o, 0x120) = inner;
    F<std::uint64_t>(o, 0x138) = 0;
    F<std::uint8_t>(o, 0x140) = 0;
    F<void*>(ctrl, 0x10) = o;
    gobj.armed = false;
    gctrl.armed = false;
    *out_ctrl = ctrl;
    *out_ptr_slot = static_cast<std::uint8_t*>(ctrl) + 0x10;
    __builtin_memcpy(o + 0x128, GB_GP(const std::uint8_t, 0x140c654e0), 16);
    return inner;
}

// 0x1404a7190
void Entity_CallOnRenderPos2d(void* entity) {
    ProtonVariantRaw v;  // Variant(Vector2(0,0)): m_pVoid and m_var[2..3] stay uninitialised
    v.type = 3;
    F<std::uint64_t>(v.var, 0) = 0;
    StrInitEmpty(&v.str);
    v.sig = nullptr;
    Cleanup gv([&] { sub_140622750(&v); });

    ProtonVariantRaw vl[7];
    for (int i = 0; i < 7; ++i) {
        StrInitEmpty(&vl[i].str);
        vl[i].sig = nullptr;
        if (i != 0) vl[i].type = 0;
    }
    vl[0].type = 3;
    vl[0].pVoid = v.pVoid;
    __builtin_memcpy(vl[0].var, v.var, 16);
    Cleanup gvl([&] {
        for (ProtonVariantRaw* p = vl + 7; p != vl;) {
            --p;
            sub_140622750(p);
        }
    });
    sub_140ad2440(&vl[0].str, &v.str);
    if (vl[0].sig != nullptr) sub_140088ca0(F<void*>(vl[0].sig, 0x8), &vl[0]);

    gv.armed = false;
    sub_140622750(&v);

    RawString pos2d;
    pos2d.p = pos2d.buf;
    __builtin_memcpy(pos2d.buf, "pos2d", 6);
    pos2d.n = 5;
    Cleanup gs1([&] { sub_140acf650(&pos2d); });
    RawString onrender;
    onrender.p = onrender.buf;
    __builtin_memcpy(onrender.buf, "OnRender", 9);
    onrender.n = 8;
    Cleanup gs2([&] { sub_140acf650(&onrender); });

    sub_1405ec2b0(entity, &onrender, vl, &pos2d);

    gs2.armed = false;
    StrDestroyInline(&onrender);
    gs1.armed = false;
    StrDestroyInline(&pos2d);

    sub_1405e3160();

    gvl.armed = false;
    for (ProtonVariantRaw* p = vl + 7; p != vl;) {
        --p;
        sub_140622750(p);
    }
}

}  // namespace gt::world

GB_HOOK(0x14049fbb0, gt::world::StringSet_InsertUnique)
GB_HOOK(0x14049fd00, gt::world::TextWidgetSettings_Construct)
GB_HOOK(0x14049ff60, gt::world::TextWidgetSettings_CopyConstruct)
GB_HOOK(0x1404a0350, gt::world::SharedObject2e0_Create)
GB_HOOK(0x1404a0c30, gt::world::SharedObject148_Create)
GB_HOOK(0x1404a7190, gt::world::Entity_CallOnRenderPos2d)
