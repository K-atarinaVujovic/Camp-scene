#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "../Header/Util.h"
#include "../Header/Shader.h"
#include "../Header/Texture.h"
#include "../Header/SpriteRenderer.h"
#include <glm/glm.hpp>

const char* basicVertPath = "Shaders/basic.vert";
const char* basicFragPath = "Shaders/basic.frag";
const char* ntpPath = "Resources/Textures/ntp.jpg";

const int screenWidth = 800;
const int screenHeight = 800;

// Main fajl funkcija sa osnovnim komponentama OpenGL programa
int main()
{
    // Window init
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(screenWidth, screenHeight, "Kostur", NULL, NULL);
    if (window == NULL) return endProgram("Prozor nije uspeo da se kreira.");
    glfwMakeContextCurrent(window);

    // Init glew
    if (glewInit() != GLEW_OK) return endProgram("GLEW nije uspeo da se inicijalizuje.");

    Shader ntp;
    ntp.Compile(basicVertPath, basicFragPath);
    Texture ntpTex;
    ntpTex.Generate(ntpPath);
    SpriteRenderer spriteRenderer(ntp);

    ntp.Use();
    glm::mat4 projection = glm::ortho(0.0f, static_cast<float>(screenWidth),
        0.0f, static_cast<float>(screenHeight), -1.0f, 1.0f);
    ntp.SetMatrix4("projection", projection);

    // Using alpha channel
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Background
    glClearColor(0.2f, 0.8f, 0.6f, 1.0f);

    // Loop
    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT);

        spriteRenderer.DrawSprite(ntpTex, glm::vec2(200.0f, 200.0f), glm::vec2(100.0f, 100.0f));
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}