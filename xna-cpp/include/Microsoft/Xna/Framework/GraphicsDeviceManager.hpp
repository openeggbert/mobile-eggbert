#pragma once

#include "Microsoft/Xna/Framework/Graphics/GraphicsDevice.hpp"

namespace Microsoft::Xna::Framework
{
    class Game;

    /**
     * @brief Manages the graphics device of a game and its presentation settings.
     *
     * The device is created by Game, with the default XNA back buffer size.
     */
    class GraphicsDeviceManager
    {
    public:
        static constexpr int DefaultBackBufferWidth = 800;
        static constexpr int DefaultBackBufferHeight = 480;

        /**
         * @param game Game to manage, which has to outlive the manager.
         */
        explicit GraphicsDeviceManager(Game* game);

        [[nodiscard]] Graphics::GraphicsDevice* getGraphicsDeviceProperty() const;

        [[nodiscard]] bool getIsFullScreenProperty() const { return isFullScreen_; }

        /**
         * @brief Selects full screen mode; as in XNA it takes effect in ApplyChanges(),
         *        which Game::Run() calls at startup.
         */
        void setIsFullScreenProperty(bool value) { isFullScreen_ = value; }

        void ApplyChanges();
        void ToggleFullScreen();

    private:
        Game* game_;
        bool isFullScreen_ = false;
        bool appliedFullScreen_ = false;
    };
}
