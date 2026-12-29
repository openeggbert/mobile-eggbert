cmake_minimum_required(VERSION 3.21)
project(XnaCpp LANGUAGES C CXX)

option(XNA_CPP_USE_SYSTEM_SDL "Use installed SDL3 and SDL3_mixer instead of the submodules" OFF)
option(XNA_CPP_BUILD_TESTS "Build the xna-cpp tests" ${PROJECT_IS_TOP_LEVEL})
set(XNA_CPP_DOTNET_CPP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../dotnet-cpp" CACHE PATH "Path to the dotnet-cpp checkout")

if(NOT TARGET DotNetCpp::DotNetCpp)
    if(NOT EXISTS "${XNA_CPP_DOTNET_CPP_ROOT}/CMakeLists.txt")
        message(FATAL_ERROR
            "xna-cpp: dotnet-cpp was not found at '${XNA_CPP_DOTNET_CPP_ROOT}'. "
            "Clone it there or set -DXNA_CPP_DOTNET_CPP_ROOT=<path>.")
    endif()
    add_subdirectory("${XNA_CPP_DOTNET_CPP_ROOT}" dotnet-cpp)
endif()

include(cmake/ThirdPartySDL.cmake)
xna_cpp_configure_sdl()

file(GLOB_RECURSE XNA_CPP_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(xna_cpp STATIC ${XNA_CPP_SOURCES})
add_library(XnaCpp::XnaCpp ALIAS xna_cpp)
target_include_directories(xna_cpp
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_compile_features(xna_cpp PUBLIC cxx_std_23)
# Tells the game that sound is available; without it the game compiles its sound code out.
target_compile_definitions(xna_cpp PUBLIC SOUND_ENABLED)
# The static SDL3_mixer has to come before SDL3, which it uses.
target_link_libraries(xna_cpp PUBLIC DotNetCpp::DotNetCpp PRIVATE SDL3_mixer::SDL3_mixer SDL3::SDL3)

if(ANDROID)
    # CNA/Platform/Entrypoint.hpp includes SDL_main.h there.
    target_link_libraries(xna_cpp PUBLIC SDL3::SDL3)
elseif(EMSCRIPTEN)
    # Game::Run() blocks, so the final program needs Asyncify to let the browser draw.
    target_link_options(xna_cpp INTERFACE -sASYNCIFY=1)
endif()

if(NOT MSVC)
    target_compile_options(xna_cpp PRIVATE -Wall -Wextra)
endif()

if(XNA_CPP_BUILD_TESTS)
    enable_testing()
    add_executable(xna_cpp_tests tests/XnaCppTests.cpp)
    target_include_directories(xna_cpp_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
    target_link_libraries(xna_cpp_tests PRIVATE XnaCpp::XnaCpp SDL3::SDL3)
    add_test(NAME xna_cpp_tests COMMAND xna_cpp_tests)
    set_tests_properties(xna_cpp_tests PROPERTIES ENVIRONMENT
        "SDL_VIDEO_DRIVER=dummy;SDL_AUDIO_DRIVER=dummy;SDL_RENDER_DRIVER=software")
endif()
