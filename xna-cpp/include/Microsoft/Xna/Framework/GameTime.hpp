#pragma once

#include "System/TimeSpan.hpp"

namespace Microsoft::Xna::Framework
{
    /**
     * @brief Snapshot of the game timing state, updated by Game.
     */
    class GameTime
    {
        friend class Game;

    public:
        GameTime() = default;

        [[nodiscard]] const System::TimeSpan& getTotalGameTimeProperty() const { return totalGameTime_; }
        [[nodiscard]] const System::TimeSpan& getElapsedGameTimeProperty() const { return elapsedGameTime_; }

    private:
        System::TimeSpan totalGameTime_;
        System::TimeSpan elapsedGameTime_;
    };
}
