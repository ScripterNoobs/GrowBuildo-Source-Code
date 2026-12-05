"""Fetch pristine upstream third-party sources for the Growbuildo reconstruction.

Run with:  python -I tools/fetch_third_party.py [--only name,...]

* Downloads go to C:/Users/SelahattinGT/gb-dl/<name>/ (each library in its own
  directory; archives there are treated as untrusted data and never executed).
* Existing archives in gb-dl are reused (their SHA-256 is recorded).
* Archives are extracted with a path-checked extractor (no symlinks, no
  absolute or '..' members) into gb-src/third_party/<name>/<variant>/.
* third_party/LOCK.json records name, version, url, sha256 (of the archive)
  and, for git sources, the commit.
"""
import argparse
import hashlib
import io
import json
import os
import shutil
import subprocess
import sys
import tarfile
import urllib.request
import zipfile
from pathlib import Path, PurePosixPath

ROOT = Path(__file__).resolve().parents[1]
TP = ROOT / "third_party"
DL = Path("C:/Users/SelahattinGT/gb-dl")
LOCK = TP / "LOCK.json"

GH = "https://codeload.github.com"
ENET_ZPL = ["v2.6.0", "v2.6.1", "v2.6.2", "v2.6.3", "v2.6.4", "v2.6.5",
            "v2.7.0", "v2.7.1", "v2.7.2", "v2.7.3"]
STB_COMMIT = "6b5799bae8a1fe3792691ef4b72ae26434c3e799"
PROTON_COMMIT = "cb6a6d9ea58600ebc91dd4cf7c937e0c4d5d9bff"
# Earliest commit consistent with the binary (third_party/PROTON-NOTES.md); linked
# sources are identical to PROTON_COMMIT, archived for an exact record.
PROTON_EQUIV = "7e2ef36f3a0e359dab5f2ffb28664880892dc727"
PROTON_LOW = "67be677fbe"
BOOST = "1.92.0"

# (name, variant, version, [urls], filename, members-prefix filter or None)
ITEMS = [
    ("zlib", "zlib-1.4", "1.4",
     ["https://zlib.net/zlib-1.4.tar.gz",
      "https://github.com/madler/zlib/releases/download/v1.4/zlib-1.4.tar.gz"],
     "zlib-1.4.tar.gz", None),
    ("lua", "lua-5.4.8", "5.4.8", ["https://www.lua.org/ftp/lua-5.4.8.tar.gz"],
     "lua-5.4.8.tar.gz", None),
    ("curl", "curl-8.23.0", "8.23.0", ["https://curl.se/download/curl-8.23.0.tar.xz"],
     "curl-8.23.0.tar.xz", None),
    ("cjson", "cJSON-1.7.10", "1.7.10",
     [f"{GH}/DaveGamble/cJSON/tar.gz/refs/tags/v1.7.10"], "cJSON-1.7.10.tar.gz", None),
    ("enet", "lsalzman-1.3.18", "1.3.18",
     ["http://enet.bespin.org/download/enet-1.3.18.tar.gz",
      f"{GH}/lsalzman/enet/tar.gz/refs/tags/v1.3.18"], "enet-1.3.18.tar.gz", None),
] + [
    ("enet", f"zpl-{t}", t.lstrip("v"), [f"{GH}/zpl-c/enet/tar.gz/refs/tags/{t}"],
     f"zpl-enet-{t}.tar.gz", None) for t in ENET_ZPL
] + [
    ("stb", f"stb-{STB_COMMIT[:10]}", "master@" + STB_COMMIT,
     [f"{GH}/nothings/stb/tar.gz/{STB_COMMIT}"], f"stb-{STB_COMMIT}.tar.gz", None),
    ("boost", f"boost-{BOOST}", BOOST,
     [f"https://archives.boost.io/release/{BOOST}/source/boost_{BOOST.replace('.', '_')}.tar.gz"],
     f"boost_{BOOST.replace('.', '_')}.tar.gz", ("boost/",)),
    ("sdl2", "SDL2-2.32.10-mingw", "2.32.10",
     ["https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-devel-2.32.10-mingw.tar.gz"],
     "SDL2-devel-2.32.10-mingw.tar.gz",
     ("x86_64-w64-mingw32/include/", "x86_64-w64-mingw32/lib/", "LICENSE.txt", "README", "COPYING")),
]


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(1 << 20), b""):
            h.update(b)
    return h.hexdigest()


def download(urls, dest):
    if dest.exists() and dest.stat().st_size > 0:
        return urls[0], True
    dest.parent.mkdir(parents=True, exist_ok=True)
    last = None
    for url in urls:
        try:
            tmp = dest.with_suffix(dest.suffix + ".part")
            req = urllib.request.Request(url, headers={"User-Agent": "gb-src-fetch/1.0"})
            with urllib.request.urlopen(req, timeout=120) as r, open(tmp, "wb") as f:
                shutil.copyfileobj(r, f, 1 << 20)
            tmp.replace(dest)
            return url, False
        except Exception as e:  # try mirror
            last = e
            print("  download failed", url, e, flush=True)
    raise RuntimeError(f"all downloads failed for {dest.name}: {last}")


def safe_rel(name):
    p = PurePosixPath(name.replace("\\", "/"))
    if p.is_absolute() or any(part in ("..", "") for part in p.parts[1:]) or ".." in p.parts:
        raise RuntimeError("unsafe archive member: " + name)
    if ":" in name:
        raise RuntimeError("unsafe archive member: " + name)
    return p


def extract(archive, dest, keep=None):
    """Extract stripping the single top-level directory. Only files/dirs."""
    if dest.exists():
        shutil.rmtree(dest)
    dest.mkdir(parents=True)
    count = 0
    def want(rel):
        if keep is None:
            return True
        s = rel.as_posix()
        return any(s.startswith(k) or s == k.rstrip("/") for k in keep)
    if archive.name.endswith(".zip"):
        with zipfile.ZipFile(archive) as z:
            for info in z.infolist():
                p = safe_rel(info.filename)
                rel = PurePosixPath(*p.parts[1:]) if len(p.parts) > 1 else None
                if rel is None or info.is_dir() or not want(rel):
                    continue
                out = dest / rel
                out.parent.mkdir(parents=True, exist_ok=True)
                with z.open(info) as src, open(out, "wb") as dst:
                    shutil.copyfileobj(src, dst)
                count += 1
        return count
    with tarfile.open(archive, "r:*") as t:
        for m in t:
            if m.name in ("pax_global_header",) or m.type in (tarfile.XGLTYPE, tarfile.XHDTYPE):
                continue
            p = safe_rel(m.name)
            if len(p.parts) < 2:
                continue
            rel = PurePosixPath(*p.parts[1:])
            if not want(rel):
                continue
            if m.isdir():
                (dest / rel).mkdir(parents=True, exist_ok=True)
                continue
            if not m.isfile():
                continue  # symlinks, hardlinks, devices: skipped
            out = dest / rel
            out.parent.mkdir(parents=True, exist_ok=True)
            src = t.extractfile(m)
            with open(out, "wb") as dst:
                shutil.copyfileobj(src, dst)
            count += 1
    return count


def git(*args, cwd=None):
    exe = shutil.which("git")
    if not exe:
        raise RuntimeError("git unavailable")
    return subprocess.run([exe, "-c", "core.hooksPath=NUL", "-c", "protocol.file.allow=never", *args],
                          cwd=cwd, check=True, capture_output=True)


def fetch_proton(entries, commit=None):
    global PROTON_COMMIT
    if commit:
        PROTON_COMMIT = commit
    repo = DL / "proton" / "proton-git"
    url = "https://github.com/SethRobinson/proton.git"
    entry = dict(name="proton", variant="proton-" + PROTON_COMMIT[:10], url=url,
                 version=f"git {PROTON_COMMIT} (range {PROTON_LOW}..{PROTON_COMMIT[:10]})",
                 commit=PROTON_COMMIT)
    try:
        if not (repo / "HEAD").exists():
            repo.parent.mkdir(parents=True, exist_ok=True)
            git("clone", "--bare", "--filter=blob:none", url, str(repo))
        try:
            git("cat-file", "-e", PROTON_COMMIT + "^{commit}", cwd=repo)
        except subprocess.CalledProcessError:
            git("fetch", "origin", "+refs/heads/*:refs/heads/*", cwd=repo)
        low_ok = subprocess.run(["git", "merge-base", "--is-ancestor", PROTON_LOW, PROTON_COMMIT],
                                cwd=repo, capture_output=True).returncode == 0
        tar = DL / "proton" / f"proton-{PROTON_COMMIT}.tar"
        if not tar.exists():
            data = git("archive", "--format=tar", "--prefix=proton/", PROTON_COMMIT, cwd=repo).stdout
            tar.write_bytes(data)
        entry.update(file=str(tar), sha256=sha256(tar), range_low_is_ancestor=low_ok,
                     method="git clone --bare + git archive")
    except Exception as e:
        print("  git path failed:", e, "-> codeload", flush=True)
        tar = DL / "proton" / f"proton-{PROTON_COMMIT}.tar.gz"
        used, _ = download([f"{GH}/SethRobinson/proton/tar.gz/{PROTON_COMMIT}"], tar)
        entry.update(file=str(tar), sha256=sha256(tar), url=used, method="codeload")
    n = extract(Path(entry["file"]), TP / "proton" / entry["variant"])
    entry["files"] = n
    entry["path"] = f"third_party/proton/{entry['variant']}"
    entries.append(entry)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--only")
    a = ap.parse_args()
    only = set(a.only.split(",")) if a.only else None
    lock = json.loads(LOCK.read_text()) if LOCK.exists() else []
    lock = [e for e in lock if only is not None and e["name"] not in only]
    for name, variant, version, urls, fname, keep in ITEMS:
        if only and name not in only:
            continue
        dest = DL / name / fname
        print("==", name, variant, flush=True)
        try:
            used, reused = download(urls, dest)
            digest = sha256(dest)
            n = extract(dest, TP / name / variant, keep)
            lock.append(dict(name=name, variant=variant, version=version, url=used,
                             file=str(dest), sha256=digest, reused_existing_download=reused,
                             files=n, path=f"third_party/{name}/{variant}"))
            print("  ok", digest, n, "files", flush=True)
        except Exception as e:
            print("  FAILED", e, flush=True)
            lock.append(dict(name=name, variant=variant, version=version, url=urls[0], error=str(e)))
        LOCK.write_text(json.dumps(lock, indent=2))
    if not only or "proton" in only:
        print("== proton", flush=True)
        try:
            fetch_proton(lock)
            fetch_proton(lock, PROTON_EQUIV)
        except Exception as e:
            print("  FAILED", e)
            lock.append(dict(name="proton", version=PROTON_COMMIT, url="https://github.com/SethRobinson/proton", error=str(e)))
    lock.sort(key=lambda e: (e["name"], e.get("variant", "")))
    LOCK.write_text(json.dumps(lock, indent=2))
    print("LOCK:", LOCK)


if __name__ == "__main__":
    main()
