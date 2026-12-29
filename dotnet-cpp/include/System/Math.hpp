#pragma once

#include <algorithm>
#include <cmath>

#include "SharpRuntime/SharpRuntimeHelper.hpp"

namespace System
{
    /**
     * @brief Subset of the .NET System.Math class.
     */
    class Math
    {
    public:
        Math() = delete;

        static constexpr double PI = 3.14159265358979323846;

        [[nodiscard]] static double Sin(double value) { return std::sin(value); }
        [[nodiscard]] static double Cos(double value) { return std::cos(value); }

        [[nodiscard]] static SharpRuntime::intcs Min(SharpRuntime::intcs a, SharpRuntime::intcs b) { return std::min(a, b); }
        [[nodiscard]] static double Min(double a, double b) { return std::min(a, b); }

        [[nodiscard]] static SharpRuntime::intcs Max(SharpRuntime::intcs a, SharpRuntime::intcs b) { return std::max(a, b); }
        [[nodiscard]] static double Max(double a, double b) { return std::max(a, b); }
    };
}
