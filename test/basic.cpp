#include <morsel/morsel.hpp>

#include <catch2/catch_test_macros.hpp>

#include <charconv>
#include <string_view>

struct string_to_integer_parser {
  static constexpr morsel::result<int, std::string_view::const_iterator, std::string_view::const_iterator, std::errc> operator()(std::string_view sv)
  {
    int res;
    char const* const first = std::to_address(sv.begin());
    char const* const last = std::to_address(sv.end());
    auto [ptr, ec] = std::from_chars(first, last, res);
    if (ec != std::errc{}) {
      return std::unexpected{morsel::err<std::errc>{morsel::tag::error, ec}};
    }
  }
};

TEST_CASE("basic")
{
  SUCCEED("dummy");
  SUCCEED("dummy");
}
