/* TI's placement pragmas: c90 ignores them, and says the object stays in its own section, placed by the command file. */
#pragma DATA_SECTION(t, ".tdata")
int t[4];
#pragma CODE_SECTION(f, ".text:f")
int f(void) { return t[0]; }
