#include "Microsoft/Devices/Sensors/Accelerometer.hpp"

#include <string>

#include <SDL3/SDL_init.h>
#include <SDL3/SDL_sensor.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_video.h>

#include "CNA/Internal/SensorEvents.hpp"

namespace Microsoft::Devices::Sensors
{
    using CNA::Internal::SensorEvents;
    using Xna::Framework::Vector3;

    namespace
    {
        SDL_Sensor* OpenAccelerometer()
        {
            SDL_Sensor* sensor = nullptr;
            int count = 0;
            SDL_SensorID* ids = SDL_GetSensors(&count);
            for (int i = 0; ids != nullptr && i < count && sensor == nullptr; ++i)
            {
                if (SDL_GetSensorTypeForID(ids[i]) == SDL_SENSOR_ACCEL)
                {
                    sensor = SDL_OpenSensor(ids[i]);
                }
            }
            SDL_free(ids);
            return sensor;
        }

        /**
         * @brief Converts SDL sensor data to the axes a landscape game expects.
         */
        Vector3 ToXna(const float* data)
        {
            const Vector3 value(data[0] / SDL_STANDARD_GRAVITY, data[1] / SDL_STANDARD_GRAVITY,
                                data[2] / SDL_STANDARD_GRAVITY);
#if defined(__ANDROID__)
            // Android reports the axes of the portrait orientation. Tilting to the right must
            // give a negative Y whichever way the phone was turned to landscape.
            if (SDL_GetCurrentDisplayOrientation(SDL_GetPrimaryDisplay()) == SDL_ORIENTATION_LANDSCAPE_FLIPPED)
            {
                return {-value.X, value.Y, value.Z};
            }
            return {value.X, -value.Y, value.Z};
#else
            return value;
#endif
        }
    }

    Accelerometer::~Accelerometer()
    {
        Stop();
    }

    void Accelerometer::Start()
    {
        if (sensor_ != nullptr)
        {
            throw AccelerometerFailedException("The accelerometer is already started.");
        }

        if (!SDL_InitSubSystem(SDL_INIT_SENSOR))
        {
            throw AccelerometerFailedException("The sensors are not available.");
        }

        sensor_ = OpenAccelerometer();
        if (sensor_ == nullptr)
        {
            SDL_QuitSubSystem(SDL_INIT_SENSOR);
            throw AccelerometerFailedException("The device has no accelerometer.");
        }

        SensorEvents::Register(SDL_GetSensorID(sensor_), [this](const SDL_SensorEvent& event)
        {
            CurrentValueChanged.Raise(
                this, SensorReadingEventArgs<AccelerometerReading>(AccelerometerReading(ToXna(event.data))));
        });
    }

    void Accelerometer::Stop()
    {
        if (sensor_ == nullptr)
        {
            return;
        }

        SensorEvents::Unregister(SDL_GetSensorID(sensor_));
        SDL_CloseSensor(sensor_);
        SDL_QuitSubSystem(SDL_INIT_SENSOR);
        sensor_ = nullptr;
    }
}
