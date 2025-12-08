#include "../Header/SmokeGenerator.h"

float spawnTimer = 0.0f;     
float spawnInterval = 3.5f;

SmokeGenerator::SmokeGenerator(Shader shader, Texture texture, unsigned int amount)
	: ParticleGenerator(shader, texture, amount, glm::vec2(150.0f)) {

}

void SmokeGenerator::UpdateParticle(Particle& p, float dt) {
	p.Position += p.Velocity * dt;
	p.Color.a -= dt * 0.25f;
}

void SmokeGenerator::Update(float dt, SceneObject& object)
{
    spawnTimer += dt;
    if (spawnTimer >= spawnInterval)
    {
        spawnTimer = 0.0f;
        int unusedParticle = this->firstUnusedParticle();
        this->RespawnParticle(this->particles[unusedParticle], object, glm::vec2(0.0f, 0.0f));
    }

    for (unsigned int i = 0; i < this->amount; ++i)
    {
        Particle& p = this->particles[i];
        if (p.Life > 0.0f)
        {
            UpdateParticle(p, dt);
        }
    }
}

void SmokeGenerator::RespawnParticle(Particle& p, SceneObject& object, glm::vec2 offset) {
    glm::vec2 objectCenter = object.Position + object.Size / 2.0f;
    p.Position = glm::vec2(objectCenter.x - ParticleSize.x / 2, objectCenter.y + 50.0f);
    p.Color = glm::vec4(1.0f);
    p.Life = Life;
    p.Velocity = Velocity;
    p.Size = this->particleSize;
}