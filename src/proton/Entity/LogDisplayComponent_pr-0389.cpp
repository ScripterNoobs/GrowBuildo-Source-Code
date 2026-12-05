// Batch pr-0389 (batch index 388): Proton shared/Entity/LogDisplayComponent.cpp
//
//   0x140603ef0  LogDisplayComponent::UpdateScrollBar()
//   0x140604180  LogDisplayComponent::OnTextAdded()
//   0x1406041f0  LogDisplayComponent::ModCurLine(float)
//   0x140604360  LogDisplayComponent::OnInput(VariantList*)
//   0x140604d40  slot<void(VariantList*)>::slot(bind_t<mf1<void, LogDisplayComponent,
//                VariantList*>, ...>)  (used by OnEnableScrollingChanged)
//   0x140606250  LogDisplayComponent::AddLine(VariantList*)
//   0x1406066a0  LogDisplayComponent::~LogDisplayComponent()
//   0x140606c00  LogDisplayComponent::OnUpdate(VariantList*)
//   0x140609160  LogDisplayComponent::OnTextChanged(Variant*)
//   0x140609750  LogDisplayComponent::OnEnableScrollingChanged(Variant*)
//
// Translated from the disassembly.  Inlined pieces reproduced as compiled:
// InitInternalConsoleIfNeeded (new Console, 0x78 bytes, max lines 100),
// Console::GetTotalLines (deque size), Console::AddLine (deque push_back +
// trimming + m_sig_on_text_added()), Console::Clear (deque erase), BaseApp::
// GetFont (with the font override callback) and the deque<string> destructor.
// BaseApp::GetDelta() is the float at app+0x1ec.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_388_types.hpp"

extern "C" {
char* sub_14062d8d0(std::uint32_t fontID, void* fonts);              // BaseApp::GetFont helper
void sub_1405c8890(void* font, void* size2d, const char* text, void* deque, float scale,
                   float* enclosedSize2d);                             // RTFont::MeasureTextAndAddByLinesIntoDeque
void sub_140083290(void* sig);                                       // signal<void()>::signal()
void sub_140252540(void* deque);                                     // deque<string>::_M_initialize_map
void sub_14023a6f0(void* deque);                                     // deque<string>::~deque
void sub_1405cec00(void* deque);                                     // deque<string>::_M_reallocate_map (1, false)
void sub_1406160c0(void* comp);                                      // TouchHandlerComponent::TouchHandlerComponent
void sub_140616010(void* comp);                                      // TouchDragComponent::TouchDragComponent
void sub_14060f300(void* comp);                                      // RenderScissorComponent::RenderScissorComponent
void sub_14060f3b0(void* comp);                                      // ScrollBarRenderComponent::ScrollBarRenderComponent
void sub_1405ea620(void* ent, gt::enet::RawString* name);            // Entity::Entity(string)
char* sub_1405e9280(void* ent, void* child);                         // Entity::AddEntity
char* sub_1405e92c0(void* ent, void* comp);                          // Entity::AddComponent
void sub_140603ef0(void* self);                                      // UpdateScrollBar (original entry)
void sub_1406041f0(void* self, float mod);                           // ModCurLine (original entry)
void sub_140604d40(void* slot, const std::uint64_t* bind);           // slot(bind_t) (original entry)
void sub_140606250(void* self, void* vl);                            // AddLine (original entry)
}

namespace proton {

using namespace proton::b388;

namespace {

using LDC = LogDisplayComponent388;

constexpr float FB(std::uint32_t bits) { return __builtin_bit_cast(float, bits); }

inline float TotalLines(const Console388* c) { return static_cast<float>(DequeSize(&c->log)); }

// InitInternalConsoleIfNeeded()
void InitInternalConsoleInline(LDC* self) {
    if (self->usingCustomConsole != 0 || self->internalConsole != nullptr) return;
    Console388* c = static_cast<Console388*>(sub_140af2030(0x78));
    F<std::uintptr_t>(c, 0) = GB_G(std::uintptr_t, 0x140d07f90) + 0x10;
    {
        OnUnwind g{[&] { sub_140af1ff0(c, 0x78); }};
        sub_140083290(At(c, 0x8));
        g.disarm();
    }
    std::memset(&c->log, 0, sizeof(c->log));
    {
        OnUnwind g{[&] {
            F<std::uintptr_t>(c, 0x8) = GB_G(std::uintptr_t, 0x140d08c20) + 0x10;
            if (c->sig_pn != nullptr) sub_140001a90(c->sig_pn);
            sub_140af1ff0(c, 0x78);
        }};
        sub_140252540(&c->log);
        g.disarm();
    }
    c->max_lines = 100;
    self->internalConsole = c;
    self->activeConsole = c;
}

// Destroys the strings in [first, last) of a deque<string> (all nodes).
void DequeDestroyData(StrDeque388* d, RawString* s_cur, RawString* s_last, RawString** s_node,
                      RawString* f_cur, RawString* f_first, RawString** f_node) {
    for (RawString** n = s_node + 1; n < f_node; ++n) {
        RawString* p = *n;
        RawString* e = p + 16;
        do {
            StrFree(p);
            ++p;
        } while (p != e);
    }
    if (f_node != s_node) {
        for (RawString* p = s_cur; p != s_last; ++p) StrFree(p);
        for (RawString* p = f_first; p != f_cur; ++p) StrFree(p);
    } else {
        for (RawString* p = s_cur; p != f_cur; ++p) StrFree(p);
    }
    (void)d;
}

// Console::AddLine(string line) inlined: m_log.push_back(line); trim to
// m_maxLines; m_sig_on_text_added().
void ConsoleAddLineInline(Console388* c, const RawString* line) {
    StrDeque388* d = &c->log;
    RawString* fc = d->f_cur;
    if (fc != d->f_last - 1) {
        fc->p = fc->buf;
        sub_1400883a0(fc, line->p, line->n);
        d->f_cur = fc + 1;
    } else {
        if (DequeSize(d) == 0x3ffffffffffffffll)
            sub_140b99a30(GB_GP(const char, 0x140c8fa30));  // "cannot create std::deque larger than max_size()"
        std::uint64_t used = static_cast<std::uint64_t>(
            (reinterpret_cast<std::int64_t>(d->f_node) - reinterpret_cast<std::int64_t>(d->map)) >> 3);
        if (d->map_size - used <= 1) sub_1405cec00(d);
        RawString** node = d->f_node;
        node[1] = static_cast<RawString*>(sub_140af2030(0x200));
        try {
            RawString* fc2 = d->f_cur;
            fc2->p = fc2->buf;
            sub_1400883a0(fc2, line->p, line->n);
        } catch (...) {
            sub_140af1ff0(d->f_node[1], 0x200);
            throw;
        }
        RawString** nn = d->f_node + 1;
        RawString* first = *nn;
        d->f_node = nn;
        d->f_first = first;
        d->f_last = first + 16;
        d->f_cur = first;
    }
    while (static_cast<std::uint64_t>(c->max_lines) < static_cast<std::uint64_t>(DequeSize(d))) DequePopFront(d);
    sub_140089660(c->sig_impl);
}

}  // namespace

// 0x140603ef0
void LogDisplayComponent_UpdateScrollBar(LDC* self)
{
    if (self->scrollBarComp == nullptr) return;
    float sizeY = self->size2d->y;
    float posX = self->pos2d->x;
    float posY = self->pos2d->y;
    std::uint32_t fontID = *self->fontID;
    char* app = sub_140008d50();
    char* font = sub_14062d8d0(fontID, app + 0x2c0);
    float curLine = self->curLine;
    float fontHeight = static_cast<float>(F<std::int16_t>(font, 0x12)) * *self->fontScale;
    float total = TotalLines(self->activeConsole);
    float top = posY - total * fontHeight;
    {
        LStr name;
        StrLit(&name.s, "boundsRect", 10);
        Variant388* v = static_cast<Variant388*>(
            sub_1405cfad0(F<char*>(self->scrollBarComp, 0x38) + 0x78, &name.s));
        v->type = 8;
        F<float>(v->var, 0) = posX;
        F<float>(v->var, 4) = top;
        F<float>(v->var, 8) = 0.0f;
        F<float>(v->var, 12) = posY;
        VarFire(v);
        name.release();
    }
    {
        float linePerScreen = ((sizeY + posY) - posY) / fontHeight;
        float percent = (curLine - linePerScreen) / (total - linePerScreen);
        LStr name;
        StrLit(&name.s, "progress2d", 10);
        Variant388* v = static_cast<Variant388*>(
            sub_1405cfad0(F<char*>(self->scrollBarComp, 0x38) + 0x78, &name.s));
        v->type = 3;
        F<float>(v->var, 0) = 0.0f;
        F<float>(v->var, 4) = percent;
        VarFire(v);
        name.release();
    }
}

// 0x140604180
void LogDisplayComponent_OnTextAdded(LDC* self)
{
    if (self->isDraggingLook == 0) self->curLine = TotalLines(self->activeConsole);
    sub_140603ef0(self);
}

// 0x1406041f0
void LogDisplayComponent_ModCurLine(LDC* self, float mod)
{
    self->curLine = mod + self->curLine;
    float posY = self->pos2d->y;
    float sizeY = self->size2d->y;
    char* app = sub_140008d50();
    std::uint32_t fontID = *self->fontID;
    float bottom = sizeY + posY;
    char* font = GetFontInline(app, fontID);
    float fontHeight = static_cast<float>(F<std::int16_t>(font, 0x12)) * *self->fontScale;
    float linePerScreen = (bottom - posY) / fontHeight;
    float cur = self->curLine;
    if (linePerScreen > cur) {
        self->curLine = linePerScreen;
        cur = linePerScreen;
    }
    float total = TotalLines(self->activeConsole);
    if (cur > total) self->curLine = total;
    sub_140603ef0(self);
}

// 0x140604360
void LogDisplayComponent_OnInput(LDC* self, VariantList388* vl)
{
    float f = *VarFloat(&vl->v[0]);
    if (static_cast<std::int32_t>(f) != 46) return;  // MESSAGE_TYPE_GUI_MOUSEWHEEL
    float* p = VarVec2(&vl->v[4]);
    float x = FB(0xbc888889) * p[0];  // -(1.0f / 60.0f)
    sub_1406041f0(self, x);
}

// 0x140604d40
void LogDisplaySlot_ctor(Slot388* slot, const std::uint64_t* bind)
{
    std::memset(slot->b, 0, 0x20);
    alignas(16) std::uint64_t fn[4];
    fn[3] = bind[2];
    fn[1] = bind[0];
    fn[2] = bind[1];
    fn[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c90230)) | 1;
    {
        OnUnwind g{[&] {
            FnDestroy(fn);
            FnDestroy(slot->b + 0x18);
            sub_140078310(slot);
        }};
        sub_1400ab140(fn, slot->b + 0x18);
        g.disarm();
    }
    FnDestroy(fn);
    char* obj = reinterpret_cast<char*>(bind[2]);
    if (obj == nullptr) return;
    void* px = F<void*>(obj, 0x8);
    void* pn = F<void*>(obj, 0x10);
    if (pn != nullptr) __atomic_add_fetch(&F<std::int32_t>(pn, 0xc), 1, __ATOMIC_SEQ_CST);
    alignas(16) std::uint64_t elem[3];
    F<std::int32_t>(elem, 0) = 0;
    elem[1] = reinterpret_cast<std::uint64_t>(px);
    elem[2] = reinterpret_cast<std::uint64_t>(pn);
    {
        OnUnwind g{[&] {
            sub_140088570(elem);
            FnDestroy(slot->b + 0x18);
            sub_140078310(slot);
        }};
        sub_140088600(slot, elem);
        g.disarm();
    }
    // inlined ~variant<weak_ptr<trackable_pointee>, weak_ptr<void>, foreign_void_weak_ptr>
    std::int32_t w = F<std::int32_t>(elem, 0);
    std::int32_t k = w ^ (w >> 31);
    if (k == 1) {
        if (elem[2] != 0) sub_140001ae0(reinterpret_cast<void*>(elem[2]));
    } else if (k == 2) {
        if (elem[1] != 0) GB_VCALL(void(void*), reinterpret_cast<void*>(elem[1]), 0x8)(reinterpret_cast<void*>(elem[1]));
    } else {
        if (elem[2] != 0) sub_140001ae0(reinterpret_cast<void*>(elem[2]));
    }
}

// 0x140606250
void LogDisplayComponent_AddLine(LDC* self, VariantList388* vl)
{
    InitInternalConsoleInline(self);
    alignas(8) float enclosed[2];
    F<std::uint64_t>(enclosed, 0) = 0;
    char* app = sub_140008d50();
    std::uint32_t fontID = *self->fontID;
    char* font = GetFontInline(app, fontID);
    sub_1405c8890(font, self->size2d, vl->v[0].str.p, &self->queuedLines, *self->fontScale, enclosed);
}

// 0x1406066a0
void LogDisplayComponent_dtor(LDC* self)
{
    F<std::uintptr_t>(self, 0) = GB_G(std::uintptr_t, 0x140d07ec0) + 0x10;
    Console388* c = self->internalConsole;
    if (c != nullptr) {
        void** vt = F<void**>(c, 0);
        if (vt[1] == GB_GP(void, 0x1405cd5b0)) {
            F<std::uintptr_t>(c, 0) = GB_G(std::uintptr_t, 0x140d07f90) + 0x10;
            sub_14023a6f0(&c->log);
            F<std::uintptr_t>(c, 0x8) = GB_G(std::uintptr_t, 0x140d08c20) + 0x10;
            if (c->sig_pn != nullptr) sub_140001a90(c->sig_pn);
            sub_140af1ff0(c, 0x78);
        } else {
            reinterpret_cast<void (*)(void*)>(vt[1])(c);
        }
        self->internalConsole = nullptr;
    }
    if (self->conn_pn != nullptr) WeakRelease(self->conn_pn, GB_GP(char, 0x1400014a0));

    StrDeque388* d = &self->queuedLines;
    DequeDestroyData(d, d->s_cur, d->s_last, d->s_node, d->f_cur, d->f_first, d->f_node);
    if (d->map != nullptr) {
        RawString** end = d->f_node + 1;
        for (RawString** n = d->s_node; n < end; ++n) sub_140af1ff0(*n, 0x200);
        sub_140af1ff0(d->map, d->map_size * 8);
    }
    sub_1405ed160(self);
}

// 0x140606c00
void LogDisplayComponent_OnUpdate(LDC* self)
{
    if (self->scrollBarComp != nullptr) {
        // ModByDistance(-(m_vecDisplacement.y * GetDelta()))
        float dy = self->displacement.y;
        float mod = -(dy * F<float>(sub_140008d50(), 0x1ec));
        char* app = sub_140008d50();
        char* font = sub_14062d8d0(*self->fontID, app + 0x2c0);
        float fontHeight = static_cast<float>(F<std::int16_t>(font, 0x12)) * *self->fontScale;
        sub_1406041f0(self, mod / fontHeight);
        // m_vecDisplacement *= (1 - (*m_pFriction * GetDelta()))
        float friction = *self->friction;
        float k = 1.0f - friction * F<float>(sub_140008d50(), 0x1ec);
        float dx = self->displacement.x * k;
        float dyy = self->displacement.y * k;
        self->displacement.x = dx;
        self->displacement.y = dyy;
        if (self->isDraggingLook != 0) return;
        if (self->scrollBarComp != nullptr) {
            float len = __builtin_sqrtf(dx * dx + dyy * dyy);
            if (!(1.0f > len)) return;
        }
    } else if (self->isDraggingLook != 0) {
        return;
    }

    StrDeque388* q = &self->queuedLines;
    while (DequeSize(q) != 0) {
        RawString* front = q->s_cur;
        Console388* c = self->activeConsole;
        LStr line;
        line.live = false;
        StrCopy(&line.s, front);
        line.live = true;
        ConsoleAddLineInline(c, &line.s);
        line.release();
        DequePopFront(q);
    }
}

// 0x140609160
void LogDisplayComponent_OnTextChanged(LDC* self, Variant388* data)
{
    InitInternalConsoleInline(self);

    // m_pActiveConsole->Clear(): m_log.clear()
    Console388* c = self->activeConsole;
    StrDeque388* d = &c->log;
    RawString* s_cur = d->s_cur;
    RawString* s_first = d->s_first;
    RawString* s_last = d->s_last;
    RawString** s_node = d->s_node;
    RawString* f_cur = d->f_cur;
    RawString* f_first = d->f_first;
    RawString** f_node = d->f_node;
    DequeDestroyData(d, s_cur, s_last, s_node, f_cur, f_first, f_node);
    {
        RawString** end = d->f_node + 1;
        for (RawString** n = s_node + 1; n < end; ++n) sub_140af1ff0(*n, 0x200);
    }
    d->f_cur = s_cur;
    d->f_first = s_first;
    d->f_last = s_last;
    d->f_node = s_node;

    // VariantList vList(*pDataObject)
    Variant388 tmp;
    tmp.str.p = tmp.str.buf;
    tmp.str.buf[0] = 0;
    tmp.str.n = 0;
    tmp.sig = nullptr;
    tmp.type = data->type;
    tmp.pvoid = data->pvoid;
    std::memcpy(tmp.var, data->var, 16);
    {
        OnUnwind g{[&] { sub_140acf650(&tmp.str); }};
        sub_140ad2440(&tmp.str, &data->str);
        VarFire(&tmp);
        g.disarm();
    }
    VariantList388 vl;
    for (int i = 0; i < 8; ++i) {
        Variant388* v = &vl.v[i];
        v->str.p = v->str.buf;
        v->str.buf[0] = 0;
        v->str.n = 0;
        v->sig = nullptr;
        if (i != 0) v->type = 0;
    }
    auto destroyList = [&] {
        for (int i = 7; i >= 0; --i) sub_140622750(&vl.v[i]);
    };
    vl.v[0].type = tmp.type;
    vl.v[0].pvoid = tmp.pvoid;
    std::memcpy(vl.v[0].var, tmp.var, 16);
    {
        OnUnwind g{[&] {
            destroyList();
            sub_140622750(&tmp);
        }};
        sub_140ad2440(&vl.v[0].str, &tmp.str);
        VarFire(&vl.v[0]);
        g.disarm();
    }
    sub_140622750(&tmp);
    {
        OnUnwind g{[&] { destroyList(); }};
        sub_140606250(self, &vl);
        g.disarm();
    }
    destroyList();
}

namespace {

// pFunctionOwnerDB->GetFunction(name)->sig_function.connect(1, bind(mf, this, _1))
void ConnectFunction(LDC* self, char* db, std::uint64_t lit_va, std::uint64_t mf_va) {
    LStr name;
    name.live = false;
    unsigned char alloc;
    sub_140075c40(&name.s, GB_GP(const char, lit_va), &alloc);
    name.live = true;
    char* fo = sub_1405cff00(db, &name.s);
    std::uint64_t bind[3];
    bind[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, mf_va));
    bind[1] = 0;
    bind[2] = reinterpret_cast<std::uint64_t>(self);
    Slot388 slot;
    sub_140604d40(&slot, bind);
    {
        OnUnwind gs{[&] { sub_1400040b0(&slot); }};
        std::int32_t group = 1;
        alignas(16) std::uint64_t conn[2];
        sub_140097750(conn, F<void*>(fo, 0x18), &group, &slot);
        if (void* pn = reinterpret_cast<void*>(conn[1])) sub_140001ae0(pn);
        gs.disarm();
    }
    sub_1400040b0(&slot);
    name.dispose();
}

// new T + constructor + parent->AddComponent (operator delete on ctor throw)
char* AddNewComponent(char* parent, std::uint64_t size, void (*ctor)(void*)) {
    void* comp = sub_140af2030(size);
    {
        OnUnwind g{[&] { sub_140af1ff0(comp, size); }};
        ctor(comp);
        g.disarm();
    }
    return sub_1405e92c0(parent, comp);
}

}  // namespace

// 0x140609750
void LogDisplayComponent_OnEnableScrollingChanged(LDC* self, Variant388* v)
{
    if (*VarU32(v) != 1) return;
    if (self->scrollBarComp != nullptr) return;

    AddNewComponent(F<char*>(self, 0x38), 0xd8, &sub_1406160c0);                    // TouchHandlerComponent
    char* drag = AddNewComponent(F<char*>(self, 0x38), 0x100, &sub_140616010);      // TouchDragComponent
    AddNewComponent(F<char*>(self, 0x38), 0xd0, &sub_14060f300);                    // RenderScissorComponent

    ConnectFunction(self, drag + 0x40, 0x140c8fae0, 0x140602d90);                  // "OnTouchDragUpdate"
    ConnectFunction(self, F<char*>(self, 0x38) + 0x78, 0x140c8faf2, 0x140602b30);  // "OnOverStart"
    ConnectFunction(self, F<char*>(self, 0x38) + 0x78, 0x140c8fafe, 0x140602b40);  // "OnOverEnd"

    // Entity *pScrollEnt = GetParent()->AddEntity(new Entity("Scrollbar"));
    char* parent = F<char*>(self, 0x38);
    char* ent = static_cast<char*>(sub_140af2030(0xf8));
    char* scrollEnt;
    {
        bool own = true;
        OnUnwind ge{[&] {
            if (own) sub_140af1ff0(ent, 0xf8);
        }};
        LStr name;
        name.live = false;
        unsigned char alloc;
        sub_140075c40(&name.s, GB_GP(const char, 0x140c8fb08), &alloc);
        name.live = true;
        sub_1405ea620(ent, &name.s);
        own = false;
        scrollEnt = sub_1405e9280(parent, ent);
        name.dispose();
        ge.disarm();
    }
    // m_pScrollBarComp = pScrollEnt->AddComponent(new ScrollBarRenderComponent);
    {
        void* comp = sub_140af2030(0x100);
        {
            OnUnwind g{[&] { sub_140af1ff0(comp, 0x100); }};
            sub_14060f3b0(comp);
            g.disarm();
        }
        self->scrollBarComp = sub_1405e92c0(scrollEnt, comp);
    }
    // pScrollEnt->GetVar("size2d")->Set(*m_pSize2d);
    {
        LStr name;
        name.live = false;
        unsigned char alloc;
        sub_140075c40(&name.s, GB_GP(const char, 0x140c8fb12), &alloc);
        name.live = true;
        Variant388* sv = static_cast<Variant388*>(sub_1405cfad0(scrollEnt + 0x78, &name.s));
        sv->type = 3;
        F<std::uint64_t>(sv->var, 0) = F<std::uint64_t>(self->size2d, 0);
        VarFire(sv);
        name.dispose();
    }
    // GetParent()->GetVar("size2d")->GetSigOnChanged()->connect(
    //     bind(&Variant::SetVariant, pScrollEnt->GetVar("size2d"), _1));
    {
        char* p = F<char*>(self, 0x38);
        LStr s1;
        s1.live = false;
        unsigned char alloc1;
        sub_140075c40(&s1.s, GB_GP(const char, 0x140c8fb12), &alloc1);
        s1.live = true;
        char* sig = static_cast<char*>(sub_140623680(sub_1405cfad0(p + 0x78, &s1.s)));
        LStr s2;
        s2.live = false;
        unsigned char alloc2;
        sub_140075c40(&s2.s, GB_GP(const char, 0x140c8fb12), &alloc2);
        s2.live = true;
        void* target = sub_1405cfad0(scrollEnt + 0x78, &s2.s);
        Slot388 slot;
        SlotBuildFn(&slot, 0x140c90240, GB_G(void*, 0x140d05630), target, &sub_14010e220);  // &Variant::SetVariant
        {
            OnUnwind gs{[&] { sub_1400f9330(&slot); }};
            alignas(16) std::uint64_t conn[2];
            sub_14010eac0(conn, F<void*>(sig, 0x8), &slot);
            if (void* pn = reinterpret_cast<void*>(conn[1])) sub_140001ae0(pn);
            gs.disarm();
        }
        sub_1400f9330(&slot);
        s2.dispose();
        s1.dispose();
    }
    self->curLine = TotalLines(self->activeConsole);
    sub_140603ef0(self);
}

}  // namespace proton

GB_HOOK(0x140603ef0, proton::LogDisplayComponent_UpdateScrollBar)
GB_HOOK(0x140604180, proton::LogDisplayComponent_OnTextAdded)
GB_HOOK(0x1406041f0, proton::LogDisplayComponent_ModCurLine)
GB_HOOK(0x140604360, proton::LogDisplayComponent_OnInput)
GB_HOOK(0x140604d40, proton::LogDisplaySlot_ctor)
GB_HOOK(0x140606250, proton::LogDisplayComponent_AddLine)
GB_HOOK(0x1406066a0, proton::LogDisplayComponent_dtor)
GB_HOOK(0x140606c00, proton::LogDisplayComponent_OnUpdate)
GB_HOOK(0x140609160, proton::LogDisplayComponent_OnTextChanged)
GB_HOOK(0x140609750, proton::LogDisplayComponent_OnEnableScrollingChanged)
