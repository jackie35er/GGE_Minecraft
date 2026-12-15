#pragma once
#include <glm/glm.hpp>

#include "glad/glad.h"

class Block
{
public:
	explicit Block(const glm::vec3 position) : position(position) {};
	Block(const glm::vec3 position, const unsigned int textureId) : position(position), textureId(textureId) {};
	Block(const float x, const float y, const float z, const unsigned textureId) : Block(glm::vec3(x, y, z), textureId) {};
	Block(const float x, const float y, const float z) : Block(x, y, z, 0) {};
	[[nodiscard]] glm::vec3 getPosition() const;
	void setPosition(glm::vec3 position);
	[[nodiscard]] float getX() const;
	void setX(float x);
	[[nodiscard]] float getY() const;
	void setY(float y);
	[[nodiscard]] float getZ() const;
	void setZ(float z);
	[[nodiscard]] unsigned int getTextureId() const;
	void setTextureId(unsigned int texture_id);

private:
	glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
	unsigned int textureId = 0;
};

