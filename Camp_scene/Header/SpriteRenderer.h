#ifndef SPRITE_RENDERER_H
#define SPRITE_RENDERER_H

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "../Header/Texture.h"
#include "../Header/Shader.h"


class SpriteRenderer
{
public:
	SpriteRenderer(Shader& shader);
	~SpriteRenderer();
	void DrawSprite(Texture& texture, glm::vec2 position, glm::vec2 size = glm::vec2(10.0f, 10.0f), float rotate = 0.0f, glm::vec4 color = glm::vec4(1.0f), bool repeatX = false, bool repeatY = false, glm::vec2 scale = glm::vec2(1.0));
private:
	Shader shader;
	unsigned int quadVAO;
	void initRenderData();
};

#endif