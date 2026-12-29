#pragma once

#include "Microsoft/Xna/Framework/Vector3.hpp"

namespace Microsoft::Devices::Sensors
{
    /**
     * @brief Acceleration measured by an Accelerometer, in units of standard gravity.
     */
    class AccelerometerReading
    {
    public:
        AccelerometerReading() = default;
        explicit AccelerometerReading(const Xna::Framework::Vector3& acceleration) : acceleration_(acceleration) {}

        [[nodiscard]] const Xna::Framework::Vector3& getAccelerationProperty() const { return acceleration_; }

    private:
        Xna::Framework::Vector3 acceleration_;
    };
}
