#pragma once

#include <string>
#include <type_traits>

#include "CNA/Logger.hpp" // Not used here, but the game relies on getting it from this header.
#include "Microsoft/Xna/Framework/Audio/SoundEffect.hpp"
#include "Microsoft/Xna/Framework/Graphics/Texture2D.hpp"

namespace Microsoft::Xna::Framework::Content
{
    /**
     * @brief Loads game assets.
     *
     * Reads PNG and WAV files directly instead of the XNB files of XNA. As in
     * XNA the extension can be omitted.
     */
    class ContentManager
    {
    public:
        explicit ContentManager(Graphics::GraphicsDevice& graphicsDevice) : graphicsDevice_(&graphicsDevice) {}

        /**
         * @brief Gets the asset directory, relative to the title location.
         */
        [[nodiscard]] const std::string& getRootDirectoryProperty() const { return rootDirectory_; }
        void setRootDirectoryProperty(const std::string& value) { rootDirectory_ = value; }

        /**
         * @brief Loads a Texture2D or a SoundEffect.
         *
         * @param assetName Asset name relative to the root directory.
         */
        template <typename T>
        [[nodiscard]] T Load(const std::string& assetName) const
        {
            if constexpr (std::is_same_v<T, Graphics::Texture2D>)
            {
                return T(*graphicsDevice_, GetPath(assetName, ".png"));
            }
            else
            {
                static_assert(std::is_same_v<T, Audio::SoundEffect>, "Only Texture2D and SoundEffect are supported.");
                return T(GetPath(assetName, ".wav"));
            }
        }

    private:
        [[nodiscard]] std::string GetPath(const std::string& assetName, const std::string& extension) const;

        Graphics::GraphicsDevice* graphicsDevice_;
        std::string rootDirectory_ = "Content";
    };
}
