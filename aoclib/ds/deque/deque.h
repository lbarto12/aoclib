#pragma once

#include <deque>
#include <memory>
#include <utility>

#include "../../errors.h"

namespace aoc {
template <typename T, typename Alloc = std::allocator<T>> class deque : public std::deque<T, Alloc> {
    using base = std::deque<T, Alloc>;

  public: // b5
    using base::base;
    using base::operator=;

    deque() = default;
    deque(const base& d) : base(d) {}
    deque(base&& d) : base(std::move(d)) {}

    deque(std::initializer_list<T> init) : base(init) {}
    template <std::input_iterator It> deque(It first, It last) : base(first, last) {}

  public: // methods
    // remove and return the first element, throws IndexError if empty
    T popleft();

    // remove and return the last element, throws IndexError if empty
    T popright();

    deque& push_left(T elem);
    deque& push_right(T elem);
};
} // namespace aoc

// templated includes
#include "modify.tpp"
