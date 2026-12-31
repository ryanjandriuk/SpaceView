cmake_minimum_required(VERSION 3.20)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
project(SpaceView LANGUAGES C CXX)

include(FetchContent)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(glfw
    URL https://github.com/glfw/glfw/releases/download/3.4/glfw-3.4.zip
    URL_HASH SHA256=b5ec004b2712fd08e8861dc271428f048775200a2df719ccf575143ba749a3e9
)
FetchContent_MakeAvailable(glfw)

find_package(OpenGL REQUIRED)

add_executable(SpaceView
    src/app.cpp
    src/camera.cpp
    src/main.cpp
    src/renderer.cpp
    src/shader_library.cpp
    src/tables.cpp
    third_party/glad/src/glad.c
)

target_compile_features(SpaceView PRIVATE cxx_std_20)

target_compile_definitions(SpaceView PRIVATE SPACEVIEW_SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/shaders")

target_include_directories(SpaceView SYSTEM PRIVATE third_party/glad/include)

if(WIN32)
    target_compile_definitions(SpaceView PRIVATE NOMINMAX)
endif()

target_link_libraries(SpaceView PRIVATE glfw OpenGL::GL ${CMAKE_DL_LIBS})
