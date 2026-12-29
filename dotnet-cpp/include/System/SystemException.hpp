#pragma once

#include "System/Exception.hpp"

namespace System
{
    /**
     * @brief Base class of the exceptions defined by the System namespace.
     */
    class SystemException : public Exception
    {
    public:
        using Exception::Exception;
    };
}
