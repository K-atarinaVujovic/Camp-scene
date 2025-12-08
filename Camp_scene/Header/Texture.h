#ifndef TEXTURE_H
#define TEXTURE_H

#include <GL/glew.h>
#include <stdlib.h>
#include <iostream>
#include "../Header/stb_image.h"


class Texture
{
public:
    unsigned int ID;
    int TextureWidth;
    int TextureHeight;

    Texture();
    void Generate(const char* filePath);
    void Bind() const;
private:
    void loadImageToTexture(const char* filePath);
};

#endif