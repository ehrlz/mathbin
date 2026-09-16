#include <cmath>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <mathbin/root_finding/root_finding.hpp>

using namespace mathbin::root_finding;

TEST_CASE("converges +sqrt(2)", "[newton]") {
    using enum MethodStatus;

    auto output = newton_raphson(
        [](double x) { return x*x - 2.0; },
        [](double x) { return 2.0*x; },
        1.0
    );
    REQUIRE(output.status == CONVERGED);
    REQUIRE(output.result == Catch::Approx(1.41421356).epsilon(1e-8));
}

TEST_CASE("converges -sqrt(2)", "[newton]") {
    using enum MethodStatus;

    auto output = newton_raphson(
        [](double x) { return x*x - 2.0; },
        [](double x) { return 2.0*x; },
        -1.0
    );
    REQUIRE(output.status == CONVERGED);
    REQUIRE(output.result == Catch::Approx(-1.41421356).epsilon(1e-8));
}

TEST_CASE("far from convergence", "[newton]") {
    using enum MethodStatus;

    auto too_few = newton_raphson(
        [](double x) { return x*x - 2.0; },
        [](double x) { return 2.0*x; },
        1e150
    );
    REQUIRE(too_few.status == OUT_OF_ITERATIONS);

    auto enough = newton_raphson(
        [](double x) { return x*x - 2.0; },
        [](double x) { return 2.0*x; },
        1e150, 1e-8, 1e-10, 600
    );
    REQUIRE(enough.status == CONVERGED);
    REQUIRE(enough.result == Catch::Approx(1.41421356).epsilon(1e-8));
}

TEST_CASE("stagnates", "[newton]") {
    using enum MethodStatus;

    auto output = newton_raphson(
            [](double x) { return x/std::sqrt(x*x + 1);},
            [](double x) { return 1/std::pow(x*x+1, 1.5);},
            5.0
    );
    REQUIRE(output.status == STAGNATED);
}

TEST_CASE("out of iterations", "[newton]") {
    using enum MethodStatus;

    auto output = newton_raphson(
            [](double x) { return std::pow(x, 20) - 1;},
            [](double x) { return 20*std::pow(x, 19);},
            0.5
    );
    REQUIRE(output.status == OUT_OF_ITERATIONS);
}

