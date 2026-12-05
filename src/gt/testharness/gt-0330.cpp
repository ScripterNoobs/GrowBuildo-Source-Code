// Batch gt-0330 (work/batches.json index 329): gt-app functions at
// 0x14050d910 .. 0x140511c78, translated from
// rebuild-asm/text/chunks/14050d910.asm (Hex-Rays used as a hint only).
//
// The batch belongs to the client self-test harness (anonymous-namespace test
// cases in namespace gt). The std::function managers return the addresses of
// these typeinfo objects (names read from the typeinfo name strings):
//   0x140c75410 gt::{anon}::OrdinaryStoreOpeningClipping()::{lambda()#1}
//   0x140c75400 gt::{anon}::OrdinaryStoreOpeningClipping()::{lambda()#2}
//   0x140c753f0 gt::{anon}::PressVisualsAndRelease(Fixture&)::{lambda()#1}
//   0x140c753e0 gt::{anon}::PressVisualsAndRelease(Fixture&)::{lambda(VariantList*)#1}
//   0x140c753d0 gt::{anon}::OriginalItemPixels(Fixture&)::{lambda()#1}
//   0x140c753c0 gt::{anon}::TimerPixels(Fixture&)::{lambda()#2}
//   0x140c753b0 gt::{anon}::TimerPixels(Fixture&)::{lambda()#3}
//   0x140c753a0 gt::{anon}::OrdinaryStoreOpeningClipping()::{lambda(std::string const&)#1}
//   0x140c75390 gt::{anon}::OrdinaryStoreOpeningClipping()::{lambda(std::string const&)#2}
//   0x140c75380 gt::{anon}::PageOpacityPixels(Fixture&)::{lambda()#1}
//   0x140c75370 gt::{anon}::PageOpacityPixels(Fixture&)::{lambda(VariantList*)#1}
//   0x140c75360 gt::{anon}::PageOpacityPixels(Fixture&)::{lambda()#2}
//   0x140c75330 gt::VerifyClientLuaStoreNative()::{lambda(std::string const&)#1}
//   0x140c75320 gt::VerifyClientLuaStoreNative()::{lambda(std::string const&)#2}
//   0x140c75310 gt::VerifyClientLuaStoreNative()::{lambda()#1}
//   0x140c75300 gt::VerifyClientLuaStoreNative()::{lambda()#2}
// Which invoker belongs to which lambda is not proven, so invokers keep
// sub_<va> names.
//
// Skipped (see manifest): 0x14050d910 and 0x14050f300, the two 6.6/7.8 KB
// pixel test-case bodies with large unknown stack objects and multi-object
// landing pads; left for a dedicated pass.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_329_types.hpp"

using gt::testharness::b329::RawString329;
using gt::testharness::b329::RawVec220;
using gt::testharness::b329::Result0c;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a30(const char* what);        // std::__throw_length_error
void sub_140acf650(void* str);                            // std::string::~basic_string

// game / harness
std::uint64_t sub_140305160(void* a1, void* a2);
std::uint64_t sub_1404f27e0(float x, float y, std::int32_t r, std::int32_t g, std::int32_t b);
std::uint8_t* sub_1404a0e50(void* first, void* last, std::uint8_t* dest);
void* sub_140008d50();
std::uint64_t sub_1405d1960(void* a1);
void sub_1405d8400(void* a1);
std::uint64_t sub_1405e9590(void* entity, RawString329* name);
std::uint64_t sub_1402b1b10(void* a1);
std::uint64_t sub_14039b980(void* a1, void* a2);
}

namespace gt::testharness {
namespace {

// std::function _M_manager for a locally stored functor that is trivially
// copyable (clone copies the stored pointer-sized value).
inline bool ManagerLocalCopy(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}

// std::function _M_manager for an empty functor (clone/destroy do nothing).
inline bool ManagerEmpty(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

struct StringGuard329 {
    RawString329* s;
    ~StringGuard329() { sub_140acf650(s); }
};

}  // namespace

bool sub_140511360(void** d, void** s, std::int32_t op) { return ManagerLocalCopy(d, s, op, GB_GP(char, 0x140c75410)); }
bool sub_1405113a0(void** d, void** s, std::int32_t op) { return ManagerLocalCopy(d, s, op, GB_GP(char, 0x140c75400)); }
bool sub_1405113f0(void** d, void** s, std::int32_t op) { return ManagerLocalCopy(d, s, op, GB_GP(char, 0x140c753f0)); }
bool sub_140511440(void** d, void** s, std::int32_t op) { return ManagerLocalCopy(d, s, op, GB_GP(char, 0x140c753e0)); }
bool sub_140511490(void** d, void** s, std::int32_t op) { return ManagerLocalCopy(d, s, op, GB_GP(char, 0x140c753d0)); }
bool sub_1405114e0(void** d, void** s, std::int32_t op) { return ManagerLocalCopy(d, s, op, GB_GP(char, 0x140c753c0)); }
bool sub_140511530(void** d, void** s, std::int32_t op) { return ManagerLocalCopy(d, s, op, GB_GP(char, 0x140c753b0)); }
bool sub_140511570(void** d, void** s, std::int32_t op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c753a0)); }
bool sub_1405115a0(void** d, void** s, std::int32_t op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c75390)); }
bool sub_1405115e0(void** d, void** s, std::int32_t op) { return ManagerLocalCopy(d, s, op, GB_GP(char, 0x140c75380)); }
bool sub_140511630(void** d, void** s, std::int32_t op) { return ManagerLocalCopy(d, s, op, GB_GP(char, 0x140c75370)); }
bool sub_140511670(void** d, void** s, std::int32_t op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c75360)); }
bool sub_1405116e0(void** d, void** s, std::int32_t op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c75320)); }
bool sub_140511710(void** d, void** s, std::int32_t op) { return ManagerEmpty(d, s, op, GB_GP(char, 0x140c75330)); }
bool sub_140511740(void** d, void** s, std::int32_t op) { return ManagerLocalCopy(d, s, op, GB_GP(char, 0x140c75310)); }
bool sub_140511780(void** d, void** s, std::int32_t op) { return ManagerLocalCopy(d, s, op, GB_GP(char, 0x140c75300)); }

// _M_invoke: return the captured bool/byte (movzx eax, byte [*data]).
std::uint32_t sub_1405113e0(void** data) { return *static_cast<std::uint8_t*>(*data); }
std::uint32_t sub_140511480(void** data) { return *static_cast<std::uint8_t*>(*data); }
std::uint32_t sub_1405114d0(void** data) { return *static_cast<std::uint8_t*>(*data); }
std::uint32_t sub_1405116d0(void** data) { return *static_cast<std::uint8_t*>(*data); }

// _M_invoke: ++captured int.
void sub_140511430(void** data) { *static_cast<std::int32_t*>(*data) += 1; }
void sub_140511620(void** data) { *static_cast<std::int32_t*>(*data) += 1; }

// _M_invoke: return the captured float.
float sub_140511520(void** data) { return *static_cast<float*>(*data); }
float sub_1405115d0(void** data) { return *static_cast<float*>(*data); }

// _M_invoke returning a 12-byte value through a hidden result pointer.
Result0c* sub_1405116b0(Result0c* out, void** data) {
    std::uint8_t v = *static_cast<std::uint8_t*>(*data);
    out->byte_0 = 0;
    out->byte_2 = 0;
    out->dword_4 = 2;
    out->byte_8 = 0;
    out->byte_1 = v;
    return out;
}

// _M_invoke(data, arg&&): forwards the argument with a fixed original object.
std::uint64_t sub_1405117c0(void** data, void** arg) {
    (void)data;
    return sub_140305160(GB_GP(char, 0x140c73100), *arg);
}
std::uint64_t sub_1405117d0(void** data, void** arg) {
    (void)data;
    return sub_140305160(GB_GP(char, 0x140c73123), *arg);
}

// Deleting destructors of 0x28-byte heap objects.
void sub_1405117e0(void* p) { sub_140af1ff0(p, 0x28); }
void sub_1405117f0(void* p) { sub_140af1ff0(p, 0x28); }

// Pixel probes: sub_1404f27e0(x, y, r, g, b) checks the framebuffer colour.
std::uint64_t sub_140511870() {
    return sub_1404f27e0(GB_G(const float, 0x140c754a4), GB_G(const float, 0x140c754a0), 0x80, 0x40, 0x20);
}

std::uint64_t sub_1405118b0() {
    sub_1404f27e0(GB_G(const float, 0x140c754ac), GB_G(const float, 0x140c754a8), 0xff, 0, 0);
    sub_1404f27e0(GB_G(const float, 0x140c754b0), GB_G(const float, 0x140c754a8), 0, 0xff, 0);
    sub_1404f27e0(GB_G(const float, 0x140c754ac), GB_G(const float, 0x140c754a4), 0, 0, 0xff);
    return sub_1404f27e0(GB_G(const float, 0x140c754b0), GB_G(const float, 0x140c754a4), 0xff, 0xff, 0);
}

std::uint64_t sub_140511960() {
    sub_1404f27e0(GB_G(const float, 0x140c754ac), GB_G(const float, 0x140c754a8), 0, 0xff, 0);
    return sub_1404f27e0(GB_G(const float, 0x140c754b0), GB_G(const float, 0x140c754a8), 0xff, 0, 0);
}

std::uint64_t sub_1405119c0() {
    sub_1404f27e0(GB_G(const float, 0x140c754ac), GB_G(const float, 0x140c754a8), 0, 0, 0xff);
    return sub_1404f27e0(GB_G(const float, 0x140c754b0), GB_G(const float, 0x140c754a8), 0xff, 0xff, 0);
}

std::uint64_t sub_140511a20() {
    sub_1404f27e0(GB_G(const float, 0x140c754a8), GB_G(const float, 0x140c754b4), 0xff, 0, 0);
    sub_1404f27e0(GB_G(const float, 0x140c754a4), GB_G(const float, 0x140c754b4), 0, 0xff, 0);
    sub_1404f27e0(GB_G(const float, 0x140c754b8), GB_G(const float, 0x140c754b4), 0xff, 0xff, 0xff);
    return sub_1404f27e0(GB_G(const float, 0x140c754a8), GB_G(const float, 0x140c754ac), 0, 0, 0xff);
}

std::uint64_t sub_140511ad0() {
    sub_1404f27e0(GB_G(const float, 0x140c754ac), GB_G(const float, 0x140c754a0), 0x17, 0x34, 0x51);
    return sub_1404f27e0(GB_G(const float, 0x140c754b0), GB_G(const float, 0x140c754a0), 0, 0xff, 0);
}

// std::vector<T /*0x220 bytes*/>::vector(first, last, n): allocate n elements
// and uninitialized-copy [first, last).
std::uint8_t* sub_140511b30(RawVec220* v, void* first, void* last, std::uint64_t n) {
    if (n > 0x3c3c3c3c3c3c3cull) {
        sub_140b99a30(GB_GP(const char, 0x140c73140));  // "cannot create std::vector larger than max_size()"
    }
    std::uint64_t bytes = n * 0x220;
    std::uint8_t* p = nullptr;
    if (n != 0) {
        p = static_cast<std::uint8_t*>(sub_140af2030(bytes));
    }
    v->end = p;
    v->cap = p + bytes;
    v->begin = p;
    std::uint8_t* e = sub_1404a0e50(first, last, p);
    v->end = e;
    return e;
}

// Frame-step lambda: two app ticks, entity function "OnUpdate", then a
// harness step on capture +8.
std::uint64_t sub_140511bb0(void** cap) {
    char* app = static_cast<char*>(sub_140008d50());
    sub_1405d1960(app + 0x1c0);
    void* g = GB_G(void*, 0x140d04a50);
    sub_1405d8400(g);
    app = static_cast<char*>(sub_140008d50());
    sub_1405d1960(app + 0x1c0);
    sub_1405d8400(g);
    void* entity = *static_cast<void**>(cap[0]);
    {
        RawString329 name;
        name.ptr = name.buf;
        const char lit[9] = "OnUpdate";
        for (int i = 0; i < 9; ++i) name.buf[i] = lit[i];
        name.len = 8;
        StringGuard329 guard{&name};
        sub_1405e9590(entity, &name);
    }
    return sub_1402b1b10(cap[1]);
}

std::uint64_t sub_140511c70(void** data, void* arg) { return sub_14039b980(*data, arg); }

}  // namespace gt::testharness

GB_HOOK(0x140511360, gt::testharness::sub_140511360)
GB_HOOK(0x1405113a0, gt::testharness::sub_1405113a0)
GB_HOOK(0x1405113e0, gt::testharness::sub_1405113e0)
GB_HOOK(0x1405113f0, gt::testharness::sub_1405113f0)
GB_HOOK(0x140511430, gt::testharness::sub_140511430)
GB_HOOK(0x140511440, gt::testharness::sub_140511440)
GB_HOOK(0x140511480, gt::testharness::sub_140511480)
GB_HOOK(0x140511490, gt::testharness::sub_140511490)
GB_HOOK(0x1405114d0, gt::testharness::sub_1405114d0)
GB_HOOK(0x1405114e0, gt::testharness::sub_1405114e0)
GB_HOOK(0x140511520, gt::testharness::sub_140511520)
GB_HOOK(0x140511530, gt::testharness::sub_140511530)
GB_HOOK(0x140511570, gt::testharness::sub_140511570)
GB_HOOK(0x1405115a0, gt::testharness::sub_1405115a0)
GB_HOOK(0x1405115d0, gt::testharness::sub_1405115d0)
GB_HOOK(0x1405115e0, gt::testharness::sub_1405115e0)
GB_HOOK(0x140511620, gt::testharness::sub_140511620)
GB_HOOK(0x140511630, gt::testharness::sub_140511630)
GB_HOOK(0x140511670, gt::testharness::sub_140511670)
GB_HOOK(0x1405116b0, gt::testharness::sub_1405116b0)
GB_HOOK(0x1405116d0, gt::testharness::sub_1405116d0)
GB_HOOK(0x1405116e0, gt::testharness::sub_1405116e0)
GB_HOOK(0x140511710, gt::testharness::sub_140511710)
GB_HOOK(0x140511740, gt::testharness::sub_140511740)
GB_HOOK(0x140511780, gt::testharness::sub_140511780)
GB_HOOK(0x1405117c0, gt::testharness::sub_1405117c0)
GB_HOOK(0x1405117d0, gt::testharness::sub_1405117d0)
GB_HOOK(0x1405117e0, gt::testharness::sub_1405117e0)
GB_HOOK(0x1405117f0, gt::testharness::sub_1405117f0)
GB_HOOK(0x140511870, gt::testharness::sub_140511870)
GB_HOOK(0x1405118b0, gt::testharness::sub_1405118b0)
GB_HOOK(0x140511960, gt::testharness::sub_140511960)
GB_HOOK(0x1405119c0, gt::testharness::sub_1405119c0)
GB_HOOK(0x140511a20, gt::testharness::sub_140511a20)
GB_HOOK(0x140511ad0, gt::testharness::sub_140511ad0)
GB_HOOK(0x140511b30, gt::testharness::sub_140511b30)
GB_HOOK(0x140511bb0, gt::testharness::sub_140511bb0)
GB_HOOK(0x140511c70, gt::testharness::sub_140511c70)
