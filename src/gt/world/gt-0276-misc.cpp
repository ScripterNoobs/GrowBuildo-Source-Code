// Batch gt-0276 (index 275), part 1: small NativeWorldBackgroundSpecific
// std::function managers/invokers, member destructors, the 0x310-byte world
// packet object, an inlined enet_peer_send, an inlined ostringstream number
// formatter and the app singleton accessor at 0x1403fc610.
// Translated from the machine code (out/cache/text.dis) at 0x1403f58f0..
// 0x1403fd1dd; Hex-Rays (ida-full) used as a reading aid only.
//
// Speculative devirtualisation in the original ("if (vfn == X) { inlined X }
// else vfn(p)") is translated as the plain virtual call vfn(p): the inlined
// body is X's body, so the observable behaviour is identical.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                // __throw_bad_function_call
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void sub_140ad2440(void* dst, const void* src);                   // string::_M_assign
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                            // string::_M_replace
void sub_140acf650(void* str);                                    // string::_M_dispose
void sub_1400883a0(void* str, const char* s, std::uint64_t n);    // string::_M_construct<true>
void sub_140085a30(void* out, const char* lhs, const void* rhs);  // operator+(const char*, const string&)
void sub_140abd6b0(void* e, const void* what);                    // runtime_error(const string&)
void sub_140abd840(void* e);                                      // ~runtime_error
void sub_140001a90(void* cnt);                                    // shared count release
void sub_140001ae0(void* cnt);                                    // weak count release
// ostringstream pieces (inlined in the original)
void sub_140ae79c0(void* ios);                                    // ios_base::ios_base
void sub_140ae7a60(void* ios);                                    // ios_base::~ios_base
void sub_140ae89c0(void* ios, void* sb);                          // basic_ios::init
void sub_140ace190(void* loc);                                    // locale::locale
void sub_140ace280(void* loc);                                    // locale::~locale
void sub_140ae3bf0(void* oss);                                    // ~basic_ostringstream
void* sub_140a8cca0(void* os, std::uint32_t v);                   // ostream << unsigned
// CRT imports
void* malloc(std::uint64_t n);
[[noreturn]] void abort();
void* memcpy(void* d, const void* s, std::uint64_t n);
__declspec(dllimport) unsigned long __stdcall htonl(unsigned long v);
__declspec(dllimport) unsigned short __stdcall htons(unsigned short v);
__declspec(dllimport) unsigned long __stdcall ntohl(unsigned long v);

// original code
void sub_140191550(void* p);
void sub_1403f6690(void* p);
void sub_1403f68b0(void* p);
void sub_1403633e0(void* node);
void sub_1402c4190(void* fns);
void sub_1400111d0(void* app);
void* sub_140008d50();
void sub_140088ca0(void* owner, void* entry);
void sub_1405d25f0(void* packet, void* src);
void sub_140622750(void* entry);
void sub_140b70ef4(void* holder);
std::uint8_t sub_1405d57c0(void* store, void* name, std::uint32_t flag);
}

namespace gt::world {

namespace {

using gt::enet::RawStdFunction;
using gt::enet::RawString;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

using Manager = u64 (*)(void* dst, void* src, i32 op);

// std::function destroy (op 3) of the function at base+off; returns rax like
// the original tail position (manager result, or 0 when empty).
inline u64 D(char* base, std::uintptr_t off) {
    Manager m = F<Manager>(base, off + 0x10);
    if (m == nullptr) return 0;
    return m(base + off, base + off, 3);
}

inline void Dispose(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1403f58f0: constructor of the 0x310-byte world packet object
// (+0x08 shared count, +0x10/+0x14/+0x18 ints, five {string,...} entries and
// trailing strings).  Returns this+0x2f8 like the original.
void* PacketInit(char* a1, i32 a2, i32 a3, i32 a4) {
    std::memset(a1, 0, 16);
    struct Rel {
        char* a;
        bool armed = true;
        ~Rel() {
            if (armed) {
                void* c = F<void*>(a, 8);
                if (c != nullptr) sub_140001a90(c);
            }
        }
    } rel{a1};
    char* cnt;
    try {
        cnt = static_cast<char*>(sub_140af2030(0x18));
    } catch (...) {
        throw;
    }
    rel.armed = false;
    F<char*>(a1, 8) = cnt;
    F<u64>(cnt, 8) = 0x100000001ull;
    F<u64>(cnt, 0x10) = 0;
    F<u64>(cnt, 0) = GB_G(u64, 0x140d08500) + 0x10;
    F<char*>(a1, 0x50) = a1 + 0x60;
    F<char*>(a1, 0x98) = a1 + 0xa8;
    F<char*>(a1, 0xe0) = a1 + 0xf0;
    F<char*>(a1, 0x128) = a1 + 0x138;
    F<char*>(a1, 0x170) = a1 + 0x180;
    F<i32>(a1, 0x10) = a4;
    F<i32>(a1, 0x14) = a3;
    F<i32>(a1, 0x18) = a2;
    F<u8>(a1, 0x60) = 0;
    F<u64>(a1, 0x58) = 0;
    F<u64>(a1, 0x70) = 0;
    F<u8>(a1, 0xa8) = 0;
    F<u64>(a1, 0xa0) = 0;
    F<u32>(a1, 0x78) = 0;
    F<u64>(a1, 0xb8) = 0;
    F<u8>(a1, 0xf0) = 0;
    F<u64>(a1, 0xe8) = 0;
    F<u32>(a1, 0xc0) = 0;
    F<u64>(a1, 0x100) = 0;
    F<u8>(a1, 0x138) = 0;
    F<u64>(a1, 0x130) = 0;
    F<u32>(a1, 0x108) = 0;
    F<u64>(a1, 0x148) = 0;
    F<u8>(a1, 0x180) = 0;
    F<u64>(a1, 0x178) = 0;
    F<u32>(a1, 0x150) = 0;
    F<u64>(a1, 0x190) = 0;
    F<char*>(a1, 0x1b8) = a1 + 0x1c8;
    F<char*>(a1, 0x200) = a1 + 0x210;
    F<char*>(a1, 0x248) = a1 + 0x258;
    F<char*>(a1, 0x290) = a1 + 0x2a0;
    F<char*>(a1, 0x2c8) = a1 + 0x2d8;
    F<u8>(a1, 0x1c8) = 0;
    F<u64>(a1, 0x1c0) = 0;
    F<u32>(a1, 0x198) = 0;
    F<u64>(a1, 0x1d8) = 0;
    F<u8>(a1, 0x210) = 0;
    F<u64>(a1, 0x208) = 0;
    F<u32>(a1, 0x1e0) = 0;
    F<u64>(a1, 0x220) = 0;
    F<u8>(a1, 0x258) = 0;
    F<u64>(a1, 0x250) = 0;
    F<u32>(a1, 0x228) = 0;
    F<u64>(a1, 0x268) = 0;
    F<u8>(a1, 0x2a0) = 0;
    F<u64>(a1, 0x298) = 0;
    F<u32>(a1, 0x270) = 0;
    F<u64>(a1, 0x2b0) = 0;
    F<u8>(a1, 0x2d8) = 0;
    F<u64>(a1, 0x2d0) = 0;
    F<char*>(a1, 0x2e8) = a1 + 0x2f8;
    F<u8>(a1, 0x2f8) = 0;
    F<u64>(a1, 0x2f0) = 0;
    F<u64>(a1, 0x2c) = 0;
    F<u64>(a1, 0x308) = 0;
    std::memset(a1 + 0x2b8, 0, 16);
    return a1 + 0x2f8;
}

// ---------------------------------------------------------------------------
// 0x1403f5ba0: std::to_string-like helper through an inlined
// std::ostringstream: out = (ostringstream() << value).str().
namespace {
struct OSS {               // std::__cxx11::ostringstream, 0x180 bytes
    u64 os_vptr;           // +0x00
    u64 sb_vptr;           // +0x08
    u64 sb_ptrs[6];        // +0x10 eback gptr egptr pbase pptr epptr
    u64 sb_locale;         // +0x40
    u32 sb_mode;           // +0x48
    u32 pad_4c;
    RawString sb_str;      // +0x50
    u64 ios[0x110 / 8];    // +0x70 basic_ios<char>
};
static_assert(sizeof(OSS) == 0x180);
}  // namespace

RawString* UIntToString(RawString* out, u32 value) {
    u64 oss_vt = GB_G(u64, 0x140d08cf0);   // ostringstream vtable group
    u64 sb_base_vt = GB_G(u64, 0x140d08f30) + 0x10;  // basic_streambuf vtable
    alignas(16) OSS s;
    char* ios = reinterpret_cast<char*>(s.ios);
    sub_140ae79c0(ios);
    std::memset(ios + 0xe8, 0, 0x20);
    F<u64>(ios, 0xd8) = 0;
    F<u64>(ios, 0) = GB_G(u64, 0x140d092a0) + 0x10;
    F<u16>(ios, 0xe0) = 0;
    u64* vtt = GB_G(u64*, 0x140d07dd0);
    u64 r12 = vtt[1];
    u64 r13 = vtt[2];
    s.os_vptr = r12;
    F<u64>(&s, F<std::int64_t>(reinterpret_cast<void*>(r12), -0x18)) = r13;
    sub_140ae89c0(ios, nullptr);
    s.os_vptr = oss_vt + 0x18;
    s.sb_vptr = sb_base_vt;
    F<u64>(ios, 0) = oss_vt + 0x40;
    for (int i = 0; i < 6; ++i) s.sb_ptrs[i] = 0;
    sub_140ace190(&s.sb_locale);
    s.sb_mode = 0x10;
    s.sb_str.p = s.sb_str.buf;
    s.sb_vptr = GB_G(u64, 0x140d08cc0) + 0x10;  // basic_stringbuf vtable
    s.sb_str.buf[0] = 0;
    s.sb_str.n = 0;
    sub_140ae89c0(ios, &s.sb_vptr);
    {
        struct G {
            OSS* s;
            bool armed = true;
            ~G() {
                if (armed) sub_140ae3bf0(s);
            }
        } g{&s};
        sub_140a8cca0(&s, value);
        out->buf[0] = 0;
        out->p = out->buf;
        out->n = 0;
        struct OG {
            RawString* o;
            bool armed = true;
            ~OG() {
                if (armed) sub_140acf650(o);
            }
        } og{out};
        u64 pptr = s.sb_ptrs[4];
        if (pptr != 0) {
            u64 eg = s.sb_ptrs[2];
            u64 hi = pptr;
            if (eg >= pptr) hi = eg;
            if (eg == 0) hi = pptr;
            u64 pbase = s.sb_ptrs[3];
            sub_140acf670(out, 0, 0, reinterpret_cast<const char*>(pbase), hi - pbase);
        } else {
            sub_140ad2440(out, &s.sb_str);
        }
        og.armed = false;
        g.armed = false;
    }
    s.os_vptr = oss_vt + 0x18;
    F<u64>(ios, 0) = oss_vt + 0x40;
    Dispose(&s.sb_str);
    s.sb_vptr = GB_G(u64, 0x140d08f30) + 0x10;
    sub_140ace280(&s.sb_locale);
    s.os_vptr = r12;
    F<u64>(&s, F<std::int64_t>(reinterpret_cast<void*>(r12), -0x18)) = r13;
    F<u64>(ios, 0) = GB_G(u64, 0x140d092a0) + 0x10;
    sub_140ae7a60(ios);
    return out;
}

// ---------------------------------------------------------------------------
// 0x1403f5e90: enet_peer_send(peer, channel 0, packet) of the Growtopia ENet
// fork (inlined enet_peer_queue_outgoing_command/setup_outgoing_command, the
// enet_malloc abort path and the fork's extra 6-byte header when
// host+0x2b80 is set).  Returns 0 or -1.
i32 PeerSend(char* peer, char* packet) {
    if (F<i32>(peer, 0x40) != 5) return -1;            // ENET_PEER_STATE_CONNECTED
    if (F<u64>(peer, 0x50) == 0) return -1;            // channelCount
    char* host = F<char*>(peer, 0x10);
    u64 len = F<u64>(packet, 0x18);
    if (F<u64>(host, 0x2b70) < len) return -1;         // maximumPacketSize
    u64 mtu = F<u32>(peer, 0xfc);
    char* channel = F<char*>(peer, 0x48);
    u64 frag_len = (F<i32>(host, 0x2b80) == 0) ? mtu - 0x1c : mtu - 0x22;
    if (F<u64>(host, 0xaf0) != 0) frag_len = frag_len - 4;  // checksum
    const u64* command_sizes = GB_G(const u64*, 0x140d09810);

    if (frag_len >= len) {
        u32 flags = F<u32>(packet, 0x8);
        u16 len_reliable = 0;    // sendReliable.dataLength (stack slot; unused otherwise)
        u16 len_other = 0;       // sendUnreliable/sendUnsequenced.dataLength
        u8 unseq_flag;
        u8 cmd;
        u64 size_index;
        if ((flags & 3) == 2) {
            len_other = htons(static_cast<u16>(len));
            unseq_flag = 0x40;
            cmd = 0x49;
            size_index = 9;
        } else if ((flags & 1) != 0 || F<u16>(channel, 2) == 0xffff) {
            len_reliable = htons(static_cast<u16>(len));
            unseq_flag = 0;
            cmd = 0x86;
            size_index = 6;
        } else {
            len_other = htons(static_cast<u16>(len));
            unseq_flag = 0;
            cmd = 0x07;
            size_index = 7;
        }
        u64 data_len = F<u64>(packet, 0x18);
        char* oc = static_cast<char*>(malloc(0x60));
        if (oc == nullptr) abort();
        F<u8>(oc, 0x28) = cmd;
        F<u8>(oc, 0x29) = 0;
        F<u64>(packet, 0) += 1;                           // referenceCount
        u64 add = command_sizes[size_index] + static_cast<u16>(data_len);
        F<u16>(oc, 0x2c) = len_reliable;
        F<u32>(peer, 0x78) += static_cast<u32>(add);      // outgoingDataTotal
        F<u16>(oc, 0x2e) = len_other;
        char* ch = F<char*>(peer, 0x48);
        F<u32>(oc, 0x20) = 0;                              // fragmentOffset
        F<u16>(oc, 0x24) = static_cast<u16>(data_len);    // fragmentLength
        F<char*>(oc, 0x58) = packet;
        u16 rel;
        u16 unrel;
        if (static_cast<std::int8_t>(cmd) < 0) {
            u16 r = F<u16>(ch, 0);
            F<u16>(ch, 2) = 0;
            rel = static_cast<u16>(r + 1);
            unrel = 0;
            F<u16>(ch, 0) = rel;
        } else if (unseq_flag != 0) {
            F<u16>(peer, 0x176) = static_cast<u16>(F<u16>(peer, 0x176) + 1);
            unrel = 0;
            rel = 0;
        } else {
            u16 u = F<u16>(ch, 2);
            rel = F<u16>(ch, 0);
            unrel = static_cast<u16>(u + 1);
            F<u16>(ch, 2) = unrel;
        }
        F<u16>(oc, 0x10) = rel;
        F<u16>(oc, 0x12) = unrel;
        F<u16>(oc, 0x26) = 0;
        F<u64>(oc, 0x14) = 0;
        F<u32>(oc, 0x1c) = 0;
        F<u16>(oc, 0x2a) = htons(rel);
        u8 c = F<u8>(oc, 0x28);
        if ((c & 0xf) == 7) {
            F<u16>(oc, 0x2c) = htons(F<u16>(oc, 0x12));
            c = F<u8>(oc, 0x28);
        } else if ((c & 0xf) == 9) {
            F<u16>(oc, 0x2c) = htons(F<u16>(peer, 0x176));
            c = F<u8>(oc, 0x28);
        }
        char* list = (static_cast<std::int8_t>(c) < 0) ? peer + 0x140 : peer + 0x150;
        char* last = F<char*>(list, 8);
        F<char*>(oc, 0) = list;
        F<char*>(oc, 8) = last;
        F<char*>(last, 0) = oc;
        F<char*>(list, 8) = oc;
        return 0;
    }

    // fragmented send
    u32 fragment_count = static_cast<u32>((len + frag_len - 1) / frag_len);
    if (fragment_count > 0x100000) return -1;
    u8 command_number;
    u16 start_seq;
    if ((F<u32>(packet, 0x8) & 9) == 8 && F<u16>(channel, 2) != 0xffff) {
        start_seq = htons(static_cast<u16>(F<u16>(channel, 2) + 1));
        command_number = 0x0c;
    } else {
        start_seq = htons(static_cast<u16>(F<u16>(channel, 0) + 1));
        command_number = 0x88;
    }
    char* fragments[2];  // ENetList sentinel {next, previous}
    fragments[0] = reinterpret_cast<char*>(fragments);
    fragments[1] = reinterpret_cast<char*>(fragments);
    u64 total = F<u64>(packet, 0x18);
    if (total == 0) return 0;
    u32 fragment_number = 0;
    u32 fragment_offset = 0;
    u64 offset64 = 0;
    do {
        u64 rest = total - offset64;
        if (frag_len > rest) frag_len = rest;
        char* fr = static_cast<char*>(malloc(0x60));
        if (fr == nullptr) abort();
        F<u32>(fr, 0x20) = fragment_offset;
        F<u16>(fr, 0x24) = static_cast<u16>(frag_len);
        F<char*>(fr, 0x58) = packet;
        F<u8>(fr, 0x29) = 0;
        F<u8>(fr, 0x28) = command_number;
        F<u16>(fr, 0x2c) = start_seq;
        F<u16>(fr, 0x2e) = htons(static_cast<u16>(frag_len));
        F<u32>(fr, 0x30) = static_cast<u32>(htonl(fragment_count));
        u32 number = fragment_number;
        fragment_number = fragment_number + 1;
        F<u32>(fr, 0x34) = static_cast<u32>(htonl(number));
        F<u32>(fr, 0x38) = static_cast<u32>(htonl(F<u32>(packet, 0x18)));
        F<u32>(fr, 0x3c) = static_cast<u32>(ntohl(fragment_offset));
        char* prev = fragments[1];
        F<char*>(fr, 0) = reinterpret_cast<char*>(fragments);
        F<char*>(fr, 8) = prev;
        fragment_offset = fragment_offset + static_cast<u32>(frag_len);
        offset64 = fragment_offset;
        F<char*>(prev, 0) = fr;
        total = F<u64>(packet, 0x18);
        fragments[1] = fr;
    } while (offset64 < total);
    F<u64>(packet, 0) += fragment_number;
    char* fr = fragments[0];
    while (fr != reinterpret_cast<char*>(fragments)) {
        // enet_list_remove
        char* prev = F<char*>(fr, 8);
        char* next = F<char*>(fr, 0);
        char* chans = F<char*>(peer, 0x48);
        F<char*>(prev, 0) = next;
        F<char*>(next, 8) = prev;
        // enet_peer_setup_outgoing_command
        F<u32>(peer, 0x78) +=
            static_cast<u32>(command_sizes[F<u8>(fr, 0x28) & 0xf] + F<u16>(fr, 0x24));
        u16 rel;
        u16 unrel;
        u8 channel_id = F<u8>(fr, 0x29);
        if (channel_id == 0xff) {
            rel = static_cast<u16>(F<u16>(peer, 0x108) + 1);
            unrel = 0;
            F<u16>(peer, 0x108) = rel;
        } else {
            char* ch = chans + static_cast<u64>(channel_id) * 0x50;
            u8 c = F<u8>(fr, 0x28);
            if (static_cast<std::int8_t>(c) < 0) {
                u16 r = F<u16>(ch, 0);
                F<u16>(ch, 2) = 0;
                rel = static_cast<u16>(r + 1);
                unrel = 0;
                F<u16>(ch, 0) = rel;
            } else if ((c & 0x40) != 0) {
                F<u16>(peer, 0x176) = static_cast<u16>(F<u16>(peer, 0x176) + 1);
                unrel = 0;
                rel = 0;
            } else {
                unrel = F<u16>(ch, 2);
                if (F<u32>(fr, 0x20) == 0) {
                    unrel = static_cast<u16>(unrel + 1);
                    F<u16>(ch, 2) = unrel;
                }
                rel = F<u16>(ch, 0);
            }
        }
        F<u16>(fr, 0x10) = rel;
        F<u16>(fr, 0x12) = unrel;
        F<u16>(fr, 0x26) = 0;
        F<u64>(fr, 0x14) = 0;
        F<u32>(fr, 0x1c) = 0;
        F<u16>(fr, 0x2a) = htons(rel);
        u8 c = F<u8>(fr, 0x28);
        if ((c & 0xf) == 7) {
            F<u16>(fr, 0x2c) = htons(F<u16>(fr, 0x12));
            c = F<u8>(fr, 0x28);
        } else if ((c & 0xf) == 9) {
            F<u16>(fr, 0x2c) = htons(F<u16>(peer, 0x176));
            c = F<u8>(fr, 0x28);
        }
        char* list = (static_cast<std::int8_t>(c) < 0) ? peer + 0x140 : peer + 0x150;
        char* last = F<char*>(list, 8);
        F<char*>(fr, 0) = list;
        F<char*>(fr, 8) = last;
        F<char*>(last, 0) = fr;
        F<char*>(list, 8) = fr;
        fr = fragments[0];
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 0x1403f64a0 / 0x1403f6530 / 0x1403f6690 / 0x1403f68b0: destructors of
// aggregates of std::function members (reverse declaration order).
u64 DestroyFns5(char* s) {
    D(s, 0x88);
    D(s, 0x68);
    D(s, 0x48);
    D(s, 0x28);
    return D(s, 0x8);
}

u64 DestroyFns12(char* s) {
    for (std::uintptr_t off = 0x160;; off -= 0x20) {
        if (off == 0) return D(s, 0);
        D(s, off);
    }
}

u64 DestroyFns18(char* s) {
    for (std::uintptr_t off = 0x220;; off -= 0x20) {
        if (off == 0) return D(s, 0);
        D(s, off);
    }
}

u64 DestroyBackgroundFns(char* s) {
    sub_140191550(s + 0x870);
    D(s, 0x850);
    D(s, 0x830);
    D(s, 0x810);
    D(s, 0x7f0);
    D(s, 0x7d0);
    D(s, 0x7b0);
    D(s, 0x790);
    sub_1403f6690(s + 0x550);
    for (std::uintptr_t off = 0x528; off >= 0x1e8; off -= 0x20) D(s, off);
    for (std::uintptr_t off = 0x1c0;; off -= 0x20) {
        if (off == 0) return D(s, 0);
        D(s, off);
    }
}

// ---------------------------------------------------------------------------
// 0x1403f7960: resource lookup through the owner's virtual slot 3 (takes the
// name by value); throws std::runtime_error("WorldRenderer background
// resource missing: " + name) when it fails.
i32 RequireBackgroundResource(char* self, const RawString* name, u8 flag) {
    char* owner = F<char*>(self, 8);
    const char* src = name->p;
    using Lookup = u8 (*)(void*, void*, u32);
    Lookup fn = GB_VCALL(u8(void*, void*, u32), owner, 0x18);
    u64 n = name->n;
    RawString copy;
    copy.p = copy.buf;
    u64 cap = n;
    char* dst = copy.buf;
    u8 ok;
    {
        struct G {
            RawString* s;
            bool armed = true;
            ~G() {
                if (armed) sub_140acf650(s);
            }
        };
        if (n > 0xf) {
            dst = sub_140ad2550(&copy, &cap, 0);
            copy.p = dst;
            copy.cap = cap;
        }
        G g{&copy};
        if (cap == 0) {
            *dst = *src;
            copy.n = cap;
        } else if (cap + 1 == 0) {
            copy.n = ~0ull;
        } else {
            memcpy(dst, src, cap + 1);
            copy.n = cap;
        }
        ok = fn(owner, &copy, flag);
        g.armed = false;
        if (copy.p != copy.buf) sub_140af1ff0(copy.p, copy.cap + 1);
    }
    if (ok != 0) return 1;
    void* e = sub_140af2120(0x10);
    RawString msg;
    {
        struct EG {
            void* e;
            bool armed = true;
            ~EG() {
                if (armed) sub_140af2410(e);
            }
        } eg{e};
        sub_140085a30(&msg, GB_GP(const char, 0x140c43a00), name);
        struct MG {
            RawString* m;
            ~MG() { sub_140acf650(m); }
        } mg{&msg};
        sub_140abd6b0(e, &msg);
        eg.armed = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// ---------------------------------------------------------------------------
// 0x1403fc170: builds a world packet (kind 11, sub 2), copies six 0x48-byte
// entries and a string into it, stamps app time + a2 and hands the
// unique_ptr to a std::function<void(std::unique_ptr<Packet>&&)>.
void SubmitWorldPacket(void* src, i32 time_offset, const RawString* text, const char* entries,
                       i32 a5, RawStdFunction* sink) {
    char* pk = static_cast<char*>(sub_140af2030(0x310));
    {
        struct DelG {
            char* p;
            bool armed = true;
            ~DelG() {
                if (armed) sub_140af1ff0(p, 0x310);
            }
        } dg{pk};
        PacketInit(pk, 2, a5, 0xb);
        dg.armed = false;
    }
    if (entries != nullptr) {
        char* d = pk + 0x78;
        const char* s = entries + 0x20;
        do {
            F<u32>(d, 0) = F<u32>(s, -0x20);
            std::memcpy(d + 0x10, s - 0x10, 16);
            F<u64>(d, 8) = F<u64>(s, -0x18);
            sub_140ad2440(d + 0x20, s);
            char* trk = F<char*>(d, 0x40);
            if (trk != nullptr) sub_140088ca0(F<void*>(trk, 8), d);
            d += 0x48;
            s += 0x48;
        } while (d != pk + 0x228);
    }
    sub_140ad2440(pk + 0x2c8, text);
    sub_1405d25f0(pk, src);
    i32 t;
    if (F<i32>(pk, 0x14) == 1)
        t = F<i32>(sub_140008d50(), 0x1d4) + time_offset;
    else
        t = F<i32>(sub_140008d50(), 0x1cc) + time_offset;
    F<i32>(pk, 0x2c) = t;
    char* holder = pk;
    {
        // Landing pad of the original: holder = pk; ~unique_ptr(&holder).
        struct HG {
            char** h;
            char* pk;
            bool armed = true;
            ~HG() {
                if (armed) {
                    *h = pk;
                    sub_140b70ef4(h);
                }
            }
        } hg{&holder, pk};
        if (sink->manager == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, char**)>(sink->invoker)(sink, &holder);
        hg.armed = false;
    }
    char* p = holder;
    if (p == nullptr) return;
    if (F<char*>(p, 0x2e8) != p + 0x2f8) sub_140af1ff0(F<char*>(p, 0x2e8), F<u64>(p, 0x2f8) + 1);
    if (F<char*>(p, 0x2c8) != p + 0x2d8) sub_140af1ff0(F<char*>(p, 0x2c8), F<u64>(p, 0x2d8) + 1);
    char* e = p + 0x2b8;
    do {
        e -= 0x48;
        sub_140622750(e);
    } while (p + 0x78 != e);
    sub_140622750(p + 0x30);
    char* cnt = F<char*>(p, 8);
    if (cnt != nullptr) {
        if (__atomic_sub_fetch(&F<i32>(cnt, 8), 1, __ATOMIC_ACQ_REL) == 0) {
            GB_VCALL(void(void*), cnt, 0x10)(cnt);
            sub_140001ae0(cnt);
        }
    }
    sub_140af1ff0(p, 0x310);
}

// ---------------------------------------------------------------------------
// 0x1403fc610: lazily created app singleton (0x115f0 bytes), returns the
// 32-bit field at +0x1e8.
u32 AppValue1e8_1403fc610() {
    char** slot = GB_G(char**, 0x140d04b70);
    char* app = *slot;
    if (app != nullptr) return F<u32>(app, 0x1e8);
    app = static_cast<char*>(sub_140af2030(0x115f0));
    {
        struct G {
            char* p;
            bool armed = true;
            ~G() {
                if (armed) sub_140af1ff0(p, 0x115f0);
            }
        } g{app};
        sub_1400111d0(app);
        g.armed = false;
    }
    *GB_G(char**, 0x140d04b70) = app;
    return F<u32>(app, 0x1e8);
}

// ---------------------------------------------------------------------------
// 0x1403fc680: NativeWorldBackgroundSpecific destructor body.
u64 BackgroundSpecificDtor(char* self) {
    char* p = F<char*>(self, 0xb98);
    F<char*>(self, 0xb98) = nullptr;
    if (p != nullptr) {
        GB_VCALL(void(void*), p, 0x8)(p);
        p = F<char*>(self, 0xb98);
        if (p != nullptr) GB_VCALL(void(void*), p, 0x8)(p);
    }
    sub_1403633e0(F<void*>(self, 0xb78));
    char* q = F<char*>(self, 0xb60);
    if (q != nullptr) GB_VCALL(void(void*), q, 0x8)(q);
    char* r = F<char*>(self, 0xb30);
    if (r != nullptr) {
        char* v = F<char*>(r, 0xe8);
        if (v != nullptr) sub_140af1ff0(v, static_cast<u64>(F<char*>(r, 0xf8) - v));
        sub_1402c4190(r + 8);
        sub_140af1ff0(r, 0x100);
    }
    void* b = F<void*>(self, 0xa78);
    if (b != nullptr) sub_140af1ff0(b, 8);
    sub_1403f68b0(self + 0x100);
    D(self, 0xe0);
    D(self, 0xc0);
    D(self, 0xa0);
    D(self, 0x80);
    D(self, 0x60);
    D(self, 0x40);
    D(self, 0x20);
    return D(self, 0);
}

// ---------------------------------------------------------------------------
// std::function managers (op 0 = type_info, 1 = functor pointer, 2 = clone,
// 3 = destroy).  Locally stored functors.
namespace {
inline u64 MgrLocal8(void** dst, void** src, i32 op, void* ti) {
    if (op == 0) {
        *dst = ti;
        return 0;
    }
    if (op == 1)
        *dst = src;
    else if (op == 2)
        *dst = *src;
    return 0;
}
inline u64 MgrEmpty(void** dst, void* src, i32 op, void* ti) {
    if (op == 0) {
        *dst = ti;
        return 0;
    }
    if (op == 1) *dst = src;
    return 0;
}
}  // namespace

u64 Mgr_fcda0(void** d, void** s, i32 op) { return MgrLocal8(d, s, op, GB_GP(void, 0x140c472c8)); }
u64 Mgr_fcde0(void** d, void** s, i32 op) {
    if (op == 0) {
        *d = GB_GP(void, 0x140c472b8);
        return 0;
    }
    if (op == 1)
        *d = s;
    else if (op == 2)
        std::memcpy(d, s, 16);
    return 0;
}
u64 Mgr_fce80(void** d, void* s, i32 op) { return MgrEmpty(d, s, op, GB_GP(void, 0x140c47220)); }
u64 Mgr_fcec0(void** d, void** s, i32 op) { return MgrLocal8(d, s, op, GB_GP(void, 0x140c47210)); }
u64 Mgr_fcf00(void** d, void** s, i32 op) { return MgrLocal8(d, s, op, GB_GP(void, 0x140c47200)); }
u64 Mgr_fcf70(void** d, void* s, i32 op) { return MgrEmpty(d, s, op, GB_GP(void, 0x140c471f0)); }
u64 Mgr_fcfa0(void** d, void* s, i32 op) { return MgrEmpty(d, s, op, GB_GP(void, 0x140c471e0)); }
u64 Mgr_fcfd0(void** d, void* s, i32 op) { return MgrEmpty(d, s, op, GB_GP(void, 0x140c471d0)); }
u64 Mgr_fd000(void** d, void* s, i32 op) { return MgrEmpty(d, s, op, GB_G(void*, 0x140d077f0)); }
u64 Mgr_fd030(void** d, void* s, i32 op) { return MgrEmpty(d, s, op, GB_GP(void, 0x140c470d0)); }
u64 Mgr_fd060(void** d, void* s, i32 op) { return MgrEmpty(d, s, op, GB_GP(void, 0x140c470c0)); }
u64 Mgr_fd0c0(void** d, void* s, i32 op) { return MgrEmpty(d, s, op, GB_GP(void, 0x140c470b0)); }
u64 Mgr_fd120(void** d, void* s, i32 op) { return MgrEmpty(d, s, op, GB_GP(void, 0x140c470a0)); }
u64 Mgr_fd160(void** d, void** s, i32 op) { return MgrLocal8(d, s, op, GB_GP(void, 0x140c47090)); }
u64 Mgr_fd1b0(void** d, void* s, i32 op) { return MgrEmpty(d, s, op, GB_GP(void, 0x140c47080)); }

// Invokers and small members.
u32 Owner_u16_10c_or_108(char** closure) {   // 0x1403fce20
    char* o = *closure;
    u16 v = F<u16>(o, 0x10c);
    if (v == 0) v = F<u16>(o, 0x108);
    return v;
}
u32 LoadByte(const u8* p) { return *p; }      // 0x1403fce40

u64 Fce50(char* self) {                        // 0x1403fce50: reset vptr, release member
    F<void*>(self, 0) = GB_GP(void, 0x140c47290);
    char* m = F<char*>(self, 8);
    if (m == nullptr) return reinterpret_cast<u64>(GB_GP(void, 0x140c47290));
    return GB_VCALL(u64(void*), m, 0x8)(m);
}

char* Owner_a80(char** closure) { return *closure + 0xa80; }   // 0x1403fceb0
char* Owner_a98(char** closure) { return *closure + 0xa98; }   // 0x1403fd150

// 0x1403fcf40: returns {0, {float(w), float(h)}} (struct return).
char* ScreenSizeRect(char* out) {
    i32 w = *GB_G(i32*, 0x140d099a0);
    i32 h = *GB_G(i32*, 0x140d099b0);
    F<u64>(out, 0) = 0;
    F<float>(out, 8) = static_cast<float>(w);
    F<float>(out, 0xc) = static_cast<float>(h);
    return out;
}

// 0x1403fd090: drand48-style LCG step on the global state, returns bits 17..47.
u64 Lcg48Next_1403fd090() {
    u64* state = GB_G(u64*, 0x140d04bc0);
    u64 v = (*state * 0x5deece66dull + 0xb) & 0xffffffffffffull;
    *state = v;
    return v >> 17;
}

// 0x1403fd0f0: {float(w), float(h)} returned packed in rax.
u64 ScreenSizePacked() {
    i32 w = *GB_G(i32*, 0x140d099a0);
    i32 h = *GB_G(i32*, 0x140d099b0);
    float f[2] = {static_cast<float>(w), static_cast<float>(h)};
    u64 r;
    std::memcpy(&r, f, 8);
    return r;
}

u32 ReturnOne() { return 1; }                   // 0x1403fd1a0

}  // namespace gt::world

GB_HOOK(0x1403f58f0, gt::world::PacketInit)
GB_HOOK(0x1403f5ba0, gt::world::UIntToString)
GB_HOOK(0x1403f5e90, gt::world::PeerSend)
GB_HOOK(0x1403f64a0, gt::world::DestroyFns5)
GB_HOOK(0x1403f6530, gt::world::DestroyFns12)
GB_HOOK(0x1403f6690, gt::world::DestroyFns18)
GB_HOOK(0x1403f68b0, gt::world::DestroyBackgroundFns)
GB_HOOK(0x1403f7960, gt::world::RequireBackgroundResource)
GB_HOOK(0x1403fc170, gt::world::SubmitWorldPacket)
GB_HOOK(0x1403fc610, gt::world::AppValue1e8_1403fc610)
GB_HOOK(0x1403fc680, gt::world::BackgroundSpecificDtor)
GB_HOOK(0x1403fcda0, gt::world::Mgr_fcda0)
GB_HOOK(0x1403fcde0, gt::world::Mgr_fcde0)
GB_HOOK(0x1403fce20, gt::world::Owner_u16_10c_or_108)
GB_HOOK(0x1403fce40, gt::world::LoadByte)
GB_HOOK(0x1403fce50, gt::world::Fce50)
GB_HOOK(0x1403fce80, gt::world::Mgr_fce80)
GB_HOOK(0x1403fceb0, gt::world::Owner_a80)
GB_HOOK(0x1403fcec0, gt::world::Mgr_fcec0)
GB_HOOK(0x1403fcf00, gt::world::Mgr_fcf00)
GB_HOOK(0x1403fcf40, gt::world::ScreenSizeRect)
GB_HOOK(0x1403fcf70, gt::world::Mgr_fcf70)
GB_HOOK(0x1403fcfa0, gt::world::Mgr_fcfa0)
GB_HOOK(0x1403fcfd0, gt::world::Mgr_fcfd0)
GB_HOOK(0x1403fd000, gt::world::Mgr_fd000)
GB_HOOK(0x1403fd030, gt::world::Mgr_fd030)
GB_HOOK(0x1403fd060, gt::world::Mgr_fd060)
GB_HOOK(0x1403fd090, gt::world::Lcg48Next_1403fd090)
GB_HOOK(0x1403fd0c0, gt::world::Mgr_fd0c0)
GB_HOOK(0x1403fd0f0, gt::world::ScreenSizePacked)
GB_HOOK(0x1403fd120, gt::world::Mgr_fd120)
GB_HOOK(0x1403fd150, gt::world::Owner_a98)
GB_HOOK(0x1403fd160, gt::world::Mgr_fd160)
GB_HOOK(0x1403fd1a0, gt::world::ReturnOne)
GB_HOOK(0x1403fd1b0, gt::world::Mgr_fd1b0)
