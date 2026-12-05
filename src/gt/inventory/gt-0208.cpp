// Batch gt-0208 (work/batches.json index 207): gt-app functions at
// 0x1402cc0d0..0x1402ce604.  Inventory bar / item grid rendering
// ("ItemRender" boost::function managers, "RectRender" border setup,
// "game/inv_select.rttex" selection marker, "defaultInventoryHeight",
// "pos2d" slide-in/out interpolation) plus the global
// std::map<Surface*, unsigned> at 0x140dee2c0 (refptr 0x140d04a30).
//
// Translated from the disassembly (text/chunks/1402c2ec0.asm) with the
// Hex-Rays output as a hint.  The owning class is not identified yet, so
// fields are reached through GB_FIELD with the observed offsets.  Proton
// Variant layout (VariantList element stride 0x48): type +0x00, m_pVoid
// +0x08, m_var +0x10, m_pSig_onChanged +0x40.  Variant types: 1 float,
// 3 vector2, 5 uint32, 6 entity.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>
#include <gt/types_inventory.hpp>
#include <gt/types_platform.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                        // operator new(size_t)
void sub_140acf650(void* str);                                  // std::string::_M_dispose
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // std::string::_M_create
void sub_140ad2440(void* str, const void* src);                 // std::string::_M_assign
std::uint64_t sub_140a3aed0(const void* str, char c, std::uint64_t pos);    // std::string::rfind(char, pos)
void sub_140075c40(void* str, const char* s, void* alloc);      // std::string(const char*, const allocator&)
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);          // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99a30(const char* what);              // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                              // std::__throw_bad_function_call
bool sub_140a847f0(const void* a, const void* b);               // std::type_info::operator==
void* sub_140aec1b0(void* node);                                // _Rb_tree_decrement
void* sub_140aec260(void* node);                                // _Rb_tree_increment
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
int _stat64i32(const char* path, void* st);                     // CRT import

// original code
char* sub_140008d50();                                           // App singleton
void sub_1405ed160(void* self);                                  // base destructor
void sub_14030a6a0(void* out_str);                               // returns std::string by hidden ptr
char* sub_14030d300();                                           // function-local static object
void* sub_1407926c0(void* out, void* a3, void* arg);
void sub_14000dda0(void* arg);                                   // destructor of the 0x68-byte argument
void sub_1402cc100(void* functor, void* str);                    // std::function invoker (file exists)
void* sub_1405e98f0(void* entity, void* name);                   // component by name
char* sub_1405cfad0(void* db, void* name);                       // VariantDB::GetVar
void sub_140627e00(void* var, void* str);                        // Variant::Set(std::string)
void sub_140088ca0(void* sig_impl, void* var);                   // signal invocation (onChanged)
char* sub_1405d58c0(void* rm, void* name, int flag);             // resource manager: surface by name
void sub_14009ef10(void* p, void* str);
void sub_1405d5eb0(void* surf);                                  // bind surface
void sub_1405e09b0(void* surf, float x, float y, int frame_x, int frame_y, void* scale,
                   std::uint32_t rgba, float rotation, void* rot_pt, int flip_x, int flip_y,
                   void* batcher, void* extra);
void* sub_1405faaa0(void* out_xy, void* entity);                 // entity pos2d
void* sub_1405fa930(void* out_xy, void* entity);                 // entity size2d
void sub_1405fab70(void* entity, void* xy);                      // set entity pos2d
void* sub_1405faf30(void* out_xy, void* entity, void* offset);
int sub_14083d080(void* item);
void sub_1402c74d0(void* items, std::uint32_t id, void* xy, float scale, std::uint32_t rgba,
                   std::uint32_t type, std::uint32_t flags, std::int32_t v31c, std::uint32_t count);
void sub_1402cd1c0(void* self, void* xy);
void sub_1402cdd60(void* node);
void sub_1401704c0(void* p, float v);
void* sub_1405e9310(void* entity, void* name);                   // child by name
void sub_1405eea60(void* entity, void* name, void* target, int ms, int a5, int a6);
void sub_140164b00(void* p, int v);
void sub_140089660(void* p);
}

namespace gt::inventory {

namespace {

#define F(T, base, off) GB_FIELD(T, base, off)

using Str = CxxString;
using StdFn = ::gt::enet::RawStdFunction;
using StdFnInvokeInt = int (*)(void*);
using StdFnInvokeFloat = float (*)(void*);

constexpr std::uint32_t kNoTexture = 2000000000u;  // 0x77359400

// Landing pad of a local std::string: _M_dispose on unwind.
struct StrGuard {
    Str* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

inline void InitEmpty(Str* s) {
    s->ptr = s->buf;
    s->length = 0;
    s->buf[0] = 0;
}

// Inlined ~std::string (normal path).
inline void DisposeInline(Str* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// std::string(const char* literal, n) for n <= 15 (stored inline).
inline void ConstructShortLit(Str* s, const char* lit, std::uint64_t n) {
    s->ptr = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->length = n;
}

// std::string(const char* literal, n) for n > 15 (_M_create + copy).
inline void ConstructLongLit(Str* s, const char* lit, std::uint64_t n) {
    s->ptr = s->buf;
    std::uint64_t len = n;
    char* p = sub_140ad2550(s, &len, 0);
    s->ptr = p;
    s->capacity = len;
    std::memcpy(p, lit, n);
    s->ptr[len] = 0;
    s->length = len;
}

// std::string(const char*) (strlen + _M_construct).
inline void ConstructCStr(Str* s, const char* src) {
    s->ptr = s->buf;
    std::uint64_t len = std::strlen(src);
    std::uint64_t n = len;
    char* p;
    if (len > 15) {
        p = sub_140ad2550(s, &n, 0);
        s->ptr = p;
        s->capacity = n;
        std::memcpy(p, src, len);
        len = n;
        p = s->ptr;
    } else if (len == 1) {
        s->buf[0] = *src;
        p = s->buf;
    } else if (len == 0) {
        p = s->buf;
    } else {
        std::memcpy(s->buf, src, len);
        len = n;
        p = s->ptr;
    }
    p[len] = 0;
    s->length = len;
}

// std::string copy constructor as inlined here (copies length + 1 bytes).
inline void CopyConstruct(Str* s, const char* src, std::uint64_t len) {
    s->ptr = s->buf;
    std::uint64_t n = len;
    char* p = s->buf;
    if (len > 15) {
        p = sub_140ad2550(s, &n, 0);
        s->ptr = p;
        s->capacity = n;
    }
    if (n == 0) {
        *p = *src;
    } else {
        std::memcpy(p, src, n + 1);
    }
    s->length = n;
}

// Variant::Set(...) notification: if (m_pSig_onChanged) (*sig)(this).
inline void VariantNotify(char* var) {
    char* sig = F(char*, var, 0x40);
    if (sig != nullptr) sub_140088ca0(F(void*, sig, 8), var);
}

inline int ScreenHeight() { return *GB_G(int*, 0x140d099b0); }

// The 0x68-byte argument built by 0x1402cc1c0 for 0x1407926c0.
struct ItemRenderArg {
    std::uint32_t kind;     // +0x00 (2)
    std::uint8_t b4;        // +0x04 (1)
    std::uint8_t b5;        // +0x05
    std::uint8_t b6;        // +0x06
    std::uint8_t b7;        // +0x07 (0)
    Str s8;                 // +0x08
    Str s28;                // +0x28
    StdFn fn48;             // +0x48
};
static_assert(offsetof(ItemRenderArg, b5) == 0x5);
static_assert(offsetof(ItemRenderArg, b6) == 0x6);
static_assert(offsetof(ItemRenderArg, s8) == 0x8);
static_assert(offsetof(ItemRenderArg, s28) == 0x28);
static_assert(offsetof(ItemRenderArg, fn48) == 0x48);
static_assert(sizeof(ItemRenderArg) == 0x68);

struct ArgGuard {
    ItemRenderArg* a;
    bool armed = true;
    ~ArgGuard() {
        if (armed) sub_14000dda0(a);
    }
};

// Element of the local std::vector built by 0x1402cd3e0 (24 bytes).
struct SlotDraw {
    std::uint32_t id;     // +0x00
    std::uint32_t count;  // +0x04
    std::uint32_t flags;  // +0x08
    std::uint32_t type;   // +0x0c
    Vec2f xy;             // +0x10
};
static_assert(offsetof(SlotDraw, flags) == 0x8);
static_assert(offsetof(SlotDraw, type) == 0xc);
static_assert(offsetof(SlotDraw, xy) == 0x10);
static_assert(sizeof(SlotDraw) == 0x18);

struct SlotVecGuard {
    SlotDraw** begin;
    SlotDraw** cap;
    bool armed = true;
    ~SlotVecGuard() {
        if (armed && *begin != nullptr)
            sub_140af1ff0(*begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(*cap) -
                                                              reinterpret_cast<char*>(*begin)));
    }
};

// Rb-tree node of std::map<Surface*, unsigned> (48 bytes).
inline char*& NodeLeft(char* n) { return F(char*, n, 0x10); }
inline char*& NodeRight(char* n) { return F(char*, n, 0x18); }
inline std::uint64_t NodeKey(char* n) { return F(std::uint64_t, n, 0x20); }

}  // namespace

// 0x1402cc0d0: deleting destructor (vtable 0x140c1ad10, size 0xb0).
void DeletingDtor_1402cc0d0(void** self) {
    self[0] = GB_GP(char, 0x140c1ad10);
    sub_1405ed160(self);
    sub_140af1ff0(self, 0xb0);
}

// 0x1402cc100 / 0x1402cc140 / 0x1402cc180: std::function invokers of a
// "file exists" lambda: _stat64i32(path.c_str(), &st) == 0.
bool FileExists_1402cc100(void* /*functor*/, Str* path) {
    std::uint64_t st[6] = {0, 0, 0, 0, 0, 0};
    return _stat64i32(path->ptr, st) == 0;
}
bool FileExists_1402cc140(void* /*functor*/, Str* path) {
    std::uint64_t st[6] = {0, 0, 0, 0, 0, 0};
    return _stat64i32(path->ptr, st) == 0;
}
bool FileExists_1402cc180(void* /*functor*/, Str* path) {
    std::uint64_t st[6] = {0, 0, 0, 0, 0, 0};
    return _stat64i32(path->ptr, st) == 0;
}

// 0x1402cc1c0
void* sub_1402cc1c0(void* out, void* /*a2*/, void* a3) {
    ItemRenderArg arg;
    arg.kind = 2;
    arg.b4 = 1;
    arg.b5 = 0;
    arg.b6 = 0;
    arg.b7 = 0;
    InitEmpty(&arg.s8);
    InitEmpty(&arg.s28);
    arg.fn48.manager = nullptr;
    arg.fn48.invoker = nullptr;
    arg.fn48.storage[0] = 0;
    arg.fn48.storage[1] = 0;
    ArgGuard guard{&arg};

    Str tmp;
    sub_14030a6a0(&tmp);
    // arg.s8 = std::move(tmp)   (arg.s8 is empty and local)
    if (tmp.ptr != tmp.buf) {
        arg.s8.ptr = tmp.ptr;
        arg.s8.length = tmp.length;
        arg.s8.capacity = tmp.capacity;
        tmp.ptr = tmp.buf;
    } else {
        std::uint64_t n = tmp.length;
        if (n != 0) {
            if (n == 1)
                arg.s8.ptr[0] = tmp.buf[0];
            else
                std::memcpy(arg.s8.ptr, tmp.buf, n);
        }
        arg.s8.ptr[n] = 0;
        arg.s8.length = n;
    }
    tmp.ptr[0] = 0;
    if (tmp.ptr != tmp.buf) sub_140af1ff0(tmp.ptr, tmp.capacity + 1);

    sub_140ad2440(&arg.s28, sub_140008d50() + 0x10ec0);
    arg.b6 = F(std::uint8_t, sub_140008d50(), 0xe570);
    arg.b5 = F(std::uint8_t, sub_14030d300(), 0x90);

    // arg.fn48 = std::function(lambda)  (move-assign through a temporary)
    StdFn old = arg.fn48;
    arg.fn48.storage[0] = 0;
    arg.fn48.storage[1] = 0;
    arg.fn48.manager = GB_G(::gt::enet::StdFunctionManager, 0x140c1ad50);  // 0x1402cbd80
    arg.fn48.invoker = reinterpret_cast<void*>(&sub_1402cc100);
    if (old.manager != nullptr) old.manager(&old, &old, 3);

    sub_1407926c0(out, a3, &arg);

    guard.armed = false;
    if (arg.fn48.manager != nullptr) arg.fn48.manager(&arg.fn48, &arg.fn48, 3);
    DisposeInline(&arg.s28);
    DisposeInline(&arg.s8);
    return out;
}

// 0x1402cc600: extension after the last '.', or "" when there is none.
Str* FileExtension_1402cc600(Str* out, void* /*self*/, const Str* name) {
    Str local;
    CopyConstruct(&local, name->ptr, name->length);
    StrGuard guard{&local};

    std::uint64_t pos = sub_140a3aed0(&local, '.', ~std::uint64_t{0});
    if (pos == ~std::uint64_t{0}) {
        std::uint64_t alloc;
        sub_140075c40(out, GB_GP(const char, 0x140c19c20), &alloc);
    } else {
        std::uint64_t start = pos + 1;
        std::uint64_t size = local.length;
        if (size < start)
            sub_140b99ad0(GB_GP(const char, 0x140c19c38), GB_GP(const char, 0x140c19c21), start, size);
        std::uint64_t m = size - start;
        const char* src = local.ptr + start;
        out->ptr = out->buf;
        std::uint64_t n = m;
        char* p = out->buf;
        if (m > 15) {
            p = sub_140ad2550(out, &n, 0);
            out->ptr = p;
            out->capacity = n;
            std::memcpy(p, src, m);
            m = n;
            p = out->ptr;
        } else if (m == 1) {
            out->buf[0] = *src;
        } else if (m != 0) {
            std::memcpy(p, src, m);
            m = n;
            p = out->ptr;
        }
        p[m] = 0;
        out->length = m;
    }
    guard.armed = false;
    DisposeInline(&local);
    return out;
}

// 0x1402cc7f0: frame grid setup of a surface + map[surface] = frames_x.
void SetSurfaceFrames_1402cc7f0(void* /*self*/, char** surf_p, std::uint32_t* fx, std::int32_t* fy) {
    char* surf = *surf_p;
    std::uint32_t frames_x = *fx;
    std::int32_t frames_y = *fy;
    char* map = GB_G(char*, 0x140d04a30);  // std::map<Surface*, unsigned>
    std::int32_t w = F(std::int32_t, surf, 0x24);
    F(float, surf, 0x7c) = static_cast<float>(static_cast<std::int32_t>(frames_x));
    F(float, surf, 0x80) = static_cast<float>(frames_y);
    F(std::int32_t, surf, 0x74) = w / static_cast<std::int32_t>(frames_x);
    F(std::int32_t, surf, 0x78) = w / frames_y;

    char* header = map + 8;
    std::uint64_t key = reinterpret_cast<std::uint64_t>(surf);

    // lower_bound
    char* y = header;
    char* x = F(char*, map, 0x10);  // root
    while (x != nullptr) {
        if (!(NodeKey(x) < key)) {
            y = x;
            x = NodeLeft(x);
        } else {
            x = NodeRight(x);
        }
    }
    char* it = y;
    if (it == header || key < NodeKey(it)) {
        // _M_emplace_hint_unique(it, key)
        char* z = static_cast<char*>(sub_140af2030(48));
        F(std::uint64_t, z, 0x20) = key;
        F(std::uint32_t, z, 0x28) = 0;

        char*& leftmost = F(char*, map, 0x18);
        char*& rightmost = F(char*, map, 0x20);
        std::uint64_t& count = F(std::uint64_t, map, 0x28);

        char* first = nullptr;
        char* second = nullptr;
        bool unique_pos = false;
        char* pos = it;
        if (pos == header) {
            if (count != 0 && NodeKey(rightmost) < key) {
                first = nullptr;
                second = rightmost;
            } else {
                unique_pos = true;
            }
        } else if (key < NodeKey(pos)) {
            if (pos == leftmost) {
                first = leftmost;
                second = leftmost;
            } else {
                char* before = static_cast<char*>(sub_140aec1b0(pos));
                if (NodeKey(before) < key) {
                    if (NodeRight(before) == nullptr) {
                        first = nullptr;
                        second = before;
                    } else {
                        first = pos;
                        second = pos;
                    }
                } else {
                    unique_pos = true;
                }
            }
        } else if (NodeKey(pos) < key) {
            if (pos == rightmost) {
                first = nullptr;
                second = rightmost;
            } else {
                char* after = static_cast<char*>(sub_140aec260(pos));
                if (key < NodeKey(after)) {
                    if (NodeRight(pos) == nullptr) {
                        first = nullptr;
                        second = pos;
                    } else {
                        first = after;
                        second = after;
                    }
                } else {
                    unique_pos = true;
                }
            }
        } else {
            first = pos;
            second = nullptr;
        }
        if (unique_pos) {
            // _M_get_insert_unique_pos(key)
            char* xx = F(char*, map, 0x10);
            char* yy = header;
            bool comp = true;
            while (xx != nullptr) {
                yy = xx;
                comp = key < NodeKey(xx);
                xx = comp ? NodeLeft(xx) : NodeRight(xx);
            }
            char* j = yy;
            bool done = false;
            if (comp) {
                if (j == leftmost) {
                    first = nullptr;
                    second = yy;
                    done = true;
                } else {
                    j = static_cast<char*>(sub_140aec1b0(j));
                }
            }
            if (!done) {
                if (NodeKey(j) < key) {
                    first = nullptr;
                    second = yy;
                } else {
                    first = j;
                    second = nullptr;
                }
            }
        }
        if (second != nullptr) {
            bool insert_left = first != nullptr || second == header || key < NodeKey(second);
            sub_140aecde0(insert_left, z, second, header);
            ++count;
            it = z;
        } else {
            sub_140af1ff0(z, 48);
            it = first;
        }
    }
    F(std::uint32_t, it, 0x28) = frames_x;
}

// 0x1402ccb70: release the GL texture of a surface (Surface::Kill inlined
// when the vtable slot +0x38 is the original 0x1405cd8e0).
void KillSurface_1402ccb70(void* /*self*/, char** surf_p) {
    char* s = *surf_p;
    auto fn = GB_VCALL(void(void*), s, 0x38);
    if (reinterpret_cast<void*>(fn) != static_cast<void*>(GB_GP(char, 0x1405cd8e0))) {
        fn(s);
        return;
    }
    if (F(std::uint32_t, s, 0x3c) != 0) {
        std::uint32_t fbo = F(std::uint32_t, s, 0x3c);
        using DelFn = void (*)(int, std::uint32_t*);
        (*GB_G(DelFn*, 0x140d04940))(1, &fbo);
        F(std::uint32_t, s, 0x3c) = 0;
    }
    if (F(std::uint32_t, s, 0x18) != kNoTexture) {
        using DelTex = void (*)(int, const std::uint32_t*);
        GB_G(DelTex, 0x140df4dd0)(1, &F(std::uint32_t, s, 0x18));  // glDeleteTextures (IAT)
        F(std::uint32_t, s, 0x18) = kNoTexture;
        char* app = sub_140008d50();
        F(std::int32_t, app, 0x850) -= F(std::int32_t, s, 0x44);
        F(std::uint32_t, s, 0x44) = 0;
    }
}

// 0x1402ccc10 / 0x1402ccca0: boost::function functor managers for
// boost::bind(&ItemRender::f, this, _1) (24-byte in-place functor).
void Manager_1402ccc10(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    const void* ti = GB_GP(char, 0x140c1ac50);  // typeid(bind_t<..., Variant*, ...>)
    if (op != 4) {
        if (op <= 1) {
            out[0] = in[0];
            out[1] = in[1];
            out[2] = in[2];
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            bool eq = sub_140a847f0(reinterpret_cast<const void*>(out[0]), ti);
            out[0] = eq ? reinterpret_cast<std::uint64_t>(in) : 0;
            return;
        }
    }
    auto* t = reinterpret_cast<::gt::platform::BoostFunctionTypeInfo*>(out);
    t->type = ti;
    t->const_q = 0;
    t->volatile_q = 0;
}

void Manager_1402ccca0(const std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    const void* ti = GB_GP(char, 0x140c1ac40);  // typeid(bind_t<..., VariantList*, ...>)
    if (op != 4) {
        if (op <= 1) {
            out[0] = in[0];
            out[1] = in[1];
            out[2] = in[2];
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            bool eq = sub_140a847f0(reinterpret_cast<const void*>(out[0]), ti);
            out[0] = eq ? reinterpret_cast<std::uint64_t>(in) : 0;
            return;
        }
    }
    auto* t = reinterpret_cast<::gt::platform::BoostFunctionTypeInfo*>(out);
    t->type = ti;
    t->const_q = 0;
    t->volatile_q = 0;
}

// 0x1402ccd30: "RectRender" border setup for the given border bitmap.
void SetupBorder_1402ccd30(void* self, const char* bmp) {
    char* rect;
    {
        Str name;
        ConstructShortLit(&name, "RectRender", 10);
        StrGuard g{&name};
        rect = static_cast<char*>(sub_1405e98f0(self, &name));
        g.armed = false;
        DisposeInline(&name);
    }
    char* db = rect + 0x40;
    {
        Str key;
        ConstructLongLit(&key, "bmpBorderFileName", 17);
        StrGuard gk{&key};
        char* var = sub_1405cfad0(db, &key);
        Str val;
        StrGuard gv{&val};
        ConstructCStr(&val, bmp);
        sub_140627e00(var, &val);
        gv.armed = false;
        DisposeInline(&val);
        gk.armed = false;
        DisposeInline(&key);
    }
    {
        Str key;
        ConstructShortLit(&key, "borderColor", 11);
        StrGuard g{&key};
        char* var = sub_1405cfad0(db, &key);
        char* sig = F(char*, var, 0x40);
        F(std::int32_t, var, 0) = 5;
        F(std::uint32_t, var, 0x10) = 0xccb887ffu;
        if (sig != nullptr) sub_140088ca0(F(void*, sig, 8), var);
        g.armed = false;
        DisposeInline(&key);
    }
    char* rm = sub_140008d50() + 0x810;
    char* surf;
    {
        Str name;
        StrGuard g{&name};
        ConstructCStr(&name, bmp);
        surf = sub_1405d58c0(rm, &name, 1);
        g.armed = false;
        DisposeInline(&name);
    }
    if (surf != nullptr) {
        std::int32_t fr = F(std::int32_t, surf, 0x24) / 10;
        F(std::int32_t, surf, 0x74) = fr;
        F(std::int32_t, surf, 0x78) = fr;
        F(float, surf, 0x7c) = 10.0f;
        F(float, surf, 0x80) = 10.0f;
    }
}

// 0x1402cd0a0: vl[1].GetEntity()->name passed to self+0xc0.
void sub_1402cd0a0(char* self, char* vl) {
    char* var = vl + 0x48;
    char* ent;
    if (F(std::int32_t, var, 0) == 0) {
        F(std::int32_t, var, 0) = 6;
        F(std::uint64_t, var, 0x8) = 0;
        char* sig = F(char*, var, 0x40);
        if (sig == nullptr) {
            ent = nullptr;
        } else {
            sub_140088ca0(F(void*, sig, 8), var);
            ent = F(char*, var, 0x8);
        }
    } else {
        ent = F(char*, var, 0x8);
    }
    Str name;
    CopyConstruct(&name, F(const char*, ent, 0x28), F(std::uint64_t, ent, 0x30));
    StrGuard g{&name};
    sub_14009ef10(F(void*, self, 0xc0), &name);
    g.armed = false;
    DisposeInline(&name);
}

// 0x1402cd1c0: draw the "game/inv_select.rttex" marker at xy.
void DrawSelection_1402cd1c0(char* self, const float* xy) {
    char* app = sub_140008d50();
    char* surf;
    {
        Str name;
        ConstructLongLit(&name, "game/inv_select.rttex", 21);
        StrGuard g{&name};
        surf = sub_1405d58c0(app + 0x810, &name, 1);
        g.armed = false;
        DisposeInline(&name);
    }
    if (surf == nullptr) return;
    if (F(std::uint32_t, surf, 0x18) == kNoTexture && F(std::uint64_t, surf, 0x50) == 0) return;
    sub_1405d5eb0(surf);
    using TexParam = void (*)(std::uint32_t, std::uint32_t, std::int32_t);
    TexParam tp = GB_G(TexParam, 0x140df4ee0);  // glTexParameteri (IAT)
    tp(0xde1, 0x2800, 0x2600);
    tp(0xde1, 0x2801, 0x2600);
    std::int32_t w = F(std::int32_t, surf, 0x24);
    F(std::uint8_t, surf, 0x70) = 0;
    std::uint64_t rot_pt = 0;
    std::int32_t fr = w / 44;
    F(std::int32_t, surf, 0x74) = fr;
    F(std::int32_t, surf, 0x78) = fr;
    F(float, surf, 0x7c) = 44.0f;
    F(float, surf, 0x80) = 44.0f;
    float sc = F(float, self, 0x2d0);
    float off = GB_G(float, 0x140c1ad70) * sc;
    float y = xy[1] - off;
    float x = xy[0] - off;
    std::uint64_t extra[2] = {0, 0};
    Vec2f scale{sc, sc};
    sub_1405e09b0(surf, x, y, 0, 0, &scale, 0xffffffffu, 0.0f, &rot_pt, 0, 0, nullptr, extra);
}

// 0x1402cd3e0: lay out and draw the inventory slots.
void DrawSlots_1402cd3e0(char* self, char* var) {
    if (F(void*, self, 0x2b8) == nullptr || F(void*, self, 0x2c0) == nullptr) return;
    Vec2f pos;
    sub_1405faaa0(&pos, F(void*, self, 0x280));
    float vx;
    float vy;
    if (F(std::int32_t, var, 0) == 0) {
        char* sig = F(char*, var, 0x40);
        F(std::int32_t, var, 0) = 3;
        F(std::uint64_t, var, 0x10) = 0;
        if (sig == nullptr) {
            vx = 0.0f;
            vy = 0.0f;
            goto have_offset;
        }
        sub_140088ca0(F(void*, sig, 8), var);
    }
    vy = F(float, var, 0x14);
    vx = F(float, var, 0x10);
have_offset:
    if (F(void*, self, 0x168) == nullptr) sub_140b99cb0();
    {
        int first = F(StdFnInvokeInt, self, 0x170)(self + 0x158);
        if (F(void*, self, 0x148) == nullptr) sub_140b99cb0();
        int sel = F(StdFnInvokeInt, self, 0x150)(self + 0x138);

        char* inv = F(char*, self, 0x2c0);
        SlotDraw* vb = nullptr;
        SlotDraw* ve = nullptr;
        SlotDraw* vc = nullptr;
        bool have = false;
        Vec2f hp{0.0f, 0.0f};
        std::int32_t f318 = F(std::int32_t, self, 0x318);
        std::uint64_t n4 = F(std::uint32_t, inv, 4);
        char* items = F(char*, self, 0x2b8);
        int scr = ScreenHeight();
        std::uint64_t limit = static_cast<std::uint64_t>(
            static_cast<std::int64_t>(F(char*, inv, 0x10) - F(char*, inv, 0x8)) >> 2);
        if ((limit | n4) == 0) return;

        SlotVecGuard guard{&vb, &vc};

        float px = pos.x + vx;
        float y = pos.y + vy;
        float pad = F(float, self, 0x2d4);
        if (limit < n4) limit = n4;
        float screen = static_cast<float>(scr);
        bool first_zero = first == 0;
        px = px + pad;
        y = y + pad;
        float x = px;
        std::uint64_t i = 0;
        for (;;) {
            std::uint16_t id;
            std::uint32_t cnt;
            std::uint8_t fl;
            char* eb = F(char*, inv, 0x8);
            if (i < static_cast<std::uint64_t>(static_cast<std::int64_t>(F(char*, inv, 0x10) - eb) >> 2)) {
                char* e = eb + i * 4;
                id = F(std::uint16_t, e, 0);
                cnt = F(std::uint8_t, e, 2);
                fl = F(std::uint8_t, e, 3);
            } else {
                id = 0;
                cnt = 0;
                fl = 0;
            }
            char* ib = F(char*, items, 0x8);
            std::uint64_t item_count =
                static_cast<std::uint64_t>(static_cast<std::int64_t>(F(char*, items, 0x10) - ib) >> 3) *
                0xaf8af8af8af8af8bull;
            if (static_cast<std::uint64_t>(id) >= item_count) break;
            Vec2f cur{x, y};
            std::uint32_t r14 = id;
            if (static_cast<std::uint32_t>(f318) == r14 && first_zero) {
                have = true;
                hp = cur;
            }
            std::uint32_t type;
            std::uint32_t flags;
            if (id == 0) {
                type = 7;
                flags = 0;
                cnt = 0;
            } else {
                int r = sub_14083d080(ib + static_cast<std::uint64_t>(id) * 0x118);
                std::uint8_t f = fl & 1;
                type = f == 0 ? static_cast<std::uint32_t>(r) : 6u;
                if (static_cast<std::int32_t>(static_cast<std::int16_t>(id)) == sel) {
                    f = static_cast<std::uint8_t>(f | 0x20);
                    type = 9;
                }
                flags = f;
            }
            float f2d8 = F(float, self, 0x2d8);
            float y1 = y + f2d8;
            if (y1 > 0.0f) {
                if (ve != vc) {
                    ve->id = r14;
                    ve->count = cnt;
                    ve->flags = flags;
                    ve->type = type;
                    ve->xy = cur;
                    ++ve;
                } else {
                    // _M_realloc_append
                    std::uint64_t used = static_cast<std::uint64_t>(reinterpret_cast<char*>(ve) -
                                                                    reinterpret_cast<char*>(vb));
                    std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(used) >> 3) *
                                      0xaaaaaaaaaaaaaaabull;
                    if (n == 0x555555555555555ull) sub_140b99a30(GB_GP(const char, 0x140c19c6f));
                    std::uint64_t grow = n != 0 ? n : 1;
                    std::uint64_t ncap = n + grow;
                    if (ncap > 0x555555555555555ull) ncap = 0x555555555555555ull;
                    std::uint64_t bytes = ncap * 24;
                    char* nb = static_cast<char*>(sub_140af2030(bytes));
                    SlotDraw* ne = reinterpret_cast<SlotDraw*>(nb + used);
                    ne->id = r14;
                    ne->type = type;
                    ne->count = cnt;
                    ne->flags = flags;
                    ne->xy = cur;
                    if (used != 0) std::memcpy(nb, vb, used);
                    if (vb != nullptr)
                        sub_140af1ff0(vb, static_cast<std::uint64_t>(reinterpret_cast<char*>(vc) -
                                                                      reinterpret_cast<char*>(vb)));
                    vb = reinterpret_cast<SlotDraw*>(nb);
                    ve = reinterpret_cast<SlotDraw*>(nb + used + 24);
                    vc = reinterpret_cast<SlotDraw*>(nb + bytes);
                }
            }
            ++i;
            if (i >= limit) break;
            std::uint64_t cols = static_cast<std::uint64_t>(static_cast<std::int64_t>(F(std::int32_t, self, 0x314)));
            float f2d4 = F(float, self, 0x2d4);
            if (i % cols != 0) {
                x = (x + f2d8) + f2d4;
            } else {
                y = y1 + f2d4;
                if (y > screen) break;
                x = px;
            }
        }

        for (SlotDraw* e = vb; e != ve; ++e) {
            Vec2f t = e->xy;
            sub_1402c74d0(F(void*, self, 0x2b8), e->id, &t, F(float, self, 0x2d0), 0xffffffffu, e->type,
                          e->flags, F(std::int32_t, self, 0x31c), e->count);
        }
        std::uint64_t cap_bytes =
            static_cast<std::uint64_t>(reinterpret_cast<char*>(vc) - reinterpret_cast<char*>(vb));
        if (have) {
            Vec2f t = hp;
            sub_1402cd1c0(self, &t);
        }
        guard.armed = false;
        if (vb != nullptr) sub_140af1ff0(vb, cap_bytes);
    }
}

// 0x1402cdad0: scroll the inventory content by vl[1].GetVector2().y.
void Scroll_1402cdad0(char* self, char* vl) {
    if (F(std::uint8_t, self, 0x470) == 0) return;
    float py;
    if (F(void*, self, 0x270) != nullptr) {
        Vec2f p;
        sub_1405faaa0(&p, F(void*, self, 0x270));
        py = p.y;
    } else {
        py = 0.0f;
    }
    float fv;
    if (F(void*, self, 0xf8) != nullptr)
        fv = F(StdFnInvokeFloat, self, 0x100)(self + 0xe8);
    else
        fv = GB_G(float, 0x140c1ad90);
    float f320 = F(float, self, 0x320);
    char* v1 = vl + 0x48;
    float vy;
    if (F(std::int32_t, v1, 0) != 0) {
        vy = F(float, v1, 0x14);
    } else {
        char* sig = F(char*, v1, 0x40);
        F(std::int32_t, v1, 0) = 3;
        vy = 0.0f;
        F(std::uint64_t, v1, 0x10) = 0;
        if (sig != nullptr) {
            sub_140088ca0(F(void*, sig, 8), v1);
            vy = F(float, v1, 0x14);
        }
    }
    float lim = static_cast<float>(ScreenHeight()) - (F(float, self, 0x2e4) + F(float, self, 0x2f4));
    float t38 = py + vy;
    float d = vy;
    if (lim > t38) d = lim - py;
    float twice = f320 + f320;
    float ny = py + d;
    double nd = -static_cast<double>(d);
    float limit = fv + twice;
    float arg = 0.0f;
    if (limit > ny) arg = ny - limit;
    Vec2f np{0.0f, ny};
    sub_1405fab70(F(void*, self, 0x270), &np);
    char* ent;
    if (F(std::int32_t, vl, 0) != 0) {
        ent = F(char*, vl, 0x8);
    } else {
        char* sig = F(char*, vl, 0x40);
        F(std::int32_t, vl, 0) = 6;
        F(std::uint64_t, vl, 0x8) = 0;
        ent = sig;  // null when there is no signal (original reads +0x40 into the same register)
        if (sig != nullptr) {
            sub_140088ca0(F(void*, sig, 8), vl);
            ent = F(char*, vl, 0x8);
        }
    }
    float nx = 0.0f + F(float, ent, 0xe0);
    float nyy = static_cast<float>(nd) + F(float, ent, 0xe4);
    F(float, ent, 0xe0) = nx;
    F(float, ent, 0xe4) = nyy;
    if (F(void*, self, 0xf8) != nullptr && limit > ny) sub_1401704c0(F(void*, self, 0x110), arg);
}

// 0x1402cdd60: std::_Rb_tree<Surface*, pair<..., unsigned>>::_M_erase.
void RbErase_1402cdd60(char* x) {
    while (x != nullptr) {
        RbErase_1402cdd60(NodeRight(x));
        char* y = NodeLeft(x);
        sub_140af1ff0(x, 48);
        x = y;
    }
}

// 0x1402cdf10: destructor of the global map (refptr 0x140d04a30).
void MapDtor_1402cdf10() {
    char* map = GB_G(char*, 0x140d04a30);
    char* x = F(char*, map, 0x10);
    while (x != nullptr) {
        sub_1402cdd60(NodeRight(x));
        char* y = NodeLeft(x);
        sub_140af1ff0(x, 48);
        x = y;
    }
}

// 0x1402cdf50: y of the content entity (+0x270) position, or 0.
float ContentY_1402cdf50(char* self) {
    float r = 0.0f;
    void* e = F(void*, self, 0x270);
    if (e != nullptr) {
        Vec2f p;
        sub_1405faaa0(&p, e);
        r = p.y;
    }
    return r;
}

// 0x1402cdf80: screen position of slot `idx`.
Vec2f* SlotPos_1402cdf80(Vec2f* out, char* self, std::uint32_t idx) {
    float a = F(float, self, 0x2d4);
    float b = F(float, self, 0x2d8);
    std::uint32_t cols = F(std::uint32_t, self, 0x314);
    std::uint32_t q = idx / cols;
    std::uint32_t r = idx % cols;
    float fr = static_cast<float>(static_cast<std::int64_t>(r));
    float fq = static_cast<float>(static_cast<std::int64_t>(q));
    float ab = a + b;
    const float* h = GB_GP(float, 0x140c1adc0);
    float bh0 = b * h[0];
    float bh1 = b * h[1];
    float sx = fr * ab;
    float sy = fq * ab;
    sx = sx + a;
    sy = sy + a;
    sx = sx + bh0;
    sy = sy + bh1;
    Vec2f p1;
    sub_1405faaa0(&p1, F(void*, self, 0x280));
    float y2 = 0.0f;
    void* e = F(void*, self, 0x270);
    if (e != nullptr) {
        Vec2f p2;
        sub_1405faaa0(&p2, e);
        y2 = p2.y;
    }
    y2 = y2 + F(float, self, 0x2e4);
    float cy = GB_G(float, 0x140c1adb0) + y2;
    float ox = F(float, self, 0x2ec) + p1.x;
    float oy = cy + p1.y;
    out->x = ox + sx;
    out->y = oy + sy;
    return out;
}

// 0x1402ce080: centre of the slot-highlight entity std::array<Entity*,4>::at(i).
Vec2f* HighlightPos_1402ce080(Vec2f* out, char* self, std::uint32_t i) {
    float s = GB_G(float, 0x140c1adc0) * F(float, self, 0x2d8);
    std::uint64_t zero = 0;
    if (i > 3) sub_140b99ad0(GB_GP(const char, 0x140c19c90), static_cast<std::uint64_t>(i), std::uint64_t{4});
    Vec2f p;
    sub_1405faf30(&p, F(void*, self, 0x298 + 8 * static_cast<std::uint64_t>(i)), &zero);
    out->x = s + p.x;
    out->y = s + p.y;
    return out;
}

// 0x1402ce100: same for element 0.
Vec2f* HighlightPos0_1402ce100(Vec2f* out, char* self) {
    float s = GB_G(float, 0x140c1adc0) * F(float, self, 0x2d8);
    std::uint64_t zero = 0;
    Vec2f p;
    sub_1405faf30(&p, F(void*, self, 0x298), &zero);
    out->x = s + p.x;
    out->y = s + p.y;
    return out;
}

// 0x1402ce160
Vec2f* sub_1402ce160(Vec2f* out, char* self) {
    float y;
    void* e = F(void*, self, 0x270);
    if (e != nullptr) {
        Vec2f t;
        sub_1405faaa0(&t, e);
        y = t.y;
    } else {
        y = 0.0f;
    }
    Vec2f sz;
    sub_1405fa930(&sz, F(void*, self, 0x288));
    y = y - GB_G(float, 0x140c1adc0) * sz.y;
    Vec2f p;
    sub_1405faaa0(&p, F(void*, self, 0x288));
    y = y + p.y;
    out->x = 0.0f + p.x;
    out->y = y;
    return out;
}

// 0x1402ce200: centre of the named child of self+0x260, or (-1,-1).
Vec2f* ChildCenter_1402ce200(Vec2f* out, char* self, void* name) {
    void* root = F(void*, self, 0x260);
    void* e;
    if (root != nullptr && (e = sub_1405e9310(root, name)) != nullptr) {
        Vec2f sz;
        sub_1405fa930(&sz, e);
        const float* h = GB_GP(float, 0x140c1adc0);
        float sx = sz.x * h[0];
        float sy = sz.y * h[1];
        std::uint64_t zero = 0;
        Vec2f p;
        sub_1405faf30(&p, e, &zero);
        out->x = sx + p.x;
        out->y = sy + p.y;
        return out;
    }
    out->x = -1.0f;
    out->y = -1.0f;
    return out;
}

// 0x1402ce2a0
void SetSelected_1402ce2a0(char* self, int v) {
    F(std::int32_t, self, 0x318) = v;
    sub_140164b00(F(void*, self, 0x78), v);
}

// 0x1402ce2b0: expand/collapse; updates "defaultInventoryHeight".
void SetExpanded_1402ce2b0(char* self, std::uint8_t expanded) {
    float scr = static_cast<float>(ScreenHeight());
    float h = F(float, self, 0x2e4);
    F(std::uint8_t, self, 0x341) = expanded;
    if (expanded != 0) h = h * GB_G(float, 0x140c1add0);
    float v = scr - h;
    {
        Str name;
        ConstructShortLit(&name, "pos2d", 5);
        Vec2f target{0.0f, v};
        F(float, self, 0x324) = v;
        StrGuard g{&name};
        sub_1405eea60(F(void*, self, 0x270), &name, &target, 200, 1, 0);
        g.armed = false;
        DisposeInline(&name);
    }
    sub_1401704c0(F(void*, self, 0xd8), F(float, self, 0x324));
    void* db = F(void*, self, 0x2c8);
    if (db == nullptr) return;
    {
        Str key;
        ConstructLongLit(&key, "defaultInventoryHeight", 22);
        StrGuard g{&key};
        char* var = sub_1405cfad0(db, &key);
        float fv = F(float, self, 0x324);
        char* sig = F(char*, var, 0x40);
        F(std::int32_t, var, 0) = 1;
        F(float, var, 0x10) = fv;
        if (sig != nullptr) sub_140088ca0(F(void*, sig, 8), var);
        g.armed = false;
        DisposeInline(&key);
    }
    sub_140089660(F(void*, self, 0x128));
}

// 0x1402ce470: slide in.
void SlideIn_1402ce470(char* self) {
    if (F(void*, self, 0x260) == nullptr) return;
    F(std::uint8_t, self, 0x328) = 0;
    float scr = static_cast<float>(ScreenHeight());
    float f324 = F(float, self, 0x324);
    float v = scr < f324 ? scr : f324;  // minss
    Str name;
    ConstructShortLit(&name, "pos2d", 5);
    Vec2f target{0.0f, v};
    StrGuard g{&name};
    sub_1405eea60(F(void*, self, 0x270), &name, &target, 500, 1, 0);
    g.armed = false;
    DisposeInline(&name);
}

// 0x1402ce540: slide out.
void SlideOut_1402ce540(char* self) {
    if (F(void*, self, 0x260) == nullptr) return;
    F(std::uint8_t, self, 0x328) = 1;
    F(std::uint8_t, self, 0x470) = 0;
    float v = static_cast<float>(ScreenHeight());
    Str name;
    ConstructShortLit(&name, "pos2d", 5);
    Vec2f target{0.0f, v};
    StrGuard g{&name};
    sub_1405eea60(F(void*, self, 0x270), &name, &target, 500, 1, 0);
    g.armed = false;
    DisposeInline(&name);
}

#undef F

}  // namespace gt::inventory

GB_HOOK(0x1402cc0d0, gt::inventory::DeletingDtor_1402cc0d0)
GB_HOOK(0x1402cc100, gt::inventory::FileExists_1402cc100)
GB_HOOK(0x1402cc140, gt::inventory::FileExists_1402cc140)
GB_HOOK(0x1402cc180, gt::inventory::FileExists_1402cc180)
GB_HOOK(0x1402cc1c0, gt::inventory::sub_1402cc1c0)
GB_HOOK(0x1402cc600, gt::inventory::FileExtension_1402cc600)
GB_HOOK(0x1402cc7f0, gt::inventory::SetSurfaceFrames_1402cc7f0)
GB_HOOK(0x1402ccb70, gt::inventory::KillSurface_1402ccb70)
GB_HOOK(0x1402ccc10, gt::inventory::Manager_1402ccc10)
GB_HOOK(0x1402ccca0, gt::inventory::Manager_1402ccca0)
GB_HOOK(0x1402ccd30, gt::inventory::SetupBorder_1402ccd30)
GB_HOOK(0x1402cd0a0, gt::inventory::sub_1402cd0a0)
GB_HOOK(0x1402cd1c0, gt::inventory::DrawSelection_1402cd1c0)
GB_HOOK(0x1402cd3e0, gt::inventory::DrawSlots_1402cd3e0)
GB_HOOK(0x1402cdad0, gt::inventory::Scroll_1402cdad0)
GB_HOOK(0x1402cdd60, gt::inventory::RbErase_1402cdd60)
GB_HOOK(0x1402cdf10, gt::inventory::MapDtor_1402cdf10)
GB_HOOK(0x1402cdf50, gt::inventory::ContentY_1402cdf50)
GB_HOOK(0x1402cdf80, gt::inventory::SlotPos_1402cdf80)
GB_HOOK(0x1402ce080, gt::inventory::HighlightPos_1402ce080)
GB_HOOK(0x1402ce100, gt::inventory::HighlightPos0_1402ce100)
GB_HOOK(0x1402ce160, gt::inventory::sub_1402ce160)
GB_HOOK(0x1402ce200, gt::inventory::ChildCenter_1402ce200)
GB_HOOK(0x1402ce2a0, gt::inventory::SetSelected_1402ce2a0)
GB_HOOK(0x1402ce2b0, gt::inventory::SetExpanded_1402ce2b0)
GB_HOOK(0x1402ce470, gt::inventory::SlideIn_1402ce470)
GB_HOOK(0x1402ce540, gt::inventory::SlideOut_1402ce540)
