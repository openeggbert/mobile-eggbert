#include "Microsoft/Xna/Framework/GraphicsDeviceManager.hpp"

#include <stdexcept>
#include <string>

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_video.h>

#include "CNA/Logger.hpp"
#include "Microsoft/Xna/Framework/Game.hpp"

namespace Microsoft::Xna::Framework
{
    GraphicsDeviceManager::GraphicsDeviceManager(Game* game) : game_(game)
    {
        if (game == nullptr)
        {
            throw std::invalid_argument("The game cannot be null.");
        }
        game->graphicsDeviceManager_ = this;
    }

    Graphics::GraphicsDevice* GraphicsDeviceManager::getGraphicsDeviceProperty() const
    {
        return &game_->getGraphicsDeviceProperty();
    }

    void GraphicsDeviceManager::ApplyChanges()
    {
        if (isFullScreen_ == appliedFullScreen_)
        {
            return;
        }

        if (!SDL_SetWindowFullscreen(game_->getWindowProperty().window_, isFullScreen_))
        {
            CNA::Logger::Warn(std::string("SDL_SetWindowFullscreen failed: ") + SDL_GetError());
        }
        appliedFullScreen_ = isFullScreen_;
    }

    void GraphicsDeviceManager::ToggleFullScreen()
    {
        isFullScreen_ = !isFullScreen_;
        ApplyChanges();
    }
}
