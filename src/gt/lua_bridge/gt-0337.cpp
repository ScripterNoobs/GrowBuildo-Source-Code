// Batch gt-0337 (work/batches.json index 336): 0x1405355b0 .. 0x14053fe4a.
//
//   0x140538c10  client Lua connection failure: records the failure text,
//                stores the "prerequisite failed" reason once per readiness
//                generation, aborts the pending Lua session/delivery, logs
//                "Client Lua connection: %s" and disconnects with the
//                "Required game scripts could not be activated..." message.
//   0x140539a10  atexit destructor of a static object reached through the
//                pointer at 0x140d04ac0: string at +0x120, a
//                boost::signals2 scoped connection (weak_ptr +0xf0/+0xf8,
//                disconnected under a garbage_collecting_lock) and the
//                std::map whose root is at +0xd0 (node size 0x38).
//
// Deferred (see manifest): 0x1405355b0, 0x140539c80, 0x14053d730 (self-test
// fixture bodies), 0x140539010 (catches const std::exception&).
//
// Translated from rebuild-asm/text/chunks/1405355b0.asm (lines 2710-2920 and
// 3421-3566) and out/cache/text.dis; Hex-Rays used as a hint only (it
// rendered 0x140539a10's object as absolute globals and dropped call args).
//
// App fields used by 0x140538c10 (opaque, by offset):
//   +0x1c8 ptr, +0x890 ptr->ptr session, +0x8a8 ptr, +0x8d8 u64 generation,
//   +0x8e0 u8, +0x8e8 u8 reason stored, +0x910 std::string reason,
//   +0x938 u64 current generation, +0x950 std::string last failure,
//   +0xa28 i32 state, +0xf40 ptr/oword, +0xf50 i32, +0xf58 u64,
//   +0x1030 object, +0x11bc u8, +0x3178 u16, +0x317a u8, +0x3230 i32,
//   +0x32a6 u8
//   session s: +0x22a u8, +0x22c u8 busy, +0x22d u8 deferred, +0xd0 ptr->ptr
//   delivery d: +0x92 u8 busy, +0x93 u8 deferred
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_336_types.hpp"

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                             // operator delete(void*, size_t)
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                               // string::_M_dispose
void sub_1400883a0(void* str, const char* src, std::uint64_t len);          // string::_M_construct<true>
void sub_140088440(void* str, const char* begin, const char* end, int tag); // string::_M_construct(it, it)
void sub_140075c40(void* str, const char* s, void* alloc);                  // string(const char*, const allocator&)
void sub_140ad2440(void* dst, const void* src);                             // string::_M_assign
void sub_140001a90(void* counted);                                           // sp_counted_base::release
void sub_1400014a0();                                                        // sp_counted_base::destroy (default)
void sub_140001bd0(void* gc_lock);                                           // ~garbage_collecting_lock
void sub_140b6df20(void* gc_lock);                                           // auto_buffer teardown

// original code
std::uint64_t sub_1405c0d60(const char* fmt, ...);
void sub_1406e4110(void* session, int flag);
void sub_14071df70(void* delivery);
void sub_140677da0(void* p);
void sub_14012ad30(void* app, void* message);
void sub_1405bc1b0(void* p);
void sub_140757530(void* p);
void sub_140089660(void* p);
void sub_1400888e0(void* body, void* gc_lock);
void sub_140534560(void* node);
}

namespace gt::lua_bridge {

namespace {

using b336::GcLock;
using b336::RawString;
using b336::SpCountedBase;

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

struct StrGuard {
    RawString* s;
    ~StrGuard() { sub_140acf650(s); }
};

using VFn = void (*)(void*);
inline VFn VSlot(void* obj, std::uintptr_t off) {
    return *reinterpret_cast<VFn*>(reinterpret_cast<char*>(*static_cast<void**>(obj)) + off);
}

}  // namespace

// 0x140538c10
void LuaConnectionFailed(void* app, const char* text, std::uint64_t text_len) {
    RawString reason;
    char alloc_tag;
    if (text_len != 0) {
        reason.ptr = reason.buf;
        sub_1400883a0(&reason, text, text_len);
    } else {
        sub_140075c40(&reason, GB_GP(const char, 0x140c7a104), &alloc_tag);  // "Lua synchronization failed"
    }
    StrGuard g_reason{&reason};

    if (F<std::uint8_t>(app, 0x8e0) != 0 &&
        F<std::uint64_t>(app, 0x938) == F<std::uint64_t>(app, 0x8d8) &&
        F<std::uint8_t>(app, 0x8e8) == 0) {
        std::uint64_t n = reason.len;
        F<std::uint8_t>(app, 0x8e8) = 1;
        RawString tmp;
        if (n != 0) {
            tmp.ptr = tmp.buf;
            if (n > 0x200) n = 0x200;
            sub_140088440(&tmp, reason.ptr, reason.ptr + n, 0);
        } else {
            sub_140075c40(&tmp, GB_GP(const char, 0x140c7a120), &alloc_tag);  // "connection prerequisite failed"
        }
        // inlined std::string move assignment into app+0x910
        RawString* dst = &F<RawString>(app, 0x910);
        char* local = reinterpret_cast<char*>(app) + 0x920;
        char* cur = dst->ptr;
        char* rcx;
        if (tmp.ptr == tmp.buf) {
            std::uint64_t len = tmp.len;
            if (len != 0) {
                if (len == 1)
                    *cur = tmp.buf[0];
                else
                    std::memcpy(cur, tmp.buf, len);
                len = tmp.len;
                cur = dst->ptr;
            }
            cur[len] = 0;
            rcx = tmp.ptr;
            dst->len = len;
        } else if (cur == local) {
            dst->ptr = tmp.ptr;
            dst->len = tmp.len;
            dst->cap = tmp.cap;
            tmp.ptr = tmp.buf;
            rcx = tmp.buf;
        } else {
            std::uint64_t old_cap = dst->cap;
            dst->ptr = tmp.ptr;
            dst->len = tmp.len;
            dst->cap = tmp.cap;
            if (cur != nullptr) {
                tmp.ptr = cur;
                tmp.cap = old_cap;
                rcx = cur;
            } else {
                tmp.ptr = tmp.buf;
                rcx = tmp.buf;
            }
        }
        *rcx = 0;
        if (tmp.ptr != tmp.buf) sub_140af1ff0(tmp.ptr, tmp.cap + 1);
    }

    void** holder = F<void**>(app, 0x890);
    if (holder != nullptr) {
        void* s = *holder;
        F<std::uint8_t>(s, 0x22a) = 1;
        if (F<std::uint8_t>(s, 0x22c) != 0) {
            F<std::uint8_t>(s, 0x22d) = 1;
        } else {
            sub_1406e4110(s, 0);
            void** dh = F<void**>(s, 0xd0);
            if (dh != nullptr) {
                void* d = *dh;
                if (F<std::uint8_t>(d, 0x92) != 0)
                    F<std::uint8_t>(d, 0x93) = 1;
                else
                    sub_14071df70(d);
            }
        }
    }
    if (void* p = F<void*>(app, 0x8a8); p != nullptr) sub_140677da0(p);
    sub_140ad2440(&F<RawString>(app, 0x950), &reason);
    sub_1405c0d60(GB_GP(const char, 0x140c7a13f), reason.ptr);  // "Client Lua connection: %s"

    {
        RawString msg;
        std::uint64_t cap = 100;
        msg.ptr = msg.buf;
        char* p = static_cast<char*>(sub_140ad2550(&msg, &cap, 0));
        msg.ptr = p;
        msg.cap = cap;
        std::memcpy(p,
                    "Required game scripts could not be activated. Reconnect after the "
                    "server configuration is corrected.",
                    100);
        msg.ptr[cap] = 0;
        msg.len = cap;
        StrGuard g_msg{&msg};
        sub_14012ad30(app, &msg);
    }

    if (void* p = F<void*>(app, 0xf40); p != nullptr) sub_1405bc1b0(p);
    F<std::uint8_t>(app, 0x32a6) = 0;
    F<std::int32_t>(app, 0xf50) = 0;
    F<std::uint64_t>(app, 0xf58) = 0;
    F<std::int32_t>(app, 0xa28) = 9;
    F<std::uint64_t>(app, 0xf40) = 0;
    F<std::uint64_t>(app, 0xf48) = 0;
    if (F<std::uint8_t>(app, 0x11bc) != 0) {
        sub_140757530(reinterpret_cast<char*>(app) + 0x1030);
        F<std::int32_t>(app, 0x3230) += 1;
        sub_140089660(F<void*>(app, 0x1c8));
        F<std::uint8_t>(app, 0x317a) = 1;
        F<std::uint16_t>(app, 0x3178) = 0;
    }
}

// 0x140539a10
void StaticObjectAtExit() {
    char* obj = GB_G(char*, 0x140d04ac0);

    // ~std::string at +0x120
    if (F<char*>(obj, 0x120) != obj + 0x130) sub_140af1ff0(F<char*>(obj, 0x120), F<std::uint64_t>(obj, 0x130) + 1);

    // ~scoped_connection: lock the weak_ptr (+0xf0 body, +0xf8 count) and disconnect
    SpCountedBase* pn = F<SpCountedBase*>(obj, 0xf8);
    if (pn != nullptr) {
        bool locked = false;
        std::int32_t c = pn->use_count;
        for (;;) {
            if (c == 0) break;
            if (__atomic_compare_exchange_n(&pn->use_count, &c, c + 1, false, __ATOMIC_SEQ_CST,
                                            __ATOMIC_SEQ_CST)) {
                locked = true;
                break;
            }
        }
        if (locked) {
            void* body = F<void*>(obj, 0xf0);
            if (body != nullptr) {
                struct PnGuard {
                    SpCountedBase* p;
                    bool armed;
                    ~PnGuard() {
                        if (armed) sub_140001a90(p);
                    }
                } g_pn{pn, true};

                GcLock gcl;
                gcl.mutex = body;
                gcl.buffer = gcl.storage;
                gcl.capacity = 10;
                gcl.size = 0;
                {
                    struct BufGuard {
                        GcLock* g;
                        bool armed;
                        ~BufGuard() {
                            if (armed && g->buffer != nullptr) sub_140b6df20(g);
                        }
                    } g_buf{&gcl, true};
                    VSlot(body, 0x18)(body);  // lock
                    g_buf.armed = false;
                }
                if (F<std::uint8_t>(body, 0x18) != 0) {
                    struct LockGuard {
                        GcLock* g;
                        bool armed;
                        ~LockGuard() {
                            if (armed) sub_140001bd0(g);
                        }
                    } g_lock{&gcl, true};
                    F<std::uint8_t>(body, 0x18) = 0;
                    sub_1400888e0(body, &gcl);
                    g_lock.armed = false;
                }
                VSlot(gcl.mutex, 0x20)(gcl.mutex);  // unlock

                // ~auto_buffer<shared_ptr<void>, store_n_objects<10>>
                b336::SharedPtrVoid* buf = gcl.buffer;
                if (buf != nullptr) {
                    if (gcl.size != 0) {
                        b336::SharedPtrVoid* first = buf - 1;
                        b336::SharedPtrVoid* it = buf + (gcl.size - 1);
                        while (first < it) {
                            SpCountedBase* e = it->pn;
                            if (e != nullptr && __atomic_sub_fetch(&e->use_count, 1, __ATOMIC_SEQ_CST) == 0) {
                                VSlot(e, 0x10)(e);  // dispose
                                if (__atomic_sub_fetch(&e->weak_count, 1, __ATOMIC_SEQ_CST) == 0) {
                                    VFn destroy = VSlot(e, 0x18);
                                    if (reinterpret_cast<void*>(destroy) == GB_G(void*, 0x140d05610))
                                        VSlot(e, 0x8)(e);
                                    else
                                        destroy(e);
                                }
                            }
                            --it;
                        }
                        buf = gcl.buffer;
                    }
                    if (gcl.capacity > 10) sub_140af1ff0(buf, gcl.capacity << 4);
                }
                g_pn.armed = false;
            }
            sub_140001a90(pn);
        }
        // ~weak_ptr at +0xf8
        SpCountedBase* w = F<SpCountedBase*>(obj, 0xf8);
        if (w != nullptr && __atomic_sub_fetch(&w->weak_count, 1, __ATOMIC_SEQ_CST) == 0) {
            VFn destroy = VSlot(w, 0x18);
            if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0))
                VSlot(w, 0x8)(w);
            else
                destroy(w);
        }
    }

    // inlined std::_Rb_tree::_M_erase on the root at +0xd0
    char* node = F<char*>(obj, 0xd0);
    while (node != nullptr) {
        sub_140534560(F<void*>(node, 0x18));
        char* next = F<char*>(node, 0x10);
        sub_140af1ff0(node, 0x38);
        node = next;
    }
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140538c10, gt::lua_bridge::LuaConnectionFailed)
GB_HOOK(0x140539a10, gt::lua_bridge::StaticObjectAtExit)
