#pragma once

#include "Microsoft/Xna/Framework/Input/Touch/TouchCollection.hpp"

namespace Microsoft::Xna::Framework::Input::Touch
{
    /**
     * @brief Describes the touch panel.
     */
    class TouchPanelCapabilities
    {
    public:
        constexpr explicit TouchPanelCapabilities(bool isConnected) : isConnected_(isConnected) {}

        [[nodiscard]] constexpr bool getIsConnectedProperty() const { return isConnected_; }

    private:
        bool isConnected_;
    };

    /**
     * @brief Provides access to the touch panel.
     */
    class TouchPanel
    {
    public:
        TouchPanel() = delete;

        [[nodiscard]] static TouchPanelCapabilities GetCapabilities();

        /**
         * @brief Gets the current touches.
         *
         * A new touch is reported as Pressed once and as Moved afterwards; a
         * lifted one is reported as Released once and then disappears.
         */
        [[nodiscard]] static TouchCollection GetState();
    };
}
