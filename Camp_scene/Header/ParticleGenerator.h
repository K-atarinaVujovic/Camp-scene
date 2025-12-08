#ifndef PARTICLE_GENERATOR_H
#define PARTICLE_GENERATOR_H
#include <vector>

#include <GL/glew.h>
#include <glm/glm.hpp>

#include "../Header/Shader.h"
#include "../Header/Texture.h"
#include "../Header/SceneObject.h"

struct Particle {
    glm::vec2 Position, Velocity;
    glm::vec4 Color;
    float     Life;
    glm::vec2 Size;

    Particle() : Position(0.0f), Velocity(0.0f), Color(1.0f), Life(0.0f), Size(1.0f) {}
};

class ParticleGenerator
{
public:
    ParticleGenerator(Shader shader, Texture texture, unsigned int amount, glm::vec2 particleSize);
    virtual void Update(float dt, SceneObject& object, unsigned int newParticles, glm::vec2 offset = glm::vec2(0.0f, 0.0f));
    virtual void Update(float dt, SceneObject& object) {};
    virtual void Update(float dt, glm::vec2 screenSize) {}
    void Draw();
    virtual void UpdateParticle(Particle& p, float dt) {}
    virtual void RespawnParticle(Particle& particle, SceneObject& object, glm::vec2 offset = glm::vec2(0.0f, 0.0f)) {}
    virtual void RespawnParticle(Particle& particle, glm::vec2 screenSize, glm::vec2 offset = glm::vec2(0.0f, 0.0f)) {}
    glm::vec2 particleSize;
    std::vector<Particle> particles;
    unsigned int amount;
    unsigned int firstUnusedParticle();
private:
    Shader shader;
    Texture texture;
    unsigned int VAO;
    void init();
    //void respawnParticle(Particle& particle, SceneObject& object, glm::vec2 offset = glm::vec2(0.0f, 0.0f));
};

#endif