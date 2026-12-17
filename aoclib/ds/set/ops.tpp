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

template <typename T, typename Hash, typename Pred, typename Alloc>
template <typename Iterable>
    requires RangeOf<Iterable, T>
set<T, Hash, Pred, Alloc>& set<T, Hash, Pred, Alloc>::operator+=(const Iterable& iter) {
    return add_all(iter);
}

template <typename T, typename Hash, typename Pred, typename Alloc>
template <typename Iterable>
    requires RangeOf<Iterable, T>
set<T, Hash, Pred, Alloc> set<T, Hash, Pred, Alloc>::operator+(const Iterable& iter) const {
    set cpy = *this;
    cpy.add_all(iter);
    return cpy;
}

template <typename T, typename Hash, typename Pred, typename Alloc>
template <typename Iterable>
    requires RangeOf<Iterable, T>
set<T, Hash, Pred, Alloc>& set<T, Hash, Pred, Alloc>::operator-=(const Iterable& iter) {
    for (const auto& e : iter) this->erase(T(e));
    return *this;
}

template <typename T, typename Hash, typename Pred, typename Alloc>
template <typename Iterable>
    requires RangeOf<Iterable, T>
set<T, Hash, Pred, Alloc> set<T, Hash, Pred, Alloc>::operator-(const Iterable& iter) const {
    set cpy = *this;
    cpy -= iter;
    return cpy;
}

template <typename T, typename Hash, typename Pred, typename Alloc>
set<T, Hash, Pred, Alloc>& set<T, Hash, Pred, Alloc>::operator/=(const set& other) {
    std::erase_if(*this, [&other](const T& e) -> bool { return !other.contains(e); });
    return *this;
}

template <typename T, typename Hash, typename Pred, typename Alloc>
set<T, Hash, Pred, Alloc> set<T, Hash, Pred, Alloc>::operator/(const set& other) const {
    return intersection(other);
}

template <typename T, typename Hash, typename Pred, typename Alloc>
template <typename Iterable>
    requires RangeOf<Iterable, T>
set<T, Hash, Pred, Alloc>& set<T, Hash, Pred, Alloc>::operator|=(const Iterable& iter) {
    return *this += iter;
}

template <typename T, typename Hash, typename Pred, typename Alloc>
template <typename Iterable>
    requires RangeOf<Iterable, T>
set<T, Hash, Pred, Alloc> set<T, Hash, Pred, Alloc>::operator|(const Iterable& iter) const {
    return *this + iter;
}

template <typename T, typename Hash, typename Pred, typename Alloc>
set<T, Hash, Pred, Alloc>& set<T, Hash, Pred, Alloc>::operator&=(const set& other) {
    return *this /= other;
}

template <typename T, typename Hash, typename Pred, typename Alloc>
set<T, Hash, Pred, Alloc> set<T, Hash, Pred, Alloc>::operator&(const set& other) const {
    return *this / other;
}

template <typename T, typename Hash, typename Pred, typename Alloc>
set<T, Hash, Pred, Alloc>& set<T, Hash, Pred, Alloc>::operator^=(const set& other) {
    if (this == &other) {
        this->clear();
        return *this;
    }
    for (const T& e : other) {
        if (!this->erase(e)) this->insert(e);
    }
    return *this;
}

template <typename T, typename Hash, typename Pred, typename Alloc>
set<T, Hash, Pred, Alloc> set<T, Hash, Pred, Alloc>::operator^(const set& other) const {
    set cpy = *this;
    cpy ^= other;
    return cpy;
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
