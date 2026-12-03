#pragma once

#include <unordered_set>

#include "../strings/str.h"
#include "../vector/vec.h"

namespace aoc {
template <typename T, typename Hash = std::hash<T>, typename Pred = std::equal_to<T>,
          typename Alloc = std::allocator<T>>
class set : public std::unordered_set<T, Hash, Pred> {
    using base = std::unordered_set<T, Hash, Pred, Alloc>::unordered_set;

  public: // b5
    using base::base;
    using base::operator=;

    set() = default;
    set(const set& s) : base(s) {}
    set(set&& s) : base(std::move(s)) {}

    set(std::initializer_list<T> init) : base(init) {}
    template <std::input_iterator It> set(It begin, It end) : base(begin, end) {}

    explicit set(str init)
        requires std::same_as<T, char>
        : base(vec<T>(init)) {}

  public:
    // Add element to set
    T add(const T& e);

    // Remove elemt from set
    T remove(const T& e);

    // Check if an element is in the set
    bool contains(const T& e) const;

    // Returns a new set with only the elements that appear in this set, and the provided set
    set<T, Hash, Pred, Alloc> intersection(const set<T, Hash, Pred, Alloc>& other) const;

    // Returns a new set with exactly all the elements that appear in both this set, and the provided set
    set<T, Hash, Pred, Alloc> set_union(const set<T, Hash, Pred, Alloc>& other) const;

  public: // ops
};

template <Printable T, typename Hash, typename Pred, typename Alloc>
std::ostream& operator<<(std::ostream& stream, const set<T, Hash, Pred, Alloc>& v);
} // namespace aoc

#include "modify.tpp"
#include "ops.tpp"
#include "search.tpp"
