#include "set.h"

namespace aoc {
template <typename T, typename Hash, typename Pred, typename Alloc>
bool set<T, Hash, Pred, Alloc>::contains(const T& e) const {
    return this->find(e) != this->end();
}
} // namespace aoc
