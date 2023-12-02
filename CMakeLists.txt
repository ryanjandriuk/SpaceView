cmake_minimum_required(VERSION 3.20)
project(SpaceView LANGUAGES CXX)

find_package(OpenGL REQUIRED)

add_executable(SpaceView
    src/main.cpp
    src/Math/CommonMath.cpp
)

target_compile_features(SpaceView PRIVATE cxx_std_20)

target_include_directories(SpaceView PRIVATE src)
target_include_directories(SpaceView SYSTEM PRIVATE
    third_party/eigen
    third_party/glfw/include
)

if(MSVC)
    target_compile_definitions(SpaceView PRIVATE NOMINMAX)
    target_link_libraries(SpaceView PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party/glfw/lib/glfw3.lib)
else()
    find_package(glfw3 REQUIRED)
    target_link_libraries(SpaceView PRIVATE glfw)
endif()

target_link_libraries(SpaceView PRIVATE OpenGL::GL)
