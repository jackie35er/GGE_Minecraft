#include <glad/glad.h>
#include <glfw/include/GLFW/glfw3.h>
#include <iostream>
#include <optional>
#include "../include/GGE_Minecraft/shader/shader.h"
#include "ShaderType.h"
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include "../include/GGE_Minecraft/render/block/Block.h"
#include "../include/GGE_Minecraft/render/block/BlockRenderer.h"

std::optional<GLFWwindow *> initWindow(int width, int height, const char *title, GLFWmonitor *monitor,
                                       GLFWwindow *share);

unsigned int createVertexBufferObject(float vertices[], unsigned int size);

unsigned int createVertexArrayObject(float vertices[], unsigned int size, unsigned int vertexBufferObject);

unsigned int createElementBufferObject(unsigned int indices[], unsigned int size);

void onFrameBufferChange(GLFWwindow *window, int width, int height);

void processInput(GLFWwindow *window);

std::optional<Shader> createDefaultShader();

std::optional<unsigned int> generateTexture(const std::string &path);

void* gladLoader(const char* name);

int main() {
    constexpr int SCREEN_HEIGHT = 800;
    constexpr int SCREEN_WIDTH = 800;

    const auto window = initWindow(SCREEN_HEIGHT, SCREEN_WIDTH, "LearnOpenGL", nullptr, nullptr);
    if (!window) {
        return -1;
    }

    // shader setup
    const auto shader = createDefaultShader();
    if (!shader.has_value()) {
        std::cout << "Problem with Shader";
        return 1;
    }
    shader->use();

    //texture
    const auto texture = generateTexture(R"(D:\projects\C++\GGE_Minecraft\src\gergel.jpg)");
    if (!texture.has_value()) {
        std::cout << "Problem with Texture";
        return 2;
    }

    const auto projection = glm::perspective(glm::radians(45.0f),
                                             static_cast<float>(SCREEN_WIDTH) / static_cast<float>(SCREEN_HEIGHT), 0.1f,
                                             100.0f);
    constexpr auto view = glm::mat4(1.0f);
    auto model = glm::mat4(1.0f);

    glEnable(GL_DEPTH_TEST);
    const Block block{-1, 0, -5, texture.value()};
    const Block block2{1, 0, -3};
    auto blockRenderer = BlockRenderer();
    while (!glfwWindowShouldClose(*window)) {
        processInput(*window);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

        model = glm::rotate(model, static_cast<float>(0.01), glm::vec3(0.5f, 1.0f, 0.0f));

        shader->setMatrix4("model", model);
        shader->setMatrix4("projection", projection);

        shader->setMatrix4("view", glm::translate(view, block.getPosition()));
        blockRenderer.render(block);

        shader->setMatrix4("view", glm::translate(view, block2.getPosition()));
        blockRenderer.render(block2);

        glfwSwapBuffers(*window);

        glfwPollEvents();

        glBindVertexArray(0);
    }

    glfwTerminate();
    return 0;
}

std::optional<GLFWwindow *> initWindow(const int width, const int height, const char *title, GLFWmonitor *monitor,
                                       GLFWwindow *share) {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return std::nullopt;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    auto window = glfwCreateWindow(width, height, title, monitor, share);
    if (!window) {
        glfwTerminate();
        std::cerr << "Failed to initialize window" << std::endl;
        return std::nullopt;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader(gladLoader)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return std::nullopt;
    }

    glfwSetFramebufferSizeCallback(window, onFrameBufferChange);

    return std::optional{window};
}

void* gladLoader(const char* name)
{
    const GLFWglproc proc = glfwGetProcAddress(name);

    void* result = nullptr;
    static_assert(sizeof(result) == sizeof(proc));

    std::memcpy(&result, &proc, sizeof(result));
    return result;
}

void onFrameBufferChange(GLFWwindow *window, const int width, const int height) {
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE)) {
        glfwSetWindowShouldClose(window, true);
    }
}

std::optional<Shader> createDefaultShader() {
    auto vertexShaderSource = readShaderContent(R"(D:\projects\C++\GGE_Minecraft\resources\shaders\vertex.vert)");
    auto fragmentShaderSource = readShaderContent(R"(D:\projects\C++\GGE_Minecraft\resources\shaders\fragment.frag)");
    const auto vertexShader = createGLShader(vertexShaderSource, VERTEX);
    if (!vertexShader) {
        std::cout << "vertexShader not found" << std::endl;
        return std::nullopt;
    }
    const auto fragmentShader = createGLShader(fragmentShaderSource, FRAGMENT);
    if (!fragmentShader) {
        return std::nullopt;
    }

    const auto shader = createShader({*vertexShader, *fragmentShader});
    if (!shader) {
        return std::nullopt;
    }
    glDeleteShader(*vertexShader);
    glDeleteShader(*fragmentShader);
    return shader;
}

std::optional<unsigned int> generateTexture(const std::string &path) {
    stbi_set_flip_vertically_on_load(true);
    int width, height, nrChannels;
    unsigned char *imageData = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);

    if (imageData == nullptr) {
        std::cout << "couldnt Read image" << "\n" << path;
        return std::nullopt;
    }
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    unsigned int texture;
    glGenTextures(1, &texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, imageData);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(imageData);

    return std::optional{texture};
}
