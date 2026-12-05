// gt-0403 (batch index 402): 0x1406518c0 .. 0x140651d31.
//
// Native asset core (test/verification harness asset model):
//   0x1406518c0  commit the pending snapshot whose {id, 32-byte key} match,
//                drop the previous snapshot, and release every entry whose
//                key is present in all committed groups (std::function
//                callback under catch(...)). Throws std::logic_error
//                "asset core is not reentrant" on reentry.
//   0x140651c80  presentation number (variant index +0x30: 2 = int64,
//                3 = double) to double; std::invalid_argument on a
//                non-finite double or another alternative.
// Translated from the original machine code (rebuild-asm chunk
// 140646f00.asm) with Hex-Rays as a guide; landing pads follow the LSDA
// call-site tables (catch-all around the callback incl. the empty
// std::function throw; exception-object free on constructor failure).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_402_types.hpp"

using namespace gt::testharness::b402;

extern "C" {
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140aec260(void* n);                                         // _Rb_tree_increment
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call
void sub_140aa5ba0(void* self, const char* msg);                      // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                       // ~logic_error
void sub_140ac6080(void* self, const char* msg);                      // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                       // ~invalid_argument
void sub_1400057b0(void* ctrl);                                       // _Sp_counted_base::_M_release
void sub_14064f770(void* core, std::int32_t flag);
void sub_14064ebc0(void* node);   // outer snapshot map _M_erase (subtree)
void sub_14064d7b0(void* node);   // inner snapshot map _M_erase (subtree)
void* sub_140645cf0(void* tree, const char* key, std::uint64_t len);  // map<string,...>::find
}

namespace {

// Frees an allocated exception if its constructor throws (cleanup pad).
struct ExcFreeGuard {
    void* e;
    ~ExcFreeGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

inline void FreeStr(u8* s) {  // ~std::string at s (data +0, cap +0x10, local buf +0x10)
    u8* d = GB_FIELD(u8*, s, 0);
    if (d != s + 0x10) sub_140af1ff0(d, GB_FIELD(u64, s, 0x10) + 1);
}

}  // namespace

namespace gt::testharness {

// 0x1406518c0
u64 AssetCore_CommitPending(u8** holder, u64 id, const u64* key) {
    u8* core = *holder;
    u8 busy = core[0x191];
    if (busy != 0) {
        core[0x192] = 1;
        void* ex = sub_140af2120(0x10);
        {
            ExcFreeGuard g{ex};
            sub_140aa5ba0(ex, GB_GP(const char, 0x140c944f9));  // "asset core is not reentrant"
            g.e = nullptr;
        }
        sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    GB_FIELD(u16, core, 0x191) = 1;
    u64 result = busy;  // 0
    if (id != 0) {
        u8* p = GB_FIELD(u8*, core, 0xc0);
        if (p != nullptr && GB_FIELD(u64, p, 0) == 0 && id == GB_FIELD(u64, p, 8) &&
            ((GB_FIELD(u64, p, 0x18) ^ key[0]) | (GB_FIELD(u64, p, 0x20) ^ key[1])) == 0 &&
            ((GB_FIELD(u64, p, 0x28) ^ key[2]) | (GB_FIELD(u64, p, 0x30) ^ key[3])) == 0) {
            GB_FIELD(u8*, core, 0xc0) = nullptr;
            sub_14064f770(core, 1);
            u8* old = GB_FIELD(u8*, core, 0xb8);
            GB_FIELD(u8*, core, 0xb8) = p;
            if (old != nullptr) {
                u8* x = GB_FIELD(u8*, old, 0x48);
                while (x != nullptr) {
                    sub_14064ebc0(GB_FIELD(u8*, x, 0x18));
                    u8* outer = x;
                    x = GB_FIELD(u8*, x, 0x10);
                    u8* y = GB_FIELD(u8*, outer, 0x50);
                    while (y != nullptr) {
                        sub_14064d7b0(GB_FIELD(u8*, y, 0x18));
                        u8* inner = y;
                        y = GB_FIELD(u8*, y, 0x10);
                        void* ctrl = GB_FIELD(void*, inner, 0x48);
                        if (ctrl != nullptr) sub_1400057b0(ctrl);
                        FreeStr(inner + 0x20);
                        sub_140af1ff0(inner, 0x50);
                    }
                    FreeStr(outer + 0x20);
                    sub_140af1ff0(outer, 0x78);
                }
                sub_140af1ff0(old, 0x78);
            }
            u8* m = GB_FIELD(u8*, core, 0xc8);
            if (m != nullptr) {
                u8* hdr = m + 0x28;
                for (u8* it = GB_FIELD(u8*, m, 0x38); it != hdr;
                     it = static_cast<u8*>(sub_140aec260(it))) {
                    u8* e = GB_FIELD(u8*, it, 0x40);
                    if (e[0xda] == 0) continue;
                    u8* b = GB_FIELD(u8*, core, 0xb8);
                    if (b == nullptr || GB_FIELD(u64, b, 0x60) == 0) continue;
                    u8* bhdr = b + 0x40;
                    u8* n = GB_FIELD(u8*, b, 0x50);
                    if (n != bhdr) {
                        const char* kp = GB_FIELD(const char*, e, 0x20);
                        u64 kn = GB_FIELD(u64, e, 0x28);
                        bool missing = false;
                        do {
                            if (n + 0x48 == sub_140645cf0(n + 0x40, kp, kn)) {
                                missing = true;
                                break;
                            }
                            n = static_cast<u8*>(sub_140aec260(n));
                        } while (bhdr != n);
                        if (missing) continue;
                    }
                    e[0xd8] = 0;
                    if (GB_FIELD(u64, e, 0xd0) != 0) continue;
                    u64 handle = GB_FIELD(u64, e, 0xa0);
                    u64 s0 = GB_FIELD(u64, e, 0xb8);
                    u64 s1 = GB_FIELD(u64, e, 0xc0);
                    GB_FIELD(u64, e, 0xa0) = 0;
                    GB_FIELD(u64, e, 0xc8) = 0;
                    GB_FIELD(u64, e, 0xa8) = 0;
                    GB_FIELD(u64, e, 0xb0) = 0;
                    GB_FIELD(u64, e, 0xb8) = 0;
                    GB_FIELD(u64, e, 0xc0) = 0;
                    if (handle != 0) {
                        u64 h = handle;
                        std::int32_t status = 0;
                        bool failed = false;
                        try {
                            if (GB_FIELD(void*, core, 0x30) == nullptr) sub_140b99cb0();
                            GB_FIELD(ReleaseInvoker, core, 0x38)(core + 0x20, &h, &status);
                        } catch (...) {
                            u64 c = GB_FIELD(u64, core, 0x180);
                            if (c != ~0ull) GB_FIELD(u64, core, 0x180) = c + 1;
                            failed = true;
                        }
                        if (failed) {
                            GB_FIELD(u64, core, 0x170) += s0;
                            GB_FIELD(u64, core, 0x178) += s1;
                            continue;
                        }
                    }
                    GB_FIELD(u64, core, 0x160) -= s0;
                    GB_FIELD(u64, core, 0x168) -= s1;
                }
            }
            result = 1;
        }
    }
    core[0x191] = 0;
    return result;
}

// 0x140651c80
double PresentationNumber_ToDouble(const u8* v) {
    u8 idx = v[0x30];
    const char* msg;
    if (idx == 3) {
        double d = GB_FIELD(double, v, 0);
        if (1.7976931348623157e308 >= __builtin_fabs(d)) return d;  // ucomisd + jc (NaN throws)
        msg = GB_GP(const char, 0x140c949c8);  // "presentation number must be finite"
    } else if (idx == 2) {
        return static_cast<double>(GB_FIELD(std::int64_t, v, 0));
    } else {
        msg = GB_GP(const char, 0x140c949a0);  // "presentation number type invalid"
    }
    void* ex = sub_140af2120(0x10);
    {
        ExcFreeGuard g{ex};
        sub_140ac6080(ex, msg);
        g.e = nullptr;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

}  // namespace gt::testharness

GB_HOOK(0x1406518c0, gt::testharness::AssetCore_CommitPending)
GB_HOOK(0x140651c80, gt::testharness::PresentationNumber_ToDouble)
