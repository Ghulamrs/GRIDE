#include "Internal.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

// What a bridge stands on: the C++ the compiler writes for functions declared with
// uses <...> = name(...). An array's shape stays the runtime's own business.
using namespace shm;

namespace {

const Array *arrayOf(const ShmArray *handle) { return reinterpret_cast<const Array *>(handle); }

[[noreturn]] void stop(const char *form, const char *name, const char *what) {
    char message[240];
    std::snprintf(message, sizeof message, form, name, what);
    fail(message);
}

}

extern "C" {

void *shm_lend(const ShmArray *handle) { return arrayOf(handle)->data; }

void shm_lend_end(const ShmArray *handle, const char *name) {
    if (!guardIsWhole(arrayOf(handle))) stop("'%s' wrote past the end of an array%s", name, "");
}

// A table is lent as its rows' addresses, which the function's own type forbids it to change.
void **shm_lend_rows(const ShmArray *handle) {
    const Array *table = arrayOf(handle);
    void **rows = static_cast<void **>(std::malloc(static_cast<size_t>(table->count) * sizeof(void *)));
    if (!rows) fail("Out of memory");
    for (int32_t i = 0; i < table->count; ++i) rows[i] = table->refs()[i]->data;
    return rows;
}

void shm_lend_rows_end(const ShmArray *handle, void **rows, const char *name) {
    const Array *table = arrayOf(handle);
    for (int32_t i = 0; i < table->count; ++i)
        if (!guardIsWhole(table->refs()[i])) stop("'%s' wrote past the end of a row%s", name, "");
    std::free(rows);
}

void shm_foreign_threw(const char *name, const char *what) { stop("'%s' threw: %s", name, what); }

}
