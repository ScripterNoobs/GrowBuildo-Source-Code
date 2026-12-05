// Batch gt-0558 (index 557): 0x140b84d00 .. 0x140b951d4, subsystem "audio".
//
// 0x140b84d00 is a static-initialisation function (called once from the init
// sequence at 0x140b97e9d). It value-initialises the global std::vector at
// 0x140dedbc0 (reached through the .refptr at 0x140d05030) and the int at
// 0x140df0f00, then calls 0x140b83700 168 times. Each call passes pointers to
// fifteen int locals and one bool local (all freshly stored before every call,
// verified against out/cache/text.dis for all 168 call sites) plus six string
// literals of the original image. The per-call data is kept in a constant
// table below, in the original call order; the strings are passed at their
// original addresses. Afterwards the int at 0x140df0f00 is set to the sum of
// value_04 over all entries whose flag_120 is set (if any is set; 32-bit
// wrapping add, vectorised in the original).
// The original's landing pad destroys the vector (0x140b834f0) and resumes
// unwinding if 0x140b83700 throws; reproduced with a cleanup guard.
// First entries: Calf/moo/calf/Trample, Chick, Piglet, Butterfly ...
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_557_types.hpp"

extern "C" {
void* sub_140b83700(std::int32_t* a1, const char* a2, const char* a3, const char* a4, const char* a5,
                    std::int32_t* a6, std::int32_t* a7, std::int32_t* a8, std::int32_t* a9,
                    std::int32_t* a10, std::int32_t* a11, std::int32_t* a12, std::int32_t* a13,
                    std::int32_t* a14, std::int32_t* a15, std::int32_t* a16, std::int32_t* a17,
                    std::int32_t* a18, const char* a19, const char* a20, std::int32_t* a21,
                    bool* a22);
void sub_140b834f0();  // destroys the vector at 0x140dedbc0 (elements + storage)
}

namespace gt::audio {
namespace {

struct InitRow {
    // a1, a6..a18 (stack +0xb4..+0xe8), a21 (+0xec)
    std::int32_t v[15];
    // RVA of the literals passed as a2, a3, a4, a5, a19, a20
    std::uint32_t s[6];
};

constexpr InitRow kRows[] = {
    {{870, 0, 0, 10, 7, 1, 0, 1, 0, 1, 0, 0, 0, 0, 100}, {0xcaaada, 0xcaaad6, 0xcaaad1, 0xcaab05, 0xcaaaf7, 0xcaaadf}},  // 0x140b84f2a
    {{876, 2, 0, 9, 5, 0, 0, 0, 1, 2, 22, 0, 0, 0, 100}, {0xcaab18, 0xcaab13, 0xcaab0d, 0xcaab2f, 0xcaab1f, 0xcaab1e}},  // 0x140b850b2
    {{878, 0, 1, 20, 10, 0, 0, 0, 0, 10, 35, 0, 0, 0, 100}, {0xcaab41, 0xcaab3b, 0xcaab35, 0xcaab59, 0xcaab1e, 0xcaab48}},  // 0x140b8523a
    {{882, 2, 2, 0, 10, 2, 0, 5, 0, 4, 0, 0, 0, 0, 100}, {0xcaab6b, 0xcaab64, 0xcaab60, 0xcaab85, 0xcaab75, 0xcaab1e}},  // 0x140b853c2
    {{900, 1, 0, 3, 6, 3, 3, 4, 0, 5, 43, 0, 0, 0, 100}, {0xcaab9d, 0xcaab97, 0xcaab90, 0xcaabbb, 0xcaaba8, 0xcaab1e}},  // 0x140b8554a
    {{910, 3, 2, 0, 10, 5, 50, 30, 0, 3, 134, 0, 0, 0, 70}, {0xcaabd5, 0xcaabcd, 0xcaabc7, 0xcaabf3, 0xcaabe0, 0xcaab1e}},  // 0x140b856d2
    {{1014, 0, 2, 0, 10, 4, 5, 15, 0, 3, 175, 0, 0, 0, 100}, {0xcaac0b, 0xcaac04, 0xcaabff, 0xcaac27, 0xcaac16, 0xcaab1e}},  // 0x140b8585a
    {{1150, 2, 0, 10, 10, 6, 0, 3, 0, 2, 10, 0, 0, 0, 100}, {0xcaac38, 0xcaac33, 0xcaac2f, 0xcaac50, 0xcaac40, 0xcaab1e}},  // 0x140b859e2
    {{1180, 2, 0, 0, 20, 8, 0, 30, 0, 2, 154, 0, 0, 0, 100}, {0xcaac64, 0xcaac5f, 0xcaac59, 0xcaac7c, 0xcaac6b, 0xcaab1e}},  // 0x140b85b6a
    {{1190, 3, 0, 0, 30, 7, 25, 8, 0, 1, 0, 0, 0, 0, 80}, {0xcaac93, 0xcaac8d, 0xcaac87, 0xcaacad, 0xcaac9d, 0xcaab1e}},  // 0x140b85cf2
    {{1214, 3, 0, 10, 10, 9, 10, 20, 2, 2, 61, 0, 0, 0, 70}, {0xcaacbf, 0xcaacba, 0xcaacb6, 0xcaacc8, 0xcaac6b, 0xcaab1e}},  // 0x140b85e7a
    {{1232, 2, 0, 9, 5, 0, 0, 0, 2, 2, 163, 0, 0, 0, 90}, {0xcaacdf, 0xcaacd8, 0xcaacd4, 0xcaacf2, 0xcaace3, 0xcaab1e}},  // 0x140b86002
    {{1250, 3, 2, 0, 20, 10, 50, 5, 0, 3, 61, 0, 0, 0, 60}, {0xcaad0c, 0xcaad05, 0xcaacfe, 0xcaad2c, 0xcaad1d, 0xcaab1e}},  // 0x140b8618a
    {{1252, 3, 0, 0, 20, 11, 6, 7, 0, 2, 155, 0, 0, 0, 90}, {0xcaad41, 0xcaad3c, 0xcaad36, 0xcaad5d, 0xcaad47, 0xcaab1e}},  // 0x140b86312
    {{1254, 1, 0, 0, 20, 12, 5, 4, 0, 2, 174, 0, 0, 0, 90}, {0xcaad70, 0xcaad6a, 0xcaad64, 0xcaad90, 0xcaad47, 0xcaad7b}},  // 0x140b8649a
    {{1350, 0, 3, 0, 0, 37, 30, 0, 0, 0, 0, 0, 0, 0, 90}, {0xcaada5, 0xcaada1, 0xcaad9c, 0xcaadb2, 0xcaab1e, 0xcaab1e}},  // 0x140b8661b
    {{1376, 2, 3, 0, 0, 38, 25, 0, 0, 0, 0, 0, 0, 0, 90}, {0xcaadcd, 0xcaadc7, 0xcaadc0, 0xcaadd9, 0xcaab1e, 0xcaab1e}},  // 0x140b8679c
    {{1378, 3, 0, 10, 10, 13, 0, 2, 0, 5, 57, 0, 0, 0, 100}, {0xcaadea, 0xcaade6, 0xcaade1, 0xcaadf5, 0xcaaba8, 0xcaac16}},  // 0x140b86924
    {{1394, 3, 0, 14, 7, 0, 0, 0, 0, 1, 110, 0, 0, 0, 100}, {0xcaae0c, 0xcaae07, 0xcaae02, 0xcaae27, 0xcaae17, 0xcaab75}},  // 0x140b86aac
    {{1400, 0, 4, 0, 6, 0, 0, 1, 0, 6, 0, 0, 0, 0, 80}, {0xcaae38, 0xcaae33, 0xcaae2c, 0xcaae48, 0xcaab1e, 0xcaab1e}},  // 0x140b86c2d
    {{1512, 0, 2, 0, 20, 17, 25, 10, 0, 3, 124, 0, 0, 0, 90}, {0xcaae67, 0xcaae61, 0xcaae5b, 0xcaae85, 0xcaae72, 0xcaab1e}},  // 0x140b86db5
    {{1540, 2, 5, 15, 10, 2, 0, 2, 4, 1, 0, 0, 0, 0, 100}, {0xcaae99, 0xcaae93, 0xcaae8f, 0xcaaeba, 0xcaaea9, 0xcaaadf}},  // 0x140b86f3d
    {{1552, 0, 0, 30, 15, 0, 0, 0, 0, 1, 110, 11, 0, 0, 80}, {0xcaaecd, 0xcaaec7, 0xcaaec0, 0xcaaee5, 0xcaaea9, 0xcaaed3}},  // 0x140b870c5
    {{1576, 1, 0, 10, 10, 0, 0, 0, 8, 5, 68, 0, 0, 0, 80}, {0xcaaf09, 0xcaaf03, 0xcaaefc, 0xcaaf2e, 0xcaaf17, 0xcaab1e}},  // 0x140b8724d
    {{1586, 0, 3, 0, 0, 39, 25, 0, 0, 0, 0, 0, 0, 0, 90}, {0xcaaf41, 0xcaaf3b, 0xcaaf3b, 0xcaaf49, 0xcaab1e, 0xcaab1e}},  // 0x140b873ca
    {{1648, 0, 0, 11, 6, 0, 0, 0, 1, 2, 63, 0, 0, 0, 100}, {0xcaaf5b, 0xcaaf57, 0xcaaf52, 0xcaaf63, 0xcaac40, 0xcaab1e}},  // 0x140b87552
    {{1670, 2, 3, 0, 0, 40, 2, 0, 0, 0, 0, 0, 0, 0, 100}, {0xcaaf7c, 0xcaaf75, 0xcaaf70, 0xcaaf88, 0xcaab1e, 0xcaab1e}},  // 0x140b876d3
    {{1742, 0, 0, 9, 4, 0, 0, 0, 0, 8, 0, 0, 0, 0, 100}, {0xcaaf9c, 0xcaaf96, 0xcaaf92, 0xcaafa2, 0xcaaea9, 0xcaaadf}},  // 0x140b8785b
    {{1760, 1, 0, 10, 20, 18, 0, 10, 0, 5, 154, 0, 0, 0, 80}, {0xcaafb5, 0xcaafb0, 0xcaafa9, 0xcaafc1, 0xcaac6b, 0xcaab1e}},  // 0x140b879e3
    {{1782, 1, 0, 40, 40, 0, 0, 0, 3, 5, 89, 0, 0, 0, 10}, {0xcaafd4, 0xcaafcd, 0xcaafcd, 0xcaafe5, 0xcaae17, 0xcaab1e}},  // 0x140b87b67
    {{1868, 1, 6, 0, 30, 41, 25, 10, 0, 10, 94, 0, 0, 0, 70}, {0xcaaffc, 0xcaaff6, 0xcaaff0, 0xcab020, 0xcab00e, 0xcaab1e}},  // 0x140b87cef
    {{1892, 1, 2, 0, 15, 21, 35, 4, 0, 9, 110, 0, 0, 0, 90}, {0xcab035, 0xcab031, 0xcab02c, 0xcab03a, 0xcaab75, 0xcaab1e}},  // 0x140b87e77
    {{1946, 3, 0, 0, 30, 13, 0, 5, 0, 2, 103, 0, 0, 0, 80}, {0xcab04c, 0xcab048, 0xcab044, 0xcab055, 0xcaac40, 0xcaac16}},  // 0x140b87fff
    {{1948, 2, 0, 18, 10, 6, 0, 1, 0, 5, 100, 0, 0, 0, 90}, {0xcab069, 0xcab064, 0xcab05f, 0xcab08c, 0xcab077, 0xcaab1e}},  // 0x140b88187
    {{1968, 2, 0, 0, 30, 19, 0, 20, 0, 2, 0, 108, 0, 0, 70}, {0xcab0a4, 0xcab09f, 0xcab098, 0xcab0be, 0xcab0aa, 0xcaab1e}},  // 0x140b8830f
    {{1974, 1, 0, 10, 20, 9, 50, 6, 0, 2, 106, 0, 0, 0, 90}, {0xcab0cf, 0xcab0c9, 0xcab0c3, 0xcab0df, 0xcaab1e, 0xcaab1e}},  // 0x140b88490
    {{1998, 1, 0, 10, 10, 0, 0, 0, 0, 5, 55, 0, 0, 0, 70}, {0xcab0f6, 0xcab0f0, 0xcab0ea, 0xcab106, 0xcaaba8, 0xcaab1e}},  // 0x140b88618
    {{2032, 0, 0, 10, 5, 0, 0, 0, 0, 2, 155, 0, 0, 0, 100}, {0xcab11a, 0xcab114, 0xcab110, 0xcab144, 0xcab134, 0xcab124}},  // 0x140b887a0
    {{2066, 2, 0, 36, 20, 0, 0, 0, 2, 11, 182, 0, 0, 0, 70}, {0xcab158, 0xcab152, 0xcab14d, 0xcab188, 0xcab176, 0xcab167}},  // 0x140b88928
    {{2212, 3, 0, 15, 8, 0, 0, 0, 1, 5, 115, 0, 0, 0, 100}, {0xcab1a5, 0xcab19e, 0xcab197, 0xcab1ce, 0xcaaba8, 0xcab1ba}},  // 0x140b88ab0
    {{2222, 3, 7, 30, 15, 0, 0, 0, 0, 12, 184, 0, 0, 0, 90}, {0xcab1e7, 0xcab1e2, 0xcab1dd, 0xcab1ff, 0xcab1f0, 0xcaab1e}},  // 0x140b88c38
    {{2224, 1, 0, 10, 12, 3, 2, 10, 0, 2, 10, 0, 0, 0, 80}, {0xcab214, 0xcab20f, 0xcab20b, 0xcab232, 0xcaac40, 0xcab223}},  // 0x140b88dc0
    {{2240, 3, 0, 0, 15, 11, 2, 25, 0, 2, 155, 0, 0, 0, 90}, {0xcab24a, 0xcab243, 0xcab23f, 0xcab255, 0xcaad47, 0xcaab1e}},  // 0x140b88f48
    {{2450, 3, 0, 0, 30, 20, 0, 10, 0, 5, 128, 0, 0, 0, 40}, {0xcab269, 0xcab264, 0xcab25f, 0xcab278, 0xcaaba8, 0xcaab1e}},  // 0x140b890d0
    {{2484, 2, 8, 30, 999, 0, 0, 0, 0, 12, 57, 48, 0, 0, 70}, {0xcab291, 0xcab28c, 0xcab286, 0xcab2c1, 0xcab2af, 0xcab2a0}},  // 0x140b89258
    {{2494, 0, 2, 0, 3, 0, 0, 0, 0, 9, 0, 0, 0, 0, 1}, {0xcab2d1, 0xcab2cc, 0xcab2c6, 0xcab2eb, 0xcab2dc, 0xcaab1e}},  // 0x140b893e0
    {{2512, 1, 2, 0, 60, 22, 0, 10, 0, 4, 0, 0, 0, 0, 70}, {0xcab2fc, 0xcab2f6, 0xcab2ef, 0xcab320, 0xcab30e, 0xcaab1e}},  // 0x140b89568
    {{2584, 0, 0, 20, 40, 23, 0, 10, 0, 2, 143, 0, 0, 0, 70}, {0xcab334, 0xcab330, 0xcab32b, 0xcab339, 0xcaaea9, 0xcab124}},  // 0x140b896f0
    {{2702, 0, 2, 0, 15, 14, 0, 7, 0, 9, 0, 0, 0, 0, 100}, {0xcab34d, 0xcab346, 0xcab342, 0xcab36a, 0xcab357, 0xcaab1e}},  // 0x140b89878
    {{2762, 2, 0, 18, 9, 0, 0, 0, 0, 2, 137, 136, 0, 0, 90}, {0xcab37b, 0xcab376, 0xcab370, 0xcab38a, 0xcaaea9, 0xcab167}},  // 0x140b89a00
    {{2800, 3, 0, 9, 5, 24, 2, 5, 0, 1, 0, 85, 0, 0, 90}, {0xcab3a3, 0xcab39e, 0xcab399, 0xcab3d0, 0xcab3ba, 0xcab3ab}},  // 0x140b89b88
    {{2854, 1, 6, 0, 60, 42, 8, 10, 0, 10, 43, 0, 0, 0, 40}, {0xcab3e6, 0xcab3e1, 0xcab3dd, 0xcab407, 0xcab3f3, 0xcaab1e}},  // 0x140b89d10
    {{2986, 0, 2, 0, 30, 25, 25, 30, 0, 9, 0, 0, 0, 0, 90}, {0xcab41b, 0xcab416, 0xcab411, 0xcab431, 0xcab420, 0xcaab1e}},  // 0x140b89e98
    {{3166, 3, 2, 0, 20, 26, 4, 10, 0, 10, 155, 0, 0, 0, 100}, {0xcab441, 0xcab43c, 0xcab436, 0xcab447, 0xcaab48, 0xcaab1e}},  // 0x140b8a020
    {{3168, 3, 0, 6, 4, 27, 10, 10, 0, 2, 156, 0, 0, 0, 90}, {0xcab45c, 0xcab456, 0xcab450, 0xcab46d, 0xcaab48, 0xcaab1e}},  // 0x140b8a1a8
    {{3216, 0, 0, 22, 12, 0, 0, 0, 1, 1, 0, 0, 0, 0, 80}, {0xcab482, 0xcab47d, 0xcab477, 0xcab49b, 0xcaab75, 0xcab488}},  // 0x140b8a330
    {{3238, 3, 4, 0, 30, 0, 0, 0, 8, 2, 186, 0, 0, 0, 60}, {0xcab4ac, 0xcab4a7, 0xcab4a7, 0xcab4b4, 0xcaac16, 0xcab167}},  // 0x140b8a4b4
    {{3396, 2, 0, 10, 20, 29, 0, 6, 0, 2, 60, 6, 0, 0, 80}, {0xcab4ca, 0xcab4c5, 0xcab4c0, 0xcab4f5, 0xcab4e5, 0xcab4d3}},  // 0x140b8a63c
    {{3430, 2, 0, 0, 10, 0, 0, 0, 0, 5, 55, 0, 0, 0, 40}, {0xcab509, 0xcab504, 0xcab4fe, 0xcab515, 0xcaaba8, 0xcaab1e}},  // 0x140b8a7c4
    {{3632, 1, 0, 24, 13, 0, 0, 0, 0, 5, 139, 0, 0, 0, 70}, {0xcab52c, 0xcab527, 0xcab522, 0xcab54a, 0xcab2af, 0xcab539}},  // 0x140b8a94c
    {{3634, 0, 6, 0, 60, 43, 4, 60, 0, 10, 57, 0, 0, 0, 70}, {0xcab55f, 0xcab559, 0xcab554, 0xcab56e, 0xcab3f3, 0xcaab1e}},  // 0x140b8aad4
    {{3636, 3, 0, 0, 20, 0, 0, 0, 0, 5, 155, 0, 0, 0, 70}, {0xcab584, 0xcab580, 0xcab57a, 0xcab5a2, 0xcab592, 0xcaab48}},  // 0x140b8ac5c
    {{3638, 1, 2, 0, 15, 30, 0, 2, 0, 10, 108, 0, 0, 0, 70}, {0xcab5ba, 0xcab5b5, 0xcab5af, 0xcab5c9, 0xcab3ba, 0xcaab1e}},  // 0x140b8ade4
    {{3640, 2, 0, 12, 5, 0, 0, 0, 0, 2, 122, 0, 0, 0, 70}, {0xcab5db, 0xcab5d5, 0xcab5d0, 0xcab5ea, 0xcaac40, 0xcaab1e}},  // 0x140b8af6c
    {{3642, 0, 2, 0, 10, 14, 0, 5, 0, 9, 0, 0, 0, 0, 70}, {0xcab5ff, 0xcab5fa, 0xcab5f3, 0xcab624, 0xcab60d, 0xcaab1e}},  // 0x140b8b0f4
    {{3644, 2, 0, 12, 5, 31, 25, 10, 0, 8, 0, 0, 0, 0, 70}, {0xcab63c, 0xcab635, 0xcab62e, 0xcab65b, 0xcaaea9, 0xcab64c}},  // 0x140b8b27c
    {{3646, 1, 0, 15, 20, 28, 25, 5, 0, 5, 61, 0, 0, 0, 70}, {0xcab670, 0xcab66a, 0xcab665, 0xcab6a1, 0xcab691, 0xcab680}},  // 0x140b8b404
    {{3648, 3, 6, 0, 60, 44, 6, 30, 0, 10, 57, 0, 0, 0, 70}, {0xcab6b3, 0xcab6ae, 0xcab6a9, 0xcab6c1, 0xcab3f3, 0xcaab1e}},  // 0x140b8b58c
    {{3678, 2, 4, 0, 30, 0, 0, 0, 0, 2, 52, 0, 0, 0, 30}, {0xcab6db, 0xcab6d5, 0xcab6cf, 0xcab6fa, 0xcab6ea, 0xcaab1e}},  // 0x140b8b714
    {{3680, 1, 2, 0, 6, 32, 2, 60, 0, 10, 43, 0, 0, 0, 30}, {0xcab70f, 0xcab70a, 0xcab704, 0xcab71c, 0xcaaba8, 0xcaab1e}},  // 0x140b8b89c
    {{3686, 1, 0, 17, 10, 33, 0, 4, 0, 2, 190, 0, 0, 0, 40}, {0xcab72e, 0xcab729, 0xcab725, 0xcab75e, 0xcab750, 0xcab73b}},  // 0x140b8ba24
    {{3736, 1, 1, 40, 15, 3, 5, 7, 0, 10, 43, 0, 0, 0, 50}, {0xcab771, 0xcab76b, 0xcab767, 0xcab77b, 0xcaaba8, 0xcaab1e}},  // 0x140b8bbac
    {{3738, 2, 0, 30, 10, 26, 3, 10, 0, 8, 0, 195, 0, 0, 60}, {0xcab797, 0xcab790, 0xcab78a, 0xcab7a3, 0xcaad1d, 0xcaaed3}},  // 0x140b8bd34
    {{3800, 0, 5, 16, 6, 6, 0, 3, 0, 1, 0, 0, 0, 0, 100}, {0xcab7bc, 0xcab7b6, 0xcab7b0, 0xcab7d8, 0xcab7c7, 0xcaaadf}},  // 0x140b8bebc
    {{3596, 1, 2, 0, 22, 34, 25, 4, 16, 0, 0, 0, 0, 0, 80}, {0xcab7e9, 0xcab7e3, 0xcab7df, 0xcab7f4, 0xcaab1e, 0xcaab1e}},  // 0x140b8c03d
    {{3886, 0, 6, 0, 40, 45, 0, 8, 0, 0, 0, 0, 0, 0, 60}, {0xcab808, 0xcab804, 0xcab7fe, 0xcab816, 0xcaab1e, 0xcaab1e}},  // 0x140b8c1be
    {{3952, 1, 0, 7, 5, 46, 25, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcab82c, 0xcab826, 0xcab822, 0xcab83b, 0xcaaea9, 0xcaaadf}},  // 0x140b8c346
    {{3954, 1, 0, 17, 15, 46, 50, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcab85a, 0xcab854, 0xcab84e, 0xcab86a, 0xcaaea9, 0xcaaadf}},  // 0x140b8c4ce
    {{3956, 1, 0, 25, 19, 46, 10, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcab886, 0xcab881, 0xcab87c, 0xcab897, 0xcaaea9, 0xcaaadf}},  // 0x140b8c656
    {{3958, 1, 0, 11, 9, 46, 17, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcab8b6, 0xcab8b0, 0xcab8a9, 0xcab8c4, 0xcaaea9, 0xcaaadf}},  // 0x140b8c7de
    {{3984, 3, 0, 7, 5, 46, 25, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcab8e2, 0xcab8dc, 0xcab8d7, 0xcab8f3, 0xcaaea9, 0xcaaadf}},  // 0x140b8c966
    {{3986, 3, 0, 17, 15, 46, 50, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcab912, 0xcab90c, 0xcab906, 0xcab924, 0xcaaea9, 0xcaaadf}},  // 0x140b8caee
    {{3988, 3, 0, 25, 19, 46, 10, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcab940, 0xcab93b, 0xcab936, 0xcab953, 0xcaaea9, 0xcaaadf}},  // 0x140b8cc76
    {{3990, 3, 0, 11, 9, 46, 17, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcab970, 0xcab96b, 0xcab965, 0xcab980, 0xcaaea9, 0xcaaadf}},  // 0x140b8cdfe
    {{4048, 2, 0, 7, 5, 46, 25, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcab99e, 0xcab998, 0xcab993, 0xcab9ae, 0xcaaea9, 0xcaaadf}},  // 0x140b8cf86
    {{4050, 2, 0, 17, 15, 46, 50, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcab9ce, 0xcab9c8, 0xcab9c1, 0xcab9df, 0xcaaea9, 0xcaaadf}},  // 0x140b8d10e
    {{4052, 2, 0, 25, 19, 46, 10, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcab9fd, 0xcab9f7, 0xcab9f1, 0xcaba0f, 0xcaaea9, 0xcaaadf}},  // 0x140b8d296
    {{4054, 2, 0, 11, 9, 46, 17, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcaba2d, 0xcaba27, 0xcaba21, 0xcaba3c, 0xcaaea9, 0xcaaadf}},  // 0x140b8d41e
    {{4016, 0, 0, 7, 5, 46, 25, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcaba5c, 0xcaba55, 0xcaba4f, 0xcaba6d, 0xcaaea9, 0xcaaadf}},  // 0x140b8d5a6
    {{4018, 0, 0, 17, 15, 46, 50, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcaba8c, 0xcaba87, 0xcaba80, 0xcaba9e, 0xcaaea9, 0xcaaadf}},  // 0x140b8d72e
    {{4020, 0, 0, 25, 19, 46, 10, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcababb, 0xcabab6, 0xcabab0, 0xcabace, 0xcaaea9, 0xcaaadf}},  // 0x140b8d8b6
    {{4022, 0, 0, 11, 9, 46, 17, 0, 3, 1, 0, 0, 0, 0, 6}, {0xcabaed, 0xcabae5, 0xcabae0, 0xcabafd, 0xcaaea9, 0xcaaadf}},  // 0x140b8da3e
    {{3960, 1, 0, 10, 6, 47, 50, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabb1c, 0xcabb15, 0xcabb10, 0xcabb29, 0xcaaea9, 0xcaaadf}},  // 0x140b8dbc6
    {{3962, 1, 0, 15, 10, 47, 100, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabb41, 0xcabb3b, 0xcabb35, 0xcabb51, 0xcaaea9, 0xcaaadf}},  // 0x140b8dd4e
    {{3964, 1, 0, 18, 10, 47, 25, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabb6a, 0xcabb63, 0xcabb5d, 0xcabb79, 0xcaaea9, 0xcaaadf}},  // 0x140b8ded6
    {{3966, 1, 0, 14, 8, 47, 60, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabb92, 0xcabb8e, 0xcabb86, 0xcabba4, 0xcaaea9, 0xcaaadf}},  // 0x140b8e05e
    {{3992, 3, 0, 10, 6, 47, 50, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabbbd, 0xcabbb8, 0xcabbb2, 0xcabbcc, 0xcaaea9, 0xcaaadf}},  // 0x140b8e1e6
    {{3994, 3, 0, 15, 10, 47, 100, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabbe5, 0xcabbdf, 0xcabbd8, 0xcabbf7, 0xcaaea9, 0xcaaadf}},  // 0x140b8e36e
    {{3996, 3, 0, 18, 10, 47, 25, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabc0f, 0xcabc08, 0xcabc03, 0xcabc20, 0xcaaea9, 0xcaaadf}},  // 0x140b8e4f6
    {{3998, 3, 0, 14, 8, 47, 60, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabc38, 0xcabc33, 0xcabc2d, 0xcabc4c, 0xcaaea9, 0xcaaadf}},  // 0x140b8e67e
    {{4056, 2, 0, 10, 6, 47, 50, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabc64, 0xcabc5f, 0xcabc5a, 0xcabc72, 0xcaaea9, 0xcaaadf}},  // 0x140b8e806
    {{4058, 2, 0, 15, 10, 47, 100, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabc8b, 0xcabc85, 0xcabc7e, 0xcabc9c, 0xcaaea9, 0xcaaadf}},  // 0x140b8e98e
    {{4060, 2, 0, 18, 10, 47, 25, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabcb4, 0xcabcad, 0xcabca8, 0xcabcc4, 0xcaaea9, 0xcaaadf}},  // 0x140b8eb16
    {{4062, 2, 0, 14, 8, 47, 60, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabcdd, 0xcabcd7, 0xcabcd1, 0xcabcf0, 0xcaaea9, 0xcaaadf}},  // 0x140b8ec9e
    {{4024, 0, 0, 10, 6, 47, 50, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabd09, 0xcabd02, 0xcabcfe, 0xcabd18, 0xcaaea9, 0xcaaadf}},  // 0x140b8ee26
    {{4026, 0, 0, 15, 10, 47, 100, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabd31, 0xcabd2a, 0xcabd24, 0xcabd43, 0xcaaea9, 0xcaaadf}},  // 0x140b8efae
    {{4028, 0, 0, 18, 10, 47, 25, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabd5c, 0xcabd57, 0xcabd4f, 0xcabd6d, 0xcaaea9, 0xcaaadf}},  // 0x140b8f136
    {{4030, 0, 0, 14, 8, 47, 60, 0, 0, 8, 0, 0, 0, 0, 6}, {0xcabd8a, 0xcabd83, 0xcabd7a, 0xcabd9e, 0xcaaea9, 0xcaaadf}},  // 0x140b8f2be
    {{3968, 1, 0, 15, 10, 48, 0, 4, 0, 1, 0, 0, 0, 0, 6}, {0xcabdb9, 0xcabdb2, 0xcabdac, 0xcabdda, 0xcab176, 0xcabdc7}},  // 0x140b8f446
    {{3970, 1, 0, 3, 20, 48, 0, 30, 0, 1, 0, 0, 0, 0, 6}, {0xcabdf7, 0xcabdf0, 0xcabdea, 0xcabe07, 0xcab176, 0xcabdc7}},  // 0x140b8f5ce
    {{3972, 1, 0, 29, 16, 48, 0, 3, 0, 1, 0, 0, 0, 0, 6}, {0xcabe26, 0xcabe1e, 0xcabe17, 0xcabe38, 0xcab176, 0xcabdc7}},  // 0x140b8f756
    {{3974, 1, 0, 19, 13, 48, 0, 7, 0, 1, 0, 0, 0, 0, 6}, {0xcabe54, 0xcabe4c, 0xcabe48, 0xcabe63, 0xcab176, 0xcabdc7}},  // 0x140b8f8de
    {{4000, 3, 0, 15, 10, 48, 0, 4, 0, 1, 0, 0, 0, 0, 6}, {0xcabe7e, 0xcabe79, 0xcabe73, 0xcabe8e, 0xcab176, 0xcabdc7}},  // 0x140b8fa66
    {{4002, 3, 0, 3, 20, 48, 0, 30, 0, 1, 0, 0, 0, 0, 6}, {0xcabeac, 0xcabea4, 0xcabe9e, 0xcabebe, 0xcab176, 0xcabdc7}},  // 0x140b8fbee
    {{4004, 3, 0, 29, 16, 48, 0, 3, 0, 1, 0, 0, 0, 0, 6}, {0xcabeda, 0xcabed2, 0xcabece, 0xcabeee, 0xcab176, 0xcabdc7}},  // 0x140b8fd76
    {{4006, 3, 0, 19, 13, 48, 0, 7, 0, 1, 0, 0, 0, 0, 6}, {0xcabf0b, 0xcabf04, 0xcabefe, 0xcabf1c, 0xcab176, 0xcabdc7}},  // 0x140b8fefe
    {{4032, 0, 0, 15, 10, 48, 0, 4, 0, 1, 0, 0, 0, 0, 6}, {0xcabf38, 0xcabf31, 0xcabf2c, 0xcabf48, 0xcab176, 0xcabdc7}},  // 0x140b90086
    {{4034, 0, 0, 3, 20, 48, 0, 30, 0, 1, 0, 0, 0, 0, 6}, {0xcabf64, 0xcabf5d, 0xcabf58, 0xcabf76, 0xcab176, 0xcabdc7}},  // 0x140b9020e
    {{4036, 0, 0, 29, 16, 48, 0, 3, 0, 1, 0, 0, 0, 0, 6}, {0xcabf91, 0xcabf8b, 0xcabf86, 0xcabfa5, 0xcab176, 0xcabdc7}},  // 0x140b90396
    {{4038, 0, 0, 19, 13, 48, 0, 7, 0, 1, 0, 0, 0, 0, 6}, {0xcabfc2, 0xcabfbb, 0xcabfb5, 0xcabfd3, 0xcab176, 0xcabdc7}},  // 0x140b9051e
    {{4064, 2, 0, 15, 10, 48, 0, 4, 0, 1, 0, 0, 0, 0, 6}, {0xcabfee, 0xcabfe7, 0xcabfe3, 0xcabffd, 0xcab176, 0xcabdc7}},  // 0x140b906a6
    {{4066, 2, 0, 3, 20, 48, 0, 30, 0, 1, 0, 0, 0, 0, 6}, {0xcac01c, 0xcac014, 0xcac00d, 0xcac02d, 0xcab176, 0xcabdc7}},  // 0x140b9082e
    {{4068, 2, 0, 29, 16, 48, 0, 3, 0, 1, 0, 0, 0, 0, 6}, {0xcac048, 0xcac042, 0xcac03d, 0xcac05b, 0xcab176, 0xcabdc7}},  // 0x140b909b6
    {{4070, 2, 0, 19, 13, 48, 0, 7, 0, 1, 0, 0, 0, 0, 6}, {0xcac078, 0xcac071, 0xcac06b, 0xcac088, 0xcab176, 0xcabdc7}},  // 0x140b90b3e
    {{3976, 1, 5, 12, 10, 14, 0, 2, 0, 1, 0, 0, 0, 0, 6}, {0xcac0a5, 0xcac09d, 0xcac098, 0xcac0b4, 0xcab176, 0xcab73b}},  // 0x140b90cc6
    {{3978, 1, 5, 10, 20, 14, 0, 7, 0, 1, 0, 0, 0, 0, 6}, {0xcac0d6, 0xcac0ce, 0xcac0c7, 0xcac0e8, 0xcab176, 0xcab73b}},  // 0x140b90e4e
    {{3980, 1, 5, 22, 18, 14, 0, 2, 0, 1, 0, 0, 0, 0, 6}, {0xcac106, 0xcac0fe, 0xcac0f9, 0xcac117, 0xcab176, 0xcab73b}},  // 0x140b90fd6
    {{3982, 1, 5, 16, 13, 14, 0, 4, 0, 1, 0, 0, 0, 0, 6}, {0xcac135, 0xcac12d, 0xcac128, 0xcac145, 0xcab176, 0xcab73b}},  // 0x140b9115e
    {{4008, 3, 5, 12, 10, 14, 0, 2, 0, 1, 0, 0, 0, 0, 6}, {0xcac164, 0xcac15c, 0xcac156, 0xcac175, 0xcab176, 0xcab73b}},  // 0x140b912e6
    {{4010, 3, 5, 10, 20, 14, 0, 7, 0, 1, 0, 0, 0, 0, 6}, {0xcac197, 0xcac18f, 0xcac188, 0xcac1ab, 0xcab176, 0xcab73b}},  // 0x140b9146e
    {{4012, 3, 5, 22, 18, 14, 0, 2, 0, 1, 0, 0, 0, 0, 6}, {0xcac1c9, 0xcac1c1, 0xcac1bc, 0xcac1dc, 0xcab176, 0xcab73b}},  // 0x140b915f6
    {{4014, 3, 5, 16, 13, 14, 0, 4, 0, 1, 0, 0, 0, 0, 6}, {0xcac1fa, 0xcac1f2, 0xcac1ed, 0xcac20c, 0xcab176, 0xcab73b}},  // 0x140b9177e
    {{4040, 0, 5, 12, 10, 14, 0, 2, 0, 1, 0, 0, 0, 0, 6}, {0xcac22b, 0xcac223, 0xcac21d, 0xcac23c, 0xcab176, 0xcab73b}},  // 0x140b91906
    {{4042, 0, 5, 10, 20, 14, 0, 7, 0, 1, 0, 0, 0, 0, 6}, {0xcac25e, 0xcac256, 0xcac24f, 0xcac272, 0xcab176, 0xcab73b}},  // 0x140b91a8e
    {{4044, 0, 5, 22, 18, 14, 0, 2, 0, 1, 0, 0, 0, 0, 6}, {0xcac290, 0xcac288, 0xcac283, 0xcac2a3, 0xcab176, 0xcab73b}},  // 0x140b91c16
    {{4046, 0, 5, 16, 13, 14, 0, 4, 0, 1, 0, 0, 0, 0, 6}, {0xcac2c3, 0xcac2ba, 0xcac2b4, 0xcac2d5, 0xcab176, 0xcab73b}},  // 0x140b91d9e
    {{4072, 2, 5, 12, 10, 14, 0, 2, 0, 1, 0, 0, 0, 0, 6}, {0xcac2f4, 0xcac2eb, 0xcac2e6, 0xcac304, 0xcab176, 0xcab73b}},  // 0x140b91f26
    {{4074, 2, 5, 10, 20, 14, 0, 7, 0, 1, 0, 0, 0, 0, 6}, {0xcac326, 0xcac31e, 0xcac317, 0xcac339, 0xcab176, 0xcab73b}},  // 0x140b920ae
    {{4076, 2, 5, 22, 18, 14, 0, 2, 0, 1, 0, 0, 0, 0, 6}, {0xcac357, 0xcac34f, 0xcac34a, 0xcac369, 0xcab176, 0xcab73b}},  // 0x140b92236
    {{4078, 2, 5, 16, 13, 14, 0, 4, 0, 1, 0, 0, 0, 0, 6}, {0xcac388, 0xcac380, 0xcac37a, 0xcac399, 0xcab176, 0xcab73b}},  // 0x140b923be
    {{4110, 0, 0, 15, 12, 0, 0, 0, 0, 5, 175, 0, 0, 0, 30}, {0xcac3b5, 0xcac3af, 0xcac3aa, 0xcac3c6, 0xcab223, 0xcaab1e}},  // 0x140b92546
    {{4150, 2, 3, 0, 0, 49, 7, 0, 0, 0, 175, 0, 0, 0, 20}, {0xcac3df, 0xcac3db, 0xcac3d5, 0xcac3f1, 0xcaab1e, 0xcaab1e}},  // 0x140b926c7
    {{4254, 1, 0, 10, 7, 0, 0, 0, 0, 8, 0, 0, 0, 0, 3}, {0xcac40d, 0xcac408, 0xcac404, 0xcac424, 0xcac411, 0xcaab1e}},  // 0x140b9284f
    {{4252, 3, 2, 0, 15, 36, 0, 4, 16, 0, 1, 0, 0, 0, 20}, {0xcac43f, 0xcac43a, 0xcac433, 0xcac449, 0xcab176, 0xcaab1e}},  // 0x140b929d7
    {{4294, 2, 0, 0, 3, 0, 0, 0, 0, 6, 52, 0, 0, 0, 30}, {0xcac461, 0xcac45b, 0xcac456, 0xcac471, 0xcab680, 0xcaab1e}},  // 0x140b92b5f
    {{4362, 3, 2, 0, 30, 51, 50, 10, 0, 9, 0, 0, 0, 0, 60}, {0xcac484, 0xcac47f, 0xcac47f, 0xcac48f, 0xcaac9d, 0xcaab1e}},  // 0x140b92ce3
    {{4374, 1, 0, 5, 5, 0, 0, 0, 32, 2, 24, 0, 0, 0, 80}, {0xcac4a4, 0xcac49e, 0xcac499, 0xcac4af, 0xcaace3, 0xcaab1e}},  // 0x140b92e6b
    {{4332, 3, 3, 0, 999, 52, 20, 0, 0, 0, 0, 0, 0, 0, 60}, {0xcac4be, 0xcac4ba, 0xcac4ba, 0xcac4ca, 0xcaad1d, 0xcaab1e}},  // 0x140b92fef
    {{4476, 2, 0, 16, 8, 0, 0, 0, 0, 2, 63, 0, 0, 0, 70}, {0xcac4e4, 0xcac4df, 0xcac4db, 0xcac4f1, 0xcaac40, 0xcaab1e}},  // 0x140b93177
    {{4478, 0, 0, 10, 10, 53, 15, 6, 0, 1, 26, 26, 0, 0, 50}, {0xcac50f, 0xcac509, 0xcac503, 0xcac52c, 0xcac51c, 0xcaaadf}},  // 0x140b932ff
    {{4508, 0, 0, 10, 10, 0, 15, 0, 0, 2, 10, 11, 0, 0, 90}, {0xcac542, 0xcac53c, 0xcac53c, 0xcac555, 0xcaac40, 0xcaab1e}},  // 0x140b93483
    {{4510, 1, 0, 30, 13, 0, 0, 0, 0, 2, 10, 11, 0, 0, 90}, {0xcac56a, 0xcac564, 0xcac53c, 0xcac57f, 0xcaac40, 0xcaab1e}},  // 0x140b9360b
    {{4512, 3, 5, 10, 15, 51, 50, 4, 0, 2, 10, 11, 0, 0, 90}, {0xcac598, 0xcac593, 0xcac58e, 0xcac5ac, 0xcaac40, 0xcaab1e}},  // 0x140b93793
    {{4514, 2, 0, 5, 10, 54, 3, 1, 0, 2, 10, 11, 0, 0, 90}, {0xcac5c6, 0xcac5c0, 0xcac5bc, 0xcac5d7, 0xcaac40, 0xcaab1e}},  // 0x140b9391b
    {{4528, 2, 3, 0, 0, 55, 2, 1, 0, 0, 0, 0, 0, 0, 70}, {0xcac5ee, 0xcac5e9, 0xcac5e5, 0xcac5f6, 0xcaab1e, 0xcaab1e}},  // 0x140b93a9c
    {{4608, 3, 3, 0, 30, 56, 0, 30, 0, 0, 0, 0, 0, 0, 70}, {0xcac607, 0xcac602, 0xcac602, 0xcac60f, 0xcaab1e, 0xcaab1e}},  // 0x140b93c19
    {{4664, 1, 0, 6, 3, 0, 0, 0, 0, 5, 43, 0, 0, 0, 90}, {0xcac625, 0xcac620, 0xcac61b, 0xcac62e, 0xcaaba8, 0xcaab1e}},  // 0x140b93da1
    {{4770, 0, 0, 0, 20, 57, 4, 5, 0, 2, 137, 141, 0, 0, 90}, {0xcac644, 0xcac63c, 0xcac635, 0xcac655, 0xcab592, 0xcab124}},  // 0x140b93f29
    {{4760, 3, 0, 20, 12, 23, 0, 5, 0, 2, 143, 0, 0, 0, 100}, {0xcac66a, 0xcac66a, 0xcac66a, 0xcac66a, 0xcaaea9, 0xcab124}},  // 0x140b940a2
    {{5002, 1, 5, 15, 8, 17, 10, 5, 0, 5, 43, 0, 0, 0, 100}, {0xcac66a, 0xcac66a, 0xcac66a, 0xcac66a, 0xcaaba8, 0xcaab1e}},  // 0x140b9421b
    {{5008, 3, 5, 10, 6, 17, 20, 4, 0, 5, 237, 0, 0, 0, 100}, {0xcac66a, 0xcac66a, 0xcac66a, 0xcac66a, 0xcaaba8, 0xcaab1e}},  // 0x140b94394
    {{5004, 2, 5, 6, 4, 17, 15, 8, 0, 5, 94, 0, 0, 0, 100}, {0xcac66a, 0xcac66a, 0xcac66a, 0xcac66a, 0xcaaba8, 0xcaab1e}},  // 0x140b9450d
    {{5006, 0, 5, 5, 15, 17, 30, 4, 0, 5, 55, 0, 0, 0, 100}, {0xcac66a, 0xcac66a, 0xcac66a, 0xcac66a, 0xcaaba8, 0xcaab1e}},  // 0x140b94686
    {{4936, 2, 0, 18, 9, 0, 0, 0, 0, 2, 0, 0, 10, 0, 90}, {0xcac66a, 0xcac66a, 0xcac66a, 0xcac66a, 0xcaaea9, 0xcab124}},  // 0x140b947ff
    {{4938, 2, 1, 30, 20, 0, 0, 0, 0, 9, 0, 235, 0, 0, 90}, {0xcac66a, 0xcac66a, 0xcac66a, 0xcac66a, 0xcaaea9, 0xcab30e}},  // 0x140b94978
    {{4940, 2, 2, 0, 11, 21, 25, 4, 0, 9, 25, 0, 0, 0, 90}, {0xcac66a, 0xcac66a, 0xcac66a, 0xcac66a, 0xcaaea9, 0xcac66c}},  // 0x140b94af1
    {{5122, 2, 2, 0, 20, 36, 0, 5, 16, 0, 1, 0, 0, 0, 20}, {0xcac66a, 0xcac66a, 0xcac66a, 0xcac66a, 0xcab176, 0xcaab1e}},  // 0x140b94c6a
    {{5124, 0, 5, 30, 30, 26, 30, 1, 0, 5, 165, 0, 0, 0, 70}, {0xcac66a, 0xcac66a, 0xcac66a, 0xcac66a, 0xcaaba8, 0xcaab1e}},  // 0x140b94de3
};
static_assert(sizeof(kRows) / sizeof(kRows[0]) == 168);

inline const char* Lit(std::uint32_t rva) { return GB_GP(const char, GB_IMAGE_BASE + rva); }

struct VectorCleanupGuard {
    bool armed = true;
    ~VectorCleanupGuard() {
        if (armed) sub_140b834f0();
    }
};

}  // namespace

void sub_140b84d00() {
    Vec_140dedbc0* vec = GB_G(Vec_140dedbc0*, 0x140d05030);
    GB_G(std::int32_t, 0x140df0f00) = 0;
    vec->cap = nullptr;
    vec->begin = nullptr;
    vec->end = nullptr;

    {
        VectorCleanupGuard guard;
        for (const InitRow& r : kRows) {
            bool b = true;
            std::int32_t a1 = r.v[0], a6 = r.v[1], a7 = r.v[2], a8 = r.v[3], a9 = r.v[4],
                         a10 = r.v[5], a11 = r.v[6], a12 = r.v[7], a13 = r.v[8], a14 = r.v[9],
                         a15 = r.v[10], a16 = r.v[11], a17 = r.v[12], a18 = r.v[13], a21 = r.v[14];
            sub_140b83700(&a1, Lit(r.s[0]), Lit(r.s[1]), Lit(r.s[2]), Lit(r.s[3]), &a6, &a7, &a8,
                          &a9, &a10, &a11, &a12, &a13, &a14, &a15, &a16, &a17, &a18, Lit(r.s[4]),
                          Lit(r.s[5]), &a21, &b);
        }
        guard.armed = false;
    }

    vec = GB_G(Vec_140dedbc0*, 0x140d05030);
    GB_G(std::int32_t, 0x140df0f00) = 0;
    VecEntry_140dedbc0* it = vec->begin;
    VecEntry_140dedbc0* end = vec->end;
    if (it == end) return;
    bool any = false;
    std::uint32_t sum = 0;
    for (; it != end; ++it) {
        if (it->flag_120) {
            any = it->flag_120;
            sum += static_cast<std::uint32_t>(it->value_04);
        }
    }
    if (any) GB_G(std::int32_t, 0x140df0f00) = static_cast<std::int32_t>(sum);
}

}  // namespace gt::audio

GB_HOOK(0x140b84d00, gt::audio::sub_140b84d00)
