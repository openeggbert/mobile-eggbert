#pragma once

#include "Microsoft/Devices/Sensors/SensorReadingEventArgs.hpp"
#include "System/EventHandler.hpp"
#include "System/Object.hpp"

namespace Microsoft::Devices::Sensors
{
    /**
     * @brief Base class of the sensors.
     */
    template <typename TSensorReading>
    class SensorBase : public System::Object
    {
    public:
        /**
         * @brief Raised on the game thread whenever the sensor delivers a reading.
         */
        System::EventHandler<SensorReadingEventArgs<TSensorReading>> CurrentValueChanged;

        virtual void Start() = 0;
        virtual void Stop() = 0;
    };
}
