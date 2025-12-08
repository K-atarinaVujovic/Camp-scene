#include "../Header/SmokeObject.h"

SmokeObject::SmokeObject()
    : SceneObject() {
}

SmokeObject::SmokeObject(glm::vec2 pos, glm::vec2 size, float velocity, Texture tex)
    : SceneObject(pos, size, tex, 0.0f) {
}

glm::vec2 SmokeObject::MoveUp(float dt) {
    this->Position.y += this->Velocity * dt;
    return this->Position;
}

void SmokeObject::Update(float dt) {
    MoveUp(dt);

    Color.a -= dt / Lifetime;
    if (Color.a <= 0.0f) {
        Destroyed = true;
    }
}