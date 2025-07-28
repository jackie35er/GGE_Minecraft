#include "shader.h"

#include <iostream>

#include "ShaderType.h"
#include "glad/glad.h"
#include "glm/gtc/type_ptr.hpp"

const char* readShaderContent(const char* filename) {

	FILE* file = fopen(filename, "r");
	if (file == nullptr) {
		std::cerr << "FILE NOT FOUND";
		return nullptr;
	}
	fseek(file, 0, SEEK_END);
	const size_t size = ftell(file);
	const auto content = new char[size];
	rewind(file);
	const auto result = fread(content, sizeof(char), size, file);
	content[result] = '\0';

	return content;
}

std::optional<unsigned int> createGLShader(const char*& source, ShaderType shaderType) {
	auto shader = glCreateShader(shaderType);
	glShaderSource(shader, 1, &source, nullptr);
	glCompileShader(shader);

	int success;
	char infoLog[512];
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(shader, 512, nullptr, infoLog);
		std::cerr << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
		return std::nullopt;
	}

	return std::optional<unsigned int>{shader};
}

std::optional<unsigned int> createShaderProgram(const unsigned int vertexShader, const unsigned int fragmentShader) {
	auto shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);

	int success;
	char infoLog[512];
	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
	if (!success) {
		glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
		std::cerr << "ERROR::PROGRAMM::SHADER_LINKING_FAILED\n" << infoLog << std::endl;
		return std::nullopt;
	}

	return std::optional{shaderProgram};
}

std::optional<Shader> createShader(const std::vector<unsigned int> &shaderIds) {
	const auto shaderProgramId = glCreateProgram();

	for (const auto shaderId: shaderIds) {
		glAttachShader(shaderProgramId, shaderId);
	}

	glLinkProgram(shaderProgramId);
	int success;
	char infoLog[512];
	glGetProgramiv(shaderProgramId, GL_LINK_STATUS, &success);
	if (!success) {
		glGetProgramInfoLog(shaderProgramId, 512, nullptr, infoLog);
		std::cerr << "ERROR::PROGRAMM::SHADER_LINKING_FAILED\n" << infoLog << std::endl;
		return std::nullopt;
	}

	return std::optional{Shader(shaderProgramId)};
}

Shader::Shader(const unsigned int glProgramId) {
	this->glProgramId = glProgramId;
}

unsigned int Shader::getId() const {
	return this->glProgramId;
}

void Shader::use() const {
	glUseProgram(this->glProgramId);
}

void Shader::setBool(const std::string& name, const bool value) const {
	glUniform1i(glGetUniformLocation(this->glProgramId, name.c_str()), static_cast<int>(value));
}

void Shader::setInt(const std::string& name, const int value) const {
	glUniform1i(glGetUniformLocation(this->glProgramId, name.c_str()), value);
}

void Shader::setFloat(const std::string& name, const float value) const {
	glUniform1i(glGetUniformLocation(this->glProgramId, name.c_str()), value);
}

void Shader::setMatrix4(const std::string& name, glm::mat4 value) const {
	glUniformMatrix4fv(glGetUniformLocation(this->glProgramId, name.c_str()),1,GL_FALSE, glm::value_ptr(value));
}