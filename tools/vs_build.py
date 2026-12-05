"""Visual Studio wrapper around build.py / difftest.py.

Runs the real build (GCC 16.2 hybrid hook-linker) and rewrites GCC/ld
diagnostics ("file:line:col: error: msg") into the MSVC canonical form
("file(line,col): error GCC: msg") so they show up in VS's Error List and are
double-clickable.

    python -I tools/vs_build.py build [--test]
    python -I tools/vs_build.py clean
    python -I tools/vs_build.py rebuild [--test]
"""
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "out"

GCC_DIAG = re.compile(r"^(?P<file>(?:[A-Za-z]:)?[^:]+?):(?P<line>\d+):(?:(?P<col>\d+):)?\s*"
                      r"(?P<sev>fatal error|error|warning|note):\s*(?P<msg>.*)$")
LD_ERR = re.compile(r"^(?:.*[\\/])?ld(?:\.exe)?: (?P<msg>.*)$")


def fix(line: str) -> str:
    m = GCC_DIAG.match(line)
    if m:
        f = m.group("file")
        p = Path(f)
        if not p.is_absolute():
            p = (ROOT / p)
        sev = m.group("sev")
        kind = "error" if sev in ("error", "fatal error") else ("warning" if sev == "warning" else "info")
        col = m.group("col") or "1"
        if kind == "info":
            return f"{p}({m.group('line')},{col}): note: {m.group('msg')}"
        return f"{p}({m.group('line')},{col}): {kind} GCC: {m.group('msg')}"
    m = LD_ERR.match(line)
    if m and ("undefined reference" in line or "error" in line.lower()):
        return f"{ROOT / 'build.py'}(1,1): error LD: {m.group('msg')}"
    return line


def run(cmd):
    print(">", " ".join(cmd), flush=True)
    p = subprocess.Popen(cmd, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                         text=True, encoding="utf-8", errors="replace")
    for line in p.stdout:
        print(fix(line.rstrip("\r\n")), flush=True)
    return p.wait()


def clean():
    for d in (OUT / "obj", OUT / "gen"):
        if d.exists():
            shutil.rmtree(d)
            print(f"removed {d}")
    for f in ("Growbuildo-gb.exe", "Growbuildo-gb_link.exe", "Growbuildo-gb_link.map", "hooks.json"):
        q = OUT / f
        if q.exists():
            q.unlink()
            print(f"removed {q}")
    # out/base.exe (byte-identical rebuild of the original) is kept: it is expensive and never changes.
    return 0


def build(test: bool):
    jobs = str(os.cpu_count() or 8)
    rc = run([sys.executable, "-I", "build.py", "--jobs", jobs])
    if rc:
        print(f"{ROOT / 'build.py'}(1,1): error GB0001: build.py failed with exit code {rc}")
        return rc
    if test:
        rc = run([sys.executable, "-I", "-B", "tools/difftest.py", "--jobs", "4"])
        if rc:
            print(f"{ROOT / 'tools' / 'difftest.py'}(1,1): error GB0002: difftest failed (exit {rc}); see out/difftest.json")
            return rc
    return 0


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ("build", "clean", "rebuild"):
        print(__doc__)
        return 2
    test = "--test" in sys.argv[2:]
    act = sys.argv[1]
    if act == "clean":
        return clean()
    if act == "rebuild":
        clean()
    return build(test)


if __name__ == "__main__":
    sys.exit(main())
