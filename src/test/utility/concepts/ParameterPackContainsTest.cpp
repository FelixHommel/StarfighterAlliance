#include "utility/concepts/ParameterPackContains.hpp"

#include <catch2/catch_test_macros.hpp>

namespace sfa::testing
{

TEST_CASE("ParameterPackContainsTest", "[unit][utility]")
{
    struct Foo
    {};
    struct Bar
    {};
    struct Buzz
    {};

    STATIC_REQUIRE(concepts::PackContains<Foo, Bar, Buzz, Foo>);
    STATIC_REQUIRE_FALSE(concepts::PackContains<Foo, Bar, Buzz>);
}

} // namespace sfa::testing

