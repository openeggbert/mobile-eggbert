#pragma once

#include <memory>

#include "Microsoft/Xna/Framework/Color.hpp"
#include "Microsoft/Xna/Framework/Graphics/Viewport.hpp"

struct SDL_Window;

namespace CNA::Internal
{
    class SdlRenderer;
}

namespace Microsoft::Xna::Framework::Graphics
{
    /**
     * @brief Draws into the game window through SDL_Renderer.
     */
    class GraphicsDevice
    {
        friend class SpriteBatch;
        friend class Texture2D;

    public:
        /**
         * @brief Creates a device for an existing window, which has to outlive it.
         */
        GraphicsDevice(SDL_Window* window, int backBufferWidth, int backBufferHeight);
        ~GraphicsDevice();

        GraphicsDevice(const GraphicsDevice&) = delete;
        GraphicsDevice& operator=(const GraphicsDevice&) = delete;

        /**
         * @brief Gets the viewport, which always spans the whole back buffer.
         */
        [[nodiscard]] const Viewport& getViewportProperty() const { return viewport_; }

        void Clear(const Color& color);

        /**
         * @brief Shows the back buffer, scaled to the window with its aspect ratio preserved.
         */
        void Present();

    private:
        std::unique_ptr<CNA::Internal::SdlRenderer> renderer_;
        Viewport viewport_;
    };
}
