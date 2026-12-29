#include "Microsoft/Xna/Framework/Game.hpp"

#include <algorithm>
#include <string>

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_system.h>
#include <SDL3/SDL_timer.h>

#include "CNA/Internal/InputState.hpp"
#include "CNA/Internal/SensorEvents.hpp"
#include "Microsoft/Xna/Framework/GraphicsDeviceManager.hpp"
#include "SharpRuntime/Storage/StoragePaths.hpp"
#include "System/ArgumentOutOfRangeException.hpp"

#if defined(__EMSCRIPTEN__)
#include <emscripten.h>

EM_ASYNC_JS(void, XnaCpp_WaitForAnimationFrame, (), {
    await new Promise((resolve) => requestAnimationFrame(resolve));
});
#endif

namespace Microsoft::Xna::Framework
{
    using CNA::Internal::InputState;

    namespace
    {
        constexpr Uint64 NanosecondsPerTick = 100;

        /** @brief Longest time that is caught up, for example after the process was stopped. */
        constexpr Uint64 MaxAccumulatedTime = SDL_MS_TO_NS(500);

        /**
         * @brief Waits before events are processed again.
         * @param duration Time until the next update; the browser wakes up every animation frame.
         */
        void Wait([[maybe_unused]] const Uint64 duration)
        {
#if defined(__EMSCRIPTEN__)
            XnaCpp_WaitForAnimationFrame();
#else
            SDL_DelayPrecise(duration);
#endif
        }
    }

    Game::Game()
        : window_(GraphicsDeviceManager::DefaultBackBufferWidth, GraphicsDeviceManager::DefaultBackBufferHeight),
          graphicsDevice_(window_.window_, GraphicsDeviceManager::DefaultBackBufferWidth,
                          GraphicsDeviceManager::DefaultBackBufferHeight),
          content_(graphicsDevice_)
    {
#if defined(__ANDROID__)
        if (const char* internalStorage = SDL_GetAndroidInternalStoragePath())
        {
            SharpRuntime::Storage::StoragePaths::SetIsolatedStorageRootOverride(
                std::string(internalStorage) + "/.cna_isolated_storage");
        }
#endif
#if defined(__EMSCRIPTEN__)
        // The game loop yields to the browser itself, once per animation frame.
        SDL_SetHint(SDL_HINT_EMSCRIPTEN_ASYNCIFY, "0");
#endif

        setIsMouseVisibleProperty(false);
        SDL_AddEventWatch(LifecycleWatch, this);
    }

    Game::~Game()
    {
        SDL_RemoveEventWatch(LifecycleWatch, this);
    }

    void Game::setIsMouseVisibleProperty(const bool value)
    {
        if (value)
        {
            SDL_ShowCursor();
        }
        else
        {
            SDL_HideCursor();
        }
    }

    void Game::setTargetElapsedTimeProperty(const System::TimeSpan& value)
    {
        if (value <= System::TimeSpan::Zero)
        {
            throw System::ArgumentOutOfRangeException("The time must be positive and non-zero.");
        }
        targetElapsedTime_ = value;
    }

    void Game::Run()
    {
        if (graphicsDeviceManager_ != nullptr)
        {
            graphicsDeviceManager_->ApplyChanges();
        }
        Initialize();

        const auto targetTime = [this]
        {
            return static_cast<Uint64>(targetElapsedTime_.getTicksProperty()) * NanosecondsPerTick;
        };

        Uint64 previousTime = SDL_GetTicksNS();
        Uint64 accumulatedTime = targetTime(); // Run the first update immediately.

        while (!exitRequested_)
        {
            PumpEvents();

            const Uint64 currentTime = SDL_GetTicksNS();
            if (isSuspended_)
            {
                // Nothing may be drawn in the background, and the time spent there does not count.
                Wait(SDL_MS_TO_NS(16));
                previousTime = currentTime;
                continue;
            }

            accumulatedTime = std::min(accumulatedTime + (currentTime - previousTime), MaxAccumulatedTime);
            previousTime = currentTime;
            if (accumulatedTime < targetTime())
            {
                Wait(targetTime() - accumulatedTime);
                continue;
            }

            while (!exitRequested_ && accumulatedTime >= targetTime())
            {
                accumulatedTime -= targetTime();
                gameTime_.elapsedGameTime_ = targetElapsedTime_;
                Update(gameTime_);
                gameTime_.totalGameTime_ = gameTime_.totalGameTime_ + targetElapsedTime_;
                InputState::Instance().AfterUpdate();
            }

            if (!exitRequested_)
            {
                Draw(gameTime_);
                graphicsDevice_.Present();
            }
        }

        UnloadContent();
        OnExiting(this, System::EventArgs::Empty);
    }

    void Game::Initialize()
    {
        LoadContent();
    }

    void Game::OnExiting(System::Object* sender, const System::EventArgs& args)
    {
        Exiting.Raise(sender, args);
    }

    bool Game::LifecycleWatch(void* userdata, SDL_Event* event)
    {
        // SDL never queues these events, it only passes them to event watchers.
        auto* game = static_cast<Game*>(userdata);
        switch (event->type)
        {
        case SDL_EVENT_WILL_ENTER_BACKGROUND:
            game->enteredBackground_ = true;
            break;
        case SDL_EVENT_DID_ENTER_FOREGROUND:
            game->enteredForeground_ = true;
            break;
        case SDL_EVENT_TERMINATING:
            game->terminating_ = true;
            break;
        default:
            break;
        }
        return true;
    }

    void Game::PumpEvents()
    {
        SDL_Renderer* renderer = SDL_GetRenderer(window_.window_);

        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_EVENT_QUIT:
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                Exit();
                break;
#if !defined(__ANDROID__)
            // On Android the activity can lose the focus while it is in front, for example when
            // it is rotated during startup. There the application lifecycle decides.
            case SDL_EVENT_WINDOW_FOCUS_GAINED:
                SetIsActive(true);
                break;
            case SDL_EVENT_WINDOW_FOCUS_LOST:
                SetIsActive(false);
                break;
#endif
            case SDL_EVENT_SENSOR_UPDATE:
                CNA::Internal::SensorEvents::Process(event.sensor);
                break;
            default:
                SDL_ConvertEventToRenderCoordinates(renderer, &event);
                InputState::Instance().ProcessEvent(event);
                break;
            }
        }

        // After a quick switch both flags can be set; the background always came first.
        if (enteredBackground_.exchange(false))
        {
            isSuspended_ = true;
            SetIsActive(false);
        }
        if (enteredForeground_.exchange(false))
        {
            isSuspended_ = false;
            SetIsActive(true);
        }
        if (terminating_)
        {
            Exit();
        }
    }

    void Game::SetIsActive(const bool value)
    {
        if (isActive_ == value)
        {
            return;
        }

        isActive_ = value;
        if (value)
        {
            OnActivated(this, System::EventArgs::Empty);
        }
        else
        {
            OnDeactivated(this, System::EventArgs::Empty);
        }
    }
}
