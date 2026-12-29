#include "CNA/Logger.hpp"

#include <SDL3/SDL_log.h>

namespace CNA
{
#ifdef NDEBUG
    LogLevel Logger::minimumLevel_ = LogLevel::INFO;
#else
    LogLevel Logger::minimumLevel_ = LogLevel::TRACE;
#endif

    void Logger::Error(const std::string_view message) { Log(LogLevel::ERROR, message); }
    void Logger::Warn(const std::string_view message) { Log(LogLevel::WARN, message); }
    void Logger::Info(const std::string_view message) { Log(LogLevel::INFO, message); }
    void Logger::Debug(const std::string_view message) { Log(LogLevel::DEBUG, message); }
    void Logger::Trace(const std::string_view message) { Log(LogLevel::TRACE, message); }

    void Logger::DebugIf(const std::string_view message, const bool condition)
    {
        if (condition)
        {
            Debug(message);
        }
    }

    void Logger::SetMinimumLevel(const LogLevel level)
    {
        minimumLevel_ = level;
    }

    void Logger::Log(const LogLevel level, const std::string_view message)
    {
        if (level > minimumLevel_)
        {
            return;
        }

        // The filtering above is the only one: SDL's own default priorities would
        // drop debug and trace messages a second time.
        SDL_LogPriority priority = SDL_LOG_PRIORITY_INFO;
        const char* name = "INFO";
        switch (level)
        {
        case LogLevel::ERROR:
            priority = SDL_LOG_PRIORITY_ERROR;
            name = "ERROR";
            break;
        case LogLevel::WARN:
            priority = SDL_LOG_PRIORITY_WARN;
            name = "WARN";
            break;
        case LogLevel::INFO:
            break;
        case LogLevel::DEBUG:
            name = "DEBUG";
            break;
        case LogLevel::TRACE:
            name = "TRACE";
            break;
        }

        SDL_LogMessage(SDL_LOG_CATEGORY_APPLICATION, priority, "[%s] %.*s", name,
                       static_cast<int>(message.size()), message.data());
    }
}
