#pragma once

#include "Microsoft/Xna/Framework/Input/ButtonState.hpp"

namespace Microsoft::Xna::Framework::Input
{
    /**
     * @brief Snapshot of the mouse; the position is in back buffer pixels.
     */
    class MouseState
    {
    public:
        constexpr MouseState() = default;
        constexpr MouseState(int x, int y, ButtonState leftButton) : x_(x), y_(y), leftButton_(leftButton) {}

        [[nodiscard]] constexpr int getXProperty() const { return x_; }
        [[nodiscard]] constexpr int getYProperty() const { return y_; }
        [[nodiscard]] constexpr ButtonState getLeftButtonProperty() const { return leftButton_; }

    private:
        int x_ = 0;
        int y_ = 0;
        ButtonState leftButton_ = ButtonState::Released;
    };
}
