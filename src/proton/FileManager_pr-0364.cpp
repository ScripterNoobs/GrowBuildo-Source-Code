// Batch pr-0364 (index 363), Proton SDK: shared/FileSystem/FileManager.cpp part
// (FileManager destructors, FileManager::Get, FileInstance constructor).
//
// FileManager layout: +0x00 vptr, +0x08 std::list<FileSystem*> m_fileSystems
//   (header next +0x08, prev +0x10, size +0x18); sizeof == 0x20.
// FileInstance layout: +0x00 uint8* m_pData, +0x08 int m_size.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_363_types.hpp"

struct _iobuf;

extern "C" {
void* memcpy(void* dst, const void* src, std::size_t n);
_iobuf* fopen(const char* name, const char* mode);
int fseek(_iobuf* fp, long off, int origin);
long ftell(_iobuf* fp);
std::size_t fread(void* dst, std::size_t size, std::size_t count, _iobuf* fp);
int fclose(_iobuf* fp);
int strncmp(const char* a, const char* b, std::size_t n);

void sub_140ae6750(void* node);                                     // _List_node_base::_M_unhook
char* sub_140ad2550(void* self, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void* sub_140ad2390(void* self, const char* s, std::uint64_t n);        // string::_M_append
void sub_140ad3540(void* self, void* other);                         // string::operator=(string&&)
void sub_140acf650(void* self);                                      // string::_M_dispose
[[noreturn]] void sub_140b99a30(const char* what);                   // std::__throw_length_error
void* sub_14030a6a0(void* result);                                  // GetBaseAppPath() -> string
int sub_140b369f0(void* strm, const char* version, int stream_size); // inflateInit_
int sub_140b33d40(void* strm, int flush);                           // inflate
int sub_140b36760(void* strm);                                      // inflateEnd
std::uint8_t* sub_1405cee10(void* self, void* fileName, std::int32_t* pSizeOut,
                            bool bAddBasePath, bool bAutoDecompress);  // FileManager::Get
}

namespace proton {

using b363::At;
using b363::RawString;

namespace {

inline void StrDispose(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

struct StrGuard {
    RawString* s;
    bool active;
    ~StrGuard() {
        if (active) sub_140acf650(s);
    }
};

// inlined basic_string(const char* p, size_type n) as compiled (copies n+1 bytes)
inline void StrConstruct(RawString* d, const char* src, std::uint64_t len) {
    std::uint64_t n = len;
    d->ptr = d->buf;
    char* dst = d->buf;
    if (len > 0xf) {
        dst = sub_140ad2550(d, &n, 0);
        d->ptr = dst;
        d->cap = n;
    }
    if (n == 0) {
        *dst = *src;
    } else if (n + 1 != 0) {
        memcpy(dst, src, n + 1);
    }
    d->size = n;
}

// FileManager list<FileSystem*> teardown shared by both destructors
inline void FileManagerClearList(void* self) {
    At<void*>(self, 0) = b363::VtblFromRefptr(0x140d07e00);
    void* header = static_cast<std::uint8_t*>(self) + 8;
    for (;;) {
        void* node = At<void*>(self, 8);
        if (node == header) break;
        void* fs = At<void*>(node, 0x10);
        At<std::uint64_t>(self, 0x18) -= 1;
        sub_140ae6750(node);
        sub_140af1ff0(node, 0x18);
        if (fs != nullptr) GB_VCALL(void(void*), fs, 0x8)(fs);  // delete fs
    }
}

}  // namespace

// 0x1405cd530  FileManager deleting destructor
void FileManager_DeletingDtor(void* self)
{
    FileManagerClearList(self);
    sub_140af1ff0(self, 0x20);
}

// 0x1405ceda0  FileManager::~FileManager
void FileManager_Dtor(void* self)
{
    FileManagerClearList(self);
}

// 0x1405cee10  FileManager::Get(string fileName, int* pSizeOut, bool bAddBasePath,
//                               bool bAutoDecompress)   (DecompressRTPackToMemory inlined)
std::uint8_t* FileManager_Get(void* self, RawString* fileName, std::int32_t* pSizeOut,
                              bool bAddBasePath, bool bAutoDecompress)
{
    std::uint8_t* pData = nullptr;
    void* begin_hdr = static_cast<std::uint8_t*>(self) + 8;
    void* it = begin_hdr;
    bool found = false;
    // reverse iteration over m_fileSystems
    while (it != At<void*>(self, 8)) {
        void* prev = At<void*>(it, 8);
        void* fs = At<void*>(prev, 0x10);
        using GetFn = std::uint8_t* (*)(void*, RawString*, std::int32_t*);
        GetFn get = GB_VCALL(std::uint8_t*(void*, RawString*, std::int32_t*), fs, 0x10);
        RawString tmp;
        StrConstruct(&tmp, fileName->ptr, fileName->size);
        {
            StrGuard g{&tmp, true};
            pData = get(fs, &tmp, pSizeOut);
            g.active = false;
        }
        StrDispose(&tmp);
        if (pData != nullptr) {
            found = true;
            break;
        }
        it = At<void*>(it, 8);
    }

    if (!found) {
        if (bAddBasePath) {
            // fileName = GetBaseAppPath() + fileName;
            RawString base;
            sub_14030a6a0(&base);
            {
                StrGuard g{&base, true};
                std::uint64_t n = fileName->size;
                if (0x7ffffffffffffffeull - base.size < n)
                    sub_140b99a30(GB_GP(const char, 0x140c8cce9));  // "basic_string::append"
                RawString* r = static_cast<RawString*>(sub_140ad2390(&base, fileName->ptr, n));
                RawString moved;
                moved.ptr = moved.buf;
                if (r->ptr == r->buf) {
                    std::uint32_t cnt = static_cast<std::uint32_t>(r->size + 1) & 0x3f;
                    for (std::uint32_t i = 0; i < cnt; ++i) moved.buf[i] = r->buf[i];
                } else {
                    moved.ptr = r->ptr;
                    moved.cap = r->cap;
                }
                moved.size = r->size;
                r->ptr = r->buf;
                r->buf[0] = 0;
                r->size = 0;
                sub_140ad3540(fileName, &moved);
                StrDispose(&moved);
                g.active = false;
            }
            StrDispose(&base);
        }
        _iobuf* fp = fopen(fileName->ptr, GB_GP(const char, 0x140c8ccfe));  // "rb"
        if (fp == nullptr) return nullptr;
        fseek(fp, 0, 2);
        *pSizeOut = static_cast<std::int32_t>(ftell(fp));
        fseek(fp, 0, 0);
        pData = static_cast<std::uint8_t*>(
            sub_140af2000(static_cast<std::uint64_t>(static_cast<std::int64_t>(*pSizeOut + 1))));
        pData[static_cast<std::int64_t>(*pSizeOut)] = 0;
        fread(pData, static_cast<std::size_t>(static_cast<std::int64_t>(*pSizeOut)), 1, fp);
        fclose(fp);
    }

    if (bAutoDecompress &&
        strncmp(reinterpret_cast<const char*>(pData), GB_GP(const char, 0x140c8cd01), 6) == 0) {
        std::uint32_t decompressedSize = At<std::uint32_t>(pData, 0xc);
        std::uint32_t compressedSize = At<std::uint32_t>(pData, 8);
        alignas(16) std::uint8_t zs[0x58];
        At<std::uint64_t>(zs, 0x40) = 0;  // opaque
        At<std::uint32_t>(zs, 0x08) = 0;  // avail_in
        At<std::uint64_t>(zs, 0x00) = 0;  // next_in
        At<std::uint64_t>(zs, 0x30) = 0;  // zalloc
        At<std::uint64_t>(zs, 0x38) = 0;  // zfree
        std::uint8_t* out = nullptr;
        if (sub_140b369f0(zs, GB_GP(const char, 0x140c8cd08), 0x58) == 0) {
            out = static_cast<std::uint8_t*>(
                sub_140af2000(static_cast<std::uint32_t>(decompressedSize + 1)));
            At<std::uint32_t>(zs, 0x08) = compressedSize;
            At<std::uint32_t>(zs, 0x18) = decompressedSize;  // avail_out
            out[decompressedSize] = 0;
            At<std::uint8_t*>(zs, 0x00) = pData + 0x20;
            At<std::uint8_t*>(zs, 0x10) = out;  // next_out
            int r = sub_140b33d40(zs, 0);
            if (static_cast<std::uint32_t>(r) > 1) {
                sub_140af1fd0(out);
                out = nullptr;
            } else {
                sub_140b36760(zs);
            }
        }
        *pSizeOut = At<std::int32_t>(pData, 0xc);
        sub_140af1fd0(pData);
        pData = out;
    }
    return pData;
}

// 0x1405cf1f0  FileInstance::FileInstance(const string& fileName, bool bAddBasePath)
//              (string reference split into pointer/length by IPA-SRA; Load() inlined)
void FileInstance_Ctor(void* self, const char* namePtr, std::uint64_t nameLen, bool bAddBasePath)
{
    At<void*>(self, 0) = nullptr;
    RawString name;
    StrConstruct(&name, namePtr, nameLen);
    {
        StrGuard gName{&name, true};
        // Kill()
        void* old = At<void*>(self, 0);
        if (old != nullptr) {
            sub_140af1fd0(old);
            At<void*>(self, 0) = nullptr;
        }
        At<std::int32_t>(self, 8) = 0;
        RawString tmp;
        StrConstruct(&tmp, name.ptr, name.size);
        {
            StrGuard gTmp{&tmp, true};
            std::uint8_t* d = sub_1405cee10(GB_G(void*, 0x140d04a20), &tmp,
                                            &At<std::int32_t>(self, 8), bAddBasePath, true);
            At<std::uint8_t*>(self, 0) = d;
            gTmp.active = false;
        }
        StrDispose(&tmp);
        gName.active = false;
    }
    StrDispose(&name);
}

}  // namespace proton

GB_HOOK(0x1405cd530, proton::FileManager_DeletingDtor)
GB_HOOK(0x1405ceda0, proton::FileManager_Dtor)
GB_HOOK(0x1405cee10, proton::FileManager_Get)
GB_HOOK(0x1405cf1f0, proton::FileInstance_Ctor)
