#ifndef SCENE_H
#define SCENE_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "../Header/SpriteRenderer.h"
#include "../Header/ResourceManager.h"
//#include "../Header/Shader.h"

// Represents the current state of the game
//enum GameState {
//    GAME_ACTIVE,
//    GAME_MENU,
//    GAME_WIN
//};

class Scene
{
public:
    bool Keys[1024];
    unsigned int Width, Height;
    Scene(unsigned int width, unsigned int height);
    ~Scene();
    void Init();
    void ProcessInput(float dt);
    void Update(float dt);
    void Render();

private:
    void initShaders();
    void initTextures();
};

#endif