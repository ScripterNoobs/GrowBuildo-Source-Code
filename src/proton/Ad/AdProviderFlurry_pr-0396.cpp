// Batch pr-0396 (index 395): Proton shared/Ad/AdProviderFlurry.cpp
//
//   0x1406282b0  AdProviderFlurry::OnAddToManager(AdManager*)
//   0x1406284d0  AdProviderFlurry::TrackingOnPageView()
//   0x1406286b0  AdProviderFlurry::TrackingLog(string, string, string)
//   0x1406288c0  AdProviderFlurry::StartTimedEvent(string, string, string)
//   0x140628ad0  AdProviderFlurry::StopTimedEvent(string, string, string)
//
// Translated from the assembly (rebuild-asm chunk 140623a30.asm lines
// 3767..4560).  Each builds an OSMessage on the stack (only m_type and the
// strings are set; the other copied fields stay indeterminate exactly as in the
// original) and pushes it with the inlined BaseApp::AddOSMessage
// (deque::push_back, OSMessage copy constructor inlined, slow path
// 0x1405c18f0).  Landing pads (local OSMessage destroyed with 0x140b6d480,
// partially copied element strings disposed) are reproduced with guards.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_395_types.hpp"

extern "C" {
void sub_140305160(const char* fmt, ...);                             // LogMsg
void sub_1405c0d60(const char* fmt, ...);                             // LogError
void sub_1405c18f0(void* deque, const proton::b395::OSMessage* msg);  // deque<OSMessage>::_M_push_back_aux
void sub_140b6d480(proton::b395::OSMessage* msg);                     // OSMessage::~OSMessage
}

namespace proton {

using namespace proton::b395;

namespace {

struct DisposeOnUnwind396 {
    RawStr* s;
    ~DisposeOnUnwind396() {
        if (s != nullptr) sub_140acf650(s);
    }
};

struct OSMessageOnUnwind396 {
    OSMessage* m;
    ~OSMessageOnUnwind396() {
        if (m != nullptr) sub_140b6d480(m);
    }
};

inline void InitLocal(OSMessage* o, std::int32_t type) {
    o->s20.p = o->s20.buf;
    o->s20.buf[0] = 0;
    o->s20.n = 0;
    o->s48.p = o->s48.buf;
    o->s48.buf[0] = 0;
    o->s48.n = 0;
    o->s68.p = o->s68.buf;
    o->s68.buf[0] = 0;
    o->s68.n = 0;
    o->type = type;
}

inline void OSMessageCopy396(OSMessage* dst, const OSMessage* src) {
    std::memcpy(dst, src, 8);
    dst->s20.p = dst->s20.buf;
    std::memcpy(dst->unknown_08, src->unknown_08, 16);
    std::memcpy(&dst->f18, &src->f18, 4);
    sub_1400883a0(&dst->s20, src->s20.p, src->s20.n);
    DisposeOnUnwind396 g20{&dst->s20};
    std::memcpy(&dst->i40, &src->i40, 4);
    std::memcpy(&dst->b44, &src->b44, 1);
    dst->s48.p = dst->s48.buf;
    sub_1400883a0(&dst->s48, src->s48.p, src->s48.n);
    DisposeOnUnwind396 g48{&dst->s48};
    dst->s68.p = dst->s68.buf;
    sub_1400883a0(&dst->s68, src->s68.p, src->s68.n);
    g48.s = nullptr;
    g20.s = nullptr;
}

// GetBaseApp()->AddOSMessage(o) as inlined.
inline void PushOSMessage396(const OSMessage* o) {
    std::uint8_t* app = sub_140008d50();
    OSMessage* cur = GB_FIELD(OSMessage*, app, 0x7e8);
    if (cur == GB_FIELD(OSMessage*, app, 0x7f8) - 1) {
        sub_1405c18f0(app + 0x7b8, o);
    } else {
        OSMessageCopy396(cur, o);
        GB_FIELD(OSMessage*, app, 0x7e8) = GB_FIELD(OSMessage*, app, 0x7e8) + 1;
    }
}

inline void DestroyLocal(OSMessage* o) {
    DisposeStr(&o->s68);
    DisposeStr(&o->s48);
    DisposeStr(&o->s20);
}

void SendThreeStrings(std::int32_t type, const RawStr* a, const RawStr* b, const RawStr* c) {
    OSMessage o;
    InitLocal(&o, type);
    {
        OSMessageOnUnwind396 g{&o};
        sub_140ad2440(&o.s20, a);
        sub_140ad2440(&o.s48, b);
        sub_140ad2440(&o.s68, c);
        PushOSMessage396(&o);
        g.m = nullptr;
    }
    DestroyLocal(&o);
}

}  // namespace

// 0x1406282b0: bool AdProviderFlurry::OnAddToManager(AdManager*)
bool AdProviderFlurry_OnAddToManager(std::uint8_t* self, void* /*pAdManager*/) {
    RawStr* key = reinterpret_cast<RawStr*>(self + 0x10);  // m_flurryAPIKey
    if (key->n == 0) {
        sub_1405c0d60(GB_GP(const char, 0x140c91c38));
        // "You must call AdProviderFlurry::SetupInfo with the info you get from
        //  Flurry before you add this to the manager!"
        return false;
    }
    sub_140305160(GB_GP(const char, 0x140c91ca8));  // "AdProviderFlurry - Initting"
    OSMessage o;
    InitLocal(&o, 0x1f);   // MESSAGE_TYPE_FLURRY_INIT (31)
    {
        OSMessageOnUnwind396 g{&o};
        sub_140ad2440(&o.s20, key);
        PushOSMessage396(&o);
        g.m = nullptr;
    }
    DestroyLocal(&o);
    return true;
}

// 0x1406284d0: AdProviderFlurry::TrackingOnPageView()
void AdProviderFlurry_TrackingOnPageView(void* /*self*/) {
    OSMessage o;
    InitLocal(&o, 0x20);   // 32
    {
        OSMessageOnUnwind396 g{&o};
        PushOSMessage396(&o);
        g.m = nullptr;
    }
    DestroyLocal(&o);
}

// 0x1406286b0: AdProviderFlurry::TrackingLog(eventName, optionalKey, optionalValue)
void AdProviderFlurry_TrackingLog(void* /*self*/, const RawStr* ev, const RawStr* k, const RawStr* v) {
    SendThreeStrings(0x21, ev, k, v);
}

// 0x1406288c0: AdProviderFlurry::StartTimedEvent(eventName, optionalKey, optionalValue)
void AdProviderFlurry_StartTimedEvent(void* /*self*/, const RawStr* ev, const RawStr* k, const RawStr* v) {
    SendThreeStrings(0x29, ev, k, v);
}

// 0x140628ad0: AdProviderFlurry::StopTimedEvent(eventName, optionalKey, optionalValue)
void AdProviderFlurry_StopTimedEvent(void* /*self*/, const RawStr* ev, const RawStr* k, const RawStr* v) {
    SendThreeStrings(0x2a, ev, k, v);
}

}  // namespace proton

GB_HOOK(0x1406282b0, proton::AdProviderFlurry_OnAddToManager)
GB_HOOK(0x1406284d0, proton::AdProviderFlurry_TrackingOnPageView)
GB_HOOK(0x1406286b0, proton::AdProviderFlurry_TrackingLog)
GB_HOOK(0x1406288c0, proton::AdProviderFlurry_StartTimedEvent)
GB_HOOK(0x140628ad0, proton::AdProviderFlurry_StopTimedEvent)
