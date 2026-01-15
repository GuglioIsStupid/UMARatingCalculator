cmake_minimum_required(VERSION 3.20)
project(skill_ui LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(external/SDL)

add_library(imgui STATIC
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_widgets.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/backends/imgui_impl_sdl3.cpp
    external/imgui/backends/imgui_impl_opengl3.cpp
)

target_include_directories(imgui PUBLIC
    external/imgui
    external/imgui/backends
)

target_link_libraries(imgui PUBLIC SDL3::SDL3)

add_executable(skill_ui
    src/main.cpp
    src/skill_ui.cpp
    src/skill_calc.cpp
)

add_library(glad STATIC
    external/glad/src/glad.c
)

target_include_directories(glad PUBLIC
    external/glad/include
)

target_include_directories(skill_ui PRIVATE
    src
)

target_link_libraries(skill_ui PRIVATE
    imgui
    SDL3::SDL3
    glad
)

target_compile_options(skill_ui PRIVATE /utf-8)

find_package(OpenGL REQUIRED)
target_link_libraries(skill_ui PRIVATE OpenGL::GL)
