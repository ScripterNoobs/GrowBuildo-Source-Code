// Batch gt-0248 (index 247): gt-app functions at 0x140376d20..0x140377a1a
// (subsystem "avatar / players / pets").
//
// * Lambda invokers that capture the application object (cap[0]) and read the
//   avatar resource-metadata owner at app+0x15a90:
//     - owner+0x120 -> metadata store, store+0x8/+0x10 = vector of 0x118-byte
//       records, each holding 0xe8 bytes of retained metadata; tokens start at
//       0x10000000 (byte index = token - 0x10000000).
//     - owner+0x128 = expected store begin (detects a replaced owner).
//     - owner+0x388 = std::map<uint32, smoothing-owner*> header.
// * std::function copy-assign / copy-construct instantiations.
// * Two destructors made of std::function / std::map members.
//
// Translated from text/chunks/14036bd80.asm (lines 8246..9100) and the
// ida-full Hex-Rays output.  Owners are not identified yet, so fields are
// reached through GB_FIELD with the observed offsets.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2120(std::uint64_t size);                                      // __cxa_allocate_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140af2410(void* obj);                                                // __cxa_free_exception
void sub_140af1ff0(void* p, std::uint64_t size);                              // operator delete(void*, size_t)
void sub_140abd5c0(void* self, const char* what);                             // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* self);                                               // std::runtime_error::~runtime_error
void sub_140aa9330(void* self, const char* what);                             // std::out_of_range::out_of_range(const char*)
void sub_140aa9490(void* self);                                               // std::out_of_range::~out_of_range
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                        // std::__throw_out_of_range_fmt

// original code
std::uint64_t sub_140305160(const char* fmt, ...);                            // logger
std::uint64_t sub_1405d4b90(void* owner, std::uint32_t flag);
void sub_140244a30(void* node);
void sub_1402441c0(void* node);
void sub_140244880(void* node);
void sub_1402420a0(void* node);
void sub_1402446d0(void* node);
void sub_140244520(void* node);
void sub_140244370(void* node);
void sub_14002e8e0(void* p);
std::uint64_t sub_1401b4e20(void* p);
void sub_1401b4f30(void* p);
void sub_140191460(void* p);
}

namespace gt::avatar {
namespace {

#define F(T, B, O) GB_FIELD(T, B, O)

// std::function<...> manager: bool(_Any_data& dst, const _Any_data& src, op).
// Declared returning uint64_t so the raw rax value can be forwarded.
using FnManager = std::uint64_t (*)(void* dst, const void* src, std::int32_t op);

struct alignas(16) FnStorage {  // libstdc++ std::function layout
    std::uint8_t data[16];
    FnManager manager;
    void* invoker;
};

// Frees an allocated exception object if its constructor throws.
struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExceptionAllocGuard g{e};
        sub_140abd5c0(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), &sub_140abd840);
}

[[noreturn]] void ThrowOutOfRange(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExceptionAllocGuard g{e};
        sub_140aa9330(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), &sub_140aa9490);
}

[[noreturn]] void ThrowOwnerReplaced() {
    ThrowRuntimeError(GB_GP(const char, 0x140c300d8));  // "avatar resource metadata owner replaced"
}
[[noreturn]] void ThrowOutsideOwner() {
    ThrowOutOfRange(GB_GP(const char, 0x140c30130));  // "avatar retained metadata outside owner"
}
[[noreturn]] void ThrowTokenUnavailable() {
    ThrowOutOfRange(GB_GP(const char, 0x140c30100));  // "avatar retained metadata token unavailable"
}

inline void DestroyFn(char* base, std::uint32_t off) {
    FnManager m = F(FnManager, base, off + 0x10);
    if (m != nullptr) m(base + off, base + off, 3);
}

// Inlined _Rb_tree::_M_erase: erase right subtree via the original helper,
// free the 0x30-byte node, continue with the left child.
inline void EraseTree(char* base, std::uint32_t root_off, void (*erase)(void*)) {
    char* n = F(char*, base, root_off);
    while (n != nullptr) {
        erase(F(void*, n, 0x18));
        char* cur = n;
        n = F(char*, n, 0x10);
        sub_140af1ff0(cur, 0x30);
    }
}

// Element count of a vector of 0x118-byte records (exact division by 35).
inline std::uint64_t RecordCount(char* store, char* begin) {
    std::uint64_t diff = static_cast<std::uint64_t>(F(char*, store, 0x10) - begin);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(diff) >> 3) * 0xaf8af8af8af8af8bull;
}

// Byte at metadata index idx (already token - 0x10000000, zero-extended).
inline std::uint8_t MetadataByte(char* begin, std::uint64_t count, std::uint64_t idx) {
    std::uint64_t q = idx / 0xe8;
    if (q >= count) ThrowOutsideOwner();
    return F(std::uint8_t, begin + q * 0x118, idx - q * 0xe8);
}

}  // namespace

// 0x140376d20: read one retained metadata byte for a token.
std::uint32_t ReadRetainedMetadataByte(void* const* cap, const std::uint32_t* token) {
    std::uint32_t t = *token;
    char* owner = F(char*, cap[0], 0x15a90);
    char* store = F(char*, owner, 0x120);
    char* begin = F(char*, store, 0x8);
    if (F(char*, owner, 0x128) != begin) ThrowOwnerReplaced();
    if (t <= 0xfffffffu) ThrowTokenUnavailable();
    std::uint64_t idx = static_cast<std::uint32_t>(t - 0x10000000u);
    return MetadataByte(begin, RecordCount(store, begin), idx);
}

// 0x140376e50: read four consecutive retained metadata bytes (little endian).
std::uint32_t ReadRetainedMetadataU32(void* const* cap, const std::uint32_t* token) {
    char* owner = F(char*, cap[0], 0x15a90);
    std::uint32_t t = *token;
    char* store = F(char*, owner, 0x120);
    char* begin = F(char*, store, 0x8);
    if (F(char*, owner, 0x128) != begin) ThrowOwnerReplaced();
    if (t <= 0xfffffffu) ThrowTokenUnavailable();
    std::uint64_t count = RecordCount(store, begin);
    std::uint32_t b0 = MetadataByte(begin, count, static_cast<std::uint32_t>(t - 0x10000000u));
    if (static_cast<std::uint32_t>(t + 1u) <= 0xfffffffu) ThrowTokenUnavailable();
    std::uint32_t b1 = MetadataByte(begin, count, static_cast<std::uint32_t>(t - 0xfffffffu));
    if (static_cast<std::uint32_t>(t + 2u) <= 0xfffffffu) ThrowTokenUnavailable();
    std::uint32_t b2 = MetadataByte(begin, count, static_cast<std::uint32_t>(t - 0xffffffeu));
    std::uint32_t lo = (b2 << 16) | (b1 << 8) | b0;
    if (static_cast<std::uint32_t>(t + 3u) <= 0xfffffffu) ThrowTokenUnavailable();
    std::uint32_t b3 = MetadataByte(begin, count, static_cast<std::uint32_t>(t - 0xffffffdu));
    return (b3 << 24) | lo;
}

// 0x140377060: native hair metadata record for a token (token must be
// base + k*0xe8).  cap[0] -> {uint32 base; store*}.
void* GetNativeHairMetadataRecord(void* const* cap, const std::uint32_t* token) {
    char* ctx = static_cast<char*>(cap[0]);
    std::uint32_t t = *token;
    std::uint32_t base = F(std::uint32_t, ctx, 0x0);
    char* store;
    std::uint32_t rel;
    if (t < base || (rel = t - base) % 0xe8u != 0 || (store = F(char*, ctx, 0x8)) == nullptr) {
        ThrowOutOfRange(GB_GP(const char, 0x140c30158));  // "native hair metadata token unavailable"
    }
    std::uint64_t q = rel / 0xe8u;
    char* begin = F(char*, store, 0x8);
    std::uint64_t count = RecordCount(store, begin);
    if (q >= count) {
        sub_140b99ad0(GB_GP(const char, 0x140c30180), q, count);  // vector::_M_range_check
    }
    return begin + q * 0x118;
}

// 0x140377120: log a string with "%s".
std::uint64_t LogString(void* /*functor*/, const char* const* str) {
    return sub_140305160(GB_GP(const char, 0x140c301ca), *str);
}

// 0x140377130: forward a flag to the native avatar smoothing owner looked up
// by id in std::map<uint32, owner*> at owner+0x388.
std::uint64_t ForwardToSmoothingOwner(void* const* cap, const std::uint32_t* id, const std::uint8_t* flag) {
    char* app_owner = F(char*, cap[0], 0x15a90);
    char* node = F(char*, app_owner, 0x390);
    if (node != nullptr) {
        char* header = app_owner + 0x388;
        std::uint32_t key = *id;
        char* best = header;
        do {
            char* left = F(char*, node, 0x10);
            char* right = F(char*, node, 0x18);
            if (F(std::uint32_t, node, 0x20) >= key) {
                best = node;
                node = left;
            } else {
                node = right;
            }
        } while (node != nullptr);
        if (header != best && key >= F(std::uint32_t, best, 0x20)) {
            void* target = F(void*, best, 0x28);
            if (target != nullptr) return sub_1405d4b90(target, *flag);
        }
    }
    ThrowOutOfRange(GB_GP(const char, 0x140c301d0));  // "native avatar smoothing owner unavailable"
}

// 0x1403771f0 / 0x140377310: std::function::operator=(const function&)
// (function(x).swap(*this)).
void FunctionCopyAssign(FnStorage* self, const FnStorage* src) {
    struct TmpGuard {
        FnStorage tmp;
        ~TmpGuard() {
            if (tmp.manager != nullptr) tmp.manager(&tmp, &tmp, 3);
        }
    } g;
    g.tmp.manager = nullptr;
    g.tmp.invoker = nullptr;
    for (auto& b : g.tmp.data) b = 0;
    if (src->manager != nullptr) {
        src->manager(&g.tmp, src, 2);
    }
    g.tmp.manager = src->manager;  // copied unconditionally, like the original
    g.tmp.invoker = src->invoker;
    FnStorage old = *self;
    *self = g.tmp;
    g.tmp = old;
}

// 0x1403772a0: std::function copy constructor.
void FunctionCopyConstruct(FnStorage* self, const FnStorage* src) {
    self->manager = nullptr;
    self->invoker = nullptr;
    for (auto& b : self->data) b = 0;
    if (src->manager != nullptr) {
        struct Guard {
            FnStorage* f;
            ~Guard() {
                if (f != nullptr && f->manager != nullptr) f->manager(f, f, 3);
            }
        } g{self};
        src->manager(self, src, 2);
        g.f = nullptr;
    }
    self->manager = src->manager;  // copied unconditionally, like the original
    self->invoker = src->invoker;
}

// 0x1403773c0: destructor (std::function and std::map members, then the
// sub-objects at +0xd00/+0x2d0/... and the base at +0x0).
std::uint64_t Destroy_1403773c0(void* p) {
    char* s = static_cast<char*>(p);
    DestroyFn(s, 0xf58);
    DestroyFn(s, 0xf38);
    DestroyFn(s, 0xf10);
    DestroyFn(s, 0xef0);
    DestroyFn(s, 0xed0);
    EraseTree(s, 0xeb0, &sub_140244a30);
    DestroyFn(s, 0xe80);
    DestroyFn(s, 0xe60);
    sub_14002e8e0(s + 0xd00);
    EraseTree(s, 0xce0, &sub_1402441c0);
    DestroyFn(s, 0xcb0);
    DestroyFn(s, 0xc90);
    sub_14002e8e0(s + 0xb30);
    sub_1401b4e20(s + 0xa08);
    DestroyFn(s, 0x9e8);
    DestroyFn(s, 0x9c8);
    EraseTree(s, 0x9a8, &sub_140244880);
    DestroyFn(s, 0x970);
    DestroyFn(s, 0x950);
    EraseTree(s, 0x930, &sub_1402420a0);
    DestroyFn(s, 0x900);
    EraseTree(s, 0x8e0, &sub_1402446d0);
    DestroyFn(s, 0x8b0);
    EraseTree(s, 0x890, &sub_140244520);
    EraseTree(s, 0x860, &sub_140244370);
    sub_140191460(s + 0x750);
    sub_14002e8e0(s + 0x5f0);
    sub_1401b4f30(s + 0x2f8);
    EraseTree(s, 0x2d8, &sub_1402441c0);
    DestroyFn(s, 0x2a8);
    DestroyFn(s, 0x288);
    sub_14002e8e0(s + 0x128);
    return sub_1401b4e20(s);
}

// 0x140377790: destructor of an object made of 23 std::function members
// (0x00 .. 0x2c0, stride 0x20, destroyed in reverse order).
std::uint64_t Destroy_140377790(void* p) {
    char* s = static_cast<char*>(p);
    for (std::uint32_t off = 0x2b0; off != 0; off -= 0x20) DestroyFn(s, off);
    FnManager m = F(FnManager, s, 0x10);
    if (m != nullptr) return m(s, s, 3);
    return 0;
}

#undef F

}  // namespace gt::avatar

GB_HOOK(0x140376d20, gt::avatar::ReadRetainedMetadataByte)
GB_HOOK(0x140376e50, gt::avatar::ReadRetainedMetadataU32)
GB_HOOK(0x140377060, gt::avatar::GetNativeHairMetadataRecord)
GB_HOOK(0x140377120, gt::avatar::LogString)
GB_HOOK(0x140377130, gt::avatar::ForwardToSmoothingOwner)
GB_HOOK(0x1403771f0, gt::avatar::FunctionCopyAssign)
GB_HOOK(0x1403772a0, gt::avatar::FunctionCopyConstruct)
GB_HOOK(0x140377310, gt::avatar::FunctionCopyAssign)
GB_HOOK(0x1403773c0, gt::avatar::Destroy_1403773c0)
GB_HOOK(0x140377790, gt::avatar::Destroy_140377790)
