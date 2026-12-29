#pragma once

#include "System/Exception.hpp"

namespace Microsoft::Devices::Sensors
{
    /**
     * @brief Thrown when the accelerometer cannot be started.
     */
    class AccelerometerFailedException : public System::Exception
    {
    public:
        using Exception::Exception;
    };
}
