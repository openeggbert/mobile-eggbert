#pragma once

namespace Microsoft::Xna::Framework
{
    /**
     * @brief Defines a vector with three components.
     */
    struct Vector3
    {
        float X = 0.0f;
        float Y = 0.0f;
        float Z = 0.0f;

        constexpr Vector3() = default;
        constexpr Vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}

        constexpr bool operator==(const Vector3&) const = default;
    };
}
