#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "../Header/Util.h"
#include "../Header/Scene.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include "../Header/stb_image.h"

bool Keys[1024];
GLFWcursor* cursor;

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

    int screenWidth = 800;
    int screenHeight = 800;

    // Fullscreen info
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    screenWidth = mode->width;
    screenHeight = mode->height;

    // Create window
    GLFWwindow* window = glfwCreateWindow(screenWidth, screenHeight, "Camp_scene", monitor, NULL);
    if (window == NULL) return endProgram("Prozor nije uspeo da se kreira.");
    glfwMakeContextCurrent(window);

    // Callbacks
    glfwSetKeyCallback(window, key_callback);

    // Cursor
    cursor = loadImageToCursor("Resources/Textures/cursor.png");
    glfwSetCursor(window, cursor);

    // Init glew
    if (glewInit() != GLEW_OK) return endProgram("GLEW nije uspeo da se inicijalizuje.");

    // Init Scene
    Scene scene(screenWidth, screenHeight, Keys);
    scene.Init();

    glfwSetWindowUserPointer(window, &scene);

    // Set GLFW mouse callback
    glfwSetMouseButtonCallback(window, [](GLFWwindow* window, int button, int action, int mods)
        {
            // Retrieve your scene pointer stored as user pointer
            Scene* scene = static_cast<Scene*>(glfwGetWindowUserPointer(window));
            if (scene) scene->OnMouseClick(button, action, mods);
        });

    // Using alpha channel
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Background
    glClearColor(0.2f, 0.8f, 0.6f, 1.0f);

    float lastTime = -1;

    // Loop
    while (!glfwWindowShouldClose(window))
    {
        double initFrameTime = glfwGetTime();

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

        while (glfwGetTime() - initFrameTime < 1 / 75.0) {}
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}