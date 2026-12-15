cmake_minimum_required(VERSION 3.14)

option(BOOL_USE_VCPKG "Use the vcpkg toolchain for external dependencies" OFF)

if(BOOL_USE_VCPKG AND NOT CMAKE_TOOLCHAIN_FILE)
    if(DEFINED ENV{VCPKG_ROOT})
        set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
            CACHE FILEPATH "Path to the vcpkg toolchain file")
    else()
        message(FATAL_ERROR
            "BOOL_USE_VCPKG is enabled, but CMAKE_TOOLCHAIN_FILE is not set "
            "and VCPKG_ROOT is not defined.")
    endif()
endif()

project(lazyimgui VERSION 1.0.0 LANGUAGES CXX)

message(STATUS "--- BOOL_USE_VCPKG=${BOOL_USE_VCPKG}")

include(GNUInstallDirs)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Allegro CONFIG QUIET)
if(TARGET Allegro::allegro
    AND TARGET Allegro::allegro_primitives
    AND TARGET Allegro::allegro_image)
    set(LAZYIMGUI_ALLEGRO_DISCOVERY "cmake")
    set(LAZYIMGUI_ALLEGRO_TARGETS
        Allegro::allegro
        Allegro::allegro_primitives
        Allegro::allegro_image
    )
    if(WIN32 AND TARGET Allegro::allegro_main)
        list(APPEND LAZYIMGUI_ALLEGRO_TARGETS Allegro::allegro_main)
    endif()
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(ALLEGRO REQUIRED IMPORTED_TARGET
        allegro-5
        allegro_primitives-5
        allegro_image-5
    )
    set(LAZYIMGUI_ALLEGRO_DISCOVERY "pkgconfig")
    set(LAZYIMGUI_ALLEGRO_TARGETS PkgConfig::ALLEGRO)
endif()

# Create library target
add_library(lazyimgui)
add_library(lazyimgui::lazyimgui ALIAS lazyimgui)

# Add source files
target_sources(lazyimgui
    PRIVATE
        src/lazyimgui.cpp
)
target_include_directories(lazyimgui
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/lib/Pos2d/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(lazyimgui
    PUBLIC
        ${LAZYIMGUI_ALLEGRO_TARGETS}
)

target_sources(lazyimgui
    PRIVATE
        # ImGui core
        lib/imgui/imgui.cpp
        lib/imgui/imgui_draw.cpp
        lib/imgui/imgui_tables.cpp
        lib/imgui/imgui_widgets.cpp
        lib/imgui/misc/cpp/imgui_stdlib.cpp
        # ImGui Allegro backend
        lib/imgui/backends/imgui_impl_allegro5.cpp
)

target_include_directories(lazyimgui
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/lib/imgui>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/lib/imgui/misc/cpp>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/lib/imgui/backends>
)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

# Install Pos2d header (header-only library)
install(DIRECTORY lib/Pos2d/include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.hpp"
)

install(DIRECTORY lib/imgui/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.h"
)
install(DIRECTORY lib/imgui/misc/cpp/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.h"
)
install(DIRECTORY lib/imgui/backends/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.h"
)

# Install targets
install(TARGETS lazyimgui
    EXPORT lazyimguiTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

include(CMakePackageConfigHelpers)
set(LAZYIMGUI_CMAKE_INSTALL_DIR "${CMAKE_INSTALL_LIBDIR}/cmake/lazyimgui")

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/lazyimguiConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/lazyimguiConfig.cmake
    INSTALL_DESTINATION ${LAZYIMGUI_CMAKE_INSTALL_DIR}
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/lazyimguiConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY AnyNewerVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/lazyimguiConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/lazyimguiConfigVersion.cmake
    DESTINATION ${LAZYIMGUI_CMAKE_INSTALL_DIR}
)

install(EXPORT lazyimguiTargets
    FILE lazyimguiTargets.cmake
    NAMESPACE lazyimgui::
    DESTINATION ${LAZYIMGUI_CMAKE_INSTALL_DIR}
)

export(EXPORT lazyimguiTargets
    FILE ${CMAKE_CURRENT_BINARY_DIR}/lazyimguiTargets.cmake
    NAMESPACE lazyimgui::
)


# Unix: install Allegro 5 development files and pkg-config first.
#   cmake -S . -B build -DCMAKE_INSTALL_PREFIX="<library install dir>"
#   cmake --build build --parallel
#   cmake --install build
#
# Windows with vcpkg:
#   cmake -S . -B build -DBOOL_USE_VCPKG=ON -DCMAKE_TOOLCHAIN_FILE="<vcpkg>/scripts/buildsystems/vcpkg.cmake" -DCMAKE_INSTALL_PREFIX="<library install dir>"
#   cmake --build build --config Release
#   cmake --install build --config Release
#
# Consumer:
#   find_package(lazyimgui CONFIG REQUIRED)
#   target_link_libraries(app PRIVATE lazyimgui::lazyimgui)
