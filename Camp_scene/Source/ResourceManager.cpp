#include "../Header/ResourceManager.h"

std::map<std::string, Shader> ResourceManager::Shaders;
std::map<std::string, Texture> ResourceManager::Textures;

Shader& ResourceManager::LoadShader(const char* vertexPath, const char* fragmentPath, std::string name) {
	Shader s;
	s.Compile(vertexPath, fragmentPath);
	Shaders[name] = s;
	return Shaders.at(name);
}

Shader& ResourceManager::GetShader(std::string name) {
	return Shaders.at(name);
}

Texture& ResourceManager::LoadTexture(const char* filePath, bool alpha, std::string name) {
	Texture t;
	t.Generate(filePath);
	Textures[name] = t;
	return Textures.at(name);
}

Texture& ResourceManager::GetTexture(std::string name) {
	return Textures.at(name);
}

void ResourceManager::Clear() {	
	for (auto iter : Shaders)
		glDeleteProgram(iter.second.ID);
	for (auto iter : Textures)
		glDeleteTextures(1, &iter.second.ID);
}