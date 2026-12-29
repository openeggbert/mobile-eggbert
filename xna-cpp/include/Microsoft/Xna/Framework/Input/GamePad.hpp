#pragma once

#include "Microsoft/Xna/Framework/Input/ButtonState.hpp"
#include "Microsoft/Xna/Framework/PlayerIndex.hpp"

namespace Microsoft::Xna::Framework::Input
{
    /**
     * @brief Buttons of a game controller; the game reads only Back.
     */
    class GamePadButtons
    {
    public:
        constexpr GamePadButtons() = default;
        constexpr explicit GamePadButtons(ButtonState back) : back_(back) {}

        [[nodiscard]] constexpr ButtonState getBackProperty() const { return back_; }

    private:
        ButtonState back_ = ButtonState::Released;
    };

    /**
     * @brief Snapshot of a game controller.
     */
    class GamePadState
    {
    public:
        constexpr GamePadState() = default;
        constexpr explicit GamePadState(const GamePadButtons& buttons) : buttons_(buttons) {}

        [[nodiscard]] constexpr const GamePadButtons& getButtonsProperty() const { return buttons_; }

    private:
        GamePadButtons buttons_;
    };

    /**
     * @brief Provides access to game controllers.
     */
    class GamePad
    {
    public:
        GamePad() = delete;

        /**
         * @brief Gets the state of a controller; everything is released if it is not connected.
         */
        [[nodiscard]] static GamePadState GetState(PlayerIndex playerIndex);
    };
}
