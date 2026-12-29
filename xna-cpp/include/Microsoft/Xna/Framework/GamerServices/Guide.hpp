#pragma once

#include "Microsoft/Xna/Framework/PlayerIndex.hpp"

namespace Microsoft::Xna::Framework::GamerServices
{
    /**
     * @brief Stand-in for the Xbox LIVE Guide, which no longer exists.
     */
    class Guide
    {
    public:
        Guide() = delete;

        /**
         * @brief Always false: the game is not a trial version.
         */
        [[nodiscard]] static constexpr bool getIsTrialModeProperty() { return false; }

        /**
         * @brief Only logs a warning; there is no marketplace.
         */
        static void ShowMarketplace(PlayerIndex player);
    };
}
