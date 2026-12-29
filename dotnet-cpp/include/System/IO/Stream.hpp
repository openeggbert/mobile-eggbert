#pragma once

#include <cstddef>

#include "SharpRuntime/SharpRuntimeHelper.hpp"

namespace System::IO
{
    using SharpRuntime::bytecs;
    using SharpRuntime::intcs;

    /**
     * @brief Represents a readable stream.
     *
     * This is a lightweight subset of the .NET Stream API intended for
     * practical use in source ports.
     */
    class Stream
    {
    public:
        virtual ~Stream() = default;

        /**
         * @brief Reads bytes from the stream into the specified buffer.
         *
         * @param buffer Destination buffer.
         * @param offset Offset in destination buffer.
         * @param count Maximum number of bytes to read.
         * @return Number of bytes actually read.
         */
        virtual intcs Read(bytecs buffer[], intcs offset, intcs count) = 0;

        /**
         * @brief Closes the stream.
         */
        virtual void Close() = 0;

        /**
         * @brief Gets the length of the stream in bytes.
         *
         * @return Stream length in bytes.
         */
        [[nodiscard]] virtual intcs getLengthProperty() const = 0;
    };
}
