#include <cmath>
#include <filesystem>
#include <iostream>
#include <memory>
#include <numbers>
#include <stdexcept>
#include <string>
#include <vector>

#include <SDL3/SDL.h>

#include "CNA/Internal/InputState.hpp"
#include "CNA/Internal/TitlePath.hpp"
#include "Microsoft/Devices/Sensors/Accelerometer.hpp"
#include "Microsoft/Xna/Framework/Game.hpp"
#include "Microsoft/Xna/Framework/GraphicsDeviceManager.hpp"
#include "Microsoft/Xna/Framework/Graphics/SpriteBatch.hpp"
#include "Microsoft/Xna/Framework/Input/GamePad.hpp"
#include "Microsoft/Xna/Framework/Input/Keyboard.hpp"
#include "Microsoft/Xna/Framework/Input/Mouse.hpp"
#include "Microsoft/Xna/Framework/Input/Touch/TouchPanel.hpp"
#include "Microsoft/Xna/Framework/TitleContainer.hpp"
#include "System/IO/FileNotFoundException.hpp"
#include "System/IO/StreamReader.hpp"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using CNA::Internal::InputState;
using Microsoft::Xna::Framework::Audio::SoundEffect;
using Microsoft::Xna::Framework::Audio::SoundEffectInstance;
using Microsoft::Xna::Framework::Audio::SoundState;
using Microsoft::Xna::Framework::Input::Touch::TouchLocationState;
using Microsoft::Xna::Framework::Input::Touch::TouchPanel;

namespace
{
    int failures = 0;

#define CHECK(condition) \
    do { \
        if (!(condition)) { \
            ++failures; \
            std::cerr << __FILE__ << ':' << __LINE__ << ": " #condition "\n"; \
        } \
    } while (false)

    template <typename TException, typename TAction>
    bool Throws(TAction action)
    {
        try
        {
            action();
        }
        catch (const TException&)
        {
            return true;
        }
        return false;
    }

    SDL_Event KeyEvent(const SDL_Keycode key, const bool down)
    {
        SDL_Event event{};
        event.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
        event.key.key = key;
        event.key.down = down;
        return event;
    }

    SDL_Event ButtonEvent(const float x, const float y, const bool down)
    {
        SDL_Event event{};
        event.type = down ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
        event.button.button = SDL_BUTTON_LEFT;
        event.button.down = down;
        event.button.x = x;
        event.button.y = y;
        return event;
    }

    SDL_Event FingerEvent(const SDL_EventType type, const SDL_FingerID id, const float x, const float y)
    {
        SDL_Event event{};
        event.type = type;
        event.tfinger.fingerID = id;
        event.tfinger.x = x;
        event.tfinger.y = y;
        return event;
    }

    void TestInput()
    {
        InputState& input = InputState::Instance();

        // A held key.
        input.ProcessEvent(KeyEvent(SDLK_RIGHT, true));
        input.AfterUpdate();
        CHECK(Keyboard::GetState().IsKeyDown(Keys::Right));
        input.ProcessEvent(KeyEvent(SDLK_RIGHT, false));
        CHECK(Keyboard::GetState().IsKeyUp(Keys::Right));

        // A tap and a second press within one update stay visible for one update each.
        input.ProcessEvent(KeyEvent(SDLK_A, true));
        input.ProcessEvent(KeyEvent(SDLK_A, false));
        input.ProcessEvent(KeyEvent(SDLK_B, true));
        CHECK(Keyboard::GetState().IsKeyDown(Keys::A));
        CHECK(Keyboard::GetState().IsKeyUp(Keys::B));
        input.AfterUpdate();
        CHECK(Keyboard::GetState().IsKeyUp(Keys::A));
        CHECK(Keyboard::GetState().IsKeyDown(Keys::B));
        input.ProcessEvent(KeyEvent(SDLK_B, false));
        input.AfterUpdate();
        CHECK(Keyboard::GetState().IsKeyUp(Keys::B));

        // The same for a click.
        input.ProcessEvent(ButtonEvent(10, 20, true));
        input.ProcessEvent(ButtonEvent(11, 21, false));
        CHECK(Mouse::GetState().getLeftButtonProperty() == ButtonState::Pressed);
        CHECK(Mouse::GetState().getXProperty() == 10);
        input.AfterUpdate();
        CHECK(Mouse::GetState().getLeftButtonProperty() == ButtonState::Released);
        CHECK(Mouse::GetState().getYProperty() == 21);

        // A quick touch is reported as pressed and then as released, a longer one also as moved.
        input.ProcessEvent(FingerEvent(SDL_EVENT_FINGER_DOWN, 7, 100, 200));
        input.ProcessEvent(FingerEvent(SDL_EVENT_FINGER_UP, 7, 100, 200));
        CHECK(TouchPanel::GetState().getCountProperty() == 1);
        CHECK(TouchPanel::GetState().begin()->getStateProperty() == TouchLocationState::Pressed);
        input.AfterUpdate();
        CHECK(TouchPanel::GetState().begin()->getStateProperty() == TouchLocationState::Released);
        input.AfterUpdate();
        CHECK(TouchPanel::GetState().getCountProperty() == 0);

        input.ProcessEvent(FingerEvent(SDL_EVENT_FINGER_DOWN, 7, 1, 2));
        input.ProcessEvent(FingerEvent(SDL_EVENT_FINGER_DOWN, 8, 3, 4));
        input.AfterUpdate();
        input.ProcessEvent(FingerEvent(SDL_EVENT_FINGER_MOTION, 8, 5, 6));
        CHECK(TouchPanel::GetState().getCountProperty() == 2);
        CHECK((TouchPanel::GetState().begin() + 1)->getStateProperty() == TouchLocationState::Moved);
        CHECK((TouchPanel::GetState().begin() + 1)->getPositionProperty().X == 5);
        input.ProcessEvent(FingerEvent(SDL_EVENT_FINGER_CANCELED, 7, 1, 2));
        input.ProcessEvent(FingerEvent(SDL_EVENT_FINGER_UP, 8, 5, 6));
        input.AfterUpdate();
        CHECK(TouchPanel::GetState().getCountProperty() == 0);
        CHECK(TouchPanel::GetCapabilities().getIsConnectedProperty());

        // The system Back button acts as the Back button of the first controller.
        input.ProcessEvent(KeyEvent(SDLK_AC_BACK, true));
        input.ProcessEvent(KeyEvent(SDLK_AC_BACK, false));
        const auto back = [] { return GamePad::GetState(PlayerIndex::One).getButtonsProperty().getBackProperty(); };
        CHECK(back() == ButtonState::Pressed);
        input.AfterUpdate();
        CHECK(back() == ButtonState::Released);
    }

    /**
     * @brief Writes the assets of the test next to the executable, where the library looks for them.
     */
    void CreateContent()
    {
        std::filesystem::create_directories(CNA::Internal::TitlePath("Content"));

        // Left half opaque red, right half green with an alpha of one half.
        const std::unique_ptr<SDL_Surface, decltype(&SDL_DestroySurface)> surface(
            SDL_CreateSurface(8, 4, SDL_PIXELFORMAT_RGBA32), SDL_DestroySurface);
        for (int y = 0; y < 4; ++y)
        {
            for (int x = 0; x < 8; ++x)
            {
                SDL_WriteSurfacePixel(surface.get(), x, y, x < 4 ? 255 : 0, x < 4 ? 0 : 255, 0, x < 4 ? 255 : 128);
            }
        }
        CHECK(SDL_SavePNG(surface.get(), CNA::Internal::TitlePath("Content/image.png").c_str()));

        // One second of silence: 16-bit mono at 8000 Hz.
        const Uint32 dataSize = 16000;
        SDL_IOStream* file = SDL_IOFromFile(CNA::Internal::TitlePath("Content/sound.wav").c_str(), "wb");
        SDL_WriteIO(file, "RIFF", 4);
        SDL_WriteU32LE(file, 36 + dataSize);
        SDL_WriteIO(file, "WAVEfmt ", 8);
        SDL_WriteU32LE(file, 16);
        SDL_WriteU16LE(file, 1);
        SDL_WriteU16LE(file, 1);
        SDL_WriteU32LE(file, 8000);
        SDL_WriteU32LE(file, 16000);
        SDL_WriteU16LE(file, 2);
        SDL_WriteU16LE(file, 16);
        SDL_WriteIO(file, "data", 4);
        SDL_WriteU32LE(file, dataSize);
        const std::vector<char> samples(dataSize);
        SDL_WriteIO(file, samples.data(), samples.size());
        CHECK(SDL_CloseIO(file));
    }

    class TestGame : public Game
    {
    public:
        TestGame() : graphics_(this)
        {
            setTargetElapsedTimeProperty(System::TimeSpan::FromMilliseconds(10));
            getWindowProperty().setTitleProperty("Test");
            Exiting += [this](System::Object* sender, const System::EventArgs&) { exitingRaised = sender == this; };
        }

        int updates = 0;
        int draws = 0;
        bool exitingRaised = false;
        std::string lifecycle;

    protected:
        void LoadContent() override
        {
            CHECK(graphics_.getGraphicsDeviceProperty() == &getGraphicsDeviceProperty());
            CHECK(getGraphicsDeviceProperty().getViewportProperty().getWidthProperty() == 800);
            spriteBatch_ = std::make_unique<SpriteBatch>(getGraphicsDeviceProperty());
            texture_ = getContentProperty().Load<Texture2D>("image");
            CHECK(texture_.getBoundsProperty().Width == 8 && texture_.getBoundsProperty().Height == 4);
            CHECK(Throws<std::runtime_error>([this] { (void)getContentProperty().Load<Texture2D>("missing"); }));

            CHECK(Throws<std::logic_error>([this] { spriteBatch_->End(); }));
            CHECK(Throws<std::logic_error>([this] { spriteBatch_->Draw(texture_, {}, {}, Color::White); }));

            SoundEffectInstance sound = getContentProperty().Load<SoundEffect>("sound").CreateInstance();
            CHECK(sound.getStateProperty() == SoundState::Stopped);
            sound.setVolumeProperty(0.5f);
            sound.setPanProperty(-1.0f);
            sound.setPitchProperty(1.0f);
            sound.setIsLoopedProperty(true);
            sound.Play();
            CHECK(sound.getStateProperty() == SoundState::Playing);
            SoundEffectInstance moved = std::move(sound);
            CHECK(moved.getStateProperty() == SoundState::Playing);
            moved.Stop();
            CHECK(moved.getStateProperty() == SoundState::Stopped);
        }

        void Update(GameTime& gameTime) override
        {
            CHECK(gameTime.getTotalGameTimeProperty().getTicksProperty() == updates * 100000);
            ++updates;
            if (updates == 3)
            {
                SDL_Event event{};
                event.type = SDL_EVENT_WILL_ENTER_BACKGROUND;
                SDL_PushEvent(&event);
                event.type = SDL_EVENT_DID_ENTER_FOREGROUND;
                SDL_PushEvent(&event);
            }
            else if (updates == 6)
            {
                Exit();
            }
        }

        void Draw(const GameTime&) override
        {
            ++draws;
            getGraphicsDeviceProperty().Clear(Color(0, 0, 255, 255));
            spriteBatch_->Begin(SpriteSortMode::BackToFront, BlendState::AlphaBlend);
            const Rectangle source(0, 0, 8, 4);
            spriteBatch_->Draw(texture_, {0, 0, 80, 40}, source, Color::White);
            spriteBatch_->Draw(texture_, {0, 100, 80, 40}, source, Color::FromNonPremultiplied(255, 255, 255, 128));
            spriteBatch_->Draw(texture_, {200, 0, 80, 40}, source, Color::White, 0.0f, {},
                               SpriteEffects::FlipHorizontally, 0.0f);
            // A quarter turn clockwise around the center of the sprite, which lies at (300, 200).
            spriteBatch_->Draw(texture_, {300, 200, 80, 40}, source, Color::White,
                               static_cast<float>(std::numbers::pi / 2), {4, 2}, SpriteEffects::None, 0.0f);
            spriteBatch_->End();
            CheckPixels();
        }

        void OnDeactivated(System::Object*, const System::EventArgs&) override { lifecycle += "D"; }
        void OnActivated(System::Object*, const System::EventArgs&) override { lifecycle += "A"; }

    private:
        static void CheckPixels()
        {
            int count = 0;
            SDL_Window** windows = SDL_GetWindows(&count);
            SDL_Surface* pixels = SDL_RenderReadPixels(SDL_GetRenderer(windows[0]), nullptr);
            SDL_free(windows);

            const auto isColor = [pixels](const int x, const int y, const int red, const int green, const int blue)
            {
                Uint8 r = 0;
                Uint8 g = 0;
                Uint8 b = 0;
                SDL_ReadSurfacePixel(pixels, x, y, &r, &g, &b, nullptr);
                const bool result = std::abs(r - red) <= 3 && std::abs(g - green) <= 3 && std::abs(b - blue) <= 3;
                if (!result)
                {
                    std::cerr << "pixel " << x << ',' << y << " is " << +r << ',' << +g << ',' << +b << '\n';
                }
                return result;
            };
            CHECK(isColor(400, 400, 0, 0, 255));
            CHECK(isColor(10, 20, 255, 0, 0));
            CHECK(isColor(70, 20, 0, 128, 127));
            CHECK(isColor(10, 120, 128, 0, 127));
            CHECK(isColor(210, 20, 0, 128, 127));
            CHECK(isColor(270, 20, 255, 0, 0));
            CHECK(isColor(300, 170, 255, 0, 0));
            CHECK(isColor(300, 230, 0, 128, 127));
            CHECK(isColor(330, 200, 0, 0, 255));
            SDL_DestroySurface(pixels);
        }

        GraphicsDeviceManager graphics_;
        std::unique_ptr<SpriteBatch> spriteBatch_;
        Texture2D texture_;
    };

    void TestGameLoop()
    {
        TestGame game;
        game.Run();
        CHECK(game.updates == 6);
        CHECK(game.draws >= 1 && game.draws <= 5);
        CHECK(game.exitingRaised);
        CHECK(game.lifecycle == "DA");
    }

    void TestTitleContainer()
    {
        SDL_SaveFile(CNA::Internal::TitlePath("Content/text.txt").c_str(), "first\nsecond", 12);
        const auto stream = TitleContainer::OpenStream("Content/text.txt");
        const System::IO::StreamReader reader(stream.get());
        CHECK(reader.ReadToEnd() == "first\nsecond");
        CHECK(Throws<System::IO::FileNotFoundException>(
            [] { (void)TitleContainer::OpenStream("Content/missing.txt"); }));
    }

    void TestAccelerometer()
    {
        Microsoft::Devices::Sensors::Accelerometer accelerometer;
        accelerometer.Stop();
        int count = 0;
        SDL_InitSubSystem(SDL_INIT_SENSOR);
        SDL_free(SDL_GetSensors(&count));
        SDL_QuitSubSystem(SDL_INIT_SENSOR);
        if (count == 0)
        {
            CHECK(Throws<Microsoft::Devices::Sensors::AccelerometerFailedException>(
                [&accelerometer] { accelerometer.Start(); }));
        }
    }
}

int main()
{
    CreateContent();
    TestInput();
    TestTitleContainer();
    TestAccelerometer();
    TestGameLoop();

    if (failures == 0)
    {
        std::cout << "All tests passed.\n";
    }
    return failures == 0 ? 0 : 1;
}
