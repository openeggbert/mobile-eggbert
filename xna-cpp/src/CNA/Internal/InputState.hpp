#pragma once

#include <vector>

#include <SDL3/SDL_events.h>

#include "Microsoft/Xna/Framework/Input/KeyboardState.hpp"
#include "Microsoft/Xna/Framework/Input/MouseState.hpp"
#include "Microsoft/Xna/Framework/Input/Touch/TouchLocation.hpp"

namespace CNA::Internal
{
    /**
     * @brief Input state built from SDL events, read by the XNA input classes.
     *
     * The game updates only 20 times per second, so a quick tap can begin and
     * end between two updates. The release is then postponed, together with all
     * later events, until the next update has seen the press.
     */
    class InputState
    {
    public:
        [[nodiscard]] static InputState& Instance();

        /**
         * @brief Handles an SDL event; events that are not input are ignored.
         *
         * @param event Event with its coordinates converted to back buffer pixels.
         */
        void ProcessEvent(const SDL_Event& event);

        /**
         * @brief Advances the state after the game has completed an update.
         */
        void AfterUpdate();

        [[nodiscard]] const Microsoft::Xna::Framework::Input::KeyboardState& Keyboard() const { return keyboard_; }
        [[nodiscard]] Microsoft::Xna::Framework::Input::MouseState Mouse() const;
        [[nodiscard]] const auto& Touches() const { return touches_; }

        /**
         * @brief Tells whether a touch has ever been reported; some platforms do
         *        not enumerate the touch device before that.
         */
        [[nodiscard]] bool HasSeenTouch() const { return nextTouchId_ > 1; }

        /**
         * @brief Tells whether the system Back button was pressed since the last update.
         */
        [[nodiscard]] bool SystemBackPressed() const { return systemBackPressed_; }

    private:
        struct Finger
        {
            SDL_FingerID sdlId;
            int id;
        };

        /**
         * @brief Applies an event to the state.
         * @return false if the event has to wait until after the next update.
         */
        bool Apply(const SDL_Event& event);
        bool ApplyKey(const SDL_KeyboardEvent& event);
        bool ApplyFinger(const SDL_TouchFingerEvent& event);

        Microsoft::Xna::Framework::Input::KeyboardState keyboard_;
        Microsoft::Xna::Framework::Input::KeyboardState pressedSinceUpdate_;

        int mouseX_ = 0;
        int mouseY_ = 0;
        bool leftButtonDown_ = false;
        bool leftButtonPressedSinceUpdate_ = false;

        std::vector<Microsoft::Xna::Framework::Input::Touch::TouchLocation> touches_;
        std::vector<Finger> fingers_;
        int nextTouchId_ = 1;

        bool systemBackPressed_ = false;

        std::vector<SDL_Event> postponed_;
    };
}
