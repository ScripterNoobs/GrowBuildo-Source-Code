// Batch pr-0394 (index 393): Proton AdProvider defaults instantiated for
// AdProviderFlurry (shared/Ad/AdProvider.h, shared/Ad/AdProviderFlurry.h).
// Vtable slots at 0x140c434b0..0x140c434f0.
//   (0x14061f5c0 AdProviderFlurry::Update() is a one-byte `ret`: skipped, too small to patch)
//   0x14061f5d0 AdProvider::OnMessage(Message&)            (return false)
//   0x14061f690 AdProviderFlurry::GetName()                ("Flurry")
//   0x14061f720 AdProviderFlurry::~AdProviderFlurry()      (deleting)
//   0x14061f870 AdProvider::ShowInterstitial(string, string, string)
//   0x14061f910 AdProvider::CacheShowInterstitial(string, string, string)
//   0x14061f9b0 AdProvider::ShowMoreApps(string, string, string)
//   0x14061fa50 AdProvider::CacheShowMoreApps(string, string, string)
// The by-value string parameters arrive by invisible reference (rdx, r8, r9)
// and are destroyed by the caller.  GetName() is devirtualised against
// AdProviderFlurry::GetName exactly like the original.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_393_types.hpp"

using namespace proton::b393;

extern "C" {
RawStr* sub_14061f690(RawStr* result, void* self);  // AdProviderFlurry::GetName
}

namespace proton {
namespace {

// LogMsg(fmt, GetName().c_str())
inline void LogNotSupported(void* self, const char* fmt) {
    using GetNameFn = RawStr* (*)(RawStr*, void*);
    GetNameFn get_name = GB_VCALL(RawStr*(RawStr*, void*), self, 0x18);
    struct Tmp {
        RawStr s;
        ~Tmp() { DisposeStr(&s); }
    } name;
    if (reinterpret_cast<void*>(get_name) == reinterpret_cast<void*>(&sub_14061f690)) {
        StrInitInline(&name.s, "Flurry", 6);
    } else {
        get_name(&name.s, self);
    }
    sub_140305160(fmt, name.s.p);
}

}  // namespace

// 0x14061f5d0: AdProvider::OnMessage -> false (rax = 0).
std::uint64_t AdProvider_OnMessage(void* /*self*/, void* /*msg*/) { return 0; }

// 0x14061f690: AdProviderFlurry::GetName.
RawStr* AdProviderFlurry_GetName(RawStr* result, void* /*self*/) {
    result->p = result->buf;
    __builtin_memcpy(result->buf, "Flurry", 7);
    result->n = 6;
    return result;
}

// 0x14061f720: AdProviderFlurry::~AdProviderFlurry (deleting).
void AdProviderFlurry_DeletingDtor(AdProviderFlurry* self) {
    DisposeStr(&self->str_10);
    sub_140af1ff0(self, 0x30);
}

// 0x14061f870: AdProvider::ShowInterstitial.
void AdProvider_ShowInterstitial(void* self, RawStr*, RawStr*, RawStr*) {
    LogNotSupported(self, "ShowInterstitial not supported by %s");
}

// 0x14061f910: AdProvider::CacheShowInterstitial.
void AdProvider_CacheShowInterstitial(void* self, RawStr*, RawStr*, RawStr*) {
    LogNotSupported(self, "CacheShowInterstitial not supported by %s");
}

// 0x14061f9b0: AdProvider::ShowMoreApps.
void AdProvider_ShowMoreApps(void* self, RawStr*, RawStr*, RawStr*) {
    LogNotSupported(self, "ShowMoreApps not supported by %s");
}

// 0x14061fa50: AdProvider::CacheShowMoreApps.
void AdProvider_CacheShowMoreApps(void* self, RawStr*, RawStr*, RawStr*) {
    LogNotSupported(self, "CacheShowMoreApps not supported by %s");
}

}  // namespace proton

GB_HOOK(0x14061f5d0, proton::AdProvider_OnMessage)
GB_HOOK(0x14061f690, proton::AdProviderFlurry_GetName)
GB_HOOK(0x14061f720, proton::AdProviderFlurry_DeletingDtor)
GB_HOOK(0x14061f870, proton::AdProvider_ShowInterstitial)
GB_HOOK(0x14061f910, proton::AdProvider_CacheShowInterstitial)
GB_HOOK(0x14061f9b0, proton::AdProvider_ShowMoreApps)
GB_HOOK(0x14061fa50, proton::AdProvider_CacheShowMoreApps)
