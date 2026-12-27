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
    ("array_of_a_function", 16, "485009", """
fun <int> = f(n: int) {
  int v[100]
  v[n % 100] : n
  return v[n % 100] + v[0]
}
fun <> = main() {
  int s : 0
  for i < 1000000 { s : (s + f(i)) % 1000003 }
  ? s
}
"""),
    ("text_of_a_loop", 16, "1000000", """
fun <> = main() {
  int s : 0
  for i < 1000000 {
    char t[200] : "x"
    s +: int(t[0]) % 7
  }
  ? s
}
"""),
    ("lists_and_texts_made_by_assigning", 16, "1300000", """
fun <> = main() {
  int s : 0
  for i < 100000 {
    if i % 2 = 0 {
      v : {1, 2, 3}
      s +: v[0]
    }
    if i % 2 = 1 {
      v : {1, 5, 6}
      s +: v[0]
    }
    int m[2][3] : {{1, 2, 3}, {4, 5, 6}}
    t : "ab" + "cd"
    u : t
    char page[2][9] : {"one", "two"}
    s +: m[1][0] + t.row + page.row + 1
  }
  ? s
}
"""),
    ("returned_before_it_was_made", 0, "7 9", """
fun <int> = f(n: int) {
  if n > 0 { return 7 }
  int v[4]
  for i < 4 {
    if i = 2 { return 9 }
    char w[9] : "abc"
  }
  return v[0]
}
fun <> = main() {
  ? f(1) f(0)
}
"""),
    ("texts_joined_in_place", 0, "ab-ab-! abcdefg xyzxyzbQ<b><b> 6 0 row1+c pq k-Q <aba,ab>", """
char g[30] : "a" + "b"
fun <int> = longer(t[]: char) {
  t +: "b"
  return 1
}
fun <> = main() {
  g : g + '-' + g + '-' + '!'
  char cut[8] : "abc"
  cut +: "defgh" + "ij"
  char s[20] : "xyz"
  s +: s
  s : s + char(80 + longer(s)) + "<b>"
  s +: "<b>"
  char z[6] : "12345"
  z : "6" + char(0)
  char page[2][9] : {"row", "p"}
  page[0] : page[0] + '1' + "+c"
  page[1] +: 'q'
  char k[20] : "k"
  k : k + "-" + char(80 + longer(k))
  char a[20] : "ab"
  a : "<" + a + (a + "x") + ">"
  a : "<" + "aba," + g[0] + "b>"
  ? g cut s z int(z[3]) page[0] page[1] k a
}
"""),
    ("rows_that_live_on", 0, "9 5 3 1 8 4 6", """
int g[2][3]
fun <> = into(t[][]: int, v[]: int) { t[0] : v }
fun <> = through(t[][]: int, v[]: int, n: int) {
  if n > 0 { through(t, v, n - 1) } else { into(t, v) }
}
fun <> = fill(t[][]: int) {
  int v[3] : {9, 5, 3}
  through(t, v, 3)
  int w[3] : {1, 8, 4}
  g[1] : w
  int m[2][3] : {{0, 0, 0}, {6, 6, 6}}
  t[1] : m[1]
  row : {w, v}
  row[0][0] : 1
}
fun <> = spoil() {
  for i < 50 {
    int a[3] : {-1, -1, -1}
    b : {{-2, -2, -2}, {-3, -3, -3}}
  }
}
fun <> = main() {
  int t[2][3]
  fill(t)
  spoil()
  ? t[0][0] t[0][1] t[0][2] g[1][0] g[1][1] g[1][2] t[1][2]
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
