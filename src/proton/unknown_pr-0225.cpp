// Batch pr-0225 (index 224): proton-sdk-engine function 0x14030a0b0
// ("platform / startup / filesystem (weak)").
//
//   0x14030a0b0  Returns (hidden result pointer) the directory of the running
//                executable as a UTF-8 std::string with '/' separators and a
//                trailing '/': std::vector<wchar_t> buffer of 1024 grown by
//                doubling while GetModuleFileNameW truncates (stops once the
//                byte size exceeds 0xfffe), std::wstring of the result,
//                find_last_of(L"/\\"), substr(0, pos+1), WideToUTF8
//                (0x140309d40), '\\' -> '/', push_back('/') if missing.
//                Probably Proton's Windows GetBaseAppPath(); no RTTI/string
//                proof of the name.
//
// Translated from the disassembly (rebuild-asm chunks/140308f3b.asm line
// 1146); Hex-Rays had 15 warnings.  std::vector / std::wstring internals are
// written out exactly as the inlined original manipulates them; out-of-line
// members are the original libstdc++ instances.  Landing pads (dispose utf8
// string, dispose substring, dispose wstring, free the vector, resume) are
// reproduced with armed RAII guards in the same order.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;

namespace proton {
namespace {
// layout: std::__cxx11::basic_string<wchar_t> (GCC 16 ABI)
struct CxxWString0225 {
    wchar_t* ptr;            // +0x00
    std::uint64_t length;    // +0x08
    union {
        wchar_t buf[8];      // +0x10 (local buffer, 7 chars + NUL)
        std::uint64_t capacity;
    };
};
static_assert(offsetof(CxxWString0225, length) == 0x08);
static_assert(offsetof(CxxWString0225, buf) == 0x10);
static_assert(sizeof(CxxWString0225) == 0x20);
}  // namespace
}  // namespace proton

// Runtime / import functions under asm labels so GCC does not treat them as
// builtins (the original really calls wcslen on the literal).
extern "C" void* gb0225_memset(void* d, int c, std::size_t n) __asm__("memset");
extern "C" void* gb0225_memcpy(void* d, const void* s, std::size_t n) __asm__("memcpy");
extern "C" std::size_t gb0225_wcslen(const wchar_t* s) __asm__("wcslen");
extern "C" __declspec(dllimport) unsigned long GetModuleFileNameW(void* module, wchar_t* name,
                                                                  unsigned long size);

extern "C" void* sub_140af2030(std::uint64_t size);                    // operator new(size_t)
extern "C" void sub_140af1ff0(void* p, std::uint64_t size);           // operator delete(void*, size_t)
extern "C" [[noreturn]] void sub_140b71110();                          // throws logic_error("basic_string: construction from null is not valid")
extern "C" [[noreturn]] void sub_140b99a30(const char* what);         // std::__throw_length_error
extern "C" wchar_t* sub_140ad68f0(void* ws, std::uint64_t* cap, std::uint64_t old_cap);  // wstring::_M_create
extern "C" std::uint64_t sub_140a3b3f0(const void* ws, const wchar_t* s, std::uint64_t pos,
                                       std::uint64_t n);               // wstring::find_last_of
extern "C" void sub_140309ff0(void* ws, const wchar_t* beg, const wchar_t* end,
                              int tag);                                // wstring::_M_construct<const wchar_t*>
extern "C" CxxString* sub_140309d40(CxxString* out, const void* ws);   // WideToUTF8
extern "C" void sub_140ad2730(CxxString* s, char c);                   // string::push_back
extern "C" void sub_140acf650(CxxString* s);                           // string::_M_dispose
extern "C" void sub_140ad3860(void* ws);                               // wstring::_M_dispose

namespace proton {
namespace {

struct StrGuard0225 {
    CxxString* s;
    bool armed;
    ~StrGuard0225() { if (armed) sub_140acf650(s); }
};
struct WStrGuard0225 {
    CxxWString0225* s;
    bool armed;
    ~WStrGuard0225() { if (armed) sub_140ad3860(s); }
};
struct VecGuard0225 {
    wchar_t** beg;
    wchar_t** cap;
    bool armed;
    ~VecGuard0225() {
        if (armed && *beg != nullptr)
            sub_140af1ff0(*beg, static_cast<std::uint64_t>(reinterpret_cast<char*>(*cap) -
                                                           reinterpret_cast<char*>(*beg)));
    }
};

inline void SetEmpty0225(CxxString* r) {
    r->buf[0] = 0;
    r->ptr = r->buf;
    r->length = 0;
}

}  // namespace

CxxString* GetBaseAppPath(CxxString* result) {
    std::uint64_t count = 0x400;          // rsi: element count
    std::int64_t bytes = 0x800;           // rbx: byte size
    wchar_t* beg = static_cast<wchar_t*>(sub_140af2030(0x800));
    beg[0] = 0;
    gb0225_memset(beg + 1, 0, 0x7fe);
    wchar_t* end = reinterpret_cast<wchar_t*>(reinterpret_cast<char*>(beg) + 0x800);
    wchar_t* cap = end;
    VecGuard0225 vg{&beg, &cap, true};

    unsigned long got;
    for (;;) {
        got = GetModuleFileNameW(nullptr, beg, static_cast<unsigned long>(count));
        if (got == 0)
            break;
        if (static_cast<std::uint64_t>(got) < count)
            goto found;
        if (bytes > 0xfffe)
            break;
        // vector::resize(bytes) (new size = old byte size)
        if (count < static_cast<std::uint64_t>(bytes)) {
            std::uint64_t add = static_cast<std::uint64_t>(bytes) - count;
            if (static_cast<std::uint64_t>(cap - end) >= add) {
                end[0] = 0;
                wchar_t* p = end + 1;
                std::uint64_t rest = add - 1;
                if (rest != 0) {
                    end = p + rest;
                    gb0225_memset(p, 0, rest * 2);
                } else {
                    end = p;
                }
            } else {
                if (0x3fffffffffffffffULL - count < add)
                    sub_140b99a30(GB_GP(const char, 0x140c20436));  // "vector::_M_default_append"
                std::uint64_t grow = (count >= add) ? count : add;
                std::uint64_t new_bytes = (count + grow) * 2;
                char* nb = static_cast<char*>(sub_140af2030(new_bytes));
                wchar_t* tail = reinterpret_cast<wchar_t*>(nb + bytes);
                tail[0] = 0;
                std::uint64_t rest = add - 1;
                if (rest != 0)
                    gb0225_memset(tail + 1, 0, rest + rest);
                end = reinterpret_cast<wchar_t*>(nb + bytes + bytes);
                gb0225_memcpy(nb, beg, static_cast<std::uint64_t>(bytes));
                wchar_t* old = beg;
                std::uint64_t old_size = static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) -
                                                                    reinterpret_cast<char*>(old));
                beg = reinterpret_cast<wchar_t*>(nb);
                sub_140af1ff0(old, old_size);
                cap = reinterpret_cast<wchar_t*>(nb + new_bytes);
            }
        } else if (static_cast<std::uint64_t>(bytes) < count) {
            end = beg + bytes;
        }
        bytes = reinterpret_cast<char*>(end) - reinterpret_cast<char*>(beg);
        count = static_cast<std::uint64_t>(bytes >> 1);
    }

    SetEmpty0225(result);
    vg.armed = false;
    if (beg == nullptr)
        return result;
    sub_140af1ff0(beg, static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) -
                                                  reinterpret_cast<char*>(beg)));
    return result;

found: {
    CxxWString0225 ws;
    ws.ptr = ws.buf;
    if (beg == nullptr)
        sub_140b71110();
    WStrGuard0225 wg{&ws, true};
    std::uint64_t n = got;
    std::uint64_t nbytes = n * 2;
    std::uint64_t len;
    wchar_t* dst;
    if (n > 7) {
        std::uint64_t c = n;
        ws.ptr = sub_140ad68f0(&ws, &c, 0);
        ws.capacity = c;
        gb0225_memcpy(ws.ptr, beg, nbytes);
        len = c;
        dst = ws.ptr;
        nbytes = c * 2;
    } else if (nbytes == 2) {
        ws.buf[0] = beg[0];
        len = 1;
        dst = ws.buf;
    } else {
        gb0225_memcpy(ws.buf, beg, nbytes);
        len = n;
        dst = ws.ptr;
        nbytes = n * 2;
    }
    *reinterpret_cast<wchar_t*>(reinterpret_cast<char*>(dst) + nbytes) = 0;
    ws.length = len;

    const wchar_t* seps = GB_GP(const wchar_t, 0x140c20430);  // L"/\\"
    std::uint64_t seps_len = gb0225_wcslen(seps);
    std::uint64_t pos = sub_140a3b3f0(&ws, seps, ~0ULL, seps_len);
    if (pos == ~0ULL) {
        SetEmpty0225(result);
    } else {
        std::uint64_t k = pos + 1;
        if (k > ws.length)
            k = ws.length;
        CxxWString0225 sub;
        sub.ptr = sub.buf;
        WStrGuard0225 sg{&sub, true};
        sub_140309ff0(&sub, ws.ptr, ws.ptr + k, 0);
        CxxString utf8;
        sub_140309d40(&utf8, &sub);
        StrGuard0225 ug{&utf8, true};
        for (char* p = utf8.ptr; p != utf8.ptr + utf8.length; ++p) {
            if (*p == '\\')
                *p = '/';
        }
        if (utf8.length != 0 && utf8.ptr[utf8.length - 1] != '/')
            sub_140ad2730(&utf8, '/');
        // move-construct *result from utf8
        result->ptr = result->buf;
        if (utf8.ptr != utf8.buf) {
            result->ptr = utf8.ptr;
            result->capacity = utf8.capacity;
        } else {
            gb0225_memcpy(result->buf, utf8.buf, utf8.length + 1);
        }
        result->length = utf8.length;
        utf8.ptr = utf8.buf;
        utf8.buf[0] = 0;
        utf8.length = 0;
        ug.armed = false;
        sub_140acf650(&utf8);
        sg.armed = false;
        if (sub.ptr != sub.buf)
            sub_140af1ff0(sub.ptr, (sub.capacity + 1) * 2);
    }
    wg.armed = false;
    if (ws.ptr != ws.buf)
        sub_140af1ff0(ws.ptr, (ws.capacity + 1) * 2);
    vg.armed = false;
    sub_140af1ff0(beg, static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) -
                                                  reinterpret_cast<char*>(beg)));
    return result;
}
}

}  // namespace proton

GB_HOOK(0x14030a0b0, proton::GetBaseAppPath)
