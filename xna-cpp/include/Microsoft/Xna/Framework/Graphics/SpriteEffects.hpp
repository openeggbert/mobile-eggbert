#pragma once

namespace Microsoft::Xna::Framework::Graphics
{
    /**
     * @brief Mirroring applied to a sprite; the values can be combined as flags.
     */
    enum class SpriteEffects
    {
        None = 0,
        FlipHorizontally = 1,
        FlipVertically = 2
    };
}
