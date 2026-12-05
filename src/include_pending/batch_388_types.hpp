// Batch 388 (pr-0389) pending types and inline helpers: Proton SDK
// shared/Entity/{Filter,FilterInput,FocusInput,FocusRender,FocusUpdate,
// Interpolate,LogDisplay,OverlayRender}Component.cpp.
//
// All layouts below are observed in the disassembly of the batch functions
// (offsets are asserted).  Helpers reproduce code that the original inlines
// (Variant getters/setters, std::string SSO handling, boost::function /
// boost::signals2 slot construction, std::deque<std::string> internals).
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
// --- runtime (bound to the original instances) ---------------------------
void* sub_140af2030(std::uint64_t n);                                   // operator new
void sub_140af1ff0(void* p, std::uint64_t n);                           // operator delete(p, n)
void sub_140acf650(gt::enet::RawString* s);                             // string::_M_dispose
void sub_140ad2440(gt::enet::RawString* dst, const gt::enet::RawString* src);  // string::_M_assign
char* sub_140ad2550(gt::enet::RawString* s, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
gt::enet::RawString* sub_140ad2390(gt::enet::RawString* s, const char* p, std::uint64_t n);  // string::_M_append
void sub_1400883a0(gt::enet::RawString* s, const char* p, std::uint64_t n);  // string::_M_construct(p, n)
void sub_140075c40(gt::enet::RawString* s, const char* lit, void* alloc);    // string(const char*, alloc)
[[noreturn]] void sub_140b99a30(const char* what);                      // __throw_length_error
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

// --- boost::signals2 / boost::function instantiations ---------------------
void sub_140001ae0(void* pn);                                           // sp_counted_base::weak_release
void sub_140001a90(void* pn);                                           // sp_counted_base::release
void sub_140001b10(void* slot, void* trackable);                        // slot::track(const trackable&)
void sub_140088600(void* slot, void* tracked);                          // slot tracked_objects.push_back
void sub_140088570(void* tracked);                                      // ~variant<weak_ptr...>
void sub_140088b80(void* lock);                                         // ~garbage_collecting_lock
void sub_140b6df20(void* lock);                                         // garbage_collecting_lock buffer dtor
void sub_140078310(void* slot);                                         // ~slot_base tracked vector
void sub_1400040b0(void* slot);                                         // ~slot<void(VariantList*)>
void sub_1400f9330(void* slot);                                         // ~slot<void(Variant*)>
void sub_1400ab140(void* src_fn, void* dst_fn);                         // function1<void,VariantList*> assign
void sub_14010e220(void* src_fn, void* dst_fn);                         // function1<void,Variant*> assign
void sub_140097750(void* conn, void* impl, std::int32_t* group, void* slot);  // signal<void(VariantList*)>::connect(group, slot)
void sub_1402ef6a0(void* conn, void* impl, std::int32_t* group, void* slot);  // signal<void(Variant*)>::connect(group, slot)
void sub_14010eac0(void* conn, void* impl, void* slot);                 // signal<void(Variant*)>::connect(slot)
void sub_1400a9470(void* conn, void* impl, void* lock, std::int32_t* group, void* slot);  // nolock_connect
void sub_140088ca0(void* sig_impl, void* variant);                      // signal<void(Variant*)>::operator()
void sub_140089660(void* sig_impl);                                     // signal<void()>::operator()

// --- Proton ------------------------------------------------------------
char* sub_140008d50();                                                  // GetBaseApp()
void sub_1405c0d60(const char* fmt, ...);                               // LogError
void* sub_1405cfad0(void* db, const gt::enet::RawString* name);         // VariantDB::GetVar
void* sub_1405cf650(void* db, const gt::enet::RawString* name);         // VariantDB::GetVarIfExists
void* sub_1405cf700(void* db, const gt::enet::RawString* name, void* def);  // VariantDB::GetVarWithDefault
char* sub_1405cff00(void* db, const gt::enet::RawString* name);         // VariantDB::GetFunction
void sub_140622750(void* v);                                            // Variant::~Variant
void sub_140627f00(void* dst, const void* src);                         // Variant::Set(const Variant&)
void* sub_140623680(void* v);                                           // Variant::GetSigOnChanged
std::uint8_t* sub_140001db0(void* v);                                   // Variant::GetVector2
void sub_1405eb320(void* comp);                                         // EntityComponent::EntityComponent
void sub_1405ed160(void* comp);                                         // EntityComponent::~EntityComponent
void sub_1405ece20(void* comp);                                         // EntityComponent::OnRemove
}

namespace proton::b388 {

using gt::enet::RawString;

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}
inline char* At(const void* base, std::uintptr_t off) {
    return reinterpret_cast<char*>(const_cast<void*>(base)) + off;
}

// Runs f() when the scope is left while still armed (used for the cleanup
// that the original performs in its landing pads).
template <class Fn>
struct OnUnwind {
    Fn f;
    bool armed = true;
    ~OnUnwind() {
        if (armed) f();
    }
    void disarm() { armed = false; }
};
template <class Fn>
OnUnwind(Fn) -> OnUnwind<Fn>;

// ---------------------------------------------------------------------------
// Variant (stride 0x48)
struct Variant388 {
    std::int32_t type;                 // +0x00 eType (1 float, 3 vector2, 5 uint32, 8 rect, 9 int32)
    std::uint32_t pad_04;              // +0x04
    void* pvoid;                       // +0x08
    alignas(8) std::uint8_t var[16];   // +0x10 m_var
    RawString str;                     // +0x20 m_string
    void* sig;                         // +0x40 m_pSig_onChanged (signal object, impl at +8)
};
static_assert(offsetof(Variant388, type) == 0x00);
static_assert(offsetof(Variant388, pvoid) == 0x08);
static_assert(offsetof(Variant388, var) == 0x10);
static_assert(offsetof(Variant388, str) == 0x20);
static_assert(offsetof(Variant388, sig) == 0x40);
static_assert(sizeof(Variant388) == 0x48);

struct VariantList388 {
    Variant388 v[8];
};
static_assert(sizeof(VariantList388) == 0x240);

inline void VarFire(Variant388* v) {
    if (void* s = v->sig) sub_140088ca0(F<void*>(s, 8), v);
}
// Inlined Variant::GetXXX(): an unused variant is turned into the type with a
// zero value and its onChanged signal fires.
inline std::uint32_t* VarU32(Variant388* v) {
    if (v->type == 0) {
        v->type = 5;
        F<std::uint32_t>(v->var, 0) = 0;
        VarFire(v);
    }
    return reinterpret_cast<std::uint32_t*>(v->var);
}
inline std::int32_t* VarI32(Variant388* v) {
    if (v->type == 0) {
        v->type = 9;
        F<std::int32_t>(v->var, 0) = 0;
        VarFire(v);
    }
    return reinterpret_cast<std::int32_t*>(v->var);
}
inline float* VarFloat(Variant388* v) {
    if (v->type == 0) {
        v->type = 1;
        F<std::uint32_t>(v->var, 0) = 0;
        VarFire(v);
    }
    return reinterpret_cast<float*>(v->var);
}
inline float* VarVec2(Variant388* v) {
    if (v->type == 0) {
        v->type = 3;
        F<std::uint64_t>(v->var, 0) = 0;
        VarFire(v);
    }
    return reinterpret_cast<float*>(v->var);
}
inline float* VarRect(Variant388* v) {
    if (v->type == 0) {
        v->type = 8;
        F<std::uint64_t>(v->var, 0) = 0;
        F<std::uint64_t>(v->var, 8) = 0;
        VarFire(v);
    }
    return reinterpret_cast<float*>(v->var);
}
// Inlined Variant::Set(uint32)
inline void VarSetU32(Variant388* v, std::uint32_t x) {
    v->type = 5;
    F<std::uint32_t>(v->var, 0) = x;
    VarFire(v);
}
// Variant(uint32 / int32) temporaries as the original builds them: only the
// type, the value, the empty string and the signal pointer are written.
// Inlined Variant::operator=(const Variant&): type, m_pVoid, m_var, string
// assign, then the onChanged signal of the destination.
inline void VarAssign(Variant388* d, const Variant388* s) {
    d->type = s->type;
    d->pvoid = s->pvoid;
    std::memcpy(d->var, s->var, 16);
    sub_140ad2440(&d->str, &s->str);
    VarFire(d);
}
inline void VarTempInit(Variant388* v, std::int32_t type, std::uint32_t value) {
    v->str.p = v->str.buf;
    v->str.buf[0] = 0;
    v->str.n = 0;
    v->sig = nullptr;
    v->type = type;
    F<std::uint32_t>(v->var, 0) = value;
}

// ---------------------------------------------------------------------------
// std::string helpers
inline void StrFree(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}
inline void StrLit(RawString* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->n = n;
}
// Long literal: string(const char*) inlined with _M_create.
inline void StrLong(RawString* s, const char* lit, std::uint64_t n) {
    std::uint64_t cap = n;
    s->p = s->buf;
    char* p = sub_140ad2550(s, &cap, 0);
    s->p = p;
    s->cap = cap;
    std::memcpy(p, lit, n);
    s->p[cap] = 0;
    s->n = cap;
}
// Inlined copy constructor (copies length + 1 bytes including the NUL).
inline void StrCopy(RawString* d, const RawString* s) {
    std::uint64_t len = s->n;
    const char* src = s->p;
    d->p = d->buf;
    if (len > 0xf) {
        d->p = sub_140ad2550(d, &len, 0);
        d->cap = len;
        if (len == 0) {
            d->p[0] = src[0];
        } else if (len + 1 != 0) {
            std::memcpy(d->p, src, len + 1);
        } else {
            len = ~0ull;
        }
    } else if (len == 0) {
        d->p[0] = src[0];
    } else {
        std::memcpy(d->p, src, len + 1);
    }
    d->n = len;
}
// Inlined move constructor (SSO bytes copied by (n + 1) & 0x3f).
inline void StrMove(RawString* d, RawString* s) {
    d->p = d->buf;
    if (s->p == s->buf) {
        std::uint32_t cnt = static_cast<std::uint32_t>(s->n + 1) & 0x3f;
        for (std::uint32_t i = 0; i < cnt; ++i) d->buf[i] = s->buf[i];
    } else {
        d->p = s->p;
        d->cap = s->cap;
    }
    d->n = s->n;
    s->p = s->buf;
    s->buf[0] = 0;
    s->n = 0;
}

// Local std::string: inline free on the normal path, _M_dispose when unwinding.
struct LStr {
    RawString s;
    bool live = true;
    LStr() { s.p = s.buf; }
    ~LStr() {
        if (live) sub_140acf650(&s);
    }
    void release() {
        StrFree(&s);
        live = false;
    }
    void dispose() {
        sub_140acf650(&s);
        live = false;
    }
    LStr(const LStr&) = delete;
    LStr& operator=(const LStr&) = delete;
};

// ---------------------------------------------------------------------------
// boost::shared_ptr counters
inline void WeakRelease(void* pn, const void* def) {
    if (__atomic_sub_fetch(&F<std::int32_t>(pn, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
        void** vt = F<void**>(pn, 0);
        if (vt[3] == def)
            reinterpret_cast<void (*)(void*)>(vt[1])(pn);
        else
            reinterpret_cast<void (*)(void*)>(vt[3])(pn);
    }
}
inline void SharedRelease(void* pn, const void* def) {
    if (pn != nullptr && __atomic_sub_fetch(&F<std::int32_t>(pn, 0x8), 1, __ATOMIC_SEQ_CST) == 0) {
        GB_VCALL(void(void*), pn, 0x10)(pn);
        WeakRelease(pn, def);
    }
}

// boost::function destroy: vtable tagged pointer (bit 0 = trivially copyable).
using MgrFn = void (*)(void*, void*, std::int32_t);
inline void FnDestroy(void* fn) {
    std::uintptr_t vt = F<std::uintptr_t>(fn, 0);
    if (vt != 0 && (vt & 1) == 0) {
        MgrFn m = *reinterpret_cast<MgrFn*>(vt & ~static_cast<std::uintptr_t>(1));
        if (m != nullptr) m(At(fn, 8), At(fn, 8), 2);
    }
}

// slot<...>: tracked-object vector (+0x00..0x18), boost::function (+0x18..0x38).
struct Slot388 {
    alignas(16) std::uint8_t b[0x40];
};
using AssignFn = void (*)(void*, void*);

// slot(bind_t(&mf, obj, _1)) constructor, function part:
// boost::function temporary {vtable|1, mf, adj 0, obj} assigned into the slot.
inline void SlotBuildFn(Slot388* slot, std::uint64_t fnvt_va, const void* mf, void* obj, AssignFn assign) {
    alignas(16) std::uint64_t fn[4];
    fn[2] = 0;
    fn[1] = reinterpret_cast<std::uint64_t>(mf);
    fn[3] = reinterpret_cast<std::uint64_t>(obj);
    fn[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, fnvt_va)) | 1;
    std::memset(slot->b, 0, 0x20);
    OnUnwind g{[&] {
        FnDestroy(fn);
        FnDestroy(slot->b + 0x18);
        sub_140078310(slot);
    }};
    assign(fn, slot->b + 0x18);
    g.disarm();
    FnDestroy(fn);
}
// Inlined automatic tracking of the bound trackable (owner + 8: shared_ptr).
inline void SlotTrackInline(Slot388* slot, void* owner) {
    void* px = F<void*>(owner, 0x8);
    void* pn = F<void*>(owner, 0x10);
    if (pn != nullptr) __atomic_add_fetch(&F<std::int32_t>(pn, 0xc), 1, __ATOMIC_SEQ_CST);
    alignas(16) std::uint64_t elem[3];
    F<std::int32_t>(elem, 0) = 0;
    elem[1] = reinterpret_cast<std::uint64_t>(px);
    elem[2] = reinterpret_cast<std::uint64_t>(pn);
    OnUnwind g{[&] {
        sub_140088570(elem);
        FnDestroy(slot->b + 0x18);
        sub_140078310(slot);
    }};
    sub_140088600(slot, elem);
    g.disarm();
    sub_140088570(elem);
}

// signal_impl::connect(group, slot) inlined with its garbage_collecting_lock
// (auto_buffer<shared_ptr<void>, store_n_objects<10>>: storage +0x00,
// capacity +0xa0, buffer +0xa8, size +0xb0, mutex +0xb8).  Releases the
// returned connection and destroys the slot like the original.
inline void ConnectLocked(void* impl, std::int32_t* group, Slot388* slot, const void* destroyDef) {
    OnUnwind gs{[&] { sub_1400040b0(slot); }};
    alignas(16) std::uint8_t lock[0xc0];
    F<std::uint64_t>(lock, 0xa0) = 10;
    F<void*>(lock, 0xa8) = lock;
    F<std::uint64_t>(lock, 0xb0) = 0;
    F<void*>(lock, 0xb8) = F<void*>(impl, 0x18);
    alignas(16) std::uint64_t conn[2];
    {
        struct LockGuard {
            std::uint8_t* l;
            int phase;  // 1: locked, 2: unlocked (buffer only)
            ~LockGuard() {
                if (phase == 1)
                    sub_140088b80(l);
                else if (phase == 2 && F<void*>(l, 0xa8) != nullptr)
                    sub_140b6df20(l);
            }
        } gl{lock, 0};
        EnterCriticalSection(F<void*>(lock, 0xb8));
        gl.phase = 1;
        sub_1400a9470(conn, impl, lock, group, slot);
        gl.phase = 2;
        LeaveCriticalSection(F<void*>(lock, 0xb8));
        char* buf = F<char*>(lock, 0xa8);
        if (buf != nullptr) {
            std::uint64_t size = F<std::uint64_t>(lock, 0xb0);
            if (size != 0) {
                char* lo = buf - 0x10;
                char* p = buf + ((size - 1) << 4);
                while (lo < p) {
                    SharedRelease(F<void*>(p, 0x8), destroyDef);
                    p -= 0x10;
                }
                buf = F<char*>(lock, 0xa8);
            }
            gl.phase = 0;
            std::uint64_t cap = F<std::uint64_t>(lock, 0xa0);
            if (cap > 10) sub_140af1ff0(buf, cap << 4);
        }
        gl.phase = 0;
    }
    if (void* pn = reinterpret_cast<void*>(conn[1])) WeakRelease(pn, GB_GP(char, 0x1400014a0));
    gs.disarm();
    sub_1400040b0(slot);
}

// ---------------------------------------------------------------------------
// std::deque<std::string> (buffer 0x200 = 16 strings):
//   +0x00 map, +0x08 map_size, +0x10 start{cur, first, last, node},
//   +0x30 finish{cur, first, last, node}
struct StrDeque388 {
    RawString** map;
    std::uint64_t map_size;
    RawString* s_cur;
    RawString* s_first;
    RawString* s_last;
    RawString** s_node;
    RawString* f_cur;
    RawString* f_first;
    RawString* f_last;
    RawString** f_node;
};
static_assert(offsetof(StrDeque388, s_cur) == 0x10);
static_assert(offsetof(StrDeque388, f_cur) == 0x30);
static_assert(offsetof(StrDeque388, f_node) == 0x48);
static_assert(sizeof(StrDeque388) == 0x50);

inline std::int64_t DequeSize(const StrDeque388* d) {
    std::int64_t nodes = (reinterpret_cast<std::int64_t>(d->f_node) - reinterpret_cast<std::int64_t>(d->s_node)) >> 3;
    nodes = nodes - 1 + (d->f_node == nullptr ? 1 : 0);
    std::int64_t r = nodes << 4;
    r += (reinterpret_cast<std::int64_t>(d->f_cur) - reinterpret_cast<std::int64_t>(d->f_first)) >> 5;
    r += (reinterpret_cast<std::int64_t>(d->s_last) - reinterpret_cast<std::int64_t>(d->s_cur)) >> 5;
    return r;
}
// pop_front()
inline void DequePopFront(StrDeque388* d) {
    RawString* cur = d->s_cur;
    if (cur != d->s_last - 1) {
        StrFree(cur);
        d->s_cur = cur + 1;
    } else {
        StrFree(cur);
        sub_140af1ff0(d->s_first, 0x200);
        RawString** node = d->s_node + 1;
        d->s_node = node;
        RawString* first = *node;
        d->s_first = first;
        d->s_last = first + 16;
        d->s_cur = first;
    }
}

// ---------------------------------------------------------------------------
// Console (operator new(0x78)): vtable, m_sig_on_text_added (+0x08: vtable,
// +0x10 impl, +0x18 counter), m_maxLines (+0x20), m_log deque (+0x28).
struct Console388 {
    void* vtable;              // +0x00
    void* sig_vtable;          // +0x08
    void* sig_impl;            // +0x10
    void* sig_pn;              // +0x18
    std::uint32_t max_lines;   // +0x20
    std::uint32_t pad_24;      // +0x24
    StrDeque388 log;           // +0x28
};
static_assert(offsetof(Console388, sig_impl) == 0x10);
static_assert(offsetof(Console388, sig_pn) == 0x18);
static_assert(offsetof(Console388, max_lines) == 0x20);
static_assert(offsetof(Console388, log) == 0x28);
static_assert(sizeof(Console388) == 0x78);

// ---------------------------------------------------------------------------
// EntityComponent base: vtable, trackable shared_ptr (+0x08 px, +0x10 pn),
// m_name (+0x18), m_parent (+0x38), m_sharedDB (+0x40).  Entity: m_sharedDB
// at +0x78, m_recursiveFilterReferences at +0xdc.
struct Vec2f388 {
    float x, y;
};

// LogDisplayComponent (layout: Proton header order)
struct LogDisplayComponent388 {
    std::uint8_t base[0x98];
    Vec2f388* pos2d;             // +0x98
    Vec2f388* size2d;            // +0xa0
    std::uint32_t* fontID;       // +0xa8
    Vec2f388* scale2d;           // +0xb0
    std::uint32_t* color;        // +0xb8
    std::uint32_t* colorMod;     // +0xc0
    float* alpha;                // +0xc8
    std::uint32_t* alignment;    // +0xd0
    float* rotation;             // +0xd8
    float* fontScale;            // +0xe0
    std::uint32_t* enableScrolling;  // +0xe8
    Console388* activeConsole;   // +0xf0
    Console388* internalConsole; // +0xf8
    void* scrollBarComp;         // +0x100
    std::uint8_t isDraggingLook; // +0x108
    std::uint8_t pad_109[3];
    float curLine;               // +0x10c
    std::uint8_t usingCustomConsole;  // +0x110
    std::uint8_t pad_111[7];
    RawString* text;             // +0x118
    Vec2f388 displacement;       // +0x120
    float* friction;             // +0x128
    float* maxScrollSpeed;       // +0x130
    float* powerMod;             // +0x138
    StrDeque388 queuedLines;     // +0x140
    void* conn_px;               // +0x190 m_conn
    void* conn_pn;               // +0x198
};
static_assert(offsetof(LogDisplayComponent388, pos2d) == 0x98);
static_assert(offsetof(LogDisplayComponent388, size2d) == 0xa0);
static_assert(offsetof(LogDisplayComponent388, fontID) == 0xa8);
static_assert(offsetof(LogDisplayComponent388, fontScale) == 0xe0);
static_assert(offsetof(LogDisplayComponent388, activeConsole) == 0xf0);
static_assert(offsetof(LogDisplayComponent388, internalConsole) == 0xf8);
static_assert(offsetof(LogDisplayComponent388, scrollBarComp) == 0x100);
static_assert(offsetof(LogDisplayComponent388, isDraggingLook) == 0x108);
static_assert(offsetof(LogDisplayComponent388, curLine) == 0x10c);
static_assert(offsetof(LogDisplayComponent388, usingCustomConsole) == 0x110);
static_assert(offsetof(LogDisplayComponent388, displacement) == 0x120);
static_assert(offsetof(LogDisplayComponent388, friction) == 0x128);
static_assert(offsetof(LogDisplayComponent388, queuedLines) == 0x140);
static_assert(offsetof(LogDisplayComponent388, conn_pn) == 0x198);

// InterpolateComponent (operator delete size 0x148)
struct InterpolateComponent388 {
    std::uint8_t base[0x98];
    Variant388* var;             // +0x98 m_pVar
    Variant388* varTarget;       // +0xa0 m_pVarTarget
    Variant388 varStartPoint;    // +0xa8 m_pVarStartPoint
    RawString* varName;          // +0xf0
    std::uint32_t startTimeMS;   // +0xf8
    std::uint32_t pad_fc;
    std::uint32_t* duration;     // +0x100
    std::uint8_t active;         // +0x108
    std::uint8_t pad_109[7];
    std::uint32_t* interpolateType;  // +0x110
    std::uint32_t* onFinish;     // +0x118
    std::uint8_t dirForward;     // +0x120
    std::uint8_t pad_121[7];
    std::uint32_t* deleteAfterPlayCount;  // +0x128
    std::uint32_t* playCount;    // +0x130
    std::uint32_t* timingSystem; // +0x138
    RawString* componentName;    // +0x140
};
static_assert(offsetof(InterpolateComponent388, var) == 0x98);
static_assert(offsetof(InterpolateComponent388, varTarget) == 0xa0);
static_assert(offsetof(InterpolateComponent388, varStartPoint) == 0xa8);
static_assert(offsetof(InterpolateComponent388, varName) == 0xf0);
static_assert(offsetof(InterpolateComponent388, startTimeMS) == 0xf8);
static_assert(offsetof(InterpolateComponent388, duration) == 0x100);
static_assert(offsetof(InterpolateComponent388, active) == 0x108);
static_assert(offsetof(InterpolateComponent388, interpolateType) == 0x110);
static_assert(offsetof(InterpolateComponent388, onFinish) == 0x118);
static_assert(offsetof(InterpolateComponent388, dirForward) == 0x120);
static_assert(offsetof(InterpolateComponent388, deleteAfterPlayCount) == 0x128);
static_assert(offsetof(InterpolateComponent388, playCount) == 0x130);
static_assert(offsetof(InterpolateComponent388, timingSystem) == 0x138);
static_assert(offsetof(InterpolateComponent388, componentName) == 0x140);
static_assert(sizeof(InterpolateComponent388) == 0x148);

// FilterInputComponent
struct FilterInputComponent388 {
    std::uint8_t base[0x98];
    Vec2f388* size2d;            // +0x98
    Vec2f388* pos2d;             // +0xa0
    std::uint32_t* mode;         // +0xa8
    std::uint32_t* alignment;    // +0xb0
    float* clipRect;             // +0xb8 CL_Rectf {left, top, right, bottom}
};
static_assert(offsetof(FilterInputComponent388, size2d) == 0x98);
static_assert(offsetof(FilterInputComponent388, pos2d) == 0xa0);
static_assert(offsetof(FilterInputComponent388, mode) == 0xa8);
static_assert(offsetof(FilterInputComponent388, alignment) == 0xb0);
static_assert(offsetof(FilterInputComponent388, clipRect) == 0xb8);

// Font selection inlined from BaseApp::GetFont (array of 3 RTFont of 0x1a8
// bytes at app + 0x2c0, with the optional override callback at 0x140dec450).
using FontOverrideFn = void* (*)(std::uint32_t id, void* fonts, std::int32_t count, void* ctx);
inline char* GetFontInline(char* app, std::uint32_t id) {
    char* fonts = app + 0x2c0;
    GB_G(void*, 0x140dec460) = fonts;
    GB_G(std::int32_t, 0x140dec458) = 3;
    FontOverrideFn fn = GB_G(FontOverrideFn, 0x140dec450);
    char* f;
    if (fn == nullptr || (f = static_cast<char*>(fn(id, fonts, 3, GB_G(void*, 0x140dec448)))) == nullptr) {
        f = fonts + static_cast<std::uint64_t>(id) * 0x1a8;
        if (id >= 3) f = fonts;
    }
    return f;
}

}  // namespace proton::b388
