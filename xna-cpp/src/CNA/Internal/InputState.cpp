#include "CNA/Internal/InputState.hpp"

#include <algorithm>
#include <utility>

namespace CNA::Internal
{
    using namespace Microsoft::Xna::Framework::Input;
    using Microsoft::Xna::Framework::Vector2;
    using Touch::TouchLocation;
    using Touch::TouchLocationState;

    namespace
    {
        Keys TranslateKey(const SDL_Keycode key)
        {
            const auto offset = [key](const Keys first, const SDL_Keycode firstSdlKey)
            {
                return static_cast<Keys>(static_cast<int>(first) + static_cast<int>(key - firstSdlKey));
            };

            if (key >= SDLK_A && key <= SDLK_Z) return offset(Keys::A, SDLK_A);
            if (key >= SDLK_0 && key <= SDLK_9) return offset(Keys::D0, SDLK_0);
            if (key >= SDLK_F1 && key <= SDLK_F12) return offset(Keys::F1, SDLK_F1);

            switch (key)
            {
            case SDLK_BACKSPACE: return Keys::Back;
            case SDLK_TAB: return Keys::Tab;
            case SDLK_RETURN: return Keys::Enter;
            case SDLK_ESCAPE: return Keys::Escape;
            case SDLK_SPACE: return Keys::Space;
            case SDLK_PAGEUP: return Keys::PageUp;
            case SDLK_PAGEDOWN: return Keys::PageDown;
            case SDLK_END: return Keys::End;
            case SDLK_HOME: return Keys::Home;
            case SDLK_LEFT: return Keys::Left;
            case SDLK_UP: return Keys::Up;
            case SDLK_RIGHT: return Keys::Right;
            case SDLK_DOWN: return Keys::Down;
            case SDLK_INSERT: return Keys::Insert;
            case SDLK_DELETE: return Keys::Delete;
            case SDLK_LSHIFT: return Keys::LeftShift;
            case SDLK_RSHIFT: return Keys::RightShift;
            case SDLK_LCTRL: return Keys::LeftControl;
            case SDLK_RCTRL: return Keys::RightControl;
            case SDLK_LALT: return Keys::LeftAlt;
            case SDLK_RALT: return Keys::RightAlt;
            default: return Keys::None;
            }
        }

        bool IsInputEvent(const SDL_Event& event)
        {
            switch (event.type)
            {
            case SDL_EVENT_KEY_DOWN:
            case SDL_EVENT_KEY_UP:
            case SDL_EVENT_MOUSE_MOTION:
            case SDL_EVENT_MOUSE_BUTTON_DOWN:
            case SDL_EVENT_MOUSE_BUTTON_UP:
            case SDL_EVENT_FINGER_DOWN:
            case SDL_EVENT_FINGER_MOTION:
            case SDL_EVENT_FINGER_UP:
            case SDL_EVENT_FINGER_CANCELED:
                return true;
            default:
                return false;
            }
        }
    }

    InputState& InputState::Instance()
    {
        static InputState instance;
        return instance;
    }

    MouseState InputState::Mouse() const
    {
        return {mouseX_, mouseY_, leftButtonDown_ ? ButtonState::Pressed : ButtonState::Released};
    }

    void InputState::ProcessEvent(const SDL_Event& event)
    {
        if (!IsInputEvent(event))
        {
            return;
        }

        // Once an event is postponed, the later ones have to wait as well to keep the order.
        if (!postponed_.empty() || !Apply(event))
        {
            postponed_.push_back(event);
        }
    }

    void InputState::AfterUpdate()
    {
        pressedSinceUpdate_ = {};
        leftButtonPressedSinceUpdate_ = false;
        systemBackPressed_ = false;

        std::erase_if(touches_, [](const TouchLocation& touch)
        {
            return touch.getStateProperty() == TouchLocationState::Released;
        });
        for (TouchLocation& touch : touches_)
        {
            touch = {touch.getIdProperty(), TouchLocationState::Moved, touch.getPositionProperty()};
        }

        for (const SDL_Event& event : std::exchange(postponed_, {}))
        {
            ProcessEvent(event);
        }
    }

    bool InputState::Apply(const SDL_Event& event)
    {
        switch (event.type)
        {
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP:
            return ApplyKey(event.key);

        case SDL_EVENT_MOUSE_MOTION:
            mouseX_ = static_cast<int>(event.motion.x);
            mouseY_ = static_cast<int>(event.motion.y);
            return true;

        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
            if (event.button.button == SDL_BUTTON_LEFT)
            {
                if (!event.button.down && leftButtonPressedSinceUpdate_)
                {
                    return false;
                }
                leftButtonDown_ = event.button.down;
                leftButtonPressedSinceUpdate_ = event.button.down;
            }
            mouseX_ = static_cast<int>(event.button.x);
            mouseY_ = static_cast<int>(event.button.y);
            return true;

        default:
            return ApplyFinger(event.tfinger);
        }
    }

    bool InputState::ApplyKey(const SDL_KeyboardEvent& event)
    {
        if (event.repeat)
        {
            return true;
        }

        if (event.key == SDLK_AC_BACK)
        {
            // Reported for a single update, as on Windows Phone. The release carries no
            // information: Android's back gesture sends it together with the press.
            systemBackPressed_ |= event.down;
            return true;
        }

        const Keys key = TranslateKey(event.key);
        if (key == Keys::None)
        {
            return true;
        }

        if (!event.down && pressedSinceUpdate_.IsKeyDown(key))
        {
            return false;
        }
        keyboard_.SetKey(key, event.down);
        pressedSinceUpdate_.SetKey(key, event.down);
        return true;
    }

    bool InputState::ApplyFinger(const SDL_TouchFingerEvent& event)
    {
        const Vector2 position(event.x, event.y);
        const auto finger = std::ranges::find(fingers_, event.fingerID, &Finger::sdlId);

        if (event.type == SDL_EVENT_FINGER_DOWN)
        {
            if (finger == fingers_.end())
            {
                fingers_.push_back({event.fingerID, nextTouchId_});
                touches_.emplace_back(nextTouchId_, TouchLocationState::Pressed, position);
                ++nextTouchId_;
            }
            return true;
        }

        if (finger == fingers_.end())
        {
            return true;
        }

        const auto touch = std::ranges::find(touches_, finger->id, &TouchLocation::getIdProperty);
        if (event.type == SDL_EVENT_FINGER_MOTION)
        {
            *touch = {finger->id, touch->getStateProperty(), position};
            return true;
        }

        if (touch->getStateProperty() == TouchLocationState::Pressed)
        {
            return false;
        }
        *touch = {finger->id, TouchLocationState::Released, position};
        fingers_.erase(finger);
        return true;
    }
}
