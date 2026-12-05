// Batch gt-0500 (index 499), part 2: the two functions with a
// catch (const std::exception&) clause.
//
//   0x140858eb0  builds a LabelRequest from a service object (non-null
//                tag + std::function, else throw logic_error "contact label
//                extra services unavailable"), calls 0x140848390 and counts
//                success (+0x2c) / std::exception failure (+0x30, result
//                zeroed).
//   0x14085aa70  lazily resolves a 16-byte shared_ptr result (same
//                request/0x140848390 path, std::exception resets it) and
//                fills the caller's label record from it, or installs the
//                fallback callback 0x140854620/0x140854650.
//
// Translated from out/cache/text.dis.  Landing pads follow the original LSDA
// call-site tables (decoded with gb-analysis-scratch/b499/cs.py): action 3 =
// cleanup + catch type 1 -> std::exception typeinfo 0x140ba6cc0.
#include <cstddef>
#include <cstdint>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_499_types.hpp"

// catch (const std::exception&): the same linkonce replica of
// __cxxabiv1::__class_type_info's vtable as src/gt/world/gt-0311.cpp (slots
// point at the ORIGINAL members); libsupc++ compares type_info by name, so
// the handler matches the original std::exception typeinfo 0x140ba6cc0.
__asm__(".section .rdata$_ZTVN10__cxxabiv117__class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv117__class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv117__class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c5d0\n"   // typeinfo for __cxxabiv1::__class_type_info
        ".quad gb_image_base + 0xa26bc0\n"   // ~__class_type_info (D1)
        ".quad gb_image_base + 0xa26b90\n"   // ~__class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __do_catch
        ".quad gb_image_base + 0xa29440\n"   // __do_upcast(const __class_type_info*, void**)
        ".quad gb_image_base + 0xa29410\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa294d0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa29550\n"   // __do_find_public_src
        ".text\n");

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void* sub_140af2030(std::uint64_t size);                          // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void sub_140aa5ba0(void* self, const char* msg);                  // logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
void sub_1400057b0(void* ctrl);                                   // _Sp_counted_base::_M_release

// original code
void sub_140349c70(void* req);                         // ~LabelRequest (out of line)
void* sub_140848390(void* out16, void* arg, void* req);
void sub_140159020(void* req, const void* fn);         // req.fn_00 = fn
void sub_14015e3e0(void* dst, const void* src);        // std::function copy
std::int32_t sub_14073eba0(void* a, std::uint64_t b);
bool sub_140854620(void* dest, const void* src, std::int32_t op);  // fallback lambda manager
void sub_140854650(void* functor);                                 // fallback lambda invoker
std::uint32_t sub_140856110(void* functor);                        // SpFnClosure invoker
}

namespace gt::world {
namespace {

using gt::b499::FnManager;
using gt::b499::LabelRequest;
using gt::b499::SpFnClosure;
using gt::b499::StdFn;

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// throw std::logic_error(msg); typeinfo pointer read from 0x140d06a10.
[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

inline void FnDestroy(StdFn* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

// Landing-pad guards (disarmed before the inline normal-path code).
struct FnGuard {
    StdFn* f;
    bool on;
    ~FnGuard() {
        if (on) FnDestroy(f);
    }
};
struct SpGuard {
    void* const* ctrl;
    bool on;
    ~SpGuard() {
        if (on && *ctrl != nullptr) sub_1400057b0(*ctrl);
    }
};
struct ReqGuard {
    LabelRequest* r;
    bool on;
    ~ReqGuard() {
        if (on) sub_140349c70(r);
    }
};

// shared_ptr control block add-ref with the libstdc++ overflow trap (ud2).
inline void SpAddRefCopy(void* ctrl) {
    int old = __atomic_fetch_add(&F<int>(ctrl, 8), 1, __ATOMIC_ACQ_REL);
    if (old == 0x7fffffff) __builtin_trap();
}

// Field initialisation done inline by both callers before using the request.
inline void InitRequest(LabelRequest* r) {
    r->fn_00.manager = nullptr;
    r->fn_00.invoker = nullptr;
    r->kind_20 = 0x21;
    r->fn_28.manager = nullptr;
    r->fn_28.invoker = nullptr;
    r->tag_48 = 0;
    r->fn_50.manager = nullptr;
    r->fn_50.invoker = nullptr;
    r->fn_70.manager = nullptr;
    r->fn_70.invoker = nullptr;
    r->str_90.ptr = r->str_90.local;
    r->str_90.local[0] = 0;
    r->str_90.len = 0;
    r->flag_b0 = 0;
    r->fn_00.functor[0] = 0;
    r->fn_00.functor[1] = 0;
    r->fn_28.functor[0] = 0;
    r->fn_28.functor[1] = 0;
    r->fn_50.functor[0] = 0;
    r->fn_50.functor[1] = 0;
    r->fn_70.functor[0] = 0;
    r->fn_70.functor[1] = 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140858eb0: out16 (hidden result) = 0x140848390(arg, request built from
// svc).  svc: +0x00 tag (must be non-zero), +0x08 std::function (manager
// +0x18 must be set), +0x2c success counter, +0x30 std::exception counter.
void* sub_140858eb0(void* out16, char* svc, void* arg) {
    if (F<std::uint64_t>(svc, 0) == 0 || F<FnManager>(svc, 0x18) == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cc3040));  // "contact label extra services unavailable"

    LabelRequest req;
    StdFn tmp;
    InitRequest(&req);
    tmp.manager = nullptr;
    tmp.invoker = nullptr;
    tmp.functor[0] = 0;
    tmp.functor[1] = 0;
    try {
        ReqGuard rg{&req, true};
        {
            FnGuard tg{&tmp, true};
            F<FnManager>(svc, 0x18)(&tmp, svc + 8, 2);  // clone svc->fn into tmp
            tg.on = false;
        }
        // std::function copy completes, then is moved into req.fn_00 (swap).
        FnManager m = F<FnManager>(svc, 0x18);
        void* inv = F<void*>(svc, 0x20);
        std::uint64_t c0 = tmp.functor[0];
        std::uint64_t c1 = tmp.functor[1];
        tmp.functor[0] = req.fn_00.functor[0];
        tmp.functor[1] = req.fn_00.functor[1];
        tmp.manager = req.fn_00.manager;
        tmp.invoker = req.fn_00.invoker;
        req.fn_00.functor[0] = c0;
        req.fn_00.functor[1] = c1;
        req.fn_00.manager = m;
        req.fn_00.invoker = inv;
        FnDestroy(&tmp);
        req.tag_48 = F<std::uint64_t>(svc, 0);
        sub_140848390(out16, arg, &req);
        rg.on = false;
    } catch (const std::exception&) {
        F<std::uint32_t>(svc, 0x30) += 1;
        F<std::uint64_t>(out16, 0) = 0;
        F<std::uint64_t>(out16, 8) = 0;
        return out16;
    }
    F<std::uint32_t>(svc, 0x2c) += 1;
    if (req.str_90.ptr != req.str_90.local) sub_140af1ff0(req.str_90.ptr, req.str_90.cap + 1);
    FnDestroy(&req.fn_70);
    FnDestroy(&req.fn_50);
    FnDestroy(&req.fn_28);
    FnDestroy(&req.fn_00);
    return out16;
}

// ---------------------------------------------------------------------------
// 0x14085aa70: lambda body (closure of references, invoked through
// 0x14085b1f0).  Closure: +0x00 bool* done, +0x08 record* out, +0x10 bool*
// tried, +0x18 ctx* (+0x00 tag, +0x78 std::function), +0x20 shared_ptr*
// {ptr, ctrl}, +0x28 table* (vector of 0x118-byte entries at +0x08/+0x10).
// Record: bytes +0..+3, u32 +4, u32 +8, std::function +0x10.
char* sub_14085aa70(void** cl, char* item) {
    if (*static_cast<std::uint8_t*>(cl[0]) != 0) return static_cast<char*>(cl[1]);

    std::uint8_t* tried = static_cast<std::uint8_t*>(cl[2]);
    if (*tried == 0) {
        *tried = 1;
        if (F<std::uint8_t>(item, 0xa0) != 0 || F<std::uint8_t>(item, 0x1c) != 0) {
            LabelRequest req;
            InitRequest(&req);
            std::uint64_t res[2];
            bool ok = false;
            try {
                ReqGuard rg{&req, true};
                sub_140159020(&req, static_cast<char*>(cl[3]) + 0x78);
                req.tag_48 = *static_cast<std::uint64_t*>(cl[3]);
                sub_140848390(res, item, &req);
                rg.on = false;
                ok = true;
            } catch (const std::exception&) {
                void** sp = static_cast<void**>(cl[4]);
                void* old = sp[1];
                sp[0] = nullptr;
                sp[1] = nullptr;
                if (old != nullptr) sub_1400057b0(old);
            }
            if (ok) {
                void** sp = static_cast<void**>(cl[4]);
                void* old = sp[1];
                sp[0] = reinterpret_cast<void*>(res[0]);
                sp[1] = reinterpret_cast<void*>(res[1]);
                if (old != nullptr) sub_1400057b0(old);
                sub_140349c70(&req);
            }
        }
    }

    char* p = *static_cast<char**>(cl[4]);
    if (p == nullptr) {
        char* tbl = static_cast<char*>(cl[5]);
        std::uint64_t id = F<std::uint16_t>(item, 0x14);
        char* begin = F<char*>(tbl, 8);
        std::uint64_t count =
            static_cast<std::uint64_t>((F<char*>(tbl, 0x10) - begin) >> 3) * 0xaf8af8af8af8af8bULL;
        bool take = false;
        if (id < count) {
            std::int32_t r = sub_14073eba0(begin + id * 0x118, 4);
            if (r == 3 || r == 0x24) take = true;
        }
        if (!take && static_cast<std::uint16_t>(id) != 0x1382) return nullptr;

        // *out = record{} (move-assign from a value-initialised record).
        char* out = static_cast<char*>(cl[1]);
        F<std::uint16_t>(out, 0) = 0;
        F<std::uint8_t>(out, 2) = 0;
        F<std::uint8_t>(out, 3) = 0;
        F<std::uint32_t>(out, 4) = 0;
        F<std::uint32_t>(out, 8) = 0;
        StdFn* ofn = &F<StdFn>(out, 0x10);
        StdFn old;
        old.functor[0] = ofn->functor[0];
        old.functor[1] = ofn->functor[1];
        old.manager = ofn->manager;
        old.invoker = ofn->invoker;
        ofn->functor[0] = 0;
        ofn->functor[1] = 0;
        ofn->manager = nullptr;
        ofn->invoker = nullptr;
        FnDestroy(&old);

        // out->u32_4 = -1; out->fn = fallback lambda.
        out = static_cast<char*>(cl[1]);
        F<std::int32_t>(out, 4) = -1;
        ofn = &F<StdFn>(out, 0x10);
        StdFn prev;
        prev.functor[0] = ofn->functor[0];
        prev.functor[1] = ofn->functor[1];
        prev.manager = ofn->manager;
        prev.invoker = ofn->invoker;
        ofn->functor[0] = 0;
        ofn->functor[1] = 0;
        ofn->manager = reinterpret_cast<FnManager>(&sub_140854620);
        ofn->invoker = reinterpret_cast<void*>(&sub_140854650);
        FnDestroy(&prev);
        *static_cast<std::uint8_t*>(cl[0]) = 1;
        return static_cast<char*>(cl[1]);
    }

    // Fill the record from the resolved object.
    F<std::uint8_t>(static_cast<char*>(cl[1]), 0) = F<std::uint8_t>(p, 8);
    F<std::uint8_t>(static_cast<char*>(cl[1]), 1) = F<std::uint8_t>(*static_cast<char**>(cl[4]), 9);
    F<std::uint8_t>(static_cast<char*>(cl[1]), 2) = F<std::uint8_t>(*static_cast<char**>(cl[4]), 0x94);
    F<std::uint8_t>(static_cast<char*>(cl[1]), 3) = F<std::uint8_t>(*static_cast<char**>(cl[4]), 0xa);
    void** sp = static_cast<void**>(cl[4]);
    char* p2 = static_cast<char*>(sp[0]);
    void* ctrl = sp[1];
    char* out = static_cast<char*>(cl[1]);
    F<std::uint32_t>(out, 4) = F<std::uint32_t>(p2, 0xc);
    F<std::uint32_t>(out, 8) = F<std::uint32_t>(p2, 0x90);

    void* keep = ctrl;  // local shared_ptr copy
    SpGuard keep_g{&keep, true};
    StdFn fc;           // local copy of ctx->fn
    SpFnClosure g;      // lambda {shared_ptr copy, std::function copy}
    if (ctrl != nullptr) {
        SpAddRefCopy(ctrl);
        sub_14015e3e0(&fc, static_cast<char*>(cl[3]) + 0x78);
        g.sp_ptr = p2;
        g.sp_ctrl = ctrl;
        SpAddRefCopy(ctrl);
    } else {
        sub_14015e3e0(&fc, static_cast<char*>(cl[3]) + 0x78);
        g.sp_ptr = p2;
        g.sp_ctrl = nullptr;
    }
    FnGuard fc_g{&fc, true};
    SpGuard gsp_g{&g.sp_ctrl, true};
    g.fn.functor[0] = 0;
    g.fn.functor[1] = 0;
    g.fn.manager = nullptr;
    g.fn.invoker = nullptr;
    FnGuard gfn_g{&g.fn, true};
    if (fc.manager != nullptr) {
        fc.manager(&g.fn, &fc, 2);
        g.fn.manager = fc.manager;
        g.fn.invoker = fc.invoker;
    }

    out = static_cast<char*>(cl[1]);
    StdFn h;
    h.functor[0] = 0;
    h.functor[1] = 0;
    h.manager = nullptr;
    h.invoker = nullptr;
    FnGuard h_g{&h, true};
    SpFnClosure* heap = static_cast<SpFnClosure*>(sub_140af2030(0x30));
    heap->sp_ptr = g.sp_ptr;
    heap->sp_ctrl = g.sp_ctrl;
    g.sp_ptr = nullptr;
    g.sp_ctrl = nullptr;
    {
        struct HeapGuard {
            SpFnClosure* h;
            bool on;
            ~HeapGuard() {
                if (on) {
                    if (h->sp_ctrl != nullptr) sub_1400057b0(h->sp_ctrl);
                    sub_140af1ff0(h, 0x30);
                }
            }
        } hg{heap, true};
        sub_14015e3e0(&heap->fn, &g.fn);
        hg.on = false;
    }
    h.functor[0] = reinterpret_cast<std::uint64_t>(heap);
    h.manager = GB_G(FnManager, 0x140cc5e18);  // -> 0x140856f80
    h.invoker = reinterpret_cast<void*>(&sub_140856110);
    // out->fn = std::move(h) (swap).
    StdFn* ofn = &F<StdFn>(out, 0x10);
    StdFn swapped;
    swapped.functor[0] = ofn->functor[0];
    swapped.functor[1] = ofn->functor[1];
    swapped.manager = ofn->manager;
    swapped.invoker = ofn->invoker;
    ofn->functor[0] = h.functor[0];
    ofn->functor[1] = h.functor[1];
    ofn->manager = h.manager;
    ofn->invoker = h.invoker;
    h = swapped;

    h_g.on = false;
    FnDestroy(&h);
    gfn_g.on = false;
    FnDestroy(&g.fn);
    gsp_g.on = false;
    if (g.sp_ctrl != nullptr) sub_1400057b0(g.sp_ctrl);
    *static_cast<std::uint8_t*>(cl[0]) = 1;
    char* ret = static_cast<char*>(cl[1]);
    fc_g.on = false;
    FnDestroy(&fc);
    keep_g.on = false;
    if (keep != nullptr) sub_1400057b0(keep);
    return ret;
}

}  // namespace gt::world

GB_HOOK(0x140858eb0, gt::world::sub_140858eb0)
GB_HOOK(0x14085aa70, gt::world::sub_14085aa70)
