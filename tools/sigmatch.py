"""Locate statically-linked runtime functions (libstdc++, libsupc++, libgcc,
mingw-w64 CRT) inside the original image by relocation-masked byte matching
against the toolchain's own archives, and map GNU ld import thunks.

Matching tiers:
  exact   - every unmasked byte of the archive function equals the original
  prefixN - the first N bytes match (the original's libstdc++ build lays the
            .cold partition inline, so hot/cold split functions diverge at the
            first cold branch); requires N>=24 with >=16 unmasked bytes
REL32 relocations whose target is already known (import thunk, IAT slot or
previously accepted name) are verified against the original displacement;
a candidate address with a contradicting target is rejected.  Names are only
accepted when a single address survives.

Output: work/runtime_symbols.tsv  (name, va, size, source, how)
        work/import_thunks.tsv    (name, dll, iat_va, thunk_va)
Run:    python -I tools/sigmatch.py
"""
import collections
import csv
import struct
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from gbpe import PE, Coff, ar_members, REL_SIZE, IMAGE_SCN_CNT_CODE  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
TC = Path("C:/Users/SelahattinGT/gb-toolchain/wl162r3/mingw64")
GCCLIB = TC / "lib/gcc/x86_64-w64-mingw32/16.2.0"
MGWLIB = TC / "x86_64-w64-mingw32/lib"
ARCHIVES = [TC / "lib/libstdc++.a", GCCLIB / "libgcc.a", GCCLIB / "libgcc_eh.a",
            MGWLIB / "libmingwex.a", MGWLIB / "libmingw32.a", MGWLIB / "libmoldname.a",
            MGWLIB / "libucrt.a", MGWLIB / "libucrtbase.a", MGWLIB / "libssp.a",
            MGWLIB / "libpthread.a"]
OBJECTS = [MGWLIB / "crt2.o", MGWLIB / "crtbegin.o", MGWLIB / "crtend.o",
           GCCLIB / "crtbegin.o", GCCLIB / "crtend.o"]
FUNCS_TSV = Path("C:/Users/SelahattinGT/Downloads/Growbuildo-windows-x64-release/windows-x64/rebuild-asm/ida-full/functions.tsv")
PAD = set(b"\x90\xcc")


def code_pieces(coff, src):
    """Yield dict per defined function symbol."""
    bysec = collections.defaultdict(list)
    for s in coff.symbols.values():
        if s.secnum > 0 and s.sclass in (2, 3) and (s.type & 0x20 or s.sclass == 2) \
                and s.name and not s.name.startswith("."):
            bysec[s.secnum].append(s)
    for sec in coff.sections:
        if not (sec.chars & IMAGE_SCN_CNT_CODE) or not sec.data:
            continue
        syms = sorted({(s.value, s.name): s for s in bysec.get(sec.index, [])}.values(),
                      key=lambda s: s.value)
        mask = [False] * len(sec.data)
        rel_at = {}
        for off, si, ty in sec.relocs:
            for k in range(REL_SIZE.get(ty, 4)):
                if off + k < len(mask):
                    mask[off + k] = True
            sym = coff.symbols.get(si)
            if sym is not None and ty == 4 and off + 4 <= len(sec.data):
                add = struct.unpack_from("<i", sec.data, off)[0]
                if sym.sclass == 2 and not sym.name.startswith("."):
                    rel_at[off] = (sym.name, ty, add)
        offs = sorted({s.value for s in syms})
        for s in syms:
            start = s.value
            nxt = [o for o in offs if o > start]
            end = nxt[0] if nxt else len(sec.data)
            pat = sec.data[start:end]
            m = mask[start:end]
            n = len(pat)
            while n > 0 and pat[n - 1] in PAD and not m[n - 1]:
                n -= 1
            rels = [(o - start, t, ty, ad) for o, (t, ty, ad) in rel_at.items() if start <= o < start + n]
            yield dict(name=s.name, pat=pat[:n], mask=m[:n], relocs=rels, src=src,
                       local=(s.sclass == 3), sec=sec.name, key=(src, sec.index, start))


def main():
    pe = PE(Path(ROOT / "out/base.exe").read_bytes())
    text = pe.section(".text")
    tbytes = pe.section_bytes(text)
    base = pe.image_base
    starts, sizes = [], {}
    for row in csv.DictReader(FUNCS_TSV.open(), delimiter="\t"):
        a = int(row["start_va"], 16) - base - text.rva
        b = int(row["end_va_exclusive"], 16) - base - text.rva
        if 0 <= a < len(tbytes):
            starts.append(a)
            sizes[a] = b - a
    prefix_index = {}

    def index_for(k):
        if k not in prefix_index:
            d = collections.defaultdict(list)
            for a in starts:
                d[bytes(tbytes[a:a + k])].append(a)
            prefix_index[k] = d
        return prefix_index[k]

    iatmap = {rva: (dll, nm) for dll, nm, rva in pe.imports()}
    iat_by_name = {"__imp_" + nm: base + rva for dll, nm, rva in pe.imports()}
    thunk_by_name = {}
    i = tbytes.find(b"\xff\x25")
    while i >= 0:
        disp, = struct.unpack_from("<i", tbytes, i + 2)
        tgt = text.rva + i + 6 + disp
        if tgt in iatmap and i % 8 == 0:
            thunk_by_name.setdefault(iatmap[tgt][1], base + text.rva + i)
        i = tbytes.find(b"\xff\x25", i + 1)
    known = dict(thunk_by_name)
    known.update(iat_by_name)

    cands = []
    data_pieces = []
    all_pieces = []
    pieces = 0
    inputs = [(p, None) for p in ARCHIVES if p.exists()] + [(p, "obj") for p in OBJECTS if p.exists()]
    for path, kind in inputs:
        data = path.read_bytes()
        members = [(path.name, data)] if kind == "obj" else list(ar_members(data))
        for mname, body in members:
            if body[:2] != b"\x64\x86":
                continue
            try:
                coff = Coff(body, mname)
            except Exception:
                continue
            for sec in coff.sections:
                if sec.name.startswith((".rdata$_ZT", ".data.rel.ro$_ZT")) and sec.data and                         not sec.chars & 0x80:
                    syms_here = [x for x in coff.symbols.values() if x.secnum == sec.index and x.sclass == 2
                                 and x.value == 0]
                    if len(syms_here) != 1:
                        continue
                    rels = []
                    for off, si, ty in sec.relocs:
                        if ty != 1 or off + 8 > len(sec.data):
                            continue
                        tsym = coff.symbols.get(si)
                        add = struct.unpack_from("<q", sec.data, off)[0]
                        rels.append((off, tsym.name if tsym else None, add))
                    data_pieces.append(dict(name=syms_here[0].name, data=sec.data, relocs=rels,
                                            src=f"{path.name}:{mname}"))
            for pc in code_pieces(coff, f"{path.name}:{mname}"):
                pat, m = pc["pat"], pc["mask"]
                if len(pat) < 2 or pc["local"]:
                    continue
                pieces += 1
                all_pieces.append(pc)
                k = 0
                while k < len(pat) and k < 16 and not m[k]:
                    k += 1
                if k == 0:
                    continue
                hits = []
                for a in index_for(k).get(bytes(pat[:k]), ()):
                    seg = tbytes[a:a + len(pat)]
                    L = 0
                    for x, y, mm in zip(pat, seg, m):
                        if not (mm or x == y):
                            break
                        L += 1
                    full = L == len(pat)
                    unm = sum(1 for z in m[:L] if not z)
                    if full or (L >= 24 and unm >= 16):
                        hits.append((a, L, full))
                if hits:
                    cands.append((pc, hits))

    def verify(pc, a, L):
        ok = 0
        for off, tgt, ty, add in pc["relocs"]:
            if off + 4 > L or tgt not in known:
                continue
            disp, = struct.unpack_from("<i", tbytes, a + off)
            p = base + text.rva + a + off + 4
            if p + disp - add != known[tgt]:
                return -1
            ok += 1
        return ok

    accepted = {}
    for _ in range(8):
        changed = False
        for pc, hits in cands:
            nm = pc["name"]
            if nm in accepted:
                continue
            scored = []
            for a, L, full in hits:
                v = verify(pc, a, L)
                if v >= 0:
                    scored.append((full, v, L, a))
            if not scored:
                continue
            best = max(scored)
            ties = {x[3] for x in scored if x[:2] == best[:2]}
            short = len(pc["pat"]) < 12 and best[1] == 0
            if len(ties) == 1 and not short:
                a = best[3]
                how = ("exact" if best[0] else f"prefix{best[2]}/{len(pc['pat'])}")
                if best[1]:
                    how += f"+{best[1]}refs"
                accepted[nm] = (base + text.rva + a, sizes.get(a, 0), pc["src"], how)
                known.setdefault(nm, base + text.rva + a)
                changed = True
        if not changed:
            break
    # --- ordering pass: GNU ld sorted .text$<name> input sections by name, so
    # function VAs are monotonic in section-name order.  Drop accepted names
    # that violate the order (longest increasing subsequence), then use the
    # neighbours to disambiguate remaining multi-hit and short candidates.
    secname = {}
    for pc, hits in cands:
        if pc["sec"].startswith(".text$") and pc["sec"][6:] == pc["name"]:
            secname[pc["name"]] = pc["sec"][6:]
    for _ in range(4):
        ordered = sorted((n for n in accepted if n in secname), key=lambda n: secname[n])
        vas = [accepted[n][0] for n in ordered]
        # LIS (patience) over vas
        import bisect
        tails, tails_i, prev = [], [], [-1] * len(vas)
        for i, v in enumerate(vas):
            j = bisect.bisect_left(tails, v)
            if j == len(tails):
                tails.append(v); tails_i.append(i)
            else:
                tails[j] = v; tails_i[j] = i
            prev[i] = tails_i[j - 1] if j else -1
        keep = set()
        k = tails_i[-1] if tails_i else -1
        while k >= 0:
            keep.add(ordered[k]); k = prev[k]
        for i, n in enumerate(ordered):
            if n not in keep:
                accepted.pop(n, None)
        ordered = [n for n in ordered if n in keep]
        keys = [secname[n] for n in ordered]
        changed = False
        for pc, hits in cands:
            nm = pc["name"]
            if nm in accepted or nm not in secname:
                continue
            j = bisect.bisect_left(keys, secname[nm])
            lo = accepted[ordered[j - 1]][0] if j > 0 else 0
            hi = accepted[ordered[j]][0] if j < len(ordered) else 1 << 64
            ok = []
            for a, L, full in hits:
                va = base + text.rva + a
                if lo < va < hi and verify(pc, a, L) >= 0:
                    ok.append((full, L, a))
            if not ok:
                continue
            fulls = {x[2] for x in ok if x[0]}
            pick = fulls if fulls else {x[2] for x in ok}
            if len(pick) == 1:
                a = next(iter(pick))
                accepted[nm] = (base + text.rva + a, sizes.get(a, 0), pc["src"], "ordered")
                known.setdefault(nm, base + text.rva + a)
                changed = True
        if not changed:
            break
    # --- anywhere pass: archive functions not at an IDA function start
    # (IDA merged or split them).  Full masked regex over .text; unique hit only.
    import re
    for pc in all_pieces:
        nm = pc["name"]
        if nm in accepted or len(pc["pat"]) < 16:
            continue
        if sum(1 for z in pc["mask"] if not z) < 14:
            continue
        rx = re.compile(b"".join(b"." if mm else re.escape(bytes([x])) for x, mm in zip(pc["pat"], pc["mask"])), re.S)
        hits = []
        for mt in rx.finditer(tbytes):
            hits.append(mt.start())
            if len(hits) > 1:
                break
        if len(hits) == 1 and verify(pc, hits[0], len(pc["pat"])) >= 0:
            a = hits[0]
            accepted[nm] = (base + text.rva + a, sizes.get(a, len(pc["pat"])), pc["src"], "anywhere-exact")
            known.setdefault(nm, base + text.rva + a)
    # --- alias pass: names defined at the same offset of the same archive
    # section (C1/C2 constructors, D1/D2 destructors, ...) share one address.
    groups = collections.defaultdict(set)
    for pc in all_pieces:
        groups[pc["key"]].add(pc["name"])
    for names in groups.values():
        hit = [n for n in names if n in accepted]
        if hit:
            va, sz, src, how = accepted[hit[0]]
            for n in names:
                if n not in accepted:
                    accepted[n] = (va, sz, src, "alias-of:" + hit[0])
                    known.setdefault(n, va)
    # --- data pass: vtables (_ZTV), typeinfo (_ZTI) and typeinfo names (_ZTS)
    # of the runtime in .rdata.  ADDR64 slots are masked and verified against
    # already known symbols (iterated, typeinfo depends on vtables and names).
    rdata = pe.section(".rdata")
    rbytes = pe.section_bytes(rdata)
    seen_dp = {}
    for dp in data_pieces:
        seen_dp.setdefault(dp["name"], dp)
    for _ in range(6):
        changed = False
        for nm, dp in seen_dp.items():
            if nm in accepted or len(dp["data"]) < 8:
                continue
            m = [False] * len(dp["data"])
            for off, t, add in dp["relocs"]:
                for k in range(8):
                    m[off + k] = True
            if all(m):
                continue
            rx = re.compile(b"".join(b"." if mm else re.escape(bytes([x])) for x, mm in zip(dp["data"], m)), re.S)
            hits = []
            for mt in rx.finditer(rbytes):
                a = mt.start()
                ok = True
                ver = 0
                for off, t, add in dp["relocs"]:
                    if t in known:
                        val = struct.unpack_from("<Q", rbytes, a + off)[0]
                        if val != known[t] + add:
                            ok = False
                            break
                        ver += 1
                if ok:
                    hits.append((a, ver))
                if len(hits) > 4:
                    break
            if len(hits) == 1 and (hits[0][1] > 0 or nm.startswith("_ZTS") or not dp["relocs"]):
                va = base + rdata.rva + hits[0][0]
                accepted[nm] = (va, len(dp["data"]), dp["src"], f"data+{hits[0][1]}refs")
                known.setdefault(nm, va)
                changed = True
        if not changed:
            break
    amb = len({pc["name"] for pc, _ in cands}) - len(accepted)
    (ROOT / "work").mkdir(exist_ok=True)
    with open(ROOT / "work/runtime_symbols.tsv", "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["name", "va", "size", "source", "how"])
        for n, (va, sz, src, how) in sorted(accepted.items(), key=lambda kv: (kv[1][0], kv[0])):
            w.writerow([n, f"0x{va:x}", sz, src, how])
    with open(ROOT / "work/import_thunks.tsv", "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["name", "dll", "iat_va", "thunk_va"])
        for dll, nm, rva in pe.imports():
            t = thunk_by_name.get(nm)
            w.writerow([nm, dll, f"0x{base + rva:x}", f"0x{t:x}" if t else ""])
    print(f"pieces={pieces} accepted={len(accepted)} unresolved_candidates={amb} "
          f"thunks={len(thunk_by_name)} imports={len(iatmap)}")


if __name__ == "__main__":
    main()
