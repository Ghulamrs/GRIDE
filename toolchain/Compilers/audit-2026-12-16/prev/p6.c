#include <stdio.h>
struct node { struct node *next; int v; }; struct node head = { &head, 1 };
int main(void) { static struct node loc = { &loc, 2 }; static int sz = sizeof sz; printf("%d %d %d\n", head.next->v, loc.next->v, sz); return 0; }
