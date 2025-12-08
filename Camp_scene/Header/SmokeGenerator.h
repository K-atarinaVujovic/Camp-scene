#ifndef SMOKEGENERATOR_H
#define SMOKEGENERATOR_H
#include <vector>

#include <GL/glew.h>
#include <glm/glm.hpp>

#include "../Header/Shader.h"
#include "../Header/Texture.h"
#include "../Header/SceneObject.h"
#include "../Header/ParticleGenerator.h"

class SmokeGenerator: public ParticleGenerator
{
public:
    float Life = 10.0f;
    glm::vec2 Velocity = glm::vec2(0.0f, 50.0f);
    glm::vec2 ParticleSize = glm::vec2(150.0f);

    SmokeGenerator(Shader shader, Texture texture, unsigned int amount);
    void Update(float dt, SceneObject& object) override;
    void UpdateParticle(Particle& p, float dt) override;
    void RespawnParticle(Particle& p, SceneObject& object, glm::vec2 offset = glm::vec2(0.0f, 0.0f)) override;
private:
    float spawnTimer = 0.0f;
    float spawnInterval = 3.5f;
};

#endif