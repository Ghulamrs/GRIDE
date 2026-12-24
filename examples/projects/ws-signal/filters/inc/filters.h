#ifndef FILTERS_H
#define FILTERS_H
/* a C library used from C++ (app): extern "C" keeps its names as C names */
#ifdef __cplusplus
extern "C" {
#endif
int filters_run(const int *x, int n);
#ifdef __cplusplus
}
#endif
#endif
