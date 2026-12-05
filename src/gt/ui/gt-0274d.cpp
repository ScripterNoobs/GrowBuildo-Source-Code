// Batch gt-0274 (work/batches.json index 273), part D: macOS device identity
// adapter (JNI-shaped std::function environment).
//
//  * 0x1403efca0  builds the JNI-like environment of five std::function objects
//                 (managers from the table at 0x140c43890), obtains the device
//                 id through "native/macos/DeviceIdentityAdapter" /
//                 get_deviceID "()Ljava/lang/String;", forms the key
//                 to_string(hash(id)) + name and erases every matching entry of
//                 the chained hash table at owner[1].
//
// Translated from the objdump listing (out/cache/text.dis).
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace std {
[[noreturn]] void __throw_length_error(const char*) __asm__("sub_140b99a30");
}

#include <string>
#include <utility>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
void sub_140acf8d0(void* str, std::uint64_t n, char c);           // string::_M_construct(n, c)
void sub_1400883a0(void* str, const char* p, std::uint64_t n);    // string::_M_construct(p, p + n)
void sub_140075c40(void* out_str, const char* s, void* alloc);    // std::string(const char*, const allocator&)
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);   // string::_M_append
void sub_140621c60(void* out_str);
void sub_1403f5ba0(void* out_str, std::uint32_t h);
void sub_140622750(void* v);
}

namespace gt::ui {

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

template <class T>
inline T& F(void* base, i64 off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

using Manager = u64 (*)(void* dst, void* src, int op);

struct Fn {
    void* storage[2];
    Manager mgr;
    void* inv;
    ~Fn() {
        if (mgr != nullptr) mgr(this, this, 3);
    }
};
static_assert(sizeof(Fn) == 0x20);

template <class R, class... A>
inline R Invoke(Fn& f, A*... a) {
    if (f.mgr == nullptr) sub_140b99cb0();
    return reinterpret_cast<R (*)(Fn*, A*...)>(f.inv)(&f, a...);
}

struct RawStr {
    alignas(8) unsigned char b[32];
    bool live = false;
    std::string& s() { return *reinterpret_cast<std::string*>(b); }
    void Local() { F<void*>(b, 0) = b + 0x10; }
    ~RawStr() {
        if (live) s().~basic_string();
    }
};

// Bucket hash of the chained table: h = h * 5 + c over the key (stops at NUL).
inline u32 Hash5(const char* k, u64 len) {
    u32 h = 0;
    for (const char* e = k + len; k != e; ++k) {
        u8 c = static_cast<u8>(*k);
        if (c == 0) break;
        h = h * 5 + c;
    }
    return h;
}

// First node of the next non-empty bucket after the bucket of key (k, len).
inline char* NextBucketNode(char* m, const char* k, u64 len) {
    u32 h = Hash5(k, len);
    char** b = F<char**>(m, 8);
    u64 nb = static_cast<u64>(F<char**>(m, 0x10) - b);
    for (u64 d = static_cast<u64>(h) % nb + 1; d < nb; ++d)
        if (b[d] != nullptr) return b[d];
    return nullptr;
}

}  // namespace

// 0x1403efca0: erase the device-identity entries of owner[1] for name *a2.
void DeviceIdentityErase(void** owner, const std::string* a2) {
    const Manager* T = GB_GP(const Manager, 0x140c43890);
    RawStr s30;
    if (F<u8>(owner[0], 0x113f8) != 0) {
        s30.Local();
        sub_140acf8d0(s30.b, 0x20, '0');
    } else {
        sub_140621c60(s30.b);
    }
    s30.live = true;
    struct Env {
        Fn f[5];
    } env{{
        {{nullptr, nullptr}, T[0], GB_GP(char, 0x1403e79e0)},  // FindClass
        {{nullptr, nullptr}, T[1], GB_GP(char, 0x1403e79a0)},  // GetStaticMethodID
        {{nullptr, nullptr}, T[2], GB_GP(char, 0x1403e7960)},  // CallStaticObjectMethod
        {{s30.b, nullptr}, T[3], GB_GP(char, 0x1403e78e0)},    // GetStringUTFChars
        {{nullptr, nullptr}, T[4], GB_GP(char, 0x1403e7cd0)},  // ReleaseStringUTFChars
    }};
    char* m = static_cast<char*>(owner[1]);
    Fn fd0{{&env, nullptr}, T[5], GB_GP(char, 0x1403e7860)};
    const char* cls_path = GB_GP(const char, 0x140c42178);  // "native/macos/DeviceIdentityAdapter"
    Fn ff8{{nullptr, nullptr}, T[6], GB_GP(char, 0x1403e7ce0)};
    Fn f118{{nullptr, nullptr}, T[7], GB_GP(char, 0x1403e85b0)};

    RawStr s50;
    s50.Local();
    sub_1400883a0(s50.b, a2->data(), a2->size());
    s50.live = true;

    void* envp = nullptr;
    void** pp = &envp;
    u32 version = 0x10004;
    Invoke<void>(fd0, &pp, &version);
    RawStr s70;
    if (envp != nullptr) {
        Invoke<void>(ff8);
        Fn* e = static_cast<Fn*>(envp);
        const char* path = cls_path;
        void* cls = Invoke<void*>(e[0], &path);
        const char* name = GB_GP(const char, 0x140c421ca);  // "get_deviceID"
        const char* sig = GB_GP(const char, 0x140c421d7);   // "()Ljava/lang/String;"
        void* c1 = cls;
        void* mid = Invoke<void*>(e[1], &c1, &name, &sig);
        void* c2 = cls;
        void* m2 = mid;
        void* jstr = Invoke<void*>(e[2], &c2, &m2);
        void* zero = nullptr;
        void* j1 = jstr;
        const char* chars = Invoke<const char*>(e[3], &j1, &zero);
        {
            RawStr sb;
            char alloc;
            sub_140075c40(sb.b, chars, &alloc);
            sb.live = true;
            void* j2 = jstr;
            const char* c3 = chars;
            Invoke<void>(e[4], &j2, &c3);
            s70.Local();
            sub_1400883a0(s70.b, sb.s().data(), sb.s().size());
            s70.live = true;
        }
    } else {
        const char* msg = GB_GP(const char, 0x140c421a0);  // "Env is null, something is terrible wrong"
        Invoke<void>(f118, &msg);
        char alloc;
        sub_140075c40(s70.b, GB_GP(const char, 0x140c421c9), &alloc);  // ""
        s70.live = true;
    }
    u32 h = 0;
    const char* p = s70.s().data();
    if (p != nullptr) {
        h = 0x55555555u;
        for (; *p != 0; ++p) h = ((h << 5) | (h >> 27)) + static_cast<u8>(*p);
    }
    RawStr s90;
    sub_1403f5ba0(s90.b, h);
    s90.live = true;
    if (0x7ffffffffffffffeull - s90.s().size() < s50.s().size())
        sub_140b99a30(GB_GP(const char, 0x140c41a5e));  // "basic_string::append"
    std::string& joined = *static_cast<std::string*>(sub_140ad2390(s90.b, s50.s().data(), s50.s().size()));
    std::string key(std::move(joined));

    char** bb = F<char**>(m, 8);
    char** be = F<char**>(m, 0x10);
    char* node = nullptr;
    for (char** it = bb; it != be; ++it) {
        if (*it != nullptr) {
            node = *it;
            break;
        }
    }
    const char* kd = key.data();
    u64 kl = key.size();
    while (node != nullptr) {
        const char* nk = F<const char*>(node, 8);
        u64 nl = F<u64>(node, 0x10);
        u64 n = nl <= kl ? nl : kl;
        bool eq = (n == 0 || std::memcmp(nk, kd, n) == 0) && nl == kl;
        char* next;
        if (eq) {
            void* v = F<void*>(node, 0x28);
            if (v != nullptr) {
                sub_140622750(v);
                sub_140af1ff0(v, 0x48);
            }
            next = F<char*>(node, 0);
            const char* k = F<const char*>(node, 8);
            u64 l = F<u64>(node, 0x10);
            if (next == nullptr) next = NextBucketNode(m, k, l);
            u32 hh = Hash5(k, l);
            char** b = F<char**>(m, 8);
            u64 nb = static_cast<u64>(F<char**>(m, 0x10) - b);
            char** prev = &b[static_cast<u64>(hh) % nb];
            for (char* a = *prev; a != nullptr; a = *prev) {
                if (a == node) {
                    *prev = F<char*>(node, 0);
                    char* sp = F<char*>(node, 8);
                    if (sp != node + 0x18) sub_140af1ff0(sp, F<u64>(node, 0x18) + 1);
                    sub_140af1ff0(node, 0x30);
                    F<u64>(m, 0x20) -= 1;
                    break;
                }
                prev = reinterpret_cast<char**>(a);
            }
        } else {
            next = F<char*>(node, 0);
            if (next == nullptr) next = NextBucketNode(m, F<const char*>(node, 8), F<u64>(node, 0x10));
        }
        node = next;
    }
}

}  // namespace gt::ui

GB_HOOK(0x1403efca0, gt::ui::DeviceIdentityErase)
