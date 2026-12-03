#include "set.h"

namespace aoc {

template <typename T, typename Hash, typename Pred, typename Alloc>
set<T, Hash, Pred, Alloc> set<T, Hash, Pred, Alloc>::intersection(const set<T, Hash, Pred, Alloc>& other) const {
    set<T, Hash, Pred, Alloc> result;
    for (const T& e : *this) {
        if (other.contains(e)) {
            result.insert(e);
        }
    }
    return result;
}

template <typename T, typename Hash, typename Pred, typename Alloc>
set<T, Hash, Pred, Alloc> set<T, Hash, Pred, Alloc>::set_union(const set<T, Hash, Pred, Alloc>& other) const {
    set<T, Hash, Pred, Alloc> result = *this;
    result.insert(other.begin(), other.end());
    return result;
}

template <typename T, typename Hash, typename Pred, typename Alloc>
set<T, Hash, Pred, Alloc>::operator vec<T>() const {
    return vec<T>(this->begin(), this->end());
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
