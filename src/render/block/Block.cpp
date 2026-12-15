#include "GGE_Minecraft/render/block/Block.h"

glm::vec3 Block::getPosition() const {
    return this->position;
}

void Block::setPosition(const glm::vec3 position) {
    this->position = position;
}

float Block::getX() const {
    return this->position.x;
}

void Block::setX(const float x) {
    this->position.x = x;
}

float Block::getY() const {
    return this->position.y;
}

void Block::setY(const float y) {
    this->position.y = y;
}

float Block::getZ() const {
    return this->position.z;
}

void Block::setZ(const float z) {
    this->position.z = z;
}

unsigned int Block::getTextureId() const {
    return textureId;
}

void Block::setTextureId(const unsigned int texture_id) {
    textureId = texture_id;
}
