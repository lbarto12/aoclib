#include "set.h"

namespace aoc {
template <typename T, typename Hash, typename Pred, typename Alloc> T set<T, Hash, Pred, Alloc>::add(const T& e) {
    this->insert(e);
    return e;
}

template <typename T, typename Hash, typename Pred, typename Alloc>
template <typename Iterable>
    requires RangeOf<Iterable, T>
set<T, Hash, Pred, Alloc>& set<T, Hash, Pred, Alloc>::add_all(const Iterable& iter) {
    for (const auto& e : iter) this->insert(T(e));
    return *this;
}

template <typename T, typename Hash, typename Pred, typename Alloc> T set<T, Hash, Pred, Alloc>::remove(const T& e) {
    this->erase(e);
    return e;
}
} // namespace aoc
