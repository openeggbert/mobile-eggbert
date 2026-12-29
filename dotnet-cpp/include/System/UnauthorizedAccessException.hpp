#pragma once

#include "System/SystemException.hpp"

namespace System
{
    /**
     * @brief Thrown when the operating system denies access to a resource.
     */
    class UnauthorizedAccessException : public SystemException
    {
    public:
        using SystemException::SystemException;
    };
}
