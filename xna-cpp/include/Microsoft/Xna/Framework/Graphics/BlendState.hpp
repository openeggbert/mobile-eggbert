#pragma once

namespace Microsoft::Xna::Framework::Graphics
{
    /**
     * @brief Selects how sprites are blended with the back buffer.
     */
    class BlendState
    {
    public:
        /**
         * @brief Source-over blending for colors with premultiplied alpha.
         */
        static const BlendState AlphaBlend;
    };

    inline constexpr BlendState BlendState::AlphaBlend{};
}
