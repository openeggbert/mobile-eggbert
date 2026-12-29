#pragma once

#include <memory>
#include <string>

#include "Microsoft/Xna/Framework/Rectangle.hpp"

namespace CNA::Internal
{
    class SdlTexture;
}

namespace Microsoft::Xna::Framework::Graphics
{
    class GraphicsDevice;

    /**
     * @brief Two-dimensional texture.
     *
     * Behaves like the C# reference type: copies share one native texture, and
     * a default-constructed instance corresponds to a null reference.
     */
    class Texture2D
    {
        friend class SpriteBatch;

    public:
        Texture2D() = default;

        /**
         * @brief Loads a texture from an image file and premultiplies its alpha,
         *        as the XNA content pipeline does.
         *
         * @param path Path relative to the title location.
         */
        Texture2D(GraphicsDevice& graphicsDevice, const std::string& path);

        /**
         * @brief Gets the size of the texture; empty for a default-constructed instance.
         */
        [[nodiscard]] Rectangle getBoundsProperty() const;

    private:
        std::shared_ptr<CNA::Internal::SdlTexture> texture_;
    };
}
