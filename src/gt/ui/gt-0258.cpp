// Batch gt-0258 (work/batches.json index 257): 0x1403a4720..0x1403a6a8c.
// GUI "action list" interpreter (text / type / fade / fade_out / hotkey /
// disable / enable_component / disable_component / call), the
// ScrollBarRender component (ctor + recursive attach), a store-menu
// configuration record (copy ctor / dtors), the std::function wiring of a large
// App-side object (0x1403a58e0) and the "action|store\nlocation|gem\n" request
// helper (0x1403a6260).
//
// Translated from the disassembly (chunk 14039b1d0.asm, out/cache/text.dis);
// Hex-Rays was a hint only.  Landing pads are reproduced with RAII guards in
// the same order as the original cleanup code.
//
// Raw layouts used here (opaque objects, GB_FIELD):
//   ActionEntry (0x70): std::string key +0x00, target +0x20, value +0x40,
//                       i32 a +0x60, b +0x64, c +0x68
//   Entry98 (0x98):     std::string +0x00 +0x20, 24 POD bytes +0x40,
//                       std::string +0x58 +0x78
//   Rec158 (copy 0x1403a4b10, dtor 0x1403a68f0): POD +0x00..+0x98,
//     vector<POD> +0x98, u8 +0xb0, std::string +0xb8, POD +0xd8..+0xf8,
//     vector<POD> +0xf8, vector<POD> +0x110, vector<Entry98> +0x128,
//     u64 +0x140, +0x148, boost sp_counted_base* +0x150
//   action interpreter `self` (0x1403a4720): std::string +0x10 (replacement
//     for target "PurchaseMenu"), root entity +0x30, u8 +0x38, i32 +0x3c,
//     i32 +0x40
#include <cstdint>
#include <cstring>
#include <emmintrin.h>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void sub_140acf650(void* str);                    // std::string::_M_dispose
void* sub_140af2030(std::uint64_t size);          // operator new(size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create
void sub_140ad2440(void* dst, const void* src);   // std::string::_M_assign
[[noreturn]] void sub_140b99cb0();                // std::__throw_bad_function_call

// original code
void sub_1400883a0(void* str, const char* p, std::uint64_t n);  // string construct (p, p+n)
void sub_140075c40(void* str, const char* s, void* alloc);      // string(const char*)
bool sub_140076850(const void* str, const char* s);             // string == const char*
std::uint32_t sub_1405bf190();
char* sub_140008d50();  // App singleton
void* sub_1405e9310(void* entity, const void* name);
void sub_1405ee820(void* comp, int on, std::uint32_t b, std::uint32_t c, float f, std::uint32_t v);
void sub_1405f48b0(void* comp, std::uint32_t a, std::uint32_t b, std::uint32_t c, void* str);
void sub_1405f30f0(void* comp, const void* str);
void sub_1405f6040(void* comp, std::uint32_t a);
void sub_1405f5910(void* comp, const void* str, std::uint32_t a);
void sub_1405f5ab0(void* comp, const void* str, std::uint32_t a);
void sub_1405f16a0(void* comp, int on);
void sub_1405f3ae0(void* comp, int on, std::uint32_t b, std::uint32_t c, std::uint32_t v);
void sub_1403a4720(void* self, void* vec);
void sub_1403a4a80(void* entry);
void sub_1403a51a0(void* comp);
void sub_1403a5250(void* entity);
void sub_1405eb320(void* comp);
void sub_1405ed160(void* comp);
void* sub_1405e98f0(void* entity, const void* name);
void sub_1405e9bd0(void* entity, const void* name);
void sub_1405e92c0(void* entity, void* comp);
void sub_140088ca0(void* p, void* variant_part);
void sub_14079a8e0(void* out_vec);
void sub_140b7f180(void* vec);    // ~vector<ActionEntry>
void sub_140b7f210(void* entry);  // ~ActionEntry
void sub_140077ce0(void* sp);     // sp_counted_base release slow path
std::uint64_t sub_140061ac0(void* game, float x, float y);
std::uint64_t sub_1405d3270(int phase, float x, float y, int finger);
void sub_1405fa930(void* out_vec2, void* comp);
void sub_1405faf30(void* out_vec2, void* comp, void* opt);
void sub_1400ae450(void* src_fn, void* dst_fn);   // boost::function assign
void* sub_14008c840(void* out_conn, void* signal, void* slot);
void sub_140001ae0(void* weak_count);             // weak release
void sub_14000eef0(void* slot);                   // ~slot
void sub_140078310(void* tracked_vec);            // ~vector<tracked variant>
// lambda managers / invokers
bool sub_1403ad0e0(void*, const void*, int);
bool sub_1403ad0a0(void*);
bool sub_1403ad130(void*, const void*, int);
bool sub_1403ad120(void*);
bool sub_1403ad170(void*, const void*, int);
void sub_1403af600(void*, float*, std::int32_t*, std::int32_t*);
bool sub_1403ad1b0(void*, const void*, int);
void sub_1403af620(void*, std::int32_t*, void*);
bool sub_1403ad930(void*, const void*, int);
void sub_1403af700(void*, std::uint8_t*);
bool sub_1403acd60(void*, const void*, int);
bool sub_1403acac0(void*, const void*, int);
bool sub_1403acb30(void*, const void*, int);
bool sub_1403acb70(void*, const void*, int);
bool sub_1403acbb0(void*, const void*, int);
bool sub_1403acbf0(void*, const void*, int);
bool sub_1403acc30(void*, const void*, int);
bool sub_1403accd0(void*, const void*, int);
bool sub_1403acd20(void*, const void*, int);
bool sub_1403acda0(void*, const void*, int);
bool sub_1403acde0(void*, const void*, int);
bool sub_1403ace20(void*, const void*, int);
bool sub_1403ace60(void*, const void*, int);
bool sub_1403acea0(void*, const void*, int);
bool sub_1403aced0(void*, const void*, int);
void sub_1403ae560();
void sub_1403ae6a0();
void sub_1403aeac0();
void sub_1403aeb70();
void sub_1403aecc0();
void sub_1403aee10();
void sub_1403acc70();
void sub_1403acd10();
void sub_1403b9d00();
void sub_1403b9e00();
void sub_1403aee20();
void sub_1403ae2a0();
void sub_1403ae330();
void sub_1403aee40();
void sub_1403aef20();
}

namespace gt::ui {
namespace {

using gt::enet::RawStdFunction;
using gt::enet::RawString;
using gt::enet::SpCountedBase;
using gt::enet::StdFunctionManager;

#define F(T, B, OFF) GB_FIELD(T, B, OFF)

template <class Fn>
struct Cleanup {
    Fn fn;
    bool armed = true;
    ~Cleanup() {
        if (armed) fn();
    }
};

inline std::uint64_t Load64(const char* p) {
    std::uint64_t v;
    std::memcpy(&v, p, 8);
    return v;
}
inline std::uint32_t Load32(const char* p) {
    std::uint32_t v;
    std::memcpy(&v, p, 4);
    return v;
}
inline std::uint16_t Load16(const char* p) {
    std::uint16_t v;
    std::memcpy(&v, p, 2);
    return v;
}

// Inlined ~std::string (normal path): sized operator delete.
inline void DisposeInline(void* sp) {
    RawString* s = static_cast<RawString*>(sp);
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Inlined std::string copy constructor as emitted in this chunk: the
// terminating NUL is copied together with the characters.
inline void CopyConstruct(void* dp, const void* sp) {
    RawString* d = static_cast<RawString*>(dp);
    const RawString* s = static_cast<const RawString*>(sp);
    char* dst = d->buf;
    d->p = dst;
    const char* src = s->p;
    std::uint64_t n = s->n;
    if (n > 15) {
        dst = sub_140ad2550(d, &n, 0);
        d->p = dst;
        d->cap = n;
    }
    if (n == 0)
        *dst = *src;
    else
        std::memcpy(dst, src, n + 1);
    d->n = n;
}

// Inline 15-character "ScrollBarRender" std::string (SSO).
inline void InitScrollBarRender(RawString* s) {
    s->p = s->buf;
    std::memcpy(s->buf, "ScrollBarRender", 16);
    s->n = 15;
}

// Inlined destructor of an Entry98 (strings at +0x78, +0x58, +0x20, +0x00).
inline void DestroyEntry98(char* e) {
    DisposeInline(e + 0x78);
    DisposeInline(e + 0x58);
    DisposeInline(e + 0x20);
    DisposeInline(e + 0x00);
}

// vector<POD> storage release: operator delete(begin, cap - begin).
inline void FreeVec(char* rec, std::uint32_t off) {
    char* b = F(char*, rec, off);
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(F(char*, rec, off + 0x10) - b));
}

// Inlined destructor of a Rec158 (used at +0x00 and at +0x10).
inline void DestroyRec158(char* r) {
    SpCountedBase* sp = F(SpCountedBase*, r, 0x150);
    if (sp != nullptr) {
        if (F(std::uint64_t, sp, 0x8) == 0x100000001ull) {
            F(std::uint64_t, sp, 0x8) = 0;
            GB_VCALL(void(void*), sp, 0x10)(sp);
            GB_VCALL(void(void*), sp, 0x18)(sp);
        } else if (__atomic_sub_fetch(&sp->use_count, 1, __ATOMIC_ACQ_REL) == 0) {
            sub_140077ce0(sp);
        }
    }
    char* end = F(char*, r, 0x130);
    char* it = F(char*, r, 0x128);
    if (end != it) {
        do {
            DestroyEntry98(it);
            it += 0x98;
        } while (end != it);
        it = F(char*, r, 0x128);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(F(char*, r, 0x138) - it));
    FreeVec(r, 0x110);
    FreeVec(r, 0xf8);
    DisposeInline(r + 0xb8);
    FreeVec(r, 0x98);
}

// Copies the byte range of a vector<POD> (allocation of end - begin bytes).
inline void CopyPodVector(char* d, const char* s, std::uint32_t off) {
    std::uint64_t bytes = static_cast<std::uint64_t>(F(char*, s, off + 8) - F(char*, s, off));
    char* p = nullptr;
    if (bytes != 0) p = static_cast<char*>(sub_140af2030(bytes));
    F(char*, d, off) = p;
    F(char*, d, off + 8) = p;
    F(char*, d, off + 0x10) = p + bytes;
    const char* sb = F(char*, s, off);
    std::int64_t n = F(char*, s, off + 8) - sb;
    if (n > 0) {
        std::memcpy(p, sb, static_cast<std::uint64_t>(n));
        p += n;
    }
    F(char*, d, off + 8) = p;
}

// std::function<> member move-assigned from a lambda (swap with a temporary,
// then destroy the old functor with manager op 3).
inline void AssignFn(char* obj, std::uint32_t off, void* data0, StdFunctionManager mgr, void* inv) {
    RawStdFunction* f = &F(RawStdFunction, obj, off);
    RawStdFunction tmp;
    tmp.storage[0] = f->storage[0];
    tmp.storage[1] = f->storage[1];
    f->storage[0] = reinterpret_cast<std::uint64_t>(data0);
    f->storage[1] = 0;
    tmp.manager = f->manager;
    tmp.invoker = f->invoker;
    f->manager = mgr;
    f->invoker = inv;
    if (tmp.manager != nullptr) tmp.manager(&tmp, &tmp, 3);
}

// boost::function with a stored functor (vtable pointer, bit 0 = trivial).
struct BoostFn {
    std::uintptr_t vtable;
    void* functor[3];
};

inline void DestroyBoostFn(std::uintptr_t vt, void* functor) {
    if (vt != 0 && (vt & 1) == 0) {
        auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~static_cast<std::uintptr_t>(1));
        if (mgr != nullptr) mgr(functor, functor, 2);
    }
}

// signal.connect(boost::function{self}) with the connection discarded.
inline void ConnectSlot(char* self, std::uint64_t vtable_va, std::uint32_t signal_off) {
    gt::enet::Signals2Slot slot;
    std::memset(&slot, 0, 0x20);
    BoostFn tmp;
    tmp.functor[0] = self;
    tmp.vtable = reinterpret_cast<std::uintptr_t>(GB_GP(char, vtable_va)) | 1;
    {
        Cleanup slotFail{[&] {
            DestroyBoostFn(slot.function_vtable, slot.function_storage);
            sub_140078310(&slot);
        }};
        Cleanup tmpFail{[&] { DestroyBoostFn(tmp.vtable, tmp.functor); }};
        sub_1400ae450(&tmp, &slot.function_vtable);
        tmpFail.armed = false;
        slotFail.armed = false;
    }
    DestroyBoostFn(tmp.vtable, tmp.functor);
    void* conn[2];
    {
        Cleanup slotFail{[&] { sub_14000eef0(&slot); }};
        sub_14008c840(conn, F(void*, self, signal_off), &slot);
        if (conn[1] != nullptr) sub_140001ae0(conn[1]);
        slotFail.armed = false;
    }
    sub_14000eef0(&slot);
}

}  // namespace

// 0x1403a4720: applies a vector<ActionEntry> to the entities below self+0x30.
void ApplyGuiActions(char* self, char** vec) {
    char* it = vec[0];
    char* end = vec[1];
    if (it == end) return;
    for (;;) {
        void* root = F(void*, self, 0x30);
        if (root == nullptr) return;
        void* target = it + 0x20;
        if (F(std::uint64_t, it, 0x28) == 12) {
            const char* t = F(char*, it, 0x20);
            if (Load64(t) == 0x6573616863727550ull && Load32(t + 8) == 0x756e654du)  // "PurchaseMenu"
                target = self + 0x10;
        }
        void* comp = sub_1405e9310(root, target);
        if (comp != nullptr) {
            std::uint64_t len = F(std::uint64_t, it, 0x8);
            const char* key = F(char*, it, 0x0);
            bool handled = true;
            if (len == 4) {
                std::uint32_t k = Load32(key);
                if (k == 0x74786574u) {  // "text"
                    sub_1405f30f0(comp, it + 0x40);
                } else if (k == 0x65707974u) {  // "type"
                    RawString s;
                    s.p = s.buf;
                    sub_1400883a0(&s, F(char*, it, 0x40), F(std::uint64_t, it, 0x48));
                    {
                        Cleanup g{[&] { sub_140acf650(&s); }};
                        sub_1405f48b0(comp, F(std::uint32_t, it, 0x60), F(std::uint32_t, it, 0x64),
                                      F(std::uint32_t, it, 0x68), &s);
                        g.armed = false;
                    }
                    DisposeInline(&s);
                } else if (k == 0x65646166u) {  // "fade"
                    std::uint32_t v = sub_1405bf190();
                    sub_1405ee820(comp, F(std::int32_t, it, 0x60) != 0, F(std::uint32_t, it, 0x64),
                                  F(std::uint32_t, it, 0x68), 1.0f, v);
                } else {
                    handled = false;
                }
            } else if (len == 6) {
                if (Load32(key) == 0x6b746f68u && Load16(key + 4) == 0x7965)  // "hotkey"
                    sub_1405f6040(comp, F(std::uint32_t, it, 0x60));
                else
                    handled = false;
            } else if (len == 17) {
                if (((Load64(key) ^ 0x5f656c6261736964ull) | (Load64(key + 8) ^ 0x6e656e6f706d6f63ull)) == 0 &&
                    key[16] == 't')  // "disable_component"
                    sub_1405f5910(comp, it + 0x40, F(std::uint32_t, it, 0x60));
                else
                    handled = false;
            } else if (len == 16) {
                if (((Load64(key) ^ 0x635f656c62616e65ull) | (Load64(key + 8) ^ 0x746e656e6f706d6full)) == 0)
                    sub_1405f5ab0(comp, it + 0x40, F(std::uint32_t, it, 0x60));  // "enable_component"
                else
                    handled = false;
            } else if (len == 7) {
                if (Load32(key) == 0x61736964u && Load32(key + 3) == 0x656c6261u)  // "disable"
                    sub_1405f16a0(comp, F(std::int32_t, it, 0x60) != 0);
                else
                    handled = false;
            } else if (len == 8 && Load64(key) == 0x74756f5f65646166ull) {  // "fade_out"
                std::uint32_t v = sub_1405bf190();
                sub_1405f3ae0(comp, F(std::int32_t, it, 0x60) != 0, F(std::uint32_t, it, 0x64),
                              F(std::uint32_t, it, 0x68), v);
            } else {
                handled = false;
            }
            if (!handled && sub_140076850(it, GB_GP(const char, 0x140c36970))) {  // "call"
                F(std::uint8_t, self, 0x38) = 1;
                F(std::uint32_t, self, 0x40) = sub_1405bf190();
                char* app = sub_140008d50();
                std::uint32_t base = F(std::int32_t, self, 0x40) != 0 ? F(std::uint32_t, app, 0x1d4)
                                                                      : F(std::uint32_t, app, 0x1cc);
                F(std::uint32_t, self, 0x3c) = base + F(std::uint32_t, it, 0x60);
            }
        }
        it += 0x70;
        if (it == end) return;
    }
}

// 0x1403a4a80: Entry98 destructor.
void Entry98_Destroy(char* e) { DestroyEntry98(e); }

// 0x1403a4b10: Rec158 copy constructor.  Returns the copied sp_counted_base*.
std::uint64_t Rec158_Copy(char* d, const char* s) {
    std::memcpy(d, s, 0x98);
    CopyPodVector(d, s, 0x98);
    Cleanup v98{[&] { FreeVec(d, 0x98); }};
    F(char*, d, 0xb8) = d + 0xc8;
    F(std::uint8_t, d, 0xb0) = F(std::uint8_t, s, 0xb0);
    sub_1400883a0(d + 0xb8, F(char*, s, 0xb8), F(std::uint64_t, s, 0xc0));
    Cleanup sb8{[&] { sub_140acf650(d + 0xb8); }};
    std::memcpy(d + 0xd8, s + 0xd8, 0x20);
    F(char*, d, 0x108) = nullptr;
    F(char*, d, 0xf8) = nullptr;
    F(char*, d, 0x100) = nullptr;
    CopyPodVector(d, s, 0xf8);
    Cleanup vf8{[&] { FreeVec(d, 0xf8); }};
    F(char*, d, 0x110) = nullptr;
    F(char*, d, 0x118) = nullptr;
    F(char*, d, 0x120) = nullptr;
    CopyPodVector(d, s, 0x110);
    Cleanup v110{[&] { FreeVec(d, 0x110); }};

    std::uint64_t bytes = static_cast<std::uint64_t>(F(char*, s, 0x130) - F(char*, s, 0x128));
    F(char*, d, 0x138) = nullptr;
    F(char*, d, 0x128) = nullptr;
    F(char*, d, 0x130) = nullptr;
    char* begin = nullptr;
    if (bytes != 0) begin = static_cast<char*>(sub_140af2030(bytes));
    F(char*, d, 0x128) = begin;
    F(char*, d, 0x138) = begin + bytes;
    F(char*, d, 0x130) = begin;
    Cleanup v128{[&] { FreeVec(d, 0x128); }};
    char* cur = begin;
    {
        Cleanup elems{[&] {
            for (char* p = begin; p != cur; p += 0x98) sub_1403a4a80(p);
        }};
        const char* send = F(char*, s, 0x130);
        for (const char* si = F(char*, s, 0x128); send != si; si += 0x98) {
            CopyConstruct(cur + 0x00, si + 0x00);
            Cleanup e0{[&] { sub_140acf650(cur + 0x00); }};
            CopyConstruct(cur + 0x20, si + 0x20);
            Cleanup e1{[&] { sub_140acf650(cur + 0x20); }};
            std::memcpy(cur + 0x40, si + 0x40, 0x18);
            CopyConstruct(cur + 0x58, si + 0x58);
            Cleanup e2{[&] { sub_140acf650(cur + 0x58); }};
            CopyConstruct(cur + 0x78, si + 0x78);
            e2.armed = e1.armed = e0.armed = false;
            cur += 0x98;
        }
        elems.armed = false;
    }
    v128.armed = v110.armed = vf8.armed = sb8.armed = v98.armed = false;

    F(char*, d, 0x130) = cur;
    F(std::uint64_t, d, 0x140) = F(std::uint64_t, s, 0x140);
    F(std::uint64_t, d, 0x148) = F(std::uint64_t, s, 0x148);
    SpCountedBase* sp = F(SpCountedBase*, s, 0x150);
    F(SpCountedBase*, d, 0x150) = sp;
    if (sp != nullptr) {
        if (__atomic_fetch_add(&sp->use_count, 1, __ATOMIC_ACQ_REL) == 0x7fffffff) __builtin_trap();
    }
    return reinterpret_cast<std::uint64_t>(sp);
}

// 0x1403a51a0: ScrollBarRender component constructor.
void ScrollBarRender_Construct(char* self) {
    sub_1405eb320(self);
    Cleanup base{[&] { sub_1405ed160(self); }};
    F(std::uint64_t, self, 0xd0) = 0;
    F(void*, self, 0x0) = GB_GP(void, 0x140c371d0);
    F(std::uint8_t, self, 0xd8) = 0;
    RawString name;
    InitScrollBarRender(&name);
    {
        Cleanup g{[&] { sub_140acf650(&name); }};
        sub_140ad2440(self + 0x18, &name);
        g.armed = false;
    }
    DisposeInline(&name);
    base.armed = false;
}

// 0x1403a5250: (re)attaches a ScrollBarRender component to every entity of a
// subtree that already has one.
void ScrollBarRender_Refresh(char* entity) {
    RawString name;
    InitScrollBarRender(&name);
    void* found;
    {
        Cleanup g{[&] { sub_140acf650(&name); }};
        found = sub_1405e98f0(entity, &name);
        g.armed = false;
    }
    DisposeInline(&name);
    if (found != nullptr) {
        InitScrollBarRender(&name);
        {
            Cleanup g{[&] { sub_140acf650(&name); }};
            sub_1405e9bd0(entity, &name);
            g.armed = false;
        }
        DisposeInline(&name);
        void* comp = sub_140af2030(0xe0);
        {
            Cleanup g{[&] { sub_140af1ff0(comp, 0xe0); }};
            sub_1403a51a0(comp);
            g.armed = false;
        }
        sub_1405e92c0(entity, comp);
    }
    char* head = entity + 0x48;
    for (char* n = F(char*, entity, 0x48); head != n; n = F(char*, n, 0x0)) sub_1403a5250(F(void*, n, 0x10));
}

// 0x1403a5390: runs the action list named by a Variant ("back" -> built-in
// list, otherwise a single {"print_tree", "GUI", ""} entry).
void RunGuiActionVariant(char* self, char* var) {
    if (F(std::int32_t, var, 0x48) == 0) {
        void* src = F(void*, var, 0x88);
        F(std::int32_t, var, 0x48) = 6;
        F(std::uint64_t, var, 0x50) = 0;
        if (src == nullptr) return;
        sub_140088ca0(F(void*, src, 0x8), var + 0x48);
    }
    char* obj = F(char*, var, 0x50);
    if (obj == nullptr) return;
    RawString name;
    name.p = name.buf;
    sub_1400883a0(&name, F(char*, obj, 0x28), F(std::uint64_t, obj, 0x30));
    Cleanup nameG{[&] { sub_140acf650(&name); }};

    char* vec[3];
    if (name.n == 4 && Load32(name.p) == 0x6b636162u) {  // "back"
        sub_14079a8e0(vec);
    } else {
        alignas(16) char tmp[0x70];
        std::memset(tmp, 0, sizeof tmp);
        char alloc;
        sub_140075c40(tmp + 0x00, GB_GP(const char, 0x140c36975), &alloc);  // "print_tree"
        Cleanup t0{[&] { sub_140acf650(tmp + 0x00); }};
        sub_140075c40(tmp + 0x20, GB_GP(const char, 0x140c36980), &alloc);  // "GUI"
        Cleanup t1{[&] { sub_140acf650(tmp + 0x20); }};
        sub_140075c40(tmp + 0x40, GB_GP(const char, 0x140c36984), &alloc);  // ""
        t1.armed = t0.armed = false;
        Cleanup tAll{[&] { sub_140b7f210(tmp); }};
        char* p = static_cast<char*>(sub_140af2030(0x70));
        {
            Cleanup pdel{[&] { sub_140af1ff0(p, 0x70); }};
            CopyConstruct(p + 0x00, tmp + 0x00);
            Cleanup p0{[&] { sub_140acf650(p + 0x00); }};
            CopyConstruct(p + 0x20, tmp + 0x20);
            Cleanup p1{[&] { sub_140acf650(p + 0x20); }};
            CopyConstruct(p + 0x40, tmp + 0x40);
            std::memcpy(p + 0x60, tmp + 0x60, 0x10);
            p1.armed = p0.armed = pdel.armed = false;
        }
        tAll.armed = false;
        DisposeInline(tmp + 0x40);
        DisposeInline(tmp + 0x20);
        DisposeInline(tmp + 0x00);
        vec[0] = p;
        vec[1] = p + 0x70;
        vec[2] = p + 0x70;
    }
    {
        Cleanup vecG{[&] { sub_140b7f180(vec); }};
        sub_1403a4720(self, vec);
        vecG.armed = false;
    }
    char* b = vec[0];
    char* e = vec[1];
    for (char* it = b; e != it; it += 0x70) {
        DisposeInline(it + 0x40);
        DisposeInline(it + 0x20);
        DisposeInline(it + 0x00);
    }
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(vec[2] - b));
    nameG.armed = false;
    DisposeInline(&name);
}

// 0x1403a58e0: installs the std::function callbacks and signal slots of a
// large App-side object (all lambdas capture `self`).
void WireCallbacks(char* self) {
    AssignFn(self, 0xb608, self, sub_1403acac0, reinterpret_cast<void*>(sub_1403ae560));
    AssignFn(self, 0xb588, self, sub_1403acb30, reinterpret_cast<void*>(sub_1403ae6a0));
    AssignFn(self, 0xb5a8, self, sub_1403acb70, reinterpret_cast<void*>(sub_1403aeac0));
    AssignFn(self, 0xb5c8, self, sub_1403acbb0, reinterpret_cast<void*>(sub_1403aeb70));
    AssignFn(self, 0xb5e8, self, sub_1403acbf0, reinterpret_cast<void*>(sub_1403aecc0));
    AssignFn(self, 0xb628, self, sub_1403acc30, reinterpret_cast<void*>(sub_1403aee10));
    AssignFn(self, 0xb648, self, sub_1403accd0, reinterpret_cast<void*>(sub_1403acc70));
    AssignFn(self, 0xb6c8, self, sub_1403acd20, reinterpret_cast<void*>(sub_1403acd10));
    {
        // Same pattern, but the old functor is not destroyed when its manager
        // is the one being installed (pointer read from .rdata 0x140d05e90).
        RawStdFunction* f = &F(RawStdFunction, self, 0xb688);
        RawStdFunction tmp;
        tmp.storage[0] = f->storage[0];
        tmp.storage[1] = f->storage[1];
        f->storage[0] = reinterpret_cast<std::uint64_t>(self);
        f->storage[1] = 0;
        tmp.manager = f->manager;
        tmp.invoker = f->invoker;
        f->manager = sub_1403acd60;
        f->invoker = reinterpret_cast<void*>(sub_1403b9d00);
        if (tmp.manager != nullptr && tmp.manager != GB_G(StdFunctionManager, 0x140d05e90))
            tmp.manager(&tmp, &tmp, 3);
    }
    AssignFn(self, 0xb6a8, self, sub_1403acda0, reinterpret_cast<void*>(sub_1403b9e00));
    ConnectSlot(self, 0x140c37140, 0xdf30);
    AssignFn(self, 0xb9e8, self, sub_1403acde0, reinterpret_cast<void*>(sub_1403aee20));
    AssignFn(self, 0xba08, self, sub_1403ace20, reinterpret_cast<void*>(sub_1403ae2a0));
    AssignFn(self, 0xb668, self, sub_1403ace60, reinterpret_cast<void*>(sub_1403ae330));
    AssignFn(self, 0xb9c8, nullptr, sub_1403acea0, reinterpret_cast<void*>(sub_1403aee40));
    AssignFn(self, 0xb9a8, self, sub_1403aced0, reinterpret_cast<void*>(sub_1403aef20));
    ConnectSlot(self, 0x140c37150, 0xdf48);
    ConnectSlot(self, 0x140c37160, 0xdf60);
}

namespace {
// Local std::function<...> destroyed with manager op 3 (normal and unwind).
struct LocalFn : RawStdFunction {
    ~LocalFn() {
        if (manager != nullptr) manager(this, this, 3);
    }
};
}  // namespace

// 0x1403a6260: builds the store-request lambdas and runs them
// (sends "action|store\nlocation|gem\n").
void OpenGemStore(void* self, std::uint8_t flag_arg) {
    std::uint8_t flag = 0;
    LocalFn f0{{{reinterpret_cast<std::uint64_t>(self), 0}, sub_1403ad0e0, reinterpret_cast<void*>(sub_1403ad0a0)}};
    LocalFn f1{{{reinterpret_cast<std::uint64_t>(self), 0}, sub_1403ad130, reinterpret_cast<void*>(sub_1403ad120)}};
    LocalFn f2{{{reinterpret_cast<std::uint64_t>(self), 0}, sub_1403ad170, reinterpret_cast<void*>(sub_1403af600)}};
    LocalFn f3{{{reinterpret_cast<std::uint64_t>(self), reinterpret_cast<std::uint64_t>(&flag)}, sub_1403ad1b0,
                reinterpret_cast<void*>(sub_1403af620)}};
    LocalFn f4{{{0, 0}, nullptr, nullptr}};
    char* heap = static_cast<char*>(sub_140af2030(0x18));
    F(void*, heap, 0x0) = self;
    F(std::uint8_t, heap, 0x8) = flag_arg;
    F(void*, heap, 0x10) = &flag;
    f4.storage[0] = reinterpret_cast<std::uint64_t>(heap);
    f4.storage[1] = 0;
    f4.manager = sub_1403ad930;
    f4.invoker = reinterpret_cast<void*>(sub_1403af700);

    if (sub_1403ad0a0(&f0)) return;
    if (sub_1403ad120(&f1)) {
        float x = -10.0f;
        std::int32_t y = 0;
        std::int32_t z = 100;
        sub_1403af600(&f2, &x, &y, &z);
    }
    RawString s;
    s.p = s.buf;
    std::uint64_t len = 26;
    char* p = sub_140ad2550(&s, &len, 0);
    s.p = p;
    s.cap = len;
    std::memcpy(p, "action|store\nlocation|gem\n", 26);
    p[len] = 0;
    s.n = len;
    std::int32_t kind = 2;
    {
        Cleanup g{[&] { sub_140acf650(&s); }};
        if (f3.manager == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, std::int32_t*, RawString*)>(f3.invoker)(&f3, &kind, &s);
        g.armed = false;
    }
    DisposeInline(&s);
    std::uint8_t b = 0;
    if (f4.manager == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, std::uint8_t*)>(f4.invoker)(&f4, &b);
}

// 0x1403a6660: lambda invoker: touch release at (x, y).
std::uint64_t TouchReleaseAt(void** self, const float* xy) {
    sub_140061ac0(*self, xy[0], xy[1]);
    F(std::uint8_t, *self, 0x11448) = 0;
    return sub_1405d3270(1, xy[0], xy[1], 0);
}

// 0x1403a66b0: centre of a named child entity (size * 0.5 + pos), or (-1,-1).
float* GetChildCenter(float* out, void* entity, const void* name) {
    if (entity != nullptr) {
        void* comp = sub_1405e9310(entity, name);
        if (comp != nullptr) {
            alignas(8) float size[2];
            sub_1405fa930(size, comp);
            __m128 v = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(size)));
            v = _mm_mul_ps(v, _mm_load_ps(GB_GP(const float, 0x140c37360)));
            std::uint64_t opt = 0;
            alignas(8) float pos[2];
            sub_1405faf30(pos, comp, &opt);
            v = _mm_add_ps(v, _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(pos))));
            _mm_storel_pi(reinterpret_cast<__m64*>(out), v);
            return out;
        }
    }
    std::uint64_t m1 = 0xbf800000bf800000ull;
    std::memcpy(out, &m1, 8);
    return out;
}

// 0x1403a6750: destructor of an object holding a Rec158 at +0x10.
void Rec158Holder_Destroy(char* self) { DestroyRec158(self + 0x10); }

// 0x1403a68f0: Rec158 destructor.
void Rec158_Destroy(char* self) { DestroyRec158(self); }

#undef F

}  // namespace gt::ui

GB_HOOK(0x1403a4720, gt::ui::ApplyGuiActions)
GB_HOOK(0x1403a4a80, gt::ui::Entry98_Destroy)
GB_HOOK(0x1403a4b10, gt::ui::Rec158_Copy)
GB_HOOK(0x1403a51a0, gt::ui::ScrollBarRender_Construct)
GB_HOOK(0x1403a5250, gt::ui::ScrollBarRender_Refresh)
GB_HOOK(0x1403a5390, gt::ui::RunGuiActionVariant)
GB_HOOK(0x1403a58e0, gt::ui::WireCallbacks)
GB_HOOK(0x1403a6260, gt::ui::OpenGemStore)
GB_HOOK(0x1403a6660, gt::ui::TouchReleaseAt)
GB_HOOK(0x1403a66b0, gt::ui::GetChildCenter)
GB_HOOK(0x1403a6750, gt::ui::Rec158Holder_Destroy)
GB_HOOK(0x1403a68f0, gt::ui::Rec158_Destroy)
