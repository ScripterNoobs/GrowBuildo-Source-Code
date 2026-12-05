// Batch gt-0274 (work/batches.json index 273), part B: reconnect / ENet
// harness helpers.
//
//  * 0x1403eedd0  "order_" lookup driver: builds 8 std::function objects
//                 (managers from the table at 0x140c43860) and sends
//                 "action|chaching<CR><LF><order>" through them.
//  * 0x1403ef3e0  invoker forwarding the stored owner to 0x1403eedd0.
//  * 0x1403efa00  invoker: boost::signals2 connection disconnect + reconnect
//                 bookkeeping ("Native OnReconnect: pending%u IAP%u world%u ...").
//
// Translated from the objdump listing (out/cache/text.dis).
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace std {
[[noreturn]] void __throw_length_error(const char*) __asm__("sub_140b99a30");
}

#include <string>
#include <utility>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);            // std::__throw_out_of_range_fmt
std::uint64_t sub_140a3ad40(const void* str, char c, std::uint64_t pos);  // string::find(char, pos)
void sub_140088440(void* str, const char* b, const char* e, int);  // string::_M_construct<const char*>
void sub_140ad2440(void* dst, const void* src);                   // string::_M_assign
void sub_140085a30(void* out, const char* l, const void* r);      // operator+(const char*, const string&)
std::uint64_t sub_140305160(const char* fmt, ...);                // self-test logger
std::uint64_t sub_1403eedd0(void* owner);
void sub_1403e7c40(void* functor);
void sub_14018e420(void* p);
void sub_1400888e0(void* body, void* gc_lock);                    // connection_body::dec_slot_refcount
void sub_140001a90(void* counted);                                // sp_counted_base::release
void sub_140001bd0(void* gc_lock);                                // ~garbage_collecting_lock
void sub_140b6df20(void* gc_lock);                                // ~auto_buffer
}

namespace gt::ui {

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

template <class T>
inline T& F(void* base, i64 off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

using Manager = u64 (*)(void* dst, void* src, int op);

struct Fn {
    void* storage[2];
    Manager mgr;
    void* inv;
    ~Fn() {
        if (mgr != nullptr) mgr(this, this, 3);
    }
};
static_assert(sizeof(Fn) == 0x20);

template <class R, class... A>
inline R Invoke(Fn& f, A*... a) {
    if (f.mgr == nullptr) sub_140b99cb0();
    return reinterpret_cast<R (*)(Fn*, A*...)>(f.inv)(&f, a...);
}

// std::string living in raw storage filled by an original constructor.
struct RawStr {
    alignas(8) unsigned char b[32];
    bool live = false;
    std::string& s() { return *reinterpret_cast<std::string*>(b); }
    ~RawStr() {
        if (live) s().~basic_string();
    }
};

// boost::detail::sp_counted_base::release() (inlined form).
inline void SpRelease(char* pn, bool via_refptr) {
    if (__atomic_sub_fetch(reinterpret_cast<i32*>(pn + 8), 1, __ATOMIC_SEQ_CST) != 0) return;
    char* vt = F<char*>(pn, 0);
    F<void (*)(void*)>(vt, 0x10)(pn);  // dispose()
    if (__atomic_sub_fetch(reinterpret_cast<i32*>(pn + 0xc), 1, __ATOMIC_SEQ_CST) != 0) return;
    vt = F<char*>(pn, 0);
    auto destroy = F<void (*)(void*)>(vt, 0x18);
    bool is_default = via_refptr ? reinterpret_cast<void*>(destroy) == GB_G(void*, 0x140d05610)
                                 : GB_RUNTIME_TO_VA(reinterpret_cast<void*>(destroy)) == 0x1400014a0;
    if (is_default)
        F<void (*)(void*)>(vt, 0x8)(pn);  // delete this
    else
        destroy(pn);
}

}  // namespace

// 0x1403eedd0: order lookup driver.
void OrderDriver(char* a1) {
    const Manager* T = GB_GP(const Manager, 0x140c43860);
    char* sub = a1 + 0xd5a8;
    Fn f[8]{
        {{nullptr, nullptr}, nullptr, nullptr},            // 0x80
        {{nullptr, nullptr}, nullptr, nullptr},            // 0xa0
        {{a1, sub}, T[4], GB_GP(char, 0x1403f0810)},       // 0xc0
        {{sub, nullptr}, T[0], GB_GP(char, 0x1403e7b80)},  // 0xe0
        {{sub, nullptr}, T[5], GB_GP(char, 0x1403e8c10)},  // 0x100
        {{a1, nullptr}, T[2], GB_GP(char, 0x1403e7c40)},   // 0x120
        {{sub, nullptr}, T[1], GB_GP(char, 0x1403e8600)},  // 0x140
        {{a1, nullptr}, T[3], GB_GP(char, 0x1403e8b60)},   // 0x160
    };
    if (F<u8>(a1, 0x10ea6) == 0) return;
    sub_1403e7c40(&f[5]);
    std::string s20;
    Invoke<void>(f[3]);
    bool found = false;
    {
        std::string s40;
        void* r;
        for (;;) {
            r = Invoke<void*>(f[6], &s40);
            if (r == nullptr) break;
            u64 len = s40.size();
            if (len != 0) {
                u64 n = len <= 6 ? len : 6;
                i32 c = std::memcmp(s40.data(), GB_GP(const char, 0x140c42094), n);  // "order_"
                if ((static_cast<u32>(n - 6) | static_cast<u32>(c)) == 0) {
                    found = true;
                    break;
                }
            }
        }
        if (found) {
            u64 pos = sub_140a3ad40(&s40, '_', 6);
            u64 cnt = pos == ~u64{0} ? ~u64{0} : pos - 6;
            u64 size = s40.size();
            if (size <= 5)  // "%s: __pos (which is %zu) > this->size() (which is %zu)", "basic_string::substr"
                sub_140b99ad0(GB_GP(const char, 0x140c420b0), GB_GP(const char, 0x140c4209b), u64{6}, size);
            if (size - 6 <= cnt) cnt = size - 6;
            RawStr id;
            const char* sb = s40.data() + 6;
            F<void*>(id.b, 0) = id.b + 0x10;
            sub_140088440(id.b, sb, sb + cnt, 0);
            id.live = true;
            (void)std::strtoll(id.s().data(), nullptr, 10);
            sub_140ad2440(&s20, r);
        }
    }
    if (found) {
        RawStr msg;
        sub_140085a30(msg.b, GB_GP(const char, 0x140c420e7), &s20);  // "action|chaching<CR><LF>" + order
        msg.live = true;
        i32 kind = 3;
        Invoke<void>(f[7], &kind, &msg.s());
    }
    {
        std::string t("temp_", 5);
        Invoke<void>(f[2], &t);
    }
    Invoke<void>(f[4]);
}

// 0x1403ef3e0: invoker (functor = {owner}).
u64 OrderDriverInvoke(void** functor) { return sub_1403eedd0(*functor); }

// 0x1403efa00: invoker (functor = {app}): disconnects the reconnect signal
// connection and resets the reconnect flags.
void* ReconnectDisconnect(void** functor) {
    if (getenv(GB_GP(const char, 0x140c413ac)) != nullptr) {  // "GT_VERIFY_ON_RECONNECT"
        char* a = static_cast<char*>(*functor);
        sub_140305160(GB_GP(const char, 0x140c42130), F<u32>(a, 0xedc0), static_cast<u32>(F<u8>(a, 0xe5b1)),
                      static_cast<u32>(F<u8>(a, 0xedbc)));
    }
    char* b = static_cast<char*>(*functor);
    sub_14018e420(b + 0x11020);
    char* pn = F<char*>(b, 0x11290);
    if (pn != nullptr) {
        i32* use = reinterpret_cast<i32*>(pn + 8);
        i32 old = __atomic_load_n(use, __ATOMIC_RELAXED);
        bool locked = false;
        while (old != 0) {
            if (__atomic_compare_exchange_n(use, &old, old + 1, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) {
                locked = true;
                break;
            }
        }
        if (locked) {
            char* body = F<char*>(b, 0x11288);
            if (body == nullptr) {
                sub_140001a90(pn);
            } else {
                // boost::signals2::detail::garbage_collecting_lock<connection_body_base>
                struct GcLock {
                    alignas(16) unsigned char storage[160];
                    u64 capacity;
                    unsigned char* buffer;
                    u64 size;
                    char* mutex;
                } gc;
                static_assert(offsetof(GcLock, capacity) == 0xa0 && offsetof(GcLock, mutex) == 0xb8);
                gc.mutex = body;
                gc.buffer = gc.storage;
                gc.capacity = 10;
                gc.size = 0;
                try {
                    F<void (*)(void*)>(F<char*>(body, 0), 0x18)(body);  // lock()
                } catch (...) {
                    if (gc.buffer != nullptr) sub_140b6df20(&gc);
                    sub_140001a90(pn);
                    throw;
                }
                try {
                    if (F<u8>(body, 0x18) != 0) {
                        F<u8>(body, 0x18) = 0;
                        sub_1400888e0(body, &gc);
                    }
                    F<void (*)(void*)>(F<char*>(gc.mutex, 0), 0x20)(gc.mutex);  // unlock()
                } catch (...) {
                    sub_140001bd0(&gc);
                    sub_140001a90(pn);
                    throw;
                }
                unsigned char* buf = gc.buffer;
                if (buf != nullptr) {
                    if (gc.size != 0) {
                        unsigned char* lo = buf - 0x10;
                        for (unsigned char* e = buf + (gc.size - 1) * 0x10; lo < e; e -= 0x10) {
                            char* epn = F<char*>(e, 8);
                            if (epn != nullptr) SpRelease(epn, true);
                        }
                        buf = gc.buffer;
                    }
                    if (gc.capacity > 10) sub_140af1ff0(buf, gc.capacity << 4);
                }
                SpRelease(pn, false);
            }
        }
    }
    char* a = static_cast<char*>(*functor);
    F<u8>(b, 0x11261) = 0;
    F<u8>(b, 0x1125d) = 0;
    F<u32>(a, 0xe628) = 1;
    F<u8>(a, 0x10ea7) = 1;
    F<u8>(a, 0x10ea5) = 0;
    return a;
}

}  // namespace gt::ui

GB_HOOK(0x1403eedd0, gt::ui::OrderDriver)
GB_HOOK(0x1403ef3e0, gt::ui::OrderDriverInvoke)
GB_HOOK(0x1403efa00, gt::ui::ReconnectDisconnect)
