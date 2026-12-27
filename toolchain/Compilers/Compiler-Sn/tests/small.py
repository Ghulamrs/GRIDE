# small.py - 2026-12-27 - G. R. Akhtar
# Small programs, each for one fault that was mended, at -O0, -O1 and -O2: what each must print and, where a
# number of megabytes stands beside it, the most memory it may take. Linux and macOS only: the memory is the system's word.
#
#   python tests/small.py <package folder> [--only=<name>] [--out=<folder>]
import os
import subprocess
import sys
from pathlib import Path

PACKAGE = Path(sys.argv[1]).resolve()
OPTIONS = dict(a[2:].split("=", 1) for a in sys.argv[2:] if "=" in a)
OUT = Path(OPTIONS.get("out", "small-out")).resolve()

# name, megabytes or 0, what it prints, the program
PROGRAMS = [
    ("parameter_given_one_constant", 0, "-0.2500000", """
fun <real> = f(p: real, n: int) {
  int w : 0
  while w < 3 & (4 <= (n = 9)) { p : 0.1 }
  return p + 1.0
}
fun <> = main() {
  ? f(-1.25, 6)
}
"""),
]


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    failed = 0
    for name, megabytes, expected, text in PROGRAMS:
        if OPTIONS.get("only", "") not in name:
            continue
        source = OUT / (name + ".shm")
        source.write_text(text.lstrip())
        for level in (0, 1, 2):
            program = OUT / ("%s-O%d" % (name, level))
            made = subprocess.run([str(PACKAGE / "shalimar.exe"), "-O%d" % level, source.name, "-o", program.name], cwd=str(OUT),
                                  stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
            if made.returncode:
                failed += 1
                print("FAIL %s -O%d did not build: %s" % (name, level, made.stdout.decode(errors="replace").strip()[:300]))
                break
            ran = subprocess.Popen([str(program)], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
            said = ran.stdout.read().decode(errors="replace").strip()
            _, _, used = os.wait4(ran.pid, 0)
            taken = used.ru_maxrss / (1024.0 if sys.platform != "darwin" else 1048576.0)
            if said != expected:
                failed += 1
                print("FAIL %s -O%d prints %r, not %r" % (name, level, said[:200], expected))
            elif megabytes and taken > megabytes:
                failed += 1
                print("FAIL %s -O%d takes %.0f MB, more than %d" % (name, level, taken, megabytes))
    print("small: %d faults" % failed)
    sys.exit(failed != 0)


main()
