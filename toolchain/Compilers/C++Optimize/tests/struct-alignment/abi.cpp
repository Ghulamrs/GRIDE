// cpp11 2.19, the struct layout against the oracles (docs\reviews\struct-alignment-study-2026-12-31.md): every size,
// alignment, offset and bit position of the study's probe set - its C part (Compiler-Ci\tests\cases\abi41.h, which
// c90 is tested with too) and its C++ part (abi-ext.h). The output is Microsoft cl's (19.44, x64) with the same /Zp:
// abi.expected with none, abi.zp1 .zp2 .zp4 .zp16.expected.
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define PROBE_LL
#include "../../../Compiler-Ci/tests/cases/abi41.h"
#include "abi-ext.h"
#include "../../../Compiler-Ci/tests/cases/abi41main.h"

// a member of a virtual base: where it lies in an object
#define OV(x, m) { x v; printf("%s %d\n", STR(x) "." #m, (int)((char *)&v.m - (char *)&v)); }

static void ext() {
#include "abi-ext.list"
}

int main() {
    core();
    ext();
    return 0;
}
