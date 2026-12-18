#include <stdio.h>
void hit(void) { printf("hit "); } typedef void fn_t(void); fn_t *f = hit;
int main(void) { (&*f)(); f = &*f; (*f)(); (**f)(); (***&f)(); printf("%d\n", (void *)&*f == (void *)hit); return 0; }
