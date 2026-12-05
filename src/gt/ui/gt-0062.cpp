// Batch gt-0062 (work/batches.json index 61): gt-app functions
// 0x14010cf70 .. 0x1401103f9 (options / "Personal Settings" menu controller,
// boost::signals2 connect helpers instantiated next to it by LTO, two
// std::stoul instances and a point-in-rect test).
// Translated from the disassembly (out/cache/text.dis); Hex-Rays only a hint.
//
//   0x14010cf70  menu layout "is up to date" check (see the function header)
//   0x14010df00  std::stoul(str, nullptr, 16)   (__stoa with _Save_errno)
//   0x14010dfa0  std::stoul(str, nullptr, 10)
//   0x14010e040  point-in-rect test accepting either edge order
//   0x14010e090  signals2 slot constructor from a 24-byte bound functor
//                (boost::function assign + track(weak_ptr) of functor[2])
//   0x14010e220  boost::function swap (move_assign x3 with catch/rethrow)
//   0x14010e3d0  signal_impl::create_new_connection
//   0x14010e610  std::map<group_key, list_iterator>::_M_insert_unique
//   0x14010e6c0  signal_impl::nolock_connect(slot, at_back)
//   0x14010eac0  signal_impl::connect(slot, at_back) (garbage_collecting_lock)
//   0x14010ec40  ~Component-derived object (std::function at +0xa0)
//   0x14010ec90  Personal Settings "apply": password check/store, option
//                checkboxes -> variant DB ("swearFilter", "Client" bits)
//   0x14010f7b0  VariantList(8.0f, vec2(0,0), string) -> sub_1401054f0
//   0x14010fc90  menu key handler (Esc / Enter / Backspace / arrows,
//                hotkey editor when the keyboard menu is open)
//
// Menu controller fields used (opaque, by offset; object built by original
// code): +0x70 std::function<void()> (+0x80 manager, +0x88 invoker),
// +0xc8 variant DB, +0x120 i32, +0x168/+0x178/+0x188/+0x190/+0x198 Entity*,
// +0x1b8 Entity* personal settings menu, +0x4a0/+0x4b0 u8, +0x4b4 u32,
// +0x4b8 optional<vector> (+0x4c0 begin, +0x4d0 cap), +0x4d8 std::string,
// +0x4f8 i32, +0x500/+0x508 Entity*, +0x518 u32 time, +0x51c/+0x51d u8,
// +0x520..+0x540 Entity*, +0x548/+0x550 vector<u32>, +0x580 u8 verify mode,
// +0x588 std::string (button name).
//
// Exception semantics: landing pads are reproduced with cleanup-only guard
// objects; catch(...){...; throw;} where the original catches and rethrows.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
__declspec(dllimport) int* __cdecl _errno();
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs) noexcept;

// runtime
void* sub_140af2030(std::uint64_t size);                      // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size) noexcept;     // operator delete(void*, size_t)
void sub_140acf650(void* str) noexcept;                       // string::_M_dispose
void sub_140075c40(void* str, const char* s, void* alloc);    // string(const char*, const allocator&)
void sub_1400883a0(void* str, const char* src, std::uint64_t len);  // string::_M_construct<true>
void sub_140ad2260(void* str, std::uint64_t n);               // string::reserve
void sub_140ad2440(void* dst, const void* src);               // string::_M_assign
unsigned long strtoul(const char* s, char** end, int base);  // import thunk 0x1409e1670
[[noreturn]] void sub_140b999e0(const char* what);            // std::__throw_invalid_argument
[[noreturn]] void sub_140b99a80(const char* what);            // std::__throw_out_of_range
void sub_140b70b50(void* save_errno) noexcept;                // ~_Save_errno

// boost
void sub_140001a90(void* pn) noexcept;                        // sp_counted_base::release()
void sub_140001ae0(void* pn) noexcept;                        // sp_counted_base::weak_release()
void sub_1400ab140(void* a, void* b);                         // boost::function swap
void sub_140088600(void* slot, void* variant);                // slot_base::track (push_back)
void sub_140088570(void* variant) noexcept;                   // ~tracked variant
void sub_140078310(void* vec) noexcept;                       // ~tracked-object vector
void* sub_1400dcdb0(void* cb) noexcept;                       // sp_counted_impl_pd::get_untyped_deleter
void sub_1400bd9e0(void* dst, const void* src);               // slot_base tracked-vector copy
void sub_1400f9330(void* slot) noexcept;                      // ~slot_type
void sub_1400d2a40(void* pos, void* map, const void* key);    // _M_get_insert_unique_pos
void sub_140aecde0(std::uint64_t left, void* node, void* parent, void* header) noexcept;  // _Rb_tree_insert_and_rebalance
void sub_140ae6730(void* node, void* pos) noexcept;           // _List_node_base::_M_hook
void sub_1400b1ea0(void* out, void* state, void* list);       // invocation_state copy
void* sub_1400b1920(void* list, void* key, void** it);        // grouped_list::erase
void sub_1400888e0(void* body, void* lock);                   // connection_body_base::dec_slot_refcount
void sub_140088b80(void* lock) noexcept;                      // ~garbage_collecting_lock
void sub_140b6df20(void* lock) noexcept;                      // ~auto_buffer (lock storage)
void* sub_1405ed160(void* self);                              // base destructor (Component)
unsigned char** sub_14010e3d0(unsigned char** result, const unsigned char* slot, const unsigned char* mutex_sp);
void sub_14010e610(unsigned char* map, const unsigned char* kv);
unsigned char** sub_14010e6c0(unsigned char** result, unsigned char* sig, void* lock, const unsigned char* slot);

// original code
void sub_140088ca0(void* sig_impl, void* variant);            // signal<void(Variant*)>::operator()
void sub_140622750(void* variant) noexcept;                   // ~Variant
void sub_140627e00(void* variant, const void* str);           // Variant::Set(const std::string&)
void sub_1400072b0(void* list, void* a, void* b, void* c);    // VariantList(Variant, Variant, Variant)
void sub_1401054f0(void* self, void* list);
void* sub_1405cff00(void* map, void* name);                   // function-object map lookup
void sub_14008d190(void* sig, void* list);                    // signal<void(VariantList*)>::operator()
void* sub_1405e9310(void* entity, void* name);                // Entity::GetEntityByName
void* sub_1405e98f0(void* entity, void* name);                // Entity::GetComponentByName
void* sub_1405cfad0(void* db, void* name);                    // VariantDB::GetVar
std::uint8_t sub_140089620(const void* a, const void* b);    // string ==
std::uint8_t sub_1405f62e0(void* entity);                     // checkbox state
void sub_1400fa230();
void sub_140102dd0(const char* s, std::uint64_t n);           // console / log message
void* sub_14030d300();                                        // GetAudioManager
void sub_14011b330(void* self);
void sub_1405f1340(void* entity);
void sub_1401098f0(void* self, std::uint32_t verify);
void sub_140101df0(void* out_str, void* self);
void sub_140101db0(void* self);
std::uint32_t sub_1400eeb70();                                // current tick (ms)
std::uint64_t sub_1403220d0(std::int32_t key, std::int32_t b);
void sub_140329750(void* self, std::uint64_t v);
void sub_140328170(void* self);
void sub_140328ec0(void* self, float v);
void sub_140102c90(void* self, float v);
void sub_140105860(void* self);
void* sub_140008d50();
void sub_140071a60(void* p, float v);
void sub_1405fa930(void* out, void* entity);                  // Entity position
void sub_1405faaa0(void* out, void* entity);                  // Entity size
void sub_1405c4790(void* out);
float sub_1405c4730();
void sub_1405c3f50(void* out);
std::uint8_t sub_140621c50();
std::uint32_t sub_140001f40(void* p);
void sub_1400019a0(void* out_str, std::uint64_t value);       // std::to_string(unsigned long)
}

namespace gt::ui {
namespace {

using Byte = std::uint8_t;
using u64 = std::uint64_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;

template <class T>
inline T& F(const void* base, u64 off) {
    return GB_FIELD(T, base, off);
}

inline void AtomicInc(void* p) { __atomic_add_fetch(static_cast<i32*>(p), 1, __ATOMIC_SEQ_CST); }
inline i32 AtomicDec(void* p) { return __atomic_sub_fetch(static_cast<i32*>(p), 1, __ATOMIC_SEQ_CST); }

// std::__cxx11::string (libstdc++ layout) as raw storage.
struct RawStr {
    char* p;
    u64 n;
    union {
        char buf[16];
        u64 cap;
    };
};
static_assert(sizeof(RawStr) == 0x20);
static_assert(offsetof(RawStr, buf) == 0x10);

inline void StrInitEmpty(RawStr& s) {
    s.p = s.buf;
    s.buf[0] = 0;
    s.n = 0;
}
// Inline ~basic_string as emitted by the original (sized delete cap+1).
inline void StrDisposeInline(RawStr& s) noexcept {
    if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
}
inline void StrFromC(RawStr& s, const char* c) {
    char alloc;
    sub_140075c40(&s, c, &alloc);
}

struct StrGuard {
    RawStr* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Proton Variant (0x48 bytes): type, pVoid, 16 data bytes, std::string,
// onChanged signal pointer.
struct VariantRaw {
    i32 type;
    Byte unknown_4[4];
    void* pvoid;
    Byte data[16];
    RawStr str;
    void* sig;
};
static_assert(sizeof(VariantRaw) == 0x48);
static_assert(offsetof(VariantRaw, pvoid) == 0x8);
static_assert(offsetof(VariantRaw, data) == 0x10);
static_assert(offsetof(VariantRaw, str) == 0x20);
static_assert(offsetof(VariantRaw, sig) == 0x40);

inline void VariantInitEmpty(VariantRaw& v) {
    StrInitEmpty(v.str);
    v.sig = nullptr;
}

// Proton Variant::operator= as inlined: type, pVoid, data, string, signal.
inline void VariantAssign(VariantRaw* dst, const VariantRaw* src) {
    dst->type = src->type;
    dst->pvoid = src->pvoid;
    std::memcpy(dst->data, src->data, 16);
    sub_140ad2440(&dst->str, &src->str);
    Byte* sig = static_cast<Byte*>(dst->sig);
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), dst);
}

// Variant::Set(uint32) as inlined: type 5, value, onChanged.
inline void VariantSetU32(Byte* v, u32 value) {
    Byte* sig = F<Byte*>(v, 0x40);
    F<i32>(v, 0) = 5;
    F<u32>(v, 0x10) = value;
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
}

// Variant::GetUINT32 as inlined: an unset variant becomes uint32 0 first.
inline u32 VariantGetU32(Byte* v) {
    if (F<i32>(v, 0) != 0) return F<u32>(v, 0x10);
    Byte* sig = F<Byte*>(v, 0x40);
    F<i32>(v, 0) = 5;
    F<u32>(v, 0x10) = 0;
    if (sig == nullptr) return 0;
    sub_140088ca0(F<void*>(sig, 8), v);
    return F<u32>(v, 0x10);
}

struct VariantListGuard {
    VariantRaw* l;
    bool armed = true;
    ~VariantListGuard() {
        if (armed)
            for (int j = 7; j >= 0; --j) sub_140622750(&l[j]);
    }
};

// _Save_errno landing pad (out-of-line destructor).
struct SaveErrnoGuard {
    i32* saved;
    bool armed = true;
    ~SaveErrnoGuard() {
        if (armed) sub_140b70b50(saved);
    }
};

inline u32 StoulBase(const char* s, int base) {
    i32 saved = *_errno();
    *_errno() = 0;
    SaveErrnoGuard g{&saved};
    char* end;
    u32 r = static_cast<u32>(strtoul(s, &end, base));
    if (s == end) sub_140b999e0(GB_GP(const char, 0x140bd6c87));  // "stoul"
    if (*_errno() == 34) sub_140b99a80(GB_GP(const char, 0x140bd6c87));
    g.armed = false;
    if (*_errno() == 0) *_errno() = saved;
    return r;
}

// boost::function<...> layout: vtable pointer (bit 0 = trivial copy/destroy)
// followed by a 24-byte functor buffer.
struct BoostFn {
    u64 vt;
    u64 buf[3];
};
static_assert(sizeof(BoostFn) == 0x20);

using FnMgr = void (*)(void* src, void* dst, i32 op);

inline void BoostFnDestroy(BoostFn* f) noexcept {
    u64 vt = f->vt;
    if (vt != 0 && (vt & 1) == 0) {
        auto m = *reinterpret_cast<void (**)(void*, void*, i32) noexcept>(vt & ~u64{1});
        if (m != nullptr) m(f->buf, f->buf, 2);
    }
}

// boost::function::move_assign(src) with its catch(...) { vtable = 0; throw; }
inline void BoostFnMoveTo(u64 vt, void* src_buf, BoostFn* dst) {
    if ((vt & 1) != 0) {
        std::memcpy(dst->buf, src_buf, 24);
    } else {
        try {
            (*reinterpret_cast<FnMgr*>(vt & ~u64{1}))(src_buf, dst->buf, 1);
        } catch (...) {
            dst->vt = 0;
            throw;
        }
    }
}

// garbage_collecting_lock<mutex> (auto_buffer<shared_ptr<void>, 10>).
struct GcLock {
    Byte storage[0xa0];
    u64 capacity;  // +0xa0
    Byte* buffer;  // +0xa8
    u64 size;      // +0xb0
    void* cs;      // +0xb8
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, cs) == 0xb8);

// shared_ptr control block release with the devirtualised destroy() check.
inline void SpReleaseInline(Byte* pi, Byte* default_destroy) noexcept {
    if (AtomicDec(pi + 8) == 0) {
        GB_VCALL(void(void*) noexcept, pi, 0x10)(pi);  // dispose()
        if (AtomicDec(pi + 0xc) == 0) {
            auto destroy = GB_VCALL(void(void*) noexcept, pi, 0x18);
            if (reinterpret_cast<Byte*>(destroy) == default_destroy)
                GB_VCALL(void(void*) noexcept, pi, 0x8)(pi);
            else
                destroy(pi);
        }
    }
}

// Partially constructed connection_body: ~connection_body_base (vtable reset,
// ~weak_ptr _weak_blocker) then ~shared_ptr of make_shared.
struct BodyGuard {
    Byte* d;
    Byte* cb;
    bool armed = true;
    ~BodyGuard() {
        if (!armed) return;
        Byte* weak = F<Byte*>(d, 0x18);
        F<Byte*>(d, 0x8) = GB_G(Byte*, 0x140d08a60) + 0x10;
        if (weak != nullptr) sub_140001ae0(weak);
        sub_140001a90(cb);
    }
};
struct DeleteGuard {
    Byte* p;
    u64 size;
    bool armed = true;
    ~DeleteGuard() {
        if (armed) sub_140af1ff0(p, size);
    }
};
struct VecGuard {
    Byte* v;
    bool armed = true;
    ~VecGuard() {
        if (armed) sub_140078310(v);
    }
};
struct FieldReleaseGuard {
    Byte* obj;
    u64 off;
    bool armed = true;
    ~FieldReleaseGuard() {
        if (armed) {
            Byte* pn = F<Byte*>(obj, off);
            if (pn != nullptr) sub_140001a90(pn);
        }
    }
};
struct ReleaseGuard {
    Byte* pn;
    bool armed = true;
    ~ReleaseGuard() {
        if (armed && pn != nullptr) sub_140001a90(pn);
    }
};

// slot_base::expired() over the tracked-object vector.
inline bool SlotHasExpiredTracked(Byte* slot) {
    Byte* e = F<Byte*>(slot, 0);
    if (e == F<Byte*>(slot, 8)) return false;
    for (;;) {
        i32 w = F<i32>(e, 0);
        i32 idx = w ^ (w >> 31);
        bool expired;
        if (idx == 1) {
            Byte* pn = F<Byte*>(e, 0x10);
            expired = (pn == nullptr) || F<i32>(pn, 8) == 0;
        } else if (idx == 2) {
            Byte* fp = F<Byte*>(e, 8);
            expired = GB_VCALL(bool(void*), fp, 0x18)(fp);
        } else {
            Byte* pn = F<Byte*>(e, 0x10);
            expired = (pn == nullptr) || F<i32>(pn, 8) == 0;
        }
        if (expired) return true;
        e += 0x18;
        if (F<Byte*>(slot, 8) == e) return false;
    }
}

// One step of nolock_cleanup_connections_from (inlined in 0x14010e6c0).
inline Byte* CleanupOne(Byte* sig, void* lock, Byte* it, Byte*& list) {
    Byte* body = F<Byte*>(it, 0x10);
    Byte* slot = F<Byte*>(body, 0x20);
    if (slot != nullptr && F<Byte*>(slot, 0) != F<Byte*>(slot, 8)) {
        if (SlotHasExpiredTracked(slot) && F<Byte>(body, 0x18) != 0) {
            F<Byte>(body, 0x18) = 0;
            sub_1400888e0(body, lock);
        }
        list = F<Byte*>(F<Byte*>(sig, 0), 0);
        body = F<Byte*>(it, 0x10);
    }
    if (F<Byte>(body, 0x18) != 0) return F<Byte*>(it, 0);
    void* cur = it;
    Byte* next = static_cast<Byte*>(sub_1400b1920(list, body + 0x40, &cur));
    list = F<Byte*>(F<Byte*>(sig, 0), 0);
    return next;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x14010df00 / 0x14010dfa0: std::stoul(s, nullptr, 16 / 10).
u32 Stoul16(const char* s) { return StoulBase(s, 16); }
u32 Stoul10(const char* s) { return StoulBase(s, 10); }

// ---------------------------------------------------------------------------
// 0x14010e040: (px,py) inside the rect spanned by x0..x1 / y0..y1 in either
// order (comiss semantics: an unordered compare counts as "below").
bool PointInSpan(float x0, float x1, float y0, float y1, float px, float py) {
    if (!(px >= x0) || !(x1 >= px)) {
        if (!(x0 >= px)) return false;
        if (!(px >= x1)) return false;
    }
    if (!(py >= y0) || !(y1 >= py)) {
        if (!(y0 >= py)) return false;
        return py >= y1;
    }
    return true;
}

// ---------------------------------------------------------------------------
// 0x14010e090: slot_type(const F& f): boost::function = f (trivially stored,
// vtable from 0x140d09550), then track(weak_ptr) from *f[2] when non-null.
void SlotConstructFromFunctor(Byte* slot, const u64* f) {
    std::memset(slot, 0, 0x20);
    struct SlotGuard {
        Byte* s;
        bool armed = true;
        ~SlotGuard() {
            if (!armed) return;
            BoostFnDestroy(reinterpret_cast<BoostFn*>(s + 0x18));
            sub_140078310(s);
        }
    } sg{slot};
    BoostFn tmp;
    tmp.buf[2] = f[2];
    tmp.buf[0] = f[0];
    tmp.buf[1] = f[1];
    tmp.vt = GB_G(u64, 0x140d09550) | 1;
    {
        struct TmpGuard {
            BoostFn* t;
            bool armed = true;
            ~TmpGuard() {
                if (armed) BoostFnDestroy(t);
            }
        } tg{&tmp};
        sub_1400ab140(&tmp, slot + 0x18);
        tg.armed = false;
    }
    BoostFnDestroy(&tmp);
    Byte* obj = reinterpret_cast<Byte*>(f[2]);
    if (obj != nullptr) {
        u64 px = F<u64>(obj, 0);
        Byte* pn = F<Byte*>(obj, 8);
        if (pn != nullptr) AtomicInc(pn + 0xc);
        struct {
            i32 which;
            Byte pad[4];
            u64 px;
            Byte* pn;
        } var;
        var.px = px;
        var.pn = pn;
        var.which = 0;
        {
            struct VarGuard {
                void* v;
                bool armed = true;
                ~VarGuard() {
                    if (armed) sub_140088570(v);
                }
            } vg{&var};
            sub_140088600(slot, &var);
            vg.armed = false;
        }
        i32 w = var.which;
        i32 idx = w ^ (w >> 31);
        if (idx == 1) {
            if (var.pn != nullptr) sub_140001ae0(var.pn);
        } else if (idx == 2) {
            Byte* fp = reinterpret_cast<Byte*>(var.px);
            if (fp != nullptr) GB_VCALL(void(void*) noexcept, fp, 0x8)(fp);
        } else {
            if (var.pn != nullptr) sub_140001ae0(var.pn);
        }
    }
    sg.armed = false;
}

// ---------------------------------------------------------------------------
// 0x14010e220: boost::function::swap(other) (three move_assign steps).
void BoostFunctionSwap(BoostFn* self, BoostFn* other) {
    if (other == self) return;
    BoostFn tmp;
    struct TmpGuard {
        BoostFn* t;
        bool armed = true;
        ~TmpGuard() {
            if (armed) BoostFnDestroy(t);
        }
    } tg{&tmp};
    u64 vt = self->vt;
    if (vt != 0) {
        tmp.vt = vt;
        BoostFnMoveTo(vt, self->buf, &tmp);
        self->vt = 0;
    } else {
        tmp.vt = 0;
    }
    vt = other->vt;
    if (vt != 0) {
        self->vt = vt;
        BoostFnMoveTo(vt, other->buf, self);
        other->vt = 0;
    }
    vt = tmp.vt;
    if (vt != 0) {
        other->vt = vt;
        BoostFnMoveTo(vt, tmp.buf, other);
    }
    tg.armed = false;
}

// ---------------------------------------------------------------------------
// 0x14010e3d0: signal_impl::create_new_connection(lock, slot):
// boost::make_shared<connection_body>(slot, _mutex).
Byte** CreateNewConnection(Byte** result, const Byte* slot, const Byte* mutex_sp) {
    Byte* cb = static_cast<Byte*>(sub_140af2030(0x70));
    F<u64>(cb, 8) = 0x100000001ull;
    F<Byte*>(cb, 0) = GB_GP(Byte, 0x140bd85f8);
    F<u64>(cb, 0x10) = 0;
    F<Byte>(cb, 0x18) = 0;
    Byte* d = static_cast<Byte*>(sub_1400dcdb0(cb));
    F<u64>(d, 0x18) = 0;
    F<u64>(d, 0x20) = 0x100000001ull;
    F<Byte*>(d, 0x8) = GB_GP(Byte, 0x140bd8688);
    F<u64>(d, 0x10) = 0;
    {
        BodyGuard bg{d, cb};
        Byte* s;
        try {
            s = static_cast<Byte*>(sub_140af2030(0x38));
        } catch (...) {
            throw;
        }
        {
            DeleteGuard dg{s, 0x38};
            sub_1400bd9e0(s, slot);
            {
                VecGuard vg{s};
                u64 vt = F<u64>(slot, 0x18);
                if (vt != 0) {
                    F<u64>(s, 0x18) = vt;
                    if ((vt & 1) != 0) {
                        std::memcpy(s + 0x20, slot + 0x20, 0x10);
                        F<u64>(s + 0x20, 0x10) = F<u64>(slot + 0x20, 0x10);
                    } else {
                        using Clone = void (*)(const void*, void*, i32);
                        (*reinterpret_cast<Clone*>(vt & ~u64{1}))(slot + 0x20, s + 0x20, 0);
                    }
                } else {
                    F<u64>(s, 0x18) = 0;
                }
                vg.armed = false;
            }
            dg.armed = false;
        }
        F<Byte*>(d, 0x28) = s;
        F<u64>(d, 0x30) = 0;
        Byte* cnt;
        {
            FieldReleaseGuard fg{d, 0x30};
            try {
                cnt = static_cast<Byte*>(sub_140af2030(0x18));
            } catch (...) {
                sub_1400f9330(s);
                sub_140af1ff0(s, 0x38);
                throw;
            }
            fg.armed = false;
        }
        F<Byte*>(d, 0x30) = cnt;
        F<u64>(cnt, 8) = 0x100000001ull;
        F<Byte*>(cnt, 0) = GB_GP(Byte, 0x140bd8640);
        F<Byte*>(cnt, 0x10) = s;
        F<u64>(d, 0x38) = F<u64>(mutex_sp, 0);
        Byte* mpn = F<Byte*>(mutex_sp, 8);
        F<Byte*>(d, 0x40) = mpn;
        if (mpn != nullptr) AtomicInc(mpn + 8);
        F<i32>(d, 0x48) = 0;
        F<Byte>(d, 0x4c) = 0;
        F<Byte>(d, 0) = 1;
        bg.armed = false;
    }
    result[0] = d + 8;
    result[1] = cb;
    AtomicInc(cb + 8);
    SpReleaseInline(cb, GB_GP(Byte, 0x1400014a0));
    return result;
}

// ---------------------------------------------------------------------------
// 0x14010e610: std::map<group_key, iterator>::_M_insert_unique(value).
void GroupMapInsertUnique(Byte* map, const Byte* kv) {
    void* pos[2];
    sub_1400d2a40(pos, map, kv);
    Byte* parent = static_cast<Byte*>(pos[1]);
    if (parent == nullptr) return;
    Byte* header = map + 8;
    Byte left;
    if (pos[0] != nullptr || parent == header) {
        left = 1;
    } else {
        i32 k = F<i32>(kv, 0);
        if (k != F<i32>(parent, 0x20)) {
            left = k < F<i32>(parent, 0x20);
        } else {
            left = 0;
            if (k == 1) left = F<i32>(kv, 8) < F<i32>(parent, 0x28);
        }
    }
    Byte* node = static_cast<Byte*>(sub_140af2030(0x38));
    u64 v2 = F<u64>(kv, 0x10);
    u64 v0 = F<u64>(kv, 0);
    u64 v1 = F<u64>(kv, 8);
    F<u64>(node, 0x30) = v2;
    F<u64>(node, 0x20) = v0;
    F<u64>(node, 0x28) = v1;
    sub_140aecde0(left, node, parent, header);
    F<u64>(map, 0x28) += 1;
}

// ---------------------------------------------------------------------------
// 0x14010e6c0: signal_impl::nolock_connect(lock, slot, at_back).
Byte** NolockConnect(Byte** result, Byte* sig, void* lock, const Byte* slot) {
    // nolock_force_unique_connection_list(lock)
    Byte* pn = F<Byte*>(sig, 8);
    Byte* it;
    if (pn != nullptr && F<i32>(pn, 8) == 1) {
        Byte* list = F<Byte*>(F<Byte*>(sig, 0), 0);
        it = F<Byte*>(sig, 0x10);
        bool done = false;
        if (list == it) {
            it = F<Byte*>(list, 0);
            if (it == list) done = true;
        }
        if (!done) {
            i32 i = 2;
            for (;;) {
                it = CleanupOne(sig, lock, it, list);
                if (list == it || i == 1) break;
                i = 1;
            }
        }
    } else {
        u64 tmp[2];
        Byte* state = F<Byte*>(sig, 0);
        sub_1400b1ea0(tmp, state, F<Byte*>(state, 0));
        Byte* old = F<Byte*>(sig, 8);
        F<u64>(sig, 0) = tmp[0];
        F<u64>(sig, 8) = tmp[1];
        if (old != nullptr) sub_140001a90(old);
        Byte* list = F<Byte*>(F<Byte*>(sig, 0), 0);
        it = F<Byte*>(list, 0);
        if (it != list) {
            do {
                it = CleanupOne(sig, lock, it, list);
            } while (list != it);
        } else {
            it = list;
        }
    }
    F<Byte*>(sig, 0x10) = it;

    Byte* conn[2];
    sub_14010e3d0(conn, slot, sig + 0x18);
    Byte* body = conn[0];
    Byte* cb = conn[1];
    {
        ReleaseGuard rg{cb};
        Byte* list = F<Byte*>(F<Byte*>(sig, 0), 0);
        Byte* node = static_cast<Byte*>(sub_140af2030(0x20));
        F<Byte*>(node, 0x10) = body;
        F<Byte*>(node, 0x18) = cb;
        if (cb != nullptr) AtomicInc(cb + 8);
        sub_140ae6730(node, list);
        Byte* x = F<Byte*>(list, 0x28);
        F<u64>(list, 0x10) += 1;
        Byte* header = list + 0x20;
        Byte* y = header;
        while (x != nullptr) {
            Byte* l = F<Byte*>(x, 0x10);
            Byte* r = F<Byte*>(x, 0x18);
            if (F<i32>(x, 0x20) > 1) {
                y = x;
                x = l;
            } else {
                x = r;
            }
        }
        if (header == y || F<i32>(y, 0x20) != 2) {
            struct {
                i32 first;
                Byte has_value;
                Byte pad_5[3];
                i32 value;
                Byte pad_c[4];
                Byte* list_it;
            } kv;
            kv.first = 2;
            kv.has_value = 0;
            kv.value = 0;
            kv.list_it = node;
            sub_14010e610(list + 0x18, reinterpret_cast<Byte*>(&kv));
        }
        rg.armed = false;
    }
    F<i32>(body, 0x40) = 2;
    F<Byte>(body, 0x44) = 0;
    F<i32>(body, 0x48) = 0;
    if (cb != nullptr) {
        AtomicInc(cb + 0xc);
        result[0] = body;
        result[1] = cb;
        AtomicInc(cb + 0xc);
        if (AtomicDec(cb + 0xc) == 0) {
            auto destroy = GB_VCALL(void(void*) noexcept, cb, 0x18);
            if (reinterpret_cast<Byte*>(destroy) == GB_GP(Byte, 0x1400014a0))
                GB_VCALL(void(void*) noexcept, cb, 0x8)(cb);
            else
                destroy(cb);
        }
        sub_140001a90(cb);
    } else {
        result[0] = body;
        result[1] = nullptr;
    }
    return result;
}


// ---------------------------------------------------------------------------
// 0x14010eac0: signal_impl::connect(slot, at_back): garbage_collecting_lock,
// nolock_connect, then the inlined ~garbage_collecting_lock (unlock and
// ~auto_buffer<shared_ptr<void>, store_n_objects<10>>).
Byte** SignalConnect(Byte** result, Byte* sig, const Byte* slot) {
    GcLock lock;
    lock.capacity = 10;
    lock.buffer = lock.storage;
    lock.size = 0;
    lock.cs = F<void*>(sig, 0x18);
    {
        struct BufGuard {
            GcLock* l;
            bool armed = true;
            ~BufGuard() {
                if (armed && l->buffer != nullptr) sub_140b6df20(l);
            }
        } bg{&lock};
        EnterCriticalSection(lock.cs);
        bg.armed = false;
    }
    {
        struct LockGuard {
            GcLock* l;
            bool armed = true;
            ~LockGuard() {
                if (armed) sub_140088b80(l);
            }
        } lg{&lock};
        sub_14010e6c0(result, sig, &lock, slot);
        lg.armed = false;
    }
    LeaveCriticalSection(lock.cs);
    Byte* buf = lock.buffer;
    if (buf == nullptr) return result;
    if (lock.size != 0) {
        std::uintptr_t lo = reinterpret_cast<std::uintptr_t>(buf) - 16;
        std::uintptr_t p = reinterpret_cast<std::uintptr_t>(buf) + (lock.size - 1) * 16;
        if (lo < p) {
            Byte* default_destroy = GB_G(Byte*, 0x140d05610);
            do {
                Byte* pn = F<Byte*>(reinterpret_cast<void*>(p), 8);
                if (pn != nullptr) SpReleaseInline(pn, default_destroy);
                p -= 16;
            } while (lo < p);
        }
        buf = lock.buffer;
    }
    u64 cap = lock.capacity;
    if (cap > 10) sub_140af1ff0(buf, cap << 4);
    return result;
}

// ---------------------------------------------------------------------------
// 0x14010ec40: destructor: vtable (*0x140d07fe0 + 0x10), ~std::function at
// +0xa0, then the base destructor 0x1405ed160 (tail call).
void* ComponentDtor_ec40(Byte* self) {
    F<Byte*>(self, 0) = GB_G(Byte*, 0x140d07fe0) + 0x10;
    using Mgr = bool (*)(void*, void*, i32);
    Mgr m = F<Mgr>(self, 0xb0);
    if (m != nullptr) m(self + 0xa0, self + 0xa0, 3);
    return sub_1405ed160(self);
}

namespace {

void ShowMessage(const char* text) {
    RawStr m;
    StrFromC(m, text);
    StrGuard g{&m};
    sub_140102dd0(m.p, m.n);
}

// Reads the InputTextRender "text" variable of the personal settings menu
// child <field> into out (strings disposed in reverse order afterwards).
void ReadPassField(Byte* self, const char* field, RawStr& out) {
    Byte* menu = F<Byte*>(self, 0x1b8);
    RawStr a;
    StrFromC(a, field);
    StrGuard ga{&a};
    void* e = sub_1405e9310(menu, &a);
    RawStr b;
    StrFromC(b, GB_GP(const char, 0x140bd6cf5));  // "InputTextRender"
    StrGuard gb{&b};
    Byte* c = static_cast<Byte*>(sub_1405e98f0(e, &b));
    RawStr k;
    StrFromC(k, GB_GP(const char, 0x140bd6d05));  // "text"
    StrGuard gk{&k};
    Byte* v = static_cast<Byte*>(sub_1405cfad0(c + 0x40, &k));
    out.p = out.buf;
    sub_1400883a0(&out, F<const char*>(v, 0x20), F<u64>(v, 0x28));
}

using PlayFn = std::uint32_t (*)(void* mgr, void* name, int loop, int music, int add_base, int stream);

// AudioManager::Play(name, false, false, true, false) unless the slot is the
// base no-op 0x1405c0240 (vtable slot read before the name is built).
void PlaySound(const char* file) {
    void* snd = sub_14030d300();
    PlayFn fn = GB_VCALL(std::uint32_t(void*, void*, int, int, int, int), snd, 0x20);
    RawStr s;
    StrFromC(s, file);
    StrGuard g{&s};
    if (reinterpret_cast<Byte*>(fn) != GB_GP(Byte, 0x1405c0240)) fn(snd, &s, 0, 0, 1, 0);
}

struct InlineStrGuard {
    RawStr* s;
    bool armed = true;
    ~InlineStrGuard() {
        if (armed) StrDisposeInline(*s);
    }
};

}  // namespace

// ---------------------------------------------------------------------------
// 0x14010ec90: Personal Settings apply ("Back" button / verify / save).
void PersonalSettingsApply(Byte* self) {
    if (F<void*>(self, 0x178) == nullptr) return;
    sub_1400fa230();
    if (F<u64>(self, 0x590) == 4 && F<u32>(F<Byte*>(self, 0x588), 0) == 0x6b636142u) {  // "Back"
        if (F<Byte>(self, 0x580) == 0) ShowMessage(GB_GP(const char, 0x140bd6cd9));  // "Changes `4not saved``"
        if (F<void*>(self, 0x178) == nullptr) return;
        sub_14011b330(self);
        return;
    }
    RawStr pw;
    ReadPassField(self, GB_GP(const char, 0x140bd6cef), pw);  // "pass1"
    StrGuard gpw{&pw};
    if (F<Byte>(self, 0x580) != 0) {
        RawStr t;
        sub_140101df0(&t, self);
        std::uint8_t eq;
        {
            StrGuard gt{&t};
            eq = sub_140089620(&pw, &t);
        }
        if (eq != 0) {
            ShowMessage(GB_GP(const char, 0x140bd6d31));  // "`2ACCESS GRANTED!``"
            PlaySound(GB_GP(const char, 0x140bd6d45));    // "audio/secret.wav"
            if (F<void*>(self, 0x178) != nullptr) sub_14011b330(self);
            sub_1405f1340(F<void*>(self, 0x168));
            sub_1401098f0(self, 0);
        } else {
            ShowMessage(GB_GP(const char, 0x140bd6d0a));  // "`4ACCESS DENIED!``"
            PlaySound(GB_GP(const char, 0x140bd6d1d));    // "audio/use_lock2.wav"
        }
        return;
    }
    RawStr pw2;
    ReadPassField(self, GB_GP(const char, 0x140bd6d56), pw2);  // "pass2"
    StrGuard gpw2{&pw2};
    if (sub_140089620(&pw, &pw2) == 0) {
        ShowMessage(GB_GP(const char, 0x140bd6d60));  // "Your `5Personal Settings`` passwords don't match!"
        return;
    }
    RawStr enc;
    enc.p = enc.buf;
    sub_1400883a0(&enc, pw.p, pw.n);
    StrGuard genc{&enc};
    {
        u64 n = enc.n;
        if (n != 0 && static_cast<u32>(n) != 0) {
            u32 n32 = static_cast<u32>(n);
            char* p = enc.p;
            for (u32 i = 0; i < n32; ++i)
                p[i] = static_cast<char>(static_cast<Byte>(p[i]) + static_cast<Byte>(i + 100));
        }
    }
    Byte* db = self + 0xc8;
    {
        RawStr k;
        StrFromC(k, GB_GP(const char, 0x140bd6d92));  // "parentalpass"
        StrGuard gk{&k};
        void* v = sub_1405cfad0(db, &k);
        sub_140627e00(v, &enc);
    }
    u32 bits;
    {
        RawStr k;
        StrFromC(k, GB_GP(const char, 0x140bd6d9f));  // "Client"
        StrGuard gk{&k};
        Byte* v = static_cast<Byte*>(sub_1405cfad0(db, &k));
        bits = VariantGetU32(v);
    }
    Byte* e = GB_G(Byte*, 0x140d04a60);  // option checkbox table (7 x 32 bytes)
    Byte* const end = e + 0xe0;
    do {
        Byte* menu = F<Byte*>(self, 0x1b8);
        Byte chk;
        {
            RawStr n;
            StrFromC(n, F<const char*>(e, 0));
            InlineStrGuard g{&n};
            void* ent = sub_1405e9310(menu, &n);
            chk = sub_1405f62e0(ent);
        }
        const char* var = F<const char*>(e, 0x10);
        if (var != nullptr) {
            RawStr k;
            StrFromC(k, var);
            InlineStrGuard g{&k};
            Byte* v = static_cast<Byte*>(sub_1405cfad0(db, &k));
            F<i32>(v, 0) = 5;
            F<u32>(v, 0x10) = chk;
            Byte* sig = F<Byte*>(v, 0x40);
            if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
        } else {
            u32 bit = F<u32>(e, 0x18);
            bits = chk != 0 ? (bits | bit) : (bits & ~bit);
        }
        e += 0x20;
    } while (end != e);
    {
        RawStr k;
        StrFromC(k, GB_GP(const char, 0x140bd6d9f));  // "Client"
        StrGuard gk{&k};
        Byte* v = static_cast<Byte*>(sub_1405cfad0(db, &k));
        VariantSetU32(v, bits);
    }
    if (F<u64>(self, 0x80) != 0) F<void (*)(void*)>(self, 0x88)(self + 0x70);
    sub_140101db0(self);
    ShowMessage(pw.n == 0 ? GB_GP(const char, 0x140bd6c90)    // "Changes saved. (no password active)"
                          : GB_GP(const char, 0x140bd6cb8));  // "Changes saved. (password active)"
    if (F<void*>(self, 0x178) != nullptr) sub_14011b330(self);
}

// ---------------------------------------------------------------------------
// 0x14010f7b0: VariantList(8.0f, vec2(0,0), text) -> sub_1401054f0.
void SendTextEvent(Byte* self, const RawStr* text) {
    if (F<void*>(self, 0x178) == nullptr) return;
    if (*GB_G(void**, 0x140d09970) == nullptr) return;
    VariantRaw v1, v2, v3;
    VariantInitEmpty(v1);
    v1.type = 1;
    F<u32>(v1.data, 0) = 0x41000000u;  // 8.0f
    VariantInitEmpty(v2);
    v2.type = 3;
    F<u64>(v2.data, 0) = 0;
    VariantInitEmpty(v3);
    v3.type = 0;
    {
        struct SetGuard {
            VariantRaw *a, *b, *c;
            bool armed = true;
            ~SetGuard() {
                if (armed) {
                    sub_140acf650(&c->str);
                    sub_140622750(b);
                    sub_140622750(a);
                }
            }
        } sg{&v1, &v2, &v3};
        sub_140627e00(&v3, text);
        sg.armed = false;
    }
    VariantRaw list[8];
    for (int j = 0; j < 8; ++j) {
        VariantInitEmpty(list[j]);
        if (j != 0) list[j].type = 0;
    }
    VariantListGuard lg{list};
    {
        struct TempsGuard {
            VariantRaw *a, *b, *c;
            bool armed = true;
            ~TempsGuard() {
                if (armed) {
                    sub_140622750(c);
                    sub_140622750(b);
                    sub_140622750(a);
                }
            }
        } tg{&v1, &v2, &v3};
        VariantAssign(&list[0], &v1);
        VariantAssign(&list[1], &v2);
        VariantAssign(&list[2], &v3);
        tg.armed = false;
    }
    sub_140622750(&v3);
    sub_140622750(&v2);
    sub_140622750(&v1);
    sub_1401054f0(self, list);
}

// ---------------------------------------------------------------------------
// 0x14010fc90: menu key handler.  Keyboard-controls editor state machine when
// the keyboard menu (+0x500) is open, otherwise Esc/Enter/Backspace forward
// an "OnUpdate" + VariantList(6.0f, vec2, key code) event; arrow / page keys
// scroll.
void MenuOnKey(Byte* self, i32 key) {
    Byte* kb = F<Byte*>(self, 0x500);
    if (F<Byte>(self, 0x51c) != 0 || kb != nullptr) {
        if (kb == nullptr) return;
        if (F<Byte>(self, 0x51d) != 0) return;
        if (F<i32>(self, 0x4f8) != 0) return;
        u32 t = sub_1400eeb70();
        if (static_cast<u32>(t - F<u32>(self, 0x518)) <= 0x1f3) return;
        Byte capture = F<Byte>(self, 0x4a0);
        if (key == 0x1b) {
            if (capture != 0) {
                if (F<void*>(self, 0x500) == nullptr) return;
                if (F<Byte>(self, 0x51d) != 0) return;
                F<Byte>(self, 0x4a0) = 0;
                F<Byte>(self, 0x4b0) = 0;
            } else {
                if (F<Byte>(self, 0x4b8) == 0) {
                    F<i32>(self, 0x4f8) = 2;
                    return;
                }
                Byte* b = F<Byte*>(self, 0x4c0);
                if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F<Byte*>(self, 0x4d0) - b));
                F<Byte>(self, 0x4b8) = 0;
            }
            *F<char*>(self, 0x4d8) = 0;
            F<u64>(self, 0x4e0) = 0;
            sub_140328170(self);
            return;
        }
        if (capture != 0) {
            u64 r = sub_1403220d0(key, 0);
            F<Byte>(self, 0x4b0) = 0;
            if (static_cast<u32>(key - 0x400000e0) <= 7) {
                if (static_cast<std::uint16_t>(r >> 32) != 0) return;
                F<i32>(self, 0x4b4) = key;
                F<Byte>(self, 0x4b0) = 1;
                return;
            }
            sub_140329750(self, r);
            return;
        }
        alignas(16) float pos[4];
        switch (key) {
            case 0x4000004a: sub_140102c90(self, 0.0f); return;
            case 0x4000004b:
                sub_1405fa930(pos, F<void*>(self, 0x508));
                sub_140328ec0(self, -pos[1]);
                return;
            case 0x4000004d: sub_140102c90(self, 1.0f); return;
            case 0x4000004e:
                sub_1405fa930(pos, F<void*>(self, 0x508));
                sub_140328ec0(self, pos[1]);
                return;
            case 0x40000051:
                sub_140328ec0(self, static_cast<float>(*GB_G(i32*, 0x140d099b0)) / 21.0f);
                return;
            case 0x40000052:
                sub_140328ec0(self, -(static_cast<float>(*GB_G(i32*, 0x140d099b0)) / 21.0f));
                return;
            default: return;
        }
    }
    Byte* app = *GB_G(Byte**, 0x140d09970);
    if (app == nullptr) {
        switch (key) {
            case 0x1b: sub_140105860(self); return;
            case 0x4000004a: sub_140102c90(self, 0.0f); return;
            case 0x4000004d: sub_140102c90(self, 1.0f); return;
            case 0x40000051:
            case 0x4000004e: sub_140071a60(sub_140008d50(), -120.0f); return;
            case 0x40000052:
            case 0x4000004b: sub_140071a60(sub_140008d50(), 120.0f); return;
            default: return;
        }
    }
    if (static_cast<u32>(key) > 0x1b) return;
    if (((0x8002100ull >> static_cast<u32>(key)) & 1) == 0) return;

    VariantRaw upd[8];
    for (int j = 0; j < 8; ++j) {
        upd[j].type = 0;
        VariantInitEmpty(upd[j]);
    }
    VariantListGuard ug{upd};
    {
        RawStr name;
        StrFromC(name, GB_GP(const char, 0x140bd6da6));  // "OnUpdate"
        StrGuard gn{&name};
        Byte* fo = static_cast<Byte*>(sub_1405cff00(app + 0x78, &name));
        sub_14008d190(F<void*>(fo, 0x18), upd);
    }
    VariantRaw v1, v2, v3;
    VariantInitEmpty(v1);
    v1.type = 1;
    F<u32>(v1.data, 0) = 0x40c00000u;  // 6.0f
    VariantInitEmpty(v2);
    v2.type = 3;
    F<u64>(v2.data, 0) = 0;
    VariantInitEmpty(v3);
    v3.type = 5;
    F<u32>(v3.data, 0) = static_cast<u32>(key != 8) * 5 + 8;
    VariantRaw list[8];
    {
        struct TempsGuard {
            VariantRaw *a, *b, *c;
            bool armed = true;
            ~TempsGuard() {
                if (armed) {
                    sub_140622750(c);
                    sub_140622750(b);
                    sub_140622750(a);
                }
            }
        } tg{&v1, &v2, &v3};
        sub_1400072b0(list, &v1, &v2, &v3);
        tg.armed = false;
    }
    VariantListGuard lg{list};
    sub_140622750(&v3);
    sub_140622750(&v2);
    sub_140622750(&v1);
    sub_1401054f0(self, list);
}

}  // namespace gt::ui

GB_HOOK(0x14010df00, gt::ui::Stoul16)
GB_HOOK(0x14010dfa0, gt::ui::Stoul10)
GB_HOOK(0x14010e040, gt::ui::PointInSpan)
GB_HOOK(0x14010e090, gt::ui::SlotConstructFromFunctor)
GB_HOOK(0x14010e220, gt::ui::BoostFunctionSwap)
GB_HOOK(0x14010e3d0, gt::ui::CreateNewConnection)
GB_HOOK(0x14010e610, gt::ui::GroupMapInsertUnique)
GB_HOOK(0x14010e6c0, gt::ui::NolockConnect)
GB_HOOK(0x14010eac0, gt::ui::SignalConnect)
GB_HOOK(0x14010ec40, gt::ui::ComponentDtor_ec40)
GB_HOOK(0x14010ec90, gt::ui::PersonalSettingsApply)
GB_HOOK(0x14010f7b0, gt::ui::SendTextEvent)
GB_HOOK(0x14010fc90, gt::ui::MenuOnKey)
