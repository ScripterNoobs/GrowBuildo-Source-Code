// Batch pr-0395 (batch index 394): Proton shared/Entity/TextRenderComponent.cpp,
// TextBoxRenderComponent.cpp, InputTextRenderComponent.cpp, plus boost::bind
// function managers / signal slot constructors instantiated for them, Variant
// destructor and a few neighbouring helpers (util/MiscUtils, Audio).
//
//   0x14061ff10  TextBoxRenderComponent::~TextBoxRenderComponent()   (deleting, size 0x178)
//   0x1406200d0  TextRenderComponent::OnTextChanged(Variant*)
//   0x1406201c0  TextRenderComponent::OnScaleChanged(Variant*)       -> OnTextChanged(NULL)
//   0x1406201d0  TextRenderComponent::OnFontChanged(Variant*)        -> OnTextChanged(NULL)
//   0x140620210  TextRenderComponent::OnRender(VariantList*)
//   0x140620810  functor_manager<bind_t<mf1<TextRenderComponent,Variant*>>>::manage
//   0x1406208a0  functor_manager<bind_t<mf1<TextRenderComponent,VariantList*>>>::manage
//   0x140620930  functor_manager<bind_t<mf1<TextBoxRenderComponent,Variant*>>>::manage
//   0x1406209c0  functor_manager<bind_t<mf1<TextBoxRenderComponent,VariantList*>>>::manage
//   0x140620a50  InputTextRenderComponent::~InputTextRenderComponent() (deleting, size 0x170)
//   0x140620b50  InputTextRenderComponent::ActivateKeyboard(VariantList*)
//   0x140620c30  boost::signals slot<function<void(Variant*)>>::slot(bind_t const&)
//   0x140620dc0  boost::signals slot<function<void(VariantList*)>>::slot(bind_t const&)
//   0x140620f50  TextBoxRenderComponent::DrawTextType(CL_Vec2f)       (vPos by reference)
//   0x140621850  InputTextRenderComponent::OnRender(VariantList*)     (DrawRect inlined)
//   0x140621c50  unidentified virtual returning true
//   0x140621c60  GetDriveSerialNumber-style helper: volume serial of C:..G: as "%u"
//   0x140621fe0  CreateDirectoryRecursively(string basePath, string path)
//   0x140622690  destructor of a struct holding std::string at +0x10
//   0x1406226c0  audio object SetVolume(float) (forwards to AudioManager vslot 0xa0)
//   0x140622750  Variant::~Variant()
//   0x140622840  destructor of class with vtable 0x140c43478 (Variant at +8)
//   0x140622a00  same, deleting (size 0x108)
//   0x140622a30  TextBoxRenderComponent::OnTextChanged(Variant*)
//   0x1406232c0  TextBoxRenderComponent::OnScaleChanged(Variant*)    -> OnTextChanged(NULL)
//   0x1406232d0  TextBoxRenderComponent::OnFontChanged(Variant*)     -> OnTextChanged(NULL)
//   0x1406232e0  InputTextRenderComponent::CloseKeyboard(VariantList*)
//
// Translated from the disassembly (rebuild-asm chunk 140617c00.asm, out/cache/text.dis);
// Hex-Rays and upstream Proton (cb6a6d9ea5) used as hints.  Inlined libstdc++ pieces
// (SSO key strings, deque<string> clear/destroy/operator[], string(const char*)) are
// reproduced with the same memory effects; std::string temporaries are disposed with
// the original _M_dispose, also while unwinding.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_394_types.hpp"

namespace proton {
struct DequeIter394 {
    gt::enet::RawString* cur;
    gt::enet::RawString* first;
    gt::enet::RawString* last;
    gt::enet::RawString** node;
};
}  // namespace proton

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t n);                                   // operator delete(void*, size_t)
void* sub_140af2000(std::uint64_t n);                                           // operator new[](size_t)
void sub_140af1fd0(void* p);                                                    // operator delete[](void*)
void sub_1405ed160(void* self);                                                 // EntityComponent::~EntityComponent
void* sub_140008d50();                                                          // GetBaseApp()
void* sub_14062d8d0(std::uint32_t font_id, void* font_manager);                 // FontManager::GetFont
void sub_1405c79c0(void* font, proton::RectfRaw394* out, const char* text,
                   std::uint64_t len, float scale);                             // RTFont::MeasureText(rtRectf*)
void sub_1405c8140(float* out, void* font, const gt::enet::RawString* text, float scale); // RTFont::MeasureText -> CL_Vec2f
proton::VariantRaw394* sub_1405cfad0(void* db, gt::enet::RawString* name);      // VariantDB::GetVar
void* sub_1405cff00(void* db, gt::enet::RawString* name);                      // VariantDB::GetFunction
void sub_140088ca0(void* sig_impl, proton::VariantRaw394* v);                   // signal<void(Variant*)>::operator()
void sub_14008d190(void* sig, void* vlist);                                     // signal<void(VariantList*)>::operator()
void sub_140acf650(gt::enet::RawString* s);                                     // string::_M_dispose
char* sub_140ad2550(gt::enet::RawString* s, std::uint64_t* cap, std::uint64_t old_cap); // string::_M_create
void sub_140ad2440(gt::enet::RawString* dst, const gt::enet::RawString* src);   // string::_M_assign
void sub_140075c40(gt::enet::RawString* s, const char* p, const void* alloc);    // string(const char*, alloc)
void sub_140ad0010(gt::enet::RawString* s, std::uint64_t pos, std::uint64_t n1, std::uint64_t n2,
                   int c);                                                      // string::_M_replace_aux
void sub_140acf670(gt::enet::RawString* s, std::uint64_t pos, std::uint64_t n1, const char* p,
                   std::uint64_t n2);                                           // string::_M_replace
std::uint64_t sub_140a3ac60(const gt::enet::RawString* s, const char* p, std::uint64_t pos,
                            std::uint64_t n);                                   // string::find(const char*, pos, n)
void sub_140ad2390(gt::enet::RawString* s, const char* p, std::uint64_t n);     // string::_M_append
void sub_140ad2260(gt::enet::RawString* s, std::uint64_t n);                    // string::reserve
void sub_140a3af40(gt::enet::RawString* out, const gt::enet::RawString* s, std::uint64_t pos,
                   std::uint64_t n);                                            // string::substr
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                          // __throw_out_of_range_fmt
[[noreturn]] void sub_140b99a30(const char* what);                              // __throw_length_error
void sub_1405c1300(void* out_vec, const gt::enet::RawString* s,
                   const gt::enet::RawString* delim);                           // StringTokenize
void sub_1400776c0(void* vec);                                                  // vector<string>::~vector
int sub_1409d5860(char* buf, const char* fmt, ...);                             // sprintf
bool sub_140a847f0(const void* a, const void* b);                               // type_info equality
void sub_140305160(const char* fmt, ...);                                       // LogMsg
std::uint32_t sub_1405c4590(std::uint32_t color, std::uint32_t color_mod, float alpha); // ColorCombine
std::uint32_t sub_1405c4700(std::uint32_t color, float alpha);                  // ColorCombine(c, white, a)
void sub_1405cae20(void* font, float x, float y, const gt::enet::RawString* text, float scale,
                   std::uint32_t color, void* state, void* batcher);            // RTFont::DrawScaled
void sub_1405cbd50(void* font, float x, float y, const gt::enet::RawString* text, float scale,
                   std::uint32_t color, void* state, void* batcher);            // RTFont::DrawScaledSolidColor
void sub_1405c51a0(std::uint32_t color, float x, float y, float w, float h);    // DrawFilledRect(x,y,w,h,color)
void sub_1405c56b0(proton::RectfRaw394* r, std::uint32_t color);                // DrawFilledRect(rtRectf&, color)
float sub_1405cd030(int ms);                                                    // SinGamePulseByMS
std::uint32_t sub_1405ccfa0(std::uint32_t timing);                              // GetTick(eTimingSystem)
void sub_1405e3160();                                                           // g_globalBatcher.Flush()
void sub_1405c4eb0();                                                           // PushMatrixAfterFlush
void sub_1405c48a0(float angle, const float* center);                           // PushRotationMatrix
void sub_1405c8890(void* font, void* size2d, void* text, void* lines, float scale,
                   void* enclosed);                                             // RTFont::MeasureTextAndAddByLinesIntoDeque
void sub_14047a240(void* state);                                                // FontStateStack::FontStateStack
void sub_14047a1d0(void* state);                                                // FontStateStack::~FontStateStack
void sub_14017e210(proton::DequeIter394* it, std::int64_t n);                   // deque<string>::iterator::operator+=
void sub_1400ab140(proton::BoostFunctionRaw394* src, void* dst);                // function<void(Variant*)> assign
void sub_14010e220(proton::BoostFunctionRaw394* src, void* dst);                // function<void(VariantList*)> assign
void sub_140088600(void* slot, proton::TrackedVariantRaw394* tracked);          // slot_base: add tracked object
void sub_140088570(proton::TrackedVariantRaw394* tracked);                      // tracked variant destructor
void sub_140001ae0(void* pn);                                                   // sp_counted_base::weak_release
void sub_140078310(void* slot);                                                 // slot_base destructor
void* sub_14030d300();                                                          // GetAudioManager()
void sub_140622750(proton::VariantRaw394* v);                                   // Variant::~Variant
void sub_140622840(void* self);
void sub_1406200d0(void* self, void* variant);
void sub_140622a30(void* self, void* variant);
__declspec(dllimport) void __stdcall glPopMatrix(void);
__declspec(dllimport) int __stdcall GetVolumeInformationA(const char* root, char* name, unsigned long name_size,
                                                          unsigned long* serial, unsigned long* max_len,
                                                          unsigned long* flags, char* fs, unsigned long fs_size);
__declspec(dllimport) unsigned long __stdcall GetFullPathNameA(const char* file, unsigned long n, char* buf,
                                                               char** file_part);
__declspec(dllimport) int __stdcall CreateDirectoryA(const char* path, void* sa);
}
float gb_sinf394(float x) __asm__("sinf");
std::uint64_t gb_strlen394(const char* s) __asm__("strlen");

namespace proton {

using gt::enet::RawString;

namespace {

constexpr std::uint64_t kMaxStr394 = 0x7ffffffffffffffeull;

template <typename T>
inline T& At(void* p, std::uintptr_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}

struct LocalStr394 {
    RawString s;
    LocalStr394() { s.p = s.buf; }
    ~LocalStr394() { sub_140acf650(&s); }
    LocalStr394(const LocalStr394&) = delete;
    LocalStr394& operator=(const LocalStr394&) = delete;
};

// std::string(const char*) through the original out-of-line constructor.
struct CtorStr394 {
    RawString s;
    explicit CtorStr394(const char* p) {
        char alloc;
        sub_140075c40(&s, p, &alloc);
    }
    ~CtorStr394() { sub_140acf650(&s); }
    CtorStr394(const CtorStr394&) = delete;
    CtorStr394& operator=(const CtorStr394&) = delete;
};

inline void SetShort(RawString* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->n = n;
}

// Inlined string(const char*) for a literal longer than 15: _M_create + copy.
inline void SetLong(RawString* s, const char* lit, std::uint64_t n) {
    std::uint64_t cap = n;
    s->p = s->buf;
    char* p = sub_140ad2550(s, &cap, 0);
    s->p = p;
    s->cap = cap;
    std::memcpy(p, lit, n);
    s->p[cap] = 0;
    s->n = cap;
}

inline void* GetFont(std::uint32_t* font_id) {
    char* app = static_cast<char*>(sub_140008d50());
    return sub_14062d8d0(*font_id, app + 0x2c0);
}

inline void* GlobalBatcher() { return GB_G(void*, 0x140d09930); }
inline float OrthoSizeY() { return *GB_G(float*, 0x140d09990); }
inline std::int32_t ScreenSizeX() { return *GB_G(std::int32_t*, 0x140d099a0); }

// Variant::GetVector2() on m_variant[0] of a VariantList (inlined).
inline const float* GetVector2(VariantRaw394* v) {
    if (v->type == 0) {
        void* sig = v->sig_on_changed;
        v->type = 3;
        *reinterpret_cast<std::uint64_t*>(v->var) = 0;
        if (sig != nullptr)
            sub_140088ca0(At<void*>(sig, 8), v);
    }
    return reinterpret_cast<const float*>(v->var);
}

inline void SetVariantNotify(VariantRaw394* v) {
    void* sig = v->sig_on_changed;
    if (sig != nullptr)
        sub_140088ca0(At<void*>(sig, 8), v);
}

inline void DisposeInline(RawString* s) {
    if (s->p != s->buf)
        sub_140af1ff0(s->p, s->cap + 1);
}

// Destroy the std::string elements [first, last) (inlined _M_dispose).
inline void DisposeRange(RawString* first, RawString* last) {
    for (; first != last; ++first)
        DisposeInline(first);
}

// deque<string>::_M_destroy_data (inlined): full nodes, then the partial ends.
inline void DequeDestroyElements(StringDequeRaw394* d) {
    RawString** finish_node = d->finish_node;
    RawString* finish_cur = d->finish_cur;
    RawString* finish_first = d->finish_first;
    RawString* start_cur = d->start_cur;
    RawString* start_last = d->start_last;
    RawString** node = d->start_node + 1;
    if (node < finish_node) {
        do {
            RawString* e = *node;
            RawString* end = e + 16;
            do {
                DisposeInline(e);
                ++e;
            } while (end != e);
            ++node;
        } while (node < finish_node);
        DisposeRange(start_cur, start_last);
        DisposeRange(finish_first, finish_cur);
    } else if (finish_node == d->start_node) {
        DisposeRange(start_cur, finish_cur);
    } else {
        DisposeRange(start_cur, start_last);
        DisposeRange(finish_first, finish_cur);
    }
}

inline std::int64_t DequeSize(const StringDequeRaw394* d) {
    std::int64_t nodes = (reinterpret_cast<std::intptr_t>(d->finish_node) -
                          reinterpret_cast<std::intptr_t>(d->start_node)) >> 3;
    nodes = nodes - 1 + (d->finish_node == nullptr ? 1 : 0);
    std::int64_t r = nodes << 4;
    r += (reinterpret_cast<std::intptr_t>(d->finish_cur) -
          reinterpret_cast<std::intptr_t>(d->finish_first)) >> 5;
    r += (reinterpret_cast<std::intptr_t>(d->start_last) -
          reinterpret_cast<std::intptr_t>(d->start_cur)) >> 5;
    return r;
}

// deque<string>::operator[] (inlined iterator arithmetic, 16 elements per node).
inline RawString* DequeAt(const StringDequeRaw394* d, std::uint64_t i) {
    std::int64_t off = ((reinterpret_cast<std::intptr_t>(d->start_cur) -
                         reinterpret_cast<std::intptr_t>(d->start_first)) >> 5) +
                       static_cast<std::int64_t>(i);
    if (off >= 0 && off <= 15)
        return d->start_cur + i;
    std::int64_t node_off = off >= 0 ? (off >> 4)
                                     : static_cast<std::int64_t>(~(~static_cast<std::uint64_t>(off) >> 4));
    return d->start_node[node_off] + (off - node_off * 16);
}

inline DequeIter394 DequeBegin(const StringDequeRaw394* d) {
    DequeIter394 it;
    it.cur = d->start_cur;
    it.first = d->start_first;
    it.last = d->start_last;
    it.node = d->start_node;
    return it;
}

// Inline boost::detail::function::functor_manager<bind_t<...>>::manage for a
// trivially copyable 24-byte functor stored in the small buffer.
inline void ManageBind(FunctionBufferRaw394* in, FunctionBufferRaw394* out, int op, const void* type) {
    if (op != 4) {
        if (static_cast<unsigned>(op) <= 1) {
            out->w[0] = in->w[0];
            out->w[1] = in->w[1];
            out->w[2] = in->w[2];
            return;
        }
        if (op == 2)
            return;
        if (op == 3) {
            bool eq = sub_140a847f0(out->w[0], type);
            out->w[0] = eq ? static_cast<void*>(in) : nullptr;
            return;
        }
    }
    out->w[0] = const_cast<void*>(type);
    *reinterpret_cast<std::uint16_t*>(&out->w[1]) = 0;
}

using ManagerFn394 = void (*)(void*, void*, int);

inline void DestroyFunction(BoostFunctionRaw394* f) {
    std::uintptr_t vt = f->vtable;
    if (vt != 0 && (vt & 1) == 0) {
        ManagerFn394 mgr = *reinterpret_cast<ManagerFn394*>(vt & ~static_cast<std::uintptr_t>(1));
        if (mgr != nullptr)
            mgr(&f->functor, &f->functor, 2);
    }
}

// slot<function<...>>::slot(const bind_t<...>&).
inline void SlotCtor(void* self, const FunctionBufferRaw394* bind, std::uintptr_t mgr_table,
                     void (*assign)(BoostFunctionRaw394*, void*)) {
    std::memset(self, 0, 0x20);
    BoostFunctionRaw394 local;
    local.functor.w[2] = bind->w[2];
    local.functor.w[0] = bind->w[0];
    local.functor.w[1] = bind->w[1];
    local.vtable = mgr_table | 1;
    BoostFunctionRaw394* own = reinterpret_cast<BoostFunctionRaw394*>(static_cast<char*>(self) + 0x18);
    try {
        assign(&local, own);
    } catch (...) {
        DestroyFunction(&local);
        DestroyFunction(own);
        sub_140078310(self);
        throw;
    }
    DestroyFunction(&local);
    void* obj = bind->w[2];
    if (obj == nullptr)
        return;
    void* px = At<void*>(obj, 8);
    void* pn = At<void*>(obj, 0x10);
    if (pn != nullptr)
        __atomic_fetch_add(&static_cast<SpCountedRaw394*>(pn)->weak_count, 1, __ATOMIC_SEQ_CST);
    TrackedVariantRaw394 tracked;
    tracked.a = px;
    tracked.b = pn;
    tracked.which = 0;
    try {
        sub_140088600(self, &tracked);
    } catch (...) {
        sub_140088570(&tracked);
        DestroyFunction(own);
        sub_140078310(self);
        throw;
    }
    std::int32_t w = tracked.which ^ (tracked.which >> 31);
    if (w == 1) {
        if (tracked.b != nullptr)
            sub_140001ae0(tracked.b);
    } else if (w == 2) {
        if (tracked.a != nullptr)
            GB_VCALL(void(void*), tracked.a, 0x8)(tracked.a);
    } else {
        if (tracked.b != nullptr)
            sub_140001ae0(tracked.b);
    }
}

// boost::detail::sp_counted_base::release() (inlined).
inline void SpRelease(SpCountedRaw394* c) {
    if (__atomic_sub_fetch(&c->use_count, 1, __ATOMIC_SEQ_CST) != 0)
        return;
    GB_VCALL(void(void*), c, 0x10)(c);  // dispose()
    if (__atomic_sub_fetch(&c->weak_count, 1, __ATOMIC_SEQ_CST) != 0)
        return;
    auto destroy = GB_VCALL(void(void*), c, 0x18);
    if (GB_RUNTIME_TO_VA(destroy) == 0x1400014a0)
        GB_VCALL(void(void*), c, 0x8)(c);  // inlined destroy(): delete this
    else
        destroy(c);
}

// Variant temporary / VariantList guards (destructors run the original ~Variant).
struct TempVariant394 {
    VariantRaw394 v;
    bool alive = true;
    ~TempVariant394() {
        if (alive)
            sub_140622750(&v);
    }
    void Destroy() {
        alive = false;
        sub_140622750(&v);
    }
};

struct VList394 {
    VariantListRaw394 l;
    ~VList394() {
        VariantRaw394* p = &l.v[7];
        do {
            --p;
            sub_140622750(p);
        } while (p != &l.v[0]);
    }
};

inline void InitVariantEmpty(VariantRaw394* v) {
    v->str.p = v->str.buf;
    v->str.buf[0] = 0;
    v->str.n = 0;
    v->sig_on_changed = nullptr;
}

// VariantList v(pointer) (inlined): temp Variant(pointer), list default ctor,
// m_variant[0] = temp, ~temp.  m_var of the temporary is copied uninitialised,
// exactly as the original does.
inline void BuildVList(TempVariant394& temp, VList394& list, std::int32_t type, void* ptr) {
    InitVariantEmpty(&temp.v);
    temp.v.type = type;
    temp.v.pvoid = ptr;
    for (int i = 0; i < 7; ++i) {
        InitVariantEmpty(&list.l.v[i]);
        list.l.v[i].type = 0;
    }
    VariantRaw394* v0 = &list.l.v[0];
    v0->type = type;
    v0->pvoid = ptr;
    std::memcpy(v0->var, temp.v.var, 16);
    sub_140ad2440(&v0->str, &temp.v.str);
    SetVariantNotify(v0);
    temp.Destroy();
}

struct FontState394 {
    alignas(16) std::uint8_t raw[0x50];
    FontState394() {
        std::memset(raw, 0, sizeof raw);
        sub_14047a240(raw);
    }
    ~FontState394() { sub_14047a1d0(raw); }
    FontState394(const FontState394&) = delete;
    FontState394& operator=(const FontState394&) = delete;
};

struct VecStr394 {
    RawString* begin;
    RawString* end;
    RawString* cap;
};

}  // namespace

// ---------------------------------------------------------------------------
// TextBoxRenderComponent

// 0x14061ff10
void TextBoxRenderComponent_DeletingDtor(void* self) {
    At<void*>(self, 0) = GB_GP(char, 0x140c920b0);
    StringDequeRaw394* d = &At<StringDequeRaw394>(self, 0xf8);
    DequeDestroyElements(d);
    if (d->map != nullptr) {
        RawString** end = d->finish_node + 1;
        for (RawString** n = d->start_node; n < end; ++n)
            sub_140af1ff0(*n, 0x200);
        sub_140af1ff0(d->map, d->map_size * 8);
    }
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x178);
}

// 0x140620f50
void TextBoxRenderComponent_DrawTextType(void* self, float* vpos) {
    if (vpos[0] > static_cast<float>(ScreenSizeX()))
        return;
    std::uint32_t tick = sub_1405ccfa0(*At<std::uint32_t*>(self, 0x158));
    std::uint32_t type_timer = At<std::uint32_t>(self, 0x150);
    float power = *At<float*>(self, 0xf0);
    void* font = GetFont(At<std::uint32_t*>(self, 0xe0));
    std::int16_t lh16 = At<std::int16_t>(font, 0x12);
    float font_scale = *At<float*>(self, 0x148);
    float alpha = *At<float*>(self, 0xc0);
    std::uint32_t color_mod = *At<std::uint32_t*>(self, 0xb8);
    std::uint32_t base_color = *At<std::uint32_t*>(self, 0xb0);
    FontState394 state;
    StringDequeRaw394* d = &At<StringDequeRaw394>(self, 0xf8);
    if (DequeSize(d) == 0)
        return;

    float fchars = static_cast<float>(tick - type_timer) / power;
    float line_height = static_cast<float>(static_cast<int>(lh16)) * font_scale;
    std::uint32_t chars = static_cast<std::uint32_t>(static_cast<std::int64_t>(fchars));
    std::uint32_t color = sub_1405c4590(base_color, color_mod, alpha);

    float y = vpos[1];
    std::uint32_t i = 0;
    for (;;) {
        if (y > OrthoSizeY())
            return;
        RawString* line = DequeAt(d, i);
        if (static_cast<std::uint32_t>(line->n) >= chars)
            break;
        y = y + line_height;
        std::uint64_t len = line->n;
        if (!(0.0f > y)) {
            void* f = GetFont(At<std::uint32_t*>(self, 0xe0));
            float sc = *At<float*>(self, 0x148);
            sub_1405cae20(f, vpos[0], vpos[1], DequeAt(d, i), sc, color, nullptr, GlobalBatcher());
            y = vpos[1] + line_height;
        }
        chars -= static_cast<std::uint32_t>(len);
        vpos[1] = y;
        ++i;
        if (!(static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(DequeSize(d))))
            return;
    }

    // Partial line: fix the typing timer for control codes, then draw.
    std::uint32_t c;
    if (At<std::uint32_t>(self, 0x160) < i) {
        At<std::uint32_t>(self, 0x160) = i;
        c = 0;
        At<std::uint32_t>(self, 0x164) = 0;
    } else {
        c = At<std::uint32_t>(self, 0x164);
    }
    if (c < chars) {
        const char* p = DequeAt(d, i)->p;
        bool hit = p[c] == '`';
        for (;;) {
            if (hit) {
                bool adjust;
                if (c == 0) {
                    adjust = true;
                } else {
                    DequeIter394 it = DequeBegin(d);
                    sub_14017e210(&it, i);
                    adjust = it.cur->p[static_cast<std::uint32_t>(c - 1)] != '`';
                }
                if (adjust) {
                    float twice = *At<float*>(self, 0xf0) + *At<float*>(self, 0xf0);
                    At<std::uint32_t>(self, 0x150) -=
                        static_cast<std::uint32_t>(static_cast<std::int64_t>(twice));
                }
            }
            ++c;
            if (c >= chars)
                break;
            hit = p[c] == '`';
        }
    }
    At<std::uint32_t>(self, 0x164) = chars;

    if (*At<std::uint32_t*>(self, 0x168) == 5) {
        DequeIter394 it = DequeBegin(d);
        sub_14017e210(&it, i);
        LocalStr394 shown;
        sub_140a3af40(&shown.s, it.cur, 0, chars);
        void* f = GetFont(At<std::uint32_t*>(self, 0xe0));
        float size[2];
        sub_1405c8140(size, f, &shown.s, *At<float*>(self, 0x148));
        float line_size_x = size[0];
        void* f2 = GetFont(At<std::uint32_t*>(self, 0xe0));
        float x = ((At<float*>(self, 0xa0)[0] - line_size_x) * 0.5f) + vpos[0];
        sub_1405cae20(f2, x, vpos[1], &shown.s, *At<float*>(self, 0x148), color, state.raw, GlobalBatcher());
    } else {
        void* f = GetFont(At<std::uint32_t*>(self, 0xe0));
        float sc = *At<float*>(self, 0x148);
        DequeIter394 it = DequeBegin(d);
        sub_14017e210(&it, i);
        LocalStr394 shown;
        sub_140a3af40(&shown.s, it.cur, 0, chars);
        sub_1405cae20(f, vpos[0], vpos[1], &shown.s, sc, color, state.raw, GlobalBatcher());
    }
}

// 0x140622a30
void TextBoxRenderComponent_OnTextChanged(void* self, void* /*variant*/) {
    StringDequeRaw394* d = &At<StringDequeRaw394>(self, 0xf8);
    // m_lines.clear()
    RawString* s_cur = d->start_cur;
    RawString* s_first = d->start_first;
    RawString* s_last = d->start_last;
    RawString** s_node = d->start_node;
    DequeDestroyElements(d);
    RawString** end = d->finish_node + 1;
    for (RawString** n = s_node + 1; n < end; ++n)
        sub_140af1ff0(*n, 0x200);
    d->finish_cur = s_cur;
    d->finish_first = s_first;
    d->finish_last = s_last;
    d->finish_node = s_node;

    void* font = GetFont(At<std::uint32_t*>(self, 0xe0));
    sub_1405c8890(font, At<void*>(self, 0xa0), *At<void**>(self, 0xc8), d, *At<float*>(self, 0x148),
                  At<void*>(self, 0xa8));

    std::uint32_t timing = *At<std::uint32_t*>(self, 0x158);
    char* app = static_cast<char*>(sub_140008d50());
    At<std::uint32_t>(self, 0x150) = timing != 0 ? At<std::uint32_t>(app, 0x1d4) : At<std::uint32_t>(app, 0x1cc);
    At<std::uint64_t>(self, 0x160) = 0;

    void* db = static_cast<char*>(self) + 0x40;
    {
        LocalStr394 key;
        SetLong(&key.s, "totalHeightInPixels", 19);
        VariantRaw394* v = sub_1405cfad0(db, &key.s);
        float lines = static_cast<float>(DequeSize(d));
        void* f = GetFont(At<std::uint32_t*>(self, 0xe0));
        float lh = static_cast<float>(static_cast<int>(At<std::int16_t>(f, 0x12))) * *At<float*>(self, 0x148);
        void* sig = v->sig_on_changed;
        v->type = 1;
        *reinterpret_cast<float*>(v->var) = lh * lines;
        if (sig != nullptr)
            sub_140088ca0(At<void*>(sig, 8), v);
    }
    {
        LocalStr394 key;
        SetShort(&key.s, "totalLines", 10);
        VariantRaw394* v = sub_1405cfad0(db, &key.s);
        std::int64_t n = DequeSize(d);
        v->type = 5;
        *reinterpret_cast<std::uint32_t*>(v->var) = static_cast<std::uint32_t>(n);
        SetVariantNotify(v);
    }
    {
        LocalStr394 key;
        SetLong(&key.s, "totalHeightInPixels", 19);
        VariantRaw394* v = sub_1405cfad0(db, &key.s);
        float h;
        if (v->type != 0) {
            h = *reinterpret_cast<float*>(v->var);
        } else {
            void* sig = v->sig_on_changed;
            v->type = 1;
            *reinterpret_cast<std::uint32_t*>(v->var) = 0;
            if (sig != nullptr) {
                sub_140088ca0(At<void*>(sig, 8), v);
                h = *reinterpret_cast<float*>(v->var);
            } else {
                h = 0.0f;
            }
        }
        At<float>(At<void*>(self, 0xa0), 4) = h;
    }

    void* parent = At<void*>(self, 0x38);
    if (parent != nullptr) {
        TempVariant394 temp;
        VList394 list;
        BuildVList(temp, list, 6, parent);
        void* p = At<void*>(self, 0x38);
        CtorStr394 name(GB_GP(const char, 0x140c91a3e));  // "OnSizeChanged"
        void* fo = sub_1405cff00(static_cast<char*>(p) + 0x78, &name.s);
        sub_14008d190(At<void*>(fo, 0x18), &list.l);
    }
}

// 0x1406232c0
void TextBoxRenderComponent_OnScaleChanged(void* self, void* /*variant*/) {
    sub_140622a30(self, nullptr);
}

// 0x1406232d0
void TextBoxRenderComponent_OnFontChanged(void* self, void* /*variant*/) {
    sub_140622a30(self, nullptr);
}

// ---------------------------------------------------------------------------
// TextRenderComponent

// 0x1406200d0
void TextRenderComponent_OnTextChanged(void* self, void* /*variant*/) {
    void* font = GetFont(At<std::uint32_t*>(self, 0xd8));
    RawString* text = At<RawString*>(self, 0xc0);
    RectfRaw394 rt;
    sub_1405c79c0(font, &rt, text->p, text->n, *At<float*>(self, 0xc8));
    void* parent = At<void*>(self, 0x38);
    LocalStr394 key;
    SetShort(&key.s, "size2d", 6);
    VariantRaw394* v = sub_1405cfad0(static_cast<char*>(parent) + 0x78, &key.s);
    void* sig = v->sig_on_changed;
    v->type = 3;
    float* xy = reinterpret_cast<float*>(v->var);
    xy[0] = rt.right - rt.left;
    xy[1] = rt.bottom - rt.top;
    if (sig != nullptr)
        sub_140088ca0(At<void*>(sig, 8), v);
}

// 0x1406201c0
void TextRenderComponent_OnScaleChanged(void* self, void* /*variant*/) {
    sub_1406200d0(self, nullptr);
}

// 0x1406201d0
void TextRenderComponent_OnFontChanged(void* self, void* /*variant*/) {
    sub_1406200d0(self, nullptr);
}

// 0x140620210
void TextRenderComponent_OnRender(void* self, VariantListRaw394* vl) {
    if (0.0f >= *At<float*>(self, 0xb8))
        return;
    if (*At<std::uint32_t*>(self, 0xf8) == 0)
        return;
    float* pos = At<float*>(self, 0x98);
    const float* v = GetVector2(&vl->v[0]);
    float vx = v[0];
    float vy = pos[1] + v[1];
    if (-At<float*>(self, 0xa0)[1] > vy)
        return;
    if (vy > OrthoSizeY())
        return;
    float x = vx + pos[0];
    float y = vy;

    if (*At<float*>(self, 0xf0) != 0.0f) {
        float xy[2] = {x, y};
        sub_1405e3160();
        sub_1405c4eb0();
        float center[2] = {xy[0], xy[1]};
        sub_1405c48a0(*At<float*>(self, 0xf0), center);
        x = x - x;
        y = y - y;
    }

    float alpha = *At<float*>(self, 0xb8);
    if (*At<std::uint32_t*>(self, 0x100) != 0)
        alpha = alpha < 0.5f ? alpha : 0.5f;
    std::uint32_t color = sub_1405c4590(*At<std::uint32_t*>(self, 0xa8), *At<std::uint32_t*>(self, 0xb0), alpha);

    std::uint32_t style = *At<std::uint32_t*>(self, 0xe0);
    if (style == 0) {
        if (*At<std::uint32_t*>(self, 0x110) != 0) {
            void* font = GetFont(At<std::uint32_t*>(self, 0xd8));
            RawString* text = At<RawString*>(self, 0xc0);
            RectfRaw394 rt;
            sub_1405c79c0(font, &rt, text->p, text->n, *At<float*>(self, 0xc8));
            float r = x + rt.right;
            float l = rt.left + x;
            float t = rt.top + y;
            float b = rt.bottom + y;
            sub_1405e3160();
            sub_1405c51a0(*At<std::uint32_t*>(self, 0x110), l, t, r - l, b - t);
        }
        if (At<std::uint32_t*>(self, 0x108) != nullptr) {
            void* font = GetFont(At<std::uint32_t*>(self, 0xd8));
            std::uint32_t shadow = sub_1405c4700(*At<std::uint32_t*>(self, 0x108), alpha);
            sub_1405cbd50(font, 2.0f + x, y + 2.0f, At<RawString*>(self, 0xc0), *At<float*>(self, 0xc8),
                          shadow, nullptr, nullptr);
        }
        void* font = GetFont(At<std::uint32_t*>(self, 0xd8));
        sub_1405cae20(font, x, y, At<RawString*>(self, 0xc0), *At<float*>(self, 0xc8), color, nullptr,
                      nullptr);
    } else if (style == 1) {
        LocalStr394 s;
        s.s.buf[0] = 0;
        s.s.n = 0;
        RawString* text = At<RawString*>(self, 0xc0);
        if (text->n != 0) {
            std::uint32_t i = 0;
            for (;;) {
                sub_140ad0010(&s.s, 0, s.s.n, 1, static_cast<int>(static_cast<signed char>(text->p[i])));
                void* font = GetFont(At<std::uint32_t*>(self, 0xd8));
                RectfRaw394 rt;
                sub_1405c79c0(font, &rt, s.s.p, static_cast<std::uint32_t>(s.s.n), *At<float*>(self, 0xc8));
                float old_x = x;
                x = (rt.right - rt.left) + x;
                if (!(0.0f > x)) {
                    float wave = gb_sinf394(old_x / 35.0f) * *At<float*>(self, 0xe8);
                    void* f2 = GetFont(At<std::uint32_t*>(self, 0xd8));
                    sub_1405cae20(f2, old_x, wave + y, &s.s, *At<float*>(self, 0xc8), color, nullptr, nullptr);
                    if (x > static_cast<float>(ScreenSizeX()))
                        break;
                }
                text = At<RawString*>(self, 0xc0);
                ++i;
                if (!(static_cast<std::uint64_t>(i) < text->n))
                    break;
            }
        }
    }

    if (*At<float*>(self, 0xf0) != 0.0f) {
        sub_1405e3160();
        if (*GB_G(char*, 0x140d098c0) != 0) {
            char* base = GB_G(char*, 0x140d04970);
            std::int64_t idx = At<std::int32_t>(base, 0x100c);
            char* e = base + idx * 0x804;
            std::int32_t depth = At<std::int32_t>(e, 0x804);
            if (depth > 0)
                At<std::int32_t>(e, 0x804) = depth - 1;
        } else {
            glPopMatrix();
        }
    }
}

// ---------------------------------------------------------------------------
// boost::function managers for the bound member callbacks

// 0x140620810
void FunctorManager_TextRender_Variant(void* in, void* out, int op) {
    ManageBind(static_cast<FunctionBufferRaw394*>(in), static_cast<FunctionBufferRaw394*>(out), op,
               GB_GP(char, 0x140c920e0));
}

// 0x1406208a0
void FunctorManager_TextRender_VariantList(void* in, void* out, int op) {
    ManageBind(static_cast<FunctionBufferRaw394*>(in), static_cast<FunctionBufferRaw394*>(out), op,
               GB_GP(char, 0x140c920d0));
}

// 0x140620930
void FunctorManager_TextBoxRender_Variant(void* in, void* out, int op) {
    ManageBind(static_cast<FunctionBufferRaw394*>(in), static_cast<FunctionBufferRaw394*>(out), op,
               GB_GP(char, 0x140c92070));
}

// 0x1406209c0
void FunctorManager_TextBoxRender_VariantList(void* in, void* out, int op) {
    ManageBind(static_cast<FunctionBufferRaw394*>(in), static_cast<FunctionBufferRaw394*>(out), op,
               GB_GP(char, 0x140c92060));
}

// 0x140620c30
void Slot_Variant_Ctor(void* self, const FunctionBufferRaw394* bind) {
    SlotCtor(self, bind, reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c92050)), sub_1400ab140);
}

// 0x140620dc0
void Slot_VariantList_Ctor(void* self, const FunctionBufferRaw394* bind) {
    SlotCtor(self, bind, reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c92040)), sub_14010e220);
}

// ---------------------------------------------------------------------------
// InputTextRenderComponent

// 0x140620a50
void InputTextRenderComponent_DeletingDtor(void* self) {
    At<char*>(self, 0) = GB_G(char*, 0x140d07f30) + 0x10;
    if (At<void*>(self, 0x38) == *GB_G(void**, 0x140d09970)) {
        LocalStr394 key;
        SetShort(&key.s, "CloseKeyboard", 13);
        void* fo = sub_1405cff00(static_cast<char*>(self) + 0x40, &key.s);
        sub_14008d190(At<void*>(fo, 0x18), nullptr);
    } else if (*GB_G(char*, 0x140d099c0) != 0) {
        sub_140305160(GB_GP(const char, 0x140c91948));
    }
    DisposeInline(&At<RawString>(self, 0x150));
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x170);
}

// 0x140620b50
void InputTextRenderComponent_ActivateKeyboard(void* self, void* /*vlist*/) {
    if (At<void*>(self, 0x38) != *GB_G(void**, 0x140d09970))
        return;
    LocalStr394 key;
    std::uint64_t cap = 16;
    char* p = sub_140ad2550(&key.s, &cap, 0);
    key.s.p = p;
    key.s.cap = cap;
    std::memcpy(p, GB_GP(const char, 0x140c92180), 16);  // "ActivateKeyboard"
    key.s.p[cap] = 0;
    key.s.n = cap;
    void* fo = sub_1405cff00(static_cast<char*>(self) + 0x40, &key.s);
    sub_14008d190(At<void*>(fo, 0x18), nullptr);
}

// 0x140621850
void InputTextRenderComponent_OnRender(void* self, VariantListRaw394* vl) {
    if (0.0f >= *At<float*>(self, 0xc8))
        return;
    if (*At<std::uint32_t*>(self, 0x138) == 0)
        return;
    float* pos = At<float*>(self, 0x98);
    const float* v = GetVector2(&vl->v[0]);
    float vx = v[0];
    float y = v[1] + pos[1];
    if (-At<float*>(self, 0xa8)[1] > y)
        return;
    if (y > OrthoSizeY())
        return;
    float x = vx + pos[0];
    float alpha = *At<float*>(self, 0xc8);
    if (*At<std::uint32_t*>(self, 0x120) != 0)
        alpha = alpha < 0.5f ? alpha : 0.5f;
    std::uint32_t color = sub_1405c4590(*At<std::uint32_t*>(self, 0xb8), *At<std::uint32_t*>(self, 0xc0), alpha);

    RawString* to_draw = &At<RawString>(self, 0x150);
    if (*At<std::uint32_t*>(self, 0x108) == 0) {
        RawString* ph = At<RawString*>(self, 0xd8);
        if (ph->n != 0)
            to_draw = ph;
    }
    void* font = GetFont(At<std::uint32_t*>(self, 0xf0));
    float* off = At<float*>(self, 0xa0);
    float* sc = At<float*>(self, 0xe0);
    float scale_x = sc[0];
    float dy = off[1] * sc[1];
    float dx = off[0] * scale_x;
    sub_1405cae20(font, dx + x, dy + y, to_draw, scale_x, color, nullptr, nullptr);

    std::uint32_t border = sub_1405c4700(*At<std::uint32_t*>(self, 0x118), alpha);
    if (static_cast<std::uint8_t>(border) != 0) {
        float* size = At<float*>(self, 0xa8);
        float w = size[0];
        float h = size[1];
        sub_1405c51a0(border, x, y, w, 1.0f);
        sub_1405c51a0(border, x, (y + h) - 1.0f, w, 1.0f);
        float h2 = h - 2.0f;
        float y1 = 1.0f + y;
        sub_1405c51a0(border, x, y1, 1.0f, h2);
        sub_1405c51a0(border, (w + x) - 1.0f, y1, 1.0f, h2);
    }

    if (*At<std::uint32_t*>(self, 0x108) == 0)
        return;
    void* f2 = GetFont(At<std::uint32_t*>(self, 0xf0));
    float lh = static_cast<float>(static_cast<int>(At<std::int16_t>(f2, 0x12))) * *At<float*>(self, 0xe0);
    float* off2 = At<float*>(self, 0xa0);
    float top = y + off2[1];
    float left = (off2[0] + x) + At<float*>(self, 0xb0)[0];
    RectfRaw394 rc;
    rc.left = left;
    rc.top = top;
    rc.right = 2.0f + left;
    rc.bottom = lh + top;
    float pulse = sub_1405cd030(500);
    float a = ((1.0f + pulse) * 0.5f) * *At<float*>(self, 0xc8);
    std::uint32_t cc = sub_1405c4590(*At<std::uint32_t*>(self, 0x100), *At<std::uint32_t*>(self, 0xc0), a);
    if (static_cast<std::uint8_t>(cc) != 0)
        sub_1405c56b0(&rc, cc);
}

// 0x1406232e0
void InputTextRenderComponent_CloseKeyboard(void* self, void* /*vlist*/) {
    if (At<void*>(self, 0x38) != *GB_G(void**, 0x140d09970))
        return;
    TempVariant394 temp;
    VList394 list;
    BuildVList(temp, list, 7, self);
    LocalStr394 key;
    SetShort(&key.s, "CloseKeyboard", 13);
    void* fo = sub_1405cff00(static_cast<char*>(self) + 0x40, &key.s);
    sub_14008d190(At<void*>(fo, 0x18), &list.l);
}

// ---------------------------------------------------------------------------
// Variant and neighbouring helpers

// 0x140622750  Variant::~Variant()
void Variant_Dtor(VariantRaw394* self) {
    void* sig = self->sig_on_changed;
    if (sig != nullptr) {
        auto vdtor = GB_VCALL(void(void*), sig, 0x8);
        if (GB_RUNTIME_TO_VA(vdtor) == 0x14010ba20) {
            // inlined boost::signal<void(Variant*)>::~signal (deleting, size 0x18)
            At<char*>(sig, 0) = GB_G(char*, 0x140d08a90) + 0x10;
            SpCountedRaw394* pn = At<SpCountedRaw394*>(sig, 0x10);
            if (pn != nullptr)
                SpRelease(pn);
            sub_140af1ff0(sig, 0x18);
        } else {
            vdtor(sig);
        }
    }
    DisposeInline(&self->str);
}

// 0x140622840  destructor of the class with vtable 0x140c43478 (Variant at +8)
void Vt140c43478_Dtor(void* self) {
    At<char*>(self, 0) = GB_G(char*, 0x140d07fa0) + 0x10;
    void* head = static_cast<char*>(self) + 0xf0;
    for (void* node = At<void*>(self, 0xf0); node != head; node = At<void*>(node, 0)) {
        void* obj = At<void*>(node, 0x10);
        if (obj == nullptr)
            continue;
        auto vdtor = GB_VCALL(void(void*), obj, 0x8);
        if (GB_RUNTIME_TO_VA(vdtor) == 0x14061f720) {
            DisposeInline(&At<RawString>(obj, 0x10));
            sub_140af1ff0(obj, 0x30);
        } else {
            vdtor(obj);
        }
    }
    void* node = At<void*>(self, 0xf0);
    while (node != head) {
        void* cur = node;
        node = At<void*>(node, 0);
        sub_140af1ff0(cur, 0x18);
    }
    DisposeInline(&At<RawString>(self, 0xc0));
    DisposeInline(&At<RawString>(self, 0xa0));
    char* vt = GB_G(char*, 0x140d08a80);
    SpCountedRaw394* pn1 = At<SpCountedRaw394*>(self, 0x78);
    At<char*>(self, 0x68) = vt + 0x10;
    if (pn1 != nullptr)
        SpRelease(pn1);
    SpCountedRaw394* pn2 = At<SpCountedRaw394*>(self, 0x60);
    At<char*>(self, 0x50) = vt + 0x10;
    if (pn2 != nullptr)
        SpRelease(pn2);
    sub_140622750(reinterpret_cast<VariantRaw394*>(static_cast<char*>(self) + 8));
}

// 0x140622a00
void Vt140c43478_DeletingDtor(void* self) {
    sub_140622840(self);
    sub_140af1ff0(self, 0x108);
}

// 0x140622690  destructor of a struct with std::string at +0x10
void StringAt10_Dtor(void* self) {
    DisposeInline(&At<RawString>(self, 0x10));
}

// 0x1406226c0  audio object SetVolume(float)
void sub_1406226c0(void* self, float vol) {
    if (vol == At<float>(self, 0xb0))
        return;
    At<float>(self, 0xb0) = vol;
    if (At<std::uint8_t>(self, 0xac) != 0)
        return;
    if ((At<std::uint32_t>(self, 0xa8) & 0xfffffffdu) != 0)
        return;
    if (At<void*>(self, 0x90) == nullptr)
        return;
    void* mgr = sub_14030d300();
    auto fn = GB_VCALL(void(void*, void*, float), mgr, 0xa0);
    if (GB_RUNTIME_TO_VA(fn) == 0x14018f810)
        return;
    fn(mgr, At<void*>(self, 0x90), vol);
}

// 0x140621c50
std::int32_t sub_140621c50() {
    return 1;
}

// 0x140621c60  volume serial number of the first of C:\ .. G:\ that answers, as "%u"
RawString* sub_140621c60(RawString* result) {
    unsigned long serial;
    if (GetVolumeInformationA(GB_GP(const char, 0x140c919be), nullptr, 0, &serial, nullptr, nullptr, nullptr, 0) == 0 &&
        GetVolumeInformationA(GB_GP(const char, 0x140c919c2), nullptr, 0, &serial, nullptr, nullptr, nullptr, 0) == 0 &&
        GetVolumeInformationA(GB_GP(const char, 0x140c919c6), nullptr, 0, &serial, nullptr, nullptr, nullptr, 0) == 0 &&
        GetVolumeInformationA(GB_GP(const char, 0x140c919ca), nullptr, 0, &serial, nullptr, nullptr, nullptr, 0) == 0 &&
        GetVolumeInformationA(GB_GP(const char, 0x140c919ce), nullptr, 0, &serial, nullptr, nullptr, nullptr, 0) == 0) {
        char alloc;
        sub_140075c40(result, GB_GP(const char, 0x140c919d2), &alloc);
        return result;
    }
    char buf[136];
    sub_1409d5860(buf, GB_GP(const char, 0x140c919d3), serial);  // "%u"
    result->p = result->buf;
    std::uint64_t len = gb_strlen394(buf);
    char* p = result->buf;
    if (len > 15) {
        std::uint64_t cap = len;
        p = sub_140ad2550(result, &cap, 0);
        result->p = p;
        result->cap = cap;
        len = cap;
    }
    std::memcpy(p, buf, len);
    result->p[len] = 0;
    result->n = len;
    return result;
}

// 0x140621fe0  CreateDirectoryRecursively(string basePath, string path)
void CreateDirectoryRecursively(RawString* base, RawString* path) {
    {
        LocalStr394 slash;
        SetShort(&slash.s, "/", 1);
        LocalStr394 back;
        SetShort(&back.s, "\\", 1);
        std::uint64_t pos = sub_140a3ac60(path, back.s.p, 0, back.s.n);
        while (pos != ~0ull) {
            std::uint64_t size = path->n;
            if (size < pos)
                sub_140b99ad0(GB_GP(const char, 0x140c919f0), GB_GP(const char, 0x140c919d6), pos, size);
            std::uint64_t n1 = size - pos;
            if (n1 > 0)
                n1 = 1;
            sub_140acf670(path, pos, n1, slash.s.p, slash.s.n);
            pos = sub_140a3ac60(path, back.s.p, pos + 1, back.s.n);
        }
    }
    {
        LocalStr394 slash;
        SetShort(&slash.s, "/", 1);
        LocalStr394 back;
        SetShort(&back.s, "\\", 1);
        std::uint64_t pos = sub_140a3ac60(base, back.s.p, 0, back.s.n);
        while (pos != ~0ull) {
            std::uint64_t size = base->n;
            if (size < pos)
                sub_140b99ad0(GB_GP(const char, 0x140c919f0), GB_GP(const char, 0x140c919d6), pos, size);
            std::uint64_t n1 = size - pos;
            if (n1 > 0)
                n1 = 1;
            sub_140acf670(base, pos, n1, slash.s.p, slash.s.n);
            pos = sub_140a3ac60(base, back.s.p, pos + 1, back.s.n);
        }
    }
    VecStr394 parts;
    {
        LocalStr394 delim;
        SetShort(&delim.s, "/", 1);
        sub_1405c1300(&parts, path, &delim.s);
    }
    struct PartsGuard {
        VecStr394* v;
        bool armed = true;
        ~PartsGuard() {
            if (armed)
                sub_1400776c0(v);
        }
    } guard{&parts};

    std::uint64_t bn = base->n;
    if (bn != 0 && base->p[bn - 1] != '/') {
        if (bn == kMaxStr394)
            sub_140b99a30(GB_GP(const char, 0x140c91a27));  // "basic_string::append"
        sub_140ad2390(base, GB_GP(const char, 0x140c91a3c), 1);  // "/"
    }
    sub_140acf670(path, 0, path->n, GB_GP(const char, 0x140c919d2), 0);

    RawString* first = parts.begin;
    if (parts.end != first) {
        std::uint64_t count = static_cast<std::uint64_t>(parts.end - first);
        std::uint64_t i = 0;
        do {
            const char* part = first[i].p;
            std::uint64_t len = gb_strlen394(part);
            if (kMaxStr394 - path->n < len)
                sub_140b99a30(GB_GP(const char, 0x140c91a27));
            sub_140ad2390(path, part, len);
            {
                std::uint64_t base_len = base->n;
                std::uint64_t path_len = path->n;
                const char* base_p = base->p;
                const char* path_p = path->p;
                LocalStr394 full;
                full.s.buf[0] = 0;
                full.s.n = 0;
                sub_140ad2260(&full.s, base_len + path_len);
                if (kMaxStr394 - full.s.n < base_len)
                    sub_140b99a30(GB_GP(const char, 0x140c91a27));
                sub_140ad2390(&full.s, base_p, base_len);
                if (kMaxStr394 - full.s.n < path_len)
                    sub_140b99a30(GB_GP(const char, 0x140c91a27));
                sub_140ad2390(&full.s, path_p, path_len);
                if (full.s.n != 0) {
                    LocalStr394 abs;
                    abs.s.buf[0] = 0;
                    abs.s.n = 0;
                    unsigned long need = GetFullPathNameA(full.s.p, 0, nullptr, nullptr);
                    if (need != 0) {
                        char* buf = static_cast<char*>(sub_140af2000(static_cast<std::uint32_t>(need + 1)));
                        char* file_part = nullptr;
                        if (GetFullPathNameA(full.s.p, need, buf, &file_part) != 0) {
                            std::uint64_t blen = gb_strlen394(buf);
                            sub_140acf670(&abs.s, 0, abs.s.n, buf, blen);
                            sub_140af1fd0(buf);
                            CreateDirectoryA(abs.s.p, nullptr);
                        } else {
                            sub_140af1fd0(buf);
                        }
                    }
                }
            }
            if (path->n == kMaxStr394)
                sub_140b99a30(GB_GP(const char, 0x140c91a27));
            sub_140ad2390(path, GB_GP(const char, 0x140c91a3c), 1);
            i = static_cast<std::uint32_t>(i + 1);
        } while (i < count);
    }

    // ~vector<string>() (inlined)
    guard.armed = false;
    for (RawString* e = parts.begin; e != parts.end; ++e)
        DisposeInline(e);
    if (parts.begin != nullptr)
        sub_140af1ff0(parts.begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(parts.cap) -
                                                              reinterpret_cast<char*>(parts.begin)));
}

}  // namespace proton

GB_HOOK(0x14061ff10, proton::TextBoxRenderComponent_DeletingDtor)
GB_HOOK(0x1406200d0, proton::TextRenderComponent_OnTextChanged)
GB_HOOK(0x1406201c0, proton::TextRenderComponent_OnScaleChanged)
GB_HOOK(0x1406201d0, proton::TextRenderComponent_OnFontChanged)
GB_HOOK(0x140620210, proton::TextRenderComponent_OnRender)
GB_HOOK(0x140620810, proton::FunctorManager_TextRender_Variant)
GB_HOOK(0x1406208a0, proton::FunctorManager_TextRender_VariantList)
GB_HOOK(0x140620930, proton::FunctorManager_TextBoxRender_Variant)
GB_HOOK(0x1406209c0, proton::FunctorManager_TextBoxRender_VariantList)
GB_HOOK(0x140620a50, proton::InputTextRenderComponent_DeletingDtor)
GB_HOOK(0x140620b50, proton::InputTextRenderComponent_ActivateKeyboard)
GB_HOOK(0x140620c30, proton::Slot_Variant_Ctor)
GB_HOOK(0x140620dc0, proton::Slot_VariantList_Ctor)
GB_HOOK(0x140620f50, proton::TextBoxRenderComponent_DrawTextType)
GB_HOOK(0x140621850, proton::InputTextRenderComponent_OnRender)
GB_HOOK(0x140621c50, proton::sub_140621c50)
GB_HOOK(0x140621c60, proton::sub_140621c60)
GB_HOOK(0x140621fe0, proton::CreateDirectoryRecursively)
GB_HOOK(0x140622690, proton::StringAt10_Dtor)
GB_HOOK(0x1406226c0, proton::sub_1406226c0)
GB_HOOK(0x140622750, proton::Variant_Dtor)
GB_HOOK(0x140622840, proton::Vt140c43478_Dtor)
GB_HOOK(0x140622a00, proton::Vt140c43478_DeletingDtor)
GB_HOOK(0x140622a30, proton::TextBoxRenderComponent_OnTextChanged)
GB_HOOK(0x1406232c0, proton::TextBoxRenderComponent_OnScaleChanged)
GB_HOOK(0x1406232d0, proton::TextBoxRenderComponent_OnFontChanged)
GB_HOOK(0x1406232e0, proton::InputTextRenderComponent_CloseKeyboard)
