#pragma once

#include <memory>
#include <string>

#include "Microsoft/Xna/Framework/Audio/SoundEffectInstance.hpp"

namespace Microsoft::Xna::Framework::Audio
{
    /**
     * @brief Loaded sound.
     *
     * Behaves like the C# reference type: copies share the sample data. If the
     * computer has no usable audio device, sounds load but stay silent.
     */
    class SoundEffect
    {
    public:
        /**
         * @brief Loads a WAV file.
         *
         * @param path Path relative to the title location.
         */
        explicit SoundEffect(const std::string& path);

        /**
         * @brief Sets the volume of all sounds, from 0 to 1.
         */
        static void setMasterVolumeProperty(float value);

        [[nodiscard]] SoundEffectInstance CreateInstance() const;

    private:
        std::shared_ptr<MIX_Audio> audio_;
    };
}
