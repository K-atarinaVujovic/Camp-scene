#include "../Header/Scene.h"

SpriteRenderer* Renderer;
ParticleGenerator* SmokeParticles;
ParticleGenerator* RainParticles;

const char* basicVertPath = "Shaders/basic.vert";
const char* basicFragPath = "Shaders/basic.frag";

const char* texturesPath = "Resources/Textures/";


BirdObject *Bird;
SceneObject* Tent;
FireObject* Fire;
SceneObject* Tree;

Scene::Scene(unsigned int width, unsigned int height, bool keys[]) : Keys(keys), Width(width), Height(height) {

}

Scene::~Scene() {
	delete Renderer;
	delete SmokeParticles;
}

void Scene::Init() {
	initShaders();
	Renderer = new SpriteRenderer(ResourceManager::GetShader("basicShader"));
	initTextures();
	initObjects();
	initParticles();
}

void Scene::Render() {
	drawBackgrounds();
	if(!Bird->IsInTent)
		Bird->Draw(*Renderer);
	Tent->Draw(*Renderer);
	if(!IsRaining)
		SmokeParticles->Draw();
	Fire->Draw(*Renderer);
	Tree->Draw(*Renderer);
	if(IsRaining)
		RainParticles->Draw();
}

void Scene::ProcessInput(float dt) {
	bool IsWalking = false;

	if (this->Keys[GLFW_KEY_UP]) {
		IsWalking = true;
		Bird->MoveUp(dt, Obstacles);
	}
	if (this->Keys[GLFW_KEY_DOWN]) {
		IsWalking = true;
		Bird->MoveDown(dt, Obstacles);
	}
	if (this->Keys[GLFW_KEY_LEFT]) {
		IsWalking = true;
		Bird->MoveLeft(dt, Obstacles);
	}
	if (this->Keys[GLFW_KEY_RIGHT]) {
		IsWalking = true;
		Bird->MoveRight(dt, Obstacles);
	}
	Bird->IsWalking = IsWalking;
	if (this->Keys[GLFW_KEY_SPACE]) {
		Bird->Jump();
	}
	if (this->Keys[GLFW_KEY_B]) {
		Bird->Blink();
	}
}

void Scene::Update(float dt) {
	Bird->Update(dt);
	Fire->Update(dt);

	if(!IsRaining)
		SmokeParticles->Update(dt, *Fire);

	if (IsFlashing) {
		FlashTimer += dt;
		if (FlashTimer >= 0.2f) { // flash every 0.2s
			FlashTimer = 0.0f;
			FlashCount++;
			if (FlashCount >= MaxFlashes) {
				IsFlashing = false;
				StormTimer = 0.0f; // start storm delay
				IsStorming = true;
			}
		}
	}
	else if (IsStorming) {
		StormTimer += dt;
		if (StormTimer >= StormDelay) {
			// Start rain
			IsRaining = true;
		}
	}

	// Go in tent
	if (IsRaining && !Bird->IsInTent) {
		if (checkCollision(*Bird, *Tent)) {
			Bird->IsInTent = true;
		}
	}

	if (IsRaining) {
		Bird->IsBlinking = true;
		RainParticles->Update(dt, glm::vec2(Width, Height));
		Obstacles.erase(std::remove(Obstacles.begin(), Obstacles.end(), Tent), Obstacles.end());
		if (Fire->FlameSize.y > 150.0f) {
			Fire->FlameSize.y -= FireSquishSpeed * dt;
			if (Fire->FlameSize.y < 150.0f) {
				Fire->FlameSize.y = 0.0f;
			}
		}
	}
}

void Scene::DoCollisions() {

}

bool Scene::checkCollision(SceneObject& one, SceneObject& two) {
	bool collisionX = one.Position.x + one.Size.x >= two.Position.x && two.Position.x + two.Size.x >= one.Position.x;
	bool collisionY = one.Position.y + one.Size.y >= two.Position.y && two.Position.y + two.Size.y >= one.Position.y;

	return collisionX && collisionY;
}


void Scene::initShaders() {
	ResourceManager::LoadShader(basicVertPath, basicFragPath, "basicShader");
	ResourceManager::GetShader("basicShader").Use();
	glm::mat4 projection = glm::ortho(0.0f, static_cast<float>(this->Width),
		0.0f, static_cast<float>(this->Height), -1.0f, 1.0f);
	ResourceManager::GetShader("basicShader").SetMatrix4("projection", projection);

	ResourceManager::LoadShader("Shaders/particle.vert", "Shaders/particle.frag", "particleShader");
	ResourceManager::GetShader("particleShader").Use().SetMatrix4("projection", projection);
}

void Scene::initTextures() {
	// Bird textures
	ResourceManager::LoadTexture("Resources/Textures/bird.png", true, "bird");
	ResourceManager::LoadTexture("Resources/Textures/closed_eye.png", true, "closed_eye");
	ResourceManager::LoadTexture("Resources/Textures/open_eye.png", true, "open_eye");
	ResourceManager::LoadTexture("Resources/Textures/standing_leg.png", true, "standing_leg");
	ResourceManager::LoadTexture("Resources/Textures/walking_leg.png", true, "walking_leg");
	
	// Fire textures
	ResourceManager::LoadTexture("Resources/Textures/logs.png", true, "logs");
	ResourceManager::LoadTexture("Resources/Textures/flame1.png", true, "flame1");
	ResourceManager::LoadTexture("Resources/Textures/flame2.png", true, "flame2");
	ResourceManager::LoadTexture("Resources/Textures/flame3.png", true, "flame3");
	ResourceManager::LoadTexture("Resources/Textures/smoke.png", true, "smoke");

	// Background textures
	ResourceManager::LoadTexture("Resources/Textures/grass.png", true, "grass");
	ResourceManager::LoadTexture("Resources/Textures/clouds.png", true, "clouds");
	ResourceManager::LoadTexture("Resources/Textures/swirlies.png", true, "swirlies");
	ResourceManager::LoadTexture("Resources/Textures/trees.png", true, "trees");

	// Tree
	ResourceManager::LoadTexture("Resources/Textures/tree.png", true, "tree");

	// Tent
	ResourceManager::LoadTexture("Resources/Textures/tent.png", true, "tent");

	// Drop
	ResourceManager::LoadTexture("Resources/Textures/drop.png", true, "drop");

	// Student
	ResourceManager::LoadTexture("Resources/Textures/student.png", true, "student");
}

void Scene::initObjects() {
	glm::vec2 screenCenter = glm::vec2(Width / 2, Height / 2);

	// Bird
	Texture birdTex = ResourceManager::GetTexture("bird");
	glm::vec2 birdPosition = glm::vec2(screenCenter.x + Width / 6, Height / 5);
	glm::vec2 birdSize = getNormalizedSizeWidth(birdTex, 0.06f);
	float birdVelocity = 300.0f;
	Bird = new BirdObject(birdPosition, birdSize, birdVelocity, ResourceManager::GetTexture("bird"));
	Bird->WalkingArea.MaxX = Width;
	Bird->WalkingArea.MinX = 0.0f;
	Bird->WalkingArea.MaxY = Height / 2.5;
	Bird->WalkingArea.MinY = 0.0f;

	// Tent
	Texture tentTex = ResourceManager::GetTexture("tent");
	glm::vec2 tentSize = getNormalizedSizeWidth(tentTex, 0.25f);
	glm::vec2 tentPosition = glm::vec2(screenCenter.x - Width/4 - tentSize.x, Height / 6);
	Tent = new SceneObject(tentPosition, tentSize, tentTex);
	Obstacles.push_back(Tent);

	// Fire
	std::vector<Texture> flameTextures;
	flameTextures.push_back(ResourceManager::GetTexture("flame1"));
	flameTextures.push_back(ResourceManager::GetTexture("flame2"));
	flameTextures.push_back(ResourceManager::GetTexture("flame3"));
	glm::vec2 fireSize = getNormalizedSizeWidth(flameTextures[0], 0.12f);
	glm::vec2 firePosition = glm::vec2(screenCenter.x - fireSize.x / 2, Height / 6);
	Fire = new FireObject(firePosition, fireSize, flameTextures);
	Obstacles.push_back(Fire);

	// Tree
	Texture treeTex = ResourceManager::GetTexture("tree");
	glm::vec2 treeSize = getNormalizedSizeHeight(treeTex, 0.7f);
	glm::vec2 treePosition = glm::vec2(Width - Width * 0.25f, Height / 6);
	Tree = new SceneObject(treePosition, treeSize, treeTex, 0.0f);
	Obstacles.push_back(Tree);
}

void Scene::initParticles() {
	SmokeParticles = new SmokeGenerator(ResourceManager::GetShader("particleShader"), ResourceManager::GetTexture("smoke"), 200);
	RainParticles = new RainGenerator(ResourceManager::GetShader("particleShader"), ResourceManager::GetTexture("drop"), 200);
}

void Scene::drawBackgrounds() {
	glm::vec4 brightOverlay(1.5f, 1.5f, 1.5f, 1.0f);
	bool flashNow = IsFlashing && (FlashCount % 2 == 1);

	// Grass
	Renderer->DrawSprite(ResourceManager::GetTexture("grass"), glm::vec2(0.0f), glm::vec2(Width, Height / 2.5), 0.0f, glm::vec4(1.0f), true, true);

	// Swirlies
	Renderer->DrawSprite(ResourceManager::GetTexture("swirlies"), glm::vec2(0.0f, Height / 2.5), glm::vec2(Width, Height - (Height / 2.5)), 0.0f, flashNow ? brightOverlay : glm::vec4(1.0f), true, true);

	// Trees
	Renderer->DrawSprite(ResourceManager::GetTexture("trees"), glm::vec2(0.0f, Height / 2.5), glm::vec2(Width, Height / 2.2), 0.0f, glm::vec4(1.0f), true, false);

	// Clouds
	Renderer->DrawSprite(ResourceManager::GetTexture("clouds"), glm::vec2(0.0f, Height - (Height / 8)), glm::vec2(Width, Height / 8), 0.0f, flashNow ? brightOverlay : glm::vec4(1.0f), true, false);

	// Student
	Renderer->DrawSprite(ResourceManager::GetTexture("student"), glm::vec2(15.0f, Height - 45.0f), glm::vec2(180, 30), 0.0f, glm::vec4(1.0f), false, false);

}

glm::vec2 Scene::getNormalizedSizeWidth(const Texture& tex, float scale)
{
	float targetWidth = Width * scale;

	float aspect = (float)tex.TextureHeight / (float)tex.TextureWidth;
	float targetHeight = targetWidth * aspect;

	return glm::vec2(targetWidth, targetHeight);
}

glm::vec2 Scene::getNormalizedSizeHeight(const Texture& tex, float scale)
{
	float targetHeight = Height * scale;

	float aspect = (float)tex.TextureHeight / (float)tex.TextureWidth;
	float targetWidth = targetHeight / aspect;

	return glm::vec2(targetWidth, targetHeight);
}

void Scene::OnMouseClick(int button, int action, int mods)
{
	if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
	{
		if (!IsStorming && !IsFlashing) {
			IsFlashing = true;
			FlashTimer = 0.0f;
			FlashCount = 0;
			Bird->Jump();
		}
	}
}

void StormCutscene() {

}