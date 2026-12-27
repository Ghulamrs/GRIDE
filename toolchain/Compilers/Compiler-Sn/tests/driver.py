# driver.py - 2026-12-26 - G. R. Akhtar
# The command line: python tests/driver.py <compiler>
# What each option does, which files are written, and how the compiler ends: 0 done, 1 the program has errors,
# 2 the command or a tool failed. Nothing here is linked.
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

COMPILER = str(Path(sys.argv[1]).resolve())
TARGETS = {"x86_64-linux": "s", "arm64-darwin": "s", "x86_64-windows": "asm", "tms6747": "s"}
SYSTEM = os.name != "nt"   # a C++ compiler of the system's own
SOUND = "fun <> = main() {\n  ? 6 * 7\n}\n"
WRONG = "fun <> = main() {\n  ? x\n}\n"
faults = []
checks = 0


def expect(what, holds):
    global checks
    checks += 1
    if not holds:
        faults.append(what)


class Run:
    """One run of the compiler in a folder of its own that holds 'files' and nothing else."""

    def __init__(self, *arguments, environment=None, **files):
        with tempfile.TemporaryDirectory() as folder:
            for name, text in files.items():
                path = Path(folder, name.replace("__", "/").replace("_", "."))
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(text.encode())
            before = self.names(folder)
            done = subprocess.run([COMPILER, *arguments], cwd=folder, env=dict(os.environ, **(environment or {})), stdin=subprocess.DEVNULL,
                                  stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=60)
            self.status = done.returncode
            self.out = done.stdout.decode("latin1").replace("\r", "")
            self.err = done.stderr.decode("latin1").replace("\r", "")
            self.made = {name: Path(folder, name).read_bytes().decode("latin1") for name in self.names(folder) - before}

    @staticmethod
    def names(folder):
        return {path.relative_to(folder).as_posix() for path in Path(folder).rglob("*") if path.is_file()}


def usage_and_status():
    for arguments in ([], ["--nonsense", "a.shm"], ["-o"]):
        run = Run(*arguments, a_shm=SOUND)
        expect("%s ends with 2 and the usage" % arguments, run.status == 2 and "usage: shalimar" in run.err)
        expect("an option it does not have is named", "--nonsense" not in arguments or "unknown option --nonsense" in run.err)
    for option in ("-masm=gnu", "-O3"):
        run = Run(option, "-S", "a.shm", a_shm=SOUND)
        expect(option + " is refused rather than ignored", run.status == 2 and "unknown option " + option in run.err and not run.made)
    run = Run("--version")
    lines = run.out.split("\n")
    expect("--version is what GRIDE looks for: " + run.out, run.status == 0 and len(lines) == 3 and not run.err and
           re.match(r"shalimar \d+(\.\d+)+ - \S", lines[0]) and lines[1].endswith("G. R. Akhtar"))
    run = Run("--help")
    expect("--help prints the usage", run.status == 0 and "usage: shalimar" in run.out)
    run = Run("--target=vax", "a.shm", a_shm=SOUND)
    expect("an unknown target ends with 2", run.status == 2 and "unknown target vax" in run.err)
    run = Run("absent.shm")
    expect("a file that is not there ends with 2", run.status == 2 and "cannot read absent.shm" in run.err)
    run = Run("--check", "a.shm", a_shm=WRONG)
    expect("an error ends with 1, on standard output", run.status == 1 and "a.shm:2:5: error: Undefined variable 'x'" in run.out)
    run = Run("--check", "a.shm", a_shm=SOUND)
    expect("--check says nothing of a sound program", run.status == 0 and not run.out and not run.err and not run.made)


def assembly():
    for target, ending in TARGETS.items():
        run = Run("-S", "--target=" + target, "a.shm", a_shm=SOUND)
        expect("-S names its file for " + target, run.status == 0 and list(run.made) == ["a." + ending])
        run = Run("-S", "--target=" + target, "a.shm", "-o", "in here.txt", a_shm=SOUND)
        expect("-S -o for " + target, run.status == 0 and list(run.made) == ["in here.txt"] and "shm_user_main" in run.made["in here.txt"])
        expect("the assembly names its source first for " + target, run.made["in here.txt"].split("\n")[0].endswith(" a.shm"))
    run = Run("-S", "a.shm", a_shm=WRONG)
    expect("no assembly of a program with errors", run.status == 1 and not run.made)
    run = Run("-S", "a.shm", "-o", "no such folder/a.s", a_shm=SOUND)
    expect("assembly that cannot be written ends with 2", run.status == 2 and "cannot write" in run.err)
    run = Run("--ir", "a.shm", a_shm=SOUND)
    expect("--ir prints and writes nothing", run.status == 0 and "shm_user_main" in run.out and not run.made)
    listings = {Run("--ir", "--target=" + target, "a.shm", a_shm=SOUND).out for target in TARGETS}
    expect("the intermediate representation is one for all targets", len(listings) == 1)


def objects():
    plain = Run("-S", "a.shm", a_shm=SOUND)
    options = ["-O0", "-masm=masm", "--no-search", "-nologo"]
    run = Run("-S", *options, "a.shm", a_shm=SOUND)
    expect("GRIDE's options change nothing", run.status == 0 and not run.err and run.made == plain.made)
    for level in ("-O1", "-O2"):
        run = Run("-S", level, "a.shm", a_shm=SOUND)
        expect(level + " compiles", run.status == 0 and not run.err and list(run.made) == list(plain.made))
        # A listing for a debugger names the folder of its source: both are made in one.
        with tempfile.TemporaryDirectory() as folder:
            Path(folder, "a.shm").write_text(SOUND)
            both = []
            for more in ([level], []):
                done = subprocess.run([COMPILER, "-S", "-g", *more, "a.shm", "-o", "a.s"], cwd=folder, stdin=subprocess.DEVNULL)
                both.append(Path(folder, "a.s").read_bytes() if done.returncode == 0 else b"")
        expect(level + " with -g is -g", bool(both[0]) and both[0] == both[1])
    if SYSTEM:
        run = Run("-c", "a.shm", a_shm=SOUND)
        expect("-c names the object", run.status == 0 and list(run.made) == ["a.o"])
        run = Run("-c", "a.shm", "-o", "b.obj", a_shm=SOUND)
        expect("-c -o", run.status == 0 and list(run.made) == ["b.obj"])


def unwinding():
    text = "fun <> = main() {\n  real a\n}\n"
    listing = Run("-S", "--target=x86_64-windows", "a.shm", a_shm=text).made["a.asm"]
    functions = re.findall(r"\tPROC\b.*?\tENDP\n", listing, re.S)
    told = re.compile(r"PROC FRAME\n\tpush\trbp\n\t\.PUSHREG\trbp\n\tmov\trbp, rsp\n\t\.SETFRAME\trbp, 0\n.*\tsub\trsp, (\d+)\n"
                      r"\t\.ALLOCSTACK\t\1\n\t\.ENDPROLOG\n", re.S)
    expect("every function for Windows says how to unwind it", len(functions) == listing.count("\tENDP\n") >= 3 and all(told.search(each) for each in functions))


def source_lines():
    text = "int g : 4\nfun <int> = twice(&n: int) {\n  real x : 1.5\n  if n > 0 {\n    n : 2 * n\n  }\n  return n\n}\nfun <> = main() {\n  twice(g)\n}\n"
    listing = Run("--ir", "a.shm", a_shm=text).out
    expect("the representation names the globals", "global g: int in 0" in listing)
    twice = listing.split("function shmf_twice")[1].split("\nfunction")[0]
    expect("it names the variables of a function", "slot n: &int in 0" in twice and "slot x: real in" in twice)
    lines = [int(number) for number in re.findall(r"; line (\d+) of file 0", twice)]
    expect("each instruction has its line: %s" % lines, set(lines) == {2, 3, 4, 5, 7, 8} and lines[:3] == [2, 3, 4])


def quoted_names():
    if os.name == "nt":
        return   # no file there can have such a name
    for target, directive in (("x86_64-windows", ".FILE\t1, "), ("tms6747", ".dwpsn\tfile ")):
        run = Run("-g", "-S", "--target=" + target, 'a "b".shm', "-o", "out.s", **{'a "b"_shm': SOUND})
        lines = [line for line in run.made.get("out.s", "").split("\n") if directive in line]
        expect("a quote in a file's name does not end the string for " + target, lines and all(line.count('"') == 2 for line in lines))


def includes():
    once = "fun <> = greet() {\n  ? 1\n}\n"
    main = "fun <> = main() {\n  greet()\n}\n"
    run = Run("--check", "a.shm", a_shm='include "inc"\n' + SOUND, inc__b_shm=once)
    expect("a folder cannot be included", run.status == 1 and 'cannot read "inc"' in run.out)
    ways = ["b.shm", "./b.shm", "inc/../b.shm"]
    if Path(__file__.upper()).exists():
        ways.append("B.SHM")
    run = Run("--check", "a.shm", a_shm="".join('include "%s"\n' % way for way in ways) + main, b_shm=once, inc__c_shm=once)
    expect("one file included by several names is taken once: " + run.out, run.status == 0 and not run.out)


def several_files():
    program = "int n : 3\nfun <> = main() {\n  ? twice(n) show(1)\n}\nfun <int> = show(x: int) { return x }\n"
    twice = ("int calls : 0\nfun <int> = twice(x: int) {\n  calls +: 1\n  return show(x)\n}\nfun <int> = show(x: int) { return 2 * x }\n"
             "fun <> = main() {\n  helper()\n}\nfun <> = helper() {\n  ? twice(1)\n}\n")
    alone = "uses sin\nint n : 4\nfun <> = helper() {\n  ? 1\n}\nfun <> = main() { helper() }\n"
    run = Run("--check", "a.shm", "b.shm", a_shm=program, b_shm=twice)
    expect("a library's function of the program's name is refused: " + run.out,
           run.status == 1 and "b.shm:6:13: error: Function 'show' already defined (line 5)" in run.out)
    program, twice = program.replace(" show(1)", ""), twice.replace("return show(x)", "return 2 * x")
    run = Run("--ir", "a.shm", "b.shm", "c.shm", "./b.shm", a_shm=program, b_shm=twice, c_shm=alone)
    expect("only what is called comes from a library: " + run.out[:300] + run.err, run.status == 0 and
           re.findall("function shmf_(\\w+)", run.out) == ["show", "twice"] and run.out.count("shm_user_main") == 1)
    expect("the libraries used are told", run.err == "shalimar: also compiled b.shm\n")
    expect("a library's globals come with its functions, and only then", ": 2 globals" in run.out)
    run = Run("--check", "a.shm", "b.shm", a_shm='include "b.shm"\n' + program, b_shm=twice)
    expect("a library may be included too: " + run.out, run.status == 0)
    run = Run("--check", "a.shm", a_shm='include "b.shm"\n' + program, b_shm=twice)
    expect("a second main() is refused in one file and what it includes", run.status == 1 and "'main' already defined" in run.out)
    run = Run("--check", "a.shm", "b.shm", "c.shm", a_shm=program, b_shm=twice, c_shm=twice)
    expect("a function in two libraries is refused", run.status == 1 and "'twice' already defined" in run.out)
    run = Run("--check", "a.shm", "b.shm", a_shm="fun <> = two() {\n  ? 2\n}\n", b_shm=SOUND)
    expect("the program is the first file", run.status == 1 and "No main() function defined" in run.out)
    run = Run("-S", "a.shm", "b.shm", a_shm=program, b_shm=twice)
    expect("the assembly is the first file's", run.status == 0 and [name[:2] for name in run.made] == ["a."])
    run = Run("--check", "a.shm", "b.shm", a_shm=program)
    expect("a library that is not there ends with 2", run.status == 2 and "cannot read b.shm" in run.err)


def deep_programs():
    def holding(expression):
        return "fun <> = main() {\n  int n : 1\n  ? %s\n}\n" % expression

    many = 20000
    for what, text in {
        "brackets": holding("(" * many + "n" + ")" * many),
        "signs": holding("-" * many + "n"),
        "powers": holding("n" + " ^ n" * many),
        "lists": "fun <> = main() {\n  v : %s1%s\n}\n" % ("{" * many, "}" * many),
        "blocks": "fun <> = main() {\n%s%s}\n" % ("if 1 {\n" * many, "}\n" * many),
        "indexes": holding("n" + "[n" * many + "]" * many),
    }.items():
        run = Run("--check", "a.shm", a_shm=text)
        expect("too many nested %s are refused: %d %s" % (what, run.status, run.out[:80]),
               run.status == 1 and "error: Nested more than 256 deep" in run.out)
    run = Run("--check", "a.shm", a_shm=holding("n" + " + n" * many))
    expect("an endless sum is refused", run.status == 1 and "error: An expression of more than 2000 operations" in run.out)
    for expression in ("(" * 200 + "n" + ")" * 200, "n" + " + n" * 1900):
        for target in TARGETS:
            run = Run("-S", "--target=" + target, "a.shm", a_shm=holding(expression))
            expect("a deep expression compiles for " + target, run.status == 0)


def tools():
    run = Run("--target=tms6747", "--toolchain=tools", "a.shm", a_shm=SOUND, tools__readme_txt="empty")
    expect("a tool that the named folder lacks is not looked for elsewhere", run.status == 2 and "tools/asm6x" in run.err)
    expect("a build that fails writes nothing", not run.made)
    run = Run("--target=tms6747", "--toolchain=tools", "a.shm", a_shm=SOUND, environment={"SHALIMAR_AS": "my tools/asm"})
    expect("SHALIMAR_AS names the assembler", run.status == 2 and "my tools/asm" in run.err and "asm6x" not in run.err)
    if SYSTEM:
        expect("no shell is asked for a tool: " + run.err, run.err.startswith("shalimar: cannot start my tools/asm - ") and run.err.count("\n") == 2)
        with tempfile.TemporaryDirectory() as folder:
            recorder = Path(folder, "recorder")
            recorder.write_text("#!/bin/sh\nfor word in \"$@\"; do echo \"<$word>\"; done\nexit 1\n")
            recorder.chmod(0o755)
            name = "it's $(touch made) `touch made` %PATH% \"x\" ;&|<>*?~ .obj"
            run = Run("--target=tms6747", "--toolchain=tools", "-c", "a.shm", "-o", name, a_shm=SOUND, environment={"SHALIMAR_AS": str(recorder)})
        words = re.findall(r"^<(.*)>$", run.out, re.M)
        expect("a tool is given each word as it is: %s" % words, run.status == 2 and words[1:] == ["-o", name] and not run.made)


def foreign():
    declared = "uses <real> = half(x: real)\n" + SOUND.replace("6 * 7", "half(3.0)")
    exact, narrow = "double half(double x);\n", "float half(float x);\n"
    run = Run("-c", "a.shm", a_shm=declared, half_h=exact)
    expect("no object alone of a program that calls C: " + run.err, run.status == 2 and "'half'" in run.err and not run.made)
    run = Run("-S", "--target=tms6747", "--toolchain=tools", "a.shm", a_shm=declared, half_h=exact, tools__readme_txt="empty")
    expect("no assembly of a program that calls C when no compiler can check the call", run.status == 2 and "cpp11" in run.err and not run.made)
    if SYSTEM:
        run = Run("-S", "a.shm", a_shm=declared, half_h=exact)
        expect("-S writes the program and its checked bridge: %s %s" % (sorted(run.made), run.err), run.status == 0 and
               sorted(run.made) == ["a.bridge0.s", "a.s"] and "bridge a.bridge0.s\n" in run.made["a.s"].split("\n", 1)[0] + "\n" and
               "shmx_half" in run.made["a.bridge0.s"])
        run = Run("-S", "a.shm", a_shm=declared, half_h=narrow)
        expect("-S writes nothing of an unsafe call to C", run.status == 2 and "float cannot hold every real" in run.err and not run.made)
        run = Run("-S", "a.shm", "-o", "out/a.s", a_shm=declared, half_h=exact, out__a_bridge0_s="mine\n", out__keep_txt="mine\n")
        expect("-S overwrites no file of the user's with a bridge: " + run.err, run.status == 2 and "a.bridge0.s" in run.err and not run.made)
    if SYSTEM:
        run = Run("--check", "a.shm", a_shm=declared, half_h=exact)
        expect("--check passes a sound call to C: " + run.err, run.status == 0 and not run.err and not run.made)
        run = Run("--check", "a.shm", a_shm=declared, half_h=narrow)
        expect("--check refuses an unsafe call to C", run.status == 2 and "float cannot hold every real" in run.err and not run.made)
        run = Run("--check", "a.shm", a_shm=declared)
        expect("--check refuses a call to C that no header declares", run.status == 2 and "half.h" in run.err)


usage_and_status()
assembly()
objects()
source_lines()
quoted_names()
unwinding()
foreign()
includes()
several_files()
deep_programs()
tools()
for fault in faults:
    print("FAIL " + fault)
print("driver: %d checks, %d faults" % (checks, len(faults)))
sys.exit(len(faults) != 0)
