// Batch gt-0114 (index 113, 0x1401caa20 .. 0x1401d1fe0),
// "world / tiles / rendering" + "avatar / players / pets".
//
// Converted here (translated from the assembly; Hex-Rays used as a hint):
//   0x1401cdd40 .. 0x1401d12a0  destructors of aggregates made of libstdc++
//                std::function members (manager op 3 == __destroy_functor),
//                std::string / std::vector members, and three std::map members
//   0x1401cdf70  avatar particle-resource handler: builds on-stack lambdas and a
//                0x1c8-byte callback block, calls sub_140770830(a3, block)
//   0x1401d0520  constructs six std::function objects in place (three stateless,
//                three capturing the second argument)
//   0x1401d0620 / 0x1401d0700  two-level std::map lookups
//   0x1401d0920 / 0x1401d09d0  "slot present" predicates (2000000000 == empty id)
//   0x1401d0950  fills a 0x20-byte view/scale block at +0x9b8
// Deferred (original code keeps running, see work/manifest/batch_113.json):
//   0x1401caa20, 0x1401cd0c0, 0x1401ce6b0, 0x1401cee90, 0x1401d0bb0,
//   0x1401d13d0, 0x1401d1ed0, 0x1401d1fe0.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

using FnManager = std::uint64_t (*)(void* dest, void* src, int op);

struct FnSlot {                 // std::function<...> storage
    void* d0;                   // +0x00 _Any_data word 0
    void* d1;                   // +0x08 _Any_data word 1
    FnManager manager;          // +0x10 _M_manager
    void* invoker;              // +0x18 _M_invoker
};
static_assert(offsetof(FnSlot, d0) == 0x00);
static_assert(offsetof(FnSlot, d1) == 0x08);
static_assert(offsetof(FnSlot, manager) == 0x10);
static_assert(offsetof(FnSlot, invoker) == 0x18);
static_assert(sizeof(FnSlot) == 0x20);

// ~std::function for the slot at base+off; returns the manager's rax
// (or 0, the tested null pointer) like the original's last call.
inline std::uint64_t DestroyFn(void* base, std::uintptr_t off)
{
    FnSlot* s = &GB_FIELD(FnSlot, base, off);
    FnManager m = s->manager;
    if (m != nullptr) return m(s, s, 3);
    return 0;
}

}  // namespace

extern "C" {
void* sub_140af2030(std::uint64_t size);                       // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);               // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                       // __cxa_allocate_exception
void sub_140af2410(void* e);                                   // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                 // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                   // std::logic_error::~logic_error

void sub_140248dd0(void* node);                                // _Rb_tree::_M_erase (map at +0x70)
void sub_140244010(void* node);                                // _Rb_tree::_M_erase (map at +0x40)
void sub_140248c20(void* node);                                // _Rb_tree::_M_erase (map at +0x10)

void sub_1401bdf50(void* obj);                                 // destructor of the 0x165f0-byte object
void sub_1401cdd40(void* obj);
void sub_1401cdd80(void* obj);
void sub_1401cddf0(void* obj);
void sub_140770830(void* a3, void* block);

// lambda invokers referenced by address (managers come from .rdata tables)
void sub_140262830();
void sub_1402628b0();
void sub_140263f30();
void sub_140265df0();
void sub_140265e10();
void sub_1402730f0();
void sub_14026bdb0();
void sub_140273160();
void sub_14026c320();
void sub_1402692c0();
void sub_14026c3b0();
}

namespace gt::world {

// ---------------------------------------------------------------------------
// std::function aggregate destructors (members destroyed in reverse order).

// 0x1401cdd40: two std::function members at +0x28 and +0x08.
std::uint64_t sub_1401cdd40(char* self)
{
    DestroyFn(self, 0x28);
    return DestroyFn(self, 0x08);
}

// 0x1401cdd80: four std::function members at +0x60, +0x40, +0x20, +0x00.
std::uint64_t sub_1401cdd80(char* self)
{
    DestroyFn(self, 0x60);
    DestroyFn(self, 0x40);
    DestroyFn(self, 0x20);
    return DestroyFn(self, 0x00);
}

// 0x1401cddf0: thirteen std::function members (note the 0x28 stride at the top).
std::uint64_t sub_1401cddf0(char* self)
{
    DestroyFn(self, 0x1a0);
    DestroyFn(self, 0x178);
    DestroyFn(self, 0x150);
    DestroyFn(self, 0x130);
    DestroyFn(self, 0x110);
    DestroyFn(self, 0xf0);
    DestroyFn(self, 0xd0);
    DestroyFn(self, 0xb0);
    DestroyFn(self, 0x90);
    DestroyFn(self, 0x70);
    DestroyFn(self, 0x50);
    DestroyFn(self, 0x30);
    return DestroyFn(self, 0x10);
}

// 0x1401ce400: 23 std::function members at +0x2c0 .. +0x00, stride 0x20.
std::uint64_t sub_1401ce400(char* self)
{
    for (std::uintptr_t off = 0x2c0; off != 0; off -= 0x20) DestroyFn(self, off);
    return DestroyFn(self, 0x00);
}

// 0x1401d0000: std::function members at +0x7298 .. +0x70d8 (stride 0x20),
// then +0xb0, +0x90, +0x70, +0x50 and +0x00.
std::uint64_t sub_1401d0000(char* self)
{
    for (std::uintptr_t off = 0x7298; off != 0x70b8; off -= 0x20) DestroyFn(self, off);
    DestroyFn(self, 0xb0);
    DestroyFn(self, 0x90);
    DestroyFn(self, 0x70);
    DestroyFn(self, 0x50);
    return DestroyFn(self, 0x00);
}

// 0x1401d0260: std::vector at +0x70 (begin/_, end_of_storage +0x80) and
// std::string members at +0x50, +0x30, +0x10.
void sub_1401d0260(char* self)
{
    char* vb = GB_FIELD(char*, self, 0x70);
    if (vb != nullptr) sub_140af1ff0(vb, GB_FIELD(char*, self, 0x80) - vb);
    char* p = GB_FIELD(char*, self, 0x50);
    if (p != self + 0x60) sub_140af1ff0(p, GB_FIELD(std::uint64_t, self, 0x60) + 1);
    p = GB_FIELD(char*, self, 0x30);
    if (p != self + 0x40) sub_140af1ff0(p, GB_FIELD(std::uint64_t, self, 0x40) + 1);
    p = GB_FIELD(char*, self, 0x10);
    if (p != self + 0x20) sub_140af1ff0(p, GB_FIELD(std::uint64_t, self, 0x20) + 1);
}

// 0x1401d02e0: deleting destructor of the 0xd0-byte object of 0x1401d0260.
void sub_1401d02e0(char* self)
{
    char* vb = GB_FIELD(char*, self, 0x70);
    if (vb != nullptr) sub_140af1ff0(vb, GB_FIELD(char*, self, 0x80) - vb);
    char* p = GB_FIELD(char*, self, 0x50);
    if (p != self + 0x60) sub_140af1ff0(p, GB_FIELD(std::uint64_t, self, 0x60) + 1);
    p = GB_FIELD(char*, self, 0x30);
    if (p != self + 0x40) sub_140af1ff0(p, GB_FIELD(std::uint64_t, self, 0x40) + 1);
    p = GB_FIELD(char*, self, 0x10);
    if (p != self + 0x20) sub_140af1ff0(p, GB_FIELD(std::uint64_t, self, 0x20) + 1);
    sub_140af1ff0(self, 0xd0);
}

// 0x1401d0360: nine std::function members at +0x100 .. +0x00.
std::uint64_t sub_1401d0360(char* self)
{
    for (std::uintptr_t off = 0x100; off != 0; off -= 0x20) DestroyFn(self, off);
    return DestroyFn(self, 0x00);
}

// 0x1401d0470: six std::function members at +0xa0 .. +0x00.
std::uint64_t sub_1401d0470(char* self)
{
    for (std::uintptr_t off = 0xa0; off != 0; off -= 0x20) DestroyFn(self, off);
    return DestroyFn(self, 0x00);
}

// 0x1401d07e0: six std::function members at +0xa0 .. +0x00 (separate instance).
std::uint64_t sub_1401d07e0(char* self)
{
    for (std::uintptr_t off = 0xa0; off != 0; off -= 0x20) DestroyFn(self, off);
    return DestroyFn(self, 0x00);
}

// 0x1401d12a0: ten std::function members at +0x120 .. +0x00.
std::uint64_t sub_1401d12a0(char* self)
{
    for (std::uintptr_t off = 0x120; off != 0; off -= 0x20) DestroyFn(self, off);
    return DestroyFn(self, 0x00);
}

// 0x1401d0890: three std::map destructors (trees at +0x70, +0x40, +0x10;
// root at tree+0x10, node size 0x30): _M_erase(right) then delete, walk left.
void sub_1401d0890(char* self)
{
    for (char* n = GB_FIELD(char*, self, 0x80); n != nullptr;) {
        sub_140248dd0(GB_FIELD(void*, n, 0x18));
        char* left = GB_FIELD(char*, n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = left;
    }
    for (char* n = GB_FIELD(char*, self, 0x50); n != nullptr;) {
        sub_140244010(GB_FIELD(void*, n, 0x18));
        char* left = GB_FIELD(char*, n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = left;
    }
    for (char* n = GB_FIELD(char*, self, 0x20); n != nullptr;) {
        sub_140248c20(GB_FIELD(void*, n, 0x18));
        char* left = GB_FIELD(char*, n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = left;
    }
}

// ---------------------------------------------------------------------------

// 0x1401d0520: six std::function objects built in place (returns self).
// Managers are read from the .rdata pairs at 0x140becf10..0x140becf38.
char* sub_1401d0520(char* self, void* a2)
{
    FnSlot* f = reinterpret_cast<FnSlot*>(self);
    f[0].d0 = nullptr;
    f[0].d1 = nullptr;
    f[1].d0 = nullptr;
    f[1].d1 = nullptr;
    f[2].d0 = nullptr;
    f[2].d1 = nullptr;
    f[3].d0 = a2;
    f[3].d1 = nullptr;
    f[0].manager = GB_G(FnManager, 0x140becf10);
    f[0].invoker = reinterpret_cast<void*>(&sub_1402730f0);
    f[3].manager = GB_G(FnManager, 0x140becf28);
    f[3].invoker = reinterpret_cast<void*>(&sub_14026c320);
    f[4].d0 = a2;
    f[4].d1 = nullptr;
    f[1].manager = GB_G(FnManager, 0x140becf18);
    f[1].invoker = reinterpret_cast<void*>(&sub_14026bdb0);
    f[4].manager = GB_G(FnManager, 0x140becf30);
    f[4].invoker = reinterpret_cast<void*>(&sub_1402692c0);
    f[2].manager = GB_G(FnManager, 0x140becf20);
    f[2].invoker = reinterpret_cast<void*>(&sub_140273160);
    f[5].d0 = a2;
    f[5].d1 = nullptr;
    f[5].manager = GB_G(FnManager, 0x140becf38);
    f[5].invoker = reinterpret_cast<void*>(&sub_14026c3b0);
    return self;
}

namespace {

// std::map lower_bound + key check on an _Rb_tree whose header is at `header`
// (root at header+8, node: left +0x10, right +0x18, key +0x20, value +0x28).
inline char* MapFindSigned(char* header, std::int32_t k)
{
    char* node = GB_FIELD(char*, header, 0x8);
    char* best = header;
    while (node != nullptr) {
        if (k > GB_FIELD(std::int32_t, node, 0x20)) {
            node = GB_FIELD(char*, node, 0x18);
        } else {
            best = node;
            node = GB_FIELD(char*, node, 0x10);
        }
    }
    if (best == header || k < GB_FIELD(std::int32_t, best, 0x20)) return nullptr;
    return best;
}

inline char* MapFindUnsigned(char* header, std::uint32_t k)
{
    char* node = GB_FIELD(char*, header, 0x8);
    char* best = header;
    while (node != nullptr) {
        if (GB_FIELD(std::uint32_t, node, 0x20) < k) {
            node = GB_FIELD(char*, node, 0x18);
        } else {
            best = node;
            node = GB_FIELD(char*, node, 0x10);
        }
    }
    if (best == header || k < GB_FIELD(std::uint32_t, best, 0x20)) return nullptr;
    return best;
}

}  // namespace

// 0x1401d0620: map<int, X*> at self+0x1b10 keyed by key+0x20; X+0x12b8 -> Y;
// then map<unsigned, Z*> at (*(self+0x1900))+0x380 keyed by Y+0x118.
// Returns the found value or 0.
std::uint64_t sub_1401d0620(char* self, char* key)
{
    if (GB_FIELD(char*, self, 0x1b20) == nullptr) return 0;
    char* n1 = MapFindSigned(self + 0x1b18, GB_FIELD(std::int32_t, key, 0x20));
    if (n1 == nullptr) return 0;
    char* y = GB_FIELD(char*, GB_FIELD(char*, n1, 0x28), 0x12b8);
    if (y == nullptr) return 0;
    char* frame = GB_FIELD(char*, self, 0x1900);
    if (frame == nullptr) return 0;
    if (GB_FIELD(char*, frame, 0x390) == nullptr) return 0;
    char* n2 = MapFindUnsigned(frame + 0x388, GB_FIELD(std::uint32_t, y, 0x118));
    if (n2 == nullptr) return 0;
    return GB_FIELD(std::uint64_t, n2, 0x28);
}

// 0x1401d0700: same lookup as 0x1401d0620, returns (value != 0).
std::uint64_t sub_1401d0700(char* self, char* key)
{
    if (GB_FIELD(char*, self, 0x1b20) == nullptr) return 0;
    char* n1 = MapFindSigned(self + 0x1b18, GB_FIELD(std::int32_t, key, 0x20));
    if (n1 == nullptr) return 0;
    char* y = GB_FIELD(char*, GB_FIELD(char*, n1, 0x28), 0x12b8);
    if (y == nullptr) return 0;
    char* frame = GB_FIELD(char*, self, 0x1900);
    if (frame == nullptr) return 0;
    if (GB_FIELD(char*, frame, 0x390) == nullptr) return 0;
    char* n2 = MapFindUnsigned(frame + 0x388, GB_FIELD(std::uint32_t, y, 0x118));
    if (n2 == nullptr) return 0;
    return GB_FIELD(std::uint64_t, n2, 0x28) != 0 ? 1 : 0;
}

namespace {
constexpr std::int32_t kEmptyId = 2000000000;  // 0x77359400

// slot "present": id != empty, or the pointer at id+0x38 is set
inline bool SlotSet(char* p, std::uintptr_t id_off)
{
    return GB_FIELD(std::int32_t, p, id_off) != kEmptyId || GB_FIELD(std::uint64_t, p, id_off + 0x38) != 0;
}
}  // namespace

// 0x1401d0920
std::uint64_t sub_1401d0920(char* self)
{
    char* p = GB_FIELD(char*, self, 0x998);
    if (p == nullptr) return 0;
    if (GB_FIELD(std::int32_t, p, 0x140) != kEmptyId) return 1;
    return GB_FIELD(std::uint64_t, p, 0x178) != 0 ? 1 : 0;
}

// 0x1401d0950: fills the block at +0x9b8 and returns its address.
// Divisor lanes 0/1 are both the float at +0x1a80 (+0x1a84 is not used).
char* sub_1401d0950(char* self)
{
    std::int32_t* pi1 = GB_G(std::int32_t*, 0x140d099b0);
    float f1aa4 = GB_FIELD(float, self, 0x1aa4);
    float f1aa0 = GB_FIELD(float, self, 0x1aa0);
    float a = GB_FIELD(float, self, 0x1a80);
    GB_FIELD(std::uint64_t, self, 0x9c8) = 0;
    std::int32_t i1 = *pi1;
    std::int32_t* pi0 = GB_G(std::int32_t*, 0x140d099a0);
    GB_FIELD(float, self, 0x9b8) = f1aa0;
    GB_FIELD(float, self, 0x9bc) = f1aa4;
    GB_FIELD(float, self, 0x9c0) = a;
    GB_FIELD(float, self, 0x9c4) = a;
    std::int32_t i0 = *pi0;
    float r0 = static_cast<float>(i0) / a;
    float r1 = static_cast<float>(i1) / a;
    GB_FIELD(float, self, 0x9d0) = r0;
    GB_FIELD(float, self, 0x9d4) = r1;
    return self + 0x9b8;
}

// 0x1401d09d0
std::uint32_t sub_1401d09d0(char* self)
{
    char* p = GB_FIELD(char*, self, 0x9a0);
    if (p == nullptr) return 0;
    char* q = GB_FIELD(char*, p, 0x540);
    if (q == nullptr) return 0;
    if (!SlotSet(q, 0x18)) return 0;
    if (!SlotSet(q, 0xa0)) return 0;
    if (!SlotSet(q, 0x128)) return 0;
    if (!SlotSet(q, 0x1b0)) return 0;
    if (!SlotSet(p, 0x228)) return 0;
    if (!SlotSet(p, 0x2b0)) return 0;
    if (!SlotSet(p, 0x338)) return 0;
    std::uint32_t v = GB_FIELD(std::uint8_t, p, 0x620);
    if (v != 0) {
        if (GB_FIELD(std::int32_t, p, 0x3c0) != kEmptyId) return v;
        return GB_FIELD(std::uint64_t, p, 0x3f8) != 0 ? 1u : 0u;
    }
    if (!SlotSet(p, 0x1a0)) return 0;
    if (!SlotSet(p, 0x3c0)) return 0;
    if (!SlotSet(p, 0x448)) return 0;
    if (GB_FIELD(std::int32_t, p, 0x4d0) != kEmptyId) return 1;
    return GB_FIELD(std::uint64_t, p, 0x508) != 0 ? 1u : 0u;
}

// ---------------------------------------------------------------------------
// 0x1401cdf70

namespace {

struct Owned165f0 {             // rsp+0x38: owning pointer to a 0x165f0-byte object
    void* p = nullptr;
    ~Owned165f0()
    {
        if (p != nullptr) {
            sub_1401bdf50(p);
            sub_140af1ff0(p, 0x165f0);
        }
    }
};

struct Block70 {                // rsp+0x70 .. 0xc0, destroyed by 0x1401cdd40
    std::int32_t value_0;       // +0x00
    std::uint32_t pad_4;
    FnSlot fa;                  // +0x08
    FnSlot fb;                  // +0x28
    void* ref_48;               // +0x48
    ~Block70() { ::sub_1401cdd40(this); }
};
static_assert(offsetof(Block70, fa) == 0x08);
static_assert(offsetof(Block70, fb) == 0x28);
static_assert(offsetof(Block70, ref_48) == 0x48);

struct BlockC0 {                // rsp+0xc0 .. 0x140, destroyed by 0x1401cdd80
    FnSlot f[4];
    ~BlockC0() { ::sub_1401cdd80(this); }
};

struct Block140 {               // rsp+0x140 .. 0x308 (memset 0x1c8), destroyed by 0x1401cddf0
    unsigned char bytes[0x1c8];
    ~Block140() { ::sub_1401cddf0(this); }
};

}  // namespace

void sub_1401cdf70(char* self, void* a2, void* a3, void* a4)
{
    void* const ti_vtbl = GB_G(void*, 0x140bec9d8);
    if (GB_FIELD(void*, self, 0x1900) == nullptr) {
        void* e = sub_140af2120(0x10);
        try {
            sub_140aa5ba0(e, GB_GP(const char, 0x140bebd10));  // "native avatar particle resources unavailable"
        } catch (...) {
            sub_140af2410(e);
            throw;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }

    std::int32_t local24;                  // rsp+0x24
    std::uint64_t local28 = 0;             // rsp+0x28
    std::uint64_t local30 = 0;             // rsp+0x30
    Owned165f0 owned;                      // rsp+0x38
    void* local40[2] = {ti_vtbl, &owned};  // rsp+0x40

    Block70 b70;
    b70.fa.d0 = &local28;
    b70.fa.d1 = nullptr;
    b70.fa.manager = GB_G(FnManager, 0x140bec9e0);
    b70.fa.invoker = reinterpret_cast<void*>(&sub_140262830);
    b70.fb.d0 = &local28;
    b70.fb.d1 = nullptr;
    b70.fb.manager = GB_G(FnManager, 0x140bec9e8);
    b70.fb.invoker = reinterpret_cast<void*>(&sub_1402628b0);
    b70.ref_48 = local40;
    b70.value_0 = 0x30000000;

    BlockC0 bc0;
    for (FnSlot& s : bc0.f) {
        s.d0 = nullptr;
        s.d1 = nullptr;
        s.manager = nullptr;
        s.invoker = nullptr;
    }

    void** p1 = static_cast<void**>(sub_140af2030(0x20));
    p1[0] = self;
    p1[1] = &local28;
    p1[2] = &local30;
    p1[3] = a2;
    bc0.f[0].d0 = p1;
    bc0.f[0].d1 = nullptr;
    bc0.f[0].manager = GB_G(FnManager, 0x140bec9f0);
    bc0.f[0].invoker = reinterpret_cast<void*>(&sub_140263f30);

    void** p2 = static_cast<void**>(sub_140af2030(0x38));
    p2[4] = &local28;
    p2[1] = self;
    p2[0] = &owned.p;
    p2[2] = a2;
    p2[3] = a3;
    p2[5] = &local30;
    p2[6] = &b70;
    bc0.f[1].d0 = p2;
    bc0.f[1].d1 = nullptr;
    bc0.f[1].manager = GB_G(FnManager, 0x140bec9f8);
    bc0.f[1].invoker = reinterpret_cast<void*>(&sub_140265df0);
    local24 = 0;

    Block140 b140;
    std::memset(b140.bytes, 0, 0x1c8);
    GB_FIELD(void*, b140.bytes, 0xd0) = self;
    GB_FIELD(void*, b140.bytes, 0xd8) = nullptr;
    GB_FIELD(void*, b140.bytes, 0x00) = a4;
    GB_FIELD(void*, b140.bytes, 0x08) = &local24;
    GB_FIELD(FnManager, b140.bytes, 0xe0) = GB_G(FnManager, 0x140beca00);
    GB_FIELD(void*, b140.bytes, 0xe8) = reinterpret_cast<void*>(&sub_140265e10);
    GB_FIELD(void*, b140.bytes, 0x198) = &bc0;
    sub_140770830(a3, b140.bytes);
}

}  // namespace gt::world

GB_HOOK(0x1401cdd40, gt::world::sub_1401cdd40)
GB_HOOK(0x1401cdd80, gt::world::sub_1401cdd80)
GB_HOOK(0x1401cddf0, gt::world::sub_1401cddf0)
GB_HOOK(0x1401cdf70, gt::world::sub_1401cdf70)
GB_HOOK(0x1401ce400, gt::world::sub_1401ce400)
GB_HOOK(0x1401d0000, gt::world::sub_1401d0000)
GB_HOOK(0x1401d0260, gt::world::sub_1401d0260)
GB_HOOK(0x1401d02e0, gt::world::sub_1401d02e0)
GB_HOOK(0x1401d0360, gt::world::sub_1401d0360)
GB_HOOK(0x1401d0470, gt::world::sub_1401d0470)
GB_HOOK(0x1401d0520, gt::world::sub_1401d0520)
GB_HOOK(0x1401d0620, gt::world::sub_1401d0620)
GB_HOOK(0x1401d0700, gt::world::sub_1401d0700)
GB_HOOK(0x1401d07e0, gt::world::sub_1401d07e0)
GB_HOOK(0x1401d0890, gt::world::sub_1401d0890)
// 0x1401d0920 hooked by gt/pilot/pilot.cpp (HasActiveLink); duplicate removed in wave-4 integration
GB_HOOK(0x1401d0950, gt::world::sub_1401d0950)
GB_HOOK(0x1401d09d0, gt::world::sub_1401d09d0)
GB_HOOK(0x1401d12a0, gt::world::sub_1401d12a0)
