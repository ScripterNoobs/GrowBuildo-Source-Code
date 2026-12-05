// Batch gt-0272 (work/batches.json index 271): gt-app functions at
// 0x1403e80d0..0x1403e9264 (asm: rebuild-asm/text/chunks/1403dd500.asm,
// lines 9445-10560).  Mostly std::function / boost::function managers and
// invokers of lambdas created in NativeTrackHandler::Impl::Impl(),
// NativeMawBackground::NativeMawBackground(...), (anonymous)::smart(...) and
// App::VerifyENetReconnectScheduling() (names from the typeinfo objects the
// managers return), plus a few small helpers.  Translated from the assembly;
// Hex-Rays was only used as a hint.
//
// std::function _M_manager protocol (libstdc++): op 0 = __get_type_info,
// 1 = __get_functor_ptr, 2 = __clone_functor, 3 = __destroy_functor; the
// managers here always return 0 (xor eax,eax).
// boost::function functor_manager protocol: 0 clone, 1 move, 2 destroy,
// 3 check_functor_type, 4 get_functor_type (out: type_info*, two bool flags).
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // std::logic_error::~logic_error
void sub_140aa9330(void* e, const char* what);                    // std::out_of_range::out_of_range(const char*)
void sub_140aa9490(void* e);                                      // std::out_of_range::~out_of_range
bool sub_140a847f0(const void* a, const void* b);                 // std::type_info::operator==
std::uint64_t sub_140ad2440(void* self, const void* other);       // basic_string::_M_assign
char* sub_140ad2550(void* self, std::uint64_t* capacity, std::uint64_t old_capacity);  // _M_create
void sub_140acf650(void* self);                                   // basic_string::_M_dispose

// original code
std::uint64_t sub_1405c0d60(const char* fmt, ...);                // LogError
std::uint64_t sub_14039eef0(void* self, void* arg);
std::uint64_t sub_1405f3ae0(void* self, std::uint32_t b, std::uint32_t c, std::uint32_t d,
                            std::uint32_t e);
std::uint64_t sub_1405f16a0(void* self, std::uint32_t b);
std::uint64_t sub_1403f5e90(void* self, void* packet);
void sub_1405d0660(void* self, void* name, std::uint32_t flag);
void* sub_140408940(void* out);                                   // builds 5 std::function (0xa0 bytes)
void sub_140821370(void* fns);
void sub_1401bc670(void* fns);                                    // destroys the 5 std::function
void sub_1405d3900(void* queue, std::uint64_t a, std::uint32_t b, void* c, std::uint64_t zero,
                   std::uint32_t d);
void* sub_140008d50();
std::uint64_t sub_140305160(const char* fmt, ...);               // printf to stderr
std::uint64_t sub_1402af2d0(void* self, std::uint32_t a, std::uint32_t b, std::uint64_t zero);
void* sub_1405c26a0(void* out, const char* text, std::uint32_t index, int delimiter);
}

namespace gt::options {

using gt::inventory::CxxString;

namespace {

// std::function manager of a locally stored 8-byte trivially copyable lambda.
inline std::uint64_t ManageLocal8(void** dest, void** src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// std::function manager of an empty locally stored lambda (clone is a no-op).
inline std::uint64_t ManageEmpty(void** dest, void* src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

// boost::function functor_manager for an empty, locally stored functor.
inline void BoostManageEmpty(void* in, void** out, std::uint32_t op, const void* ti) {
    if (op == 4) {
    get_type:
        *out = const_cast<void*>(ti);
        GB_FIELD(std::uint16_t, out, 8) = 0;
        return;
    }
    if (op <= 1) return;
    if (op == 2) return;
    if (op != 3) goto get_type;
    *out = sub_140a847f0(*out, ti) ? in : nullptr;
}

// boost::function functor_manager for an 8-byte locally stored functor.
inline void BoostManageLocal8(void** in, void** out, std::uint32_t op, const void* ti) {
    if (op == 4) {
    get_type:
        *out = const_cast<void*>(ti);
        GB_FIELD(std::uint16_t, out, 8) = 0;
        return;
    }
    if (op <= 1) {
        *out = *in;
        return;
    }
    if (op == 2) return;
    if (op != 3) goto get_type;
    *out = sub_140a847f0(*out, ti) ? static_cast<void*>(in) : nullptr;
}

// Releases an allocated exception if its constructor throws (cleanup pad).
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowOutOfRange(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa9330(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// Out-of-line _M_dispose on scope exit (normal path and unwind).
struct StrDisposeGuard {
    CxxString* s;
    ~StrDisposeGuard() { sub_140acf650(s); }
};

}  // namespace

// ---------------------------------------------------------------------------
// std::function managers.

// 0x1403e80d0: NativeTrackHandler::Impl::Impl()
//   lambda(unsigned long long, unsigned, std::string, std::string, std::string)#1
std::uint64_t TrackHandlerLambdaStr3_Manager(void** dest, void** src, int op) {
    return ManageLocal8(dest, src, op, GB_GP(void, 0x140c43538));
}
// 0x1403e8110: NativeTrackHandler::Impl::Impl() lambda(unsigned long long, unsigned)#1
std::uint64_t TrackHandlerLambdaU64U32_Manager(void** dest, void** src, int op) {
    return ManageLocal8(dest, src, op, GB_GP(void, 0x140c43528));
}

// 0x1403e8150: first qword of the closure (captured pointer).
std::uint64_t ClosureFirstQword(const std::uint64_t* closure) { return *closure; }

// 0x1403e8160: NativeTrackHandler::Impl::Impl() lambda()#1
std::uint64_t TrackHandlerLambdaVoid_Manager(void** dest, void** src, int op) {
    return ManageLocal8(dest, src, op, GB_GP(void, 0x140c43420));
}

// 0x1403e81a0: find the element of the std::list at +0xf0 of the captured
// object whose pointee has int *key at +8; nullptr when not found.
void* FindListEntryById(void* const* closure, void* /*unused*/, const std::int32_t* key) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(*closure);
    void** node = GB_FIELD(void**, obj, 0xf0);
    void** head = reinterpret_cast<void**>(obj + 0xf0);
    if (node == head) return nullptr;
    std::int32_t id = *key;
    for (;;) {
        void* entry = node[2];
        if (id == GB_FIELD(std::int32_t, entry, 8)) return entry;
        node = static_cast<void**>(*node);
        if (node == head) return nullptr;
    }
}

// 0x1403e81e0: NativeTrackHandler::Impl::Impl() lambda(std::string const&)#1
std::uint64_t TrackHandlerLambdaStr_Manager(void** dest, void** src, int op) {
    return ManageLocal8(dest, src, op, GB_GP(void, 0x140c43410));
}
// 0x1403e8220: NativeTrackHandler::Impl::Impl() lambda(unsigned long long)#1
std::uint64_t TrackHandlerLambdaU64_Manager(void** dest, void** src, int op) {
    return ManageLocal8(dest, src, op, GB_GP(void, 0x140c43400));
}
// 0x1403e8260: (anonymous namespace)::smart(std::string const&)::lambda(std::string const&)#1
std::uint64_t SmartLambda_Manager(void** dest, void* src, int op) {
    return ManageEmpty(dest, src, op, GB_GP(void, 0x140c433e0));
}
// 0x1403e8290: NativeMawBackground::NativeMawBackground(...) lambda()#1
std::uint64_t MawBackgroundLambdaVoid1_Manager(void** dest, void* src, int op) {
    return ManageEmpty(dest, src, op, GB_GP(void, 0x140c433d0));
}
// 0x1403e82c0: NativeMawBackground::NativeMawBackground(...) lambda(float, float)#1
std::uint64_t MawBackgroundLambdaFF_Manager(void** dest, void* src, int op) {
    return ManageEmpty(dest, src, op, GB_GP(void, 0x140c433c0));
}
// 0x1403e82f0: typeinfo pointer loaded from the data slot 0x140d075b0.
std::uint64_t Lambda_d075b0_Manager(void** dest, void** src, int op) {
    return ManageLocal8(dest, src, op, GB_G(void*, 0x140d075b0));
}

// 0x1403e8330: result = {0 (qword), float(*int@0x140d099a0 slot), float(*int@0x140d099b0 slot)}
// (std::array<int,2> globals converted with cvtdq2ps).
void* ScreenSizeAsFloats(void* result) {
    std::int32_t b = *GB_G(std::int32_t*, 0x140d099b0);
    std::int32_t a = *GB_G(std::int32_t*, 0x140d099a0);
    GB_FIELD(std::uint64_t, result, 0) = 0;
    GB_FIELD(float, result, 8) = static_cast<float>(a);
    GB_FIELD(float, result, 0xc) = static_cast<float>(b);
    return result;
}

// 0x1403e8360: NativeMawBackground::NativeMawBackground(...) lambda()#2
std::uint64_t MawBackgroundLambdaVoid2_Manager(void** dest, void* src, int op) {
    return ManageEmpty(dest, src, op, GB_GP(void, 0x140c433b0));
}
// 0x1403e8390: typeinfo pointer loaded from the data slot 0x140d075a0.
std::uint64_t Lambda_d075a0_Manager(void** dest, void** src, int op) {
    return ManageLocal8(dest, src, op, GB_G(void*, 0x140d075a0));
}
// 0x1403e83d0: NativeMawBackground::NativeMawBackground(...)
//   lambda(std::array<float,4> const&, unsigned)#1
std::uint64_t MawBackgroundLambdaRect_Manager(void** dest, void* src, int op) {
    return ManageEmpty(dest, src, op, GB_GP(void, 0x140c433a0));
}

// 0x1403e8400: element count of the vector<std::string> at +8.
std::int64_t StringListCount(const std::uint8_t* self) {
    return (GB_FIELD(std::int64_t, self, 0x10) - GB_FIELD(std::int64_t, self, 8)) >> 5;
}

// ---------------------------------------------------------------------------
// Class with vtable 0x140c43440: {vtable, std::vector<std::string> +8, int +0x20}.

namespace {
inline void DestroyStrings(CxxString* first, CxxString* last) {
    for (CxxString* s = first; s != last; ++s) {
        if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
    }
}

// Body shared by the complete and the deleting destructor (inlined clear()
// followed by the vector destructor).
inline void StringListDtorBody(std::uint8_t* self) {
    CxxString* begin = GB_FIELD(CxxString*, self, 8);
    CxxString* end = GB_FIELD(CxxString*, self, 0x10);
    GB_FIELD(void*, self, 0) = GB_GP(void, 0x140c43440);
    if (begin != end) {
        DestroyStrings(begin, end);
        CxxString* cur = GB_FIELD(CxxString*, self, 8);
        GB_FIELD(CxxString*, self, 0x10) = begin;
        GB_FIELD(std::uint32_t, self, 0x20) = 0;
        if (begin == cur) {
            end = begin;
        } else {
            DestroyStrings(cur, begin);
            end = GB_FIELD(CxxString*, self, 8);
        }
    }
    if (end != nullptr)
        sub_140af1ff0(end, GB_FIELD(std::uint64_t, self, 0x18) - reinterpret_cast<std::uint64_t>(end));
}
}  // namespace

// 0x1403e8410: complete destructor.
void StringList_Dtor(std::uint8_t* self) { StringListDtorBody(self); }

// 0x1403e84e0: deleting destructor (object size 0x28).
void StringList_DeletingDtor(std::uint8_t* self) {
    StringListDtorBody(self);
    sub_140af1ff0(self, 0x28);
}

// ---------------------------------------------------------------------------

// 0x1403e85b0: lambda(std::string const&): LogError("%s", s.c_str()).
std::uint64_t LogErrorString(void* /*closure*/, const char* const* text) {
    return sub_1405c0d60(GB_GP(const char, 0x140c41360), *text);
}

// 0x1403e85c0: LogError(fmt, *arg) when the argument pointer is set,
// otherwise LogError("%s", fmt).
std::uint64_t LogErrorFormat(void* /*closure*/, const char* const* fmt, void* const* const* arg) {
    void* const* a = *arg;
    const char* f = *fmt;
    if (a != nullptr) return sub_1405c0d60(f, *a);
    return sub_1405c0d60(GB_GP(const char, 0x140c41360), f);
}

// 0x1403e85f0: assign to the global std::string at 0x140def250.
std::uint64_t AssignGlobalString(void* /*closure*/, const void* value) {
    return sub_140ad2440(GB_GP(void, 0x140def250), value);
}

// 0x1403e8600: iteration step over the custom hash table referenced by the
// captured state (+0x08..+0x10 bucket vector, +0x48 current node, +0x50 the
// bucket vector in use).  Node: +0 next, +8 std::string key, +0x28 value.
// Copies the current key into *out_key, advances, returns value + 0x20 (or
// nullptr).  When there is no current node the iteration is (re)started and
// nullptr is returned.
void* HashIterNext(void* const* closure, void* out_key) {
    std::uint8_t* st = static_cast<std::uint8_t*>(*closure);
    std::uint8_t* cur = GB_FIELD(std::uint8_t*, st, 0x48);
    if (cur != nullptr) {
        sub_140ad2440(out_key, cur + 8);
        std::uint8_t* node = GB_FIELD(std::uint8_t*, st, 0x48);
        std::uint8_t* next = GB_FIELD(std::uint8_t*, node, 0);
        std::uint8_t* value = GB_FIELD(std::uint8_t*, node, 0x28);
        GB_FIELD(std::uint8_t*, st, 0x48) = next;
        if (next == nullptr) {
            const std::uint8_t* p = GB_FIELD(const std::uint8_t*, node, 8);
            const std::uint8_t* e = p + GB_FIELD(std::uint64_t, node, 0x10);
            std::uint32_t h = 0;
            for (; p != e; ++p) {
                std::uint32_t c = *p;
                if (static_cast<std::uint8_t>(c) == 0) break;
                h = h * 5 + c;
            }
            std::uint8_t** vec = GB_FIELD(std::uint8_t**, st, 0x50);
            std::uint8_t** buckets = reinterpret_cast<std::uint8_t**>(vec[0]);
            std::uint64_t count = static_cast<std::uint64_t>(
                (reinterpret_cast<std::int64_t>(vec[1]) - reinterpret_cast<std::int64_t>(buckets)) >> 3);
            std::uint64_t i = static_cast<std::uint64_t>(h) % count;
            for (;;) {
                ++i;
                if (i >= count) break;
                std::uint8_t* b = buckets[i];
                GB_FIELD(std::uint8_t*, st, 0x48) = b;
                if (b != nullptr) break;
            }
        }
        if (value != nullptr) value += 0x20;
        return value;
    }
    std::uint8_t** it = GB_FIELD(std::uint8_t**, st, 8);
    std::uint8_t** end = GB_FIELD(std::uint8_t**, st, 0x10);
    std::uint8_t* first = nullptr;
    for (; it != end; ++it) {
        if (*it != nullptr) {
            first = *it;
            break;
        }
    }
    GB_FIELD(std::uint8_t*, st, 0x48) = first;
    GB_FIELD(std::uint8_t*, st, 0x50) = st + 8;
    return nullptr;
}

// ---------------------------------------------------------------------------
// boost::function managers.

// 0x1403e8730: empty functor, typeinfo 0x140c43770.
void BoostEmpty_c43770_Manager(void* in, void** out, std::uint32_t op) {
    BoostManageEmpty(in, out, op, GB_GP(void, 0x140c43770));
}
// 0x1403e87a0: App::VerifyENetReconnectScheduling() lambda(std::string const&)#1
void VerifyReconnectLambda_Manager(void** in, void** out, std::uint32_t op) {
    BoostManageLocal8(in, out, op, GB_GP(void, 0x140c43568));
}
// 0x1403e8820: NativeMawBackground::NativeMawBackground(...) lambda(VariantList*)#1
void MawBackgroundLambdaVL1_Manager(void** in, void** out, std::uint32_t op) {
    BoostManageLocal8(in, out, op, GB_GP(void, 0x140c43390));
}
// 0x1403e88a0: NativeMawBackground::NativeMawBackground(...) lambda(VariantList*)#2
void MawBackgroundLambdaVL2_Manager(void** in, void** out, std::uint32_t op) {
    BoostManageLocal8(in, out, op, GB_GP(void, 0x140c43380));
}

// ---------------------------------------------------------------------------
// Invokers.

// 0x1403e8920: lambda(x, y, scale, color): draws the captured object's
// sprite (int size at +0x14c/+0x150) centred on (x,y), scaled by `scale`,
// through vtable slot 0x20 of the object embedded at +0x128.
std::uint64_t DrawCenteredScaled(void* const* closure, const float* px, const float* py,
                                 const float* pscale, const std::uint32_t* pcolor) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(*closure);
    float x = *px;
    float y = *py;
    float s = *pscale;
    float w = static_cast<float>(GB_FIELD(std::int32_t, obj, 0x14c));
    float s1 = s - 1.0f;
    float h = static_cast<float>(GB_FIELD(std::int32_t, obj, 0x150));
    std::uint32_t color = *pcolor;
    void* target = obj + 0x128;
    float center[2] = {x, y};
    float x0 = x - w * 0.5f;
    float left = x0 + 0.0f;
    float right = x0 + w;
    float y0 = y - h * 0.5f;
    float dx = right - left;
    float top = 0.0f + y0;
    float bottom = y0 + h;
    dx = dx * s1;
    float dy = bottom - top;
    dx = dx * 0.5f;
    dy = dy * s1;
    left = left - dx;
    right = dx + right;
    dy = dy * 0.5f;
    top = top - dy;
    bottom = dy + bottom;
    float dst[4] = {left, top, right, bottom};
    float src[4] = {0.0f, 0.0f, w, h};
    using Fn = std::uint64_t(void*, const float*, const float*, std::uint32_t, std::uint32_t,
                             const float*);
    return GB_VCALL(Fn, target, 0x20)(target, dst, src, 0xffffffffu, color, center);
}

// 0x1403e8b10
std::uint64_t Invoke_e8b10(void* const* closure, void* arg) {
    return sub_14039eef0(static_cast<std::uint8_t*>(*closure) + 0xb578, arg);
}

// 0x1403e8b20
std::uint64_t Invoke_e8b20(void* /*closure*/, void* const* a, const std::uint8_t* b,
                           const std::uint32_t* c, const std::uint32_t* d, const std::uint32_t* e) {
    return sub_1405f3ae0(*a, *b, *c, *d, *e);
}

// 0x1403e8b50
std::uint64_t Invoke_e8b50(void* /*closure*/, void* const* a, const std::uint8_t* b) {
    return sub_1405f16a0(*a, *b);
}

// 0x1403e8b60: lambda(int type, std::string const& text): builds a reliable
// ENetPacket with inline data {int type; text bytes} (enet_malloc inlined:
// malloc, abort on failure) and hands it to 0x1403f5e90 with the peer/host
// object at +0xeb48 of the captured object.
std::uint64_t SendTextPacket(void* const* closure, const std::int32_t* type, const CxxString* text) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(*closure);
    void* peer = GB_FIELD(void*, obj, 0xeb48);
    if (peer == nullptr) return reinterpret_cast<std::uint64_t>(obj);
    std::uint64_t len = text->length;
    std::int32_t t = *type;
    std::uint8_t* pkt = static_cast<std::uint8_t*>(std::malloc(len + 0x35));
    if (pkt == nullptr) std::abort();
    GB_FIELD(std::uint64_t, pkt, 0x18) = len + 5;            // dataLength
    const char* data = text->ptr;
    GB_FIELD(void*, pkt, 0x10) = pkt + 0x30;                 // data
    GB_FIELD(std::uint64_t, pkt, 0) = 0;                     // referenceCount
    GB_FIELD(std::uint32_t, pkt, 8) = 1;                     // flags (reliable)
    GB_FIELD(std::uint64_t, pkt, 0x20) = 0;                  // freeCallback
    GB_FIELD(std::uint64_t, pkt, 0x28) = 0;                  // userData
    GB_FIELD(std::int32_t, pkt, 0x30) = t;
    std::memcpy(pkt + 0x34, data, len);
    return sub_1403f5e90(peer, pkt);
}

// 0x1403e8c10: save the variant db as "save.dat".
void SaveSaveDat(void* const* closure) {
    void* obj = *closure;
    CxxString name;
    std::memcpy(name.buf, "save.dat", 8);
    name.ptr = name.buf;
    name.buf[8] = 0;
    name.length = 8;
    StrDisposeGuard guard{&name};
    sub_1405d0660(obj, &name, 1);
}

// 0x1403e8c90: lambda(std::string const& name): only "PauseMenu" is known.
std::uint64_t ReconnectUiLookup(void* const* closure, void* /*unused*/, const CxxString* name) {
    if (name->length != 9) ThrowLogicError(GB_GP(const char, 0x140c41370));
    std::uint64_t head;
    std::memcpy(&head, name->ptr, 8);
    if (head != 0x6e654d6573756150ull || name->ptr[8] != 'u')
        ThrowLogicError(GB_GP(const char, 0x140c41370));  // "reconnect UI lookup unavailable"
    std::uint64_t* p = GB_FIELD(std::uint64_t*, *closure, 0xbab8);
    if (p != nullptr) return *p;
    return 0;
}

// 0x1403e8d30: returns std::string "none" for member id 0x4360f0, throws
// std::logic_error("unknown TrackHandler member") otherwise.
CxxString* TrackHandlerMemberName(CxxString* result, void* /*closure*/, const std::int32_t* id) {
    if (*id != 0x4360f0) ThrowLogicError(GB_GP(const char, 0x140c41390));
    GB_FIELD(std::uint32_t, result, 0x10) = 0x656e6f6e;  // "none"
    result->ptr = result->buf;
    result->buf[4] = 0;
    result->length = 4;
    return result;
}

// 0x1403e8db0: schedule the native pause through the reconnect pause queue
// owner (global at 0x140dec280); optional GT_VERIFY_ON_RECONNECT trace.
std::uint64_t ScheduleNativePause(void* const* closure, void* const* owner, const std::uint64_t* a3,
                                  const std::uint32_t* delay, void* a5, const std::uint64_t* a6,
                                  const std::uint32_t* timing) {
    std::uint32_t d = *delay;
    std::uint32_t t = *timing;
    std::uint64_t v = *a3;
    if (*a6 != 0 || GB_G(void*, 0x140d04a50) != *owner)
        ThrowLogicError(GB_GP(const char, 0x140c413c8));  // "reconnect pause queue owner unavailable"
    sub_1405d3900(GB_G(void*, 0x140d04a50), v, d, a5, 0, t);
    std::uint8_t* obj = static_cast<std::uint8_t*>(*closure);
    std::uint8_t* flag = GB_FIELD(std::uint8_t*, obj, 0xbb08);
    *flag = 0;
    GB_FIELD(std::uint64_t, obj, 0xbb10) = 0;
    GB_FIELD(std::uint16_t, obj, 0xbb04) = 0x101;
    char* env = std::getenv(GB_GP(const char, 0x140c413ac));  // "GT_VERIFY_ON_RECONNECT"
    if (env == nullptr) return 0;
    std::uint8_t* app = static_cast<std::uint8_t*>(sub_140008d50());
    std::uint32_t tick = (t != 0) ? GB_FIELD(std::uint32_t, app, 0x1d4) : GB_FIELD(std::uint32_t, app, 0x1cc);
    // "Native pause scheduled: timing%u tick%u delay%d"
    return sub_140305160(GB_GP(const char, 0x140c413f0), t, tick, d);
}

// 0x1403e8ed0
std::uint64_t Invoke_e8ed0(void* const* closure, void* /*unused*/, const std::uint8_t* a3,
                           const std::uint8_t* a4) {
    return sub_1402af2d0(static_cast<std::uint8_t*>(*closure) + 0xbb38, *a4, *a3, 0);
}

// 0x1403e8ef0: build the 5 std::function set (0x140408940), run 0x140821370
// with it, destroy the functions last to first.
namespace {
struct FnSetGuard {
    void* fns;
    ~FnSetGuard() {
        if (fns != nullptr) sub_1401bc670(fns);
    }
};
}  // namespace

void RunFunctionSet() {
    alignas(16) std::uint8_t fns[0xa0];
    sub_140408940(fns);
    {
        FnSetGuard guard{fns};
        sub_140821370(fns);
        guard.fns = nullptr;
    }
    using Mgr = std::uint64_t(void*, void*, int);
    for (int i = 4; i >= 0; --i) {
        std::uint8_t* f = fns + i * 0x20;
        Mgr* m = GB_FIELD(Mgr*, f, 0x10);
        if (m != nullptr) m(f, f, 3);
    }
}

// 0x1403e8fc0: mapped read of two reconnect state bytes.
std::uint64_t ReconnectMappedRead(void* const* closure, const std::int32_t* key,
                                  const std::int32_t* size) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(*closure);
    std::int32_t sz = *size;
    std::int32_t k = *key;
    if (k == 0x12c && sz == 1) return GB_FIELD(std::uint8_t, obj, 0xe5b1);
    if (k == 0x74 && sz == 4) return GB_FIELD(std::uint8_t, obj, 0xedbc);
    ThrowOutOfRange(GB_GP(const char, 0x140c41420));  // "reconnect mapped read"
}

// 0x1403e9050: mapped store (only clearing is supported).  Returns the key
// (zero-extended), as the original leaves it in rax.
std::uint64_t ReconnectMappedStore(void* const* closure, const std::uint32_t* key,
                                   const std::int32_t* size, const std::int32_t* value) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(*closure);
    std::int32_t sz = *size;
    std::int32_t val = *value;
    std::uint32_t k = *key;
    if (val != 0) ThrowOutOfRange(GB_GP(const char, 0x140c41436));  // "reconnect mapped store value"
    if (k == 0x11c && sz == 4) {
        GB_FIELD(std::uint32_t, obj, 0xedc0) = 0;
        return k;
    }
    if (k == 0x12c && sz == 1) {
        GB_FIELD(std::uint8_t, obj, 0xe5b1) = 0;
        return k;
    }
    ThrowOutOfRange(GB_GP(const char, 0x140c41453));  // "reconnect mapped store"
}

// 0x1403e9110: piece `index` of the string at position `which` of the
// vector<std::string> at +8 of `list`, split by '|' (0x1405c26a0 on a copy).
CxxString* GetPipePiece(CxxString* result, void* list, std::int32_t which, std::uint32_t index) {
    CxxString sep;
    GB_FIELD(std::uint16_t, sep.buf, 0) = 0x7c;  // "|"
    CxxString* src = GB_FIELD(CxxString*, list, 8) + static_cast<std::int64_t>(which);
    sep.length = 1;
    std::uint64_t len = src->length;
    sep.ptr = sep.buf;
    CxxString copy;
    copy.ptr = copy.buf;
    const char* data = src->ptr;
    StrDisposeGuard sep_guard{&sep};
    if (len > 0xf) {
        char* p = sub_140ad2550(&copy, &len, 0);
        copy.ptr = p;
        copy.capacity = len;
    }
    if (len == 0)
        copy.ptr[0] = data[0];
    else
        std::memcpy(copy.ptr, data, len + 1);
    copy.length = len;
    StrDisposeGuard copy_guard{&copy};
    sub_1405c26a0(result, copy.ptr, index, 0x7c);
    return result;
}

}  // namespace gt::options

GB_HOOK(0x1403e80d0, gt::options::TrackHandlerLambdaStr3_Manager)
GB_HOOK(0x1403e8110, gt::options::TrackHandlerLambdaU64U32_Manager)
GB_HOOK(0x1403e8150, gt::options::ClosureFirstQword)
GB_HOOK(0x1403e8160, gt::options::TrackHandlerLambdaVoid_Manager)
GB_HOOK(0x1403e81a0, gt::options::FindListEntryById)
GB_HOOK(0x1403e81e0, gt::options::TrackHandlerLambdaStr_Manager)
GB_HOOK(0x1403e8220, gt::options::TrackHandlerLambdaU64_Manager)
GB_HOOK(0x1403e8260, gt::options::SmartLambda_Manager)
GB_HOOK(0x1403e8290, gt::options::MawBackgroundLambdaVoid1_Manager)
GB_HOOK(0x1403e82c0, gt::options::MawBackgroundLambdaFF_Manager)
GB_HOOK(0x1403e82f0, gt::options::Lambda_d075b0_Manager)
GB_HOOK(0x1403e8330, gt::options::ScreenSizeAsFloats)
GB_HOOK(0x1403e8360, gt::options::MawBackgroundLambdaVoid2_Manager)
GB_HOOK(0x1403e8390, gt::options::Lambda_d075a0_Manager)
GB_HOOK(0x1403e83d0, gt::options::MawBackgroundLambdaRect_Manager)
GB_HOOK(0x1403e8400, gt::options::StringListCount)
GB_HOOK(0x1403e8410, gt::options::StringList_Dtor)
GB_HOOK(0x1403e84e0, gt::options::StringList_DeletingDtor)
GB_HOOK(0x1403e85b0, gt::options::LogErrorString)
GB_HOOK(0x1403e85c0, gt::options::LogErrorFormat)
GB_HOOK(0x1403e85f0, gt::options::AssignGlobalString)
GB_HOOK(0x1403e8600, gt::options::HashIterNext)
GB_HOOK(0x1403e8730, gt::options::BoostEmpty_c43770_Manager)
GB_HOOK(0x1403e87a0, gt::options::VerifyReconnectLambda_Manager)
GB_HOOK(0x1403e8820, gt::options::MawBackgroundLambdaVL1_Manager)
GB_HOOK(0x1403e88a0, gt::options::MawBackgroundLambdaVL2_Manager)
GB_HOOK(0x1403e8920, gt::options::DrawCenteredScaled)
GB_HOOK(0x1403e8b10, gt::options::Invoke_e8b10)
GB_HOOK(0x1403e8b20, gt::options::Invoke_e8b20)
GB_HOOK(0x1403e8b50, gt::options::Invoke_e8b50)
GB_HOOK(0x1403e8b60, gt::options::SendTextPacket)
GB_HOOK(0x1403e8c10, gt::options::SaveSaveDat)
GB_HOOK(0x1403e8c90, gt::options::ReconnectUiLookup)
GB_HOOK(0x1403e8d30, gt::options::TrackHandlerMemberName)
GB_HOOK(0x1403e8db0, gt::options::ScheduleNativePause)
GB_HOOK(0x1403e8ed0, gt::options::Invoke_e8ed0)
GB_HOOK(0x1403e8ef0, gt::options::RunFunctionSet)
GB_HOOK(0x1403e8fc0, gt::options::ReconnectMappedRead)
GB_HOOK(0x1403e9050, gt::options::ReconnectMappedStore)
GB_HOOK(0x1403e9110, gt::options::GetPipePiece)
