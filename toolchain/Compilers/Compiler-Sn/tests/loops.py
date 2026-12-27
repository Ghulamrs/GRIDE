# loops.py - 2026-12-27 - G. R. Akhtar
# What -O2 is to make of a while loop. One whose test reads an element, "while v[i] < x", is tested at the end of
# each turn, with no jump on the way round. One that a flag ends, "going : 0", leaves from there: only the turn
# that goes on asks for the flag.
#
#   python tests/loops.py <package folder>
import re
import subprocess
import sys
import tempfile
from pathlib import Path

PACKAGE = Path(sys.argv[1]).resolve()
SOURCE = """fun <int> = above(v[]: int, x: int) {
  int i : 0
  while v[i] < x { i +: 1 }
  return i
}

fun <int> = place(v[]: int, x: int) {
  int i : 0
  int going : 1
  while going = 1 {
    if v[i] = x { going : 0 }
    else { i +: 1 }
  }
  return i
}

fun <> = main() {
  int v[4] : {1, 5, 9, 12}
  ? above(v, 9) place(v, 12)
}
"""

compiler = next(p for p in (PACKAGE / "shalimar.exe", PACKAGE / "shalimar") if p.is_file())
with tempfile.TemporaryDirectory() as folder:
    source, listing = Path(folder) / "above.shm", Path(folder) / "above.s"
    source.write_text(SOURCE)
    subprocess.run([str(compiler), "-O2", "--target=x86_64-linux", "-S", str(source), "-o", str(listing)], check=True)
    text = listing.read_text()


def body(name):
    code = text[text.index("shmf_%s:" % name):]
    return code[:code.index(".cfi_endproc")]


faults = []
if re.search(r"^\s*jmp\s", body("above"), re.M):
    faults.append("the loop that reads an element jumps on its way round")
asks = re.findall(r"^(\.\S+):\n\s*cmp\s+\w+, 1\n", body("place"), re.M)
if any(len(re.findall(r"^\s*j\w+\s+%s$" % re.escape(label), body("place"), re.M)) > 1 for label in asks):
    faults.append("the flag is asked for where it is known")
print("loops.py: " + ("; ".join(faults) if faults else "both loops as they should be"))
sys.exit(bool(faults))
