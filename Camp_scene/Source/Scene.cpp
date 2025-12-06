#include "../Header/Scene.h"

SpriteRenderer* Renderer;

const char* basicVertPath = "Shaders/basic.vert";
const char* basicFragPath = "Shaders/basic.frag";

const char* ntpPath = "Resources/Textures/ntp.jpg";

std::string basicShader = "basicShader";
std::string ntpTex = "ntpTex";

Scene::Scene(unsigned int width, unsigned int height) : Keys(), Width(width), Height(height){

}

Scene::~Scene() {
	delete Renderer;
}

void Scene::Init() {
	initShaders();
	Renderer = new SpriteRenderer(ResourceManager::GetShader(basicShader));
	initTextures();
}

void Scene::Render() {
	Renderer->DrawSprite(ResourceManager::GetTexture(ntpTex), glm::vec2(200.0f), glm::vec2(200.0f, 200.0f));
	Renderer->DrawSprite(ResourceManager::GetTexture(ntpTex), glm::vec2(600.0f), glm::vec2(200.0f, 200.0f));
}

void Scene::initShaders() {
	ResourceManager::LoadShader(basicVertPath, basicFragPath, basicShader);
	ResourceManager::GetShader(basicShader).Use();
	glm::mat4 projection = glm::ortho(0.0f, static_cast<float>(this->Width),
		0.0f, static_cast<float>(this->Height), -1.0f, 1.0f);
	ResourceManager::GetShader(basicShader).SetMatrix4("projection", projection);
}

void Scene::initTextures() {
	ResourceManager::LoadTexture(ntpPath, true, ntpTex);
}