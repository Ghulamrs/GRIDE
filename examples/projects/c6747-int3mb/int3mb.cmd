/* int3mb.cmd - a fixed C6747 linker command file for a program of about 3 MB with an interrupt, for TI's lnk6x
   and GRIDE's LNK6x alike. Three memories, by what each is for:
     L2RAM  256 KB on the core, zero wait: the vector table, the interrupt routine, the stack, the near data
            (.bss, .neardata, .rodata - one DP window) and the CIO buffer printf writes through
     SHRAM  128 KB on chip: the heap, switch tables, program arguments, and the table the routine reads
     DDR    the 256 MB EMIFB SDRAM: everything big - the code, the const tables, the far data and .cinit */
-stack 0x8000
-heap  0x8000

MEMORY
{
    L2RAM   o = 0x11800000  l = 0x00040000      /* 256 KB L2 RAM, its global address */
    SHRAM   o = 0x80000000  l = 0x00020000      /* 128 KB shared RAM */
    DDR     o = 0xC0000000  l = 0x10000000      /* 256 MB EMIFB SDRAM */
}

SECTIONS
{
    vectors        >  L2RAM         /* vectors.asm aligns it to 1024, as ISTP needs */
    .text:isr      >  L2RAM         /* timer_isr: the code an interrupt runs, never fetched from SDRAM */
    .stack         >  L2RAM
    .bss           >  L2RAM
    .neardata      >  L2RAM
    .rodata        >  L2RAM
    .cio           >  L2RAM
    .tickdata      >  L2RAM         /* the routine's tick log, in a DEBUG_VIEW build */

    .hotdata       >  SHRAM         /* hot[]: the routine's table */
    .sysmem        >  SHRAM
    .switch        >  SHRAM
    .args          >  SHRAM

    .text          >  DDR
    .const         >  DDR
    .fardata       >  DDR
    .data          >  DDR         /* c90 and cpp11 name initialised data .data, TI's cl6x .fardata */
    .far           >  DDR
    .cinit         >  DDR
    .init_array    >  DDR
    .c6xabi.exidx  >  DDR
    .c6xabi.extab  >  DDR
}
