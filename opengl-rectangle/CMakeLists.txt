cmake_minimum_required(VERSION 4.2)
project(opengl_rectangle)

set(CMAKE_CXX_STANDARD 20)

find_package(glad CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

add_executable(opengl_rectangle main.cpp)

target_link_libraries(opengl_rectangle PRIVATE
        glad::glad
        glfw
)
