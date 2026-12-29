#include "CNA/Internal/SensorEvents.hpp"

#include <map>
#include <utility>

namespace CNA::Internal
{
    namespace
    {
        std::map<SDL_SensorID, SensorEvents::Handler>& Handlers()
        {
            static std::map<SDL_SensorID, SensorEvents::Handler> handlers;
            return handlers;
        }
    }

    void SensorEvents::Register(const SDL_SensorID id, Handler handler)
    {
        Handlers()[id] = std::move(handler);
    }

    void SensorEvents::Unregister(const SDL_SensorID id)
    {
        Handlers().erase(id);
    }

    void SensorEvents::Process(const SDL_SensorEvent& event)
    {
        const auto handler = Handlers().find(event.which);
        if (handler != Handlers().end())
        {
            handler->second(event);
        }
    }
}
