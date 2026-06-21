cmake_minimum_required(VERSION 3.20)

project(Pump2D)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenGL REQUIRED)

add_subdirectory(external/imgui)
add_subdirectory(external/glfw)
add_subdirectory(external/glm)

file(GLOB_RECURSE SOURCES

    src/*.cpp

)

add_executable(Pump2D

    ${SOURCES}

    external/glad/src/glad.c

)

target_sources(Pump2D PRIVATE external/tinyfiledialogs/tinyfiledialogs.c)

if (WIN32)
    target_link_libraries(Pump2D PRIVATE comdlg32 ole32)
endif()

target_include_directories(Pump2D PRIVATE

    src

    external/glad/include

    external/stb

    external/imgui

    external/glm

    external/tinyfiledialogs

)

target_link_libraries(Pump2D PRIVATE

    OpenGL::GL

    glfw

    imgui

)