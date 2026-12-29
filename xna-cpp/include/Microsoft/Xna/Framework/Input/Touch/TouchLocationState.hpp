#pragma once

namespace Microsoft::Xna::Framework::Input::Touch
{
    /**
     * @brief Phase of a touch.
     */
    enum class TouchLocationState
    {
        Invalid,
        Moved,
        Pressed,
        Released
    };
}
