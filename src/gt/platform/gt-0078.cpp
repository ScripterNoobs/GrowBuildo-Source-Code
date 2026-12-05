// Batch gt-0078 (work/batches.json index 77): gt-app functions at
// 0x14015c9c0..0x14015df20.  Almost all of them are std::function helper
// instantiations (_M_manager / _M_invoke) of lambdas inside the class
// NativeConnectMenu (names from the lambda typeinfo strings next to the
// managers, e.g. 0x140be04f8 -> "NativeConnectMenu::HandleTankPacket(
// unsigned char*, unsigned)::{lambda()#1}"), plus
//   0x14015d8b0  std::vector<std::string>::emplace_back(std::string&&)
//   0x14015df20  std::map<std::string, std::string>::_M_erase (0x60-byte nodes)
// Translated from text/chunks/140151ff0.asm (lines 8958-10340) and
// out/cache/text.dis; Hex-Rays used as a hint only.
//
// libstdc++ std::function layout: _Any_data[16] +0x00, _M_manager +0x10,
// _M_invoker +0x18.  Manager ops: 0 get_type_info, 1 get_functor_ptr,
// 2 clone, 3 destroy; every manager returns false.
//
// NativeConnectMenu fields used (opaque, by offset):
//   +0x4e8 std::function<void()>      +0xf80 / +0xfa8 / +0x1030 sub-objects
//   +0xff0 object (returned by address) +0xff8 u32 clock seconds
//   +0xffc u32 clock base (ms)        +0x11bc u8   +0x11c0 u32
//   +0x11d4 u8 record-timestamps flag +0x690 pointer
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>  // gt::inventory::CxxString (std::string layout)

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                    // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                            // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                    // __cxa_allocate_exception
void sub_140af2410(void* e);                                                // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);            // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                              // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                                // std::logic_error::~logic_error
[[noreturn]] void sub_140b99a30(const char* what);                          // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                                          // std::__throw_bad_function_call
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);            // string::_M_append
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1,
                    const char* s, std::uint64_t len2);                     // string::_M_replace
char* getenv(const char* name) noexcept;                                    // import thunk 0x1409e1638

// original code
std::uint64_t sub_140305160(const char* fmt, ...);  // logger
void sub_140001520(void* out_str, int v);           // std::to_string(int)
void sub_14012ad30(void* menu, void* str);
std::uint32_t sub_140160ce0(const void* any_data);  // invoker: current time (ms)
void sub_14078c440(void* a, void* b);
void sub_140089660(void* p);
std::uint64_t sub_140826390(void* a, void* b, int c, std::uint32_t d, std::uint32_t e);
std::uint64_t sub_14014d450(void* menu, void* a2, std::uint32_t a3);

// helpers of this batch referenced as std::function members
std::uint64_t sub_14015ce90(void* data, void* str);
void* sub_14015cb00(const void* data);
bool sub_14015cb10(void* dest, const void* src, int op);
}

namespace gt::platform {

namespace {
using gt::inventory::CxxString;

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// --- std::function manager bodies (locally stored functors) ---------------

// Empty functor: clone / destroy do nothing.
inline bool ManagerEmpty(void** dest, void* src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// Trivially copyable 8-byte functor.
inline bool Manager8(void** dest, void** src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}

// Trivially copyable 16-byte functor.
inline bool Manager16(void** dest, void** src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        void* a = src[0];
        void* b = src[1];
        dest[0] = a;
        dest[1] = b;
    }
    return false;
}

#define TI(VA) GB_GP(const void, VA)

// --- std::string helpers mirroring the inlined libstdc++ code -------------

inline std::uint64_t Capacity(const CxxString* s) {
    return s->ptr == s->buf ? 15 : s->capacity;
}

// Inlined basic_string(basic_string&&): steal or copy the local buffer
// (len + 1 bytes), then reset the source to empty.
inline void MoveStr(CxxString* d, CxxString* s) {
    d->ptr = d->buf;
    if (s->ptr == s->buf) {
        std::uint32_t n = static_cast<std::uint32_t>(s->length + 1) & 0x3f;
        for (std::uint32_t i = 0; i < n; ++i) d->buf[i] = s->buf[i];
    } else {
        d->ptr = s->ptr;
        d->capacity = s->capacity;
    }
    d->length = s->length;
    s->ptr = s->buf;
    s->length = 0;
    s->buf[0] = 0;
}

// Inlined ~basic_string().
inline void DisposeStr(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

struct StrLocal {
    CxxString s;
    StrLocal() {
        s.ptr = s.buf;
        s.length = 0;
        s.buf[0] = 0;
    }
    ~StrLocal() { DisposeStr(&s); }
    StrLocal(const StrLocal&) = delete;
    StrLocal& operator=(const StrLocal&) = delete;
};

constexpr std::uint64_t kStrMax = 0x7ffffffffffffffeull;

// out = std::move(lhs) + std::move(rhs)  (libstdc++ operator+(string&&, string&&))
inline void ConcatMove(CxxString* out, CxxString* lhs, CxxString* rhs) {
    std::uint64_t size = lhs->length + rhs->length;
    CxxString* r;
    if (size > Capacity(lhs) && size <= Capacity(rhs)) {
        r = static_cast<CxxString*>(sub_140acf670(rhs, 0, 0, lhs->ptr, lhs->length));
    } else {
        if (kStrMax - lhs->length < rhs->length) sub_140b99a30(GB_GP(const char, 0x140bdfaa3));  // "basic_string::append"
        r = static_cast<CxxString*>(sub_140ad2390(lhs, rhs->ptr, rhs->length));
    }
    MoveStr(out, r);
}

// --- local std::function object ------------------------------------------

using Manager = bool (*)(void*, const void*, int);
struct LocalFunction {
    void* data[2];
    Manager manager;
    void* invoker;
    ~LocalFunction() {
        if (manager != nullptr) manager(this, this, 3);
    }
};
static_assert(sizeof(LocalFunction) == 0x20);

// Closure of HandleTankPacket::{lambda()#2} and of its inner
// {lambda(const std::string&)#1}: {menu, holder}; holder+0x38 -> u8.
struct TankPacketClosure {
    void* menu;    // +0x00 NativeConnectMenu*
    void* holder;  // +0x08
};
static_assert(sizeof(TankPacketClosure) == 0x10);

// std::vector<std::string>
struct StringVector {
    CxxString* start;   // +0x00
    CxxString* finish;  // +0x08
    CxxString* eos;     // +0x10
};
static_assert(sizeof(StringVector) == 0x18);

// Element relocation of vector<string>::_M_realloc_append (no source reset).
inline void RelocateStr(CxxString* d, CxxString* s) {
    d->ptr = d->buf;
    if (s->ptr == s->buf) {
        std::uint32_t n = static_cast<std::uint32_t>(s->length + 1);
        for (std::uint32_t i = 0; i < n; ++i) d->buf[i] = s->buf[i];
    } else {
        d->ptr = s->ptr;
        d->capacity = s->capacity;
    }
    d->length = s->length;
}

}  // namespace

// ===== managers ===========================================================

// 0x14015c9c0: NativeConnectMenu::Start(gt::LoginData, bool)::{lambda()#1}
bool StartLambda1_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TI(0x140be0548)); }
// 0x14015c9f0: NativeConnectMenu::SteamServices()::{lambda(WorldTileData&,u16,u16,bool)#1}::...::{lambda()#1}
bool SteamServicesInnerLambda_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TI(0x140be0538)); }
// 0x14015ca20: NativeConnectMenu::ReconnectContext()::{lambda(...)#1}::...::{lambda...}
bool ReconnectContextInnerLambda_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TI(0x140be0528)); }
// 0x14015ca50: NativeConnectMenu::ScheduleConsoleMessage(const std::string&, int)::{lambda(std::unique_ptr<...>)#1}
bool ScheduleConsoleMessageLambda_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TI(0x140be0518)); }
// 0x14015ca80: NativeConnectMenu::HandleTextGameMessage(const std::vector<u8>&)::{lambda(int, const std::string&...)#1}::...
bool HandleTextGameMessageInnerLambda_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TI(0x140be0508)); }

// 0x14015cab0: HandleTankPacket::{lambda()#1}::operator() -> menu+0x11bc
bool TankPacketLambda1_Invoke(void* const* data) {
    return GB_FIELD(std::uint8_t, data[0], 0x11bc);
}

// 0x14015cac0: HandleTankPacket::{lambda()#1}
bool TankPacketLambda1_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TI(0x140be04f8)); }

// 0x14015cb00: HandleTankPacket::{lambda()#2}::...::{lambda()#1} -> &menu+0xff0
void* TankPacketLambda2Inner1_Invoke(void* const* data) {
    return static_cast<char*>(data[0]) + 0xff0;
}

// 0x14015cb10: HandleTankPacket::{lambda()#2}::...::{lambda()#1}
bool TankPacketLambda2Inner1_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TI(0x140be04e8)); }
// 0x14015cb50: HandleTankPacket::{lambda()#2}::...::{lambda()#2}
bool TankPacketLambda2Inner2_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TI(0x140be04d8)); }
// 0x14015cb80: HandleTankPacket::{lambda()#2}::...::{lambda(const std::string&)#1}
bool TankPacketLambda2Log_Manager(void** d, void** s, int op) { return Manager16(d, s, op, TI(0x140be04c8)); }
// 0x14015cbc0: HandleTankPacket::{lambda()#2}
bool TankPacketLambda2_Manager(void** d, void** s, int op) { return Manager16(d, s, op, TI(0x140be04b8)); }
// 0x14015cc00: HandleTankPacket::{lambda()#3}
bool TankPacketLambda3_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TI(0x140be04a8)); }

// 0x14015cc40: _Function_handler<void(gt::PlayerItems&, const gt::ItemDatabase&),
//              void(*)(gt::PlayerItems&, const gt::ItemDatabase&)>::_M_invoke
void PlayerItemsFnPtr_Invoke(void* const* data, void* items, void* db) {
    reinterpret_cast<void (*)(void*, void*)>(data[0])(items, db);
}

// 0x14015cc50: function pointer void(*)(gt::PlayerItems&, const gt::ItemDatabase&)
bool PlayerItemsFnPtr_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TI(0x140be0488)); }
// 0x14015cc90: HandleTankPacket::{lambda()#10}
bool TankPacketLambda10_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TI(0x140be0478)); }
// 0x14015ccd0: HandleTankPacket::{lambda(const gt::AdventureEffect&)#1}
bool TankPacketAdventureEffectLambda_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TI(0x140be0468)); }
// 0x14015cd10: HandleTankPacket::{lambda()#11}
bool TankPacketLambda11_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TI(0x140be0458)); }
// 0x14015cd40: HandleTankPacket::{lambda()#12}
bool TankPacketLambda12_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TI(0x140be0448)); }
// 0x14015cd70: HandleTankPacket::{lambda(unsigned, unsigned)#1}
bool TankPacketLambdaUU_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TI(0x140be0438)); }
// 0x14015cdb0: HandleTankPacket::{lambda()#19}::...::{lambda(unsigned, unsigned)#1}
bool TankPacketLambda19InnerUU_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TI(0x140be0428)); }
// 0x14015cdf0: HandleTankPacket::{lambda()#19}::...::{lambda()#1}
bool TankPacketLambda19Inner_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TI(0x140be0418)); }
// 0x14015ce20: HandleTankPacket::{lambda()#25}::...::{lambda()#1}
bool TankPacketLambda25Inner_Manager(void** d, void* s, int op) { return ManagerEmpty(d, s, op, TI(0x140be0408)); }
// 0x14015ce50: NativeConnectMenu::HandleFunction(const std::array<gt::WireVariant,6>&, int)::{lambda(..., int)#1}
bool HandleFunctionLambda_Manager(void** d, void** s, int op) { return Manager8(d, s, op, TI(0x140be03f8)); }

// ===== invokers ===========================================================

// 0x14015ce90: HandleTankPacket::{lambda()#2}::...::{lambda(const std::string&)#1}
// Forward the line to the menu, then optionally log it.
std::uint64_t TankPacketLambda2Log_Invoke(TankPacketClosure* c, CxxString* line) {
    sub_14012ad30(c->menu, line);
    char* env = getenv(GB_GP(const char, 0x140bdfa60));  // "GT_VERIFY_PACKET_ENTRY"
    if (env == nullptr) return 0;
    std::uint8_t* type = GB_FIELD(std::uint8_t*, c->holder, 0x38);
    // "Native packet watcher: type%u pending%u %s"
    return sub_140305160(GB_GP(const char, 0x140bdfa78), static_cast<std::uint32_t>(*type),
                         GB_FIELD(std::uint32_t, c->menu, 0x11c0), line->ptr);
}

// 0x14015cef0: HandleTankPacket::{lambda()#2}::operator()
// Builds "H:M: REC: <type>" (12-hour clock from the menu's clock base) and
// passes it to the local {lambda(const std::string&)#1}.
void TankPacketLambda2_Invoke(TankPacketClosure* closure) {
    TankPacketClosure cl = *closure;
    void* menu = cl.menu;

    LocalFunction log_fn{{cl.menu, cl.holder},
                         GB_G(Manager, 0x140be0558),  // 0x14015cb80
                         reinterpret_cast<void*>(&sub_14015ce90)};
    LocalFunction now_fn{{nullptr, nullptr},
                         GB_G(Manager, 0x140be0560),  // 0x14015cb50
                         reinterpret_cast<void*>(&sub_140160ce0)};
    LocalFunction clock_fn{{cl.menu, nullptr},
                           GB_G(Manager, 0x140be0568),  // 0x14015cb10
                           reinterpret_cast<void*>(&sub_14015cb00)};

    if (GB_FIELD(std::uint8_t, menu, 0x11d4) == 0) {
        // The original calls the known manager 0x14015cb10 directly here.
        clock_fn.manager = &sub_14015cb10;
        return;
    }

    std::int32_t base_sec = GB_FIELD(std::int32_t, menu, 0xff8);
    std::uint8_t* type = GB_FIELD(std::uint8_t*, cl.holder, 0x38);
    std::uint32_t now = sub_140160ce0(&now_fn);
    std::uint32_t elapsed = (now - GB_FIELD(std::uint32_t, menu, 0xffc)) / 1000u;
    std::int32_t t = static_cast<std::int32_t>(elapsed + static_cast<std::uint32_t>(base_sec));
    std::int32_t day = t % 86400;
    std::int32_t hour = day / 3600;
    std::int32_t minute = (day - hour * 3600) / 60;

    StrLocal s_type, s_min, s_hour;
    sub_140001520(&s_type.s, *type);
    sub_140001520(&s_min.s, minute);
    if (day > 46799)
        sub_140001520(&s_hour.s, hour - 12);
    else
        sub_140001520(&s_hour.s, hour);

    if (s_hour.s.length == kStrMax) sub_140b99a30(GB_GP(const char, 0x140bdfaa3));  // "basic_string::append"
    StrLocal t1;
    MoveStr(&t1.s, static_cast<CxxString*>(sub_140ad2390(&s_hour.s, GB_GP(const char, 0x140bdfab8), 1)));  // ":"
    StrLocal t2;
    ConcatMove(&t2.s, &t1.s, &s_min.s);
    if (kStrMax - t2.s.length < 7) sub_140b99a30(GB_GP(const char, 0x140bdfaa3));
    StrLocal t3;
    MoveStr(&t3.s, static_cast<CxxString*>(sub_140ad2390(&t2.s, GB_GP(const char, 0x140bdfaba), 7)));  // ": REC: "
    StrLocal line;
    ConcatMove(&line.s, &t3.s, &s_type.s);

    if (log_fn.manager == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, CxxString*)>(log_fn.invoker)(&log_fn, &line.s);
}

namespace {
// Exception object guard for the logic_error construction (the original's
// landing pad frees the exception when the constructor throws).
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};
}  // namespace

// 0x14015d7c0: HandleTankPacket::{lambda()#3}::operator(): call the menu's
// std::function<void()> at +0x4e8, or throw logic_error when it is empty.
void TankPacketLambda3_Invoke(void* const* data) {
    char* menu = static_cast<char*>(data[0]);
    if (GB_FIELD(void*, menu, 0x4f8) != nullptr) {
        reinterpret_cast<void (*)(void*)>(GB_FIELD(void*, menu, 0x500))(menu + 0x4e8);
        return;
    }
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, GB_GP(const char, 0x140bdfac2));  // "IAP packet owner unavailable"
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// 0x14015d830: HandleTankPacket::{lambda()#10}::operator()
void TankPacketLambda10_Invoke(void* const* data) {
    char* menu = static_cast<char*>(data[0]);
    sub_14078c440(menu + 0xfa8, menu + 0xf80);
    sub_140089660(GB_FIELD(void*, data[0], 0x690));
}

// 0x14015d870: lambda invoker (u32, u32) -> 0x140826390(menu+0x1030, menu+0xf80, 0, a, b)
std::uint64_t MenuLambdaUU_Invoke(void* const* data, const std::uint32_t* a, const std::uint32_t* b) {
    char* menu = static_cast<char*>(data[0]);
    std::uint32_t vb = *b;
    return sub_140826390(menu + 0x1030, menu + 0xf80, 0, *a, vb);
}

// 0x14015d8a0: lambda invoker -> 0x14014d450(menu, a2, *a3)
std::uint64_t MenuLambda14d450_Invoke(void* const* data, void* a2, const std::uint32_t* a3) {
    return sub_14014d450(data[0], a2, *a3);
}

// 0x14015d8b0: std::vector<std::string>::emplace_back(std::string&&) -> back()
CxxString* StringVector_EmplaceBack(StringVector* v, CxxString* s) {
    CxxString* end = v->finish;
    if (end != v->eos) {
        MoveStr(end, s);
        CxxString* r = v->finish;
        v->finish = r + 1;
        return r;
    }

    CxxString* old_start = v->start;
    std::uint64_t bytes = reinterpret_cast<char*>(end) - reinterpret_cast<char*>(old_start);
    std::uint64_t n = static_cast<std::int64_t>(bytes) >> 5;
    if (n == 0x3ffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140bdfadf));  // "vector::_M_realloc_append"
    std::uint64_t grow = n != 0 ? n : 1;
    std::uint64_t len = n + grow;
    if (len > 0x3ffffffffffffffull) len = 0x3ffffffffffffffull;
    std::uint64_t new_bytes = len * 32;
    CxxString* new_start = static_cast<CxxString*>(sub_140af2030(new_bytes));

    CxxString* slot = reinterpret_cast<CxxString*>(reinterpret_cast<char*>(new_start) + bytes);
    MoveStr(slot, s);

    CxxString* r = new_start;
    for (CxxString* p = old_start; p != end; ++p, ++r) RelocateStr(r, p);

    if (old_start != nullptr)
        sub_140af1ff0(old_start, reinterpret_cast<char*>(v->eos) - reinterpret_cast<char*>(old_start));
    v->start = new_start;
    v->finish = r + 1;
    v->eos = reinterpret_cast<CxxString*>(reinterpret_cast<char*>(new_start) + new_bytes);
    return r;
}

// 0x14015df20: std::map<std::string, std::string>::_M_erase(node)
// Node (0x60): left +0x10, right +0x18, key string +0x20, value string +0x40.
void StringMap_Erase(void* node) {
    while (node != nullptr) {
        char* x = static_cast<char*>(node);
        StringMap_Erase(GB_FIELD(void*, x, 0x18));
        node = GB_FIELD(void*, x, 0x10);
        DisposeStr(reinterpret_cast<CxxString*>(x + 0x40));
        DisposeStr(reinterpret_cast<CxxString*>(x + 0x20));
        sub_140af1ff0(x, 0x60);
    }
}

}  // namespace gt::platform

GB_HOOK(0x14015c9c0, gt::platform::StartLambda1_Manager)
GB_HOOK(0x14015c9f0, gt::platform::SteamServicesInnerLambda_Manager)
GB_HOOK(0x14015ca20, gt::platform::ReconnectContextInnerLambda_Manager)
GB_HOOK(0x14015ca50, gt::platform::ScheduleConsoleMessageLambda_Manager)
GB_HOOK(0x14015ca80, gt::platform::HandleTextGameMessageInnerLambda_Manager)
GB_HOOK(0x14015cab0, gt::platform::TankPacketLambda1_Invoke)
GB_HOOK(0x14015cac0, gt::platform::TankPacketLambda1_Manager)
GB_HOOK(0x14015cb00, gt::platform::TankPacketLambda2Inner1_Invoke)
GB_HOOK(0x14015cb10, gt::platform::TankPacketLambda2Inner1_Manager)
GB_HOOK(0x14015cb50, gt::platform::TankPacketLambda2Inner2_Manager)
GB_HOOK(0x14015cb80, gt::platform::TankPacketLambda2Log_Manager)
GB_HOOK(0x14015cbc0, gt::platform::TankPacketLambda2_Manager)
GB_HOOK(0x14015cc00, gt::platform::TankPacketLambda3_Manager)
GB_HOOK(0x14015cc40, gt::platform::PlayerItemsFnPtr_Invoke)
GB_HOOK(0x14015cc50, gt::platform::PlayerItemsFnPtr_Manager)
GB_HOOK(0x14015cc90, gt::platform::TankPacketLambda10_Manager)
GB_HOOK(0x14015ccd0, gt::platform::TankPacketAdventureEffectLambda_Manager)
GB_HOOK(0x14015cd10, gt::platform::TankPacketLambda11_Manager)
GB_HOOK(0x14015cd40, gt::platform::TankPacketLambda12_Manager)
GB_HOOK(0x14015cd70, gt::platform::TankPacketLambdaUU_Manager)
GB_HOOK(0x14015cdb0, gt::platform::TankPacketLambda19InnerUU_Manager)
GB_HOOK(0x14015cdf0, gt::platform::TankPacketLambda19Inner_Manager)
GB_HOOK(0x14015ce20, gt::platform::TankPacketLambda25Inner_Manager)
GB_HOOK(0x14015ce50, gt::platform::HandleFunctionLambda_Manager)
GB_HOOK(0x14015ce90, gt::platform::TankPacketLambda2Log_Invoke)
GB_HOOK(0x14015cef0, gt::platform::TankPacketLambda2_Invoke)
GB_HOOK(0x14015d7c0, gt::platform::TankPacketLambda3_Invoke)
GB_HOOK(0x14015d830, gt::platform::TankPacketLambda10_Invoke)
GB_HOOK(0x14015d870, gt::platform::MenuLambdaUU_Invoke)
GB_HOOK(0x14015d8a0, gt::platform::MenuLambda14d450_Invoke)
GB_HOOK(0x14015d8b0, gt::platform::StringVector_EmplaceBack)
GB_HOOK(0x14015df20, gt::platform::StringMap_Erase)
