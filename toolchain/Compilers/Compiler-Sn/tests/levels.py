# levels.py - 2026-12-27 - G. R. Akhtar
# Every sound case at every level of optimization: python tests/levels.py <package folder> <cases root> [options]
# The package is shalimar with its lib folder and the tools beside it; the cases root is NewShalimar's folder,
# whose tests/cases, tests/load and examples are run. A program must print, and end with, what its .expected
# records, and at -O1 and -O2 exactly what it does at -O0. One thing may differ, and is counted apart: a
# program that fills the stack at -O0 may have room at a higher level, where each call holds less.
#   --target=tms6747   build for the C6747 and run in sim6747      --levels=1,2   only those, against -O0
#   --only=text        the cases whose names hold the text         --jobs=N
#   --toolchain=dir    GRIDE's tools and libraries, where they are not beside the compiler
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

PACKAGE = Path(sys.argv[1]).resolve()
ROOT = Path(sys.argv[2]).resolve()
OPTIONS = dict(a[2:].split("=", 1) for a in sys.argv[3:] if "=" in a)
TARGET = OPTIONS.get("target", "")
TOOLCHAIN = OPTIONS.get("toolchain", "")   # GRIDE's tools and libraries, where they are not beside the compiler
LEVELS = [int(n) for n in OPTIONS.get("levels", "0,1,2").split(",")]
EXE = ".exe" if os.name == "nt" else ""
OUT = Path(OPTIONS.get("out", "levels-out")).resolve()
LIMIT = 120
if os.name != "nt":   # the usual 8 MB of stack, whoever starts this, as tests/run.sh sets it
    import resource
    resource.setrlimit(resource.RLIMIT_STACK, (8 << 20, resource.getrlimit(resource.RLIMIT_STACK)[1]))


def tool(name):
    """A program of the package: on Linux too the compiler is built as shalimar.exe."""
    for folder in [PACKAGE] + ([Path(TOOLCHAIN), Path(TOOLCHAIN) / "bin"] if TOOLCHAIN else []):
        for named in (folder / (name + ".exe"), folder / name):
            if named.is_file():
                return named
    return PACKAGE / name


def run(command, cwd=None):
    try:
        done = subprocess.run([str(c) for c in command], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                              stderr=subprocess.STDOUT, timeout=LIMIT, cwd=cwd)
        return done.returncode & 0xFFFFFFFF, done.stdout.replace(b"\r", b"")
    except subprocess.TimeoutExpired:
        return -1, b"ran past the limit"


def outcome(case, level):
    """What the case prints and ends with, compiled at a level; or why it did not build."""
    name = "_".join(case.relative_to(ROOT).with_suffix("").parts) + "-O%d" % level
    program = OUT / (name + (".out" if TARGET == "tms6747" else EXE))
    command = [tool("shalimar"), "-O%d" % level, case.relative_to(ROOT).as_posix(), "-o", program]
    if TARGET:
        command.append("--target=" + TARGET)
    if TOOLCHAIN:
        command.append("--toolchain=" + TOOLCHAIN)
    status, said = run(command, cwd=ROOT)
    if status:
        return "did not build: " + said.decode(errors="replace").strip()[:200]
    if TARGET == "tms6747":
        status, printed = run([tool("sim6747"), "--run", "--main-status", program], cwd=ROOT)
    else:
        status, printed = run([program], cwd=ROOT)
    return status, said + printed


def fault(case):
    expected = case.with_suffix(".expected").read_bytes().replace(b"\r", b"")
    results = [outcome(case, level) for level in LEVELS]
    for level, result in zip(LEVELS, results):
        if isinstance(result, str):
            return "-O%d %s" % (level, result)
        if result != results[0] and b"Stack full in" in results[0][1]:
            return "stack"
        if result != results[0]:
            return "-O%d prints or ends otherwise than -O%d: %r" % (level, LEVELS[0], result[1][-120:])
        if not TARGET and result[1] != expected:
            return "-O%d output: %r" % (level, result[1][-120:])
    return None


OUT.mkdir(parents=True, exist_ok=True)
only = OPTIONS.get("only", "")
def isSound(case):
    check = case.with_suffix(".check").read_bytes() if case.with_suffix(".check").exists() else b""
    return b": error: " not in check and not any(line.startswith(b"Error: ") for line in check.splitlines())


cases = [case for folder in ("tests/cases", "tests/load", "examples") for case in sorted((ROOT / folder).glob("*.shm"))
         if case.with_suffix(".expected").exists() and only in case.name and isSound(case)
         and not (TARGET == "tms6747" and case.with_suffix(".tms6747").exists())]
with ThreadPoolExecutor(int(OPTIONS.get("jobs", "1"))) as pool:
    faults = list(pool.map(fault, cases))
for case, reason in zip(cases, faults):
    if reason and reason != "stack":
        print("FAIL %s (%s)" % (case.relative_to(ROOT).as_posix(), reason))
failed = sum(1 for reason in faults if reason and reason != "stack")
roomier = sum(1 for reason in faults if reason == "stack")
print("%d passed, %d failed, %d with room on the stack at a higher level, at levels %s%s" %
      (len(cases) - failed - roomier, failed, roomier, LEVELS, " for " + TARGET if TARGET else ""))
sys.exit(failed != 0)
