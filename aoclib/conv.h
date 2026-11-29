#pragma once
// IWYU pragma: private, include <aoclib/lib.h>

#include "./concepts.h"
#include "./ds/strings/str.h"

namespace aoc::lambda {

template <Arithmetic T> str itoa(const T& i) { return str(i); }
template <Arithmetic T> T atoi(const str& i) { return T(i); }

}; // namespace aoc::lambda
