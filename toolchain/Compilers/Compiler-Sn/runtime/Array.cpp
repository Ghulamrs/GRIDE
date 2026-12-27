
#include "Internal.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace shm {
namespace {

// Arrays given back, up to this size, wait here for the next of their size: a list for every 16 bytes.
const size_t poolStep = 16;
const size_t poolMost = 4096;
void *pool[poolMost / poolStep + 1];

void emptyPool() {
    for (void *&list : pool) {
        while (list) {
            void *next = *static_cast<void **>(list);
            std::free(list);
            list = next;
        }
    }
}

void *zeroed(size_t bytes) {
    const size_t size = (bytes + poolStep - 1) / poolStep;
    if (bytes <= poolMost && pool[size]) {
        void *memory = pool[size];
        pool[size] = *static_cast<void **>(memory);
        return std::memset(memory, 0, bytes);
    }
    void *memory = std::calloc(size, poolStep);
    if (!memory) {
        emptyPool();
        memory = std::calloc(size, poolStep);
    }
    if (!memory) fail("Out of memory");
    return memory;
}

// Built with SHM_SCRAP, for tests, what is given back is spoiled and never used again: a program that still
// reads it cannot print what it should.
void giveBack(void *memory, size_t bytes) {
#ifdef SHM_SCRAP
    std::memset(memory, 0xDD, bytes);
#else
    if (bytes > poolMost) {
        std::free(memory);
        return;
    }
    void *&list = pool[(bytes + poolStep - 1) / poolStep];
    *static_cast<void **>(memory) = list;
    list = memory;
#endif
}

size_t elementBytes(int32_t element) {
    switch (element) {
    case KindInt:  return sizeof(int32_t);
    case KindReal: return sizeof(double);
    case KindChar: return sizeof(unsigned char);
    default:       return sizeof(Array *);
    }
}

// An array is one block: the header, filled up to where a real may stand, the elements, and the guard.
const size_t headerBytes = (sizeof(Array) + 7) & ~static_cast<size_t>(7);
const size_t guardBytes = 8;

size_t bytesOf(int32_t element, int32_t count) {
    return headerBytes + static_cast<size_t>(count) * elementBytes(element) + guardBytes;
}

unsigned char guardByte(const Array *array, size_t i) { return array->element == KindChar && i == 0 ? 0 : 0xA5; }

unsigned char *guardOf(const Array *array) {
    return static_cast<unsigned char *>(array->data) + static_cast<size_t>(array->count) * elementBytes(array->element);
}

Array *allocate(int32_t element, int32_t count) {
    Array *array = static_cast<Array *>(zeroed(bytesOf(element, count)));
    array->count = count;
    array->element = element;
    array->data = reinterpret_cast<char *>(array) + headerBytes;
    for (size_t i = 0; i < guardBytes; ++i) guardOf(array)[i] = guardByte(array, i);
    return array;
}

void checkExtent(int64_t extent) {
    if (extent >= 1) return;
    char message[80];
    std::snprintf(message, sizeof message, "Array size must be 1 or more, got %lld",
                  static_cast<long long>(extent));
    fail(message);
}

Array *build(int32_t element, int32_t rank, const int64_t *dims) {
    checkExtent(dims[0]);
    const int32_t count = static_cast<int32_t>(dims[0]);
    if (rank == 1) return allocate(element, count);

    Array *array = allocate(KindRef, count);
    for (int32_t i = 0; i < count; ++i) {
        array->refs()[i] = build(element, rank - 1, dims + 1);
    }
    return array;
}

void bounds(const Array *array, int32_t index) {
    if (index >= 0 && index < array->count) return;
    char message[80];
    std::snprintf(message, sizeof message, "Index %d out of range 0...%d",
                  static_cast<int>(index), static_cast<int>(array->count - 1));
    fail(message);
}

void clear(Array *array) {
    if (array->element == KindRef) {
        for (int32_t i = 0; i < array->count; ++i) {
            if (array->refs()[i]) clear(array->refs()[i]);
        }
        return;
    }
    std::memset(array->data, 0,
                static_cast<size_t>(array->count) * elementBytes(array->element));
}

// The destination takes the source's values as far as both go, and zeros beyond. An array that is its own
// source, or a row both share, is already what it should be and is left alone.
void fit(Array *destination, const Array *source) {
    if (!destination || destination == source) return;
    if (!source) { clear(destination); return; }
    const bool text = destination->element == KindChar;
    const int32_t capacity = text ? (destination->count > 0 ? destination->count - 1 : 0)
                                  : destination->count;
    const int32_t n = capacity < source->count ? capacity : source->count;

    if (destination->element == KindRef) {
        for (int32_t i = 0; i < n; ++i) fit(destination->refs()[i], source->refs()[i]);
    } else if (destination->element == source->element) {
        std::memcpy(destination->data, source->data, static_cast<size_t>(n) * elementBytes(source->element));
    } else if (destination->element == KindInt) {
        for (int32_t i = 0; i < n; ++i) destination->ints()[i] = static_cast<int32_t>(source->reals()[i]);
    } else {
        for (int32_t i = 0; i < n; ++i) destination->reals()[i] = static_cast<double>(source->ints()[i]);
    }
    if (destination->element == KindRef) {
        for (int32_t i = n; i < destination->count; ++i) {
            if (destination->refs()[i]) clear(destination->refs()[i]);
        }
    } else {
        const size_t each = elementBytes(destination->element);
        std::memset(static_cast<char *>(destination->data) + static_cast<size_t>(n) * each, 0,
                    static_cast<size_t>(destination->count - n) * each);
    }
}

// A mark on the kind of each row that holds values, for the length of one copy.
const int32_t Marked = 0x100;

void mark(Array *array, bool on) {
    if (!array) return;
    if (array->element == KindRef) {
        for (int32_t i = 0; i < array->count; ++i) mark(array->refs()[i], on);
    } else {
        array->element = on ? array->element | Marked : array->element & ~Marked;
    }
}

// Whether a row of the source is a marked row standing somewhere else in the destination: writing the one
// would then change the other before it is read.
bool crossed(const Array *destination, const Array *source) {
    if (!source) return false;
    if (source->element != KindRef) return (source->element & Marked) && source != destination;
    const bool rows = destination && destination->element == KindRef;
    for (int32_t i = 0; i < source->count; ++i) {
        if (crossed(rows && i < destination->count ? destination->refs()[i] : nullptr, source->refs()[i])) return true;
    }
    return false;
}

Array *copyOf(const Array *array) {
    if (!array) return nullptr;
    Array *copy = allocate(array->element, array->count);
    if (array->element == KindRef) {
        for (int32_t i = 0; i < array->count; ++i) copy->refs()[i] = copyOf(array->refs()[i]);
    } else {
        std::memcpy(copy->data, array->data, static_cast<size_t>(array->count) * elementBytes(array->element));
    }
    return copy;
}

void release(Array *array) {
    if (!array) return;
    if (array->element == KindRef) {
        for (int32_t i = 0; i < array->count; ++i) release(array->refs()[i]);
    }
    giveBack(array, bytesOf(array->element, array->count));
}

}

bool guardIsWhole(const Array *array) {
    for (size_t i = 0; i < guardBytes; ++i)
        if (guardOf(array)[i] != guardByte(array, i)) return false;
    return true;
}

int32_t textLength(const Array *array) {
    if (!array || array->element != KindChar) return 0;
    const void *end = std::memchr(array->chars(), 0, static_cast<size_t>(array->count));
    return end ? static_cast<int32_t>(static_cast<const unsigned char *>(end) - array->chars()) : array->count;
}

}

using namespace shm;

extern "C" {

ShmArray *shm_array_make(int32_t element, int32_t rank, const int64_t *dims) {
    return reinterpret_cast<ShmArray *>(build(element, rank, dims));
}

ShmArray *shm_array_from_text(const char *bytes, int32_t length) {
    Array *array = allocate(KindChar, length + 1);
    std::memcpy(array->chars(), bytes, static_cast<size_t>(length));
    return reinterpret_cast<ShmArray *>(array);
}

// A text literal that is only read is made the first time it is met and kept: 'which' numbers the
// literals of a program from 0. Nothing may write to what this gives.
ShmArray *shm_text_kept(int32_t which, const char *bytes, int32_t length) {
    static ShmArray **kept = nullptr;
    static int32_t room = 0;
    if (which >= room) {
        const int32_t wider = which < 32 ? 64 : which * 2;
        kept = static_cast<ShmArray **>(std::realloc(kept, static_cast<size_t>(wider) * sizeof *kept));
        if (!kept) fail("Out of memory");
        for (int32_t i = room; i < wider; ++i) kept[i] = nullptr;
        room = wider;
    }
    if (!kept[which]) kept[which] = shm_array_from_text(bytes, length);
    return kept[which];
}

// A text made for one reader - what + joined, a literal passed to a function - given back when it has read.
void shm_text_release(ShmArray *text) {
    Array *array = reinterpret_cast<Array *>(text);
    if (array && array->element == KindChar) release(array);
}

// An array, with its rows, that nothing holds any more; or none, where a function returned before it made one.
void shm_array_release(ShmArray *array) {
    release(reinterpret_cast<Array *>(array));
}

int32_t shm_array_dim(const ShmArray *handle, int32_t axis) {
    const Array *array = reinterpret_cast<const Array *>(handle);
    if (axis < 0 || !array) return -1;
    if (axis == 0) return array->count;
    if (array->element != KindRef || array->count == 0) return -1;
    return shm_array_dim(reinterpret_cast<const ShmArray *>(array->refs()[0]), axis - 1);
}

void shm_array_match(const ShmArray *handle, const ShmArray *given) {
    const Array *there = reinterpret_cast<const Array *>(handle);
    const Array *here = reinterpret_cast<const Array *>(given);
    if (there->count != here->count) {
        char message[80];
        std::snprintf(message, sizeof message, "An array of %d does not match one of %d",
                      static_cast<int>(here->count), static_cast<int>(there->count));
        fail(message);
    }
    for (int32_t i = 0; there->element == KindRef && i < there->count; ++i)
        shm_array_match(reinterpret_cast<const ShmArray *>(there->refs()[i]), reinterpret_cast<const ShmArray *>(here->refs()[i]));
}

// A new array in the shape of the one, with the values of the other.
ShmArray *shm_array_like(const ShmArray *handle, const ShmArray *given) {
    Array *made = copyOf(reinterpret_cast<const Array *>(handle));
    fit(made, reinterpret_cast<const Array *>(given));
    return reinterpret_cast<ShmArray *>(made);
}

void shm_array_expect(const ShmArray *handle, int32_t axis, int32_t length) {
    const int32_t extent = shm_array_dim(handle, axis);
    if (extent == length) return;
    char message[96];
    std::snprintf(message, sizeof message, "A list with %d in dimension %d does not fill an array with %d",
                  static_cast<int>(length), static_cast<int>(axis), static_cast<int>(extent));
    fail(message);
}

int32_t shm_get_int(const ShmArray *handle, int32_t index) {
    const Array *array = reinterpret_cast<const Array *>(handle);
    bounds(array, index);
    return array->ints()[index];
}

double shm_get_real(const ShmArray *handle, int32_t index) {
    const Array *array = reinterpret_cast<const Array *>(handle);
    bounds(array, index);
    return array->reals()[index];
}

int32_t shm_get_char(const ShmArray *handle, int32_t index) {
    const Array *array = reinterpret_cast<const Array *>(handle);
    bounds(array, index);
    return array->chars()[index];
}

ShmArray *shm_get_ref(const ShmArray *handle, int32_t index) {
    const Array *array = reinterpret_cast<const Array *>(handle);
    bounds(array, index);
    return reinterpret_cast<ShmArray *>(array->refs()[index]);
}

// Where an element is kept, for a function that takes it by reference.
int32_t *shm_ref_int(ShmArray *handle, int32_t index) {
    Array *array = reinterpret_cast<Array *>(handle);
    bounds(array, index);
    return array->ints() + index;
}

double *shm_ref_real(ShmArray *handle, int32_t index) {
    Array *array = reinterpret_cast<Array *>(handle);
    bounds(array, index);
    return array->reals() + index;
}

char *shm_ref_char(ShmArray *handle, int32_t index) {
    Array *array = reinterpret_cast<Array *>(handle);
    bounds(array, index);
    return reinterpret_cast<char *>(array->chars() + index);
}

void shm_set_int(ShmArray *handle, int32_t index, int32_t value) {
    Array *array = reinterpret_cast<Array *>(handle);
    bounds(array, index);
    array->ints()[index] = value;
}

void shm_set_real(ShmArray *handle, int32_t index, double value) {
    Array *array = reinterpret_cast<Array *>(handle);
    bounds(array, index);
    array->reals()[index] = value;
}

void shm_set_char(ShmArray *handle, int32_t index, int32_t value) {
    Array *array = reinterpret_cast<Array *>(handle);
    bounds(array, index);
    array->chars()[index] = static_cast<unsigned char>(value);
}

void shm_set_ref(ShmArray *handle, int32_t index, ShmArray *value) {
    Array *array = reinterpret_cast<Array *>(handle);
    bounds(array, index);
    array->refs()[index] = reinterpret_cast<Array *>(value);
}

void shm_array_fill(ShmArray *destination, const ShmArray *source) {
    Array *to = reinterpret_cast<Array *>(destination);
    const Array *from = reinterpret_cast<const Array *>(source);
    if (!to || !from) return;

    // Rows of the two that are one array are no trouble where they stand in the same place. Standing in
    // different places they are, and the source is then read whole before any of it is written.
    mark(to, true);
    const bool tangled = crossed(to, from);
    mark(to, false);
    Array *whole = tangled ? copyOf(from) : nullptr;
    fit(to, whole ? whole : from);
    release(whole);
}

// 'count' texts, or characters where 'characters' has their bits, one behind another into a text: what does not
// fit is cut, and the rest is zeros. Each part has 8 bytes, whatever it is.
void shm_text_join(ShmArray *into, int32_t count, int32_t characters, const int64_t *parts) {
    Array *whole = reinterpret_cast<Array *>(into);
    const auto textAt = [parts](int32_t i) {
        const Array *text;
        std::memcpy(&text, parts + i, sizeof text);
        return text;
    };

    // The text itself may come first, and stays where it is; anywhere else it must be read before it is written.
    Array *to = whole;
    for (int32_t i = 1; i < count && to == whole; ++i)
        if (!(characters >> i & 1) && textAt(i) == whole) to = allocate(KindChar, whole->count);

    const int32_t room = to->count - 1;
    int32_t at = 0;
    for (int32_t i = 0; i < count; ++i) {
        if (characters >> i & 1) {
            int32_t character;
            std::memcpy(&character, parts + i, sizeof character);
            if (static_cast<unsigned char>(character) && at < room) to->chars()[at++] = static_cast<unsigned char>(character);
            continue;
        }
        const Array *text = textAt(i);
        const int32_t length = textLength(text);
        const int32_t taken = length < room - at ? length : room - at;
        if (text != to && taken) std::memcpy(to->chars() + at, text->chars(), static_cast<size_t>(taken));
        at += taken;
    }
    std::memset(to->chars() + at, 0, static_cast<size_t>(to->count - at));
    if (to == whole) return;
    std::memcpy(whole->chars(), to->chars(), static_cast<size_t>(whole->count));
    release(to);
}

ShmArray *shm_text_concat(const ShmArray *a, const ShmArray *b) {
    const Array *left = reinterpret_cast<const Array *>(a);
    const Array *right = reinterpret_cast<const Array *>(b);
    const int32_t na = textLength(left);
    const int32_t nb = textLength(right);
    Array *joined = allocate(KindChar, na + nb + 1);
    if (na) std::memcpy(joined->chars(), left->chars(), static_cast<size_t>(na));
    if (nb) std::memcpy(joined->chars() + na, right->chars(), static_cast<size_t>(nb));
    return reinterpret_cast<ShmArray *>(joined);
}

ShmArray *shm_text_from_char(int32_t c) {
    Array *text = allocate(KindChar, 2);
    text->chars()[0] = static_cast<unsigned char>(c);
    return reinterpret_cast<ShmArray *>(text);
}

// Every text ends in a zero, one that fills its array in the guard after it.
int32_t shm_text_compare(const ShmArray *a, const ShmArray *b) {
    const Array *left = reinterpret_cast<const Array *>(a);
    const Array *right = reinterpret_cast<const Array *>(b);
    const char *x = left && left->element == KindChar ? static_cast<const char *>(left->data) : "";
    const char *y = right && right->element == KindChar ? static_cast<const char *>(right->data) : "";
    const int order = std::strcmp(x, y);
    return order < 0 ? -1 : order > 0;
}

}
