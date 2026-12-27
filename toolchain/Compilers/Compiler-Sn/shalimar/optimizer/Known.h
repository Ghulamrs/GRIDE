// Known.h - 2026-12-27 - G. R. Akhtar
// What the optimizer knows of the functions a program calls: the runtime's, by name.
// ISO C++14.
#pragma once

#include <string>

namespace shalimar {

// A function of the program itself: it may leave the runtime's line at another.
bool isOwn(const std::string& name);

// A function that neither stops the program nor asks which line it has reached.
bool isQuiet(const std::string& name);

// A quiet function that changes nothing: it is not missed where its answer is not wanted.
bool onlyAnswers(const std::string& name);

}
