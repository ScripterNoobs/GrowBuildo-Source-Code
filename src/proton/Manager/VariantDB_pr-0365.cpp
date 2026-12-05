// Batch pr-0365 (index 364), Proton SDK shared/Manager/VariantDB.cpp.
//
//  * 0x1405d0ce0  VariantDB::Load(const string& fileName) - LTO clone with
//                 pFileExistedOut == NULL and bAddBasePath == false.
//                 Checked against the disassembly: the name-length read, the
//                 data reads of cases 1/5/9 and the string length all share one
//                 16-byte stack slot ([rsp+0x70]); cases 3/4/8 zero 8/12/16 bytes
//                 of it first, 1/5/9 do not (so a short read keeps the previous
//                 contents). Variant::Set(...) is inlined: type, data, then the
//                 change signal (+0x40) is fired through sub_140088ca0.
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_364_types.hpp"

extern "C" {
void sub_140ad1790(void* s, std::uint64_t n, char c);       // basic_string::resize(n, c)
char* sub_1405cfad0(void* db, gt::enet::RawString* name);           // VariantDB::GetVar
void sub_140088ca0(void* sig_impl, void* var);               // signal<void(Variant*)>::operator()
void sub_140627e00(void* var, void* str);                    // Variant::Set(const string&)
void sub_14030ba30(void* file, std::uint32_t flag);          // RemoveFile(const string&, bool)
}

namespace proton {

using namespace proton::b364;

namespace {
// Variant::Set tail: fire m_pSig_onChanged if it exists.
inline void VariantChanged(char* var) {
    void* sig = F<void*>(var, 0x40);
    if (sig) sub_140088ca0(F<void*>(sig, 0x8), var);
}
}  // namespace

std::uint32_t VariantDB_Load(void* self, const RawString* fileName)
{
    RawString f;
    StrInitEmpty(&f);
    OnUnwind fGuard{[&] { sub_140acf650(&f); }};
    sub_140ad2440(&f, fileName);

    std::uint32_t ret;
    std::FILE* fp = std::fopen(f.p, GB_GP(const char, 0x140c8ccfe));  // "rb"
    if (!fp) {
        ret = 1;
    } else {
        std::int32_t version;
        if (std::fread(&version, 1, 4, fp) == 0 || version != 1) {
            sub_140305160(GB_GP(const char, 0x140c8ce48), f.p);  // "%s - unexpected version. Deleting file"
            std::fclose(fp);
            RawString copy;
            copy.p = copy.buf;
            OnUnwind cGuard{[&] { sub_140acf650(&copy); }};
            sub_1400883a0(&copy, f.p, f.n);
            sub_14030ba30(&copy, 0);
            cGuard.disarm();
            StrFree(&copy);
            ret = 0;
        } else {
            RawString s;
            StrInitEmpty(&s);
            OnUnwind sGuard{[&] { sub_140acf650(&s); }};
            alignas(16) unsigned char tmp[16];  // [rsp+0x70]
            for (;;) {
                if (std::feof(fp) != 0) {
                    std::fclose(fp);
                    ret = 1;
                    break;
                }
                std::int32_t varType;
                std::fread(&varType, 1, 4, fp);
                if (varType == 0) {
                    std::fclose(fp);
                    ret = 1;
                    break;
                }
                std::fread(tmp, 4, 1, fp);
                std::int32_t len;
                std::memcpy(&len, tmp, 4);
                if (len > 0) {
                    sub_140ad1790(&s, static_cast<std::uint32_t>(len), ' ');
                    std::fread(s.p, static_cast<std::size_t>(static_cast<std::int64_t>(len)), 1, fp);
                } else {
                    s.p[0] = 0;
                    s.n = 0;
                }

                char* var;
                switch (static_cast<std::uint32_t>(varType)) {
                case 1:  // TYPE_FLOAT
                    std::fread(tmp, 4, 1, fp);
                    var = sub_1405cfad0(self, &s);
                    F<std::int32_t>(var, 0) = 1;
                    std::memcpy(var + 0x10, tmp, 4);
                    VariantChanged(var);
                    break;
                case 2: {  // TYPE_STRING
                    RawString v;
                    StrInitEmpty(&v);
                    OnUnwind vGuard{[&] { sub_140acf650(&v); }};
                    std::int32_t vlen;
                    std::fread(&vlen, 4, 1, fp);
                    if (vlen > 0) {
                        sub_140ad1790(&v, static_cast<std::uint32_t>(vlen), ' ');
                        std::fread(v.p, static_cast<std::size_t>(static_cast<std::int64_t>(vlen)), 1, fp);
                    } else {
                        v.p[0] = 0;
                        v.n = 0;
                    }
                    var = sub_1405cfad0(self, &s);
                    sub_140627e00(var, &v);
                    vGuard.disarm();
                    StrFree(&v);
                    break;
                }
                case 3:  // TYPE_VECTOR2
                    std::memset(tmp, 0, 8);
                    std::fread(tmp, 8, 1, fp);
                    var = sub_1405cfad0(self, &s);
                    F<std::int32_t>(var, 0) = 3;
                    std::memcpy(var + 0x10, tmp, 8);
                    VariantChanged(var);
                    break;
                case 4:  // TYPE_VECTOR3
                    std::memset(tmp, 0, 12);
                    std::fread(tmp, 12, 1, fp);
                    var = sub_1405cfad0(self, &s);
                    F<std::int32_t>(var, 0) = 4;
                    std::memcpy(var + 0x10, tmp, 12);
                    VariantChanged(var);
                    break;
                case 5:  // TYPE_UINT32
                    std::fread(tmp, 4, 1, fp);
                    var = sub_1405cfad0(self, &s);
                    F<std::int32_t>(var, 0) = 5;
                    std::memcpy(var + 0x10, tmp, 4);
                    VariantChanged(var);
                    break;
                case 8:  // TYPE_RECT
                    std::memset(tmp, 0, 16);
                    std::fread(tmp, 16, 1, fp);
                    var = sub_1405cfad0(self, &s);
                    F<std::int32_t>(var, 0) = 8;
                    std::memcpy(var + 0x10, tmp, 16);
                    VariantChanged(var);
                    break;
                case 9:  // TYPE_INT32
                    std::fread(tmp, 4, 1, fp);
                    var = sub_1405cfad0(self, &s);
                    F<std::int32_t>(var, 0) = 9;
                    std::memcpy(var + 0x10, tmp, 4);
                    VariantChanged(var);
                    break;
                default:
                    sub_140305160(GB_GP(const char, 0x140c8ce6f), f.p);  // "%s - unknown var type"
                    std::fclose(fp);
                    ret = 0;
                    goto done;
                }
                continue;
            }
        done:
            sGuard.disarm();
            StrFree(&s);
        }
    }
    fGuard.disarm();
    StrFree(&f);
    return ret;
}

}  // namespace proton

GB_HOOK(0x1405d0ce0, proton::VariantDB_Load)
