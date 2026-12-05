// Batch gt-0005 (0x14000cd80 .. 0x140016140): translated from the original
// machine code (out/cache/text.dis) with ida-full Hex-Rays output as a hint.
//
// Most functions here are LTO-inlined "handler" objects: a block of
// std::function<...> objects built on the stack whose managers/invokers are
// original functions; they are invoked and then destroyed in reverse order.
// The stack blocks are reproduced byte-exactly (RawFunction = libstdc++
// std::function: _Any_data[16], _M_manager, _M_invoker) because the invokers
// receive pointers into them and several functors point at neighbouring
// stack slots.  Manager pointers that the original loads from .rdata/.refptr
// slots are loaded from the same slots here (GB_G), function addresses the
// original forms with `lea` are taken from the sub_<va> symbols.
//
// Exception paths: the original landing pads destroy exactly the live
// objects (in reverse construction order) and resume; this is reproduced
// with try/catch(...){cleanup; throw;}, calling the same out-of-line
// helpers the pads call (_M_dispose, the std::function block destructors).
//
// basic_string operations are written against the original out-of-line
// members (_M_append, _M_replace, reserve, _M_create, ...) exactly as the
// original expands operator+ inline; the libstdc++ header versions would need
// std::__throw_length_error, which is not bound by name in this image.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

// libstdc++ std::function layout (32 bytes).
using FnManager = bool (*)(void* dest, const void* src, int op);
struct RawFunction {
    std::uint64_t functor[2];  // _Any_data
    FnManager manager;         // +0x10 (_M_manager)
    void* invoker;             // +0x18 (_M_invoker)
};
static_assert(sizeof(RawFunction) == 0x20);
static_assert(offsetof(RawFunction, manager) == 0x10);

// std::__cxx11::basic_string<char> (32 bytes).
struct RawString {
    char* p;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);
static_assert(offsetof(RawString, cap) == 0x10);

constexpr std::uint64_t kStrMax = 0x7ffffffffffffffeull;  // max_size()

}  // namespace

// --- original functions -----------------------------------------------------
extern "C" {
[[noreturn]] void sub_140b99cb0();                  // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);  // std::__throw_length_error
void sub_1400014a0(void*);                          // boost sp_counted_base::destroy (default impl)
void sub_140acf650(RawString*);                     // basic_string::_M_dispose
RawString* sub_140ad2390(RawString*, const char*, std::uint64_t);  // basic_string::_M_append
RawString* sub_140acf670(RawString*, std::uint64_t, std::uint64_t, const char*,
                         std::uint64_t);           // basic_string::_M_replace
void sub_140ad2260(RawString*, std::uint64_t);      // basic_string::reserve
char* sub_140ad2550(RawString*, std::uint64_t*, std::uint64_t);  // basic_string::_M_create
void sub_140ad2440(RawString*, const RawString*);   // basic_string::_M_assign
void sub_140075c40(RawString*, const char*, const void* alloc);  // basic_string(const char*, const A&)
void sub_140001770(RawString* out, int value);      // std::to_string(int)
void sub_140b6d2fc(RawFunction*);                   // destroys a block of 7 std::function
void sub_140b6d130(RawFunction*);                   // destroys a block of 8 std::function
void sub_140b6d216(RawFunction*);                   // destroys a block of 8 std::function
void sub_140001a90(void*);                          // boost sp_counted_base::release

// 0x14000cd80
void sub_1405c2b90(void*, void*);
void sub_1408578f0(void*, RawFunction*);
RawString* sub_14009b370(RawString* ret, RawFunction*, RawString*);
bool sub_1400985b0(RawFunction*);
void sub_14009ba10(RawFunction*, char*, void*);
bool sub_140098370(RawFunction*);
bool sub_140098420(RawFunction*);
std::uint16_t sub_1400984e0(RawFunction*);
bool sub_140098600(void*, const void*, int);
void sub_14009b7b0();
void sub_14009ac70();
void sub_14009b7d0();
void sub_1400982e0();
void sub_140099740();
void sub_140099490();
// 0x14000d800
bool sub_140168d40(RawFunction*);
bool sub_140168d80(RawFunction*);
void sub_14016b3c0(RawFunction*);
void sub_14009bac0(RawFunction*);
void sub_14016c070();
void sub_14016c080();
// 0x14000de10
std::int32_t sub_140098640(RawFunction*);
std::uint64_t sub_14009adb0(RawFunction*);
void sub_1400a09a0();
void sub_140099430();
void sub_140099500();
void sub_14009b8f0();
void sub_14009ba30();
void sub_140098780();
// 0x14000e630
void sub_14012ad30(void*, RawString*);
void sub_140305160(const char* fmt, ...);
// 0x14000f130
void sub_14009bbf0();
void sub_14009bb40();
// 0x140010040
void sub_140846770(int, const char*);
void sub_140099180();
void sub_1400991c0();
void sub_1400a3110();
// 0x140010d40
void sub_140081e00(void*);
void sub_140083290(void*);
void sub_1400859a0(void*);
void sub_1405f0550(void*);
void sub_140b6d8d8(void*);
void sub_1400057b0(void*);
void sub_14007d7e0(void*);
// 0x140015c90
void sub_140014ff0(void*);
// 0x140016140
std::uint32_t sub_14073e870(const void*);
int sub_1409d5840(char* buf, std::uint64_t n, const char* fmt, ...);
}

namespace {

inline void DestroyFn(RawFunction* f) {
    if (f->manager) f->manager(f, f, 3);  // __destroy_functor
}
inline void DestroyFnsReverse(RawFunction* f, int n) {
    for (int i = n - 1; i >= 0; --i) DestroyFn(&f[i]);
}
inline void CheckFn(const RawFunction* f) {
    if (!f->manager) sub_140b99cb0();
}
template <class Sig>
inline Sig* Inv(const RawFunction* f) {
    return reinterpret_cast<Sig*>(f->invoker);
}
inline void SetFn(RawFunction* f, std::uint64_t d0, std::uint64_t d1, FnManager m, void* inv) {
    f->functor[0] = d0;
    f->functor[1] = d1;
    f->manager = m;
    f->invoker = inv;
}
inline void ZeroFn(RawFunction* f) { SetFn(f, 0, 0, nullptr, nullptr); }
template <class T>
inline std::uint64_t U(T* p) {
    return reinterpret_cast<std::uint64_t>(p);
}
template <class F>
inline void* FP(F* f) {
    return reinterpret_cast<void*>(f);
}

// Manager pointer stored in an original .rdata / .refptr slot.
#define MGR_AT(VA) (GB_G(FnManager const, VA))
#define PTR_AT(VA) (GB_G(void* const, VA))
#define LEN_ERR(VA) (GB_GP(const char, VA))

// Inline basic_string pieces as the original expands them.
inline void StrInitEmpty(RawString* s) {
    s->buf[0] = 0;
    s->p = s->buf;
    s->len = 0;
}
inline void StrDisposeInline(RawString* s) {
    if (s->p != s->buf) ::operator delete(s->p, s->cap + 1);
}
// Move-construct dst from src (src is left empty), as operator+ results are
// moved into the next temporary.
inline void StrMoveConstruct(RawString* dst, RawString* src) {
    dst->p = dst->buf;
    if (src->p == src->buf) {
        std::memcpy(dst->buf, src->buf, src->len + 1);
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
    }
    dst->len = src->len;
    src->p = src->buf;
    src->buf[0] = 0;
    src->len = 0;
}
// operator+ append step: length_error check, then _M_append.
inline RawString* StrAppendChecked(RawString* s, const char* p, std::uint64_t n, const char* what) {
    if (kStrMax - s->len < n) sub_140b99a30(what);
    return sub_140ad2390(s, p, n);
}

// A string temporary whose destructor runs on normal and exceptional exit.
struct ScopedStr {
    RawString s;
    ScopedStr() { StrInitEmpty(&s); }
    ~ScopedStr() { StrDisposeInline(&s); }
    ScopedStr(const ScopedStr&) = delete;
    ScopedStr& operator=(const ScopedStr&) = delete;
};

}  // namespace

// ============================================================================
// boost::signals2 slot destructor (25 identical LTO copies in this batch):
// ~slot() { ~boost::function (+0x18 vtable|trivial-bit, functor +0x20);
//           ~vector<tracked variant> (+0x00 begin, +0x08 end, +0x10 cap) }.
// Variant (24 bytes): which = w ^ (w >> 31); 0/1 = weak_ptr (pn at +0x10),
// 2 = foreign_void_weak_ptr (impl pointer at +0x08, virtual deleting dtor).
// ============================================================================
namespace gt::signals {

void SlotDestroy(void* self) {
    auto* s = static_cast<std::uint8_t*>(self);
    std::uint64_t vt = GB_FIELD(std::uint64_t, s, 0x18);
    if (vt != 0 && (vt & 1) == 0) {
        using BoostMgr = void (*)(void*, void*, int);
        BoostMgr m = *reinterpret_cast<BoostMgr*>(vt & ~std::uint64_t{1});
        if (m) m(s + 0x20, s + 0x20, 2);  // destroy_functor_tag
    }
    std::uint8_t* end = GB_FIELD(std::uint8_t*, s, 0x8);
    std::uint8_t* it = GB_FIELD(std::uint8_t*, s, 0x0);
    for (; it != end; it += 24) {
        std::int32_t w = GB_FIELD(std::int32_t, it, 0);
        std::int32_t which = w ^ (w >> 31);
        if (which == 2) {
            void* impl = GB_FIELD(void*, it, 0x8);
            if (impl) GB_VCALL(void(void*), impl, 0x8)(impl);
        } else {
            void* pn = GB_FIELD(void*, it, 0x10);
            if (pn && __atomic_sub_fetch(&GB_FIELD(std::int32_t, pn, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
                auto destroy = GB_VCALL(void(void*), pn, 0x18);
                if (reinterpret_cast<void*>(destroy) == FP(&sub_1400014a0))
                    GB_VCALL(void(void*), pn, 0x8)(pn);  // delete this
                else
                    destroy(pn);
            }
        }
    }
    std::uint8_t* begin = GB_FIELD(std::uint8_t*, s, 0x0);
    if (begin) ::operator delete(begin, static_cast<std::size_t>(GB_FIELD(std::uint8_t*, s, 0x10) - begin));
}

}  // namespace gt::signals

GB_HOOK(0x14000ecb0, gt::signals::SlotDestroy)
GB_HOOK(0x14000edd0, gt::signals::SlotDestroy)
GB_HOOK(0x14000eef0, gt::signals::SlotDestroy)
GB_HOOK(0x14000f010, gt::signals::SlotDestroy)
GB_HOOK(0x14000f740, gt::signals::SlotDestroy)
GB_HOOK(0x14000f860, gt::signals::SlotDestroy)
GB_HOOK(0x14000f980, gt::signals::SlotDestroy)
GB_HOOK(0x14000faa0, gt::signals::SlotDestroy)
GB_HOOK(0x14000fbc0, gt::signals::SlotDestroy)
GB_HOOK(0x14000fce0, gt::signals::SlotDestroy)
GB_HOOK(0x14000fe00, gt::signals::SlotDestroy)
GB_HOOK(0x14000ff20, gt::signals::SlotDestroy)
GB_HOOK(0x140010400, gt::signals::SlotDestroy)
GB_HOOK(0x140010520, gt::signals::SlotDestroy)
GB_HOOK(0x140010640, gt::signals::SlotDestroy)
GB_HOOK(0x140010760, gt::signals::SlotDestroy)
GB_HOOK(0x140010880, gt::signals::SlotDestroy)
GB_HOOK(0x1400109a0, gt::signals::SlotDestroy)
GB_HOOK(0x140010ac0, gt::signals::SlotDestroy)
GB_HOOK(0x140010be0, gt::signals::SlotDestroy)
GB_HOOK(0x140015cc0, gt::signals::SlotDestroy)
GB_HOOK(0x140015de0, gt::signals::SlotDestroy)
GB_HOOK(0x140015f00, gt::signals::SlotDestroy)
GB_HOOK(0x140016020, gt::signals::SlotDestroy)

// ============================================================================
// Small destructors.
// ============================================================================
namespace gt::world {

// 0x14000dda0: { ?, std::string +0x08, std::string +0x28, std::function +0x48 }
void Dtor_14000dda0(void* self) {
    auto* s = static_cast<std::uint8_t*>(self);
    DestroyFn(reinterpret_cast<RawFunction*>(s + 0x48));
    StrDisposeInline(reinterpret_cast<RawString*>(s + 0x28));
    StrDisposeInline(reinterpret_cast<RawString*>(s + 0x08));
}

}  // namespace gt::world
GB_HOOK(0x14000dda0, gt::world::Dtor_14000dda0)

namespace gt::audio {

// 0x140010d00: two std::function members at +0x20 and +0x00.
void Dtor_140010d00(void* self) {
    auto* s = static_cast<std::uint8_t*>(self);
    DestroyFn(reinterpret_cast<RawFunction*>(s + 0x20));
    DestroyFn(reinterpret_cast<RawFunction*>(s + 0x00));
}

}  // namespace gt::audio
GB_HOOK(0x140010d00, gt::audio::Dtor_140010d00)

namespace gt::app {

// 0x140015c90: deleting destructor of the App object (0x115f0 bytes).
void App_DeletingDtor(void* self) {
    sub_140014ff0(self);
    ::operator delete(self, 0x115f0);
}

}  // namespace gt::app
GB_HOOK(0x140015c90, gt::app::App_DeletingDtor)

// ============================================================================
// 0x14000cd80: packet dispatch (packet type at +0x18, sub-type at +0x10,
// string at +0x2c8).  Types 0/{13,18,48,49} and 1/8 are handled through a
// handler object of 14 std::function; everything else goes to 0x1405c2b90.
// ============================================================================
namespace gt::world {
namespace {
struct FrameCD80 {               // original rsp offsets in comments
    std::uint64_t a1_50;         // 0x50
    std::uint64_t z58;           // 0x58
    std::uint64_t z60;           // 0x60
    std::uint8_t b68;            // 0x68
    std::uint8_t pad69[7];
    std::uint64_t p70[2];        // 0x70  {&z58, &z60}
    std::uint64_t tmp80[4];      // 0x80  {a1,0,0} or std::string result
    std::int32_t type_a0;        // 0xa0
    std::int32_t sub_a4;         // 0xa4
    RawString str;               // 0xa8
    std::uint64_t pad_c8;        // 0xc8
    RawFunction f[14];           // 0xd0
};
static_assert(offsetof(FrameCD80, p70) == 0x70 - 0x50);
static_assert(offsetof(FrameCD80, tmp80) == 0x80 - 0x50);
static_assert(offsetof(FrameCD80, type_a0) == 0xa0 - 0x50);
static_assert(offsetof(FrameCD80, str) == 0xa8 - 0x50);
static_assert(offsetof(FrameCD80, f) == 0xd0 - 0x50);
}  // namespace

void HandlePacket_14000cd80(void* a1, void* a2) {
    FrameCD80 fr;
    char flags[4];  // 0x4c..0x4f
    std::uint32_t type = GB_FIELD(std::uint32_t, a2, 0x18);
    std::uint32_t sub = GB_FIELD(std::uint32_t, a2, 0x10);
    StrInitEmpty(&fr.str);
    fr.type_a0 = static_cast<std::int32_t>(type);
    fr.sub_a4 = static_cast<std::int32_t>(sub);

    bool handled;
    if (type == 0)
        handled = sub <= 0x31 && ((0x3000000042000ull >> sub) & 1);
    else
        handled = type == 1 && sub == 8;
    if (!handled) {
        try {
            sub_1405c2b90(a1, a2);
        } catch (...) {
            sub_140acf650(&fr.str);
            throw;
        }
        StrDisposeInline(&fr.str);
        return;
    }

    try {
        sub_140ad2440(&fr.str, reinterpret_cast<const RawString*>(static_cast<std::uint8_t*>(a2) + 0x2c8));
        fr.z58 = 0;
        fr.b68 = 0;
        fr.p70[0] = U(&fr.z58);
        fr.p70[1] = U(&fr.z60);
        fr.z60 = 0;
        fr.a1_50 = U(a1);
        ZeroFn(&fr.f[0]);
        ZeroFn(&fr.f[1]);
        fr.tmp80[0] = U(a1);
        fr.tmp80[1] = 0;
        fr.tmp80[2] = 0;
        SetFn(&fr.f[2], U(a1), 0, MGR_AT(0x140ba7488), FP(&sub_14009b370));
        SetFn(&fr.f[3], 0, 0, MGR_AT(0x140ba7490), FP(&sub_14009b7b0));
        SetFn(&fr.f[4], 0, 0, MGR_AT(0x140ba7498), FP(&sub_14009ac70));
        SetFn(&fr.f[5], 0, 0, MGR_AT(0x140ba74a0), FP(&sub_14009b7d0));
        SetFn(&fr.f[6], U(a1), 0, MGR_AT(0x140ba74a8), FP(&sub_1400982e0));
        ZeroFn(&fr.f[7]);
        ZeroFn(&fr.f[8]);
        ZeroFn(&fr.f[9]);
        ZeroFn(&fr.f[10]);
        ZeroFn(&fr.f[11]);
        ZeroFn(&fr.f[12]);
        ZeroFn(&fr.f[13]);
        try {
            auto* heap = static_cast<std::uint64_t*>(::operator new(0x20));
            heap[0] = U(&fr.z58);
            heap[1] = U(a1);
            heap[2] = U(&fr.p70);
            heap[3] = U(&fr.z60);
            SetFn(&fr.f[7], U(heap), 0, MGR_AT(0x140ba74b0), FP(&sub_140099740));
            SetFn(&fr.f[8], U(&fr.z58), U(&fr.p70), MGR_AT(0x140ba74b8), FP(&sub_140099490));
            SetFn(&fr.f[9], U(&fr.a1_50), 0, MGR_AT(0x140ba74c0), FP(&sub_140098370));
            SetFn(&fr.f[10], U(&fr.a1_50), 0, MGR_AT(0x140ba74c8), FP(&sub_140098420));
            SetFn(&fr.f[11], U(&fr.a1_50), 0, MGR_AT(0x140ba74d0), FP(&sub_1400984e0));
            SetFn(&fr.f[12], U(a1), 0, MGR_AT(0x140ba74d8), FP(&sub_1400985b0));
            SetFn(&fr.f[13], U(a1), 0, MGR_AT(0x140ba74e0), FP(&sub_14009ba10));

            bool call_default = false;
            bool f13_known_manager = false;
            if (fr.type_a0 != 0) {
                if (fr.type_a0 == 1 && fr.sub_a4 == 8) {
                    if (!sub_140098370(&fr.f[9]) || !sub_140098420(&fr.f[10]))
                        f13_known_manager = true;
                    else if (sub_1400984e0(&fr.f[11]) != 0)
                        call_default = true;
                    else
                        f13_known_manager = true;
                } else {
                    call_default = true;
                }
            } else {
                std::int32_t st = fr.sub_a4;
                if (st > 0x2f) {
                    if (st == 0x30) {
                        if (sub_1400985b0(&fr.f[12]))
                            sub_14009ba10(&fr.f[13], &flags[3], fr.tmp80);
                        call_default = true;
                    } else if (st == 0x31) {
                        sub_1408578f0(&fr.type_a0, &fr.f[0]);
                    } else {
                        call_default = true;
                    }
                } else if (st == 0xd) {
                    RawString* tmp = reinterpret_cast<RawString*>(fr.tmp80);
                    sub_14009b370(tmp, &fr.f[2], &fr.str);
                    try {
                        flags[0] = 0;
                        flags[1] = 0;
                        flags[2] = 0;
                        flags[3] = 0;
                        CheckFn(&fr.f[4]);
                        Inv<void(RawFunction*, RawString*, char*, char*, char*, char*)>(&fr.f[4])(
                            &fr.f[4], tmp, &flags[0], &flags[1], &flags[2], &flags[3]);
                    } catch (...) {
                        sub_140acf650(tmp);
                        throw;
                    }
                    sub_140acf650(tmp);
                } else if (st == 0x12) {
                    sub_1408578f0(&fr.type_a0, &fr.f[0]);
                } else {
                    call_default = true;
                }
            }
            if (call_default) sub_1405c2b90(a1, a2);
            if (f13_known_manager) {
                sub_140098600(&fr.f[13], &fr.f[13], 3);
                DestroyFnsReverse(fr.f, 13);
            } else {
                DestroyFnsReverse(fr.f, 14);
            }
        } catch (...) {
            DestroyFnsReverse(fr.f, 14);
            throw;
        }
    } catch (...) {
        sub_140acf650(&fr.str);
        throw;
    }
    StrDisposeInline(&fr.str);
}

}  // namespace gt::world
GB_HOOK(0x14000cd80, gt::world::HandlePacket_14000cd80)

// ============================================================================
// 0x14000d800: two handler blocks of 8 std::function each (rsp+0x40, +0x140).
// ============================================================================
namespace gt::world {

void Run_14000d800(void* a1) {
    RawFunction a[8];  // rsp+0x40
    RawFunction b[8];  // rsp+0x140 (directly follows a in the original frame)
    const std::uint64_t self = U(a1);
    const std::uint64_t sub = self + 0xdc00;
    for (int i = 0; i < 8; ++i) ZeroFn(&a[i]);
    a[4].functor[0] = self;
    a[7].functor[0] = self;
    SetFn(&b[0], 0, 0, MGR_AT(0x140ba74e8), FP(&sub_140168d40));
    SetFn(&b[1], sub, 0, MGR_AT(0x140ba74f0), FP(&sub_140168d80));
    SetFn(&b[2], sub, 0, MGR_AT(0x140ba74f8), FP(&sub_14016b3c0));
    SetFn(&b[3], sub, 0, MGR_AT(0x140ba7500), FP(&sub_14016c070));
    SetFn(&b[4], self, 0, MGR_AT(0x140d06270), PTR_AT(0x140d06280));
    SetFn(&b[5], sub, 0, MGR_AT(0x140ba7508), FP(&sub_14016c080));
    SetFn(&b[6], 0, 0, MGR_AT(0x140d06230), PTR_AT(0x140d06240));
    SetFn(&b[7], self, 0, MGR_AT(0x140d06250), PTR_AT(0x140d06260));
    try {
        if (!sub_140168d40(&b[0])) {
            sub_14009bac0(&b[4]);
        } else {
            void* b4_inv;
            if (!sub_140168d80(&b[1])) {
                b4_inv = PTR_AT(0x140d06280);
            } else {
                sub_14016b3c0(&b[2]);
                CheckFn(&b[3]);
                Inv<void(RawFunction*)>(&b[3])(&b[3]);
                CheckFn(&b[4]);
                b4_inv = b[4].invoker;
            }
            reinterpret_cast<void (*)(RawFunction*)>(b4_inv)(&b[4]);
            CheckFn(&b[5]);
            Inv<void(RawFunction*)>(&b[5])(&b[5]);
        }
        CheckFn(&b[6]);
        Inv<void(RawFunction*)>(&b[6])(&b[6]);
        CheckFn(&b[7]);
        Inv<void(RawFunction*)>(&b[7])(&b[7]);
    } catch (...) {
        sub_140b6d130(b);
        sub_140b6d130(a);
        throw;
    }
    DestroyFnsReverse(b, 8);
    DestroyFnsReverse(a, 8);
}

}  // namespace gt::world
GB_HOOK(0x14000d800, gt::world::Run_14000d800)

// ============================================================================
// 0x14000de10: one-shot handler guarded by the byte at +0xd280.
// ============================================================================
namespace gt::world {
namespace {
struct FrameDE10 {             // base = rsp+0x40
    std::uint64_t z40;         // 0x40
    std::uint64_t slot48;      // 0x48
    std::uint8_t pad50[4];     // 0x50
    std::uint8_t z54[8];       // 0x54 (unaligned u64)
    std::uint8_t b5c;          // 0x5c
    std::uint8_t pad5d[3];
    std::uint64_t p60[2];      // 0x60 {&z40, &z54}
    std::uint64_t t70[4];      // 0x70 temp / std::string
    RawFunction f[9];          // 0x90 .. 0x1b0
};
static_assert(offsetof(FrameDE10, z54) == 0x54 - 0x40);
static_assert(offsetof(FrameDE10, p60) == 0x60 - 0x40);
static_assert(offsetof(FrameDE10, t70) == 0x70 - 0x40);
static_assert(offsetof(FrameDE10, f) == 0x90 - 0x40);
}  // namespace

void Run_14000de10(void* a1) {
    auto* self = static_cast<std::uint8_t*>(a1);
    if (self[0xd280] == 0) return;
    alignas(16) FrameDE10 fr;
    char alloc3f;
    RawFunction* f = fr.f;
    ZeroFn(&f[8]);
    SetFn(&f[0], 0, 0, MGR_AT(0x140ba7510), FP(&sub_140098640));
    SetFn(&f[1], 0, 0, MGR_AT(0x140ba7518), FP(&sub_14009adb0));
    SetFn(&f[2], 0, 0, MGR_AT(0x140ba7520), FP(&sub_1400a09a0));
    self[0xd280] = 0;
    ZeroFn(&f[3]);
    ZeroFn(&f[4]);
    ZeroFn(&f[5]);
    ZeroFn(&f[6]);
    ZeroFn(&f[7]);
    fr.z40 = 0;
    std::memset(fr.z54, 0, 8);
    fr.b5c = 0;
    fr.p60[0] = U(&fr.z40);
    fr.p60[1] = U(&fr.z54[0]);
    fr.t70[0] = 0;
    fr.t70[1] = 0;
    fr.t70[2] = 0;
    try {
        auto* heap = static_cast<std::uint64_t*>(::operator new(0x20));
        fr.t70[0] = U(heap);
        heap[0] = U(&fr.z40);
        heap[1] = U(a1);
        heap[2] = U(&fr.p60);
        heap[3] = U(&fr.z54[0]);
        SetFn(&f[3], fr.t70[0], fr.t70[1], MGR_AT(0x140ba7528), FP(&sub_140099430));
        SetFn(&f[4], U(&fr.z40), U(&fr.p60), MGR_AT(0x140ba7530), FP(&sub_140099500));
        SetFn(&f[5], 0, 0, MGR_AT(0x140ba7538), FP(&sub_14009b8f0));
        SetFn(&f[6], 0, 0, MGR_AT(0x140ba7540), FP(&sub_14009ba30));
        SetFn(&f[7], 0, 0, MGR_AT(0x140ba7548), FP(&sub_140098780));

        if (sub_140098640(&f[0]) == 1) {
            if (sub_14009adb0(&f[1]) != 0) {
                CheckFn(&f[1]);
                std::uint64_t v_rsi = Inv<std::uint64_t(RawFunction*)>(&f[1])(&f[1]);
                CheckFn(&f[2]);
                std::uint64_t v2 = Inv<std::uint64_t(RawFunction*)>(&f[2])(&f[2]);
                RawString* s70 = reinterpret_cast<RawString*>(fr.t70);
                sub_140075c40(s70, GB_GP(const char, 0x140ba6920), &alloc3f);  // "music_vol"
                std::uint8_t* res;
                try {
                    fr.slot48 = v2;
                    CheckFn(&f[3]);
                    res = Inv<std::uint8_t*(RawFunction*, std::uint64_t*, RawString*)>(&f[3])(
                        &f[3], &fr.slot48, s70);
                } catch (...) {
                    sub_140acf650(s70);
                    throw;
                }
                sub_140acf650(s70);
                float value;
                if (GB_FIELD(std::int32_t, res, 0) == 0) {
                    GB_FIELD(std::uint64_t, res, 0) = 1;
                    if (res[8] == 0) {
                        value = 0.0f;
                    } else {
                        CheckFn(&f[4]);
                        Inv<void(RawFunction*, std::uint8_t*)>(&f[4])(&f[4], res);
                        value = GB_FIELD(float, res, 4);
                    }
                } else {
                    value = GB_FIELD(float, res, 4);
                }
                fr.t70[0] = v_rsi;
                std::memcpy(&fr.slot48, &value, 4);
                CheckFn(&f[5]);
                Inv<void(RawFunction*, std::uint64_t*, std::uint64_t*)>(&f[5])(&f[5], &fr.t70[0], &fr.slot48);
                CheckFn(&f[1]);
                fr.t70[0] = Inv<std::uint64_t(RawFunction*)>(&f[1])(&f[1]);
                CheckFn(&f[6]);
                Inv<void(RawFunction*, std::uint64_t*)>(&f[6])(&f[6], &fr.t70[0]);
            }
            if (f[8].manager) {
                using SetName = void(RawFunction*, std::uint64_t*);
                fr.t70[0] = U(GB_GP(const char, 0x140ba692a));  // "FishList"
                Inv<SetName>(&f[8])(&f[8], &fr.t70[0]);
                fr.t70[0] = U(GB_GP(const char, 0x140ba6933));  // "AvatarRenderData"
                CheckFn(&f[8]);
                Inv<SetName>(&f[8])(&f[8], &fr.t70[0]);
                fr.t70[0] = U(GB_GP(const char, 0x140ba6944));  // "ParticleSystem"
                CheckFn(&f[8]);
                Inv<SetName>(&f[8])(&f[8], &fr.t70[0]);
                fr.t70[0] = U(GB_GP(const char, 0x140ba6953));  // "WorldCamera"
                CheckFn(&f[8]);
                Inv<SetName>(&f[8])(&f[8], &fr.t70[0]);
                fr.t70[0] = U(GB_GP(const char, 0x140ba695f));  // "SteamManager"
                CheckFn(&f[8]);
                Inv<SetName>(&f[8])(&f[8], &fr.t70[0]);
                DestroyFn(&f[8]);
            }
        }
    } catch (...) {
        DestroyFnsReverse(f, 9);
        throw;
    }
    DestroyFnsReverse(f, 8);
}

}  // namespace gt::world
GB_HOOK(0x14000de10, gt::world::Run_14000de10)

// ============================================================================
// 0x14000e630: tile-sheet error reporting.
//   empty name : "Error, can't locate tile " + to_string(item) + " data"
//   otherwise  : "Can't load tilesheet " + name
//                + "... using temp tilesheet for item " + to_string(item)
// then 0x14012ad30(self+0xdc00, msg) when `show` or the name is non-empty,
// else LogMsg("%s", msg).
// ============================================================================
namespace gt::world {

void ReportTileSheetError(void* self, std::uint8_t show, int item, RawString* name) {
    const char* append_err = LEN_ERR(0x140ba6986);  // "basic_string::append"
    ScopedStr msg;  // rsp+0x30
    if (name->len == 0) {
        ScopedStr n;  // rsp+0x90
        sub_140001770(&n.s, item);
        RawString* r = sub_140acf670(&n.s, 0, 0, GB_GP(const char, 0x140ba696c), 25);
        ScopedStr t;  // rsp+0x50
        StrMoveConstruct(&t.s, r);
        r = StrAppendChecked(&t.s, GB_GP(const char, 0x140ba699b), 5, append_err);  // " data"
        StrMoveConstruct(&msg.s, r);
    } else {
        ScopedStr n;  // rsp+0x70
        sub_140001770(&n.s, item);
        std::uint64_t nlen = name->len;
        const char* nptr = name->p;
        ScopedStr s;  // rsp+0xb0
        sub_140ad2260(&s.s, nlen + 21);
        StrAppendChecked(&s.s, GB_GP(const char, 0x140ba69a1), 21, append_err);  // "Can't load tilesheet "
        StrAppendChecked(&s.s, nptr, nlen, append_err);
        RawString* r = StrAppendChecked(&s.s, GB_GP(const char, 0x140ba69b8), 34, append_err);
        ScopedStr t;  // rsp+0x90
        StrMoveConstruct(&t.s, r);
        // operator+(string&&, string&&)
        std::uint64_t total = t.s.len + n.s.len;
        std::uint64_t tcap = t.s.p == t.s.buf ? 15 : t.s.cap;
        std::uint64_t ncap = n.s.p == n.s.buf ? 15 : n.s.cap;
        if (total > tcap && total <= ncap) {
            r = sub_140acf670(&n.s, 0, 0, t.s.p, t.s.len);
        } else {
            r = StrAppendChecked(&t.s, n.s.p, n.s.len, append_err);
        }
        StrMoveConstruct(&msg.s, r);
    }
    if (show != 0 || name->len != 0)
        sub_14012ad30(static_cast<std::uint8_t*>(self) + 0xdc00, &msg.s);
    else
        sub_140305160(GB_GP(const char, 0x140ba69db), msg.s.p);  // "%s"
}

}  // namespace gt::world
GB_HOOK(0x14000e630, gt::world::ReportTileSheetError)

// ============================================================================
// 0x14000f130: invoke handler[1]("order_" + to_string(value)), then handler[4]().
// ============================================================================
namespace gt::world {

void SendOrder_14000f130(void** a1, int value) {
    RawFunction f[8];  // rsp+0x120
    const std::uint64_t obj = U(*a1);
    for (int i = 0; i < 8; ++i) ZeroFn(&f[i]);
    SetFn(&f[1], obj, 0, MGR_AT(0x140ba7620), FP(&sub_14009bbf0));
    SetFn(&f[4], obj, 0, MGR_AT(0x140ba7628), FP(&sub_14009bb40));
    try {
        {
            // std::to_string(int) as expanded inline by the original.
            std::uint32_t neg = static_cast<std::uint32_t>(value) >> 31;
            std::uint32_t uval = value < 0 ? 0u - static_cast<std::uint32_t>(value) : static_cast<std::uint32_t>(value);
            std::uint32_t ndig = 1;
            for (std::uint32_t v = uval;;) {
                if (v < 10) break;
                if (v < 100) { ndig += 1; break; }
                if (v < 1000) { ndig += 2; break; }
                if (v < 10000) { ndig += 3; break; }
                v /= 10000u;
                ndig += 4;
            }
            std::uint32_t total = neg + ndig;
            ScopedStr s;  // rsp+0x30
            sub_140ad2260(&s.s, total);
            s.s.p[0] = '-';
            char* first = s.s.p + neg;
            std::uint32_t v = uval;
            std::uint32_t pos = ndig;
            while (v >= 10) {
                first[--pos] = static_cast<char>('0' + v % 10);
                v /= 10;
            }
            first[0] = static_cast<char>('0' + v);
            s.s.p[total] = 0;
            s.s.len = total;
            RawString* r = sub_140acf670(&s.s, 0, 0, GB_GP(const char, 0x140ba69de), 6);  // "order_"
            ScopedStr tmp;  // rsp+0x50
            StrMoveConstruct(&tmp.s, r);
            CheckFn(&f[1]);
            Inv<void(RawFunction*, RawString*)>(&f[1])(&f[1], &tmp.s);
        }
        CheckFn(&f[4]);
        Inv<void(RawFunction*)>(&f[4])(&f[4]);
    } catch (...) {
        sub_140b6d216(f);
        throw;
    }
    DestroyFnsReverse(f, 8);
}

}  // namespace gt::world
GB_HOOK(0x14000f130, gt::world::SendOrder_14000f130)

// ============================================================================
// 0x140010040: "GetApp/SendPacketRaw" - builds a 56-byte game packet
// (type 0x21) on the stack and sends it through a handler of 7 std::function.
// ============================================================================
namespace gt::enet {
namespace {
struct FrameSendRaw {            // base = rsp+0x70
    std::uint8_t packet[0x38];   // 0x70
    std::uint8_t* packet_ptr;    // 0xa8
    std::uint8_t* vec_begin;     // 0xb0
    std::uint8_t* vec_end;       // 0xb8
    std::uint8_t* vec_cap;       // 0xc0
    std::uint64_t pad_c8;        // 0xc8
    RawFunction f[7];            // 0xd0
};
static_assert(offsetof(FrameSendRaw, packet_ptr) == 0xa8 - 0x70);
static_assert(offsetof(FrameSendRaw, vec_begin) == 0xb0 - 0x70);
static_assert(offsetof(FrameSendRaw, f) == 0xd0 - 0x70);
}  // namespace

void SendPacketRaw(void** a1, char b3, int v2c, std::uint32_t v4, std::uint32_t v8, std::uint32_t v30,
                   int v14, float v28) {
    alignas(16) FrameSendRaw fr;
    std::int32_t arg24;              // rsp+0x24
    std::uint64_t arg28;             // rsp+0x28
    alignas(16) std::uint8_t copy30[0x38];  // rsp+0x30

    std::memset(fr.packet, 0, sizeof(fr.packet));
    fr.packet_ptr = fr.packet;
    fr.vec_begin = nullptr;
    fr.vec_end = nullptr;
    fr.vec_cap = nullptr;
    SetFn(&fr.f[0], 0, 0, MGR_AT(0x140ba7630), FP(&sub_140099180));
    SetFn(&fr.f[1], 0, 0, MGR_AT(0x140ba7638), FP(&sub_1400991c0));
    ZeroFn(&fr.f[2]);
    ZeroFn(&fr.f[3]);
    ZeroFn(&fr.f[4]);
    SetFn(&fr.f[5], U(*a1), 0, MGR_AT(0x140ba7640), FP(&sub_1400a3110));
    ZeroFn(&fr.f[6]);
    fr.packet[0] = 0x21;
    fr.packet[3] = static_cast<std::uint8_t>(b3);
    GB_FIELD(std::uint32_t, fr.packet, 0x04) = v4;
    GB_FIELD(std::uint32_t, fr.packet, 0x08) = v8;
    GB_FIELD(std::int32_t, fr.packet, 0x2c) = v2c;
    GB_FIELD(std::int32_t, fr.packet, 0x14) = v14;
    GB_FIELD(float, fr.packet, 0x28) = v28;
    GB_FIELD(std::uint32_t, fr.packet, 0x30) = v30;
    try {
        sub_140846770(1, GB_GP(const char, 0x140ba69e5));  // "GetApp/SendPacketRaw"
        CheckFn(&fr.f[0]);
        std::uint64_t r = Inv<std::uint64_t(RawFunction*)>(&fr.f[0])(&fr.f[0]);
        std::memcpy(copy30, fr.packet_ptr, 0x38);
        arg28 = r;
        CheckFn(&fr.f[1]);
        r = Inv<std::uint64_t(RawFunction*, std::uint64_t*)>(&fr.f[1])(&fr.f[1], &arg28);
        arg24 = 4;
        arg28 = r;
        CheckFn(&fr.f[5]);
        Inv<void(RawFunction*, std::int32_t*, std::uint8_t*, std::uint64_t*)>(&fr.f[5])(
            &fr.f[5], &arg24, copy30, &arg28);
    } catch (...) {
        if (fr.vec_begin)
            ::operator delete(fr.vec_begin, static_cast<std::size_t>(fr.vec_cap - fr.vec_begin));
        sub_140b6d2fc(fr.f);
        throw;
    }
    if (fr.vec_begin) ::operator delete(fr.vec_begin, static_cast<std::size_t>(fr.vec_cap - fr.vec_begin));
    DestroyFnsReverse(fr.f, 7);
}

}  // namespace gt::enet
GB_HOOK(0x140010040, gt::enet::SendPacketRaw)

// ============================================================================
// 0x140010d40: constructor of an audio-related object (default music
// "audio/mp3/about_theme.mp3" at +0x1b8).
// ============================================================================
namespace gt::audio {

void Ctor_140010d40(void* self_) {
    auto* s = static_cast<std::uint8_t*>(self_);
#define Q(off) GB_FIELD(std::uint64_t, s, off)
#define B(off) GB_FIELD(std::uint8_t, s, off)
    Q(0x0) = 0;
    Q(0x8) = 0;
    std::uint64_t* cnt;
    try {
        cnt = static_cast<std::uint64_t*>(::operator new(0x18));
    } catch (...) {
        // boost::detail::shared_count(p): catch(...) { delete p; throw; } (p is
        // null), then the constructor's cleanup releases +0x8 (still null).
        if (Q(0x8)) sub_140001a90(reinterpret_cast<void*>(Q(0x8)));
        throw;
    }
    cnt[2] = 0;
    cnt[1] = 0x100000001ull;
    Q(0x8) = U(cnt);
    cnt[0] = U(GB_G(std::uint8_t* const, 0x140d08500) + 0x10);
    try {
        sub_140081e00(s + 0x10);
        try {
            Q(0x38) = 0;
            Q(0x40) = 0;
            Q(0x58) = 0;
            Q(0x60) = 0;
            Q(0x28) = 0;
            Q(0x30) = 0;
            Q(0x48) = 0;
            Q(0x50) = 0;
            sub_140083290(s + 0x68);
            try {
                Q(0x80) = 0;
                Q(0xc0) = U(s + 0xd0);
                Q(0x138) = U(s + 0x148);
                Q(0x178) = U(s + 0x188);
                Q(0x198) = U(s + 0x1a8);
                Q(0x88) = 0;
                Q(0xb0) = 0;
                Q(0xb8) = 0;
                B(0xd0) = 0;
                Q(0xc8) = 0;
                Q(0x130) = 0;
                B(0x148) = 0;
                Q(0x140) = 0;
                B(0x158) = 0;
                Q(0x170) = 0;
                B(0x188) = 0;
                Q(0x180) = 0;
                B(0x1a8) = 0;
                Q(0x1a0) = 0;
                Q(0x1b8) = U(s + 0x1c8);
                for (int off = 0x90; off < 0xb0; off += 8) Q(off) = 0;
                for (int off = 0xe0; off < 0x130; off += 8) Q(off) = 0;
                Q(0x160) = 0;
                Q(0x168) = 0;
                std::uint64_t cap = 0x19;
                char* p = sub_140ad2550(reinterpret_cast<RawString*>(s + 0x1b8), &cap, 0);
                Q(0x1b8) = U(p);
                Q(0x1c8) = cap;
                std::memcpy(p, GB_GP(const char, 0x140ba7650), 25);  // "audio/mp3/about_theme.mp3"
                reinterpret_cast<char*>(Q(0x1b8))[cap] = 0;
                Q(0x1c0) = cap;
            } catch (...) {
                sub_140acf650(reinterpret_cast<RawString*>(s + 0x198));
                sub_140acf650(reinterpret_cast<RawString*>(s + 0x178));
                sub_1400859a0(s + 0x160);
                sub_140acf650(reinterpret_cast<RawString*>(s + 0x138));
                if (Q(0x120)) ::operator delete(reinterpret_cast<void*>(Q(0x120)), Q(0x130) - Q(0x120));
                {
                    std::uint64_t end = Q(0xe8);
                    for (std::uint64_t it = Q(0xe0); it != end; it += 0x10) {
                        void* e = reinterpret_cast<void*>(GB_FIELD(std::uint64_t, it, 0));
                        if (e) {
                            sub_1405f0550(e);
                            ::operator delete(e, 0xf8);
                        }
                    }
                }
                if (Q(0xe0)) ::operator delete(reinterpret_cast<void*>(Q(0xe0)), Q(0xf0) - Q(0xe0));
                sub_140acf650(reinterpret_cast<RawString*>(s + 0xc0));
                sub_140b6d8d8(s + 0xa0);
                if (Q(0x98)) sub_1400057b0(reinterpret_cast<void*>(Q(0x98)));
                sub_14007d7e0(s + 0x88);
                Q(0x68) = U(GB_G(std::uint8_t* const, 0x140d08c20) + 0x10);
                if (Q(0x78)) sub_140001a90(reinterpret_cast<void*>(Q(0x78)));
                throw;
            }
        } catch (...) {
            DestroyFn(reinterpret_cast<RawFunction*>(s + 0x48));
            DestroyFn(reinterpret_cast<RawFunction*>(s + 0x28));
            Q(0x10) = U(GB_G(std::uint8_t* const, 0x140d08af0) + 0x10);
            if (Q(0x20)) sub_140001a90(reinterpret_cast<void*>(Q(0x20)));
            throw;
        }
    } catch (...) {
        if (Q(0x8)) sub_140001a90(reinterpret_cast<void*>(Q(0x8)));
        throw;
    }
    Q(0x1d8) = U(s + 0x1e8);
    Q(0x1f8) = U(s + 0x208);
    Q(0x228) = 0xffffffffull;
    std::memset(s + 0x244, 0, 0x10);
    std::memset(s + 0x268, 0, 0x20);
    std::memset(s + 0x290, 0, 0x20);
    B(0x1e8) = 0;
    Q(0x1e0) = 0;
    B(0x208) = 0;
    Q(0x200) = 0;
    Q(0x218) = 0;
    B(0x220) = 0;
    Q(0x230) = 0;
    Q(0x238) = 0;
    GB_FIELD(std::uint16_t, s, 0x240) = 0;
    GB_FIELD(std::uint64_t, s, 0x254) = 0;
    B(0x25c) = 0;
    GB_FIELD(std::uint32_t, s, 0x260) = 0;
    Q(0x288) = 0;
    Q(0x2b0) = 0;
    GB_FIELD(std::uint16_t, s, 0x2b8) = 0;
    B(0x2ba) = 0;
#undef Q
#undef B
}

}  // namespace gt::audio
GB_HOOK(0x140010d40, gt::audio::Ctor_140010d40)

// ============================================================================
// 0x140016140: debug description of a player (std::string returned via the
// hidden result pointer).  Map lookup netid -> player in *a2 + 0x3d38.
// ============================================================================
namespace gt::avatar {

RawString* DescribePlayer(RawString* ret, void** a2, int netid) {
    auto* base = static_cast<std::uint8_t*>(*a2);
    std::uint8_t* header = base + 0x3d38;
    std::uint8_t* x = GB_FIELD(std::uint8_t*, base, 0x3d40);
    std::uint8_t* obj = nullptr;
    if (x) {
        std::uint8_t* y = header;
        do {
            std::uint8_t* left = GB_FIELD(std::uint8_t*, x, 0x10);
            std::uint8_t* right = GB_FIELD(std::uint8_t*, x, 0x18);
            if (GB_FIELD(std::int32_t, x, 0x20) < netid) {
                x = right;
            } else {
                y = x;
                x = left;
            }
        } while (x);
        if (y != header && netid >= GB_FIELD(std::int32_t, y, 0x20))
            obj = GB_FIELD(std::uint8_t*, GB_FIELD(std::uint8_t*, y, 0x28), 0x12b8);
    }
    char buf[640];  // rsp+0x310
    if (!obj) {
        sub_140075c40(ret, GB_GP(const char, 0x140ba7724), buf);  // "actor-absent"
        return ret;
    }
    std::uint32_t v1a0 = sub_14073e870(obj + 0x1a0);
    std::uint32_t vfc = sub_14073e870(obj + 0xfc);
    std::uint32_t v1a4 = sub_14073e870(obj + 0x1a4);
    std::uint32_t v1a8 = sub_14073e870(obj + 0x1a8);
    std::uint32_t v13b8 = sub_14073e870(obj + 0x13b8);
    std::uint32_t v13b4 = sub_14073e870(obj + 0x13b4);
    std::uint32_t v98 = sub_14073e870(obj + 0x98);
    std::uint32_t v94 = sub_14073e870(obj + 0x94);
    std::uint32_t v90 = sub_14073e870(obj + 0x90);
    std::uint32_t va4 = sub_14073e870(obj + 0xa4);
    std::uint32_t v214 = sub_14073e870(obj + 0x214);
    std::uint32_t ve8 = sub_14073e870(obj + 0xe8);
    std::uint32_t ve4 = sub_14073e870(obj + 0xe4);
    std::uint32_t v100 = sub_14073e870(obj + 0x100);
    std::uint32_t vf0 = sub_14073e870(obj + 0xf0);
    std::uint32_t v8 = sub_14073e870(obj + 0x8);
    std::uint32_t v4 = sub_14073e870(obj + 0x4);
    auto u16 = [obj](int off) -> std::uint32_t { return GB_FIELD(std::uint16_t, obj, off); };
    sub_1409d5840(buf, 0x280, GB_GP(const char, 0x140ba7738), v4, v8, vf0, v100, ve4, ve8, v214, va4,
                  static_cast<std::uint32_t>(obj[0x11c]), static_cast<std::uint32_t>(obj[0x11d]),
                  static_cast<std::uint32_t>(obj[0x11e]), v90, v94, v98, v13b4, v13b8, v1a8, v1a4, vfc,
                  u16(0x1d8), u16(0x1da), u16(0x1dc), u16(0x1de), u16(0x1e0), u16(0x1e2), u16(0x1e4),
                  u16(0x1e6), u16(0x1e8), u16(0x1ea), v1a0);

    const char* err = LEN_ERR(0x140ba780a);  // "basic_string::append"
    char alloc18f;
    ScopedStr s0;
    sub_140075c40(&s0.s, buf, &alloc18f);
    const char* flag = GB_FIELD(std::int32_t, *a2, 0xedb8) == netid ? GB_GP(const char, 0x140ba7722)   // "1"
                                                                    : GB_GP(const char, 0x140ba7720);  // "0"
    auto field = [obj](int off) -> const RawString* { return reinterpret_cast<const RawString*>(obj + off); };
    ScopedStr s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11;
    StrMoveConstruct(&s1.s, StrAppendChecked(&s0.s, GB_GP(const char, 0x140ba781f), 6, err));  // " name="
    {
        const char* p = field(0x2890)->p;
        std::uint64_t n = field(0x2890)->len;
        StrMoveConstruct(&s2.s, StrAppendChecked(&s1.s, p, n, err));
    }
    StrMoveConstruct(&s3.s, StrAppendChecked(&s2.s, GB_GP(const char, 0x140ba7826), 9, err));  // " country="
    {
        const char* p = field(0x2810)->p;
        std::uint64_t n = field(0x2810)->len;
        StrMoveConstruct(&s4.s, StrAppendChecked(&s3.s, p, n, err));
    }
    StrMoveConstruct(&s5.s, StrAppendChecked(&s4.s, GB_GP(const char, 0x140ba7830), 5, err));  // " snd="
    {
        const char* p = field(0x2830)->p;
        std::uint64_t n = field(0x2830)->len;
        StrMoveConstruct(&s6.s, StrAppendChecked(&s5.s, p, n, err));
    }
    StrMoveConstruct(&s7.s, StrAppendChecked(&s6.s, GB_GP(const char, 0x140ba7836), 1, err));  // "|"
    {
        const char* p = field(0x2850)->p;
        std::uint64_t n = field(0x2850)->len;
        StrMoveConstruct(&s8.s, StrAppendChecked(&s7.s, p, n, err));
    }
    StrMoveConstruct(&s9.s, StrAppendChecked(&s8.s, GB_GP(const char, 0x140ba7836), 1, err));  // "|"
    {
        const char* p = field(0x2870)->p;
        std::uint64_t n = field(0x2870)->len;
        StrMoveConstruct(&s10.s, StrAppendChecked(&s9.s, p, n, err));
    }
    StrMoveConstruct(&s11.s, StrAppendChecked(&s10.s, GB_GP(const char, 0x140ba7838), 9, err));  // " islocal="
    StrMoveConstruct(ret, StrAppendChecked(&s11.s, flag, 1, err));
    return ret;
}

}  // namespace gt::avatar
GB_HOOK(0x140016140, gt::avatar::DescribePlayer)

// ============================================================================
// 0x140014ff0: App::~App() (complete-object destructor; RTTI class "App",
// primary vtable 0x140ba7410, base BaseApp whose destructor is 0x1405bfad0).
// Translated member by member from the machine code (Hex-Rays mis-renders
// several of the nested owned-pointer blocks).  No landing pads.
// ============================================================================
extern "C" {
void sub_140006e40(void*);
void sub_14057ecc0(void*);
void sub_1403c5240(void*);
void sub_14039f4c0(void*);
void sub_1402dc080(void*);
void sub_1402fa4f0(void*);
void sub_140297e00(void*);
void sub_1402d2350(void*);
void sub_1405c6690(void*);  // deleting dtor the slot +0x8 is compared against
void sub_1405c65d0(void*);
void sub_14008b790(void*);
void sub_14008c2e0(void*);
void sub_1404e2a10(void*);
void sub_140007050(void*);
void sub_1401837b0(void*);
void sub_140124170(void*);
void sub_14011bc20(void*);
void sub_1400fe8b0(void*);
void sub_1400067c0(void*);
void sub_140077ce0(void*);  // _Sp_counted_base::_M_release_last_use_cold
void sub_14008b940(void*);
void sub_140007fa0(void*);
void sub_1402dc1a0(void*);
void sub_1400078d0(void*);
void sub_140298a90(void*);
void sub_140ae6750(void*);  // std::__detail::_List_node_base::_M_unhook
void sub_140007c30(void*);
void sub_1400087d0(void*);
void sub_1401d75d0(void*);
void sub_1405cd950(void*);
std::uint64_t sub_1405bfad0(void*);  // BaseApp::~BaseApp
}

namespace gt::app {
namespace {

using Byte = std::uint8_t;

inline void AppStr(Byte* s, std::uint32_t off) {  // ~basic_string at s+off
    StrDisposeInline(reinterpret_cast<RawString*>(s + off));
}
inline void AppFn(Byte* s, std::uint32_t off) {  // ~std::function at s+off
    DestroyFn(reinterpret_cast<RawFunction*>(s + off));
}
// Owned pointer to an object of 0xf8 bytes (dtor 0x1405f0550); slot not cleared.
inline void AppDel5f0550(Byte* s, std::uint32_t off) {
    void* p = GB_FIELD(void*, s, off);
    if (p) {
        sub_1405f0550(p);
        ::operator delete(p, 0xf8);
    }
}
// std::vector of 16-byte elements whose first pointer owns a 0xf8 object.
inline void AppVec16Del5f0550(Byte* s, std::uint32_t off) {
    Byte* end = GB_FIELD(Byte*, s, off + 8);
    for (Byte* it = GB_FIELD(Byte*, s, off); it != end; it += 0x10) {
        void* p = GB_FIELD(void*, it, 0);
        if (p) {
            sub_1405f0550(p);
            ::operator delete(p, 0xf8);
        }
    }
    Byte* begin = GB_FIELD(Byte*, s, off);
    if (begin) ::operator delete(begin, static_cast<std::size_t>(GB_FIELD(Byte*, s, off + 0x10) - begin));
}
// Storage release of a trivially destructible vector at s+off.
inline void AppVecStorage(Byte* s, std::uint32_t off) {
    Byte* begin = GB_FIELD(Byte*, s, off);
    if (begin) ::operator delete(begin, static_cast<std::size_t>(GB_FIELD(Byte*, s, off + 0x10) - begin));
}
inline void AppRelease1a90(Byte* s, std::uint32_t off) {
    void* p = GB_FIELD(void*, s, off);
    if (p) sub_140001a90(p);
}
// std::shared_ptr control-block release (libstdc++ _M_release, inline part).
inline void AppSpRelease(void* cb) {
    if (!cb) return;
    if (GB_FIELD(std::uint64_t, cb, 8) == 0x100000001ull) {
        GB_FIELD(std::uint64_t, cb, 8) = 0;
        GB_VCALL(void(void*), cb, 0x10)(cb);  // _M_dispose
        GB_VCALL(void(void*), cb, 0x18)(cb);  // _M_destroy
    } else if (__atomic_sub_fetch(&GB_FIELD(std::int32_t, cb, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(cb);
    }
}

}  // namespace

std::uint64_t App_Dtor(void* self) {
    Byte* s = static_cast<Byte*>(self);
    GB_FIELD(void*, s, 0) = GB_GP(void, 0x140ba7410);  // App vtable
    sub_140006e40(s + 0x112e8);
    if (GB_FIELD(std::uint32_t, s, 0x112e4) != 0) {
        using DelTex = void (*)(int, const std::uint32_t*);
        GB_G(DelTex, 0x140df4dd0)(1, &GB_FIELD(std::uint32_t, s, 0x112e4));  // glDeleteTextures (IAT)
        GB_FIELD(std::uint32_t, s, 0x112e4) = 0;
    }
    {
        void* p = GB_FIELD(void*, s, 0x112f8);
        GB_FIELD(void*, s, 0x112f8) = nullptr;
        if (p) {
            sub_14057ecc0(p);
            ::operator delete(p, 8);
        }
    }
    GB_FIELD(std::uint8_t, s, 0xbaa0) = 0;
    sub_1403c5240(s + 0xb9a8);
    sub_140006e40(s + 0xb998);
    {
        void* p = GB_FIELD(void*, s, 0xb980);
        GB_FIELD(void*, s, 0xb980) = nullptr;
        if (p) {
            sub_1405f0550(p);
            ::operator delete(p, 0xf8);
        }
    }
    GB_FIELD(std::uint8_t, s, 0xb988) = 0;
    GB_FIELD(std::uint64_t, s, 0xb98c) = 0x100000000ull;
    sub_14039f4c0(s + 0xb578);
    sub_1402dc080(s + 0xc4f0);
    sub_1402fa4f0(s + 0xc778);
    sub_140297e00(s + 0xbb38);
    sub_1402d2350(s + 0xc038);

    for (std::uint32_t off = 0x115f0; off != 0x11590;) {  // std::string[3] at 0x11590
        off -= 0x20;
        AppStr(s, off);
    }
    AppStr(s, 0x11540);
    AppStr(s, 0x11520);
    for (std::uint32_t off = 0x114e8; off != 0x11488;) {  // std::string[3] at 0x11488
        off -= 0x20;
        AppStr(s, off);
    }
    {  // vector<Obj*> at 0x11458, polymorphic owned elements
        Byte* end = GB_FIELD(Byte*, s, 0x11460);
        for (Byte* it = GB_FIELD(Byte*, s, 0x11458); it != end; it += 8) {
            void* p = GB_FIELD(void*, it, 0);
            if (!p) continue;
            auto del = GB_VCALL(void(void*), p, 0x8);
            if (reinterpret_cast<void*>(del) == FP(&sub_1405c6690)) {
                sub_1405c65d0(p);
                ::operator delete(p, 0x1a8);
            } else {
                del(p);
            }
        }
        AppVecStorage(s, 0x11458);
    }
    {  // vector<std::string> at 0x11430
        Byte* end = GB_FIELD(Byte*, s, 0x11438);
        for (Byte* it = GB_FIELD(Byte*, s, 0x11430); it != end; it += 0x20)
            StrDisposeInline(reinterpret_cast<RawString*>(it));
        AppVecStorage(s, 0x11430);
    }
    sub_14008b790(GB_FIELD(void*, s, 0x113c0));
    AppStr(s, 0x11368);
    {
        static constexpr std::uint32_t kOffs[4] = {0x11360, 0x11350, 0x11340, 0x11330};
        for (std::uint32_t off : kOffs) {
            void* p = GB_FIELD(void*, s, off);
            if (p) sub_14008c2e0(p);
        }
    }
    {
        void* p = GB_FIELD(void*, s, 0x11320);
        if (p) {
            sub_1404e2a10(p);
            ::operator delete(p, 0x10);
        }
    }
    {
        void* p = GB_FIELD(void*, s, 0x11318);
        if (p) sub_14008c2e0(p);
    }
    {
        Byte** holder = GB_FIELD(Byte**, s, 0x11308);
        if (holder) {
            Byte* o = *holder;
            if (o) {
                sub_140acf650(reinterpret_cast<RawString*>(o + 0x40));
                void* c = GB_FIELD(void*, o, 0x8);
                if (c) sub_1400057b0(c);
                ::operator delete(o, 0x60);
            }
            ::operator delete(holder, 8);
        }
    }
    {
        Byte** holder = GB_FIELD(Byte**, s, 0x11300);
        if (holder) {
            Byte* o = *holder;
            if (o) {
                sub_140acf650(reinterpret_cast<RawString*>(o + 0x98));
                Byte* end = GB_FIELD(Byte*, o, 0x48);
                for (Byte* it = GB_FIELD(Byte*, o, 0x40); it != end; it += 0x50)
                    StrDisposeInline(reinterpret_cast<RawString*>(it));
                AppVecStorage(o, 0x40);
                AppFn(o, 0x20);
                void* c = GB_FIELD(void*, o, 0x18);
                if (c) sub_1400057b0(c);
                c = GB_FIELD(void*, o, 0x8);
                if (c) sub_1400057b0(c);
                ::operator delete(o, 0xb8);
            }
            ::operator delete(holder, 8);
        }
    }
    {
        void* p = GB_FIELD(void*, s, 0x112f8);
        if (p) {
            sub_14057ecc0(p);
            ::operator delete(p, 8);
        }
    }
    sub_140007050(s + 0x112e8);
    sub_1401837b0(s + 0x11020);
    sub_140124170(s + 0xdc00);
    sub_14011bc20(s + 0xdaf8);
    AppFn(s, 0xdad8);
    sub_1400fe8b0(s + 0xd4e0);
    {
        void* c = GB_FIELD(void*, s, 0xd4c0);
        if (c) sub_1400057b0(c);
    }
    sub_140007050(s + 0xd4a0);
    AppStr(s, 0xd480);
    AppDel5f0550(s, 0xd428);
    AppDel5f0550(s, 0xd420);
    AppVec16Del5f0550(s, 0xd408);
    AppVec16Del5f0550(s, 0xd3f0);
    GB_FIELD(Byte*, s, 0xd3d0) = GB_G(Byte*, 0x140d08c20) + 0x10;
    AppRelease1a90(s, 0xd3e0);
    AppRelease1a90(s, 0xd3c8);
    sub_140007050(s + 0xd3b0);
    AppStr(s, 0xd390);
    AppDel5f0550(s, 0xd348);
    AppDel5f0550(s, 0xd340);
    AppVec16Del5f0550(s, 0xd328);
    AppRelease1a90(s, 0xd320);
    AppVecStorage(s, 0xd198);
    sub_1400067c0(s + 0xd0a0);
    AppVecStorage(s, 0xd068);
    for (Byte* e = s + 0xcfa0; e != s + 0xcbc0; e -= 0xf8) {  // 4 elements, reverse
        AppVecStorage(e, 0x38);
        StrDisposeInline(reinterpret_cast<RawString*>(e + 0x10));
        StrDisposeInline(reinterpret_cast<RawString*>(e - 0x10));
        AppSpRelease(GB_FIELD(void*, e, -0x20));
        AppSpRelease(GB_FIELD(void*, e, -0x30));
        AppSpRelease(GB_FIELD(void*, e, -0x40));
    }
    sub_14008b940(GB_FIELD(void*, s, 0xcb68));
    sub_14008b790(GB_FIELD(void*, s, 0xcb38));
    sub_14008b790(GB_FIELD(void*, s, 0xcb08));
    sub_140007fa0(s + 0xc778);
    AppFn(s, 0xc740);
    AppDel5f0550(s, 0xc738);
    AppFn(s, 0xc6b0);
    AppDel5f0550(s, 0xc698);
    sub_1402dc1a0(s + 0xc4f0);
    sub_1400078d0(s + 0xc038);
    sub_140298a90(s + 0xbb38);
    sub_140007050(s + 0xbb28);
    AppStr(s, 0xbb08);
    {
        Byte** holder = GB_FIELD(Byte**, s, 0xbab8);
        if (holder) {
            Byte* o = *holder;
            if (o) {
                Byte* owner = GB_FIELD(Byte*, o, 0xd0);
                if (owner) {
                    Byte* head = owner + 0x48;  // std::list<T*> sentinel
                    for (Byte* n = GB_FIELD(Byte*, owner, 0x48); n != head; n = GB_FIELD(Byte*, n, 0)) {
                        if (GB_FIELD(Byte*, n, 0x10) == o) {
                            GB_FIELD(std::uint64_t, owner, 0x58) -= 1;
                            sub_140ae6750(n);
                            ::operator delete(n, 0x18);
                            break;
                        }
                    }
                }
                GB_FIELD(void*, o, 0xd0) = nullptr;
                sub_1405f0550(o);
                ::operator delete(o, 0xf8);
            }
        }
    }
    {
        void* c = GB_FIELD(void*, s, 0xbac0);
        GB_FIELD(std::uint64_t, s, 0xbab8) = 0;
        GB_FIELD(std::uint64_t, s, 0xbac0) = 0;
        if (c) {
            sub_140001a90(c);
            AppRelease1a90(s, 0xbac0);  // re-read after the call, as the original
        }
    }
    AppRelease1a90(s, 0xbab0);
    sub_140007c30(s + 0xb9a8);
    sub_140007050(s + 0xb998);
    AppDel5f0550(s, 0xb980);
    AppStr(s, 0xb960);
    AppRelease1a90(s, 0xb958);
    sub_1400087d0(s + 0xb578);
    sub_1401d75d0(s + 0x2220);
    for (std::uint32_t off = 0x1118; off != 0xfb0; off -= 0x78) sub_1405cd950(s + off);
    GB_FIELD(void*, s, 0xfa0) = GB_GP(void, 0x140ba73b0);
    sub_1405cd950(s + 0xfa0);
    GB_FIELD(void*, s, 0xf18) = GB_GP(void, 0x140ba73b0);
    sub_1405cd950(s + 0xf18);
    AppDel5f0550(s, 0xeb8);
    GB_FIELD(Byte*, s, 0xea0) = GB_G(Byte*, 0x140d08b70) + 0x10;
    AppRelease1a90(s, 0xeb0);
    AppRelease1a90(s, 0xe98);
    sub_1405cd950(s + 0xe18);
    GB_FIELD(Byte*, s, 0xde8) = GB_G(Byte*, 0x140d08af0) + 0x10;
    AppRelease1a90(s, 0xdf8);
    AppVecStorage(s, 0xc00);
    AppStr(s, 0xa60);
    return sub_1405bfad0(self);  // BaseApp::~BaseApp (tail call)
}

}  // namespace gt::app
GB_HOOK(0x140014ff0, gt::app::App_Dtor)
