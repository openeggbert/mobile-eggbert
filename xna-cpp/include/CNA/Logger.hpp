#pragma once

#include <string_view>

#include "CNA/LogLevel.hpp"

namespace CNA
{
    /**
     * @brief Simple logging utility built on top of SDL logging.
     */
    class Logger
    {
    public:
        Logger() = delete;

        static void Error(std::string_view message);
        static void Warn(std::string_view message);
        static void Info(std::string_view message);
        static void Debug(std::string_view message);
        static void Trace(std::string_view message);

        /**
         * @brief Logs a debug message if the condition is true.
         */
        static void DebugIf(std::string_view message, bool condition);

        /**
         * @brief Sets the minimum enabled severity; less severe messages are ignored.
         */
        static void SetMinimumLevel(LogLevel level);

    private:
        static void Log(LogLevel level, std::string_view message);

        static LogLevel minimumLevel_;
    };
}
