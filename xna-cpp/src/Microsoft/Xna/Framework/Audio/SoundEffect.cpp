#include "Microsoft/Xna/Framework/Audio/SoundEffect.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

#include <SDL3/SDL_properties.h>
#include <SDL3_mixer/SDL_mixer.h>

#include "CNA/Internal/SdlError.hpp"
#include "CNA/Internal/TitlePath.hpp"
#include "CNA/Logger.hpp"

namespace Microsoft::Xna::Framework::Audio
{
    namespace
    {
        float masterVolume = 1.0f;

        /** @brief Mixer shared by all sounds; it does not keep the mixer alive. */
        std::weak_ptr<MIX_Mixer> sharedMixer;

        /**
         * @brief Gets the mixer, creating it if necessary.
         * @return Null if there is no usable audio device.
         */
        std::shared_ptr<MIX_Mixer> GetMixer()
        {
            if (auto mixer = sharedMixer.lock())
            {
                return mixer;
            }

            if (!MIX_Init())
            {
                CNA::Logger::Warn(std::string("Sound is not available: ") + SDL_GetError());
                return nullptr;
            }

            const SDL_AudioSpec spec{SDL_AUDIO_S16, 2, 44100};
            MIX_Mixer* rawMixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec);
            if (rawMixer == nullptr)
            {
                CNA::Logger::Warn(std::string("Sound is not available: ") + SDL_GetError());
                MIX_Quit();
                return nullptr;
            }

            const std::shared_ptr<MIX_Mixer> mixer(rawMixer, [](MIX_Mixer* pointer)
            {
                MIX_DestroyMixer(pointer);
                MIX_Quit();
            });
            MIX_SetMixerGain(rawMixer, masterVolume);
            sharedMixer = mixer;
            return mixer;
        }
    }

    SoundEffect::SoundEffect(const std::string& path)
    {
        const std::shared_ptr<MIX_Mixer> mixer = GetMixer();
        if (!mixer)
        {
            return;
        }

        const std::string realPath = CNA::Internal::TitlePath(path);
        MIX_Audio* audio = MIX_LoadAudio(mixer.get(), realPath.c_str(), true);
        if (audio == nullptr)
        {
            throw CNA::Internal::SdlError("Loading the sound '" + realPath + "'");
        }

        // The deleter owns a reference to the mixer, which thus outlives all its sounds.
        audio_ = std::shared_ptr<MIX_Audio>(audio, [mixer](MIX_Audio* pointer) { MIX_DestroyAudio(pointer); });
    }

    void SoundEffect::setMasterVolumeProperty(const float value)
    {
        masterVolume = std::clamp(value, 0.0f, 1.0f);
        if (const auto mixer = sharedMixer.lock())
        {
            MIX_SetMixerGain(mixer.get(), masterVolume);
        }
    }

    SoundEffectInstance SoundEffect::CreateInstance() const
    {
        return SoundEffectInstance(audio_);
    }

    SoundEffectInstance::SoundEffectInstance(std::shared_ptr<MIX_Audio> audio) : audio_(std::move(audio))
    {
        if (!audio_)
        {
            return;
        }

        const std::shared_ptr<MIX_Mixer> mixer = GetMixer();
        MIX_Track* track = mixer ? MIX_CreateTrack(mixer.get()) : nullptr;
        if (track == nullptr)
        {
            CNA::Logger::Warn(std::string("Creating a sound track failed: ") + SDL_GetError());
            return;
        }

        track_ = std::shared_ptr<MIX_Track>(track, [mixer](MIX_Track* pointer) { MIX_DestroyTrack(pointer); });
        MIX_SetTrackAudio(track, audio_.get());
        setPanProperty(0.0f);
    }

    void SoundEffectInstance::Play()
    {
        if (!track_ || getStateProperty() == SoundState::Playing)
        {
            return;
        }

        const SDL_PropertiesID options = SDL_CreateProperties();
        SDL_SetNumberProperty(options, MIX_PROP_PLAY_LOOPS_NUMBER, isLooped_ ? -1 : 0);
        if (!MIX_PlayTrack(track_.get(), options))
        {
            CNA::Logger::Warn(std::string("Playing a sound failed: ") + SDL_GetError());
        }
        SDL_DestroyProperties(options);
    }

    void SoundEffectInstance::Stop()
    {
        if (track_)
        {
            MIX_StopTrack(track_.get(), 0);
        }
    }

    void SoundEffectInstance::setVolumeProperty(const float value)
    {
        if (track_)
        {
            MIX_SetTrackGain(track_.get(), std::clamp(value, 0.0f, 1.0f));
        }
    }

    void SoundEffectInstance::setPanProperty(const float value)
    {
        if (track_)
        {
            const float pan = std::clamp(value, -1.0f, 1.0f);
            const MIX_StereoGains gains{std::min(1.0f - pan, 1.0f), std::min(1.0f + pan, 1.0f)};
            MIX_SetTrackStereo(track_.get(), &gains);
        }
    }

    void SoundEffectInstance::setPitchProperty(const float value)
    {
        if (track_)
        {
            MIX_SetTrackFrequencyRatio(track_.get(), std::exp2(std::clamp(value, -1.0f, 1.0f)));
        }
    }

    void SoundEffectInstance::setIsLoopedProperty(const bool value)
    {
        isLooped_ = value;
    }

    SoundState SoundEffectInstance::getStateProperty() const
    {
        return track_ && MIX_TrackPlaying(track_.get()) ? SoundState::Playing : SoundState::Stopped;
    }
}
