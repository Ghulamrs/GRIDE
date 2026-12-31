// cpp11 2.19, the struct layout of the targets whose programs this test does not run, against their oracles
// (docs\reviews\struct-alignment-study-2026-12-31.md): the probe set with nothing packed (PROBE_NO_PACK), each size,
// alignment and offset a static_assert written from the oracle's output. Compiled to assembly with
//   -arch tms6747 -DABI_C6X          abi-c6x.inc     TI's cl6x, -mv6740 --abi=eabi
//   -arch x86_64-linux -DABI_LINUX   abi-linux.inc   clang --target=x86_64-linux-gnu, standing in for GCC
//   -arch arm64-darwin -DABI_DARWIN  abi-darwin.inc  clang --target=arm64-apple-darwin
#include <stddef.h>
#define PROBE_LL
#define PROBE_NO_PACK
#include "../../../Compiler-Ci/tests/cases/abi41.h"
#include "abi-ext.h"

#if defined(ABI_C6X)
#include "abi-c6x.inc"
#elif defined(ABI_LINUX)
#include "abi-linux.inc"
#elif defined(ABI_DARWIN)
#include "abi-darwin.inc"
#else
#error one of -DABI_C6X, -DABI_LINUX, -DABI_DARWIN
#endif

int main() { return 0; }
