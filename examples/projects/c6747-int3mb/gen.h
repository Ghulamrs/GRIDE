#define NFUNC 8000
#define NTAB 12
#define TABWORDS 32768
#define FDWORDS 65536
extern unsigned (*const fns[NFUNC])(unsigned);
extern const unsigned *const tabs[NTAB];
extern unsigned fdata[FDWORDS];
