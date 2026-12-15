//
// Created by jackie35er on 29.07.2025.
//

#ifndef ENTITYRENDERER_H
#define ENTITYRENDERER_H


template<typename ENTITY>

class EntityRenderer {
public:
    virtual ~EntityRenderer() = default;

    virtual void render(ENTITY entity) = 0;
};
#endif //ENTITYRENDERER_H
