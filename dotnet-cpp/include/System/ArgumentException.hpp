#pragma once

#include "System/SystemException.hpp"

namespace System
{
    /**
     * @brief Thrown when an argument provided to a method is not valid.
     */
    class ArgumentException : public SystemException
    {
    public:
        using SystemException::SystemException;
    };
}
