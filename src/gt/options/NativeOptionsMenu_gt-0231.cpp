// Batch gt-0231 (0x14032a580 .. 0x14032cfb0): NativeOptionsMenu keyboard
// editor (BuildKeyboardEditor), its std::function managers/invokers and
// helpers.  Translated from the original machine code
// (rebuild-asm/text/chunks/14032a580.asm) with Hex-Rays as a hint.
//
// Names: the RTTI typeinfo strings of the lambdas are
// "NativeOptionsMenu::BuildKeyboardEditor(void)::{lambda(void)#N}"; the
// layout of NativeOptionsMenu itself is not owned by any header yet, so the
// object is accessed through GB_FIELD with documented offsets.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140104e60(const char* name, void* out_a, void* out_b);
void sub_1405f0550(void* ent);
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);          // operator new(size_t)
void sub_140075c40(void* str, const char* s, void* alloc);  // std::string(const char*, alloc)
void* sub_1405f63c0(void* parent, const char* p, std::uint64_t n, float x, float y, void* text);
void sub_1405f2600(void* ent, std::int32_t v, float f);
void* sub_1405fa930(float* out, void* ent);
void sub_1405fab70(void* ent, const float* v);
void sub_1405faa00(void* ent, const float* v);
char* sub_1405e98f0(void* ent, void* name);
void* sub_1405cfad0(void* db, void* name);
void sub_140088ca0(void* sig, void* variant);
char* sub_1405f6de0(void* parent, const float* rect, std::int32_t v);
void sub_140ad2440(void* dst, const void* src);  // string::_M_assign
void sub_1406160c0(void* comp);
void sub_1406026b0(void* comp);
void sub_140ae6730(void* node, void* list);       // _List_node_base::_M_hook
void sub_1405f1a00(void* ent, std::int32_t v);
void sub_14031ecd0(void* ent, void* fn);
void* sub_14031ea40(void* parent, const char* name, const float* pos, void* text, float f0, float f1);
void sub_1400f39b0(void* list, void* variant);
void sub_140622750(void* variant);                // Variant destructor
void sub_1405f22e0(void* list);
char* sub_140008d50();
char* sub_14062d8d0(std::int32_t id, void* mgr);
void sub_140327f20(void* out, std::uint64_t i);
void sub_14031f640(void* closure, void* label, std::int32_t idx, float f, const char* name, void* fn,
                   std::uint32_t color);
void sub_140328170(void* self);
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
[[noreturn]] void sub_140b99940(const char* msg);                       // __throw_logic_error
void sub_140acf650(void* str);                                          // string::_M_dispose
void sub_140250ee0(void* set, const std::uint32_t* key);
void* sub_140aec890(void* node, void* header);    // _Rb_tree_rebalance_for_erase
void sub_14008d190(void* target, void* list);
void sub_140103f10(void* self, void* ent);

// Original entries referenced by address (std::function manager/invoker).
std::uint64_t sub_14032d5f0(void*);
std::uint64_t sub_14032d680(void*);
std::uint64_t sub_14032d7a0(void*);
std::uint64_t sub_14032d730(void*);
std::uint64_t sub_14032dd00(void*);
std::uint64_t sub_14032dd10(void*);
std::uint64_t sub_14032c7c0(void*);
std::uint64_t sub_14032dda0(void*);
std::uint64_t sub_14032c850(void*);
}

namespace gt::options {
namespace {

#define F(T, off) GB_FIELD(T, self, off)

// libstdc++ __cxx11::basic_string<char> as stored on the stack.
struct LStr {
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(LStr) == 0x20);

// Inline _M_dispose as the original emits it on the normal path; on unwind
// the original calls _M_dispose (sub_140acf650), which does the same.
inline void DisposeStr(LStr* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

struct StrScope {
    LStr s;
    bool live = false;
    ~StrScope() {
        if (live) DisposeStr(&s);
    }
    void Done() {
        live = false;
        DisposeStr(&s);
    }
};

// Out-of-line std::string(const char*, const allocator&).
inline void CtorStr(StrScope& st, const char* lit, void* alloc) {
    sub_140075c40(&st.s, lit, alloc);
    st.live = true;
}

// Inlined std::string(const char*): null check, strlen, _M_create for long.
inline void CtorFromCStr(StrScope& st, const char* src) {
    st.s.ptr = st.s.buf;
    if (src == nullptr) sub_140b99940(GB_GP(const char, 0x140c246b8));
    std::uint64_t n = std::strlen(src);
    char* d;
    if (n > 15) {
        d = sub_140ad2550(&st.s, &n, 0);
        st.s.ptr = d;
        st.s.cap = n;
        std::memcpy(d, src, n);
    } else {
        d = st.s.buf;
        if (n == 1)
            d[0] = src[0];
        else if (n != 0)
            std::memcpy(d, src, n);
    }
    st.live = true;
    st.s.len = n;
    d[n] = 0;
}

// Inlined short-literal construction (immediate stores in the original).
inline void CtorShort(StrScope& st, const char* lit, std::uint64_t n) {
    st.s.ptr = st.s.buf;
    std::memcpy(st.s.buf, lit, n);
    st.s.buf[n] = 0;
    st.s.len = n;
    st.live = true;
}

// Inlined copy constructor (copies len + 1 bytes including the NUL).
inline void CopyStr(StrScope& st, const LStr* src) {
    st.s.ptr = st.s.buf;
    std::uint64_t n = src->len;
    char* d = st.s.buf;
    if (n > 15) {
        d = sub_140ad2550(&st.s, &n, 0);
        st.s.ptr = d;
        st.s.cap = n;
    }
    if (n == 0)
        d[0] = src->ptr[0];
    else
        std::memcpy(d, src->ptr, n + 1);
    st.s.len = n;
    st.live = true;
}

// Proton Variant (0x48 bytes): type, 24 data bytes (value at +0x10),
// std::string, onChanged signal pointer.
struct VariantRaw {
    std::int32_t type;
    std::uint8_t unknown_4[4];
    std::uint8_t data[24];
    LStr str;
    void* sig;
};
static_assert(sizeof(VariantRaw) == 0x48);
static_assert(offsetof(VariantRaw, str) == 0x20);
static_assert(offsetof(VariantRaw, sig) == 0x40);

inline void InitVariant(VariantRaw* v) {
    v->str.ptr = v->str.buf;
    v->str.buf[0] = 0;
    v->str.len = 0;
    v->sig = nullptr;
}

inline void NotifyVariant(VariantRaw* v) {
    void* sig = v->sig;
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 8), v);
}

// Variant::operator= as inlined: type, 24 data bytes, string, signal.
inline void AssignVariantData(VariantRaw* dst, const VariantRaw* src) {
    std::memcpy(dst->data, src->data, 24);
    sub_140ad2440(&dst->str, &src->str);
    NotifyVariant(dst);
}

// std::function<...> object (32 bytes): 16-byte local functor storage,
// _M_manager, _M_invoker.
using ManagerFn = std::uint64_t (*)(void*, void*, std::int32_t);
struct FnObj {
    void* self;
    std::uint64_t data;
    ManagerFn mgr;
    void* inv;
};
static_assert(sizeof(FnObj) == 0x20);

struct FnScope {
    FnObj f;
    bool live = false;
    ~FnScope() {
        if (live && f.mgr != nullptr) f.mgr(&f, &f, 3);
    }
    void Done() {
        live = false;
        if (f.mgr != nullptr) f.mgr(&f, &f, 3);
    }
};

// Frees a freshly allocated object if its constructor throws.
struct NewGuard {
    void* p;
    std::uint64_t size;
    bool armed = true;
    ~NewGuard() {
        if (armed) sub_140af1ff0(p, size);
    }
};

// VariantList: 8 Variants, destroyed in reverse.
struct ListScope {
    VariantRaw* l;
    bool live = true;
    ~ListScope() {
        if (live)
            for (int j = 7; j >= 0; --j) sub_140622750(&l[j]);
    }
    void Done() {
        live = false;
        for (int j = 7; j >= 0; --j) sub_140622750(&l[j]);
    }
};

inline float ScreenW() { return static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)); }
inline float ScreenH() { return static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)); }
inline float K(std::uint64_t va) { return GB_G(float, va); }
inline ManagerFn KM(std::uint64_t va) { return GB_G(ManagerFn, va); }

// Entity::AddComponent as inlined: push the component into the entity's
// component list (+0x60, count +0x70) and call its OnAdd (vtable +0x10).
inline void AddComponent(char* ent, void* comp) {
    void* node = sub_140af2030(0x18);
    GB_FIELD(void*, node, 0x10) = comp;
    sub_140ae6730(node, ent + 0x60);
    GB_FIELD(std::uint64_t, ent, 0x70) = GB_FIELD(std::uint64_t, ent, 0x70) + 1;
    GB_VCALL(void(void*, void*), comp, 0x10)(comp, ent);
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x14032a580: functor body (captures the options menu): adds (a3 != 0,
// set::insert) or erases (std::set<uint32> at +0x140) the key a2, then sends
// VariantList(uint32 key, uint32 added, uint32 0, uint32 a4) to the app
// object's signal at +0x118 (sub_14008d190).  No-op for a2 == 0.
void KeyboardEditor_UpdateKey(void** closure, std::uint32_t a2, std::uint8_t a3, std::int32_t a4) {
    std::uint32_t key = a2;
    if (a2 == 0) return;
    char* menu = static_cast<char*>(*closure);
    std::int32_t added;
    if (a3 != 0) {
        sub_140250ee0(menu + 0x140, &key);
        added = 1;
    } else {
        added = 0;
        char* header = menu + 0x148;
        char* x = GB_FIELD(char*, menu, 0x150);
        if (x != nullptr) {
            char* y = header;
            do {
                if (GB_FIELD(std::uint32_t, x, 0x20) < a2) {
                    x = GB_FIELD(char*, x, 0x18);
                } else {
                    y = x;
                    x = GB_FIELD(char*, x, 0x10);
                }
            } while (x != nullptr);
            if (header != y && !(a2 < GB_FIELD(std::uint32_t, y, 0x20))) {
                void* node = sub_140aec890(y, header);
                sub_140af1ff0(node, 0x28);
                GB_FIELD(std::uint64_t, menu, 0x168) = GB_FIELD(std::uint64_t, menu, 0x168) - 1;
            }
        }
    }

    VariantRaw t[4];
    VariantRaw list[8];
    for (int j = 0; j < 4; ++j) {
        InitVariant(&t[j]);
        t[j].type = 5;
    }
    GB_FIELD(std::uint32_t, &t[0], 0x10) = a2;
    GB_FIELD(std::int32_t, &t[1], 0x10) = added;
    GB_FIELD(std::int32_t, &t[2], 0x10) = 0;
    GB_FIELD(std::int32_t, &t[3], 0x10) = a4;
    for (int j = 0; j < 8; ++j) {
        InitVariant(&list[j]);
        if (j != 0) list[j].type = 0;
    }

    struct TempsGuard {
        VariantRaw* t;
        bool armed = true;
        ~TempsGuard() {
            if (armed)
                for (int j = 3; j >= 0; --j) sub_140622750(&t[j]);
        }
    } tg{t};
    ListScope lg{list};

    list[0].type = 5;
    AssignVariantData(&list[0], &t[0]);
    for (int j = 1; j < 4; ++j) {
        list[j].type = t[j].type;
        AssignVariantData(&list[j], &t[j]);
    }
    tg.armed = false;
    for (int j = 3; j >= 0; --j) sub_140622750(&t[j]);

    char* app = sub_140008d50();
    sub_14008d190(GB_FIELD(void*, app, 0x118), list);
    lg.Done();
}

// ---------------------------------------------------------------------------
// 0x14032ac20: NativeOptionsMenu::BuildKeyboardEditor().
void NativeOptionsMenu_BuildKeyboardEditor(char* self) {
    {
        void* e = sub_140104e60(GB_GP(const char, 0x140c247ee), self + 0x508, self + 0x510);
        void* old = F(void*, 0x500);
        F(void*, 0x500) = e;
        if (old != nullptr) {
            sub_1405f0550(old);
            sub_140af1ff0(old, 0xf8);
        }
    }
    void* root = F(void*, 0x500);

    const float h = ScreenH();
    const float w = ScreenW();
    float a = h / K(0x140c24ac8);                       // H / 21
    const std::int32_t i7w = static_cast<std::int32_t>(K(0x140c24b00) * w);
    const std::int32_t i10h = static_cast<std::int32_t>(K(0x140c24b08) * h);
    float b = h - a * K(0x140c24b10);                   // H - a * 4.65
    float c = static_cast<float>(i7w) / K(0x140c24b04); // / 480
    const float d = static_cast<float>(i10h) / K(0x140c24b0c);  // / 320

    void* titleEnt;
    {
        std::uint8_t allocA[1], allocB[1];
        StrScope text, name;
        CtorStr(text, GB_GP(const char, 0x140c247ff), allocA);
        CtorStr(name, GB_GP(const char, 0x140c24811), allocB);
        titleEnt = sub_1405f63c0(root, name.s.ptr, name.s.len, c, d, &text.s);
        name.Done();
        text.Done();
    }
    sub_1405f2600(titleEnt, 1, 0.0f);
    float v2[2];
    sub_1405fa930(v2, titleEnt);
    float yOff = d + v2[1];
    yOff = yOff + K(0x140c24b14) * a;
    v2[0] = c;
    v2[1] = yOff;
    sub_1405fab70(F(void*, 0x508), v2);
    const float sw = w - c * K(0x140c24b30);
    const float sh = (b - yOff) - a * K(0x140c24b34);
    v2[0] = sw;
    v2[1] = sh;
    sub_1405faa00(F(void*, 0x508), v2);

    {
        void* scrollEnt = F(void*, 0x508);
        std::uint8_t allocA[1], allocB[1];
        StrScope sname, vname;
        CtorStr(sname, GB_GP(const char, 0x140c24817), allocA);
        char* comp = sub_1405e98f0(scrollEnt, &sname.s);
        CtorStr(vname, GB_GP(const char, 0x140c2481e), allocB);
        VariantRaw* v = static_cast<VariantRaw*>(sub_1405cfad0(comp + 0x40, &vname.s));
        v->type = 5;
        GB_FIELD(std::uint32_t, v, 0x10) = 1;
        NotifyVariant(v);
        vname.Done();
        sname.Done();
    }

    const float rowW = sw - static_cast<float>(static_cast<std::int32_t>(w * K(0x140c24b18))) / K(0x140c24b04);
    const char* const* table = GB_G(const char* const*, 0x140d04f00);
    for (std::int64_t i = 0; i != 15; ++i, table += 3) {
        const float rowY = static_cast<float>(i) * a;
        StrScope label;
        CtorFromCStr(label, table[0]);
        float rect[4];
        GB_FIELD(std::int32_t, rect, 0) = 0;
        rect[1] = rowY;
        rect[2] = 0.0f + rowW;
        rect[3] = rowY + a;
        char* btn = sub_1405f6de0(F(void*, 0x510), rect, 100);
        {
            StrScope copy;
            CopyStr(copy, &label.s);
            sub_140ad2440(btn + 0x28, &copy.s);
            copy.Done();
        }
        {
            void* comp = sub_140af2030(0xd8);
            NewGuard ng{comp, 0xd8};
            sub_1406160c0(comp);
            ng.armed = false;
            AddComponent(btn, comp);
        }
        {
            StrScope n;
            CtorShort(n, "touchPadding", 12);
            VariantRaw* v = static_cast<VariantRaw*>(sub_1405cfad0(btn + 0x78, &n.s));
            v->type = 8;
            std::memset(v->data + 8, 0, 16);
            NotifyVariant(v);
            n.Done();
        }
        {
            char* comp = static_cast<char*>(sub_140af2030(0x128));
            NewGuard ng{comp, 0x128};
            sub_1406026b0(comp);
            ng.armed = false;
            AddComponent(btn, comp);
            {
                StrScope n;
                CtorShort(n, "buttonStyle", 11);
                VariantRaw* v = static_cast<VariantRaw*>(sub_1405cfad0(comp + 0x40, &n.s));
                v->type = 5;
                GB_FIELD(std::uint32_t, v, 0x10) = 0;
                NotifyVariant(v);
                n.Done();
            }
            {
                StrScope n;
                CtorShort(n, "visualStyle", 11);
                VariantRaw* v = static_cast<VariantRaw*>(sub_1405cfad0(comp + 0x40, &n.s));
                v->type = 5;
                GB_FIELD(std::uint32_t, v, 0x10) = 3;
                NotifyVariant(v);
                n.Done();
            }
        }
        label.Done();
        sub_1405f1a00(btn, 0);
        {
            FnScope fn;
            fn.f.self = self;
            GB_FIELD(std::int32_t, &fn.f.data, 0) = static_cast<std::int32_t>(i);
            fn.f.mgr = KM(0x140c24b60);
            fn.f.inv = reinterpret_cast<void*>(&sub_14032d5f0);
            fn.live = true;
            sub_14031ecd0(btn, &fn.f);
            fn.Done();
        }

        const float f065a = a * K(0x140c24acc);
        const float f046 = K(0x140c24ad0) * rowW;
        const float x5 = static_cast<float>(static_cast<std::int32_t>(w * K(0x140c24a80))) * K(0x140c24a84);
        {
            StrScope s;
            CtorFromCStr(s, table[1]);
            float pos[2] = {x5, K(0x140c24b44) * a};
            sub_14031ea40(btn, GB_GP(const char, 0x140c2483b), pos, &s.s, f046, f065a);
            s.Done();
        }
        {
            StrScope s;
            CtorShort(s, "", 0);
            float pos[2] = {rowW * K(0x140c24b40), a * K(0x140c24b44)};
            sub_14031ea40(btn, GB_GP(const char, 0x140c24842), pos, &s.s, f046, a * K(0x140c24acc));
            s.Done();
        }
    }

    VariantRaw list[8];
    {
        VariantRaw tmp;
        InitVariant(&tmp);
        tmp.type = 6;
        GB_FIELD(void*, &tmp, 8) = root;
        struct TmpGuard {
            VariantRaw* v;
            ~TmpGuard() { sub_140622750(v); }
        } tgd{&tmp};
        sub_1400f39b0(list, &tmp);
    }
    ListScope lg{list};
    sub_1405f22e0(list);

    VariantRaw* bounds;
    {
        void* scrollEnt = F(void*, 0x508);
        std::uint8_t allocA[1], allocB[1];
        StrScope sname, vname;
        CtorStr(sname, GB_GP(const char, 0x140c24817), allocA);
        char* comp = sub_1405e98f0(scrollEnt, &sname.s);
        CtorStr(vname, GB_GP(const char, 0x140c2484c), allocB);
        bounds = static_cast<VariantRaw*>(sub_1405cfad0(comp + 0x40, &vname.s));
        if (bounds->type == 0) {
            bounds->type = 8;
            std::memset(bounds->data + 8, 0, 16);
            NotifyVariant(bounds);
        }
        vname.Done();
        sname.Done();
    }
    {
        const float y = GB_FIELD(float, bounds, 0x14);
        GB_FIELD(float, bounds, 0x10) = 0.0f;
        GB_FIELD(float, bounds, 0x14) = (y < 0.0f) ? y : 0.0f;
    }

    std::uint8_t alloc5f[1];
    {
        const float f072 = K(0x140c24ad4) * a;
        std::uint8_t allocA[1];
        StrScope s;
        CtorStr(s, GB_GP(const char, 0x140c24857), allocA);
        float pos[2] = {c, b};
        sub_14031ea40(root, GB_GP(const char, 0x140c246f0), pos, &s.s, sw, f072);
        s.Done();
    }

    // Lambda capturing by reference: layout {float* coords[4], root,
    // fontId, scale, this} at [rsp+0xe0] in the original.
    float quarter = K(0x140c24adc) * sw;
    float* coords[4] = {&c, &quarter, &b, &a};
    std::int32_t fontId = 0;
    float fontScale;
    {
        const float want = K(0x140c24ad8) * a;
        char* app = sub_140008d50();
        char* font = sub_14062d8d0(fontId, app + 0x2c0);
        fontScale = want / static_cast<float>(GB_FIELD(std::int16_t, font, 0x12));
        if (!(K(0x140c24a6c) >= fontScale)) {
            fontId = 1;
            app = sub_140008d50();
            font = sub_14062d8d0(fontId, app + 0x2c0);
            fontScale = want / static_cast<float>(GB_FIELD(std::int16_t, font, 0x12));
        }
    }
    struct Closure {
        float** coords;
        void** root;
        std::int32_t* fontId;
        float* scale;
        char* self;
    } cl{coords, &root, &fontId, &fontScale, self};
    static_assert(sizeof(Closure) == 0x28);

    for (std::uint64_t i = 0; i != 4; ++i) {
        FnScope fn;
        fn.f.self = self;
        fn.f.data = i;
        fn.f.mgr = KM(0x140c24b68);
        fn.f.inv = reinterpret_cast<void*>(&sub_14032d680);
        fn.live = true;
        StrScope s;
        sub_140327f20(&s.s, i);
        s.live = true;
        sub_14031f640(&cl, &s.s, static_cast<std::int32_t>(i), K(0x140c24b1c), GB_GP(const char, 0x140c2470c),
                      &fn.f, 0xccb887ffu);
        s.Done();
        fn.Done();
    }

    {
        const float f057 = K(0x140c24ae4) * a;
        StrScope s;
        CtorStr(s, GB_GP(const char, 0x140c24857), alloc5f);
        float pos[2];
        pos[0] = *coords[1] * K(0x140c24b50) + *coords[0];
        pos[1] = *coords[3] * K(0x140c24b54) + *coords[2];
        sub_14031ea40(root, GB_GP(const char, 0x140c2472a), pos, &s.s, sw, f057);
        s.Done();
    }

    struct Btn {
        std::uint64_t mgr_va;
        void* inv;
        std::uint64_t name_va;
        std::uint64_t f_va;
        std::int32_t idx;
        std::uint64_t label_va;
        std::uint32_t color;
    };
    const Btn btns[7] = {
        {0x140c24b70, reinterpret_cast<void*>(&sub_14032d7a0), 0x140c24858, 0x140c24b20, 0, 0x140c24863, 0xccb887ffu},
        {0x140c24b78, reinterpret_cast<void*>(&sub_14032d730), 0x140c24714, 0x140c24b20, 1, 0x140c2486e, 0xccb887ffu},
        {0x140c24b80, reinterpret_cast<void*>(&sub_14032dd00), 0x140c2487b, 0x140c24b20, 2, 0x140c24888, 0xccb887ffu},
        {0x140c24b88, reinterpret_cast<void*>(&sub_14032dd10), 0x140c24721, 0x140c24b20, 3, 0x140c24895, 0xccb887ffu},
        {0x140c24b90, reinterpret_cast<void*>(&sub_14032c7c0), 0x140c2489e, 0x140c24b24, 0, 0x140c248a5, 0xccb887ffu},
        {0x140c24b98, reinterpret_cast<void*>(&sub_14032dda0), 0x140c248ac, 0x140c24b24, 1, 0x140c248b6, 0xccb887ffu},
        {0x140c24ba0, reinterpret_cast<void*>(&sub_14032c850), 0x140c248c0, 0x140c24b24, 3, 0x140c248c6, 0xfbe3a5ffu},
    };
    for (const Btn& bt : btns) {
        FnScope fn;
        fn.f.self = self;
        fn.f.data = 0;
        fn.f.mgr = KM(bt.mgr_va);
        fn.f.inv = bt.inv;
        fn.live = true;
        StrScope s;
        CtorStr(s, GB_GP(const char, bt.name_va), alloc5f);
        sub_14031f640(&cl, &s.s, bt.idx, K(bt.f_va), GB_GP(const char, bt.label_va), &fn.f, bt.color);
        s.Done();
        fn.Done();
    }

    sub_140328170(self);
    lg.Done();
}

// ---------------------------------------------------------------------------
// 0x14032c4b0: tear-down of the keyboard editor state: deletes the root
// entity at +0x500 (via sub_140103f10 unless +0x51d is set), resets the
// optional editor state engaged at +0x328 (string +0x4d8, optional vector
// +0x4b8/+0x4c0, 15 vectors +0x330..+0x498) and clears +0x508/+0x510.
void NativeOptionsMenu_DestroyKeyboardEditor(char* self) {
    char* ent = F(char*, 0x500);
    F(std::uint8_t, 0x51c) = 0;
    if (ent == nullptr) {
        F(std::uint8_t, 0x51d) = 0;
    } else {
        if (F(std::uint8_t, 0x51d) == 0) {
            sub_140103f10(self, ent);
            ent = F(char*, 0x500);
        }
        F(std::uint8_t, 0x51d) = 0;
        F(char*, 0x500) = nullptr;
        if (ent != nullptr) {
            sub_1405f0550(ent);
            sub_140af1ff0(ent, 0xf8);
        }
    }
    if (F(std::uint8_t, 0x328) != 0) {
        char* s = F(char*, 0x4d8);
        if (s != self + 0x4e8) sub_140af1ff0(s, F(std::uint64_t, 0x4e8) + 1);
        if (F(std::uint8_t, 0x4b8) != 0) {
            char* p = F(char*, 0x4c0);
            if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(F(char*, 0x4d0) - p));
        }
        char* v = self + 0x498;
        char* const first = self + 0x330;
        do {
            v -= 0x18;
            char* p = GB_FIELD(char*, v, 0);
            if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(GB_FIELD(char*, v, 0x10) - p));
        } while (first != v);
        F(std::uint8_t, 0x328) = 0;
    }
    std::memset(self + 0x508, 0, 16);
}

// ---------------------------------------------------------------------------
// std::function managers (_M_manager) of locally stored lambdas.
// op 0: __get_type_info, 1: __get_functor_ptr, 2: __clone_functor,
// 3: __destroy_functor (trivial).  All return false.

#define GB231_MANAGER_COPY8(NAME, TI_VA)                                \
    std::uint64_t NAME(void** dst, void** src, std::int32_t op) {       \
        if (op == 0) {                                                  \
            *dst = GB_GP(void, TI_VA);                                  \
        } else if (op == 1) {                                           \
            *dst = src;                                                 \
        } else if (op == 2) {                                           \
            *dst = *src;                                                \
        }                                                               \
        return 0;                                                       \
    }

#define GB231_MANAGER_COPY16(NAME, TI_VA)                               \
    std::uint64_t NAME(void** dst, void** src, std::int32_t op) {       \
        if (op == 0) {                                                  \
            *dst = GB_GP(void, TI_VA);                                  \
        } else if (op == 1) {                                           \
            *dst = src;                                                 \
        } else if (op == 2) {                                           \
            std::memcpy(dst, src, 16);                                  \
        }                                                               \
        return 0;                                                       \
    }

#define GB231_MANAGER_EMPTY(NAME, TI_VA)                                \
    std::uint64_t NAME(void** dst, void* src, std::int32_t op) {        \
        if (op == 0) {                                                  \
            *dst = GB_GP(void, TI_VA);                                  \
        } else if (op == 1) {                                           \
            *dst = src;                                                 \
        }                                                               \
        return 0;                                                       \
    }

// BuildKeyboardEditor(void)::{lambda(void)#1..#9}
GB231_MANAGER_COPY16(Manager_c640, 0x140c275a8)
GB231_MANAGER_COPY16(Manager_c680, 0x140c27598)
GB231_MANAGER_COPY8(Manager_c6c0, 0x140c27588)
GB231_MANAGER_COPY8(Manager_c700, 0x140c27578)
GB231_MANAGER_COPY8(Manager_c740, 0x140c27568)
GB231_MANAGER_COPY8(Manager_c780, 0x140c27558)
GB231_MANAGER_COPY8(Manager_c7d0, 0x140c27548)
GB231_MANAGER_COPY8(Manager_c810, 0x140c27538)
GB231_MANAGER_COPY8(Manager_c860, 0x140c27528)
GB231_MANAGER_EMPTY(Manager_c8a0, 0x140c27348)
GB231_MANAGER_COPY16(Manager_cb20, 0x140c273e8)
GB231_MANAGER_EMPTY(Manager_cb60, 0x140c271c8)
GB231_MANAGER_COPY16(Manager_cb90, 0x140c273d8)
GB231_MANAGER_COPY8(Manager_cbd0, 0x140c273b8)
GB231_MANAGER_COPY8(Manager_cc10, 0x140c273a8)
GB231_MANAGER_COPY8(Manager_cca0, 0x140c27398)
GB231_MANAGER_COPY8(Manager_cce0, 0x140c27388)
GB231_MANAGER_COPY8(Manager_cd20, 0x140c27378)
GB231_MANAGER_EMPTY(Manager_cd60, 0x140c272b8)
GB231_MANAGER_EMPTY(Manager_cd90, 0x140c272c8)
GB231_MANAGER_EMPTY(Manager_cdc0, 0x140c272d8)
GB231_MANAGER_EMPTY(Manager_cdf0, 0x140c272e8)
GB231_MANAGER_EMPTY(Manager_ce20, 0x140c272f8)
GB231_MANAGER_EMPTY(Manager_ce50, 0x140c27308)
GB231_MANAGER_EMPTY(Manager_ce80, 0x140c27368)
GB231_MANAGER_COPY8(Manager_ceb0, 0x140c27358)
GB231_MANAGER_COPY8(Manager_cf70, 0x140c27338)

// ---------------------------------------------------------------------------
// std::function invokers and small helpers.

// 0x14032c7c0: BuildKeyboardEditor lambda "cancel": menu->+0x4f8 = 2.
void Invoke_c7c0(void** functor) { GB_FIELD(std::int32_t, *functor, 0x4f8) = 2; }
// 0x14032c850: BuildKeyboardEditor lambda "apply": menu->+0x4f8 = 1.
void Invoke_c850(void** functor) { GB_FIELD(std::int32_t, *functor, 0x4f8) = 1; }
// 0x14032c8d0: returns the captured pointer.
void* Invoke_c8d0(void** functor) { return *functor; }
// 0x14032cb10: returns the qword at +8 of the captured object.
std::uint64_t Invoke_cb10(void** functor) { return GB_FIELD(std::uint64_t, *functor, 8); }
// 0x14032cc50: returns the float at +0x13fc of the captured object.
float Invoke_cc50(void** functor) { return GB_FIELD(float, *functor, 0x13fc); }
// 0x14032cc60: returns the captured byte (zero-extended).
std::uint32_t Invoke_cc60(const std::uint8_t* functor) { return *functor; }
// 0x14032cc70: (**functor) ? byte at +9 : 0.
std::uint32_t Invoke_cc70(void*** functor) {
    char* p = static_cast<char*>(**functor);
    if (p == nullptr) return 0;
    return GB_FIELD(std::uint8_t, p, 9);
}
// 0x14032cc90: captured pointer != nullptr (writes al only).
bool Invoke_cc90(void* const* functor) { return *functor != nullptr; }

// 0x14032c8e0: destructor of an object holding 19 std::function members at
// stride 0x20 (+0x240 down to +0x0).
void DestroyFunctionArray19(char* self) {
    for (std::int64_t off = 0x240; off >= 0; off -= 0x20) {
        ManagerFn m = GB_FIELD(ManagerFn, self, off + 0x10);
        if (m != nullptr) m(self + off, self + off, 3);
    }
}

// 0x14032cef0: lambda body: writes the 2D layout block at menu+0x9b8:
// +0x9c8 = 0 (qword), +0x9b8 = {f[0x1aa0], f[0x1aa4], f[0x1a80], f[0x1a80]},
// +0x9d0 = {screenW / f[0x1a80], screenH / f[0x1a80]}.  Returns menu+0x9b8.
char* Invoke_cef0(char** functor) {
    char* o = *functor;
    const float s = GB_FIELD(float, o, 0x1a80);
    const float y = GB_FIELD(float, o, 0x1aa4);
    GB_FIELD(std::uint64_t, o, 0x9c8) = 0;
    char* r = o + 0x9b8;
    const float x = GB_FIELD(float, r, 0x10e8);
    const std::int32_t iy = *GB_G(std::int32_t*, 0x140d099b0);
    const std::int32_t ix = *GB_G(std::int32_t*, 0x140d099a0);
    GB_FIELD(float, r, 0x0) = x;
    GB_FIELD(float, r, 0x4) = y;
    GB_FIELD(float, r, 0x8) = s;
    GB_FIELD(float, r, 0xc) = s;
    const float qx = static_cast<float>(ix) / s;
    const float qy = static_cast<float>(iy) / s;
    GB_FIELD(float, r, 0x18) = qx;
    GB_FIELD(float, r, 0x1c) = qy;
    return r;
}

#undef F

}  // namespace gt::options

GB_HOOK(0x14032a580, gt::options::KeyboardEditor_UpdateKey)
GB_HOOK(0x14032ac20, gt::options::NativeOptionsMenu_BuildKeyboardEditor)
GB_HOOK(0x14032c4b0, gt::options::NativeOptionsMenu_DestroyKeyboardEditor)
GB_HOOK(0x14032c640, gt::options::Manager_c640)
GB_HOOK(0x14032c680, gt::options::Manager_c680)
GB_HOOK(0x14032c6c0, gt::options::Manager_c6c0)
GB_HOOK(0x14032c700, gt::options::Manager_c700)
GB_HOOK(0x14032c740, gt::options::Manager_c740)
GB_HOOK(0x14032c780, gt::options::Manager_c780)
GB_HOOK(0x14032c7c0, gt::options::Invoke_c7c0)
GB_HOOK(0x14032c7d0, gt::options::Manager_c7d0)
GB_HOOK(0x14032c810, gt::options::Manager_c810)
GB_HOOK(0x14032c850, gt::options::Invoke_c850)
GB_HOOK(0x14032c860, gt::options::Manager_c860)
GB_HOOK(0x14032c8a0, gt::options::Manager_c8a0)
GB_HOOK(0x14032c8d0, gt::options::Invoke_c8d0)
GB_HOOK(0x14032c8e0, gt::options::DestroyFunctionArray19)
GB_HOOK(0x14032cb10, gt::options::Invoke_cb10)
GB_HOOK(0x14032cb20, gt::options::Manager_cb20)
GB_HOOK(0x14032cb60, gt::options::Manager_cb60)
GB_HOOK(0x14032cb90, gt::options::Manager_cb90)
GB_HOOK(0x14032cbd0, gt::options::Manager_cbd0)
GB_HOOK(0x14032cc10, gt::options::Manager_cc10)
GB_HOOK(0x14032cc50, gt::options::Invoke_cc50)
GB_HOOK(0x14032cc60, gt::options::Invoke_cc60)
GB_HOOK(0x14032cc70, gt::options::Invoke_cc70)
GB_HOOK(0x14032cc90, gt::options::Invoke_cc90)
GB_HOOK(0x14032cca0, gt::options::Manager_cca0)
GB_HOOK(0x14032cce0, gt::options::Manager_cce0)
GB_HOOK(0x14032cd20, gt::options::Manager_cd20)
GB_HOOK(0x14032cd60, gt::options::Manager_cd60)
GB_HOOK(0x14032cd90, gt::options::Manager_cd90)
GB_HOOK(0x14032cdc0, gt::options::Manager_cdc0)
GB_HOOK(0x14032cdf0, gt::options::Manager_cdf0)
GB_HOOK(0x14032ce20, gt::options::Manager_ce20)
GB_HOOK(0x14032ce50, gt::options::Manager_ce50)
GB_HOOK(0x14032ce80, gt::options::Manager_ce80)
GB_HOOK(0x14032ceb0, gt::options::Manager_ceb0)
GB_HOOK(0x14032cef0, gt::options::Invoke_cef0)
GB_HOOK(0x14032cf70, gt::options::Manager_cf70)
