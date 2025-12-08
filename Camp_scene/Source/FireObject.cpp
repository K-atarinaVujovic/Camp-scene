#include "../Header/FireObject.h"

float smokeTimer = 0.0f;
float smokeInterval = 1.0f;
float frameTimer = 0.0f;
float frameInterval = 0.5f;
int currentFlame = 0;

FireObject::FireObject()
    : SceneObject() {
}

FireObject::FireObject(glm::vec2 pos, glm::vec2 size, std::vector<Texture> textures)
    : SceneObject(pos, size, textures[0], 0.0f), flameFrames(textures) {
    FlameSize = size;
}

void FireObject::Update(float dt) {
    frameTimer += dt;
    if (frameTimer >= frameInterval) {
        frameTimer = 0.0f;
        currentFlame = (currentFlame + 1) % flameFrames.size();
        this->Sprite = flameFrames[currentFlame];
    }
}

void FireObject::Draw(SpriteRenderer& renderer) {
    Texture logsTex = ResourceManager::GetTexture("logs");

    renderer.DrawSprite(logsTex, this->Position, this->Size);
    renderer.DrawSprite(this->Sprite, this->Position, this->FlameSize);
}

void FireObject::SendSmoke() {

}