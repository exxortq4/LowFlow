cmake_minimum_required(VERSION 3.16)
project(LowFlow LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Static runtime on Windows for a standalone exe
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# GLFW
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(sdk/glfw)

# ImGui
add_library(imgui STATIC
    sdk/imgui/imgui.cpp
    sdk/imgui/imgui_draw.cpp
    sdk/imgui/imgui_tables.cpp
    sdk/imgui/imgui_widgets.cpp
    sdk/imgui/backends/imgui_impl_glfw.cpp
    sdk/imgui/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC sdk/imgui sdk/imgui/backends)
target_link_libraries(imgui PUBLIC glfw)

# OpenGL
find_package(OpenGL REQUIRED)

# App
add_executable(LowFlow main.cpp src/ui.cpp)
target_include_directories(LowFlow PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(LowFlow PRIVATE imgui glfw OpenGL::GL)

if(MSVC)
    target_link_options(LowFlow PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
endif()

# Auth example
add_executable(example_auth examples/auth.cpp)
target_include_directories(example_auth PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(example_auth PRIVATE imgui glfw OpenGL::GL)

if(MSVC)
    target_link_options(example_auth PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
endif()

# Notes example
add_executable(example_notes examples/notes.cpp)
target_include_directories(example_notes PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(example_notes PRIVATE imgui glfw OpenGL::GL)

if(MSVC)
    target_link_options(example_notes PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
endif()