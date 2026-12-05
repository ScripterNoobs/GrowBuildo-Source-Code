// Batch gt-0194 (work/batches.json index 193): gt-app functions
// 0x1402941d0..0x140294e90 (menus / HUD / GUI components), translated from
// rebuild-asm/text/chunks/1402899c0.asm and out/cache/text.dis with the
// ida-full Hex-Rays output as a guide (Hex-Rays dropped most float and stack
// arguments here; the assembly is authoritative).
//
//   0x1402941d0  component OnRender(VariantList*) slot: weak_ptr lock + std::function
//                predicate on the shared data at this+0x98, re-layout of the
//                parent entity (this+0x38), then draws two filled rects and a
//                cross (two lines) with the colours at data+0x20/+0x24/+0x28,
//                alpha-scaled by the entity's and its parent's "alpha" vars.
//   0x140294850  component OnAdd(Entity*): stores the entity, connects
//                "OnUpdate" -> boost::bind(0x140294130, this) (inlined
//                signal::connect with garbage_collecting_lock) and
//                "OnRender" -> boost::bind(0x1402941d0, this) (connect
//                0x140097750), then the same re-layout and a tail call to
//                0x140293ad0.
//
// Landing pads are reproduced with unwind-only guards calling the same
// original cleanup functions in the same order.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime / std
void sub_140af1ff0(void* p, std::uint64_t size);                // operator delete(void*, size_t)
void sub_140acf650(void* str);                                  // basic_string::_M_dispose
void sub_140075c40(void* str, const char* s, void* alloc);      // basic_string(const char*, const alloc&)
void sub_1400057b0(void* ctrl);                                 // _Sp_counted_base::_M_release
// boost::signals2 / boost::function
void sub_1400014a0(void* count);                                // sp_counted_base::destroy (default)
void sub_1400ab140(void* src_fn, void* dst_fn);                 // boost::function move-assign
void sub_140001b10(void* slot, void* obj);                      // slot::track
void sub_1400040b0(void* slot);                                 // slot dtor
void sub_140078310(void* tracked_vec);                          // tracked_objects vector dtor
void sub_140088b80(void* lock);                                 // ~garbage_collecting_lock<mutex>
void sub_140b6df20(void* buf);                                  // auto_buffer<shared_ptr<void>,10> dtor
void sub_1400a9470(void* result, void* sig, void* lock, void* pos, void* slot);  // nolock_connect
void sub_140097750(void* conn, void* sig, std::int32_t* pos, void* slot);       // signal::connect
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
// Proton
void* sub_1405cff00(void* db, void* name);                      // VariantDB::GetFunction(const string&)
void* sub_1405cfad0(void* db, void* name);                      // VariantDB::GetVar(const string&)
void sub_140088ca0(void* sig, void* var);                       // Variant changed signal
void sub_1405fa930(void* out_xy, void* entity);                 // returns CL_Vec2f by hidden ptr
void sub_1405faaa0(void* out_xy, void* entity);                 // returns CL_Vec2f by hidden ptr
void sub_1405fab70(void* entity, const void* xy);
void sub_1405faa00(void* entity, const void* xy);
void sub_1405e3160();
void sub_1405c51a0(std::uint32_t color, float x, float y, float w, float h);
void sub_1405c4ed0(std::uint32_t color, float x1, float y1, float x2, float y2, float width);
// app
bool sub_1406bda60(void* p, void* key);
std::uint64_t sub_140293ad0(void* data);
void sub_140294130();  // member function bound for "OnUpdate"
void sub_1402941d0();  // member function bound for "OnRender" (original entry)
}

namespace gt::ui {
namespace {

using u64 = std::uint64_t;
using i32 = std::int32_t;
using u32 = std::uint32_t;

template <typename T>
inline T& F(const void* base, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(const_cast<char*>(static_cast<const char*>(base)) + off);
}

// std::string (GCC __cxx11 layout) used as raw stack storage.
struct RawStr {
    char* p;       // +0x00
    u64 n;         // +0x08
    union {        // +0x10
        char buf[16];
        u64 cap;
    };
};
static_assert(sizeof(RawStr) == 0x20);

inline void DisposeInline(RawStr* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

struct StrUnwind {
    RawStr* s;
    bool armed = false;
    ~StrUnwind() {
        if (armed) sub_140acf650(s);
    }
};

// boost::function<...>: vtable pointer (bit 0 = trivial functor) + 24-byte buffer.
struct BoostFn {
    std::uintptr_t vtable;  // +0x00
    u64 functor[3];         // +0x08
};
static_assert(sizeof(BoostFn) == 0x20);

inline void BoostFnDestroy(BoostFn* f) {
    std::uintptr_t vt = f->vtable;
    if (vt != 0 && (vt & 1) == 0) {
        auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~std::uintptr_t(1));
        if (mgr != nullptr) mgr(f->functor, f->functor, 2);
    }
}

// boost::signals2::slot<...>: tracked_objects vector + boost::function.
struct Slot {
    u64 tracked[3];  // +0x00
    BoostFn fn;      // +0x18
};
static_assert(offsetof(Slot, fn) == 0x18);

// garbage_collecting_lock<mutex>: auto_buffer<shared_ptr<void>, 10> + unique_lock.
struct GcLock {
    std::uint8_t storage[0xa0];  // +0x00
    u64 capacity;                // +0xa0
    char* buffer;                // +0xa8
    u64 size;                    // +0xb0
    void* mutex;                 // +0xb8
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, mutex) == 0xb8);

struct Conn {
    void* px;
    void* pn;
};

// weak_ptr<connection_body_base>::~weak_ptr (sp_counted_base::weak_release).
inline void WeakReleaseInline(void* pn) {
    if (pn != nullptr && __atomic_sub_fetch(&F<i32>(pn, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
        auto destroy = GB_VCALL(void(void*), pn, 0x18);
        if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0))
            GB_VCALL(void(void*), pn, 0x8)(pn);
        else
            destroy(pn);
    }
}

// shared_ptr release inside the auto_buffer destroy loop (compares the destroy
// slot against the pointer stored at 0x140d05610).
inline void SpReleaseInlineRef(void* c) {
    if (__atomic_sub_fetch(&F<i32>(c, 0x8), 1, __ATOMIC_SEQ_CST) != 0) return;
    GB_VCALL(void(void*), c, 0x10)(c);  // dispose()
    if (__atomic_sub_fetch(&F<i32>(c, 0xc), 1, __ATOMIC_SEQ_CST) != 0) return;
    auto destroy = GB_VCALL(void(void*), c, 0x18);
    if (reinterpret_cast<void*>(destroy) == GB_G(void*, 0x140d05610))
        GB_VCALL(void(void*), c, 0x8)(c);  // deleting destructor
    else
        destroy(c);
}

struct CtrlUnwind {
    void* ctrl;
    ~CtrlUnwind() {
        if (ctrl != nullptr) sub_1400057b0(ctrl);
    }
};

struct FnUnwind {
    BoostFn* fn;
    bool armed = true;
    ~FnUnwind() {
        if (armed) BoostFnDestroy(fn);
    }
};

struct SlotUnwind {
    Slot* slot;
    int mode = 0;  // 1: function + tracked vector, 2: slot dtor
    ~SlotUnwind() {
        if (mode == 1) {
            BoostFnDestroy(&slot->fn);
            sub_140078310(slot->tracked);
        } else if (mode == 2) {
            sub_1400040b0(slot);
        }
    }
};

// Proton Variant::GetFloat() on an unset variant (type 0 -> TYPE_FLOAT 1).
inline float VariantGetFloat(char* v) {
    if (F<i32>(v, 0) != 0) return F<float>(v, 0x10);
    F<i32>(v, 0) = 1;
    F<i32>(v, 0x10) = 0;
    void* sig = F<void*>(v, 0x40);
    if (sig == nullptr) return 0.0f;
    sub_140088ca0(F<void*>(sig, 8), v);
    return F<float>(v, 0x10);
}

inline u32 ScaledColor(u32 c, float scale) {
    u32 rgb = __builtin_bswap32(c) << 8;
    float a = static_cast<float>(static_cast<i32>(c & 0xff));
    a = a * scale;
    a = a + 0.5f;
    return rgb + static_cast<u32>(static_cast<std::int64_t>(a));
}

// Shared re-layout of the parent entity (inlined in both functions).
inline void Relayout(char* self, char* ent) {
    float sz[2];
    sub_1405fa930(sz, F<void*>(ent, 0xd0));
    char* d = F<char*>(self, 0x98);
    float a = static_cast<float>(F<double>(d, 0x30));
    a = a * 3.0f;
    float b = static_cast<float>(F<double>(d, 0x38));
    float x = sz[0] - b;
    x = x - a;
    float m = x > a ? x : a;  // maxss
    float pos[2] = {m, a};
    sub_1405fab70(ent, pos);
    float size[2] = {b, b};
    sub_1405faa00(ent, size);
}

}  // namespace

// 0x1402941d0
void sub_1402941d0(char* self, char* var) {
    if (var == nullptr) return;
    char* data = F<char*>(self, 0x98);
    char* ctrl = F<char*>(data, 8);
    if (ctrl == nullptr) return;
    i32 c = F<i32>(ctrl, 8);
    for (;;) {
        if (c == 0) return;
        if (__atomic_compare_exchange_n(&F<i32>(ctrl, 8), &c, c + 1, false, __ATOMIC_SEQ_CST,
                                        __ATOMIC_SEQ_CST))
            break;
    }
    if (c == 0x7fffffff) __builtin_trap();
    {
        CtrlUnwind g{ctrl};
        bool ok = false;
        if (F<i32>(ctrl, 8) != 0 && F<void*>(data, 0) != nullptr &&
            sub_1406bda60(F<void*>(data, 0), F<void*>(data, 0x10)) &&
            F<void*>(data, 0xb0) != nullptr) {
            ok = F<bool (*)(void*)>(data, 0xb8)(data + 0xa0);
        }
        g.ctrl = nullptr;
        sub_1400057b0(ctrl);
        if (!ok) return;
    }

    char* node = F<char*>(self, 0x38);
    Relayout(self, node);
    sub_140293ad0(F<void*>(self, 0x98));

    char* ent = F<char*>(self, 0x38);
    float xy[2];
    sub_1405faaa0(xy, ent);

    // Variant::GetVector2()
    float vx, vy;
    if (F<i32>(var, 0) != 0) {
        vx = F<float>(var, 0x10);
        vy = F<float>(var, 0x14);
    } else {
        void* sig = F<void*>(var, 0x40);
        F<i32>(var, 0) = 3;
        F<u64>(var, 0x10) = 0;
        if (sig != nullptr) {
            sub_140088ca0(F<void*>(sig, 8), var);
            vx = F<float>(var, 0x10);
            vy = F<float>(var, 0x14);
        } else {
            vx = 0.0f;
            vy = 0.0f;
        }
    }

    char* d = F<char*>(self, 0x98);
    float ty = xy[1];
    float tx = xy[0];
    double s_d = F<double>(d, 0x38);
    double t_d = F<double>(d, 0x30);

    float a1, a2;
    {
        char alloc1;
        RawStr n1;
        sub_140075c40(&n1, GB_GP(const char, 0x140c14e32), &alloc1);  // "alpha"
        StrUnwind g1{&n1, true};
        a1 = VariantGetFloat(static_cast<char*>(sub_1405cfad0(ent + 0x78, &n1)));
        char* parent = F<char*>(ent, 0xd0);
        char alloc2;
        RawStr n2;
        sub_140075c40(&n2, GB_GP(const char, 0x140c14e32), &alloc2);  // "alpha"
        StrUnwind g2{&n2, true};
        a2 = VariantGetFloat(static_cast<char*>(sub_1405cfad0(parent + 0x78, &n2)));
        g2.armed = false;
        DisposeInline(&n2);
        g1.armed = false;
        DisposeInline(&n1);
    }

    float posY = ty + vy;
    float ap = a1 * a2;
    float posX = tx + vx;
    float tf = static_cast<float>(t_d);
    float m = tf < 2.0f ? tf : 2.0f;  // minss
    float s = static_cast<float>(s_d);
    sub_1405e3160();

    u32 c1 = F<u32>(F<char*>(self, 0x98), 0x20);
    float scale = 1.0f;
    if (1.0f > ap) scale = ap > 0.0f ? ap : 0.0f;  // maxss
    u32 col1 = ScaledColor(c1, scale);
    float A = s + posY;
    float B = s + posX;
    sub_1405c51a0(col1, posX, posY, B - posX, A - posY);

    u32 c2 = F<u32>(F<char*>(self, 0x98), 0x24);
    u32 col2 = ScaledColor(c2, scale);
    float x2 = posX + m;
    float y2 = posY + m;
    float w2 = B - m;
    w2 = w2 - x2;
    float h2 = A - m;
    h2 = h2 - y2;
    sub_1405c51a0(col2, x2, y2, w2, h2);

    float k = 0.31f;
    k = k * s;
    u32 c3 = F<u32>(F<char*>(self, 0x98), 0x28);
    float ay = A - k;
    float bx = B - k;
    float py = posY + k;
    float px = posX + k;
    u32 col3 = ScaledColor(c3, scale);
    sub_1405c4ed0(col3, px, py, bx, ay, 2.0f);
    sub_1405c4ed0(col3, bx, py, px, ay, 2.0f);
}

// 0x140294850
std::uint64_t sub_140294850(char* self, char* ent) {
    F<char*>(self, 0x38) = ent;
    char* db = ent + 0x78;
    RawStr name;
    name.p = name.buf;
    __builtin_memcpy(name.buf, "OnUpdate", 8);
    name.buf[8] = 0;
    name.n = 8;
    StrUnwind ng{&name, true};
    std::uintptr_t vt = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c15260)) | 1;

    {
        char* fobj = static_cast<char*>(sub_1405cff00(db, &name));
        Slot slot;
        slot.tracked[0] = 0;
        slot.tracked[1] = 0;
        slot.tracked[2] = 0;
        slot.fn.vtable = 0;
        SlotUnwind sg{&slot, 1};
        {
            BoostFn tmp;
            tmp.vtable = vt;
            tmp.functor[0] = reinterpret_cast<u64>(&sub_140294130);
            tmp.functor[1] = 0;
            tmp.functor[2] = reinterpret_cast<u64>(self);
            FnUnwind tg{&tmp};
            sub_1400ab140(&tmp, &slot.fn);
            tg.armed = false;
            BoostFnDestroy(&tmp);
        }
        sg.mode = 2;
        sub_140001b10(&slot, self + 8);

        char* sig = F<char*>(fobj, 0x18);
        i32 pos = 0;
        GcLock lock;
        lock.buffer = reinterpret_cast<char*>(lock.storage);
        lock.capacity = 10;
        lock.size = 0;
        lock.mutex = F<void*>(sig, 0x18);
        Conn conn;
        {
            struct BufGuard {
                GcLock* l;
                bool armed;
                ~BufGuard() {
                    if (armed && l->buffer != nullptr) sub_140b6df20(l);
                }
            } bg{&lock, true};
            EnterCriticalSection(lock.mutex);
            bg.armed = false;
        }
        {
            struct LockGuard {
                GcLock* l;
                bool armed;
                ~LockGuard() {
                    if (armed) sub_140088b80(l);
                }
            } lg{&lock, true};
            sub_1400a9470(&conn, sig, &lock, &pos, &slot);
            lg.armed = false;
        }
        LeaveCriticalSection(lock.mutex);
        char* buf = lock.buffer;
        if (buf != nullptr) {
            u64 n = lock.size;
            if (n != 0) {
                char* lo = buf - 0x10;
                char* p = buf + (n - 1) * 0x10;
                if (lo < p) {
                    do {
                        void* pi = F<void*>(p, 8);
                        if (pi != nullptr) SpReleaseInlineRef(pi);
                        p -= 0x10;
                    } while (lo < p);
                }
                buf = lock.buffer;
            }
            if (lock.capacity > 10) sub_140af1ff0(buf, lock.capacity << 4);
        }
        WeakReleaseInline(conn.pn);
        sg.mode = 0;
        sub_1400040b0(&slot);
    }
    ng.armed = false;
    DisposeInline(&name);

    name.p = name.buf;
    __builtin_memcpy(name.buf, "OnRender", 8);
    name.buf[8] = 0;
    name.n = 8;
    ng.armed = true;
    {
        char* fobj = static_cast<char*>(sub_1405cff00(db, &name));
        Slot slot;
        slot.tracked[0] = 0;
        slot.tracked[1] = 0;
        slot.tracked[2] = 0;
        slot.fn.vtable = 0;
        SlotUnwind sg{&slot, 1};
        {
            BoostFn tmp;
            tmp.vtable = vt;
            tmp.functor[0] = reinterpret_cast<u64>(&sub_1402941d0);
            tmp.functor[1] = 0;
            tmp.functor[2] = reinterpret_cast<u64>(self);
            FnUnwind tg{&tmp};
            sub_1400ab140(&tmp, &slot.fn);
            tg.armed = false;
            BoostFnDestroy(&tmp);
        }
        sg.mode = 2;
        sub_140001b10(&slot, self + 8);
        i32 pos = 1;
        Conn conn;
        sub_140097750(&conn, F<void*>(fobj, 0x18), &pos, &slot);
        WeakReleaseInline(conn.pn);
        sg.mode = 0;
        sub_1400040b0(&slot);
    }
    ng.armed = false;
    DisposeInline(&name);

    char* node = F<char*>(self, 0x38);
    Relayout(self, node);
    return sub_140293ad0(F<void*>(self, 0x98));
}

}  // namespace gt::ui

GB_HOOK(0x1402941d0, gt::ui::sub_1402941d0)
GB_HOOK(0x140294850, gt::ui::sub_140294850)
