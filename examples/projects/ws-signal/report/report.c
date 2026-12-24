#include "report.h"
int report_checksum(int a, int b)
{
    return (a * 31 + b) % 65521;
}
