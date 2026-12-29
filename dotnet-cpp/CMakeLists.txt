cmake_minimum_required(VERSION 3.21)
project(DotNetCpp LANGUAGES CXX)

option(DOTNET_CPP_BUILD_TESTS "Build the dotnet-cpp tests" ${PROJECT_IS_TOP_LEVEL})

file(GLOB_RECURSE DOTNET_CPP_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(dotnet_cpp STATIC ${DOTNET_CPP_SOURCES})
add_library(DotNetCpp::DotNetCpp ALIAS dotnet_cpp)
target_include_directories(dotnet_cpp PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(dotnet_cpp PUBLIC cxx_std_23)

if(EMSCRIPTEN)
    # Exceptions are off by default on Emscripten. The option is PUBLIC because every
    # translation unit an exception passes through has to use the same exception ABI.
    target_compile_options(dotnet_cpp PUBLIC -fexceptions)
    target_link_options(dotnet_cpp PUBLIC -fexceptions)
elseif(NOT MSVC)
    target_compile_options(dotnet_cpp PRIVATE -Wall -Wextra)
endif()

if(DOTNET_CPP_BUILD_TESTS)
    enable_testing()
    add_executable(dotnet_cpp_tests tests/DotNetCppTests.cpp)
    target_link_libraries(dotnet_cpp_tests PRIVATE DotNetCpp::DotNetCpp)
    add_test(NAME dotnet_cpp_tests COMMAND dotnet_cpp_tests)
endif()
