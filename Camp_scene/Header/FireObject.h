#ifndef FIREOBJECT_H
#define FIREOBJECT_H

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>
#include <iostream>
#include <map>
#include <vector>

#include "../Header/SceneObject.h"
#include "../Header/Texture.h"
#include "../Header/ResourceManager.h"
#include "../Header/SpriteRenderer.h"

class FireObject : public SceneObject
{
public:
    std::vector<Texture> flameFrames;
    glm::vec2 FlameSize;
    bool SendingSmoke = false;

    FireObject();
    FireObject(glm::vec2 pos, glm::vec2 size, std::vector<Texture> textures);
    void Update(float dt);
    void Draw(SpriteRenderer& renderer) override;
    void SendSmoke();
};

#endif