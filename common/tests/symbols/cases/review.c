/* review.c - the C forms the review of 2026-12-11 found misread */
#define GLOB "src/*.c"
struct node { int count; struct node *next; };
int cfg;
static int hidden_here;

struct node *find(struct node *head, int k)
{
    struct node *p = head;
    use(&cfg);
    free(*&p);
    return p->count > k ? p : 0;
}

enum colour { RED, GREEN };
enum colour next_colour(enum colour c) { enum colour step = c; return step; }

int main(int argc, char *argv[])
{
    char c = 'x;
    int after = 1;
    return argc + after + (argv[0][0] == c);
}

#ifdef WIDE
void twin(int a, int b) {
#else
void twin(int a) {
#endif
    int inside = a;
}
int g_after;

#if 0
don't read this { at all
#else
int chosen;
#endif

const struct { int a, b, c; } table[] = {
    { 0, 2, 3 }, { 1, 2, 3 }, { 2, 2, 3 }
};
int after_table;

static int helper(int v) { return v; }
