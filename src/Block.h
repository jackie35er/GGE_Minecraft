#pragma once
#include <glm/glm.hpp>

class Block
{
	glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);


public:
	Block(float x, float y, float z);
	explicit Block(glm::vec3 position);
	[[nodiscard]] glm::vec3 getPosition() const;
	void setPosition(glm::vec3 position);
	[[nodiscard]] float getX() const;
	void setX(float x);
	[[nodiscard]] float getY() const;
	void setY(float y);
	[[nodiscard]] float getZ() const;
	void setZ(float z);
};

