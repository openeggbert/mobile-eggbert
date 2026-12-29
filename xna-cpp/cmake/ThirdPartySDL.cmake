include_guard(GLOBAL)

# Provides the targets SDL3::SDL3 and SDL3_mixer::SDL3_mixer, by default from the
# submodules in third_party.
function(xna_cpp_configure_sdl)
    if(XNA_CPP_USE_SYSTEM_SDL)
        find_package(SDL3 3.4 REQUIRED)
        find_package(SDL3_mixer 3.2 REQUIRED)
        return()
    endif()

    foreach(_dependency IN ITEMS SDL SDL_mixer)
        if(NOT EXISTS "${PROJECT_SOURCE_DIR}/third_party/${_dependency}/CMakeLists.txt")
            # Without --recursive: the nested submodules of SDL_mixer are decoders that are
            # disabled below.
            message(FATAL_ERROR
                "xna-cpp: '${PROJECT_SOURCE_DIR}/third_party/${_dependency}' is empty. "
                "Run 'git submodule update --init' in ${PROJECT_SOURCE_DIR}, "
                "or use installed libraries with -DXNA_CPP_USE_SYSTEM_SDL=ON.")
        endif()
    endforeach()

    # Android's SDLActivity loads libSDL3.so by name; Emscripten supports only static linking.
    if(EMSCRIPTEN)
        set(_shared OFF)
        set(_static ON)
    else()
        set(_shared ON)
        set(_static OFF)
    endif()

    set(SDL_SHARED ${_shared} CACHE BOOL "" FORCE)
    set(SDL_STATIC ${_static} CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    set(SDL_TESTS OFF CACHE BOOL "" FORCE)
    set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SDL_INSTALL OFF CACHE BOOL "" FORCE)
    add_subdirectory("${PROJECT_SOURCE_DIR}/third_party/SDL" "${PROJECT_BINARY_DIR}/third_party/SDL" EXCLUDE_FROM_ALL)

    # Linked statically, so that only SDL itself has to be shipped with the game. A normal
    # variable, so that the choice does not leak into the consuming project.
    set(BUILD_SHARED_LIBS OFF)
    set(SDLMIXER_VENDORED OFF CACHE BOOL "" FORCE)
    set(SDLMIXER_TESTS OFF CACHE BOOL "" FORCE)
    set(SDLMIXER_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SDLMIXER_INSTALL OFF CACHE BOOL "" FORCE)
    # The game has only WAV files.
    foreach(_format IN ITEMS AIFF VOC AU FLAC GME MOD MP3 MIDI OPUS VORBIS_STB VORBIS_VORBISFILE WAVPACK)
        set(SDLMIXER_${_format} OFF CACHE BOOL "" FORCE)
    endforeach()
    add_subdirectory("${PROJECT_SOURCE_DIR}/third_party/SDL_mixer" "${PROJECT_BINARY_DIR}/third_party/SDL_mixer"
        EXCLUDE_FROM_ALL)
endfunction()
