/* zlib_growbuildo.c - Growbuildo-specific code found in the original zlib
 * code (counterpart of lua_growbuildo.c / cjson_growbuildo.c).
 *
 * For zlib 1.4 there is none: all 79 functions of the original zlib objects
 * (adler32 compress crc32 deflate inffast inflate inftrees trees zutil) map
 * to upstream functions; 78 are instruction-for-instruction identical
 * (normalized disassembly) to the pristine sources compiled with the same
 * GCC 16.2 at -O3, and the 79th (inflateInit_, 0x140b369f0) differs only in
 * alias-analysis scheduling of the inlined inflateInit2_/inflateReset2 (it
 * matches upstream compiled with -fno-strict-aliasing up to one moved load).
 * All read-only data (crc_table, the braid tables, configuration_table,
 * _length_code/_dist_code, static trees, lenfix/distfix, z_errmsg, the
 * "1.4" version string, deflate_copyright/inflate_copyright) matches
 * upstream.  patches/zlib.patch is therefore empty.  The ABI adapters for
 * the static functions/clones (deflate.part.0, pqdownheap.constprop.0) are
 * not modifications and live in zlib_upstream.c.
 *
 * Kept as a (deliberately empty) translation unit so that a later finding
 * has an obvious home.
 */
typedef int gb_zlib_growbuildo_no_code;
