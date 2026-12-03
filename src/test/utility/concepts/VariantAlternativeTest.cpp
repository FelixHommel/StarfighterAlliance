#include "utility/concepts/VariantAlternative.hpp"
#include <catch2/catch_test_macros.hpp>
#include <variant>

namespace sfa::testing
{

TEST_CASE("VariantAlternativeTest", "[unit][utility]")
{
    struct Foo
    {};
    struct Bar
    {};
    struct Buzz
    {};

    using VariantType = std::variant<Foo, Bar>;

    STATIC_REQUIRE(concepts::VariantAlternative<Bar, VariantType>);
    STATIC_REQUIRE_FALSE(concepts::VariantAlternative<Buzz, VariantType>);
}

} // namespace sfa::testing

