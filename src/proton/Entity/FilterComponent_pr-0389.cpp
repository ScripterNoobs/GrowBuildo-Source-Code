// Batch pr-0389 (batch index 388): Proton shared/Entity/FilterComponent.cpp
//
//   0x140606580  FilterComponent::~FilterComponent()
//   0x1406075e0  FilterComponent::OnAdd(Entity*)
//
// Translated from the disassembly.  string("FilterComp") + name and
// string("Filter") + name are reproduced as the inlined operator+ (length
// check, _M_append, move construction of the result).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_388_types.hpp"

namespace proton {

using namespace proton::b388;

namespace {

// operator+(const char* lit, const string& rhs): tmp(lit); tmp.append(rhs);
// result = std::move(tmp).
inline void ConcatInto(RawString* result, RawString* tmp, const RawString* rhs, std::uint64_t maxAppend) {
    std::uint64_t n = rhs->n;
    const char* p = rhs->p;
    if (maxAppend < n) sub_140b99a30(GB_GP(const char, 0x140c8fa60));  // "basic_string::append"
    RawString* r = sub_140ad2390(tmp, p, n);
    StrMove(result, r);
}

}  // namespace

// 0x140606580
void FilterComponent_dtor(void* self)
{
    F<std::uintptr_t>(self, 0) = GB_G(std::uintptr_t, 0x140d07e80) + 0x10;
    sub_1405ed160(self);
}

// 0x1406075e0
void FilterComponent_OnAdd(char* self, char* ent)
{
    F<char*>(self, 0x38) = ent;
    F<std::int32_t>(ent, 0xdc) += 1;  // Entity::OnFilterAdd()

    {
        LStr name;
        StrLit(&name.s, "functionName", 12);
        char* v = static_cast<char*>(sub_1405cfad0(self + 0x40, &name.s));
        F<RawString*>(self, 0xa0) = reinterpret_cast<RawString*>(v + 0x20);  // m_pFunctionName
        name.release();
    }
    {
        Variant388 def;
        VarTempInit(&def, 5, 0);  // uint32(Entity::FILTER_ALLOW)
        OnUnwind gd{[&] { sub_140622750(&def); }};
        {
            LStr name;
            StrLit(&name.s, "filterSetting", 13);
            Variant388* v = static_cast<Variant388*>(sub_1405cf700(self + 0x40, &name.s, &def));
            F<std::uint32_t*>(self, 0x98) = VarU32(v);  // m_pFilterSetting
            name.release();
        }
        gd.disarm();
        sub_140622750(&def);
    }
    {
        // SetName(string("FilterComp") + *m_pFunctionName)
        LStr tmp;
        StrLit(&tmp.s, "FilterComp", 10);
        LStr result;
        result.live = false;
        ConcatInto(&result.s, &tmp.s, F<RawString*>(self, 0xa0), 0x7ffffffffffffff4ull);
        result.live = true;
        sub_140ad2440(reinterpret_cast<RawString*>(self + 0x18), &result.s);
        result.release();
        tmp.release();
    }
    {
        // GetParent()->GetFunction(string("Filter") + *m_pFunctionName)
        //   ->sig_function.connect(1, bind(&FilterComponent::FilterOnInput, this, _1))
        LStr tmp;
        StrLit(&tmp.s, "Filter", 6);
        char* parent = F<char*>(self, 0x38);
        LStr result;
        result.live = false;
        ConcatInto(&result.s, &tmp.s, F<RawString*>(self, 0xa0), 0x7ffffffffffffff8ull);
        result.live = true;
        char* fo = sub_1405cff00(parent + 0x78, &result.s);
        Slot388 slot;
        SlotBuildFn(&slot, 0x140c90360, GB_GP(void, 0x140602cd0), self, &sub_1400ab140);
        {
            OnUnwind gs{[&] { sub_1400040b0(&slot); }};
            sub_140001b10(&slot, self + 0x8);
            std::int32_t group = 1;
            alignas(16) std::uint64_t conn[2];
            sub_140097750(conn, F<void*>(fo, 0x18), &group, &slot);
            if (void* pn = reinterpret_cast<void*>(conn[1])) WeakRelease(pn, GB_GP(char, 0x1400014a0));
            gs.disarm();
        }
        sub_1400040b0(&slot);
        result.release();
        tmp.release();
    }
}

}  // namespace proton

GB_HOOK(0x140606580, proton::FilterComponent_dtor)
GB_HOOK(0x1406075e0, proton::FilterComponent_OnAdd)
