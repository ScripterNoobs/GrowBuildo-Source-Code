// Batch gt-0199 (0x1402ab130..0x1402b537e): GUI helpers of the dialog/menu
// element class that owns an entity holder at +0x1f8 (Entity**), a child list
// at +0x220..+0x228, the "input_string|" / "input_checkbox|" lookup root at
// +0x248, a picker entity at +0x2b8 and the output string at +0x410.
// Translated from out/cache/text.dis with the Hex-Rays output as a hint;
// landing pads follow the LSDA call-site tables of each function.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                         // operator delete(p, n)
void sub_140acf650(void* str);                                          // string::_M_dispose
void sub_140ad2260(void* str, std::uint64_t n);                         // string::reserve
void* sub_140ad2390(void* str, const char* p, std::uint64_t n);         // string::_M_append
void sub_140ad2440(void* dst, const void* src);                         // string::_M_assign
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void* sub_140ad0010(void* str, std::uint64_t pos, std::uint64_t n1, std::uint64_t n2,
                    char c);                                            // string::_M_replace_aux
void sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* p,
                   std::uint64_t n2);                                   // string::_M_replace
[[noreturn]] void sub_140b99a30(const char* what);                      // __throw_length_error
void sub_1400883a0(void* str, const char* p, std::uint64_t n);          // string _M_construct
void sub_140075c40(void* str, const char* s, void* alloc);              // string(const char*)
void sub_140085a30(void* out, const char* lit, const void* s);          // operator+(const char*, const string&)
void sub_140077ea0(void* out, const void* a, const void* b);            // operator+(string, string)
void sub_140001770(void* out, std::uint32_t v);                         // std::to_string



void* sub_140008d50();                                                  // app singleton
void sub_140061ac0(void* app, float x, float y);
std::uint64_t sub_1405d3270(std::int32_t kind, float x, float y, std::int32_t flag);
void* sub_1405e9310(void* entity, const void* name);                    // child entity by name
void* sub_1405e98f0(void* entity, const void* name);                    // component by name
std::uint8_t* sub_1405cfad0(void* var_db, const void* name);            // VariantDB::GetVar
void* sub_1405fa930(void* out_vec2, void* entity);                      // GetSize2DEntity
void* sub_1405faaa0(void* out_vec2, void* entity);                      // GetPos2DEntity
std::uint32_t sub_1405f3040(void* entity);                              // alignment of entity
void sub_1405ec030(void* entity, const void* fn, void* arg, const void* var);
void sub_1402a2f50(void* self, void* a2, void* a3);
std::uint64_t sub_1405f5300(void* entity, const void* vec2);
void* sub_1405f56d0(void* out_vec2, void* entity);
std::uint64_t sub_1405f62e0(void* entity);  // bool in al; rax passed through
void sub_1405fae20(void* entity);
void* sub_140294e90(void* self);

void sub_1405f1340(void* entity);
void sub_1405ed760(void* entity, std::uint32_t flag);
void sub_140007540(void* holder, void* entity);
std::uint32_t sub_1400eeb70();
void sub_1402c0520(void* vec, void* holder);
void sub_1402c18b0(void* obj, std::uint32_t flag);
void sub_140ae6750(void* node);                                         // list node unhook
void sub_1405f0550(void* entity);                                       // Entity::~Entity
void sub_140001a90(void* counted);                                      // sp_counted_base::release
void sub_140b6cbca(void* holder);                                       // entity holder dtor
double sub_1405eecb0(void* entity, const void* vec2, std::uint32_t ms, std::uint32_t flag);
std::uint32_t sub_1405bf190();
void sub_1405f3410(void* entity, std::uint32_t a, std::uint32_t ms, std::uint32_t b);

// libstdc++ (original instances)
void sub_140ae79c0(void* ios);                                          // ios_base::ios_base()
void sub_140ae7a60(void* ios);                                          // ios_base::~ios_base()
void sub_140ae89c0(void* ios, void* sb);                                // basic_ios::init
void sub_140ace190(void* loc);                                          // locale::locale()
void sub_140ace280(void* loc);                                          // locale::~locale()
void sub_140ae3bf0(void* oss);                                          // ostringstream::~ostringstream()
void* sub_140aeb180(void* os, const char* p, std::int64_t n);           // __ostream_insert
void* sub_140a8c550(void* os, double v);                                // ostream::_M_insert<double>
void* sub_140a8d160(void* os, std::int64_t v);                          // ostream::operator<<(long)
void* sub_140a8cca0(void* os, std::uint32_t v);                         // ostream::operator<<(unsigned)
void* sub_140a8b4b0(void* os, char c);                                  // ostream::put
void sub_140622750(void* variant);                                      // Variant::~Variant
void sub_140088ca0(void* signal_impl, void* variant);                   // onChanged signal call
void sub_1405ec2b0(void* entity, const void* fn, void* vlist, const void* var);
void sub_1402b39b0(void* self);
void* sub_1405cff00(void* function_db, const void* name);               // FunctionDB::GetFunction
void sub_14008d190(void* signal_impl, void* vlist);                     // function signal call
void sub_140627e00(void* variant, const void* str);                     // Variant::Set(string)
void sub_1402acce0(void* self, void* vlist);
void sub_1400af1d0(void* fn, void* slot_fn);                            // slot function assign
void sub_1400ae450(void* fn, void* slot_fn);
void* sub_1400906f0(void* out_conn, void* signal, void* slot);          // signal::connect
void* sub_14008c840(void* out_conn, void* signal, void* slot);
void sub_14000fe00(void* slot);                                         // slot dtor
void sub_14000eef0(void* slot);
void sub_140078310(void* tracked_vec);                                  // tracked-objects vector dtor
void sub_140007050(void* conn);                                         // connection dtor
void sub_140123ac0(void* vlist, void* v0, void* v1);                    // VariantList(Variant, Variant)
void sub_140088230(void* vec, void* init_list, void* alloc);            // vector<string>(init_list)
void sub_1400776c0(void* vec);                                          // vector<string> dtor
std::uint32_t sub_140089620(const void* a, const void* b);              // string == (bool in al)
void sub_1402b1b10(void* self);
void sub_1405e9590(void* entity, const void* fn);                       // call entity function (recursive)
void sub_140297e00(void* self);
void sub_1402979c0(void* self);
void sub_14008aa50(void* holder);
void sub_140006e40(void* obj);
void sub_140298a90(void* child);                                        // element destructor
void sub_1402c0240(void* vec, void* first, void* last);                 // vector::_M_erase(first, last)
bool sub_1402ac9c0(void* self, std::uint32_t id);
void sub_1402ac6f0(void* self, std::uint32_t flag);
void sub_1402af2d0(void* self, std::uint64_t a, std::uint64_t b, std::uint32_t c);
bool sub_1402acfe0(void* self, void* out);
bool sub_1402ad130(void* self);
bool sub_1402ad280(void* self);
bool sub_1402ad6e0(void* self);
void* sub_1402ade20(void* out_vec2, void* self, const void* name);
}

namespace gt::ui {
namespace {

using u8p = std::uint8_t*;

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

struct Vec2 {
    float x, y;
};

// std::__cxx11::basic_string<char> layout.
struct Str {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(Str) == 0x20);

constexpr std::uint64_t kMax = 0x7ffffffffffffffeull;

inline void DisposeInline(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

inline void InitEmpty(Str* s) {
    s->p = s->buf;
    s->buf[0] = 0;
    s->len = 0;
}

inline void SetLit(Str* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    std::memcpy(s->buf, lit, n + 1);
    s->len = n;
}

[[noreturn]] inline void ThrowAppend(std::uint64_t va) { sub_140b99a30(GB_GP(const char, va)); }

// Local string whose landing pad disposes it (via _M_dispose) while live; the
// normal path disposes it inline as the original does.
struct LStr {
    Str s;
    bool live = true;
    LStr() { InitEmpty(&s); }
    LStr(const char* lit, std::uint64_t n) { SetLit(&s, lit, n); }
    struct Uninit {};
    explicit LStr(Uninit) {}
    ~LStr() {
        if (live) sub_140acf650(&s);
    }
    void Dispose() {
        live = false;
        DisposeInline(&s);
    }
};

// std::string(lit) + s, inlined: reserve(len + n), append(lit), append(s).
inline void ConcatLitStr(Str* out, const char* lit, std::uint64_t n, const Str* s, std::uint64_t err_va) {
    std::uint64_t slen = s->len;
    const char* sp = s->p;
    sub_140ad2260(out, slen + n);
    if (kMax - out->len < n) ThrowAppend(err_va);
    sub_140ad2390(out, lit, n);
    if (kMax - out->len < slen) ThrowAppend(err_va);
    sub_140ad2390(out, sp, slen);
}

// Inline move-construction of *dst from the string returned in *src.
inline void MoveFrom(Str* dst, Str* src) {
    char* local = src->buf;
    dst->p = dst->buf;
    std::uint64_t n;
    if (src->p == local) {
        n = src->len;
        std::uint32_t cnt = static_cast<std::uint32_t>(n + 1) & 0x3f;
        if (cnt != 0) {
            std::uint32_t i = 0;
            do {
                std::uint32_t k = i++;
                dst->buf[k] = local[k];
            } while (i < cnt);
            n = src->len;
        }
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
        n = src->len;
    }
    src->p = local;
    dst->len = n;
    src->buf[0] = 0;
    src->len = 0;
}

inline void* HolderEntity(const void* self) {
    void** h = F<void**>(self, 0x1f8);
    return h != nullptr ? *h : nullptr;
}

inline bool HolderValid(const void* self) {
    void** h = F<void**>(self, 0x1f8);
    return h != nullptr && *h != nullptr;
}

// Proton GetAlignmentOffset(size, alignment) as inlined here.
inline Vec2 AlignOffset(std::uint32_t align, Vec2 v, float half) {
    switch (align) {
        case 0: v.x = 0.0f; v.y = 0.0f; break;
        case 1: v.y = v.y * half; v.x = v.x * half; break;
        case 2: v.x = v.x * half; break;
        case 3: v.y = 0.0f; break;
        case 4: v.x = 0.0f; break;
        case 5: v.x = v.x * half; v.y = 0.0f; break;
        case 6: v.y = v.y * half; v.x = 0.0f; break;
        case 7: break;
        case 8: v.y = v.y * half; break;
        default: v.x = 0.0f; v.y = 0.0f; break;
    }
    return v;
}

inline std::uint64_t MoveCursorTo(float x, float y) {
    sub_140061ac0(sub_140008d50(), x, y);
    F<std::uint8_t>(sub_140008d50(), 0x11448) = 0;
    return sub_1405d3270(1, x, y, 0);
}


// Inlined std::ostringstream (GCC __cxx11 layout, 0x178 bytes):
//   +0x00 ostream vptr, +0x08 stringbuf (vptr, 6 area pointers, +0x40 locale,
//   +0x48 mode, +0x50 string), +0x70 basic_ios / ios_base.
// Constructed and destroyed inline like the original; the guard stage
// reproduces the landing pads of the partially constructed object.
struct Oss {
    alignas(16) std::uint8_t b[0x178];
    int stage = 0;
    void* vtt_os = nullptr;   // VTT[1]
    void* vtt_ios = nullptr;  // VTT[2]

    static void* VtIos() { return GB_G(u8p, 0x140d092a0) + 0x10; }     // basic_ios<char>
    static void* VtSbuf() { return GB_G(u8p, 0x140d08f30) + 0x10; }    // basic_streambuf<char>
    static void* VtStrbuf() { return GB_G(u8p, 0x140d08cc0) + 0x10; }  // basic_stringbuf<char>
    static u8p VtOss() { return GB_G(u8p, 0x140d08cf0); }               // basic_ostringstream<char>

    u8p os() { return b; }
    u8p ios() { return b + 0x70; }
    Str* str() { return reinterpret_cast<Str*>(b + 0x50); }

    void Construct() {
        u8p oss_vt = VtOss();
        void* sbuf_vt = VtSbuf();
        sub_140ae79c0(ios());
        stage = 1;
        u8p io = ios();
        std::memset(io + 0xe8, 0, 0x20);
        F<void*>(io, 0) = VtIos();
        F<std::uint16_t>(io, 0xe0) = 0;
        u8p vtt = GB_G(u8p, 0x140d07dd0);
        vtt_os = F<void*>(vtt, 8);
        vtt_ios = F<void*>(vtt, 0x10);
        F<std::uint64_t>(io, 0xd8) = 0;
        F<void*>(b, 0) = vtt_os;
        F<void*>(b + F<std::int64_t>(vtt_os, -0x18), 0) = vtt_ios;
        sub_140ae89c0(b + F<std::int64_t>(vtt_os, -0x18), nullptr);
        F<void*>(b, 0) = oss_vt + 0x18;
        F<void*>(b, 8) = sbuf_vt;
        std::memset(b + 0x10, 0, 0x30);
        F<void*>(io, 0) = oss_vt + 0x40;
        sub_140ace190(b + 0x40);
        F<std::uint32_t>(b, 0x48) = 0x10;
        Str* s = str();
        s->p = s->buf;
        s->buf[0] = 0;
        F<void*>(b, 8) = VtStrbuf();
        s->len = 0;
        stage = 2;
        sub_140ae89c0(io, b + 8);
        stage = 3;
    }

    void RestoreOstreamBase() {
        F<void*>(b, 0) = vtt_os;
        F<void*>(b + F<std::int64_t>(vtt_os, -0x18), 0) = vtt_ios;
    }

    // Normal-path inline destructor.
    void Destroy() {
        stage = 0;
        F<void*>(b, 0) = VtOss() + 0x18;
        F<void*>(ios(), 0) = VtOss() + 0x40;
        DisposeInline(str());
        F<void*>(b, 8) = VtSbuf();
        sub_140ace280(b + 0x40);
        RestoreOstreamBase();
        F<void*>(ios(), 0) = VtIos();
        sub_140ae7a60(ios());
    }

    ~Oss() {
        switch (stage) {
            case 3:
                sub_140ae3bf0(b);
                break;
            case 2:
                F<void*>(b, 8) = VtStrbuf();
                sub_140acf650(str());
                F<void*>(b, 8) = VtSbuf();
                sub_140ace280(b + 0x40);
                RestoreOstreamBase();
                [[fallthrough]];
            case 1:
                F<void*>(ios(), 0) = VtIos();
                sub_140ae7a60(ios());
                break;
            default:
                break;
        }
    }

    // ostringstream::str() into the caller's (already empty) result string.
    void StrInto(Str* out) {
        u8p pptr = F<u8p>(b, 0x30);
        if (pptr != nullptr) {
            u8p egptr = F<u8p>(b, 0x20);
            u8p hi = pptr;
            if (egptr >= pptr) hi = egptr;
            if (egptr == nullptr) hi = pptr;
            u8p pbase = F<u8p>(b, 0x28);
            sub_140acf670(out, 0, 0, reinterpret_cast<const char*>(pbase),
                          static_cast<std::uint64_t>(hi - pbase));
        } else {
            sub_140ad2440(out, str());
        }
    }
};

// Inlined operator<<(ostream&, char).
inline void PutChar(void* os, char* slot, char c) {
    *slot = c;
    std::int64_t off = F<std::int64_t>(F<u8p>(os, 0), -0x18);
    if (F<std::int64_t>(static_cast<u8p>(os) + off, 0x10) != 0)
        sub_140aeb180(os, slot, 1);
    else
        sub_140a8b4b0(os, c);
}

// Result string of str(): its landing pad disposes it.
struct ResultGuard {
    Str* s;
    bool live;
    ~ResultGuard() {
        if (live) sub_140acf650(s);
    }
};


// Proton Variant (0x48 bytes) and the 8-slot VariantList built inline.
struct Var {
    std::int32_t type;
    std::uint32_t pad_4;
    void* ptr;
    std::uint8_t data[16];
    Str str;
    void* sig;
};
static_assert(sizeof(Var) == 0x48);
static_assert(offsetof(Var, str) == 0x20);
static_assert(offsetof(Var, sig) == 0x40);

struct VList {
    Var v[8];
    bool live = false;
    Var* tmp = nullptr;  // temporary Variant destroyed by the same landing pad

    void Init(bool zero_type0) {
        for (int i = 0; i < 8; ++i) {
            Var* x = &v[i];
            x->str.p = x->str.buf;
            x->str.len = 0;
            x->str.buf[0] = 0;
            if (i != 0 || zero_type0) x->type = 0;
            x->sig = nullptr;
        }
    }
    void DestroyAll() {
        Var* x = &v[8];
        do {
            --x;
            sub_140622750(x);
        } while (x != &v[0]);
    }
    void Destroy() {
        live = false;
        DestroyAll();
    }
    ~VList() {
        if (live) DestroyAll();
        if (tmp != nullptr) sub_140622750(tmp);
    }
};

// Temporary Variant: mode 1 = constructed (Variant dtor on unwind), mode 2 =
// only its string is constructed (_M_dispose on unwind).
struct VarG {
    Var v;
    int mode = 0;
    void Release() {
        mode = 0;
        sub_140622750(&v);
    }
    ~VarG() {
        if (mode == 1)
            sub_140622750(&v);
        else if (mode == 2)
            sub_140acf650(&v.str);
    }
};


// Inlined holder reset: unhook the entity from its parent's child list,
// clear its parent and delete it (Entity is 0xf8 bytes).
inline void DeleteEntity(u8p e) {
    u8p parent = F<u8p>(e, 0xd0);
    if (parent != nullptr) {
        u8p head = parent + 0x48;
        u8p n = F<u8p>(parent, 0x48);
        while (n != head) {
            if (F<u8p>(n, 0x10) == e) {
                F<std::uint64_t>(parent, 0x58) -= 1;
                sub_140ae6750(n);
                sub_140af1ff0(n, 0x18);
                break;
            }
            n = F<u8p>(n, 0);
        }
    }
    F<void*>(e, 0xd0) = nullptr;
    sub_1405f0550(e);
    sub_140af1ff0(e, 0xf8);
}

// Inlined boost::detail::sp_counted_base::release().
inline void ReleaseCountInline(u8p c) {
    if (__atomic_sub_fetch(&F<std::int32_t>(c, 8), 1, __ATOMIC_ACQ_REL) != 0) return;
    GB_VCALL(void(void*), c, 0x10)(c);  // dispose()
    if (__atomic_sub_fetch(&F<std::int32_t>(c, 0xc), 1, __ATOMIC_ACQ_REL) != 0) return;
    u8p vt = F<u8p>(c, 0);
    auto destroy = F<void (*)(void*)>(vt, 0x18);
    if (reinterpret_cast<void*>(destroy) == GB_GP(void, 0x1400014a0))
        F<void (*)(void*)>(vt, 8)(c);  // devirtualized default destroy(): delete this
    else
        destroy(c);
}

// A child element without entity, queues, children, picker, cancel entity
// or pending string.
inline bool ChildIsEmpty(u8p c) {
    if (HolderValid(c)) return false;
    return F<u8p>(c, 0x210) == F<u8p>(c, 0x208) && F<u8p>(c, 0x228) == F<u8p>(c, 0x220) &&
           F<void*>(c, 0x2b8) == nullptr && F<void*>(c, 0x280) == nullptr &&
           F<u8p>(c, 0x290) == F<u8p>(c, 0x288) && F<std::uint64_t>(c, 0x4b8) == 0;
}

inline void DeleteChild(u8p c) {
    sub_140298a90(c);
    sub_140af1ff0(c, 0x4f0);
}

// remove_if(entries older than 500 ms) + erase on a deletion queue
// (vector of {Entity** holder, sp_counted_base*, uint32 time}).
inline void ExpireQueue(u8p vec) {
    u8p end = F<u8p>(vec, 8);
    u8p first = F<u8p>(vec, 0);
    for (; first != end; first += 0x18)
        if (sub_1400eeb70() - F<std::uint32_t>(first, 0x10) > 0x1f3) break;
    u8p last = first;
    if (first != end) {
        last = first + 0x18;
        if (last != end) {
            u8p s = last;
            do {
                std::uint32_t now = sub_1400eeb70();
                std::uint32_t t = F<std::uint32_t>(s, 0x10);
                if (now - t <= 0x1f3) {
                    if (s != first) {
                        void** pp = F<void**>(first, 0);
                        if (pp != nullptr && *pp != nullptr) DeleteEntity(static_cast<u8p>(*pp));
                        u8p c = F<u8p>(first, 8);
                        F<void*>(first, 0) = nullptr;
                        F<void*>(first, 8) = nullptr;
                        if (c != nullptr) sub_140001a90(c);
                        void* v0 = F<void*>(s, 0);
                        void* v1 = F<void*>(s, 8);
                        F<void*>(s, 0) = nullptr;
                        F<void*>(s, 8) = nullptr;
                        u8p c2 = F<u8p>(first, 8);
                        F<void*>(first, 0) = v0;
                        F<void*>(first, 8) = v1;
                        if (c2 != nullptr) sub_140001a90(c2);
                        t = F<std::uint32_t>(s, 0x10);
                    }
                    F<std::uint32_t>(first, 0x10) = t;
                    first += 0x18;
                }
                s += 0x18;
                last = s;
            } while (s != end);
        }
    }
    sub_1402c0240(vec, first, last);
}

}  // namespace

// 0x1402acce0: send "OnInput"(pos2d) to the top-most parent of the element
// entity, or forward to sub_1402a2f50 when it has no parent.
void SendOnInputToRoot(void* self, void* a2, void* a3) {
    void** h = F<void**>(self, 0x1f8);
    if (h == nullptr) return;
    void* e = *h;
    if (e == nullptr) return;
    void* parent = F<void*>(e, 0xd0);
    if (parent == nullptr) {
        sub_1402a2f50(self, a2, a3);
        return;
    }
    void* root;
    do {
        root = parent;
        parent = F<void*>(parent, 0xd0);
    } while (parent != nullptr);
    LStr var("pos2d", 5);
    LStr fn("OnInput", 7);
    sub_1405ec030(root, &fn.s, a2, &var.s);
    fn.Dispose();
    var.Dispose();
}

// 0x1402ace00: move the cursor to the screen position of the "cancel" child
// of the entity at +0x280 (centre of its size).
std::uint64_t MoveCursorToCancel(void* self) {
    Str name;
    SetLit(&name, "cancel", 6);
    void* e = sub_1405e9310(F<void*>(self, 0x280), &name);
    Vec2 v;
    sub_1405fa930(&v, e);
    const float half = GB_G(float, 0x140c16d40);
    float y = v.y * half;
    float x = v.x * half;
    while (e != nullptr) {
        std::uint32_t align = sub_1405f3040(e);
        sub_1405fa930(&v, e);
        Vec2 off = AlignOffset(align, v, half);
        Vec2 pos;
        sub_1405faaa0(&pos, e);
        e = F<void*>(e, 0xd0);
        x = x + (pos.x - off.x);
        y = y + (pos.y - off.y);
    }
    return MoveCursorTo(x, y);
}

// 0x1402acfe0: move the pending string at +0x4b0 into *out (depth first over
// the child elements); true when one was found.
bool TakePendingString(void* self, Str* out) {
    u8p o = static_cast<u8p>(self);
    std::uint64_t len = F<std::uint64_t>(o, 0x4b8);
    if (len == 0) {
        void** it = F<void**>(o, 0x220);
        void** end = F<void**>(o, 0x228);
        if (it == end) return false;
        bool r;
        do {
            r = sub_1402acfe0(*it, out);
            if (r) break;
            ++it;
        } while (end != it);
        return r;
    }
    Str* src = reinterpret_cast<Str*>(o + 0x4b0);
    char* dp = out->p;
    char* sp = src->p;
    char* sbuf = src->buf;
    char* cur;
    if (dp == out->buf) {
        if (sp == sbuf) goto copy;
        out->p = sp;
        out->len = len;
        out->cap = src->cap;
        src->p = sbuf;
        cur = sbuf;
    } else {
        if (sp == sbuf) goto copy;
        out->p = sp;
        std::uint64_t old_cap = out->cap;
        out->len = len;
        out->cap = src->cap;
        if (dp == nullptr) {
            src->p = sbuf;
            cur = sbuf;
        } else {
            src->p = dp;
            src->cap = old_cap;
            cur = dp;
        }
    }
    goto done;
copy:
    if (out == src) {
        cur = sp;
    } else {
        if (len == 1)
            *dp = src->buf[0];
        else
            std::memcpy(dp, sp, len);
        std::uint64_t n = src->len;
        out->p[n] = 0;
        cur = src->p;
        out->len = n;
    }
done:
    *cur = 0;
    *src->p = 0;
    src->len = 0;
    return true;
}

// 0x1402ad130: true when this element or any descendant has an entity at
// +0x280 with the flag at +0x320 clear.
bool AnyOpenAt280(void* self) {
    u8p o = static_cast<u8p>(self);
    if (F<void*>(o, 0x280) != nullptr && F<std::uint8_t>(o, 0x320) == 0) return true;
    void** it = F<void**>(o, 0x220);
    void** end = F<void**>(o, 0x228);
    if (it == end) return false;
    bool r;
    do {
        r = sub_1402ad130(*it);
        if (r) return end != it;
        ++it;
    } while (end != it);
    return r;
}

// 0x1402ad230
bool HasContent(const void* self) {
    if (HolderValid(self)) return true;
    if (F<std::uint64_t>(self, 0x210) != F<std::uint64_t>(self, 0x208)) return true;
    return F<std::uint64_t>(self, 0x228) != F<std::uint64_t>(self, 0x220);
}

// 0x1402ad280: picker at +0x2b8 open and not flagged (+0x2c0) here or below.
bool AnyPickerOpen(void* self) {
    u8p o = static_cast<u8p>(self);
    if (F<void*>(o, 0x2b8) != nullptr && F<std::uint8_t>(o, 0x2c0) == 0) return true;
    void** it = F<void**>(o, 0x220);
    void** end = F<void**>(o, 0x228);
    if (end == it) return false;
    for (; it != end; ++it) {
        if (sub_1402ad280(*it)) return end != it;
    }
    return false;
}

// 0x1402ad6e0: picker at +0x2b8 open and flagged (+0x2c0) here or below.
bool AnyPickerFlagged(void* self) {
    u8p o = static_cast<u8p>(self);
    if (F<void*>(o, 0x2b8) != nullptr && F<std::uint8_t>(o, 0x2c0) != 0) return true;
    void** it = F<void**>(o, 0x220);
    void** end = F<void**>(o, 0x228);
    if (end == it) return false;
    for (; it != end; ++it) {
        if (sub_1402ad6e0(*it)) return end != it;
    }
    return false;
}

// 0x1402adb40: text of the TextRender (or TextBoxRender) component of the
// named child of the element entity.
Str* GetChildText(Str* out, void* self, const Str* name) {
    void** h = F<void**>(self, 0x1f8);
    if (h != nullptr && *h != nullptr) {
        void* child = sub_1405e9310(*h, name);
        if (child != nullptr) {
            void* comp;
            {
                LStr s("TextRender", 10);
                comp = sub_1405e98f0(child, &s.s);
                s.Dispose();
            }
            if (comp == nullptr) {
                std::uint8_t alloc;
                LStr s{LStr::Uninit{}};
                s.live = false;
                sub_140075c40(&s.s, GB_GP(const char, 0x140c15fa4), &alloc);  // "TextBoxRender"
                s.live = true;
                comp = sub_1405e98f0(child, &s.s);
                s.live = false;
                sub_140acf650(&s.s);
            }
            if (comp != nullptr) {
                LStr s("text", 4);
                std::uint8_t* v = sub_1405cfad0(static_cast<u8p>(comp) + 0x40, &s.s);
                out->p = out->buf;
                sub_1400883a0(out, F<char*>(v, 0x20), F<std::uint64_t>(v, 0x28));
                s.Dispose();
                return out;
            }
        }
    }
    out->buf[0] = 0;
    out->p = out->buf;
    out->len = 0;
    return out;
}

// 0x1402adcd0: focus the "input_string|<name>" entity.
bool FocusInputString(void* self, const Str* name) {
    if (!HolderValid(self)) return false;
    void* root = F<void*>(self, 0x248);
    void* e;
    {
        LStr key;
        ConcatLitStr(&key.s, "input_string|", 13, name, 0x140c15fb2);
        e = sub_1405e9310(root, &key.s);
        key.Dispose();
    }
    if (e == nullptr) return false;
    sub_140294e90(self);
    sub_1405fae20(e);
    return true;
}

// 0x1402ade20: screen position (top-left of the alignment box plus half the
// size) of the named child, or (-10000, -10000).
Vec2* ChildScreenCenter(Vec2* out, void* self, const Str* name) {
    void** h = F<void**>(self, 0x1f8);
    void* e;
    if (h == nullptr || *h == nullptr) goto none;
    {
        void* alt = F<void*>(self, 0x2b8);
        if (alt != nullptr)
            e = sub_1405e9310(alt, name);
        else
            e = sub_1405e9310(*h, name);
    }
    if (e == nullptr) {
        void* root = F<void*>(self, 0x248);
        Str key;
        sub_140085a30(&key, GB_GP(const char, 0x140c15fc7), name);  // "input_string|"
        e = sub_1405e9310(root, &key);
        DisposeInline(&key);
        if (e == nullptr) goto none;
    }
    {
        const float half = GB_G(float, 0x140c16d40);
        Vec2 v;
        sub_1405fa930(&v, e);
        Vec2 acc{v.x * half, v.y * half};
        do {
            std::uint32_t align = sub_1405f3040(e);
            sub_1405fa930(&v, e);
            Vec2 off = AlignOffset(align, v, half);
            Vec2 pos;
            sub_1405faaa0(&pos, e);
            e = F<void*>(e, 0xd0);
            acc.x = (pos.x - off.x) + acc.x;
            acc.y = (pos.y - off.y) + acc.y;
        } while (e != nullptr);
        *out = acc;
        return out;
    }
none:
    F<std::uint64_t>(out, 0) = 0xc61c4000c61c4000ull;
    return out;
}

// 0x1402ae020: move the cursor to the named child (C string name).
std::uint64_t MoveCursorToChildC(void* self, const char* name) {
    Vec2 pos;
    {
        LStr s{LStr::Uninit{}};
        s.live = false;
        s.s.p = s.s.buf;
        std::uint64_t n = std::strlen(name);
        std::uint64_t cap = n;
        char* dst;
        if (n > 0xf) {
            dst = sub_140ad2550(&s.s, &cap, 0);
            s.s.p = dst;
            s.s.cap = cap;
            std::memcpy(dst, name, n);
            n = cap;
            dst = s.s.p;
        } else if (n == 1) {
            s.s.buf[0] = name[0];
            dst = s.s.buf;
        } else if (n == 0) {
            dst = s.s.buf;
        } else {
            std::memcpy(s.s.buf, name, n);
            n = cap;
            dst = s.s.p;
        }
        dst[n] = 0;
        s.s.len = n;
        s.live = true;
        sub_1402ade20(&pos, self, &s.s);
        s.Dispose();
    }
    return MoveCursorTo(pos.x, pos.y);
}

// 0x1402ae170 / 0x1402af100: move the cursor to the named child.
std::uint64_t MoveCursorToChild(void* self, const Str* name) {
    Vec2 pos;
    sub_1402ade20(&pos, self, name);
    return MoveCursorTo(pos.x, pos.y);
}

std::uint64_t MoveCursorToChild2(void* self, const Str* name) {
    Vec2 pos;
    sub_1402ade20(&pos, self, name);
    return MoveCursorTo(pos.x, pos.y);
}

// 0x1402ae1e0: text of the "input_string|<name>" InputTextRender component.
Str* GetInputStringText(Str* out, void* self, const Str* name) {
    if (HolderValid(self)) {
        void* root = F<void*>(self, 0x248);
        void* e;
        {
            LStr key;
            ConcatLitStr(&key.s, "input_string|", 13, name, 0x140c15fb2);
            e = sub_1405e9310(root, &key.s);
            key.Dispose();
        }
        if (e != nullptr) {
            LStr comp_name("InputTextRender", 15);
            void* comp = sub_1405e98f0(e, &comp_name.s);
            std::uint8_t alloc;
            LStr s{LStr::Uninit{}};
            s.live = false;
            sub_140075c40(&s.s, GB_GP(const char, 0x140c15ffc), &alloc);  // "text"
            s.live = true;
            std::uint8_t* v = sub_1405cfad0(static_cast<u8p>(comp) + 0x40, &s.s);
            out->p = out->buf;
            sub_1400883a0(out, F<char*>(v, 0x20), F<std::uint64_t>(v, 0x28));
            s.Dispose();
            comp_name.Dispose();
            return out;
        }
    }
    out->buf[0] = 0;
    out->p = out->buf;
    out->len = 0;
    return out;
}

// 0x1402ae410: checked state of "input_checkbox|<name>" under root.
std::uint64_t IsCheckboxChecked(void* root, const Str* name) {
    if (root == nullptr) return 0;
    void* e;
    {
        LStr key;
        ConcatLitStr(&key.s, "input_checkbox|", 15, name, 0x140c15fb2);
        e = sub_1405e9310(root, &key.s);
        key.Dispose();
    }
    if (e == nullptr) return 0;
    return sub_1405f62e0(e);
}

// 0x1402ae530: set the progress value (0, clamp(v, 0, 1)).
void SetProgressClamped(void* e, float v) {
    if (e == nullptr) return;
    float c = 1.0f;
    if (GB_G(float, 0x140c16d50) > v) c = v > 0.0f ? v : 0.0f;  // maxss(v, 0)
    Vec2 a{0.0f, c};
    F<std::uint32_t>(&a, 0) = 0;
    sub_1405f5300(e, &a);
}

// 0x1402ae580
void SetProgressFull(void* e) {
    if (e == nullptr) return;
    std::uint64_t a = 0x3f80000000000000ull;
    sub_1405f5300(e, &a);
}

// 0x1402ae5b0
float GetProgress(void* e) {
    if (e == nullptr) return 0.0f;
    Vec2 v;
    sub_1405f56d0(&v, e);
    return v.y;
}

// 0x1402af170: checked state of "input_checkbox|<name>" under +0x248.
std::uint32_t IsCheckboxCheckedC(void* self, const char* name) {
    void* root = F<void*>(self, 0x248);
    LStr key("input_checkbox|", 15);
    std::uint64_t n = std::strlen(name);
    if (n > 0x7fffffffffffffefull) ThrowAppend(0x140c15fb2);
    Str* r = static_cast<Str*>(sub_140ad2390(&key.s, name, n));
    LStr moved{LStr::Uninit{}};
    MoveFrom(&moved.s, r);
    void* e = sub_1405e9310(root, &moved.s);
    std::uint32_t c = static_cast<std::uint32_t>(sub_1405f62e0(e));
    moved.Dispose();
    key.Dispose();
    return c;
}

// 0x1402ac6f0: close the picker entity at +0x2b8 and queue it for deletion.
void ClosePicker(void* self, bool animate) {
    u8p o = static_cast<u8p>(self);
    void* picker = F<void*>(o, 0x2b8);
    if (picker == nullptr) return;
    if (F<std::uint8_t>(o, 0x2c0) != 0) {
        sub_1402c18b0(F<void*>(o, 0x30), 0);
        picker = F<void*>(o, 0x2b8);
    }
    sub_1405f1340(picker);
    {
        LStr s("PickerClosing", 13);
        sub_140ad2440(static_cast<u8p>(F<void*>(o, 0x2b8)) + 0x28, &s.s);
        s.Dispose();
    }
    sub_1405ed760(F<void*>(o, 0x2b8), 0);
    void* ent = F<void*>(o, 0x2b8);
    F<void*>(o, 0x2b8) = nullptr;

    // {Entity** holder, sp_counted_base*, timestamp}: the element type of the
    // deletion queue vector at +0x208 (stride 0x18).
    struct Holder {
        void** pp;
        void* cnt;
        std::uint32_t time;
    } h{nullptr, nullptr, 0};
    struct Guard {
        Holder* h;
        int stage;
        ~Guard() {
            if (stage == 1) {
                if (h->cnt != nullptr) sub_140001a90(h->cnt);
            } else if (stage == 2) {
                sub_140b6cbca(h);
            }
        }
    } g{&h, 1};
    sub_140007540(&h, ent);
    g.stage = 2;
    void** pp = h.pp;
    void* cnt = h.cnt;
    std::uint32_t now = sub_1400eeb70();
    h.time = now;
    u8p end = F<u8p>(o, 0x210);
    if (end == F<u8p>(o, 0x218)) {
        sub_1402c0520(o + 0x208, &h);
        g.stage = 0;
        void** p = h.pp;
        void* c = h.cnt;
        if (p != nullptr) {
            u8p e = static_cast<u8p>(*p);
            if (e != nullptr) {
                u8p parent = F<u8p>(e, 0xd0);
                if (parent != nullptr) {
                    u8p head = parent + 0x48;
                    u8p n = F<u8p>(parent, 0x48);
                    while (n != head) {
                        if (F<u8p>(n, 0x10) == e) {
                            F<std::uint64_t>(parent, 0x58) -= 1;
                            sub_140ae6750(n);
                            sub_140af1ff0(n, 0x18);
                            break;
                        }
                        n = F<u8p>(n, 0);
                    }
                }
                F<void*>(e, 0xd0) = nullptr;
                sub_1405f0550(e);
                sub_140af1ff0(e, 0xf8);
            }
        }
        if (c != nullptr) sub_140001a90(c);
    } else {
        g.stage = 0;
        F<std::uint32_t>(end, 0x10) = now;
        F<void**>(end, 0) = pp;
        F<void*>(end, 8) = cnt;
        F<u8p>(o, 0x210) = end + 0x18;
    }
    F<std::uint8_t>(o, 0x2c1) = 0;
    F<std::uint8_t>(o, 0x48d) = 0;
    if (!animate) return;
    void** hp = F<void**>(o, 0x1f8);
    if (hp == nullptr || *hp == nullptr) return;
    Vec2 to;
    F<std::uint32_t>(&to, 4) = 0;
    to.x = -static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
    sub_1405eecb0(*hp, &to, 400, 1);
    std::uint32_t t = sub_1405bf190();
    void* e = HolderEntity(o);
    sub_1405f3410(e, 1, 400, t);
    F<std::uint32_t>(o, 0x2c8) = sub_1400eeb70();
}

// 0x1402ac9c0: append "<str_2d0>|<id>\n" to the output at +0x410 when a
// picker is open, close it and rebuild; otherwise recurse into the children.
bool SubmitPickerChoice(void* self, std::uint32_t id) {
    u8p o = static_cast<u8p>(self);
    if (!HolderValid(o) || F<void*>(o, 0x2b8) == nullptr) {
        void** it = F<void**>(o, 0x220);
        void** end = F<void**>(o, 0x228);
        if (it == end) return false;
        bool r;
        do {
            r = sub_1402ac9c0(*it, id);
            if (r) return r;
            ++it;
        } while (end != it);
        return r;
    }
    LStr num{LStr::Uninit{}};
    num.live = false;
    sub_140001770(&num.s, id);
    num.live = true;
    char bar = '|';
    Str* base = reinterpret_cast<Str*>(o + 0x2d0);
    std::uint64_t blen = base->len;
    const char* bp = base->p;
    LStr s;
    sub_140ad2260(&s.s, blen + 1);
    if (kMax - s.s.len < blen) ThrowAppend(0x140c15b27);
    sub_140ad2390(&s.s, bp, blen);
    if (s.s.len == kMax) ThrowAppend(0x140c15b27);
    sub_140ad2390(&s.s, &bar, 1);
    LStr cat{LStr::Uninit{}};
    cat.live = false;
    sub_140077ea0(&cat.s, &s.s, &num.s);
    cat.live = true;
    Str* r = static_cast<Str*>(sub_140ad0010(&cat.s, cat.s.len, 0, 1, '\n'));
    LStr line{LStr::Uninit{}};
    line.live = false;
    MoveFrom(&line.s, r);
    cat.Dispose();
    s.Dispose();
    num.Dispose();
    line.live = true;
    Str* dst = reinterpret_cast<Str*>(o + 0x410);
    if (kMax - dst->len < line.s.len) ThrowAppend(0x140c15b27);
    sub_140ad2390(dst, line.s.p, line.s.len);
    line.Dispose();
    sub_1402ac6f0(o, 0);
    sub_1402af2d0(o, 0, 0, 1);
    return true;
}


// 0x1402ae5e0: [["name",x,y,w,h],...] for the children of the entity at
// +0x248, written with precision 9.
Str* ChildrenLayoutJson(Str* out, void* self) {
    Oss oss;
    oss.Construct();
    u8p os = oss.os();
    F<std::int64_t>(oss.ios(), 8) = 9;  // precision(9)
    sub_140aeb180(os, GB_GP(const char, 0x140c16011), 1);  // "["
    u8p root = F<u8p>(self, 0x248);
    char tmp[4];
    if (root != nullptr) {
        u8p head = root + 0x48;
        u8p node = F<u8p>(root, 0x48);
        if (node != head) {
            u8p child = F<u8p>(node, 0x10);
            for (;;) {
                Vec2 pos, size;
                sub_1405faaa0(&pos, child);
                sub_1405fa930(&size, child);
                sub_140aeb180(os, GB_GP(const char, 0x140c16013), 2);  // "[\""
                LStr name{LStr::Uninit{}};
                name.live = false;
                {
                    std::uint64_t len = F<std::uint64_t>(child, 0x30);
                    const char* src = F<const char*>(child, 0x28);
                    name.s.p = name.s.buf;
                    std::uint64_t cap = len;
                    char* dst = name.s.buf;
                    if (len > 0xf) {
                        dst = sub_140ad2550(&name.s, &cap, 0);
                        name.s.p = dst;
                        name.s.cap = cap;
                        len = cap;
                    }
                    if (len == 0)
                        *dst = *src;
                    else
                        std::memcpy(dst, src, len + 1);
                    name.s.len = cap;
                }
                name.live = true;
                void* r = sub_140aeb180(os, name.s.p, static_cast<std::int64_t>(name.s.len));
                sub_140aeb180(r, GB_GP(const char, 0x140c16016), 2);  // "\","
                void* v = sub_140a8c550(r, static_cast<double>(pos.x));
                PutChar(v, &tmp[0], ',');
                v = sub_140a8c550(v, static_cast<double>(pos.y));
                PutChar(v, &tmp[1], ',');
                v = sub_140a8c550(v, static_cast<double>(size.x));
                PutChar(v, &tmp[2], ',');
                v = sub_140a8c550(v, static_cast<double>(size.y));
                PutChar(v, &tmp[3], ']');
                name.Dispose();
                node = F<u8p>(node, 0);
                if (head == node) break;
                child = F<u8p>(node, 0x10);
                char comma;
                PutChar(os, &comma, ',');
            }
        }
    }
    char close;
    PutChar(os, &close, ']');
    out->buf[0] = 0;
    out->p = out->buf;
    out->len = 0;
    {
        ResultGuard rg{out, true};
        oss.StrInto(out);
        rg.live = false;
    }
    oss.Destroy();
    return out;
}

// 0x1402aec50: {"x":..,"y":..,"width":..,"height":..,"fields":N,"generation":G}
// for the element entity, or "{}" without one.
Str* ElementLayoutJson(Str* out, void* self) {
    if (!HolderValid(self)) {
        out->p = out->buf;
        out->buf[2] = 0;
        F<std::uint16_t>(out->buf, 0) = 0x7d7b;  // "{}"
        out->len = 2;
        return out;
    }
    Oss oss;
    oss.Construct();
    u8p os = oss.os();
    Vec2 pos, size;
    sub_1405faaa0(&pos, HolderEntity(self));
    sub_1405fa930(&size, HolderEntity(self));
    sub_140aeb180(os, GB_GP(const char, 0x140c16019), 5);  // {"x":
    void* v = sub_140a8c550(os, static_cast<double>(pos.x));
    sub_140aeb180(v, GB_GP(const char, 0x140c1601f), 5);  // ,"y":
    v = sub_140a8c550(v, static_cast<double>(pos.y));
    sub_140aeb180(v, GB_GP(const char, 0x140c16025), 9);  // ,"width":
    v = sub_140a8c550(v, static_cast<double>(size.x));
    sub_140aeb180(v, GB_GP(const char, 0x140c1602f), 10);  // ,"height":
    v = sub_140a8c550(v, static_cast<double>(size.y));
    sub_140aeb180(v, GB_GP(const char, 0x140c1603a), 10);  // ,"fields":
    std::int64_t fields = (F<std::int64_t>(self, 0x258) - F<std::int64_t>(self, 0x250)) >> 3;
    v = sub_140a8d160(v, fields);
    sub_140aeb180(v, GB_GP(const char, 0x140c16045), 14);  // ,"generation":
    v = sub_140a8cca0(v, F<std::uint32_t>(self, 0x47c));
    char close;
    PutChar(v, &close, '}');
    out->buf[0] = 0;
    out->p = out->buf;
    out->len = 0;
    {
        ResultGuard rg{out, true};
        oss.StrInto(out);
        rg.live = false;
    }
    oss.Destroy();
    return out;
}


// 0x1402b39b0: recursively send "OnRender"(pos2d, VariantList(vec2(0,0)))
// to the parentless queued entities (+0x208, +0x288), the cancel entity
// (+0x280), the element entity and the picker.
void SendOnRender(void* self) {
    u8p o = static_cast<u8p>(self);
    {
        void** it = F<void**>(o, 0x220);
        void** end = F<void**>(o, 0x228);
        while (end != it) {
            void* c = *it;
            ++it;
            sub_1402b39b0(c);
        }
    }
    Var tmp;
    VList vl;
    tmp.str.p = tmp.str.buf;
    tmp.str.buf[0] = 0;
    tmp.str.len = 0;
    tmp.sig = nullptr;
    tmp.type = 3;
    F<std::uint64_t>(tmp.data, 0) = 0;
    vl.Init(false);
    Var* v0 = &vl.v[0];
    v0->type = 3;
    v0->ptr = tmp.ptr;
    std::memcpy(v0->data, tmp.data, 16);
    vl.live = true;
    vl.tmp = &tmp;
    sub_140ad2440(&v0->str, &tmp.str);
    if (v0->sig != nullptr) sub_140088ca0(F<void*>(v0->sig, 8), v0);
    vl.tmp = nullptr;
    sub_140622750(&tmp);
    auto send_inline = [&](void* e) {
        LStr var("pos2d", 5);
        LStr fn("OnRender", 8);
        sub_1405ec2b0(e, &fn.s, &vl, &var.s);
        fn.Dispose();
        var.Dispose();
    };
    for (int pass = 0; pass < 2; ++pass) {
        u8p it = F<u8p>(o, pass == 0 ? 0x208 : 0x288);
        u8p end = F<u8p>(o, pass == 0 ? 0x210 : 0x290);
        for (; it != end; it += 0x18) {
            void** pp = F<void**>(it, 0);
            if (pp == nullptr) continue;
            void* e = *pp;
            if (e == nullptr || F<void*>(e, 0xd0) != nullptr) continue;
            send_inline(e);
        }
    }
    std::uint8_t alloc[2];
    auto send_ctor = [&](void* e, bool inline_dispose) {
        LStr var{LStr::Uninit{}};
        var.live = false;
        sub_140075c40(&var.s, GB_GP(const char, 0x140c1612f), &alloc[1]);  // "pos2d"
        var.live = true;
        LStr fn{LStr::Uninit{}};
        fn.live = false;
        sub_140075c40(&fn.s, GB_GP(const char, 0x140c16135), &alloc[0]);  // "OnRender"
        fn.live = true;
        sub_1405ec2b0(e, &fn.s, &vl, &var.s);
        if (inline_dispose) {
            fn.Dispose();
            var.Dispose();
        } else {
            fn.live = false;
            sub_140acf650(&fn.s);
            var.live = false;
            sub_140acf650(&var.s);
        }
    };
    if (F<std::uint32_t>(o, 0x2a0) != F<std::uint32_t>(o, 0x47c)) {
        void* e = F<void*>(o, 0x280);
        if (e != nullptr && F<void*>(e, 0xd0) == nullptr) send_ctor(e, true);
    }
    {
        void** h = F<void**>(o, 0x1f8);
        if (h != nullptr) {
            void* e = *h;
            if (e != nullptr && F<void*>(e, 0xd0) == nullptr) send_ctor(e, false);
        }
    }
    {
        void* e = F<void*>(o, 0x2b8);
        if (e != nullptr && F<void*>(e, 0xd0) == nullptr) send_ctor(e, false);
    }
    if (F<std::uint32_t>(o, 0x2a0) == F<std::uint32_t>(o, 0x47c)) {
        void* e = F<void*>(o, 0x280);
        if (e != nullptr && F<void*>(e, 0xd0) == nullptr) {
            LStr var("pos2d", 5);
            LStr fn{LStr::Uninit{}};
            fn.live = false;
            sub_140075c40(&fn.s, GB_GP(const char, 0x140c16135), &alloc[1]);  // "OnRender"
            fn.live = true;
            sub_1405ec2b0(e, &fn.s, &vl, &var.s);
            fn.Dispose();
            var.Dispose();
        }
    }
    vl.Destroy();
}


// 0x1402b4bf0: fire the global "OnUpdate" function, then send
// OnInput(VariantList(8.0f, vec2(0,0), name)) through sub_1402acce0.
void FireUpdateAndInput(void* self, const Str* name) {
    if (!HolderValid(self)) return;
    u8p g = *GB_G(u8p*, 0x140d09970);
    if (g == nullptr) return;
    VList la;
    la.Init(true);
    la.live = true;
    {
        LStr fn("OnUpdate", 8);
        u8p fo = static_cast<u8p>(sub_1405cff00(g + 0x78, &fn.s));
        sub_14008d190(F<void*>(fo, 0x18), &la);
        fn.Dispose();
    }
    VarG t1, t2, t3;
    t1.v.str.p = t1.v.str.buf;
    t1.v.str.buf[0] = 0;
    t1.v.str.len = 0;
    t1.v.sig = nullptr;
    t1.v.type = 1;
    F<float>(t1.v.data, 0) = 8.0f;
    t2.v.str.p = t2.v.str.buf;
    t2.v.str.buf[0] = 0;
    t2.v.str.len = 0;
    t2.v.sig = nullptr;
    t2.v.type = 3;
    F<std::uint64_t>(t2.v.data, 0) = 0;
    t3.v.str.p = t3.v.str.buf;
    t3.v.str.buf[0] = 0;
    t3.v.str.len = 0;
    t3.v.type = 0;
    t3.v.sig = nullptr;
    t1.mode = 1;
    t2.mode = 1;
    t3.mode = 2;
    sub_140627e00(&t3.v, name);  // Variant::Set(const string&)
    t3.mode = 1;
    VList lb;
    lb.Init(false);
    lb.live = true;
    VarG* src[3] = {&t1, &t2, &t3};
    for (int i = 0; i < 3; ++i) {
        Var* d = &lb.v[i];
        Var* s = &src[i]->v;
        d->type = s->type;
        d->ptr = s->ptr;
        std::memcpy(d->data, s->data, 16);
        sub_140ad2440(&d->str, &s->str);
        if (d->sig != nullptr) sub_140088ca0(F<void*>(d->sig, 8), d);
    }
    t3.Release();
    t2.Release();
    t1.Release();
    sub_1402acce0(self, &lb);
    lb.Destroy();
    la.Destroy();
}


// 0x1402b41a0: simulate pressing "button_ok" / "button_cancel" (cancel) of the first
// child dialog: connect two collectors to the signals at +0x48 / +0x78, call
// the button's "OnButtonSelected", compare the collected names with the
// expected list and the collected text with *expected, then rebuild the
// child (sub_1402b1b10).  Returns the match result.
std::uint32_t PressDialogButton(void* self, const Str* expected, bool cancel) {
    u8p o = static_cast<u8p>(self);
    void** kids = F<void**>(o, 0x220);
    if (F<void**>(o, 0x228) == kids) return 0;
    u8p child = static_cast<u8p>(kids[0]);
    if (!HolderValid(child)) return 0;
    std::uint8_t alloc[4];
    void* button;
    {
        const char* lit = cancel ? GB_GP(const char, 0x140c1613e)   // "button_cancel"
                             : GB_GP(const char, 0x140c1614c);  // "button_ok"
        void* root = F<void*>(child, 0x248);
        Str s;
        sub_140075c40(&s, lit, &alloc[0]);
        button = sub_1405e9310(root, &s);
        DisposeInline(&s);
    }
    if (button == nullptr) return 0;
    std::uint32_t disabled;
    {
        LStr cname{LStr::Uninit{}};
        cname.live = false;
        sub_140075c40(&cname.s, GB_GP(const char, 0x140c16156), &alloc[1]);  // "Button2D"
        cname.live = true;
        void* comp = sub_1405e98f0(button, &cname.s);
        LStr vname{LStr::Uninit{}};
        vname.live = false;
        sub_140075c40(&vname.s, GB_GP(const char, 0x140c1615f), &alloc[2]);  // "disabled"
        vname.live = true;
        u8p var = sub_1405cfad0(static_cast<u8p>(comp) + 0x40, &vname.s);
        if (F<std::int32_t>(var, 0) == 0) {
            void* sig = F<void*>(var, 0x40);
            F<std::int32_t>(var, 0) = 5;
            F<std::uint32_t>(var, 0x10) = 0;
            if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
        }
        disabled = F<std::uint32_t>(var, 0x10);
        vname.Dispose();
        cname.Dispose();
    }
    if (disabled != 0) return 0;

    std::uint32_t gen = F<std::uint32_t>(child, 0x23c);
    void* own_entity = HolderEntity(o);

    // Collected names (vector<string>) and collected text.
    struct Locals {
        std::uint64_t names[3];  // vector<string> A
        Str text;                // C
        std::uint8_t conn1[16];
        std::uint8_t conn2[16];
        int stage = 0;  // 1: A,C; 2: +conn1; 3: +conn2
        ~Locals() {
            if (stage >= 3) sub_140007050(conn2);
            if (stage >= 2) sub_140007050(conn1);
            if (stage >= 1) {
                sub_140acf650(&text);
                sub_1400776c0(names);
            }
        }
    } L;
    L.names[2] = 0;
    L.text.p = L.text.buf;
    L.text.buf[0] = 0;
    L.text.len = 0;
    L.names[0] = 0;
    L.names[1] = 0;
    L.stage = 1;

    // Each collector: boost::function (trivial functor, tagged vtable) assigned
    // into a slot (tracked-objects vector + function at +0x18), connected.
    auto fn_destroy = [](std::uintptr_t vt, void* functor) {
        if (vt != 0 && (vt & 1) == 0) {
            auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~std::uintptr_t{1});
            if (mgr != nullptr) mgr(functor, functor, 2);
        }
    };
    for (int k = 0; k < 2; ++k) {
        struct Fn {
            std::uintptr_t vt;
            void* f0;
            void* f1;
        } fn;
        alignas(16) std::uint8_t slot[0x38];
        if (k == 0) {
            fn.f0 = L.names;
            fn.vt = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c16c80)) | 1;
        } else {
            fn.f0 = L.names;
            fn.f1 = &L.text;
            fn.vt = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c16c90)) | 1;
        }
        std::memset(slot, 0, 0x20);
        {
            struct G {
                Fn* fn;
                u8p slot;
                bool armed;
                void (*destroy)(std::uintptr_t, void*);
                ~G() {
                    if (armed) {
                        destroy(fn->vt, &fn->f0);
                        destroy(F<std::uintptr_t>(slot, 0x18), slot + 0x20);
                        sub_140078310(slot);
                    }
                }
            } g{&fn, slot, true, +fn_destroy};
            if (k == 0)
                sub_1400af1d0(&fn, slot + 0x18);
            else
                sub_1400ae450(&fn, slot + 0x18);
            g.armed = false;
        }
        fn_destroy(fn.vt, &fn.f0);
        std::uint8_t conn[16];
        {
            struct G {
                u8p slot;
                int k;
                bool armed;
                ~G() {
                    if (armed) {
                        if (k == 0)
                            sub_14000fe00(slot);
                        else
                            sub_14000eef0(slot);
                    }
                }
            } g{slot, k, true};
            if (k == 0)
                sub_1400906f0(conn, F<void*>(o, 0x48), slot);
            else
                sub_14008c840(conn, F<void*>(o, 0x78), slot);
            g.armed = false;
        }
        std::memcpy(k == 0 ? L.conn1 : L.conn2, conn, 16);
        L.stage = 2 + k;
        if (k == 0)
            sub_14000fe00(slot);
        else
            sub_14000eef0(slot);
    }

    // VariantList(vec2(0,0), entity) and the OnButtonSelected call.
    VList vl;
    {
        VarG a, b;
        a.v.str.p = a.v.str.buf;
        a.v.str.buf[0] = 0;
        a.v.str.len = 0;
        a.v.sig = nullptr;
        a.v.type = 3;
        F<std::uint64_t>(a.v.data, 0) = 0;
        b.v.str.p = b.v.str.buf;
        b.v.str.buf[0] = 0;
        b.v.str.len = 0;
        b.v.sig = nullptr;
        b.v.type = 6;
        b.v.ptr = button;
        b.mode = 1;
        a.mode = 1;
        sub_140123ac0(&vl, &a.v, &b.v);
        vl.live = true;
        b.Release();
        a.Release();
    }
    {
        LStr fname{LStr::Uninit{}};
        fname.live = false;
        sub_140075c40(&fname.s, GB_GP(const char, 0x140c16168), &alloc[3]);  // "OnButtonSelected"
        fname.live = true;
        u8p fo = static_cast<u8p>(sub_1405cff00(static_cast<u8p>(button) + 0x78, &fname.s));
        sub_14008d190(F<void*>(fo, 0x18), &vl);
        fname.live = false;
        sub_140acf650(&fname.s);
    }

    // Expected names: {table[0], table[1]}.
    struct Names {
        std::uint64_t v[3];
        bool live = false;
        ~Names() {
            if (live) sub_1400776c0(v);
        }
    } exp_names;
    {
        struct Arr {
            Str s[2];
            int n = 0;
            ~Arr() {
                while (n > 0) sub_140acf650(&s[--n]);
            }
        } arr;
        const char* const* table = cancel ? GB_GP(const char* const, 0x140c16cc0)
                                      : GB_GP(const char* const, 0x140c16cb0);
        for (int i = 0; i < 2; ++i) {
            sub_140075c40(&arr.s[i], table[i], &alloc[0]);
            arr.n = i + 1;
        }
        struct {
            Str* p;
            std::uint64_t n;
        } il{arr.s, 2};
        sub_140088230(exp_names.v, &il, &alloc[1]);
        exp_names.live = true;
        arr.n = 0;
        sub_140acf650(&arr.s[1]);
        sub_140acf650(&arr.s[0]);
    }

    std::uint32_t result;
    LStr out{LStr::Uninit{}};
    out.live = false;
    {
        Str* a = reinterpret_cast<Str*>(L.names[0]);
        Str* ae = reinterpret_cast<Str*>(L.names[1]);
        Str* b = reinterpret_cast<Str*>(exp_names.v[0]);
        bool same = (reinterpret_cast<u8p>(ae) - reinterpret_cast<u8p>(a)) ==
                    (reinterpret_cast<u8p>(exp_names.v[1]) - reinterpret_cast<u8p>(b));
        if (same) {
            for (; a != ae; ++a, ++b) {
                std::uint64_t n = a->len;
                if (n != b->len || (n != 0 && std::memcmp(a->p, b->p, n) != 0)) {
                    same = false;
                    break;
                }
            }
        }
        if (!same) {
            sub_1402b1b10(child);
            out.s.p = out.s.buf;
            out.s.buf[0] = 0;
            out.s.len = 0;
            out.live = true;
            result = 0;
        } else {
            result = sub_140089620(&L.text, expected);
            sub_1402b1b10(child);
            out.s.p = out.s.buf;
            out.s.buf[0] = 0;
            out.s.len = 0;
            out.live = true;
            if (static_cast<std::uint8_t>(result) != 0) {
                result = sub_1402acfe0(child, &out.s);
                if (static_cast<std::uint8_t>(result) != 0) {
                    result = sub_140089620(&out.s, expected);
                    if (static_cast<std::uint8_t>(result) != 0) {
                        if (F<std::uint32_t>(child, 0x23c) != gen) {
                            result = 0;
                        } else {
                            bool eq = HolderEntity(o) == own_entity;
                            result = (result & ~0xffu) | (eq ? 1u : 0u);
                        }
                    }
                }
            }
        }
    }
    out.live = false;
    sub_140acf650(&out.s);
    exp_names.live = false;
    sub_1400776c0(exp_names.v);
    vl.Destroy();
    L.stage = 0;
    sub_140007050(L.conn2);
    sub_140007050(L.conn1);
    sub_140acf650(&L.text);
    sub_1400776c0(L.names);
    return result;
}


// 0x1402b1b10: per-frame update of a dialog element: optional timed
// teardown, recursive update and pruning of empty children, "OnUpdate" to
// the live entities, expiry (500 ms) of the deletion queues at +0x208 and
// +0x288, the +0x280 / picker updates, then sub_1402979c0.
void UpdateElement(void* self) {
    u8p o = static_cast<u8p>(self);
    if (!HolderValid(o) && F<void*>(o, 0x240) != nullptr) {
        sub_140297e00(o);
        return;
    }
    if (F<std::uint8_t>(o, 0x238) != 0 && F<std::uint8_t>(o, 0x1f3) == 0 &&
        sub_1400eeb70() - F<std::uint32_t>(o, 0x23c) >= F<std::uint32_t>(o, 0x488)) {
        sub_140294e90(o);
        void** h = F<void**>(o, 0x1f8);
        if (h != nullptr && *h != nullptr) DeleteEntity(static_cast<u8p>(*h));
        u8p cnt = F<u8p>(o, 0x200);
        F<void*>(o, 0x1f8) = nullptr;
        F<void*>(o, 0x200) = nullptr;
        if (cnt != nullptr) ReleaseCountInline(cnt);
        F<void*>(o, 0x240) = nullptr;
        F<void*>(o, 0x248) = nullptr;
        if (F<u8p>(o, 0x258) != F<u8p>(o, 0x250)) F<u8p>(o, 0x258) = F<u8p>(o, 0x250);
        if (F<u8p>(o, 0x270) != F<u8p>(o, 0x268)) F<u8p>(o, 0x270) = F<u8p>(o, 0x268);
        sub_140006e40(o + 0x4d0);
    }
    {
        void** it = F<void**>(o, 0x220);
        void** end = F<void**>(o, 0x228);
        while (end != it) {
            void* c = *it;
            ++it;
            sub_1402b1b10(c);
        }
    }
    // erase-remove the empty children (owned pointers, 0x4f0 bytes).
    {
        u8p* end = F<u8p*>(o, 0x228);
        u8p* first = F<u8p*>(o, 0x220);
        for (; first != end; ++first)
            if (ChildIsEmpty(*first)) break;
        if (first != end) {
            u8p* it = first + 1;
            for (; it != end; ++it) {
                if (!ChildIsEmpty(*it)) {
                    u8p v = *it;
                    *it = nullptr;
                    u8p old = *first;
                    *first = v;
                    if (old != nullptr) DeleteChild(old);
                    ++first;
                }
            }
            if (first != end) {
                u8p* tail_end = F<u8p*>(o, 0x228);
                bool tail = end != tail_end;
                if (tail) {
                    u8p* d = first;
                    for (u8p* s = end; s != tail_end; ++s, ++d) {
                        u8p v = *s;
                        *s = nullptr;
                        u8p old = *d;
                        *d = v;
                        if (old != nullptr) DeleteChild(old);
                    }
                    tail_end = F<u8p*>(o, 0x228);
                    first = reinterpret_cast<u8p*>(reinterpret_cast<u8p>(first) +
                                                   (reinterpret_cast<u8p>(tail_end) - reinterpret_cast<u8p>(end)));
                }
                if (!tail || first != tail_end) {
                    for (u8p* s = first; s != tail_end; ++s) {
                        u8p v = *s;
                        if (v != nullptr) DeleteChild(v);
                    }
                    F<u8p*>(o, 0x228) = first;
                }
            }
        }
    }
    std::uint8_t alloc;
    {
        void** h = F<void**>(o, 0x1f8);
        if (h != nullptr) {
            void* e = *h;
            if (e != nullptr && F<void*>(e, 0xd0) == nullptr) {
                LStr s{LStr::Uninit{}};
                s.live = false;
                sub_140075c40(&s.s, GB_GP(const char, 0x140c16126), &alloc);  // "OnUpdate"
                s.live = true;
                sub_1405e9590(e, &s.s);
                s.live = false;
                sub_140acf650(&s.s);
            }
        }
    }
    auto send_ctor = [&](void* e) {
        LStr s{LStr::Uninit{}};
        s.live = false;
        sub_140075c40(&s.s, GB_GP(const char, 0x140c16126), &alloc);  // "OnUpdate"
        s.live = true;
        sub_1405e9590(e, &s.s);
        s.Dispose();
    };
    {
        u8p it = F<u8p>(o, 0x208);
        u8p end = F<u8p>(o, 0x210);
        for (; it != end; it += 0x18) {
            void** pp = F<void**>(it, 0);
            if (pp == nullptr) continue;
            void* e = *pp;
            if (e == nullptr || F<void*>(e, 0xd0) != nullptr) continue;
            send_ctor(e);
        }
    }
    ExpireQueue(o + 0x208);
    {
        void* e = F<void*>(o, 0x280);
        if (e != nullptr) send_ctor(e);
    }
    {
        u8p it = F<u8p>(o, 0x288);
        u8p end = F<u8p>(o, 0x290);
        for (; it != end; it += 0x18) {
            void** pp = F<void**>(it, 0);
            if (pp == nullptr) continue;
            void* e = *pp;
            if (e == nullptr) continue;
            LStr s("OnUpdate", 8);
            sub_1405e9590(e, &s.s);
            s.Dispose();
        }
    }
    ExpireQueue(o + 0x288);
    if (F<std::uint8_t>(o, 0x320) != 0 && sub_1400eeb70() - F<std::uint32_t>(o, 0x324) > 0x1f3) {
        sub_14008aa50(o + 0x280);
        F<std::uint8_t>(o, 0x320) = 0;
        F<std::uint64_t>(o, 0x310) = 0;
        F<std::uint64_t>(o, 0x318) = 0;
    }
    if (F<void*>(o, 0x280) == nullptr && F<u8p>(o, 0x290) == F<u8p>(o, 0x288)) sub_140006e40(o + 0x2a8);
    {
        void* e = F<void*>(o, 0x2b8);
        if (e != nullptr) send_ctor(e);
    }
    if (F<std::uint8_t>(o, 0x2c1) != 0) sub_1402ac6f0(o, 1);
    sub_1402979c0(o);
}

}  // namespace gt::ui

GB_HOOK(0x1402acce0, gt::ui::SendOnInputToRoot)
GB_HOOK(0x1402ace00, gt::ui::MoveCursorToCancel)
GB_HOOK(0x1402acfe0, gt::ui::TakePendingString)
GB_HOOK(0x1402ad130, gt::ui::AnyOpenAt280)
GB_HOOK(0x1402ad230, gt::ui::HasContent)
GB_HOOK(0x1402ad280, gt::ui::AnyPickerOpen)
GB_HOOK(0x1402ad6e0, gt::ui::AnyPickerFlagged)
GB_HOOK(0x1402adb40, gt::ui::GetChildText)
GB_HOOK(0x1402adcd0, gt::ui::FocusInputString)
GB_HOOK(0x1402ade20, gt::ui::ChildScreenCenter)
GB_HOOK(0x1402ae020, gt::ui::MoveCursorToChildC)
GB_HOOK(0x1402ae170, gt::ui::MoveCursorToChild)
GB_HOOK(0x1402af100, gt::ui::MoveCursorToChild2)
GB_HOOK(0x1402ae1e0, gt::ui::GetInputStringText)
GB_HOOK(0x1402ae410, gt::ui::IsCheckboxChecked)
GB_HOOK(0x1402ae530, gt::ui::SetProgressClamped)
GB_HOOK(0x1402ae580, gt::ui::SetProgressFull)
GB_HOOK(0x1402ae5b0, gt::ui::GetProgress)
GB_HOOK(0x1402af170, gt::ui::IsCheckboxCheckedC)
GB_HOOK(0x1402ac6f0, gt::ui::ClosePicker)
GB_HOOK(0x1402ac9c0, gt::ui::SubmitPickerChoice)
GB_HOOK(0x1402ae5e0, gt::ui::ChildrenLayoutJson)
GB_HOOK(0x1402aec50, gt::ui::ElementLayoutJson)
GB_HOOK(0x1402b39b0, gt::ui::SendOnRender)
GB_HOOK(0x1402b4bf0, gt::ui::FireUpdateAndInput)
GB_HOOK(0x1402b41a0, gt::ui::PressDialogButton)
GB_HOOK(0x1402b1b10, gt::ui::UpdateElement)
