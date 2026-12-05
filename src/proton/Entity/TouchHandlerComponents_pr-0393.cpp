// Batch pr-0393 (batch index 392): Proton shared/Entity/TouchDragComponent.cpp,
// TouchHandlerComponent.cpp, TouchHandlerArcadeComponent.cpp
//
//   0x140616010  TouchDragComponent::TouchDragComponent()
//   0x1406160c0  TouchHandlerComponent::TouchHandlerComponent()
//   0x140616160  TouchHandlerArcadeComponent::TouchHandlerArcadeComponent()
//   0x140615d50  TouchHandlerArcadeComponent::EndPinchIfNeeded()
//
// Translated from the disassembly (rebuild-asm chunk 14060bdd0.asm, lines 8736,
// 8892, 8932, 8971); Hex-Rays and upstream Proton used as hints.  SetName() is
// inlined as string::_M_assign of a temporary; the landing pads dispose the
// temporary and run EntityComponent::~EntityComponent before rethrowing, which the
// guards below reproduce.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_392_types.hpp"

extern "C" {
void sub_1405eb320(void* self);                                               // EntityComponent::EntityComponent
void sub_1405ed160(void* self);                                               // EntityComponent::~EntityComponent
void sub_140af1ff0(void* p, std::uint64_t n);                                 // operator delete(void*, size_t)
void sub_140acf650(gt::enet::RawString* s);                                   // string::_M_dispose
void sub_140ad2440(gt::enet::RawString* dst, const gt::enet::RawString* src); // string::_M_assign
char* sub_140ad2550(gt::enet::RawString* s, std::uint64_t* cap, std::uint64_t old_cap); // string::_M_create
void* sub_1405cff00(void* db, gt::enet::RawString* name);                     // VariantDB::GetFunction
void sub_14008d190(void* sig_impl, void* vlist);                              // signal<void(VariantList*)>::operator()
}

namespace proton {

using gt::enet::RawString;

namespace {

struct LocalStr392H {
    RawString s;
    LocalStr392H() { s.p = s.buf; }
    ~LocalStr392H() { sub_140acf650(&s); }
    LocalStr392H(const LocalStr392H&) = delete;
    LocalStr392H& operator=(const LocalStr392H&) = delete;
};

struct BaseCtorGuard392 {
    void* self;
    bool armed;
    ~BaseCtorGuard392() {
        if (armed) sub_1405ed160(self);
    }
};

inline void SetShort(RawString* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->n = n;
}

template <typename T>
inline T& At(void* p, std::uintptr_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}

}  // namespace

// 0x140616010
void TouchDragComponent_Ctor(void* self) {
    sub_1405eb320(self);
    BaseCtorGuard392 g{self, true};
    At<void*>(self, 0xe0) = nullptr;                          // m_pDisabled
    At<void*>(self, 0) = GB_GP(char, 0x140c91740);            // vtable
    At<std::int32_t>(self, 0xe8) = -1;                        // m_activeFingerID
    At<std::uint64_t>(self, 0x98) = 0;
    At<std::uint64_t>(self, 0xa0) = 0;
    {
        LocalStr392H tmp;
        SetShort(&tmp.s, "TouchDrag", 9);
        sub_140ad2440(reinterpret_cast<RawString*>(static_cast<char*>(self) + 0x18), &tmp.s);
    }
    g.armed = false;
}

// 0x1406160c0
void TouchHandlerComponent_Ctor(void* self) {
    sub_1405eb320(self);
    BaseCtorGuard392 g{self, true};
    At<void*>(self, 0) = GB_GP(char, 0x140c916f0);            // vtable
    At<std::uint64_t>(self, 0xc8) = 0;
    At<std::uint64_t>(self, 0xd0) = 0;
    {
        LocalStr392H tmp;
        SetShort(&tmp.s, "TouchHandler", 12);
        sub_140ad2440(reinterpret_cast<RawString*>(static_cast<char*>(self) + 0x18), &tmp.s);
    }
    g.armed = false;
}

// 0x140616160
void TouchHandlerArcadeComponent_Ctor(void* self) {
    sub_1405eb320(self);
    BaseCtorGuard392 g{self, true};
    At<void*>(self, 0) = GB_GP(char, 0x140c91680);            // vtable
    At<std::uint64_t>(self, 0x100) = 0;                       // m_pDontClaimOwnership
    At<std::int64_t>(self, 0xe0) = -1;                        // m_activeFinger, m_secondFinger
    At<std::uint64_t>(self, 0xc8) = 0;
    At<std::uint64_t>(self, 0xd0) = 0;
    At<std::uint64_t>(self, 0xd8) = 0;
    At<std::uint64_t>(self, 0xe8) = 0;
    At<std::uint64_t>(self, 0xf0) = 0;
    {
        LocalStr392H tmp;
        std::uint64_t cap = 18;
        char* p = sub_140ad2550(&tmp.s, &cap, 0);
        tmp.s.p = p;
        tmp.s.cap = cap;
        std::memcpy(p, "TouchHandlerArcade", 18);
        p[cap] = 0;
        tmp.s.n = cap;
        sub_140ad2440(reinterpret_cast<RawString*>(static_cast<char*>(self) + 0x18), &tmp.s);
    }
    At<std::uint8_t>(self, 0xf8) = 0;                         // m_bIsPinching
    g.armed = false;
}

// 0x140615d50
void TouchHandlerArcadeComponent_EndPinchIfNeeded(void* self) {
    if (At<std::uint8_t>(self, 0xf8) == 0) return;
    LocalStr392H key;
    key.s.buf[10] = 0;
    At<std::uint8_t>(self, 0xf8) = 0;
    void* parent = At<void*>(self, 0x38);
    std::memcpy(key.s.buf, "OnPinchEnd", 10);
    key.s.n = 10;
    void* fo = sub_1405cff00(static_cast<char*>(parent) + 0x78, &key.s);
    sub_14008d190(At<void*>(fo, 0x18), nullptr);
}

}  // namespace proton

GB_HOOK(0x140616010, proton::TouchDragComponent_Ctor)
GB_HOOK(0x1406160c0, proton::TouchHandlerComponent_Ctor)
GB_HOOK(0x140616160, proton::TouchHandlerArcadeComponent_Ctor)
GB_HOOK(0x140615d50, proton::TouchHandlerArcadeComponent_EndPinchIfNeeded)
