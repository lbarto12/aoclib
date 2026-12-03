#include "set.h"
#include <algorithm>
#include <iterator>

namespace aoc {

template <typename T, typename Hash, typename Pred, typename Alloc>
set<T, Hash, Pred, Alloc> set<T, Hash, Pred, Alloc>::intersection(const set<T, Hash, Pred, Alloc>& other) const {
    set<T, Hash, Pred, Alloc> result;
    return std::ranges::set_intersection(*this, other, std::inserter(result, result.begin()));
}

template <typename T, typename Hash, typename Pred, typename Alloc>
set<T, Hash, Pred, Alloc> set<T, Hash, Pred, Alloc>::set_union(const set<T, Hash, Pred, Alloc>& other) const {
    set<T, Hash, Pred, Alloc> result;
    return std::ranges::set_union(*this, other, std::inserter(result, result.begin()));
}

template <Printable T, typename Hash, typename Pred, typename Alloc>
std::ostream& operator<<(std::ostream& stream, const set<T, Hash, Pred, Alloc>& v) {
    stream << '{';
    const char* sep = "";
    for (const auto& i : v) {
        stream << std::exchange(sep, ", ");
        print_one(stream, i);
    }
    return stream << '}';
}

} // namespace aoc
