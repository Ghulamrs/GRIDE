#include <cstdio>
#include "filters.h"
#include "report.h"
#include "scale.h"

int main()
{
    const int signal[] = { 3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8 };
    const int n = sizeof signal / sizeof signal[0];
    int f = filters_run(signal, n);
    int s = scale_by(f, 7);
    std::printf("ws-signal: 5 libraries and 1 prebuilt, checksum %d\n", report_checksum(f, s));
    return 0;
}
