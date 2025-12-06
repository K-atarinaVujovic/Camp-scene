#ifndef SCENEOBJECT_H
#define SCENEOBJECT_H

#include <GL/glew.h>
#include <glm/glm.hpp>

#include "../Header/Texture.h"
#include "../Header/SpriteRenderer.h"


class SceneObject
{
public:
    glm::vec2 Position, Size;
    float Velocity;
    glm::vec3 Color;
    float Rotation;
    bool IsSolid;
    bool Destroyed;
    Texture Sprite;
    // constructor(s)
    SceneObject();
    SceneObject(glm::vec2 pos, glm::vec2 size, Texture sprite, float velocity = 0, glm::vec3 color = glm::vec3(1.0f));
    virtual void Draw(SpriteRenderer& renderer);
};

#endif