//
// Created by jackie35er on 29.07.2025.
//

#ifndef BLOCKRENDERER_H
#define BLOCKRENDERER_H
#include "../EntityRenderer.h"
#include "../../Block.h"


class BlockRenderer final : EntityRenderer<Block> {
public:
    explicit BlockRenderer();

    void render(Block block) override;

private:
    unsigned int vertexBuffer{};
    unsigned int vertexArray{};
    unsigned int elementBuffer{};
};

constexpr float BLOCK_VERTICES[] = {
    0.0f, 0.0f, 0.0f, 1.0, 1.0,
    1.0f, 0.0f, 0.0f, 1.0, 0.0,
    1.0f, 1.0f, 0.0f, 0.0, 0.0,
    0.0f, 1.0f, 0.0f, 0.0, 1.0,
    0.0f, 0.0f, 1.0f, 1.0, 1.0,
    1.0f, 0.0f, 1.0f, 1.0, 0.0,
    1.0f, 1.0f, 1.0f, 0.0, 0.0,
    0.0f, 1.0f, 1.0f, 0.0, 1.0,
};

const unsigned int INDEXES[] = {
    0, 1, 3, 3, 1, 2,
    1, 5, 2, 2, 5, 6,
    5, 4, 6, 6, 4, 7,
    4, 0, 7, 7, 0, 3,
    3, 2, 7, 7, 2, 6,
    4, 5, 0, 0, 5, 1
};

#endif //BLOCKRENDERER_H
