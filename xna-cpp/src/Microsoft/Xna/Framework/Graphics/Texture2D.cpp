#include "Microsoft/Xna/Framework/Graphics/Texture2D.hpp"

#include "CNA/Internal/SdlRenderer.hpp"
#include "Microsoft/Xna/Framework/Graphics/GraphicsDevice.hpp"

namespace Microsoft::Xna::Framework::Graphics
{
    Texture2D::Texture2D(GraphicsDevice& graphicsDevice, const std::string& path)
        : texture_(graphicsDevice.renderer_->LoadTexture(path))
    {
    }

    Rectangle Texture2D::getBoundsProperty() const
    {
        if (!texture_)
        {
            return {};
        }

        const SDL_Texture* texture = texture_->Get();
        return {0, 0, texture->w, texture->h};
    }
}
