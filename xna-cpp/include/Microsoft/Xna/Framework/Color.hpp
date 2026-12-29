#pragma once

#include <algorithm>

#include "SharpRuntime/SharpRuntimeHelper.hpp"

namespace Microsoft::Xna::Framework
{
    /**
     * @brief Represents a four-component color with 8 bits per component.
     */
    struct Color
    {
    public:
        static const Color White;
        static const Color CornflowerBlue;

        constexpr Color() = default;

        /**
         * @brief Initializes a color; the components are clamped to 0-255.
         */
        constexpr Color(SharpRuntime::intcs r, SharpRuntime::intcs g, SharpRuntime::intcs b, SharpRuntime::intcs a = 255)
            : r_(ToByte(r)), g_(ToByte(g)), b_(ToByte(b)), a_(ToByte(a))
        {
        }

        /**
         * @brief Converts a non-premultiplied color to a color with premultiplied alpha.
         */
        [[nodiscard]] static constexpr Color FromNonPremultiplied(
            SharpRuntime::intcs r, SharpRuntime::intcs g, SharpRuntime::intcs b, SharpRuntime::intcs a)
        {
            return {r * a / 255, g * a / 255, b * a / 255, a};
        }

        [[nodiscard]] constexpr SharpRuntime::bytecs getRProperty() const { return r_; }
        [[nodiscard]] constexpr SharpRuntime::bytecs getGProperty() const { return g_; }
        [[nodiscard]] constexpr SharpRuntime::bytecs getBProperty() const { return b_; }
        [[nodiscard]] constexpr SharpRuntime::bytecs getAProperty() const { return a_; }

        constexpr bool operator==(const Color&) const = default;

    private:
        static constexpr SharpRuntime::bytecs ToByte(SharpRuntime::intcs value)
        {
            return static_cast<SharpRuntime::bytecs>(std::clamp(value, 0, 255));
        }

        SharpRuntime::bytecs r_ = 0;
        SharpRuntime::bytecs g_ = 0;
        SharpRuntime::bytecs b_ = 0;
        SharpRuntime::bytecs a_ = 0;
    };

    inline constexpr Color Color::White{255, 255, 255};
    inline constexpr Color Color::CornflowerBlue{100, 149, 237};
}
