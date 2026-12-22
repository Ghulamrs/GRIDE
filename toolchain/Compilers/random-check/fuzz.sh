#!/bin/bash
# The random check (the full-scale audit of 2026-12-16; kept by WP1.0). Needs Git Bash, node and Microsoft's cl.
#
#   fuzz.sh FROM TO [TOOLS]
#
# For each seed from FROM to TO: gen.js writes a program (defined behaviour only), cl builds it as the reference, and
# c90 and cpp11 -xc++ build it for Windows and for the C6747 at each level; the Windows builds run here, the C6747
# builds in sim6747 --run. Every output must equal cl's. A seed that agrees leaves nothing behind; one that differs
# keeps its folder w<seed> (s.c, ref.txt, and a .log and .res per build) and prints "seed N MISMATCH: <builds>".
# known.txt names the builds that differ today ("seed build" per line): those print "seed N known: <builds>" and do
# not fail the run; one of them that now agrees prints "seed N NOW AGREES: <builds> - take it out of known.txt" and
# does, so the package that mends it shortens the list.
# A Windows program that cannot be started or has gone (the machine's antivirus holds or removes some: "Permission
# denied") is built and run once more; if that fails the same way its build is "blocked (antivirus?)" - printed as
# "seed N blocked (antivirus?): <builds>", never a MISMATCH and never a line for known.txt (the audit's C27; seed 91's
# c90 Windows -O2 program is one such on the machine this was written on). A blocked build was not checked: the last
# line counts such seeds apart, and they do not fail the run. Its folder is kept (the antivirus may hold the file).
#
# blocked.txt names the builds this machine's antivirus takes away every time ("seed build" per line): they are not
# built at all, so that the check does not keep handing them to it, and are counted as blocked. A program the linker
# cannot open for writing (LNK1104 on its own name) is blocked too.
#
# TOOLS is the folder with c90.exe, cpp11.exe and sim6747.exe; by default this tree's GRIDEd\x64\Release.
# The folders w<seed> are made in the current folder: run it from a scratch folder, not from the tree.
# Environment: CPP11_C6XSKIP is passed to cpp11 (names C6x passes to leave out, for bisecting a wrong answer);
# FUZZ_BUILDS limits the builds (for example "cpp11:6:O2" or "c90:w:O0 c90:w:O2").
# The last line says how many seeds agreed; the exit code is 1 if any differed (known.txt aside) or cl could not
# build one.
here=$(cd "$(dirname "$0")" && pwd)
R=${3:-$here/../../../GRIDEd/x64/Release}
[ -n "$1" ] && [ -n "$2" ] || { echo "usage: fuzz.sh FROM TO [TOOLS]"; exit 2; }
for t in c90 cpp11 sim6747; do [ -f "$R/$t.exe" ] || { echo "no $t.exe in $R"; exit 2; }; done
clc=$(cygpath -w "$here/clc.bat")
BUILDS=${FUZZ_BUILDS:-"c90:w:O0 c90:w:O2 c90:6:O0 c90:6:O2 cpp11:w:O0 cpp11:w:O1 cpp11:w:O2 cpp11:6:O0 cpp11:6:O1 cpp11:6:O2"}
good=0; bad_seeds=0; clfail=0; known_seeds=0; blocked_seeds=0
known=$(tr -d '\r' < "$here/known.txt" 2>/dev/null | grep -v '^#')
held=$(tr -d '\r' < "$here/blocked.txt" 2>/dev/null | grep -v '^#')
for seed in $(seq "$1" "$2"); do
  d=w$seed; mkdir -p $d; node "$here/gen.js" $seed > $d/s.c
  ( cd $d; cmd //c "$clc" //W0 s.c //Fe:cl.exe > cl.log 2>&1; [ -f cl.exe ] && timeout 20 ./cl.exe > ref.txt 2>&1 )
  if [ ! -s $d/ref.txt ]; then echo "seed $seed: cl failed: $(grep -m1 error $d/cl.log | cut -c1-100)"; clfail=$((clfail+1)); continue; fi
  for cfg in $BUILDS; do
    if grep -qx "$seed ${cfg//:/}" <<< "$held"; then echo "BLOCKED (antivirus?)" > $d/${cfg//:/}.res; continue; fi   # blocked.txt: not built again
    ( IFS=: read comp ar lvl <<< "$cfg"; x=""; [ $comp = cpp11 ] && x="-xc++"
      if [ $ar = w ]; then o=$d/$comp$lvl.exe; a=x86_64-windows; else o=$d/$comp$lvl.out; a=tms6747; fi
      timeout 300 "$R/$comp.exe" $x $d/s.c -o $o -arch $a -$lvl -nologo > $d/$comp$ar$lvl.log 2>&1
      # the linker refused its own output file, or it went after the link: held, no fault of the compiler
      if [ ! -f $o ] && [ $ar = w ] && grep -q "LNK1104: cannot open file '.*$comp$lvl\.exe'" $d/$comp$ar$lvl.log; then echo "BLOCKED (antivirus?)" > $d/$comp$ar$lvl.res
      elif [ ! -f $o ]; then echo "BUILD FAIL" > $d/$comp$ar$lvl.res; else
        if [ $ar = w ]; then
          for try in 1 2; do
            timeout 30 $o > $d/$comp$ar$lvl.res 2>&1; rc=$?
            if [ -f $o ] && [ $rc -ne 126 ] && [ $rc -ne 127 ]; then break; fi
            if [ $try = 2 ]; then echo "BLOCKED (antivirus?)" > $d/$comp$ar$lvl.res; break; fi
            sleep 2; [ -f $o ] || timeout 300 "$R/$comp.exe" $x $d/s.c -o $o -arch $a -$lvl -nologo > $d/$comp$ar$lvl.log 2>&1
            [ -f $o ] || { echo "BLOCKED (antivirus?)" > $d/$comp$ar$lvl.res; break; }
          done
        else timeout 300 "$R/sim6747.exe" --run $o > $d/$comp$ar$lvl.res 2>&1; fi; fi ) &
  done; wait
  bad=""; kn=""; now=""; blk=""
  for cfg in $BUILDS; do r=${cfg//:/}; k=no; grep -qx "$seed $r" <<< "$known" && k=yes
    if [ "$(head -n 1 $d/$r.res | tr -d '\r')" = "BLOCKED (antivirus?)" ]; then blk="$blk $r"
    elif cmp -s <(tr -d '\r' < $d/ref.txt) <(tr -d '\r' < $d/$r.res); then [ $k = yes ] && now="$now $r"
    elif [ $k = yes ]; then kn="$kn $r"; else bad="$bad $r"; fi
  done
  [ -n "$kn" ] && echo "seed $seed known:$kn"
  [ -n "$now" ] && echo "seed $seed NOW AGREES:$now - take it out of known.txt"
  [ -n "$bad" ] && echo "seed $seed MISMATCH:$bad"
  [ -n "$blk" ] && echo "seed $seed blocked (antivirus?):$blk - not checked, not a difference; run it again"
  if [ -n "$bad" ] || [ -n "$now" ]; then bad_seeds=$((bad_seeds+1)); elif [ -n "$blk" ]; then blocked_seeds=$((blocked_seeds+1)); elif [ -n "$kn" ]; then known_seeds=$((known_seeds+1)); else rm -rf $d; good=$((good+1)); fi
done
echo "random check: $good agreed, $known_seeds known to differ (known.txt), $bad_seeds differed, $blocked_seeds blocked (antivirus?), $clfail not built by cl"
[ $bad_seeds -eq 0 ] && [ $clfail -eq 0 ]
