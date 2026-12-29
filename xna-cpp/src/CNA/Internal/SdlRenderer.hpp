#pragma once

#include <memory>
#include <string>

#include <SDL3/SDL_render.h>

#include "Microsoft/Xna/Framework/Color.hpp"
#include "Microsoft/Xna/Framework/Graphics/SpriteEffects.hpp"
#include "Microsoft/Xna/Framework/Rectangle.hpp"
#include "Microsoft/Xna/Framework/Vector2.hpp"

namespace CNA::Internal
{
    /**
     * @brief Owns an SDL texture whose color is premultiplied by its alpha.
     */
    class SdlTexture
    {
    public:
        /**
         * @brief Loads a PNG or BMP file.
         *
         * @param path Path relative to the title location.
         */
        SdlTexture(SDL_Renderer* renderer, const std::string& path);
        ~SdlTexture();

        SdlTexture(const SdlTexture&) = delete;
        SdlTexture& operator=(const SdlTexture&) = delete;

        [[nodiscard]] SDL_Texture* Get() const { return texture_; }

    private:
        SDL_Texture* texture_ = nullptr;
    };

    /**
     * @brief Owns the SDL renderer of the game window.
     *
     * The game draws into a back buffer of a fixed size. Present() scales it to the
     * window, preserving the aspect ratio and adding black bars where necessary.
     */
    class SdlRenderer
    {
    public:
        /**
         * @param window Window to draw into; it has to outlive the renderer.
         */
        SdlRenderer(SDL_Window* window, int backBufferWidth, int backBufferHeight);
        ~SdlRenderer();

        SdlRenderer(const SdlRenderer&) = delete;
        SdlRenderer& operator=(const SdlRenderer&) = delete;

        void Clear(const Microsoft::Xna::Framework::Color& color);
        void Present();

        [[nodiscard]] std::shared_ptr<SdlTexture> LoadTexture(const std::string& path);

        void Draw(const SdlTexture& texture,
                  const Microsoft::Xna::Framework::Rectangle& destinationRectangle,
                  const Microsoft::Xna::Framework::Rectangle& sourceRectangle,
                  const Microsoft::Xna::Framework::Color& color,
                  float rotation,
                  const Microsoft::Xna::Framework::Vector2& origin,
                  Microsoft::Xna::Framework::Graphics::SpriteEffects effects);

    private:
        SDL_Renderer* renderer_ = nullptr;
        SDL_Texture* backBuffer_ = nullptr; ///< Destroyed together with the renderer.
    };
}
