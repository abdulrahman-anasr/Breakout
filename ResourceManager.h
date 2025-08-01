#pragma once
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"

#include <map>
#include <string>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Texture2D.h"
#include "Shader.h"

class ResourceManager {
public:
	std::map<std::string, Shader> mShaders;
	std::map<std::string, Texture2D> mTextures;

	Shader loadShader(const char* vShaderFile, const char* fShaderFile, const char* gShaderFile, std::string name);

	Shader& getShader(std::string name);

	Texture2D loadTexture(const char* file, bool alpha, std::string name);

	Texture2D& getTexture(std::string name);

	void clear();

	static ResourceManager* getInstance();



private:
	static ResourceManager* instance;

	ResourceManager();

	static Shader loadShaderFromFile(const char* vShaderFile, const char* fShaderFile, const char* gShaderFile = nullptr);

	static Texture2D loadTextureFromFile(const char* file, bool alpha);

};
