#pragma once

#include "Microsoft/Xna/Framework/Color.hpp"
#include "Microsoft/Xna/Framework/Graphics/BlendState.hpp"
#include "Microsoft/Xna/Framework/Graphics/SpriteEffects.hpp"
#include "Microsoft/Xna/Framework/Graphics/SpriteSortMode.hpp"
#include "Microsoft/Xna/Framework/Graphics/Texture2D.hpp"
#include "Microsoft/Xna/Framework/Rectangle.hpp"
#include "Microsoft/Xna/Framework/Vector2.hpp"

namespace Microsoft::Xna::Framework::Graphics
{
    class GraphicsDevice;

    /**
     * @brief Draws sprites.
     *
     * Every sprite is submitted to SDL immediately and in call order; SDL does
     * the batching. The sort mode and the layer depth are therefore accepted
     * but have no effect.
     */
    class SpriteBatch
    {
    public:
        /**
         * @param graphicsDevice Target device, which has to outlive the batch.
         */
        explicit SpriteBatch(GraphicsDevice& graphicsDevice);

        /**
         * @throws std::logic_error If the previous batch has not been ended.
         */
        void Begin(SpriteSortMode sortMode, const BlendState& blendState);

        /**
         * @throws std::logic_error If Begin() has not been called.
         */
        void End();

        void Draw(const Texture2D& texture, const Rectangle& destinationRectangle,
                  const Rectangle& sourceRectangle, const Color& color);

        /**
         * @param rotation Clockwise rotation around @p origin, in radians.
         * @param origin   Origin in source pixels; it is placed at the top left
         *                 corner of @p destinationRectangle.
         * @throws std::logic_error If called outside Begin() and End().
         */
        void Draw(const Texture2D& texture, const Rectangle& destinationRectangle,
                  const Rectangle& sourceRectangle, const Color& color, float rotation,
                  const Vector2& origin, SpriteEffects effects, float layerDepth);

    private:
        GraphicsDevice* graphicsDevice_;
        bool begun_ = false;
    };
}
