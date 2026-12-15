cmake_minimum_required(VERSION 3.31)
project(GGE_Minecraft)

set(CMAKE_CXX_STANDARD 23)

add_executable(GGE_Minecraft
        src/main.cpp
        include/GGE_Minecraft/render/block/Block.h
        src/render/block/Block.cpp
        src/shader/shader.cpp
        include/GGE_Minecraft/shader/shader.h
        include/GGE_Minecraft/shader/ShaderType.h
        src/glad.c
        include/GGE_Minecraft/render/EntityRenderer.h
        src/render/block/BlockRenderer.cpp
        include/GGE_Minecraft/render/block/BlockRenderer.h
        src/camera/Camera.cpp
        include/GGE_Minecraft/camera/Camera.h

)

target_include_directories(GGE_Minecraft PRIVATE dependencies/glfw)
target_include_directories(GGE_Minecraft PRIVATE dependencies)
target_include_directories(GGE_Minecraft PRIVATE dependencies/glad)
target_include_directories(GGE_Minecraft PRIVATE include)

set(INCLUDE_DIRECTORIES ./include)
include_directories(include)

add_subdirectory(dependencies/glfw)
find_package(OpenGL REQUIRED)

target_link_libraries(GGE_Minecraft glfw)
target_link_libraries(GGE_Minecraft OpenGL::GL)