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

enum SceneState {
};

class Scene
{
public:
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