#include "deque.h"

namespace aoc {

template <typename T, typename Alloc> T deque<T, Alloc>::popleft() {
    if (this->empty()) throw IndexError("popleft from empty deque");
    T out = std::move(this->front());
    this->pop_front();
    return out;
}

template <typename T, typename Alloc> T deque<T, Alloc>::popright() {
    if (this->empty()) throw IndexError("popright from empty deque");
    T out = std::move(this->back());
    this->pop_back();
    return out;
}

template <typename T, typename Alloc> deque<T, Alloc>& deque<T, Alloc>::push_left(T elem) {
    this->push_front(std::move(elem));
    return *this;
}

template <typename T, typename Alloc> deque<T, Alloc>& deque<T, Alloc>::push_right(T elem) {
    this->push_back(std::move(elem));
    return *this;
}

} // namespace aoc
