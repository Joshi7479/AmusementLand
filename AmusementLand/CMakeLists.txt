cmake_minimum_required(VERSION 3.28)
project(amusementland VERSION 0.2.7 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 6.0
        GIT_SHALLOW TRUE
        EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(raylib)

FetchContent_Declare(
        raygui
        GIT_REPOSITORY https://github.com/raysan5/raygui.git
        GIT_TAG 4.0
        GIT_SHALLOW TRUE
        EXCLUDE_FROM_ALL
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

include(GNUInstallDirs)

install(TARGETS amusementland
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

install(FILES AmusementLand.desktop
        DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)

install(FILES amusementland.png
        DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/256x256/apps)


set(CPACK_PACKAGE_NAME "amusementland")
set(CPACK_PACKAGE_VENDOR "Joshi7479")
set(CPACK_PACKAGE_CONTACT "Joshi7479@proton.me")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "A free, open source game inspired by RollerCoasterTycoon")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_FILE_NAME
        "${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}-${CMAKE_SYSTEM_PROCESSOR}")

set(CPACK_GENERATOR "TGZ;RPM;DEB")

set(CPACK_RPM_PACKAGE_LICENSE "GPL3")
set(CPACK_RPM_PACKAGE_GROUP "Amusements/Games")
set(CPACK_RPM_PACKAGE_AUTOREQ ON)
set(CPACK_RPM_FILE_NAME RPM-DEFAULT)

set(CPACK_DEBIAN_PACKAGE_MAINTAINER "${CPACK_PACKAGE_CONTACT}")
set(CPACK_DEBIAN_PACKAGE_SECTION "games")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)

set(CPACK_ARCHIVE_THREADS 0)

include(CPack)