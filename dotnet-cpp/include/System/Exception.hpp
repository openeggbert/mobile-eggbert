#pragma once

#include <exception>
#include <string>
#include <utility>

namespace System
{
    /**
     * @brief Base class of the .NET-style exceptions.
     *
     * Derives from std::exception so that plain C++ handlers catch it as well.
     */
    class Exception : public std::exception
    {
    public:
        Exception() = default;
        explicit Exception(std::string message) : message_(std::move(message)) {}

        [[nodiscard]] const std::string& getMessageProperty() const { return message_; }
        [[nodiscard]] const char* what() const noexcept override { return message_.c_str(); }

    private:
        std::string message_;
    };
}
