#include "System/TimeSpan.hpp"

#include <cmath>

#include "System/ArgumentOutOfRangeException.hpp"

namespace System
{
    namespace
    {
        TimeSpan Interval(const double value, const SharpRuntime::longcs scale)
        {
            const double ticks = value * static_cast<double>(scale);

            // 2^63 is exactly representable as a double, LONGCS_MAX is not.
            constexpr double limit = 9223372036854775808.0;
            if (std::isnan(ticks) || ticks >= limit || ticks < -limit)
            {
                throw ArgumentOutOfRangeException("TimeSpan overflowed because the duration is too long.");
            }
            return TimeSpan(static_cast<SharpRuntime::longcs>(ticks));
        }
    }

    TimeSpan TimeSpan::FromMilliseconds(const double value)
    {
        return Interval(value, TicksPerMillisecond);
    }

    TimeSpan TimeSpan::FromSeconds(const double value)
    {
        return Interval(value, TicksPerSecond);
    }
}
