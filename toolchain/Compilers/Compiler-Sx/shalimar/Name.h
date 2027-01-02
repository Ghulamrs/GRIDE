// Name.h - 2027-01-02 - G. R. Akhtar
// What the program is called, and its number. ISO C++14.
#ifndef SX_NAME_H
#define SX_NAME_H

// sx is the Shalimar compiler with the matrix, rotrix and quat types. It stands beside shalimar (Compiler-Sn),
// and both link the runtime in Compiler-Sn/runtime.
// 2.1 (2027-01-02): shalimar 2.0 with the matrix types, ShalimarMath's 71cc2d5.
// 2.2 (2027-01-02): an array of numbers makes a matrix, a rotrix or a quat, by a cast, where one is required and
// beside one in an operator, ShalimarMath's 81966df. It needs shmrt 2.2.
// 2.3 (2027-01-02): an array whose size is not declared is refused where more than one size fits, 19e4561.
#define SX_NAME    "sx"
#define SX_VERSION "2.3"

#endif
