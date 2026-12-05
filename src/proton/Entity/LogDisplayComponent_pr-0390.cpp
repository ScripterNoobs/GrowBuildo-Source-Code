// Batch pr-0390 (index 389, 0x140609e50..0x14060bdc4): Proton
//   LogDisplayComponent::OnAdd and ::OnRender   (shared/Entity/LogDisplayComponent.cpp)
//   nine boost::function invokers for boost::bind(&C::f, this[, _1])
//   OverlayRenderComponent::SetupAnim           (shared/Entity/OverlayRenderComponent.cpp)
//   ScrollComponent::SetPosition / ::SetProgress (shared/Entity/ScrollComponent.cpp)
//
// Translated from the assembly (rebuild-asm/text/chunks/1405ffef0.asm lines
// 8788..10700) with the Hex-Rays output and upstream Proton as hints.  The
// original was built with LTO: ScrollComponent::SetPosition is an .isra clone
// taking the displacement as two floats (xmm1, xmm2) and the bool in r9.
// Exception landing pads (temporary strings, Variants, signals2 slots, the
// RenderBatcher and FontStateStack) are reproduced with RAII guards that run
// the same original destructors.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_389_types.hpp"

using proton::b389::ConsoleLog;
using proton::b389::LogDisplayComponent;
using proton::b389::RawStr;
using proton::b389::ScrollComponent;
using proton::b389::SurfaceAnimView;
using proton::b389::Variant;

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                          // operator delete(void*, size_t)
char* sub_140ad2550(RawStr* s, std::uint64_t* cap, std::uint64_t old);   // basic_string::_M_create
void* memcpy(void* dst, const void* src, std::size_t n);                  // CRT memcpy import thunk (0x1409e1470)
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                    // std::__throw_out_of_range_fmt
void sub_140075c40(RawStr* s, const char* lit, void* alloc);              // string(const char*, const alloc&)
Variant* sub_1405cfad0(void* db, RawStr* name);                           // VariantDB::GetVar
Variant* sub_1405cf700(void* db, RawStr* name, Variant* def);             // VariantDB::GetVarWithDefault
void* sub_1405cff00(void* db, RawStr* name);                              // VariantDB::GetFunction
void sub_140622750(Variant* v);                                           // Variant::~Variant
void sub_140088ca0(void* sig_impl, Variant* v);                           // Variant onChanged signal call
void* sub_140623680(Variant* v);                                          // Variant::GetSigOnChanged
void sub_140604d40(void* slot, const std::uint64_t* bind);                // slot<void(VariantList*)>(bind_t)
void sub_140097750(void* conn, void* impl, const std::int32_t* group, void* slot);  // connect(group, slot)
void sub_1400972d0(void* conn, void* impl, const std::int32_t* group, void* slot);  // connect(group, slot)
void sub_1402ef6a0(void* conn, void* impl, const std::int32_t* group, void* slot);  // connect(group, slot)
void sub_14010eac0(void* conn, void* impl, void* slot);                   // connect(slot)
void sub_14008c3c0(void* conn, void* impl, void* slot);                   // connect(slot)
void sub_140001ae0(void* pn);                                             // sp_counted_base::weak_release
void sub_1400040b0(void* slot);                                           // slot<void(VariantList*)>::~slot
void sub_1400f9330(void* slot);                                           // slot<void(Variant*)>::~slot
void sub_14000ecb0(void* slot);                                           // slot<void()>::~slot
void sub_140078310(void* slot);                                           // slot tracked-objects vector dtor
void sub_14010e220(void* src_fn, void* dst_fn);                           // boost::function assign
void sub_1400ae0f0(void* src_fn, void* dst_fn);                           // boost::function assign
void sub_140001b10(void* slot, void* trackable);                          // slot::track
char* sub_140008d50();                                                    // GetBaseApp()
void sub_140609750(LogDisplayComponent* self, Variant* v);                // LogDisplayComponent::OnEnableScrollingChanged
void sub_140603ef0(LogDisplayComponent* self);                            // LogDisplayComponent::UpdateScrollBar
char* sub_14062d8d0(std::uint32_t font_id, void* font_mgr);              // BaseApp::GetFont
std::uint32_t sub_1405c4590(std::uint32_t color, std::uint32_t mod, float alpha);  // ColorCombine
void sub_1405df550(void* batcher);                                        // RenderBatcher::RenderBatcher
void sub_1405e2cc0(void* batcher);                                        // RenderBatcher::Flush
void sub_1405d8ff0(void* batcher);                                        // RenderBatcher::~RenderBatcher
void sub_14047a240(void* fs);                                             // FontStateStack init
void sub_14047a1d0(void* fs);                                             // FontStateStack dtor
void sub_1405cae20(void* font, float x, float y, RawStr* text, float scale, std::uint32_t color,
                   void* fs, void* batcher);                              // RTFont::DrawScaled
void sub_1405c0d60(const char* fmt, ...);                                 // LogError
void sub_140607250(void* self);                                           // OverlayRenderComponent::UpdateSizeVar
void sub_140607340(void* self);                                           // OverlayRenderComponent::UpdateFrameSizeVar
void sub_14060baa0(ScrollComponent* self, float dx, float dy, bool force); // ScrollComponent::SetPosition
}

namespace proton {
namespace {

using ManagerFn = void (*)(void* in, void* out, std::int32_t op);

inline void FireChanged(Variant* v) {
    void* sig = v->sig_on_changed;
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
}

// Inline ~basic_string for a temporary key.
inline void DisposeStr(RawStr* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

struct KeyStr {
    RawStr s;
    explicit KeyStr(std::uint64_t lit_va) {
        char alloc;
        sub_140075c40(&s, GB_GP(const char, lit_va), &alloc);
    }
    KeyStr(const char* lit, std::uint64_t n) {
        s.p = s.buf;
        std::memcpy(s.buf, lit, n);
        s.buf[n] = 0;
        s.n = n;
    }
    ~KeyStr() { DisposeStr(&s); }
    KeyStr(const KeyStr&) = delete;
    KeyStr& operator=(const KeyStr&) = delete;
};

// Temporary Variant passed as the GetVarWithDefault default.
struct VarTemp {
    Variant v;
    VarTemp(std::int32_t type) {
        v.str.p = v.str.buf;
        v.str.buf[0] = 0;
        v.str.n = 0;
        v.sig_on_changed = nullptr;
        v.type = type;
    }
    ~VarTemp() { sub_140622750(&v); }
    VarTemp(const VarTemp&) = delete;
    VarTemp& operator=(const VarTemp&) = delete;
};

// Variant::Get*(): an unset Variant becomes the requested type with a zero value.
inline void EnsureU32(Variant* v, std::int32_t type) {
    if (v->type == 0) {
        v->type = type;
        GB_FIELD(std::uint32_t, v->var, 0) = 0;
        FireChanged(v);
    }
}
inline void EnsureVec2(Variant* v) {
    if (v->type == 0) {
        v->type = 3;
        GB_FIELD(std::uint64_t, v->var, 0) = 0;
        FireChanged(v);
    }
}

struct Conn {
    void* px;
    void* pn;
};

struct SlotGuard {
    void* slot;
    void (*dtor)(void*);
    ~SlotGuard() { dtor(slot); }
};

// boost::function<...> held in a 32-byte stack object {vtable|trivial, storage[3]}.
struct BFn {
    std::uintptr_t vt;
    std::uint64_t st[3];
};

inline void BFnDestroy(std::uintptr_t vt, void* storage) {
    if (vt != 0 && (vt & 1) == 0) {
        ManagerFn m = *reinterpret_cast<ManagerFn*>(vt & ~static_cast<std::uintptr_t>(1));
        if (m != nullptr) m(storage, storage, 2);
    }
}

struct TmpFnGuard {
    BFn* fn;
    bool armed;
    ~TmpFnGuard() {
        if (armed) BFnDestroy(fn->vt, fn->st);
    }
};

// signals2 slot under construction: on unwind destroy its function and the
// tracked-objects vector (what the original landing pad does).
struct PartialSlotGuard {
    std::uint8_t* slot;
    bool armed;
    ~PartialSlotGuard() {
        if (!armed) return;
        BFnDestroy(GB_FIELD(std::uintptr_t, slot, 0x18), slot + 0x20);
        sub_140078310(slot);
    }
};

// GetParent()/this ->GetFunction(name)->sig_function.connect(1, bind(cb, this, _1)).
void ConnectFunction(LogDisplayComponent* self, void* db, std::uint64_t name_va, void* cb,
                     bool use_72d0) {
    KeyStr key(name_va);
    void* fobj = sub_1405cff00(db, &key.s);
    std::uint64_t bind[3];
    bind[0] = reinterpret_cast<std::uint64_t>(cb);
    bind[1] = 0;
    bind[2] = reinterpret_cast<std::uint64_t>(self);
    alignas(16) std::uint8_t slot[0x48];
    sub_140604d40(slot, bind);
    SlotGuard sg{slot, &sub_1400040b0};
    std::int32_t group = 1;
    Conn c;
    if (use_72d0) {
        sub_1400972d0(&c, GB_FIELD(void*, fobj, 0x18), &group, slot);
    } else {
        sub_140097750(&c, GB_FIELD(void*, fobj, 0x18), &group, slot);
    }
    if (c.pn != nullptr) sub_140001ae0(c.pn);
}

// GetVar(name)->GetSigOnChanged()->connect([1,] bind(cb, this, _1)).
void ConnectVarChanged(LogDisplayComponent* self, std::uint64_t name_va, void* cb, bool grouped) {
    KeyStr key(name_va);
    Variant* var = sub_1405cfad0(self->shared_db, &key.s);
    std::uint8_t* sig = static_cast<std::uint8_t*>(sub_140623680(var));
    BFn tmp;
    tmp.st[1] = 0;
    tmp.st[0] = reinterpret_cast<std::uint64_t>(cb);
    tmp.st[2] = reinterpret_cast<std::uint64_t>(self);
    tmp.vt = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c90250)) | 1;
    alignas(16) std::uint8_t slot[0x40];
    std::memset(slot, 0, 0x20);
    {
        PartialSlotGuard pg{slot, true};
        TmpFnGuard tg{&tmp, true};
        sub_14010e220(&tmp, slot + 0x18);
        tg.armed = false;
        pg.armed = false;
    }
    BFnDestroy(tmp.vt, tmp.st);
    SlotGuard sg{slot, &sub_1400f9330};
    sub_140001b10(slot, self->trackable);
    Conn c;
    if (grouped) {
        std::int32_t group = 1;
        sub_1402ef6a0(&c, GB_FIELD(void*, sig, 0x8), &group, slot);
    } else {
        sub_14010eac0(&c, GB_FIELD(void*, sig, 0x8), slot);
    }
    if (c.pn != nullptr) sub_140001ae0(c.pn);
}

// std::deque<std::string>::size() of Console::m_log, as inlined.
inline std::int64_t ConsoleLineCount(const ConsoleLog* c) {
    std::int64_t fin_node = reinterpret_cast<std::int64_t>(c->finish_node);
    std::int64_t nodes = (fin_node - reinterpret_cast<std::int64_t>(c->start_node)) >> 3;
    nodes = nodes - 1 + (fin_node == 0 ? 1 : 0);
    std::uint64_t a = static_cast<std::uint64_t>(nodes) << 4;
    a += static_cast<std::uint64_t>((reinterpret_cast<std::int64_t>(c->finish_cur) -
                                     reinterpret_cast<std::int64_t>(c->finish_first)) >> 5);
    a += static_cast<std::uint64_t>((reinterpret_cast<std::int64_t>(c->start_last) -
                                     reinterpret_cast<std::int64_t>(c->start_cur)) >> 5);
    return static_cast<std::int64_t>(a);
}

}  // namespace

// 0x140609e50: LogDisplayComponent::OnAdd(Entity*).
void LogDisplayComponent_OnAdd(LogDisplayComponent* self, char* parent) {
    self->parent = parent;
    {
        KeyStr key(0x140c8fb19);  // "pos2d"
        Variant* v = sub_1405cfad0(parent + 0x78, &key.s);
        EnsureVec2(v);
        self->pos2d = reinterpret_cast<float*>(v->var);
    }
    {
        char* p = static_cast<char*>(self->parent);
        KeyStr key(0x140c8fb12);  // "size2d"
        Variant* v = sub_1405cfad0(p + 0x78, &key.s);
        EnsureVec2(v);
        self->size2d = reinterpret_cast<float*>(v->var);
    }
    void* db = self->shared_db;
    {
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0;
        KeyStr key(0x140c8fb1f);  // "font"
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        EnsureU32(v, 5);
        self->font_id = reinterpret_cast<std::uint32_t*>(v->var);
    }
    {
        char* p = static_cast<char*>(self->parent);
        VarTemp d(3);
        GB_FIELD(std::uint64_t, d.v.var, 0) = 0x3f8000003f800000ull;  // (1.0f, 1.0f)
        KeyStr key(0x140c8fb24);  // "scale2d"
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        EnsureVec2(v);
        self->scale2d = reinterpret_cast<float*>(v->var);
    }
    {
        char* p = static_cast<char*>(self->parent);
        KeyStr key(0x140c8fb2c);  // "rotation"
        Variant* v = sub_1405cfad0(p + 0x78, &key.s);
        EnsureU32(v, 1);
        self->rotation = reinterpret_cast<float*>(v->var);
    }
    {
        char* p = static_cast<char*>(self->parent);
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0xffffffffu;
        KeyStr key(0x140c8fb35);  // "color"
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        EnsureU32(v, 5);
        self->color = reinterpret_cast<std::uint32_t*>(v->var);
    }
    {
        char* p = static_cast<char*>(self->parent);
        VarTemp d(5);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0xffffffffu;
        KeyStr key(0x140c8fb3b);  // "colorMod"
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        EnsureU32(v, 5);
        self->color_mod = reinterpret_cast<std::uint32_t*>(v->var);
    }
    {
        char* p = static_cast<char*>(self->parent);
        VarTemp d(1);
        GB_FIELD(float, d.v.var, 0) = GB_G(float, 0x140c903a0);  // 1.0f
        KeyStr key(0x140c8fb44);  // "alpha"
        Variant* v = sub_1405cf700(p + 0x78, &key.s, &d.v);
        EnsureU32(v, 1);
        self->alpha = reinterpret_cast<float*>(v->var);
    }
    {
        char* p = static_cast<char*>(self->parent);
        KeyStr key(0x140c8fb4a);  // "alignment"
        Variant* v = sub_1405cfad0(p + 0x78, &key.s);
        EnsureU32(v, 5);
        self->alignment = reinterpret_cast<std::uint32_t*>(v->var);
    }
    ConnectFunction(self, static_cast<char*>(self->parent) + 0x78, 0x140c8fb54,  // "OnInput"
                    GB_GP(void, 0x140604360), false);
    {
        VarTemp d(1);
        GB_FIELD(float, d.v.var, 0) = GB_G(float, 0x140c903a0);  // 1.0f
        KeyStr key(0x140c8fb5c);  // "fontScale"
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        EnsureU32(v, 1);
        self->font_scale = reinterpret_cast<float*>(v->var);
    }
    {
        VarTemp d(1);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0x3dcccccdu;  // 0.1f
        KeyStr key(0x140c8fb66);  // "friction"
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        EnsureU32(v, 1);
        self->friction = reinterpret_cast<float*>(v->var);
    }
    {
        VarTemp d(1);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0x40e00000u;  // 7.0f
        KeyStr key(0x140c8fb6f);  // "maxScrollSpeed"
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        EnsureU32(v, 1);
        self->max_scroll_speed = reinterpret_cast<float*>(v->var);
    }
    {
        VarTemp d(1);
        GB_FIELD(std::uint32_t, d.v.var, 0) = 0x3e19999au;  // 0.15f
        KeyStr key(0x140c8fb7e);  // "powerMod"
        Variant* v = sub_1405cf700(db, &key.s, &d.v);
        EnsureU32(v, 1);
        self->power_mod = reinterpret_cast<float*>(v->var);
    }
    {
        KeyStr key(0x140c8fb87);  // "text"
        Variant* v = sub_1405cfad0(db, &key.s);
        self->text = &v->str;
    }
    ConnectVarChanged(self, 0x140c8fb87, GB_GP(void, 0x140609160), true);  // OnTextChanged
    {
        KeyStr key(0x140c8fb8c);  // "enableScrolling"
        Variant* v = sub_1405cfad0(db, &key.s);
        EnsureU32(v, 5);
        self->enable_scrolling = reinterpret_cast<std::uint32_t*>(v->var);
    }
    ConnectVarChanged(self, 0x140c8fb8c, GB_GP(void, 0x140609750), false);  // OnEnableScrollingChanged
    if (self->active_console == nullptr) {
        char* app = sub_140008d50();
        self->active_console = reinterpret_cast<ConsoleLog*>(app + 0x248);
        BFn tmp;
        tmp.st[1] = 0;
        tmp.st[2] = reinterpret_cast<std::uint64_t>(self);
        tmp.st[0] = reinterpret_cast<std::uint64_t>(GB_GP(void, 0x140604180));  // OnTextAdded
        tmp.vt = GB_G(std::uintptr_t, 0x140d09520) | 1;
        alignas(16) std::uint8_t slot[0x40];
        std::memset(slot, 0, 0x20);
        {
            PartialSlotGuard pg{slot, true};
            TmpFnGuard tg{&tmp, true};
            sub_1400ae0f0(&tmp, slot + 0x18);
            tg.armed = false;
            pg.armed = false;
        }
        BFnDestroy(tmp.vt, tmp.st);
        SlotGuard sg{slot, &sub_14000ecb0};
        sub_140001b10(slot, self->trackable);
        Conn c;
        sub_14008c3c0(&c, GB_FIELD(void*, app, 0x258), slot);
        if (c.pn != nullptr) sub_140001ae0(c.pn);
    }
    ConnectFunction(self, static_cast<char*>(self->parent) + 0x78, 0x140c8fb9c,  // "OnRender"
                    GB_GP(void, 0x14060b1f0), false);
    ConnectFunction(self, db, 0x140c8fba5,  // "AddLine"
                    GB_GP(void, 0x140606250), true);
    ConnectFunction(self, static_cast<char*>(self->parent) + 0x78, 0x140c8fad7,  // "OnUpdate"
                    GB_GP(void, 0x140606c00), true);
    if (*self->enable_scrolling != 0) {
        KeyStr key(0x140c8fb8c);  // "enableScrolling"
        Variant* v = sub_1405cfad0(db, &key.s);
        sub_140609750(self, v);
    }
    if (self->is_dragging_look == 0) {
        self->cur_line = static_cast<float>(ConsoleLineCount(self->active_console));
    }
    sub_140603ef0(self);
}

namespace {

struct BatcherGuard {
    void* b;
    ~BatcherGuard() { sub_1405d8ff0(b); }
};
struct FontStateGuard {
    void* fs;
    ~FontStateGuard() { sub_14047a1d0(fs); }
};
struct StrGuard {
    RawStr* s;
    ~StrGuard() { DisposeStr(s); }
};

}  // namespace

// 0x14060b1f0: LogDisplayComponent::OnRender(VariantList*).
void LogDisplayComponent_OnRender(LogDisplayComponent* self, Variant* v0) {
    float* pos = self->pos2d;
    float vx;
    float vy;
    if (v0->type != 0) {
        vy = GB_FIELD(float, v0->var, 4);
        vx = GB_FIELD(float, v0->var, 0);
    } else {
        void* sig = v0->sig_on_changed;
        v0->type = 3;
        GB_FIELD(std::uint64_t, v0->var, 0) = 0;
        if (sig != nullptr) {
            sub_140088ca0(GB_FIELD(void*, sig, 0x8), v0);
            vy = GB_FIELD(float, v0->var, 4);
            vx = GB_FIELD(float, v0->var, 0);
        } else {
            vx = 0.0f;
            vy = 0.0f;
        }
    }
    float alpha = *self->alpha;
    if (alpha == 0.0f) return;

    float final_y = vy + pos[1];
    float pos_x = pos[0];
    std::uint32_t color_mod = *self->color_mod;
    std::uint32_t color = *self->color;
    std::uint32_t font_id = *self->font_id;
    char* app = sub_140008d50();
    char* font = sub_14062d8d0(font_id, app + 0x2c0);
    float cur = self->cur_line;
    float font_height = static_cast<float>(static_cast<std::int32_t>(GB_FIELD(std::int16_t, font, 0x12))) *
                        *self->font_scale;
    std::int64_t total = ConsoleLineCount(self->active_console);
    std::int32_t line;
    float remainder;
    if (cur > static_cast<float>(total)) {
        self->cur_line = 0.0f;
        line = -1;
        remainder = 0.0f;
    } else {
        std::int32_t t = static_cast<std::int32_t>(cur);
        line = t - 1;
        remainder = cur - static_cast<float>(t);
    }
    float rem_h = font_height * remainder;
    float y = self->size2d[1] + final_y;
    float top_y = final_y - font_height;
    y = y - rem_h;

    alignas(16) std::uint8_t batcher[0x80];
    sub_1405df550(batcher);
    BatcherGuard bg{batcher};
    alignas(16) std::uint8_t font_state[0x50];
    std::memset(font_state, 0, sizeof(font_state));
    y = y - font_height;
    sub_14047a240(font_state);
    FontStateGuard fg{font_state};

    std::int32_t lines = 0;
    if (!(y >= top_y)) {
        if (remainder == 0.0f) goto done;
        lines = 1;
        goto draw;
    }
    for (;;) {
        if (line < 0) {
            if (remainder != 0.0f) {
                ++lines;
                goto draw;
            }
            if (lines != 0) goto draw;
            goto done;
        }
        y = y - font_height;
        --line;
        ++lines;
        if (!(y >= top_y)) {
            if (remainder != 0.0f) ++lines;
            goto draw;
        }
    }

draw: {
    line += 1;
    std::int32_t i = 0;
    std::uint32_t c = sub_1405c4590(color, color_mod, alpha);
    float x = pos_x + vx;
    std::int64_t idx = line;
    do {
        float scale = *self->font_scale;
        ConsoleLog* con = self->active_console;
        std::int64_t n = ConsoleLineCount(con);
        if (static_cast<std::uint64_t>(idx) >= static_cast<std::uint64_t>(n)) {
            sub_140b99ad0(GB_GP(const char, 0x140c8fbb0), idx, n);
        }
        std::int64_t off = ((reinterpret_cast<std::int64_t>(con->start_cur) -
                             reinterpret_cast<std::int64_t>(con->start_first)) >> 5) + idx;
        RawStr* e;
        if (off >= 0 && off <= 15) {
            e = reinterpret_cast<RawStr*>(reinterpret_cast<char*>(con->start_cur) +
                                          (static_cast<std::uint64_t>(idx) << 5));
        } else {
            std::int64_t node;
            if (off >= 0) {
                node = off >> 4;
            } else {
                node = static_cast<std::int64_t>(~(~static_cast<std::uint64_t>(off) >> 4));
            }
            e = reinterpret_cast<RawStr*>(
                reinterpret_cast<char*>(con->start_node[node]) +
                (static_cast<std::uint64_t>(off - static_cast<std::int64_t>(static_cast<std::uint64_t>(node) << 4)) << 5));
        }
        // std::string copy (inlined copy constructor).
        RawStr s;
        std::uint64_t len = e->n;
        s.p = s.buf;
        const char* src = e->p;
        if (len > 15) {
            char* p = sub_140ad2550(&s, &len, 0);
            s.p = p;
            y = y + font_height;
            s.cap = len;
            if (len == 0) {
                *p = *src;
            } else if (len + 1 != 0) {
                memcpy(p, src, len + 1);
            }
        } else {
            y = y + font_height;
            if (len == 0) {
                s.buf[0] = *src;
            } else {
                memcpy(s.buf, src, len + 1);
            }
        }
        s.n = len;
        {
            StrGuard sgd{&s};
            sub_1405cae20(font, x, y, &s, scale, c, font_state, batcher);
        }
        ++i;
        ++idx;
    } while (lines > i);
}

done:
    sub_1405e2cc0(batcher);
}

// 0x14060b720 .. 0x14060b820: boost::detail::function invokers for
// boost::bind(&C::f, this[, _1]): call (this + adj)->*pmf, forwarding the
// one argument register untouched.
std::uint64_t BindMemFnInvoke(std::uint64_t* buf, void* a1) {
    std::uint64_t fn = buf[0];
    char* obj = reinterpret_cast<char*>(buf[1] + buf[2]);
    if ((fn & 1) != 0) {
        fn = *reinterpret_cast<std::uint64_t*>(*reinterpret_cast<char**>(obj) + fn - 1);
    }
    return reinterpret_cast<std::uint64_t (*)(void*, void*)>(fn)(obj, a1);
}

// 0x14060b840: OverlayRenderComponent::SetupAnim(VariantList*).
void OverlayRenderComponent_SetupAnim(char* self, Variant* list) {
    if (GB_FIELD(void*, self, 0xc8) == nullptr) {
        sub_1405c0d60(GB_GP(const char, 0x140c90400));
        return;
    }
    void* db = self + 0x40;
    {
        KeyStr key("totalFramesX", 12);
        Variant* v = sub_1405cfad0(db, &key.s);
        std::uint32_t x;
        if (list[0].type != 0) {
            x = GB_FIELD(std::uint32_t, list[0].var, 0);
        } else {
            void* sig = list[0].sig_on_changed;
            list[0].type = 5;
            GB_FIELD(std::uint32_t, list[0].var, 0) = 0;
            if (sig != nullptr) {
                sub_140088ca0(GB_FIELD(void*, sig, 0x8), &list[0]);
                x = GB_FIELD(std::uint32_t, list[0].var, 0);
            } else {
                x = 0;
            }
        }
        GB_FIELD(std::uint32_t, v->var, 0) = x;
        v->type = 5;
        FireChanged(v);
    }
    {
        KeyStr key("totalFramesY", 12);
        Variant* v = sub_1405cfad0(db, &key.s);
        std::uint32_t y;
        if (list[1].type != 0) {
            y = GB_FIELD(std::uint32_t, list[1].var, 0);
        } else {
            void* sig = list[1].sig_on_changed;
            list[1].type = 5;
            GB_FIELD(std::uint32_t, list[1].var, 0) = 0;
            if (sig != nullptr) {
                sub_140088ca0(GB_FIELD(void*, sig, 0x8), &list[1]);
                y = GB_FIELD(std::uint32_t, list[1].var, 0);
            } else {
                y = 0;
            }
        }
        GB_FIELD(std::uint32_t, v->var, 0) = y;
        v->type = 5;
        FireChanged(v);
    }
    SurfaceAnimView* tex = GB_FIELD(SurfaceAnimView*, self, 0xc8);
    std::int32_t fy;
    if (list[1].type != 0) {
        fy = GB_FIELD(std::int32_t, list[1].var, 0);
    } else {
        void* sig = list[1].sig_on_changed;
        list[1].type = 5;
        GB_FIELD(std::uint32_t, list[1].var, 0) = 0;
        if (sig != nullptr) {
            sub_140088ca0(GB_FIELD(void*, sig, 0x8), &list[1]);
            fy = GB_FIELD(std::int32_t, list[1].var, 0);
        } else {
            fy = 0;
        }
    }
    std::int32_t fx;
    if (list[0].type != 0) {
        fx = GB_FIELD(std::int32_t, list[0].var, 0);
    } else {
        void* sig = list[0].sig_on_changed;
        list[0].type = 5;
        GB_FIELD(std::uint32_t, list[0].var, 0) = 0;
        if (sig != nullptr) {
            sub_140088ca0(GB_FIELD(void*, sig, 0x8), &list[0]);
            fx = GB_FIELD(std::int32_t, list[0].var, 0);
        } else {
            fx = 0;
        }
    }
    tex->frames_x = fx;
    tex->frames_y = fy;
    std::int32_t w = tex->original_width / fx;
    std::int32_t h = tex->original_height / fy;
    tex->frame_width = static_cast<float>(w);
    tex->frame_height = static_cast<float>(h);
    sub_140607250(self);
    sub_140607340(self);
}

// 0x14060baa0: ScrollComponent::SetPosition(CL_Vec2f vDisplacement, bool bForceUpdate)
// (.isra clone: displacement in xmm1/xmm2, flag in r9).
void ScrollComponent_SetPosition(ScrollComponent* self, float dx, float dy, bool force) {
    std::uint8_t zero_y = (dy == 0.0f) ? 1 : 0;
    std::uint8_t zero_x = (dx == 0.0f) ? 1 : 0;
    if ((self->flag_150 & (zero_y & zero_x)) != 0 && !force) return;

    float px = self->child_pos_x + dx;
    float py = self->child_pos_y + dy;
    self->child_pos_x = px;
    self->child_pos_y = py;
    float* r = self->bounds_rect;
    if (r[0] > px) {
        self->child_pos_x = r[0];
    } else if (px > r[2]) {
        self->child_pos_x = r[2];
    }
    float top = r[1];
    float bottom = r[3];
    float y = py;
    if (top > bottom) {
        r[1] = bottom;
        y = self->child_pos_y;
        top = bottom;
        if (top > y) goto store_top;
        goto check_bottom;
    }
    if (top > y) {
    store_top:
        self->child_pos_y = top;
        bottom = r[3];
        top = r[1];
        goto progress;
    }
check_bottom:
    if (y > bottom) {
        self->child_pos_y = bottom;
        bottom = r[3];
        top = r[1];
    }
progress: {
    float width = r[2] - r[0];
    float prog_x = 0.0f;
    if (width != 0.0f) prog_x = -self->child_pos_x / width;
    float height = bottom - top;
    float prog_y = 0.0f;
    if (height != 0.0f) prog_y = -self->child_pos_y / height;
    Variant* pv = self->progress_var;
    void* sig = pv->sig_on_changed;
    pv->type = 3;
    GB_FIELD(float, pv->var, 0) = prog_x;
    GB_FIELD(float, pv->var, 4) = prog_y;
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), pv);
}
    char* head = static_cast<char*>(self->parent) + 0x48;
    for (char* node = GB_FIELD(char*, head, 0); node != head; node = GB_FIELD(char*, node, 0)) {
        char* child = GB_FIELD(char*, node, 0x10);
        Variant* v;
        {
            KeyStr key("pos2d", 5);
            v = sub_1405cfad0(child + 0x78, &key.s);
        }
        v->type = 3;
        GB_FIELD(std::uint64_t, v->var, 0) = GB_FIELD(std::uint64_t, self, 0x108);
        FireChanged(v);
    }
}

// 0x14060bd00: ScrollComponent::SetProgress(VariantList*).
void ScrollComponent_SetProgress(ScrollComponent* self, Variant* v0) {
    float vx;
    float vy;
    if (v0->type != 0) {
        vx = GB_FIELD(float, v0->var, 0);
        vy = GB_FIELD(float, v0->var, 4);
    } else {
        void* sig = v0->sig_on_changed;
        v0->type = 3;
        GB_FIELD(std::uint64_t, v0->var, 0) = 0;
        if (sig != nullptr) {
            sub_140088ca0(GB_FIELD(void*, sig, 0x8), v0);
            vx = GB_FIELD(float, v0->var, 0);
            vy = GB_FIELD(float, v0->var, 4);
        } else {
            vy = 0.0f;
            vx = 0.0f;
        }
    }
    float* r = self->bounds_rect;
    float right = r[2];
    self->child_pos_x = right - (right - r[0]) * vx;
    float bottom = r[3];
    self->child_pos_y = bottom - (bottom - r[1]) * vy;
    sub_14060baa0(self, 0.0f, 0.0f, true);
}

}  // namespace proton

GB_HOOK(0x140609e50, proton::LogDisplayComponent_OnAdd)
GB_HOOK(0x14060b1f0, proton::LogDisplayComponent_OnRender)
GB_HOOK(0x14060b720, proton::BindMemFnInvoke)
GB_HOOK(0x14060b740, proton::BindMemFnInvoke)
GB_HOOK(0x14060b760, proton::BindMemFnInvoke)
GB_HOOK(0x14060b780, proton::BindMemFnInvoke)
GB_HOOK(0x14060b7a0, proton::BindMemFnInvoke)
GB_HOOK(0x14060b7c0, proton::BindMemFnInvoke)
GB_HOOK(0x14060b7e0, proton::BindMemFnInvoke)
GB_HOOK(0x14060b800, proton::BindMemFnInvoke)
GB_HOOK(0x14060b820, proton::BindMemFnInvoke)
GB_HOOK(0x14060b840, proton::OverlayRenderComponent_SetupAnim)
GB_HOOK(0x14060baa0, proton::ScrollComponent_SetPosition)
GB_HOOK(0x14060bd00, proton::ScrollComponent_SetProgress)
