// Batch gt-0351 (work/batches.json index 350): 0x140585110 .. 0x14058f2e8.
//
//   0x140585900 / 0x140585a00  OnAdd(Entity*) lambdas: lock the component's
//                weak_ptr and run 0x140585110 for record [index];
//                std::exception / anything else is reported via 0x1405803e0.
//   0x14058cad0 .. 0x14058cf80  boost::function functor managers of
//                gt::ClientLuaDialogRenderComponent::OnAdd(Entity*)
//                ::{lambda(VariantList*)#3..#8} (RTTI names, typeinfo
//                0x140c85790 .. 0x140c85740); functor = {weak_ptr, index}.
//   0x14058d070 / 0x14058d080  deleting destructors of 24-byte objects.
//   0x14058d090  _Sp_counted_ptr<T*>::_M_dispose: delete of a 0x240-byte object.
//   0x14058d230  GPU readback: std::vector<uint32_t> of a 51% x 12% viewport
//                region at (17%, 74%).
//   0x14058da70  dialog scale from the screen size ("dialog viewport
//                dimensions must be finite and positive").
//   0x14058db40  glReadPixels of one RGBA pixel at a screen position.
//   0x14058dc20  "Client Lua UI GPU sample" colour assertion (runtime_error).
//   0x14058e750  test closure: propagate a double pair into three widgets and
//                three "test.native" calls (0x140674b00).
//   0x14058e910 / eb60 / ed40 / eea0 / f080  OnAdd lambdas over the image
//                record (owner+0x200, stride 0xb0) and the touch entries at
//                App+0x9b8 (stride 0x28, index clamped to 11).
//   0x14058cac0  empty function (1 byte), translated unhooked.
//
// Translated from rebuild-asm/text/chunks/140585110.asm, Hex-Rays only as a
// guide; landing pads from the LSDA (gb-analysis-scratch/b258/lsda.py):
// cleanup pads -> catch(...) { cleanup; throw; }, handlers with type table
// (action 3) -> catch (const std::exception&) then catch (...).
// Skipped (see the manifest): 0x140585110, 0x140585b00, 0x140588c40,
// 0x14058d3e0, 0x14058de80.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

#include "../../include_pending/batch_350_types.hpp"

// catch (const std::exception&): same linkonce replica of
// __cxxabiv1::__class_type_info's vtable as src/gt/testharness/gt-0239.cpp
// (slots point at the ORIGINAL members, original vtable at 0x140d10e70).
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
// OpenGL imports (original IAT)
__declspec(dllimport) void __stdcall glClear(unsigned int mask);
__declspec(dllimport) void __stdcall glGetIntegerv(unsigned int pname, int* params);
__declspec(dllimport) unsigned int __stdcall glGetError();
__declspec(dllimport) void __stdcall glReadPixels(int x, int y, int w, int h, unsigned int format,
                                                  unsigned int type, void* pixels);

// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99a30(const char* what);                    // std::__throw_length_error
void sub_140ac6080(void* exc, const char* what);  // exception ctor (runtime_error-like, typeinfo via 0x140d06aa0)
void sub_140ac61e0(void* exc);                    // its destructor
void sub_140abd5c0(void* exc, const char* what);  // std::runtime_error(const char*)
void sub_140abd840(void* exc);                    // ~runtime_error()
bool sub_140a847f0(const void* a, const void* b); // type_info::operator==
void sub_140077ce0(void* ctrl);                   // _Sp_counted_base::_M_release_last_use_cold
void sub_1400057b0(void* ctrl);                   // _Sp_counted_base::_M_release
void sub_14008c2e0(void* ctrl);                   // _Sp_counted_base::_M_weak_release
void sub_140acf650(void* str);                    // string::_M_dispose

// game / Proton
std::uint8_t* sub_140008d50();                                        // GetApp
void sub_140088ca0(void* sig, void* variant);                         // fire Variant changed signal
bool sub_140580620(void* owner, std::uint64_t index, void* out);      // query dialog image record
void sub_1405803e0(void* owner, const char* what);                    // report image failure
void sub_140585110(void* owner, std::uint64_t index);
void sub_14029b150(void* p);
void sub_1402bbac0(void* p);
void sub_14018f040(void* p);
void sub_1405e3160();
void sub_140305160(const char* fmt, ...);                             // log
void sub_140674b00(void* a, void* name, std::uint64_t b, void* c);
std::uint32_t sub_14058db40(float x, float y);                        // converted below
}

namespace gt::dialogs {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using i64 = std::int64_t;
using u64 = std::uint64_t;
using gt::inventory::CxxString;
using b350::AppTouchEntry;
using b350::DialogImageRecord;
using b350::DisposedElem;
using b350::OnAddClosure;
using b350::VariantU32View;
using b350::VecU32;

// weak_ptr::lock(): CAS loop on the use count, trap on overflow.
inline bool LockWeak(u8* c) {
    i32* use = reinterpret_cast<i32*>(c + 0x8);
    i32 old = __atomic_load_n(use, __ATOMIC_RELAXED);
    for (;;) {
        if (old == 0) return false;
        if (__atomic_compare_exchange_n(use, &old, old + 1, false, __ATOMIC_ACQ_REL,
                                        __ATOMIC_RELAXED))
            break;
    }
    if (old == 0x7fffffff) __builtin_trap();
    return true;
}
inline i32 UseCount(const u8* c) {
    return __atomic_load_n(reinterpret_cast<const i32*>(c + 0x8), __ATOMIC_RELAXED);
}
// shared_ptr<T>::~shared_ptr as inlined (libstdc++ _M_release).
inline void ReleaseInline(u8* c) {
    u64* both = reinterpret_cast<u64*>(c + 0x8);
    if (__atomic_load_n(both, __ATOMIC_ACQUIRE) == 0x100000001ull) {
        __atomic_store_n(both, 0, __ATOMIC_RELAXED);
        GB_VCALL(void(void*), c, 0x10)(c);  // _M_dispose
        GB_VCALL(void(void*), c, 0x18)(c);  // _M_destroy
    } else if (__atomic_sub_fetch(reinterpret_cast<i32*>(c + 0x8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(c);
    }
}
// weak_ptr<T>::~weak_ptr as inlined.
inline void WeakReleaseInline(u8* c) {
    if (c != nullptr && __atomic_sub_fetch(reinterpret_cast<i32*>(c + 0xc), 1, __ATOMIC_ACQ_REL) == 0)
        GB_VCALL(void(void*), c, 0x18)(c);  // _M_destroy
}
inline DialogImageRecord* Record(const u8* owner, u64 index) {
    return reinterpret_cast<DialogImageRecord*>(GB_FIELD(u8*, owner, 0x200) +
                                                static_cast<i64>(index) * 0xb0);
}
// Variant::GetUINT32() as inlined: an unset Variant becomes uint32 0 and fires
// its changed signal.
inline u32 GetU32(VariantU32View* v) {
    if (v->type == 0) {
        u8* sig = v->sig;
        v->type = 5;
        v->u32 = 0;
        if (sig == nullptr) return 0;
        sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
    }
    return v->u32;
}
inline AppTouchEntry* TouchEntry(u8* app, i32 finger) {
    u8* base = GB_FIELD(u8*, app, 0x9b8);
    if (finger > 11) return reinterpret_cast<AppTouchEntry*>(base + 0x1b8);
    return reinterpret_cast<AppTouchEntry*>(base) + static_cast<i64>(finger);
}
// inline ~basic_string on the normal path
inline void DisposeInline(CxxString& s) {
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.capacity + 1);
}
inline i32 AbsWrap(i32 d) {
    i32 n = -d;
    return n < 0 ? d : n;
}
inline int ScreenW() { return *GB_G(int*, 0x140d099a0); }
inline int ScreenH() { return *GB_G(int*, 0x140d099b0); }

// boost::function functor manager for a {weak_ptr, index} lambda.
inline void ManageOnAddLambda(const OnAddClosure* in, OnAddClosure* out, u32 op, const void* ti) {
    if (op == 4) {
    get_type:
        out->owner = reinterpret_cast<u8*>(const_cast<void*>(ti));
        GB_FIELD(u16, out, 0x8) = 0;
        return;
    }
    if (op <= 1) {
        u8* c = in->ctrl;
        out->owner = in->owner;
        out->ctrl = c;
        if (c != nullptr &&
            __atomic_add_fetch(reinterpret_cast<i32*>(c + 0xc), 1, __ATOMIC_ACQ_REL) == 0)
            __builtin_trap();
        out->index = in->index;
        if (op == 1) {
            u8* src = in->ctrl;
            if (src != nullptr) sub_14008c2e0(src);
        }
        return;
    }
    if (op == 2) {
        u8* c = out->ctrl;
        if (c != nullptr &&
            __atomic_sub_fetch(reinterpret_cast<i32*>(c + 0xc), 1, __ATOMIC_ACQ_REL) == 0)
            GB_VCALL(void(void*), c, 0x18)(c);
        return;
    }
    if (op != 3) goto get_type;
    {
        bool same = sub_140a847f0(out->owner, ti);
        out->owner = same ? reinterpret_cast<u8*>(const_cast<OnAddClosure*>(in)) : nullptr;
    }
}

// Body of 0x140585900 / 0x140585a00.
inline void RunRecordLambda(const OnAddClosure* cl) {
    u8* c = cl->ctrl;
    if (c == nullptr || !LockWeak(c)) return;
    if (UseCount(c) != 0) {
        u8* owner = cl->owner;
        if (owner != nullptr) {
            try {
                sub_140585110(owner, cl->index);
            } catch (const std::exception& e) {
                sub_1405803e0(owner, e.what());
            } catch (...) {
                sub_1405803e0(owner, GB_GP(const char, 0x140c83d38));
            }
        }
    }
    ReleaseInline(c);
}

struct U128 {
    u64 lo, hi;
};
inline U128 Load16(const u8* p) {
    U128 v;
    std::memcpy(&v, p, 16);
    return v;
}
inline void Store16(u8* p, const U128& v) { std::memcpy(p, &v, 16); }

inline void InitTestNative(CxxString& s) {
    s.ptr = s.buf;
    std::memcpy(s.buf, "test.native", 12);
    s.length = 11;
}

}  // namespace

// 0x14058cac0: empty function (1 byte, cannot be patched).
void sub_14058cac0() {}

// 0x140585900
void OnAdd_RecordLambda_140585900(const OnAddClosure* cl) { RunRecordLambda(cl); }
// 0x140585a00
void OnAdd_RecordLambda_140585a00(const OnAddClosure* cl) { RunRecordLambda(cl); }

// 0x14058cad0 .. 0x14058cf80: functor managers of OnAdd lambdas #3 .. #8.
void OnAdd_Lambda3_Manager(const OnAddClosure* in, OnAddClosure* out, u32 op) {
    ManageOnAddLambda(in, out, op, GB_GP(const void, 0x140c85790));
}
void OnAdd_Lambda4_Manager(const OnAddClosure* in, OnAddClosure* out, u32 op) {
    ManageOnAddLambda(in, out, op, GB_GP(const void, 0x140c85780));
}
void OnAdd_Lambda5_Manager(const OnAddClosure* in, OnAddClosure* out, u32 op) {
    ManageOnAddLambda(in, out, op, GB_GP(const void, 0x140c85770));
}
void OnAdd_Lambda6_Manager(const OnAddClosure* in, OnAddClosure* out, u32 op) {
    ManageOnAddLambda(in, out, op, GB_GP(const void, 0x140c85760));
}
void OnAdd_Lambda7_Manager(const OnAddClosure* in, OnAddClosure* out, u32 op) {
    ManageOnAddLambda(in, out, op, GB_GP(const void, 0x140c85750));
}
void OnAdd_Lambda8_Manager(const OnAddClosure* in, OnAddClosure* out, u32 op) {
    ManageOnAddLambda(in, out, op, GB_GP(const void, 0x140c85740));
}

// 0x14058d070 / 0x14058d080: deleting destructors, operator delete(p, 24).
void sub_14058d070(void* self) { sub_140af1ff0(self, 0x18); }
void sub_14058d080(void* self) { sub_140af1ff0(self, 0x18); }

// 0x14058d090: _Sp_counted_ptr<T*>::_M_dispose -> delete px (0x240 bytes).
void sub_14058d090(u8* self) {
    u8* p = GB_FIELD(u8*, self, 0x10);
    if (p == nullptr) return;
    DisposeInline(GB_FIELD(CxxString, p, 0x220));
    DisposedElem* end = GB_FIELD(DisposedElem*, p, 0x208);
    DisposedElem* it = GB_FIELD(DisposedElem*, p, 0x200);
    if (end != it) {
        do {
            DisposeInline(it->str50);
            DisposeInline(it->str30);
            WeakReleaseInline(it->weak_ctrl);
            ++it;
        } while (end != it);
        it = GB_FIELD(DisposedElem*, p, 0x200);
    }
    if (it != nullptr)
        sub_140af1ff0(it, static_cast<u64>(GB_FIELD(u8*, p, 0x210) - reinterpret_cast<u8*>(it)));
    sub_14029b150(p + 0x158);
    sub_1402bbac0(p + 0x140);
    DisposeInline(GB_FIELD(CxxString, p, 0xe0));
    DisposeInline(GB_FIELD(CxxString, p, 0xc0));
    sub_1402bbac0(p + 0x68);
    DisposeInline(GB_FIELD(CxxString, p, 0x40));
    DisposeInline(GB_FIELD(CxxString, p, 0x20));
    WeakReleaseInline(GB_FIELD(u8*, p, 0x8));
    sub_140af1ff0(p, 0x240);
}

// 0x14058d230: render (0x14018f040 + 0x1405e3160) and read back a region of
// the viewport into a new std::vector<uint32_t> (hidden result pointer).
VecU32* sub_14058d230(VecU32* res, void** src) {
    glClear(0x4000);
    sub_14018f040(*src);
    sub_1405e3160();
    alignas(16) int vp[4] = {0, 0, 0, 0};
    glGetIntegerv(0xba2, vp);
    float fw = static_cast<float>(vp[2]);
    int w = static_cast<int>(0.51f * fw);
    float fh = static_cast<float>(vp[3]);
    int h = static_cast<int>(0.12f * fh);
    u64 n = static_cast<u64>(static_cast<i64>(w) * static_cast<i64>(h));
    if ((n >> 61) != 0) sub_140b99a30(GB_GP(const char, 0x140c84360));
    u32* p;
    u32* e;
    if (n != 0) {
        p = static_cast<u32*>(sub_140af2030(n * 4));
        res->begin = p;
        p[0] = 0;
        res->cap = p + n;
        for (u64 i = 1; i < n; ++i) p[i] = 0;
        e = p + n;
    } else {
        p = nullptr;
        e = nullptr;
        res->begin = nullptr;
        res->cap = nullptr;
    }
    res->end = e;
    try {
        glReadPixels(static_cast<int>(fw * 0.17f) + vp[0], static_cast<int>(fh * 0.74f) + vp[1], w, h,
                     0x1908, 0x1401, p);
    } catch (...) {
        u32* b = res->begin;
        if (b != nullptr)
            sub_140af1ff0(b, static_cast<u64>(reinterpret_cast<u8*>(res->cap) - reinterpret_cast<u8*>(b)));
        throw;
    }
    return res;
}

// 0x14058da70: dialog scale = clamp(min(screen w, h) / 768, 0.5, 3.0).
double sub_14058da70() {
    float fh = static_cast<float>(ScreenH());
    float fw = static_cast<float>(ScreenW());
    double dh = fh;
    double r = fw;
    if (0.0f >= fw || 0.0f >= fh) {
        void* e = sub_140af2120(0x10);
        try {
            sub_140ac6080(e, GB_GP(const char, 0x140c843c0));
        } catch (...) {
            sub_140af2410(e);
            throw;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
    }
    if (fw > fh) r = dh;
    r = r / 768.0;
    if (3.0 > r) return r > 0.5 ? r : 0.5;
    return 3.0;
}

// 0x14058db40: one RGBA pixel at a screen-space position.
u32 sub_14058db40_impl(float x, float y) {
    alignas(16) int vp[4] = {0, 0, 0, 0};
    glGetIntegerv(0xba2, vp);
    u32 pixel = 0;
    int ybase = vp[1] + vp[3] - 1;
    float fy = (static_cast<float>(vp[3]) * y) / static_cast<float>(ScreenH());
    int py = ybase - static_cast<int>(fy);
    float fx = (static_cast<float>(vp[2]) * x) / static_cast<float>(ScreenW());
    int px = static_cast<int>(fx) + vp[0];
    glReadPixels(px, py, 1, 1, 0x1908, 0x1401, &pixel);
    return pixel;
}

// 0x14058dc20: asserts the sampled pixel colour (each channel within 2).
i32 sub_14058dc20(float x, float y, i32 r, i32 g, i32 b) {
    u32 px = sub_14058db40(x, y);
    u32 pr = px & 0xff;
    u32 pg = (px >> 8) & 0xff;
    u32 pb = (px >> 16) & 0xff;
    if (AbsWrap(static_cast<i32>(pr) - r) <= 2 && AbsWrap(static_cast<i32>(pg) - g) <= 2) {
        i32 d = AbsWrap(static_cast<i32>(pb) - b);
        if (d <= 2) return d;
    }
    alignas(16) int vp[4] = {0, 0, 0, 0};
    glGetIntegerv(0xba2, vp);
    u32 px2 = sub_14058db40(x + x, y + y);
    u32 err = glGetError();
    double sh = static_cast<float>(ScreenH());
    double sw = static_cast<float>(ScreenW());
    sub_140305160(GB_GP(const char, 0x140c843f8), static_cast<double>(x), static_cast<double>(y), r, g, b,
                  pr, pg, pb, px >> 24, px2 & 0xff, (px2 >> 8) & 0xff, (px2 >> 16) & 0xff, px2 >> 24, sw, sh,
                  vp[0], vp[1], vp[2], vp[3], err);
    void* e = sub_140af2120(0x10);
    try {
        sub_140abd5c0(e, GB_GP(const char, 0x140c844a8));
    } catch (...) {
        sub_140af2410(e);
        throw;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// 0x14058e750: test closure: stores (a, b) at w0+0xc8, copies w0+0xc0..0xf0
// into w2 then w1, and calls 0x140674b00("test.native") for each widget.
void sub_14058e750(void* const* cl, double a, double b) {
    u8* w0 = static_cast<u8*>(cl[0]);
    u8* w2 = static_cast<u8*>(cl[2]);
    u8* w1 = static_cast<u8*>(cl[1]);
    U128 ab{0, 0};
    std::memcpy(&ab.lo, &a, 8);
    std::memcpy(&ab.hi, &b, 8);
    Store16(w0 + 0xc8, ab);
    U128 x0 = Load16(w0 + 0xc0);
    Store16(w2 + 0xc0, x0);
    U128 x1 = Load16(w0 + 0xd0);
    Store16(w2 + 0xd0, x1);
    x1 = Load16(w0 + 0xe0);
    Store16(w2 + 0xe0, x1);
    Store16(w1 + 0xc0, x0);
    x0 = Load16(w2 + 0xd0);
    Store16(w1 + 0xd0, x0);
    x0 = Load16(w2 + 0xe0);
    Store16(w1 + 0xe0, x0);

    CxxString s;
    void* target = *static_cast<void* const*>(cl[3]);
    u64 v = *static_cast<const u64*>(cl[4]);
    InitTestNative(s);
    try {
        sub_140674b00(target, &s, v, w0);
    } catch (...) {
        sub_140acf650(&s);
        throw;
    }
    DisposeInline(s);

    target = *static_cast<void* const*>(cl[3]);
    v = *static_cast<const u64*>(cl[5]);
    InitTestNative(s);
    try {
        sub_140674b00(target, &s, v, cl[1]);
    } catch (...) {
        sub_140acf650(&s);
        throw;
    }
    DisposeInline(s);

    target = *static_cast<void* const*>(cl[3]);
    v = *static_cast<const u64*>(cl[6]);
    InitTestNative(s);
    try {
        sub_140674b00(target, &s, v, cl[2]);
    } catch (...) {
        sub_140acf650(&s);
        throw;
    }
    DisposeInline(s);
}

// 0x14058e910: lambda: clears record.pending and, when the record has a token
// and is not ready, queries a new pending image for the finger in list[2].
void OnAdd_Lambda_14058e910(const OnAddClosure* cl, u8* list) {
    u8* c = cl->ctrl;
    if (c == nullptr || !LockWeak(c)) return;
    if (UseCount(c) != 0) {
        u8* owner = cl->owner;
        if (owner != nullptr) {
            DialogImageRecord* rec = Record(owner, cl->index);
            rec->pending = 0;
            if (list != nullptr && rec->token != 0 && rec->ready == 0) {
                try {
                    u32 finger = GetU32(reinterpret_cast<VariantU32View*>(list + 0x90));
                    if (finger <= 11) {
                        u8* app = sub_140008d50();
                        AppTouchEntry* e = reinterpret_cast<AppTouchEntry*>(GB_FIELD(u8*, app, 0x9b8)) +
                                           static_cast<u64>(finger);
                        if (e->active == 0) {
                            alignas(16) u8 out[0xa0];
                            std::memset(out, 0, sizeof(out));
                            if (sub_140580620(owner, cl->index, out)) {
                                rec->finger = static_cast<i32>(finger);
                                rec->pending = GB_FIELD(u64, out, 0x50);
                            }
                        }
                    }
                } catch (const std::exception& ex) {
                    sub_1405803e0(owner, ex.what());
                } catch (...) {
                    sub_1405803e0(owner, GB_GP(const char, 0x140c844e8));
                }
            }
        }
    }
    ReleaseInline(c);
}

// 0x14058eb60: lambda: for the record's finger, claims the App touch entry
// (token) or drops the pending image when another token owns it.
void OnAdd_Lambda_14058eb60(const OnAddClosure* cl, u8* list) {
    u8* c = cl->ctrl;
    if (c == nullptr || !LockWeak(c)) return;
    if (UseCount(c) != 0) {
        u8* owner = cl->owner;
        if (owner != nullptr && list != nullptr) {
            DialogImageRecord* rec = Record(owner, cl->index);
            if (rec->pending != 0) {
                try {
                    u32 finger = GetU32(reinterpret_cast<VariantU32View*>(list + 0x90));
                    if (static_cast<u32>(rec->finger) == finger) {
                        u8* app = sub_140008d50();
                        AppTouchEntry* e = TouchEntry(app, rec->finger);
                        u64 tok = rec->token;
                        if (e->active != 0) {
                            if (tok != e->token) rec->pending = 0;
                        } else {
                            e->token = tok;
                            e->active = 1;
                        }
                    }
                } catch (const std::exception& ex) {
                    sub_1405803e0(owner, ex.what());
                } catch (...) {
                    sub_1405803e0(owner, GB_GP(const char, 0x140c844e8));
                }
            }
        }
    }
    ReleaseInline(c);
}

// 0x14058ed40: lambda: drops the record's pending image unless list[3] is a
// non-zero uint32.
void OnAdd_Lambda_14058ed40(const OnAddClosure* cl, u8* list) {
    u8* c = cl->ctrl;
    if (c == nullptr || !LockWeak(c)) return;
    if (UseCount(c) != 0) {
        u8* owner = cl->owner;
        if (owner != nullptr) {
            bool clear = true;
            if (list != nullptr) {
                u32 v;
                try {
                    v = GetU32(reinterpret_cast<VariantU32View*>(list + 0xd8));
                } catch (...) {
                    sub_1400057b0(c);
                    throw;
                }
                clear = (v == 0);
            }
            if (clear) Record(owner, cl->index)->pending = 0;
        }
    }
    ReleaseInline(c);
}

// 0x14058eea0: lambda: drops the record's pending image when the finger in
// list[2] matches and another token owns the App touch entry.
void OnAdd_Lambda_14058eea0(const OnAddClosure* cl, u8* list) {
    u8* c = cl->ctrl;
    if (c == nullptr || !LockWeak(c)) return;
    u8* owner = cl->owner;
    if (UseCount(c) == 0 || owner == nullptr) {
        sub_1400057b0(c);
        return;
    }
    if (list == nullptr) {
        ReleaseInline(c);
        return;
    }
    u64 index = cl->index;
    u8* recs = GB_FIELD(u8*, owner, 0x200);
    u32 finger;
    try {
        finger = GetU32(reinterpret_cast<VariantU32View*>(list + 0x90));
    } catch (...) {
        sub_1400057b0(c);
        throw;
    }
    DialogImageRecord* rec = reinterpret_cast<DialogImageRecord*>(recs + static_cast<i64>(index) * 0xb0);
    if (static_cast<u32>(rec->finger) != finger) {
        ReleaseInline(c);
        return;
    }
    u8* app;
    try {
        app = sub_140008d50();
    } catch (...) {
        sub_1400057b0(c);
        throw;
    }
    AppTouchEntry* e = TouchEntry(app, rec->finger);
    if (e->active != 0 && e->token != rec->token) rec->pending = 0;
    sub_1400057b0(c);
}

// 0x14058f080: lambda: takes the record's pending image and marks it ready
// when the App touch entry and a fresh query still agree.
void OnAdd_Lambda_14058f080(const OnAddClosure* cl, u8* list) {
    u8* c = cl->ctrl;
    if (c == nullptr || !LockWeak(c)) return;
    if (UseCount(c) != 0) {
        u8* owner = cl->owner;
        if (owner != nullptr) {
            DialogImageRecord* rec = Record(owner, cl->index);
            u64 pending = rec->pending;
            rec->pending = 0;
            if (list != nullptr && pending != 0 && rec->ready == 0) {
                try {
                    u32 finger = GetU32(reinterpret_cast<VariantU32View*>(list + 0x90));
                    if (static_cast<u32>(rec->finger) == finger) {
                        u8* app = sub_140008d50();
                        AppTouchEntry* e = TouchEntry(app, rec->finger);
                        alignas(16) u8 out[0xa0];
                        std::memset(out, 0, sizeof(out));
                        if ((e->active == 0 || e->token == rec->token) &&
                            sub_140580620(owner, cl->index, out) && pending == GB_FIELD(u64, out, 0x50))
                            rec->ready = pending;
                    }
                } catch (const std::exception& ex) {
                    sub_1405803e0(owner, ex.what());
                } catch (...) {
                    sub_1405803e0(owner, GB_GP(const char, 0x140c844e8));
                }
            }
        }
    }
    ReleaseInline(c);
}

}  // namespace gt::dialogs

GB_HOOK(0x140585900, gt::dialogs::OnAdd_RecordLambda_140585900)
GB_HOOK(0x140585a00, gt::dialogs::OnAdd_RecordLambda_140585a00)
GB_HOOK(0x14058cad0, gt::dialogs::OnAdd_Lambda3_Manager)
GB_HOOK(0x14058cbc0, gt::dialogs::OnAdd_Lambda4_Manager)
GB_HOOK(0x14058ccb0, gt::dialogs::OnAdd_Lambda5_Manager)
GB_HOOK(0x14058cda0, gt::dialogs::OnAdd_Lambda6_Manager)
GB_HOOK(0x14058ce90, gt::dialogs::OnAdd_Lambda7_Manager)
GB_HOOK(0x14058cf80, gt::dialogs::OnAdd_Lambda8_Manager)
GB_HOOK(0x14058d070, gt::dialogs::sub_14058d070)
GB_HOOK(0x14058d080, gt::dialogs::sub_14058d080)
GB_HOOK(0x14058d090, gt::dialogs::sub_14058d090)
GB_HOOK(0x14058d230, gt::dialogs::sub_14058d230)
GB_HOOK(0x14058da70, gt::dialogs::sub_14058da70)
GB_HOOK(0x14058db40, gt::dialogs::sub_14058db40_impl)
GB_HOOK(0x14058dc20, gt::dialogs::sub_14058dc20)
GB_HOOK(0x14058e750, gt::dialogs::sub_14058e750)
GB_HOOK(0x14058e910, gt::dialogs::OnAdd_Lambda_14058e910)
GB_HOOK(0x14058eb60, gt::dialogs::OnAdd_Lambda_14058eb60)
GB_HOOK(0x14058ed40, gt::dialogs::OnAdd_Lambda_14058ed40)
GB_HOOK(0x14058eea0, gt::dialogs::OnAdd_Lambda_14058eea0)
GB_HOOK(0x14058f080, gt::dialogs::OnAdd_Lambda_14058f080)
