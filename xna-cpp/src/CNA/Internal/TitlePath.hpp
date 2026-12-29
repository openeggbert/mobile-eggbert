#pragma once

#include <string>

#include <SDL3/SDL_filesystem.h>

namespace CNA::Internal
{
    /**
     * @brief Converts a path relative to the title location to a path SDL can open.
     */
    inline std::string TitlePath(const std::string& path)
    {
#if defined(__ANDROID__)
        // A relative path is what makes SDL_IOFromFile look into the APK assets.
        return path;
#else
        const char* basePath = SDL_GetBasePath();
        return basePath != nullptr ? basePath + path : path;
#endif
    }
}
