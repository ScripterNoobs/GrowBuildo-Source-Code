// Batch gt-0344 (work/batches.json index 343): 0x140562ca0 .. 0x140563eb1.
//
// Lua boss-fight diagnostics helpers (lambdas / std::function bodies) that
// operate on one global state block at 0x140dee3c0 (reached through the
// pointer slot 0x140d04a90, exactly as the original does):
//   +0x002/+0x003 bytes, +0x005 byte, +0x008 byte (selected), +0x010 role
//   string data, +0x050 stage string data, +0x130 gate string data,
//   +0x318 last focus-request turn, +0x388 console drag (u32) / +0x38c float,
//   +0x398 phase, +0x40c bound id, +0x414/+0x418 floats, +0x438/+0x440 a
//   shared_ptr (object, control block), +0x448..+0x4e8 sixteen-byte members
//   reset by 0x140006e40.
// Translated from the disassembly (Hex-Rays dropped most variadic logger
// arguments and the second argument of 0x14006c750).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_343_types.hpp"

using gt::lua_bridge::b343::HudQuery;
using gt::lua_bridge::b343::RawString;

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void sub_140acf650(void* str);                                   // string::_M_dispose
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1,
                    const char* s, std::uint64_t n2);            // string::_M_replace
void sub_140075c40(void* str, const char* s, void* alloc);       // std::string(const char*, alloc)
void sub_1400057b0(void* ctrl);                                  // _Sp_counted_base::_M_release
void* SDL_GetKeyboardFocus();                                    // import thunk 0x1409c3a30

// game
std::uint64_t sub_140305160(const char* fmt, ...);               // log printf
std::uint64_t sub_1405c0d60(const char* fmt, ...);               // failure log
bool sub_1403050c0();
void sub_14006c750(void* obj, std::uint32_t id);
std::uint64_t sub_140072850(void* obj, std::uint32_t id);
void sub_14006c8d0(void* app);
void sub_1400ed0b0(void* app, float x, float y);
void sub_140006e40(void* p);
float sub_1401536d0(void* p);
void sub_140558640(void* result, const char* begin, const char* end);  // std::string(begin, end)
void* sub_1405e9310(void* entity, RawString* name);              // find child entity by name
void* sub_140008d50();
std::uint32_t sub_1405bf190();
std::uint8_t sub_1402ad230(void* p);
void sub_1400019a0(void* result, std::uint64_t value);           // std::to_string(u64)
std::uint8_t sub_140671750(void* obj, void* entry, std::uint64_t handle, HudQuery* q);
std::uint8_t sub_1404dd790(void* obj, std::uint64_t handle, float* x, float* y);
void sub_1404c1210(void* p);                                     // dtor of HudQuery+0x48 part
}

namespace gt::lua_bridge {

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

inline u8* G() { return GB_G(u8*, 0x140d04a90); }

template <class T>
inline T& F(void* base, std::size_t off) { return GB_FIELD(T, base, off); }

// Exception-path cleanup (original landing pads call the out-of-line dispose).
struct StrGuard {
    RawString* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct QueryGuard {
    HudQuery* q;
    bool armed;
    ~QueryGuard() {
        if (armed) {
            sub_1404c1210(&q->value_48);
            sub_140acf650(&q->str_28);
        }
    }
};

struct CtrlGuard {
    void* ctrl;
    bool armed;
    ~CtrlGuard() {
        if (armed && ctrl != nullptr) sub_1400057b0(ctrl);
    }
};

// Inline _M_dispose as emitted in the normal path.
inline void DisposeInline(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

inline void MakeLiteral(RawString* s, const char* text, u64 n) {
    s->p = s->buf;
    std::memcpy(s->buf, text, n + 1);
    s->n = n;
}

}  // namespace

// 0x140562ca0: log a focus request at most once per 1000 turn ticks.
// a1[0] -> request flag byte, a1[1] -> current turn counter.
u64 LuaBossFocusRequestLog(void** a1) {
    const char* flag = static_cast<const char*>(a1[0]);
    if (*flag == 0) return reinterpret_cast<u64>(flag);
    void* focus = SDL_GetKeyboardFocus();
    if (focus != nullptr) return reinterpret_cast<u64>(focus);
    u8* g = G();
    u64 turn = *static_cast<u64*>(a1[1]);
    if (turn - F<u64>(g, 0x318) <= 0x3e7) return turn;
    F<u64>(g, 0x318) = turn;
    bool accepted = sub_1403050c0();
    g = G();
    return sub_140305160(GB_GP(const char, 0x140c806b0),  // LUA_BOSS_FOCUS_REQUEST ...
                         F<const char*>(g, 0x10), F<const char*>(g, 0x50),
                         F<u32>(g, 0x398), *static_cast<u64*>(a1[1]) / 2500u,
                         static_cast<u32>(accepted));
}

// 0x140562d50: switch the bound id at +0x40c.
u64 LuaBossBindId(void** a1, u32 id) {
    u8* g = G();
    u32 cur = F<u32>(g, 0x40c);
    if (cur == id) return id;
    if (cur == 0) {
        F<u32>(g, 0x40c) = id;
        if (id == 0) return id;
        return sub_140072850(*a1, id);
    }
    sub_14006c750(*a1, cur);
    g = G();
    F<u32>(g, 0x40c) = id;
    if (id == 0) return id;
    return sub_140072850(*a1, id);
}

// 0x140562dc0: release the bound id at +0x40c; returns the state block.
void* LuaBossUnbindId(void** a1) {
    u8* g = G();
    u32 cur = F<u32>(g, 0x40c);
    if (cur != 0) {
        sub_14006c750(*a1, cur);
        g = G();
        F<u32>(g, 0x40c) = 0;
    }
    return g;
}

// 0x140562e00: reset the boss state and log LUA_BOSS_FAIL / _CONTEXT / _MODAL.
// a1[0] -> {game**, app*}, a1[1] -> app object; a2 -> reason string.
void LuaBossFail(void** a1, const char** a2) {
    u8* g = G();
    void** ctx = static_cast<void**>(a1[0]);
    u32 bound = F<u32>(g, 0x40c);
    if (bound != 0) {
        sub_14006c750(*static_cast<void**>(ctx[0]), bound);
        F<u32>(g, 0x40c) = 0;
    }
    if (F<u8>(g, 0x5) != 0) {
        sub_14006c8d0(ctx[1]);
        F<u8>(g, 0x5) = 0;
    }
    if (F<u32>(g, 0x388) != 0) {
        sub_1400ed0b0(ctx[1], F<float>(g, 0x38c), 0.0f);
        F<u32>(g, 0x388) = 0;
    }
    if (F<u8>(g, 0x2) != 0) sub_1400ed0b0(ctx[1], F<float>(g, 0x414), F<float>(g, 0x418));
    F<std::uint16_t>(g, 0x2) = 0;
    sub_140006e40(g + 0x4c8);
    sub_140006e40(g + 0x448);
    sub_140006e40(g + 0x458);
    sub_140006e40(g + 0x468);
    sub_140006e40(g + 0x478);
    sub_140006e40(g + 0x488);
    sub_140006e40(g + 0x498);
    void* ctrl = F<void*>(g, 0x440);
    F<void*>(g, 0x438) = nullptr;
    F<void*>(g, 0x440) = nullptr;
    if (ctrl != nullptr) sub_1400057b0(ctrl);
    sub_140006e40(g + 0x4a8);
    sub_140006e40(g + 0x4b8);
    sub_140006e40(g + 0x4d8);
    sub_140006e40(g + 0x4e8);
    sub_1405c0d60(GB_GP(const char, 0x140c806f8),  // LUA_BOSS_FAIL ...
                  F<const char*>(g, 0x10), F<const char*>(g, 0x50), F<u32>(g, 0x398), *a2);
    double console_height = static_cast<double>(sub_1401536d0(static_cast<u8*>(a1[1]) + 0xdc00));
    void* focus = SDL_GetKeyboardFocus();
    sub_1405c0d60(GB_GP(const char, 0x140c80730),  // LUA_BOSS_FAIL_CONTEXT ...
                  F<const char*>(g, 0x10), F<const char*>(g, 0x50), F<const char*>(g, 0x130),
                  static_cast<u32>(focus != nullptr), console_height);

    u8* app = static_cast<u8*>(a1[1]);
    RawString name;
    sub_140558640(&name, F<const char*>(app, 0xbf28), F<const char*>(app, 0xbf30));
    StrGuard name_guard{&name, true};
    u8* app2 = static_cast<u8*>(a1[1]);
    RawString store_name;
    MakeLiteral(&store_name, "StoreContainer", 14);
    StrGuard store_guard{&store_name, true};
    void* root_store = sub_1405e9310(app2 + 0x8b8, &store_name);
    RawString generic_name;
    MakeLiteral(&generic_name, "GenericDialog", 13);
    StrGuard generic_guard{&generic_name, true};
    void* root_generic = sub_1405e9310(app2 + 0x8b8, &generic_name);

    void* store = F<void*>(app2, 0xb6e8);
    u32 store_active = 0;
    if (store != nullptr) store_active = static_cast<u8>(F<u8>(app2, 0xb938) ^ 1);
    u32 generation = F<u32>(app2, 0xbfb4);
    const char* name_text = name.p;
    u32 active;
    u32 exists;
    u32 ready;
    void** modal = F<void**>(app2, 0xbd30);
    if (modal != nullptr && *modal != nullptr) {
        u8* t = static_cast<u8*>(sub_140008d50());
        u32 now;
        if (sub_1405bf190() != 0)
            now = F<u32>(t, 0x1d4);
        else
            now = F<u32>(t, 0x1cc);
        u8* app3 = static_cast<u8*>(a1[1]);
        ready = static_cast<u32>(now - F<u32>(app2, 0xbfb0) >= F<u32>(app2, 0xbfbc));
        exists = sub_1402ad230(app3 + 0xbb38);
        void** modal3 = F<void**>(app3, 0xbd30);
        if (modal3 != nullptr && *modal3 != nullptr)
            active = static_cast<u8>(F<u8>(app3, 0xbd70) ^ 1);
        else
            active = 0;
    } else {
        exists = sub_1402ad230(app2 + 0xbb38);
        active = 0;
        ready = 0;
    }
    sub_1405c0d60(GB_GP(const char, 0x140c80788),  // LUA_BOSS_FAIL_MODAL ...
                  F<const char*>(g, 0x10), F<const char*>(g, 0x50), active, exists, ready,
                  name_text, generation, static_cast<u32>(store != nullptr), store_active,
                  static_cast<u32>(root_generic != nullptr), static_cast<u32>(root_store != nullptr));
    generic_guard.armed = false;
    DisposeInline(&generic_name);
    store_guard.armed = false;
    DisposeInline(&store_name);
    name_guard.armed = false;
    DisposeInline(&name);
}

// 0x1405632e0: log LUA_BOSS_HUD_STATE / LUA_BOSS_HUD_MODAL for the HUD
// button held by the shared_ptr at +0x438/+0x440 of the state block.
// a1[0] -> app, a1[1] -> game**, a1[2..5] -> byte/u64 state; event -> name.
void LuaBossHudState(void** a1, const char* event) {
    u8* g = G();
    u8* entry = F<u8*>(g, 0x438);
    void* ctrl = F<void*>(g, 0x440);
    if (ctrl != nullptr) {
        int old = __atomic_fetch_add(&F<int>(ctrl, 0x8), 1, __ATOMIC_ACQ_REL);
        if (old == 0x7fffffff) __builtin_trap();
        if (entry == nullptr) {
            sub_1400057b0(ctrl);
            return;
        }
    } else if (entry == nullptr) {
        return;
    }
    CtrlGuard ctrl_guard{ctrl, true};

    // Lookup of the "LuaHUDButton:<handle>" entity.
    u8* app = static_cast<u8*>(a1[0]);
    u8* button = F<u8*>(app, 0xc890);
    RawString tmp;
    RawString s2;
    if (button != nullptr) {
        sub_1400019a0(&tmp, F<u64>(entry, 0x20));
        StrGuard tmp_guard{&tmp, true};
        RawString* r = static_cast<RawString*>(
            sub_140acf670(&tmp, 0, 0, GB_GP(const char, 0x140c8081e) /* "LuaHUDButton:" */, 13));
        u64 n = r->n;
        s2.p = s2.buf;
        char* rp = r->p;
        if (rp == r->buf) {
            u32 cnt = static_cast<u32>(n + 1) & 0x3f;
            for (u32 i = 0; i < cnt; ++i) s2.buf[i] = r->buf[i];
            s2.n = n;
            r->p = r->buf;
            r->buf[0] = 0;
            r->n = 0;
            button = static_cast<u8*>(sub_1405e9310(button, &s2));
        } else {
            s2.n = n;
            s2.p = rp;
            s2.cap = r->cap;
            r->p = r->buf;
            r->buf[0] = 0;
            r->n = 0;
            button = static_cast<u8*>(sub_1405e9310(button, &s2));
            sub_140af1ff0(rp, s2.cap + 1);
        }
        tmp_guard.armed = false;
        sub_140acf650(&tmp);
        app = static_cast<u8*>(a1[0]);
    }

    // ConsoleGrab / ConsoleLog under the console container.
    u8* console = F<u8*>(app, 0xe640);
    void* grab = nullptr;
    if (console != nullptr) {
        {
            sub_140075c40(&tmp, GB_GP(const char, 0x140c8082c) /* "ConsoleGrab" */, &s2);
            StrGuard tmp_guard{&tmp, true};
            grab = sub_1405e9310(console, &tmp);
            tmp_guard.armed = false;
            DisposeInline(&tmp);
        }
        {
            sub_140075c40(&tmp, GB_GP(const char, 0x140c80838) /* "ConsoleLog" */, &s2);
            StrGuard tmp_guard{&tmp, true};
            console = static_cast<u8*>(sub_1405e9310(console, &tmp));
            tmp_guard.armed = false;
            DisposeInline(&tmp);
        }
        app = static_cast<u8*>(a1[0]);
    }
    void* log = console;
    void* owner = F<void*>(F<u8*>(app, 0x9b8), 0x18);

    // Local "friends"/"after" query.
    HudQuery q;
    std::memset(q.zero_00, 0, sizeof q.zero_00);
    q.value_08 = 0;
    std::memset(q.zero_10, 0, sizeof q.zero_10);
    q.value_20 = 0;
    q.str_28.p = q.str_28.buf;
    q.str_28.n = 0;
    q.str_28.buf[0] = 0;
    q.value_48 = 0;
    q.value_50 = 0;
    q.value_58 = 0;
    q.str_60.p = q.str_60.buf;
    q.str_60.n = 0;
    q.str_60.buf[0] = 0;
    q.value_80 = 0;
    q.str_88.p = q.str_88.buf;
    q.str_88.n = 0;
    q.str_88.buf[0] = 0;
    MakeLiteral(&q.tag_a8, "friends", 7);
    MakeLiteral(&q.tag_c8, "after", 5);
    q.value_e8 = 0;
    q.value_f0 = GB_G(u64, 0x140c81580);
    q.value_f8 = -1;
    q.flag_fc = 1;
    q.flag_fd = 1;
    q.flag_100 = 0;
    QueryGuard query_guard{&q, true};

    u32 model_present = sub_140671750(*static_cast<void**>(a1[1]), entry, F<u64>(entry, 0x20), &q);
    float x = 0.0f;
    float y = 0.0f;
    u32 center = sub_1404dd790(F<void*>(static_cast<u8*>(a1[0]), 0x11320), F<u64>(entry, 0x20), &x, &y);
    u32 press_turn = *static_cast<u8*>(a1[5]);
    u32 own_turn = *static_cast<u8*>(a1[4]);
    u64 ticks = *static_cast<u64*>(a1[3]);
    u64 wall_slot = ticks / 2500u;
    u64 wall_remaining = wall_slot * 2500u - ticks + 2500u;
    u32 selected = F<u8>(G(), 0x8);
    u32 console_drag = F<u32>(G(), 0x388);
    double console_height =
        static_cast<double>(sub_1401536d0(static_cast<u8*>(a1[0]) + 0xdc00));
    u32 overflow = q.flag_100;
    double yd = static_cast<double>(y);
    u32 visible = q.flag_fc;
    double xd = static_cast<double>(x);
    u32 enabled = q.flag_fd;
    u64 catalog = q.value_20;
    u64 revision = q.value_08;
    u32 input_active = *static_cast<u8*>(a1[2]);
    u32 keyboard_focus = static_cast<u32>(SDL_GetKeyboardFocus() != nullptr);
    u8* input = F<u8*>(static_cast<u8*>(a1[0]), 0x9b8);
    u32 handled = input[0];
    u32 down = input[2];
    u32 owner_null = static_cast<u32>(owner == nullptr);
    u32 owner_console = static_cast<u32>(log == owner) & static_cast<u32>(log != nullptr);
    u32 selections = F<u32>(entry, 0x50);
    u32 owner_grab = static_cast<u32>(grab == owner) & static_cast<u32>(grab != nullptr);
    u32 starts = F<u32>(entry, 0x4c);
    void* target = F<void*>(entry, 0x38);
    u32 owner_target = static_cast<u32>(target == owner);
    u32 inputs = F<u32>(entry, 0x48);
    u32 removed = F<u32>(entry, 0x54);
    u32 layer_current = 0;
    if (button != nullptr) layer_current = static_cast<u32>(F<u64>(button, 0xd0) == F<u64>(entry, 0x40));
    u8* g2 = G();
    sub_140305160(GB_GP(const char, 0x140c80848),  // LUA_BOSS_HUD_STATE ...
                  F<const char*>(g2, 0x10), F<const char*>(G(), 0x50), event,
                  F<u64>(entry, 0x20), static_cast<u32>(button == target), layer_current, removed,
                  inputs, starts, selections, owner_target, owner_grab, owner_console, owner_null,
                  down, handled, keyboard_focus, input_active, model_present, revision, catalog,
                  enabled, visible, overflow, center, xd, yd, console_height, console_drag, selected,
                  wall_slot, wall_remaining, static_cast<u64>(2500), own_turn, press_turn);

    // Modal state.
    u8* app2 = static_cast<u8*>(a1[0]);
    RawString name;
    sub_140558640(&name, F<const char*>(app2, 0xbf28), F<const char*>(app2, 0xbf30));
    StrGuard name_guard{&name, true};
    u8* a = static_cast<u8*>(a1[0]);
    RawString store_name;
    MakeLiteral(&store_name, "StoreContainer", 14);
    StrGuard store_guard{&store_name, true};
    void* root_store = sub_1405e9310(a + 0x8b8, &store_name);
    RawString generic_name;
    MakeLiteral(&generic_name, "GenericDialog", 13);
    StrGuard generic_guard{&generic_name, true};
    void* root_generic = sub_1405e9310(a + 0x8b8, &generic_name);
    void* store = F<void*>(a, 0xb6e8);
    u32 store_active = 0;
    if (store != nullptr) store_active = static_cast<u8>(F<u8>(a, 0xb938) ^ 1);
    u32 generation = F<u32>(a, 0xbfb4);
    const char* name_text = name.p;
    u32 active;
    u32 exists;
    u32 ready;
    void** modal = F<void**>(a, 0xbd30);
    if (modal != nullptr && *modal != nullptr) {
        u8* t1 = static_cast<u8*>(sub_140008d50());
        u8* t2 = static_cast<u8*>(sub_140008d50());
        u32 now;
        if (F<u8>(t2, 0x1e4) != 0)
            now = F<u32>(t1, 0x1cc);
        else
            now = F<u32>(t1, 0x1d4);
        u8* b = static_cast<u8*>(a1[0]);
        ready = static_cast<u32>(now - F<u32>(a, 0xbfb0) >= F<u32>(a, 0xbfbc));
        exists = sub_1402ad230(b + 0xbb38);
        void** modal2 = F<void**>(b, 0xbd30);
        if (modal2 != nullptr && *modal2 != nullptr)
            active = static_cast<u8>(F<u8>(b, 0xbd70) ^ 1);
        else
            active = 0;
    } else {
        exists = sub_1402ad230(a + 0xbb38);
        ready = 0;
        active = 0;
    }
    u8* g3 = G();
    sub_140305160(GB_GP(const char, 0x140c80a30),  // LUA_BOSS_HUD_MODAL ...
                  F<const char*>(g3, 0x10), F<const char*>(g3, 0x50), event, active, exists, ready,
                  name_text, generation, static_cast<u32>(store != nullptr), store_active,
                  static_cast<u32>(root_generic != nullptr), static_cast<u32>(root_store != nullptr));
    generic_guard.armed = false;
    DisposeInline(&generic_name);
    store_guard.armed = false;
    DisposeInline(&store_name);
    name_guard.armed = false;
    DisposeInline(&name);
    query_guard.armed = false;
    DisposeInline(&q.tag_c8);
    DisposeInline(&q.tag_a8);
    DisposeInline(&q.str_88);
    DisposeInline(&q.str_60);
    DisposeInline(&q.str_28);
    ctrl_guard.armed = false;
    if (ctrl != nullptr) sub_1400057b0(ctrl);
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140562ca0, gt::lua_bridge::LuaBossFocusRequestLog)
GB_HOOK(0x140562d50, gt::lua_bridge::LuaBossBindId)
GB_HOOK(0x140562dc0, gt::lua_bridge::LuaBossUnbindId)
GB_HOOK(0x140562e00, gt::lua_bridge::LuaBossFail)
GB_HOOK(0x1405632e0, gt::lua_bridge::LuaBossHudState)
