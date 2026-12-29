#pragma once

#include "Microsoft/Xna/Framework/Input/MouseCursor.hpp"
#include "Microsoft/Xna/Framework/Input/MouseState.hpp"

namespace Microsoft::Xna::Framework::Input
{
    /**
     * @brief Provides access to the mouse.
     */
    class Mouse
    {
    public:
        Mouse() = delete;

        [[nodiscard]] static MouseState GetState();

        /**
         * @brief Sets the cursor image.
         */
        static void SetCursor(const MouseCursor& cursor);
    };
}
