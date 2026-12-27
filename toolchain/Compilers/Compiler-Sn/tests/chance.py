# chance.py - 2026-12-27 - G. R. Akhtar
# Programs made by chance, each compiled at -O0, -O1 and -O2: what one prints and how it ends must be the same
# at every level. The programs reach for what the optimizer changes - arithmetic that may overflow, division,
# indexes in and out of range, loops, variables by reference, recursion, text - and about one in five is made
# to be stopped by the runtime, so that the message and its line are compared too.
#
#   python tests/chance.py <package folder> [--count=N] [--seed=N] [--target=tms6747] [--toolchain=<folder>]
#                          [--out=<folder>] [--keep] [--against=<another package folder>]
#
# With --against, what the other compiler's program does at -O0 is the measure of every level of this one.
# A program that differs is left in the out folder with its number, and the run ends with status 1.
import os
import random
import subprocess
import sys
from pathlib import Path

PACKAGE = Path(sys.argv[1]).resolve()
OPTIONS = dict(a[2:].split("=", 1) if "=" in a else (a[2:], "1") for a in sys.argv[2:])
TARGET = OPTIONS.get("target", "")
TOOLCHAIN = OPTIONS.get("toolchain", "")   # GRIDE's tools and libraries, where they are not beside the compiler
EXE = ".exe" if os.name == "nt" else ""
OUT = Path(OPTIONS.get("out", "chance-out")).resolve()
LIMIT = 60 if TARGET == "tms6747" else 10
ENDLESS = (-1, b"ran past the limit")
OTHER = next((path for path in (Path(OPTIONS["against"]).resolve() / name for name in ("shalimar.exe", "shalimar")) if path.is_file()), None) if "against" in OPTIONS else None


def tool(name):
    """A program of the package: on Linux too the compiler is built as shalimar.exe."""
    for folder in [PACKAGE] + ([Path(TOOLCHAIN), Path(TOOLCHAIN) / "bin"] if TOOLCHAIN else []):
        for named in (folder / (name + ".exe"), folder / name):
            if named.is_file():
                return named
    return PACKAGE / name


class Program:
    """One program: a few globals, functions that call those before them, and main."""

    def __init__(self, seed):
        self.r = random.Random(seed)
        self.lines = []
        self.depth = 0
        self.scopes = []
        self.functions = []   # (name, parameter kinds, result kind)
        self.names = 0
        self.fails = self.r.random() < 0.2
        self.loops = 0
        self.inside = 0       # the loops around the statement being written
        self.light = set()    # the functions with no loop: those a loop may call

    # ---- text ----

    def put(self, text):
        self.lines.append("  " * self.depth + text)

    def fresh(self, stem):
        self.names += 1
        return "%s%d" % (stem, self.names)

    def known(self, kind):
        return [name for scope in self.scopes for name, k in scope.items() if k == kind]

    def declare(self, name, kind):
        self.scopes[-1][name] = kind

    # ---- expressions ----

    def integer(self, depth=0):
        r = self.r
        pick = r.random()
        ints = self.known("int")
        if depth > 3 or pick < 0.25:
            if ints and r.random() < 0.7:
                return r.choice(ints)
            if r.random() < (0.3 if self.fails else 0.04):
                return str(r.choice([46341, 65536, 2147483647, 1000000]))
            return str(r.choice([0, 1, 2, 3, 5, 7, 10, 100]) if r.random() < 0.3 else r.randint(-9, 20))
        if pick < 0.55:
            op = r.choice(["+", "-", "*", "+", "-"])
            return "(%s %s %s)" % (self.integer(depth + 1), op, self.integer(depth + 1))
        if pick < 0.65:
            divisor = self.integer(depth + 1) if r.random() < (0.3 if self.fails else 0.02) else str(r.choice([1, 2, 3, 7, 10, -1, -3, 16]))
            return "(%s %s %s)" % (self.integer(depth + 1), r.choice(["/", "%"]), divisor)
        if pick < 0.72:
            return "(%s %s %s)" % (self.condition(depth + 1), r.choice(["&", "|"]), self.condition(depth + 1))
        if pick < 0.8:
            return self.element("int", depth)
        if pick < 0.85:
            return "int(%s)" % self.real(depth + 1)
        if pick < 0.88:
            return "(%s ^ %d)" % (self.integer(depth + 1), r.randint(0, 3))
        if pick < 0.91:
            texts = self.known("char[]")
            if texts:
                return "int(%s[%s])" % (r.choice(texts), self.index(8, depth))
        if pick < 0.94:
            arrays = self.known("int[]") + self.known("real[]") + self.known("char[]")
            if arrays:
                return "%s.row" % r.choice(arrays)
        if pick < 0.97:
            return "-%s" % self.integer(depth + 1)
        return self.call("int", depth) or self.integer(depth + 1)

    def real(self, depth=0):
        r = self.r
        pick = r.random()
        reals = self.known("real")
        if depth > 3 or pick < 0.3:
            if reals and r.random() < 0.7:
                return r.choice(reals)
            if r.random() < 0.06:   # no number, the endless ones, the zero below zero, the smallest
                return r.choice(["(1e308 * 10.0)", "((1e308 * 10.0) - (1e308 * 10.0))", "(0.0 * -1.0)", "(1e-300 * 1e-10)", "(-1e308 * 10.0)"])
            return r.choice(["0.0", "1.0", "0.5", "2.25", "-3.75", "1e3", "0.1", "1e-3", "3.0"])
        if pick < 0.65:
            return "(%s %s %s)" % (self.real(depth + 1), r.choice(["+", "-", "*", "/"]), self.real(depth + 1))
        if pick < 0.75:
            return "(%s %s %s)" % (self.integer(depth + 1), r.choice(["+", "*"]), self.real(depth + 1))
        if pick < 0.85:
            return self.element("real", depth)
        if pick < 0.9:
            return "real(%s)" % self.integer(depth + 1)
        return self.call("real", depth) or self.real(depth + 1)

    def condition(self, depth=0):
        r = self.r
        if r.random() < 0.7:
            return "(%s %s %s)" % (self.integer(depth + 1), r.choice(["=", "!=", "<", ">", "<=", ">="]), self.integer(depth + 1))
        if r.random() < 0.6:
            return "(%s %s %s)" % (self.real(depth + 1), r.choice(["<", ">", "<=", ">=", "=", "!="]), self.real(depth + 1))
        texts = self.known("char[]")
        if len(texts) > 1:
            return "(%s %s %s)" % (r.choice(texts), r.choice(["=", "<", ">"]), r.choice(texts))
        return "(%s != 0)" % self.integer(depth + 1)

    def index(self, length, depth):
        r = self.r
        ints = self.known("int")
        if (self.fails and r.random() < 0.1) or not ints or r.random() < 0.3:
            return str(r.randint(0, length - 1 if not self.fails or r.random() < 0.9 else length + 1))
        name = r.choice(ints)
        if self.fails and r.random() < 0.15:
            return "(%s + %d)" % (name, r.randint(-1, 1))
        return "((%s %% %d + %d) %% %d)" % (name, length, length, length)

    def element(self, scalar, depth):
        r = self.r
        tables = self.known(scalar + "[][]")
        if tables and r.random() < 0.3:
            return "%s[%s][%s]" % (r.choice(tables), self.index(4, depth), self.index(5, depth))
        arrays = self.known(scalar + "[]")
        if not arrays:
            return self.integer(depth + 1) if scalar == "int" else self.real(depth + 1)
        return "%s[%s]" % (r.choice(arrays), self.index(8, depth))

    def call(self, kind, depth):
        choices = [f for f in self.functions if f[2] == kind and self.has(f[1]) and (self.inside == 0 or f[0] in self.light)]
        if not choices or depth > 2:
            return None
        name, parameters, _ = self.r.choice(choices)
        return "%s(%s)" % (name, ", ".join(self.argument(p, depth) for p in parameters))

    def has(self, parameters):
        return all(p in ("int", "real") or self.known(p[1:] if p.startswith("&") else p) for p in parameters)

    def argument(self, kind, depth):
        if kind == "int":
            return self.integer(depth + 2)
        if kind == "real":
            return self.real(depth + 2)
        if kind == "int[5]" and self.known("int[][]") and self.r.random() < 0.4:
            return "%s[%d]" % (self.r.choice(self.known("int[][]")), self.r.randint(0, 3))
        if kind == "char[]" and self.r.random() < 0.3:
            return self.joined()
        names = self.known(kind[1:] if kind.startswith("&") else kind)
        return self.r.choice(names)

    # ---- statements ----

    def statement(self, level):
        r = self.r
        pick = r.random()
        ints, reals = self.known("int"), self.known("real")
        if pick < 0.14:
            name = self.fresh("n")
            self.put("int %s : %s" % (name, self.integer()))
            self.declare(name, "int")
        elif pick < 0.2:
            name = self.fresh("x")
            self.put("real %s : %s" % (name, self.real()))
            self.declare(name, "real")
        elif pick < 0.36 and ints:
            name = r.choice(ints)
            if r.random() < 0.2:   # the variable on the right of what does not commute
                self.put("%s : (%s %s %s)" % (name, self.integer(), r.choice(["-", "-", "/", "%"]), name))
            else:
                self.put("%s %s %s" % (name, r.choice([":", ":", "+:", "-:"]), self.integer()))
        elif pick < 0.44 and reals:
            name = r.choice(reals)
            if r.random() < 0.25:
                self.put("%s : (%s %s %s)" % (name, self.real(), r.choice(["-", "/"]), name))
            else:
                self.put("%s %s %s" % (name, r.choice([":", "+:", "-:"]), self.real()))
        elif pick < 0.54:
            scalar = r.choice(["int", "real"])
            target = self.element(scalar, 9)
            if "[" in target and not target.startswith("("):
                self.put("%s %s %s" % (target, r.choice([":", ":", "+:"]), self.integer() if scalar == "int" else self.real()))
        elif pick < 0.62:
            items = [r.choice([self.integer, self.real, self.condition])() for _ in range(r.randint(1, 3))]
            items.sort(key=lambda item: not item.startswith("("))   # a name before a parenthesis would be a call
            self.put("? " + " ".join(items))
        elif pick < 0.72 and level < 3:
            self.put("if %s {" % self.condition())
            self.block(level + 1, r.randint(1, 3))
            if r.random() < 0.5:
                self.put("} else {")
                self.block(level + 1, r.randint(1, 2))
            self.put("}")
        elif pick < 0.82 and level < 3 and self.loops < 5:
            self.loops += 1
            name = self.fresh("i")
            arrays = self.known("int[]") + self.known("real[]")
            form = r.random()
            if form < 0.4 and arrays:
                self.put("for %s < %s.row {" % (name, r.choice(arrays)))
            elif form < 0.7:
                self.put("for %s < %s {" % (name, r.randint(1, 9)))
            elif form < 0.76:
                step = r.choice([1, 2, 3, 7])
                if r.random() < 0.5:
                    self.put("for %s : %d to 2147483647 step %d {" % (name, 2147483647 - r.randint(0, 9), step))
                else:
                    self.put("for %s : %d to -2147483647 step %d {" % (name, -2147483647 + r.randint(0, 9), -step))
            elif form < 0.9:
                step = r.choice([1, 2, 3, -1, -2])
                low, high = r.randint(-3, 4), r.randint(5, 12)
                self.put("for %s : %d to %d step %d {" % ((name, low, high, step) if step > 0 else (name, high, low, step)))
            else:
                self.put("for %s : (%s %% 5) to (%s %% 9) {" % (name, self.integer(2), self.integer(2)))
            self.scopes.append({name: "int"})
            self.inside += 1
            self.body(level + 1, r.randint(1, 4), True)
            self.inside -= 1
            self.scopes.pop()
            self.put("}")
        elif pick < 0.86 and level < 3 and self.loops < 5:
            self.loops += 1
            name = self.fresh("w")
            self.put("int %s : 0" % name)
            self.declare(name, "int")
            self.put("while %s < %d & %s {" % (name, r.randint(2, 7), self.condition()))
            self.scopes.append({})
            self.inside += 1
            self.body(level + 1, r.randint(1, 3), True)
            self.inside -= 1
            self.scopes.pop()
            self.depth += 1
            self.put("%s +: 1" % name)
            self.depth -= 1
            self.put("}")
        elif pick < 0.88 and level < 3 and self.loops < 5 and self.known("int[]"):
            self.search(level)
        elif pick < 0.905:
            self.arrays()
        elif pick < 0.92:
            voids = [f for f in self.functions if f[2] == "" and self.has(f[1]) and (self.inside == 0 or f[0] in self.light)]
            if voids:
                name, parameters, _ = r.choice(voids)
                self.put("%s(%s)" % (name, ", ".join(self.argument(p, 1) for p in parameters)))
        elif pick < 0.96:
            texts = self.known("char[]")
            if texts:
                text = r.choice(texts)
                way = r.random()
                if way < 0.4:
                    self.put("%s : %s + \"%s\"" % (text, r.choice(texts), r.choice(["ab", "z", "", "long tail"])))
                elif way < 0.7:
                    self.put("%s[%s] : char(%s)" % (text, self.index(8, 0), "65 + (%s %% 26 + 26) %% 26" % self.integer(2) if not self.fails else self.integer(1)))
                else:
                    self.put("? %s" % text)
        elif pick < 0.97 and self.known("int[]"):
            first = r.choice(self.known("int[]"))
            self.put("%s : %s" % (first, r.choice(self.known("int[]"))))
        else:
            self.arrays()

    def five(self):
        """What may stand as a row of a table: a list, an array of five, a row of a table."""
        r = self.r
        held = self.known("int[5]") + ["%s[%d]" % (t, r.randint(0, 3)) for t in self.known("int[][]")]
        if held and r.random() < 0.7:
            return r.choice(held)
        return "{%s}" % ", ".join(self.integer(3) for _ in range(5))

    def joined(self):
        """A text made of several."""
        r = self.r
        texts = self.known("char[]")
        parts = [r.choice(texts) if texts and r.random() < 0.6 else r.choice(['"ab"', '""', '"wide open"', '"q"'])]
        for _ in range(r.randint(1, 4)):
            pick = r.random()
            if texts and pick < 0.45:
                parts.append(r.choice(texts))
            elif pick < 0.65:
                parts.append(r.choice(['"ab"', '""', '"-"']))
            elif pick < 0.9:
                parts.append(r.choice(["'c'", "char(65 + (%s %% 26 + 26) %% 26)" % self.integer(2), "char(0)"]))
            else:
                parts.append("(%s + %s)" % (r.choice(texts) if texts else '"x"', r.choice(['"y"', "'z'"])))
        return " + ".join(parts)

    def arrays(self):
        """Arrays made where they stand, in loops too, their rows shared; and texts joined."""
        r = self.r
        tables, texts = self.known("int[][]"), self.known("char[]")
        pick = r.random()
        if pick < 0.14:
            name = self.fresh("v")
            self.put("int %s[8]" % name if r.random() < 0.4 else "int %s[8] : {%s}" % (name, ", ".join(self.integer(3) for _ in range(8))))
            self.declare(name, "int[]")
        elif pick < 0.28:
            name = self.fresh("w")
            self.put("int %s[5]%s" % (name, "" if r.random() < 0.3 else " : " + self.five()))
            self.declare(name, "int[5]")
        elif pick < 0.36:
            name = self.fresh("m")
            self.put("int %s[4][5]%s" % (name, "" if r.random() < 0.5 else " : {%s}" % ", ".join(self.five() for _ in range(4))))
            self.declare(name, "int[][]")
        elif pick < 0.42:
            name = self.fresh("m")
            self.put("%s : {%s}" % (name, ", ".join(self.five() for _ in range(4))))
            self.declare(name, "int[][]")
        elif pick < 0.6 and tables:
            self.put("%s[%d] : %s" % (r.choice(tables), r.randint(0, 3), self.five()))
        elif pick < 0.64 and self.known("int[5]"):
            self.put("%s : %s" % (r.choice(self.known("int[5]")), self.five()))
        elif pick < 0.68 and self.known("int[5]"):
            self.put("%s[%d] +: 1" % (r.choice(self.known("int[5]")), r.randint(0, 4)))
        elif pick < 0.74:
            name = self.fresh("s")
            self.put("char %s[24] : %s" % (name, self.joined()))
            self.declare(name, "char[]")
        elif pick < 0.78:
            name = self.fresh("s")
            self.put("%s : \"room to spare\" + %s" % (name, self.joined()))
            self.declare(name, "char[]")
        elif pick < 0.9 and texts:
            self.put("%s : %s" % (r.choice(texts), self.joined()))
        elif texts:
            self.put("%s +: %s" % (r.choice(texts), r.choice([self.joined(), r.choice(texts), "'e'"])))
        else:
            self.put("? (%s)" % self.integer())

    def search(self, level):
        """A loop whose test reads an element: it stops at a value put there or, in a program that may fail, past the end."""
        r = self.r
        self.loops += 1
        name, values, sought = self.fresh("w"), r.choice(self.known("int[]")), r.randint(-5, 30)
        up = r.random() < 0.6
        if not self.fails or r.random() < 0.6:
            self.put("%s[%d] : %d" % (values, 7 if up else 0, sought))
        self.put("int %s : %d" % (name, r.randint(0, 3) if up else r.randint(4, 7)))
        self.declare(name, "int")
        if r.random() < 0.4:   # the same, asked inside the loop and told to its test by a flag
            flag = self.fresh("b")
            self.put("int %s : 1" % flag)
            self.put("while %s = 1 {" % flag)
            self.put("  if %s[%s] = %d { %s : 0 }" % (values, name, sought, flag))
            self.put("  else { %s %s 1 }" % (name, "+:" if up else "-:"))
            self.put("}")
            return
        self.put("while %s[%s] != %d {" % (values, name, sought))
        if r.random() < 0.4:
            self.put("  ? %s" % name)
        self.put("  %s %s 1" % (name, "+:" if up else "-:"))
        self.put("}")

    def body(self, level, count, inLoop=False):
        self.depth += 1
        for _ in range(count):
            self.statement(level)
            if inLoop and self.r.random() < 0.06:
                self.put("if %s { %s }" % (self.condition(), self.r.choice(["break", "continue"])))
        self.depth -= 1

    def block(self, level, count):
        self.scopes.append({})
        self.body(level, count)
        self.scopes.pop()

    def locals(self):
        for _ in range(self.r.randint(1, 3)):
            name = self.fresh("v")
            self.put("int %s[8] : {%s}" % (name, ", ".join(str(self.r.randint(-5, 30)) for _ in range(8))))
            self.declare(name, "int[]")
        name = self.fresh("r")
        self.put("real %s[8]" % name)
        self.declare(name, "real[]")
        if self.r.random() < 0.6:
            name = self.fresh("m")
            self.put("%s %s[4][5]" % ("int", name))
            self.declare(name, "int[][]")
        if self.r.random() < 0.5:
            name = self.fresh("q")
            self.put("real %s[4][5]" % name)
            self.declare(name, "real[][]")
        for _ in range(self.r.randint(0, 2)):
            name = self.fresh("s")
            self.put("char %s[24] : \"%s\"" % (name, self.r.choice(["shalimar", "abc", "", "the quick fox"])))
            self.declare(name, "char[]")

    def function(self, number):
        r = self.r
        name = "f%d" % number
        result = r.choice(["int", "int", "real", ""])
        kinds = [r.choice(["int", "int", "real", "int[]", "real[]", "&int", "&real", "char[]", "int[5]", "int[][]"]) for _ in range(r.randint(0, 4))]
        parameters, scope = [], {}
        for kind in kinds:
            p = self.fresh("p")
            if kind.startswith("&"):
                parameters.append("&%s: %s" % (p, kind[1:]))
                scope[p] = kind[1:]
            elif kind == "int[5]":
                parameters.append("%s[]: int" % p)
                scope[p] = kind
            elif kind == "int[][]":
                parameters.append("%s[][]: int" % p)
                scope[p] = kind
            elif kind.endswith("[]"):
                parameters.append("%s[]: %s" % (p, kind[:-2]))
                scope[p] = kind
            else:
                parameters.append("%s: %s" % (p, kind))
                scope[p] = kind
        self.put("fun <%s> = %s(%s) {" % (result, name, ", ".join(parameters)))
        self.scopes.append(scope)
        self.loops = 0
        self.depth += 1
        if r.random() < 0.5:
            self.locals()
        self.depth -= 1
        self.body(0, r.randint(2, 8))
        self.depth += 1
        if result:
            self.put("return %s" % (self.integer() if result == "int" else self.real()))
        self.depth -= 1
        self.scopes.pop()
        self.put("}")
        self.put("")
        self.functions.append((name, kinds, result))
        if self.loops == 0:
            self.light.add(name)

    def recursion(self):
        limit = self.r.choice([5, 20, 60]) if not self.fails or self.r.random() < 0.7 else 400
        self.put("fun <int> = down(n: int, acc: int) {")
        self.put("  if n <= 0 { return acc }")
        self.put("  return down(n - 1, (acc * 3 + n) %% 10007) + %d" % self.r.randint(0, 3))
        self.put("}")
        self.put("")
        return "? down(%d, %d)" % (limit, self.r.randint(0, 9))

    def text(self):
        r = self.r
        self.scopes.append({})
        for _ in range(r.randint(1, 3)):
            name = self.fresh("g")
            self.put("int %s : %d" % (name, r.randint(-50, 50)))
            self.declare(name, "int")
        name = self.fresh("h")
        self.put("real %s : %s" % (name, r.choice(["0.5", "2.0", "-1.25"])))
        self.declare(name, "real")
        if r.random() < 0.5:
            name = self.fresh("t")
            self.put("int %s[8] : {3, 1, 4, 1, 5, 9, 2, 6}" % name)
            self.declare(name, "int[]")
        self.put("")
        for number in range(r.randint(1, 4)):
            self.function(number)
        deep = self.recursion() if r.random() < 0.5 else None
        self.put("fun <> = main() {")
        self.scopes.append({})
        self.loops = 0
        self.depth += 1
        self.locals()
        self.depth -= 1
        self.body(0, r.randint(5, 14))
        self.depth += 1
        if deep:
            self.put(deep)
        for kind in ("int", "real", "int[]", "real[]", "char[]", "int[5]", "int[][]"):
            for name in self.known(kind):
                self.put("? %s" % name)
        self.depth -= 1
        self.put("}")
        return "\n".join(self.lines) + "\n"


def run(command, cwd=None):
    try:
        done = subprocess.run([str(c) for c in command], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                              stderr=subprocess.STDOUT, timeout=LIMIT, cwd=cwd)
        return done.returncode & 0xFFFFFFFF, done.stdout.replace(b"\r", b"")
    except subprocess.TimeoutExpired:
        return ENDLESS


def outcome(source, level, compiler=None):
    program = source.with_name("%s-O%d%s" % (source.stem, level, ".out" if TARGET == "tms6747" else EXE))
    command = [compiler or tool("shalimar"), "-O%d" % level, source.name, "-o", program.name]
    if TARGET:
        command.append("--target=" + TARGET)
    if TOOLCHAIN:
        command.append("--toolchain=" + TOOLCHAIN)
    status, said = run(command, cwd=source.parent)
    if status:
        return None, said
    runner = [tool("sim6747"), "--run", "--main-status", program] if TARGET == "tms6747" else [program]
    result = run(runner, cwd=source.parent)
    if not OPTIONS.get("keep"):
        program.unlink()
    return result, said


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    first = int(OPTIONS.get("seed", "1"))
    count = int(OPTIONS.get("count", "100"))
    refused = endless = stopped = differing = 0
    for seed in range(first, first + count):
        source = OUT / ("chance%d.shm" % seed)
        source.write_text(Program(seed).text())
        plain, said = outcome(source, 0, OTHER)
        if plain is None:
            refused += 1
            if OPTIONS.get("keep"):
                print("refused %s: %s" % (source.name, [line for line in said.decode(errors="replace").splitlines() if "error" in line][:1]), flush=True)
            else:
                source.unlink()
            continue
        if plain == ENDLESS:
            endless += 1
            source.unlink()
            continue
        stopped += b"Error: " in plain[1]
        different = None
        for level in (0, 1, 2) if OTHER else (1, 2):
            result, _ = outcome(source, level)
            if result != plain:
                different = "-O%d: %r\n    it should: %r" % (level, result if result is None else (result[0], result[1][-200:]), (plain[0], plain[1][-200:]))
                break
        if different:
            differing += 1
            print("DIFFERS %s\n    %s" % (source.name, different), flush=True)
        elif not OPTIONS.get("keep"):
            source.unlink()
    print("%d programs from seed %d%s: %d refused by the compiler, %d endless, %d stopped by the runtime, %d differing between levels" %
          (count, first, " for " + TARGET if TARGET else "", refused, endless, stopped, differing))
    sys.exit(differing != 0)


main()
