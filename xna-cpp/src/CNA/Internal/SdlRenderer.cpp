#include "CNA/Internal/SdlRenderer.hpp"

#include <numbers>

#include <SDL3/SDL_surface.h>

#include "CNA/Internal/SdlError.hpp"
#include "CNA/Internal/TitlePath.hpp"
#include "CNA/Logger.hpp"

namespace CNA::Internal
{
    using Microsoft::Xna::Framework::Color;
    using Microsoft::Xna::Framework::Rectangle;
    using Microsoft::Xna::Framework::Vector2;
    using Microsoft::Xna::Framework::Graphics::SpriteEffects;

    namespace
    {
        using SurfacePtr = std::unique_ptr<SDL_Surface, decltype(&SDL_DestroySurface)>;

        SDL_FRect ToSdl(const Rectangle& rectangle)
        {
            return {static_cast<float>(rectangle.X), static_cast<float>(rectangle.Y),
                    static_cast<float>(rectangle.Width), static_cast<float>(rectangle.Height)};
        }

        bool HasFlag(const SpriteEffects value, const SpriteEffects flag)
        {
            return (static_cast<int>(value) & static_cast<int>(flag)) != 0;
        }
    }

    SdlTexture::SdlTexture(SDL_Renderer* renderer, const std::string& path)
    {
        const std::string realPath = TitlePath(path);

        const SurfacePtr loaded(SDL_LoadSurface(realPath.c_str()), SDL_DestroySurface);
        if (!loaded)
        {
            throw SdlError("Loading the texture '" + realPath + "'");
        }

        const SurfacePtr surface(SDL_ConvertSurface(loaded.get(), SDL_PIXELFORMAT_RGBA32), SDL_DestroySurface);
        if (!surface || !SDL_PremultiplySurfaceAlpha(surface.get(), false))
        {
            throw SdlError("Converting the texture '" + realPath + "'");
        }

        texture_ = SDL_CreateTextureFromSurface(renderer, surface.get());
        if (texture_ == nullptr)
        {
            throw SdlError("Creating the texture '" + realPath + "'");
        }

        SDL_SetTextureBlendMode(texture_, SDL_BLENDMODE_BLEND_PREMULTIPLIED);
    }

    SdlTexture::~SdlTexture()
    {
        SDL_DestroyTexture(texture_);
    }

    SdlRenderer::SdlRenderer(SDL_Window* window, const int backBufferWidth, const int backBufferHeight)
        : renderer_(SDL_CreateRenderer(window, nullptr))
    {
        if (renderer_ == nullptr)
        {
            throw SdlError("SDL_CreateRenderer");
        }

        Logger::Info(std::string("SDL_Renderer driver: ") + SDL_GetRendererName(renderer_));

#if !defined(__EMSCRIPTEN__)
        // In the browser the game loop itself waits for the animation frame.
        if (!SDL_SetRenderVSync(renderer_, 1))
        {
            Logger::Warn(std::string("SDL_SetRenderVSync failed: ") + SDL_GetError());
        }
#endif

        // Sprites must not be scaled to the window one by one: at a fractional scale their
        // blended edges would show as seams between tiles.
        backBuffer_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET,
                                        backBufferWidth, backBufferHeight);
        if (backBuffer_ == nullptr
            || !SDL_SetTextureBlendMode(backBuffer_, SDL_BLENDMODE_NONE)
            || !SDL_SetRenderLogicalPresentation(renderer_, backBufferWidth, backBufferHeight,
                                                 SDL_LOGICAL_PRESENTATION_LETTERBOX)
            || !SDL_SetRenderTarget(renderer_, backBuffer_))
        {
            const auto error = SdlError("Creating the back buffer");
            SDL_DestroyRenderer(renderer_);
            throw error;
        }
    }

    SdlRenderer::~SdlRenderer()
    {
        SDL_DestroyRenderer(renderer_);
    }

    void SdlRenderer::Clear(const Color& color)
    {
        SDL_SetRenderDrawColor(renderer_, color.getRProperty(), color.getGProperty(), color.getBProperty(),
                               color.getAProperty());
        SDL_RenderClear(renderer_);
    }

    void SdlRenderer::Present()
    {
        SDL_SetRenderTarget(renderer_, nullptr);
        SDL_SetRenderDrawColor(renderer_, 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer_);
        SDL_RenderTexture(renderer_, backBuffer_, nullptr, nullptr);
        SDL_RenderPresent(renderer_);
        SDL_SetRenderTarget(renderer_, backBuffer_);
    }

    std::shared_ptr<SdlTexture> SdlRenderer::LoadTexture(const std::string& path)
    {
        return std::make_shared<SdlTexture>(renderer_, path);
    }

    void SdlRenderer::Draw(const SdlTexture& texture, const Rectangle& destinationRectangle,
                           const Rectangle& sourceRectangle, const Color& color, const float rotation,
                           const Vector2& origin, const SpriteEffects effects)
    {
        SDL_SetTextureColorMod(texture.Get(), color.getRProperty(), color.getGProperty(), color.getBProperty());
        SDL_SetTextureAlphaMod(texture.Get(), color.getAProperty());

        const SDL_FRect source = ToSdl(sourceRectangle);
        SDL_FRect destination = ToSdl(destinationRectangle);

        // XNA places the origin, given in source pixels, at the top left corner of the
        // destination rectangle and rotates around it. SDL does not move the sprite.
        const SDL_FPoint center{
            source.w != 0.0f ? origin.X * destination.w / source.w : 0.0f,
            source.h != 0.0f ? origin.Y * destination.h / source.h : 0.0f
        };
        destination.x -= center.x;
        destination.y -= center.y;

        int flip = SDL_FLIP_NONE;
        if (HasFlag(effects, SpriteEffects::FlipHorizontally))
        {
            flip |= SDL_FLIP_HORIZONTAL;
        }
        if (HasFlag(effects, SpriteEffects::FlipVertically))
        {
            flip |= SDL_FLIP_VERTICAL;
        }

        const double degrees = static_cast<double>(rotation) * 180.0 / std::numbers::pi;
        SDL_RenderTextureRotated(renderer_, texture.Get(), &source, &destination, degrees, &center,
                                 static_cast<SDL_FlipMode>(flip));
    }
}
