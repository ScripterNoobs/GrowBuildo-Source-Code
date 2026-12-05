// Batch gt-0148 (index 147): gt-app functions at 0x14025dad0..0x14025f8b4.
//
// Contents (translated from text/chunks/14025a400.asm, out/cache/text.dis and
// the ida-full Hex-Rays output):
//   * 0x14025dad0  std::map<int,...>::_M_get_insert_hint_unique_pos (key by value)
//   * 0x14025ddb0  std::vector<T*>::_M_realloc_append(const T*&)
//   * 0x14025de80  std::function invoker: tile query over a rectangle
//                  (NativeWorldView::ApplyAcceleration helper lambda family)
//   * 0x14025e580  std::function invoker: tile + collision-object query
//                  (NativeWorldView movement, "one_way" platforms)
//   * 0x14025f080.. small std::function invokers/managers of lambdas defined
//                  in NativeWorldView::ApplyAcceleration / ApplyGravity, and
//                  accessors of the 0x115f0-byte application singleton
//                  (*[0x140d04b70] == 0x140dec030, ctor sub_1400111d0).
//
// The float helper NanAdd is the inlined copy of sub_1401911b0: an addition
// with explicit NaN propagation (signalling NaNs are quieted, a quiet NaN in
// the first operand wins unless the second one is signalling, inf + -inf
// gives the positive default NaN 0x7fc00000).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_options.hpp>

namespace gt::avatar {
struct FnObj148;
}

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                     // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);             // operator delete(void*, size_t)
gt::RbNodeBase* sub_140aec1b0(gt::RbNodeBase* n);            // _Rb_tree_decrement
gt::RbNodeBase* sub_140aec260(gt::RbNodeBase* n);            // _Rb_tree_increment
[[noreturn]] void sub_140b99a30(const char* what);           // std::__throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);       // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99cb0();                           // std::__throw_bad_function_call
// application singleton constructor (object size 0x115f0)
void sub_1400111d0(void* self);
// game code
void sub_14079fea0(void* world, float* rect, gt::RawVector<void*>* out, gt::avatar::FnObj148* fn);
void sub_14025ddb0(gt::RawVector<void*>* v, void* const* value);  // vector<T*>::_M_realloc_append
float sub_1401911b0(float a, float b);                       // NaN-propagating add (out-of-line)
bool sub_1407b1a10(void* tile, std::uint32_t a, void* b, int c, void* d);
int sub_14073eba0(void* item_record, int which);
bool sub_140076850(void* container, const char* key);        // lookup "one_way"
bool sub_1402408a0(void* dst, const void* src, int op);      // lambda manager (stored at 0x140c015a8)
void* sub_140240890(const void* functor);                    // lambda invoker
}

namespace gt::avatar {

// libstdc++ std::function layout (_Any_data storage, manager, invoker).
struct FnObj148 {
    void* storage[2];
    bool (*manager)(void*, const void*, int);
    void* invoker;
};
static_assert(sizeof(FnObj148) == 0x20);

namespace {

template <class T>
inline T& Fld(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

inline std::uint32_t Bits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}
inline float FromBits(std::uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

// Inlined body of sub_1401911b0.
inline float NanAdd(float a, float b) {
    const std::uint32_t ua = Bits(a);
    const std::uint32_t ub = Bits(b);
    const bool a_special = (~ua & 0x7f800000u) == 0;
    const bool b_special = (~ub & 0x7f800000u) == 0;
    if (a_special && (ua & 0x7fffffu) != 0) {        // a is NaN
        if ((ua & 0x400000u) == 0) return FromBits(ua | 0x400000u);
        if (b_special && (ub & 0x7fffffu) != 0 && (ub & 0x400000u) == 0)
            return FromBits(ub | 0x400000u);
        return a;
    }
    if (b_special && (ub & 0x7fffffu) != 0) {        // b is NaN
        if ((ub & 0x400000u) == 0) return FromBits(ub | 0x400000u);
        return b;
    }
    if (a_special && b_special && ua != ub)          // inf + -inf
        return GB_G(float, 0x140c01598);              // 0x7fc00000
    return a + b;
}

struct VecGuard148 : RawVector<void*> {
    ~VecGuard148() {
        if (begin != nullptr)
            sub_140af1ff0(begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(end_of_storage) -
                                                         reinterpret_cast<char*>(begin)));
    }
};

struct FnGuard148 : FnObj148 {
    ~FnGuard148() {
        if (manager != nullptr) manager(this, this, 3);
    }
};

struct DeleteGuard148 {
    void* p;
    ~DeleteGuard148() {
        if (p != nullptr) sub_140af1ff0(p, 0x115f0);
    }
};

// Lazily constructed application singleton through the .refptr at 0x140d04b70.
inline char* App() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        {
            DeleteGuard148 g{app};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

inline void PushBack(RawVector<void*>* v, void* const* value) {
    if (v->end == v->end_of_storage) {
        sub_14025ddb0(v, value);
    } else {
        *v->end = *value;
        ++v->end;
    }
}

inline std::int32_t Key(RbNodeBase* n) { return Fld<std::int32_t>(n, 0x20); }

}  // namespace

// ---------------------------------------------------------------------------
// 0x14025dad0: std::_Rb_tree<int, ...>::_M_get_insert_hint_unique_pos(pos, k)
// (constprop: key passed by value).  Result pair returned through rcx.
struct InsertPos148 {
    RbNodeBase* first;
    RbNodeBase* second;
};

static void GetInsertUniquePos(InsertPos148* r, RbTree* t, std::int32_t k) {
    RbNodeBase* header = reinterpret_cast<RbNodeBase*>(&t->header);
    RbNodeBase* x = static_cast<RbNodeBase*>(t->header.parent);
    RbNodeBase* y = header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < Key(x);
        x = comp ? x->left : x->right;
    }
    RbNodeBase* j = y;
    if (comp) {
        if (j == static_cast<RbNodeBase*>(t->header.left)) {
            r->first = nullptr;
            r->second = y;
            return;
        }
        j = sub_140aec1b0(j);
    }
    if (Key(j) < k) {
        r->first = nullptr;
        r->second = y;
        return;
    }
    r->first = j;
    r->second = nullptr;
}

InsertPos148* MapIntGetInsertHintUniquePos(InsertPos148* r, RbTree* t, RbNodeBase* pos, std::int32_t k) {
    RbNodeBase* header = reinterpret_cast<RbNodeBase*>(&t->header);
    if (pos == header) {
        if (t->header.node_count != 0) {
            RbNodeBase* rm = static_cast<RbNodeBase*>(t->header.right);
            if (Key(rm) < k) {
                r->first = nullptr;
                r->second = rm;
                return r;
            }
        }
        GetInsertUniquePos(r, t, k);
        return r;
    }
    if (k < Key(pos)) {
        RbNodeBase* lm = static_cast<RbNodeBase*>(t->header.left);
        if (pos == lm) {
            r->first = lm;
            r->second = lm;
            return r;
        }
        RbNodeBase* before = sub_140aec1b0(pos);
        if (Key(before) < k) {
            if (before->right == nullptr) {
                r->first = nullptr;
                r->second = before;
            } else {
                r->first = pos;
                r->second = pos;
            }
            return r;
        }
        GetInsertUniquePos(r, t, k);
        return r;
    }
    if (Key(pos) < k) {
        RbNodeBase* rm = static_cast<RbNodeBase*>(t->header.right);
        if (pos == rm) {
            r->first = nullptr;
            r->second = rm;
            return r;
        }
        RbNodeBase* after = sub_140aec260(pos);
        if (k < Key(after)) {
            if (pos->right == nullptr) {
                r->first = nullptr;
                r->second = pos;
            } else {
                r->first = after;
                r->second = after;
            }
            return r;
        }
        GetInsertUniquePos(r, t, k);
        return r;
    }
    r->first = pos;
    r->second = nullptr;
    return r;
}

// ---------------------------------------------------------------------------
// 0x14025ddb0: std::vector<T*>::_M_realloc_append(const T*&).
void PtrVectorReallocAppend(RawVector<void*>* v, void* const* value) {
    char* old_begin = reinterpret_cast<char*>(v->begin);
    std::int64_t bytes = reinterpret_cast<char*>(v->end) - old_begin;
    std::uint64_t n = static_cast<std::uint64_t>(bytes >> 3);
    const std::uint64_t max = 0x0fffffffffffffffull;
    if (n == max) sub_140b99a30(GB_GP(const char, 0x140bfc901));  // "vector::_M_realloc_append"
    std::uint64_t grow = (n != 0) ? n : 1;
    std::uint64_t cap = n + grow;
    if (cap > max) cap = max;
    std::uint64_t new_bytes = cap * 8;
    char* p = static_cast<char*>(sub_140af2030(new_bytes));
    *reinterpret_cast<void**>(p + bytes) = *value;
    if (bytes != 0) std::memcpy(p, old_begin, static_cast<std::size_t>(bytes));
    char* new_end = p + bytes + 8;
    if (old_begin != nullptr)
        sub_140af1ff0(old_begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->end_of_storage) - old_begin));
    v->begin = reinterpret_cast<void**>(p);
    v->end = reinterpret_cast<void**>(new_end);
    v->end_of_storage = reinterpret_cast<void**>(p + new_bytes);
}

// ---------------------------------------------------------------------------
// 0x14025de80: std::function invoker.  Closure storage holds a pointer to a
// call counter.  Queries the tiles overlapping the rectangle
// {x, y, x + w + 32, y + h + 32} and appends every tile with a foreground
// (u16 +0x14 != 0) or flag 0x10 at +0x1b that strictly overlaps
// (x, y, x + w, y + h) to *out.
void TileRectQueryInvoke(void* const* closure, void* world, const float* px, const float* py,
                         const float* pw, const float* ph, RawVector<void*>* out) {
    const float y = *py;
    const float h = *ph;
    const float w = *pw;
    const float x = *px;
    ++**reinterpret_cast<std::uint32_t* const*>(closure);

    FnGuard148 fn{};
    const float bottom = NanAdd(y, h);
    const float right = NanAdd(x, w);
    VecGuard148 tiles{};
    float rect[4];
    rect[0] = x;
    rect[1] = y;
    rect[2] = NanAdd(right, 32.0f);
    rect[3] = NanAdd(bottom, 32.0f);
    sub_14079fea0(world, rect, &tiles, &fn);

    std::uint64_t count = static_cast<std::uint64_t>(tiles.end - tiles.begin);
    for (std::uint64_t i = 0; i < count; ++i) {
        void* tile = tiles.begin[i];
        void* tmp = tile;
        if (Fld<std::uint16_t>(tile, 0x14) == 0 && (Fld<std::uint8_t>(tile, 0x1b) & 0x10) == 0) continue;
        std::uint16_t pos = Fld<std::uint16_t>(tile, 0);
        float ty = static_cast<float>(static_cast<std::int32_t>(pos >> 8)) * 32.0f;
        if (!(NanAdd(ty, 32.0f) > y)) continue;
        if (!(bottom > ty)) continue;
        float tx = static_cast<float>(static_cast<std::int32_t>(pos & 0xff)) * 32.0f;
        if (!(right > tx)) continue;
        if (!(NanAdd(tx, 32.0f) > x)) continue;
        if (out->end == out->end_of_storage) {
            if (fn.manager != nullptr) {
                reinterpret_cast<void (*)(void*)>(fn.invoker)(&fn);
                if (out->end != out->end_of_storage) {
                    *out->end = tmp;
                    ++out->end;
                    continue;
                }
            }
            sub_14025ddb0(out, &tmp);
        } else {
            *out->end = tmp;
            ++out->end;
        }
    }
}

// ---------------------------------------------------------------------------
// 0x14025e580: std::function invoker.  Collision query: collects the solid
// tiles overlapping (x, y, w, h) into *out, then adds/removes the moving
// collision objects of the closure's object list ("one_way" platforms only
// block from above when the vertical direction is positive).
void CollisionQueryInvoke(void* const* closure, void* world, const float* px, const float* py,
                          const float* pw, const float* ph, RawVector<void*>* out,
                          const std::uint32_t* pflags, const std::int32_t* pdir_x,
                          const std::int32_t* pdir_y) {
    void** cap = static_cast<void**>(*closure);
    const float y = *py;
    const float x = *px;
    const std::int32_t dir_y = *pdir_y;
    const std::int32_t dir_x = *pdir_x;
    const std::uint32_t flags = *pflags;
    const float h = *ph;
    const float w = *pw;

    void* const owner0 = cap[0];
    {
        // Destroyed in reverse order at the end of this block: ~tiles, then
        // ~items (the original frees the vector, then destroys the function).
        FnGuard148 items{};
        items.storage[0] = cap[1];
        items.storage[1] = nullptr;
        items.manager = &sub_1402408a0;
        items.invoker = reinterpret_cast<void*>(&sub_140240890);

        const float bottom = sub_1401911b0(y, h);
        const float right = sub_1401911b0(x, w);
        VecGuard148 tiles{};
        {
            FnGuard148 tmpfn{};
            float rect[4];
            rect[0] = x;
            rect[1] = y;
            rect[2] = NanAdd(right, 32.0f);
            rect[3] = NanAdd(bottom, 32.0f);
            sub_14079fea0(world, rect, &tiles, &tmpfn);
        }

        void** end = tiles.end;
        for (void** it = tiles.begin; it != end; ++it) {
            void* tile = *it;
            void* tmp = tile;
            if (!sub_1407b1a10(tile, flags, Fld<void*>(world, 0x10), 0, owner0)) {
                if (items.manager == nullptr) sub_140b99cb0();
                void* db = reinterpret_cast<void* (*)(const void*)>(items.invoker)(&items);
                char* rec_begin = Fld<char*>(db, 0x8);
                std::uint64_t rec_count =
                    static_cast<std::uint64_t>((Fld<char*>(db, 0x10) - rec_begin) / 0x118);
                std::uint64_t idx = Fld<std::uint16_t>(tile, 0x14);
                if (idx >= rec_count)
                    sub_140b99ad0(GB_GP(const char, 0x140bfc530), idx, rec_count);
                if (sub_14073eba0(rec_begin + idx * 0x118, 0x30) != 5) continue;
                if (dir_x > 0) {
                    if ((Fld<std::uint8_t>(tile, 0x1a) & 0x20) == 0) continue;
                } else {
                    if (dir_x == 0) continue;
                    if ((Fld<std::uint8_t>(tile, 0x1a) & 0x20) != 0) continue;
                }
            }
            if (dir_y >= 0 && Fld<std::int32_t>(tile, 0xc8) == 7) continue;
            std::uint16_t pos = Fld<std::uint16_t>(tile, 0);
            float ty = static_cast<float>(static_cast<std::int32_t>(pos >> 8)) * 32.0f;
            if (!(NanAdd(ty, 32.0f) > y)) continue;
            if (!(bottom > ty)) continue;
            float tx = static_cast<float>(static_cast<std::int32_t>(pos & 0xff)) * 32.0f;
            if (!(right > tx)) continue;
            if (!(NanAdd(tx, 32.0f) > x)) continue;
            PushBack(out, &tmp);
        }
    }

    const double eps = GB_G(double, 0x140c015a0);  // 1e-6
    RawVector<char>* objs = static_cast<RawVector<char>*>(cap[2]);
    char* obegin = objs->begin;
    char* oend = objs->end;
    if (obegin == oend) return;
    for (std::uint64_t i = 0;;) {
        char* e = obegin + i * 0xf8;
        if (Fld<std::int32_t>(e, 0x38) == 1) {
            void* grid = cap[3];
            std::uint64_t cell = static_cast<std::uint64_t>(
                static_cast<std::int64_t>(Fld<std::int32_t>(e, 0x44)) *
                    static_cast<std::int64_t>(Fld<std::uint32_t>(grid, 0x38)) +
                static_cast<std::int64_t>(Fld<std::uint32_t>(e, 0x40)));
            char* gbegin = Fld<char*>(grid, 0x68);
            std::uint64_t gcount = static_cast<std::uint64_t>((Fld<char*>(grid, 0x70) - gbegin) / 0xf8);
            if (cell < gcount) {
                void** first = out->begin;
                void** last = out->end;
                if (first != last) {
                    void* val = gbegin + cell * 0xf8;
                    while (first != last && *first != val) ++first;
                    if (first != last) {
                        void** dst = first;
                        for (void** src = first + 1; src != last; ++src) {
                            if (*src != val) {
                                *dst = *src;
                                ++dst;
                            }
                        }
                        if (dst != last) out->end = dst;
                    }
                }
            }
            if (Fld<void*>(e, 0) != Fld<void*>(cap[4], 0x128)) {
                const double ox = Fld<double>(e, 0x90);
                const double oright = Fld<double>(e, 0xa0) + ox;
                float fx = x - static_cast<float>(dir_x);
                double X = static_cast<double>(fx) + static_cast<double>(dir_x);
                if (oright - eps > X && static_cast<double>(w) + X > ox + eps) {
                    const double oy = Fld<double>(e, 0x98);
                    const double obottom = Fld<double>(e, 0xa8) + oy;
                    float fy = y - static_cast<float>(dir_y);
                    double fyd = static_cast<double>(fy);
                    double Y = static_cast<double>(dir_y) + fyd;
                    double hd = static_cast<double>(h);
                    if (obottom - eps > Y && Y + hd > oy + eps) {
                        bool one_way = sub_140076850(e + 0xc8, GB_GP(const char, 0x140bfc91b));  // "one_way"
                        bool take = true;
                        if (one_way) {
                            take = dir_y > 0 && GB_G(double, 0x140c01560) + oy >= fyd + hd;  // 1.01
                        }
                        if (take) {
                            char* q = *static_cast<char**>(cap[5]) + i * 0xf8;
                            std::uint32_t id = Fld<std::uint32_t>(e, 0x58);
                            Fld<std::int32_t>(q, 0xc8) = 1;
                            Fld<std::uint16_t>(q, 0x14) = static_cast<std::uint16_t>(id);
                            Fld<std::uint8_t>(q, 0xcc) = 1;
                            float box[4] = {static_cast<float>(ox), static_cast<float>(oy),
                                            static_cast<float>(oright), static_cast<float>(obottom)};
                            std::memcpy(q + 4, box, 16);
                            void* tmp = q;
                            if (out->end == out->end_of_storage) {
                                sub_14025ddb0(out, &tmp);
                                objs = static_cast<RawVector<char>*>(cap[2]);
                            } else {
                                *out->end = tmp;
                                ++out->end;
                            }
                        }
                    }
                }
            }
            obegin = objs->begin;
            oend = objs->end;
        }
        ++i;
        if (!(i < static_cast<std::uint64_t>((oend - obegin) / 0xf8))) return;
    }
}

// ---------------------------------------------------------------------------
// Application-singleton accessors (lambdas of NativeWorldView movement code).

// 0x14025f080 / 0x14025f280: returns the singleton.
void* AppGet() { return App(); }
void* AppGet2() { return App(); }

// 0x14025f0f0: (*arg != 0) ? app+0x1d4 : app+0x1cc.  The argument is read
// before the singleton is constructed.
std::uint32_t AppSelectValue(const void* /*functor*/, const std::int32_t* arg) {
    std::int32_t v = *arg;
    char* app = App();
    if (v != 0) return Fld<std::uint32_t>(app, 0x1d4);
    return Fld<std::uint32_t>(app, 0x1cc);
}

// 0x14025f180: ++*counter, then app+0x1e8.
std::uint32_t AppCountAndGet1e8(std::uint32_t* const* functor) {
    ++**functor;
    char* app = App();
    return Fld<std::uint32_t>(app, 0x1e8);
}

// 0x14025f200: app+0x1e4 ? app+0x1cc : app+0x1d4.
std::uint32_t AppSelectByFlag() {
    char* app = App();
    if (Fld<std::uint8_t>(app, 0x1e4) != 0) return Fld<std::uint32_t>(app, 0x1cc);
    return Fld<std::uint32_t>(app, 0x1d4);
}

// ---------------------------------------------------------------------------
// std::function managers (_M_manager) of locally stored lambdas.
// op 0: __get_type_info, 1: __get_functor_ptr, 2: __clone_functor,
// 3: __destroy_functor (trivial).  All return false.

#define GB148_MANAGER_COPY8(NAME, TI_EXPR)                              \
    std::uint64_t NAME(void** dst, void** src, std::int32_t op) {       \
        if (op == 0) {                                                  \
            *dst = (TI_EXPR);                                           \
        } else if (op == 1) {                                           \
            *dst = src;                                                 \
        } else if (op == 2) {                                           \
            *dst = *src;                                                \
        }                                                               \
        return 0;                                                       \
    }

#define GB148_MANAGER_COPY16(NAME, TI_EXPR)                             \
    std::uint64_t NAME(void** dst, void** src, std::int32_t op) {       \
        if (op == 0) {                                                  \
            *dst = (TI_EXPR);                                           \
        } else if (op == 1) {                                           \
            *dst = src;                                                 \
        } else if (op == 2) {                                           \
            std::memcpy(dst, src, 16);                                  \
        }                                                               \
        return 0;                                                       \
    }

// Empty (or reference-only) lambdas: op 2 / 3 do nothing.
#define GB148_MANAGER_EMPTY(NAME, TI_EXPR)                              \
    std::uint64_t NAME(void** dst, void* src, std::int32_t op) {        \
        if (op == 0) {                                                  \
            *dst = (TI_EXPR);                                           \
        } else if (op == 1) {                                           \
            *dst = src;                                                 \
        }                                                               \
        return 0;                                                       \
    }

// typeinfo for NativeWorldView::ApplyAcceleration(...)::{lambda(float,float,float,float,int,unsigned)#1}
GB148_MANAGER_COPY8(Manager_f300, GB_GP(void, 0x140c06178))
GB148_MANAGER_EMPTY(Manager_f340, GB_G(void*, 0x140d06ef0))
// typeinfo for NativeWorldView::ApplyGravity(...)::{lambda()#1}
GB148_MANAGER_COPY8(Manager_f380, GB_GP(void, 0x140c06168))
// typeinfo for NativeWorldView::ApplyGravity(...)::{lambda()#2}
GB148_MANAGER_EMPTY(Manager_f3c0, GB_GP(void, 0x140c06158))
// typeinfo for NativeWorldView::ApplyGravity(...)::{lambda(unsigned long long)#1}
GB148_MANAGER_EMPTY(Manager_f410, GB_GP(void, 0x140c06148))
// typeinfo for NativeWorldView::ApplyGravity(...)::{lambda(unsigned int)#1}
GB148_MANAGER_EMPTY(Manager_f440, GB_GP(void, 0x140c06138))
// typeinfo for NativeWorldView::ApplyGravity(...)::{lambda(unsigned long long)#2}
GB148_MANAGER_COPY8(Manager_f480, GB_GP(void, 0x140c06128))
GB148_MANAGER_COPY8(Manager_f4c0, GB_GP(void, 0x140c06118))
GB148_MANAGER_COPY16(Manager_f500, GB_GP(void, 0x140c06108))
GB148_MANAGER_COPY8(Manager_f550, GB_GP(void, 0x140c060e8))
GB148_MANAGER_EMPTY(Manager_f5a0, GB_GP(void, 0x140c060d8))
GB148_MANAGER_COPY8(Manager_f5e0, GB_GP(void, 0x140c060c8))
GB148_MANAGER_EMPTY(Manager_f620, GB_GP(void, 0x140c060b8))
GB148_MANAGER_COPY8(Manager_f650, GB_GP(void, 0x140c060a8))
GB148_MANAGER_EMPTY(Manager_f690, GB_GP(void, 0x140c06098))
GB148_MANAGER_COPY8(Manager_f6c0, GB_GP(void, 0x140c06088))
GB148_MANAGER_COPY8(Manager_f710, GB_GP(void, 0x140c06078))
GB148_MANAGER_COPY8(Manager_f750, GB_G(void*, 0x140d06b80))
GB148_MANAGER_COPY8(Manager_f790, GB_GP(void, 0x140c06058))
GB148_MANAGER_COPY8(Manager_f7d0, GB_GP(void, 0x140c06048))
GB148_MANAGER_COPY16(Manager_f810, GB_GP(void, 0x140c06038))
GB148_MANAGER_COPY8(Manager_f860, GB_GP(void, 0x140c06028))

// ---------------------------------------------------------------------------
// std::function invokers (_M_invoke) of small lambdas.

// 0x14025f370 / 0x14025f850: returns the captured pointer.
void* InvokeReturnCapture_f370(void* const* functor) { return *functor; }
void* InvokeReturnCapture_f850(void* const* functor) { return *functor; }

// 0x14025f3f0: [](Obj* const& o) { return !o->flag_1e4; }
std::uint32_t InvokeNotFlag1e4(const void* /*functor*/, void* const* arg) {
    return static_cast<std::uint8_t>(Fld<std::uint8_t>(*arg, 0x1e4) ^ 1);
}

// 0x14025f470: [&out](Obj* const& o) { out = o->value_1e8; }
std::uint32_t InvokeStore1e8(std::uint32_t* const* functor, void* const* arg) {
    std::uint32_t v = Fld<std::uint32_t>(*arg, 0x1e8);
    **functor = v;
    return v;
}

// 0x14025f540: captured object's +0x18 pointer.
void* InvokeCapture18(void* const* functor) { return Fld<void*>(*functor, 0x18); }

// 0x14025f590: address held in the .refptr slot 0x140d050c0 (== 0x140dec110).
void* InvokeGlobalRef() { return GB_G(void*, 0x140d050c0); }

// 0x14025f5d0: captured object + 0x1e38.
void* InvokeCaptureField1e38(char* const* functor) { return *functor + 0x1e38; }

// 0x14025f700: captured object's byte at +0xb8.
std::uint32_t InvokeCaptureByteB8(void* const* functor) { return Fld<std::uint8_t>(*functor, 0xb8); }

// 0x14025f8a0: struct-returning invoker: result.u8_0 = (u8)arg.u16_0,
// result[4..20) = arg[4..20).  Returns the result pointer.
void* InvokeCopyRecord(void* result, const void* /*functor*/, const void* arg) {
    std::uint16_t v = Fld<std::uint16_t>(const_cast<void*>(arg), 0);
    std::uint8_t tmp[16];
    std::memcpy(tmp, static_cast<const char*>(arg) + 4, 16);
    Fld<std::uint8_t>(result, 0) = static_cast<std::uint8_t>(v);
    std::memcpy(static_cast<char*>(result) + 4, tmp, 16);
    return result;
}

}  // namespace gt::avatar

GB_HOOK(0x14025dad0, gt::avatar::MapIntGetInsertHintUniquePos)
GB_HOOK(0x14025ddb0, gt::avatar::PtrVectorReallocAppend)
GB_HOOK(0x14025de80, gt::avatar::TileRectQueryInvoke)
GB_HOOK(0x14025e580, gt::avatar::CollisionQueryInvoke)
GB_HOOK(0x14025f080, gt::avatar::AppGet)
GB_HOOK(0x14025f0f0, gt::avatar::AppSelectValue)
GB_HOOK(0x14025f180, gt::avatar::AppCountAndGet1e8)
GB_HOOK(0x14025f200, gt::avatar::AppSelectByFlag)
GB_HOOK(0x14025f280, gt::avatar::AppGet2)
GB_HOOK(0x14025f300, gt::avatar::Manager_f300)
GB_HOOK(0x14025f340, gt::avatar::Manager_f340)
GB_HOOK(0x14025f370, gt::avatar::InvokeReturnCapture_f370)
GB_HOOK(0x14025f380, gt::avatar::Manager_f380)
GB_HOOK(0x14025f3c0, gt::avatar::Manager_f3c0)
GB_HOOK(0x14025f3f0, gt::avatar::InvokeNotFlag1e4)
GB_HOOK(0x14025f410, gt::avatar::Manager_f410)
GB_HOOK(0x14025f440, gt::avatar::Manager_f440)
GB_HOOK(0x14025f470, gt::avatar::InvokeStore1e8)
GB_HOOK(0x14025f480, gt::avatar::Manager_f480)
GB_HOOK(0x14025f4c0, gt::avatar::Manager_f4c0)
GB_HOOK(0x14025f500, gt::avatar::Manager_f500)
GB_HOOK(0x14025f540, gt::avatar::InvokeCapture18)
GB_HOOK(0x14025f550, gt::avatar::Manager_f550)
GB_HOOK(0x14025f590, gt::avatar::InvokeGlobalRef)
GB_HOOK(0x14025f5a0, gt::avatar::Manager_f5a0)
GB_HOOK(0x14025f5d0, gt::avatar::InvokeCaptureField1e38)
GB_HOOK(0x14025f5e0, gt::avatar::Manager_f5e0)
GB_HOOK(0x14025f620, gt::avatar::Manager_f620)
GB_HOOK(0x14025f650, gt::avatar::Manager_f650)
GB_HOOK(0x14025f690, gt::avatar::Manager_f690)
GB_HOOK(0x14025f6c0, gt::avatar::Manager_f6c0)
GB_HOOK(0x14025f700, gt::avatar::InvokeCaptureByteB8)
GB_HOOK(0x14025f710, gt::avatar::Manager_f710)
GB_HOOK(0x14025f750, gt::avatar::Manager_f750)
GB_HOOK(0x14025f790, gt::avatar::Manager_f790)
GB_HOOK(0x14025f7d0, gt::avatar::Manager_f7d0)
GB_HOOK(0x14025f810, gt::avatar::Manager_f810)
GB_HOOK(0x14025f850, gt::avatar::InvokeReturnCapture_f850)
GB_HOOK(0x14025f860, gt::avatar::Manager_f860)
GB_HOOK(0x14025f8a0, gt::avatar::InvokeCopyRecord)
