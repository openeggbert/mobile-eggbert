#pragma once

#include "System/Exception.hpp"

namespace System::IO::IsolatedStorage
{
    /**
     * @brief Thrown when an operation in isolated storage fails.
     */
    class IsolatedStorageException : public Exception
    {
    public:
        using Exception::Exception;
    };
}
