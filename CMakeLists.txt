cmake_minimum_required(VERSION 3.20)
project(SpaceView LANGUAGES C CXX)

find_package(OpenGL REQUIRED)

add_executable(SpaceView
    src/main.cpp
    third_party/glad/src/glad.c
)

target_compile_features(SpaceView PRIVATE cxx_std_20)

target_compile_definitions(SpaceView PRIVATE SPACEVIEW_SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/shaders")

target_include_directories(SpaceView SYSTEM PRIVATE
    third_party/glad/include
    third_party/glfw/include
)

if(MSVC)
    target_compile_definitions(SpaceView PRIVATE NOMINMAX)
    target_link_libraries(SpaceView PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party/glfw/lib/glfw3.lib)
    target_link_options(SpaceView PRIVATE $<$<CONFIG:Debug>:/NODEFAULTLIB:MSVCRT>)
else()
    find_package(glfw3 REQUIRED)
    target_link_libraries(SpaceView PRIVATE glfw)
endif()

target_link_libraries(SpaceView PRIVATE OpenGL::GL)
