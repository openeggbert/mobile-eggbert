#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_touch.h>

#include "CNA/Internal/InputState.hpp"
#include "Microsoft/Xna/Framework/Input/GamePad.hpp"
#include "Microsoft/Xna/Framework/Input/Keyboard.hpp"
#include "Microsoft/Xna/Framework/Input/Mouse.hpp"
#include "Microsoft/Xna/Framework/Input/Touch/TouchPanel.hpp"

namespace Microsoft::Xna::Framework::Input
{
    using CNA::Internal::InputState;

    KeyboardState Keyboard::GetState()
    {
        return InputState::Instance().Keyboard();
    }

    MouseState Mouse::GetState()
    {
        return InputState::Instance().Mouse();
    }

    void Mouse::SetCursor(const MouseCursor&)
    {
        SDL_SetCursor(SDL_GetDefaultCursor());
    }

    namespace
    {
        /**
         * @brief Finds the controller of a player, starting the SDL subsystem on first use.
         */
        SDL_Gamepad* FindGamePad(const PlayerIndex playerIndex)
        {
            static const bool initialized = []
            {
                // Searching for controllers through udev, the default on Linux, blocks for more
                // than a second. The classic joystick interface starts immediately.
                SDL_SetHintWithPriority(SDL_HINT_JOYSTICK_LINUX_CLASSIC, "1", SDL_HINT_DEFAULT);
                return SDL_InitSubSystem(SDL_INIT_GAMEPAD);
            }();
            if (!initialized)
            {
                return nullptr;
            }

            int count = 0;
            SDL_JoystickID* ids = SDL_GetGamepads(&count);
            const int index = static_cast<int>(playerIndex);
            const SDL_JoystickID id = ids != nullptr && index < count ? ids[index] : 0;
            SDL_free(ids);
            if (id == 0)
            {
                return nullptr;
            }

            SDL_Gamepad* gamePad = SDL_GetGamepadFromID(id);
            return gamePad != nullptr ? gamePad : SDL_OpenGamepad(id);
        }
    }

    GamePadState GamePad::GetState(const PlayerIndex playerIndex)
    {
        // The Back button of a phone belongs to the first player.
        bool back = playerIndex == PlayerIndex::One && InputState::Instance().SystemBackPressed();

        if (SDL_Gamepad* gamePad = FindGamePad(playerIndex))
        {
            back = back || SDL_GetGamepadButton(gamePad, SDL_GAMEPAD_BUTTON_BACK);
        }

        return GamePadState(GamePadButtons(back ? ButtonState::Pressed : ButtonState::Released));
    }
}

namespace Microsoft::Xna::Framework::Input::Touch
{
    using CNA::Internal::InputState;

    TouchPanelCapabilities TouchPanel::GetCapabilities()
    {
        int count = 0;
        SDL_free(SDL_GetTouchDevices(&count));
        return TouchPanelCapabilities(count > 0 || InputState::Instance().HasSeenTouch());
    }

    TouchCollection TouchPanel::GetState()
    {
        return TouchCollection(InputState::Instance().Touches());
    }
}
