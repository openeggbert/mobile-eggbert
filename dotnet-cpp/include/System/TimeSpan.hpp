#pragma once

#include <compare>

#include "SharpRuntime/SharpRuntimeHelper.hpp"

namespace System
{
    /**
     * @brief Represents a time interval, stored as a count of 100 ns ticks.
     */
    struct TimeSpan
    {
    public:
        static constexpr SharpRuntime::longcs TicksPerMillisecond = 10'000;
        static constexpr SharpRuntime::longcs TicksPerSecond = TicksPerMillisecond * 1000;

        static const TimeSpan Zero;

        constexpr TimeSpan() = default;
        constexpr explicit TimeSpan(SharpRuntime::longcs ticks) : ticks_(ticks) {}

        /**
         * @throws ArgumentOutOfRangeException If @p value is NaN or too large for a TimeSpan.
         */
        [[nodiscard]] static TimeSpan FromMilliseconds(double value);

        /**
         * @throws ArgumentOutOfRangeException If @p value is NaN or too large for a TimeSpan.
         */
        [[nodiscard]] static TimeSpan FromSeconds(double value);

        [[nodiscard]] static constexpr TimeSpan FromTicks(SharpRuntime::longcs value) { return TimeSpan(value); }

        [[nodiscard]] constexpr SharpRuntime::longcs getTicksProperty() const { return ticks_; }

        [[nodiscard]] constexpr double getTotalMillisecondsProperty() const
        {
            return static_cast<double>(ticks_) / static_cast<double>(TicksPerMillisecond);
        }

        [[nodiscard]] constexpr double getTotalSecondsProperty() const
        {
            return static_cast<double>(ticks_) / static_cast<double>(TicksPerSecond);
        }

        constexpr TimeSpan operator+(const TimeSpan& other) const { return TimeSpan(ticks_ + other.ticks_); }
        constexpr TimeSpan operator-(const TimeSpan& other) const { return TimeSpan(ticks_ - other.ticks_); }
        constexpr auto operator<=>(const TimeSpan&) const = default;

    private:
        SharpRuntime::longcs ticks_ = 0;
    };

    inline constexpr TimeSpan TimeSpan::Zero{};
}
