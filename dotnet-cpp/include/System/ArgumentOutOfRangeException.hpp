#pragma once

#include "System/ArgumentException.hpp"

namespace System
{
    /**
     * @brief Thrown when an argument is outside the allowable range of values.
     */
    class ArgumentOutOfRangeException : public ArgumentException
    {
    public:
        using ArgumentException::ArgumentException;
    };
}
