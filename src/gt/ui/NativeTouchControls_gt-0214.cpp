// Batch gt-0214 (work/batches.json index 213): gt-app functions
// 0x1402e6380 .. 0x1402efbe0 - NativeTouchControls (on-screen touch arrows /
// jump / punch buttons), the Proton EmitVirtualKeyComponentAdvanced component
// those buttons use (upstream shared/Entity/EmitVirtualKeyComponentAdvanced.cpp,
// whose OnAdd/OnOverStart/OnOverEnd/OnDisabledChanged the binary matches) and
// the boost::function / boost::signals2 helpers instantiated for them, plus
// the offline self-test lambdas of NativeTouchControls::Verify*.
//
// Translated from the original disassembly (out/cache/text.dis) with the
// ida-full Hex-Rays output as a guide.  Out-of-line libstdc++ / boost helpers
// bind to the ORIGINAL instances; inlined ~Variant loops are expressed as
// calls of the original out-of-line Variant::~Variant (0x140622750), which
// performs the same work.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;
using gt::inventory::Vec2f;

extern "C" {
// ---- runtime ------------------------------------------------------------------
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
bool sub_140a847f0(const void* a, const void* b);                // type_info::operator==
[[noreturn]] void sub_140b99a30(const char* what);               // std::__throw_length_error
void sub_140acf650(CxxString* s);                                // string::_M_dispose
char* sub_140ad2550(CxxString* s, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create
CxxString* sub_140ad2390(CxxString* s, const char* p, std::uint64_t n);       // _M_append
void sub_140ad2440(CxxString* dst, const CxxString* src);        // _M_assign
void sub_1400883a0(CxxString* s, const char* p, std::uint64_t n);  // _M_construct(p, p + n)
std::uint64_t sub_1409d5840(char* buf, std::uint64_t n, const char* fmt, ...);  // snprintf
void sub_140ae6730(void* node, void* list);                      // _List_node_base::_M_hook
void* sub_140aec890(void* node, void* header);                   // _Rb_tree_rebalance_for_erase
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);

// ---- boost ---------------------------------------------------------------------
void sub_140001a90(void* count);                                 // sp_counted_base::release
void sub_1400014a0(void* count);                                 // sp_counted_base::destroy (default)
void sub_140001bd0(void* lock);                                  // ~garbage_collecting_lock<connection_body_base>
void sub_140b6df20(void* buf);                                   // ~auto_buffer<shared_ptr<void>,10>
void sub_140078310(void* slot);                                  // slot_base tracked-object vector dtor
void** sub_1402ef6a0(void** out, void* impl, const std::int32_t* group, void* slot);  // (this batch)
void sub_140001ae0(void* count);                                 // sp_counted_base::weak_release
void sub_140088b80(void* lock);                                  // ~garbage_collecting_lock<mutex>
void sub_1400888e0(void* body, void* lock);                      // connection_body::dec_slot_refcount
void* sub_1400b1920(void* gl, void* key, void** it);             // grouped_list::erase
void sub_1400b1ea0(void* out, void* other, void* conns);         // make_shared<invocation_state>
void sub_14010e3d0(void* out, void* slot, void* mutex);          // create_new_connection
void sub_14010e610(void* group_map, void* key_iter);             // std::map<group_key, iter>::insert
void sub_1400ab140(void* src_fn, void* dst_fn);                  // boost::function<void(VariantList*)> assign
void sub_14010e220(void* src_fn, void* dst_fn);                  // boost::function<void(Variant*)> assign
void sub_140001b10(void* slot, void* tracked);                   // slot::track(shared_ptr)
void sub_140097750(void* conn_out, void* impl, std::int32_t* group, void* slot);  // signal<void(VariantList*)>::connect
void sub_1400040b0(void* slot);                                  // ~slot<void(VariantList*)>
void sub_1400f9330(void* slot);                                  // ~slot<void(Variant*)>

// ---- Proton / game ---------------------------------------------------------------
char* sub_140008d50();                                           // GetApp()
void sub_140305160(const char* fmt, ...);                        // LogMsg
void sub_1405c0d60(const char* fmt, ...);                        // LogError
void sub_140088ca0(void* sig, void* variant);                    // Variant onChanged signal
void sub_14008d190(void* sig, void* vlist);                      // signal<void(VariantList*)>::operator()
void sub_140622750(void* variant);                               // Variant::~Variant
void* sub_140623680(void* variant);                              // Variant::GetSigOnChanged
void* sub_1405cf700(void* vardb, CxxString* name, void* def);    // VariantDB::GetVarWithDefault
void* sub_1405cfad0(void* vardb, CxxString* name);               // VariantDB::GetVar
void* sub_1405cff00(void* vardb, CxxString* name);               // VariantDB::GetFunction
void sub_140627f00(void* variant, void* v);                      // Variant::Set(...)
void sub_1405eb320(void* comp);                                  // EntityComponent::EntityComponent
void sub_1405ed160(void* comp);                                  // EntityComponent::~EntityComponent
void sub_1405ea620(void* entity, CxxString* name);               // Entity::Entity(string)
void sub_1405f0550(void* obj);                                   // dtor of the 0xf8-byte object
void* sub_1405e92c0(void* entity, void* comp);                   // Entity::AddComponent
void* sub_1405e9a20(void* parent, void* child);                  // Entity::AddEntity
void* sub_1405ea100(void* entity, void* out_vec, CxxString* name);  // collect entities by name
void* sub_1405f0c40(void* parent, const char* name, std::uint64_t name_len, CxxString* file,
                    float x, float y, std::int32_t flag);        // CreateOverlayButtonEntity
void sub_140616160(void* comp);                                  // ctor (0x108-byte component)
void sub_1406160c0(void* comp);                                  // ctor (0xd8-byte component)
Vec2f* sub_1405fa930(Vec2f* out, void* entity);                  // GetSize2DEntity
Vec2f* sub_1405faaa0(Vec2f* out, void* entity);                  // GetPos2DEntity
Vec2f* sub_1405fac10(Vec2f* out, void* entity);                  // GetScale2DEntity
std::uint64_t sub_1405fab70(void* entity, Vec2f* v);             // SetPos2DEntity
void sub_1405face0(void* entity, Vec2f* v);                      // SetScale2DEntity
std::uint32_t sub_1405f3040(void* entity);                       // GetAlignment2DEntity
Vec2f* sub_1405c0e40(Vec2f* out, Vec2f* size, std::uint32_t alignment);  // GetAlignmentOffset
void sub_1405f2e60(void* entity, std::uint32_t alignment);       // SetAlignmentEntity
void sub_1405f2fa0(void* entity);
void sub_1405f5c50(void* entity, Vec2f* size, std::int32_t a, std::int32_t b);  // SetSize2DEntity
void sub_1405f4700(void* entity, void* rect);                    // SetTouchPaddingEntity
void sub_1402e5300(void* entity, std::uint32_t keycode);         // attach EmitVirtualKey(keycode)
void* sub_1402e5470(void* self, const char* name);               // NativeTouchControls::GetControl
void sub_1402e5640(void* self);
void sub_1402ec640(void* self);                                  // (this batch)
void sub_1402e62b0(void* p, void* vlist);
std::int32_t sub_1405bf190();
std::uint64_t sub_1405ee5e0(void* entity, std::int32_t a, std::int32_t b, float f, std::int32_t c);
}

namespace gt::ui {

namespace {

template <class T>
inline T& At(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// layout: Proton Variant (0x48 bytes).
struct ProtonVariant {
    std::int32_t type;           // +0x00
    std::uint8_t unknown_04[4];
    void* pvoid;                 // +0x08
    std::uint8_t var[16];        // +0x10
    CxxString str;               // +0x20
    void* sig;                   // +0x40 (boost::signal<void(Variant*)>*)
};
static_assert(offsetof(ProtonVariant, pvoid) == 0x08);
static_assert(offsetof(ProtonVariant, var) == 0x10);
static_assert(offsetof(ProtonVariant, str) == 0x20);
static_assert(offsetof(ProtonVariant, sig) == 0x40);
static_assert(sizeof(ProtonVariant) == 0x48);

inline void VariantInit(ProtonVariant* v) {
    v->type = 0;
    v->str.ptr = v->str.buf;
    v->str.length = 0;
    v->str.buf[0] = 0;
    v->sig = nullptr;
}

inline void VariantChanged(ProtonVariant* v) {
    if (v->sig != nullptr) sub_140088ca0(At<void*>(v->sig, 8), v);
}

// Variant::GetUINT32() (inlined): type 0 -> becomes UINT32 0.
inline std::uint32_t VariantGetU32(ProtonVariant* v) {
    if (v->type == 0) {
        v->type = 5;
        At<std::uint32_t>(v->var, 0) = 0;
        VariantChanged(v);
    }
    return At<std::uint32_t>(v->var, 0);
}

// Variant::operator=(const Variant&) as inlined into VariantList ctors.
inline void VariantAssign(ProtonVariant* dst, const ProtonVariant* src) {
    dst->type = src->type;
    dst->pvoid = src->pvoid;
    std::memcpy(dst->var, src->var, 16);
    sub_140ad2440(&dst->str, &src->str);
    VariantChanged(dst);
}

// VariantList: 8 Variants (0x240 bytes).
struct VariantList8 {
    ProtonVariant v[8];
};
static_assert(sizeof(VariantList8) == 0x240);

inline void VariantListInit(VariantList8* l) {
    for (int i = 0; i < 8; ++i) VariantInit(&l->v[i]);
}
inline void VariantListDestroy(VariantList8* l) {
    for (int i = 7; i >= 0; --i) sub_140622750(&l->v[i]);
}
struct VariantListGuard {
    VariantList8* l;
    ~VariantListGuard() { VariantListDestroy(l); }
};
struct VariantGuard {
    ProtonVariant* v;
    ~VariantGuard() { sub_140622750(v); }
};

// std::string temporary with landing pad.
struct StrGuard {
    CxxString* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};
inline void StrDispose(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}
// Inline std::string(const char*, n) of the original (_M_create when > 15).
inline void StrConstruct(CxxString* s, const char* p, std::uint64_t n) {
    s->ptr = s->buf;
    std::uint64_t len = n;
    if (n > 0xf) {
        s->ptr = sub_140ad2550(s, &len, 0);
        s->capacity = len;
        std::memcpy(s->ptr, p, n);
    } else if (n == 1) {
        s->buf[0] = p[0];
    } else if (n != 0) {
        std::memcpy(s->buf, p, n);
    }
    s->ptr[len] = 0;
    s->length = len;
}
// Short literal (< 16 bytes) placed directly into the local buffer.
inline void StrLiteral(CxxString* s, const char* lit, std::uint64_t n) {
    s->ptr = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->length = n;
}

// Inlined boost::detail::sp_counted_base::release() with the devirtualised
// destroy() check (default destroy -> deleting destructor).
inline void ReleaseInline(void* c) {
    if (__atomic_sub_fetch(&At<std::int32_t>(c, 0x8), 1, __ATOMIC_SEQ_CST) != 0) return;
    GB_VCALL(void(void*), c, 0x10)(c);  // dispose()
    if (__atomic_sub_fetch(&At<std::int32_t>(c, 0xc), 1, __ATOMIC_SEQ_CST) != 0) return;
    auto destroy = GB_VCALL(void(void*), c, 0x18);
    if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0)) {
        GB_VCALL(void(void*), c, 0x8)(c);
    } else {
        destroy(c);
    }
}
// Inlined weak_release().
inline void WeakReleaseInline(void* c) {
    if (__atomic_sub_fetch(&At<std::int32_t>(c, 0xc), 1, __ATOMIC_SEQ_CST) != 0) return;
    auto destroy = GB_VCALL(void(void*), c, 0x18);
    if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0)) {
        GB_VCALL(void(void*), c, 0x8)(c);
    } else {
        destroy(c);
    }
}

// boost::signals2::detail::garbage_collecting_lock (0xC0 bytes).
struct GcLock {
    std::uint8_t storage[0xa0];  // +0x00 auto_buffer<shared_ptr<void>, 10>
    std::uint64_t capacity;      // +0xa0
    void* buffer;                // +0xa8
    std::uint64_t size;          // +0xb0
    void* mutex;                 // +0xb8
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, mutex) == 0xb8);
static_assert(sizeof(GcLock) == 0xc0);

inline void GcLockInit(GcLock* l, void* m) {
    l->capacity = 10;
    l->buffer = l->storage;
    l->size = 0;
    l->mutex = m;
}

// The 40-byte record table at App+0x9b8 (12 entries).
inline char* InputRecord(std::uint64_t index) {
    return At<char*>(sub_140008d50(), 0x9b8) + index * 40;
}

inline std::int32_t ScreenW() { return *GB_G(std::int32_t*, 0x140d099a0); }
inline std::int32_t ScreenH() { return *GB_G(std::int32_t*, 0x140d099b0); }

inline const void* TI(std::uint64_t va) { return GB_GP(const void, va); }

}  // namespace

// ===========================================================================
// 0x1402e7550: reset of a touch-controls state block: deletes the owned
// 0xf8-byte object at +0 (destructor 0x1405f0550), then +0x50 = 0,
// +0x8c = 1.0f, +0x98 = 100.  Returns self.
void* TouchState_Reset(void** self) {
    void* obj = self[0];
    self[0] = nullptr;
    if (obj != nullptr) {
        sub_1405f0550(obj);
        sub_140af1ff0(obj, 0xf8);
    }
    At<std::uint32_t>(self, 0x50) = 0;
    At<std::uint32_t>(self, 0x8c) = 0x3f800000u;
    At<std::uint32_t>(self, 0x98) = 100;
    return self;
}


}  // namespace gt::ui

GB_HOOK(0x1402e7550, gt::ui::TouchState_Reset)

namespace gt::ui {

namespace {
// Inline move construction from a std::string&& returned by _M_append.
inline void StrMoveFrom(CxxString* dst, CxxString* src) {
    dst->ptr = dst->buf;
    if (src->ptr != src->buf) {
        dst->ptr = src->ptr;
        dst->capacity = src->capacity;
    } else {
        std::uint32_t n = static_cast<std::uint32_t>(src->length + 1) & 0x3F;
        for (std::uint32_t i = 0; i < n; ++i) dst->buf[i] = src->buf[i];
    }
    dst->length = src->length;
    src->ptr = src->buf;
    src->buf[0] = 0;
    src->length = 0;
}

struct DeleteOnUnwind {
    void* p;
    std::uint64_t size;
    bool armed = true;
    ~DeleteOnUnwind() {
        if (armed) sub_140af1ff0(p, size);
    }
};
}  // namespace

// ---------------------------------------------------------------------------
// 0x1402ea500: NativeTouchControls::Init lambda - create one overlay button
// "interface/large/<file>" under the TouchControlsBG entity.
// closure = { Entity** bg, NativeTouchControls* self }.
void* NativeTouchControls_MakeButton(void** closure, const char* name, const char* file, float x,
                                     std::uint8_t big) {
    float h = At<float>(closure[1], 0x44);

    CxxString path;
    path.ptr = path.buf;
    std::uint64_t cap = 0x10;
    path.ptr = sub_140ad2550(&path, &cap, 0);
    path.capacity = cap;
    std::memcpy(path.ptr, GB_GP(const char, 0x140c1d5e0), 16);  // "interface/large/"
    std::uint64_t plen = cap;
    path.ptr[plen] = 0;
    path.length = plen;

    CxxString text;
    void* entity;
    {
        StrGuard gp{&path};
        std::uint64_t n = std::strlen(file);
        if (0x7ffffffffffffffeull - plen < n) sub_140b99a30(GB_GP(const char, 0x140c1c9bc));
        CxxString* r = sub_140ad2390(&path, file, n);
        StrMoveFrom(&text, r);
        StrGuard gt{&text};

        CxxString nm;
        StrConstruct(&nm, name, std::strlen(name));
        StrGuard gn{&nm};
        entity = sub_1405f0c40(*static_cast<void**>(closure[0]), nm.ptr, nm.length, &text, x, -h, 1);
        gn.armed = false;
        StrDispose(&nm);
        gt.armed = false;
        StrDispose(&text);
        gp.armed = false;
        StrDispose(&path);
    }

    void* comp;
    if (big != 0) {
        comp = sub_140af2030(0x108);
        DeleteOnUnwind d{comp, 0x108};
        sub_140616160(comp);
        d.armed = false;
    } else {
        comp = sub_140af2030(0xd8);
        DeleteOnUnwind d{comp, 0xd8};
        sub_1406160c0(comp);
        d.armed = false;
    }
    sub_1405e92c0(entity, comp);
    return entity;
}

}  // namespace gt::ui

GB_HOOK(0x1402ea500, gt::ui::NativeTouchControls_MakeButton)

namespace gt::ui {

// ---------------------------------------------------------------------------
// 0x1402ea860: NativeTouchControls::Init(Entity* parent) - creates the
// TouchControlsBG entity, the arrow / jump / punch buttons and records their
// scales and sizes in the control object.
std::uint64_t NativeTouchControls_Init(char* self, char* parent) {
    {
        Vec2f pos;
        sub_1405faaa0(&pos, parent);
        char buf[0x80];
        sub_1409d5840(buf, 0x80, GB_GP(const char, 0x140c1c9d1), static_cast<double>(pos.x),
                      static_cast<double>(pos.y));  // "%.2f, %.2f"
        CxxString s;
        StrConstruct(&s, buf, std::strlen(buf));
        StrGuard g{&s};
        sub_140305160(GB_GP(const char, 0x140c1c9dc), s.ptr);  // "Parentpos is %s"
        g.armed = false;
        StrDispose(&s);
    }
    Vec2f zero{0.0f, 0.0f};
    sub_1405fab70(parent, &zero);

    void* bg = sub_140af2030(0xf8);
    {
        CxxString nm;
        StrLiteral(&nm, "TouchControlsBG", 15);
        StrGuard g{&nm};
        {
            DeleteOnUnwind d{bg, 0xf8};
            sub_1405ea620(bg, &nm);
            d.armed = false;
        }
        At<void*>(bg, 0xd0) = parent;
        void* node = sub_140af2030(0x18);
        At<void*>(node, 0x10) = bg;
        sub_140ae6730(node, parent + 0x48);
        At<std::uint64_t>(parent, 0x58) += 1;
        g.armed = false;
        StrDispose(&nm);
    }

    std::int32_t* screen_w = GB_G(std::int32_t*, 0x140d099a0);
    char* gui = At<char*>(self, 8);
    float x8 = static_cast<float>(
        static_cast<std::int32_t>(static_cast<float>(*screen_w) * 30.0f * 0.0009765625f));
    void* bg_ref = bg;
    void* closure[2] = {&bg_ref, self};
    At<float>(self, 0x40) = (At<float>(gui, 0x2e8) - x8) * 0.5f - x8;

    Vec2f v;
    void* left = NativeTouchControls_MakeButton(closure, "TouchLeft", "left_arrow.rttex", x8, 1);
    sub_1405f2e60(left, 0);
    v = {At<float>(self, 0x40), 500.0f};
    sub_1405f5c50(left, &v, 1, 1);
    sub_1402e5300(left, 500006);
    sub_1405fa930(&v, left);

    void* right = NativeTouchControls_MakeButton(closure, "TouchRight", "right_arrow.rttex",
                                                 At<float>(gui, 0x2e8) - x8, 1);
    sub_1405f2e60(right, 3);
    v = {At<float>(self, 0x40), 500.0f};
    sub_1405f5c50(right, &v, 1, 1);
    sub_1402e5300(right, 500007);

    void* wide = NativeTouchControls_MakeButton(closure, "JumpWideButton", "jump_wide_icon.rttex",
                                                At<float>(gui, 0x2e8) * 0.5f, 0);
    {
        float f = At<float>(self, 0x40);
        v = {f + f, 500.0f};
    }
    sub_1405f5c50(wide, &v, 1, 1);
    sub_1405fac10(&v, wide);
    sub_1405face0(wide, &v);
    sub_1405f2e60(wide, 2);
    sub_1402e5300(wide, 500056);
    float rect[4];
    {
        float f = At<float>(self, 0x40);
        rect[3] = 0.0f;
        float a = f / 3.5f;
        float b = f / 5.0f;
        rect[0] = a;
        rect[1] = b;
        rect[2] = a;
    }
    sub_1405f4700(wide, rect);

    std::int32_t w = *screen_w;
    float x10 = At<float>(gui, 0x2e8) + At<float>(gui, 0x2e0);
    float x0 = static_cast<float>(w) - x10;
    if (w > 1600) x0 = x0 * 0.7f;
    float x6 = x0 * 0.5f;
    float q = x0 * 0.25f;
    x10 = x10 + x6;
    x6 = x6 * 0.8f;

    void* jump = NativeTouchControls_MakeButton(closure, "JumpButton", "jump_icon.rttex", x10 - q, 1);
    v = {x6, 500.0f};
    sub_1405f5c50(jump, &v, 1, 1);
    sub_1405f2fa0(jump);
    sub_1402e5300(jump, 500056);
    float half = 0.5f * x6;
    float quarter = 0.25f * x6;
    rect[0] = 0.0f;
    rect[2] = 0.0f;
    rect[3] = half;
    rect[1] = quarter;
    sub_1405f4700(jump, rect);

    void* punch = NativeTouchControls_MakeButton(closure, "PunchButton", "punch_icon.rttex", q + x10, 1);
    v = {x6, 500.0f};
    sub_1405f5c50(punch, &v, 1, 1);
    sub_1405f2fa0(punch);
    sub_1402e5300(punch, 500014);
    rect[0] = 0.0f;
    rect[2] = 0.0f;
    rect[1] = quarter;
    rect[3] = half;
    sub_1405f4700(punch, rect);

    Vec2f sc[5];
    sub_1405fac10(&sc[0], left);
    sub_1405fac10(&sc[1], right);
    sub_1405fac10(&sc[2], wide);
    sub_1405fac10(&sc[3], jump);
    sub_1405fac10(&sc[4], punch);
    std::memcpy(self + 0x74, &sc[4], 8);
    std::memcpy(self + 0x54, &sc[0], 16);
    std::memcpy(self + 0x64, &sc[2], 16);

    Vec2f a;
    Vec2f b;
    sub_1405fa930(&a, right);
    sub_1405fa930(&b, left);
    At<float>(self, 0x7c) = (a.y > b.y) ? a.y : b.y;  // maxss a.y, b.y
    sub_1405fa930(&b, jump);
    At<float>(self, 0x80) = b.y;
    sub_1405fa930(&b, punch);
    At<float>(self, 0x90) = x8;
    At<float>(self, 0x84) = b.y;
    At<float>(self, 0x88) = x6;
    At<float>(self, 0x94) = At<float>(gui, 0x2e8);

    sub_1405e9a20(parent, bg_ref);
    sub_1402e5640(self);
    if (At<void*>(self, 0x28) != nullptr) At<void (*)(void*)>(self, 0x30)(self + 0x18);
    if (sub_1402e5470(self, "TouchControlsBG") != nullptr) sub_1402ec640(self);
    std::int32_t r = sub_1405bf190();
    return sub_1405ee5e0(bg_ref, 500, 50, 0.5f, r);
}

// ---------------------------------------------------------------------------
// 0x1402eb180: lambda: if (*a) ++*b.
void CountIfSetLambda(std::uint32_t** closure) {
    if (*closure[0] != 0) ++*closure[1];
}

// 0x1402eb1a0: std::function _M_manager of a locally stored 16-byte functor
// (NativeTouchControls::VerifyFixtures()::lambda()#1).
std::uint64_t VerifyFixturesLambdaManager(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c1e3f0);  // typeid(lambda)
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 16);
    }
    return 0;
}

// 0x1402eb1e0 / 0x1402eb200: boost::function invokers of
// bind(&EmitVirtualKeyComponentAdvanced::f, this, _1) (Itanium member pointer).
void BindInvoke_EmitVirtualKey_VariantList(char* buf, void* a0) {
    std::uintptr_t fn = At<std::uintptr_t>(buf, 0);
    char* obj = At<char*>(buf, 0x10) + At<std::int64_t>(buf, 8);
    if (fn & 1) fn = At<std::uintptr_t>(At<char*>(obj, 0), fn - 1);
    reinterpret_cast<void (*)(void*, void*)>(fn)(obj, a0);
}
void BindInvoke_EmitVirtualKey_Variant(char* buf, void* a0) {
    std::uintptr_t fn = At<std::uintptr_t>(buf, 0);
    char* obj = At<char*>(buf, 0x10) + At<std::int64_t>(buf, 8);
    if (fn & 1) fn = At<std::uintptr_t>(At<char*>(obj, 0), fn - 1);
    reinterpret_cast<void (*)(void*, void*)>(fn)(obj, a0);
}

// 0x1402eb220: EmitVirtualKeyComponentAdvanced::OnDisabledChanged(Variant*)
// (upstream: if (pDataObject->GetUINT32() == 1) {}).
void EmitVirtualKeyComponentAdvanced_OnDisabledChanged(void* self, ProtonVariant* v) {
    (void)self;
    if (v->type == 0) {
        v->type = 5;
        At<std::uint32_t>(v->var, 0) = 0;
        VariantChanged(v);
    }
}

// 0x1402eb250: ~vector<{std::string, int}> (40-byte elements).
void StringIntVector_Destroy(char** vec) {
    char* end = vec[1];
    char* p = vec[0];
    if (end != p) {
        do {
            StrDispose(reinterpret_cast<CxxString*>(p));
            p += 0x28;
        } while (end != p);
        p = vec[0];
    }
    if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(vec[2] - p));
}

}  // namespace gt::ui

GB_HOOK(0x1402ea860, gt::ui::NativeTouchControls_Init)
GB_HOOK(0x1402eb180, gt::ui::CountIfSetLambda)
GB_HOOK(0x1402eb1a0, gt::ui::VerifyFixturesLambdaManager)
GB_HOOK(0x1402eb1e0, gt::ui::BindInvoke_EmitVirtualKey_VariantList)
GB_HOOK(0x1402eb200, gt::ui::BindInvoke_EmitVirtualKey_Variant)
GB_HOOK(0x1402eb220, gt::ui::EmitVirtualKeyComponentAdvanced_OnDisabledChanged)
GB_HOOK(0x1402eb250, gt::ui::StringIntVector_Destroy)

namespace gt::ui {

namespace {
// std::vector<std::pair<uint32,uint32>>::push_back (inlined, with
// _M_realloc_append).
struct VecU32Pair {
    std::uint32_t* begin;
    std::uint32_t* end;
    std::uint32_t* cap;
};
static_assert(sizeof(VecU32Pair) == 0x18);

inline void PushPairU32(VecU32Pair* v, std::uint32_t a, std::uint32_t b) {
    std::uint32_t* e = v->end;
    if (e != v->cap) {
        e[0] = a;
        e[1] = b;
        v->end = e + 2;
        return;
    }
    char* old = reinterpret_cast<char*>(v->begin);
    std::int64_t off = reinterpret_cast<char*>(e) - old;
    std::uint64_t n = static_cast<std::uint64_t>(off >> 3);
    if (n == 0x0fffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140c1d620));  // "vector::_M_realloc_append"
    std::uint64_t grow = (n != 0) ? n : 1;
    std::uint64_t ncap = n + grow;
    if (ncap > 0x0fffffffffffffffull) ncap = 0x0fffffffffffffffull;
    std::uint64_t bytes = ncap * 8;
    char* mem = static_cast<char*>(sub_140af2030(bytes));
    At<std::uint32_t>(mem, off) = a;
    At<std::uint32_t>(mem, off + 4) = b;
    if (off != 0) std::memcpy(mem, old, static_cast<std::uint64_t>(off));
    char* ne = mem + off + 8;
    if (old != nullptr) sub_140af1ff0(old, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) - old));
    v->end = reinterpret_cast<std::uint32_t*>(ne);
    v->begin = reinterpret_cast<std::uint32_t*>(mem);
    v->cap = reinterpret_cast<std::uint32_t*>(mem + bytes);
}

// boost functor_manager<F>::manage, F stored in place (8 bytes).
inline void ManageInPlace8(void* const* in, void** out, std::uint32_t op, const void* ti) {
    if (op == 4) {
        out[0] = const_cast<void*>(ti);
        At<std::uint16_t>(out, 8) = 0;
        return;
    }
    if (op <= 1) {
        out[0] = in[0];
        return;
    }
    if (op == 2) return;
    if (op != 3) {
        out[0] = const_cast<void*>(ti);
        At<std::uint16_t>(out, 8) = 0;
        return;
    }
    bool eq = sub_140a847f0(out[0], ti);
    out[0] = eq ? const_cast<void**>(in) : nullptr;
}

// boost functor_manager<F>::manage, F stored in place (24 bytes).
inline void ManageInPlace24(void* const* in, void** out, std::uint32_t op, const void* ti) {
    if (op == 4) {
        out[0] = const_cast<void*>(ti);
        At<std::uint16_t>(out, 8) = 0;
        return;
    }
    if (op <= 1) {
        std::memcpy(out, in, 16);
        out[2] = in[2];
        return;
    }
    if (op == 2) return;
    if (op != 3) {
        out[0] = const_cast<void*>(ti);
        At<std::uint16_t>(out, 8) = 0;
        return;
    }
    bool eq = sub_140a847f0(out[0], ti);
    out[0] = eq ? const_cast<void**>(in) : nullptr;
}
}  // namespace

// ---------------------------------------------------------------------------
// 0x1402eb2c0 / 0x1402eb490: lambda(VariantList*) of the touch self-test:
// records {Get(0).GetUINT32(), Get(1).GetUINT32()} into a captured vector.
void RecordPairLambdaA(VecU32Pair** closure, ProtonVariant* vl) {
    VecU32Pair* v = closure[0];
    std::uint32_t a = VariantGetU32(&vl[0]);
    std::uint32_t b = VariantGetU32(&vl[1]);
    PushPairU32(v, a, b);
}
void RecordPairLambdaB(VecU32Pair** closure, ProtonVariant* vl) {
    VecU32Pair* v = closure[0];
    std::uint32_t a = VariantGetU32(&vl[0]);
    std::uint32_t b = VariantGetU32(&vl[1]);
    PushPairU32(v, a, b);
}

// 0x1402eb660: centre of the named control in screen space:
// pos - alignment offset + size * 0.5.
Vec2f* NativeTouchControls_GetControlCenter(Vec2f* out, void* self, const char* name) {
    void* e = sub_1402e5470(self, name);
    Vec2f size;
    sub_1405fa930(&size, e);
    float hx = size.x * 0.5f;
    float hy = size.y * 0.5f;
    std::uint32_t align = sub_1405f3040(e);
    Vec2f off;
    sub_1405c0e40(&off, &size, align);
    Vec2f pos;
    sub_1405faaa0(&pos, e);
    out->x = (pos.x - off.x) + hx;
    out->y = (pos.y - off.y) + hy;
    return out;
}

// 0x1402eb6f0 / 0x1402eb770: functor_manager of the 8-byte
// NativeTouchControls::VerifyEmitterFixtures / VerifyPlacement lambdas.
void VerifyEmitterLambdaManager(void* const* in, void** out, std::uint32_t op) {
    ManageInPlace8(in, out, op, TI(0x140c1e3e0));
}
void VerifyPlacementLambdaManager(void* const* in, void** out, std::uint32_t op) {
    ManageInPlace8(in, out, op, TI(0x140c1e3c0));
}

// 0x1402eb7f0 / 0x1402eb880: functor_manager of
// bind_t<void, mf1<void, EmitVirtualKeyComponentAdvanced, VariantList*|Variant*>, ...>.
void BindManager_EmitVirtualKey_VariantList(void* const* in, void** out, std::uint32_t op) {
    ManageInPlace24(in, out, op, TI(0x140c1e388));
}
void BindManager_EmitVirtualKey_Variant(void* const* in, void** out, std::uint32_t op) {
    ManageInPlace24(in, out, op, TI(0x140c1e378));
}

// ---------------------------------------------------------------------------
// EmitVirtualKeyComponentAdvanced (0xa8 bytes; vtable = *(0x140d07f50) + 0x10)
//   +0x18 m_name, +0x38 m_parent, +0x40 VariantDB, +0x98 m_pDisabled,
//   +0xa0 m_pKeyCode.

// 0x1402eb910: deleting destructor.
void EmitVirtualKeyComponentAdvanced_DeletingDtor(void** self) {
    self[0] = GB_G(char*, 0x140d07f50) + 0x10;
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xa8);
}

// 0x1402eed60: destructor.
void EmitVirtualKeyComponentAdvanced_Dtor(void** self) {
    self[0] = GB_G(char*, 0x140d07f50) + 0x10;
    sub_1405ed160(self);
}

namespace {
struct ComponentDtorOnUnwind {
    void* self;
    bool armed = true;
    ~ComponentDtorOnUnwind() {
        if (armed) sub_1405ed160(self);
    }
};
}  // namespace

// 0x1402eb940: constructor - SetName("EmitVirtualKey").
void EmitVirtualKeyComponentAdvanced_Ctor(void** self) {
    sub_1405eb320(self);
    ComponentDtorOnUnwind cd{self};
    CxxString s;
    StrLiteral(&s, "EmitVirtualKey", 14);
    self[0] = GB_G(char*, 0x140d07f50) + 0x10;
    {
        StrGuard g{&s};
        sub_140ad2440(reinterpret_cast<CxxString*>(self + 3), &s);
        g.armed = false;
    }
    cd.armed = false;
    StrDispose(&s);
}

// ---------------------------------------------------------------------------
// 0x1402eb9f0: fake touch event: updates the per-finger record in
// App+0x9b8 and sends VariantList(float(phase), vec2 pos, uint finger) to
// the touch handler 0x1402e62b0.
void NativeTouchControls_SendTouch(void** self, std::int32_t phase, std::uint64_t* pos, std::uint32_t finger) {
    char* rec = InputRecord(finger);
    std::uint8_t flag;
    if (phase != 0) {
        for (int i = 0; i < 4; ++i) At<float>(rec, 4 + 4 * i) = -1.0f;
        flag = 0;
    } else {
        At<std::uint16_t>(rec, 0) = 0;
        flag = 1;
        std::memset(rec + 0x18, 0, 16);
    }
    At<std::uint8_t>(rec, 2) = flag;

    ProtonVariant v0;
    ProtonVariant v1;
    ProtonVariant v2;
    VariantInit(&v0);
    VariantInit(&v1);
    VariantInit(&v2);
    v0.pvoid = nullptr;
    v1.pvoid = nullptr;
    v2.pvoid = nullptr;
    std::memset(v0.var, 0, 16);
    std::memset(v1.var, 0, 16);
    std::memset(v2.var, 0, 16);
    v0.type = 1;
    At<float>(v0.var, 0) = static_cast<float>(phase);
    v1.type = 3;
    At<std::uint64_t>(v1.var, 0) = *pos;
    v2.type = 5;
    At<std::uint32_t>(v2.var, 0) = finger;

    VariantList8 vl;
    VariantListInit(&vl);
    {
        VariantListGuard gl{&vl};
        {
            VariantGuard g0{&v0};
            VariantGuard g1{&v1};
            VariantGuard g2{&v2};
            VariantAssign(&vl.v[0], &v0);
            VariantAssign(&vl.v[1], &v1);
            VariantAssign(&vl.v[2], &v2);
        }
        sub_1402e62b0(self[0], &vl);
    }
}

// 0x1402ebee0: placement self-test lambda: clears the captured key vector,
// presses and releases at *pos with finger 2 and reports whether the
// finger record's target is the expected control.
bool PlacementPressLambda(void** closure, std::uint64_t* pos) {
    char** vec = static_cast<char**>(closure[0]);
    if (vec[0] != vec[1]) vec[1] = vec[0];
    std::uint64_t tmp = *pos;
    NativeTouchControls_SendTouch(static_cast<void**>(closure[1]), 0, &tmp, 2);
    char* app = sub_140008d50();
    bool hit = *static_cast<void**>(closure[2]) == At<void*>(At<char*>(app, 0x9b8), 0x68);
    tmp = *pos;
    NativeTouchControls_SendTouch(static_cast<void**>(closure[1]), 1, &tmp, 2);
    return hit;
}

// 0x1402ebf70: EmitVirtualKeyComponentAdvanced::OnOverEnd(VariantList*).
void EmitVirtualKeyComponentAdvanced_OnOverEnd(char* self, void* /*vlist*/) {
    VariantList8 v;
    VariantListInit(&v);
    VariantListGuard g{&v};
    std::uint32_t key = *At<std::uint32_t*>(self, 0xa0);
    v.v[0].type = 5;
    At<std::uint32_t>(v.v[0].var, 0) = key;
    v.v[1].type = 5;
    At<std::uint32_t>(v.v[1].var, 0) = 0;  // VIRTUAL_KEY_RELEASE
    char* app = sub_140008d50();
    sub_14008d190(At<void*>(app, 0x100), &v);  // m_sig_arcade_input(&v)
}

// 0x1402ec2a0: EmitVirtualKeyComponentAdvanced::OnOverStart(VariantList*).
void EmitVirtualKeyComponentAdvanced_OnOverStart(char* self, void* /*vlist*/) {
    if (*At<std::uint32_t*>(self, 0x98) == 1) return;  // disabled
    VariantList8 v;
    VariantListInit(&v);
    VariantListGuard g{&v};
    std::uint32_t key = *At<std::uint32_t*>(self, 0xa0);
    v.v[0].type = 5;
    At<std::uint32_t>(v.v[0].var, 0) = key;
    v.v[1].type = 5;
    At<std::uint32_t>(v.v[1].var, 0) = 1;  // VIRTUAL_KEY_PRESS
    char* app = sub_140008d50();
    sub_14008d190(At<void*>(app, 0x100), &v);
}

// 0x1402ec5d0: std::function<...>::operator=(function&&) body
// (function(std::move(x)).swap(*this), then destroy the old target).
std::uint64_t StdFunctionMoveAssign(char* self, char* other) {
    void* mgr = At<void*>(other, 0x10);
    void* inv = At<void*>(other, 0x18);
    alignas(16) std::uint8_t tmp[32];
    std::memset(tmp, 0, 16);
    if (mgr != nullptr) {
        std::memcpy(tmp, other, 16);
        std::memset(other + 0x10, 0, 16);
    }
    std::uint8_t old[16];
    std::memcpy(old, self, 16);
    std::memcpy(self, tmp, 16);
    void* old_mgr = At<void*>(self, 0x10);
    void* old_inv = At<void*>(self, 0x18);
    std::memcpy(tmp, old, 16);
    At<void*>(self, 0x10) = mgr;
    At<void*>(self, 0x18) = inv;
    At<void*>(tmp, 0x10) = old_mgr;
    At<void*>(tmp, 0x18) = old_inv;
    if (old_mgr != nullptr) {
        return reinterpret_cast<std::uint64_t (*)(void*, void*, std::int32_t)>(old_mgr)(tmp, tmp, 3);
    }
    return reinterpret_cast<std::uint64_t>(mgr);
}

namespace {
struct PtrVecGuard {
    void** v;  // begin, end, cap
    ~PtrVecGuard() {
        if (v[0] != nullptr)
            sub_140af1ff0(v[0], static_cast<std::uint64_t>(static_cast<char*>(v[2]) - static_cast<char*>(v[0])));
    }
};
}  // namespace

// 0x1402eed80: number of "label" entities under the entity at +0x128.
std::uint32_t CountLabelEntities(char* self) {
    void* e = At<void*>(self, 0x128);
    if (e == nullptr) return 0;
    void* vec[3] = {nullptr, nullptr, nullptr};
    std::uint32_t n;
    {
        PtrVecGuard gv{vec};
        CxxString s;
        StrLiteral(&s, "label", 5);
        {
            StrGuard g{&s};
            sub_1405ea100(e, vec, &s);
            g.armed = false;
        }
        StrDispose(&s);
        n = static_cast<std::uint32_t>(
            (static_cast<char*>(vec[1]) - static_cast<char*>(vec[0])) >> 3);
    }
    return n;
}

// 0x1402eee60: functor_manager of the heap-stored
// NativeTouchControls::VerifyPointerFixtures()::lambda(VariantList*)#1
// (captures a std::string and 16 more bytes; 0x30 bytes).
void VerifyPointerLambdaManager(void** in, void** out, std::int32_t op) {
    const void* ti = TI(0x140c1e3d0);
    if (op == 4) {
        out[0] = const_cast<void*>(ti);
        At<std::uint16_t>(out, 8) = 0;
        return;
    }
    if (op == 0) {
        char* src = static_cast<char*>(in[0]);
        char* obj = static_cast<char*>(sub_140af2030(0x30));
        {
            DeleteOnUnwind d{obj, 0x30};
            CxxString* s = reinterpret_cast<CxxString*>(obj);
            s->ptr = s->buf;
            sub_1400883a0(s, At<char*>(src, 0), At<std::uint64_t>(src, 8));
            d.armed = false;
        }
        out[0] = obj;
        std::memcpy(obj + 0x20, src + 0x20, 16);
        return;
    }
    if (op == 1) {
        out[0] = in[0];
        in[0] = nullptr;
        return;
    }
    if (op == 2) {
        void* obj = out[0];
        if (obj != nullptr) {
            sub_140acf650(static_cast<CxxString*>(obj));
            sub_140af1ff0(obj, 0x30);
        }
        out[0] = nullptr;
        return;
    }
    if (op != 3) {
        out[0] = const_cast<void*>(ti);
        At<std::uint16_t>(out, 8) = 0;
        return;
    }
    if (sub_140a847f0(out[0], ti)) {
        out[0] = in[0];
        return;
    }
    out[0] = nullptr;
}

}  // namespace gt::ui

GB_HOOK(0x1402eb2c0, gt::ui::RecordPairLambdaA)
GB_HOOK(0x1402eb490, gt::ui::RecordPairLambdaB)
GB_HOOK(0x1402eb660, gt::ui::NativeTouchControls_GetControlCenter)
GB_HOOK(0x1402eb6f0, gt::ui::VerifyEmitterLambdaManager)
GB_HOOK(0x1402eb770, gt::ui::VerifyPlacementLambdaManager)
GB_HOOK(0x1402eb7f0, gt::ui::BindManager_EmitVirtualKey_VariantList)
GB_HOOK(0x1402eb880, gt::ui::BindManager_EmitVirtualKey_Variant)
GB_HOOK(0x1402eb910, gt::ui::EmitVirtualKeyComponentAdvanced_DeletingDtor)
GB_HOOK(0x1402eb940, gt::ui::EmitVirtualKeyComponentAdvanced_Ctor)
GB_HOOK(0x1402eb9f0, gt::ui::NativeTouchControls_SendTouch)
GB_HOOK(0x1402ebee0, gt::ui::PlacementPressLambda)
GB_HOOK(0x1402ebf70, gt::ui::EmitVirtualKeyComponentAdvanced_OnOverEnd)
GB_HOOK(0x1402ec2a0, gt::ui::EmitVirtualKeyComponentAdvanced_OnOverStart)
GB_HOOK(0x1402ec5d0, gt::ui::StdFunctionMoveAssign)
GB_HOOK(0x1402eed60, gt::ui::EmitVirtualKeyComponentAdvanced_Dtor)
GB_HOOK(0x1402eed80, gt::ui::CountLabelEntities)
GB_HOOK(0x1402eee60, gt::ui::VerifyPointerLambdaManager)

// ===========================================================================
// Second part of batch gt-0214: NativeTouchControls layout / verification.
namespace gt::ui {

namespace {
// SSE minss/maxss semantics (second operand on NaN or equality).
inline float SseMin(float a, float b) { return a < b ? a : b; }
inline float SseMax(float a, float b) { return a > b ? a : b; }

// GetPos2D, y -= amount, SetPos2D.
inline void ShiftUp(void* e, float amount) {
    Vec2f p;
    sub_1405faaa0(&p, e);
    p.y = p.y - amount;
    sub_1405fab70(e, &p);
}
inline void SetPosY(void* e, float y) {
    Vec2f p;
    sub_1405faaa0(&p, e);
    p.y = y;
    sub_1405fab70(e, &p);
}

struct ControlPad {
    void* entity;  // +0
    float pad;     // +8
    std::uint8_t unknown_c[4];
};
static_assert(sizeof(ControlPad) == 0x10);
}  // namespace

// ---------------------------------------------------------------------------
// 0x1402ec640: NativeTouchControls vertical layout of the arrow / jump /
// punch buttons, then (unless +0x48) lifts them so they stay above the
// item bar (App-side entity at host+0x270).  +0x50 receives the lift.
void NativeTouchControls_LayoutButtons(char* self) {
    void* left = sub_1402e5470(self, GB_GP(const char, 0x140c1d63a));   // "TouchLeft"
    void* right = sub_1402e5470(self, GB_GP(const char, 0x140c1d644));  // "TouchRight"
    void* jump = sub_1402e5470(self, GB_GP(const char, 0x140c1d64f));   // "JumpButton"
    void* wide = sub_1402e5470(self, GB_GP(const char, 0x140c1d65a));   // "JumpWideButton"
    void* punch = sub_1402e5470(self, GB_GP(const char, 0x140c1d669));  // "PunchButton"
    char* host = At<char*>(self, 0x8);
    float y0;
    if (At<std::uint8_t>(self, 0x48) != 0) {
        y0 = At<float>(self, 0x4c);
    } else {
        void* bar = At<void*>(host, 0x270);
        if (bar != nullptr) {
            Vec2f p;
            sub_1405faaa0(&p, bar);
            y0 = p.y;
            host = At<char*>(self, 0x8);
        } else {
            y0 = 0.0f;
        }
    }
    const float base = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) - At<float>(host, 0x2e4);
    float y = SseMin(base, y0) - At<float>(self, 0x44);
    {
        void* pair[2] = {left, right};
        for (void* e : pair) SetPosY(e, y);
    }
    {
        float hf = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) * GB_G(const float, 0x140c1e5f4);
        float q = static_cast<float>(static_cast<std::int32_t>(hf)) / GB_G(const float, 0x140c1e5f8);
        y = y - q;
    }
    if (jump != nullptr) SetPosY(jump, y);
    {
        Vec2f unused;
        sub_1405fa930(&unused, right);
    }
    {
        void* pair[2] = {wide, punch};
        for (void* e : pair) {
            if (e != nullptr) SetPosY(e, y);
        }
    }
    At<std::uint32_t>(self, 0x50) = 0;
    if (At<std::uint8_t>(self, 0x48) != 0) return;

    ControlPad recs[4];
    recs[0].entity = left;
    recs[0].pad = At<float>(self, 0x7c);
    recs[1].entity = right;
    recs[1].pad = At<float>(self, 0x7c);
    recs[2].entity = jump;
    recs[2].pad = At<float>(self, 0x80);
    recs[3].entity = punch;
    recs[3].pad = At<float>(self, 0x84);
    float a = 0.0f, b = 0.0f, c = 0.0f;
    const bool no_pad = At<std::int32_t>(self, 0x98) == 100;
    for (ControlPad& r : recs) {
        void* e = r.entity;
        if (e == nullptr) continue;
        Vec2f size, pos, off;
        sub_1405fa930(&size, e);
        sub_1405faaa0(&pos, e);
        float py = pos.y;
        std::uint32_t al = sub_1405f3040(e);
        sub_1405c0e40(&off, &size, al);
        float d = py - off.y;
        float top;
        if (no_pad) {
            d = d + size.y;
            top = d;
        } else {
            top = r.pad + d;
            d = d + size.y;
        }
        a = SseMax(top, a);
        if (punch == e) {
            c = d;
        } else {
            b = SseMax(d, b);
        }
    }
    float hy = 0.0f;
    void* bar = At<void*>(At<char*>(self, 0x8), 0x270);
    if (bar != nullptr) {
        Vec2f p;
        sub_1405faaa0(&p, bar);
        hy = p.y;
    }
    const float hf = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    const float dd = base - SseMin(base, hy);
    const float m12 = GB_G(const float, 0x140c1e5fc) * hf;
    a = a + dd;
    b = b + dd;
    c = dd + c;
    const float t = hf - static_cast<float>(static_cast<std::int32_t>(m12)) / GB_G(const float, 0x140c1e5f8);
    float m = SseMax(a - t, 0.0f);
    const float B = SseMax(b - t, m);
    const float C = SseMax(c - t, m);
    At<float>(self, 0x50) = m;
    void* order[4] = {left, right, wide, jump};
    for (void* e : order) {
        if (e == nullptr) continue;
        float amt = (e == punch) ? C : B;
        if (amt > 0.0f) ShiftUp(e, amt);
    }
    if (punch != nullptr && C > 0.0f) ShiftUp(punch, C);
}


// Clear one 40-byte touch record (+0 u16, +2 u8, +4 4 x -1.0f, +0x18 16 zero bytes).
inline void ClearTouchRecord(char* rec) {
    At<std::uint8_t>(rec, 2) = 0;
    At<std::uint16_t>(rec, 0) = 0;
    for (int i = 0; i < 4; ++i) At<float>(rec, 4 + 4 * i) = GB_G(const float, 0x140c1e5f0);  // -1.0f
    std::memset(rec + 0x18, 0, 16);
}

// ---------------------------------------------------------------------------
// 0x1402eccf0: lambda of NativeTouchControls::VerifyPlacement*: sets the
// captured Variant to UINT32 *a1[1], writes "addJump", positions the
// entity, re-runs the layout and clears the fake touch records (fingers
// from the table at 0x140c1e4c0).  Logs and returns false on failure text.
bool PlacementCheckLambda(void** cap, const char* failure) {
    ProtonVariant* v = *static_cast<ProtonVariant**>(cap[0]);
    std::int32_t val = *static_cast<std::int32_t*>(cap[1]);
    v->type = 5;
    At<std::int32_t>(v->var, 0) = val;
    VariantChanged(v);
    {
        char* self = static_cast<char*>(cap[2]);
        CxxString s;
        StrLiteral(&s, "addJump", 7);
        StrGuard g{&s};
        void* var = sub_1405cfad0(At<void*>(self, 0x10), &s);
        sub_140627f00(var, cap[3]);
        g.armed = false;
        StrDispose(&s);
    }
    sub_1405fab70(*static_cast<void**>(cap[4]), static_cast<Vec2f*>(cap[5]));
    sub_1402e5640(cap[2]);
    char* self = static_cast<char*>(cap[2]);
    if (At<void*>(self, 0x28) != nullptr) At<void (*)(void*)>(self, 0x30)(self + 0x18);
    if (sub_1402e5470(self, GB_GP(const char, 0x140c1d675)) != nullptr)  // "TouchControlsBG"
        sub_1402ec640(self);
    for (std::uint64_t off = 0;; off = 4) {
        std::int64_t finger = GB_G(const std::int32_t, 0x140c1e4c0 + off);
        char* recs = At<char*>(sub_140008d50(), 0x9b8);
        if (static_cast<std::int32_t>(finger) > 11)
            ClearTouchRecord(recs + 0x1b8);
        else
            ClearTouchRecord(recs + finger * 40);
        if (off == 4) break;
    }
    if (failure != nullptr)
        sub_1405c0d60(GB_GP(const char, 0x140c1d688), *static_cast<const char**>(cap[6]), failure);
    return failure == nullptr;
}

// destroy() check against the default implementation stored at 0x140d05610.
inline void DestroyViaSlot(void* c) {
    auto destroy = GB_VCALL(void(void*), c, 0x18);
    if (reinterpret_cast<void*>(destroy) == GB_G(void*, 0x140d05610)) {
        GB_VCALL(void(void*), c, 0x8)(c);
    } else {
        destroy(c);
    }
}
// Inlined shared_ptr<void> release whose destroy() check uses the slot.
inline void ReleaseInlineSlot(void* c) {
    if (__atomic_sub_fetch(&At<std::int32_t>(c, 0x8), 1, __ATOMIC_SEQ_CST) != 0) return;
    GB_VCALL(void(void*), c, 0x10)(c);
    if (__atomic_sub_fetch(&At<std::int32_t>(c, 0xc), 1, __ATOMIC_SEQ_CST) != 0) return;
    DestroyViaSlot(c);
}
// Inlined auto_buffer<shared_ptr<void>, store_n_objects<10>> destruction.
inline void GcBufferDestroyInline(GcLock* l) {
    char* buf = static_cast<char*>(l->buffer);
    if (buf == nullptr) return;
    if (l->size != 0) {
        char* first = buf - 16;
        for (char* e = buf + 16 * (l->size - 1); first < e; e -= 16) {
            void* c = At<void*>(e, 8);
            if (c != nullptr) ReleaseInlineSlot(c);
        }
        buf = static_cast<char*>(l->buffer);
    }
    if (l->capacity > 10) sub_140af1ff0(buf, l->capacity << 4);
}

// ---------------------------------------------------------------------------
// 0x1402ef3b0: std::vector<boost::signals2::scoped_connection>::~vector()
// (each element disconnects: weak_ptr::lock, garbage_collecting_lock,
// connected=false + dec_slot_refcount, unlock).
void ScopedConnectionVector_Destroy(char** vec) {
    char* end = vec[1];
    char* it = vec[0];
    if (end != it) {
        for (; it != end; it += 16) {
            void* cnt = At<void*>(it, 8);
            if (cnt == nullptr) continue;
            std::int32_t* use = &At<std::int32_t>(cnt, 8);
            std::int32_t v = *use;
            bool locked = false;
            while (v != 0) {
                if (__atomic_compare_exchange_n(use, &v, v + 1, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) {
                    locked = true;
                    break;
                }
            }
            if (locked) {
                void* body = At<void*>(it, 0);
                if (body != nullptr) {
                    struct SpGuard {
                        void* c;
                        ~SpGuard() { sub_140001a90(c); }
                    } spg{cnt};
                    GcLock lock;
                    lock.buffer = lock.storage;
                    lock.capacity = 10;
                    lock.size = 0;
                    lock.mutex = body;
                    {
                        struct BufGuard {
                            GcLock* l;
                            bool armed = true;
                            ~BufGuard() {
                                if (armed && l->buffer != nullptr) sub_140b6df20(l);
                            }
                        } bg{&lock};
                        GB_VCALL(void(void*), body, 0x18)(body);  // lock()
                        {
                            struct LockGuard {
                                GcLock* l;
                                bool armed = true;
                                ~LockGuard() {
                                    if (armed) sub_140001bd0(l);
                                }
                            } lg{&lock};
                            if (At<std::uint8_t>(body, 0x18) != 0) {
                                At<std::uint8_t>(body, 0x18) = 0;
                                sub_1400888e0(body, &lock);
                            }
                            lg.armed = false;
                        }
                        void* m = lock.mutex;
                        GB_VCALL(void(void*), m, 0x20)(m);  // unlock()
                        bg.armed = false;
                    }
                    GcBufferDestroyInline(&lock);
                    spg.c = nullptr;
                    ReleaseInline(cnt);
                } else {
                    ReleaseInline(cnt);
                }
            }
            void* w = At<void*>(it, 8);
            if (w != nullptr) {
                if (__atomic_sub_fetch(&At<std::int32_t>(w, 0xc), 1, __ATOMIC_SEQ_CST) == 0) DestroyViaSlot(w);
            }
        }
        it = vec[0];
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(vec[2] - it));
}

namespace {
// connection_body::slot().expired() as inlined (tracked-object variant vector at +0x20).
bool SlotExpired(char* body) {
    char* vec = At<char*>(body, 0x20);
    if (vec == nullptr) return false;
    char* it = At<char*>(vec, 0x0);
    if (it == At<char*>(vec, 0x8)) return false;
    for (;;) {
        std::int32_t w = At<std::int32_t>(it, 0x0);
        std::int32_t which = w ^ (w >> 31);
        bool expired;
        if (which != 1 && which == 2) {
            void* fw = At<void*>(it, 0x8);
            expired = GB_VCALL(bool(void*), fw, 0x18)(fw);
        } else {
            char* ctrl = At<char*>(it, 0x10);
            expired = ctrl == nullptr || At<std::int32_t>(ctrl, 0x8) == 0;
        }
        if (expired) return true;
        it += 0x18;
        if (At<char*>(vec, 0x8) == it) return false;
    }
}
inline char* SigList(char* self) { return *At<char**>(self, 0x0); }
// One step of nolock_cleanup_connections_from; returns the next iterator.
char* SigCleanupStep(char* self, char* node, void* lock) {
    char* body = At<char*>(node, 0x10);
    if (SlotExpired(body) && At<std::uint8_t>(body, 0x18) != 0) {
        At<std::uint8_t>(body, 0x18) = 0;
        sub_1400888e0(body, lock);
    }
    char* list = SigList(self);
    body = At<char*>(node, 0x10);
    if (At<std::uint8_t>(body, 0x18) == 0) {
        void* it = node;
        return static_cast<char*>(sub_1400b1920(list, body + 0x40, &it));
    }
    return At<char*>(node, 0x0);
}
}  // namespace

// ---------------------------------------------------------------------------
// 0x1402ef6a0: boost::signals2::detail::signal_impl<...>::connect(group,
// slot, at_back) instantiation used by the touch-control verification:
// garbage_collecting_lock on the mutex at +0x18, nolock_connect (grouped
// insert), returns the connection {body, weak count} through `result`.
void** SignalConnectGrouped(void** result, char* self, const std::int32_t* group, void* slot) {
    GcLock lock;
    GcLockInit(&lock, At<void*>(self, 0x18));
    EnterCriticalSection(lock.mutex);
    struct LockGuard {
        GcLock* l;
        ~LockGuard() { sub_140088b80(l); }
    } lg{&lock};

    char* it;
    char* ctrl0 = At<char*>(self, 0x8);
    if (ctrl0 != nullptr && At<std::int32_t>(ctrl0, 0x8) == 1) {
        // nolock_cleanup_connections(lock, true, 2)
        char* list = SigList(self);
        it = At<char*>(self, 0x10);
        bool run = true;
        if (list == it) {
            it = At<char*>(list, 0x0);
            if (list == it) run = false;
        }
        if (run) {
            int remaining = 2;
            for (;;) {
                it = SigCleanupStep(self, it, &lock);
                if (it == SigList(self)) break;
                if (remaining == 1) break;
                remaining = 1;
            }
        }
    } else {
        alignas(16) void* sp[2];
        void* st = At<void*>(self, 0x0);
        sub_1400b1ea0(sp, st, *static_cast<void**>(st));
        void* old = At<void*>(self, 0x8);
        At<void*>(self, 0x0) = sp[0];
        At<void*>(self, 0x8) = sp[1];
        if (old != nullptr) sub_140001a90(old);
        char* list = SigList(self);
        it = At<char*>(list, 0x0);
        while (it != list) {
            it = SigCleanupStep(self, it, &lock);
            list = SigList(self);
        }
        it = list;
    }
    At<char*>(self, 0x10) = it;

    void* conn[2];
    sub_14010e3d0(conn, slot, self + 0x18);
    char* body = static_cast<char*>(conn[0]);
    char* ctrl = static_cast<char*>(conn[1]);
    struct CtrlGuard {
        void* c;
        ~CtrlGuard() {
            if (c != nullptr) sub_140001a90(c);
        }
    } cg{ctrl};
    std::int32_t grp = *group;
    char* gl = SigList(self);
    At<std::int32_t>(body, 0x40) = 1;
    At<std::uint8_t>(body, 0x44) = 1;
    At<std::int32_t>(body, 0x48) = grp;

    char* header = gl + 0x20;
    char* ub = header;
    for (char* n = At<char*>(gl, 0x28); n != nullptr;) {
        bool key_less;
        if (At<std::int32_t>(n, 0x20) == 1)
            key_less = grp < At<std::int32_t>(n, 0x28);
        else
            key_less = At<std::int32_t>(n, 0x20) > 1;
        if (key_less) {
            ub = n;
            n = At<char*>(n, 0x10);
        } else {
            n = At<char*>(n, 0x18);
        }
    }
    void* list_it = header == ub ? static_cast<void*>(gl) : At<void*>(ub, 0x30);
    char* lnode = static_cast<char*>(sub_140af2030(0x20));
    At<void*>(lnode, 0x10) = body;
    At<void*>(lnode, 0x18) = ctrl;
    if (ctrl != nullptr) __atomic_add_fetch(&At<std::int32_t>(ctrl, 0x8), 1, __ATOMIC_SEQ_CST);
    sub_140ae6730(lnode, list_it);
    At<std::uint64_t>(gl, 0x10) += 1;
    if (header != ub && At<std::int32_t>(ub, 0x20) == 1 && !(grp < At<std::int32_t>(ub, 0x28)) &&
        !(grp > At<std::int32_t>(ub, 0x28))) {
        void* dead = sub_140aec890(ub, header);
        sub_140af1ff0(dead, 0x38);
        At<std::uint64_t>(gl, 0x40) -= 1;
    }
    char* lb = header;
    for (char* n = At<char*>(gl, 0x28); n != nullptr;) {
        bool node_less;
        if (At<std::int32_t>(n, 0x20) == 1)
            node_less = grp > At<std::int32_t>(n, 0x28);
        else
            node_less = At<std::int32_t>(n, 0x20) <= 0;
        if (node_less) {
            n = At<char*>(n, 0x18);
        } else {
            lb = n;
            n = At<char*>(n, 0x10);
        }
    }
    if (header == lb || At<std::int32_t>(lb, 0x20) != 1 || grp > At<std::int32_t>(lb, 0x28) ||
        grp < At<std::int32_t>(lb, 0x28)) {
        alignas(8) std::uint8_t value[0x18];
        value[4] = 1;
        At<std::int32_t>(value, 0x0) = 1;
        At<std::int32_t>(value, 0x8) = grp;
        At<void*>(value, 0x10) = lnode;
        sub_14010e610(gl + 0x18, value);
    }
    if (ctrl == nullptr) {
        result[0] = body;
        result[1] = nullptr;
        return result;
    }
    std::int32_t* weak = &At<std::int32_t>(ctrl, 0xc);
    __atomic_add_fetch(weak, 1, __ATOMIC_SEQ_CST);
    result[0] = body;
    result[1] = ctrl;
    __atomic_add_fetch(weak, 1, __ATOMIC_SEQ_CST);
    if (__atomic_sub_fetch(weak, 1, __ATOMIC_SEQ_CST) == 0) {
        auto d = GB_VCALL(void(void*), ctrl, 0x18);
        if (reinterpret_cast<void*>(d) == reinterpret_cast<void*>(&sub_1400014a0))
            GB_VCALL(void(void*), ctrl, 0x8)(ctrl);
        else
            d(ctrl);
    }
    cg.c = nullptr;
    sub_140001a90(ctrl);
    return result;
}

namespace {
// Manager call of a temporary boost::function whose vtable word is at `fn`
// (functor storage at fn + 8): destroy unless the trivial-manager bit is set.
inline void BoostFnDestroy(char* fn) {
    std::uintptr_t vt = At<std::uintptr_t>(fn, 0);
    if (vt != 0 && (vt & 1) == 0) {
        using Mgr = void (*)(void*, void*, int);
        Mgr m = *reinterpret_cast<Mgr*>(vt & ~static_cast<std::uintptr_t>(1));
        if (m != nullptr) m(fn + 8, fn + 8, 2);
    }
}

using AssignFn = void (*)(void*, void*);
using SlotDtorFn = void (*)(void*);

// boost::bind(&EmitVirtualKeyComponentAdvanced::memfn, this, _1) wrapped in
// a signals2 slot that tracks the component's shared_ptr (+8), connected at
// group 1 of the signal whose impl pointer is at sig + impl_off.
void ConnectMemberSlot(char* self, char* sig, std::uintptr_t impl_off, std::uint64_t memfn_va,
                       std::uint64_t vt_va, AssignFn assign, bool variant_sig) {
    alignas(16) char fn[0x20];
    alignas(16) char slot[0x40];
    At<std::uint64_t>(fn, 0x10) = 0;
    At<void*>(fn, 0x8) = GB_GP(char, memfn_va);
    At<char*>(fn, 0x18) = self;
    At<std::uintptr_t>(fn, 0x0) = reinterpret_cast<std::uintptr_t>(GB_GP(char, vt_va)) | 1;
    std::memset(slot, 0, 0x20);
    {
        struct AssignGuard {
            char* fn;
            char* slot;
            bool armed = true;
            ~AssignGuard() {
                if (!armed) return;
                BoostFnDestroy(fn);
                BoostFnDestroy(slot + 0x18);
                sub_140078310(slot);
            }
        } ag{fn, slot};
        assign(fn, slot + 0x18);
        ag.armed = false;
    }
    BoostFnDestroy(fn);
    struct SlotGuard {
        char* slot;
        bool variant;
        ~SlotGuard() {
            if (variant)
                sub_1400f9330(slot);
            else
                sub_1400040b0(slot);
        }
    } sg{slot, variant_sig};
    sub_140001b10(slot, self + 8);
    std::int32_t group = 1;
    alignas(16) void* conn[2];
    if (variant_sig)
        sub_1402ef6a0(conn, At<void*>(sig, impl_off), &group, slot);
    else
        sub_140097750(conn, At<void*>(sig, impl_off), &group, slot);
    if (conn[1] != nullptr) sub_140001ae0(conn[1]);
}

// Variant::GetUINT32() side effect on a freshly fetched var.
inline void* VarAsU32(ProtonVariant* v) {
    if (v->type == 0) {
        v->type = 5;
        At<std::uint32_t>(v->var, 0) = 0;
        VariantChanged(v);
    }
    return v->var;
}
}  // namespace

// ---------------------------------------------------------------------------
// 0x1402efbe0: EmitVirtualKeyComponentAdvanced::OnAdd(Entity*) (upstream
// shared/Entity/EmitVirtualKeyComponentAdvanced.cpp).
void EmitVirtualKeyComponentAdvanced_OnAdd(char* self, char* ent) {
    At<char*>(self, 0x38) = ent;
    char* vardb = self + 0x40;
    {
        ProtonVariant def;
        def.str.ptr = def.str.buf;
        def.str.buf[0] = 0;
        def.str.length = 0;
        def.sig = nullptr;
        def.type = 5;
        At<std::uint32_t>(def.var, 0) = 0;
        VariantGuard vg{&def};
        CxxString name;
        StrLiteral(&name, "disabled", 8);
        StrGuard g{&name};
        ProtonVariant* v = static_cast<ProtonVariant*>(sub_1405cf700(vardb, &name, &def));
        At<void*>(self, 0x98) = VarAsU32(v);
        g.armed = false;
        StrDispose(&name);
    }
    {
        CxxString name;
        StrLiteral(&name, "keycode", 7);
        StrGuard g{&name};
        ProtonVariant* v = static_cast<ProtonVariant*>(sub_1405cfad0(vardb, &name));
        At<void*>(self, 0xa0) = VarAsU32(v);
        g.armed = false;
        StrDispose(&name);
    }
    char* edb = ent + 0x78;
    {
        CxxString name;
        StrLiteral(&name, "OnOverEnd", 9);
        StrGuard g{&name};
        char* sig = static_cast<char*>(sub_1405cff00(edb, &name));
        ConnectMemberSlot(self, sig, 0x18, 0x1402ebf70, 0x140c1e3a0, &sub_1400ab140, false);
        g.armed = false;
        StrDispose(&name);
    }
    {
        CxxString name;
        StrLiteral(&name, "OnOverStart", 11);
        StrGuard g{&name};
        char* sig = static_cast<char*>(sub_1405cff00(edb, &name));
        ConnectMemberSlot(self, sig, 0x18, 0x1402ec2a0, 0x140c1e3a0, &sub_1400ab140, false);
        g.armed = false;
        StrDispose(&name);
    }
    {
        CxxString name;
        StrLiteral(&name, "disabled", 8);
        StrGuard g{&name};
        void* var = sub_1405cfad0(vardb, &name);
        char* sig = static_cast<char*>(sub_140623680(var));
        ConnectMemberSlot(self, sig, 0x8, 0x1402eb220, 0x140c1e3b0, &sub_14010e220, true);
        g.armed = false;
        StrDispose(&name);
    }
}

namespace {
// std::pair<std::string, int> as stored in the verification vector (40 bytes).
struct NamedInt {
    CxxString name;      // +0x00
    std::int32_t value;  // +0x20
    std::uint8_t unknown_24[4];
};
static_assert(offsetof(NamedInt, value) == 0x20);
static_assert(sizeof(NamedInt) == 0x28);

struct NamedIntVec {
    NamedInt* begin;
    NamedInt* end;
    NamedInt* cap;
};
static_assert(sizeof(NamedIntVec) == 0x18);

struct EventRecordCapture {
    CxxString name;    // +0x00
    NamedIntVec* out;  // +0x20
};
static_assert(offsetof(EventRecordCapture, out) == 0x20);
}  // namespace

// ---------------------------------------------------------------------------
// 0x1402eefb0: verification lambda recording (signal name, value) pairs:
// value is the raw 32-bit payload of VariantList[1] (forced to type 1 when
// unset) for "OnPinchMod", otherwise 0 (vector::emplace_back inlined).
void RecordEventLambda(EventRecordCapture** cap, char* vlist) {
    EventRecordCapture* c = *cap;
    std::uint64_t len = c->name.length;
    NamedIntVec* vec = c->out;
    std::int32_t value = 0;
    if (len == 10 && std::memcmp(c->name.ptr, "OnPinchMod", 8) == 0 &&
        At<std::uint16_t>(c->name.ptr, 8) == 0x646f) {
        ProtonVariant* v = reinterpret_cast<ProtonVariant*>(vlist + 0x48);
        if (v->type != 0) {
            value = At<std::int32_t>(v->var, 0);
        } else {
            v->type = 1;
            At<std::int32_t>(v->var, 0) = 0;
            if (v->sig != nullptr) {
                sub_140088ca0(At<void*>(v->sig, 8), v);
                value = At<std::int32_t>(v->var, 0);
            }
        }
    }
    NamedInt* end = vec->end;
    if (end != vec->cap) {
        end->name.ptr = end->name.buf;
        sub_1400883a0(&end->name, c->name.ptr, c->name.length);
        end->value = value;
        vec->end = reinterpret_cast<NamedInt*>(reinterpret_cast<char*>(vec->end) + 0x28);
        return;
    }
    NamedInt* old = vec->begin;
    std::int64_t off = reinterpret_cast<char*>(end) - reinterpret_cast<char*>(old);
    std::uint64_t n = static_cast<std::uint64_t>(off >> 3) * 0xcccccccccccccccdull;
    if (n == 0x333333333333333ull) sub_140b99a30(GB_GP(const char, 0x140c1d620));  // "vector::_M_realloc_append"
    std::uint64_t ncap = n + (n != 0 ? n : 1);
    if (ncap > 0x333333333333333ull) ncap = 0x333333333333333ull;
    std::uint64_t bytes = ncap * 40;
    char* mem = static_cast<char*>(sub_140af2030(bytes));
    NamedInt* slot = reinterpret_cast<NamedInt*>(mem + off);
    slot->name.ptr = slot->name.buf;
    {
        struct MemGuard {
            char* mem;
            std::uint64_t bytes;
            bool armed = true;
            ~MemGuard() {
                if (armed) sub_140af1ff0(mem, bytes);
            }
        } mg{mem, bytes};
        sub_1400883a0(&slot->name, c->name.ptr, c->name.length);
        mg.armed = false;
    }
    slot->value = value;
    NamedInt* dst = reinterpret_cast<NamedInt*>(mem);
    for (NamedInt* src = old; src != end; ++src, ++dst) {
        dst->name.ptr = dst->name.buf;
        if (src->name.ptr == src->name.buf) {
            std::uint32_t cnt = static_cast<std::uint32_t>(src->name.length + 1);
            std::memcpy(dst->name.buf, src->name.buf, cnt);
        } else {
            dst->name.ptr = src->name.ptr;
            dst->name.capacity = src->name.capacity;
        }
        dst->name.length = src->name.length;
        dst->value = src->value;
    }
    if (old != nullptr)
        sub_140af1ff0(old, static_cast<std::uint64_t>(reinterpret_cast<char*>(vec->cap) - reinterpret_cast<char*>(old)));
    vec->begin = reinterpret_cast<NamedInt*>(mem);
    vec->end = dst + 1;
    vec->cap = reinterpret_cast<NamedInt*>(mem + bytes);
}
}  // namespace gt::ui

GB_HOOK(0x1402ec640, gt::ui::NativeTouchControls_LayoutButtons)
GB_HOOK(0x1402eccf0, gt::ui::PlacementCheckLambda)
GB_HOOK(0x1402ef3b0, gt::ui::ScopedConnectionVector_Destroy)
GB_HOOK(0x1402ef6a0, gt::ui::SignalConnectGrouped)
GB_HOOK(0x1402efbe0, gt::ui::EmitVirtualKeyComponentAdvanced_OnAdd)
GB_HOOK(0x1402eefb0, gt::ui::RecordEventLambda)
