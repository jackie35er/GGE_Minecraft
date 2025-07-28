#include "Block.h"

Block::Block(const float x, const float y, const float z) {
    this->position = glm::vec3(x, y, z);
}

Block::Block(const glm::vec3 position) {
    this->position = position;
}

glm::vec3 Block::getPosition() const {
    return this->position;
}

void Block::setPosition(glm::vec3 position) {
    this->position = position;
}

float Block::getX() const {
    return this->position.x;
}

void Block::setX(float x) {
    this->position.x = x;
}

float Block::getY() const {
    return this->position.y;
}

void Block::setY(float y) {
    this->position.y = y;
}

float Block::getZ() const {
    return this->position.z;
}

void Block::setZ(float z) {
    this->position.z = z;
}
