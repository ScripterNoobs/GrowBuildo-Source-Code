// batch pr-0370 (index 369) - Proton SDK Network/NetHTTP.cpp (cb6a6d9ea5).
//
//   0x1405daa10  NetHTTP::FinishDownload()   (OnError, NetSocket::Kill and the
//                                             vector assign/insert/push_back inlined)
//   0x1405db880  NetHTTP::~NetHTTP()         (complete dtor, member dtors inlined)
//   0x1405dbac0  NetHTTP::~NetHTTP()         (deleting dtor, size 0x200)
//   0x1405dbaf0  static GetHeaderValue(header, name)  (TrimLeft/TrimRight inlined)
//
// Hex-Rays dropped memmove/memcpy arguments in FinishDownload and rendered the
// substr/erase out_of_range throws of GetHeaderValue as JUMPOUT; translated from
// the assembly.  GetHeaderValue manipulates its std::string temporaries through
// the original out-of-line members exactly as the inlined original does; the
// StrTemp destructors reproduce the landing pads that dispose of them.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_369_types.hpp"

extern "C" {
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");    // memcpy (CRT thunk)
void* sub_1409e1478(void* d, const void* s, std::uint64_t n) __asm__("memmove");   // memmove (CRT thunk)
int gb_fclose(void* f) __asm__("fclose");                                          // fclose (CRT thunk)
void* sub_140af2030(std::uint64_t n);                       // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t n);               // operator delete(void*, size_t)
void sub_1400883a0(void* str, const char* s, std::uint64_t n);  // string::_M_construct<true>
std::uint8_t sub_14030ba30(proton::CxxString* fileName, int bAddSavePath);  // RemoveFile(string, bool)
void sub_14016d9a0(gt::RawVector<std::uint8_t>* v, int value);   // vector<uint8>::_M_realloc_append (.isra)
void sub_1405d9890(gt::RawVector<std::uint8_t>* v, std::uint8_t* pos, const char* first,
                   const char* last);                       // vector<uint8>::_M_range_insert
void sub_1405db880(proton::NetHTTP* self);                  // NetHTTP::~NetHTTP

std::uint64_t sub_140a3ad40(const proton::CxxString* s, int c, std::uint64_t pos);  // string::find(char, pos)
std::uint64_t sub_140a3a950(const proton::CxxString* s, const char* set, std::uint64_t pos,
                            std::uint64_t n);                       // string::find_last_not_of
std::uint64_t sub_140a3aa60(const proton::CxxString* s, const char* set, std::uint64_t pos,
                            std::uint64_t n);                       // string::find_first_not_of
char* sub_140ad2550(proton::CxxString* s, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140ad2300(proton::CxxString* s, std::uint64_t pos, std::uint64_t n);          // string::_M_erase
void sub_140075c40(proton::CxxString* s, const char* cstr, const void* alloc);  // string(const char*, const alloc&)
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);              // std::__throw_out_of_range_fmt

__declspec(dllimport) int __stdcall closesocket(std::uint64_t s);
__declspec(dllimport) int tolower(int c);
}

namespace proton {

namespace {
inline void FreeString(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}
}  // namespace

// 0x1405daa10
void NetHTTP_FinishDownload(NetHTTP* self) {
    std::uint64_t hdrLen = self->m_downloadHeader.length;
    if (hdrLen == 0) {
        // OnError(ERROR_CANT_RESOLVE_URL): m_error = 1, m_state = STATE_ABORT, m_netSocket.Kill()
        NetSocket* s = &self->m_netSocket;
        s->m_bWasDisconnected = 0;
        self->m_state = 4;
        self->m_error = 1;
        if (s->m_socket != -1) {
            closesocket(static_cast<std::uint64_t>(static_cast<std::int64_t>(s->m_socket)));
            s->m_socket = -1;
        }
        if (s->m_readBuffer.begin != s->m_readBuffer.end) s->m_readBuffer.end = s->m_readBuffer.begin;
        if (s->m_writeBuffer.begin != s->m_writeBuffer.end) s->m_writeBuffer.end = s->m_writeBuffer.begin;
        return;
    }

    gt::RawVector<std::uint8_t>* dd = &self->m_downloadData;

    if (self->m_bStreamMode != 0) {
        // m_downloadData.assign(m_streamBody.begin(), m_streamBody.end())
        std::uint8_t* b = dd->begin;                                   // r11
        std::uint8_t* eos = dd->end_of_storage;                        // r10
        std::uint64_t n = self->m_streamBody.length;                   // r9
        const std::uint8_t* src = reinterpret_cast<const std::uint8_t*>(self->m_streamBody.ptr);
        if (static_cast<std::uint64_t>(eos - b) < n) {
            std::uint8_t* nb = static_cast<std::uint8_t*>(sub_140af2030(n));
            sub_1409e1470(nb, src, n);
            if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(eos - b));
            dd->begin = nb;
            dd->end = nb + n;
            dd->end_of_storage = nb + n;
            sub_14016d9a0(dd, 0);  // push_back(0) on a full vector
            self->m_state = 2;
            return;
        }
        std::uint8_t* e = dd->end;
        std::int64_t sz = e - b;
        std::uint8_t* nf;
        if (static_cast<std::uint64_t>(sz) >= n) {
            if (n > 1) {
                nf = static_cast<std::uint8_t*>(sub_1409e1478(b, src, n)) + n;
            } else {
                nf = b;
                if (n == 1) {
                    *b = *src;
                    nf = b + 1;
                }
            }
            if (nf != dd->end) dd->end = nf;
        } else {
            if (sz > 1) {
                sub_1409e1478(b, src, static_cast<std::uint64_t>(sz));
                e = dd->end;
            } else if (sz == 1) {
                *b = *src;
                e = dd->end;
            }
            std::int64_t rest = static_cast<std::int64_t>(n) - sz;
            if (rest > 0)
                e = static_cast<std::uint8_t*>(sub_1409e1470(e, src + sz, static_cast<std::uint64_t>(rest))) + rest;
            dd->end = e;
            nf = e;
        }
        // m_downloadData.push_back(0)
        if (dd->end_of_storage != nf) {
            *nf = 0;
            dd->end++;
        } else {
            sub_14016d9a0(dd, 0);
        }
        self->m_state = 2;
        return;
    }

    if (self->m_pFile != nullptr) {
        gb_fclose(self->m_pFile);
        self->m_pFile = nullptr;
        self->m_state = 2;
        return;
    }

    gt::RawVector<char>* s = &self->m_netSocket.m_readBuffer;
    if (self->m_expectedFileBytes != 0) {
        sub_1405d9890(dd, dd->begin, s->begin + hdrLen, s->end);
    } else {
        std::int32_t sig = self->m_endOfDataSignal;
        if (sig == 1) {  // END_OF_DATA_SIGNAL_HTTP
            sub_1405d9890(dd, dd->begin, s->begin + hdrLen, s->end);
        } else if (sig == 0) {  // END_OF_DATA_SIGNAL_RTSOFT_MARKER
            char* se = s->end;
            char* sb = s->begin;
            int downloadSize = static_cast<int>(static_cast<std::uint32_t>(se - sb) -
                                                static_cast<std::uint32_t>(hdrLen));
            if (downloadSize > 16)  // >= strlen(C_END_DOWNLOAD_MARKER_STRING) (17)
                sub_1405d9890(dd, dd->begin, sb + hdrLen, se - 17);
        }
    }
    // m_downloadData.push_back(0)
    std::uint8_t* e = dd->end;
    if (e != dd->end_of_storage) {
        *e = 0;
        dd->end++;
    } else {
        sub_14016d9a0(dd, 0);
    }
    self->m_state = 2;
}

// 0x1405db880
void NetHTTP_Destructor(NetHTTP* self) noexcept {
    self->vtable = GB_GP(const void, 0x140c8e6b0);
    if (self->m_pFile != nullptr) {
        gb_fclose(self->m_pFile);
        CxxString tmp;
        tmp.ptr = tmp.buf;
        sub_1400883a0(&tmp, self->m_fileName.ptr, self->m_fileName.length);
        sub_14030ba30(&tmp, 1);
        FreeString(&tmp);
        self->m_pFile = nullptr;
    }
    FreeString(&self->m_chunkLine);
    FreeString(&self->m_streamBody);
    FreeString(&self->m_postHeaderOverride);
    FreeString(&self->m_contentType);
    FreeString(&self->m_fileName);
    FreeString(&self->m_postData);
    FreeString(&self->m_downloadHeader);
    std::uint8_t* d = self->m_downloadData.begin;
    if (d != nullptr)
        sub_140af1ff0(d, static_cast<std::uint64_t>(self->m_downloadData.end_of_storage - d));
    // ~NetSocket() -> Kill() (dead stores dropped)
    NetSocket* s = &self->m_netSocket;
    std::int32_t sock = s->m_socket;
    s->m_bWasDisconnected = 0;
    s->vtable = GB_GP(const void, 0x140c8e690);
    if (sock != -1) closesocket(static_cast<std::uint64_t>(static_cast<std::int64_t>(sock)));
    char* w = s->m_writeBuffer.begin;
    if (w != nullptr)
        sub_140af1ff0(w, static_cast<std::uint64_t>(s->m_writeBuffer.end_of_storage - w));
    char* r = s->m_readBuffer.begin;
    if (r != nullptr)
        sub_140af1ff0(r, static_cast<std::uint64_t>(s->m_readBuffer.end_of_storage - r));
    FreeString(&self->m_replyHeader);
    FreeString(&self->m_query);
    FreeString(&self->m_serverName);
}

// 0x1405dbac0
void NetHTTP_DeletingDestructor(NetHTTP* self) {
    sub_1405db880(self);
    sub_140af1ff0(self, 0x200);
}

namespace {

// std::string temporaries of GetHeaderValue: the destructor plays the part of
// the original landing pads (_M_dispose of every live temporary).
struct StrTemp {
    CxxString s;
    StrTemp() { s.ptr = s.buf; }
    ~StrTemp() { FreeString(&s); }
};

// basic_string(first, n) as inlined for substr(): _M_create for > 15 chars.
inline void ConstructRange(CxxString* out, const char* src, std::uint64_t n) {
    out->ptr = out->buf;
    std::uint64_t cap = n;
    if (n > 0xf) {
        out->ptr = sub_140ad2550(out, &cap, 0);
        out->capacity = cap;
        sub_1409e1470(out->ptr, src, n);
        n = cap;
    } else if (n == 1) {
        out->buf[0] = *src;
    } else if (n != 0) {
        sub_1409e1470(out->buf, src, n);
    }
    out->ptr[n] = 0;
    out->length = n;
}

}  // namespace

// 0x1405dbaf0  static string GetHeaderValue(const string &header, const string &name)
CxxString* NetHTTP_GetHeaderValue(CxxString* result, const CxxString* header, const CxxString* name) {
    char alloc_tag;  // std::allocator<char> argument of string(const char*, const alloc&)
    if (header->length != 0) {
        std::uint64_t pos = 0;
        for (;;) {
            std::uint64_t end = sub_140a3ad40(header, '\n', pos);
            std::uint64_t hlen = header->length;
            if (end == ~0ull) end = hlen;
            std::uint64_t cnt = end - pos;
            if (hlen < pos)  // "%s: __pos (which is %zu) > this->size() (which is %zu)", "basic_string::substr"
                sub_140b99ad0(GB_GP(const char, 0x140c8dd48), GB_GP(const char, 0x140c8dd33), pos, hlen);
            StrTemp line;  // header.substr(pos, end - pos)
            std::uint64_t n = hlen - pos;
            if (n > cnt) n = cnt;
            ConstructRange(&line.s, header->ptr + pos, n);

            std::uint64_t colon = sub_140a3ad40(&line.s, ':', 0);
            if (colon != ~0ull && colon == name->length) {
                bool bMatch = true;
                if (colon != 0) {
                    const char* np = name->ptr;
                    std::uint64_t i = 0;
                    int a, b;
                    for (;;) {
                        a = tolower(static_cast<unsigned char>(line.s.ptr[i]));
                        b = tolower(static_cast<unsigned char>(np[i]));
                        ++i;
                        if (i >= colon) break;
                        if (a != b) break;
                    }
                    bMatch = a == b;
                }
                if (bMatch) {
                    // TrimLeft(TrimRight(line.substr(colon + 1), " \t\r"), " \t")
                    StrTemp tLeft;   // " \t"
                    tLeft.s.buf[0] = ' ';
                    tLeft.s.buf[1] = '\t';
                    tLeft.s.buf[2] = 0;
                    tLeft.s.length = 2;
                    StrTemp tRight;  // " \t\r"
                    tRight.s.buf[0] = ' ';
                    tRight.s.buf[1] = '\t';
                    tRight.s.buf[2] = '\r';
                    tRight.s.buf[3] = 0;
                    tRight.s.length = 3;
                    std::uint64_t sub = colon + 1;
                    std::uint64_t llen = line.s.length;
                    if (llen < sub)
                        sub_140b99ad0(GB_GP(const char, 0x140c8dd48), GB_GP(const char, 0x140c8dd33), sub, llen);
                    StrTemp rest;
                    ConstructRange(&rest.s, line.s.ptr + sub, llen - sub);

                    StrTemp r;  // TrimRight result
                    StrTemp d;  // working copy
                    // TrimRight(rest, " \t\r")
                    sub_1400883a0(&d.s, rest.s.ptr, rest.s.length);
                    if (sub_140a3a950(&d.s, tRight.s.ptr, ~0ull, tRight.s.length) == ~0ull) {
                        sub_140075c40(&r.s, GB_GP(const char, 0x140c8d724), &alloc_tag);  // ""
                    } else {
                        std::uint64_t i = sub_140a3a950(&d.s, tRight.s.ptr, ~0ull, tRight.s.length);
                        std::uint64_t p = i + 1;
                        if (d.s.length < p)  // "basic_string::erase"
                            sub_140b99ad0(GB_GP(const char, 0x140c8dd48), GB_GP(const char, 0x140c8dd7f), p,
                                          d.s.length);
                        d.s.ptr[i + 1] = 0;
                        d.s.length = p;
                        sub_1400883a0(&r.s, d.s.ptr, p);
                    }
                    FreeString(&d.s);
                    d.s.ptr = d.s.buf;

                    // TrimLeft(r, " \t")
                    sub_1400883a0(&d.s, r.s.ptr, r.s.length);
                    std::uint64_t q = sub_140a3aa60(&r.s, tLeft.s.ptr, 0, tLeft.s.length);
                    std::uint64_t keep;
                    if (q == ~0ull) {
                        d.s.ptr[0] = 0;
                        d.s.length = 0;
                        keep = 0;
                    } else {
                        keep = d.s.length;
                        if (q != 0) {
                            sub_140ad2300(&d.s, 0, q <= keep ? q : keep);
                            keep = d.s.length;
                        }
                    }
                    result->ptr = result->buf;
                    sub_1400883a0(result, d.s.ptr, keep);
                    return result;
                }
            }
            pos = end + 1;
            if (pos >= header->length) break;
        }
    }
    sub_140075c40(result, GB_GP(const char, 0x140c8d724), &alloc_tag);  // ""
    return result;
}

}  // namespace proton

GB_HOOK(0x1405daa10, proton::NetHTTP_FinishDownload)
GB_HOOK(0x1405db880, proton::NetHTTP_Destructor)
GB_HOOK(0x1405dbac0, proton::NetHTTP_DeletingDestructor)
GB_HOOK(0x1405dbaf0, proton::NetHTTP_GetHeaderValue)
