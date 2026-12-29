#pragma once

#include <string>

/** @brief Declares the GetTypeName() override of a class derived from System::Object. */
#define GetTypeNameHPP() [[nodiscard]] const std::string& GetTypeName() const override;

/** @brief Defines the override declared by GetTypeNameHPP(); NAME is a string literal. */
#define GetTypeNameCPP(CLASS, NAME) \
    const std::string& CLASS::GetTypeName() const \
    { \
        static const std::string typeName = NAME; \
        return typeName; \
    }

namespace System
{
    /**
     * @brief Common base of the types that can act as an event sender.
     */
    class Object
    {
    public:
        virtual ~Object() = default;

        /**
         * @brief Gets the full name of the type, a replacement for GetType().FullName.
         */
        [[nodiscard]] virtual const std::string& GetTypeName() const
        {
            static const std::string typeName = "System::Object";
            return typeName;
        }
    };
}
