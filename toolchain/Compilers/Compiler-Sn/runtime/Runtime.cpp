
#include "Internal.h"

#ifdef SHM_DEBUG
#include "Debug.h"
#endif

#include <cstdio>
#include <cstring>
#if !defined(_WIN32) && !defined(__TMS320C6X__)
#include <sys/resource.h>
#endif

#include "ShalimarVersion.h"

// The runtime's own name and number, in every library built from this file - shmrt[d].lib over grt and over
// Microsoft's, shmrt6x[d].lib - in the shape the toolchain's programs answer --version in, so that an IDE's About
// reads it out of the library (2026-11-12). shalimar's number: the compiler and its runtime are one release.
extern "C" const char shm_runtime_version[] = "shmrt " SHMRT_VERSION " - the Shalimar run-time library";

namespace shm {
namespace {

class Depth {
public:
    static Depth &shared() {
        static Depth instance;
        return instance;
    }

    Depth() {
        std::memset(shm_calls, 0, sizeof shm_calls);
        shm_depth = 0;
    }

    void enter(int32_t id, int32_t limit, const char *name) {
        if (shm_depth >= overall) fail("Call stack too deep (limit 1024)");
        if (id >= 0 && id < capacity) {
            if (shm_calls[id] >= limit) {
                char message[128];
                std::snprintf(message, sizeof message,
                              "Recursion too deep in '%s' (limit %d)", name,
                              static_cast<int>(limit));
                fail(message);
            }
            ++shm_calls[id];
        }
        ++shm_depth;
    }

    void leave(int32_t id) {
        if (id >= 0 && id < capacity && shm_calls[id] > 0) --shm_calls[id];
        if (shm_depth > 0) --shm_depth;
    }

    int32_t total() const { return shm_depth; }

private:
    static const int overall = 1024;

    static const int capacity = 1024;

    // The counts are shm_calls and shm_depth, which optimized programs keep themselves. Zeroed by the constructor,
    // one memset: not left to .bss being zero, which nothing in a --ram_model C6747 image does.
};

#if defined(_WIN32)
extern "C" const char __ImageBase[];

// The program's own header has what the linker was asked for.
size_t stackRoom(size_t) {
    int32_t header = 0;
    std::memcpy(&header, __ImageBase + 0x3c, sizeof header);
    uint64_t reserve = 0;
    std::memcpy(&reserve, __ImageBase + header + 24 + 72, sizeof reserve);
    return static_cast<size_t>(reserve);
}
#elif defined(SHM_UNLINKED)   // assembly for a simulator to run as it is: no linker has said anything
size_t stackRoom(size_t expected) { return expected; }
#elif defined(__TMS320C6X__)
extern "C" char __TI_STACK_SIZE;   // its address is what the linker was asked for

size_t stackRoom(size_t) { return reinterpret_cast<size_t>(&__TI_STACK_SIZE); }
#else
size_t stackRoom(size_t expected) {
    rlimit limit;
    if (getrlimit(RLIMIT_STACK, &limit) != 0 || limit.rlim_cur == RLIM_INFINITY) return expected;
    // The limit covers the arguments and the environment too, and the dynamic linker's calls are deep.
    const size_t room = static_cast<size_t>(limit.rlim_cur), system = 16 * 1024;
    return room > system ? room - system : 1;
}
#endif

// The least that is kept back: a solution takes 7 KB on the C6747. Windows cannot use the last pages of a stack at all.
#if defined(_WIN32)
const size_t kLeastKept = 32 * 1024;
#else
const size_t kLeastKept = 12 * 1024;
#endif

// The stack: where it began and how many bytes there are, which is asked of the system or the linker. It grows
// downwards on every target. A call is refused when what is used, the frame asked for, and a part kept
// back for the runtime's and the C library's own calls would pass its end.
class Stack {
public:
    static Stack &shared() {
        static Stack instance;
        return instance;
    }

    void begin(int32_t expected) {
        char here;
        base_ = reinterpret_cast<size_t>(&here);
        room_ = stackRoom(static_cast<size_t>(expected));
        shm_stack_low = room_ && base_ > room_ ? base_ - room_ + kept() : 0;
    }

    bool holds(int32_t frame) const {
        char here;
        const size_t used = base_ - reinterpret_cast<size_t>(&here);
        return room_ == 0 || used + static_cast<size_t>(frame) + kept() <= room_;
    }

private:
    size_t kept() const { return room_ / 32 > kLeastKept ? room_ / 32 : kLeastKept; }

    size_t base_ = 0;
    size_t room_ = 0;
};

}

int32_t callDepth() { return Depth::shared().total(); }

}

extern "C" {

void shm_begin(void) {

    shm::Console::shared().resetPlaces();
#ifdef SHM_DEBUG
    shm::Debug::shared().begin();
#endif
}

int shm_end(void) {
    shm::Console::shared().flush();
#ifdef SHM_DEBUG
    shm::Debug::shared().ending(0);
#endif
    return 0;
}

void shm_enter(int32_t id, int32_t limit, const char *name) {
    shm::Depth::shared().enter(id, limit, name);
}

// As shm_enter, for a function that goes on to call others: 'need' is the largest frame among them.
void shm_enter_frame(int32_t id, int32_t limit, const char *name, int32_t need) {
    shm::Depth::shared().enter(id, limit, name);
    if (shm::Stack::shared().holds(need)) return;
    char message[128];
    std::snprintf(message, sizeof message, "Stack full in '%s' - too many calls deep for what each holds", name);
    shm::fail(message);
}

// The first thing a program does: 'room' is the bytes of stack a program of its target has as a rule, 'start' the frames of
// the globals' initializer and of main, which are entered before anything can ask.
void shm_stack_room(int32_t start, int32_t room) {
    shm::Depth::shared();
    shm::Stack::shared().begin(room);
    if (!shm::Stack::shared().holds(start)) shm::fail("Stack too small for what main() holds");
}

void shm_leave(int32_t id) { shm::Depth::shared().leave(id); }

}

int main(void) {

    shm_name_files();
    shm_begin();
    shm_init_globals();
    shm_user_main();
    return shm_end();
}
