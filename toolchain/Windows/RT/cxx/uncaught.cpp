// uncaught.cpp - std::uncaught_exception, in an object of its own: a program whose own <exception> defines it (cppparse's
// does, inline) links with the rest of grtcxx.
#include "grt.h"

namespace std {
bool uncaught_exception() throw() { return __grt_thread()->throwing != 0; }
}
