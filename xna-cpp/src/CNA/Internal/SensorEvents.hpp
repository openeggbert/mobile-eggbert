#pragma once

#include <functional>

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_sensor.h>

namespace CNA::Internal
{
    /**
     * @brief Passes SDL sensor events from the game loop to the started sensors.
     */
    class SensorEvents
    {
    public:
        using Handler = std::function<void(const SDL_SensorEvent&)>;

        static void Register(SDL_SensorID id, Handler handler);
        static void Unregister(SDL_SensorID id);
        static void Process(const SDL_SensorEvent& event);
    };
}
