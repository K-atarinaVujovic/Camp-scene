#include "../Header/SpriteRenderer.h"

SpriteRenderer::SpriteRenderer(Shader& shader) {
	this->shader = shader;
	initRenderData();
}

SpriteRenderer::~SpriteRenderer() {
	glDeleteVertexArrays(1, &this->quadVAO);
}


void SpriteRenderer::DrawSprite(Texture& texture, glm::vec2 position, glm::vec2 size, float rotate, glm::vec4 color, bool repeatX, bool repeatY, glm::vec2 scale) {
	this->shader.Use();
	glm::mat4 model = glm::mat4(1.0f);

	// Translate
	model = glm::translate(model, glm::vec3(position, 0.0f));

	// Rotate
	model = glm::translate(model, glm::vec3(0.5f * size.x, 0.5f * size.y, 0.0f));
	model = glm::rotate(model, glm::radians(rotate), glm::vec3(0.0f, 0.0f, 1.0f));
	model = glm::translate(model, glm::vec3(-0.5f * size.x, -0.5f * size.y, 0.0f));

	// Scale
	model = glm::scale(model, glm::vec3(scale.x * size.x, scale.y * size.y, 1.0f));

	this->shader.SetMatrix4("model", model);
	this->shader.SetVector4f("spriteColor", color);

	glActiveTexture(GL_TEXTURE0);
	texture.Bind();

	glm::vec2 repeatScale = glm::vec2(1.0f);
	glm::vec2 texScale = size / glm::vec2(texture.TextureWidth, texture.TextureHeight);

	if (repeatX) {
		repeatScale.x = texScale.x;
	}
	if (repeatY) {
		repeatScale.y = texScale.y;
	}

	this->shader.SetVector2f("repeatScale", repeatScale);


	glBindVertexArray(this->quadVAO);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	// Unbind
	glBindVertexArray(0);
}

void SpriteRenderer::initRenderData() {
	unsigned int VBO;
	float vertices[] = {
		0.0f, 1.0f, 0.0f, 1.0f, // up left
		1.0f, 0.0f, 1.0f, 0.0f, // down right
		0.0f, 0.0f, 0.0f, 0.0f, // down left

		0.0f, 1.0f, 0.0f, 1.0f, // up left
		1.0f, 1.0f, 1.0f, 1.0f, // up right
		1.0f, 0.0f, 1.0f, 0.0f // down right
	};

	glGenVertexArrays(1, &this->quadVAO);
	glGenBuffers(1, &VBO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindVertexArray(this->quadVAO);
	// Position
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
	// Unbind
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}