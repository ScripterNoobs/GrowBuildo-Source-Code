// batch_364_types.hpp - shared helpers/layout notes for batch pr-0365 (index 364):
// Proton SDK Manager/* (VariantDB, Console, GameTimer, MessageManager,
// ResourceManager) and Renderer/Surface functions at 0x1405d0ce0..0x1405d74a7.
//
// Layouts are accessed with explicit byte offsets (GB_FIELD style) because the
// owning Proton classes have no shared header in include/ yet:
//
//   Variant (0x48): +0x00 type, +0x08 qword, +0x10 data[16], +0x20 std::string,
//                   +0x40 boost::signals2::signal<void(Variant*)>* m_pSig_onChanged
//   Message (0x310, operator new): +0x00 trackable shared_ptr px, +0x08 pn,
//                   +0x10 m_type, +0x14 m_timerMethod, +0x18 m_class,
//                   +0x1c m_parm1, +0x20 m_parm2, +0x24 m_parm3, +0x28 m_parm4,
//                   +0x2c m_deliveryTime, +0x30 Variant m_variant,
//                   +0x78 VariantList (7 x Variant), +0x2b8 m_pTargetEntity,
//                   +0x2c0 m_pComponent, +0x2c8 std::string m_varName,
//                   +0x2e8 std::string m_stringParm, +0x308 m_pStaticFunction
//   MessageManager: +0x08 std::list<Message*> game list (size +0x18),
//                   +0x20 std::list<Message*> system list (size +0x30)
//   GameTimer: +0x08 m_lastTimeMS, +0x0c m_timeMS, +0x10 m_fpsTimer,
//              +0x14 m_gameTimer, +0x18 m_shadowOffset, +0x1c m_fps,
//              +0x20 m_fpsTemp, +0x24 m_bGameTimerPaused, +0x28 m_deltaMS,
//              +0x2c m_deltaFloat, +0x30 std::deque<float> m_tickHistory,
//              +0x80 m_shadowGameTick, +0x84 m_lockedTimestepMS
//   Console: +0x08 boost::signals2 signal (vtable, +0x18 pn),
//            +0x20 m_maxLines, +0x28 std::deque<std::string> m_log
//   ResourceManager (0x38): +0x08 std::map<std::string, Resource*>
//                   (header +0x10, root +0x18, leftmost +0x20, rightmost +0x28,
//                   count +0x30); node 0x48, key +0x20, value +0x40
//   Resource (0x10): +0x00 Surface*, +0x08 type
#pragma once
#include <cstddef>
#include <cstdint>

#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void sub_140acf650(void* s);                              // basic_string::_M_dispose (out of line)
void sub_140ad2440(void* dst, const void* src);           // basic_string::_M_assign
void sub_1400883a0(void* s, const char* p, std::uint64_t n);  // basic_string::_M_construct(range)
void sub_140b99a30(const char* what);                     // std::__throw_length_error
void sub_140001a90(void* pn);                             // sp_counted_base::release
std::uint64_t sub_140305160(const char* fmt, ...);        // LogMsg
char* sub_140008d50();                                    // GetBaseApp()
}

namespace proton::b364 {

using gt::enet::RawString;

template <class T>
inline T& F(const void* base, std::uintptr_t off) { return GB_FIELD(T, base, off); }
inline char* At(const void* base, std::uintptr_t off) {
    return reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

// Runs f() only when the scope is left by an exception (the original landing
// pads); disarm() on the normal path.
template <class Fn>
struct OnUnwind {
    Fn f;
    bool armed = true;
    ~OnUnwind() {
        if (armed) f();
    }
    void disarm() { armed = false; }
};
template <class Fn>
OnUnwind(Fn) -> OnUnwind<Fn>;

// Empty SSO string in place (p = buf, n = 0, buf[0] = 0).
inline void StrInitEmpty(RawString* s) {
    s->buf[0] = 0;
    s->p = s->buf;
    s->n = 0;
}
// Inline ~basic_string normal path.
inline void StrFree(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// boost::detail::sp_counted_base::weak_release with the devirtualised
// _M_destroy check (0x1400014a0 is the default destroy()).
inline void WeakRelease(void* pn) {
    if (!pn) return;
    if (__atomic_sub_fetch(&F<std::int32_t>(pn, 0xc), 1, __ATOMIC_ACQ_REL) != 0) return;
    auto vt = F<std::uintptr_t>(pn, 0);
    auto destroy = F<void (*)(void*)>(reinterpret_cast<void*>(vt), 0x18);
    if (reinterpret_cast<void*>(destroy) == GB_GP(void, 0x1400014a0))
        F<void (*)(void*)>(reinterpret_cast<void*>(vt), 0x8)(pn);
    else
        destroy(pn);
}

}  // namespace proton::b364
