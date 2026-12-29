#pragma once

#include <atomic>
#include <cstdint>

#include "Microsoft/Xna/Framework/Content/ContentManager.hpp"
#include "Microsoft/Xna/Framework/GameTime.hpp"
#include "Microsoft/Xna/Framework/GameWindow.hpp"
#include "Microsoft/Xna/Framework/Graphics/GraphicsDevice.hpp"
#include "System/EventArgs.hpp"
#include "System/EventHandler.hpp"
#include "System/Object.hpp"
#include "System/TimeSpan.hpp"

union SDL_Event;

namespace Microsoft::Xna::Framework
{
    class GraphicsDeviceManager;

    /**
     * @brief Owns the window and the graphics device and runs the game loop.
     *
     * The loop uses a fixed time step only: Update() runs once per target
     * elapsed time and Draw() follows after at least one update.
     */
    class Game : public System::Object
    {
        friend class GraphicsDeviceManager;

    public:
        /**
         * @brief Raised after the game loop has ended.
         */
        System::EventHandler<System::EventArgs> Exiting;

        Game();
        ~Game() override;

        Game(const Game&) = delete;
        Game& operator=(const Game&) = delete;

        [[nodiscard]] Content::ContentManager& getContentProperty() { return content_; }
        [[nodiscard]] Graphics::GraphicsDevice& getGraphicsDeviceProperty() { return graphicsDevice_; }
        [[nodiscard]] GameWindow& getWindowProperty() { return window_; }

        void setIsMouseVisibleProperty(bool value);

        /**
         * @throws System::ArgumentOutOfRangeException If @p value is not positive.
         */
        void setTargetElapsedTimeProperty(const System::TimeSpan& value);

        /**
         * @brief Accepted for compatibility: an inactive game keeps running at full speed.
         */
        void setInactiveSleepTimeProperty(const System::TimeSpan&) {}

        /**
         * @brief Runs the game and returns after it has exited.
         *
         * On Emscripten this requires Asyncify, which lets the browser work
         * while the function waits for the next frame.
         */
        void Run();

        /**
         * @brief Ends the game loop after the current update.
         */
        void Exit() { exitRequested_ = true; }

    protected:
        /**
         * @brief Called once before the first update; the base implementation calls LoadContent().
         */
        virtual void Initialize();
        virtual void LoadContent() {}
        virtual void UnloadContent() {}
        virtual void Update(GameTime&) {}
        virtual void Draw(const GameTime&) {}

        /**
         * @brief Called when the game gains the focus or returns to the foreground.
         */
        virtual void OnActivated(System::Object*, const System::EventArgs&) {}

        /**
         * @brief Called when the game loses the focus or moves to the background.
         */
        virtual void OnDeactivated(System::Object*, const System::EventArgs&) {}

        /**
         * @brief Called when the game is about to exit; raises Exiting.
         */
        virtual void OnExiting(System::Object* sender, const System::EventArgs& args);

    private:
        static bool LifecycleWatch(void* userdata, SDL_Event* event);

        void PumpEvents();
        void SetIsActive(bool value);

        GameWindow window_;
        Graphics::GraphicsDevice graphicsDevice_;
        Content::ContentManager content_;
        GraphicsDeviceManager* graphicsDeviceManager_ = nullptr;

        System::TimeSpan targetElapsedTime_ = System::TimeSpan::FromTicks(166667);
        GameTime gameTime_;

        bool exitRequested_ = false;
        bool isActive_ = true;
        bool isSuspended_ = false;

        // Written by LifecycleWatch, which the operating system may call from another thread.
        std::atomic<bool> enteredBackground_ = false;
        std::atomic<bool> enteredForeground_ = false;
        std::atomic<bool> terminating_ = false;
    };
}
