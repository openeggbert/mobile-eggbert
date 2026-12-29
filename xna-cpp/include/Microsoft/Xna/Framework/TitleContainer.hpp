#pragma once

#include <memory>
#include <string>

#include "System/IO/Stream.hpp"

namespace Microsoft::Xna::Framework
{
    /**
     * @brief Provides read-only access to the files shipped with the game.
     */
    class TitleContainer
    {
    public:
        TitleContainer() = delete;

        /**
         * @brief Opens a file for reading.
         *
         * @param name Path relative to the title location: the directory of the
         *             executable, or the APK assets on Android.
         * @throws System::IO::FileNotFoundException If the file cannot be opened.
         */
        [[nodiscard]] static std::unique_ptr<System::IO::Stream> OpenStream(const std::string& name);
    };
}
