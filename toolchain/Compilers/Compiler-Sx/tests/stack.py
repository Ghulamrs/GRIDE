# stack.py - 2027-01-02 - G. R. Akhtar
# The stack under the matrix types: a program that fills it says so, and never crashes or prints another number.
#
#   python tests/stack.py <compiler> [--toolchain=<folder>] [--target=tms6747|x86_64-windows] [--all]
#                                [--jobs=N] [--only=<name>] [--rooms=<KB>,...] [--levels=-O0,...] [--keep=<folder>]
#
# Each operation is done at every depth of a recursion that fills the stack, in rooms from small to large, and then
# many times in a loop in a small room. Around it lie two matrices, and under it one of every caller, that must
# keep their numbers. On the C6747 nothing lies below the stack, so that a write past its end stops sim6747.
import re
import subprocess
import sys
import tempfile
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

COMPILER = Path(sys.argv[1]).resolve()
OPTIONS = dict(a[2:].split("=", 1) if "=" in a else (a[2:], "1") for a in sys.argv[2:])
TOOLCHAIN = Path(OPTIONS.get("toolchain", ".")).resolve()
TARGET = OPTIONS.get("target", "x86_64-windows" if sys.platform == "win32" else "")
ALL = "all" in OPTIONS
KB = 1024
DEPTH = 100
ROOMS = {"tms6747": [16, 24, 32, 48, 64, 96, 128, 192, 256, 1024], "x86_64-windows": [64, 128, 192, 248, 256, 312, 320, 384, 8192],
         "": [100, 128, 160, 200, 256, 512, 8192]}[TARGET]
# The matrices a call keeps, their rows and columns. Windows gives no program less than 256 KB, which takes more to fill.
PADS = [(1, 3, 4), (1, 3, 11), (1, 7, 10), (1, 10, 13), (1, 16, 16), (2, 13, 16), (3, 12, 13)]
if not ALL:
    PADS = PADS[4:] if TARGET == "x86_64-windows" else [PADS[1], PADS[3], PADS[5]]
LEVELS = ["-O0", "-O1", "-O2", "-g", "--debug"] if ALL else ["-O0", "-O2"]
if "levels" in OPTIONS:
    LEVELS = OPTIONS["levels"].split(",")
if "rooms" in OPTIONS:
    ROOMS = [int(room) for room in OPTIONS["rooms"].split(",")]
TURNS = 2000 if TARGET == "tms6747" else 100000   # a hundredth of them for what prints, or is 16 by 16 in sim6747
STOPPED = re.compile(r"Error: (line \d+: )?Stack (full in '\w+' - too many calls deep for what each holds|too small for what main\(\) holds)\n$")

# What is done with k, a whole number from 0 to 6, and the whole number it must give.
WORKS = {
    "solve": ("matrix<2,2> A : {2., 0.; 0., 4.}\nmatrix<2> b : {2. * k, 4. * k}\nmatrix<2> x : b / A\nint got : int(x[0] + x[1])", lambda k: 2 * k),
    "inverse": ("matrix<2,2> A : {2., 0.; 0., 4.}\nmatrix<2> b : {2. * k, 4. * k}\nmatrix<2> x : !A * b\nint got : int(x[0] + x[1])", lambda k: 2 * k),
    "determinant": ("matrix<2,2> A : {2., 1. * k; 0., 4.}\nint got : int((real)A)", lambda k: 8),
    "solve16": ("matrix<16,16> A : (matrix<16,16>)2.\nmatrix<16> b\nb[15] : 2. * k\nmatrix<16> x : b / A\nint got : int(x[15])", lambda k: k),
    "inverse16": ("matrix<16,16> A : (matrix<16,16>)2.\nA : !A\nint got : int(A[15][15] * 2. * k)", lambda k: k),
    "square16": ("matrix<16,16> A : (matrix<16,16>)2.\nA : A * A\nint got : int(A[15][15]) * k", lambda k: 4 * k),
    "given16": ("matrix<16,16> A : (matrix<16,16>)(1. * k)\nmatrix<16,16> B : doubled(A)\nint got : int(A[15][15] + B[15][15])", lambda k: 3 * k),
    "product": ("matrix<3,3> A : {0., 1., 0.; 0., 0., 1.; 1., 0., 0.}\nmatrix<3> v : {1. * k, 2., 3.}\nv : A * (A * v)\nint got : int(v[1])", lambda k: k),
    "slerp": ("quat q : qrotrix.aboutZ(0.2)\nq : q.slerp(qrotrix.aboutZ(0.8), 0.5)\nint got : ((q ^ qrotrix.aboutZ(0.5)) > 0.999999999) * k", lambda k: k),
    "between": ("matrix<3> a : {1., 0., 0.}\nmatrix<3> b : {0., 1., 0.}\nmatrix<3> v : quat.between(a, b) * (a * (1. * k))\nint got : int(v[1] + 0.5)", lambda k: k),
    "rotrix_of_array": ("real y[3][3] : {{0., -1., 0.}, {1., 0., 0.}, {0., 0., 1.}}\nrotrix R : y\nmatrix<3> v : {1. * k, 0., 0.}\nv : R * v\nint got : int(v[1] + 0.5)", lambda k: k),
    "quat_of_array": ("real w[3] : {0., 0., pi / 2.}\nquat q : w\nmatrix<3> v : {1. * k, 0., 0.}\nv : q * v\nint got : int(v[1] + 0.5)", lambda k: k),
    "array_given": ("real y[3][3] : {{0., -1., 0.}, {1., 0., 0.}, {0., 0., 1.}}\nmatrix<3> v : {1. * k, 0., 0.}\nmatrix<3> x : turned(y, v)\nint got : int(x[1])", lambda k: k),
    "plain": ("real a : 7. * k\nreal b : a / 7.\nint got : int(b + 0.5)", lambda k: k),
    "print": ("matrix<2,3> A : {1. * k, 0.1, 1e300; 2.5, -0., 12345.678}\n? A\nint got : k", lambda k: k),
}
HELPERS = """fun <matrix<16,16>> = doubled(M: matrix<16,16>) {
  M : M + M
  return M
}
fun <matrix<3>> = turned(a[][]: real, v: matrix<3>) {
  return a * v
}
fun <> = mark(&M: matrix<3,3>, by: real) {
  M : (matrix<3,3>)by
}
fun <int> = spoiled(&G: matrix<3,3>, &H: matrix<3,3>) {
  return (G != (matrix<3,3>)7.) + (H != (matrix<3,3>)9.)
}
"""
AROUND = "matrix<3,3> G\nmark(G, 7.)\n%s\nmatrix<3,3> H\nmark(H, 9.)\n%s\nif spoiled(G, H) > 0 {\n  ? \"a neighbour is spoiled\"\n}\n"


def indented(text, by):
    return "".join(" " * by + line + "\n" for line in text.splitlines())


def around(body):
    """The neighbours are declared on the two sides of what the work declares, and looked at after it."""
    return indented(AROUND % tuple(body.split("\n", 1)), 2)


def deep(body, pad):
    copies, rows, columns = pad
    names = ["kept%d" % i for i in range(copies)]
    every = "  for i : 0 to %d {\n    for j : 0 to %d {\n%%s    }\n  }\n" % (rows - 1, columns - 1)
    return (HELPERS + "fun <int> = work(k: int) {\n" + around(body) + "  return got\n}\nfun <int> = down(n: int) {\n" +
            "".join("  matrix<%d,%d> %s\n" % (rows, columns, name) for name in names) +
            every % "".join("      %s[i][j] : n + i * j + %d\n" % (name, i) for i, name in enumerate(names)) +
            "  int mine : work(n % 7)\n  if n > 0 {\n    mine : mine + down(n - 1)\n  }\n" +
            every % "".join("      if %s[i][j] != n + i * j + %d {\n        ? \"a caller's matrix is spoiled\"\n      }\n" % (name, i)
                            for i, name in enumerate(names)) +
            "  return mine\n}\nfun <> = main() {\n  ? down(%d)\n}\n" % DEPTH)


def turning(body, turns):
    return HELPERS + "fun <> = main() {\n  int total : 0\n  for turn : 1 to %d {\n    int k : turn %% 7\n" % turns + \
        indented(around(body), 2) + "    total +: got\n  }\n  ? total\n}\n"


def turned(name):
    return TURNS // 100 if name == "print" or (TARGET == "tms6747" and "16" in name) else TURNS


def run(command, folder, **more):
    try:
        done = subprocess.run([str(part) for part in command], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                              stderr=subprocess.STDOUT, cwd=str(folder), timeout=300, **more)
    except subprocess.TimeoutExpired:
        return -99, "ran past 300 s"
    return done.returncode, done.stdout.decode("latin1").replace("\r", "")


def must(command, folder):
    status, said = run(command, folder)
    if status:
        sys.exit("stack: %s\n%s" % (" ".join(map(str, command)), said))


def tool(name):
    return next(path for folder in (TOOLCHAIN, TOOLCHAIN / "bin") for path in (folder / name, folder / (name + ".exe")) if path.is_file())


def compiled(folder, level):
    if not TARGET:
        must([COMPILER, level, "a.shm", "-o", "a"], folder)
    else:
        must([COMPILER, level, "-c", "--target=" + TARGET, "--toolchain=%s" % TOOLCHAIN, "a.shm", "-o", "a.obj"], folder)


def ran(folder, room, level):
    """The program with 'room' bytes of stack: how it ended and what it said."""
    if TARGET == "tms6747":
        sections = ".text .const .data .bss .far .fardata .neardata .rodata .cinit .init_array .switch .cio .sysmem"
        (folder / ("%d.cmd" % room)).write_text(
            "--rom_model\n--stack_size=%d\n--heap_size=0x100000\nMEMORY { STACK : origin = 0xC0000000, length = 0x%X\n"
            "RAM : origin = 0xC1000000, length = 0x04000000 }\nSECTIONS {\n.stack > STACK\n%s\n}\n"
            % (room, room, "\n".join(name + " > RAM" for name in sections.split())))
        must([tool("lnk6x"), "-mv6740", "--abi=eabi", "-i", TOOLCHAIN / "lib" / "tms6747", "%d.cmd" % room, "a.obj",
              "-l", "shmrt6xd.lib" if level == "--debug" else "shmrt6x.lib", "-l", "rts6x.lib", "-m", "%d.map" % room, "-o", "%d.out" % room], folder)
        return run([tool("sim6747"), "--run", "%d.out" % room], folder)
    if TARGET == "x86_64-windows":
        library = TOOLCHAIN / "lib" / "x86_64-windows"
        must([tool("link"), "/nologo", "/subsystem:console", "/stack:%d" % room, "/out:%d.exe" % room, "a.obj"] +
             [library / (name + ".lib") for name in ("shmrtd" if level == "--debug" else "shmrt", "grtstart", "grtcompat", "grtcxx", "grtc", "grtwin", "kernel32")], folder)
        return run([folder / ("%d.exe" % room)], folder)
    import resource
    hard = resource.getrlimit(resource.RLIMIT_STACK)[1]
    return run([folder / "a"], folder, env={}, preexec_fn=lambda: resource.setrlimit(resource.RLIMIT_STACK, (room, hard)))


def judged(name, status, said, whole):
    """'whole', 'stopped', or what is wrong: a program that stops has printed the beginning of the whole."""
    if status == 0 and said == whole:
        return "whole"
    stop = STOPPED.search(said)
    if status == 1 and stop and whole.startswith(said[:stop.start()]):
        return "stopped"
    return "status %d: %s" % (status, said[-160:].strip().replace("\n", " | ") or "said nothing")


def check(job):
    name, level, pad, place = job
    body, gives = WORKS[name]
    folder = place / ("%s%s_%s" % (name, level, "x".join(map(str, pad)) if pad else "turns"))
    folder.mkdir()
    (folder / "a.shm").write_text(deep(body, pad) if pad else turning(body, turned(name)))
    compiled(folder, level)
    turns = range(DEPTH + 1) if pad else range(1, turned(name) + 1)
    total = str(sum(gives(k % 7) for k in turns))

    # With the most room it runs to its end. What it prints on the way is then what every other room must begin with.
    status, whole = ran(folder, ROOMS[-1] * KB, level)
    if status or whole.split()[-1:] != [total] or "spoiled" in whole or (name != "print" and len(whole.split()) != 1):
        return [(name, level, pad, ROOMS[-1], "must give %s: status %d: %s" % (total, status, whole[-160:].strip()))], Counter()
    faults, seen = [], Counter(whole=1)
    for room in ROOMS[:-1] if pad else ROOMS[:-1][2:3]:
        verdict = judged(name, *ran(folder, room * KB, level), whole)
        seen[verdict if verdict in ("whole", "stopped") else "fault"] += 1
        if verdict not in ("whole", "stopped") or (verdict == "stopped" and not pad and "16" not in name):
            faults.append((name, level, pad, room, verdict))
    return faults, seen


def main():
    names = [name for name in WORKS if OPTIONS.get("only", name) == name]
    with tempfile.TemporaryDirectory() as made, ThreadPoolExecutor(int(OPTIONS.get("jobs", 2))) as pool:
        place = Path(OPTIONS.get("keep", made)).resolve()
        place.mkdir(exist_ok=True)
        jobs = [(name, level, pad, place) for name in names for level in LEVELS for pad in PADS + [None]]
        answers = list(pool.map(check, jobs))
    seen = sum((count for _, count in answers), Counter())
    faults = [fault for found, _ in answers for fault in found]
    for name, level, pad, room, verdict in faults:
        print("FAIL %s %s, %s, %d KB of stack: %s" % (name, level, "%d reals kept by a call" % (pad[0] * pad[1] * pad[2]) if pad else "in a loop", room, verdict))
    print("matrix stack%s: %d programs, %d runs to the end, %d stopped with the message, %d faults" %
          (" on " + TARGET if TARGET else "", len(jobs), seen["whole"], seen["stopped"], len(faults)))
    sys.exit(len(faults) != 0)


main()
