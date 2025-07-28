#include <glad/glad.h>
#include <glfw/include/GLFW/glfw3.h>
#include <iostream>
#include <optional>
#include "shader.h"
#include "ShaderType.h"
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

std::optional<GLFWwindow *> initWindow(int width, int height, const char *title, GLFWmonitor *monitor,
                                       GLFWwindow *share);

unsigned int createVertexBufferObject(float vertices[], unsigned int size);

unsigned int createVertexArrayObject(float vertices[], unsigned int size, unsigned int vertexBufferObject);

unsigned int createElementBufferObject(unsigned int indices[], unsigned int size);

void onFrameBufferChange(GLFWwindow *window, int width, int height);

void processInput(GLFWwindow *window);

std::optional<Shader> createDefaultShader();

std::optional<unsigned int> generateTexture(std::string path);

int main(void) {
    float vertices[] = {
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
        0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
        0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,

        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,

        -0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
        -0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, 1.0f, 0.0f,

        0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
        0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
        0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
        0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
        0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f,

        -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 1.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,

        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
        0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 0.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f
    };


    unsigned int indices[] = {
        0, 1, 3,
        1, 2, 3,
        3, 0, 4
    };

    const int SCREEN_HEIGHT = 800;
    const int SCREEN_WIDTH = 800;

    auto window = initWindow(SCREEN_HEIGHT, SCREEN_WIDTH, "LearnOpenGL", NULL, NULL);
    if (!window) {
        return -1;
    }
    std::cout << "window" << std::endl;
    // buffers
    unsigned int vertexBuffer = createVertexBufferObject(vertices, sizeof(vertices));
    unsigned int vertexArray = createVertexArrayObject(vertices, sizeof(vertices), vertexBuffer);
    unsigned int elementBuffer = createElementBufferObject(indices, sizeof(indices));
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *) 0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *) (3 * sizeof(float)));
    glEnableVertexAttribArray(1);


    // shader setup

    auto shader = createDefaultShader();
    std::cout << "shader created" << std::endl;
    if (!shader.has_value()) {
        std::cout << "Problem with Shader";
        return 1;
    }

    //texture
    auto texture = generateTexture("D:\\projects\\C++\\GGE_Minecraft\\src\\gergel.jpg");
    if (!texture.has_value()) {
        std::cout << "Problem with Texture";
        return 2;
    }


    glEnable(GL_DEPTH_TEST);
    while (!glfwWindowShouldClose(*window)) {
        processInput(*window);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);


        glm::mat4 model = glm::mat4(1.0f);
        glm::mat4 view = glm::mat4(1.0f);
        glm::mat4 projection = glm::mat4(1.0f);
        model = glm::rotate(model, (float) glfwGetTime(), glm::vec3(0.5f, 1.0f, 0.0f));
        view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));
        projection = glm::perspective(glm::radians(45.0f), (float) SCREEN_WIDTH / (float) SCREEN_HEIGHT, 0.1f, 100.0f);

        (*shader).setMatrix4("projection", projection);
        // note: currently we set the projection matrix each frame, but since the projection matrix rarely changes it's often best practice to set it outside the main loop only once.
        (*shader).setMatrix4("view", view);
        (*shader).setMatrix4("model", model);
        (*shader).use();

        glBindVertexArray(vertexArray);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, elementBuffer);
        //glDrawElements(GL_TRIANGLES, sizeof(indices), GL_UNSIGNED_INT, 0);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glfwSwapBuffers(*window);

        glfwPollEvents();

        glBindVertexArray(0);
    }

    glfwTerminate();
    return 0;
}

unsigned int createVertexBufferObject(float vertices[], unsigned int size) {
    unsigned int vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);

    return vbo;
}

unsigned int createVertexArrayObject(float vertices[], unsigned int size, unsigned int vertexBufferObject) {
    unsigned int vao;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBufferObject);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);

    return vao;
}

unsigned int createElementBufferObject(unsigned int indices[], unsigned int size) {
    unsigned int ebo;
    glGenBuffers(1, &ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, indices, GL_STATIC_DRAW);

    return ebo;
}


std::optional<GLFWwindow *> initWindow(int width, int height, const char *title, GLFWmonitor *monitor,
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

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return std::nullopt;
    }

    glfwSetFramebufferSizeCallback(window, onFrameBufferChange);

    return std::optional{window};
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

    auto vertexShaderSource = readShaderContent("D:\\projects\\C++\\GGE_Minecraft\\resources\\shaders\\vertex.vert");
    auto fragmentShaderSource = readShaderContent("D:\\projects\\C++\\GGE_Minecraft\\resources\\shaders\\fragment.frag");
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

std::optional<unsigned int> generateTexture(std::string path) {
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
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, imageData);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(imageData);

    return std::optional{texture};
}
