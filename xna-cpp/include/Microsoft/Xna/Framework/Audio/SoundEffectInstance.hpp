#pragma once

#include <memory>

#include "Microsoft/Xna/Framework/Audio/SoundState.hpp"

struct MIX_Audio;
struct MIX_Track;

namespace Microsoft::Xna::Framework::Audio
{
    /**
     * @brief A single playback of a SoundEffect.
     *
     * Playback stops when the instance is destroyed.
     */
    class SoundEffectInstance
    {
        friend class SoundEffect;

    public:
        /**
         * @brief Starts playback from the beginning, unless the sound is already playing.
         */
        void Play();
        void Stop();

        /** @param value Volume from 0 (silence) to 1. */
        void setVolumeProperty(float value);

        /** @param value Panning from -1 (left) to 1 (right). */
        void setPanProperty(float value);

        /** @param value Pitch shift from -1 (an octave down) to 1 (an octave up). */
        void setPitchProperty(float value);

        void setIsLoopedProperty(bool value);

        [[nodiscard]] SoundState getStateProperty() const;

    private:
        explicit SoundEffectInstance(std::shared_ptr<MIX_Audio> audio);

        std::shared_ptr<MIX_Audio> audio_;
        std::shared_ptr<MIX_Track> track_; ///< Null if there is no audio device.
        bool isLooped_ = false;
    };
}
