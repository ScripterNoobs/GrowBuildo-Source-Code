/* stb_vorbis_growbuildo.c - Growbuildo-specific code found in the original
 * stb_vorbis region (counterpart of lua_growbuildo.c / cjson_growbuildo.c).
 *
 * For stb_vorbis v1.22 there is none: the 27 functions reachable from the
 * client's only entry (0x14031f8b0 = stb_vorbis_decode_filename, called by
 * the sound loader 0x1403183a0) all map to functions of the pristine
 * stb_vorbis.c v1.22; 14 are instruction-for-instruction identical to it
 * compiled with this toolchain (C, -O3 -DNDEBUG -flto), the others differ only
 * by LTO inlining/cloning, and every immediate constant and struct offset of
 * the original set occurs in the upstream build (third_party/stb_vorbis-SWAP.md
 * section 4).  The other 12 functions that function_origin.tsv labels
 * "stb_vorbis" (0x140315f50, 0x140316380, 0x140316720, 0x140316950,
 * 0x140316d30, 0x140317040, 0x140317200, 0x140317cb0, 0x140317dd0,
 * 0x140319960, 0x14031dfa0, 0x14031e020) are C++ app code (std::function
 * managers, sound-cache vectors/hash maps, OpenAL/SDL audio glue) and do not
 * belong to the library.  patches/stb_vorbis.patch is therefore empty.
 *
 * Kept as a (deliberately empty) translation unit so that a later finding has
 * an obvious home.
 */
typedef int gb_stb_vorbis_growbuildo_no_code;
