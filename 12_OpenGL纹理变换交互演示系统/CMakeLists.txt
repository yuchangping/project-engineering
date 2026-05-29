cmake_minimum_required(VERSION 3.24)

project(OpenGLTransformTexture LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
)

FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG v2.0.8
    SOURCE_SUBDIR cmake
)

FetchContent_MakeAvailable(glfw glad)

glad_add_library(glad_gl_core_33 REPRODUCIBLE API gl:core=3.3)

add_executable(OpenGLTransformTexture
    src/main.cpp
)

target_include_directories(OpenGLTransformTexture PRIVATE
    third_party
)

target_link_libraries(OpenGLTransformTexture PRIVATE
    glfw
    glad_gl_core_33
)
