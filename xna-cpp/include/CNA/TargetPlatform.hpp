#pragma once

namespace CNA
{
    /**
     * @brief Platform families the game distinguishes at run time.
     */
    enum class TargetPlatform
    {
        Desktop, ///< Linux, Windows or macOS.
        Android,
        Web      ///< Browser, built with Emscripten.
    };

    /**
     * @brief Returns the platform this binary was compiled for.
     */
    constexpr TargetPlatform getCurrentPlatform()
    {
#if defined(__EMSCRIPTEN__)
        return TargetPlatform::Web;
#elif defined(__ANDROID__)
        return TargetPlatform::Android;
#else
        return TargetPlatform::Desktop;
#endif
    }
}
