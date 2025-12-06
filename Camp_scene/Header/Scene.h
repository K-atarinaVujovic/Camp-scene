#ifndef SCENE_H
#define SCENE_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>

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
};

#endif