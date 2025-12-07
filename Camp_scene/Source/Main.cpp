#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "../Header/Util.h"
#include "../Header/Scene.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

bool Keys[1024]; // or in your Scene

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if(key >= 0 && key < 1024)
    {
        if(action == GLFW_PRESS)
            Keys[key] = true;
        else if(action == GLFW_RELEASE)
            Keys[key] = false;
    }
}

int main()
{
    // Window init
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    int screenWidth;
    int screenHeight;

    // Fullscreen info
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    screenWidth = mode->width;
    screenHeight = mode->height;

    GLFWwindow* window = glfwCreateWindow(screenWidth, screenHeight, "Camp_scene", monitor, NULL);
    if (window == NULL) return endProgram("Prozor nije uspeo da se kreira.");
    glfwMakeContextCurrent(window);

    glfwSetKeyCallback(window, key_callback);

    // Init glew
    if (glewInit() != GLEW_OK) return endProgram("GLEW nije uspeo da se inicijalizuje.");

    // Init Scene
    Scene scene(screenWidth, screenHeight, Keys);
    scene.Init();

    // Using alpha channel
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Background
    glClearColor(0.2f, 0.8f, 0.6f, 1.0f);

    float lastTime = -1;

    // Loop
    while (!glfwWindowShouldClose(window))
    {
        if (Keys[GLFW_KEY_ESCAPE]) {
            glfwTerminate();
            return 0;
        }

        glClear(GL_COLOR_BUFFER_BIT);

        float currentTime = glfwGetTime();
        float dt;
        if (currentTime > lastTime) {
            dt = currentTime - lastTime;
        }
        else {
            dt = 0;
        }
        lastTime = currentTime;

        scene.ProcessInput(dt);
        scene.DoCollisions();
        scene.Update(dt);
        scene.Render();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}