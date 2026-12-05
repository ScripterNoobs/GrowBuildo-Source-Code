// Batch gt-0048 (index 47): gt-app functions at 0x1400c3550..0x1400c5cc0.
//
// * 0x1400c3550..0x1400c415b: boost::detail::function::functor_manager<F>::manage
//   for small (in-place, trivially copyable) functors stored in boost::function
//   objects: lambdas of App::Init, App::VerifyWorldDropNetwork,
//   App::VerifyNativeTouchInput, App::VerifyTouchReleaseIsolation,
//   App::VerifyMenuButton and two boost::bind(&App::f, this, _1) binders.
//   Operation codes: 0 clone, 1 move, 2 destroy, 3 check_functor_type,
//   4 get_functor_type (anything above 4 behaves like 4).  The type_info
//   comparison is the original std::type_info::operator== (0x140a847f0),
//   the type_info objects are the original ones.
// * the rest: lambda invokers (first argument = the functor storage, whose
//   first qword is the captured App*) - packet sending, map lookups on the
//   App object, std::function temporaries built from original managers and
//   invokers.
//
// Translated from text/chunks/1400c03a0.asm and ida-full Hex-Rays.  The App
// layout is not owned by any header yet; fields are reached through
// GB_FIELD with the observed offsets.
#include <cstdint>
#include <cstdio>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>
#include <gt/types_platform.hpp>

using gt::enet::RawStdFunction;
using gt::platform::BoostFunctionTypeInfo;
using gt::platform::ByteVector;
using gt::platform::PacketBuf;

extern "C" {
// runtime
bool sub_140a847f0(const void* self_type, const void* other);       // std::type_info::operator==
void sub_140af1ff0(void* p, std::uint64_t size);                    // operator delete(void*, size_t)
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1, const char* s, std::uint64_t len2);  // string::_M_mutate
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);              // std::__throw_out_of_range_fmt
char* getenv(const char* name) noexcept;                            // import thunk 0x1409e1638 (fopen 0x1409e1368, fclose 0x1409e1330 via <cstdio>)
int sub_1409d2b30(void* f, const char* fmt, ...);                   // fprintf

// original code
std::uint64_t sub_140305160(const char* fmt, ...);                  // logger
bool sub_14074b160(void* value, std::uint64_t arg, PacketBuf* pkt);
void sub_140001f90(void* app_dc00, PacketBuf* pkt, std::uint32_t flags);  // send TankPacket
void sub_1402fc130(void* p);
void sub_14073e8b0(ByteVector* out, std::uint32_t type, const void* text);  // build text packet
void sub_14073e940(PacketBuf* pkt);                                  // construct packet object
void sub_14073e980(ByteVector* out, PacketBuf* pkt);                 // serialize packet
bool sub_1405bd990(void* host, void* peer, ByteVector* buf, std::uint32_t flags);
std::uint64_t sub_1402d6f70(void* p);
std::uint64_t sub_140089660(void* p);
bool sub_1402ad6e0(void* p);
void sub_1402ac9c0(void* p, std::uint32_t v);
void sub_140164b00(void* p, std::int32_t v);
void sub_1402dff50(void* p, std::uint64_t a2, std::uint64_t a3, void* p4, std::int32_t v5,
                   RawStdFunction* f3, RawStdFunction* f2, RawStdFunction* f1, RawStdFunction* f0);
void sub_1402dbc20(void* p);
void sub_140827740(std::uint32_t a, std::uint32_t b, std::uint32_t c, void* d, RawStdFunction* cbs);
void sub_140b71de4(RawStdFunction* cbs);   // destructor of the 6-callback aggregate
void sub_140b71e8e(RawStdFunction* cbs);   // destructor of the 2-callback aggregate
void sub_140790f70(void* p);
void sub_14079c120(void* p, std::uint32_t a, std::int32_t b, std::int32_t c, RawStdFunction* cbs);
void sub_1407907d0(void* p);
std::uint64_t sub_1402db5f0(void* p);
std::uint64_t sub_140184b70(void* p, std::uint64_t a);

// std::function managers / invokers referenced by the temporaries below
bool sub_14008aea0(void*, const void*, int);
void sub_14008ae30();
bool sub_14008adf0(void*, const void*, int);
void sub_14008b3a0();
bool sub_14008adb0(void*, const void*, int);
void sub_14008ada0();
bool sub_14008ad60(void*, const void*, int);
void sub_14008b2f0();
bool sub_140273f60(void*, const void*, int);
void sub_140273ee0();
bool sub_140273fa0(void*, const void*, int);
void sub_14027c2c0();
bool sub_140273fd0(void*, const void*, int);
void sub_14027c330();
bool sub_140274000(void*, const void*, int);
void sub_14027c3c0();
bool sub_140274040(void*, const void*, int);
void sub_140274030();
bool sub_140274080(void*, const void*, int);
void sub_140277f70();
bool sub_1402742b0(void*, const void*, int);
void sub_1402742a0();
bool sub_1402742f0(void*, const void*, int);
void sub_1402780b0();
}

namespace gt::platform {
namespace {

template <class T>
inline T& F(void* base, std::uintptr_t off) { return GB_FIELD(T, base, off); }
inline char* At(void* base, std::uintptr_t off) { return static_cast<char*>(base) + off; }

// boost functor_manager<F>::manage for an in-place functor of N bytes
// (N == 0: empty functor, clone/move do nothing).
template <std::uint64_t TypeInfoVa, int N>
inline void BoostManageSmall(const void* in, void* out, std::uint32_t op) {
    if (op == 4) goto get_type;
    if (op <= 1) {
        if constexpr (N == 8) {
            F<std::uint64_t>(out, 0) = F<std::uint64_t>(const_cast<void*>(in), 0);
        } else if constexpr (N == 24) {
            std::uint64_t a = F<std::uint64_t>(const_cast<void*>(in), 0);
            std::uint64_t b = F<std::uint64_t>(const_cast<void*>(in), 8);
            F<std::uint64_t>(out, 0) = a;
            F<std::uint64_t>(out, 8) = b;
            F<std::uint64_t>(out, 0x10) = F<std::uint64_t>(const_cast<void*>(in), 0x10);
        }
        return;
    }
    if (op == 2) return;
    if (op == 3) {
        bool same = sub_140a847f0(F<const void*>(out, 0), GB_GP(const void, TypeInfoVa));
        F<const void*>(out, 0) = same ? in : nullptr;
        return;
    }
get_type:
    {
        BoostFunctionTypeInfo* t = static_cast<BoostFunctionTypeInfo*>(out);
        t->type = GB_GP(const void, TypeInfoVa);
        F<std::uint16_t>(out, 8) = 0;  // const_qualified = volatile_qualified = false
    }
}

// std::map<int, ...> find (lower_bound + key check), node key at +0x20.
// Returns nullptr when absent.
inline char* MapFindInt(char* header, std::int32_t key) {
    char* x = F<char*>(header, 0x8);
    char* y = header;
    while (x != nullptr) {
        if (key <= F<std::int32_t>(x, 0x20)) {
            y = x;
            x = F<char*>(x, 0x10);
        } else {
            x = F<char*>(x, 0x18);
        }
    }
    if (y == header || key < F<std::int32_t>(y, 0x20)) return nullptr;
    return y;
}

// Frees the extra-data vector of a constructed stack packet object (reads
// the fields at destruction time, like the original cleanup).
struct PacketExtraFree {
    PacketBuf* p;
    ~PacketExtraFree() {
        if (p->extra.begin != nullptr)
            sub_140af1ff0(p->extra.begin, static_cast<std::uint64_t>(p->extra.cap - p->extra.begin));
    }
};

inline void PacketBufInitInline(PacketBuf* p) {
    for (int i = 0; i < 6; ++i) p->inline_header[i] = 0;
    p->inline_header[6] = 0;
    p->header = reinterpret_cast<std::uint8_t*>(p);
    p->extra.begin = nullptr;
    p->extra.end = nullptr;
    p->extra.cap = nullptr;
}

// Frees a serialized buffer with begin/cap cached before it was handed out.
struct CachedVecFree {
    std::uint8_t* begin;
    std::uint8_t* cap;
    ~CachedVecFree() {
        if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(cap - begin));
    }
};

// std::function temporary destroyed through its manager (op 3).
struct FnHolder {
    RawStdFunction f;
    ~FnHolder() {
        if (f.manager != nullptr) f.manager(&f, &f, 3);
    }
};

inline void FnDestroy(RawStdFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

// Exception-only cleanup of a callback aggregate through its original
// out-of-line destructor (normal path destroys inline, like the original).
struct AggregateUnwind {
    RawStdFunction* p;
    void (*dtor)(RawStdFunction*);
    bool armed;
    ~AggregateUnwind() {
        if (armed) dtor(p);
    }
};

// std::string local (libstdc++ layout) handled through the original
// out-of-line members; destroyed like basic_string::~basic_string.
struct RawStringLocal {
    gt::enet::RawString s;
    ~RawStringLocal() {
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    }
};

// basic_string::push_back (inline part; growth through _M_mutate).
inline void StrPushBack(gt::enet::RawString* s, char c) {
    std::uint64_t size = s->n;
    std::uint64_t cap = (s->p == s->buf) ? 15 : s->cap;
    if (cap < size + 1) sub_140ad25d0(s, size, 0, nullptr, 1);
    s->p[size] = c;
    s->n = size + 1;
    s->p[size + 1] = 0;
}

inline void FnInit(RawStdFunction* f, void* data0, gt::enet::StdFunctionManager m, void (*inv)()) {
    f->storage[0] = reinterpret_cast<std::uint64_t>(data0);
    f->storage[1] = 0;
    f->manager = m;
    f->invoker = reinterpret_cast<void*>(inv);
}

}  // namespace

// ---- boost::function functor managers (0x1400c3550..0x1400c415b) ----
// 0x1400c3550: manage, type_info 0x140bd0038
void BoostManage_AppInit_lambda_int_bool_1(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bd0038ull, 8>(in, out, op);
}
// 0x1400c35d0: manage, type_info 0x140bd0028
void BoostManage_AppInit_lambda_string_9(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bd0028ull, 8>(in, out, op);
}
// 0x1400c3650: manage, type_info 0x140bd0018
void BoostManage_AppInit_lambda_void_35(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bd0018ull, 8>(in, out, op);
}
// 0x1400c36d0: manage, type_info 0x140bd0008
void BoostManage_AppInit_lambda_void_47(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bd0008ull, 8>(in, out, op);
}
// 0x1400c3750: manage, type_info 0x140bcfff8
void BoostManage_AppInit_lambda_void_48(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcfff8ull, 8>(in, out, op);
}
// 0x1400c37d0: manage, type_info 0x140bcffe8
void BoostManage_AppInit_lambda_void_50(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcffe8ull, 8>(in, out, op);
}
// 0x1400c3850: manage, type_info 0x140bcffd8
void BoostManage_AppInit_lambda_void_51(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcffd8ull, 8>(in, out, op);
}
// 0x1400c38d0: manage, type_info 0x140bcffc8
void BoostManage_AppInit_lambda_uint_int_int_float2_1(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcffc8ull, 8>(in, out, op);
}
// 0x1400c3950: manage, type_info 0x140bcffb8
void BoostManage_AppInit_lambda_WorldObjectData_int_1(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcffb8ull, 8>(in, out, op);
}
// 0x1400c39d0: manage, type_info 0x140bcffa8
void BoostManage_AppInit_lambda_string_11(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcffa8ull, 8>(in, out, op);
}
// 0x1400c3a50: manage, type_info 0x140bcff98
void BoostManage_AppInit_lambda_bcff98(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcff98ull, 8>(in, out, op);
}
// 0x1400c3ad0: manage, type_info 0x140bcff88
void BoostManage_AppInit_lambda_uint_float4_2(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcff88ull, 8>(in, out, op);
}
// 0x1400c3b50: manage, type_info 0x140bcff78
void BoostManage_AppInit_lambda_SmokeRequest_1(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcff78ull, 8>(in, out, op);
}
// 0x1400c3bd0: manage, type_info 0x140bcff68
void BoostManage_AppInit_lambda_int_uint_uint_bool_1(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcff68ull, 8>(in, out, op);
}
// 0x1400c3c50: manage, type_info 0x140bcff58
void BoostManage_AppInit_lambda_int_uint_uint_1(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcff58ull, 8>(in, out, op);
}
// 0x1400c3cd0: manage, type_info 0x140bcff48
void BoostManage_AppInit_lambda_float_float_string_2(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcff48ull, 8>(in, out, op);
}
// 0x1400c3d50: manage, type_info 0x140bcff38
void BoostManage_AppInit_lambda_string_string_2(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcff38ull, 8>(in, out, op);
}
// 0x1400c3dd0: manage, type_info 0x140bcff28
void BoostManage_Bind_App_mf1_int(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcff28ull, 24>(in, out, op);
}
// 0x1400c3e60: manage, type_info 0x140bcff18
void BoostManage_Bind_App_mf1_VariantListPtr(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcff18ull, 24>(in, out, op);
}
// 0x1400c3ef0: manage, type_info 0x140bcff08
void BoostManage_VerifyWorldDropNetwork_lambda_string_2(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcff08ull, 0>(in, out, op);
}
// 0x1400c3f60: manage, type_info 0x140bcfef8
void BoostManage_VerifyNativeTouchInput_lambda_VariantList_1(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcfef8ull, 8>(in, out, op);
}
// 0x1400c3fe0: manage, type_info 0x140bcfee8
void BoostManage_VerifyNativeTouchInput_lambda_VariantList_2(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcfee8ull, 8>(in, out, op);
}
// 0x1400c4060: manage, type_info 0x140bcfed8
void BoostManage_VerifyTouchReleaseIsolation_lambda_VariantList_1(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcfed8ull, 8>(in, out, op);
}
// 0x1400c40e0: manage, type_info 0x140bcfec8
void BoostManage_VerifyMenuButton_lambda_string_1(const void* in, void* out, std::uint32_t op) {
    BoostManageSmall<0x140bcfec8ull, 8>(in, out, op);
}

// ---- lambda invokers (first argument: functor storage, qword 0 = App*) ----

// 0x1400c4160: unless (+0xbaa0 && +0xb6e8), look up map<int,...> +0xed78 at
// key +0xedb8; when present and +0xedbc is set, build a packet from the
// value (sub_14074b160) and send it.  Afterwards arg == 2 -> sub_1402fc130.
void sub_1400c4160(void** fn, std::uint32_t arg) {
    char* app = static_cast<char*>(*fn);
    if (F<std::uint8_t>(app, 0xbaa0) != 0 && F<std::uint64_t>(app, 0xb6e8) != 0) return;
    char* node = MapFindInt(At(app, 0xed78), F<std::int32_t>(app, 0xedb8));
    if (node != nullptr && F<std::uint8_t>(app, 0xedbc) != 0) {
        PacketBuf pkt;
        PacketBufInitInline(&pkt);
        PacketExtraFree guard{&pkt};
        if (sub_14074b160(node + 0x28, arg, &pkt)) sub_140001f90(At(app, 0xdc00), &pkt, 1);
    }
    if (arg == 2) sub_1402fc130(At(*fn, 0xc778));
}

// 0x1400c42f0: same lookup/build/send without the guard and the tail.
void sub_1400c42f0(void** fn, std::uint64_t arg) {
    char* app = static_cast<char*>(*fn);
    char* node = MapFindInt(At(app, 0xed78), F<std::int32_t>(app, 0xedb8));
    if (node != nullptr && F<std::uint8_t>(app, 0xedbc) != 0) {
        PacketBuf pkt;
        PacketBufInitInline(&pkt);
        PacketExtraFree guard{&pkt};
        if (sub_14074b160(node + 0x28, arg, &pkt)) sub_140001f90(At(app, 0xdc00), &pkt, 1);
    }
}

// Send a GENERIC_TEXT (type 2) packet reliably (inlined App helper).
static void SendGenericTextInline(char* app, const void* text) {
    ByteVector v;
    sub_14073e8b0(&v, 2, text);
    CachedVecFree guard{v.begin, v.cap};
    sub_1405bd990(At(app, 0xeb40), F<void*>(app, 0xeb48), &v, 1);
}

// 0x1400c4410: send the string as a text packet when connected (state 6).
void sub_1400c4410(void** fn, const void* text) {
    char* app = static_cast<char*>(*fn);
    if (F<std::uint8_t>(app, 0x10ea6) == 0 || F<std::int32_t>(app, 0xe628) != 6) return;
    SendGenericTextInline(app, text);
}

// 0x1400c44c0: dialog return.  With GT_LOG_DIALOG_RETURN set, log the reply
// as hex and append it to that file when the value is an absolute path; then
// send it as a text packet unless +0xc9f8 is set.
void sub_1400c44c0(void** fn, const void* text) {
    void* t = const_cast<void*>(text);
    if (getenv(GB_GP(const char, 0x140bcefa0)) != nullptr) {  // "GT_LOG_DIALOG_RETURN"
        const unsigned char* p = F<const unsigned char*>(t, 0);
        const unsigned char* e = p + F<std::uint64_t>(t, 8);
        const char* digits = GB_GP(const char, 0x140bcefb5);  // "0123456789abcdef"
        RawStringLocal hex;
        hex.s.p = hex.s.buf;
        hex.s.n = 0;
        hex.s.buf[0] = 0;
        for (; p != e; ++p) {
            unsigned char c = *p;
            StrPushBack(&hex.s, digits[static_cast<unsigned char>(c >> 4)]);
            StrPushBack(&hex.s, digits[c & 0xf]);
        }
        sub_140305160(GB_GP(const char, 0x140bcefc8),  // "w12f dialog_return %zu bytes hex %s"
                      F<std::uint64_t>(t, 8), hex.s.p);
        char* path = getenv(GB_GP(const char, 0x140bcefa0));
        if (path != nullptr && *path == '/') {
            std::FILE* f = std::fopen(path, GB_GP(const char, 0x140bcefec));  // "a"
            if (f != nullptr) {
                sub_1409d2b30(f, GB_GP(const char, 0x140bcefee), hex.s.p);  // "%s\n"
                std::fclose(f);
            }
        }
    }
    char* app = static_cast<char*>(*fn);
    if (F<std::int32_t>(app, 0xc9f8) != 0) return;
    if (F<std::uint8_t>(app, 0x10ea6) == 0 || F<std::int32_t>(app, 0xe628) != 6) return;
    SendGenericTextInline(app, text);
}

// 0x1400c47e0
std::uint64_t sub_1400c47e0(void** fn) {
    return sub_1402d6f70(At(*fn, 0xc038));
}

// 0x1400c47f0: store the value at +0xebe8, then refresh +0xdfa8.
std::uint64_t sub_1400c47f0(void** fn, std::int32_t v) {
    char* app = static_cast<char*>(*fn);
    void* p = F<void*>(app, 0xdfa8);
    F<std::int32_t>(app, 0xebe8) = v;
    return sub_140089660(p);
}

// 0x1400c4810: clear +0xc688; forward the argument to +0xbb38 when the
// override at +0xbdf0/+0xbdf8 is active, or when any entry of the pointer
// vector at +0xbd58 satisfies sub_1402ad6e0 (std::find_if, unrolled by 4).
void sub_1400c4810(void** fn, std::uint32_t arg) {
    char* app = static_cast<char*>(*fn);
    F<std::int32_t>(app, 0xc688) = 0;
    if (!(F<std::uint64_t>(app, 0xbdf0) != 0 && F<std::uint8_t>(app, 0xbdf8) != 0)) {
        void** end = F<void**>(app, 0xbd60);
        void** it = F<void**>(app, 0xbd58);
        for (; it != end; ++it) {
            if (sub_1402ad6e0(*it)) break;
        }
        if (it == end) return;
    }
    sub_1402ac9c0(At(app, 0xbb38), arg);
}

// 0x1400c4940: pick slot (std::array<short,4>::at at +0x32 of +0xc2f8),
// keep it only if it occurs in the 4-byte-stride list at +0x8, store at
// +0xc350 and apply.
void sub_1400c4940(void** fn, std::uint32_t slot) {
    char* app = static_cast<char*>(*fn);
    char* obj = F<char*>(app, 0xc2f8);
    if (obj == nullptr) return;
    if (slot > 3)
        sub_140b99ad0(GB_GP(const char, 0x140bceff8), static_cast<std::uint64_t>(slot),
                      static_cast<std::uint64_t>(4));
    char* end = F<char*>(obj, 0x10);
    char* it = F<char*>(obj, 0x8);
    std::int32_t v = 0;
    if (end != it) {
        std::int16_t s = F<std::int16_t>(obj, 0x32 + 2 * static_cast<std::uintptr_t>(slot));
        for (; it != end; it += 4) {
            if (F<std::int16_t>(it, 0) == s) break;
        }
        if (it != end) v = s;
    }
    void* target = F<void*>(app, 0xc0b0);
    F<std::int32_t>(app, 0xc350) = v;
    sub_140164b00(target, v);
}

// 0x1400c4a40: four std::function temporaries capturing the App.
void sub_1400c4a40(void** fn, std::uint64_t a2, std::uint64_t a3) {
    char* app = static_cast<char*>(*fn);
    FnHolder f0, f1, f2, f3;  // destroyed f3, f2, f1, f0
    FnInit(&f0.f, app, &sub_14008aea0, &sub_14008ae30);
    FnInit(&f1.f, app, &sub_14008adf0, &sub_14008b3a0);
    FnInit(&f2.f, app, &sub_14008adb0, &sub_14008ada0);
    FnInit(&f3.f, app, &sub_14008ad60, &sub_14008b2f0);
    sub_1402dff50(At(app, 0xc4f0), a2, a3, At(app, 0xc038), F<std::int32_t>(app, 0xedb8),
                  &f3.f, &f2.f, &f1.f, &f0.f);
}

// 0x1400c4c50: "Trade force canceled"
void sub_1400c4c50(void** fn) {
    char* app = static_cast<char*>(*fn);
    if (F<std::uint64_t>(app, 0xc590) == 0) return;
    sub_1402dbc20(At(app, 0xc4f0));
    sub_140305160(GB_GP(const char, 0x140bcf02c));
}

// 0x1400c4c90: six-callback aggregate passed to sub_140827740.
void sub_1400c4c90(void** fn, std::uint32_t a2, std::uint32_t a3, std::uint32_t a4, void* a5) {
    char* app = static_cast<char*>(*fn);
    RawStdFunction cb[6];
    FnInit(&cb[0], At(app, 0xec30), &sub_140273f60, &sub_140273ee0);
    FnInit(&cb[1], nullptr, &sub_140273fa0, &sub_14027c2c0);
    FnInit(&cb[2], nullptr, &sub_140273fd0, &sub_14027c330);
    FnInit(&cb[3], nullptr, &sub_140274000, &sub_14027c3c0);
    FnInit(&cb[4], At(app, 0xeb80), &sub_140274040, &sub_140274030);
    FnInit(&cb[5], At(app, 0x2220), &sub_140274080, &sub_140277f70);
    {
        AggregateUnwind unwind{cb, &sub_140b71de4, true};
        sub_140827740(a2, a3, a4, a5, cb);
        unwind.armed = false;
    }
    for (int i = 5; i >= 0; --i) FnDestroy(&cb[i]);
}

// 0x1400c5940: fishing event on the avatar of the player in map +0xed78.
void sub_1400c5940(void** fn, std::int32_t key, std::uint8_t a3, std::int32_t a4, std::int32_t a5) {
    char* app = static_cast<char*>(*fn);
    char* node = MapFindInt(At(app, 0xed78), key);
    if (node == nullptr) return;
    char* anode = MapFindInt(At(app, 0x3d38), F<std::int32_t>(node, 0x48));
    char* avatar = nullptr;
    if (anode == nullptr || F<std::uint64_t>((avatar = F<char*>(anode, 0x28)), 0x12b8) == 0) {
        sub_140305160(GB_GP(const char, 0x140bcf0a8));  // "Fishing event: avatar renderer unavailable"
        return;
    }
    sub_140790f70(avatar);
    RawStdFunction cb[2];
    FnInit(&cb[0], At(app, 0x2220), &sub_1402742b0, &sub_1402742a0);
    FnInit(&cb[1], At(app, 0x2220), &sub_1402742f0, &sub_1402780b0);
    {
        AggregateUnwind unwind{cb, &sub_140b71e8e, true};
        sub_14079c120(F<void*>(avatar, 0x1470), a3, a4, a5, cb);
        sub_1407907d0(avatar);
        F<std::uint8_t>(node, 0x2f2) = F<std::uint8_t>(F<char*>(avatar, 0x1488), 0x74);
        unwind.armed = false;
    }
    FnDestroy(&cb[1]);
    FnDestroy(&cb[0]);
}

// 0x1400c5b60
std::uint64_t sub_1400c5b60(void** fn) {
    return sub_1402db5f0(At(*fn, 0xc4f0));
}

// 0x1400c5b70: build a type-10 TankPacket with +0x14 = arg and send it when
// connected; a sent type-3 packet is counted at +0xe030 (inlined helper).
void sub_1400c5b70(void** fn, std::int32_t arg) {
    char* app = static_cast<char*>(*fn);
    PacketBuf pkt;
    sub_14073e940(&pkt);
    PacketExtraFree pkt_guard{&pkt};
    F<std::uint32_t>(pkt.header, 0xc) = 0;
    pkt.header[0] = 10;
    F<std::int32_t>(pkt.header, 0x14) = arg;
    if (F<std::uint8_t>(app, 0x10ea6) != 0 && F<std::int32_t>(app, 0xe628) == 6) {
        ByteVector v;
        sub_14073e980(&v, &pkt);
        bool ok;
        {
            CachedVecFree guard{v.begin, v.cap};
            ok = sub_1405bd990(At(app, 0xeb40), F<void*>(app, 0xeb48), &v, 1);
        }
        if (ok && pkt.header[0] == 3) F<std::int32_t>(app, 0xe030) += 1;
    }
}

// 0x1400c5cc0
std::uint64_t sub_1400c5cc0(void** fn, std::uint64_t a2) {
    return sub_140184b70(At(*fn, 0x11020), a2);
}

}  // namespace gt::platform

GB_HOOK(0x1400c3550, gt::platform::BoostManage_AppInit_lambda_int_bool_1)
GB_HOOK(0x1400c35d0, gt::platform::BoostManage_AppInit_lambda_string_9)
GB_HOOK(0x1400c3650, gt::platform::BoostManage_AppInit_lambda_void_35)
GB_HOOK(0x1400c36d0, gt::platform::BoostManage_AppInit_lambda_void_47)
GB_HOOK(0x1400c3750, gt::platform::BoostManage_AppInit_lambda_void_48)
GB_HOOK(0x1400c37d0, gt::platform::BoostManage_AppInit_lambda_void_50)
GB_HOOK(0x1400c3850, gt::platform::BoostManage_AppInit_lambda_void_51)
GB_HOOK(0x1400c38d0, gt::platform::BoostManage_AppInit_lambda_uint_int_int_float2_1)
GB_HOOK(0x1400c3950, gt::platform::BoostManage_AppInit_lambda_WorldObjectData_int_1)
GB_HOOK(0x1400c39d0, gt::platform::BoostManage_AppInit_lambda_string_11)
GB_HOOK(0x1400c3a50, gt::platform::BoostManage_AppInit_lambda_bcff98)
GB_HOOK(0x1400c3ad0, gt::platform::BoostManage_AppInit_lambda_uint_float4_2)
GB_HOOK(0x1400c3b50, gt::platform::BoostManage_AppInit_lambda_SmokeRequest_1)
GB_HOOK(0x1400c3bd0, gt::platform::BoostManage_AppInit_lambda_int_uint_uint_bool_1)
GB_HOOK(0x1400c3c50, gt::platform::BoostManage_AppInit_lambda_int_uint_uint_1)
GB_HOOK(0x1400c3cd0, gt::platform::BoostManage_AppInit_lambda_float_float_string_2)
GB_HOOK(0x1400c3d50, gt::platform::BoostManage_AppInit_lambda_string_string_2)
GB_HOOK(0x1400c3dd0, gt::platform::BoostManage_Bind_App_mf1_int)
GB_HOOK(0x1400c3e60, gt::platform::BoostManage_Bind_App_mf1_VariantListPtr)
GB_HOOK(0x1400c3ef0, gt::platform::BoostManage_VerifyWorldDropNetwork_lambda_string_2)
GB_HOOK(0x1400c3f60, gt::platform::BoostManage_VerifyNativeTouchInput_lambda_VariantList_1)
GB_HOOK(0x1400c3fe0, gt::platform::BoostManage_VerifyNativeTouchInput_lambda_VariantList_2)
GB_HOOK(0x1400c4060, gt::platform::BoostManage_VerifyTouchReleaseIsolation_lambda_VariantList_1)
GB_HOOK(0x1400c40e0, gt::platform::BoostManage_VerifyMenuButton_lambda_string_1)
GB_HOOK(0x1400c4160, gt::platform::sub_1400c4160)
GB_HOOK(0x1400c42f0, gt::platform::sub_1400c42f0)
GB_HOOK(0x1400c4410, gt::platform::sub_1400c4410)
GB_HOOK(0x1400c44c0, gt::platform::sub_1400c44c0)
GB_HOOK(0x1400c47e0, gt::platform::sub_1400c47e0)
GB_HOOK(0x1400c47f0, gt::platform::sub_1400c47f0)
GB_HOOK(0x1400c4810, gt::platform::sub_1400c4810)
GB_HOOK(0x1400c4940, gt::platform::sub_1400c4940)
GB_HOOK(0x1400c4a40, gt::platform::sub_1400c4a40)
GB_HOOK(0x1400c4c50, gt::platform::sub_1400c4c50)
GB_HOOK(0x1400c4c90, gt::platform::sub_1400c4c90)
GB_HOOK(0x1400c5940, gt::platform::sub_1400c5940)
GB_HOOK(0x1400c5b60, gt::platform::sub_1400c5b60)
GB_HOOK(0x1400c5b70, gt::platform::sub_1400c5b70)
GB_HOOK(0x1400c5cc0, gt::platform::sub_1400c5cc0)
