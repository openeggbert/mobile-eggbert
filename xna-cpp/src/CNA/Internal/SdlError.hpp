#pragma once

#include <stdexcept>
#include <string>

#include <SDL3/SDL_error.h>

namespace CNA::Internal
{
    /**
     * @brief Creates an exception that names the failed operation and the SDL error.
     */
    inline std::runtime_error SdlError(const std::string& operation)
    {
        return std::runtime_error(operation + " failed: " + SDL_GetError());
    }
}
