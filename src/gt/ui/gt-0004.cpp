// Batch gt-0004 (index 3): gt-app functions 0x140006720..0x140008e18, translated
// from text/chunks/140001000.asm (lines 4811..7107) and the ida-full Hex-Rays
// output.  Most of them are compiler-generated destructors / small boost
// helpers inlined into the app (LTO):
//
//   * GCC libstdc++ shared_ptr control block (_Sp_counted_base<_S_atomic>):
//       +0x08 int32 use count, +0x0c int32 weak count;
//       vtable +0x10 _M_dispose, +0x18 _M_destroy.
//       _M_release(): if *(u64*)(cb+8) == 0x100000001 { *(u64*)(cb+8)=0;
//       dispose; destroy } else if (--use == 0) _M_release_last_use_cold
//       (0x140077ce0).
//   * boost::detail::sp_counted_base (boost::shared_ptr/weak_ptr):
//       +0x08 int32 use_count_, +0x0c int32 weak_count_;
//       vtable +0x08 deleting dtor, +0x10 dispose, +0x18 destroy;
//       default destroy is 0x1400014a0 ("delete this") which the compiler
//       devirtualizes into a direct call of vtable+0x08.
//       release() out of line is 0x140001a90.
//   * boost::signals2: connection_body_base::disconnect() (0x140006cb0),
//       connection::disconnect() (0x140006e40),
//       scoped_connection::~scoped_connection() (0x140007050);
//       garbage_collecting_lock = auto_buffer<shared_ptr<void>, store_n_objects<10>>
//       (0xa0 inline bytes, +0xa0 capacity, +0xa8 buffer, +0xb0 size) followed
//       by the mutex pointer (+0xb8).  Its out-of-line destructor is 0x140001bd0,
//       the auto_buffer destructor is 0x140b6df20.
//   * std::function (16-byte storage, +0x10 manager, manager(dst, src, 3) =
//       __destroy_functor), std::__cxx11::string (+0 ptr, +0x10 local buffer),
//       std::vector (+0 begin, +0x10 end of storage), sized operator delete
//       (_ZdlPvy, 0x140af1ff0) and operator new (_Znwy, 0x140af2030).
//
// Layouts are touched through GB_FIELD with the observed offsets (owner
// structs not identified yet).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);          // operator new(size_t)
void sub_140077ce0(void* cb);                     // _Sp_counted_base::_M_release_last_use_cold
void sub_140001a90(void* pi);                     // boost sp_counted_base::release()
void sub_140001bd0(void* lock);                   // ~garbage_collecting_lock
void sub_140b6df20(void* buf);                    // ~auto_buffer<shared_ptr<void>,10>
void sub_1400888e0(void* body, void* lock);       // connection_body_base::dec_slot_refcount
void sub_14008c1b0(void* node);                   // _Rb_tree::_M_erase (map at +0x148 of 0x140006940)
void sub_140ad2440(void* dst, const void* src);   // std::string::_M_assign
void sub_140088ca0(void* sig_impl, void* variant);  // signal<void(Variant*)> invoke
void sub_140622750(void* variant);                // Variant::~Variant
}

namespace gt::ui {

namespace {

// ---------------------------------------------------------------- helpers ---

inline std::int32_t* I32At(void* base, std::size_t off) {
    return reinterpret_cast<std::int32_t*>(reinterpret_cast<char*>(base) + off);
}
inline char* At(void* base, std::size_t off) { return reinterpret_cast<char*>(base) + off; }

// libstdc++ _Sp_counted_base<_S_atomic>::_M_release() (GCC 13+ form).
inline void StdSpRelease(void* cb) {
    std::uint64_t* both = &GB_FIELD(std::uint64_t, cb, 8);
    if (__atomic_load_n(both, __ATOMIC_RELAXED) == 0x100000001ull) {
        *both = 0;
        GB_VCALL(void(void*), cb, 0x10)(cb);
        GB_VCALL(void(void*), cb, 0x18)(cb);
    } else if (__atomic_sub_fetch(I32At(cb, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(cb);
    }
}

// boost sp_counted_base::destroy() with the default implementation
// (0x1400014a0) devirtualized into a call of the deleting destructor.
inline void BoostDestroy(void* pi) {
    auto destroy = GB_VCALL(void(void*), pi, 0x18);
    if (destroy == GB_FNP(void(void*), 0x1400014a0)) {
        GB_VCALL(void(void*), pi, 0x08)(pi);
    } else {
        destroy(pi);
    }
}

// boost sp_counted_base::weak_release()
inline void BoostWeakRelease(void* pi) {
    if (__atomic_sub_fetch(I32At(pi, 0xc), 1, __ATOMIC_ACQ_REL) == 0) BoostDestroy(pi);
}

// boost sp_counted_base::release() (inline copy)
inline void BoostRelease(void* pi) {
    if (__atomic_sub_fetch(I32At(pi, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        GB_VCALL(void(void*), pi, 0x10)(pi);
        BoostWeakRelease(pi);
    }
}

// std::__cxx11::string at base+off: free the heap buffer.
inline void StrDispose(void* base, std::size_t off) {
    char* p = GB_FIELD(char*, base, off);
    if (p != At(base, off + 0x10)) sub_140af1ff0(p, GB_FIELD(std::uint64_t, base, off + 0x10) + 1);
}

// std::vector at base+off: free the storage (begin at +0, end of storage at +0x10).
inline void VecFree(void* base, std::size_t off) {
    char* p = GB_FIELD(char*, base, off);
    if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(GB_FIELD(char*, base, off + 0x10) - p));
}

// std::function at base+off: destroy the stored functor.
inline void FunctionDestroy(void* base, std::size_t off) {
    using Manager = void (*)(void*, void*, int);
    Manager m = GB_FIELD(Manager, base, off + 0x10);
    if (m != nullptr) m(At(base, off), At(base, off), 3);
}

// boost::signals2 garbage_collecting_lock<connection_body_base> on the stack.
// layout: boost auto_buffer<shared_ptr<void>, store_n_objects<10>> + mutex ref
struct GcLock {
    std::uint8_t storage[0xa0];
    std::uint64_t capacity;  // +0xa0
    char* buffer;            // +0xa8
    std::uint64_t size;      // +0xb0
    void* mutex;             // +0xb8
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, mutex) == 0xb8);

// Landing-pad model of the original: state 1 = only the auto_buffer exists
// (exception from mutex lock), state 2 = whole lock exists.
struct GcLockGuard {
    GcLock* lock;
    int state;
    ~GcLockGuard() {
        if (state == 1) {
            if (lock->buffer != nullptr) sub_140b6df20(lock);
        } else if (state == 2) {
            sub_140001bd0(lock);
        }
    }
};

// Inline destruction of the auto_buffer (normal path).
inline void GcLockBufferDestroy(GcLock* lk) {
    char* buf = lk->buffer;
    if (buf == nullptr) return;
    if (lk->size != 0) {
        char* const stop = buf - 0x10;
        char* p = buf + (lk->size - 1) * 0x10;
        if (reinterpret_cast<std::uintptr_t>(stop) < reinterpret_cast<std::uintptr_t>(p)) {
            do {
                void* pi = GB_FIELD(void*, p, 8);
                if (pi != nullptr) BoostRelease(pi);
                p -= 0x10;
            } while (reinterpret_cast<std::uintptr_t>(stop) < reinterpret_cast<std::uintptr_t>(p));
            buf = lk->buffer;
        }
    }
    if (lk->capacity > 10) sub_140af1ff0(buf, lk->capacity << 4);
}

// ~garbage_collecting_lock on the normal path: unlock, destroy the buffer.
// The original has no call-site entries here (noexcept destructors), so an
// exception terminates.
inline void UnlockAndDestroyNx(GcLock* lk) noexcept {
    void* m = lk->mutex;
    GB_VCALL(void(void*), m, 0x20)(m);  // _mutex->unlock()
    GcLockBufferDestroy(lk);
}

inline void BoostReleaseNx(void* pi) noexcept { BoostRelease(pi); }

// connection_body_base::disconnect() body; `body` is the connection_body.
inline void ConnectionBodyDisconnect(void* body, GcLock* lk) {
    lk->mutex = body;
    lk->buffer = reinterpret_cast<char*>(lk->storage);
    lk->capacity = 10;
    lk->size = 0;
    GcLockGuard guard{lk, 1};
    GB_VCALL(void(void*), body, 0x18)(body);  // _mutex->lock()
    guard.state = 2;
    if (GB_FIELD(std::uint8_t, body, 0x18) != 0) {  // _connected
        GB_FIELD(std::uint8_t, body, 0x18) = 0;
        sub_1400888e0(body, lk);
    }
    guard.state = 0;
    UnlockAndDestroyNx(lk);
}

// boost atomic_conditional_increment(&pi->use_count_): false when it was 0.
inline bool BoostAddRefLock(void* pi) {
    std::int32_t* use = I32At(pi, 8);
    std::int32_t v = *reinterpret_cast<volatile std::int32_t*>(use);
    for (;;) {
        if (v == 0) return false;
        if (__atomic_compare_exchange_n(use, &v, v + 1, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) break;
    }
    return v != 0;
}

// Exception guard: releases the locked shared_ptr if the body throws.
struct BoostReleaseGuard {
    void* pi;
    bool active;
    ~BoostReleaseGuard() {
        if (active) sub_140001a90(pi);
    }
};

// Destructor of the 0xf8-byte element used by 0x1400067c0 / 0x140006940.
inline void Element0f8Destroy(void* e) {
    VecFree(e, 0xa8);
    StrDispose(e, 0x80);
    StrDispose(e, 0x60);
    if (void* cb = GB_FIELD(void*, e, 0x50)) StdSpRelease(cb);
    if (void* cb = GB_FIELD(void*, e, 0x40)) StdSpRelease(cb);
    if (void* cb = GB_FIELD(void*, e, 0x30)) StdSpRelease(cb);
}

}  // namespace

// 0x140006720: _Sp_counted_base::_M_release() for a control block whose
// _M_dispose is the empty 0x140452a10 and whose _M_destroy is the default
// 0x140452ce0 (operator delete(this, 0x18)); both are devirtualized.
void SpCountedRelease_140006720(void* cb) {
    std::uint64_t* both = &GB_FIELD(std::uint64_t, cb, 8);
    if (__atomic_load_n(both, __ATOMIC_RELAXED) == 0x100000001ull) {
        *both = 0;
        auto dispose = GB_VCALL(void(void*), cb, 0x10);
        if (dispose != GB_FNP(void(void*), 0x140452a10)) dispose(cb);
        auto destroy = GB_VCALL(void(void*), cb, 0x18);
        if (destroy == GB_FNP(void(void*), 0x140452ce0)) {
            sub_140af1ff0(cb, 0x18);
        } else {
            destroy(cb);
        }
    } else if (__atomic_sub_fetch(I32At(cb, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(cb);
    }
}

// 0x1400067c0: destructor of the 0xf8-byte element (vector +0xa8, strings
// +0x80/+0x60, std::shared_ptr control blocks +0x50/+0x40/+0x30).
void Element0f8_Destroy(void* self) { Element0f8Destroy(self); }

// 0x140006940: destructor of a container object:
//   +0x170 vector, +0x148 std::map (node 0x378), +0x120 vector,
//   +0xf0 std::list (node 0x30), +0xd0 std::list<string> (node 0x38),
//   +0x68 vector<Element0f8>, +0x48 string, +0x00 std::list (node 0x18).
void Container_140006940_Destroy(void* self) {
    VecFree(self, 0x170);

    char* node = GB_FIELD(char*, self, 0x150);  // map root
    while (node != nullptr) {
        char* cur = node;
        sub_14008c1b0(GB_FIELD(void*, node, 0x18));
        node = GB_FIELD(char*, node, 0x10);
        VecFree(cur, 0x2c0);
        VecFree(cur, 0x268);
        VecFree(cur, 0x210);
        StrDispose(cur, 0x80);
        StrDispose(cur, 0x60);
        sub_140af1ff0(cur, 0x378);
    }

    VecFree(self, 0x120);

    {
        char* const head = At(self, 0xf0);
        char* n = GB_FIELD(char*, self, 0xf0);
        while (n != head) {
            char* cur = n;
            n = GB_FIELD(char*, n, 0);
            sub_140af1ff0(cur, 0x30);
        }
    }
    {
        char* const head = At(self, 0xd0);
        char* n = GB_FIELD(char*, self, 0xd0);
        while (head != n) {
            char* cur = n;
            n = GB_FIELD(char*, n, 0);
            StrDispose(cur, 0x18);
            sub_140af1ff0(cur, 0x38);
        }
    }

    char* const end = GB_FIELD(char*, self, 0x70);
    char* it = GB_FIELD(char*, self, 0x68);
    if (end != it) {
        do {
            Element0f8Destroy(it);
            it += 0xf8;
        } while (end != it);
        it = GB_FIELD(char*, self, 0x68);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(GB_FIELD(char*, self, 0x78) - it));

    StrDispose(self, 0x48);

    char* n = GB_FIELD(char*, self, 0);
    while (n != self) {
        char* cur = n;
        n = GB_FIELD(char*, n, 0);
        sub_140af1ff0(cur, 0x18);
    }
}

// 0x140006cb0: boost::signals2::detail::connection_body_base::disconnect()
void ConnectionBodyBase_Disconnect(void* body) {
    GcLock lk;
    ConnectionBodyDisconnect(body, &lk);
}

// 0x140006e40: boost::signals2::connection::disconnect() const
//   self+0 = weak_ptr<connection_body_base>::px, self+8 = pi
void Connection_Disconnect(void** self) {
    void* pi = self[1];
    if (pi == nullptr) return;
    if (!BoostAddRefLock(pi)) return;
    void* body = self[0];
    if (body == nullptr) {
        sub_140001a90(pi);
        return;
    }
    {
        BoostReleaseGuard rg{pi, true};
        GcLock lk;
        ConnectionBodyDisconnect(body, &lk);
        rg.active = false;
    }
    BoostReleaseNx(pi);
}

// 0x140007050: boost::signals2::scoped_connection::~scoped_connection()
// (disconnect(), then ~weak_ptr).  noexcept: the original terminates when
// anything throws (landing pad ends in 0x140b9a510).
void ScopedConnection_Destroy(void** self) noexcept {
    void* pi = self[1];
    if (pi == nullptr) return;
    if (BoostAddRefLock(pi)) {
        void* body = self[0];
        if (body == nullptr) {
            sub_140001a90(pi);
        } else {
            {
                BoostReleaseGuard rg{pi, true};
                GcLock lk;
                ConnectionBodyDisconnect(body, &lk);
                rg.active = false;
            }
            BoostRelease(pi);
        }
    }
    void* wpi = self[1];
    if (wpi != nullptr) BoostWeakRelease(wpi);
}

// 0x1400072b0: Proton VariantList::VariantList(Variant v0, Variant v1, Variant v2)
// 8 Variants of 0x48 bytes: +0 type, +8 m_pVoid, +0x10 m_var[16],
// +0x20 std::string, +0x40 m_pSig_onChanged.  Each copy is Variant::operator=
// (calls the change signal when one is attached).
namespace {
struct VariantListCtorGuard {
    char* self;
    bool active;
    ~VariantListCtorGuard() {
        if (!active) return;
        char* p = self + 0x1f8;
        char* const stop = self - 0x48;
        do {
            char* cur = p;
            p -= 0x48;
            sub_140622750(cur);
        } while (p != stop);
    }
};

inline void VariantAssign(char* dst, const char* src) {
    GB_FIELD(std::int32_t, dst, 0) = GB_FIELD(const std::int32_t, src, 0);
    GB_FIELD(std::uint64_t, dst, 8) = GB_FIELD(const std::uint64_t, src, 8);
    GB_FIELD(std::uint64_t, dst, 0x10) = GB_FIELD(const std::uint64_t, src, 0x10);
    GB_FIELD(std::uint64_t, dst, 0x18) = GB_FIELD(const std::uint64_t, src, 0x18);
    sub_140ad2440(dst + 0x20, src + 0x20);
    void* sig = GB_FIELD(void*, dst, 0x40);
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 8), dst);
}
}  // namespace

void VariantList_Construct3(char* self, const char* v0, const char* v1, const char* v2) {
    for (int i = 0; i < 8; ++i) {
        char* e = self + i * 0x48;
        GB_FIELD(char*, e, 0x20) = e + 0x30;
        GB_FIELD(std::uint64_t, e, 0x28) = 0;
        GB_FIELD(std::uint8_t, e, 0x30) = 0;
        GB_FIELD(std::int32_t, e, 0) = 0;
        GB_FIELD(std::uint64_t, e, 0x40) = 0;
    }
    VariantListCtorGuard guard{self, true};
    VariantAssign(self, v0);
    VariantAssign(self + 0x48, v1);
    VariantAssign(self + 0x90, v2);
    guard.active = false;
}

}  // namespace gt::ui

GB_HOOK(0x140006720, gt::ui::SpCountedRelease_140006720)
GB_HOOK(0x1400067c0, gt::ui::Element0f8_Destroy)
GB_HOOK(0x140006940, gt::ui::Container_140006940_Destroy)
GB_HOOK(0x140006cb0, gt::ui::ConnectionBodyBase_Disconnect)
GB_HOOK(0x140006e40, gt::ui::Connection_Disconnect)
GB_HOOK(0x140007050, gt::ui::ScopedConnection_Destroy)
GB_HOOK(0x1400072b0, gt::ui::VariantList_Construct3)

// ------------------------------------------------------------------------
// 0x140007540 .. 0x140008e18
// ------------------------------------------------------------------------

extern "C" {
void sub_140ae6750(void* node);                        // std::__detail::_List_node_base::_M_unhook
void sub_1405f0550(void* entity);                      // Entity::~Entity (0xf8-byte object)
void sub_1400aaf90(void* slot, void* other);           // boost::function assignment (slot construction)
void sub_14008a020(void* slot, void* sig, void* out);  // signal connect
void sub_140001ae0(void* p);
void sub_140003e80(void* p);
void sub_140078310(void* p);
void sub_1402d2350(void* self);
void sub_1403c5240(void* self);
void sub_1403c2da0(void* self);
void sub_1402fa4f0(void* self);
void sub_140003fa0(void* p);
void sub_140006e40(void* conn);  // connection::disconnect()
void sub_1400057b0(void* p);
void sub_14008b530(void* p);
void sub_1400111d0(void* app);  // App::App()
void* sub_140008d50();          // GetApp()
}

namespace gt::ui {

namespace {

inline void ReleaseNx(void* pi) noexcept { sub_140001a90(pi); }

// unique_ptr<Entity>: ~Entity + operator delete(p, 0xf8)
inline void EntityDelete(void* e) {
    sub_1405f0550(e);
    sub_140af1ff0(e, 0xf8);
}
inline void EntityPtrDelete(void* base, std::size_t off) {
    void* e = GB_FIELD(void*, base, off);
    if (e != nullptr) EntityDelete(e);
}

// vector of 16-byte elements whose first qword is an owning Entity*.
inline void EntityVecDestroy(void* base, std::size_t off) {
    char* const end = GB_FIELD(char*, base, off + 8);
    char* it = GB_FIELD(char*, base, off);
    if (end != it) {
        do {
            void* e = GB_FIELD(void*, it, 0);
            it += 0x10;
            if (e != nullptr) EntityDelete(e);
        } while (end != it);
        it = GB_FIELD(char*, base, off);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(GB_FIELD(char*, base, off + 0x10) - it));
}

// Stores an original vtable pointer (VA given relative to the image base),
// then releases the boost pi of that object out of line (sub_140001a90).
inline void VtblAndRelease(void* base, std::size_t vt_off, std::size_t pi_off, std::uint64_t vtbl_rel) {
    void* pi = GB_FIELD(void*, base, pi_off);
    GB_FIELD(void*, base, vt_off) = gb_image_base + vtbl_rel;
    if (pi != nullptr) sub_140001a90(pi);
}
#define GB_VTREL(VA) (static_cast<std::uint64_t>(VA) - GB_IMAGE_BASE)

// boost::function vtable word at *vt (bit 0 = trivially copyable):
// call manager(buf, buf, destroy_functor_tag).
inline void BoostFunctionDestroyNx(std::uint64_t* vt, void* buf) noexcept {
    std::uint64_t v = *vt;
    if (v != 0 && (v & 1) == 0) {
        using Manager = void (*)(void*, void*, int);
        Manager m = *reinterpret_cast<Manager*>(v & ~std::uint64_t{1});
        if (m != nullptr) m(buf, buf, 2);
    }
}

// Reset part of 0x140007540 (no call-site entries: terminates on throw).
inline void HolderResetNx(void** self) noexcept {
    void** px = static_cast<void**>(self[0]);
    if (px != nullptr) {
        char* inner = static_cast<char*>(*px);
        if (inner != nullptr) {
            char* owner = GB_FIELD(char*, inner, 0xd0);
            if (owner != nullptr) {
                char* const head = owner + 0x48;
                char* n = GB_FIELD(char*, owner, 0x48);
                if (head != n) {
                    for (;;) {
                        if (inner == GB_FIELD(char*, n, 0x10)) {
                            GB_FIELD(std::uint64_t, owner, 0x58) -= 1;
                            sub_140ae6750(n);
                            sub_140af1ff0(n, 0x18);
                            break;
                        }
                        n = GB_FIELD(char*, n, 0);
                        if (head == n) break;
                    }
                }
            }
            GB_FIELD(void*, inner, 0xd0) = nullptr;
            sub_1405f0550(inner);
            sub_140af1ff0(inner, 0xf8);
        }
    }
    void* old = self[1];
    self[0] = nullptr;
    self[1] = nullptr;
    if (old != nullptr) sub_140001a90(old);
}

// Landing pads of 0x140007540: state 1 = pad 0x1400077f1 (around the connect
// call), state 2 = pad 0x140007835 (around sub_1400aaf90).
struct Slot7540Guard {
    std::uint64_t* q;  // q[0] = original rsp+0x20
    void* cb;
    int state;
    ~Slot7540Guard() {
        if (state == 2) {
            BoostFunctionDestroyNx(&q[0], &q[1]);
            if (cb != nullptr) {
                sub_140001a90(cb);
                sub_140001a90(cb);
            }
            BoostFunctionDestroyNx(&q[7], &q[8]);
            sub_140078310(&q[4]);
        } else if (state == 1) {
            sub_140003e80(&q[4]);
        } else {
            return;
        }
        if (cb != nullptr) {
            sub_140001a90(cb);
            sub_140001a90(cb);
        }
    }
};

inline void AddRef(void* cb) { __atomic_add_fetch(I32At(cb, 8), 1, __ATOMIC_SEQ_CST); }
inline void SlotTailNx(std::uint64_t* q, void* cb) noexcept {
    if (q[1] != 0) sub_140001ae0(reinterpret_cast<void*>(q[1]));
    sub_140003e80(&q[4]);
    if (cb != nullptr) {
        sub_140001a90(cb);
        sub_140001a90(cb);
    }
}
inline void ReleaseTimesNx(void* cb, int n) noexcept {
    for (int i = 0; i < n; ++i) sub_140001a90(cb);
}

}  // namespace

// 0x140007540: self = boost::shared_ptr<Holder> (+0 px, +8 pi), Holder = {Entity*}.
// Destroys the currently held entity, then (if `target` is non-null) creates a
// new holder for it and connects a slot (bound to the holder) to the signal at
// target+0x18.  The add_ref/release runs are the inlined copies of the bound
// shared_ptr in the original and are kept as they are.
void HolderSetAndConnect(void** self, char* target) {
    HolderResetNx(self);
    if (target == nullptr) return;

    void** holder = static_cast<void**>(sub_140af2030(8));
    *holder = target;
    void* cb;
    try {
        cb = sub_140af2030(0x18);
    } catch (...) {
        sub_140af1ff0(holder, 8);
        throw;
    }
    void* old = self[1];
    self[0] = holder;
    GB_FIELD(std::uint64_t, cb, 8) = 0x100000001ull;
    GB_FIELD(void*, cb, 0) = GB_GP(void, 0x140ba66c0);  // sp_counted_impl_p<Holder>
    GB_FIELD(void*, cb, 0x10) = holder;
    self[1] = cb;
    if (old != nullptr) {
        ReleaseNx(old);
        cb = self[1];
        holder = static_cast<void**>(self[0]);
    }

    alignas(16) std::uint64_t q[12];  // original rsp+0x20 .. rsp+0x80
    Slot7540Guard guard{q, nullptr, 0};
    if (cb == nullptr) {
        q[1] = reinterpret_cast<std::uint64_t>(holder);
        q[4] = 0;
        q[5] = 0;
        q[2] = 0;
        q[0] = reinterpret_cast<std::uint64_t>(GB_GP(void, 0x140ba6700));
        q[6] = 0;
        q[7] = 0;
        guard.state = 2;
        sub_1400aaf90(&q[0], &q[7]);
        guard.state = 0;
        BoostFunctionDestroyNx(&q[0], &q[1]);
    } else {
        guard.cb = cb;
        AddRef(cb);
        AddRef(cb);
        q[4] = 0;
        q[5] = 0;
        q[6] = 0;
        q[7] = 0;
        AddRef(cb);
        AddRef(cb);
        AddRef(cb);
        q[0] = 0;
        AddRef(cb);
        AddRef(cb);
        AddRef(cb);
        AddRef(cb);
        q[1] = reinterpret_cast<std::uint64_t>(holder);
        q[2] = reinterpret_cast<std::uint64_t>(cb);
        AddRef(cb);
        ReleaseTimesNx(cb, 3);
        q[0] = reinterpret_cast<std::uint64_t>(GB_GP(void, 0x140ba6700));
        ReleaseTimesNx(cb, 2);
        guard.state = 2;
        sub_1400aaf90(&q[0], &q[7]);
        guard.state = 0;
        BoostFunctionDestroyNx(&q[0], &q[1]);
        ReleaseTimesNx(cb, 2);
    }
    guard.state = 1;
    sub_14008a020(&q[0], GB_FIELD(void*, target, 0x18), &q[4]);
    guard.state = 0;
    SlotTailNx(q, cb);
}

// 0x1400078d0: destructor (noexcept: empty call-site table in the original).
void Component78d0_Destroy(char* self) noexcept {
    sub_1402d2350(self);
    sub_140006e40(self + 0x478);
    if (void* pi = GB_FIELD(void*, self, 0x480)) BoostWeakRelease(pi);
    EntityPtrDelete(self, 0x268);
    EntityPtrDelete(self, 0x260);
    FunctionDestroy(self, 0x238);
    FunctionDestroy(self, 0x218);
    FunctionDestroy(self, 0x1f8);
    FunctionDestroy(self, 0x1d8);
    FunctionDestroy(self, 0x1b8);
    FunctionDestroy(self, 0x198);
    FunctionDestroy(self, 0x178);
    FunctionDestroy(self, 0x158);
    FunctionDestroy(self, 0x138);
    {
        void* pi = GB_FIELD(void*, self, 0x130);
        GB_FIELD(void*, self, 0x120) = GB_GP(void, 0x140ba6698);
        if (pi != nullptr) BoostRelease(pi);
    }
    VtblAndRelease(self, 0x108, 0x118, GB_VTREL(0x140ba6670));
    FunctionDestroy(self, 0xe8);
    VtblAndRelease(self, 0xd0, 0xe0, GB_VTREL(0x140ba6670));
    VtblAndRelease(self, 0xb8, 0xc8, GB_VTREL(0x140ba6648));
    VtblAndRelease(self, 0xa0, 0xb0, GB_VTREL(0x140ba6620));
    VtblAndRelease(self, 0x88, 0x98, GB_VTREL(0x140ba6620));
    VtblAndRelease(self, 0x70, 0x80, GB_VTREL(0x140ba6620));
    FunctionDestroy(self, 0x50);
    FunctionDestroy(self, 0x30);
    FunctionDestroy(self, 0x10);
    if (void* pi = GB_FIELD(void*, self, 8)) sub_140001a90(pi);
}

// 0x140007c30: destructor (noexcept).  +0x80 owns a 0x3c0-byte object.
void Component7c30_Destroy(char* self) noexcept {
    sub_1403c5240(self);
    sub_140006e40(self + 0xe8);
    if (void* pi = GB_FIELD(void*, self, 0xf0)) BoostWeakRelease(pi);
    StrDispose(self, 0xc8);
    EntityVecDestroy(self, 0xb0);
    EntityPtrDelete(self, 0x88);
    char* o = GB_FIELD(char*, self, 0x80);
    if (o != nullptr) {
        sub_1403c2da0(o);
        sub_140006e40(o + 0x3a8);
        if (void* pi = GB_FIELD(void*, o, 0x3b0)) BoostWeakRelease(pi);
        EntityPtrDelete(o, 0x3a0);
        char* const end = GB_FIELD(char*, o, 0x390);
        char* it = GB_FIELD(char*, o, 0x388);
        if (end != it) {
            do {
                StrDispose(it, 0x20);
                StrDispose(it, 0);
                it += 0x70;
            } while (end != it);
            it = GB_FIELD(char*, o, 0x388);
        }
        if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(GB_FIELD(char*, o, 0x398) - it));
        StrDispose(o, 0x368);
        StrDispose(o, 0x348);
        sub_140003fa0(o + 0x278);
        StrDispose(o, 0x148);
        StrDispose(o, 0x128);
        sub_140003fa0(o + 0x60);
        FunctionDestroy(o, 0x40);
        FunctionDestroy(o, 0x20);
        FunctionDestroy(o, 0);
        sub_140af1ff0(o, 0x3c0);
    }
    FunctionDestroy(self, 0x60);
    FunctionDestroy(self, 0x40);
    FunctionDestroy(self, 0x20);
    FunctionDestroy(self, 0);
}

// 0x140007fa0: destructor (noexcept).  +0xc8 is a std::deque of 16-byte
// elements (first qword an owning Entity*), 0x200-byte nodes:
// +0xc8 map, +0xd0 map size, start {+0xd8 cur, +0xe0 first, +0xe8 last,
// +0xf0 node}, finish {+0xf8 cur, +0x100 first, +0x108 last, +0x110 node}.
namespace {
inline void EntityRangeDestroy(char* p, char* end) {
    while (end != p) {
        void* e = GB_FIELD(void*, p, 0);
        p += 0x10;
        if (e != nullptr) EntityDelete(e);
    }
}
}  // namespace

void Component7fa0_Destroy(char* self) noexcept {
    sub_1402fa4f0(self);
    sub_140006e40(self + 0x248);
    if (void* pi = GB_FIELD(void*, self, 0x250)) BoostWeakRelease(pi);
    StrDispose(self, 0x228);
    StrDispose(self, 0x170);
    EntityPtrDelete(self, 0x128);
    EntityPtrDelete(self, 0x120);
    EntityPtrDelete(self, 0x118);

    char* const fin_cur = GB_FIELD(char*, self, 0xf8);
    char** const fin_node = GB_FIELD(char**, self, 0x110);
    char* const fin_first = GB_FIELD(char*, self, 0x100);
    char* const st_cur = GB_FIELD(char*, self, 0xd8);
    char* const st_last = GB_FIELD(char*, self, 0xe8);
    char** const st_node = GB_FIELD(char**, self, 0xf0);
    char** node = st_node + 1;
    if (node < fin_node) {
        do {
            char* p = *node;
            EntityRangeDestroy(p, p + 0x200);
            ++node;
        } while (node < fin_node);
        EntityRangeDestroy(st_cur, st_last);
        EntityRangeDestroy(fin_first, fin_cur);
    } else if (fin_node != st_node) {
        EntityRangeDestroy(st_cur, st_last);
        EntityRangeDestroy(fin_first, fin_cur);
    } else {
        EntityRangeDestroy(st_cur, fin_cur);
    }

    char** map = GB_FIELD(char**, self, 0xc8);
    if (map != nullptr) {
        char** const stop = GB_FIELD(char**, self, 0x110) + 1;
        char** n = GB_FIELD(char**, self, 0xf0);
        if (n < stop) {
            do {
                char* blk = *n;
                ++n;
                sub_140af1ff0(blk, 0x200);
            } while (n < stop);
            map = GB_FIELD(char**, self, 0xc8);
        }
        sub_140af1ff0(map, GB_FIELD(std::uint64_t, self, 0xd0) * 8);
    }

    {
        void* pi = GB_FIELD(void*, self, 0xc0);
        GB_FIELD(void*, self, 0xb0) = GB_GP(void, 0x140ba6620);
        if (pi != nullptr) BoostRelease(pi);
    }
    VtblAndRelease(self, 0x98, 0xa8, GB_VTREL(0x140ba6698));
    VtblAndRelease(self, 0x80, 0x90, GB_VTREL(0x140ba6670));
    VtblAndRelease(self, 0x68, 0x78, GB_VTREL(0x140ba6648));
    VtblAndRelease(self, 0x50, 0x60, GB_VTREL(0x140ba6648));
    FunctionDestroy(self, 0x30);
    FunctionDestroy(self, 0x10);
    if (void* pi = GB_FIELD(void*, self, 8)) sub_140001a90(pi);
}

// 0x1400083d0: constructor.  +0 is a boost::shared_ptr created from a null
// pointer (sp_counted_impl_p vtable 0x140ba65d8); the rest is zero-init and
// three short std::strings ("bounce", "ease_in", "SHOP").
namespace {
struct Ctor83d0Guard {
    void** self;
    bool active;
    ~Ctor83d0Guard() {
        if (active && self[1] != nullptr) sub_140001a90(self[1]);
    }
};
inline void Zero16(char* b, std::size_t off) {
    GB_FIELD(std::uint64_t, b, off) = 0;
    GB_FIELD(std::uint64_t, b, off + 8) = 0;
}
}  // namespace

void Component83d0_Construct(char* self) {
    Zero16(self, 0);
    void* cb;
    {
        Ctor83d0Guard g{reinterpret_cast<void**>(self), true};
        try {
            cb = sub_140af2030(0x18);
        } catch (...) {
            throw;  // shared_count(p): checked_delete(nullptr) is a no-op
        }
        g.active = false;
    }
    GB_FIELD(void*, self, 8) = cb;
    GB_FIELD(std::uint64_t, cb, 8) = 0x100000001ull;
    GB_FIELD(void*, cb, 0) = GB_GP(void, 0x140ba65d8);
    GB_FIELD(std::uint64_t, cb, 0x10) = 0;
    for (std::size_t off = 0x10; off <= 0x130; off += 0x20) Zero16(self, off);
    for (std::size_t off = 0x20; off <= 0x120; off += 0x20) Zero16(self, off);
    GB_FIELD(std::uint64_t, self, 0x140) = 0;
    GB_FIELD(std::uint16_t, self, 0x1bc) = 1;
    GB_FIELD(char*, self, 0x218) = self + 0x228;
    GB_FIELD(char*, self, 0x238) = self + 0x248;
    GB_FIELD(std::uint64_t, self, 0x258) = 0x1f4000003e8ull;
    Zero16(self, 0x150);
    Zero16(self, 0x180);
    Zero16(self, 0x190);
    Zero16(self, 0x1a0);
    Zero16(self, 0x1c8);
    Zero16(self, 0x1e8);
    Zero16(self, 0x1f8);
    GB_FIELD(std::uint64_t, self, 0x148) = 0;
    GB_FIELD(std::uint64_t, self, 0x160) = 0;
    GB_FIELD(std::uint64_t, self, 0x168) = 0;
    GB_FIELD(std::uint64_t, self, 0x170) = 0;
    GB_FIELD(std::uint64_t, self, 0x178) = 0;
    GB_FIELD(std::uint64_t, self, 0x1b0) = 0;
    GB_FIELD(std::uint32_t, self, 0x1b8) = 0;
    GB_FIELD(std::uint64_t, self, 0x1c0) = 0;
    GB_FIELD(std::uint32_t, self, 0x1d8) = 0xffffffffu;
    GB_FIELD(std::uint64_t, self, 0x1e0) = 0;
    GB_FIELD(std::uint64_t, self, 0x208) = 0;
    GB_FIELD(std::uint16_t, self, 0x210) = 0;
    __builtin_memcpy(self + 0x228, "bounce", 7);
    GB_FIELD(std::uint64_t, self, 0x220) = 6;
    __builtin_memcpy(self + 0x248, "ease_in", 8);
    GB_FIELD(std::uint64_t, self, 0x240) = 7;
    GB_FIELD(std::uint64_t, self, 0x260) = 0;
    GB_FIELD(std::uint8_t, self, 0x268) = 0;
    GB_FIELD(char*, self, 0x2d0) = self + 0x2e0;
    GB_FIELD(char*, self, 0x2f0) = self + 0x300;
    GB_FIELD(char*, self, 0x328) = self + 0x338;
    GB_FIELD(char*, self, 0x348) = self + 0x358;
    Zero16(self, 0x26c);
    Zero16(self, 0x27c);
    Zero16(self, 0x2b0);
    Zero16(self, 0x2c0);
    Zero16(self, 0x310);
    Zero16(self, 0x390);
    Zero16(self, 0x3a0);
    Zero16(self, 0x3b0);
    GB_FIELD(std::uint32_t, self, 0x28c) = 0;
    GB_FIELD(std::uint8_t, self, 0x290) = 0;
    GB_FIELD(std::uint64_t, self, 0x298) = 0;
    GB_FIELD(std::uint64_t, self, 0x2a0) = 0;
    GB_FIELD(std::uint32_t, self, 0x2a8) = 501;
    GB_FIELD(std::uint8_t, self, 0x2e0) = 0;
    GB_FIELD(std::uint64_t, self, 0x2d8) = 0;
    GB_FIELD(std::uint8_t, self, 0x300) = 0;
    GB_FIELD(std::uint64_t, self, 0x2f8) = 0;
    GB_FIELD(std::uint64_t, self, 0x320) = 0;
    GB_FIELD(std::uint8_t, self, 0x338) = 0;
    GB_FIELD(std::uint64_t, self, 0x330) = 0;
    GB_FIELD(std::uint8_t, self, 0x358) = 0;
    GB_FIELD(std::uint64_t, self, 0x350) = 0;
    GB_FIELD(char*, self, 0x368) = self + 0x378;
    __builtin_memcpy(self + 0x378, "SHOP", 5);
    GB_FIELD(std::uint64_t, self, 0x370) = 4;
    GB_FIELD(std::uint16_t, self, 0x388) = 0;
    GB_FIELD(std::uint8_t, self, 0x3c0) = 0;
    GB_FIELD(std::uint32_t, self, 0x3c4) = 0;
    Zero16(self, 0x3c8);
}

// 0x1400087d0: destructor (noexcept) of the object built by 0x1400083d0.
void Component83d0_Destroy(char* self) noexcept {
    sub_140006e40(self + 0x3c8);
    if (void* pi = GB_FIELD(void*, self, 0x3d0)) BoostWeakRelease(pi);
    {
        char* const end = GB_FIELD(char*, self, 0x3b0);
        char* it = GB_FIELD(char*, self, 0x3a8);
        if (end != it) {
            do {
                StrDispose(it, 0x48);
                StrDispose(it, 0x28);
                StrDispose(it, 0x08);
                it += 0x70;
            } while (end != it);
            it = GB_FIELD(char*, self, 0x3a8);
        }
        if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(GB_FIELD(char*, self, 0x3b8) - it));
    }
    {
        char* const end = GB_FIELD(char*, self, 0x398);
        char* it = GB_FIELD(char*, self, 0x390);
        if (end != it) {
            do {
                StrDispose(it, 0x20);
                StrDispose(it, 0);
                it += 0x48;
            } while (end != it);
            it = GB_FIELD(char*, self, 0x390);
        }
        if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(GB_FIELD(char*, self, 0x3a0) - it));
    }
    StrDispose(self, 0x368);
    StrDispose(self, 0x348);
    StrDispose(self, 0x328);
    {
        char* const end = GB_FIELD(char*, self, 0x318);
        char* it = GB_FIELD(char*, self, 0x310);
        if (end != it) {
            do {
                StrDispose(it, 0x98);
                StrDispose(it, 0x60);
                StrDispose(it, 0x40);
                StrDispose(it, 0x20);
                StrDispose(it, 0);
                it += 0xc0;
            } while (end != it);
            it = GB_FIELD(char*, self, 0x310);
        }
        if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(GB_FIELD(char*, self, 0x320) - it));
    }
    StrDispose(self, 0x2f0);
    StrDispose(self, 0x2d0);
    StrDispose(self, 0x238);
    StrDispose(self, 0x218);
    if (void* p = GB_FIELD(void*, self, 0x208)) sub_1400057b0(p);
    EntityVecDestroy(self, 0x1e8);
    if (void* p = GB_FIELD(void*, self, 0x1d0)) sub_1400057b0(p);
    if (void* p = GB_FIELD(void*, self, 0x1c0)) {
        sub_14008b530(p);
        sub_140af1ff0(p, 0x1c0);
    }
    EntityPtrDelete(self, 0x178);
    EntityPtrDelete(self, 0x170);
    for (std::size_t off = 0x150;; off -= 0x20) {
        FunctionDestroy(self, off);
        if (off == 0x10) break;
    }
    if (void* pi = GB_FIELD(void*, self, 8)) sub_140001a90(pi);
}

// 0x140008d50: GetApp() - lazily creates the 0x115f0-byte App singleton
// stored at 0x140dec030.
namespace {
struct AppNewGuard {
    void* p;
    bool active;
    ~AppNewGuard() {
        if (active) sub_140af1ff0(p, 0x115f0);
    }
};
}  // namespace

void* GetApp() {
    void* app = GB_G(void*, 0x140dec030);
    if (app != nullptr) return app;
    app = sub_140af2030(0x115f0);
    {
        AppNewGuard g{app, true};
        sub_1400111d0(app);
        g.active = false;
    }
    GB_G(void*, 0x140dec030) = app;
    return app;
}

// 0x140008db0: true when the object has a non-empty pointer at +0x1f8 and
// (tick - start(+0x478)) >= interval(+0x484), unsigned.  The tick is App
// +0x1cc when App+0x1e4 is set, else App+0x1d4.
bool IntervalElapsed(char* self) {
    void** p = GB_FIELD(void**, self, 0x1f8);
    if (p == nullptr || *p == nullptr) return false;
    char* app = static_cast<char*>(sub_140008d50());
    char* app2 = static_cast<char*>(sub_140008d50());
    std::uint32_t tick;
    if (GB_FIELD(std::uint8_t, app2, 0x1e4) != 0) {
        tick = GB_FIELD(std::uint32_t, app, 0x1cc);
    } else {
        tick = GB_FIELD(std::uint32_t, app, 0x1d4);
    }
    return tick - GB_FIELD(std::uint32_t, self, 0x478) >= GB_FIELD(std::uint32_t, self, 0x484);
}

}  // namespace gt::ui

GB_HOOK(0x140007540, gt::ui::HolderSetAndConnect)
GB_HOOK(0x1400078d0, gt::ui::Component78d0_Destroy)
GB_HOOK(0x140007c30, gt::ui::Component7c30_Destroy)
GB_HOOK(0x140007fa0, gt::ui::Component7fa0_Destroy)
GB_HOOK(0x1400083d0, gt::ui::Component83d0_Construct)
GB_HOOK(0x1400087d0, gt::ui::Component83d0_Destroy)
GB_HOOK(0x140008d50, gt::ui::GetApp)
GB_HOOK(0x140008db0, gt::ui::IntervalElapsed)
