// Batch gt-0125 (avatar / players / pets, ENet weak, world weak attribution).
// Translated from text/chunks/140214b80.asm + ida-full Hex-Rays output, every
// function re-checked against out/cache/text.dis.
//
// Objects are opaque here (no owning types header yet), fields are reached
// with GB_FIELD at the observed offsets.
//  * std::function (GCC layout, 0x20 bytes): +0x00 16 bytes functor storage,
//    +0x10 _M_manager(dst, src, op), +0x18 _M_invoker; op 2 == clone,
//    op 3 == destroy.
//  * std::map header (_Rb_tree): +0x00 color, +0x08 root, +0x10 leftmost,
//    +0x18 rightmost, +0x20 count; node +0x10 left, +0x18 right, +0x20 key.
//  * Owner object: std::map<int, Avatar*> at +0x1b18 (nodes: value ptr
//    +0x28), std::map<int, T> at +0x1ae8 (8-byte value read at node +0x94).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                          // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                  // __cxa_allocate_exception
void sub_140af2410(void* e);                                              // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);           // __cxa_throw
[[noreturn]] void sub_140b99a80(const char* what);                        // std::__throw_out_of_range
void sub_140abd5c0(void* e, const char* what);                            // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* e);                                              // std::runtime_error::~runtime_error
void sub_140aa9330(void* e, const char* what);                            // exception ctor (const char*)
void sub_140aa9490(void* e);                                              // matching exception dtor
char* sub_140ad2550(void* str, std::uint64_t* capacity, std::uint64_t old_capacity);  // basic_string::_M_create
void sub_140acf650(void* str);                                            // basic_string::_M_dispose


// original code
void sub_14035e6a0(void* out_fns13, void* owner);       // builds a 13 x std::function pack (0x1a0 bytes)
void sub_1401b1b70(void* fns13);                        // destroys that pack
void* sub_1407b0fb0(void* a, void* b);
void* sub_1407a1710(void* a, int id, void* fns13);
std::uint64_t sub_14035db60(void* owner, void* r);
void sub_140253260(void* node);
void sub_140245420(void* node);
void sub_1402455d0(void* node);
void sub_14009c910(void* node);
void sub_140242c00(void* node);
void* sub_140252f10(void* map, void* hint, void* key_tuple);  // _Rb_tree::_M_emplace_hint_unique (specialised)
std::uint64_t sub_140373f80(void* dst, void* src, int op);
std::uint64_t sub_14027df60(void* dst, void* src, int op);
std::uint64_t sub_14027df90(void* dst, void* src, int op);
std::uint64_t sub_14027dfc0(void* dst, void* src, int op);
void sub_140286000();
void sub_1402809e0();
void sub_1402811d0();
std::uint64_t sub_1407965b0(void* target, void* desc);
void sub_1401b19a0(void* desc);                         // destroys the 0xf0-byte descriptor built in 0x1402197b0
void* sub_140193e00(void* self, void* path, int a, int b);
void* sub_1401943f0(void* self, void* path);
void sub_140305160(const char* fmt, const char* arg);
}

namespace gt::avatar {
namespace {

using Manager = std::uint64_t (*)(void* dst, void* src, int op);

struct Fn {
    std::uint64_t store[2];
    Manager mgr;
    void* inv;
};
static_assert(sizeof(Fn) == 0x20);

inline std::uintptr_t Addr(const void* p) { return reinterpret_cast<std::uintptr_t>(p); }
inline char* At(void* p, std::uintptr_t off) { return reinterpret_cast<char*>(Addr(p) + off); }

// Destroy the std::function at obj+off; returns the manager's rax (0 when empty).
inline std::uint64_t DestroyFn(void* obj, std::uintptr_t off) {
    Manager m = GB_FIELD(Manager, obj, off + 0x10);
    if (m != nullptr) {
        void* f = At(obj, off);
        return m(f, f, 3);
    }
    return 0;
}

// _Rb_tree::_M_erase with the right-subtree helper and node delete inlined.
inline void EraseNodes(void* x, void (*erase_right)(void*), std::uint64_t node_size) {
    while (x != nullptr) {
        erase_right(GB_FIELD(void*, x, 0x18));
        void* y = x;
        x = GB_FIELD(void*, x, 0x10);
        sub_140af1ff0(y, node_size);
    }
}

// std::map<int, ...>::lower_bound(key) on the header at hdr (root at +0x08).
inline char* LowerBoundInt(char* hdr, std::int32_t key) {
    char* x = GB_FIELD(char*, hdr, 0x08);
    char* y = hdr;
    while (x != nullptr) {
        if (key <= GB_FIELD(std::int32_t, x, 0x20)) {
            y = x;
            x = GB_FIELD(char*, x, 0x10);
        } else {
            x = GB_FIELD(char*, x, 0x18);
        }
    }
    return y;
}

// Releases an allocated exception if its constructor throws (cleanup pad).
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// Destroys the 13-function pack on unwinding only (normal path destroys inline).
struct Fns13Guard {
    void* p;
    ~Fns13Guard() {
        if (p != nullptr) sub_1401b1b70(p);
    }
};

// Shared body of 0x140219540 / 0x14021a8b0 / 0x14021e990 (identical code,
// not folded by the linker).
std::uint64_t PackedResourceCall(void** cap) {
    Fn fns[13];
    sub_14035e6a0(fns, GB_FIELD(void*, *cap, 0x1900));
    Fns13Guard guard{fns};
    char* owner = GB_FIELD(char*, *cap, 0x1900);
    if (GB_FIELD(char*, owner, 0x128) != GB_FIELD(char*, GB_FIELD(char*, owner, 0x120), 0x8)) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            // "avatar resource metadata owner replaced"
            sub_140abd5c0(e, GB_GP(const char, 0x140bf3ed8));
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
    }
    void* r = sub_1407b0fb0(owner + 0x218, owner + 0x240);
    void* r2 = sub_1407a1710(r, 0x148e, fns);
    std::uint64_t result = sub_14035db60(owner, r2);
    guard.p = nullptr;
    for (int i = 12; i >= 0; --i) {
        if (fns[i].mgr != nullptr) fns[i].mgr(&fns[i], &fns[i], 3);
    }
    return result;
}

// Local string in the original's inline layout (SSO buffer at +0x10).
struct LStr {
    char* p;
    std::uint64_t len;
    std::uint64_t cap_or_buf[2];
};

// Destroys the string on unwinding only.
struct LStrGuard {
    LStr* s;
    ~LStrGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

// Inline construction of a string from a literal longer than 15 chars.
inline void LStrFromLong(LStr* s, const char* lit, std::uint64_t n) {
    std::uint64_t cap = n;
    s->p = reinterpret_cast<char*>(s->cap_or_buf);
    char* d = sub_140ad2550(s, &cap, 0);
    s->p = d;
    s->cap_or_buf[0] = cap;
    std::memcpy(d, lit, n);
    std::uint64_t l = cap;
    s->p[l] = 0;
    s->len = l;
}

// Inline disposal (normal path).
inline void LStrDispose(LStr* s) {
    if (s->p != reinterpret_cast<char*>(s->cap_or_buf)) sub_140af1ff0(s->p, s->cap_or_buf[0] + 1);
}

}  // namespace

// 0x14021bf20: looks up the avatar with id `key` in the map at +0x1b18 and
// returns two bytes (+0x3c | +0x3d << 8) of its look record (+0x1478 ->
// +0x88 -> +0x238, falling back to the embedded record at +0x8).  0 when absent.
std::uint32_t AvatarLookBytes(void* self, std::int32_t key) {
    char* hdr = At(self, 0x1b18);
    if (GB_FIELD(char*, hdr, 0x08) == nullptr) return 0;
    char* n = LowerBoundInt(hdr, key);
    if (hdr == n || key < GB_FIELD(std::int32_t, n, 0x20)) return 0;
    char* d = GB_FIELD(char*, GB_FIELD(char*, GB_FIELD(char*, n, 0x28), 0x1478), 0x88);
    char* rec = GB_FIELD(char*, d, 0x238);
    std::uint32_t lo;
    if (rec != nullptr) {
        lo = GB_FIELD(std::uint8_t, rec, 0x3c);
    } else {
        rec = d + 0x8;
        lo = GB_FIELD(std::uint8_t, d, 0x44);
    }
    return (static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, rec, 0x3d)) << 8) | lo;
}

// 0x14021c010: returns (hidden result pointer) a copy of the std::string at
// +0xce0 of the optional block at +0x1940, or an empty string.
LStr* CopyStatString(LStr* result, void* self) {
    char* blk = GB_FIELD(char*, self, 0x1940);
    char* buf = reinterpret_cast<char*>(result->cap_or_buf);
    result->p = buf;
    if (blk == nullptr) {
        buf[0] = 0;
        result->len = 0;
        return result;
    }
    std::uint64_t n = GB_FIELD(std::uint64_t, blk, 0xce8);
    const char* src = GB_FIELD(const char*, blk, 0xce0);
    std::uint64_t cap = n;
    char* dst = buf;
    if (n > 0xf) {
        dst = sub_140ad2550(result, &cap, 0);
        std::uint64_t c = cap;
        result->p = dst;
        result->cap_or_buf[0] = c;
        if (c == 0) {
            *dst = *src;
            result->len = cap;
            return result;
        }
        std::uint64_t m = c + 1;
        if (m == 0) {
            result->len = static_cast<std::uint64_t>(-1);
            return result;
        }
        std::memcpy(dst, src, m);
        result->len = cap;
        return result;
    }
    if (n == 0) {
        *dst = *src;
        result->len = cap;
        return result;
    }
    std::memcpy(dst, src, n + 1);
    result->len = cap;
    return result;
}

// 0x14021e820: map at +0x1ae8: .at(key) returning the 8 bytes at node +0x94.
std::uint64_t MapAt1ae8(void* self, std::int32_t key) {
    char* hdr = At(self, 0x1ae8);
    if (GB_FIELD(char*, hdr, 0x08) != nullptr) {
        char* n = LowerBoundInt(hdr, key);
        if (hdr != n && GB_FIELD(std::int32_t, n, 0x20) <= key) return GB_FIELD(std::uint64_t, n, 0x94);
    }
    sub_140b99a80(GB_GP(const char, 0x140bf3de0));  // "map::at"
}

// 0x14021e890: avatar `key` (map +0x1b18) -> +0x1470 -> (+0x1200 or itself):
// the four bytes at +0xe00..+0xe03, returned packed in xmm0.  Throws
// "clothing body-offset owner unavailable" when the avatar is missing.
float AvatarBodyOffsetBytes(void* self, std::int32_t key) {
    char* hdr = At(self, 0x1b18);
    char* n = hdr;
    bool found = false;
    if (GB_FIELD(char*, hdr, 0x08) != nullptr) {
        n = LowerBoundInt(hdr, key);
        found = !(hdr == n || key < GB_FIELD(std::int32_t, n, 0x20));
    }
    if (!found) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            sub_140aa9330(e, GB_GP(const char, 0x140bf4138));
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
    }
    char* a = GB_FIELD(char*, GB_FIELD(char*, n, 0x28), 0x1470);
    char* d = GB_FIELD(char*, a, 0x1200);
    if (d == nullptr) d = a;
    std::uint32_t v = (static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, d, 0xe01)) << 8) |
                      (static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, d, 0xe02)) << 16) |
                      GB_FIELD(std::uint8_t, d, 0xe00) |
                      (static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, d, 0xe03)) << 24);
    return __builtin_bit_cast(float, v);
}

std::uint64_t PackedResourceCall_219540(void** cap) { return PackedResourceCall(cap); }
std::uint64_t PackedResourceCall_21a8b0(void** cap) { return PackedResourceCall(cap); }
std::uint64_t PackedResourceCall_21e990(void** cap) { return PackedResourceCall(cap); }

// 0x140219cd0: destroys a pack of 12 std::function (0x180 bytes), last to
// first; returns the last manager's rax (0 when empty).
std::uint64_t DestroyFns12(void* self) {
    for (std::uintptr_t off = 0x160; off != 0; off -= 0x20) DestroyFn(self, off);
    return DestroyFn(self, 0);
}

// 0x140219e30: destructor of an object holding std::functions, 4 maps and a
// 13-function pack at +0x68.
std::uint64_t DestroyResourceHandlers(void* self) {
    DestroyFn(self, 0x508);
    EraseNodes(GB_FIELD(void*, self, 0x4e8), sub_140253260, 0x30);
    for (std::uintptr_t off = 0x4b8; off >= 0x318; off -= 0x20) DestroyFn(self, off);
    EraseNodes(GB_FIELD(void*, self, 0x2f8), sub_140245420, 0x30);
    for (std::uintptr_t off = 0x2c8; off >= 0x268; off -= 0x20) DestroyFn(self, off);
    EraseNodes(GB_FIELD(void*, self, 0x248), sub_1402455d0, 0x30);
    EraseNodes(GB_FIELD(void*, self, 0x218), sub_14009c910, 0x30);
    sub_1401b1b70(At(self, 0x68));
    DestroyFn(self, 0x48);
    DestroyFn(self, 0x28);
    return DestroyFn(self, 0x8);
}

namespace {
// Descriptor passed to 0x1407965b0 (0xf0 bytes at rsp+0x50 in the original).
struct ResourceDesc {
    Fn a;                     // +0x00
    Fn b;                     // +0x20
    std::uint64_t map_cmp;    // +0x40  std::map<const void*, {u8, 16 bytes}>
    std::int32_t map_color;   // +0x48
    std::int32_t map_pad;
    void* map_root;           // +0x50
    void* map_left;           // +0x58
    void* map_right;          // +0x60
    std::uint64_t map_count;  // +0x68
    Fn c;                     // +0x70
    Fn d;                     // +0x90
    Fn e;                     // +0xb0
    Fn f;                     // +0xd0
};
static_assert(sizeof(ResourceDesc) == 0xf0);
static_assert(offsetof(ResourceDesc, map_color) == 0x48);
static_assert(offsetof(ResourceDesc, c) == 0x70);

struct DescGuard {
    ResourceDesc* d;
    ~DescGuard() {
        if (d != nullptr) sub_1401b19a0(d);
    }
};
struct FnGuard {
    Fn* f;
    ~FnGuard() {
        if (f != nullptr && f->mgr != nullptr) f->mgr(f, f, 3);
    }
};

// fn = std::function(lambda with storage s0/s1) via swap with a temporary.
inline void AssignLambda(Fn* fn, std::uint64_t s0, Manager mgr, void* inv) {
    Fn tmp;
    tmp.store[0] = fn->store[0];
    tmp.store[1] = fn->store[1];
    fn->store[0] = s0;
    fn->store[1] = 0;
    tmp.mgr = fn->mgr;
    tmp.inv = fn->inv;
    fn->mgr = mgr;
    fn->inv = inv;
    if (tmp.mgr != nullptr) tmp.mgr(&tmp, &tmp, 3);
}
}  // namespace

// 0x1402197b0: lambda body; cap[0] -> ptr -> (+4,+8) copied to cap[1]+0x28/+0x2c,
// builds a descriptor (copy of cap[2]'s std::function at +0x80, a map from
// the 0xf8-byte records of cap[3]'s vector at +0x68 to {u8, 16 bytes}, three
// lambdas) and passes it to 0x1407965b0(cap[5], &desc).
std::uint64_t BuildResourceDesc(void** cap) {
    char* p = *reinterpret_cast<char**>(cap[0]);
    std::int32_t v8 = GB_FIELD(std::int32_t, p, 0x8);
    std::int32_t v4 = GB_FIELD(std::int32_t, p, 0x4);
    ResourceDesc desc;
    desc.a = Fn{{0, 0}, nullptr, nullptr};
    GB_FIELD(std::int32_t, cap[1], 0x28) = v4;
    GB_FIELD(std::int32_t, cap[1], 0x2c) = v8;
    char* src = static_cast<char*>(cap[2]);
    desc.b.mgr = nullptr;
    desc.b.inv = nullptr;
    desc.map_color = 0;
    desc.map_root = nullptr;
    desc.map_left = &desc.map_color;
    desc.map_right = &desc.map_color;
    desc.map_count = 0;
    desc.c = Fn{{0, 0}, nullptr, nullptr};
    desc.d = Fn{{0, 0}, nullptr, nullptr};
    desc.e = Fn{{0, 0}, nullptr, nullptr};
    desc.f = Fn{{0, 0}, nullptr, nullptr};
    desc.b.store[0] = 0;
    desc.b.store[1] = 0;
    DescGuard dg{&desc};

    Fn tmp{{0, 0}, nullptr, nullptr};
    Manager smgr = GB_FIELD(Manager, src, 0x90);
    if (smgr != nullptr) {
        {
            FnGuard tg{&tmp};
            smgr(&tmp, src + 0x80, 2);
            tg.f = nullptr;
        }
        Manager sm = GB_FIELD(Manager, src, 0x90);
        void* si = GB_FIELD(void*, src, 0x98);
        Fn old = desc.b;
        desc.b.store[0] = tmp.store[0];
        desc.b.store[1] = tmp.store[1];
        tmp = old;
        desc.b.mgr = sm;
        desc.b.inv = si;
        if (old.mgr != nullptr && old.mgr != &sub_140373f80) old.mgr(&tmp, &tmp, 3);
    } else {
        desc.b.mgr = nullptr;
        desc.b.inv = nullptr;
        desc.b.store[0] = tmp.store[0];
        desc.b.store[1] = tmp.store[1];
    }

    char* vec = static_cast<char*>(cap[3]);
    char* it = GB_FIELD(char*, vec, 0x68);
    char* end = GB_FIELD(char*, vec, 0x70);
    char* hdr = reinterpret_cast<char*>(&desc.map_color);
    for (; it != end; it += 0xf8) {
        char* key = it;
        char* x = static_cast<char*>(desc.map_root);
        char* y = hdr;
        bool insert = true;
        if (x != nullptr) {
            while (x != nullptr) {
                if (GB_FIELD(std::uintptr_t, x, 0x20) < Addr(key)) {
                    x = GB_FIELD(char*, x, 0x18);
                } else {
                    y = x;
                    x = GB_FIELD(char*, x, 0x10);
                }
            }
            insert = (y == hdr) || Addr(key) < GB_FIELD(std::uintptr_t, y, 0x20);
        }
        if (insert) {
            char** key_ref = &key;
            void* tuple = &key_ref;
            y = static_cast<char*>(sub_140252f10(&desc.map_cmp, y, tuple));
            (void)tuple;
        }
        std::uint16_t w = GB_FIELD(std::uint16_t, it, 0);
        std::uint64_t q0 = GB_FIELD(std::uint64_t, it, 0x4);
        std::uint64_t q1 = GB_FIELD(std::uint64_t, it, 0xc);
        GB_FIELD(std::uint8_t, y, 0x28) = static_cast<std::uint8_t>(w);
        GB_FIELD(std::uint64_t, y, 0x2c) = q0;
        GB_FIELD(std::uint64_t, y, 0x34) = q1;
    }

    AssignLambda(&desc.c, 0, &sub_14027df60, reinterpret_cast<void*>(&sub_140286000));
    AssignLambda(&desc.d, 0, &sub_14027df90, reinterpret_cast<void*>(&sub_1402809e0));
    AssignLambda(&desc.e, reinterpret_cast<std::uint64_t>(cap[4]), &sub_14027dfc0,
                 reinterpret_cast<void*>(&sub_1402811d0));

    sub_1407965b0(cap[5], &desc);
    dg.d = nullptr;

    if (desc.f.mgr != nullptr) desc.f.mgr(&desc.f, &desc.f, 3);
    if (desc.e.mgr != nullptr) desc.e.mgr(&desc.e, &desc.e, 3);
    if (desc.d.mgr != nullptr) desc.d.mgr(&desc.d, &desc.d, 3);
    if (desc.c.mgr != nullptr) desc.c.mgr(&desc.c, &desc.c, 3);
    EraseNodes(desc.map_root, sub_140242c00, 0x40);
    if (desc.b.mgr != nullptr) desc.b.mgr(&desc.b, &desc.b, 3);
    if (desc.a.mgr != nullptr) return desc.a.mgr(&desc.a, &desc.a, 3);
    return 0;
}

// 0x14021ec00: self-test of the original avatar textures: loads six
// textures and checks their dimensions; logs PASS/FAIL and returns the result.
std::uint32_t CheckAvatarTextureAssets(void* self) {
    LStr s;
    LStrGuard g{&s};

    LStrFromLong(&s, "game/player_extraleg.rttex", 26);
    char* leg = static_cast<char*>(sub_140193e00(self, &s, 8, 16));
    LStrDispose(&s);

    LStrFromLong(&s, "game/player_head.rttex", 22);
    char* head = static_cast<char*>(sub_1401943f0(self, &s));
    LStrDispose(&s);

    LStrFromLong(&s, "game/player_face.rttex", 22);
    char* face = static_cast<char*>(sub_1401943f0(self, &s));
    LStrDispose(&s);

    LStrFromLong(&s, "game/player_arm.rttex", 21);
    char* arm = static_cast<char*>(sub_140193e00(self, &s, 6, 10));
    LStrDispose(&s);

    LStrFromLong(&s, "interface/flags/us.rttex", 24);
    char* flag = static_cast<char*>(sub_140193e00(self, &s, 16, 16));
    LStrDispose(&s);

    LStrFromLong(&s, "game/player_feet.rttex", 22);
    char* feet = static_cast<char*>(sub_1401943f0(self, &s));
    LStrDispose(&s);
    g.s = nullptr;

    std::uint32_t ok = 0;
    const char* verdict = GB_GP(const char, 0x140bf415f);  // "FAIL"
    if (leg != nullptr && head != nullptr && face != nullptr && arm != nullptr &&
        (flag != nullptr && feet != nullptr) && GB_FIELD(std::int32_t, leg, 0x74) == 2 &&
        GB_FIELD(float, head, 0x80) == 32.0f && GB_FIELD(std::int32_t, face, 0x74) == 8 &&
        GB_FIELD(std::int32_t, flag, 0x24) == 16 && GB_FIELD(std::int32_t, flag, 0x28) == 11 &&
        GB_FIELD(float, feet, 0x7c) == 32.0f && GB_FIELD(float, feet, 0x80) == 32.0f) {
        ok = 1;
        verdict = GB_GP(const char, 0x140bf4164);  // "PASS"
    }
    // "Original avatar body/legs/feet/arms/face and country texture assets: %s"
    sub_140305160(GB_GP(const char, 0x140bf4170), verdict);
    return ok;
}

}  // namespace gt::avatar

GB_HOOK(0x14021bf20, gt::avatar::AvatarLookBytes)
GB_HOOK(0x14021c010, gt::avatar::CopyStatString)
GB_HOOK(0x14021e820, gt::avatar::MapAt1ae8)
GB_HOOK(0x14021e890, gt::avatar::AvatarBodyOffsetBytes)
GB_HOOK(0x140219540, gt::avatar::PackedResourceCall_219540)
GB_HOOK(0x14021a8b0, gt::avatar::PackedResourceCall_21a8b0)
GB_HOOK(0x14021e990, gt::avatar::PackedResourceCall_21e990)
GB_HOOK(0x140219cd0, gt::avatar::DestroyFns12)
GB_HOOK(0x140219e30, gt::avatar::DestroyResourceHandlers)
GB_HOOK(0x1402197b0, gt::avatar::BuildResourceDesc)
GB_HOOK(0x14021ec00, gt::avatar::CheckAvatarTextureAssets)
