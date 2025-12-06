#include "../Header/Scene.h"

SpriteRenderer* Renderer;

const char* basicVertPath = "Shaders/basic.vert";
const char* basicFragPath = "Shaders/basic.frag";

const char* ntpPath = "Resources/Textures/ntp.jpg";

std::string basicShader = "basicShader";
std::string ntpTex = "ntpTex";

BirdObject *Bird;

Scene::Scene(unsigned int width, unsigned int height, bool keys[]) : Keys(keys), Width(width), Height(height) {

}

Scene::~Scene() {
	delete Renderer;
}

void Scene::Init() {
	initShaders();
	Renderer = new SpriteRenderer(ResourceManager::GetShader(basicShader));
	initTextures();
	initObjects();
}

void Scene::Render() {
	Bird->Draw(*Renderer);
}

void Scene::ProcessInput(float dt) {
	if (this->Keys[GLFW_KEY_UP]) {
		Bird->MoveUp(dt);
	}
	if (this->Keys[GLFW_KEY_DOWN]) {
		Bird->MoveDown(dt);
	}
	if (this->Keys[GLFW_KEY_LEFT]) {
		Bird->MoveLeft(dt);
	}
	if (this->Keys[GLFW_KEY_RIGHT]) {
		Bird->MoveRight(dt);
	}
}

void Scene::Update(float dt) {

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

void Scene::initObjects() {
	glm::vec2 birdPosition = glm::vec2(200.f);
	glm::vec2 birdSize = glm::vec2(100.0f);
	float birdVelocity = 50.0f;
	Bird = new BirdObject(birdPosition, birdSize, birdVelocity, ResourceManager::GetTexture(ntpTex));
}