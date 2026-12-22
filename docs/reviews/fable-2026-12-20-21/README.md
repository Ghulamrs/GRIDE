# Fable 5.2's reviews, 20 and 21 December 2026

Kept so that what they found can be mended later. Each is as Fable wrote it; what has been mended since is
listed below, and everything else in them is still open.

| file | what it is |
|---|---|
| `fable-audit-2026-12-20.md` | the audit of the 19-20 December recalibration of cpp11 and c90 against cl, g++ and cl6x: the summary kept of it (the full report was given in the session) |
| `final-report-2026-12-21.html` | the review of the 20 December large and medium changes to cpp11 (2.9) and c90 (1.28), re-measured against cl, g++ and cl6x at -O1 and -O2, and where both stand |
| `lnk6x-review-2026-12-21.html` | LNK6x against TI's lnk6x 8.2.2 and 7.4.4: TI's linking scheme for large and medium programs, and the last five days of LNK6x's changes |

Mended since, in LNK6x (each mirrored into `toolchain\TI\LNK6x`): table(BINIT) and the boot copy table
(LNK6x 689541f), a C name bound to a library's private `_name` (87442f9), the copy record at the tie (c3cf452),
one trampoline per callee and form (1d2b68f); and de79f06, which the review found missing here.
