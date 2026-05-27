#ifndef MORSEL_CORE_ERROR_HPP
#define MORSEL_CORE_ERROR_HPP

#include <expected>
#include <ranges>
#include <variant>

#include <cstddef>

namespace morsel {

inline constexpr std::size_t unknown_size = static_cast<std::size_t>(-1);

namespace tag {

struct incomplete_t {
  explicit incomplete_t() noexcept = default;
};
inline constexpr incomplete_t incomplete{};

struct error_t {
  explicit error_t() noexcept = default;
};
inline constexpr error_t error{};

struct failure_t {
  explicit failure_t() noexcept = default;
};
inline constexpr failure_t failure{};

}  // namespace tag

enum class err_kind {
  incomplete = 0,
  error = 1,
  failure = 2,
};

// "failure" is NOT recoverable
// "error" IS recoverble
template<class Failure, class Error = Failure>
class err {
public:
  constexpr err(tag::incomplete_t, std::size_t needed) noexcept : storage_(std::in_place_index<0>, needed) {}

  template<class... Args>
  constexpr err(tag::error_t, Args&&... args) noexcept(std::is_nothrow_constructible_v<Error, Args...>)
      : storage_(std::in_place_index<1>, std::forward<Args>(args)...)
  {
  }

  template<class... Args>
  constexpr err(tag::failure_t, Args&&... args) noexcept(std::is_nothrow_constructible_v<Failure, Args...>)
      : storage_(std::in_place_index<2>, std::forward<Args>(args)...)
  {
  }

  constexpr err_kind kind() const noexcept { return err_kind{storage_.index()}; }

  constexpr std::size_t incomplete() const { return std::get<0>(storage_); }

  template<class Self>
  constexpr decltype(auto) error(this Self&& self)
  {
    return std::get<1>(std::forward<Self>(self).storage_);
  }

  template<class Self>
  constexpr decltype(auto) failure(this Self&& self)
  {
    return std::get<2>(std::forward<Self>(self).storage_);
  }

private:
  std::variant<std::size_t, Error, Failure> storage_;
};

enum class error_kind {
  unknown,
};

template<std::forward_iterator I, std::sentinel_for<I> S = I>
struct error {
  std::ranges::subrange<I, S> input;
  error_kind code;
};

template<class T, std::forward_iterator I, std::sentinel_for<I> S = I>
struct value_rest_pair {
  T value;
  std::ranges::subrange<I, S> rest;
};

template<class T, std::forward_iterator I, std::sentinel_for<I> S = I, class Failure = error<I, S>, class Error = Failure>
using result = std::expected<value_rest_pair<T, I, S>, err<Failure, Error>>;

template<class T>
struct is_result : std::false_type {};

template<class T, std::forward_iterator I, std::sentinel_for<I> S, class E>
struct is_result<std::expected<value_rest_pair<T, I, S>, E>> : std::true_type {};

template<class T>
inline constexpr bool is_result_v = is_result<T>::value;

}  // namespace morsel

#endif  // MORSEL_CORE_ERROR_HPP
