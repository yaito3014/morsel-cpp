#ifndef MORSEL_CORE_CONCEPTS_HPP
#define MORSEL_CORE_CONCEPTS_HPP

#include <morsel/core/error.hpp>

namespace morsel {

namespace detail {

template<class T>
concept is_result_c = is_result_v<T>;

}  // namespace detail

template<class T, class R>
concept parser_for = std::ranges::forward_range<R> && requires(T&& x, R&& r) {
  { std::forward<T>(x)(std::forward<R>(r)) } -> detail::is_result_c;
};

}  // namespace morsel

#endif  // MORSEL_CORE_CONCEPTS_HPP
