#pragma once

#include "Microsoft/Xna/Framework/Input/Touch/TouchLocationState.hpp"
#include "Microsoft/Xna/Framework/Vector2.hpp"

namespace Microsoft::Xna::Framework::Input::Touch
{
    /**
     * @brief One finger on the screen; the position is in back buffer pixels.
     */
    class TouchLocation
    {
    public:
        constexpr TouchLocation() = default;
        constexpr TouchLocation(int id, TouchLocationState state, const Vector2& position)
            : id_(id), state_(state), position_(position)
        {
        }

        [[nodiscard]] constexpr int getIdProperty() const { return id_; }
        [[nodiscard]] constexpr TouchLocationState getStateProperty() const { return state_; }
        [[nodiscard]] constexpr const Vector2& getPositionProperty() const { return position_; }

    private:
        int id_ = 0;
        TouchLocationState state_ = TouchLocationState::Invalid;
        Vector2 position_;
    };
}
