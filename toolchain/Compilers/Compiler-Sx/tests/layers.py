# layers.py - 2026-12-27 - G. R. Akhtar
# Which part of the compiler may include which: python3 tests/layers.py
# The table of section 30 of the design document, checked against every #include in shalimar; and no two files
# may give one name to classes in their unnamed namespaces, which GRIDE's cpp11 2.14 lets the linker merge.
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent / "shalimar"
PARTS = {"Source": "common", "Diag": "common", "Text": "common", "Tools": "common", "WorkFolder": "common", "Target": "common", "Name": "common",
         "Toolchain": "common", "Types": "tree", "Ast": "tree", "Ir": "ir", "Flow": "ir", "main": "driver", "Build": "driver", "Prelude": "driver"}
MAY = {"common": "", "tree": "common", "parser": "common tree", "interface": "common tree", "sema": "common tree interface", "ir": "common",
       "irgen": "common ir tree sema interface", "optimizer": "common ir", "backend": "common ir",
       "driver": "common tree parser interface sema ir irgen optimizer backend"}
SHARED = {"BackEnd", "Lower", "Registers", "Debug", "Dwarf", "CodeView"}   # what the emitters share; none of them includes another

SOURCES = sorted(path for path in ROOT.rglob("*") if path.suffix in (".h", ".cpp", ".inc"))
faults = []
owner = {}
for path in SOURCES:
    part = path.parent.name if path.parent != ROOT else PARTS.get(path.stem)
    if part not in MAY:
        faults.append("%s belongs to no part" % path.name)
    owner[path.name] = part
count = 0
for path in SOURCES:
    for name in re.findall(r'^#include "([^"/]+)"', path.read_text("utf-8"), re.M):
        count += 1
        part, used = owner[path.name], owner.get(name)
        if used is None:
            faults.append("%s includes %s, which is not there" % (path.name, name))
        elif used != part and used not in MAY.get(part, "").split():
            faults.append("%s, of %s, includes %s, of %s" % (path.name, part, name, used))
        elif part == used == "backend" and Path(name).stem not in SHARED:
            faults.append("%s includes the emitter %s" % (path.name, name))


def local_classes(text):
    text = re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', " ", text, flags=re.S)
    found, unnamed, depth = [], [], 0
    for match in re.finditer(r'\bnamespace\s*\{|\b(?:struct|class|union|enum(?:\s+class)?)\s+(\w+)[^;{()]*\{|[{}]', text):
        if match.group(0) == "}":
            depth -= 1
            if unnamed and unnamed[-1] == depth:
                unnamed.pop()
            continue
        if match.group(0).startswith("namespace"):
            unnamed.append(depth)
        elif match.group(1) and unnamed and depth == unnamed[-1] + 1:
            found.append(match.group(1))
        depth += 1
    return found


for program in (ROOT, ROOT.parent / "runtime"):
    homes = {}
    for path in sorted(program.rglob("*.cpp")):
        for name in local_classes(path.read_text("utf-8")):
            homes.setdefault(name, set()).add(path.name)
    for name, files in sorted(homes.items()):
        if len(files) > 1:
            faults.append("%s is a class in the unnamed namespace of %s" % (name, " and of ".join(sorted(files))))
for fault in faults:
    print("FAIL " + fault)
print("layers: %d includes, %d faults" % (count, len(faults)))
sys.exit(len(faults) != 0)
