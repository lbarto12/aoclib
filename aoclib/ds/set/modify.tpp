#include "set.h"

namespace aoc {
template <typename T, typename Hash, typename Pred, typename Alloc> T set<T, Hash, Pred, Alloc>::add(const T& e) {
    this->insert(e);
    return e;
}

template <typename T, typename Hash, typename Pred, typename Alloc> T set<T, Hash, Pred, Alloc>::remove(const T& e) {
    this->erase(e);
    return e;
}
} // namespace aoc
