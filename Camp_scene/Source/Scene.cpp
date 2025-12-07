#include "../Header/Scene.h"

SpriteRenderer* Renderer;

const char* basicVertPath = "Shaders/basic.vert";
const char* basicFragPath = "Shaders/basic.frag";

const char* ntpPath = "Resources/Textures/ntp.jpg";

std::string basicShader = "basicShader";
std::string ntpTex = "ntpTex";

BirdObject *Bird;
SceneObject* something;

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
	std::cout << "Bird bottom left: " << Bird->Position.x << ", " << Bird->Position.y << std::endl;
	std::cout << "Bird top right: " << Bird->Position.x + Bird->Size.x << ", " << Bird->Position.y + Bird->Size.y << std::endl;
	std::cout << "Something bottom left: " << something->Position.x << ", " << something->Position.y << std::endl;
	std::cout << "Something top right: " << something->Position.x + something->Size.x << ", " << something->Position.y + something->Size.y << std::endl;
	std::cout << std::endl << std::endl;

}

void Scene::Render() {
	Bird->Draw(*Renderer);
	something->Draw(*Renderer);
}

void Scene::ProcessInput(float dt) {
	if (this->Keys[GLFW_KEY_UP]) {
		Bird->MoveUp(dt, Obstacles);
	}
	if (this->Keys[GLFW_KEY_DOWN]) {
		Bird->MoveDown(dt, Obstacles);
	}
	if (this->Keys[GLFW_KEY_LEFT]) {
		Bird->MoveLeft(dt, Obstacles);
	}
	if (this->Keys[GLFW_KEY_RIGHT]) {
		Bird->MoveRight(dt, Obstacles);
	}
	if (this->Keys[GLFW_KEY_SPACE]) {
		Bird->Jump();
	}
	//std::cout << "Bird Y = " << Bird->Position.y << std::endl;
	std::cout << "Bird bottom left: " << Bird->Position.x << ", " << Bird->Position.y << std::endl;
	std::cout << "Bird top right: " << Bird->Position.x + Bird->Size.x << ", " << Bird->Position.y + Bird->Size.y << std::endl;
	std::cout << "Something bottom left: " << something->Position.x << ", " << something->Position.y << std::endl;
	std::cout << "Something top right: " << something->Position.x + something->Size.x << ", " << something->Position.y + something->Size.y << std::endl;
	std::cout << std::endl << std::endl;
}

void Scene::Update(float dt) {
	Bird->Update(dt);
}

void Scene::DoCollisions() {

}

bool Scene::checkCollision(SceneObject& one, SceneObject& two) {
	bool collisionX = one.Position.x + one.Size.x >= two.Position.x && two.Position.x + two.Size.x >= one.Position.x;
	bool collisionY = one.Position.y + one.Size.y >= two.Position.y && two.Position.y + two.Size.y >= one.Position.y;

	return collisionX && collisionY;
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
	glm::vec2 birdPosition = glm::vec2(300.0f);
	glm::vec2 birdSize = glm::vec2(100.0f);
	float birdVelocity = 100.0f;
	Bird = new BirdObject(birdPosition, birdSize, birdVelocity, ResourceManager::GetTexture(ntpTex));

	glm::vec2 somethingPosition = glm::vec2(500.0f);
	glm::vec2 somethingSize = glm::vec2(50.0f);
	float somethingVelocity = 0.0f;
	something = new SceneObject(somethingPosition, somethingSize, ResourceManager::GetTexture(ntpTex), somethingVelocity);
	Obstacles.push_back(something);
}