"""Find the hooks that make a candidate fail difftest and disable them.

    python -I tools/bisect_hooks.py                 # wave = active hooks not in the last passing set
    python -I tools/bisect_hooks.py --wave FILE     # wave = VAs listed in FILE (one per line)
    python -I tools/bisect_hooks.py --batch gt-0042 # wave = hooks of one work batch
    python -I tools/bisect_hooks.py --dry-run       # report, do not touch disabled_hooks.txt

Procedure
  1. Build the full candidate and run difftest; collect the failing scenarios.
     (If it passes there is nothing to do.)
  2. Group testing over the wave W: a subset S is tested by building with every
     hook of W \\ S disabled (plus everything already in work/disabled_hooks.txt)
     and running only the failing scenarios.  Halving recursion isolates every
     hook that fails on its own.
  3. Verification: the wave minus the culprits must pass the failing scenarios;
     if not (an interaction between hooks), the remaining wave is reduced one
     hook at a time (ddmin-style) until it passes.
  4. Culprits are appended to work/disabled_hooks.txt with a dated comment and
     the full candidate is rebuilt.
Builds go to out/bisect/ (never the main out/Growbuildo-gb.exe) and every build
takes the shared build lock, so converter agents are not disturbed.
"""
import argparse
import json
import subprocess
import sys
import time
from pathlib import Path

sys.dont_write_bytecode = True
ROOT = Path(__file__).resolve().parents[1]
DISABLED = ROOT / "work" / "disabled_hooks.txt"
BIS = ROOT / "out" / "bisect"
LAST_PASS = ROOT / "work" / "difftest" / "last_pass.json"
PY = [sys.executable, "-I", "-B"]


def read_list(p):
    out = []
    if Path(p).exists():
        for line in Path(p).read_text(encoding="utf-8").splitlines():
            line = line.split("#", 1)[0].strip()
            if line:
                out.append(int(line, 16))
    return out


class Tester:
    def __init__(self, jobs, repeat=1):
        self.jobs = jobs
        self.repeat = max(1, repeat)
        self.n = 0
        self.log = []

    def build(self, disabled, tag):
        BIS.mkdir(parents=True, exist_ok=True)
        dfile = BIS / f"disabled-{tag}.txt"
        dfile.write_text("".join(f"0x{v:x}\n" for v in sorted(disabled)), encoding="utf-8")
        exe = BIS / f"Growbuildo-{tag}.exe"
        hj = BIS / f"hooks-{tag}.json"
        r = subprocess.run(PY + [str(ROOT / "build.py"), "--output", str(exe), "--hooks-json", str(hj),
                                 "--disabled-file", str(dfile)], capture_output=True, text=True, errors="replace")
        if r.returncode:
            raise RuntimeError("build failed:\n" + r.stdout[-3000:] + r.stderr[-3000:])
        return exe, hj

    def difftest(self, exe, hj, only, tag):
        rep = BIS / f"difftest-{tag}.json"
        cmd = PY + [str(ROOT / "tools/difftest.py"), "--candidate", str(exe), "--report", str(rep),
                    "--hooks-json", str(hj), "--jobs", str(self.jobs)]
        if only:
            cmd += ["--only", ",".join(only)]
        r = subprocess.run(cmd, capture_output=True, text=True, errors="replace")
        line = (r.stdout.strip().splitlines() or ["?"])[-1]
        if "DIFFTEST" not in line:
            raise RuntimeError("difftest error:\n" + r.stdout[-3000:] + r.stderr[-3000:])
        failed = json.loads(rep.read_text(encoding="utf-8"))["failed"]
        return failed, line

    def passes(self, base_disabled, wave, enabled, only):
        self.n += 1
        tag = f"t{self.n:03d}"
        disabled = set(base_disabled) | (set(wave) - set(enabled))
        exe, hj = self.build(disabled, tag)
        for _ in range(self.repeat):  # flaky failures: a pass needs `repeat` clean runs
            failed, line = self.difftest(exe, hj, only, tag)
            if failed:
                break
        ok = not failed
        self.log.append(dict(test=tag, enabled=[f"0x{v:x}" for v in sorted(enabled)], ok=ok, summary=line))
        print(f"  [{tag}] {len(enabled):4d} wave hooks enabled -> {'pass' if ok else 'FAIL'}", flush=True)
        return ok


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--wave", help="file with the VAs of the latest wave")
    ap.add_argument("--batch", help="work batch id; its functions form the wave")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--only", help="comma list: restrict the failing-scenario set to these")
    ap.add_argument("--repeat", type=int, default=1,
                    help="run each subset's difftest up to N times; any failure = FAIL (for flaky scenarios)")
    ap.add_argument("--exclude", help="comma list: drop these (e.g. load-sensitive) scenarios from the failing set")
    a = ap.parse_args()
    t = Tester(a.jobs, a.repeat)
    base_disabled = read_list(DISABLED)

    print("full candidate build + difftest ...", flush=True)
    exe, hj = t.build(base_disabled, "full")
    for _ in range(t.repeat):
        failed, line = t.difftest(exe, hj, a.only.split(",") if a.only else None, "full")
        if failed:
            break
    print(line)
    if not failed:
        print("candidate passes; nothing to bisect")
        return 0
    hooks = json.loads(hj.read_text(encoding="utf-8"))["hooks"]
    active = sorted(int(h["va"], 16) for h in hooks if h["status"] == "active")
    if a.wave:
        wave = [v for v in read_list(a.wave) if v in active]
    elif a.batch:
        b = next(x for x in json.loads((ROOT / "work/batches.json").read_text()) if x["id"] == a.batch)
        vs = {int(f["va"], 16) for f in b["functions"]}
        wave = [v for v in active if v in vs]
    elif LAST_PASS.exists():
        prev = {int(x, 16) for x in json.loads(LAST_PASS.read_text())["active_hooks"]}
        wave = [v for v in active if v not in prev]
    else:
        wave = active
    if a.only:
        failed = [f for f in failed if f in set(a.only.split(","))]
    if a.exclude:
        failed = [f for f in failed if f not in set(a.exclude.split(","))]
    if not failed:
        print("no failing scenarios left after --only/--exclude")
        return 0
    print(f"wave: {len(wave)} hooks; failing scenarios: {','.join(failed)}", flush=True)
    if not wave:
        print("no hooks in the wave: the failure is not caused by the latest wave")
        return 2

    def search(group):
        if t.passes(base_disabled, wave, group, failed):
            return []
        if len(group) == 1:
            return list(group)
        mid = len(group) // 2
        return search(group[:mid]) + search(group[mid:])

    culprits = search(wave)
    remaining = [v for v in wave if v not in culprits]
    if not t.passes(base_disabled, wave, remaining, failed):
        print("failure needs several hooks together; reducing one at a time", flush=True)
        keep = list(remaining)
        for v in list(remaining):
            trial = [x for x in keep if x != v]
            if t.passes(base_disabled, wave, trial, failed):
                culprits.append(v)
                keep = trial
                break  # removing v fixed it; verify the rest below
        if not t.passes(base_disabled, wave, keep, failed):
            culprits += keep  # give up: disable the whole remainder
    culprits = sorted(set(culprits))
    report = dict(failed_scenarios=failed, wave=[f"0x{v:x}" for v in wave],
                  culprits=[f"0x{v:x}" for v in culprits], tests=t.log)
    (BIS / "bisect-report.json").write_text(json.dumps(report, indent=1), encoding="utf-8")
    print("culprits: " + (", ".join(f"0x{v:x}" for v in culprits) or "none"))
    if culprits and not a.dry_run:
        stamp = time.strftime("%Y-%m-%d %H:%M")
        with DISABLED.open("a", encoding="utf-8") as f:
            for v in culprits:
                f.write(f"0x{v:x}  # bisect {stamp}: fails {','.join(failed)}\n")
        print(f"appended {len(culprits)} VA(s) to {DISABLED}; rebuild with: python -I build.py")
    return 0


if __name__ == "__main__":
    sys.exit(main())
