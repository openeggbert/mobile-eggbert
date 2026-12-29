#pragma once

#include "SharpRuntime/SharpRuntimeHelper.hpp"

namespace Microsoft::Xna::Framework::Graphics
{
    /**
     * @brief Dimensions of the render target, in back buffer pixels.
     */
    class Viewport
    {
    public:
        constexpr Viewport() = default;
        constexpr Viewport(SharpRuntime::intcs width, SharpRuntime::intcs height) : width_(width), height_(height) {}

        [[nodiscard]] constexpr SharpRuntime::intcs getWidthProperty() const { return width_; }
        [[nodiscard]] constexpr SharpRuntime::intcs getHeightProperty() const { return height_; }

    private:
        SharpRuntime::intcs width_ = 0;
        SharpRuntime::intcs height_ = 0;
    };
}
