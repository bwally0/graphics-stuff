cmake_minimum_required(VERSION 3.20)
project(graphics_stuff LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glad REQUIRED)

add_executable(${PROJECT_NAME} 
    src/main.cpp
    src/Mesh.cpp
    src/Shader.cpp
)
include_directories(${CMAKE_SOURCE_DIR}/include)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        glfw
        glad::glad
        OpenGL::GL
)