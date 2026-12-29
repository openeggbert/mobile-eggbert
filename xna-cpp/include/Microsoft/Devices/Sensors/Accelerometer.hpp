#pragma once

#include "Microsoft/Devices/Sensors/AccelerometerFailedException.hpp"
#include "Microsoft/Devices/Sensors/AccelerometerReading.hpp"
#include "Microsoft/Devices/Sensors/SensorBase.hpp"

struct SDL_Sensor;

namespace Microsoft::Devices::Sensors
{
    /**
     * @brief Provides access to the accelerometer of the device.
     */
    class Accelerometer final : public SensorBase<AccelerometerReading>
    {
    public:
        Accelerometer() = default;
        ~Accelerometer() override;

        Accelerometer(const Accelerometer&) = delete;
        Accelerometer& operator=(const Accelerometer&) = delete;

        /**
         * @throws AccelerometerFailedException If the device has no usable accelerometer.
         */
        void Start() override;
        void Stop() override;

    private:
        SDL_Sensor* sensor_ = nullptr; ///< Null while the accelerometer is stopped.
    };
}
