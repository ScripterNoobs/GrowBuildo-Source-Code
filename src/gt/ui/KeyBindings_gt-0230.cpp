// Batch gt-0230 (index 229, 0x14031e7c0 .. 0x14032a510): key binding options
// screen (per-action lists of SDL keycode + modifier combos), its text/button
// helpers and the button "OnButtonSelected" connector.
//
// Every function was rebuilt from out/cache/text.dis (Hex-Rays drops float
// arguments and register halves in most of them).
//
// Layouts (opaque, reached with GB_FIELD / local structs):
//   KeyCombo (8 bytes): +0 int32 SDL keycode, +4 uint16 modifiers, +6 padding.
//     Element copies of a single element move 6 bytes; push_back stores 8.
//   BindState (0x168): 15 std::vector<KeyCombo> (one per action).
//   Bindings screen owner:
//     +0x330  BindState (current bindings)
//     +0x498  int32  edited action index
//     +0x4a0  byte, +0x4b0 byte (cleared by apply / restore)
//     +0x4a8  uint64 edited slot inside the action's vector
//     +0x4b8  byte   pending-vector engaged flag, +0x4c0 std::vector<KeyCombo>
//     +0x4d8  std::string status line
//     +0x508  entity with the "Scroll" component
//   Action table: *(char**)0x140d04f00, 24-byte entries, +8 const char* name,
//     +0x10 byte flag.  Modifier mask table: *(uint16**)0x140d04450.
//
// Deferred (see work/manifest/batch_229.json): 0x140322ea0, 0x1403253f0,
// 0x140328170, 0x140329bb0.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <new>
#include <utility>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::ui::kb {

// std::__cxx11::string (GCC 16 ABI).
struct Str {
    char* ptr;           // +0x00
    std::uint64_t len;   // +0x08
    union {
        char buf[16];    // +0x10
        std::uint64_t cap;
    };
};
static_assert(sizeof(Str) == 0x20);

// std::vector<KeyCombo>, byte pointers (all arithmetic in the binary is in bytes).
struct KeyVec {
    char* begin;  // +0x00
    char* end;    // +0x08
    char* cap;    // +0x10
};
static_assert(sizeof(KeyVec) == 0x18);

struct BindState {
    KeyVec v[15];
};
static_assert(sizeof(BindState) == 0x168);

// _Rb_tree<int,...> node (0x28 bytes).
struct RbNode {
    std::int32_t color;   // +0x00
    std::uint32_t pad;
    RbNode* parent;       // +0x08
    RbNode* left;         // +0x10
    RbNode* right;        // +0x18
    std::int32_t key;     // +0x20
    std::uint32_t pad2;
};
static_assert(offsetof(RbNode, key) == 0x20);
static_assert(sizeof(RbNode) == 0x28);

struct RbTree {
    std::uint64_t cmp;    // +0x00
    RbNode header;        // +0x08 (root = header.parent at +0x10, leftmost at +0x18)
};
static_assert(offsetof(RbTree, header) == 0x08);

struct NodePair {
    RbNode* first;
    RbNode* second;
};

// boost::function<...> (vtable word + 3-pointer buffer).
struct BoostFn {
    std::uintptr_t vtable;  // +0x00
    void* buf[3];           // +0x08
};
// boost::signals2 slot: tracked-object vector + boost::function.
struct Slot {
    void* trk_begin;  // +0x00
    void* trk_end;    // +0x08
    void* trk_cap;    // +0x10
    BoostFn fn;       // +0x18
};
static_assert(offsetof(Slot, fn) == 0x18);

// boost::signals2::connection (weak_ptr<connection_body_base>).
struct Conn {
    void* px;
    void* pn;
};

using Fn = std::function<void(void*)>;

}  // namespace gt::ui::kb

using gt::ui::kb::BindState;
using gt::ui::kb::KeyVec;
using gt::ui::kb::NodePair;
using gt::ui::kb::RbNode;
using gt::ui::kb::RbTree;
using gt::ui::kb::Slot;
using gt::ui::kb::Str;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
char* sub_140ad2550(Str* s, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
Str* sub_140acf670(Str* s, std::uint64_t pos, std::uint64_t n1, const char* p, std::uint64_t n2);  // _M_replace
Str* sub_140ad2390(Str* s, const char* p, std::uint64_t n);       // string::_M_append
void sub_140ad2260(Str* s, std::uint64_t n);                      // string::reserve
void sub_1400883a0(Str* s, const char* p, std::uint64_t n);       // string construct from (p, n)
void sub_140077b60(Str* s, std::uint64_t n, std::uint64_t c);     // string construct (n, c)
RbNode* sub_140aec1b0(RbNode* x);                                 // _Rb_tree_decrement
void sub_14009d720(RbNode* x);                                    // _Rb_tree<int>::_M_erase

// original code
void* sub_140008d50();                                            // GetApp()
void* sub_14062d8d0(std::uint32_t font, void* font_mgr);          // font entry (+0x12: int16 height)
void sub_1405c79c0(void* font, float* out_rect, const char* p, std::uint64_t n, float scale);
void sub_1405f2600(void* ent, std::uint32_t font, float scale);
std::uint64_t sub_1405f30f0(void* ent, Str* text);
void* sub_1405f63c0(void* parent, const char* name, std::uint64_t name_len, float x, float y, Str* text);
std::uint64_t sub_1405f29c0(void* ent, std::int32_t v);
char* sub_1405cff00(void* vars, Str* name);                       // VariantDB::GetFunction
void sub_14008b3b0(gt::ui::kb::Conn* out, void* sig, Slot* slot); // signal::connect
void sub_1400ab140(gt::ui::kb::BoostFn* src, gt::ui::kb::BoostFn* dst);
void sub_1400040b0(Slot* slot);                                   // slot destructor
void sub_140078310(Slot* slot);                                   // tracked-object vector destructor
void* sub_140102470(void* a, void* b, std::uint64_t c, std::uint64_t d, float x, float y, std::uint32_t e,
                    std::uint32_t f, float scale, std::int32_t g);
char* sub_1405e98f0(void* ent, Str* name);                        // GetComponentByName
char* sub_1405cfad0(void* vars, Str* name);                       // VariantDB::GetVar
void sub_140088ca0(void* sig, void* var);                         // variant changed signal
void sub_1405f1a00(void* ent, std::uint32_t v);
void sub_1405f4700(void* ent, void* vec);
void sub_1400f92e0(BindState* s);                                 // BindState destructor
void sub_1405fad80(void* ent, std::uint32_t enabled);
void* sub_1405e9310(void* parent, Str* name);                     // GetEntityByName
std::uint64_t sub_1405f4f50(void* ent, float alpha);
void sub_1405f56d0(float* out_vec2, void* ent);                   // scroll position
std::uint64_t sub_140102c90(void* self, float v);
std::uint64_t sub_140328170(void* owner);
bool sub_1403253f0(BindState* s, std::uint32_t action, KeyVec* nv);
void sub_140322ea0(BindState* s, std::uint32_t action, KeyVec* nv);
const char* sub_14031e290(std::int32_t action, std::uint64_t combo, std::uint64_t mod);
std::uint64_t sub_140329bb0(void* owner, std::uint32_t v);
}

namespace gt::ui::kb {
namespace {

inline float C(std::uint64_t va) { return *reinterpret_cast<const volatile float*>(GB_GP(const float, va)); }

inline void Copy6(char* dst, const char* src) {
    *reinterpret_cast<std::int32_t*>(dst) = *reinterpret_cast<const std::int32_t*>(src);
    *reinterpret_cast<std::uint16_t*>(dst + 4) = *reinterpret_cast<const std::uint16_t*>(src + 4);
}

inline std::int32_t Key(const char* e) { return *reinterpret_cast<const std::int32_t*>(e); }
inline std::uint16_t Mod(const char* e) { return *reinterpret_cast<const std::uint16_t*>(e + 4); }

// Local std::string with the inline destructor (EH paths of the original call
// _M_dispose, which does the same).
struct LStr {
    Str s;
    LStr() { s.ptr = s.buf; }
    LStr(const LStr&) = delete;
    ~LStr() {
        if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);
    }
    void Dispose() {
        if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);
        s.ptr = s.buf;
    }
};

// Short literal (<= 15 chars) built inline.
inline void SetLit(LStr& l, const char* text, std::uint64_t n) {
    l.s.ptr = l.s.buf;
    for (std::uint64_t i = 0; i < n; ++i) l.s.buf[i] = text[i];
    l.s.buf[n] = 0;
    l.s.len = n;
}

// basic_string(basic_string&&) inline: dst is uninitialised.
inline void MoveConstruct(Str* dst, Str* src) {
    dst->ptr = dst->buf;
    if (src->ptr != src->buf) {
        dst->ptr = src->ptr;
        dst->cap = src->cap;
    } else {
        std::uint32_t n = static_cast<std::uint32_t>(src->len + 1) & 0x3f;
        for (std::uint32_t i = 0; i < n; ++i) dst->buf[i] = src->buf[i];
    }
    dst->len = src->len;
    src->ptr = src->buf;
    src->buf[0] = 0;
    src->len = 0;
}

// basic_string::operator=(basic_string&&) inline (std::allocator).
inline void MoveAssign(Str* dst, Str* src) {
    char* old = dst->ptr;
    if (src->ptr != src->buf) {
        if (old != dst->buf) {
            std::uint64_t old_cap = dst->cap;
            dst->ptr = src->ptr;
            dst->len = src->len;
            dst->cap = src->cap;
            if (old != nullptr) {
                src->ptr = old;
                src->cap = old_cap;
            } else {
                src->ptr = src->buf;
            }
        } else {
            dst->ptr = src->ptr;
            dst->len = src->len;
            dst->cap = src->cap;
            src->ptr = src->buf;
        }
    } else {
        std::uint64_t n = src->len;
        if (n != 0) {
            if (n == 1)
                dst->ptr[0] = src->buf[0];
            else
                std::memcpy(dst->ptr, src->buf, n);
        }
        dst->ptr[n] = 0;
        dst->len = n;
    }
    src->ptr[0] = 0;
    src->len = 0;
}

inline void VarSetU32(char* var, std::uint32_t v) {
    GB_FIELD(std::int32_t, var, 0x0) = 5;
    GB_FIELD(std::uint32_t, var, 0x10) = v;
    void* sig = GB_FIELD(void*, var, 0x40);
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), var);
}

inline void CheckAppend(const Str& s, std::uint64_t n) {
    if (0x7ffffffffffffffeull - s.len < n) sub_140b99a30(GB_GP(const char, 0x140c245c4));  // "basic_string::append"
}

inline void DestroyStateReverse(BindState* s) {
    KeyVec* p = &s->v[14];
    for (;;) {
        if (p->begin != nullptr) sub_140af1ff0(p->begin, static_cast<std::uint64_t>(p->cap - p->begin));
        if (p == &s->v[0]) break;
        --p;
    }
}

inline char* Table() { return GB_G(char*, 0x140d04f00); }

}  // namespace

// 0x14031e7c0  std::vector<KeyCombo>::_M_assign_aux(first, last)
void AssignRange(KeyVec* v, const char* first, const char* last) {
    char* b = v->begin;
    std::uint64_t n = static_cast<std::uint64_t>(last - first);
    if (static_cast<std::uint64_t>(v->cap - b) < n) {
        if (n > 0x7ffffffffffffff8ull) sub_140b99a30(GB_GP(const char, 0x140c24600));
        char* p = static_cast<char*>(sub_140af2030(n));
        std::memcpy(p, first, n);
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(v->cap - b));
        v->begin = p;
        v->end = p + n;
        v->cap = p + n;
        return;
    }
    char* e = v->end;
    std::int64_t sz = e - b;
    if (static_cast<std::uint64_t>(sz) < n) {
        const char* mid = first + sz;
        if (sz > 8) {
            std::memmove(b, first, static_cast<std::size_t>(sz));
            e = v->end;
        } else if (sz == 8) {
            Copy6(b, first);
        }
        std::int64_t rest = last - mid;
        if (rest > 0) e = static_cast<char*>(std::memcpy(e, mid, static_cast<std::size_t>(rest))) + rest;
        v->end = e;
        return;
    }
    std::int64_t sn = static_cast<std::int64_t>(n);
    if (sn > 8) {
        std::memmove(b, first, n);
        b += sn;
        e = v->end;
    } else if (sn == 8) {
        Copy6(b, first);
        b += 8;
    }
    if (b != e) v->end = b;
}

// 0x14031e910  fit text: choose font 0/1 and scale so the text fits max_w
std::uint64_t FitText(void* ent, Str* text, float max_w, float size) {
    char* app = static_cast<char*>(sub_140008d50());
    float scale = size / static_cast<float>(GB_FIELD(std::int16_t, sub_14062d8d0(0, app + 0x2c0), 0x12));
    std::uint32_t font;
    void* f;
    if (C(0x140c24a6c) >= scale) {
        app = static_cast<char*>(sub_140008d50());
        font = 0;
        f = sub_14062d8d0(0, app + 0x2c0);
    } else {
        app = static_cast<char*>(sub_140008d50());
        font = 1;
        scale = size / static_cast<float>(GB_FIELD(std::int16_t, sub_14062d8d0(1, app + 0x2c0), 0x12));
        app = static_cast<char*>(sub_140008d50());
        f = sub_14062d8d0(1, app + 0x2c0);
    }
    float rect[4];
    sub_1405c79c0(f, rect, text->ptr, text->len, scale);
    float w = rect[2] - rect[0];
    if (w > max_w) {
        float r = max_w / w;
        scale = scale * r;
    }
    sub_1405f2600(ent, font, scale);
    return sub_1405f30f0(ent, text);
}

// 0x14031ea40  create a fitted text label
std::uint64_t CreateFittedLabel(void* parent, const char* name, const float* pos, Str* text, float max_w,
                                float size) {
    void* ent;
    {
        LStr copy;
        {
            std::uint64_t n = text->len;
            const char* src = text->ptr;
            if (n > 0xf) {
                std::uint64_t c = n;
                copy.s.ptr = sub_140ad2550(&copy.s, &c, 0);
                copy.s.cap = c;
                n = c;
            }
            std::memcpy(copy.s.ptr, src, n + 1);
            copy.s.len = n;
        }
        const float x = pos[0];
        const float y = pos[1];
        LStr nm;
        {
            std::uint64_t n = std::strlen(name);
            if (n > 0xf) {
                std::uint64_t c = n;
                nm.s.ptr = sub_140ad2550(&nm.s, &c, 0);
                nm.s.cap = c;
                std::memcpy(nm.s.ptr, name, n);
                n = c;
            } else if (n == 1) {
                nm.s.buf[0] = name[0];
            } else if (n != 0) {
                std::memcpy(nm.s.ptr, name, n);
            }
            nm.s.ptr[n] = 0;
            nm.s.len = n;
        }
        ent = sub_1405f63c0(parent, nm.s.ptr, nm.s.len, x, y, &copy.s);
    }
    FitText(ent, text, max_w, size);
    return sub_1405f29c0(ent, 150);
}

// 0x14031ecd0  connect a std::function to the entity's "OnButtonSelected" signal
void ConnectButtonSelected(char* ent, Fn* fn) {
    LStr name;
    {
        std::uint64_t c = 16;
        char* p = sub_140ad2550(&name.s, &c, 0);
        name.s.ptr = p;
        name.s.cap = c;
        std::memcpy(p, GB_GP(const char, 0x140c24a70), 16);  // "OnButtonSelected"
        name.s.ptr[c] = 0;
        name.s.len = c;
    }
    char* var = sub_1405cff00(ent + 0x78, &name.s);
    {
        Fn f0(std::move(*fn));
        Slot slot;
        slot.trk_begin = nullptr;
        slot.trk_end = nullptr;
        slot.trk_cap = nullptr;
        slot.fn.vtable = 0;
        struct SlotGuard {
            Slot* s;
            int state;  // 0: not yet assigned, 1: assigned, 2: done
            ~SlotGuard() {
                if (state == 0) {
                    std::uintptr_t vt = s->fn.vtable;
                    if (vt != 0 && (vt & 1) == 0) {
                        auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~std::uintptr_t{1});
                        if (mgr != nullptr) mgr(s->fn.buf, s->fn.buf, 2);
                    }
                    sub_140078310(s);
                } else if (state == 1) {
                    sub_1400040b0(s);
                }
            }
        } slot_guard{&slot, 0};
        {
            Fn f1(f0);
            Fn f2(f1);
            BoostFn tmp;
            struct TmpGuard {
                BoostFn* f;
                bool live;
                ~TmpGuard() {
                    if (!live) return;
                    std::uintptr_t vt = f->vtable;
                    if (vt != 0 && (vt & 1) == 0) {
                        auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~std::uintptr_t{1});
                        if (mgr != nullptr) mgr(f->buf, f->buf, 2);
                    }
                }
            } tmp_guard{&tmp, false};
            {
                Fn f3(f2);
                Fn f4(f3);
                void* heap;
                {
                    Fn f5(f4);
                    Fn f6(f5);
                    {
                        Fn f7(f6);
                        heap = sub_140af2030(0x20);
                        std::memset(heap, 0, 0x20);
                        try {
                            new (heap) Fn(f7);
                        } catch (...) {
                            sub_140af1ff0(heap, 0x20);
                            throw;
                        }
                    }
                }
                tmp.buf[0] = heap;
                tmp.vtable = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c24990));
                tmp_guard.live = true;
            }
            sub_1400ab140(&tmp, &slot.fn);
            slot_guard.state = 1;
            tmp_guard.live = false;
            {
                std::uintptr_t vt = tmp.vtable;
                if (vt != 0 && (vt & 1) == 0) {
                    auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~std::uintptr_t{1});
                    if (mgr != nullptr) mgr(tmp.buf, tmp.buf, 2);
                }
            }
        }
        Conn conn;
        sub_14008b3b0(&conn, GB_FIELD(void*, var, 0x18), &slot);
        if (conn.pn != nullptr) {
            if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(static_cast<char*>(conn.pn) + 0xc), 1,
                                   __ATOMIC_SEQ_CST) == 0) {
                void** vt = *static_cast<void***>(conn.pn);
                void* destroy = vt[3];
                if (GB_RUNTIME_TO_VA(destroy) == 0x1400014a0)
                    reinterpret_cast<void (*)(void*)>(vt[1])(conn.pn);
                else
                    reinterpret_cast<void (*)(void*)>(destroy)(conn.pn);
            }
        }
        slot_guard.state = 2;
        sub_1400040b0(&slot);
    }
}

// 0x14031f640  button factory lambda: create the button, style it and hook its callback
void CreateBindingButton(void** cl, std::uint64_t* a2, std::int32_t col, float row, std::uint64_t a5, Fn* cb,
                         std::int32_t a7) {
    float** P = static_cast<float**>(cl[0]);
    const float scale = static_cast<float>(static_cast<std::int32_t>(
                            static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)) * C(0x140c24a80))) *
                        C(0x140c24a84);
    const std::uint32_t e = *static_cast<std::uint32_t*>(cl[2]);
    const std::uint32_t f = *static_cast<std::uint32_t*>(cl[3]);
    const float y = row * *P[3] + *P[2];
    const float x = static_cast<float>(col) * *P[1] + *P[0];
    void* ent = sub_140102470(cl[4], *static_cast<void**>(cl[1]), *a2, a5, x, y, e, f, scale, a7);
    char* comp;
    {
        LStr s;
        SetLit(s, "Button2D", 8);
        comp = sub_1405e98f0(ent, &s.s);
    }
    if (comp != nullptr) {
        LStr s;
        SetLit(s, "buttonStyle", 11);
        VarSetU32(sub_1405cfad0(comp + 0x40, &s.s), 0);
    }
    sub_1405f1a00(ent, 0);
    {
        alignas(16) std::uint64_t z[2] = {0, 0};
        sub_1405f4700(ent, z);
    }
    Fn local(std::move(*cb));
    ConnectButtonSelected(static_cast<char*>(ent), &local);
}

// 0x140321fd0  _Rb_tree<int>::_M_copy (structural copy of a subtree)
RbNode* RbCopy(const RbNode* x, RbNode* p) {
    RbNode* top = static_cast<RbNode*>(sub_140af2030(0x28));
    top->right = nullptr;
    top->key = x->key;
    top->left = nullptr;
    top->color = x->color;
    top->parent = p;
    try {
        if (x->right != nullptr) top->right = RbCopy(x->right, top);
        p = top;
        x = x->left;
        while (x != nullptr) {
            RbNode* y = static_cast<RbNode*>(sub_140af2030(0x28));
            y->key = x->key;
            y->right = nullptr;
            y->left = nullptr;
            y->color = x->color;
            p->left = y;
            y->parent = p;
            if (x->right != nullptr) y->right = RbCopy(x->right, y);
            p = y;
            x = x->left;
        }
    } catch (...) {
        sub_14009d720(top);
        throw;
    }
    return top;
}

// 0x1403220d0  normalise an SDL key/modifier combo (right modifiers -> left,
// partial modifier pairs -> both, strip the key's own modifier bit)
std::uint64_t NormalizeCombo(std::uint32_t key, std::uint32_t mod) {
    std::uint32_t idx = key - 0x400000e4u;
    if (idx <= 3)
        key -= 4;
    else
        idx = key - 0x400000e0u;
    std::uint16_t m = static_cast<std::uint16_t>(mod & 0x4fc3);
    if ((mod & 0xc0) != 0) m = static_cast<std::uint16_t>(m | 0xc0);
    if ((m & 0x300) != 0) m = static_cast<std::uint16_t>(m | 0x300);
    if ((m & 0x3) != 0) m = static_cast<std::uint16_t>(m | 0x3);
    if ((m & 0xc00) != 0) m = static_cast<std::uint16_t>(m | 0xc00);
    if (idx <= 7) m = static_cast<std::uint16_t>(m & ~GB_G(const std::uint16_t*, 0x140d04450)[idx]);
    return (static_cast<std::uint64_t>(m) << 32) | key;
}

// 0x140322160  BindState default constructor (default key bindings)
BindState* BindStateInit(BindState* s) {
    std::memset(s, 0, sizeof(BindState));
    struct Guard {
        BindState* s;
        bool done;
        ~Guard() {
            if (!done) sub_1400f92e0(s);
        }
    } g{s, false};
    const char* t;
    std::uint64_t one;
    t = GB_GP(const char, 0x140c24a10);
    AssignRange(&s->v[0], t, t + 0x10);
    t = GB_GP(const char, 0x140c24a00);
    AssignRange(&s->v[1], t, t + 0x10);
    t = GB_GP(const char, 0x140c249e0);
    AssignRange(&s->v[2], t, t + 0x20);
    t = GB_GP(const char, 0x140c249c0);
    AssignRange(&s->v[3], t, t + 0x10);
    one = 0x400000e2;
    AssignRange(&s->v[4], reinterpret_cast<const char*>(&one), reinterpret_cast<const char*>(&one) + 8);
    t = GB_GP(const char, 0x140c249b0);
    AssignRange(&s->v[10], t, t + 0x10);
    one = 0x4000003c;
    AssignRange(&s->v[11], reinterpret_cast<const char*>(&one), reinterpret_cast<const char*>(&one) + 8);
    one = 0x4000003d;
    AssignRange(&s->v[12], reinterpret_cast<const char*>(&one), reinterpret_cast<const char*>(&one) + 8);
    t = GB_GP(const char, 0x140c249a0);
    AssignRange(&s->v[13], t, t + 0x8);
    one = 0x40000044;
    AssignRange(&s->v[14], reinterpret_cast<const char*>(&one), reinterpret_cast<const char*>(&one) + 8);
    g.done = true;
    return s;
}

// 0x140322310  does action `idx` contain the combo?
bool ActionHasCombo(BindState* s, std::uint32_t idx, std::int32_t key, std::uint16_t mod) {
    const KeyVec& v = s->v[idx];
    const char* p = v.begin;
    for (; p != v.end; p += 8)
        if (Key(p) == key && Mod(p) == mod) break;
    return v.end != p;
}

// 0x140322430  first action using the combo: {found (low byte), index (high dword)};
// a modifier combo also matches unmodified entries of actions whose table flag is set.
// (The original leaves the caller's rbx in the high dword when nothing is found;
// this returns 0 there.)
std::uint64_t FindComboAction(BindState* s, std::int32_t key, std::uint16_t mod) {
    for (std::int64_t i = 0; i != 14; ++i) {
        const KeyVec& v = s->v[i];
        const char* p = v.begin;
        for (; p != v.end; p += 8)
            if (Key(p) == key && Mod(p) == mod) break;
        if (p != v.end) return (static_cast<std::uint64_t>(static_cast<std::uint32_t>(i)) << 32) | 1;
    }
    if (mod != 0) {
        const char* table = Table();
        for (std::int64_t i = 0; i != 14; ++i) {
            if (table[i * 24 + 0x10] == 0) continue;
            const KeyVec& v = s->v[i];
            const char* p = v.begin;
            for (; p != v.end; p += 8)
                if (Key(p) == key && Mod(p) == 0) break;
            if (p != v.end) return (static_cast<std::uint64_t>(static_cast<std::uint32_t>(i)) << 32) | 1;
        }
    }
    return 0;
}

// 0x140322d40  std::vector<KeyCombo>::operator=(const vector&)
void AssignVec(KeyVec* d, const KeyVec* s) {
    if (s == d) return;
    char* b = d->begin;
    const char* sb = s->begin;
    std::uint64_t n = static_cast<std::uint64_t>(s->end - sb);
    if (static_cast<std::uint64_t>(d->cap - b) < n) {
        char* p = static_cast<char*>(sub_140af2030(n));
        p = static_cast<char*>(std::memcpy(p, sb, n));
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(d->cap - b));
        d->begin = p;
        d->cap = p + n;
        d->end = p + n;
        return;
    }
    std::int64_t sz = d->end - b;
    if (static_cast<std::uint64_t>(sz) < n) {
        char* e = d->end;
        if (sz > 8) {
            std::memmove(b, sb, static_cast<std::size_t>(sz));
            e = d->end;
            b = d->begin;
            sz = e - b;
            sb = s->begin;
        } else if (sz == 8) {
            Copy6(b, sb);
        }
        const char* mid = sb + sz;
        std::int64_t rest = s->end - mid;
        char* ne = b + n;
        if (rest > 0) {
            std::memcpy(e, mid, static_cast<std::size_t>(rest));
            ne = d->begin + n;
        }
        d->end = ne;
        return;
    }
    std::int64_t sn = static_cast<std::int64_t>(n);
    if (sn > 8) {
        std::memmove(b, sb, n);
        d->end = d->begin + n;
    } else {
        if (sn == 8) Copy6(b, sb);
        d->end = b + n;
    }
}

// 0x140327c40  _Rb_tree<int>::_M_get_insert_unique_pos
NodePair* GetInsertUniquePos(NodePair* out, RbTree* t, std::int32_t k) {
    RbNode* y = &t->header;
    RbNode* x = t->header.parent;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < x->key;
        x = comp ? x->left : x->right;
    }
    RbNode* j = y;
    if (comp) {
        if (j == t->header.left) {
            out->second = y;
            out->first = nullptr;
            return out;
        }
        j = sub_140aec1b0(j);
    }
    if (k > j->key) {
        out->second = y;
        out->first = nullptr;
    } else {
        out->second = nullptr;
        out->first = j;
    }
    return out;
}

// 0x140327d00  enable/disable a binding button and fade its BGRect
std::uint64_t SetBindingButtonEnabled(char* ent, std::uint8_t enabled) {
    {
        LStr a;
        SetLit(a, "Button2D", 8);
        char* comp = sub_1405e98f0(ent, &a.s);
        LStr b;
        SetLit(b, "disabled", 8);
        VarSetU32(sub_1405cfad0(comp + 0x40, &b.s), static_cast<std::uint8_t>(enabled ^ 1));
    }
    sub_1405fad80(ent, enabled);
    void* parent = GB_FIELD(void*, ent, 0xd0);
    const float alpha = enabled != 0 ? C(0x140c24a6c) : 0.0f;
    void* child;
    {
        LStr nm;
        sub_1400883a0(&nm.s, GB_FIELD(const char*, ent, 0x28), GB_FIELD(std::uint64_t, ent, 0x30));
        Str* r = sub_140acf670(&nm.s, 0, 0, GB_GP(const char, 0x140c246a1), 6);  // "BGRect"
        LStr bg;
        MoveConstruct(&bg.s, r);
        child = sub_1405e9310(parent, &bg.s);
    }
    return sub_1405f4f50(child, alpha);
}

// 0x140327f20  "binding_" + std::string(1, c)
Str* BindingName(Str* out, std::uint64_t c) {
    LStr s;
    s.s.buf[0] = 0;
    s.s.len = 0;
    sub_140077b60(&s.s, 1, c);
    Str* r = sub_140acf670(&s.s, 0, 0, GB_GP(const char, 0x140c246a8), 8);  // "binding_"
    MoveConstruct(out, r);
    return out;
}

// 0x140328d90  "restore defaults" lambda
std::uint64_t RestoreDefaults(char** cl) {
    char* o = cl[0];
    BindState d;
    BindStateInit(&d);
    KeyVec* dst = reinterpret_cast<KeyVec*>(o + 0x330);
    for (int i = 0; i < 15; ++i) {
        KeyVec src = d.v[i];
        d.v[i].begin = nullptr;
        d.v[i].end = nullptr;
        char* ob = dst[i].begin;
        char* oc = dst[i].cap;
        d.v[i].cap = nullptr;
        dst[i] = src;
        if (ob != nullptr) sub_140af1ff0(ob, static_cast<std::uint64_t>(oc - ob));
    }
    DestroyStateReverse(&d);
    GB_FIELD(std::uint8_t, o, 0x4a0) = 0;
    GB_FIELD(std::uint8_t, o, 0x4b0) = 0;
    if (GB_FIELD(std::uint8_t, o, 0x4b8) != 0) {
        char* b = GB_FIELD(char*, o, 0x4c0);
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(GB_FIELD(char*, o, 0x4d0) - b));
        GB_FIELD(std::uint8_t, o, 0x4b8) = 0;
    }
    sub_140acf670(reinterpret_cast<Str*>(o + 0x4d8), 0, GB_FIELD(std::uint64_t, o, 0x4e0),
                  GB_GP(const char, 0x140c24738), 0x21);  // "Defaults restored. Apply to save."
    return sub_140328170(cl[0]);
}

// 0x140328ec0  mouse wheel over the bindings list
void ScrollBindings(char* self, float delta) {
    float v;
    {
        LStr a;
        SetLit(a, "Scroll", 6);
        char* comp = sub_1405e98f0(GB_FIELD(void*, self, 0x508), &a.s);
        LStr b;
        SetLit(b, "boundsRect", 10);
        char* var = sub_1405cfad0(comp + 0x40, &b.s);
        if (GB_FIELD(std::int32_t, var, 0x0) != 0) {
            v = GB_FIELD(float, var, 0x14);
        } else {
            void* sig = GB_FIELD(void*, var, 0x40);
            GB_FIELD(std::int32_t, var, 0x0) = 8;
            GB_FIELD(std::uint64_t, var, 0x10) = 0;
            GB_FIELD(std::uint64_t, var, 0x18) = 0;
            if (sig != nullptr) {
                sub_140088ca0(GB_FIELD(void*, sig, 0x8), var);
                v = GB_FIELD(float, var, 0x14);
            } else {
                v = 0.0f;
            }
        }
    }
    if (0.0f > v) {
        float pos[4];
        sub_1405f56d0(pos, GB_FIELD(void*, self, 0x508));
        const float d = delta / v;
        sub_140102c90(self, pos[1] - d);
    }
}

// 0x140329060  apply a new combo list to the edited action (with conflict report)
std::uint64_t ApplyActionBindings(char* o, KeyVec* nv) {
    GB_FIELD(std::uint8_t, o, 0x4a0) = 0;
    GB_FIELD(std::uint8_t, o, 0x4b0) = 0;
    if (GB_FIELD(std::uint8_t, o, 0x4b8) != 0) {
        char* b = GB_FIELD(char*, o, 0x4c0);
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(GB_FIELD(char*, o, 0x4d0) - b));
        GB_FIELD(std::uint8_t, o, 0x4b8) = 0;
    }
    Str* status = reinterpret_cast<Str*>(o + 0x4d8);
    BindState* cur = reinterpret_cast<BindState*>(o + 0x330);
    status->ptr[0] = 0;
    status->len = 0;
    if (!sub_1403253f0(cur, GB_FIELD(std::uint32_t, o, 0x498), nv)) return sub_140328170(o);

    BindState copies;
    struct CopyGuard {
        BindState* c;
        int built;  // < 0: complete
        ~CopyGuard() {
            if (built < 0) {
                sub_1400f92e0(c);
                return;
            }
            KeyVec* p = &c->v[built];
            while (p != &c->v[0]) {
                --p;
                if (p->begin != nullptr) sub_140af1ff0(p->begin, static_cast<std::uint64_t>(p->cap - p->begin));
            }
        }
    } guard{&copies, 0};
    for (int i = 0; i < 15; ++i) {
        const char* sb = cur->v[i].begin;
        std::int64_t n = cur->v[i].end - sb;
        copies.v[i].begin = nullptr;
        copies.v[i].cap = nullptr;
        char* e;
        if (n != 0) {
            char* p = static_cast<char*>(sub_140af2030(static_cast<std::uint64_t>(n)));
            e = p + n;
            copies.v[i].begin = p;
            copies.v[i].cap = e;
            std::memcpy(p, sb, static_cast<std::size_t>(n));
        } else {
            e = nullptr;
        }
        copies.v[i].end = e;
        guard.built = i + 1;
    }
    guard.built = -1;

    sub_140322ea0(&copies, GB_FIELD(std::uint32_t, o, 0x498), nv);
    {
        LStr names;
        names.s.buf[0] = 0;
        names.s.len = 0;
        for (std::int64_t i = 0; i != 15; ++i) {
            if (GB_FIELD(std::int32_t, o, 0x498) == static_cast<std::int32_t>(i)) continue;
            const char* cb = copies.v[i].begin;
            const char* ce = copies.v[i].end;
            const char* ob = cur->v[i].begin;
            if (ce - cb == cur->v[i].end - ob) {
                bool same = true;
                for (; cb != ce; cb += 8, ob += 8) {
                    if (Key(cb) != Key(ob) || Mod(cb) != Mod(ob)) {
                        same = false;
                        break;
                    }
                }
                if (same) continue;
            }
            if (names.s.len != 0) {
                CheckAppend(names.s, 2);
                sub_140ad2390(&names.s, GB_GP(const char, 0x140c2475a), 2);  // ", "
                const char* nm = GB_FIELD(const char*, Table(), i * 24 + 8);
                std::uint64_t n = std::strlen(nm);
                CheckAppend(names.s, n);
                sub_140ad2390(&names.s, nm, n);
            } else {
                const char* nm = GB_FIELD(const char*, Table(), i * 24 + 8);
                std::uint64_t n = std::strlen(nm);
                sub_140ad2390(&names.s, nm, n);
            }
        }
        const char* np = names.s.ptr;
        const std::uint64_t nl = names.s.len;
        {
            LStr msg;
            msg.s.buf[0] = 0;
            msg.s.len = 0;
            sub_140ad2260(&msg.s, nl + 10);
            CheckAppend(msg.s, 10);
            sub_140ad2390(&msg.s, GB_GP(const char, 0x140c2475d), 10);  // "In use by "
            CheckAppend(msg.s, nl);
            sub_140ad2390(&msg.s, np, nl);
            CheckAppend(msg.s, 38);
            Str* r = sub_140ad2390(&msg.s, GB_GP(const char, 0x140c24768), 38);  // ". Choose Reassign ..."
            LStr tmp;
            MoveConstruct(&tmp.s, r);
            MoveAssign(status, &tmp.s);
            tmp.Dispose();
            msg.Dispose();
        }
        if (GB_FIELD(std::uint8_t, o, 0x4b8) != 0) {
            AssignVec(reinterpret_cast<KeyVec*>(o + 0x4c0), nv);
        } else {
            std::int64_t n = nv->end - nv->begin;
            GB_FIELD(char*, o, 0x4c0) = nullptr;
            GB_FIELD(char*, o, 0x4c8) = nullptr;
            GB_FIELD(char*, o, 0x4d0) = nullptr;
            char* p = nullptr;
            if (n != 0) {
                p = static_cast<char*>(sub_140af2030(static_cast<std::uint64_t>(n)));
                GB_FIELD(char*, o, 0x4c0) = p;
                GB_FIELD(char*, o, 0x4c8) = p;
                GB_FIELD(char*, o, 0x4d0) = p + n;
            }
            std::int64_t m = nv->end - nv->begin;
            if (m > 0) p = static_cast<char*>(std::memcpy(p, nv->begin, static_cast<std::size_t>(m))) + m;
            GB_FIELD(char*, o, 0x4c8) = p;
            GB_FIELD(std::uint8_t, o, 0x4b8) = 1;
        }
        names.Dispose();
    }
    guard.built = 15;  // normal path: reverse destruction of all 15 copies
    {
        KeyVec* p = &copies.v[15];
        for (;;) {
            --p;
            if (p->begin != nullptr) sub_140af1ff0(p->begin, static_cast<std::uint64_t>(p->cap - p->begin));
            if (p == &copies.v[0]) break;
        }
        guard.built = 0;
    }
    return sub_140328170(o);
}

// 0x1403296c0  "reset this action" lambda: apply the default list of the edited action
void ResetActionToDefault(char** cl) {
    char* o = cl[0];
    BindState d;
    BindStateInit(&d);
    struct Guard {
        BindState* s;
        bool done;
        ~Guard() {
            if (!done) sub_1400f92e0(s);
        }
    } g{&d, false};
    ApplyActionBindings(o, &d.v[GB_FIELD(std::int32_t, cl[0], 0x498)]);
    g.done = true;
    DestroyStateReverse(&d);
}

// 0x140329750  key captured for the edited slot
void OnKeyCaptured(char* o, std::uint64_t combo) {
    GB_FIELD(std::uint8_t, o, 0x4b0) = 0;
    const std::int32_t key = static_cast<std::int32_t>(combo);
    const std::uint16_t mod = static_cast<std::uint16_t>(combo >> 32);
    const char* msg = sub_14031e290(GB_FIELD(std::int32_t, o, 0x498), combo, mod);
    if (msg != nullptr) {
        std::uint64_t n = std::strlen(msg);
        sub_140acf670(reinterpret_cast<Str*>(o + 0x4d8), 0, GB_FIELD(std::uint64_t, o, 0x4e0), msg, n);
        sub_140328170(o);
        return;
    }
    const KeyVec& src = reinterpret_cast<BindState*>(o + 0x330)->v[GB_FIELD(std::int32_t, o, 0x498)];
    KeyVec v;
    v.begin = nullptr;
    v.cap = nullptr;
    std::uint64_t alloc = static_cast<std::uint64_t>(src.end - src.begin);
    struct Guard {
        KeyVec* v;
        bool live;
        ~Guard() {
            if (live && v->begin != nullptr) sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
        }
    } g{&v, true};
    if (alloc != 0) {
        const char* sb = src.begin;
        v.begin = static_cast<char*>(sub_140af2030(alloc));
        v.cap = v.begin + alloc;
        std::int64_t n = src.end - sb;
        v.end = v.begin;
        if (n > 0) {
            std::memcpy(v.begin, sb, static_cast<std::size_t>(n));
            v.end = v.begin + n;
        }
    } else {
        v.end = nullptr;
    }
    const std::uint64_t slot = GB_FIELD(std::uint64_t, o, 0x4a8);
    const char* it = v.begin;
    for (; it != v.end; it += 8)
        if (Key(it) == key && Mod(it) == mod) break;
    if (it != v.end && slot != static_cast<std::uint64_t>((it - v.begin) >> 3)) {
        sub_140acf670(reinterpret_cast<Str*>(o + 0x4d8), 0, GB_FIELD(std::uint64_t, o, 0x4e0),
                      GB_GP(const char, 0x140c24790), 0x22);  // "This action already uses that key."
        sub_140328170(o);
        g.live = false;
        sub_140af1ff0(v.begin, alloc);
        return;
    }
    const std::uint64_t size = static_cast<std::uint64_t>(v.end - v.begin) >> 3;
    if (slot != size) {
        *reinterpret_cast<std::int32_t*>(v.begin + slot * 8) = key;
        *reinterpret_cast<std::uint16_t*>(v.begin + slot * 8 + 4) = mod;
        ApplyActionBindings(o, &v);
        g.live = false;
        if (v.begin != nullptr) sub_140af1ff0(v.begin, static_cast<std::uint64_t>(v.cap - v.begin));
        return;
    }
    if (v.end != v.cap) {
        *reinterpret_cast<std::uint64_t*>(v.end) = combo;
        v.end += 8;
    } else {
        // _M_realloc_append
        if (size == 0x0fffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140c24687));
        std::uint64_t grow = size != 0 ? size : 1;
        std::uint64_t nc = size + grow;
        if (nc > 0x0fffffffffffffffull) nc = 0x0fffffffffffffffull;
        const std::uint64_t bytes = nc * 8;
        char* p = static_cast<char*>(sub_140af2030(bytes));
        char* ob = v.begin;
        char* oe = v.end;
        *reinterpret_cast<std::uint64_t*>(p + (oe - ob)) = combo;
        char* ne;
        if (ob == oe) {
            ne = p;
        } else {
            ne = p + (oe - ob);
            std::memcpy(p, ob, static_cast<std::size_t>(oe - ob));
        }
        ne += 8;
        if (ob != nullptr) sub_140af1ff0(ob, alloc);
        v.begin = p;
        v.end = ne;
        v.cap = p + bytes;
    }
    ApplyActionBindings(o, &v);
    g.live = false;
    sub_140af1ff0(v.begin, static_cast<std::uint64_t>(v.cap - v.begin));
}

// 0x14032a510  checkbox/option lambda: read the uint variant and forward it
std::uint64_t OnUIntOption(void** cl, char* var) {
    void* o = cl[0];
    std::uint32_t v;
    if (GB_FIELD(std::int32_t, var, 0x0) != 0) {
        v = GB_FIELD(std::uint32_t, var, 0x10);
    } else {
        void* sig = GB_FIELD(void*, var, 0x40);
        GB_FIELD(std::int32_t, var, 0x0) = 5;
        GB_FIELD(std::uint32_t, var, 0x10) = 0;
        if (sig != nullptr) {
            sub_140088ca0(GB_FIELD(void*, sig, 0x8), var);
            v = GB_FIELD(std::uint32_t, var, 0x10);
        } else {
            v = 0;
        }
    }
    return sub_140329bb0(o, v);
}

}  // namespace gt::ui::kb

GB_HOOK(0x14031e7c0, gt::ui::kb::AssignRange)
GB_HOOK(0x14031e910, gt::ui::kb::FitText)
GB_HOOK(0x14031ea40, gt::ui::kb::CreateFittedLabel)
GB_HOOK(0x14031ecd0, gt::ui::kb::ConnectButtonSelected)
GB_HOOK(0x14031f640, gt::ui::kb::CreateBindingButton)
GB_HOOK(0x140321fd0, gt::ui::kb::RbCopy)
GB_HOOK(0x1403220d0, gt::ui::kb::NormalizeCombo)
GB_HOOK(0x140322160, gt::ui::kb::BindStateInit)
GB_HOOK(0x140322310, gt::ui::kb::ActionHasCombo)
GB_HOOK(0x140322430, gt::ui::kb::FindComboAction)
GB_HOOK(0x140322d40, gt::ui::kb::AssignVec)
GB_HOOK(0x140327c40, gt::ui::kb::GetInsertUniquePos)
GB_HOOK(0x140327d00, gt::ui::kb::SetBindingButtonEnabled)
GB_HOOK(0x140327f20, gt::ui::kb::BindingName)
GB_HOOK(0x140328d90, gt::ui::kb::RestoreDefaults)
GB_HOOK(0x140328ec0, gt::ui::kb::ScrollBindings)
GB_HOOK(0x140329060, gt::ui::kb::ApplyActionBindings)
GB_HOOK(0x1403296c0, gt::ui::kb::ResetActionToDefault)
GB_HOOK(0x140329750, gt::ui::kb::OnKeyCaptured)
GB_HOOK(0x14032a510, gt::ui::kb::OnUIntOption)
