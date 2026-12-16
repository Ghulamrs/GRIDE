/* refs.c - References (2026-12-16): count is a global, a parameter and a field; tick is this file s own */
#include "calc.h"
#define BUMP() (count++)
#define TWICE(count) ((count) * 2)
struct node { int count; struct node *next; };
int count;                       /* count in a comment is no use */
static int tick;
int use(struct node *n, int k)
{
    count += k;                  /* the global */
    n->count = TWICE(k);         /* the field */
    tick++;
    return count + BUMP();
}
int shadow(int count)
{
    return count + 1;            /* the parameter, not the global */
}
const char *text = "count";
#if 0
int count_unused = count;
#endif
#ifdef COUNT
#endif
void report(void) { total = add(total, count); }
