#pragma once

namespace Microsoft::Xna::Framework::Graphics
{
    /**
     * @brief Defines the order in which the sprites of a batch are drawn.
     */
    enum class SpriteSortMode
    {
        Deferred,
        Immediate,
        Texture,
        BackToFront,
        FrontToBack
    };
}
