#ifndef SMOKEOBJECT_H
#define SMOKEOBJECT_H

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>
#include <iostream>
#include <map>

#include "../Header/SceneObject.h"
#include "../Header/Texture.h"
#include "../Header/ResourceManager.h"
#include "../Header/SpriteRenderer.h"

class SmokeObject : public SceneObject
{
public:
    float Lifetime = 2.0f;

    SmokeObject();
    SmokeObject(glm::vec2 pos, glm::vec2 size, float velocity, Texture tex);
    glm::vec2 MoveUp(float dt);
    void Update(float dt);
    //void Draw(SpriteRenderer& renderer) override;
};

#endif