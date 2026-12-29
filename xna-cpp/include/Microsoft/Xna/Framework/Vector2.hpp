#pragma once

namespace Microsoft::Xna::Framework
{
    /**
     * @brief Defines a vector with two components.
     */
    struct Vector2
    {
        float X = 0.0f;
        float Y = 0.0f;

        constexpr Vector2() = default;
        constexpr Vector2(float x, float y) : X(x), Y(y) {}

        constexpr bool operator==(const Vector2&) const = default;
    };
}
