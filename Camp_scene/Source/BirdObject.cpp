#include "../Header/BirdObject.h"


BirdObject::BirdObject()
    : SceneObject(){
}

BirdObject::BirdObject(glm::vec2 pos, glm::vec2 size, float velocity, Texture sprite)
    : SceneObject(pos, size, sprite, velocity) {
}

glm::vec2 BirdObject::MoveUp(float dt, bool canMove) {
    if (canMove) {
        float velocity = this->Velocity * dt;
        this->Position.y += velocity;
    }

    return this->Position;
}
glm::vec2 BirdObject::MoveDown(float dt, bool canMove) {
    if (canMove) {
        float velocity = this->Velocity * dt;
        this->Position.y -= velocity;
    }

    return this->Position;
}
glm::vec2 BirdObject::MoveLeft(float dt, bool canMove) {
    if (canMove) {
        float velocity = this->Velocity * dt;
        this->Position.x -= velocity;
    }

    return this->Position;
}
glm::vec2 BirdObject::MoveRight(float dt, bool canMove) {
    if (canMove) {
        float velocity = this->Velocity * dt;
        this->Position.x += velocity;
    }

    return this->Position;
}
