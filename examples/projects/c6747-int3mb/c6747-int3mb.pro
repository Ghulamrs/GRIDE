{
  "name": "c6747-int3mb",
  "groups": {
    "Sources": ["main.c", "isr.c", "view.c", "vectors.asm"],
    "Generated": ["fnptr.c", "fdata.c", "fns_00.c", "fns_01.c", "fns_02.c", "fns_03.c", "fns_04.c", "fns_05.c", "fns_06.c", "fns_07.c", "fns_08.c", "fns_09.c", "fns_10.c", "fns_11.c", "fns_12.c", "fns_13.c", "fns_14.c", "fns_15.c", "tab_00.c", "tab_01.c", "tab_02.c", "tab_03.c", "tab_04.c", "tab_05.c", "tab_06.c", "tab_07.c", "tab_08.c", "tab_09.c", "tab_10.c", "tab_11.c"],
    "Headers": ["int3mb.h", "view.h", "gen.h"],
    "Linker": ["int3mb.cmd"]
  },
  "build": {
    "target": "c6747-int3mb",
    "groups": ["Sources", "Generated"]
  },
  "configurations": {
    "Debug|TMS320C6747":        { "linkerCmd": "int3mb.cmd" },
    "Release|TMS320C6747":      { "linkerCmd": "int3mb.cmd" },
    "Release-View|TMS320C6747": { "linkerCmd": "int3mb.cmd", "defines": ["DEBUG_VIEW"] }
  },
  "toolchain": "auto",
  "arch": "tms6747"
}
