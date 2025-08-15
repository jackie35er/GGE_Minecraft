cmake_minimum_required(VERSION 3.31)
project(GGE_Minecraft)

set(CMAKE_CXX_STANDARD 23)


add_executable(GGE_Minecraft
        src/main.cpp
        src/Block.h
        src/Block.cpp
        src/shader.cpp
        src/shader.h
        src/ShaderType.h
        src/glad.c
        src/render/EntityRenderer.h
        src/render/block/BlockRenderer.cpp
        src/render/block/BlockRenderer.h
)

target_include_directories(GGE_Minecraft PRIVATE dependencies/glfw)
target_include_directories(GGE_Minecraft PRIVATE dependencies)
target_include_directories(GGE_Minecraft PRIVATE dependencies/glad)

add_subdirectory(dependencies/glfw)
find_package(OpenGL REQUIRED)

target_link_libraries(GGE_Minecraft glfw)
target_link_libraries(GGE_Minecraft OpenGL::GL)