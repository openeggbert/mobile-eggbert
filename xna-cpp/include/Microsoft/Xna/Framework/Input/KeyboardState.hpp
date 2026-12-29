#pragma once

#include <bitset>
#include <cstddef>

#include "Microsoft/Xna/Framework/Input/Keys.hpp"

namespace Microsoft::Xna::Framework::Input
{
    /**
     * @brief Snapshot of the keys that are held down.
     */
    class KeyboardState
    {
    public:
        [[nodiscard]] bool IsKeyDown(Keys key) const { return pressed_[static_cast<std::size_t>(key)]; }
        [[nodiscard]] bool IsKeyUp(Keys key) const { return !IsKeyDown(key); }

        /**
         * @brief Records a key transition; used by the SDL event handling.
         */
        void SetKey(Keys key, bool pressed) { pressed_[static_cast<std::size_t>(key)] = pressed; }

    private:
        std::bitset<256> pressed_;
    };
}
