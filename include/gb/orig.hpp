// gb/orig.hpp - access to the ORIGINAL image from converted C++.
//
// Functions: every original function entry is a linker symbol
//   sub_<lowercase hex va>            (19,794 symbols, include/gb/orig_symbols.ld)
// Declare the prototype you need with C linkage in your .cpp and call it:
//   extern "C" int sub_14012d5c0(void* self, int id);
//   ... sub_14012d5c0(self, 3);
// Calls are rel32 (the new code is linked within 2 GiB of the image).  A call
// to sub_<va> of a function that is itself converted enters the original
// entry and is routed through its trampoline, so conversion order never matters.
//
// Runtime: libstdc++/libsupc++/libgcc/mingw-w64 functions that exist in the
// original image are bound to their ORIGINAL addresses by name
// (work/runtime_symbols.tsv, work/runtime_overrides.tsv), CRT/Win32 imports to
// the original import thunks / IAT slots (work/import_thunks.tsv).  Nothing
// from libstdc++.a, libgcc.a or the CRT is linked a second time (-nostdlib):
// operator new/delete, exceptions, the personality routine and the heap are
// the original instances.  A name the original does not contain fails at link
// time ("undefined reference") - then do it differently (see CONVENTIONS.md).
//
// Data: original globals are reached by VA, but NEVER as an integer constant
// cast to a pointer: Windows relocates this image (ASLR), so every address is
// formed RIP-relative from the linker symbol gb_image_base (== image base).
// GB_G / GB_GP / GB_FNP below do exactly that.  Data tables in new code that
// hold pointers get base relocations from the linker automatically.
#pragma once
#include <cstddef>
#include <cstdint>
#include <type_traits>

#define GB_IMAGE_BASE 0x140000000ull

extern "C" char gb_image_base[];  // provided by the link script at the image base

// Pointer of type T* to original VA (RIP-relative, relocation-safe).
#define GB_GP(T, VA) \
    (reinterpret_cast<T*>(::gb_image_base + (static_cast<std::uint64_t>(VA) - GB_IMAGE_BASE)))
// Lvalue of type T at original VA.   GB_G(int, 0x140b9b120) = 3;
#define GB_G(T, VA) (*GB_GP(T, VA))
// Typed pointer to an original function by VA (prefer an extern "C" sub_<va>
// declaration; this is for one-off uses such as comparing callbacks):
//   GB_FNP(int(void*), 0x140012340)
#define GB_FNP(SIG, VA) (reinterpret_cast<std::add_pointer_t<SIG>>(GB_GP(char, VA)))

// Convert between a runtime address and its original (link-time) VA, e.g. to
// compare a pointer read from a structure with a documented VA.
#define GB_RUNTIME_TO_VA(P) \
    (reinterpret_cast<std::uintptr_t>(P) - reinterpret_cast<std::uintptr_t>(::gb_image_base) + GB_IMAGE_BASE)

// Field access on an opaque object by observed offset (prefer a struct from
// include/gt/types_<subsystem>.hpp once its layout is owned there).
#define GB_FIELD(T, BASE, OFF) \
    (*reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(BASE) + (OFF)))

// Original vtable slot call: GB_VCALL(int(void*, int), obj, 0x18)(obj, 1)
#define GB_VCALL(SIG, OBJ, SLOT_OFF) \
    (*reinterpret_cast<const std::add_pointer_t<SIG>*>(*reinterpret_cast<const std::uintptr_t*>(OBJ) + (SLOT_OFF)))
