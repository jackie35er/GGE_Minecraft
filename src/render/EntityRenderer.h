//
// Created by jackie35er on 29.07.2025.
//

#ifndef ENTITYRENDERER_H
#define ENTITYRENDERER_H


template <typename ENTITY>

class EntityRenderer {
public:
    virtual ~EntityRenderer() = default;
    virtual void render(ENTITY entity);

};

template<typename ENTITY>
void EntityRenderer<ENTITY>::render(ENTITY entity) {
}


#endif //ENTITYRENDERER_H
