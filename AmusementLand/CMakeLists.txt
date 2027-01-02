cmake_minimum_required(VERSION 3.18)
project(AmusementLand LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

FetchContent_Declare(raygui
        GIT_REPOSITORY https://github.com/raysan5/raygui.git
        GIT_TAG 4.0
        GIT_SHALLOW TRUE
        SOURCE_SUBDIR src
)
FetchContent_MakeAvailable(raygui)

add_executable(AmusementLand
        src/main.cpp
        src/world.cpp
        src/menu.cpp
        src/save.cpp
        src/build.cpp
        src/rides.cpp
        src/guests.cpp
        src/render.cpp
        src/color.cpp
        src/color.h
        src/camera.cpp
        src/camera.h
)

configure_file(src/background.png ${CMAKE_CURRENT_BINARY_DIR}/background.png COPYONLY)

target_include_directories(AmusementLand PRIVATE
        src
        ${raygui_SOURCE_DIR}/src
        ${raylib_SOURCE_DIR}/src/external/glfw/include
)
target_link_libraries(AmusementLand PRIVATE raylib)