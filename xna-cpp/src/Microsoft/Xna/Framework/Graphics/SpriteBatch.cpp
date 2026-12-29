#include "Microsoft/Xna/Framework/Graphics/SpriteBatch.hpp"

#include <stdexcept>

#include "CNA/Internal/SdlRenderer.hpp"
#include "Microsoft/Xna/Framework/Graphics/GraphicsDevice.hpp"

namespace Microsoft::Xna::Framework::Graphics
{
    SpriteBatch::SpriteBatch(GraphicsDevice& graphicsDevice) : graphicsDevice_(&graphicsDevice)
    {
    }

    void SpriteBatch::Begin(SpriteSortMode, const BlendState&)
    {
        if (begun_)
        {
            throw std::logic_error("SpriteBatch::Begin cannot be called again until End has been called.");
        }
        begun_ = true;
    }

    void SpriteBatch::End()
    {
        if (!begun_)
        {
            throw std::logic_error("SpriteBatch::Begin must be called before End.");
        }
        begun_ = false;
    }

    void SpriteBatch::Draw(const Texture2D& texture, const Rectangle& destinationRectangle,
                           const Rectangle& sourceRectangle, const Color& color)
    {
        Draw(texture, destinationRectangle, sourceRectangle, color, 0.0f, {}, SpriteEffects::None, 0.0f);
    }

    void SpriteBatch::Draw(const Texture2D& texture, const Rectangle& destinationRectangle,
                           const Rectangle& sourceRectangle, const Color& color, const float rotation,
                           const Vector2& origin, const SpriteEffects effects, float)
    {
        if (!begun_)
        {
            throw std::logic_error("SpriteBatch::Begin must be called before Draw.");
        }
        if (!texture.texture_)
        {
            throw std::invalid_argument("SpriteBatch::Draw requires a loaded texture.");
        }
        graphicsDevice_->renderer_->Draw(*texture.texture_, destinationRectangle, sourceRectangle, color, rotation,
                                         origin, effects);
    }
}
