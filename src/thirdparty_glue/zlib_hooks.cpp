// zlib_hooks.cpp - GB_HOOK records that route EVERY function of the original
// zlib 1.4 code in Growbuildo.exe to the pristine upstream build in
// zlib_upstream.c (+ zlib_upstream_inffast.c, zlib_upstream_inftrees.c).
// The original was linked with -ffunction-sections and no LTO for zlib, so
// each function sits in its alphabetical .text$<name> slot, interleaved with
// curl/libstdc++ functions (0x140af2a10..0x140b6c7e8); function_origin.tsv
// classifies 58 of them as "curl".  The whole library is swapped at once:
// zlib has no mutable static state in this configuration, and every read-only
// table of the original is referenced only by the hooked functions.
// VA map and evidence: third_party/zlib-SWAP.md, third_party/zlib-map.tsv.
#include <gb/libswap.h>
#if GB_ZLIB_SWAP

#include "zlib.h"  // stock zconf.h: no Z_PREFIX, plain C names, extern "C" block
#include <gb/hook.hpp>

// ZLIB_INTERNAL functions and the entry points for static functions / clones
// defined in zlib_upstream.c (internal struct parameters are opaque here).
extern "C" {
// The *64 combine functions are always compiled into the library (zutil.h
// declares them for its own use); zlib.h only declares them for
// _LARGEFILE64_SOURCE builds.  z_off64_t is the same type zutil.h uses.
uLong adler32_combine64(uLong, uLong, z_off64_t);
uLong crc32_combine64(uLong, uLong, z_off64_t);
uLong crc32_combine_gen64(z_off64_t);
void _tr_init(void* s);
int _tr_tally(void* s, unsigned dist, unsigned lc);
void _tr_flush_block(void* s, char* buf, unsigned long stored_len, int last);
void _tr_flush_bits(void* s);
void _tr_align(void* s);
void _tr_stored_block(void* s, char* buf, unsigned long stored_len, int last);
void inflate_fast(z_streamp strm, unsigned start);
int inflate_table(int type, unsigned short* lens, unsigned codes, void** table, unsigned* bits,
                  unsigned short* work);
void inflate_fixed(void* state);
voidpf zcalloc(voidpf opaque, unsigned items, unsigned size);
void zcfree(voidpf opaque, voidpf ptr);

int gb_zlib_deflate_stored(void* s, int flush);  // block_state (enum) in eax
int gb_zlib_deflate_fast(void* s, int flush);
int gb_zlib_deflate_slow(void* s, int flush);
void gb_zlib_fill_window(void* s);
unsigned gb_zlib_longest_match(void* s, unsigned cur_match);
int gb_zlib_deflate_part0(z_streamp strm, int flush);
int gb_zlib_updatewindow(z_streamp strm, const Bytef* end, unsigned copy);
void gb_zlib_build_tree(void* s, void* desc);
void gb_zlib_compress_block(void* s, const void* ltree, const void* dtree);
void gb_zlib_pqdownheap_smallest(void* s, void* tree);
void gb_zlib_scan_tree(void* s, void* tree, int max_code);
void gb_zlib_send_tree(void* s, void* tree, int max_code);
}

// --- trees.c
GB_HOOK(0x140af2a10, _tr_align)
GB_HOOK(0x140af2b60, _tr_flush_bits)
GB_HOOK(0x140af2c00, _tr_flush_block)
GB_HOOK(0x140af3420, _tr_init)
GB_HOOK(0x140af3580, _tr_stored_block)
GB_HOOK(0x140af3740, _tr_tally)
GB_HOOK(0x140af5f00, gb_zlib_build_tree)            // build_tree (static)
GB_HOOK(0x140b02180, gb_zlib_compress_block)        // compress_block (static)
GB_HOOK(0x140b4e5e0, gb_zlib_pqdownheap_smallest)   // pqdownheap.constprop.0 (k = SMALLEST)
GB_HOOK(0x140b51aa0, gb_zlib_scan_tree)             // scan_tree (static)
GB_HOOK(0x140b56ba0, gb_zlib_send_tree)             // send_tree (static)

// --- adler32.c
GB_HOOK(0x140af4400, adler32)  // 8 bytes: mov r8d,r8d; jmp adler32_z
GB_HOOK(0x140af4410, adler32_combine)
GB_HOOK(0x140af44e0, adler32_combine64)
GB_HOOK(0x140af45b0, adler32_z)

// --- compress.c (compress2/compressBound are called by app code 0x1404a7550)
GB_HOOK(0x140b01f60, compress)
GB_HOOK(0x140b01fa0, compress2)
GB_HOOK(0x140b01fe0, compress2_z)
GB_HOOK(0x140b02120, compressBound)
GB_HOOK(0x140b02150, compressBound_z)
GB_HOOK(0x140b025d0, compress_z)

// --- crc32.c (crc32 is called by app code 0x14062dfe0)
GB_HOOK(0x140b052b0, crc32)  // 8 bytes: mov r8d,r8d; jmp crc32_z
GB_HOOK(0x140b052c0, crc32_combine)
GB_HOOK(0x140b05400, crc32_combine64)
GB_HOOK(0x140b05540, crc32_combine_gen)
GB_HOOK(0x140b055e0, crc32_combine_gen64)
GB_HOOK(0x140b05680, crc32_combine_op)
GB_HOOK(0x140b05700, crc32_z)
GB_HOOK(0x140b2ac40, get_crc_table)

// --- deflate.c
GB_HOOK(0x140b13890, deflate)
GB_HOOK(0x140b13940, gb_zlib_deflate_part0)         // deflate.part.0
GB_HOOK(0x140b15200, deflateBound)
GB_HOOK(0x140b15540, deflateBound_z)
GB_HOOK(0x140b157b0, deflateCopy)
GB_HOOK(0x140b15a90, deflateEnd)
GB_HOOK(0x140b15bb0, deflateGetDictionary)
GB_HOOK(0x140b15c90, deflateInit2_)
GB_HOOK(0x140b16060, deflateInit_)
GB_HOOK(0x140b16360, deflateParams)
GB_HOOK(0x140b16930, deflatePending)
GB_HOOK(0x140b169c0, deflatePrime)
GB_HOOK(0x140b16c80, deflateReset)
GB_HOOK(0x140b16ec0, deflateResetKeep)
GB_HOOK(0x140b17080, deflateSetDictionary)
GB_HOOK(0x140b173c0, deflateSetHeader)
GB_HOOK(0x140b17430, deflateTune)
GB_HOOK(0x140b174b0, deflateUsed)
GB_HOOK(0x140b17790, gb_zlib_deflate_fast)          // deflate_fast (static, configuration_table)
GB_HOOK(0x140b17dc0, gb_zlib_deflate_slow)          // deflate_slow (static, configuration_table)
GB_HOOK(0x140b18580, gb_zlib_deflate_stored)        // deflate_stored (static, configuration_table)
GB_HOOK(0x140b1d6d0, gb_zlib_fill_window)           // fill_window (static)
GB_HOOK(0x140b3a2f0, gb_zlib_longest_match)         // longest_match (static)

// --- inflate.c (inflate/inflateEnd/inflateInit_/inflateInit2_/inflateReset2 are
// called by app code 0x1404c13a0, 0x1405cee10, 0x14063bb20 and curl 0x140b175a0,
// 0x140b17520, 0x140b17650, 0x140b2b460, 0x140b2b4e0, 0x140b2b590, 0x140b38930)
GB_HOOK(0x140b33d40, inflate)
GB_HOOK(0x140b364c0, inflateCodesUsed)
GB_HOOK(0x140b36510, inflateCopy)
GB_HOOK(0x140b36760, inflateEnd)
GB_HOOK(0x140b367e0, inflateGetDictionary)
GB_HOOK(0x140b368a0, inflateGetHeader)
GB_HOOK(0x140b368f0, inflateInit2_)
GB_HOOK(0x140b369f0, inflateInit_)
GB_HOOK(0x140b36b80, inflateMark)
GB_HOOK(0x140b36bf0, inflatePrime)
GB_HOOK(0x140b36c90, inflateReset)
GB_HOOK(0x140b36e50, inflateReset2)
GB_HOOK(0x140b36f40, inflateResetKeep)
GB_HOOK(0x140b37000, inflateSetDictionary)
GB_HOOK(0x140b37110, inflateSync)
GB_HOOK(0x140b37480, inflateSyncPoint)
GB_HOOK(0x140b374e0, inflateUndermine)
GB_HOOK(0x140b37530, inflateValidate)
GB_HOOK(0x140b676b0, gb_zlib_updatewindow)          // updatewindow (static)

// --- inffast.c / inftrees.c
GB_HOOK(0x140b375c0, inflate_fast)
GB_HOOK(0x140b38900, inflate_fixed)
GB_HOOK(0x140b38d40, inflate_table)

// --- zutil.c
GB_HOOK(0x140b6c750, zError)
GB_HOOK(0x140b6c7a0, zcalloc)
GB_HOOK(0x140b6c7b0, zcfree)
GB_HOOK(0x140b6c7d0, zlibCompileFlags)
GB_HOOK(0x140b6c7e0, zlibVersion)

#endif  // GB_ZLIB_SWAP
