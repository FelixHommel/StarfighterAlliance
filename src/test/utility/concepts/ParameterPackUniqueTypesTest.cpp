#include "utility/concepts/ParameterPackUniqueTypes.hpp"
#include <catch2/catch_test_macros.hpp>

namespace sfa::testing
{

TEST_CASE("ParameterPackUniqueTypesTest", "[unit][utility]")
{
    struct Foo
    {};
    struct Bar
    {};
    struct Buzz
    {};

    STATIC_REQUIRE(concepts::UniqueTypes<Foo, Bar, Buzz>);
    STATIC_REQUIRE_FALSE(concepts::UniqueTypes<Foo, Bar, Buzz, Foo>);
    STATIC_REQUIRE_FALSE(concepts::UniqueTypes<const Foo, Foo>);
}

} // namespace sfa::testing

