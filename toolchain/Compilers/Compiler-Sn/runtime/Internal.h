
#pragma once

#include "shmrt.h"

#include <cstddef>

// RTS6x's, GRIDE's extension (docs\Runtime_Design.md 14.4): the shortest text that reads back as the double. Declared
// here as well, since the build over Microsoft's CRT reads Microsoft's <stdio.h>.
extern "C" int _gride_shortest_double(char *out, size_t size, double v);

// What a program compiled with -O1 or -O2 reads and writes itself, where one compiled plainly calls shm_line,
// shm_enter_frame and shm_leave: the file and the line it has reached; the calls in progress, in all and of each
// function; and the lowest address a function may be entered at, which is 0 until the stack is known.
extern "C" {
extern int32_t shm_at[2];
extern int32_t shm_depth;
extern int32_t shm_calls[1024];
extern size_t shm_stack_low;
}

namespace shm {

class Position {
public:
    static Position &shared();

    Position() { shm_at[0] = shm_at[1] = 0; }
    void set(int32_t unit, int32_t line) { shm_at[0] = unit; shm_at[1] = line; }
    int32_t line() const { return shm_at[1]; }

    void name(int32_t unit, const char *file);

    const char *file() const;
    const char *nameOf(int32_t unit) const;
    int32_t named() const { return named_; }

private:

    static const int capacity = 64;

    int32_t named_ = 0;
    const char *names_[capacity] = {};   // null pointers, one memset (Runtime.cpp's Depth says why not `= {0}`)
};

[[noreturn]] void fail(const char *message);

struct Array {
    int32_t count;
    int32_t element;
    void *data;

    int32_t *ints() const { return static_cast<int32_t *>(data); }
    double *reals() const { return static_cast<double *>(data); }
    unsigned char *chars() const { return static_cast<unsigned char *>(data); }
    Array **refs() const { return static_cast<Array **>(data); }
};

enum { KindInt = 0, KindReal = 1, KindChar = 2, KindRef = 3 };

int32_t textLength(const Array *array);

// Every array is followed by a guard, which shows whether C or C++ wrote past its end.
// A text's guard begins with a zero, so every text ends for C, one that fills its array too.
bool guardIsWhole(const Array *array);

class Console {
public:
    static Console &shared();

    void printInt(int32_t value);
    void printReal(double value);
    void printChar(unsigned char value);
    void printArray(const Array *array);
    void printMatrix(const double *matrix, int32_t rows, int32_t columns);
    void endLine();
    void flush();

    void setPlaces(int32_t requested);
    void resetPlaces();

    int scalarPlaces() const { return scalarPlaces_; }
    int gridPlaces() const { return gridPlaces_; }

private:

    static const int defaultScalarPlaces = 7;
    static const int defaultGridPlaces = 6;

    bool lineHasText_ = false;
    int scalarPlaces_ = defaultScalarPlaces;
    int gridPlaces_ = defaultGridPlaces;

    void emit(const char *text);
};

}
