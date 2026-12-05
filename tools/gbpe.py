"""Minimal pure-Python PE32+, COFF object and ar archive readers (no deps)."""
import struct
from dataclasses import dataclass, field

IMAGE_SCN_CNT_CODE = 0x20
IMAGE_SCN_CNT_INIT = 0x40
IMAGE_SCN_CNT_UNINIT = 0x80
IMAGE_SCN_MEM_EXECUTE = 0x20000000
IMAGE_SCN_MEM_READ = 0x40000000
IMAGE_SCN_MEM_WRITE = 0x80000000

# AMD64 relocation types -> number of bytes patched
REL_SIZE = {0x0: 0, 0x1: 8, 0x2: 4, 0x3: 4, 0x4: 4, 0x5: 4, 0x6: 4, 0x7: 4,
            0x8: 4, 0x9: 4, 0xA: 2, 0xB: 4, 0xC: 0, 0xD: 0, 0xE: 4, 0xF: 4, 0x10: 4}


def align(x, a):
    return (x + a - 1) // a * a


@dataclass
class Section:
    name: str
    vsize: int
    rva: int
    rawsize: int
    rawptr: int
    chars: int
    hdr_off: int = 0


class PE:
    def __init__(self, data):
        self.data = bytearray(data)
        d = self.data
        if d[:2] != b"MZ":
            raise ValueError("not MZ")
        self.e_lfanew = struct.unpack_from("<I", d, 0x3C)[0]
        if d[self.e_lfanew:self.e_lfanew + 4] != b"PE\0\0":
            raise ValueError("not PE")
        self.coff = self.e_lfanew + 4
        self.nsec, = struct.unpack_from("<H", d, self.coff + 2)
        self.opt_size, = struct.unpack_from("<H", d, self.coff + 16)
        self.opt = self.coff + 20
        if struct.unpack_from("<H", d, self.opt)[0] != 0x20B:
            raise ValueError("not PE32+")
        self.image_base, = struct.unpack_from("<Q", d, self.opt + 24)
        self.sect_align, self.file_align = struct.unpack_from("<II", d, self.opt + 32)
        self.size_of_image, self.size_of_headers = struct.unpack_from("<II", d, self.opt + 56)
        self.dd_off = self.opt + 112
        self.ndd, = struct.unpack_from("<I", d, self.opt + 108)
        self.sec_off = self.opt + self.opt_size
        self.sections = []
        for i in range(self.nsec):
            o = self.sec_off + 40 * i
            name = d[o:o + 8].rstrip(b"\0").decode("latin1")
            vsize, rva, rawsize, rawptr = struct.unpack_from("<IIII", d, o + 8)
            chars, = struct.unpack_from("<I", d, o + 36)
            self.sections.append(Section(name, vsize, rva, rawsize, rawptr, chars, o))

    def dd(self, i):
        return struct.unpack_from("<II", self.data, self.dd_off + 8 * i)

    def set_dd(self, i, rva, size):
        struct.pack_into("<II", self.data, self.dd_off + 8 * i, rva, size)

    def section(self, name):
        for s in self.sections:
            if s.name == name:
                return s
        return None

    def rva_to_off(self, rva):
        for s in self.sections:
            if s.rva <= rva < s.rva + max(s.vsize, s.rawsize):
                if rva - s.rva >= s.rawsize:
                    return None
                return s.rawptr + rva - s.rva
        if rva < self.size_of_headers:
            return rva
        return None

    def read(self, rva, n):
        off = self.rva_to_off(rva)
        if off is None:
            return bytes(n)
        return bytes(self.data[off:off + n])

    def section_bytes(self, s):
        b = bytes(self.data[s.rawptr:s.rawptr + min(s.rawsize, max(s.vsize, 0) or s.rawsize)])
        if s.vsize > len(b):
            b += bytes(s.vsize - len(b))
        return b

    def imports(self):
        """Return list of (dll, name, iat_rva)."""
        rva, size = self.dd(1)
        out = []
        if not rva:
            return out
        i = 0
        while True:
            ilt, ts, fwd, name_rva, iat = struct.unpack_from("<IIIII", self.read(rva + 20 * i, 20))
            if not (ilt or name_rva or iat):
                break
            dll = self.cstr(name_rva)
            j = 0
            src = ilt or iat
            while True:
                ent, = struct.unpack_from("<Q", self.read(src + 8 * j, 8))
                if ent == 0:
                    break
                if ent & (1 << 63):
                    nm = f"#{ent & 0xFFFF}"
                else:
                    nm = self.cstr((ent & 0x7FFFFFFF) + 2)
                out.append((dll, nm, iat + 8 * j))
                j += 1
            i += 1
        return out

    def exports(self):
        rva, size = self.dd(0)
        if not rva:
            return []
        hdr = self.read(rva, 40)
        nfun, nnames, afun, anames, aords = struct.unpack_from("<IIIII", hdr, 20)
        base, = struct.unpack_from("<I", hdr, 16)
        funcs = struct.unpack_from("<%dI" % nfun, self.read(afun, 4 * nfun))
        names = struct.unpack_from("<%dI" % nnames, self.read(anames, 4 * nnames))
        ords = struct.unpack_from("<%dH" % nnames, self.read(aords, 2 * nnames))
        return [(self.cstr(n), funcs[o]) for n, o in zip(names, ords)]

    def cstr(self, rva):
        out = bytearray()
        while True:
            chunk = self.read(rva + len(out), 64)
            k = chunk.find(b"\0")
            if k >= 0:
                out += chunk[:k]
                return out.decode("latin1")
            out += chunk


# ---------------------------------------------------------------- COFF objects

@dataclass
class CoffSection:
    index: int
    name: str
    data: bytes
    size: int
    chars: int
    relocs: list = field(default_factory=list)  # (offset, symindex, type)


@dataclass
class CoffSymbol:
    index: int
    name: str
    value: int
    secnum: int
    type: int
    sclass: int
    naux: int


class Coff:
    def __init__(self, data, name="?"):
        self.name = name
        d = data
        machine, nsec, ts, symptr, nsym, optsz, chars = struct.unpack_from("<HHIIIHH", d, 0)
        if machine != 0x8664:
            raise ValueError(f"{name}: not AMD64 COFF (0x{machine:x})")
        strtab_off = symptr + 18 * nsym
        self.strtab = d[strtab_off:] if symptr else b""
        self.sections = []
        for i in range(nsec):
            o = 20 + optsz + 40 * i
            raw = d[o:o + 8]
            if raw[:1] == b"/":
                n = int(raw[1:].rstrip(b"\0"))
                sname = self._str(n)
            else:
                sname = raw.rstrip(b"\0").decode("latin1")
            vsize, va, rsize, rptr, relptr, lnptr, nrel, nln, sch = struct.unpack_from("<IIIIIIHHI", d, o + 8)
            if nrel == 0xFFFF and sch & 0x01000000:
                nrel = struct.unpack_from("<I", d, relptr)[0]
                relptr += 10
                nrel -= 1
            if sch & IMAGE_SCN_CNT_UNINIT:
                data_ = b""
            else:
                data_ = bytes(d[rptr:rptr + rsize])
            rels = []
            for r in range(nrel):
                off, si, ty = struct.unpack_from("<IIH", d, relptr + 10 * r)
                rels.append((off, si, ty))
            self.sections.append(CoffSection(i + 1, sname, data_, rsize, sch, rels))
        self.symbols = {}
        i = 0
        while i < nsym:
            o = symptr + 18 * i
            raw = d[o:o + 8]
            if raw[:4] == b"\0\0\0\0":
                sname = self._str(struct.unpack_from("<I", raw, 4)[0])
            else:
                sname = raw.rstrip(b"\0").decode("latin1")
            value, secnum, typ, scl, naux = struct.unpack_from("<IhHBB", d, o + 8)
            self.symbols[i] = CoffSymbol(i, sname, value, secnum, typ, scl, naux)
            i += 1 + naux

    def _str(self, off):
        e = self.strtab.find(b"\0", off)
        return self.strtab[off:e].decode("latin1")


def ar_members(data):
    """Yield (name, bytes) from a GNU/COFF ar archive."""
    if data[:8] != b"!<arch>\n":
        raise ValueError("not an ar archive")
    pos = 8
    longnames = b""
    while pos + 60 <= len(data):
        hdr = data[pos:pos + 60]
        name = hdr[:16].decode("latin1").rstrip()
        size = int(hdr[48:58].decode().strip())
        body = data[pos + 60:pos + 60 + size]
        pos += 60 + size + (size & 1)
        if name in ("/", "/SYM64/", "__.SYMDEF"):
            continue
        if name == "//":
            longnames = body
            continue
        if name.startswith("/") and name[1:].isdigit():
            off = int(name[1:])
            e = longnames.find(b"/\n", off)
            name = longnames[off:e].decode("latin1")
        name = name.rstrip("/")
        yield name, body
