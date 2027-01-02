# runtime.py - 2027-01-02 - G. R. Akhtar
# Every source of the runtime is in every list that builds it, and in no list twice: python3 tests/runtime.py
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TOOLCHAIN = ROOT.parent.parent
SOURCES = {path.stem for path in (ROOT / "runtime").glob("*.cpp")} - {"Debug"}


def found(path, pattern, count):
    texts = re.findall(pattern, path.read_text(encoding="utf-8-sig"))
    if len(texts) != count:
        faults.append(f"{path.name}: {len(texts)} lists, {count} expected")
    return texts


faults = []
LISTS = [(ROOT / "ide/shalimar.vcxproj", r'<ShmRuntime Include="([^"@]*)', 1),
         (TOOLCHAIN / "Windows/RT/grt.vcxproj", r'Sources="(\$\(GrtShalimar\)[^"]*)"', 2),
         (TOOLCHAIN.parent / "GRIDEm/Tools/build-toolchain.sh", r'names="(Failure [^"]*)"', 1)]
for path, pattern, count in LISTS:
    for text in found(path, pattern, count):
        names = [name for name in re.sub(r"\$\(GrtShalimar\)|\.cpp", "", text).replace(";", " ").split() if name != "Debug"]
        if sorted(names) != sorted(SOURCES):
            faults.append(f"{path.name}: {sorted(set(names) ^ SOURCES) or 'a name twice'}")
print(*faults, sep="\n", end="\n" if faults else "")
print(f"runtime: {len(SOURCES)} sources, {len(faults)} faults")
sys.exit(1 if faults else 0)
