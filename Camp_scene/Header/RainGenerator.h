#ifndef RAINGENERATOR_H
#define RAINGENERATOR_H
#include <vector>

#include <GL/glew.h>
#include <glm/glm.hpp>

#include "../Header/Shader.h"
#include "../Header/Texture.h"
#include "../Header/SceneObject.h"
#include "../Header/ParticleGenerator.h"

class RainGenerator : public ParticleGenerator
{
public:
    float Life = 5.0f;
    glm::vec2 Velocity = glm::vec2(0.0f, 450.0f);
    glm::vec2 ParticleSize = glm::vec2(30.0f, 50.0f);

    RainGenerator(Shader shader, Texture texture, unsigned int amount);
    void Update(float dt, glm::vec2 screenSize) override;
    void UpdateParticle(Particle& p, float dt) override;
    void RespawnParticle(Particle& p, glm::vec2 screenSize, glm::vec2 offset = glm::vec2(0.0f, 0.0f)) override;
private:
    float spawnTimer = 0.0f;
    float spawnInterval = 0.1f;
};

#endif