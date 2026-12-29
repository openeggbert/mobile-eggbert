#pragma once

/**
 * @file Entrypoint.hpp
 * @brief Include this header in the translation unit that defines `main()`.
 *
 * SDL's Java glue looks the entry point up as an exported symbol named
 * `SDL_main`. SDL_main.h renames `main` accordingly; without it an Android
 * application exits right after it starts. Other platforms need nothing.
 */
#if defined(__ANDROID__)
#include <SDL3/SDL_main.h>
#endif
