# speed.py - 2026-12-27 - G. R. Akhtar
# The kernels of speed/kernels, built by shalimar at -O0, -O1 and -O2 and, through c2s, by the C compilers that
# are the yardstick; every output checked, the runs interleaved, the medians and their ratios printed.
#
#   python speed.py <toolchain folder> [--target=x86_64-windows|x86_64-linux|tms6747] [--runs=N]
#                   [--only=a,b] [--skip=sn-O0] [--old=<another shalimar>] [--cl6x=<TI compiler folder>,...] [--keep]
#                   [--toolchain=<folder of GRIDE's tools and libraries, where they are not beside shalimar>]
#                   [--c90, for tms6747: GRIDE's c90 beside TI's compilers]
#                   [--ti=<folder of CCS 5.5>, for tms6747: the cycles of TI's own simulator]
#
# The toolchain folder holds shalimar, c2s, c90 and what they build with. On Windows run it where cl is known
# (vcvars64); on Linux gcc is the system's. For tms6747 the measure is sim6747's cycles from main; with --ti it
# is the whole program's cycles on TI's cycle-accurate simulator of the C6747, one session after another, with
# what speed/ti holds of GRIDE's scripts for it.
import os
import re
import shutil
import statistics
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
TOOLS = Path(sys.argv[1]).resolve()
OPTIONS = dict(a[2:].split("=", 1) if "=" in a else (a[2:], "1") for a in sys.argv[2:])
TARGET = OPTIONS.get("target", "x86_64-windows" if os.name == "nt" else "x86_64-linux")
RUNS = int(OPTIONS.get("runs", "5"))
TOOLCHAIN = OPTIONS.get("toolchain", "")   # GRIDE's tools and libraries, where they are not beside shalimar
WORK = HERE / "out" / TARGET
EXE = ".exe" if os.name == "nt" else ""
C6X = TARGET == "tms6747"
TI = Path(OPTIONS["ti"]) if "ti" in OPTIONS else None
# On the C6747 a kernel does a part of the work, so that the simulators finish.
SCALES = {"loops": 2, "sieve": 1, "matmul": 1, "sort": 1, "fib": 22, "text": 12, "gauss": 2, "prime": 1,
          "scan": 60, "arrays": 12, "mandel": 1, "queens": 6}

# The helpers c2s writes check an int's range through a double. These check it in 64 bits, or not at all.
CHECKED = {"add": "+", "sub": "-", "mul": "*"}


def tool(name):
    for folder in [TOOLS] + ([Path(TOOLCHAIN), Path(TOOLCHAIN) / "bin"] if TOOLCHAIN else []):
        for named in (folder / (name + ".exe"), folder / name):
            if named.is_file():
                return str(named)
    return str(TOOLS / name)


def run(command, **more):
    return subprocess.run([str(c) for c in command], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE, **more)


def scaled(kernel):
    text = kernel.read_text()
    if C6X:
        text = re.sub(r"int SCALE :: \d+", "int SCALE :: %d" % SCALES[kernel.stem], text)
        text = text.replace("char mark[200000]", "char mark[20000]").replace("int v[40000]", "int v[3000]")
        text = text.replace("int N :: 60", "int N :: 20").replace("int N :: 80", "int N :: 24")
        text = text.replace("to 400000 {", "to 300 {").replace("130001 step", "101001 step").replace("to 60000 {", "to 600 {")
        text = text.replace("i < 120", "i < 24").replace("j < 120", "j < 24")
    path = WORK / kernel.name
    path.write_text(text)
    return path


def helpers(text, how):
    def tight(match):
        name, sign = match.group(1), CHECKED[match.group(1)]
        if how == "plain":
            return "static int c2s_%s_int(int a, int b, const char *at) { (void)at; return (int)((unsigned)a %s (unsigned)b); }" % (name, sign)
        return ("static int c2s_%s_int(int a, int b, const char *at) { long long r = (long long)a %s b; "
                "if (r != (int)r) c2s_int((double)r, \"%s\", at); return (int)r; }" % (name, sign, sign))
    return re.sub(r"static int c2s_(add|sub|mul)_int\(int a, int b, const char \*at\) \{[^\n]*\}", tight, text)


class Build:
    def __init__(self, name, program, command=None):
        self.name, self.program, self.command = name, program, command or [program]
        self.times, self.size = [], 0


def shalimar(compiler, source, level, name):
    program = WORK / ("%s-%s%s" % (source.stem, name, ".out" if C6X else EXE))
    more = ["--toolchain=" + TOOLCHAIN] if TOOLCHAIN else []
    done = run([compiler, level, "--target=" + TARGET, source, "-o", program] + more)
    if done.returncode:
        return None, (done.stdout + done.stderr).decode(errors="replace")
    listing = program.with_suffix(".s")
    run([compiler, level, "--target=" + TARGET, "-S", source, "-o", listing])
    return program, ""


def c_builds(source):
    """The C that c2s makes of the kernel, three ways, by each C compiler there is."""
    made = WORK / (source.stem + ".c")
    done = run([tool("c2s"), "--to-c", source, "-o", made])
    if done.returncode:
        return []
    builds = []
    for how in ("c2s", "checked", "plain"):
        text = made.read_text() if how == "c2s" else helpers(made.read_text(), how)
        c = WORK / ("%s-%s.c" % (source.stem, how))
        c.write_text(text)
        if C6X:
            for folder in filter(None, OPTIONS.get("cl6x", "").split(",")):
                version = Path(folder).name.split("_")[-1]
                out = WORK / ("%s-%s-%s.out" % (source.stem, how, version))
                if cl6x(Path(folder), c, out):
                    builds.append(Build("%s/cl6x-%s" % (how, version), out, [tool("sim6747"), "--run", "-c", out]))
            out = WORK / ("%s-%s-c90.out" % (source.stem, how))
            if OPTIONS.get("c90") and c90_6x(c, out):   # asked for: c90 takes minutes over one of these for the C6747
                builds.append(Build("%s/c90" % how, out, [tool("sim6747"), "--run", "-c", out]))
            continue
        compilers = [("cl", ["cl", "/nologo", "/O2", c, "/Fe:%s", "/Fo:" + str(WORK) + os.sep])] if os.name == "nt" else \
                    [("gcc", ["gcc", "-O2", c, "-o", "%s", "-lm"])]
        compilers.append(("c90", [tool("c90"), "-O2", c, "-o", "%s"]))
        for compiler, command in compilers:
            out = WORK / ("%s-%s-%s%s" % (source.stem, how, compiler, EXE))
            done = run([str(part).replace("%s", str(out)) for part in command], cwd=WORK)
            if done.returncode == 0 and out.exists():
                builds.append(Build("%s/%s" % (how, compiler), out))
    return builds


def c90_6x(c, out):
    """GRIDE's own C compiler, assembler and linker, with its library."""
    listing, obj = c.with_suffix(".s"), c.with_suffix(".obj")
    steps = [[tool("c90"), "-S", "-arch", "tms6747", "-nologo", "-O2", c, "-o", listing],
             [tool("asm6x"), listing, "-o", obj],
             [tool("lnk6x"), "-mv6740", "--abi=eabi", "-i", Path(TOOLCHAIN or TOOLS) / "lib" / "tms6747", HERE / "c6747.cmd", obj,
              "-l", "rts6x.lib", "-o", out]]
    for step in steps:
        if run(step, cwd=WORK).returncode:
            return False
    return out.exists()


def cl6x(folder, c, out):
    """TI's compiler and linker, with TI's library, as CCS builds a program for the C6747."""
    binary = folder / "bin"
    command = [binary / ("cl6x" + EXE), "-mv6740", "--abi=eabi", "-O2", "-I", folder / "include", c, "-z", "--rom_model",
               "--stack_size=0x100000", "--heap_size=0x100000", "-i", folder / "lib", "-l", "libc.a",
               HERE / "c6747.cmd", "-o", out]
    done = run(command, cwd=WORK)
    return done.returncode == 0 and out.exists()


def on_ti(program):
    """One session of TI's simulator: the cycles it counts, and what the program printed."""
    said = Path(program).with_suffix(".cio")
    said.unlink(missing_ok=True)
    dss = TI / "ccs_base" / "scripting" / "bin" / ("dss.bat" if os.name == "nt" else "dss.sh")
    setup = HERE / "ti" / ("c6747ca-windows.ccxml" if os.name == "nt" else "c6747ca-linux.ccxml")
    done = run([dss, (HERE / "ti" / "runca.js").as_posix(), setup.as_posix(), Path(program).as_posix(), said.as_posix(),
                "0", "600000", "cache"])
    found = re.search(rb"RESULT [^\n]*count=(\d+)", done.stdout + done.stderr)
    return int(found.group(1)) if found else 0, said.read_bytes().replace(b"\r", b"") if said.exists() else b""


def once(build):
    if TI:
        return on_ti(build.program)
    start = time.perf_counter()
    done = run(build.command)
    elapsed = time.perf_counter() - start
    output = done.stdout.replace(b"\r", b"")
    if C6X:   # sim6747 ends with a line of its own: CYCLES count=...
        found = re.search(rb"CYCLES count=(\d+)[^\n]*\n?", output + done.stderr)
        elapsed = int(found.group(1)) if found else 0
        output = re.sub(rb"CYCLES count=[^\n]*\n?", b"", output)
    return elapsed, output


def code_size(build):
    """The lines of the assembly the compiler writes for a kernel, as tests/sizes.py counts a case."""
    listing = Path(build.program).with_suffix(".s")
    return listing.read_text("latin1").count("\n") if listing.exists() else 0


def measure(kernel):
    source = scaled(kernel)
    builds, said = [], ""
    compilers = [("sn", tool("shalimar"))] + ([("old", OPTIONS["old"])] if "old" in OPTIONS else [])
    for label, compiler in compilers:
        for level in ("-O0", "-O1", "-O2"):
            if (label == "old" and level != "-O2") or (label + level) in OPTIONS.get("skip", "").split(","):
                continue
            program, said = shalimar(compiler, source, level, label + level)
            if program:
                command = [tool("sim6747"), "--run", "-c", program] if C6X else [program]
                builds.append(Build(label + level, program, command))
            else:
                print("  %s %s did not build: %s" % (label, level, said.strip()[:300]))
    for build in builds:
        build.size = code_size(build)
    builds += c_builds(source)

    expected = None
    for build in builds:   # once unmeasured: the system reads a new program slowly
        elapsed, output = once(build)
        if expected is None:
            expected = output
        # A program that TI's library prints for says nothing in sim6747: its output cannot be checked there.
        build.sound = output == expected or (C6X and not TI and "cl6x" in build.name and output == b"")
        if not build.sound:
            print("  %s prints %r, not %r" % (build.name, output[:80], expected[:80]))
        elif C6X:   # a simulator counts the same each time
            build.times.append(elapsed)
    for _ in range(0 if C6X else RUNS):
        for build in builds:
            if build.sound:
                build.times.append(once(build)[0])
    return builds


def main():
    if not OPTIONS.get("keep"):
        shutil.rmtree(WORK, ignore_errors=True)
    WORK.mkdir(parents=True, exist_ok=True)
    only = OPTIONS.get("only", "").split(",") if "only" in OPTIONS else None
    kernels = [k for k in sorted((HERE / "kernels").glob("*.shm")) if not only or k.stem in only]
    table, names, sizes = [], [], []
    for kernel in kernels:
        builds = measure(kernel)
        row = {b.name: statistics.median(b.times) for b in builds if b.times}
        table.append((kernel.stem, row))
        sizes.append((kernel.stem, {b.name: b.size for b in builds if b.size}))
        names += [b.name for b in builds if b.name not in names]
        print(kernel.stem, " ".join("%s=%s" % (n, show(v)) for n, v in row.items()), flush=True)

    unit = "cycles" if C6X else "ms"
    print("\n%s, %s (median of %d)" % (TARGET, unit, 1 if C6X else RUNS))
    print("%-8s" % "kernel" + "".join("%16s" % n for n in names))
    for kernel, row in table:
        print("%-8s" % kernel + "".join("%16s" % (show(row[n]) if n in row else "-") for n in names))
    print("\nsn-O2 against each, as a ratio of time (1.00 is level; below it shalimar is faster)")
    others = [n for n in names if n != "sn-O2"]
    print("%-8s" % "kernel" + "".join("%16s" % n for n in others))
    products = {n: [] for n in others}
    for kernel, row in table:
        line = "%-8s" % kernel
        for n in others:
            if n in row and row.get("sn-O2"):
                ratio = row["sn-O2"] / row[n]
                products[n].append(ratio)
                line += "%16.2f" % ratio
            else:
                line += "%16s" % "-"
        print(line)
    print("%-8s" % "geomean" + "".join("%16s" % ("%.2f" % statistics.geometric_mean(products[n]) if products[n] else "-") for n in others))


    levels = [n for n in names if any(n in row for _, row in sizes)]
    print("\nlines of assembly")
    print("%-8s" % "kernel" + "".join("%16s" % n for n in levels))
    for kernel, row in sizes:
        print("%-8s" % kernel + "".join("%16s" % row.get(n, "-") for n in levels))
    print("%-8s" % "all" + "".join("%16d" % sum(row.get(n, 0) for _, row in sizes) for n in levels))


def show(value):
    return "%d" % value if C6X else "%.1f" % (value * 1000)


main()
