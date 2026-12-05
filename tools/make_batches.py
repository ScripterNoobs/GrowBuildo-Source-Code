"""Generate conversion work batches and library function lists.

    python -I tools/make_batches.py

Inputs : gb-analysis-scratch/function_origin.tsv, rebuild-asm/ida-full
         (functions.tsv, index.tsv, chunks/*.c), rebuild-asm/text/chunk-unwind-index.tsv,
         gb-analysis-scratch/app_subsystems.tsv, out/cache/text.dis (objdump of base.exe)
Outputs: work/batches.json      every gt-app and proton-sdk-engine function,
                                grouped by address adjacency inside one asm chunk,
                                <=40 functions or <=40 KiB code per batch
         work/libraries.json    VAs per third-party library (lua, zlib, cjson, enet,
                                stb_vorbis, curl) plus crt/boost for reference
         work/excluded.json     padding-only and thunk-only ranges that are not batched
         work/abi_flags.tsv     functions whose entry reads rax/r10/r11/xmm4/xmm5 before
                                writing them (possible non-standard ABI)
"""
import collections
import csv
import json
import re
import sys
from pathlib import Path

sys.dont_write_bytecode = True
ROOT = Path(__file__).resolve().parents[1]
SCR = Path("C:/Users/SelahattinGT/gb-analysis-scratch")
RB = Path("C:/Users/SelahattinGT/Downloads/Growbuildo-windows-x64-release/windows-x64/rebuild-asm")
MAX_FUNCS, MAX_BYTES = 40, 40 * 1024
LIBS = ("lua", "zlib", "cjson", "enet", "stb_vorbis", "curl")


def load_dis():
    insns = {}
    rx = re.compile(r"^\s*([0-9a-f]+):\t(\S+)\s*(.*)$")
    with open(ROOT / "out/cache/text.dis", encoding="utf-8", errors="replace") as f:
        for line in f:
            m = rx.match(line)
            if m:
                insns[int(m.group(1), 16)] = (m.group(2), m.group(3).strip())
    return insns


def hexrays_flags():
    """Per function start: warning count and markers found in the Hex-Rays text."""
    csv.field_size_limit(1 << 30)
    out = {}
    idx = list(csv.DictReader((RB / "ida-full/index.tsv").open(encoding="utf-8"), delimiter="\t"))
    bychunk = collections.defaultdict(list)
    for r in idx:
        if r["status"] == "ok":
            bychunk[r["chunk"]].append(r)
    for chunk, rows in bychunk.items():
        p = RB / "ida-full/chunks" / (chunk + ".c")
        if not p.exists():
            continue
        data = p.read_bytes()
        for r in rows:
            body = data[int(r["byte_offset"]):int(r["byte_offset"]) + int(r["byte_length"])]
            t = body.decode("utf-8", errors="replace")
            marks = [k for k in ("JUMPOUT", "__asm", "positive sp", "MEMORY[", "__halt", "_UNKNOWN",
                                 "__readfsqword", "__fastfail", "va_start")
                     if k in t]
            out[int(r["start_va"], 16)] = dict(hexrays_chunk=chunk + ".c", warnings=int(r["warning_count"] or 0),
                                               markers=marks)
    return out


def main():
    insns = load_dis()
    addrs = sorted(insns)
    import bisect

    def body(s, e):
        i = bisect.bisect_left(addrs, s)
        out = []
        while i < len(addrs) and addrs[i] < e:
            out.append((addrs[i],) + insns[addrs[i]])
            i += 1
        return out

    asm_index = []
    for r in csv.DictReader((RB / "text/chunk-unwind-index.tsv").open(encoding="utf-8"), delimiter="\t"):
        asm_index.append((int(r["begin_va"], 16), r["chunk_asm_file"], int(r["editor_line"])))
    asm_index.sort()
    asm_starts = [a for a, _, _ in asm_index]

    def asm_of(va):
        i = bisect.bisect_right(asm_starts, va) - 1
        if i < 0:
            return None, None
        return asm_index[i][1], asm_index[i][2] if asm_index[i][0] == va else None

    labels = {}
    for r in csv.DictReader((RB / "ida-full/functions.tsv").open(encoding="utf-8"), delimiter="\t"):
        labels[int(r["start_va"], 16)] = r["analyst_label"]
    subsys = {}
    p = SCR / "app_subsystems.tsv"
    if p.exists():
        for r in csv.DictReader(p.open(encoding="utf-8"), delimiter="\t"):
            subsys[int(r["start_va"], 16)] = r["subsystem"]
    hx = hexrays_flags()

    rows = list(csv.DictReader((SCR / "function_origin.tsv").open(encoding="utf-8"), delimiter="\t"))
    libs = collections.defaultdict(list)
    work, excluded, abi = [], [], []
    volatile_in = re.compile(r"%(rax|eax|ax|al|r10[dwb]?|r11[dwb]?|xmm4|xmm5)\b")
    for r in rows:
        s, e, n, org = int(r["start_va"], 16), int(r["end_va_exclusive"], 16), int(r["size"]), r["origin"]
        if org not in ("gt-app", "proton-sdk-engine"):
            libs[org].append(dict(va=f"0x{s:x}", size=n, confidence=r["confidence"]))
            continue
        ins = body(s, e)
        mn = [m for _, m, _ in ins]
        if not ins or all(m in ("nop", "nopw", "nopl", "int3", "xchg", "data16", "cs") for m in mn):
            excluded.append(dict(va=f"0x{s:x}", size=n, origin=org, reason="padding-only"))
            continue
        if len(ins) == 1 and mn[0] in ("jmp", "rex.W") or (mn and mn[0] == "jmp" and all(
                m in ("nop", "nopw", "nopl", "xchg", "int3") for m in mn[1:])):
            excluded.append(dict(va=f"0x{s:x}", size=n, origin=org, reason="thunk-only",
                                 target=ins[0][2]))
            continue
        # entry reads of non-argument volatile registers before any write
        written = set()
        flagged = None
        canon = {"eax": "rax", "ax": "rax", "al": "rax"}

        def regs(x):
            return {canon.get(g, re.sub(r"[dwb]$", "", g)) for g in volatile_in.findall(x)}
        for _, m, ops in ins[:10]:
            if m.startswith(("nop", "data16", "cs", "xchg", "endbr")):
                continue
            parts = [x.strip() for x in re.split(r",(?![^(]*\))", ops)] if ops else []
            reads, writes = set(), set()
            if m.startswith(("xor", "pxor", "sub", "xorps", "xorpd")) and len(parts) == 2 and parts[0] == parts[1]:
                writes |= regs(parts[1])
            elif m.startswith(("set", "pop")) and parts:
                writes |= regs(parts[0]) if "(" not in parts[0] else set()
            elif len(parts) == 1:
                reads |= regs(parts[0])
            elif parts:
                for x in parts[:-1]:
                    reads |= regs(x)
                dst = parts[-1]
                if "(" in dst:
                    reads |= regs(dst)
                elif m.startswith(("mov", "lea", "cvt", "set", "pshuf", "sqrt")) and                         not m.startswith(("movhp", "movlp")):
                    writes |= regs(dst)
                else:
                    reads |= regs(dst)
                    writes |= regs(dst)
            bad = reads - written
            if bad and not flagged:
                flagged = f"{m} {ops}"
            written |= writes
            if m in ("call", "jmp", "ret") or m.startswith("j"):
                break
        asm, line = asm_of(s)
        h = hx.get(s, {})
        f = dict(va=f"0x{s:x}", end=f"0x{e:x}", size=n, asm_chunk=asm, asm_line=line,
                 hexrays_chunk=h.get("hexrays_chunk", r["chunk_file"]), hexrays_warnings=h.get("warnings"),
                 markers=h.get("markers", []), label=labels.get(s) or None, subsystem=subsys.get(s))
        if flagged:
            f["abi_flag"] = flagged
            abi.append((f["va"], org, flagged))
        work.append((org, asm, s, f))
    work.sort(key=lambda t: t[2])
    batches = []
    cur = None
    for org, asm, s, f in work:
        if cur is None or cur["origin"] != org or cur["chunk"] != asm or \
                len(cur["functions"]) >= MAX_FUNCS or cur["bytes"] >= MAX_BYTES:
            cur = dict(origin=org, chunk=asm, proton=(org == "proton-sdk-engine"), functions=[], bytes=0)
            batches.append(cur)
        cur["functions"].append(f)
        cur["bytes"] += f["size"]
    done = {}
    for mf in sorted((ROOT / "work/manifest").glob("*.json")):
        try:
            m = json.loads(mf.read_text(encoding="utf-8"))
        except Exception:
            continue
        for fn in m.get("functions", []):
            if fn.get("status") == "converted":
                done[fn["va"].lower()] = m.get("batch", mf.stem)
    for b in batches:
        for f in b["functions"]:
            if f["va"] in done:
                f["converted_by"] = done[f["va"]]
    for i, b in enumerate(batches, 1):
        b["id"] = ("pr" if b["proton"] else "gt") + f"-{i:04d}"
        b["first_va"] = b["functions"][0]["va"]
        b["last_va"] = b["functions"][-1]["va"]
        b["function_count"] = len(b["functions"])
        b["status"] = "todo"
    ordered = [dict(id=b["id"], origin=b["origin"], proton=b["proton"], chunk=b["chunk"],
                    first_va=b["first_va"], last_va=b["last_va"], function_count=b["function_count"],
                    bytes=b["bytes"], status=b["status"], functions=b["functions"]) for b in batches]
    (ROOT / "work").mkdir(exist_ok=True)
    (ROOT / "work/batches.json").write_text(json.dumps(ordered, indent=1), encoding="utf-8")
    libdoc = {k: dict(count=len(v), bytes=sum(x["size"] for x in v), functions=v)
              for k, v in sorted(libs.items()) if k in LIBS or k in ("crt", "boost")}
    (ROOT / "work/libraries.json").write_text(json.dumps(libdoc, indent=1), encoding="utf-8")
    (ROOT / "work/excluded.json").write_text(json.dumps(excluded, indent=1), encoding="utf-8")
    with open(ROOT / "work/abi_flags.tsv", "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["va", "origin", "first_read_instruction"])
        w.writerows(abi)
    nfun = sum(b["function_count"] for b in ordered)
    print(f"batches={len(ordered)} (gt={sum(not b['proton'] for b in ordered)} "
          f"proton={sum(b['proton'] for b in ordered)}) functions={nfun} excluded={len(excluded)} "
          f"abi_flags={len(abi)} libs=" + ", ".join(f"{k}:{v['count']}" for k, v in libdoc.items()))


if __name__ == "__main__":
    main()
