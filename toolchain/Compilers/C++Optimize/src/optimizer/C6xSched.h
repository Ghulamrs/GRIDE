#pragma once

// c90's own copy (2026-12-24, for Setup 1.10.49's optimizer group): the C6000 scheduler and pipeliner as cpp11 2.13
// has them in C++Optimize\src\optimizer at main 4cf7eca, taken byte for byte, this note apart. cpp11's files then
// (git blobs): C6xSched.cpp f55127f4, C6xPipe.cpp a7487b7b, C6xModel.h 51f58967, C6xSched.h 453c9da8. From here the
// two copies go their own ways: c90's changes are made in these files and cpp11's code is not changed by them; a mend
// of wrong code found in either copy is offered to the other.

// The C6000 optimizer over one function's emitted text: the -O0 code is
// serial and padded to every latency, so with its NOPs removed it reads as a
// sequential program, and the pass re-pads it to the hazards that remain.

#include <string>

// The text with every padding NOP replaced by the wait the pending writes require.
// A volatile access is marked in the text (C6xModel.h, kVolatileMark); the marks are taken off whatever the level.
// `volatileLost` is set when fewer marked accesses leave the passes than entered them - a pass dropped or merged one,
// which none may: the caller then writes the function as at -O0.
// `result` is the words of A5:A4 the function returns in: 2 (the default: both live at a return), 1 (A4), 0 (none).
std::string c6xSchedule(const std::string &text, int level, bool *volatileLost = nullptr, int result = 2);
// The scheduled text of one function with its branches' empty slots filled (C6xSlots.cpp).
std::string c6xFillSlots(const std::string &text);

// The loop buffer (SPLOOP) for the wide loops of every function scheduled from here on: c90's --sploop and --no-sploop
// (1.37), heard after C90_C6XSPLOOP in the environment. Unsaid, the environment and then the rule decide (C6xPipe.cpp).
void c6xLoopBuffer(bool on);

// CPP11_C6XTIME: the compiler's own time on the C6000 text by stage, on stderr when it ends. The scheduler adds its
// stages; this adds the caller's (the filling of the branch slots), when the variable is set.
struct C6xTimed {
    const char *stage;
    long long since;
    explicit C6xTimed(const char *stage);
    ~C6xTimed();
};

// The backend's side of the mark: every load and store written from byte `from` of the text on is marked, but those
// through B15 - the expression stack and the outgoing arguments, which hold no object of the program's.
std::string c6xMarkVolatile(const std::string &text, std::size_t from);
// The mark the backend puts on a frame operand of a local no pointer reaches (C6xModel.h, kPrivateMark).
const char *c6xPrivateMark();
// The mark the backend puts on the A15 of a local object's address, its displacement and size after (C6xModel.h, kObjectMark).
const char *c6xObjectMark();
