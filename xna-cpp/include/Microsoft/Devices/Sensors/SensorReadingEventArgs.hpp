#pragma once

#include "System/EventArgs.hpp"

namespace Microsoft::Devices::Sensors
{
    /**
     * @brief Event data that carries a sensor reading.
     */
    template <typename T>
    class SensorReadingEventArgs : public System::EventArgs
    {
    public:
        explicit SensorReadingEventArgs(const T& sensorReading) : sensorReading_(sensorReading) {}

        [[nodiscard]] const T& getSensorReadingProperty() const { return sensorReading_; }

    private:
        T sensorReading_;
    };
}
