#ifndef BIRDOBJECT_H
#define BIRDOBJECT_H

#include <GL/glew.h>
#include <glm/glm.hpp>

#include "../Header/SceneObject.h"
#include "../Header/Texture.h"

class BirdObject : public SceneObject
{
public:
    glm::vec2 Size = glm::vec2(200.0f);
    BirdObject();
    BirdObject(glm::vec2 pos, glm::vec2 size, float velocity, Texture sprite);
    glm::vec2 MoveUp(float dt, bool canMove = true);
    glm::vec2 MoveDown(float dt, bool canMove = true);
    glm::vec2 MoveLeft(float dt, bool canMove = true);
    glm::vec2 MoveRight(float dt, bool canMove = true);
};

#endif