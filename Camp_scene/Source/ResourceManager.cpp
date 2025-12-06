#include "../Header/ResourceManager.h"

Shader ResourceManager::LoadShader(const char* vertexPath, const char* fragmentPath, std::string name) {
	Shader s;
	s.Compile(vertexPath, fragmentPath);
	Shaders[name] = s;
	return Shaders[name];
}

Shader ResourceManager::GetShader(std::string name) {
	return Shaders[name];
}

Texture ResourceManager::LoadTexture(const char* filePath, bool alpha, std::string name) {
	Texture t;
	t.Generate(filePath);
	Textures[name] = t;
	return Textures[name];
}

Texture ResourceManager::GetTexture(std::string name) {
	return Textures[name];
}

void ResourceManager::Clear() {	
	for (auto iter : Shaders)
		glDeleteProgram(iter.second.ID);
	for (auto iter : Textures)
		glDeleteTextures(1, &iter.second.ID);
}