cmake_minimum_required(VERSION 3.31)
project(blackHole)

set(CMAKE_CXX_STANDARD 20)
find_package(OpenGL REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(GLFW REQUIRED glfw3)

add_executable(blackHole main.cpp
        Engine.cpp
        Engine.h
        BlackHole.cpp
        BlackHole.h
        Ray.cpp
        Ray.h)

include_directories(${GLFW_INCLUDE_DIRS})
target_link_libraries(blackHole
        PRIVATE
        ${GLFW_LIBRARIES}
        OpenGL::GL
)