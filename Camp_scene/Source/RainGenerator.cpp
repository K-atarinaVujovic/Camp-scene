#include "../Header/RainGenerator.h"

RainGenerator::RainGenerator(Shader shader, Texture texture, unsigned int amount)
    : ParticleGenerator(shader, texture, amount, glm::vec2(30.0f, 50.0f)) {

}

void RainGenerator::UpdateParticle(Particle& p, float dt) {
    p.Position -= p.Velocity * dt;
}

void RainGenerator::Update(float dt, glm::vec2 screenSize)
{
    spawnTimer += dt;
    if (spawnTimer >= spawnInterval)
    {
        spawnTimer = 0.0f;
        int unusedParticle = this->firstUnusedParticle();
        this->RespawnParticle(this->particles[unusedParticle], screenSize, glm::vec2(0.0f, 0.0f));
    }

    for (unsigned int i = 0; i < this->amount; ++i)
    {
        Particle& p = this->particles[i];
        if (p.Life > 0.0f)
        {
            UpdateParticle(p, dt);

            // If raindrop goes below screen, mark it dead
            if (p.Position.y <= 0.0f)
                p.Life = 0.0f;
        }
    }
}

void RainGenerator::RespawnParticle(Particle& p, glm::vec2 screenSize, glm::vec2 offset) {
    float xPos = static_cast<float>(rand()) / RAND_MAX * screenSize.x;
    float yPos = screenSize.y;
    p.Position = glm::vec2(xPos, yPos) + offset;
    p.Color = glm::vec4(1.0f);
    p.Life = Life;
    p.Velocity = Velocity;
    p.Size = this->particleSize;
}