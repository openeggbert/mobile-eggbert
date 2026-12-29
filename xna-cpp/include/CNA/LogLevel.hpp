#pragma once

// wingdi.h defines ERROR as a macro, which would break the enumerator below.
#if defined(_WIN32) && defined(ERROR)
#undef ERROR
#endif

namespace CNA
{
    /**
     * @brief Severity of a log message, from the most to the least severe.
     */
    enum class LogLevel
    {
        ERROR, ///< Something is not working properly.
        WARN,  ///< Unexpected behavior occurred, but the application continues.
        INFO,  ///< Informational message about normal application events.
        DEBUG, ///< Useful for debugging and troubleshooting.
        TRACE  ///< Fine-grained information for step-by-step tracing.
    };
}
