#pragma once

#include "System/SystemException.hpp"

namespace System::IO
{
    /**
     * @brief Thrown when an attempt to access a file that does not exist fails.
     */
    class FileNotFoundException : public SystemException
    {
    public:
        using SystemException::SystemException;
    };
}
