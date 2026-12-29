#pragma once

#include <string>

#include "SharpRuntime/SharpRuntimeHelper.hpp"

namespace System::Text
{
    /**
     * @brief Mutable string buffer, a subset of the .NET StringBuilder class.
     */
    class StringBuilder
    {
    public:
        StringBuilder& Append(const std::string& value)
        {
            buffer_ += value;
            return *this;
        }

        StringBuilder& Append(const char* value)
        {
            buffer_ += value;
            return *this;
        }

        StringBuilder& Append(SharpRuntime::intcs value)
        {
            buffer_ += std::to_string(value);
            return *this;
        }

        StringBuilder& Clear()
        {
            buffer_.clear();
            return *this;
        }

        [[nodiscard]] std::string ToString() const { return buffer_; }

    private:
        std::string buffer_;
    };
}
