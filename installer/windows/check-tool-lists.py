#!/usr/bin/env python3
"""The programs beside GRIDE.exe are listed in several files: each list is toolchain.json's own programs.

    python3 installer/windows/check-tool-lists.py

The Setup's two lists, its test's three, Help > About's in Black and Grey, White's and GRIDEm's. The census runs
every one but gride-dbg and ar6x, which no build step of its projects starts.
"""
import json
import os
import re
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
OURS = {"c90", "cpp11", "shalimar", "sx", "c2s", "masm", "link", "asm6x", "lnk6x", "ar6x", "sim6747", "vm6747", "gride-dbg"}


def read(path):
    with open(os.path.join(ROOT, path), encoding="utf-8-sig", newline="") as f:
        return f.read()


def lists(path, pattern):
    return [set(re.findall(r'"([\w-]+)(?:\.exe)?"', m)) for m in re.findall(pattern, read(path), re.S)]


def main():
    faults = []

    def same(what, got, want):
        if got != want:
            faults.append("%s: missing %s, extra %s" % (what, sorted(want - got), sorted(got - want)))

    shipped = {t["exe"][:-4] for t in json.loads(read("common/toolchain.json"))["tools"].values() if t["exe"].endswith(".exe")}
    same("toolchain.json", shipped & OURS, OURS)
    row = r'("(?:GRIDE|c90|cpp11)", "[^)|{\r\n]*"c2s"[^)|{\r\n]*)'
    for i, got in enumerate(lists("installer/windows/build-setup.ps1", row)):
        same("build-setup.ps1 list %d" % (i + 1), got - {"GRIDE"}, OURS)
    for i, got in enumerate(lists("installer/windows/test-setup.ps1", row)):
        same("test-setup.ps1 list %d" % (i + 1), got | {"cpp11"}, OURS)
    same("census.ps1", lists("common/compile/census/census.ps1", row)[0], OURS - {"gride-dbg", "ar6x"})
    about = r'("cpp11", "c90"[^}]*?"vm6747"[^}]*)\}'
    same("AboutBox.h", lists("common/AboutBox.h", about)[0] | {"gride-dbg"}, OURS)
    same("GRIDEm ToolVersions.cpp", lists("GRIDEm/Sources/Services/ToolVersions.cpp", about)[0], OURS - {"gride-dbg"})
    white = set(re.findall(r'tool\(said, "([\w-]+)\.exe"\)', read("GRIDE 1.0/src/about.cpp")))
    if not {"c90", "cpp11", "shalimar", "sx", "c2s"} <= white:
        faults.append("White's about.cpp: missing %s" % sorted({"c90", "cpp11", "shalimar", "sx", "c2s"} - white))
    for f in faults:
        print("FAIL  " + f)
    print("check-tool-lists: %d programs, %d fault(s)" % (len(OURS), len(faults)))
    return 1 if faults else 0


if __name__ == "__main__":
    sys.exit(main())
