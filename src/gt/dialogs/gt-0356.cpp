// Batch gt-0356 (index 355): gt-app functions at 0x1405a23b0..0x1405ac51b.
// Translated from rebuild-asm/text/chunks/1405a23b0.asm and the ida-full
// Hex-Rays output (assembly used as the reference wherever they differ).
//
// Contents:
//   * 0x1405a9910 / 0x1405a9bd0  : identical "clear to black and draw" helpers
//   * 0x1405a9960                : sample a grid of points (step 2.0) into a vector<int>
//   * 0x1405a9c20                : wait until the native clock advanced (self-test helper,
//                                  throws "transition native clock advances")
//   * 0x1405abc20..0x1405ac1a0   : std::function managers/invokers of the lambdas of
//                                  gt::(anon)::VerifyDialogInsertionHandoff() (RTTI names)
//   * 0x1405abd70                : ENet reliable outgoing command sender (code shape of
//                                  enet_protocol_check_outgoing_commands' reliable path
//                                  in zpl-enet 2.x; host/peer offsets observed below)
//   * 0x1405ac220                : uninitialized copy of a 136-byte record
//                                  {4 x std::string, uint8} (strings copied by hand
//                                  exactly like the inlined basic_string copy ctor)
// The five large self-test bodies (0x1405a23b0, 0x1405a4100, 0x1405a6030, 0x1405a75d0,
// 0x1405a9d40) are not converted in this pass (see manifest).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_355_types.hpp"

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                 // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);         // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                 // __cxa_allocate_exception
void sub_140af2410(void* e);                             // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140abd5c0(void* e, const char* what);           // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* e);                             // std::runtime_error::~runtime_error
[[noreturn]] void sub_140b99a30(const char* what);       // std::__throw_length_error
void* memcpy(void* dst, const void* src, std::size_t n);  // import thunk 0x1409e1470
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // basic_string::_M_create

// original code
std::uint64_t sub_1405e3160();
void sub_14058fcb0(void* p);
std::int32_t sub_14058db40(float x, float y);
void* sub_1405faf30(float* out_xy, void* a, void* in_out);
void* sub_1405fa930(void* inout, void* a);
void* sub_140008d50();
void sub_1400111d0(void* self);
void sub_140597490(void* a, void* b);
std::uint64_t sub_14029f8f0(void* a, const void* str, void* c, std::uint64_t d, std::int32_t e,
                            void* f);
}

namespace gt::dialogs {

namespace {

using GlClearColorFn = void (*)(float, float, float, float);
using GlClearFn = void (*)(std::uint32_t);

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// operator delete of a freshly allocated object whose constructor threw.
struct NewGuard {
    void* p;
    std::uint64_t size;
    ~NewGuard() {
        if (p != nullptr) sub_140af1ff0(p, size);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140abd5c0(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// glClearColor(0,0,0,1); glClear(GL_COLOR_BUFFER_BIT); draw; check.
inline std::uint64_t ClearAndDraw(void*** self) {
    sub_1405e3160();
    GB_G(GlClearColorFn, 0x140df4da8)(0.0f, 0.0f, 0.0f, GB_G(float, 0x140c89d64));
    GB_G(GlClearFn, 0x140df4da0)(0x4000);
    sub_14058fcb0(**self);
    return sub_1405e3160();
}

}  // namespace

// 0x1405a9910
std::uint64_t sub_1405a9910(void*** self) { return ClearAndDraw(self); }

// 0x1405a9bd0 (byte-identical body)
std::uint64_t sub_1405a9bd0(void*** self) { return ClearAndDraw(self); }

// 0x1405a9960: clear+draw, then sample every 2 units starting at 1.0 inside the
// extent returned by sub_1405fa930 and collect sub_14058db40(origin + offset).
IntVector* sub_1405a9960(IntVector* result, void*** self, void* src) {
    sub_1405e3160();
    GB_G(GlClearColorFn, 0x140df4da8)(0.0f, 0.0f, 0.0f, GB_G(float, 0x140c89d64));
    GB_G(GlClearFn, 0x140df4da0)(0x4000);
    sub_14058fcb0(**self);
    sub_1405e3160();

    result->end_of_storage = nullptr;
    result->begin = nullptr;
    result->end = nullptr;

    struct VecGuard {
        IntVector* v;
        ~VecGuard() {
            if (v != nullptr && v->begin != nullptr)
                sub_140af1ff0(v->begin, static_cast<std::uint64_t>(
                                            reinterpret_cast<char*>(v->end_of_storage) -
                                            reinterpret_cast<char*>(v->begin)));
        }
    } guard{result};

    float extent[2];  // [rsp+0x20]
    float origin[2];  // [rsp+0x28]
    *reinterpret_cast<std::uint64_t*>(extent) = 0;
    sub_1405faf30(origin, src, extent);
    sub_1405fa930(extent, src);

    const float one = GB_G(float, 0x140c89d64);
    const float h = extent[1];
    const float w = extent[0];
    float y = one;
    if (h > one) {
        if (!(w > one)) {
            do {
                y = y + GB_G(float, 0x140c89d3c);
            } while (h > y);
        } else {
            const float step = GB_G(float, 0x140c89d3c);
            do {
                float x = one;
                do {
                    std::int32_t v = sub_14058db40(origin[0] + x, origin[1] + y);
                    std::int32_t* finish = result->end;
                    if (finish != result->end_of_storage) {
                        x = x + step;
                        *finish = v;
                        result->end = finish + 1;
                    } else {
                        std::int32_t* old = result->begin;
                        std::int64_t bytes = reinterpret_cast<char*>(finish) -
                                             reinterpret_cast<char*>(old);
                        std::uint64_t n = static_cast<std::uint64_t>(bytes >> 2);
                        if (n == 0x1fffffffffffffffull)
                            sub_140b99a30(GB_GP(const char, 0x140c89309));  // "vector::_M_realloc_append"
                        std::uint64_t grow = (n != 0) ? n : 1;
                        std::uint64_t cap = n + grow;
                        if (cap > 0x1fffffffffffffffull) cap = 0x1fffffffffffffffull;
                        std::uint64_t cap_bytes = cap * 4;
                        char* mem = static_cast<char*>(sub_140af2030(cap_bytes));
                        *reinterpret_cast<std::int32_t*>(mem + bytes) = v;
                        if (bytes != 0) memcpy(mem, old, static_cast<std::uint64_t>(bytes));
                        char* new_end = mem + bytes + 4;
                        if (old != nullptr)
                            sub_140af1ff0(old, static_cast<std::uint64_t>(
                                                   reinterpret_cast<char*>(result->end_of_storage) -
                                                   reinterpret_cast<char*>(old)));
                        x = x + step;
                        result->begin = reinterpret_cast<std::int32_t*>(mem);
                        result->end = reinterpret_cast<std::int32_t*>(new_end);
                        result->end_of_storage = reinterpret_cast<std::int32_t*>(mem + cap_bytes);
                    }
                } while (w > x);
                y = y + step;
            } while (h > y);
        }
    }
    guard.v = nullptr;
    return result;
}

// 0x1405a9c20: pump sub_140597490 until the app clock advanced by at least
// `delta` (1000 attempts, then throws "transition native clock advances").
std::uint32_t sub_1405a9c20(ClockWaitClosure* self, std::uint32_t delta) {
    char* app = static_cast<char*>(sub_140008d50());
    char* app2 = static_cast<char*>(sub_140008d50());
    std::uint32_t start;
    if (GB_FIELD(std::uint8_t, app2, 0x1e4) != 0)
        start = GB_FIELD(std::uint32_t, app, 0x1cc);
    else
        start = GB_FIELD(std::uint32_t, app, 0x1d4);

    void** slot = GB_G(void**, 0x140d04b70);  // -> qword_140DEC030 (lazy singleton)
    std::int32_t tries = 1000;
    for (;;) {
        char* obj = static_cast<char*>(*slot);
        if (obj == nullptr) {
            obj = static_cast<char*>(sub_140af2030(0x115f0));
            {
                NewGuard g{obj, 0x115f0};
                sub_1400111d0(obj);
                g.p = nullptr;
            }
            *slot = obj;
        }
        std::uint32_t elapsed;
        if (GB_FIELD(std::uint8_t, obj, 0x1e4) == 0)
            elapsed = GB_FIELD(std::uint32_t, obj, 0x1d4) - start;
        else
            elapsed = GB_FIELD(std::uint32_t, obj, 0x1cc) - start;
        if (elapsed >= delta) return elapsed;
        if (--tries == 0)
            ThrowRuntimeError(GB_GP(const char, 0x140c89328));  // "transition native clock advances"
        sub_140597490(*self->target, self->arg);
    }
}

// ---- std::function plumbing of VerifyDialogInsertionHandoff() lambdas ----

// 0x1405abc20: invoker; ++*counter; return *flag.
std::uint8_t sub_1405abc20(CounterFlagLambda* fn) {
    ++*fn->counter;
    return *fn->flag;
}

// 0x1405abc30: _M_manager, lambda()#1 (16-byte local capture)
std::int64_t sub_1405abc30(void** dest, void* src, std::int32_t op) {
    if (op != 0) {
        if (op == 1) {
            *dest = src;
        } else if (op == 2) {
            reinterpret_cast<std::uint64_t*>(dest)[0] = static_cast<std::uint64_t*>(src)[0];
            reinterpret_cast<std::uint64_t*>(dest)[1] = static_cast<std::uint64_t*>(src)[1];
        }
        return 0;
    }
    *dest = GB_GP(void, 0x140c8ba70);
    return 0;
}

// 0x1405abc70: invoker returning true
std::uint32_t sub_1405abc70() { return 1; }

// 0x1405abc80: _M_manager, lambda()#5 (no capture)
std::int64_t sub_1405abc80(void** dest, void* src, std::int32_t op) {
    if (op != 0) {
        if (op == 1) *dest = src;
        return 0;
    }
    *dest = GB_GP(void, 0x140c8ba60);
    return 0;
}

// 0x1405abcb0: invoker; owner->+0x1f8 non-null with non-zero first qword and !owner->+0x238.
std::uint32_t sub_1405abcb0(void** fn) {
    char* owner = static_cast<char*>(*fn);
    std::uint64_t* p = GB_FIELD(std::uint64_t*, owner, 0x1f8);
    if (p != nullptr && *p != 0) return static_cast<std::uint8_t>(GB_FIELD(std::uint8_t, owner, 0x238) ^ 1);
    return 0;
}

// 0x1405abce0: _M_manager, lambda()#4 (8-byte local capture)
std::int64_t sub_1405abce0(void** dest, void** src, std::int32_t op) {
    if (op != 0) {
        if (op == 1) {
            *dest = src;
        } else if (op == 2) {
            *dest = *src;
        }
        return 0;
    }
    *dest = GB_GP(void, 0x140c8ba50);
    return 0;
}

// 0x1405abd20: empty invoker
void sub_1405abd20() {}

// 0x1405abd30: _M_manager, lambda(std::string const&)#2 (no capture)
std::int64_t sub_1405abd30(void** dest, void* src, std::int32_t op) {
    if (op != 0) {
        if (op == 1) *dest = src;
        return 0;
    }
    *dest = GB_GP(void, 0x140c8ba40);
    return 0;
}

// 0x1405abd60: invoker; ++*counter (rax = counter pointer)
std::int32_t* sub_1405abd60(std::int32_t** fn) {
    std::int32_t* c = *fn;
    ++*c;
    return c;
}

// 0x1405ac110: _M_manager, lambda(std::string const&)#3 (24-byte heap capture)
std::int64_t sub_1405ac110(void** dest, void** src, std::int32_t op) {
    if (op != 0) {
        if (op == 1) {
            *dest = *src;
        } else if (op == 2) {
            std::uint64_t* from = static_cast<std::uint64_t*>(*src);
            std::uint64_t* p = static_cast<std::uint64_t*>(sub_140af2030(0x18));
            p[0] = from[0];
            p[1] = from[1];
            p[2] = from[2];
            *dest = p;
        } else if (op == 3) {
            if (*dest != nullptr) sub_140af1ff0(*dest, 0x18);
        }
        return 0;
    }
    *dest = GB_GP(void, 0x140c8ba30);
    return 0;
}

// 0x1405ac1a0: invoker of lambda(std::string const&)#3
std::uint64_t sub_1405ac1a0(FollowUpCapture** fn, const void* str) {
    FollowUpCapture* c = *fn;
    std::uint64_t r = sub_14029f8f0(c->a, str, c->b, 0, 0, *c->c);
    if (static_cast<std::uint8_t>(r) == 0)
        ThrowRuntimeError(GB_GP(const char, 0x140c89da0));  // "follow-up dialog opens"
    return r;
}

// 0x1405ac220: std::__uninitialized_copy of StringRecord4 [first, last) to out.
namespace {
inline void CopyString(RawStr* dst, const RawStr* src) {
    char* buf = dst->local;
    dst->ptr = buf;
    const char* s = src->ptr;
    std::uint64_t len = src->size;
    if (len > 0xf) {
        buf = sub_140ad2550(dst, &len, 0);
        dst->ptr = buf;
        dst->capacity = len;
    }
    if (len == 0) {
        buf[0] = s[0];
        dst->size = len;
        return;
    }
    std::uint64_t n = len + 1;
    if (n == 0) {
        dst->size = ~0ull;
        return;
    }
    memcpy(buf, s, n);
    dst->size = len;
}
}  // namespace

StringRecord4* sub_1405ac220(const StringRecord4* first, const StringRecord4* last, StringRecord4* out) {
    while (first != last) {
        CopyString(&out->s0, &first->s0);
        CopyString(&out->s1, &first->s1);
        CopyString(&out->s2, &first->s2);
        CopyString(&out->s3, &first->s3);
        out->flag = first->flag;
        ++first;
        ++out;
    }
    return out;
}

}  // namespace gt::dialogs

namespace gt::enet {

// 0x1405abd70: send reliable outgoing commands of `peer` into `host`'s command and
// buffer arrays. Returns 1 when nothing was sent ("can ping").
// layout (host): +0xa0 u32 serviceTime, +0xb8 u32 continueSending, +0xc0 u64 packetSize,
//   +0xc8 u16 headerFlags, +0xca commands[] (48 bytes each, end +0x6ca),
//   +0x6d0 u64 commandCount, +0x6d8 buffers[] (16 bytes each), +0xae8 u64 bufferCount
// layout (peer): +0x48 channels (80 bytes each), +0x50 u64 channelCount, +0x90 u32,
//   +0x9c u32, +0xa0 u64, +0xb8 u32, +0xd8 u32, +0xf4 u32, +0xf8 u32, +0xfc u32 mtu,
//   +0x100 u32, +0x104 u32 reliableDataInTransit, +0x120 sentReliable list,
//   +0x140 outgoing list
// layout (command): +0 next, +8 prev, +0x10 u16 reliableSeq, +0x14 u32, +0x18 u32,
//   +0x1c u32, +0x20 u32 fragmentOffset, +0x24 u16 fragmentLength, +0x26 u16 sendAttempts,
//   +0x28 protocol command (48 bytes; +0x28 u8 command, +0x29 u8 channelID), +0x58 packet
std::int32_t sub_1405abd70(char* host, char* peer) {
    std::int32_t can_ping = 1;
    char* command = host + 0xca + 0x30 * GB_FIELD(std::uint64_t, host, 0x6d0);
    char* buffer = host + 0x6d8 + 0x10 * GB_FIELD(std::uint64_t, host, 0xae8);
    char* const outgoing = peer + 0x140;
    char* cur = GB_FIELD(char*, peer, 0x140);
    if (cur != outgoing) {
        std::int32_t window_exceeded = 0;
        std::int32_t window_wrap = 0;
        char* const command_end = host + 0x6ca;
        char* const buffer_end = host + 0xae8;
        char* const sent = peer + 0x120;
        for (;;) {
            std::uint32_t seq = GB_FIELD(std::uint16_t, cur, 0x10);
            std::uint64_t channel_id = GB_FIELD(std::uint8_t, cur, 0x29);
            std::uint32_t window = seq >> 12;
            char* channel;
            bool skip_wrap = false;
            if (channel_id < GB_FIELD(std::uint64_t, peer, 0x50)) {
                channel = reinterpret_cast<char*>(
                    channel_id * 80 + reinterpret_cast<std::uintptr_t>(GB_FIELD(char*, peer, 0x48)));
                if (channel != nullptr) {
                    if (window_wrap != 0) {
                        skip_wrap = true;
                    } else if (static_cast<std::uint16_t>((seq & 0xfff) | GB_FIELD(std::uint16_t, cur, 0x26)) == 0) {
                        std::uint32_t prev = (window + 15) & 15;
                        if (GB_FIELD(std::uint16_t, channel, 6 + 2 * prev) > 0xfff) {
                            skip_wrap = true;
                        } else {
                            std::uint32_t mask = (0xffu >> (16 - window)) | (0xffu << window);
                            if ((mask & GB_FIELD(std::uint16_t, channel, 4)) != 0) skip_wrap = true;
                        }
                    }
                }
            } else {
                channel = nullptr;
            }
            if (skip_wrap) {
                cur = GB_FIELD(char*, cur, 0);
                window_wrap = 1;
                if (cur == outgoing) break;
                continue;
            }

            char* packet = GB_FIELD(char*, cur, 0x58);
            if (packet != nullptr) {
                bool exceeded = window_exceeded != 0;
                if (!exceeded) {
                    std::uint32_t ws = (GB_FIELD(std::uint32_t, peer, 0xb8) * GB_FIELD(std::uint32_t, peer, 0x100)) >> 5;
                    std::uint32_t mtu = GB_FIELD(std::uint32_t, peer, 0xfc);
                    std::uint32_t need = GB_FIELD(std::uint16_t, cur, 0x24) + GB_FIELD(std::uint32_t, peer, 0x104);
                    if (ws < mtu) ws = mtu;
                    if (ws < need) exceeded = true;
                }
                if (exceeded) {
                    window_exceeded = 1;
                    cur = GB_FIELD(char*, cur, 0);
                    if (cur == outgoing) break;
                    continue;
                }
            }

            // room for one more command and (up to) two buffers?
            std::uint64_t command_size;
            if (command >= command_end || buffer + 0x10 >= buffer_end) goto full;
            {
                std::uint32_t kind = GB_FIELD(std::uint8_t, cur, 0x28) & 0xf;
                command_size = GB_G(std::uint64_t*, 0x140d09820)[kind];
                std::uint64_t mtu = GB_FIELD(std::uint32_t, peer, 0xfc);
                std::uint64_t packet_size = GB_FIELD(std::uint64_t, host, 0xc0);
                if (mtu - packet_size < command_size) goto full;
                if (packet != nullptr &&
                    static_cast<std::uint16_t>(static_cast<std::uint32_t>(mtu) - static_cast<std::uint32_t>(packet_size)) <
                        static_cast<std::uint16_t>(GB_FIELD(std::uint16_t, cur, 0x24) + static_cast<std::uint32_t>(command_size)))
                    goto full;
            }
            {
                char* next = GB_FIELD(char*, cur, 0);
                std::uint16_t attempts = GB_FIELD(std::uint16_t, cur, 0x26);
                if (channel != nullptr && attempts == 0) {
                    GB_FIELD(std::uint16_t, channel, 4) |= static_cast<std::uint16_t>(1u << window);
                    GB_FIELD(std::uint16_t, channel, 6 + 2 * window) += 1;
                }
                std::uint32_t rtt = GB_FIELD(std::uint32_t, cur, 0x18);
                GB_FIELD(std::uint16_t, cur, 0x26) = static_cast<std::uint16_t>(attempts + 1);
                if (rtt == 0) {
                    rtt = GB_FIELD(std::uint32_t, peer, 0xf4) + 4 * GB_FIELD(std::uint32_t, peer, 0xf8);
                    GB_FIELD(std::uint32_t, cur, 0x18) = rtt;
                    GB_FIELD(std::uint32_t, cur, 0x1c) = GB_FIELD(std::uint32_t, peer, 0xd8) * rtt;
                }
                if (GB_FIELD(char*, peer, 0x120) == sent)
                    GB_FIELD(std::uint32_t, peer, 0x90) = rtt + GB_FIELD(std::uint32_t, host, 0xa0);

                // list remove + insert at end of sentReliableCommands
                char* prev = GB_FIELD(char*, cur, 8);
                GB_FIELD(char*, prev, 0) = next;
                GB_FIELD(char*, next, 8) = prev;
                char* tail = GB_FIELD(char*, peer, 0x128);
                GB_FIELD(char*, cur, 0) = sent;
                GB_FIELD(char*, cur, 8) = tail;
                GB_FIELD(char*, tail, 0) = cur;
                std::uint32_t service_time = GB_FIELD(std::uint32_t, host, 0xa0);
                GB_FIELD(char*, peer, 0x128) = cur;
                GB_FIELD(std::uint32_t, cur, 0x14) = service_time;

                GB_FIELD(char*, buffer, 8) = command;
                GB_FIELD(std::uint64_t, buffer, 0) = command_size;
                GB_FIELD(std::uint16_t, host, 0xc8) |= 0x8000;
                GB_FIELD(std::uint64_t, host, 0xc0) += command_size;
                for (int i = 0; i < 6; ++i)
                    reinterpret_cast<std::uint64_t*>(command)[i] = reinterpret_cast<std::uint64_t*>(cur + 0x28)[i];
                if (packet != nullptr) {
                    buffer += 0x20;
                    GB_FIELD(char*, buffer, -0x8) =
                        GB_FIELD(char*, packet, 0x10) + GB_FIELD(std::uint32_t, cur, 0x20);
                    std::uint64_t frag = GB_FIELD(std::uint16_t, cur, 0x24);
                    GB_FIELD(std::uint64_t, buffer, -0x10) = frag;
                    GB_FIELD(std::uint64_t, host, 0xc0) += frag;
                    GB_FIELD(std::uint32_t, peer, 0x104) += static_cast<std::uint32_t>(frag);
                } else {
                    buffer += 0x10;
                }
                GB_FIELD(std::uint32_t, peer, 0x9c) += 1;
                command += 0x30;
                cur = next;
                can_ping = 0;
                GB_FIELD(std::uint64_t, peer, 0xa0) += 1;
                if (cur == outgoing) break;
                continue;
            }
        full:
            GB_FIELD(std::uint32_t, host, 0xb8) = 1;
            can_ping = 0;
            break;
        }
    }
    GB_FIELD(std::uint64_t, host, 0x6d0) =
        static_cast<std::uint64_t>((command - (host + 0xca)) >> 4) * 0xaaaaaaaaaaaaaaabull;
    GB_FIELD(std::uint64_t, host, 0xae8) = static_cast<std::uint64_t>((buffer - (host + 0x6d8)) >> 4);
    return can_ping;
}

}  // namespace gt::enet

GB_HOOK(0x1405a9910, gt::dialogs::sub_1405a9910)
GB_HOOK(0x1405a9960, gt::dialogs::sub_1405a9960)
GB_HOOK(0x1405a9bd0, gt::dialogs::sub_1405a9bd0)
GB_HOOK(0x1405a9c20, gt::dialogs::sub_1405a9c20)
GB_HOOK(0x1405abc20, gt::dialogs::sub_1405abc20)
GB_HOOK(0x1405abc30, gt::dialogs::sub_1405abc30)
GB_HOOK(0x1405abc70, gt::dialogs::sub_1405abc70)
GB_HOOK(0x1405abc80, gt::dialogs::sub_1405abc80)
GB_HOOK(0x1405abcb0, gt::dialogs::sub_1405abcb0)
GB_HOOK(0x1405abce0, gt::dialogs::sub_1405abce0)
// 0x1405abd20 not hooked: 1-byte entry, next function within 5 bytes
GB_HOOK(0x1405abd30, gt::dialogs::sub_1405abd30)
GB_HOOK(0x1405abd60, gt::dialogs::sub_1405abd60)
GB_HOOK(0x1405abd70, gt::enet::sub_1405abd70)
GB_HOOK(0x1405ac110, gt::dialogs::sub_1405ac110)
GB_HOOK(0x1405ac1a0, gt::dialogs::sub_1405ac1a0)
GB_HOOK(0x1405ac220, gt::dialogs::sub_1405ac220)
