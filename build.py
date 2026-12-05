"""Growbuildo hybrid hook-linker build.

    python -I build.py                 full build -> out/Growbuildo-gb.exe, out/hooks.json
    python -I build.py --check FILE    compile one source and check that every
                                       symbol it needs resolves (no link, no exe)
    python -I build.py --list-hooks    print hooks found in compiled objects

Pipeline
  1. out/base.exe  - byte-identical original image, produced by a COPY of
     rebuild-asm (work/base-build, never the release directory) and checked
     against the pristine SHA-256.
  2. Generated linker inputs in out/gen/: gb.ld (fixed-VA layout after the
     last base section; every original function VA as sub_<va>, matched
     runtime names, import thunks and __imp_ IAT slots defined
     SECTION-RELATIVE so that ld emits base relocations for absolute
     references to them), tramps.S (one ABI-preserving trampoline per active
     hook + import stubs).  include/gb/orig_symbols.ld is the reference list.
  3. Compile src/**/*.cpp|*.c (incremental, parallel) into out/obj/.
  4. ld -nostdlib --dynamicbase against the original symbols only.
  5. PE patcher: append .gbtext/.gbrdata/.gbdata/.gbmeta to a copy of base.exe,
     write jmp rel32 at each hooked entry, put the sorted exception directory
     (original + new .pdata) and the merged base relocation directory
     (original minus entries under patched bytes + new code) in .gbmeta, keep
     DllCharacteristics (DYNAMIC_BASE: Windows relocates this EXE anyway, so
     new code must be relocatable), fix SizeOfImage/SizeOfCode/
     SizeOfInitializedData and the checksum.
Hooks listed in work/disabled_hooks.txt are compiled and linked but neither
trampolined nor patched.  Debug options: --extra-src DIR (overlay whose hooks
replace same-VA hooks), --tramp-mode plain|direct (no ABI preservation).
"""
import argparse
import bisect
import concurrent.futures
import csv
import hashlib
import json
import msvcrt
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.dont_write_bytecode = True
ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT / "tools"))
from gbpe import PE, Coff, align  # noqa: E402

RELEASE = Path("C:/Users/SelahattinGT/Downloads/Growbuildo-windows-x64-release/windows-x64")
REBUILD = RELEASE / "rebuild-asm"
FUNCS_TSV = REBUILD / "ida-full/functions.tsv"
TC = Path("C:/Users/SelahattinGT/gb-toolchain/wl162r3/mingw64/bin")
GXX, GCC, LD, OBJDUMP, NM = (TC / n for n in ("g++.exe", "gcc.exe", "ld.exe", "objdump.exe", "nm.exe"))
PRISTINE = "bde3a7c2f74e68b7c21532c177f72453bf085b40b28d8ac1709760b0748f33b4"
OUT = ROOT / "out"
OBJ = OUT / "obj"
GEN = OUT / "gen"
WORK = ROOT / "work"
DISABLED = WORK / "disabled_hooks.txt"
IMAGE_BASE = 0x140000000
TEXT_HI = 0x140b9b000

TP = ROOT / "third_party"
INCLUDES = [ROOT / "include"]
SYSTEM_INCLUDES = [
    TP / "sdl2/SDL2-2.32.10-mingw/x86_64-w64-mingw32/include",
    TP / "boost/boost-1.92.0",
    TP / "lua/lua-5.4.8/src",
    TP / "zlib/zlib-1.4",
    TP / "cjson/cJSON-1.7.10",
    TP / "enet/zpl-v2.7.3/include",
    TP / "curl/curl-8.23.0/include",
    TP / "stb/stb-6b5799bae8",
]
COMMON = ["-O2", "-fno-strict-aliasing", "-fwrapv", "-fno-delete-null-pointer-checks",
          "-ffunction-sections", "-fno-math-errno", "-DNDEBUG", "-mcmodel=small", "-fno-ident",
          "-fno-stack-protector", "-D_WIN32_WINNT=0x0A00", "-Wall", "-Wno-unused-function",
          "-Werror=return-type"]
CXXFLAGS = ["-std=gnu++20"] + COMMON
CFLAGS = ["-std=gnu17", "-Werror=implicit-function-declaration"] + COMMON
SECTION_ALIGN = 0x1000
FILE_ALIGN = 0x200
FRAME = 0x148  # trampoline frame; == 8 (mod 16) so the impl call is 16-aligned


def log(*a):
    print(*a, flush=True)


def sha(b):
    return hashlib.sha256(b).hexdigest()


def run(cmd, **kw):
    return subprocess.run([str(c) for c in cmd], capture_output=True, text=True, errors="replace", **kw)


class BuildLock:
    """Inter-process lock so parallel converter agents never interleave full builds."""

    def __init__(self, path):
        self.path = path

    def __enter__(self):
        self.path.parent.mkdir(parents=True, exist_ok=True)
        self.f = open(self.path, "a+")
        deadline = time.monotonic() + 3600
        while True:
            try:
                msvcrt.locking(self.f.fileno(), msvcrt.LK_NBLCK, 1)
                return self
            except OSError:
                if time.monotonic() > deadline:
                    raise RuntimeError("could not acquire build lock " + str(self.path))
                time.sleep(1)

    def __exit__(self, *a):
        try:
            self.f.seek(0)
            msvcrt.locking(self.f.fileno(), msvcrt.LK_UNLCK, 1)
        finally:
            self.f.close()


# ------------------------------------------------------------------ base image
def ensure_base():
    base = OUT / "base.exe"
    if base.exists() and sha(base.read_bytes()) == PRISTINE:
        return base
    OUT.mkdir(exist_ok=True)
    note = OUT / "base.txt"
    bb = WORK / "base-build"
    try:
        if not (bb / "build.py").exists():
            bb.mkdir(parents=True, exist_ok=True)
            for n in ("build.py", "layout.json"):
                shutil.copyfile(REBUILD / n, bb / n)
            for d in ("text", "functions", "shaders", "preserved", "tools"):
                shutil.copytree(REBUILD / d, bb / d, dirs_exist_ok=True)
        if base.exists():
            base.unlink()
        receipt_dir = bb / ".build"
        if receipt_dir.exists():
            shutil.rmtree(receipt_dir)
        r = run([sys.executable, "-I", "build.py", "--output", base, "--check-original", "--jobs", "8"], cwd=bb)
        if r.returncode:
            raise RuntimeError(r.stdout + r.stderr)
        note.write_text("base.exe was produced by a copy of rebuild-asm/build.py (work/base-build) "
                        "with --check-original; SHA-256 " + PRISTINE + "\n")
    except Exception as e:  # documented fallback
        shutil.copyfile(RELEASE / "Growbuildo-rebuilt.exe", base)
        note.write_text("rebuild-asm build failed (" + str(e)[:400] + "); copied Growbuildo-rebuilt.exe\n")
    if sha(base.read_bytes()) != PRISTINE:
        raise RuntimeError("base.exe is not the pristine image")
    return base


# ------------------------------------------------------------------ symbols
_FUNCS = None


def original_functions():
    global _FUNCS
    if _FUNCS is None:
        rows = []
        with FUNCS_TSV.open(encoding="utf-8") as f:
            for r in csv.DictReader(f, delimiter="\t"):
                rows.append((int(r["start_va"], 16), int(r["end_va_exclusive"], 16)))
        rows.sort()
        _FUNCS = rows
    return _FUNCS


def read_tsv(path):
    if not path.exists():
        return []
    with path.open(encoding="utf-8") as f:
        return list(csv.DictReader(f, delimiter="\t"))


def symbol_table(base_pe):
    """name -> VA for everything new code may bind to; plus import stubs to generate."""
    syms = {}
    for s, e in original_functions():
        syms[f"sub_{s:x}"] = s
    for r in read_tsv(WORK / "runtime_symbols.tsv"):
        syms.setdefault(r["name"], int(r["va"], 16))
    for r in read_tsv(WORK / "runtime_overrides.tsv"):
        syms[r["name"]] = int(r["va"], 16)
    stubs = []
    for dll, nm, rva in base_pe.imports():
        syms["__imp_" + nm] = IMAGE_BASE + rva
    for r in read_tsv(WORK / "import_thunks.tsv"):
        if r["thunk_va"]:
            syms.setdefault(r["name"], int(r["thunk_va"], 16))
        elif r["name"] not in syms and r["name"] not in stubs                 and re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", r["name"]):
            stubs.append(r["name"])
    syms["__ImageBase"] = IMAGE_BASE
    syms["__image_base__"] = IMAGE_BASE
    syms["gb_image_base"] = IMAGE_BASE  # GB_G/GB_GP anchor (include/gb/orig.hpp)
    return syms, stubs


def write_if_changed(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    if path.exists() and path.read_text(encoding="utf-8") == text:
        return False
    path.write_text(text, encoding="utf-8", newline="\n")
    return True


def gen_symbols_ld(syms):
    """Reference copy (absolute values) for converters: include/gb/orig_symbols.ld."""
    lines = ["/* generated by build.py - original image symbols (reference list; the link",
             "   script defines the same names section-relative so that ld emits base",
             "   relocations for absolute references to them). */"]
    for n, va in sorted(syms.items(), key=lambda kv: (kv[1], kv[0])):
        lines.append(f"PROVIDE({n} = 0x{va:x});")
    text = "\n".join(lines) + "\n"
    write_if_changed(GEN / "orig_symbols.ld", text)
    write_if_changed(ROOT / "include/gb/orig_symbols.ld", text)


def gen_link_script(new_va, syms):
    # Original symbols are assigned INSIDE the .gbtext statement, before any
    # input section, as ". - distance".  That makes them section-relative:
    # ld then emits base relocations for ADDR64 references to them (function
    # pointer tables, typeinfo in LSDAs, hook records) and the image stays
    # relocatable - Windows relocates this EXE even without DYNAMIC_BASE.
    provides = "\n".join(f"    PROVIDE({n} = . - 0x{new_va - va:x});"
                          for n, va in sorted(syms.items(), key=lambda kv: (kv[1], kv[0])))
    s = f"""/* generated by build.py */
SECTIONS
{{
  .gbtext 0x{new_va:x} :
  {{
{provides}
    *(.text$gbtramp*)
    *(.text) *(.text$*) *(.text.*)
  }}
  .gbrdata ALIGN(0x{SECTION_ALIGN:x}) :
  {{
    *(.rdata) *(.rdata$*) *(.rodata) *(.rodata.*) *(.gcc_except_table) *(.gcc_except_table.*)
    . = ALIGN(8);
    __gb_hook_start = .;
    KEEP(*(.gbhook))
    __gb_hook_end = .;
    . = ALIGN(4);
    *(.xdata) *(.xdata$*) *(.xdata.*)
    . = ALIGN(4);
    __gb_pdata_start = .;
    *(.pdata) *(.pdata$*) *(.pdata.*)
    __gb_pdata_end = .;
  }}
  .gbdata ALIGN(0x{SECTION_ALIGN:x}) :
  {{
    *(.data) *(.data$*) *(.data.*)
    __gb_bss_start = .;
    *(.bss) *(.bss$*) *(.bss.*) *(COMMON)
    __gb_bss_end = .;
  }}
  .reloc ALIGN(0x{SECTION_ALIGN:x}) :
  {{
    *(.reloc)
  }}
  /DISCARD/ :
  {{
    *(.rdata$zzz) *(.debug*) *(.drectve) *(.note*) *(.comment) *(.gnu.lto*) *(.llvm*)
  }}
}}
"""
    write_if_changed(GEN / "gb.ld", s)


# ------------------------------------------------------------------ compile
def sources():
    return [p for p in sorted((ROOT / "src").rglob("*"))
            if p.is_file() and p.suffix in (".cpp", ".c", ".S")]


def obj_for(src):
    try:
        rel = src.relative_to(ROOT / "src").as_posix()
    except ValueError:  # --extra-src overlay outside src/
        rel = "extra__" + hashlib.sha256(str(src).encode()).hexdigest()[:8] + "__" + src.name
    return OBJ / (rel.replace("/", "__") + ".o")


# Extra flags for sources under a src/ subdirectory (library swaps whose pristine
# sources rely on their own -I).  curl: lib/curlx/*.h etc. include "curl_setup.h"
# relative to lib/ (CMake passes -I lib); -iquote keeps that search path out of
# every other translation unit (third_party/curl-SWAP.md).
DIR_FLAGS = {
    "thirdparty_glue/curl_upstream": ["-iquote" + str(TP / "curl/curl-8.23.0/lib")],
}


def compile_cmd(src, obj):
    if src.suffix == ".cpp":
        cc, fl = GXX, CXXFLAGS
    else:
        cc, fl = GCC, CFLAGS
    inc = [f"-I{p}" for p in INCLUDES] + [f"-isystem{p}" for p in SYSTEM_INCLUDES if p.exists()]
    try:
        rel = src.relative_to(ROOT / "src").parent.as_posix()
    except ValueError:
        rel = ""
    for d, extra in DIR_FLAGS.items():
        if rel == d or rel.startswith(d + "/"):
            inc += extra
    return [cc, *fl, *inc, "-MMD", "-MF", str(obj) + ".d", "-c", str(src), "-o", str(obj)]


def needs_build(obj, cmd):
    stamp = Path(str(obj) + ".cmd")
    key = sha(" ".join(map(str, cmd)).encode())
    if not obj.exists() or not stamp.exists() or stamp.read_text() != key:
        return True
    t = obj.stat().st_mtime
    dep = Path(str(obj) + ".d")
    if not dep.exists():
        return True
    text = dep.read_text(errors="replace").replace("\\\n", " ")
    for tok in re.split(r"(?<!\\)\s+", text.split(": ", 1)[-1]):
        if not tok:
            continue
        p = Path(tok.replace("\\ ", " "))
        try:
            if p.stat().st_mtime > t:
                return True
        except OSError:
            return True
    return False


def compile_one(src, obj, force=False):
    obj.parent.mkdir(parents=True, exist_ok=True)
    cmd = compile_cmd(src, obj)
    if not force and not needs_build(obj, cmd):
        return src, True, ""
    r = run(cmd)
    if r.returncode:
        return src, False, r.stdout + r.stderr
    Path(str(obj) + ".cmd").write_text(sha(" ".join(map(str, cmd)).encode()))
    return src, True, r.stderr


def compile_all(jobs, extra=()):
    srcs = sources() + list(extra)
    objs, failed = [], []
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        for s, ok, msg in pool.map(lambda s: compile_one(s, obj_for(s)), srcs):
            if not ok:
                failed.append((s, msg))
            elif msg.strip():
                log(msg.strip())
            objs.append(obj_for(s))
    if failed:
        for s, m in failed:
            log(f"COMPILE FAILED {s}:\n{m}")
        raise SystemExit(2)
    keep = {o.name for o in objs}
    for o in OBJ.glob("*.o"):
        if o.name not in keep:
            for ext in ("", ".d", ".cmd"):
                Path(str(o) + ext).unlink(missing_ok=True)
    return objs


# ------------------------------------------------------------------ object inspection
FORBIDDEN_SECTIONS = (".ctors", ".dtors", ".CRT$", ".tls", ".init_array", ".fini_array")


def inspect_object(path):
    c = Coff(path.read_bytes(), path.name)
    hooks, errors, defined, undefined = [], [], set(), set()
    for s in c.symbols.values():
        if s.sclass == 2:
            if s.secnum > 0:
                defined.add(s.name)
            elif s.secnum == 0 and s.value == 0:
                undefined.add(s.name)
    for d in defined:
        if re.fullmatch(r"sub_[0-9a-f]+|gbtramp_.*|gb_link_anchor", d):
            errors.append(f"{path.name}: defines reserved symbol {d}")
    for sec in c.sections:
        if any(sec.name.startswith(f) for f in FORBIDDEN_SECTIONS) and sec.size:
            errors.append(f"{path.name}: section {sec.name} - dynamic initialisers / TLS are never "
                          f"run for new code; use constant initialisation")
        if sec.name != ".gbhook":
            continue
        data = sec.data
        if len(data) % 32:
            errors.append(f"{path.name}: .gbhook size {len(data)} is not a multiple of 32")
            continue
        relsym = {}
        for off, si, ty in sec.relocs:
            sym = c.symbols[si]
            name = sym.name
            if sym.sclass == 3 and sym.value == 0 and sym.secnum > 0:  # section symbol + addend
                addend = struct.unpack_from("<Q", data, off)[0]
                for cand in c.symbols.values():
                    if cand.secnum == sym.secnum and cand.value == addend and cand.sclass in (2, 3)                             and not cand.name.startswith("."):
                        name = cand.name
                        break
            relsym[off] = name
        names = {s.value: s.name for s in c.symbols.values() if s.secnum == sec.index and s.sclass == 2}
        for i in range(0, len(data), 32):
            va, kind, magic, _, _ = struct.unpack_from("<QIIQQ", data, i)
            if magic != 0x4B484247 or kind > 2:
                errors.append(f"{path.name}: malformed hook record at +{i}")
                continue
            hooks.append(dict(va=va, kind=kind, record=names.get(i, f"?{i}"),
                              impl_reloc=relsym.get(i + 16, "?"), object=path.name))
    return hooks, errors, defined, undefined


def read_disabled(path=None):
    out = set()
    path = Path(path) if path else DISABLED
    if path.exists():
        for line in path.read_text(encoding="utf-8").splitlines():
            line = line.split("#", 1)[0].strip()
            if line:
                out.add(int(line, 16))
    return out


# ------------------------------------------------------------------ patch-safety guard
def branch_targets(base):
    """Direct branch/call targets inside .text of base.exe (cached per base SHA)."""
    cache = OUT / "cache" / ("branch_targets_" + PRISTINE[:16] + ".json")
    if cache.exists():
        return set(json.loads(cache.read_text()))
    cache.parent.mkdir(parents=True, exist_ok=True)
    r = subprocess.run([str(OBJDUMP), "-d", "--no-show-raw-insn", "-j", ".text", str(base)],
                       capture_output=True, text=True, errors="replace")
    tg = set()
    rx = re.compile(r"\t(j[a-z]+|call|loop[a-z]*|jrcxz|jecxz)\s+(?:0x)?([0-9a-f]+)\s*$")
    for line in r.stdout.splitlines():
        m = rx.search(line)
        if m:
            tg.add(int(m.group(2), 16))
    cache.write_text(json.dumps(sorted(tg)))
    return tg


def hook_room(va, base_pe, tgt):
    """Bytes available at the entry for the jump; raises if unsafe."""
    funcs = original_functions()
    starts = [s for s, _ in funcs]
    i = bisect.bisect_left(starts, va)
    if i >= len(starts) or starts[i] != va:
        raise RuntimeError(f"hook 0x{va:x}: not an original function start (functions.tsv)")
    end = funcs[i][1]
    nxt = starts[i + 1] if i + 1 < len(starts) else TEXT_HI
    room = end - va
    if room < 5:
        for b in base_pe.read(end - IMAGE_BASE, nxt - end):
            if b not in (0x90, 0xCC):
                break
            room += 1
    if room < 5:
        raise RuntimeError(f"hook 0x{va:x}: only {room} bytes before the next function; cannot patch")
    for t in range(va + 1, va + 5):
        if t in tgt:
            raise RuntimeError(f"hook 0x{va:x}: a branch targets 0x{t:x} inside the patched entry bytes")
    return room


# ------------------------------------------------------------------ trampolines
GPR = [("rax", 0xA0), ("rcx", 0xA8), ("rdx", 0xB0), ("r8", 0xB8), ("r9", 0xC0), ("r10", 0xC8), ("r11", 0xD0)]


def gen_tramps(hooks, stubs, mode="full"):
    L = ["# generated by build.py: hook trampolines and import stubs",
         "\t.section .text$gbtramp_0anchor,\"x\"", "\t.globl gb_link_anchor", "gb_link_anchor:", "\tret"]
    for h in hooks:
        va, kind, rec = h["va"], h["kind"], h["record"]
        n = f"gbtramp_{va:x}"
        if mode == "plain":  # debug only: no register preservation, no argument copy
            L += [f"\t.section .text$gbtramp_{va:x},\"x\"", "\t.p2align 4", f"\t.globl {n}", f"{n}:",
                  f"\tjmp *{rec}+16(%rip)"]
            continue
        if mode == "direct":  # debug only: rel32 jump to the impl symbol (must be global)
            L += [f"\t.section .text$gbtramp_{va:x},\"x\"", "\t.p2align 4", f"\t.globl {n}", f"{n}:",
                  f"\tjmp {h['impl_reloc']}"]
            continue
        L += [f"\t.section .text$gbtramp_{va:x},\"x\"", "\t.p2align 4", f"\t.globl {n}",
              f"\t.def {n}; .scl 2; .type 32; .endef", f"\t.seh_proc {n}", f"{n}:",
              f"\tsubq ${FRAME:#x}, %rsp", f"\t.seh_stackalloc {FRAME:#x}", "\t.seh_endprologue"]
        for r, o in GPR:
            L.append(f"\tmovq %{r}, {o:#x}(%rsp)")
        for i in range(6):
            L.append(f"\tmovups %xmm{i}, {0xE0 + 16 * i:#x}(%rsp)")
        for i in range(16):  # forward stack-passed arguments 5..20
            L.append(f"\tmovq {FRAME + 0x28 + 8 * i:#x}(%rsp), %rax")
            L.append(f"\tmovq %rax, {0x20 + 8 * i:#x}(%rsp)")
        L.append("\tmovq 0xa0(%rsp), %rax")
        L.append(f"\tcall *{rec}+16(%rip)")
        for r, o in GPR:
            if not (r == "rax" and kind == 1):
                L.append(f"\tmovq {o:#x}(%rsp), %{r}")
        for i in range(6):
            if not (i == 0 and kind == 2):
                L.append(f"\tmovups {0xE0 + 16 * i:#x}(%rsp), %xmm{i}")
        L += [f"\taddq ${FRAME:#x}, %rsp", "\tret", "\t.seh_endproc"]
    for nm in stubs:
        L += [f"\t.section .text$gbstub_{nm},\"x\"", "\t.p2align 3", f"\t.globl {nm}", f"{nm}:",
              f"\tjmp *__imp_{nm}(%rip)", "\tnop", "\tnop"]
    path = GEN / "tramps.S"
    write_if_changed(path, "\n".join(L) + "\n")
    obj = GEN / "tramps.o"
    r = run([GCC, "-c", "-x", "assembler", str(path), "-o", str(obj)])
    if r.returncode:
        raise RuntimeError("tramps.S: " + r.stdout + r.stderr)
    return obj


# ------------------------------------------------------------------ PE patch
def pe_checksum(data, csum_off):
    padded = bytes(data) + (b"\0" if len(data) & 1 else b"")
    total = 0
    words = memoryview(padded).cast("H")
    skip = (csum_off // 2, csum_off // 2 + 1)
    total = sum(words) - words[skip[0]] - words[skip[1]]
    while total >> 16:
        total = (total & 0xFFFF) + (total >> 16)
    return (total + len(data)) & 0xFFFFFFFF


def parse_map(path):
    syms = {}
    rx = re.compile(r"^\s+0x([0-9a-f]{8,16})\s+([A-Za-z_.$?@][^\s=]*)(?:\s*=.*)?\s*$")
    for line in path.read_text(errors="replace").splitlines():
        m = rx.match(line)
        if m:
            syms.setdefault(m.group(2), int(m.group(1), 16))
    return syms


def parse_relocs(pe, rva, size):
    """Base relocation directory -> sorted list of (rva, type), padding dropped."""
    out = []
    data = pe.read(rva, size) if size else b""
    pos = 0
    while pos + 8 <= len(data):
        page, bsize = struct.unpack_from("<II", data, pos)
        if bsize < 8:
            break
        for i in range(8, bsize, 2):
            e, = struct.unpack_from("<H", data, pos + i)
            t, off = e >> 12, e & 0xFFF
            if t:
                out.append((page + off, t))
        pos += bsize
    return out


def build_relocs(entries):
    blocks = bytearray()
    pages = {}
    for r, t in sorted(set(entries)):
        pages.setdefault(r & ~0xFFF, []).append((t << 12) | (r & 0xFFF))
    for page in sorted(pages):
        es = pages[page]
        if len(es) % 2:
            es.append(0)  # IMAGE_REL_BASED_ABSOLUTE padding
        blocks += struct.pack("<II", page, 8 + 2 * len(es)) + struct.pack(f"<{len(es)}H", *es)
    return bytes(blocks)


def patch_image(base_path, linked_path, hooks, out_path):
    base = PE(base_path.read_bytes())
    lk = PE(linked_path.read_bytes())
    allowed = (".gbtext", ".gbrdata", ".gbdata")
    extra = [s.name for s in lk.sections
             if s.name not in allowed + (".reloc",) and (s.vsize or s.rawsize)]
    if extra:
        raise RuntimeError(f"linked image has unexpected sections {extra}: TLS, constructors, "
                           "imports and auto-import are not supported in new code")
    secs = {s.name: s for s in lk.sections}
    new_rva = align(base.size_of_image, SECTION_ALIGN)
    if secs[".gbtext"].rva != new_rva:
        raise RuntimeError("link script VA mismatch")
    syms = parse_map(linked_path.with_suffix(".map"))
    # ---- exception directory: original + new .pdata, sorted
    ps, pe_ = syms["__gb_pdata_start"], syms["__gb_pdata_end"]
    new_pdata = lk.read(ps - IMAGE_BASE, pe_ - ps)
    if len(new_pdata) % 12:
        raise RuntimeError("new .pdata size not a multiple of 12")
    erva, esize = base.dd(3)
    old = base.read(erva, esize)
    entries = [struct.unpack_from("<III", old, i) for i in range(0, esize, 12)]
    entries += [struct.unpack_from("<III", new_pdata, i) for i in range(0, len(new_pdata), 12)]
    entries = sorted(set(entries))
    for x, y in zip(entries, entries[1:]):
        if x[1] > y[0]:
            raise RuntimeError(f"overlapping .pdata entries {x} {y}")
    exc_blob = b"".join(struct.pack("<III", *e) for e in entries)
    # ---- entry patches (computed first: original relocations under them are dropped)
    text = base.section(".text")
    patches = []
    for h in hooks:
        va = h["va"]
        tramp = syms[f"gbtramp_{va:x}"]
        rel = tramp - (va + 5)
        if not -(1 << 31) <= rel < (1 << 31):
            raise RuntimeError(f"hook 0x{va:x}: trampoline out of rel32 range")
        patch = b"\xE9" + struct.pack("<i", rel)
        if len(patch) > h["room"]:
            raise RuntimeError(f"hook 0x{va:x}: {len(patch)}-byte jump does not fit ({h['room']})")
        patches.append((va - IMAGE_BASE, patch))
        h["tramp_va"] = tramp
        h["impl_va"] = syms.get(h["impl_reloc"])
        h["patch"] = patch.hex()
    # ---- base relocations: original (minus entries under patched bytes) + new code
    rrva, rsize = base.dd(5)
    orig_rel = parse_relocs(base, rrva, rsize)
    size_of = {10: 8, 3: 4, 2: 2, 1: 2}
    spans = sorted((r, r + len(p)) for r, p in patches)
    starts = [x for x, _ in spans]
    dropped = []
    kept = []
    for r, t in orig_rel:
        i = bisect.bisect_right(starts, r + size_of.get(t, 8) - 1) - 1
        if i >= 0 and r < spans[i][1] and r + size_of.get(t, 8) > spans[i][0]:
            dropped.append(r)
            continue
        kept.append((r, t))
    new_rel = []
    if ".reloc" in secs:
        lr = secs[".reloc"]
        new_rel = parse_relocs(lk, lr.rva, lr.vsize)
        bad = [r for r, t in new_rel if r < new_rva]
        if bad:
            raise RuntimeError(f"linked relocations outside the new sections: {bad[:4]}")
    reloc_blob = build_relocs(kept + new_rel)

    out = bytearray(base.data)
    pe = PE(out)
    present = [n for n in allowed if n in secs]
    last_end = max(secs[n].rva + secs[n].vsize for n in present)
    meta_rva = align(last_end, SECTION_ALIGN)
    exc_off = 0
    rel_off = align(len(exc_blob), 16)
    meta = exc_blob + b"\0" * (rel_off - len(exc_blob)) + reloc_blob
    new_secs = []
    for name in present:
        sct = secs[name]
        raw = bytes(lk.data[sct.rawptr:sct.rawptr + min(sct.rawsize, sct.vsize)]) if sct.rawsize else b""
        chars = {".gbtext": 0x60000020, ".gbrdata": 0x40000040, ".gbdata": 0xC0000040}[name]
        new_secs.append((name, sct.rva, sct.vsize, raw, chars))
    new_secs.append((".gbmeta", meta_rva, len(meta), meta, 0x40000040))
    if pe.size_of_headers - (pe.sec_off + 40 * pe.nsec) < 40 * len(new_secs):
        raise RuntimeError("no room for new section headers")
    fpos = align(len(out), FILE_ALIGN)
    out.extend(b"\0" * (fpos - len(out)))
    size_code = size_init = 0
    for i, (name, rva, vsize, raw, chars) in enumerate(new_secs):
        rawsize = align(len(raw), FILE_ALIGN)
        hdr = pe.sec_off + 40 * (pe.nsec + i)
        out[hdr:hdr + 40] = struct.pack("<8sIIIIIIHHI", name.encode(), vsize, rva, rawsize,
                                        fpos if rawsize else 0, 0, 0, 0, 0, chars)
        out.extend(raw + b"\0" * (rawsize - len(raw)))
        fpos += rawsize
        if chars & 0x20:
            size_code += rawsize
        else:
            size_init += rawsize
    struct.pack_into("<H", out, pe.coff + 2, pe.nsec + len(new_secs))
    o = pe.opt
    soc, soid = struct.unpack_from("<II", out, o + 4)
    struct.pack_into("<II", out, o + 4, soc + size_code, soid + size_init)
    end = max(rva + vsize for _, rva, vsize, _, _ in new_secs)
    struct.pack_into("<I", out, o + 56, align(end, SECTION_ALIGN))
    # DllCharacteristics stay as in the original (DYNAMIC_BASE, HIGH_ENTROPY_VA, NX):
    # new code is fully relocatable through the merged base relocations.
    struct.pack_into("<II", out, pe.dd_off + 8 * 3, meta_rva + exc_off, len(exc_blob))
    struct.pack_into("<II", out, pe.dd_off + 8 * 5, meta_rva + rel_off, len(reloc_blob))
    for r, patch in patches:
        off = text.rawptr + (r - text.rva)
        out[off:off + len(patch)] = patch
    struct.pack_into("<I", out, o + 64, 0)
    struct.pack_into("<I", out, o + 64, pe_checksum(out, o + 64))
    tmp = out_path.with_suffix(".tmp")
    tmp.write_bytes(out)
    os.replace(tmp, out_path)
    return dict(new_sections=[dict(name=n, va=f"0x{IMAGE_BASE + r:x}", vsize=v, raw=len(b))
                              for n, r, v, b, _ in new_secs],
                exception_entries=len(entries), new_pdata_entries=len(new_pdata) // 12,
                base_relocations=dict(original=len(orig_rel), dropped_under_patches=len(dropped),
                                      new=len(new_rel), total=len(kept) + len(new_rel)))


# ------------------------------------------------------------------ flows
def collect_hooks(objs, overlay=()):
    """Hooks from all objects.  Objects in `overlay` (--extra-src debug overlays)
    replace a same-VA hook of the normal tree instead of being a duplicate."""
    hooks, errors = [], []
    overlay = {Path(o).name for o in overlay}
    for o in objs:
        h, e, _, _ = inspect_object(o)
        for x in h:
            x["overlay"] = o.name in overlay
        hooks += h
        errors += e
    if errors:
        raise RuntimeError("\n".join(errors))
    seen = {}
    for h in hooks:
        prev = seen.get(h["va"])
        if prev is not None and prev["overlay"] == h["overlay"]:
            raise RuntimeError(f"duplicate hook 0x{h['va']:x}: {prev['object']} and {h['object']}")
        if prev is None or h["overlay"]:
            seen[h["va"]] = h
    return sorted(seen.values(), key=lambda h: h["va"])


def full_build(args):
    with BuildLock(OUT / ".build.lock"):
        base_path = ensure_base()
        base_pe = PE(base_path.read_bytes())
        syms, stubs = symbol_table(base_pe)
        gen_symbols_ld(syms)
        gen_link_script(IMAGE_BASE + align(base_pe.size_of_image, SECTION_ALIGN), syms)
        extra = []
        for e in args.extra_src or ():
            p = Path(e).resolve()
            extra += sorted(q for q in p.rglob("*") if q.suffix in (".cpp", ".c", ".S")) if p.is_dir() else [p]
        objs = compile_all(args.jobs, extra)
        hooks = collect_hooks(objs, [obj_for(x) for x in extra])
        disabled = read_disabled(args.disabled_file)
        tgt = branch_targets(base_path)
        active = []
        for h in sorted(hooks, key=lambda h: h["va"]):
            if h["va"] in disabled:
                h["status"] = "disabled"
                continue
            h["room"] = hook_room(h["va"], base_pe, tgt)
            h["status"] = "active"
            active.append(h)
        tramp_obj = gen_tramps(active, stubs, args.tramp_mode)
        final = Path(args.output).resolve()
        final.parent.mkdir(parents=True, exist_ok=True)
        linked = final.parent / (final.stem + "_link.exe")
        cmd = [LD, "-m", "i386pep", "-nostdlib", f"--image-base=0x{IMAGE_BASE:x}",
               f"--section-alignment=0x{SECTION_ALIGN:x}", f"--file-alignment=0x{FILE_ALIGN:x}",
               "--dynamicbase", "--disable-auto-import",
               "--disable-runtime-pseudo-reloc", "--no-insert-timestamp", "--strip-all", "--no-demangle", "--subsystem", "windows",
               "-e", "gb_link_anchor", "-T", GEN / "gb.ld", "-Map", linked.with_suffix(".map"),
               "-o", linked, tramp_obj]
        # object list via response file: the full command line exceeds the
        # Windows 32767-char CreateProcess limit (WinError 206) past ~8k hooks
        rsp = linked.with_suffix(".objs.rsp")
        rsp.write_text("".join('"' + str(o).replace(chr(92), "/") + '"' + chr(10) for o in objs), encoding="utf-8")
        cmd.append("@" + str(rsp))
        r = run(cmd)
        if r.returncode:
            log(r.stdout + r.stderr)
            log("LINK FAILED")
            raise SystemExit(3)
        if r.stderr.strip():
            log(r.stderr.strip())
        info = patch_image(base_path, linked, active, final)
        digest = sha(final.read_bytes())
        doc = dict(base_sha256=PRISTINE, output=str(final), output_sha256=digest, link=info,
                   objects=[o.name for o in objs],
                   hooks=[dict(va=f"0x{h['va']:x}", status=h["status"], ret_kind=h["kind"],
                               record=h["record"], impl=h["impl_reloc"], object=h["object"],
                               tramp_va=f"0x{h['tramp_va']:x}" if h.get("tramp_va") else None,
                               impl_va=f"0x{h['impl_va']:x}" if h.get("impl_va") else None,
                               entry_room=h.get("room"), patch=h.get("patch"))
                          for h in sorted(hooks, key=lambda h: h["va"])])
        Path(args.hooks_json).write_text(json.dumps(doc, indent=2), encoding="utf-8")
        log(f"OK {final}  hooks active={len(active)} disabled={len(hooks) - len(active)} "
            f"objects={len(objs)} sha256={digest[:16]}")


def check_file(path):
    src = Path(path).resolve()
    if not src.is_file():
        raise SystemExit(f"no such file {src}")
    base_path = OUT / "base.exe"
    if not base_path.exists() or sha(base_path.read_bytes()) != PRISTINE:
        with BuildLock(OUT / ".build.lock"):
            base_path = ensure_base()
    base_pe = PE(base_path.read_bytes())
    syms, stubs = symbol_table(base_pe)
    with tempfile.TemporaryDirectory(prefix="gbcheck-") as td:
        obj = Path(td) / (src.stem + ".o")
        r = run(compile_cmd(src, obj))
        if r.returncode:
            log(r.stdout + r.stderr)
            log(f"CHECK FAIL {src}: compile error")
            raise SystemExit(2)
        if r.stderr.strip():
            log(r.stderr.strip())
        hooks, errors, defined, undefined = inspect_object(obj)
    mine = obj_for(src).name if src.is_relative_to(ROOT / "src") else None
    other_defs = set()
    for o in OBJ.glob("*.o"):
        if o.name != mine:
            try:
                other_defs |= inspect_object(o)[2]
            except Exception:
                pass
    unresolved = sorted(u for u in undefined - defined
                        if u not in syms and u not in stubs and u not in other_defs)
    tgt = branch_targets(base_path)
    disabled = read_disabled()
    for h in hooks:
        try:
            hook_room(h["va"], base_pe, tgt)
        except RuntimeError as e:
            errors.append(str(e))
        log(f"hook 0x{h['va']:x} ret_kind={h['kind']} impl={h['impl_reloc']}"
            + (" [disabled]" if h["va"] in disabled else ""))
    for u in unresolved:
        errors.append(f"unresolved symbol {u}: not present in the original image "
                      "(CONVENTIONS.md, section Runtime)")
    if errors:
        for e in errors:
            log("ERROR " + e)
        log(f"CHECK FAIL {src}")
        raise SystemExit(1)
    log(f"CHECK OK {src} ({len(hooks)} hooks, {len(undefined)} external symbols resolved)")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", metavar="FILE", help="compile-check a single source file")
    ap.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 1))
    ap.add_argument("--list-hooks", action="store_true")
    ap.add_argument("--extra-src", action="append",
                    help="debug overlay file/dir compiled in addition to src/; its hooks replace same-VA hooks")
    ap.add_argument("--tramp-mode", choices=("full", "plain", "direct"), default="full",
                    help="debug: 'plain' jumps straight to the impl (no ABI preservation)")
    ap.add_argument("--output", default=str(OUT / "Growbuildo-gb.exe"), help="patched EXE path")
    ap.add_argument("--hooks-json", default=str(OUT / "hooks.json"))
    ap.add_argument("--disabled-file", default=str(DISABLED),
                    help="hook disable list (default work/disabled_hooks.txt)")
    args = ap.parse_args()
    if args.check:
        return check_file(args.check)
    if args.list_hooks:
        for o in sorted(OBJ.glob("*.o")):
            for h in inspect_object(o)[0]:
                log(f"0x{h['va']:x}\t{h['kind']}\t{h['impl_reloc']}\t{o.name}")
        return
    full_build(args)


if __name__ == "__main__":
    main()
