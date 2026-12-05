"""Experiment: which pilot hooks are exercised by difftest?

For each pilot hook, build a variant in which only that hook points to a
deliberately broken wrapper, run difftest (fast scenarios only) and record
whether the breakage is detected.  src/gt/pilot/pilot.cpp is restored
afterwards (backup kept in out/exp/pilot.cpp.bak until restore succeeds).

    python -I -B tools/pilot_break_probe.py [--only 0x1407a7e30,...]
"""
import argparse
import json
import re
import shutil
import subprocess
import sys
from pathlib import Path

sys.dont_write_bytecode = True
ROOT = Path(__file__).resolve().parents[1]
PILOT = ROOT / "src/gt/pilot/pilot.cpp"
EXP = ROOT / "out/exp"
PY = [sys.executable, "-I", "-B"]

BROKEN = r'''
// ---- deliberately broken wrappers (pilot_break_probe.py; never committed) ----
namespace gt::pilot::broken {
template <class T> T perturb(T v) {
    if constexpr (std::is_same_v<T, bool>) return !v;
    else if constexpr (std::is_floating_point_v<T>) return v * 1.25f + 1.0f;
    else return v + 1;
}
template <auto F> struct Wrap;
template <class R, class... A, R (*F)(A...)> struct Wrap<F> {
    static R fn(A... a) {
        if constexpr (std::is_void_v<R>) { (void)sizeof...(a); }
        else return perturb(F(a...));
    }
};
inline void SetCounterRecordValue(PilotCounterHolder* h, std::uint32_t v) { gt::pilot::SetCounterRecordValue(h, v + 1); }
inline void ClearIfNonPositive(void*) {}
}
'''


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--only")
    ap.add_argument("--jobs", type=int, default=4)
    a = ap.parse_args()
    src = PILOT.read_text(encoding="utf-8")
    hooks = re.findall(r"^GB_HOOK\((0x[0-9a-f]+), ([\w:]+)\)$", src, re.M)
    if a.only:
        hooks = [h for h in hooks if h[0] in a.only.split(",")]
    cal = json.loads((ROOT / "work/difftest/scenarios.json").read_text(encoding="utf-8"))
    fast = [s["id"] for s in cal["included"] if not s["expected"]["timeout"]]
    EXP.mkdir(parents=True, exist_ok=True)
    bak = EXP / "pilot.cpp.bak"
    shutil.copyfile(PILOT, bak)
    results = []
    try:
        for va, fn in hooks:
            short = fn.split("::")[-1]
            if short in ("SetCounterRecordValue", "ClearIfNonPositive"):
                target = f"gt::pilot::broken::{short}"
            else:
                target = f"gt::pilot::broken::Wrap<&{fn}>::fn"
            body = src.replace("#include <gt/types_pilot.hpp>", "#include <gt/types_pilot.hpp>\n#include <type_traits>")
            body = body.replace(f"GB_HOOK({va}, {fn})", f"GB_HOOK({va}, {target})")
            idx = body.index("GB_HOOK(")
            body = body[:idx] + BROKEN + "\n" + body[idx:]
            PILOT.write_text(body, encoding="utf-8")
            exe = EXP / f"broken-{va}.exe"
            hj = EXP / f"broken-{va}.json"
            r = subprocess.run(PY + [str(ROOT / "build.py"), "--output", str(exe), "--hooks-json", str(hj)],
                               capture_output=True, text=True, errors="replace")
            if r.returncode:
                results.append(dict(va=va, fn=fn, error=(r.stdout + r.stderr)[-2000:]))
                print(va, "BUILD FAILED", (r.stdout + r.stderr)[-800:], flush=True)
                continue
            rep = EXP / f"difftest-broken-{va}.json"
            d = subprocess.run(PY + [str(ROOT / "tools/difftest.py"), "--candidate", str(exe), "--report", str(rep),
                                     "--hooks-json", str(hj), "--jobs", str(a.jobs), "--only", ",".join(fast)],
                               capture_output=True, text=True, errors="replace")
            line = (d.stdout.strip().splitlines() or ["?"])[-1]
            failed = json.loads(rep.read_text(encoding="utf-8"))["failed"] if rep.exists() else None
            results.append(dict(va=va, fn=fn, detected=bool(failed), failed=failed, summary=line))
            print(va, fn, "DETECTED" if failed else "not detected", line[:160], flush=True)
    finally:
        shutil.copyfile(bak, PILOT)
    (EXP / "pilot_break_probe.json").write_text(json.dumps(results, indent=1), encoding="utf-8")
    print("restored", PILOT, "->", EXP / "pilot_break_probe.json")


if __name__ == "__main__":
    main()
