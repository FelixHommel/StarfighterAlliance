#include "core/ServiceView.hpp"
#include "testUtility/RandomNumberGenerator.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

namespace
{

constexpr auto TEST_SERVICE_1_VALUE{ 42 };
constexpr auto TEST_SERVICE_2_VALUE{ 42.f };

struct TestService1
{
    int value{ TEST_SERVICE_1_VALUE };
};

struct TestService2
{
    float value{ TEST_SERVICE_2_VALUE };
};

} // namespace

namespace sfa::testing
{

TEST_CASE("ServiceViewTest", "[unit][core]")
{
    using Catch::Matchers::WithinRel;

    ::TestService1 testService1;
    ::TestService2 testService2;

    SECTION("A single service can be retrieved and modified")
    {
        ServiceView<::TestService1> services{ testService1 };

        CHECK(&services.get<::TestService1>() == &testService1);
        CHECK(services.get<::TestService1>().value == ::TEST_SERVICE_1_VALUE);

        services.get<::TestService1>().value += 1;

        CHECK(services.get<::TestService1>().value == ::TEST_SERVICE_1_VALUE + 1);
    }

    SECTION("A single const service can be retrieved")
    {
        ServiceView<const ::TestService1> services{ testService1 };

        CHECK(&services.get<::TestService1>() == &testService1);
        CHECK(services.get<::TestService1>().value == ::TEST_SERVICE_1_VALUE);
    }

    SECTION("Multiple services can be retrieved and modified")
    {
        const auto intModifier{ generateRandomValue<int>(-100, 100) };
        const auto floatModifier{ generateRandomValue<float>(-100.f, 100.f) };

        ServiceView<::TestService1, ::TestService2> services{ testService1, testService2 };

        CHECK(&services.get<::TestService1>() == &testService1);
        CHECK(&services.get<::TestService2>() == &testService2);
        CHECK(services.get<::TestService1>().value == ::TEST_SERVICE_1_VALUE);
        CHECK_THAT(services.get<::TestService2>().value, WithinRel(::TEST_SERVICE_2_VALUE));

        services.get<::TestService1>().value += intModifier;
        services.get<::TestService2>().value += floatModifier;

        CHECK(services.get<::TestService1>().value == ::TEST_SERVICE_1_VALUE + intModifier);
        CHECK_THAT(services.get<::TestService2>().value, WithinRel(::TEST_SERVICE_2_VALUE + floatModifier));
    }

    SECTION("Multiple const services can be retrieved")
    {
        ServiceView<::TestService1, ::TestService2> services{ testService1, testService2 };

        CHECK(&services.get<::TestService1>() == &testService1);
        CHECK(&services.get<::TestService2>() == &testService2);
        CHECK(services.get<::TestService1>().value == ::TEST_SERVICE_1_VALUE);
        CHECK_THAT(services.get<::TestService2>().value, WithinRel(::TEST_SERVICE_2_VALUE));
    }

    SECTION("Multiple mixed const services can be retrieved and non const services can be modified")
    {
        const auto intModifier{ generateRandomValue<int>(-100, 100) };

        ServiceView<::TestService1, ::TestService2> services{ testService1, testService2 };

        CHECK(&services.get<::TestService1>() == &testService1);
        CHECK(&services.get<::TestService2>() == &testService2);
        CHECK(services.get<::TestService1>().value == ::TEST_SERVICE_1_VALUE);
        CHECK_THAT(services.get<::TestService2>().value, WithinRel(::TEST_SERVICE_2_VALUE));

        services.get<::TestService1>().value += intModifier;

        CHECK(services.get<::TestService1>().value == ::TEST_SERVICE_1_VALUE + intModifier);
    }

    SECTION("Multiple mixed const services can be retrieved and non const services can be modified")
    {
        const auto floatModifier{ generateRandomValue<float>(-100.f, 100.f) };

        ServiceView<::TestService1, ::TestService2> services{ testService1, testService2 };

        CHECK(&services.get<::TestService1>() == &testService1);
        CHECK(&services.get<::TestService2>() == &testService2);
        CHECK(services.get<::TestService1>().value == ::TEST_SERVICE_1_VALUE);
        CHECK_THAT(services.get<::TestService2>().value, WithinRel(::TEST_SERVICE_2_VALUE));

        services.get<::TestService2>().value += floatModifier;

        CHECK_THAT(services.get<::TestService2>().value, WithinRel(::TEST_SERVICE_2_VALUE + floatModifier));
    }

    SECTION("Copying a view results in both views referencing the same objects")
    {
        ServiceView<::TestService1, ::TestService2> original{ testService1, testService2 };
        ServiceView<::TestService1, ::TestService2> copy{ original };

        CHECK(&original.get<::TestService1>() == &copy.get<::TestService1>());
        CHECK(&original.get<::TestService2>() == &copy.get<::TestService2>());
    }

    SECTION("Narrowing a view makes the same services from the wider view available in the narrow view")
    {
        ServiceView<::TestService1, ::TestService2> wide{ testService1, testService2 };
        ServiceView<::TestService1> narrow{ wide };

        CHECK(&wide.get<::TestService1>() == &narrow.get<::TestService1>());

        CHECK(wide.get<::TestService1>().value == narrow.get<::TestService1>().value);
    }

    SECTION("Narrow a view and change the order of the type arguments")
    {
        struct TestService3
        {
        } testService3;

        ServiceView<::TestService1, TestService3, ::TestService2> wide{ testService1, testService3, testService2 };
        ServiceView<::TestService2, ::TestService1> narrow{ wide };

        CHECK(&wide.get<::TestService1>() == &narrow.get<::TestService1>());
        CHECK(&wide.get<::TestService2>() == &narrow.get<::TestService2>());

        CHECK(wide.get<::TestService1>().value == narrow.get<::TestService1>().value);
        CHECK(wide.get<::TestService2>().value == narrow.get<::TestService2>().value);
    }
}

} // namespace sfa::testing

