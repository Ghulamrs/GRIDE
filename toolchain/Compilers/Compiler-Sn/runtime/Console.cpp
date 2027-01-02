
#include "Internal.h"

#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

namespace shm {
namespace {

std::string fixed(double v, int places) {
    char text[400];
    if (std::isfinite(v) && v < 1e15 && v > -1e15) {
        std::snprintf(text, sizeof text, "%.*f", places, v);
    } else {
        _gride_shortest_double(text, sizeof text, v);
    }
    return text;
}

bool isText(const Array *array) {
    return array && array->element == KindChar;
}

std::string cell(const Array *array, int32_t i, int places) {
    switch (array->element) {
    case KindInt:  return std::to_string(array->ints()[i]);
    case KindReal: return fixed(array->reals()[i], places);
    case KindChar: return array->chars()[i] == 0
                              ? std::string()
                              : std::string(1, static_cast<char>(array->chars()[i]));
    default:       return std::string();
    }
}

void collect(const Array *array, int places, std::vector<std::vector<std::string>> &rows) {
    if (array->element != KindRef) {
        std::vector<std::string> row;
        for (int32_t i = 0; i < array->count; ++i) row.push_back(cell(array, i, places));
        rows.push_back(row);
        return;
    }
    for (int32_t i = 0; i < array->count; ++i) collect(array->refs()[i], places, rows);
}

// The rows one under another, every entry as wide as the widest.
std::string laidOut(const std::vector<std::vector<std::string>> &rows) {
    size_t width = 0;
    for (const std::vector<std::string> &row : rows) {
        for (const std::string &text : row) {
            if (text.size() > width) width = text.size();
        }
    }

    std::string out;
    for (size_t r = 0; r < rows.size(); ++r) {
        if (r > 0) out += "\n";
        for (size_t c = 0; c < rows[r].size(); ++c) {
            if (c > 0) out += "  ";
            out.append(width - rows[r][c].size(), ' ');
            out += rows[r][c];
        }
    }
    return out;
}

}

Console &Console::shared() {
    static Console instance;
    return instance;
}

void Console::emit(const char *text) {
    std::printf("%s", text);
    lineHasText_ = true;
}

void Console::printInt(int32_t value) {
    std::printf("%d ", static_cast<int>(value));
    lineHasText_ = true;
}

void Console::printReal(double value) {
    emit((fixed(value, scalarPlaces_) + " ").c_str());
}

void Console::printChar(unsigned char value) {
    if (value == 0) emit(" ");
    else { const char text[3] = {static_cast<char>(value), ' ', '\0'}; emit(text); }
}

void Console::printArray(const Array *array) {
    if (!array) { emit(" "); return; }

    if (isText(array)) {
        const int32_t n = textLength(array);
        std::string out(reinterpret_cast<const char *>(array->chars()),
                        static_cast<size_t>(n));
        emit((out + " ").c_str());
        return;
    }

    std::vector<std::vector<std::string>> rows;
    collect(array, gridPlaces_, rows);

    if (rows.size() > 1 && lineHasText_) std::printf("\n");
    emit((laidOut(rows) + " ").c_str());
}

// A matrix prints as an array of its rows does: a column one entry to a line, a row on one line.
void Console::printMatrix(const double *matrix, int32_t rows, int32_t columns) {
    std::vector<std::vector<std::string>> grid;
    for (int32_t r = 0; r < rows; ++r) {
        std::vector<std::string> row;
        for (int32_t c = 0; c < columns; ++c) row.push_back(fixed(matrix[r * columns + c], gridPlaces_));
        grid.push_back(row);
    }
    if (grid.size() > 1 && lineHasText_) std::printf("\n");
    emit((laidOut(grid) + " ").c_str());
}

void Console::endLine() {
    std::putchar('\n');
    lineHasText_ = false;
}

void Console::flush() { std::fflush(stdout); }

void Console::setPlaces(int32_t requested) {
    int places = requested < -1 ? -1 : (requested > 24 ? 24 : requested);
    if (places < 0) { resetPlaces(); return; }
    scalarPlaces_ = places;
    gridPlaces_ = places;
}

void Console::resetPlaces() {
    scalarPlaces_ = defaultScalarPlaces;
    gridPlaces_ = defaultGridPlaces;
}

}

extern "C" {

void shm_print_int(int32_t value) { shm::Console::shared().printInt(value); }
void shm_print_real(double value) { shm::Console::shared().printReal(value); }

void shm_print_char(int32_t value) {
    shm::Console::shared().printChar(static_cast<unsigned char>(value));
}

void shm_print_array(const ShmArray *array) {
    shm::Console::shared().printArray(reinterpret_cast<const shm::Array *>(array));
}

void shm_print_matrix(const double *matrix, int32_t rows, int32_t columns) {
    shm::Console::shared().printMatrix(matrix, rows, columns);
}

void shm_print_places(int32_t places) { shm::Console::shared().setPlaces(places); }

void shm_line_end(void) { shm::Console::shared().endLine(); }

}

// **Filing.** A file is a small number, as it is to getchar and putchar's caller: `open` reads, `create` writes
// from empty, and there is no appending. -1 answers a file that would not open, a handle that is not one, and
// the end of what there is to read.
namespace shm {
namespace {

const int kFiles = 16;
std::FILE *files[kFiles];

std::FILE *fileOf(int32_t handle) {
    return handle >= 0 && handle < kFiles ? files[handle] : nullptr;
}

int32_t openAs(const ShmArray *name, const char *mode) {
    const Array *text = reinterpret_cast<const Array *>(name);
    const size_t length = static_cast<size_t>(textLength(text));
    char path[1024];
    if (length == 0 || length >= sizeof path) return -1;
    for (size_t i = 0; i < length; ++i) path[i] = static_cast<char>(text->chars()[i]);
    path[length] = '\0';

    for (int handle = 0; handle < kFiles; ++handle) {
        if (files[handle]) continue;
        files[handle] = std::fopen(path, mode);
        return files[handle] ? handle : -1;
    }
    return -1;
}

}
}

extern "C" {

int32_t shm_file_open(const ShmArray *name) { return shm::openAs(name, "rb"); }

int32_t shm_file_create(const ShmArray *name) { return shm::openAs(name, "wb"); }

int32_t shm_file_getch(int32_t handle) {
    std::FILE *file = shm::fileOf(handle);
    if (!file) return -1;
    const int c = std::fgetc(file);
    return c == EOF ? -1 : c;
}

int32_t shm_file_putch(int32_t handle, int32_t c) {
    std::FILE *file = shm::fileOf(handle);
    if (!file) return -1;
    return std::fputc(c & 0xFF, file) == EOF ? -1 : (c & 0xFF);
}

int32_t shm_file_close(int32_t handle) {
    std::FILE *file = shm::fileOf(handle);
    if (!file) return -1;
    shm::files[handle] = nullptr;
    return std::fclose(file) == 0 ? 0 : -1;
}

}
