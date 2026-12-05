// Batch gt-0360 (work/batches.json index 359): gt-app functions at
// 0x1405bc1b0..0x1405bf1ab, the application's ENet client wrapper
// (gb-analysis-scratch/network-layer.md 2.2):
//   0x1405bc1b0  enet_host_destroy (sockets, inlined enet_peer_reset for every
//                peer, range-coder context, peers, host)
//   0x1405bd990  NetClient::Send(client, peer, std::vector<u8>*, flags):
//                inline enet_packet_create + enet_peer_send + enet_host_flush
//   0x1405bdcf0  net update: wraps the 22-entry std::function hook table and
//                runs connect timeout / reconnect / service loop
//   0x1405bf190  !byte at +0x1e4 of the object returned by 0x140008d50
// Translated from the disassembly (rebuild-asm/text/chunks/1405b92f0.asm);
// Hex-Rays used as a hint only.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>
#include "../../include_pending/batch_359_types.hpp"

extern "C" {
// runtime / CRT
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                        // std::__throw_bad_function_call
void sub_140075c40(void* str, const char* s, void* alloc);  // std::string(const char*, const allocator&)
void sub_140acf650(void* str);                            // std::string::_M_dispose
void* malloc(std::uint64_t n);
void free(void* p);
void* memcpy(void* d, const void* s, std::uint64_t n);
[[noreturn]] void abort();
__declspec(dllimport) int __stdcall closesocket(std::uint64_t s);
__declspec(dllimport) int __stdcall QueryPerformanceCounter(std::int64_t* v);
__declspec(dllimport) int __stdcall QueryPerformanceFrequency(std::int64_t* v);
__declspec(dllimport) void __stdcall GetSystemTimeAsFileTime(void* ft);
__declspec(dllimport) int __stdcall SystemTimeToFileTime(const void* st, void* ft);

// original code
void sub_1405b7760(void* list);                           // drop outgoing/sent command list
void sub_1405b77d0(void* first, void* sentinel);          // drop incoming command list
std::int32_t sub_1403f5e90(void* peer, void* packet);     // enet_peer_send
std::uint64_t sub_1405ad850(void* host, void* a2, std::uint32_t a3);  // enet_host_flush
void* sub_140008d50();

// functions whose addresses are stored (std::function managers / invokers,
// range-coder destroy); only their addresses are used
void sub_1405b5480();
void sub_14027eef0();
void sub_1403020e0();
void sub_1405b6cb0();
void sub_1405b6a00();
void sub_1405b6b70();
void sub_1405b6ab0();
void sub_1405b6680();
void sub_1405bc140();
void sub_1405b6650();
void sub_1405b8000();
void sub_1405b6620();
void sub_1405b88d0();
void sub_1405b65f0();
void sub_1405b8280();
void sub_1405b6580();
void sub_1405b65b0();
void sub_1405b6540();
void sub_1405b6570();
}

namespace gt::enet {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

#define F(T, base, off) GB_FIELD(T, base, off)

inline void Store16(void* dst, const void* src) {
    __builtin_memcpy(dst, src, 16);
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1405bc1b0: enet_host_destroy(host).  Peer stride 0x208, host->peers at
// +0x88, host->peerCount at +0x90, compressor context/destroy at +0xaf8/+0xb10.
void enet_host_destroy(void* host) {
    if (host == nullptr) return;
    if (F(u64, host, 0x0) != ~0ull) closesocket(F(u64, host, 0x0));
    if (F(u64, host, 0x8) != ~0ull) closesocket(F(u64, host, 0x8));

    char* peers = F(char*, host, 0x88);
    if (peers < peers + F(i64, host, 0x90) * 0x208) {
        char* peer = peers;
        for (;;) {
            char* h = F(char*, peer, 0x10);
            if (static_cast<u32>(F(i32, peer, 0x40) - 5) <= 1) {
                if (F(i32, peer, 0x58) != 0) F(u64, h, 0x2b60) -= 1;
                F(u64, h, 0x2b58) -= 1;
            }
            // enet_peer_reset (inlined)
            F(u64, peer, 0x98) = 0;
            F(i32, peer, 0x40) = 0;
            F(i32, peer, 0x68) = 0;
            F(i32, peer, 0x78) = 0;
            F(i32, peer, 0xf8) = 0;
            __builtin_memset(peer + 0x58, 0, 16);
            __builtin_memset(peer + 0x88, 0, 16);
            __builtin_memset(peer + 0xa8, 0, 16);
            Store16(peer + 0xb8, GB_GP(const char, 0x140c8c4d0));
            Store16(peer + 0xc8, GB_GP(const char, 0x140c8c4e0));
            Store16(peer + 0xd8, GB_GP(const char, 0x140c8c4f0));
            Store16(peer + 0xe8, GB_GP(const char, 0x140c8c500));
            i32 mtu = F(i32, h, 0x7c);
            F(u16, peer, 0x18) = 0xfff;
            F(u64, peer, 0x70) = 0;
            F(u64, peer, 0x80) = 0;
            F(u64, peer, 0xa0) = 0;
            F(i32, peer, 0xfc) = mtu;
            F(i32, peer, 0x104) = 0;
            F(u16, peer, 0x108) = 0;
            F(i32, peer, 0x100) = 0x10000;
            F(i32, peer, 0x174) = 0;
            F(i32, peer, 0x1f8) = 0;
            F(u64, peer, 0x200) = 0;
            __builtin_memset(peer + 0x178, 0, 0x80);
            if (F(i32, peer, 0x170) != 0) {
                // enet_list_remove(&peer->dispatchList)
                char* prev = F(char*, peer, 0x8);
                char* next = F(char*, peer, 0x0);
                F(char*, prev, 0x0) = next;
                F(char*, next, 0x8) = prev;
                F(i32, peer, 0x170) = 0;
            }
            char* ack_list = peer + 0x110;
            for (char* n = F(char*, ack_list, 0); n != ack_list; n = F(char*, ack_list, 0)) {
                char* prev = F(char*, n, 0x8);
                char* next = F(char*, n, 0x0);
                F(char*, prev, 0x0) = next;
                F(char*, next, 0x8) = prev;
                free(n);
            }
            sub_1405b7760(peer + 0x120);
            sub_1405b7760(peer + 0x130);
            sub_1405b7760(peer + 0x140);
            sub_1405b7760(peer + 0x150);
            sub_1405b77d0(F(void*, peer, 0x160), peer + 0x160);
            char* ch = F(char*, peer, 0x48);
            if (ch != nullptr && F(i64, peer, 0x50) != 0) {
                char* chans = ch;
                if (ch < ch + F(i64, peer, 0x50) * 0x50) {
                    do {
                        sub_1405b77d0(F(void*, ch, 0x30), ch + 0x30);
                        void* first = F(void*, ch, 0x40);
                        void* sentinel = ch + 0x40;
                        ch += 0x50;
                        sub_1405b77d0(first, sentinel);
                        chans = F(char*, peer, 0x48);
                    } while (ch < chans + F(i64, peer, 0x50) * 0x50);
                }
                free(chans);
            }
            F(i64, peer, 0x50) = 0;
            F(char*, peer, 0x48) = nullptr;
            char* next_peer = peer + 0x208;
            if (next_peer >= F(char*, host, 0x88) + F(i64, host, 0x90) * 0x208) break;
            peer = next_peer;
        }
    }
    void* ctx = F(void*, host, 0xaf8);
    if (ctx != nullptr) {
        using DestroyFn = void (*)(void*);
        DestroyFn destroy = F(DestroyFn, host, 0xb10);
        if (destroy != nullptr) {
            if (destroy == reinterpret_cast<DestroyFn>(&sub_1405b5480))
                free(ctx);
            else
                destroy(ctx);
        }
    }
    free(F(void*, host, 0x88));
    free(host);
}

// ---------------------------------------------------------------------------
// 0x1405bd990: NetClient::Send(client, peer, std::vector<u8>* buf, flags).
// client+0x00 = ENetHost*, client+0x10 = state (2 = connected).
// Builds the ENetPacket inline (enet_packet_create), sends it and flushes the
// host unless the host is in the "+0x2b84 set and +0x68 != 8" mode.
u64 NetClient_Send(void* client, void* peer, char** buf, u32 flags) {
    if (peer == nullptr) return 0;
    if (F(i32, client, 0x10) != 2) return 0;
    char* data = buf[0];
    char* end = buf[1];
    if (data == end) return 0;
    u64 len = static_cast<u64>(end - data);
    char* pkt;
    if ((flags & 4) != 0) {  // ENET_PACKET_FLAG_NO_ALLOCATE
        pkt = static_cast<char*>(malloc(0x30));
        if (pkt == nullptr) abort();
        F(char*, pkt, 0x10) = data;
    } else {
        pkt = static_cast<char*>(malloc(len + 0x30));
        if (pkt == nullptr) abort();
        F(char*, pkt, 0x10) = pkt + 0x30;
        if (data != nullptr) memcpy(pkt + 0x30, data, len);
    }
    F(u64, pkt, 0x0) = 0;         // referenceCount
    F(u32, pkt, 0x8) = flags;     // flags
    F(u64, pkt, 0x18) = len;      // dataLength
    F(void*, pkt, 0x20) = nullptr;  // freeCallback
    F(void*, pkt, 0x28) = nullptr;  // userData
    if (sub_1403f5e90(peer, pkt) == -1) {
        using FreeCb = void (*)(void*);
        FreeCb cb = F(FreeCb, pkt, 0x20);
        if (cb != nullptr) cb(pkt);
        free(pkt);
        return 0;
    }
    char* host = F(char*, client, 0x0);
    if (F(i32, host, 0x2b84) != 0 && F(i32, host, 0x68) != 8) return 1;

    // Inlined enet_time_get(); the clock globals are reached through the
    // pointer slots at 0x140d09320..0x140d09390 exactly like the original.
    i32* inited = GB_G(i32*, 0x140d09360);
    if (*inited == 0) {
        *inited = 1;
        i64 freq;
        i32 ok = QueryPerformanceFrequency(&freq);
        i32* qpc_ok = GB_G(i32*, 0x140d09370);
        *qpc_ok = ok;
        double ticks;
        if (ok != 0) {
            QueryPerformanceCounter(GB_G(i64*, 0x140d09390));
            ticks = static_cast<double>(freq) / GB_G(const double, 0x140c8c4b8);
        } else {
            // SYSTEMTIME 1970-01-01 00:00:00.000 (wDayOfWeek is not written by
            // the original and is ignored by SystemTimeToFileTime)
            u16 st[8] = {0x7b2, 1, 0, 1, 0, 0, 0, 0};
            i64 ft;
            SystemTimeToFileTime(st, &ft);
            *GB_G(i64*, 0x140d09390) = ft;
            ticks = GB_G(const double, 0x140c8c4b0);
        }
        *GB_G(double*, 0x140d09380) = ticks;
    }
    i32* qpc_ok = GB_G(i32*, 0x140d09370);
    i64* start = GB_G(i64*, 0x140d09390);
    double* ticks_p = GB_G(double*, 0x140d09380);
    i64 now;
    if (*qpc_ok != 0) {
        QueryPerformanceCounter(&now);
    } else {
        GetSystemTimeAsFileTime(&now);
    }
    double us_d = static_cast<double>(now - *start) / *ticks_p;
    i64 us = static_cast<i64>(us_d);
    i64 q = us / 1000000;
    i64 r = us - q * 1000000;
    i64 ns = static_cast<i64>(static_cast<i32>(q)) * 1000000000LL +
             static_cast<i64>(static_cast<i32>(static_cast<i32>(r) * 1000));
    i64* base_p = GB_G(i64*, 0x140d09320);
    u32 t;
    i64 base = *base_p;
    if (base == 0) {
        i64 expected = 0;
        if (__atomic_compare_exchange_n(base_p, &expected, ns - 1000000, false, __ATOMIC_SEQ_CST,
                                        __ATOMIC_SEQ_CST)) {
            t = 1;
        } else {
            t = static_cast<u32>(static_cast<u64>(ns - expected) / 1000000u);
        }
    } else {
        t = static_cast<u32>(static_cast<u64>(ns - base) / 1000000u);
    }
    F(u32, host, 0xa0) = t;  // host->serviceTime
    sub_1405ad850(host, nullptr, 0);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x1405bdcf0: net update with the 22-entry std::function hook table.
namespace {

// Local std::function copy; destroyed (manager op 3) when it goes out of
// scope, also on unwinding, as the original landing pads do.
struct FnLocal {
    RawStdFunction f{};
    ~FnLocal() {
        if (f.manager != nullptr) f.manager(&f, &f, 3);
    }
};

// Copy-construct dst (zeroed) from src: manager op 2 (__clone_functor).
inline void CloneInto(RawStdFunction* dst, const RawStdFunction* src) {
    if (src->manager != nullptr) {
        src->manager(dst, src, 2);
        dst->manager = src->manager;
        dst->invoker = src->invoker;
    }
}

struct LocalString {
    RawString s;
    explicit LocalString(const char* lit) {
        char alloc;
        sub_140075c40(&s, lit, &alloc);
    }
    ~LocalString() { sub_140acf650(&s); }
};

// operator new(0x28) capture block; on unwinding the original destroys a
// constructed std::function in it and frees it.
struct CaptureGuard {
    NetHookWrapCapture* p;
    ~CaptureGuard() {
        if (p != nullptr) {
            if (p->fn.manager != nullptr) p->fn.manager(&p->fn, &p->fn, 3);
            sub_140af1ff0(p, 0x28);
        }
    }
};

inline const RawStdFunction* Need(const RawStdFunction* f) {
    if (f->manager == nullptr) sub_140b99cb0();
    return f;
}

template <class Fn>
inline Fn Inv(const RawStdFunction* f) {
    return reinterpret_cast<Fn>(Need(f)->invoker);
}

// fn[0]: int64 get(const int& key)
inline i64 Get(NetHookTable* t, i32 key) {
    i32 k = key;
    return Inv<i64 (*)(const void*, i32*)>(&t->fn[0])(&t->fn[0], &k);
}

// fn[1]: void set(const int& key, const int& size, const int64& value)
inline void Set(NetHookTable* t, i32 key, i32 size, i64 value) {
    i32 k = key;
    i32 s = size;
    i64 v = value;
    Inv<void (*)(const void*, i32*, i32*, i64*)>(&t->fn[1])(&t->fn[1], &k, &s, &v);
}

// Wrap slot `slot` (0 or 1): new value = lambda{owner, copy of `src`},
// manager `mgr`, invoker `inv`; the previous value is destroyed unless its
// manager is null or `skip`.
void WrapSlot(NetHookTable* t, int slot, void* owner, const RawStdFunction* src,
              StdFunctionManager mgr, void* inv, StdFunctionManager skip) {
    struct {
        void* owner;
        FnLocal fn;
    } cap;
    cap.owner = owner;
    CloneInto(&cap.fn.f, src);
    RawStdFunction old{};
    CaptureGuard g{static_cast<NetHookWrapCapture*>(sub_140af2030(0x28))};
    NetHookWrapCapture* p = g.p;
    p->fn.storage[1] = 0;
    p->owner = cap.owner;
    p->fn.invoker = nullptr;
    p->fn.storage[0] = 0;
    p->fn.manager = nullptr;
    CloneInto(&p->fn, &cap.fn.f);
    g.p = nullptr;
    RawStdFunction* s = &t->fn[slot];
    old = *s;
    s->storage[0] = reinterpret_cast<u64>(p);
    s->storage[1] = 0;
    s->manager = mgr;
    s->invoker = inv;
    if (old.manager != nullptr && old.manager != skip) old.manager(&old, &old, 3);
}

// Replace slot with a capture-less std::function {mgr, inv}; destroy the old
// value unless its manager is null or `skip`.
void ResetSlot(NetHookTable* t, int slot, StdFunctionManager mgr, void* inv,
               StdFunctionManager skip) {
    RawStdFunction* s = &t->fn[slot];
    RawStdFunction old = *s;
    s->storage[0] = 0;
    s->storage[1] = 0;
    s->manager = mgr;
    s->invoker = inv;
    if (old.manager != nullptr && old.manager != skip) old.manager(&old, &old, 3);
}

inline StdFunctionManager M(void (*f)()) {
    return reinterpret_cast<StdFunctionManager>(f);
}
inline void* I(void (*f)()) {
    return reinterpret_cast<void*>(f);
}

}  // namespace

void sub_1405bdcf0(void* owner, NetHookTable* t) {
    FnLocal f0;
    CloneInto(&f0.f, &t->fn[0]);
    FnLocal f1;
    CloneInto(&f1.f, &t->fn[1]);

    WrapSlot(t, 0, owner, &f0.f, M(sub_1405b6cb0), I(sub_1405b6a00), M(sub_14027eef0));
    WrapSlot(t, 1, owner, &f1.f, M(sub_1405b6b70), I(sub_1405b6ab0), nullptr);
    ResetSlot(t, 17, M(sub_1405b6680), I(sub_1405bc140), M(sub_1405b6680));
    ResetSlot(t, 6, M(sub_1405b6650), I(sub_1405b8000), nullptr);
    ResetSlot(t, 9, M(sub_1405b6620), I(sub_1405b88d0), M(sub_1403020e0));
    ResetSlot(t, 7, M(sub_1405b65f0), I(sub_1405b8280), nullptr);
    ResetSlot(t, 8, M(sub_1405b6580), I(sub_1405b65b0), nullptr);
    ResetSlot(t, 21, M(sub_1405b6540), I(sub_1405b6570), nullptr);

    if (Get(t, 0x80) == 0) return;

    u32 v94 = static_cast<u32>(Get(t, 0x94));
    if (v94 != 0) {
        u32 now = Inv<u32 (*)(const void*)>(&t->fn[2])(&t->fn[2]);
        if (now > v94) {
            i64 k = Get(t, 0x84);
            if (k != 0) {
                i32 zero = 0;
                Inv<void (*)(const void*, i64*, i32*)>(&t->fn[9])(&t->fn[9], &k, &zero);
                Set(t, 0x84, 4, 0);
            }
            i64 k80 = Get(t, 0x80);
            Inv<void (*)(const void*, i64*)>(&t->fn[7])(&t->fn[7], &k80);
            Set(t, 0x80, 4, 0);
            Set(t, 0x94, 4, 0);
            Set(t, 0x90, 4, 0);
            Set(t, 0xa1, 1, 0);
            Set(t, 0xb0, 4, 0);
            return;
        }
    }

    u32 v88 = static_cast<u32>(Get(t, 0x88));
    if (v88 != 0) {
        u32 now = Inv<u32 (*)(const void*)>(&t->fn[2])(&t->fn[2]);
        if (now > v88) {
            {
                LocalString s(GB_GP(const char, 0x140c8bd93));  // "Connection timed out"
                Inv<void (*)(const void*, RawString*)>(&t->fn[3])(&t->fn[3], &s.s);
            }
            {
                // "`4Error connecting!`` Timed out. ... Trying again in `w%d`` seconds."
                LocalString s(GB_GP(const char, 0x140c8bda8));
                i32 secs = 30;
                Inv<void (*)(const void*, RawString*, i32*)>(&t->fn[5])(&t->fn[5], &s.s, &secs);
            }
            Set(t, 0x90, 4, 4);
            Set(t, 0x88, 4, 0);
            Set(t, 0xb0, 4, 0);
            i64 k84 = Get(t, 0x84);
            Inv<void (*)(const void*, i64*)>(&t->fn[6])(&t->fn[6], &k84);
            Set(t, 0xa1, 1, 0);
            i64 a = Inv<i64 (*)(const void*)>(&t->fn[10])(&t->fn[10]);
            i64 b = Inv<i64 (*)(const void*)>(&t->fn[11])(&t->fn[11]);
            i32 c = static_cast<i32>(Inv<u32 (*)(const void*)>(&t->fn[15])(&t->fn[15]));
            {
                LocalString s(GB_GP(const char, 0x140c8be92));  // "OnReconnect"
                i64 pa = a;
                i64 pb = b;
                i32 delay = 30000;
                i64 zero = 0;
                i32 pc = c;
                Inv<void (*)(const void*, i64*, i64*, i32*, RawString*, i64*, i32*)>(&t->fn[16])(
                    &t->fn[16], &pa, &pb, &delay, &s.s, &zero, &pc);
            }
        }
    }

    u32 state = static_cast<u32>(Get(t, 0x90));
    if (state <= 4 && ((0x19u >> state) & 1u) != 0) return;

    NetServiceEvent ev;
    ev.type = 0;
    ev.peer = 0;
    ev.value_10 = 0;
    using ServiceFn = i32 (*)(const void*, i64*, NetServiceEvent*);
    for (;;) {
        i64 k = Get(t, 0x80);
        if (Inv<ServiceFn>(&t->fn[17])(&t->fn[17], &k, &ev) <= 0) return;
        if (ev.type == 3) {
            if (Get(t, 0x90) != 5)
                Inv<void (*)(const void*, NetServiceEvent*)>(&t->fn[18])(&t->fn[18], &ev);
            i64 v = static_cast<i64>(ev.value_10);
            Inv<void (*)(const void*, i64*)>(&t->fn[8])(&t->fn[8], &v);
        } else if (ev.type == 2) {
            if (Get(t, 0xa1) != 0) {
                if (Get(t, 0x90) != 5) {
                    if (static_cast<i32>(Get(t, 0xb0)) > 0) {
                        i64 p = Inv<i64 (*)(const void*)>(&t->fn[12])(&t->fn[12]);
                        i64 q = Inv<i64 (*)(const void*, i64*)>(&t->fn[13])(&t->fn[13], &p);
                        i32 v8c = static_cast<i32>(Get(t, 0x8c));
                        i64 qq = q;
                        Inv<void (*)(const void*, i64*, i32*)>(&t->fn[14])(&t->fn[14], &qq, &v8c);
                    }
                }
                u32 e = Inv<u32 (*)(const void*)>(&t->fn[19])(&t->fn[19]);
                u8 flag = 0;
                i32 ms = (e == 0) ? 2000 : 15000;
                Inv<void (*)(const void*, u8*, i32*)>(&t->fn[20])(&t->fn[20], &flag, &ms);
            }
            u64 peer = ev.peer;
            const void* arg = nullptr;
            Inv<void (*)(const void*, u64*, const void**)>(&t->fn[21])(&t->fn[21], &peer, &arg);
            Set(t, 0x90, 4, 3);
        } else if (ev.type == 1) {
            {
                LocalString s(GB_GP(const char, 0x140c8be9e));  // "Connection succeeded."
                Inv<void (*)(const void*, RawString*)>(&t->fn[4])(&t->fn[4], &s.s);
            }
            Set(t, 0x90, 4, 2);
            u64 peer = ev.peer;
            const void* arg = GB_GP(const char, 0x140c8beb4);  // "Host"
            Inv<void (*)(const void*, u64*, const void**)>(&t->fn[21])(&t->fn[21], &peer, &arg);
            Set(t, 0x88, 4, 0);
        }
    }
}

// ---------------------------------------------------------------------------
// 0x1405bf190: !(byte at +0x1e4 of the object returned by 0x140008d50).
u32 sub_1405bf190() {
    return static_cast<u32>(static_cast<u8>(F(u8, sub_140008d50(), 0x1e4) ^ 1));
}

#undef F

}  // namespace gt::enet

GB_HOOK(0x1405bc1b0, gt::enet::enet_host_destroy)
GB_HOOK(0x1405bd990, gt::enet::NetClient_Send)
GB_HOOK(0x1405bdcf0, gt::enet::sub_1405bdcf0)
GB_HOOK(0x1405bf190, gt::enet::sub_1405bf190)
