/* read once under each #pragma pack(n); PK(x) is x_<n> */
typedef struct { char c; double d; short s; int i; } PK(A);
typedef struct { char c; long l; char e; void *p; } PK(B);
typedef struct { char c; N1 n; char e; } PK(C);
typedef struct { char c; PK(A) a; char e; } PK(D);
typedef struct { char c; unsigned b : 30; char e; } PK(E);
typedef struct { char c; short b : 4; int d : 4; char e; } PK(F);
typedef union { char c[5]; double d; } PK(U);
typedef struct { char c; PK(U) u; char e; } PK(G);
typedef struct { char c; PK(A) arr[2]; char e; } PK(H);
typedef struct { char c; long double ld; char e; } PK(L);
typedef struct { char c; short s; char e; } PK(S);
typedef struct { unsigned a : 3; char c; unsigned b : 3; char e; } PK(T);
#ifdef PROBE_LL
typedef struct { char c; long long ll; char e; } PK(M);
typedef struct { char c; long long b : 40; int d : 20; char e; } PK(K);
#endif
