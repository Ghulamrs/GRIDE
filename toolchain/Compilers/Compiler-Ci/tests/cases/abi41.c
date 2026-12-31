/* c90 1.41, the struct layout against the oracles (docs\reviews\struct-alignment-study-2026-12-31.md): every size,
   alignment, offset and bit position of abi41.h's types. On Windows the output is Microsoft cl's (19.44, x64) with
   the same /Zp - abi41.expected with none, abi41.zp1 .zp2 .zp4 .zp16.expected; on the C6747 TI's cl6x 8.2.2's
   (-mv6740 --abi=eabi), abi41.c6747.expected, with no packing below 8 (-DPROBE_NO_PACK). */
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define PROBE_WRAP
#include "abi41.h"
#include "abi41main.h"

int main(void)
{
    core();
    return 0;
}
