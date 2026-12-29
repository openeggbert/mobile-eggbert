#pragma once

#include "SharpRuntime/SharpRuntimeHelper.hpp"

namespace Microsoft::Xna::Framework
{
    /**
     * @brief Defines a rectangle with integer coordinates.
     */
    struct Rectangle
    {
        SharpRuntime::intcs X = 0;
        SharpRuntime::intcs Y = 0;
        SharpRuntime::intcs Width = 0;
        SharpRuntime::intcs Height = 0;

        constexpr Rectangle() = default;

        constexpr Rectangle(SharpRuntime::intcs x, SharpRuntime::intcs y,
                            SharpRuntime::intcs width, SharpRuntime::intcs height)
            : X(x), Y(y), Width(width), Height(height)
        {
        }

        [[nodiscard]] constexpr SharpRuntime::intcs getLeftProperty() const { return X; }
        [[nodiscard]] constexpr SharpRuntime::intcs getRightProperty() const { return X + Width; }
        [[nodiscard]] constexpr SharpRuntime::intcs getTopProperty() const { return Y; }
        [[nodiscard]] constexpr SharpRuntime::intcs getBottomProperty() const { return Y + Height; }

        constexpr bool operator==(const Rectangle&) const = default;
    };
}
