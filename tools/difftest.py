"""Differential test: original Growbuildo.exe (baseline) vs out/Growbuildo-gb.exe.

Every run goes through rebuild-asm/tests/offline_cli_smoke.py (check_one):
the EXE, SDL2.dll, libwinpthread-1.dll and assets are copied to a fresh temp
directory, the process runs in a new zero-capability AppContainer (no network)
on a private non-interactive desktop with the pinned Mesa llvmpipe OpenGL
(--video private-software-gl), one process, memory/time limits.

    python -I tools/difftest.py --calibrate      # once: discover deterministic scenarios
    python -I tools/difftest.py                  # candidate vs calibrated baseline
    python -I tools/difftest.py --fresh-baseline # also re-run the baseline now

Calibration enumerates every --verify-*/--validate-*/--smoke-test/--capture
style flag found in gb-analysis-scratch/strings.txt (plus documented argument
forms from --help), runs each scenario TWICE on the baseline and keeps those
whose exit code, stdout, stderr and capture pixels agree (after the recorded
normalisation level).  Excluded scenarios and the reason are written to
work/difftest/scenarios.json.  Normalisation levels: exact; paths (sandbox
temp paths replaced); numbers (additionally every decimal/hex number masked -
used only where two baseline runs differ in numbers alone).

Output: JSON report (default out/difftest.json) and a one-line summary
"DIFFTEST PASS n/n" or "DIFFTEST FAIL k/n: <scenarios>".  Exit 0 on PASS.
"""
import argparse
import base64
import concurrent.futures
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.dont_write_bytecode = True
ROOT = Path(__file__).resolve().parents[1]
RELEASE = Path("C:/Users/SelahattinGT/Downloads/Growbuildo-windows-x64-release/windows-x64")
SMOKE_DIR = RELEASE / "rebuild-asm" / "tests"
BASELINE = RELEASE / "Growbuildo.exe"
CANDIDATE = ROOT / "out" / "Growbuildo-gb.exe"
STRINGS = Path("C:/Users/SelahattinGT/gb-analysis-scratch/strings.txt")
DT = ROOT / "work" / "difftest"
SCEN_FILE = DT / "scenarios.json"
VIDEO = "private-software-gl"

# Flags that need a value; the value used for the scenario (None = skip: needs
# an external fixture file/folder or a network endpoint).
VALUE_FLAGS = {
    "--verify-menu-escape": ["500"], "--verify-frame-pacing": ["60"],
    "--verify-ui-audit": None, "--verify-challenge-board": None,
    "--verify-bubble-positions": None, "--verify-status-icon-positions": None,
    "--world-select-data": None, "--server-name": None, "--named-discovery-url": None,
    "--discovery-url": None, "--capture-trade": None, "--capture-sequence": None,
    "--about-scroll": None, "--about-link": None, "--legal-page": None, "--legal-scroll": None,
    "--legal-link": None, "--options-scroll": None, "--options-link": None,
    "--capture": None, "--capture-at": None, "--window-size": None, "--menu-seed": None,
    "--w12f-dialog-oracle": None, "--instance-role": None, "--instance-stage": None,
    "--instance-sync-dir": None, "--instance-old-world": None, "--capture-growid": None,
    "--capture-placement": None,
}
# Flags never run: they open online sessions or are modifiers only.
NEVER = {"--online", "--online-growid", "--connect", "--pause-growid", "--verify",
         "--silent", "--trace-input", "--help"}
SCREENS = [  # (name, screen flags) captured as 1024x768 BMP; screens only capture
    # together with their --validate-* flag (the plain screen flags wait for input)
    ("menu", ["--validate-menu", "--menu-seed", "7"]),
    ("menu-seed3", ["--validate-menu", "--menu-seed", "3"]),
    ("about", ["--validate-about"]),
    ("about-scroll", ["--validate-about", "--about-scroll", "0.5"]),
    ("legal", ["--validate-legal"]),
    ("legal-privacy", ["--validate-legal", "--legal-page", "privacy"]),
    ("legal-scroll", ["--validate-legal", "--legal-scroll", "0.5"]),
    ("legal-first-run", ["--validate-legal", "--legal-first-run"]),
    ("options", ["--validate-options"]),
    ("options-personal", ["--validate-options", "--options-personal"]),
    ("options-scroll", ["--validate-options", "--options-scroll", "0.5"]),
    ("world-select", ["--validate-world-select"]),
    ("online", ["--validate-online"]),
    ("connect", ["--validate-connect"]),
    ("pause", ["--pause", "--validate-menu"]),
    ("avatar-visuals", ["--validate-avatar-visuals"]),
]


def sha(b):
    return hashlib.sha256(b).hexdigest()


def enumerate_scenarios():
    text = STRINGS.read_text(encoding="utf-8", errors="replace")
    flags = sorted(set(re.findall(r"--[a-z][a-z0-9-]+", text)))
    scen = []
    for f in flags:
        if f in NEVER:
            continue
        if not (f.startswith(("--verify-", "--validate-")) or f == "--smoke-test"):
            continue
        if f in VALUE_FLAGS:
            v = VALUE_FLAGS[f]
            if v is None:
                continue
            scen.append(dict(id=f[2:], args=[f, *v, "--silent"], capture=False))
        else:
            scen.append(dict(id=f[2:], args=[f, "--silent"], capture=False))
    scen.append(dict(id="help", args=["--help", "--silent"], capture=False))
    for name, fl in SCREENS:
        scen.append(dict(id="capture-" + name, args=fl + ["--silent", "--window-size", "1024", "768",
                                                           "--capture-at", "700"], capture=True))
    return scen


# ------------------------------------------------------------------ BMP
def bmp_rgb(raw):
    if raw[:2] != b"BM":
        raise ValueError("not a BMP")
    off, = struct.unpack_from("<I", raw, 10)
    w, h, planes, bpp, comp = struct.unpack_from("<iiHHI", raw, 18)
    if comp not in (0, 3) or bpp not in (24, 32):
        raise ValueError(f"unsupported BMP bpp={bpp} comp={comp}")
    top_down = h < 0
    h = abs(h)
    stride = ((w * bpp + 31) // 32) * 4
    px = bpp // 8
    rows = []
    for y in range(h):
        r = raw[off + y * stride: off + y * stride + w * px]
        if px == 4:
            r = b"".join(r[i:i + 3] for i in range(0, len(r), 4))
        rows.append(r)
    if not top_down:
        rows.reverse()
    return w, h, b"".join(rows)  # BGR rows, top-down


# ------------------------------------------------------------------ normalisation
def normalise(text, level, tmp_roots):
    if level in ("paths", "numbers"):
        for t in tmp_roots:
            if t:
                text = text.replace(t, "<TMP>").replace(t.replace("\\", "/"), "<TMP>")
        text = re.sub(r"growbuildo-offline-[A-Za-z0-9_]+", "growbuildo-offline-<ID>", text)
        text = re.sub(r"Growbuildo\.Offline\.[0-9a-f]{32}", "Growbuildo.Offline.<ID>", text)
    if level == "numbers":
        text = re.sub(r"0x[0-9a-fA-F]+|\d+(?:\.\d+)?", "<N>", text)
    return text


def fingerprint(case, level):
    roots = case.get("tmp_roots", [])
    out = normalise(case["stdout"]["utf8"], level, roots)
    err = normalise(case["stderr"]["utf8"], level, roots)
    return dict(exit_code=case["exit_code"], timeout=case["timeout"],
                stdout=out, stderr=err, capture=case.get("capture"))


# ------------------------------------------------------------------ worker
def worker(spec_path):
    """Run one label's scenario subset in a single AppContainer profile."""
    spec = json.loads(Path(spec_path).read_text(encoding="utf-8"))
    sys.path.insert(0, str(SMOKE_DIR))
    import offline_cli_smoke as smoke  # noqa: E402
    scen = spec["scenarios"]
    caps = {}

    def make(s):
        def setup(work):
            icacls = str(Path(os.environ["SystemRoot"]) / "System32" / "icacls.exe")
            subprocess.run([icacls, str(work), "/setintegritylevel", "(OI)(CI)L"], check=True,
                           capture_output=True)
            args = list(s["args"])
            if s["capture"]:
                args += ["--capture", str(work / "capture.bmp")]
            return tuple(args)
        return setup

    def observe(index, result, work, stage):
        s = scen[index]
        result["tmp_roots"] = [str(work.parent), str(stage)]
        if not s["capture"]:
            return
        f = work / "capture.bmp"
        if not f.exists():
            result["capture"] = dict(produced=False)
            return
        raw = f.read_bytes()
        try:
            w, h, rgb = bmp_rgb(raw)
        except Exception as e:
            result["capture"] = dict(produced=True, error=str(e), bmp_sha256=sha(raw))
            return
        result["capture"] = dict(produced=True, size=[w, h], rgb_sha256=sha(rgb))
        keep = Path(spec["capture_dir"])
        keep.mkdir(parents=True, exist_ok=True)
        (keep / f"{s['id']}.rgb").write_bytes(rgb)

    res = smoke.check_one(spec["label"], Path(spec["exe"]), RELEASE, spec["timeout"], VIDEO,
                          scenarios=tuple(make(s) for s in scen), observer=observe,
                          private_userdata=True)
    for s, c in zip(scen, res["cases"]):
        c["scenario"] = s["id"]
        for k in ("stdout", "stderr"):
            c[k].pop("base64", None)
    Path(spec["out"]).write_text(json.dumps(res, indent=1), encoding="utf-8")


def run_parallel(label, exe, scenarios, timeout, jobs, tag):
    """Split scenarios across `jobs` worker processes; return {id: case}."""
    work = DT / "runs" / f"{tag}-{label}-{int(time.time())}"
    work.mkdir(parents=True, exist_ok=True)
    chunks = [scenarios[i::jobs] for i in range(jobs)]
    def spawn(name, ch):
        spec = dict(label=f"{label}#{name}", exe=str(exe), scenarios=ch, timeout=timeout,
                    out=str(work / f"part{name}.json"), capture_dir=str(work / "captures"))
        sp = work / f"spec{name}.json"
        sp.write_text(json.dumps(spec), encoding="utf-8")
        return (subprocess.Popen([sys.executable, "-I", str(Path(__file__).resolve()), "--worker", str(sp)],
                                 stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
                                 errors="replace"), work / f"part{name}.json", ch)

    procs = [spawn(str(i), ch) for i, ch in enumerate(chunks) if ch]
    cases = {}
    meta = {}
    results = []
    for p, out, ch in procs:
        log, _ = p.communicate()
        if p.returncode or not out.exists():
            # A worker can die on a runner error (e.g. TerminateProcess denied at a
            # candidate timeout).  Re-run that chunk one scenario per worker so only
            # the offending scenario lacks a result (reported as a failure).
            if len(ch) == 1:
                (work / f"workerfail-{ch[0]['id']}.log").write_text(log[-8000:], encoding="utf-8")
                continue
            for s in ch:
                q, o, _c = spawn(f"{out.stem[4:]}-{s['id']}", [s])
                l1, _ = q.communicate()
                if q.returncode or not o.exists():
                    (work / f"workerfail-{s['id']}.log").write_text(l1[-8000:], encoding="utf-8")
                    continue
                results.append(json.loads(o.read_text(encoding="utf-8")))
            continue
        results.append(json.loads(out.read_text(encoding="utf-8")))
    if not results:
        raise RuntimeError(f"all workers failed ({label}); see {work}")
    for r in results:
        meta = {k: r[k] for k in ("source", "source_sha256", "dll_sha256", "software_renderer")}
        for c in r["cases"]:
            cases[c["scenario"]] = c
    return cases, meta, work


def capture_diff(a_dir, b_dir, sid):
    a, b = a_dir / "captures" / f"{sid}.rgb", b_dir / "captures" / f"{sid}.rgb"
    if not (a.exists() and b.exists()):
        return None
    x, y = a.read_bytes(), b.read_bytes()
    if len(x) != len(y):
        return dict(different_pixels=None, note="size differs")
    diff = sum(1 for i in range(0, len(x), 3) if x[i:i + 3] != y[i:i + 3]) if x != y else 0
    return dict(different_pixels=diff, total_pixels=len(x) // 3)


def calibrate(args):
    scen = enumerate_scenarios()
    print(f"calibrating {len(scen)} scenarios x2 on baseline ({args.jobs} workers)", flush=True)
    r1, meta, d1 = run_parallel("baseline", BASELINE, scen, args.timeout, args.jobs, "cal1")
    r2, _, d2 = run_parallel("baseline", BASELINE, scen, args.timeout, args.jobs, "cal2")
    included, excluded = [], []
    for s in scen:
        a, b = r1.get(s["id"]), r2.get(s["id"])
        if a is None or b is None:
            excluded.append(dict(s, reason="no result"))
            continue
        level = None
        for lv in ("exact", "paths", "numbers"):
            if fingerprint(a, lv) == fingerprint(b, lv):
                level = lv
                break
        if level is None:
            fa, fb = fingerprint(a, "numbers"), fingerprint(b, "numbers")
            why = [k for k in fa if fa[k] != fb[k]]
            excluded.append(dict(s, reason="nondeterministic: " + ",".join(why),
                                 exit_codes=[a["exit_code"], b["exit_code"]]))
            continue
        if s["capture"] and not (a.get("capture") or {}).get("rgb_sha256"):
            excluded.append(dict(s, reason="capture not produced", exit_code=a["exit_code"],
                                 stderr=a["stderr"]["utf8"][:300]))
            continue
        expected = fingerprint(a, level)
        included.append(dict(s, level=level, expected=expected, elapsed=a["elapsed_seconds"]))
    DT.mkdir(parents=True, exist_ok=True)
    doc = dict(created=time.strftime("%Y-%m-%dT%H:%M:%S"), baseline=str(BASELINE),
               baseline_sha256=meta.get("source_sha256"), video=VIDEO, timeout=args.timeout,
               included=included, excluded=excluded,
               baseline_capture_dir=str(d1))
    SCEN_FILE.write_text(json.dumps(doc, indent=1), encoding="utf-8")
    print(f"CALIBRATED included={len(included)} excluded={len(excluded)} -> {SCEN_FILE}")


def difftest(args):
    if not SCEN_FILE.exists():
        raise SystemExit("run --calibrate first")
    cal = json.loads(SCEN_FILE.read_text(encoding="utf-8"))
    scen = cal["included"]
    if args.only:
        scen = [s for s in scen if s["id"] in set(args.only.split(","))]
    cand = Path(args.candidate).resolve()
    if not cand.exists():
        raise SystemExit(f"candidate missing: {cand}")
    rc, cmeta, cdir = run_parallel("candidate", cand, scen, cal["timeout"], args.jobs, "test")
    bdir = Path(cal["baseline_capture_dir"])
    fresh = {}
    if args.fresh_baseline:
        fresh, _, bdir = run_parallel("baseline", BASELINE, scen, cal["timeout"], args.jobs, "test")
    results, failed = [], []
    for s in scen:
        c = rc.get(s["id"])
        exp = fingerprint(fresh[s["id"]], s["level"]) if s["id"] in fresh else s["expected"]
        if c is None:
            ok, detail = False, {"error": "no candidate result"}
        else:
            got = fingerprint(c, s["level"])
            mism = [k for k in exp if exp[k] != got[k]]
            ok = not mism
            detail = dict(mismatch=mism)
            if mism:
                for k in mism:
                    if k in ("stdout", "stderr"):
                        detail[k] = dict(expected=exp[k][-1500:], got=got[k][-1500:])
                    else:
                        detail[k] = dict(expected=exp[k], got=got[k])
            if s["capture"]:
                detail["pixels"] = capture_diff(bdir, cdir, s["id"])
        results.append(dict(scenario=s["id"], args=s["args"], level=s["level"], ok=ok, **detail))
        if not ok:
            failed.append(s["id"])
    rep = dict(baseline=str(BASELINE), baseline_sha256=cal["baseline_sha256"], candidate=str(cand),
               candidate_sha256=cmeta.get("source_sha256"), video=VIDEO, fresh_baseline=bool(fresh),
               scenarios=len(scen), passed=len(scen) - len(failed), failed=failed,
               excluded_at_calibration=len(cal["excluded"]), results=results)
    out = Path(args.report)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(rep, indent=1), encoding="utf-8")
    if failed:
        print(f"DIFFTEST FAIL {len(failed)}/{len(scen)}: {','.join(failed)}  (report {out})")
        return 1
    print(f"DIFFTEST PASS {len(scen)}/{len(scen)}  (report {out})")
    hooks_json = Path(args.hooks_json)
    if not args.only and hooks_json.exists():
        # remember the passing hook set: bisect_hooks.py treats hooks added since
        # this point as the "latest wave"
        h = json.loads(hooks_json.read_text(encoding="utf-8"))
        if h.get("output_sha256") == cmeta.get("source_sha256"):
            active = sorted(x["va"] for x in h["hooks"] if x["status"] == "active")
            (DT / "last_pass.json").write_text(json.dumps(dict(
                candidate_sha256=h["output_sha256"], report=str(out), active_hooks=active), indent=1),
                encoding="utf-8")
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--calibrate", action="store_true")
    ap.add_argument("--candidate", default=str(CANDIDATE))
    ap.add_argument("--report", default=str(ROOT / "out" / "difftest.json"))
    ap.add_argument("--fresh-baseline", action="store_true")
    ap.add_argument("--hooks-json", default=str(ROOT / "out" / "hooks.json"),
                    help="hooks.json of the candidate (to record the last passing hook set)")
    ap.add_argument("--only", help="comma-separated scenario ids")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--timeout", type=int, default=20, choices=range(1, 31), metavar="1..30")
    ap.add_argument("--worker", help=argparse.SUPPRESS)
    ap.add_argument("--list", action="store_true", help="print enumerated scenarios")
    a = ap.parse_args()
    if a.worker:
        return worker(a.worker)
    if a.list:
        for s in enumerate_scenarios():
            print(s["id"], " ".join(s["args"]))
        return 0
    if a.calibrate:
        return calibrate(a)
    return difftest(a)


if __name__ == "__main__":
    sys.exit(main() or 0)
