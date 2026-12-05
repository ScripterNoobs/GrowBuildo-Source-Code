// Batch gt-0006 (0x140017250..0x140017f65): destructors of boost::signals2
// slots and of std::function aggregates, and the "action|setFilter" packet
// builder (App/SendPacket swear-filter settings).
// Translated from text/chunks/14000cd80.asm (lines 8643..9480) and the
// ida-full Hex-Rays output; the assembly is authoritative.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

// --- original functions -----------------------------------------------------
extern "C" {
void sub_1400014a0(void*);                                    // sp_counted_base::destroy (default: delete this)
void sub_140af1ff0(void* p, std::uint64_t size);              // operator delete(void*, size_t)
void sub_140846770(int ok, const char* what);                 // throws logic_error when !ok
void sub_140075c40(void* str, const char* s, void* alloc);    // std::string(const char*)
void sub_140001770(void* str, std::uint32_t value);           // std::to_string(unsigned)
void sub_140085a30(void* result, const char* lhs, const void* rhs);  // operator+(const char*, const string&)
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);      // basic_string::_M_append
[[noreturn]] void sub_140b99a30(const char* what);            // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                            // std::__throw_bad_function_call
void sub_140acf650(void* str);                                // basic_string::_M_dispose
void sub_140b6d2fc(void* callbacks);                          // cleanup of the 7 std::function block
// std::function managers / invokers of the packet-builder callbacks
void sub_1400a1940();
void sub_1400a1980();
void sub_1400a5db0();
void sub_1400aa110();
void sub_1400a6190();
}

namespace gt::enet {

namespace {

// --- boost::signals2::slot destructor body ------------------------------------
inline void ReleaseWeak(SpCountedBase* cb) {
    if (cb == nullptr) return;
    if (__atomic_sub_fetch(&cb->weak_count, 1, __ATOMIC_SEQ_CST) != 0) return;
    void** vt = cb->vtable;
    auto destroy = reinterpret_cast<void (*)(void*)>(vt[3]);
    if (destroy == &sub_1400014a0) {
        // devirtualized default destroy(): delete this
        reinterpret_cast<void (*)(void*)>(vt[1])(cb);
    } else {
        destroy(cb);
    }
}

inline void DestroySignals2Slot(Signals2Slot* slot) {
    std::uintptr_t vt = slot->function_vtable;
    if (vt != 0 && (vt & 1) == 0) {
        using Manager = void (*)(void*, void*, int);
        Manager mgr = *reinterpret_cast<Manager*>(vt & ~static_cast<std::uintptr_t>(1));
        if (mgr != nullptr) mgr(slot->function_storage, slot->function_storage, 2);  // destroy_functor_tag
    }
    SlotTrackedVariant* end = slot->tracked_end;
    for (SlotTrackedVariant* it = slot->tracked_begin; it != end; ++it) {
        std::int32_t w = it->which ^ (it->which >> 31);
        if (w == 1) {
            ReleaseWeak(it->weak_count_p);
        } else if (w == 2) {
            void* impl = it->foreign_impl;
            if (impl != nullptr) GB_VCALL(void(void*), impl, 0x8)(impl);
        } else {
            ReleaseWeak(it->weak_count_p);
        }
    }
    SlotTrackedVariant* begin = slot->tracked_begin;
    if (begin != nullptr) {
        sub_140af1ff0(begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(slot->tracked_cap) -
                                                        reinterpret_cast<char*>(begin)));
    }
}

inline void DestroyStdFunction(RawStdFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

}  // namespace

// 0x140017250: boost::signals2 slot destructor (one template instance).
void Signals2SlotDtor_17250(Signals2Slot* slot) { DestroySignals2Slot(slot); }

// 0x140017370: identical code, second template instance.
void Signals2SlotDtor_17370(Signals2Slot* slot) { DestroySignals2Slot(slot); }

// 0x140017490: two std::function members at +0x00 and +0x20, destroyed in
// reverse order.
void FunctionPairDtor(RawStdFunction* f) {
    DestroyStdFunction(&f[1]);
    DestroyStdFunction(&f[0]);
}

// 0x1400174d0: twelve std::function members (+0x20, +0x40, +0x68, +0x88, ...,
// +0x188), destroyed in reverse order.
void FunctionBlock12Dtor(void* self) {
    static constexpr std::uint32_t kOffsets[] = {0x188, 0x168, 0x148, 0x128, 0x108, 0xe8,
                                                 0xc8,  0xa8,  0x88,  0x68,  0x40,  0x20};
    for (std::uint32_t off : kOffsets) DestroyStdFunction(&GB_FIELD(RawStdFunction, self, off));
}

// 0x140017640: eight std::function members at +0x00..+0xe0, destroyed in
// reverse order.
void FunctionBlock8Dtor(RawStdFunction* f) {
    for (int i = 7; i >= 0; --i) DestroyStdFunction(&f[i]);
}

namespace {

// Block of seven std::function callbacks built on the stack of 0x140017730.
struct SendFilterCallbacks {
    RawStdFunction get_context;   // +0x00  F0: void*()
    RawStdFunction get_target;    // +0x20  F1: void*(void*)
    RawStdFunction get_filter;    // +0x40  F2: int(void*, const string&)
    RawStdFunction get_cbits;     // +0x60  F3: int(void*)
    RawStdFunction to_string;     // +0x80  F4: string(int), empty
    RawStdFunction unused_a0;     // +0xa0  F5: empty
    RawStdFunction send;          // +0xc0  F6: void(int, const string&, void*)
};
static_assert(sizeof(SendFilterCallbacks) == 0xe0);

struct CallbacksGuard {
    SendFilterCallbacks* cb;
    ~CallbacksGuard() { sub_140b6d2fc(cb); }
};

struct StringGuard {
    RawString* s;
    ~StringGuard() { sub_140acf650(s); }
};

// Inlined basic_string move constructor as emitted in the original.
inline void MoveString(RawString* dst, RawString* src) {
    dst->p = dst->buf;
    char* sbuf = src->buf;
    std::uint64_t n;
    if (src->p != sbuf) {
        dst->p = src->p;
        dst->cap = src->cap;
        n = src->n;
    } else {
        n = src->n;
        std::uint32_t count = static_cast<std::uint32_t>(n + 1) & 0x3f;
        for (std::uint32_t i = 0; i < count; ++i) dst->buf[i] = sbuf[i];
    }
    dst->n = n;
    src->p = sbuf;
    src->buf[0] = 0;
    src->n = 0;
}

template <class Sig>
inline Sig* Invoker(const RawStdFunction& f) { return reinterpret_cast<Sig*>(f.invoker); }

// F4 call with std::to_string fallback (the callback is always empty here,
// but the original still tests it).
inline void IntToString(RawString* out, SendFilterCallbacks* cb, std::int32_t value) {
    if (cb->to_string.manager == nullptr) {
        sub_140001770(out, static_cast<std::uint32_t>(value));
    } else {
        std::int32_t arg = value;
        Invoker<void(RawString*, RawStdFunction*, std::int32_t*)>(cb->to_string)(out, &cb->to_string, &arg);
    }
}

}  // namespace

// 0x140017730: if the swear-filter setting is enabled (byte at app+0x10ea6),
// sends "action|setFilter\nfiltering|<a>\ncbits|<b>\n" through the App
// send callback.
void SendSetFilterPacket(void** self) {
    char* app = static_cast<char*>(*self);
    if (*reinterpret_cast<std::uint8_t*>(app + 0x10ea6) == 0) return;

    SendFilterCallbacks cb;
    cb.get_context = {{0, 0}, GB_G(StdFunctionManager, 0x140ba80d0), reinterpret_cast<void*>(&sub_1400a1940)};
    cb.get_target = {{0, 0}, GB_G(StdFunctionManager, 0x140ba80d8), reinterpret_cast<void*>(&sub_1400a1980)};
    cb.get_filter = {{reinterpret_cast<std::uint64_t>(app + 0xd5a8), 0}, GB_G(StdFunctionManager, 0x140ba80e0),
                     reinterpret_cast<void*>(&sub_1400a5db0)};
    cb.get_cbits = {{reinterpret_cast<std::uint64_t>(app + 0xd5a8), 0}, GB_G(StdFunctionManager, 0x140ba80e8),
                    reinterpret_cast<void*>(&sub_1400aa110)};
    cb.to_string = {{0, 0}, nullptr, nullptr};
    cb.unused_a0 = {{0, 0}, nullptr, nullptr};
    cb.send = {{reinterpret_cast<std::uint64_t>(app), 0}, GB_G(StdFunctionManager, 0x140ba80f0),
               reinterpret_cast<void*>(&sub_1400a6190)};
    CallbacksGuard cb_guard{&cb};

    sub_140846770(1, GB_GP(const char, 0x140ba7842));  // "App/SendPacket"

    RawString filtering;  // [rsp+0x30]
    {
        RawString key;  // [rsp+0xd0] "swearFilter"
        char alloc;
        sub_140075c40(&key, GB_GP(const char, 0x140ba7851), &alloc);
        StringGuard key_guard{&key};
        if (cb.get_context.manager == nullptr) sub_140b99cb0();
        void* ctx = Invoker<void*(RawStdFunction*)>(cb.get_context)(&cb.get_context);
        if (cb.get_filter.manager == nullptr) sub_140b99cb0();
        std::int32_t v = Invoker<std::int32_t(RawStdFunction*, void**, RawString*)>(cb.get_filter)(
            &cb.get_filter, &ctx, &key);
        IntToString(&filtering, &cb, v);
    }
    StringGuard filtering_guard{&filtering};

    if (cb.get_context.manager == nullptr) sub_140b99cb0();
    void* ctx2 = Invoker<void*(RawStdFunction*)>(cb.get_context)(&cb.get_context);
    if (cb.get_cbits.manager == nullptr) sub_140b99cb0();
    std::int32_t bits = Invoker<std::int32_t(RawStdFunction*, void**)>(cb.get_cbits)(&cb.get_cbits, &ctx2);
    RawString cbits;  // [rsp+0x50]
    IntToString(&cbits, &cb, bits);
    StringGuard cbits_guard{&cbits};

    RawString packet;  // [rsp+0x70]
    {
        RawString s1;  // [rsp+0x90]
        sub_140085a30(&s1, GB_GP(const char, 0x140ba785d), &filtering);  // "action|setFilter\nfiltering|"
        StringGuard s1_guard{&s1};
        if (static_cast<std::uint64_t>(0x8000000000000008ull + s1.n) <= 6)
            sub_140b99a30(GB_GP(const char, 0x140ba780a));  // "basic_string::append"
        RawString* r = static_cast<RawString*>(sub_140ad2390(&s1, GB_GP(const char, 0x140ba7879), 7));  // "\ncbits|"
        RawString s2;  // [rsp+0xb0]
        MoveString(&s2, r);
        StringGuard s2_guard{&s2};
        if (0x7ffffffffffffffeull - s2.n < cbits.n) sub_140b99a30(GB_GP(const char, 0x140ba780a));
        r = static_cast<RawString*>(sub_140ad2390(&s2, cbits.p, cbits.n));
        RawString s3;  // [rsp+0xd0]
        MoveString(&s3, r);
        StringGuard s3_guard{&s3};
        if (s3.n == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140ba780a));
        r = static_cast<RawString*>(sub_140ad2390(&s3, GB_GP(const char, 0x140ba7881), 1));  // "\n"
        MoveString(&packet, r);
    }
    StringGuard packet_guard{&packet};

    if (cb.get_context.manager == nullptr) sub_140b99cb0();
    void* ctx3 = Invoker<void*(RawStdFunction*)>(cb.get_context)(&cb.get_context);
    if (cb.get_target.manager == nullptr) sub_140b99cb0();
    void* target = Invoker<void*(RawStdFunction*, void**)>(cb.get_target)(&cb.get_target, &ctx3);
    std::int32_t type = 2;
    if (cb.send.manager == nullptr) sub_140b99cb0();
    Invoker<void(RawStdFunction*, std::int32_t*, RawString*, void**)>(cb.send)(&cb.send, &type, &packet, &target);
}

}  // namespace gt::enet

GB_HOOK(0x140017250, gt::enet::Signals2SlotDtor_17250)
GB_HOOK(0x140017370, gt::enet::Signals2SlotDtor_17370)
GB_HOOK(0x140017490, gt::enet::FunctionPairDtor)
GB_HOOK(0x1400174d0, gt::enet::FunctionBlock12Dtor)
GB_HOOK(0x140017640, gt::enet::FunctionBlock8Dtor)
GB_HOOK(0x140017730, gt::enet::SendSetFilterPacket)
