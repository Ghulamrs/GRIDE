# Fable 5.2's audit of the 2026-12-19/20 recalibration — summary for later sessions

The full report was relayed in the coordinating session. Folders on the boxes: ~/recal/audit-fable (Linux) and C:\Users\buildingRide\work\audit-fable (Windows).

## Findings
- **Kernels:** no deterioration since cpp11 1.5 (October) on any host, nor on TMS. TMS -O2 is 1.2% faster than 1.5; code +6.9%.
- **Compiler++ HEAD 5998785a against 1.5:**

  | target | -O2 time | -O1 time |
  | --- | --- | --- |
  | Linux | +6% | +25% |
  | Windows | +12% | +25% |
  | TMS | +10.7% | +34% |

  Code is 36–57% larger. The last 18 hours recovered about two thirds of the -O2 loss and none of the -O1 or size loss. -O1 on Compiler++ was never measured by the session.
- **Ratios against the oracles at HEAD:**

  | | kernels -O2 | Compiler++ -O2 | Compiler++ -O1 |
  | --- | --- | --- | --- |
  | Linux (g++) | 1.24 | 1.47 | 2.14 |
  | Windows (cl) | 1.24 | 1.39 | 1.75 |
  | TMS | 1.000× cl6x 7.4.4 | 1.013× cl6x 7.4.4 | 1.27× cl6x 7.4.4 |
- **c90 1.27:** -O2 is 3.9× gcc and 3.5× cl on a C port of five kernels; 7.5× cl6x on TMS. -O1 and -O2 emit the same code on x86.
- **`virtual`:** a joint-placement lottery of the two callees. The front-end starvation counter is what changes. The uncommitted alignment change wins it because it 64-aligns COMDAT sections, not for the line-crossing reason its comment gives.
- **fib 13 → 8 on Windows:** the "before" binary was built from a work-in-progress tree, nest-tree.tgz, not commit 5998785a. 5998785a's Windows figure (145 → 129) came from that tree. On the real commit Fable measured 137.1 → 123.8, the same conclusion.
- **TMS code -O2 5,856 was stale;** HEAD is 5,920.
- **Linux Compiler++ 251 → 236:** absolutes wrong, the box was slow; the ratio roughly holds.
- **tms6747.sh 570/7:** the 7 failures date from after October; it read 356/0 on 2026-10-05.
