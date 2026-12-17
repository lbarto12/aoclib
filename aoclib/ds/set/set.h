#pragma once

#include <unordered_set>

#include "../strings/str.h"
#include "../vector/vec.h"

namespace aoc {
template <typename T, typename Hash = std::hash<T>, typename Pred = std::equal_to<T>,
          typename Alloc = std::allocator<T>>
class set : public std::unordered_set<T, Hash, Pred, Alloc> {
    using base = std::unordered_set<T, Hash, Pred, Alloc>;

  public: // b5
    using base::base;
    using base::operator=;

    explicit set(str init)
        requires std::same_as<T, char>
        : base(init.begin(), init.end()) {}

    explicit set(const vec<T>& v) : base(v.begin(), v.end()) {}

  public:
    // Add element to set
    T add(const T& e);

    // Add every element of an iterable to the set: s.add_all(v)
    template <typename Iterable>
        requires RangeOf<Iterable, T>
    set& add_all(const Iterable& iter);

    // Remove elemt from set
    T remove(const T& e);

    // Check if an element is in the set
    bool contains(const T& e) const;

    // Returns a new set with only the elements that appear in this set, and the provided set
    set<T, Hash, Pred, Alloc> intersection(const set<T, Hash, Pred, Alloc>& other) const;

    // Returns a new set with exactly all the elements that appear in both this set, and the provided set
    set<T, Hash, Pred, Alloc> set_union(const set<T, Hash, Pred, Alloc>& other) const;

  public: // ops
    // copy into a vec, order is unspecified: vec<int>(s) or static_cast<vec<int>>(s)
    explicit operator vec<T>() const;

    // in-place union with any iterable: a += b
    template <typename Iterable>
        requires RangeOf<Iterable, T>
    set& operator+=(const Iterable& iter);

    // union with any iterable, returns a new set: a + b
    template <typename Iterable>
        requires RangeOf<Iterable, T>
    set operator+(const Iterable& iter) const;

    // in-place difference, removes every element of the iterable: a -= b
    template <typename Iterable>
        requires RangeOf<Iterable, T>
    set& operator-=(const Iterable& iter);

    // difference, returns a new set: a - b
    template <typename Iterable>
        requires RangeOf<Iterable, T>
    set operator-(const Iterable& iter) const;

    // in-place intersection: a /= b
    set& operator/=(const set& other);

    // intersection, returns a new set: a / b
    set operator/(const set& other) const;

    // in-place union, same as +=: a |= b
    template <typename Iterable>
        requires RangeOf<Iterable, T>
    set& operator|=(const Iterable& iter);

    // union, same as +: a | b
    template <typename Iterable>
        requires RangeOf<Iterable, T>
    set operator|(const Iterable& iter) const;

    // in-place intersection, same as /=: a &= b
    set& operator&=(const set& other);

    // intersection, same as /: a & b
    set operator&(const set& other) const;

    // in-place symmetric difference, keeps elements in exactly one of the sets: a ^= b
    set& operator^=(const set& other);

    // symmetric difference, returns a new set: a ^ b
    set operator^(const set& other) const;
};

template <Printable T, typename Hash, typename Pred, typename Alloc>
std::ostream& operator<<(std::ostream& stream, const set<T, Hash, Pred, Alloc>& v);
} // namespace aoc

#include "modify.tpp"
#include "ops.tpp"
#include "search.tpp"
