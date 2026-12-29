#pragma once

#include <cstdint>
#include <limits>

/**
 * @file SharpRuntimeHelper.hpp
 * @brief Aliases for the C# primitive types.
 *
 * C# integral types have fixed widths on every platform, C++ ones do not, so
 * ported code uses these aliases wherever the width matters.
 */
namespace SharpRuntime
{
    using sbytecs = std::int8_t;    ///< C# @c sbyte  (System.SByte)
    using bytecs = std::uint8_t;    ///< C# @c byte   (System.Byte)
    using ubytecs = bytecs;         ///< Explicitly unsigned spelling of C# @c byte.
    using shortcs = std::int16_t;   ///< C# @c short  (System.Int16)
    using ushortcs = std::uint16_t; ///< C# @c ushort (System.UInt16)
    using intcs = std::int32_t;     ///< C# @c int    (System.Int32)
    using uintcs = std::uint32_t;   ///< C# @c uint   (System.UInt32)
    using longcs = std::int64_t;    ///< C# @c long   (System.Int64)
    using ulongcs = std::uint64_t;  ///< C# @c ulong  (System.UInt64)
    using charcs = char16_t;        ///< C# @c char   (System.Char)

    inline constexpr intcs INTCS_MAX = std::numeric_limits<intcs>::max();
    inline constexpr longcs LONGCS_MAX = std::numeric_limits<longcs>::max();
    inline constexpr longcs LONGCS_MIN = std::numeric_limits<longcs>::min();
}
