#ifndef SCENE_H
#define SCENE_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>

#include "../Header/SpriteRenderer.h"
#include "../Header/ResourceManager.h"
#include "../Header/SceneObject.h"
#include "../Header/BirdObject.h"
#include "../Header/FireObject.h"
#include "../Header/ParticleGenerator.h"
#include "../Header/SmokeGenerator.h"
#include "../Header/RainGenerator.h"

enum SceneState {
};

class Scene
{
public:
    bool IsStorming = false;
    bool IsRaining = false;

    bool IsFlashing = false;
    float FlashTimer = 0.0f;
    int FlashCount = 0;
    const int MaxFlashes = 8;
    float StormDelay = 3.0f;
    float StormTimer = 0.0f;

    const float FireSquishFactor = 0.0f;
    const float FireSquishSpeed = 25.0f;

    std::vector<SceneObject*> Obstacles;
    bool *Keys;
    unsigned int Width, Height;
    Scene(unsigned int width, unsigned int height, bool keys[]);
    ~Scene();
    void Init();
    void ProcessInput(float dt);
    void Update(float dt);
    void Render();
    void DoCollisions();
    void OnMouseClick(int button, int action, int mods);
    void StormCutscene();
private:
    void initShaders();
    void initTextures();
    void initObjects();
    void initParticles();
    void drawBackgrounds();
    bool checkCollision(SceneObject& bird, SceneObject& so);
    glm::vec2 getNormalizedSizeWidth(const Texture& tex, float scale);
    glm::vec2 getNormalizedSizeHeight(const Texture& tex, float scale);
};

#endif