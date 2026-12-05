// Batch gt-0084 (index 83): std::function _M_invoke bodies of the
// 0x140169ef0..0x14016c367 range.  Most of them take the captured owner
// pointer from the functor storage (`*functor`) and forward to original
// methods; several contain inlined ENet code (enet_packet_create,
// enet_peer_disconnect with enet_peer_reset_queues /
// enet_peer_queue_outgoing_command, a QueryPerformanceCounter clock) and
// "mapped read/write" property accessors that throw std::out_of_range.
// Translated 1:1 from the machine code (out/cache/text.dis); register
// pass-through of tail calls is reproduced by forwarding the extra argument
// registers.
#include <cstdint>
#if defined(GB_HAVE_CLASS_TYPE_INFO_VTABLE)
#include <exception>
#endif

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                         // operator delete(void*, size_t)
void sub_140af1fd0(void* p);                                             // operator delete[] variant
void* sub_140af2120(std::uint64_t size);                                 // __cxa_allocate_exception
void sub_140af2410(void* ex);                                            // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);        // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                         // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                          // ~logic_error
void sub_140ac6080(void* self, const char* msg);                         // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                          // ~invalid_argument
void sub_140aa9330(void* self, const char* msg);                         // std::out_of_range(const char*)
void sub_140aa9490(void* self);                                          // ~out_of_range
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);   // string::_M_create
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                                   // string::_M_replace
// CRT imports
void* malloc(std::uint64_t n);
void free(void* p);
void* memcpy(void* d, const void* s, std::uint64_t n);
[[noreturn]] void abort();
char* getenv(const char* name);
int rand();
int toupper(int c);
__declspec(dllimport) int __stdcall QueryPerformanceCounter(std::int64_t* v);
__declspec(dllimport) int __stdcall QueryPerformanceFrequency(std::int64_t* v);
__declspec(dllimport) void __stdcall GetSystemTimeAsFileTime(void* ft);
__declspec(dllimport) int __stdcall SystemTimeToFileTime(const void* st, void* ft);
__declspec(dllimport) unsigned long __stdcall htonl(unsigned long v);
__declspec(dllimport) unsigned short __stdcall htons(unsigned short v);

// original code
void sub_14073e980(void* out_vec, void* src);
std::int32_t sub_1403f5e90(void* peer, void* packet);                    // enet_peer_send
std::uint64_t sub_1405ad850(void* host, void* a2, std::uint32_t a3);     // flush/send outgoing
std::uint64_t sub_14012ad30(void* a1, void* a2, void* a3, void* a4);
std::uint64_t sub_14012a770(void* a1, void* a2, void* a3, void* a4);
std::uint64_t sub_140134770(void* a1, void* a2, void* a3, void* a4);
std::uint64_t sub_140133b40(void* a1, void* a2, void* a3, void* a4);
void* sub_1405cee10(void* a1, void* str, std::uint64_t* len, void* a4, std::int32_t a5);
void* sub_1405cfad0(void* app, void* name);                              // Variant lookup
void sub_140088ca0(void* a1, void* var);
std::uint64_t sub_14079bfb0(std::uint32_t w, std::uint32_t h, void* storage, std::uint32_t x,
                            std::uint32_t y);
std::uint64_t sub_140161010(void* a1, float a2, float a3, void* a4);
std::uint64_t sub_1401619c0(void* a1, std::int32_t a2, float a3, float a4, float a5, float a6);
void sub_14074cad0(void* a1, std::uint32_t a2, std::uint32_t a3, void* a4, void* a5,
                   std::uint32_t a6, gt::enet::RawStdFunction* f7, gt::enet::RawStdFunction* f8);
void sub_140160c30();
void sub_14015e600();
bool sub_1407495d0(void* str);
void sub_1405d28f0(void* a1, std::int32_t a2, void* str, std::int32_t a4, std::int32_t a5);
std::uint64_t sub_1405c0d60(const char* fmt, ...);
std::uint64_t sub_140133150(void* a1, std::uint64_t a2, std::uint32_t a3, void* a4);
std::uint64_t sub_14013cd50(void* a1, void* a2, std::uint64_t a3);
void sub_140b70cc0(void* a1, void* a2, const char* fmt, const void* ex, std::int32_t a5);
std::uint64_t sub_140134a70(void* a1, std::uint32_t a2, std::uint32_t a3, void* a4);
std::uint64_t sub_1407db1f0(std::uint32_t a1, void* a2, void* a3, void* a4);
void sub_1405b7760(void* list);                                          // reset outgoing commands
void sub_1405b77d0(void* begin, void* end);                              // remove incoming commands
std::uint32_t sub_1405b75a0();                                           // enet_time_get
std::uint64_t sub_1405b8650(void* peer);                                 // enet_peer_reset
void* sub_140008d50();
std::uint64_t sub_1403fc170(void* a1, std::int32_t a2, void* a3, void* a4, std::int32_t a5,
                            gt::enet::RawStdFunction* f);
std::uint64_t sub_140305160(const char* fmt, ...);
void* sub_14030d300();
std::uint64_t sub_140135750(void* a1, std::uint32_t a2, void* a3, void* a4);
}

namespace gt::enet {
namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa9330(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// Inline std::string copy as emitted by the original: n+1 bytes (including
// the source terminator) are copied, a single byte when the source is empty.
void CopyString(RawString* d, const char* src, u64 n) {
    d->p = d->buf;
    u64 tmp = n;
    char* dst = d->buf;
    if (n > 15) {
        dst = sub_140ad2550(d, &tmp, 0);
        d->p = dst;
        d->cap = tmp;
    }
    if (tmp != 0)
        memcpy(dst, src, tmp + 1);
    else
        *dst = *src;
    d->n = tmp;
}

struct StringGuard {
    RawString* s;
    ~StringGuard() {
        if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
    }
};

struct FunctionGuard {
    RawStdFunction* f;
    ~FunctionGuard() {
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
};

struct ByteVector {
    u8* begin;
    u8* end;
    u8* cap;
};

struct ByteVectorGuard {
    ByteVector* v;
    ~ByteVectorGuard() {
        if (v->begin != nullptr)
            sub_140af1ff0(v->begin, static_cast<u64>(v->cap - v->begin));
    }
};

// Inlined clock (QueryPerformanceCounter based, microseconds converted to
// milliseconds relative to a lazily set base).  Globals:
//   0x140dedcb0 double ticks per us, 0x140dedcb8 i64 start,
//   0x140dedcc0 i32 qpc available, 0x140dedcc4 i32 initialised,
//   0x140dedcc8 i64 base (set once with cmpxchg).
u32 InlineTimeGet() {
    double& ticks = GB_G(double, 0x140dedcb0);
    std::int64_t& start = GB_G(std::int64_t, 0x140dedcb8);
    i32& qpc_ok = GB_G(i32, 0x140dedcc0);
    i32& inited = GB_G(i32, 0x140dedcc4);
    std::int64_t* base_p = GB_GP(std::int64_t, 0x140dedcc8);

    if (inited == 0) {
        inited = 1;
        std::int64_t freq;
        qpc_ok = QueryPerformanceFrequency(&freq);
        double t;
        if (qpc_ok != 0) {
            QueryPerformanceCounter(&start);
            t = static_cast<double>(freq) / GB_G(const double, 0x140be30f0);
        } else {
            u16 st[8] = {0x7b2, 1, 0, 1, 0, 0, 0, 0};  // 1970-01-01 00:00:00.000
            std::int64_t ft;
            SystemTimeToFileTime(st, &ft);
            t = GB_G(const double, 0x140be30e8);
            start = ft;
        }
        ticks = t;
    }
    std::int64_t now;
    if (qpc_ok != 0) {
        QueryPerformanceCounter(&now);
    } else {
        GetSystemTimeAsFileTime(&now);
    }
    double us_d = static_cast<double>(now - start) / ticks;
    std::int64_t us = static_cast<std::int64_t>(us_d);
    std::int64_t q = us / 1000000;
    std::int64_t r = us - q * 1000000;
    std::int64_t ns = static_cast<std::int64_t>(static_cast<i32>(q)) * 1000000000LL +
                      static_cast<std::int64_t>(static_cast<i32>(static_cast<i32>(r) * 1000));
    std::int64_t base = __atomic_load_n(base_p, __ATOMIC_RELAXED);
    if (base == 0) {
        std::int64_t expected = 0;
        if (__atomic_compare_exchange_n(base_p, &expected, ns - 1000000, false, __ATOMIC_SEQ_CST,
                                        __ATOMIC_SEQ_CST))
            return 1;
        base = expected;
    }
    return static_cast<u32>(static_cast<u64>(ns - base) / 1000000u);
}

// enet_packet_create(data, len, 0) + enet_peer_send(peer at +0xf48) + flush.
void SendVectorToPeer(char* const* functor, void* src) {
    char* self = *functor;
    ByteVector vec;
    sub_14073e980(&vec, src);
    ByteVectorGuard g{&vec};
    u8* data = vec.begin;
    void* peer = GB_FIELD(void*, self, 0xf48);
    if (peer == nullptr || GB_FIELD(i32, self, 0xf50) != 2 || vec.end == data) return;
    u64 len = static_cast<u64>(vec.end - data);
    char* pkt = static_cast<char*>(malloc(len + 0x30));
    if (pkt == nullptr) abort();
    GB_FIELD(void*, pkt, 0x10) = pkt + 0x30;
    if (data != nullptr) memcpy(pkt + 0x30, data, len);
    GB_FIELD(u64, pkt, 0x0) = 0;       // referenceCount
    GB_FIELD(u32, pkt, 0x8) = 1;       // flags (reliable)
    GB_FIELD(u64, pkt, 0x18) = len;    // dataLength
    GB_FIELD(void*, pkt, 0x20) = nullptr;  // freeCallback
    GB_FIELD(void*, pkt, 0x28) = nullptr;  // userData
    if (sub_1403f5e90(peer, pkt) == -1) {
        using FreeCb = void (*)(void*);
        FreeCb cb = GB_FIELD(FreeCb, pkt, 0x20);
        if (cb != nullptr) cb(pkt);
        free(pkt);
        return;
    }
    char* host = GB_FIELD(char*, self, 0xf40);
    if (GB_FIELD(i32, host, 0x2b84) == 0 || GB_FIELD(i32, host, 0x68) == 8) {
        GB_FIELD(u32, host, 0xa0) = InlineTimeGet();
        sub_1405ad850(host, nullptr, 0);
    }
}

// enet_peer_disconnect(peer, 0) inlined.
template <bool kInlineTime>
void PeerDisconnect(char* peer) {
    u32 state = GB_FIELD(u32, peer, 0x40);
    if (state - 7 <= 2 || state == 0) return;

    // enet_peer_reset_queues
    if (GB_FIELD(i32, peer, 0x170) != 0) {
        char* prev = GB_FIELD(char*, peer, 0x8);
        char* next = GB_FIELD(char*, peer, 0x0);
        GB_FIELD(char*, prev, 0x0) = next;
        GB_FIELD(char*, next, 0x8) = prev;
        GB_FIELD(i32, peer, 0x170) = 0;
    }
    char* acks = peer + 0x110;
    for (char* c = GB_FIELD(char*, peer, 0x110); c != acks; c = GB_FIELD(char*, peer, 0x110)) {
        char* prev = GB_FIELD(char*, c, 0x8);
        char* next = GB_FIELD(char*, c, 0x0);
        GB_FIELD(char*, prev, 0x0) = next;
        GB_FIELD(char*, next, 0x8) = prev;
        free(c);
    }
    sub_1405b7760(peer + 0x120);
    sub_1405b7760(peer + 0x130);
    sub_1405b7760(peer + 0x140);
    sub_1405b7760(peer + 0x150);
    sub_1405b77d0(GB_FIELD(void*, peer, 0x160), peer + 0x160);
    char* channels = GB_FIELD(char*, peer, 0x48);
    if (channels != nullptr && GB_FIELD(u64, peer, 0x50) != 0) {
        char* c = channels;
        if (c < channels + GB_FIELD(u64, peer, 0x50) * 0x50) {
            do {
                sub_1405b77d0(GB_FIELD(void*, c, 0x30), c + 0x30);
                char* ch = c;
                c += 0x50;
                sub_1405b77d0(GB_FIELD(void*, ch, 0x40), ch + 0x40);
            } while (c < GB_FIELD(char*, peer, 0x48) + GB_FIELD(u64, peer, 0x50) * 0x50);
            free(GB_FIELD(char*, peer, 0x48));
        } else {
            free(c);
        }
    }
    GB_FIELD(void*, peer, 0x48) = nullptr;
    GB_FIELD(u64, peer, 0x50) = 0;

    // DISCONNECT command, channel 0xFF
    u32 data = static_cast<u32>(htonl(0));
    u8 cmd_byte = (GB_FIELD(u32, peer, 0x40) - 5 < 2) ? 0x84 : 0x44;
    char* cmd = static_cast<char*>(malloc(0x60));
    if (cmd == nullptr) abort();
    GB_FIELD(u8, cmd, 0x28) = cmd_byte;
    char* chans = GB_FIELD(char*, peer, 0x48);
    GB_FIELD(u8, cmd, 0x29) = 0xff;
    GB_FIELD(u32, cmd, 0x2c) = data;
    GB_FIELD(u32, cmd, 0x20) = 0;        // fragmentOffset
    GB_FIELD(u16, cmd, 0x24) = 0;        // fragmentLength
    GB_FIELD(void*, cmd, 0x58) = nullptr;  // packet
    GB_FIELD(u32, peer, 0x78) += 8;      // outgoingDataTotal

    // enet_peer_setup_outgoing_command
    u16 rel;
    u16 unrel;
    u8 channel_id = GB_FIELD(u8, cmd, 0x29);
    if (channel_id == 0xff) {
        rel = static_cast<u16>(GB_FIELD(u16, peer, 0x108) + 1);
        unrel = 0;
        GB_FIELD(u16, peer, 0x108) = rel;
    } else {
        char* channel = chans + static_cast<u64>(channel_id) * 0x50;
        u8 c = GB_FIELD(u8, cmd, 0x28);
        if (static_cast<std::int8_t>(c) < 0) {
            u16 r = GB_FIELD(u16, channel, 0x0);
            GB_FIELD(u16, channel, 0x2) = 0;
            rel = static_cast<u16>(r + 1);
            unrel = 0;
            GB_FIELD(u16, channel, 0x0) = rel;
        } else if ((c & 0x40) != 0) {
            GB_FIELD(u16, peer, 0x176) = static_cast<u16>(GB_FIELD(u16, peer, 0x176) + 1);
            unrel = 0;
            rel = 0;
        } else {
            unrel = GB_FIELD(u16, channel, 0x2);
            if (GB_FIELD(u32, cmd, 0x20) == 0) {
                unrel = static_cast<u16>(unrel + 1);
                GB_FIELD(u16, channel, 0x2) = unrel;
            }
            rel = GB_FIELD(u16, channel, 0x0);
        }
    }
    GB_FIELD(u16, cmd, 0x10) = rel;
    GB_FIELD(u16, cmd, 0x12) = unrel;
    GB_FIELD(u16, cmd, 0x26) = 0;        // sendAttempts
    GB_FIELD(u32, cmd, 0x14) = 0;
    GB_FIELD(u32, cmd, 0x18) = 0;
    GB_FIELD(u32, cmd, 0x1c) = 0;
    GB_FIELD(u16, cmd, 0x2a) = htons(rel);
    u8 c = GB_FIELD(u8, cmd, 0x28);
    if ((c & 0xf) == 7) {
        GB_FIELD(u16, cmd, 0x2c) = htons(GB_FIELD(u16, cmd, 0x12));
        c = GB_FIELD(u8, cmd, 0x28);
    } else if ((c & 0xf) == 9) {
        GB_FIELD(u16, cmd, 0x2c) = htons(GB_FIELD(u16, peer, 0x176));
        c = GB_FIELD(u8, cmd, 0x28);
    }
    char* list = (static_cast<std::int8_t>(c) < 0) ? peer + 0x140 : peer + 0x150;
    char* last = GB_FIELD(char*, list, 0x8);
    GB_FIELD(char*, cmd, 0x0) = list;
    GB_FIELD(char*, cmd, 0x8) = last;
    GB_FIELD(char*, last, 0x0) = cmd;
    GB_FIELD(char*, list, 0x8) = cmd;

    if (GB_FIELD(u32, peer, 0x40) - 5 <= 1) {
        // enet_peer_on_disconnect
        i32 incoming_bw = GB_FIELD(i32, peer, 0x58);
        char* host = GB_FIELD(char*, peer, 0x10);
        if (incoming_bw != 0) GB_FIELD(u64, host, 0x2b60) -= 1;
        GB_FIELD(u64, host, 0x2b58) -= 1;
        GB_FIELD(u32, peer, 0x40) = 7;  // ENET_PEER_STATE_DISCONNECTING
        return;
    }
    char* host = GB_FIELD(char*, peer, 0x10);
    if (GB_FIELD(i32, host, 0x2b84) == 0 || GB_FIELD(i32, host, 0x68) == 8) {
        u32 t = kInlineTime ? InlineTimeGet() : sub_1405b75a0();
        GB_FIELD(u32, host, 0xa0) = t;
        sub_1405ad850(host, nullptr, 0);
    }
    sub_1405b8650(peer);
}

}  // namespace

// 0x140169ef0 / 0x14016a1f0: send a byte vector to the server peer.
void sub_140169ef0(char* const* functor, void* src) { SendVectorToPeer(functor, src); }
void sub_14016a1f0(char* const* functor, void* src) { SendVectorToPeer(functor, src); }

// 0x14016a4f0 / 0x14016a500: tail call with the owner.
u64 sub_14016a4f0(char* const* f, void* a2, void* a3, void* a4) { return sub_14012ad30(*f, a2, a3, a4); }
u64 sub_14016a500(char* const* f, void* a2, void* a3, void* a4) { return sub_14012ad30(*f, a2, a3, a4); }

// 0x14016a510: counter at +0x154c, then the same call.
u64 sub_14016a510(char* const* f, void* a2, void* a3, void* a4) {
    char* o = *f;
    GB_FIELD(i32, o, 0x154c) += 1;
    return sub_14012ad30(o, a2, a3, a4);
}

// 0x14016a520: load the file named by the string and return its
// rol5-add hash (seed 0x55555555); 0 when loading fails.
u32 sub_14016a520(void* /*functor*/, const RawString* name) {
    RawString s1;
    CopyString(&s1, name->p, name->n);
    StringGuard g1{&s1};
    u64 len;
    void* buf;
    {
        RawString s2;
        CopyString(&s2, s1.p, s1.n);
        StringGuard g2{&s2};
        len = s2.n;
        buf = sub_1405cee10(GB_G(void*, 0x140d04a20), &s2, &len, nullptr, 0);
    }
    u32 h = 0;
    if (buf != nullptr) {
        const u8* p = static_cast<const u8*>(buf);
        u32 n = static_cast<u32>(len);
        h = 0x55555555u;
        if (n != 0) {
            if (static_cast<i32>(n) > 0) {
                const u8* e = p + n;
                do {
                    h = ((h << 5) | (h >> 27)) + *p;
                    ++p;
                } while (p != e);
            }
        } else {
            u8 ch = *p;
            while (ch != 0) {
                h = ((h << 5) | (h >> 27)) + ch;
                ++p;
                ch = *p;
            }
        }
        sub_140af1fd0(buf);
    }
    return h;
}

// 0x14016a790: App Variant "swearFilter" as uint32 (created as 0 when unset).
u32 sub_14016a790(char* const* functor) {
    char* app = *functor;
    if (app == nullptr) ThrowLogicError(GB_GP(const char, 0x140be0600));
    RawString s;
    s.p = s.buf;
    __builtin_memcpy(s.buf, "swearFilter", 12);
    s.n = 11;
    StringGuard g{&s};
    char* v = static_cast<char*>(sub_1405cfad0(app, &s));
    u32 r = GB_FIELD(u32, v, 0x0);
    if (r == 0) {
        char* sig = GB_FIELD(char*, v, 0x40);
        GB_FIELD(u32, v, 0x0) = 5;
        GB_FIELD(u32, v, 0x10) = 0;
        if (sig == nullptr) return r;
        sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
    }
    r = GB_FIELD(u32, v, 0x10);
    return r;
}

// 0x14016a890: toupper of a byte.
int sub_14016a890(void* /*functor*/, const u8* c) { return toupper(*c); }

// 0x14016a8a0: WorldTileMap tile pointer for (x, y).
u64 sub_14016a8a0(char* const* functor, const u32* x, const u32* y) {
    char* o = *functor;
    u32 xv = *x;
    u32 yv = *y;
    u32 w = GB_FIELD(u32, o, 0x1068);
    u32 h = GB_FIELD(u32, o, 0x106c);
    return sub_14079bfb0(w, h, o + 0x1098, xv, yv);
}

// 0x14016a960 / 0x14016a980: forward two floats to the object at +0x18.
u64 sub_14016a960(char* const* functor, const float* a, const float* b, void* a4) {
    char* o = *functor;
    float bv = *b;
    float av = *a;
    GB_FIELD(i32, o, 0x2ab0) += 1;
    return sub_140161010(GB_FIELD(void*, o, 0x18), av, bv, a4);
}
u64 sub_14016a980(char* const* functor, const float* a, const float* b, void* a4) {
    char* o = *functor;
    float bv = *b;
    float av = *a;
    return sub_140161010(GB_FIELD(void*, o, 0x18), av, bv, a4);
}

// 0x14016a9a0: per-kind counter (byte index) then forward to the object at +0x160.
u64 sub_14016a9a0(char* const* functor, const i32* kind, const float* a3, const float* a4,
                  const float* a5, const float* a6) {
    char* o = *functor;
    i32 k = *kind;
    float x2 = *a3;
    float x0 = *a5;
    float x3 = *a4;
    float x1 = *a6;
    GB_FIELD(i32, o, static_cast<u64>(static_cast<u8>(k)) * 4 + 0x2ac0) += 1;
    return sub_1401619c0(GB_FIELD(void*, o, 0x160), k, x2, x3, x0, x1);
}

// 0x14016a9f0: random float in [lo, hi] (rand() / 32767).
float sub_14016a9f0(void* /*functor*/, const float* lo, const float* hi) {
    float h = *hi;
    float l = *lo;
    float x = static_cast<float>(rand());
    x = x / GB_G(const float, 0x140be30f8);
    float d = h - l;
    x = x * d;
    return x + l;
}

// 0x14016aa40
void sub_14016aa40(char* const* functor, void* a2, const u16* a3, const u16* a4, const u8* a5) {
    u32 v4 = *a4;
    char* o = *functor;
    u32 v5 = *a5;
    u32 v3 = *a3;
    RawStdFunction fa{{0, 0}, nullptr, nullptr};
    FunctionGuard ga{&fa};
    RawStdFunction fb{{0, 0}, GB_G(StdFunctionManager, 0x140be3100),
                      reinterpret_cast<void*>(&sub_140160c30)};
    FunctionGuard gb{&fb};
    GB_FIELD(i32, o, 0x2ab8) += 1;
    sub_14074cad0(a2, v3, v4, o + 0x1030, o + 0xf80, v5, &fb, &fa);
}

// 0x14016ab60: chat/console message (kind 13 needs the string check).
void sub_14016ab60(char* const* functor, const i32* kind, RawString* text, const i32* a4,
                   const i32* a5) {
    i32 k = *kind;
    i32 v4 = *a4;
    i32 v5 = *a5;
    if (k == 13) {
        GB_FIELD(i32, *functor, 0x3234) += 1;
        if (!sub_1407495d0(text)) return;
    }
    RawString s;
    CopyString(&s, text->p, text->n);
    StringGuard g{&s};
    sub_1405d28f0(GB_G(void*, 0x140d04a50), k, &s, v4, v5);
}

// 0x14016acc0: same with the last argument fixed to 1.
void sub_14016acc0(char* const* functor, const i32* kind, RawString* text, const i32* a4) {
    i32 k = *kind;
    i32 v4 = *a4;
    if (k == 13) {
        GB_FIELD(i32, *functor, 0x3234) += 1;
        if (!sub_1407495d0(text)) return;
    }
    RawString s;
    CopyString(&s, text->p, text->n);
    StringGuard g{&s};
    sub_1405d28f0(GB_G(void*, 0x140d04a50), k, &s, v4, 1);
}

// 0x14016ae10
u64 sub_14016ae10(char* const* f, void* a2, void* a3, void* a4) { return sub_14012a770(*f, a2, a3, a4); }

// 0x14016ae20: decode the steam-organ tile extra (type 0x1e, 6 bytes).
char* sub_14016ae20(char* const* functor, const char* tile) {
    if (GB_FIELD(const u8, tile, 0xa0) == 0) return nullptr;
    if (GB_FIELD(const u8, tile, 0x1c) == 0x1e) {
        const u8* v = GB_FIELD(const u8* const, tile, 0xa8);
        if (GB_FIELD(const u8* const, tile, 0xb0) - v == 6 && *v == 0x1e) {
            char* out = *functor;
            u32 val;
            __builtin_memcpy(&val, v + 2, 4);
            __builtin_memcpy(out, &val, 4);
            out[4] = static_cast<char>(v[1]);
            return out;
        }
    }
    ThrowInvalidArgument(GB_GP(const char, 0x140be0630));
}

// 0x14016aed0: ENet Update mapped read.
u32 sub_14016aed0(char* const* functor, const i32* key) {
    i32 k = *key;
    char* o = *functor;
    if (k == 0xa1) return GB_FIELD(u8, o, 0x32a6);
    if (k == 0xb0) return GB_FIELD(u32, o, 0x1308);
    ThrowOutOfRange(GB_GP(const char, 0x140be0651));
}

// 0x14016af60: ENet Update mapped write.
u32 sub_14016af60(char* const* functor, const i32* key, const i32* size, const u64* value) {
    u64 v = *value;
    char* o = *functor;
    i32 s = *size;
    i32 k = *key;
    if (k == 0xa1 && s == 1) {
        GB_FIELD(u8, o, 0x32a6) = (v != 0);
        return static_cast<u32>(k);
    }
    if (k == 0xb0 && s == 4) {
        GB_FIELD(u32, o, 0x1308) = static_cast<u32>(v);
        return static_cast<u32>(k);
    }
    ThrowOutOfRange(GB_GP(const char, 0x140be0669));
}

// 0x14016b000: ENet Kill mapped read.
u32 sub_14016b000(char* const* functor, const i32* key) {
    i32 k = *key;
    char* o = *functor;
    if (k == 0xa1) return GB_FIELD(u8, o, 0x32a6);
    if (k == 0xb0) return GB_FIELD(u32, o, 0x1308);
    ThrowOutOfRange(GB_GP(const char, 0x140be0682));
}

// 0x14016b090: ENet Kill mapped write.
char* sub_14016b090(char* const* functor, const i32* key, const i32* size, const u64* value) {
    u64 v = *value;
    char* o = *functor;
    if (*key == 0xa1 && *size == 1) {
        GB_FIELD(u8, o, 0x32a6) = (v != 0);
        return o;
    }
    ThrowOutOfRange(GB_GP(const char, 0x140be0698));
}

// 0x14016b110: ENet mapped read (peer state flag at +0xf50).
u32 sub_14016b110(char* const* functor, const i32* key) {
    char* o = *functor;
    if (*key == 0x90) return GB_FIELD(u32, o, 0xf50);
    ThrowOutOfRange(GB_GP(const char, 0x140be06af));
}

// 0x14016b180: ENet mapped store.
void sub_14016b180(char* const* functor, const i32* key, const i32* size, const i32* value) {
    i32 s = *size;
    i32 v = *value;
    i32 k = *key;
    char* o = *functor;
    bool s4 = (s == 4);
    if (k == 0x90 && s4) {
        if (v == 3) {
            GB_FIELD(i32, o, 0xf50) = 3;
            return;
        }
    } else if (k == 0x84 && s4) {
        if (v == 0) {
            GB_FIELD(void*, o, 0xf48) = nullptr;
            return;
        }
    } else if (k == 0xb0 && s4) {
        if (v == 0) {
            GB_FIELD(i32, o, 0x1308) = 0;
            return;
        }
    } else if ((s == 1) & (v == 0) && k == 0xa1) {
        GB_FIELD(u8, o, 0x32a6) = 0;
        return;
    } else if ((v == 1) & (s == 2) && k == 0xa0) {
        GB_FIELD(u8, o, 0x11d9) = 1;
        GB_FIELD(u8, o, 0x32a6) = 0;
        return;
    }
    ThrowOutOfRange(GB_GP(const char, 0x140be06c0));
}

// 0x14016b2c0 / 0x14016b2d0: log a C string with "%s".
u64 sub_14016b2c0(void* /*functor*/, const char* const* s) {
    return sub_1405c0d60(GB_GP(const char, 0x140be0580), *s);
}
u64 sub_14016b2d0(void* /*functor*/, const char* const* s) {
    return sub_1405c0d60(GB_GP(const char, 0x140be0580), *s);
}

// 0x14016b2e0: forwards the functor itself.
u64 sub_14016b2e0(void* functor, const u64* a2, const u32* a3, void* a4) {
    return sub_140133150(functor, *a2, *a3, a4);
}

// 0x14016b2f0: NOT HOOKED.  The original catches `const std::exception&`
// (LSDA type-table entry -> typeinfo 0x140ba6cc0).  On this PE target GCC
// emits the std::exception typeinfo COMDAT in every TU, which needs
// `vtable for __cxxabiv1::__class_type_info`, not yet mapped to the original
// (work/runtime_symbols.tsv).  Enable once that symbol is mapped.
#if defined(GB_HAVE_CLASS_TYPE_INFO_VTABLE)
// 0x14016b2f0: handle a received buffer (<= 16 MiB); std::exception is
// reported through the error sink at owner+0x2ecc.
u64 sub_14016b2f0(char* const* functor, const char* ev) {
    char* rec = GB_FIELD(char*, ev, 0x10);
    u64 size = GB_FIELD(u64, rec, 0x18);
    if (size > 0x1000000) return reinterpret_cast<u64>(rec);
    try {
        return sub_14013cd50(*functor, GB_FIELD(void*, rec, 0x10), size);
    } catch (const std::exception& e) {
        char* o = *functor;
        sub_140b70cc0(o, o + 0x2ecc, GB_GP(const char, 0x140be06d8), &e, 1);
    }
    return 0;
}

#endif

// 0x14016b370
u64 sub_14016b370(char* const* f, const u8* a2, const u32* a3, void* a4) {
    return sub_140134a70(*f, *a2, *a3, a4);
}

// 0x14016b380 / 0x14016b3a0
u64 sub_14016b380(void* /*functor*/, char** const* a2, const u32* a3, void* a4) {
    return sub_1407db1f0(*a3, **a2 + 0x110, const_cast<u32*>(a3), a4);
}
u64 sub_14016b3a0(void* /*functor*/, char** const* a2, const u32* a3, void* a4) {
    return sub_1407db1f0(*a3, **a2 + 0x110, const_cast<u32*>(a3), a4);
}

// 0x14016b3c0 / 0x14016bcd0: disconnect the server peer (+0xf48).
void sub_14016b3c0(char* const* functor) {
    char* peer = GB_FIELD(char*, *functor, 0xf48);
    if (peer == nullptr) return;
    PeerDisconnect<false>(peer);
}
void sub_14016bcd0(char* const* functor) {
    char* peer = GB_FIELD(char*, *functor, 0xf48);
    if (peer == nullptr) return;
    PeerDisconnect<false>(peer);
}

// 0x14016b760: enet_peer_disconnect(peer, data) with data required to be 0.
void sub_14016b760(void* /*functor*/, char* const* peer_p, const i32* data) {
    char* peer = *peer_p;
    if (*data != 0) ThrowOutOfRange(GB_GP(const char, 0x140be06fc));
    PeerDisconnect<true>(peer);
}

// 0x14016c070 / 0x14016c080
u64 sub_14016c070(char* const* f, void* a2, void* a3, void* a4) { return sub_140134770(*f, a2, a3, a4); }
u64 sub_14016c080(char* const* f, void* a2, void* a3, void* a4) { return sub_140133b40(*f, a2, a3, a4); }

// 0x14016c090
char* sub_14016c090(char* const* f, void* a2, void* a3, void* a4) {
    sub_140133b40(*f, a2, a3, a4);
    char* o = *f;
    GB_FIELD(i32, o, 0x1550) += 1;
    GB_FIELD(i32, o, 0xa28) = 9;
    GB_FIELD(u8, o, 0x32a6) = 0;
    return o;
}

// 0x14016c0d0: schedule an ENet reconnect.
u64 sub_14016c0d0(char* const* functor, void* const* owner, const u64* queue, const i32* a4,
                  void* a5, const u64* a6, const i32* a7) {
    i32 esi = *a4;
    u64 q = *queue;
    void* own = *owner;
    i32 ebx = *a7;
    u64 extra = *a6;
    char* o = nullptr;
    if (GB_G(void*, 0x140d04a50) != own || (o = *functor, GB_FIELD(u64, o, 0x9a8) != q) ||
        extra != 0)
        ThrowLogicError(GB_GP(const char, 0x140be0718));
    GB_FIELD(i32, o, 0xa28) = 8;
    GB_FIELD(u8, o, 0x9b0) = 1;
    GB_FIELD(u8, o, 0x32a5) = 0;
    GB_FIELD(i32, o, 0x9c0) = ebx;
    char* cfg = static_cast<char*>(sub_140008d50());
    o = *functor;
    GB_FIELD(u32, o, 0x9bc) = (ebx != 0) ? GB_FIELD(u32, cfg, 0x1d4) : GB_FIELD(u32, cfg, 0x1cc);
    GB_FIELD(i32, o, 0x9b4) += 1;
    void* target = GB_FIELD(void*, o, 0x9a8);
    GB_FIELD(i32, o, 0x9c4) = esi;
    {
        RawStdFunction fn{{0, 0}, GB_G(StdFunctionManager, 0x140be3108),
                          reinterpret_cast<void*>(&sub_14015e600)};
        FunctionGuard g{&fn};
        sub_1403fc170(target, esi, a5, nullptr, ebx, &fn);
    }
    char* env = getenv(GB_GP(const char, 0x140be073c));
    if (env == nullptr) return 0;
    o = *functor;
    u32 peer_set = GB_FIELD(void*, o, 0xf48) != nullptr;
    return sub_140305160(GB_GP(const char, 0x140be0758), ebx, esi, GB_FIELD(u32, o, 0x1308),
                         static_cast<u32>(GB_FIELD(u8, o, 0x11d9)),
                         static_cast<u32>(GB_FIELD(u8, o, 0x32a6)), peer_set);
}

// 0x14016c2d0: devirtualized reset of a singleton (slot 0x50 / 0x30).
u64 sub_14016c2d0(void* /*a1*/) {
    char* o = static_cast<char*>(sub_14030d300());
    void* const* vt = GB_FIELD(void* const*, o, 0x0);
    void* f50 = vt[0x50 / 8];
    if (f50 != GB_GP(void, 0x1405c0820)) return reinterpret_cast<u64 (*)(void*)>(f50)(o);
    void* x = GB_FIELD(void*, o, 0x30);
    if (x == nullptr) return reinterpret_cast<u64>(o);
    void* f30 = vt[0x30 / 8];
    if (f30 != GB_GP(void, 0x1404b42f0)) reinterpret_cast<void (*)(void*, void*)>(f30)(o, x);
    GB_FIELD(void*, o, 0x30) = nullptr;
    return reinterpret_cast<u64>(
        sub_140acf670(o + 0x8, 0, GB_FIELD(u64, o, 0x10), GB_GP(const char, 0x140be07b0), 0));
}

// 0x14016c360: forwards the functor itself.
u64 sub_14016c360(void* functor, const u32* a2, void* a3, void* a4) {
    return sub_140135750(functor, *a2, a3, a4);
}

}  // namespace gt::enet

GB_HOOK(0x140169ef0, gt::enet::sub_140169ef0)
GB_HOOK(0x14016a1f0, gt::enet::sub_14016a1f0)
GB_HOOK(0x14016a4f0, gt::enet::sub_14016a4f0)
GB_HOOK(0x14016a500, gt::enet::sub_14016a500)
GB_HOOK(0x14016a510, gt::enet::sub_14016a510)
GB_HOOK(0x14016a520, gt::enet::sub_14016a520)
GB_HOOK(0x14016a790, gt::enet::sub_14016a790)
GB_HOOK(0x14016a890, gt::enet::sub_14016a890)
GB_HOOK(0x14016a8a0, gt::enet::sub_14016a8a0)
GB_HOOK(0x14016a960, gt::enet::sub_14016a960)
GB_HOOK(0x14016a980, gt::enet::sub_14016a980)
GB_HOOK(0x14016a9a0, gt::enet::sub_14016a9a0)
GB_HOOK(0x14016a9f0, gt::enet::sub_14016a9f0)
GB_HOOK(0x14016aa40, gt::enet::sub_14016aa40)
GB_HOOK(0x14016ab60, gt::enet::sub_14016ab60)
GB_HOOK(0x14016acc0, gt::enet::sub_14016acc0)
GB_HOOK(0x14016ae10, gt::enet::sub_14016ae10)
GB_HOOK(0x14016ae20, gt::enet::sub_14016ae20)
GB_HOOK(0x14016aed0, gt::enet::sub_14016aed0)
GB_HOOK(0x14016af60, gt::enet::sub_14016af60)
GB_HOOK(0x14016b000, gt::enet::sub_14016b000)
GB_HOOK(0x14016b090, gt::enet::sub_14016b090)
GB_HOOK(0x14016b110, gt::enet::sub_14016b110)
GB_HOOK(0x14016b180, gt::enet::sub_14016b180)
GB_HOOK(0x14016b2c0, gt::enet::sub_14016b2c0)
GB_HOOK(0x14016b2d0, gt::enet::sub_14016b2d0)
GB_HOOK(0x14016b2e0, gt::enet::sub_14016b2e0)
GB_HOOK(0x14016b370, gt::enet::sub_14016b370)
GB_HOOK(0x14016b380, gt::enet::sub_14016b380)
GB_HOOK(0x14016b3a0, gt::enet::sub_14016b3a0)
GB_HOOK(0x14016b3c0, gt::enet::sub_14016b3c0)
GB_HOOK(0x14016b760, gt::enet::sub_14016b760)
GB_HOOK(0x14016bcd0, gt::enet::sub_14016bcd0)
GB_HOOK(0x14016c070, gt::enet::sub_14016c070)
GB_HOOK(0x14016c080, gt::enet::sub_14016c080)
GB_HOOK(0x14016c090, gt::enet::sub_14016c090)
GB_HOOK(0x14016c0d0, gt::enet::sub_14016c0d0)
GB_HOOK(0x14016c2d0, gt::enet::sub_14016c2d0)
GB_HOOK(0x14016c360, gt::enet::sub_14016c360)
