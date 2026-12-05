// gt-0427 (batches.json index 426): client Lua session / network glue.
//   0x1406dceb0  ClientLuaHost: build and send a "lua_message" wire packet
//   0x1406ddcd0  destroy std::function[6]
//   0x1406ddd80  destroy std::function[39] at +0x08
//   0x1406de210  destroy std::function[39]
//   0x1406de6a0  destroy std::function[39]
//   0x1406e6b70  ClientLuaHost: deliver to the client Lua session
//   0x1406e6d30  destroy {vector @+0x88, string @+0xa0}
//   0x1406e6d90  ClientLuaHost: fill a session status snapshot
// Translated 1:1 from the original machine code (Hex-Rays output cross-checked
// against the disassembly in rebuild-asm/text/chunks/1406dceb0.asm and
// out/cache/text.dis).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_426_types.hpp"

using namespace gt::b426;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t n);                                  // operator new
void sub_140af1ff0(void* p, std::uint64_t n);                          // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t n);                                  // __cxa_allocate_exception
void sub_140af2410(void* exc);                                         // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);   // __cxa_throw
void sub_140acf650(CxxString* s);                                      // string::_M_dispose
CxxString* sub_140acf670(CxxString* s, std::uint64_t pos, std::uint64_t n1,
                         const char* p, std::uint64_t n2);             // string::_M_replace
void sub_140acf8d0(CxxString* s, std::uint64_t n, char c);             // string::_M_construct(n, c)
void sub_140ad2260(CxxString* s, std::uint64_t n);                     // string::reserve
void sub_140ad2440(CxxString* s, const CxxString* src);                // string::_M_assign
void sub_140ad25d0(CxxString* s, std::uint64_t pos, std::uint64_t n1,
                   const char* p, std::uint64_t n2);                   // string::_M_mutate
void* memcpy(void* d, const void* s, std::size_t n);                   // import thunk 0x1409e1470
[[noreturn]] void sub_140b99a30(const char* what);                     // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                                     // std::__throw_bad_function_call
void sub_140abd5c0(void* exc, const char* what);                       // std::runtime_error(const char*)
void sub_140abd840(void* exc);                                         // ~runtime_error
void sub_140aa9170(void* exc, const char* what);                       // exception ctor (typeinfo *0x140d06a50)
void sub_140aa92d0(void* exc);                                         // its dtor
void sub_140aa5ba0(void* exc, const char* what);                       // std::logic_error(const char*)
void sub_140aa5e20(void* exc);                                         // ~logic_error

// original code
void sub_14016d9a0(ByteVector* v, std::uint8_t value);                 // vector<uint8_t>::_M_realloc_append
void sub_14093d560(ByteVector* v, const void* str_view);               // wire: write {len, ptr}
void sub_140941810(ByteVector* v, const void* value);                  // wire: write variant value
void sub_1406e8fc0(void* dst_ref, const void* src);                    // variant copy-construct visitor
void sub_1409429a0(LuaNetMessage* msg);                                // message validation
void sub_1406dcdf0(LuaNetMessage* msg);                                // ~LuaNetMessage
void sub_140633600(void* value);                                       // variant reset
bool sub_14071dd00(ClientLuaSession* s, std::uint64_t v);
void sub_1406e4110(ClientLuaHost* host, std::uint64_t arg);
}

namespace gt::lua_bridge {

namespace {

typedef bool (*FnManager)(void* dest, const void* src, int op);

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140abd5c0(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140aa5ba0(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowWireLimit(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140aa9170(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a50), reinterpret_cast<void*>(&sub_140aa92d0));
}

inline void DestroyFunction(StdFunction* f) {
    FnManager m = reinterpret_cast<FnManager>(f->manager);
    if (m != nullptr) m(f, f, 3);  // __destroy_functor
}

// Destroy n consecutive std::function objects in reverse order.
inline void DestroyFunctionsReverse(StdFunction* first, int n) {
    for (int i = n - 1; i >= 0; --i) DestroyFunction(&first[i]);
}

inline void DisposeString(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// std::string::push_back (inlined in the original)
inline void PushBackChar(CxxString* s, char c) {
    std::uint64_t size = s->length;
    std::uint64_t cap = (s->ptr == s->buf) ? 15 : s->capacity;
    if (cap < size + 1) sub_140ad25d0(s, size, 0, nullptr, 1);
    s->ptr[size] = c;
    s->ptr[size + 1] = 0;
    s->length = size + 1;
}

// vector<uint8_t>::push_back (inlined in the original)
inline void PushBackByte(ByteVector* v, std::uint8_t b) {
    if (v->end == v->cap) {
        sub_14016d9a0(v, b);
    } else {
        *v->end = b;
        ++v->end;
    }
}

// vector<uint8_t>::insert(end(), first, first + n) (inlined _M_range_insert)
void AppendBytes(ByteVector* v, const std::uint8_t* src, std::uint64_t n) {
    std::uint8_t* end = v->end;
    if (static_cast<std::uint64_t>(v->cap - end) > n - 1) {
        for (std::uint64_t i = 0; i < n; ++i) end[i] = src[i];
        v->end = end + n;
        return;
    }
    std::uint8_t* old = v->begin;
    std::uint8_t* old_cap = v->cap;
    std::uint64_t size = static_cast<std::uint64_t>(end - old);
    if (size + (0x8000000000000000ull + n) <= n - 1)
        sub_140b99a30(GB_GP(const char, 0x140c9cabb));  // "vector::_M_range_insert"
    std::uint64_t grow = n;
    if (size >= grow) grow = size;
    std::uint64_t new_cap = size + grow;
    if (new_cap > 0x7fffffffffffffffull) new_cap = 0x7fffffffffffffffull;
    std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(new_cap));
    for (std::uint64_t i = 0; i < size; ++i) p[i] = old[i];
    for (std::uint64_t i = 0; i < n; ++i) p[size + i] = src[i];
    if (old != nullptr) sub_140af1ff0(old, static_cast<std::uint64_t>(old_cap - old));
    v->begin = p;
    v->end = p + size + n;
    v->cap = p + new_cap;
}

struct StrView {
    std::uint64_t len;
    const char* ptr;
};

// Cleanup on unwind for 0x1406dceb0. Stage selects the landing pad.
struct SendCleanup {
    LuaNetMessage* msg;
    ByteVector* vec;        // vector stored in its own slot (stage 1)
    std::uint8_t* wire;     // vector data cached in registers (stage 2+)
    std::uint8_t* wire_cap;
    CxxString* hex;
    CxxString* payload;
    int stage;              // 0 msg, 1 msg+vec, 2 msg+wire+hex, 3 +payload, -1 done
    ~SendCleanup() {
        if (stage < 0) return;
        if (stage >= 3) sub_140acf650(payload);
        if (stage >= 2) {
            sub_140acf650(hex);
            if (wire != nullptr) sub_140af1ff0(wire, static_cast<std::uint64_t>(wire_cap - wire));
        } else if (stage == 1) {
            if (vec->begin != nullptr)
                sub_140af1ff0(vec->begin, static_cast<std::uint64_t>(vec->cap - vec->begin));
        }
        sub_1406dcdf0(msg);
    }
};

}  // namespace

// 0x1406dceb0: serialise a client Lua message ("GLNM" header) and send it as
// "action|lua_message\nwire|<hex>" through the host's send callback.
// Returns the new send sequence number on success, 0 otherwise.
std::uint64_t ClientLuaHost_SendLuaMessage(ClientLuaHost* host, const CxxString* name,
                                           const std::uint8_t* src) {
    ClientLuaSession** ref;
    std::uint64_t seq;
    if (host->flag_22b == 0) goto fail;
    ref = host->session_ref_d0;
    if (ref == nullptr || (*ref)->state_68 != 7 || host->flag_22a != 0 || host->flag_22d != 0 ||
        host->send_1a8.manager == nullptr)
        goto fail;
    seq = host->send_seq_278;
    if (seq > 0x7ffffffffffffffeull) goto fail;
    {
        LuaNetMessage msg;
        msg.name_38.buf[0] = 0;
        msg.text_58.buf[0] = 0;
        msg.value_index_a8 = 0;
        msg.name_38.ptr = msg.name_38.buf;
        msg.name_38.length = 0;
        msg.text_58.ptr = msg.text_58.buf;
        msg.text_58.length = 0;
        {
            const std::uint8_t* s = reinterpret_cast<const std::uint8_t*>(*ref);
            for (int i = 0; i < 0x10; ++i) msg.key_00[i] = s[0xe0 + i];
        }
        msg.seq_30 = seq + 1;
        {
            const std::uint8_t* s = reinterpret_cast<const std::uint8_t*>(*ref);
            for (int i = 0; i < 0x20; ++i) msg.digest_10[i] = s[0xf0 + i];
        }

        ByteVector vec;
        CxxString hex;
        CxxString payload;
        SendCleanup cleanup{&msg, &vec, nullptr, nullptr, &hex, &payload, 0};

        sub_140ad2440(&msg.name_38, name);
        sub_140ad2440(&msg.text_58, reinterpret_cast<const CxxString*>(src + 0x10));
        {
            void* dst = msg.value_78;
            sub_1406e8fc0(&dst, src + 0x30);
        }
        sub_1409429a0(&msg);

        vec.begin = nullptr;
        vec.end = nullptr;
        vec.cap = nullptr;
        {
            std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(4));
            *reinterpret_cast<std::uint32_t*>(p) = 0x4d4e4c47u;  // "GLNM"
            vec.end = p + 4;
            vec.cap = p + 4;
            vec.begin = p;
        }
        cleanup.stage = 1;
        sub_14016d9a0(&vec, 1);
        PushBackByte(&vec, 0);
        AppendBytes(&vec, msg.key_00, 0x10);
        AppendBytes(&vec, msg.digest_10, 0x20);
        {
            std::uint64_t v = msg.seq_30;
            PushBackByte(&vec, static_cast<std::uint8_t>(v));
            PushBackByte(&vec, static_cast<std::uint8_t>(v >> 8));
            PushBackByte(&vec, static_cast<std::uint8_t>(v >> 16));
            PushBackByte(&vec, static_cast<std::uint8_t>(v >> 24));
            PushBackByte(&vec, static_cast<std::uint8_t>(v >> 32));
            PushBackByte(&vec, static_cast<std::uint8_t>(v >> 40));
            PushBackByte(&vec, static_cast<std::uint8_t>(v >> 48));
            PushBackByte(&vec, static_cast<std::uint8_t>(v >> 56));
        }
        {
            StrView sv{msg.name_38.length, msg.name_38.ptr};
            sub_14093d560(&vec, &sv);
        }
        {
            StrView sv{msg.text_58.length, msg.text_58.ptr};
            sub_14093d560(&vec, &sv);
        }
        sub_140941810(&vec, msg.value_78);

        std::uint8_t* wire = vec.begin;
        std::uint8_t* wire_end = vec.end;
        std::int64_t n = wire_end - wire;
        if (n > 0x2000) ThrowWireLimit(GB_GP(const char, 0x140c9cad8));  // "Lua network message wire limit exceeded"

        std::uint8_t* wire_cap = vec.cap;
        char table[16];
        {
            const char* t = GB_GP(const char, 0x140c9ce30);  // "0123456789abcdef"
            for (int i = 0; i < 16; ++i) table[i] = t[i];
        }
        hex.ptr = hex.buf;
        hex.buf[0] = 0;
        hex.length = 0;
        cleanup.wire = wire;
        cleanup.wire_cap = wire_cap;
        cleanup.stage = 2;
        sub_140ad2260(&hex, static_cast<std::uint64_t>(n) * 2);
        for (std::uint8_t* it = wire; it != wire_end; ++it) {
            std::uint8_t b = *it;
            PushBackChar(&hex, table[b >> 4]);
            PushBackChar(&hex, table[b & 0xf]);
        }

        CxxString* r = sub_140acf670(&hex, 0, 0, GB_GP(const char, 0x140c9cb00), 0x18);  // "action|lua_message\nwire|"
        // std::string payload(std::move(*r))
        payload.ptr = payload.buf;
        if (r->ptr != r->buf) {
            payload.ptr = r->ptr;
            payload.capacity = r->capacity;
        } else {
            std::uint32_t cnt = static_cast<std::uint32_t>(r->length + 1) & 0x3f;
            for (std::uint32_t i = 0; i < cnt; ++i) payload.buf[i] = r->buf[i];
        }
        payload.length = r->length;
        r->ptr = r->buf;
        r->buf[0] = 0;
        r->length = 0;
        cleanup.stage = 3;

        if (host->send_1a8.manager == nullptr) sub_140b99cb0();
        typedef bool (*Invoker)(void* functor, CxxString* arg);
        bool sent = reinterpret_cast<Invoker>(host->send_1a8.invoker)(&host->send_1a8, &payload);

        cleanup.stage = -1;
        DisposeString(&payload);
        DisposeString(&hex);
        std::uint64_t result = 0;
        if (sent) {
            result = host->send_seq_278 + 1;
            host->send_seq_278 = result;
        }
        if (wire != nullptr) sub_140af1ff0(wire, static_cast<std::uint64_t>(wire_cap - wire));
        if (msg.value_index_a8 != 0xff) sub_140633600(msg.value_78);
        DisposeString(&msg.text_58);
        DisposeString(&msg.name_38);
        return result;
    }
fail:
    ThrowRuntimeError(GB_GP(const char, 0x140c9ca78));  // "client network send requires an accepted remote release and sender"
}

// 0x1406ddcd0: destroy six std::function members (+0x00..+0xa0) in reverse order.
void StdFunctionArray6_Destroy(StdFunction* a) { DestroyFunctionsReverse(a, 6); }

// 0x1406ddd80: destroy 39 std::function members starting at +0x08, reverse order.
void StdFunctionArray39At8_Destroy(std::uint8_t* self) {
    DestroyFunctionsReverse(reinterpret_cast<StdFunction*>(self + 8), 39);
}

// 0x1406de210 / 0x1406de6a0: destroy 39 std::function members, reverse order.
void StdFunctionArray39_Destroy_de210(StdFunction* a) { DestroyFunctionsReverse(a, 39); }
void StdFunctionArray39_Destroy_de6a0(StdFunction* a) { DestroyFunctionsReverse(a, 39); }

// 0x1406e6b70: deliver to the client Lua session (lambda capturing the host).
std::uint32_t ClientLuaHost_Deliver(ClientLuaHost** cap, std::uint64_t id, std::int32_t value,
                                    std::uint64_t arg) {
    ClientLuaHost* host = *cap;
    if (host->in_entry_22c != 0)
        ThrowLogicError(GB_GP(const char, 0x140c9cff0));  // "client Lua session entry is not reentrant"
    std::uint32_t r = host->flag_22b;
    if (static_cast<std::uint8_t>(r) == 0) return r;
    r = host->flag_228;
    if (static_cast<std::uint8_t>(r) == 0) return r;
    ClientLuaSession** ref = host->session_ref_d0;
    if (ref == nullptr || host->id_218 != id || host->flag_22a != 0) return 0;
    ClientLuaSession* sess = *ref;
    if (sess->in_delivery_92 != 0)
        ThrowLogicError(GB_GP(const char, 0x140c9d020));  // "client Lua delivery is not reentrant"
    r = sess->flag_90;
    std::int32_t state = sess->state_68;
    if (static_cast<std::uint8_t>(r) != 0) {
        if (id != sess->id_70 || state != 1) {
            r = 0;
        } else {
            bool ok = sub_14071dd00(sess, arg);
            r = static_cast<std::uint8_t>(ok);
            if (ok) {
                sess->value_94 = value;
                sess->state_68 = 2;
                sess->value_80 = arg;
                host->flag_229 = 1;
            }
            ClientLuaSession** ref2 = host->session_ref_d0;
            if (ref2 == nullptr) return r;
            sess = *ref2;
            state = sess->state_68;
        }
    }
    if (state != 8) return r;
    std::uint8_t saved = static_cast<std::uint8_t>(r);
    sub_140ad2440(&host->text_1f8, &sess->text_a0);
    host->flag_22a = 1;
    sub_1406e4110(host, 0);
    return saved;
}

// 0x1406e6d30: destroy {std::vector @+0x88, std::string @+0xa0}.
void VecStrPair88_Destroy(VecStrPair88* o) {
    if (o->text_a0.ptr != o->text_a0.buf) sub_140af1ff0(o->text_a0.ptr, o->text_a0.capacity + 1);
    std::uint8_t* b = o->vec_begin_88;
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(o->vec_cap_98 - b));
}

namespace {
struct StatusCleanup {
    LuaSessionStatus* out;
    bool armed;
    ~StatusCleanup() {
        if (armed) {
            sub_140acf650(&out->text_28);
            sub_140acf650(&out->digest_hex_08);
        }
    }
};
}  // namespace

// 0x1406e6d90: build a status snapshot of the client Lua session.
LuaSessionStatus* ClientLuaHost_GetStatus(LuaSessionStatus* out, ClientLuaHost** cap) {
    ClientLuaHost* host = *cap;
    out->digest_hex_08.buf[0] = 0;
    out->id_00 = 0;
    out->digest_hex_08.length = 0;
    out->text_28.ptr = out->text_28.buf;
    out->text_28.buf[0] = 0;
    out->text_28.length = 0;
    out->value_50 = 0;
    out->value_58 = 0;
    out->digest_hex_08.ptr = out->digest_hex_08.buf;
    *reinterpret_cast<std::uint32_t*>(&out->flag_48) = 0;
    out->flag_4c = 0;
    out->id_00 = host->id_218;
    StatusCleanup guard{out, true};
    sub_140ad2440(&out->text_28, &host->text_1f8);

    std::uint8_t f4a = host->flag_22b;
    if (f4a != 0) f4a = host->flag_22a;
    ClientLuaSession** ref = host->session_ref_d0;
    out->flag_4a = f4a;
    if (ref == nullptr) {
        guard.armed = false;
        return out;
    }
    ClientLuaSession* sess = *ref;
    std::int32_t state = sess->state_68;
    std::int32_t state2 = state;
    if ((sess->key_e0[0] | sess->key_e0[1]) != 0) {
        CxxString tmp;
        tmp.ptr = tmp.buf;
        tmp.length = 0;
        sub_140acf8d0(&tmp, 0x40, '0');
        const char* t = GB_GP(const char, 0x140c9d045);  // "0123456789abcdef"
        const std::uint8_t* d = sess->digest_f0;
        for (std::uint64_t i = 0; i != 0x40; i += 2, ++d) {
            tmp.ptr[i] = t[*d >> 4];
            tmp.ptr[i + 1] = t[*d & 0xf];
        }
        // out->digest_hex_08 = std::move(tmp)
        CxxString* dst = &out->digest_hex_08;
        char* cur = dst->ptr;
        if (tmp.ptr == tmp.buf) {
            std::uint64_t n = tmp.length;
            if (n != 0) {
                if (n == 1)
                    *cur = tmp.buf[0];
                else
                    memcpy(cur, tmp.buf, n);
                cur = dst->ptr;
            }
            cur[n] = 0;
            dst->length = n;
        } else if (cur == dst->buf) {
            dst->ptr = tmp.ptr;
            dst->length = tmp.length;
            dst->capacity = tmp.capacity;
            tmp.ptr = tmp.buf;
        } else {
            std::uint64_t old_cap = dst->capacity;
            dst->ptr = tmp.ptr;
            dst->length = tmp.length;
            dst->capacity = tmp.capacity;
            if (cur != nullptr) {
                tmp.ptr = cur;
                tmp.capacity = old_cap;
            } else {
                tmp.ptr = tmp.buf;
            }
        }
        tmp.ptr[0] = 0;
        if (tmp.ptr != tmp.buf) sub_140af1ff0(tmp.ptr, tmp.capacity + 1);
        sess = *host->session_ref_d0;
        f4a = out->flag_4a;
        state2 = sess->state_68;
    }
    out->flag_48 = static_cast<std::uint32_t>(state - 6) <= 1;
    std::uint8_t f49;
    if (state == 7) {
        f49 = host->flag_22a ^ 1;
    } else {
        f4a |= (state == 8);
        f49 = 0;
    }
    out->flag_4a = f4a;
    out->flag_49 = f49;
    bool copy_values = true;
    if (static_cast<std::uint32_t>(state2 - 5) <= 2) {
        out->flag_4b = (sess->vec_end_188 == sess->vec_begin_180);
        out->flag_4c = sess->flag_91;
    } else {
        out->flag_4b = 0;
        out->flag_4c = sess->flag_91;
        if (state2 == 8) {
            out->value_50 = 0;
            out->value_58 = 0;
            copy_values = false;
        }
    }
    if (copy_values) {
        out->value_50 = sess->value_198;
        out->value_58 = sess->value_1a0;
    }
    if (out->text_28.length == 0) sub_140ad2440(&out->text_28, &sess->text_a0);
    guard.armed = false;
    return out;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x1406dceb0, gt::lua_bridge::ClientLuaHost_SendLuaMessage)
GB_HOOK(0x1406ddcd0, gt::lua_bridge::StdFunctionArray6_Destroy)
GB_HOOK(0x1406ddd80, gt::lua_bridge::StdFunctionArray39At8_Destroy)
GB_HOOK(0x1406de210, gt::lua_bridge::StdFunctionArray39_Destroy_de210)
GB_HOOK(0x1406de6a0, gt::lua_bridge::StdFunctionArray39_Destroy_de6a0)
GB_HOOK(0x1406e6b70, gt::lua_bridge::ClientLuaHost_Deliver)
GB_HOOK(0x1406e6d30, gt::lua_bridge::VecStrPair88_Destroy)
GB_HOOK(0x1406e6d90, gt::lua_bridge::ClientLuaHost_GetStatus)
