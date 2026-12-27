
#include "Internal.h"

#ifdef SHM_DEBUG
#include "Debug.h"
#endif

#include <cstdio>
#include <string>
#include <cstdlib>

extern "C" {
int32_t shm_at[2];
int32_t shm_depth;
int32_t shm_calls[1024];
size_t shm_stack_low;
}

namespace shm {

Position &Position::shared() {
    static Position instance;
    return instance;
}

void Position::name(int32_t unit, const char *file) {
    if (unit < 0 || unit >= capacity) return;
    names_[unit] = file;
    if (unit + 1 > named_) named_ = unit + 1;
}

const char *Position::nameOf(int32_t unit) const {
    if (unit < 0 || unit >= capacity || !names_[unit]) return "";
    return names_[unit];
}

const char *Position::file() const {
    const int32_t unit = shm_at[0];
    if (unit > 0 && unit < capacity && names_[unit]) return names_[unit];
    return "";
}

void fail(const char *message) {
    Console::shared().flush();
    const Position &where = Position::shared();
    if (where.line() > 0) {

        std::printf("Error: %s%sline %d: %s\n", where.file(),
                    *where.file() ? " " : "", static_cast<int>(where.line()), message);
    } else {
        std::printf("Error: %s\n", message);
    }
    std::fflush(stdout);
#ifdef SHM_DEBUG

    Debug::shared().ending(1);
#endif
    std::exit(1);
}

}

extern "C" void shm_line(int32_t unit, int32_t line) {
    shm::Position::shared().set(unit, line);
#ifdef SHM_DEBUG
    shm::Debug::shared().at(unit, line);
#endif
}

// The line again, where a statement goes on after a call or a condition is tested anew: an error is to name
// it, but nothing new has been reached for a debugger to stop at.
extern "C" void shm_line_back(int32_t unit, int32_t line) { shm::Position::shared().set(unit, line); }

static int32_t globalsMade = 0;

extern "C" void shm_globals_made(int32_t upto) { globalsMade = upto; }

extern "C" void shm_globals_ready(int32_t slot, const char *name) {
    if (slot < globalsMade) return;
    std::string said = "Undefined variable '";
    said += name ? name : "";
    said += "'";
    shm::fail(said.c_str());
}

extern "C" void shm_name_file(int32_t unit, const char *name) {
    shm::Position::shared().name(unit, name);
}

extern "C" void shm_fail(const char *message) { shm::fail(message ? message : ""); }
