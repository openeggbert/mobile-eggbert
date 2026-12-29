#include "Microsoft/Xna/Framework/GameWindow.hpp"

#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_video.h>

#include "CNA/Internal/SdlError.hpp"

namespace Microsoft::Xna::Framework
{
    GameWindow::GameWindow(const int width, const int height)
    {
        // Deliver the Android Back button to the game instead of leaving the application.
        SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1");

        if (!SDL_InitSubSystem(SDL_INIT_VIDEO))
        {
            throw CNA::Internal::SdlError("SDL_InitSubSystem(SDL_INIT_VIDEO)");
        }

        window_ = SDL_CreateWindow("Game", width, height, 0);
        if (window_ == nullptr)
        {
            const auto error = CNA::Internal::SdlError("SDL_CreateWindow");
            SDL_QuitSubSystem(SDL_INIT_VIDEO);
            throw error;
        }
    }

    GameWindow::~GameWindow()
    {
        SDL_DestroyWindow(window_);
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
    }

    void GameWindow::setTitleProperty(const std::string& value)
    {
        SDL_SetWindowTitle(window_, value.c_str());
    }
}
