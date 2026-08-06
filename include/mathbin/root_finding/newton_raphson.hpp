#pragma once

#include <concepts>
#include <cmath>
#include <algorithm>
#include <limits>

namespace mathbin::root_finding
{

enum class MethodStatus
{
    CONVERGED = 0,
    OUT_OF_ITERATIONS = 1,
    STAGNATED = 2,
};

struct MethodOutput
{
    double result;
    MethodStatus status;
    int iterations;
};


// future work: capture iteration history
template<typename F, typename DF>
requires std::regular_invocable<F, double> &&
         std::regular_invocable<DF, double>
[[nodiscard]] MethodOutput newton_raphson(F&& function, DF&& derivative,
        double x0, double tol_f = 1e-8, double tol_x = 1e-10, int max_iter = 100)
{
    using enum MethodStatus;
    constexpr double eps = std::numeric_limits<double>::epsilon(); //machine epsilon

    double x = x0;
    int i;
    for(i = 0; i < max_iter; ++i)
    {
        double fx = function(x);
        double dfx = derivative(x);
        
        // derivative floor wrt machine eps and x
        if(std::abs(dfx) < eps * std::max(std::abs(x),1.0))
            return MethodOutput {
                .result = x,
                .status = STAGNATED,
                .iterations = i
            };
        double dx = fx / dfx;
        double new_x = x - dx;
        
        // mixed absolute/relative in f(x) and step size
        // 1+std::abs(new_x) behaves like an absolute tolerance near x=0
        //
        // bad steps (Nan/inf) will continue and reach out of its
        if(std::abs(dx) < tol_x * (1 + std::abs(new_x)) && std::abs(fx) < tol_f)
            return MethodOutput {
                .result = x,
                .status = CONVERGED,
                .iterations = i
            };

        x = new_x;
    }
    return MethodOutput {
            .result = x,
            .status = OUT_OF_ITERATIONS,
            .iterations = i
    };
}

}
