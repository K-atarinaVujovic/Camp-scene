#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <string>
#include "../Header/stb_image.h"

int endProgram(std::string message);	
GLFWcursor* loadImageToCursor(const char* filePath);