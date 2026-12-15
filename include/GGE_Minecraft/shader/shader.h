#pragma once
#include <fstream>
#include <vector>
#include <optional>
#include <glm/glm.hpp>

#include "./ShaderType.h"

class Shader {
    unsigned int glProgramId;

public:
    explicit Shader(unsigned int glProgramId);
    void use() const;
    void setBool(const std::string& name, bool value) const;
    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setMatrix4(const std::string& name, glm::mat4 value) const;
    [[nodiscard]] unsigned int getId() const;
};


[[nodiscard]] const char * readShaderContent(const char* filename);

[[nodiscard]] std::optional<unsigned int> createGLShader(const char*& source, ShaderType shaderType);

[[nodiscard]] std::optional<unsigned int> createShaderProgram(unsigned int vertexShader, unsigned int fragmentShader);

[[nodiscard]] std::optional<Shader> createShader(const std::vector<unsigned int> &shaderIds);

