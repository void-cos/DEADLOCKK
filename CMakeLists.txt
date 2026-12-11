cmake_minimum_required(VERSION 3.15)
project(DEADLOCK LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 1. SDL3
set(SDL_SHARED ON CACHE BOOL "Build SDL3 as a shared library" FORCE)
set(SDL_STATIC OFF CACHE BOOL "Do not build SDL3 as a static library" FORCE)
set(SDL_TEST OFF CACHE BOOL "Disable SDL3 tests" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "Disable SDL3 examples" FORCE)
add_subdirectory(external/SDL EXCLUDE_FROM_ALL)

# 2. ImGui
add_library(imgui STATIC
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp
    external/imgui/backends/imgui_impl_sdl3.cpp
    external/imgui/backends/imgui_impl_sdlrenderer3.cpp
)
target_include_directories(imgui PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/external/imgui
    ${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/backends
)
target_link_libraries(imgui PUBLIC SDL3::SDL3)

# 3. Backend Core
add_library(deadlock_core
    src/Vulnerability.cpp
    src/Asset.cpp
    src/Connection.cpp
    src/Network.cpp
    src/SampleNetworks.cpp
    src/AttackAnalyzer.cpp
    src/RiskAssessor.cpp
    src/AttackStrategy.cpp
    src/DefenseSimulator.cpp
)
target_include_directories(deadlock_core PUBLIC include include/deadlock)

# 4. GUI Executable
add_executable(deadlock 
    src/main.cpp
    src/gui/Application.cpp
    src/gui/Theme.cpp
    src/gui/UI.cpp
    src/gui/TitleScreen.cpp
    src/gui/Desktop.cpp
    src/gui/windows/NetworkWindow.cpp
    src/gui/windows/RiskWindow.cpp
    src/gui/windows/AttackerLabWindow.cpp
    src/gui/windows/VulnWindow.cpp
    src/gui/windows/AttackPathsWindow.cpp
    src/gui/windows/PatchCenterWindow.cpp
    src/gui/windows/WhatIfWindow.cpp
    src/gui/windows/SimpleWindows.cpp
)
target_link_libraries(deadlock PRIVATE deadlock_core imgui SDL3::SDL3)

if(WIN32)
    add_custom_command(TARGET deadlock POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL3::SDL3>
        $<TARGET_FILE_DIR:deadlock>
    )
endif()

# 5. Tests (Backend only)
enable_testing()
add_executable(deadlock_tests
    tests/test_main.cpp
    tests/test_foundation.cpp
    tests/test_analysis.cpp
    tests/test_risk_strategy.cpp
    tests/test_defense.cpp
)
target_link_libraries(deadlock_tests PRIVATE deadlock_core)
add_test(NAME deadlock_tests COMMAND deadlock_tests)