int dot(const short *a, const short *b, int n) { int s = 0, i; for (i = 0; i < n; i++) s += a[i] * b[i]; return s; }
void add(int *d, const int *a, const int *b, int n) { int i; for (i = 0; i < n; i++) d[i] = a[i] + b[i]; }
unsigned sum(const unsigned char *p, int n) { unsigned s = 0; int i; for (i = 0; i < n; i++) s += p[i]; return s; }
void scale(float *d, const float *a, float k, int n) { int i; for (i = 0; i < n; i++) d[i] = a[i] * k + d[i]; }
int most(const int *a, int n) { int m = a[0], i; for (i = 1; i < n; i++) if (a[i] > m) m = a[i]; return m; }
