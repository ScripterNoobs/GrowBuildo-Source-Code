// pr-0058: About menu (proton-sdk-engine origin, app-level GUI modelled on the
// upstream Proton sample RTSimpleApp/source/GUI/AboutMenu.cpp; the binary class
// has no RTTI name, the menu entity is named "AboutMenu").
//
// 0x1400fb8b0 (1155 bytes): builds a JSON state string of the menu (an inlined
//   std::ostringstream on the stack): {"elapsed_ms":..,"root_x":..,"content_y":..,
//   "viewport_height":..,"back_y":..,"popup":true|false} or "{}" when the menu
//   root entity does not exist.  Returns the std::string through the hidden
//   result pointer.
// 0x1400fbd40 (8565 bytes): (re)creates the menu: destroys the old entities,
//   builds root/scroll/scroll_child, the About text box, the "seth"/"hommel"
//   rows, the link buttons from the table at 0x140bd5a40 (stride 0x20, name +
//   text), the Credits text box, the Back button, and connects the
//   boost::signals2 slots (inlined slot construction, tracked by the
//   trackable at +0x00 of the menu object).
//
// Menu object layout (observed, accessed with GB_FIELD):
//   +0x00 boost::shared_ptr<trackable_pointee> (px, pn)   signals2::trackable
//   +0x10/+0x18 std::vector of 16-byte records, Entity* at +0
//   +0x28 Entity* root ("AboutMenu")        +0x30 Entity* (popup)
//   +0x38 Entity* "scroll"                  +0x40 Entity* "scroll_child"
//   +0x48 Entity* "Back" button             +0x60 uint32 open tick
//   +0x6c int32, +0x70 int32                +0x98 signals2 (scoped) connection
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

// libstdc++ __cxx11::basic_string<char> layout (GCC 16), handled raw so that
// every operation goes through the same original out-of-line members the
// binary calls.
struct RawStr {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(RawStr) == 0x20, "std::string layout");

struct Vec2 {
    float x;
    float y;
};
static_assert(sizeof(Vec2) == 8, "CL_Vec2f");

}  // namespace

extern "C" {
// ---- libstdc++ (original instances) ----
void sub_140ae79c0(void* iosBase);                                    // ios_base::ios_base()
void sub_140ae7a60(void* iosBase);                                    // ios_base::~ios_base()
void sub_140ae89c0(void* ios, void* sb);                              // basic_ios<char>::init(streambuf*)
void sub_140ace190(void* loc);                                        // locale::locale()
void sub_140ace280(void* loc);                                        // locale::~locale()
void sub_140ae3bf0(void* oss);                                        // ~basic_ostringstream()
void* sub_140aeb180(void* os, const char* s, std::int64_t n);         // __ostream_insert
void* sub_140a8cca0(void* os, std::uint32_t v);                       // ostream << (32-bit integer)
void* sub_140a8c550(void* os, double v);                              // ostream::_M_insert<double>
void* sub_140acf670(RawStr* s, std::uint64_t pos, std::uint64_t n1,
                    const char* p, std::uint64_t n2);                 // string::_M_replace
void* sub_140ad2440(RawStr* s, const RawStr* src);                    // string::_M_assign
void sub_140acf650(RawStr* s);                                        // string::_M_dispose
RawStr* sub_140ad2390(RawStr* s, const char* p, std::uint64_t n);     // string::_M_append
void sub_1400883a0(RawStr* s, const char* p, std::uint64_t n);        // string::_M_construct<true>
void sub_140075c40(RawStr* s, const char* lit, void* alloc);          // string(const char*, const alloc&)
RawStr* sub_140077ea0(RawStr* out, RawStr* a, RawStr* b);             // operator+(string&&, string&&)
RawStr* sub_140001520(RawStr* out, std::int32_t v);                   // std::to_string(int)
[[noreturn]] void sub_140b99a30(const char* what);                    // __throw_length_error
[[noreturn]] void sub_140b99940(const char* what);                    // __throw_logic_error
char* sub_140ad2550(RawStr* s, std::uint64_t* cap, std::uint64_t oldCap);  // string::_M_create
std::uint64_t strlen(const char* s);                                  // CRT import thunk 0x1409e1260
void* memcpy(void* d, const void* s, std::uint64_t n);                // CRT import thunk 0x1409e1470
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
void* sub_140af2030(std::uint64_t n);                                 // operator new
void sub_140af1ff0(void* p, std::uint64_t n);                         // operator delete(void*, size_t)

// ---- Proton / app ----
std::uint32_t sub_1400eeb70();                                        // GetTick()
Vec2* sub_1405faaa0(Vec2* out, void* ent);                            // GetPos2DEntity
Vec2* sub_1405fa930(Vec2* out, void* ent);                            // GetSize2DEntity
void sub_1400f98c0(void* self, void* ent);                            // menu teardown helper (rdx = entity)
void sub_1405f0550(void* ent);                                        // Entity::~Entity
void* sub_1405f0f30(const char* name, std::uint64_t len, RawStr* file);  // CreateOverlayEntity-like
void sub_1405f5e80(void* ent, Vec2* v);
void sub_1405ea620(void* ent, RawStr* name);                          // Entity::Entity(name)
void* sub_1405e9280(void* parent, void* child);                       // Entity::AddEntity
void* sub_1405e92c0(void* ent, void* comp);                           // Entity::AddComponent
Vec2* sub_1405c4790(Vec2* out);
void* sub_1405cfad0(void* varDb, RawStr* name);                       // VariantDB::GetVar
void sub_140088ca0(void* sig, void* var);                             // (*m_pSig_onChanged)(var)
void sub_1406160c0(void* comp);
void sub_14060f480(void* comp);
void sub_1406065a0(void* comp);
void sub_1403a51a0(void* comp);
void sub_14060f300(void* comp);
void sub_1405f2ba0(std::uint32_t* font, float* scale, float height);  // GetFontAndScaleToFitThisPixelHeight
void* sub_1405f63c0(void* parent, const char* name, std::uint64_t nameLen, float x, float y,
                    RawStr* text);                                    // text label
void* sub_1405f6680(void* parent, const char* name, std::uint64_t nameLen, Vec2* pos,
                    Vec2* size, RawStr* text, float scale, std::int32_t zero);  // text box
void sub_1405f2600(void* ent, std::uint32_t font, float scale);       // SetupTextEntity
void sub_1400f68c0(void* self, const char* name, const char* text, float y);
void* sub_1405f7ba0(void* parent, RawStr* name, float x, float y, const char* text,
                    std::uint64_t textLen);                           // text button
void sub_1400f84f0(void* ent, float a, float scale, std::uint32_t font);
void sub_1405f29c0(void* ent, std::int32_t v);
float sub_1405c47e0(float v);
void* sub_1405cff00(void* varDb, RawStr* name);                       // GetFunction
void sub_1400ab140(void* srcFunction, void* dstFunction);             // boost::function move into slot
void sub_140088600(void* slot, void* trackedVariant);                 // slot tracked_objects push_back
void sub_140088570(void* trackedVariant);                             // ~variant
void sub_14009f950(void* conn, void* impl, void* lock, void* slot);   // signal_impl::nolock_connect
void sub_14008b3b0(void* conn, void* impl, void* slot);               // signal::connect
void sub_140097750(void* conn, void* sig, std::int32_t* pos, void* slot);  // signal::connect(slot, pos)
void sub_1400040b0(void* slot);                                       // ~slot
void sub_140001ae0(void* pn);                                         // sp_counted_base::weak_release
void* sub_140008d50();
void sub_140006e40(void* conn);
void sub_140001cf0(void* conn, void* src);
void sub_1400f39b0(void* variantList, void* variant);                 // VariantList(Variant)
void sub_140622750(void* variant);                                    // Variant::~Variant
void sub_1405f22e0(void* variantList);
void sub_1405ed760(void* ent, std::int32_t v);
void sub_1400014a0(void*);                                            // sp_counted_base::destroy default
void sub_1400fe6e0(void*, void*);                                     // menu slot (VariantList*)
void sub_1400fb290(void*, void*);                                     // menu slot (VariantList*)
}

namespace proton {

namespace {

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

inline std::int32_t ScreenW() { return GB_G(std::int32_t, 0x140dec2b8); }
inline std::int32_t ScreenH() { return GB_G(std::int32_t, 0x140dec2bc); }

inline void StrInit(RawStr* s) {
    s->p = s->buf;
    s->len = 0;
    s->buf[0] = 0;
}

// Owns a RawStr: disposes it on scope exit (also during unwinding), like the
// original cleanups.  Dispose() frees now and leaves the slot reusable.
struct Str {
    RawStr s;
    Str() { StrInit(&s); }
    ~Str() { sub_140acf650(&s); }
    void Dispose() {
        sub_140acf650(&s);
        StrInit(&s);
    }
    RawStr* operator&() { return &s; }
};

inline void StrLit(Str& dst, const char* lit) {
    char alloc;
    sub_140075c40(&dst.s, lit, &alloc);
}

// Inlined move constructor of the result of an rvalue append.
inline void MoveInto(RawStr* dst, RawStr* src) {
    dst->p = dst->buf;
    if (src->p != src->buf) {
        dst->p = src->p;
        dst->cap = src->cap;
    } else {
        std::uint32_t c = static_cast<std::uint32_t>(src->len + 1) & 0x3f;
        for (std::uint32_t i = 0; i < c; ++i) dst->buf[i] = src->buf[i];
    }
    dst->len = src->len;
    src->len = 0;
    src->buf[0] = 0;
    src->p = src->buf;
}

// dst = std::move(src) + lit   (operator+(string&&, const char*) inlined)
inline void AppendMove(Str& dst, RawStr* src, const char* lit, std::uint64_t n) {
    if (src->len + (0x8000000000000001ull + n) <= n - 1)
        sub_140b99a30(GB_GP(const char, 0x140bd44c0));  // "basic_string::append"
    RawStr* r = sub_140ad2390(src, lit, n);
    MoveInto(&dst.s, r);
}

inline void DeleteEntity(void* e) {
    sub_1405f0550(e);
    sub_140af1ff0(e, 0xf8);
}

// Deletes a fresh allocation if the constructor throws.
struct NewGuard {
    void* p;
    std::uint64_t n;
    ~NewGuard() {
        if (p != nullptr) sub_140af1ff0(p, n);
    }
};

void* NewComponent(std::uint64_t n, void (*ctor)(void*)) {
    void* p = sub_140af2030(n);
    NewGuard g{p, n};
    ctor(p);
    g.p = nullptr;
    return p;
}

void* NewEntity(Str& name, const char* lit) {
    void* p = sub_140af2030(0xf8);
    StrLit(name, lit);
    NewGuard g{p, 0xf8};
    sub_1405ea620(p, &name.s);
    g.p = nullptr;
    return p;
}

// Variant::Set + (*m_pSig_onChanged)(this): type at +0, value at +0x10,
// signal pointer at +0x40 (signal impl at +8 of it).
inline void SetVarVec2(void* db, Str& name, Vec2 v) {
    char* var = static_cast<char*>(sub_1405cfad0(db, &name.s));
    void* sig = *reinterpret_cast<void**>(var + 0x40);
    *reinterpret_cast<std::int32_t*>(var) = 3;
    *reinterpret_cast<Vec2*>(var + 0x10) = v;
    if (sig != nullptr) sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(sig) + 8), var);
}

inline void SetVarU32(void* db, Str& name, std::uint32_t v) {
    char* var = static_cast<char*>(sub_1405cfad0(db, &name.s));
    void* sig = *reinterpret_cast<void**>(var + 0x40);
    *reinterpret_cast<std::int32_t*>(var) = 5;
    *reinterpret_cast<std::uint32_t*>(var + 0x10) = v;
    if (sig != nullptr) sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(sig) + 8), var);
}

// sp_counted_base (vtable +0, use_count +8, weak_count +0xc)
inline void CallDestroy(void* pn) {
    void** vt = *static_cast<void***>(pn);
    auto destroy = reinterpret_cast<void (*)(void*)>(vt[3]);
    if (destroy == &sub_1400014a0)
        reinterpret_cast<void (*)(void*)>(vt[1])(pn);
    else
        destroy(pn);
}

inline void WeakReleaseInline(void* pn) {
    if (pn == nullptr) return;
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(static_cast<char*>(pn) + 0xc), 1,
                           __ATOMIC_SEQ_CST) != 0)
        return;
    CallDestroy(pn);
}

inline void SharedReleaseInline(void* pn) {
    if (pn == nullptr) return;
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(static_cast<char*>(pn) + 0x8), 1,
                           __ATOMIC_SEQ_CST) != 0)
        return;
    GB_VCALL(void(void*), pn, 0x10)(pn);  // dispose
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(static_cast<char*>(pn) + 0xc), 1,
                           __ATOMIC_SEQ_CST) != 0)
        return;
    CallDestroy(pn);
}

// boost::function1<void, VariantList*> holding
// bind(&Menu::fn, this, _1) (trivially copyable small functor, vtable | 1).
struct BoostFunction {
    std::uintptr_t vtable;
    void* fn;        // member function pointer: ptr
    std::uint64_t adj;  //                         this adjustment
    void* obj;
};
static_assert(sizeof(BoostFunction) == 0x20, "boost::function1 layout");

inline void FunctionDestroy(BoostFunction* f) {
    std::uintptr_t vt = f->vtable;
    if (vt != 0 && (vt & 1) == 0) {
        using Manager = void (*)(void*, void*, std::int32_t);
        Manager mgr = *reinterpret_cast<Manager*>(vt & ~static_cast<std::uintptr_t>(1));
        if (mgr != nullptr) mgr(&f->fn, &f->fn, 2);  // destroy_functor_tag
    }
}

// signals2::slot<void(VariantList*)>: tracked vector (+0..+0x17), function (+0x18)
struct Slot {
    alignas(16) unsigned char b[0x38];
    ~Slot() { sub_1400040b0(b); }
};

// Inlined slot construction: slot(bind(fn, self, _1)).track(*self)
void BuildSlot(Slot& slot, void (*fn)(void*, void*), void* self) {
    BoostFunction tmp;
    tmp.adj = 0;
    tmp.fn = reinterpret_cast<void*>(fn);
    tmp.obj = self;
    tmp.vtable = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140bd57e0)) | 1;
    for (int i = 0; i < 0x20; ++i) slot.b[i] = 0;
    sub_1400ab140(&tmp, slot.b + 0x18);
    FunctionDestroy(&tmp);
    // track the trackable at self+0: weak_ptr copy of its shared_ptr
    struct {
        std::int32_t which;
        std::int32_t pad;
        void* px;
        void* pn;
    } tracked;
    void* px = F<void*>(self, 0x0);
    void* pn = F<void*>(self, 0x8);
    if (pn != nullptr)
        __atomic_add_fetch(reinterpret_cast<std::int32_t*>(static_cast<char*>(pn) + 0xc), 1,
                           __ATOMIC_SEQ_CST);
    tracked.which = 0;
    tracked.px = px;
    tracked.pn = pn;
    sub_140088600(slot.b, &tracked);
    sub_140088570(&tracked);
}

// Variant (0x48 bytes); destroyed with Variant::~Variant.
struct VariantHolder {
    alignas(16) unsigned char b[0x48];
    ~VariantHolder() { sub_140622750(b); }
};

// VariantList: 8 Variants of 0x48 bytes, destroyed last to first.
struct VariantListHolder {
    alignas(16) unsigned char b[8 * 0x48];
    bool live = false;
    ~VariantListHolder() {
        if (!live) return;
        unsigned char* v = b + 8 * 0x48;
        do {
            v -= 0x48;
            sub_140622750(v);
        } while (v != b);
    }
};

// boost::signals2::connection (weak_ptr<connection_body_base>)
struct Connection {
    void* px;
    void* pn;
};

// signals2::detail::garbage_collecting_lock<mutex> on the stack:
// auto_buffer<shared_ptr<void>, store_n_objects<10>> + unique_lock.
struct GcLock {
    alignas(16) unsigned char storage[10 * 0x10];
    std::uint64_t capacity;
    unsigned char* buffer;
    std::uint64_t size;
    void* mutex;
    ~GcLock() {
        LeaveCriticalSection(mutex);
        unsigned char* buf = buffer;
        if (buf == nullptr) return;
        if (size != 0) {
            unsigned char* first = buf - 0x10;
            unsigned char* last = buf + (size - 1) * 0x10;
            if (first < last) {
                unsigned char* it = last;
                do {
                    SharedReleaseInline(*reinterpret_cast<void**>(it + 8));
                    it -= 0x10;
                } while (first < it);
            }
            buf = buffer;
        }
        if (capacity > 10) sub_140af1ff0(buf, capacity << 4);
    }
};
static_assert(offsetof(GcLock, capacity) == 0xa0 && offsetof(GcLock, mutex) == 0xb8,
              "garbage_collecting_lock layout");

// Inlined basic_string(const char*) construction (s->p already points to s->buf).
void InlineConstruct(RawStr* s, const char* src) {
    if (src == nullptr)
        sub_140b99940(GB_GP(const char, 0x140bd45d0));  // "basic_string: construction from null is not valid"
    std::uint64_t n = strlen(src);
    std::uint64_t len = n;
    char* d;
    if (n > 0xf) {
        d = sub_140ad2550(s, &len, 0);
        s->p = d;
        s->cap = len;
        memcpy(d, src, n);
        d = s->p;
    } else if (n == 1) {
        s->buf[0] = *src;
        d = s->buf;
    } else if (n == 0) {
        d = s->buf;
    } else {
        memcpy(s->buf, src, n);
        d = s->p;
    }
    d[len] = 0;
    s->len = len;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1400fb8b0
RawStr* AboutMenu_GetStateJson(RawStr* result, void* self) {
    if (F<void*>(self, 0x28) == nullptr) {
        char alloc;
        sub_140075c40(result, GB_GP(const char, 0x140bd4af4), &alloc);
        return result;
    }

    // std::ostringstream laid out as in the binary (0x178 bytes):
    //   +0x00 ostream vptr, +0x08 stringbuf (vptr, 6 pointers, locale +0x40,
    //   mode +0x48, string +0x50), +0x70 basic_ios (virtual base)
    alignas(16) unsigned char os[0x178];
    char* const sbVt = GB_G(char*, 0x140d08f30) + 0x10;  // basic_streambuf<char> vtable
    char* const vt = GB_G(char*, 0x140d08cf0);           // basic_ostringstream<char> vtable group
    void* ios = os + 0x70;
    sub_140ae79c0(ios);
    for (int i = 0x148; i < 0x178; ++i) os[i] = 0;
    char* const iosVt = GB_G(char*, 0x140d092a0) + 0x10;  // basic_ios<char> vtable
    *reinterpret_cast<char**>(os + 0x70) = iosVt;
    char* const* vtt = reinterpret_cast<char* const*>(GB_G(char*, 0x140d07dd0));
    char* const ostVt = vtt[1];
    char* const ostIosVt = vtt[2];
    *reinterpret_cast<char**>(os + 0x00) = ostVt;
    std::int64_t vbase = *reinterpret_cast<std::int64_t*>(ostVt - 0x18);
    *reinterpret_cast<char**>(os + vbase) = ostIosVt;
    {
        struct Pad1 {
            unsigned char* os;
            char* iosVt;
            bool on;
            ~Pad1() {
                if (!on) return;
                *reinterpret_cast<char**>(os + 0x70) = iosVt;
                sub_140ae7a60(os + 0x70);
            }
        } pad1{os, iosVt, true};
        sub_140ae89c0(os + vbase, nullptr);
        pad1.on = false;
    }
    *reinterpret_cast<char**>(os + 0x70) = vt + 0x40;
    *reinterpret_cast<char**>(os + 0x00) = vt + 0x18;
    *reinterpret_cast<char**>(os + 0x08) = sbVt;
    for (int i = 0x10; i < 0x40; ++i) os[i] = 0;
    sub_140ace190(os + 0x40);
    RawStr* sbStr = reinterpret_cast<RawStr*>(os + 0x50);
    *reinterpret_cast<std::int32_t*>(os + 0x48) = 0x10;  // ios_base::out
    sbStr->p = sbStr->buf;
    sbStr->buf[0] = 0;
    sbStr->len = 0;
    *reinterpret_cast<char**>(os + 0x08) = GB_G(char*, 0x140d08cc0) + 0x10;  // basic_stringbuf<char> vtable
    {
        struct Pad3 {
            unsigned char* os;
            char* sbVt;
            char* ostVt;
            char* ostIosVt;
            char* iosVt;
            bool on;
            ~Pad3() {
                if (!on) return;
                sub_140acf650(reinterpret_cast<RawStr*>(os + 0x50));
                *reinterpret_cast<char**>(os + 0x08) = sbVt;
                sub_140ace280(os + 0x40);
                *reinterpret_cast<char**>(os + 0x00) = ostVt;
                std::int64_t vb = *reinterpret_cast<std::int64_t*>(ostVt - 0x18);
                *reinterpret_cast<char**>(os + vb) = ostIosVt;
                *reinterpret_cast<char**>(os + 0x70) = iosVt;
                sub_140ae7a60(os + 0x70);
            }
        } pad3{os, sbVt, ostVt, ostIosVt, iosVt, true};
        sub_140ae89c0(ios, os + 0x08);
        pad3.on = false;
    }

    {
        struct PadOss {
            unsigned char* os;
            bool on;
            ~PadOss() {
                if (on) sub_140ae3bf0(os);
            }
        } padOss{os, true};

        sub_140aeb180(os, GB_GP(const char, 0x140bd4af7), 14);
        std::uint32_t now = sub_1400eeb70();
        void* o = sub_140a8cca0(os, now - F<std::uint32_t>(self, 0x60));
        sub_140aeb180(o, GB_GP(const char, 0x140bd4b06), 10);
        Vec2 v;
        sub_1405faaa0(&v, F<void*>(self, 0x28));
        o = sub_140a8c550(o, static_cast<double>(v.x));
        sub_140aeb180(o, GB_GP(const char, 0x140bd4b11), 13);
        Vec2 v2;
        sub_1405faaa0(&v2, F<void*>(self, 0x40));
        o = sub_140a8c550(o, static_cast<double>(v2.y));
        sub_140aeb180(o, GB_GP(const char, 0x140bd4b1f), 19);
        Vec2 v3;
        sub_1405fa930(&v3, F<void*>(self, 0x38));
        o = sub_140a8c550(o, static_cast<double>(v3.y));
        sub_140aeb180(o, GB_GP(const char, 0x140bd4b33), 10);
        Vec2 v4;
        sub_1405faaa0(&v4, F<void*>(self, 0x48));
        o = sub_140a8c550(o, static_cast<double>(v4.y));
        sub_140aeb180(o, GB_GP(const char, 0x140bd4b3e), 9);
        if (F<void*>(self, 0x30) != nullptr)
            sub_140aeb180(o, GB_GP(const char, 0x140bd4aef), 4);
        else
            sub_140aeb180(o, GB_GP(const char, 0x140bd4ae9), 5);
        sub_140aeb180(o, GB_GP(const char, 0x140bd4b48), 1);

        // result = oss.str()
        result->buf[0] = 0;
        result->p = result->buf;
        result->len = 0;
        {
            struct PadRes {
                RawStr* r;
                bool on;
                ~PadRes() {
                    if (on) sub_140acf650(r);
                }
            } padRes{result, true};
            char* pptr = *reinterpret_cast<char**>(os + 0x30);
            if (pptr != nullptr) {
                char* egptr = *reinterpret_cast<char**>(os + 0x20);
                char* pbase = *reinterpret_cast<char**>(os + 0x28);
                char* end = pptr;
                if (egptr >= pptr) end = egptr;
                if (egptr == nullptr) end = pptr;
                sub_140acf670(result, 0, 0, pbase, static_cast<std::uint64_t>(end - pbase));
            } else {
                sub_140ad2440(result, sbStr);
            }
            padRes.on = false;
        }
        padOss.on = false;
    }

    // inlined ~basic_ostringstream()
    *reinterpret_cast<char**>(os + 0x00) = vt + 0x18;
    *reinterpret_cast<char**>(os + 0x70) = vt + 0x40;
    if (sbStr->p != sbStr->buf) sub_140af1ff0(sbStr->p, sbStr->cap + 1);
    *reinterpret_cast<char**>(os + 0x08) = GB_G(char*, 0x140d08f30) + 0x10;
    sub_140ace280(os + 0x40);
    std::int64_t vb = *reinterpret_cast<std::int64_t*>(ostVt - 0x18);
    *reinterpret_cast<char**>(os + 0x00) = ostVt;
    *reinterpret_cast<char**>(os + vb) = ostIosVt;
    *reinterpret_cast<char**>(os + 0x70) = GB_G(char*, 0x140d092a0) + 0x10;
    sub_140ae7a60(os + 0x70);
    return result;
}

// ---------------------------------------------------------------------------
// 0x1400fbd40
void AboutMenu_Init(void* self, bool popup) {
    // ---- tear down the previous entities ----
    void* p30 = F<void*>(self, 0x30);
    bool teardown = false;
    if (p30 != nullptr) {
        teardown = true;
        sub_1400f98c0(self, p30);
    } else if (F<void*>(self, 0x28) != nullptr) {
        teardown = true;
        sub_1400f98c0(self, F<void*>(self, 0x28));
    }
    if (teardown) {
        void* e = F<void*>(self, 0x30);
        F<void*>(self, 0x30) = nullptr;
        if (e != nullptr) DeleteEntity(e);
    }
    char* begin = F<char*>(self, 0x10);
    char* end = F<char*>(self, 0x18);
    if (begin != end) {
        for (char* it = begin; it != end; it += 0x10) {
            void* e = *reinterpret_cast<void**>(it);
            if (e != nullptr) DeleteEntity(e);
        }
        F<char*>(self, 0x18) = begin;
        teardown = true;
    }
    if (teardown) {
        void* e = F<void*>(self, 0x28);
        F<void*>(self, 0x28) = nullptr;
        if (e != nullptr) DeleteEntity(e);
    }

    F<std::int32_t>(self, 0x70) = 0;
    std::uint32_t tick = sub_1400eeb70();
    F<std::int32_t>(self, 0x6c) = 0;
    F<std::uint32_t>(self, 0x60) = tick;

    Str s1b0, s200, s190, s170;

    // ---- root ----
    StrLit(s1b0, GB_GP(const char, 0x140bd4b50));  // "interface/large/generic_menu.rttex"
    StrLit(s200, GB_GP(const char, 0x140bd4b73));  // "AboutMenu"
    {
        void* root = sub_1405f0f30(s200.s.p, s200.s.len, &s1b0.s);
        void* old = F<void*>(self, 0x28);
        F<void*>(self, 0x28) = root;
        if (old != nullptr) DeleteEntity(old);
    }
    s200.Dispose();
    s1b0.Dispose();
    {
        Vec2 sz{static_cast<float>(ScreenW()), static_cast<float>(ScreenH())};
        sub_1405f5e80(F<void*>(self, 0x28), &sz);
    }

    // ---- scroll ----
    {
        void* parent = F<void*>(self, 0x28);
        void* ent = NewEntity(s200, GB_GP(const char, 0x140bd4b7d));  // "scroll"
        F<void*>(self, 0x38) = sub_1405e9280(parent, ent);
        s200.Dispose();
    }
    Vec2 pos;
    sub_1405c4790(&pos);
    {
        char* scroll = F<char*>(self, 0x38);
        StrLit(s200, GB_GP(const char, 0x140bd4adb));  // "pos2d"
        SetVarVec2(scroll + 0x78, s200, pos);
        s200.Dispose();
    }
    {
        char* scroll = F<char*>(self, 0x38);
        StrLit(s200, GB_GP(const char, 0x140bd4b84));  // "size2d"
        float h = static_cast<float>(ScreenH());
        float w = static_cast<float>(ScreenW());
        float t = static_cast<float>(static_cast<std::int32_t>(48.0f * h));
        Vec2 sz;
        sz.x = w - pos.x;
        sz.y = (h - t / 320.0f) - pos.y;
        SetVarVec2(scroll + 0x78, s200, sz);
        s200.Dispose();
    }
    {
        void* scroll = F<void*>(self, 0x38);
        void* comp = NewComponent(0xd8, reinterpret_cast<void (*)(void*)>(&sub_1406160c0));
        sub_1405e92c0(scroll, comp);
    }
    {
        char* scroll = F<char*>(self, 0x38);
        StrLit(s200, GB_GP(const char, 0x140bd4525));  // "color"
        SetVarU32(scroll + 0x78, s200, 0xffe1a4ffu);
        s200.Dispose();
    }
    char* scrollComp;
    {
        void* scroll = F<void*>(self, 0x38);
        void* comp = NewComponent(0x158, reinterpret_cast<void (*)(void*)>(&sub_14060f480));
        scrollComp = static_cast<char*>(sub_1405e92c0(scroll, comp));
    }
    {
        void* scroll = F<void*>(self, 0x38);
        void* comp = NewComponent(0xc0, reinterpret_cast<void (*)(void*)>(&sub_1406065a0));
        sub_1405e92c0(scroll, comp);
    }
    StrLit(s200, GB_GP(const char, 0x140bd4b8b));  // "fingerTracking"
    SetVarU32(scrollComp + 0x40, s200, 1);
    s200.Dispose();
    {
        void* scroll = F<void*>(self, 0x38);
        void* comp = NewComponent(0xe0, reinterpret_cast<void (*)(void*)>(&sub_1403a51a0));
        sub_1405e92c0(scroll, comp);
    }
    {
        void* scroll = F<void*>(self, 0x38);
        void* ent = NewEntity(s200, GB_GP(const char, 0x140bd4b9a));  // "scroll_child"
        F<void*>(self, 0x40) = sub_1405e9280(scroll, ent);
        s200.Dispose();
    }
    {
        void* scroll = F<void*>(self, 0x38);
        void* comp = NewComponent(0xd0, reinterpret_cast<void (*)(void*)>(&sub_14060f300));
        sub_1405e92c0(scroll, comp);
    }

    std::uint32_t font13, font20;   // [rsp+0x64], [rsp+0x60]
    float scale13, scale20;         // [rsp+0x5c], [rsp+0x58]
    sub_1405f2ba0(&font13, &scale13, 13.0f);
    sub_1405f2ba0(&font20, &scale20, 20.0f);

    // ---- "About" title ----
    StrLit(s1b0, GB_GP(const char, 0x140bd4ba7));  // "About"
    StrLit(s200, GB_GP(const char, 0x140bd4bad));  // "Title"
    void* ent = sub_1405f63c0(F<void*>(self, 0x40), s200.s.p, s200.s.len, 5.0f, 0.0f, &s1b0.s);
    s200.Dispose();
    s1b0.Dispose();
    sub_1405f2600(ent, 1, scale13);

    float x0, pad, sizeX, sizeY;    // xmm9, xmm7, xmm13, xmm6
    {
        float w = static_cast<float>(ScreenW());
        float a = 5.0f * w;
        float b = w * 434.0f;
        x0 = static_cast<float>(static_cast<std::int32_t>(a)) / 480.0f;
        float h = static_cast<float>(ScreenH());
        float c = h * 20.0f;
        float d = h * 200.0f;
        pad = static_cast<float>(static_cast<std::int32_t>(c)) / 320.0f;
        sizeY = static_cast<float>(static_cast<std::int32_t>(d));
        sizeX = static_cast<float>(static_cast<std::int32_t>(b)) / 480.0f;
    }

    // ---- introduction text ----
    Str s90;
    StrLit(s200, GB_GP(const char, 0x140bd4bb3));  // "Growbuildo"
    sizeY = sizeY / 320.0f;
    AppendMove(s1b0, &s200.s, GB_GP(const char, 0x140bd4bbe), 3);   // "`w "
    AppendMove(s190, &s1b0.s, GB_GP(const char, 0x140bd4bc2), 6);   // "V2.717"
    AppendMove(s170, &s190.s, GB_GP(const char, 0x140bd4bd0), 123);  // " ``\n`6Growbuildo (By GTPS Cloud)``..."
    AppendMove(s90, &s170.s, GB_GP(const char, 0x140bd4c4c), 20);   // "`6Important links:"
    Vec2 boxSize{sizeX, sizeY};
    s170.Dispose();
    s190.Dispose();
    s1b0.Dispose();
    s200.Dispose();

    float textScale = scale20;
    sub_1400883a0(&s1b0.s, s90.s.p, s90.s.len);
    Vec2 introPos;
    introPos.x = x0;
    introPos.y = static_cast<float>(static_cast<std::int32_t>(static_cast<float>(ScreenH()) * 50.0f)) / 320.0f;
    {
        Vec2 sz = boxSize;
        StrLit(s200, GB_GP(const char, 0x140bd4c61));  // "Introduction"
        ent = sub_1405f6680(F<void*>(self, 0x40), s200.s.p, s200.s.len, &introPos, &sz, &s1b0.s,
                            textScale, 0);
    }
    s200.Dispose();
    s1b0.Dispose();
    sub_1405f2600(ent, font20, scale20);
    Vec2 p;
    sub_1405faaa0(&p, ent);
    float y = p.y;
    Vec2 sz;
    sub_1405fa930(&sz, ent);
    std::int32_t W = ScreenW();
    std::int32_t H = ScreenH();
    y = y + sz.y;
    y = y + pad;
    float k;
    if (W > 480) {
        k = 95.0f;
        if (W != 800 && H != 480) k = 50.0f;
    } else {
        k = 50.0f;
        if (H <= 480) k = 95.0f;
    }
    float line = static_cast<float>(static_cast<std::int32_t>(static_cast<float>(H) * k)) / 320.0f;
    sub_1400f68c0(self, GB_GP(const char, 0x140bd4ccc), GB_GP(const char, 0x140bd4c70), y);  // "seth"
    line = line + pad;
    y = y + line;
    sub_1400f68c0(self, GB_GP(const char, 0x140bd44ed), GB_GP(const char, 0x140bd4cd8), y);  // "hommel"
    float cy = line + y;

    // ---- link buttons (table at 0x140bd5a40: {name, text, ...}, stride 0x20) ----
    const char* const* tab = GB_GP(const char* const, 0x140bd5a40);
    const char* const* const tabEnd = GB_GP(const char* const, 0x140bd5b00);
    do {
        void* btn;
        {
            Str text;   // [rsp+0x1b0]
            InlineConstruct(&text.s, tab[1]);
            Str name;   // [rsp+0x200]
            InlineConstruct(&name.s, tab[0]);
            btn = sub_1405f7ba0(F<void*>(self, 0x40), &name.s, x0, cy, text.s.p, text.s.len);
        }
        sub_1405f2600(btn, font20, scale20);
        sub_1400f84f0(btn,
                      static_cast<float>(static_cast<std::int32_t>(static_cast<float>(ScreenH()) * 20.0f)) / 768.0f,
                      scale20, font20);
        sub_1405f29c0(btn, 150);
        {
            Str fname;  // [rsp+0x190] "OnButtonSelected" (16 chars, inline construction)
            std::uint64_t cap = 0x10;
            char* q = sub_140ad2550(&fname.s, &cap, 0);
            fname.s.p = q;
            fname.s.cap = cap;
            const unsigned char* src = GB_GP(const unsigned char, 0x140bd5b10);
            for (int i = 0; i < 16; ++i) q[i] = static_cast<char>(src[i]);
            fname.s.p[cap] = 0;
            fname.s.len = cap;
            char* fobj = static_cast<char*>(sub_1405cff00(static_cast<char*>(btn) + 0x78, &fname.s));
            Slot slot;
            BuildSlot(slot, &sub_1400fe6e0, self);
            char* impl = *reinterpret_cast<char**>(fobj + 0x18);
            Connection conn;
            {
                GcLock lock;
                lock.capacity = 10;
                lock.buffer = lock.storage;
                lock.size = 0;
                lock.mutex = *reinterpret_cast<void**>(impl + 0x18);
                EnterCriticalSection(lock.mutex);
                sub_14009f950(&conn, impl, &lock, slot.b);
            }
            WeakReleaseInline(conn.pn);
        }
        Vec2 bs;
        sub_1405fa930(&bs, btn);
        tab += 4;
        cy = cy + (bs.y + pad);
    } while (tabEnd != tab);

    // ---- credits ----
    StrLit(s1b0, GB_GP(const char, 0x140bd4d1e));  // "Credits"
    StrLit(s200, GB_GP(const char, 0x140bd4d26));  // "CreditsTitle"
    ent = sub_1405f63c0(F<void*>(self, 0x40), s200.s.p, s200.s.len, 5.0f, cy, &s1b0.s);
    s200.Dispose();
    s1b0.Dispose();
    sub_1405f2600(ent, 1, scale13);
    {
        Vec2 ts;
        sub_1405fa930(&ts, ent);
        pad = pad + ts.y;
        pad = pad + cy;
    }
    float y2 = pad;
    Str sH, sW;
    sub_140001520(&sH.s, ScreenH());
    sub_140001520(&sW.s, ScreenW());
    Str s70;
    {
        Str s130, s110, sd0, sb0;
        StrLit(s200, GB_GP(const char, 0x140bd4d38));  // soundtrack credits
        AppendMove(s1b0, &s200.s, GB_GP(const char, 0x140bd4e30), 77);    // FMOD
        AppendMove(s190, &s1b0.s, GB_GP(const char, 0x140bd4e80), 354);   // icons / thanks / Proton
        AppendMove(s170, &s190.s, GB_GP(const char, 0x140bd4fe3), 21);    // "Screen resolution: `w"
        sub_140077ea0(&s130.s, &s170.s, &sW.s);
        AppendMove(s110, &s130.s, GB_GP(const char, 0x140bd4ff9), 8);     // "`` by `w"
        sub_140077ea0(&sd0.s, &s110.s, &sH.s);
        AppendMove(sb0, &sd0.s, GB_GP(const char, 0x140bd5002), 4);      // "``\n\n"
        AppendMove(s70, &sb0.s, GB_GP(const char, 0x140bd4608), 1157);   // ENet license
        sb0.Dispose();
        sd0.Dispose();
        s110.Dispose();
        s130.Dispose();
        s170.Dispose();
        s190.Dispose();
        s1b0.Dispose();
        s200.Dispose();
        sW.Dispose();
        sH.Dispose();
    }
    textScale = scale20;
    sub_1400883a0(&s1b0.s, s70.s.p, s70.s.len);
    StrLit(s200, GB_GP(const char, 0x140bd4d1e));  // "Credits"
    {
        Vec2 csize{sizeX, sizeY};
        Vec2 cpos{x0, y2};
        ent = sub_1405f6680(F<void*>(self, 0x40), s200.s.p, s200.s.len, &cpos, &csize, &s1b0.s,
                            textScale, 0);
    }
    s200.Dispose();
    s1b0.Dispose();
    sub_1405f2600(ent, font20, scale20);

    // ---- fade in: VariantList(Variant(Entity* root)) ----
    VariantListHolder vl;
    {
        VariantHolder v;
        unsigned char* vb = v.b;
        vb[0x30] = 0;
        *reinterpret_cast<void**>(vb + 0x20) = vb + 0x30;
        *reinterpret_cast<std::uint64_t*>(vb + 0x28) = 0;
        *reinterpret_cast<std::uint64_t*>(vb + 0x40) = 0;
        *reinterpret_cast<std::int32_t*>(vb + 0x00) = 6;  // TYPE_ENTITY
        *reinterpret_cast<void**>(vb + 0x08) = F<void*>(self, 0x28);
        sub_1400f39b0(vl.b, vb);
        vl.live = true;
    }
    sub_1405f22e0(vl.b);

    // ---- Back button ----
    StrLit(s190, GB_GP(const char, 0x140bd5007));  // "Back"
    float backY;
    {
        float h = static_cast<float>(ScreenH());
        float t = 40.0f * h;
        backY = h - static_cast<float>(static_cast<std::int32_t>(t)) / 320.0f;
    }
    StrLit(s1b0, GB_GP(const char, 0x140bd5007));  // "Back"
    F<void*>(self, 0x48) = sub_1405f7ba0(F<void*>(self, 0x28), &s1b0.s, x0, backY, s190.s.p, s190.s.len);
    s1b0.Dispose();
    s190.Dispose();
    sub_1405f2600(F<void*>(self, 0x48), font13, scale13);
    float bscale = sub_1405c47e0(20.0f);
    sub_1400f84f0(F<void*>(self, 0x48), bscale, scale13, font13);
    sub_1405f29c0(F<void*>(self, 0x48), 150);
    {
        char* back = F<char*>(self, 0x48);
        StrLit(s170, GB_GP(const char, 0x140bd500c));  // "OnButtonSelected"
        char* fobj = static_cast<char*>(sub_1405cff00(back + 0x78, &s170.s));
        {
            Slot slot;
            BuildSlot(slot, &sub_1400fe6e0, self);
            Connection conn;
            sub_14008b3b0(&conn, *reinterpret_cast<void**>(fobj + 0x18), slot.b);
            if (conn.pn != nullptr) sub_140001ae0(conn.pn);
        }
        s170.Dispose();
    }
    {
        char* app = static_cast<char*>(sub_140008d50());
        Slot slot;
        BuildSlot(slot, &sub_1400fb290, self);
        std::int32_t at = 1;
        Connection conn;
        sub_140097750(&conn, *reinterpret_cast<void**>(app + 0x10), &at, slot.b);
        char* member = static_cast<char*>(self) + 0x98;
        sub_140006e40(member);
        sub_140001cf0(member, &conn);
        if (conn.pn != nullptr) sub_140001ae0(conn.pn);
    }

    if (popup)
        sub_1405ed760(F<void*>(self, 0x28), 1);
    else
        F<std::int32_t>(self, 0x60) -= 500;
    // vl, s70, s90 are destroyed here in this order (as in the binary)
}

}  // namespace proton

GB_HOOK(0x1400fb8b0, proton::AboutMenu_GetStateJson)
GB_HOOK(0x1400fbd40, proton::AboutMenu_Init)
