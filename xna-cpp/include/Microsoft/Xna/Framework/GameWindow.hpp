#pragma once

#include <string>

struct SDL_Window;

namespace Microsoft::Xna::Framework
{
    /**
     * @brief The window of the game.
     */
    class GameWindow
    {
        friend class Game;
        friend class GraphicsDeviceManager;

    public:
        ~GameWindow();

        GameWindow(const GameWindow&) = delete;
        GameWindow& operator=(const GameWindow&) = delete;

        void setTitleProperty(const std::string& value);

    private:
        GameWindow(int width, int height);

        SDL_Window* window_ = nullptr;
    };
}
