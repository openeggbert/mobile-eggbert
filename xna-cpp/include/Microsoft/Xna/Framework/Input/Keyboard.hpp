#pragma once

#include "Microsoft/Xna/Framework/Input/KeyboardState.hpp"

namespace Microsoft::Xna::Framework::Input
{
    /**
     * @brief Provides access to the keyboard.
     */
    class Keyboard
    {
    public:
        Keyboard() = delete;

        [[nodiscard]] static KeyboardState GetState();
    };
}
