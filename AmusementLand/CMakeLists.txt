cmake_minimum_required(VERSION 3.24)
project(amusementland LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# raylib options (must be set before raylib is made available)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 6.0
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

# raygui is header-only and has no root CMakeLists.txt, so this only downloads it.
# Pinned to a release tag for reproducible builds.
FetchContent_Declare(
        raygui
        GIT_REPOSITORY https://github.com/raysan5/raygui.git
        GIT_TAG 4.0
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raygui)

add_executable(amusementland main.cpp)

target_link_libraries(amusementland PRIVATE raylib)
target_include_directories(amusementland PRIVATE ${raygui_SOURCE_DIR}/src)

if(MSVC)
    target_compile_options(amusementland PRIVATE /W4)
else()
    target_compile_options(amusementland PRIVATE -Wall -Wextra)
endif()