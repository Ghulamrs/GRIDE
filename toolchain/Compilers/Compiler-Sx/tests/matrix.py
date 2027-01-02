# matrix.py - 2027-01-02 - G. R. Akhtar
# The matrix programs at every level: python3 tests/matrix.py <compiler> [--target=tms6747] [--toolchain=<folder>]
# Each prints what its .expected records, and one named stop_ ends with 1 after saying why and on which line.
# One named err_ is refused with the messages its .check records.
# For tms6747 they run in the toolchain's sim6747; else on this machine.
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

COMPILER = Path(sys.argv[1]).resolve()
OPTIONS = dict(a[2:].split("=", 1) for a in sys.argv[2:])
TMS = OPTIONS.get("target") == "tms6747"
TOOLCHAIN = Path(OPTIONS.get("toolchain", COMPILER.parent.parent)).resolve()
PROGRAMS = sorted((Path(__file__).resolve().parent / "matrix").glob("*.shm"))


def run(command, folder=None):
    made = subprocess.run([str(part) for part in command], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, cwd=folder, timeout=600)
    return made.returncode, made.stdout.replace(b"\r", b"")


def check(job):
    program, level, out = job
    if program.stem.startswith("err_"):
        status, said = run([COMPILER, "--check", program.name], program.parent)
        refused = status and said == program.with_suffix(".check").read_bytes()
        return "" if refused else "%s is not refused as recorded" % program.stem
    made = out / (program.stem + level)
    command = [COMPILER, level, program, "-o", made]
    if TMS:
        command += ["--target=tms6747", "--toolchain=%s" % TOOLCHAIN]
    status, said = run(command)
    if status:
        return "%s %s did not build: %s" % (program.stem, level, said.decode(errors="replace"))
    status, printed = run([TOOLCHAIN / "bin/sim6747.exe", "--run", made] if TMS else [made])
    if said + printed != program.with_suffix(".expected").read_bytes():
        return "%s %s prints another text" % (program.stem, level)
    if status != (1 if program.stem.startswith("stop_") else 0):
        return "%s %s ended with %d" % (program.stem, level, status)
    return ""


with tempfile.TemporaryDirectory() as folder, ThreadPoolExecutor(6) as pool:
    jobs = [(program, level, Path(folder)) for program in PROGRAMS
            for level in (("-O0",) if program.stem.startswith("err_") else ("-O0", "-O1", "-O2"))]
    faults = [fault for fault in pool.map(check, jobs) if fault]
print(*faults, sep="\n", end="\n" if faults else "")
print("matrix: %d programs at three levels, %d faults" % (len(PROGRAMS), len(faults)))
sys.exit(1 if faults else 0)
