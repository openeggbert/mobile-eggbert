#include "Microsoft/Xna/Framework/Graphics/GraphicsDevice.hpp"

#include "CNA/Internal/SdlRenderer.hpp"

namespace Microsoft::Xna::Framework::Graphics
{
    GraphicsDevice::GraphicsDevice(SDL_Window* window, const int backBufferWidth, const int backBufferHeight)
        : renderer_(std::make_unique<CNA::Internal::SdlRenderer>(window, backBufferWidth, backBufferHeight)),
          viewport_(backBufferWidth, backBufferHeight)
    {
    }

    GraphicsDevice::~GraphicsDevice() = default;

    void GraphicsDevice::Clear(const Color& color)
    {
        renderer_->Clear(color);
    }

    void GraphicsDevice::Present()
    {
        renderer_->Present();
    }
}
