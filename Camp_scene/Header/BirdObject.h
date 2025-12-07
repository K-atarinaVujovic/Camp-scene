#ifndef BIRDOBJECT_H
#define BIRDOBJECT_H

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>
#include <iostream>
#include <map>

#include "../Header/SceneObject.h"
#include "../Header/Texture.h"

class BirdObject : public SceneObject
{
public:
    std::map<std::string, bool> PathBlocked; // Up, Down, Right, Left
    BirdObject();
    BirdObject(glm::vec2 pos, glm::vec2 size, float velocity, Texture sprite);
    glm::vec2 MoveUp(float dt, std::vector<SceneObject*>& obstacles);
    glm::vec2 MoveDown(float dt, std::vector<SceneObject*>& obstacles);
    glm::vec2 MoveLeft(float dt, std::vector<SceneObject*>& obstacles);
    glm::vec2 MoveRight(float dt, std::vector<SceneObject*>& obstacles);
    void Jump();
    void Update(float dt);

private:
    bool checkCollision(SceneObject& obj, glm::vec2 pos);
};

#endif