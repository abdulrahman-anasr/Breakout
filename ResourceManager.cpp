#include "ResourceManager.h"

#include <iostream>
#include <sstream>
#include <fstream>

ResourceManager* ResourceManager::instance = nullptr;


//public functions

ResourceManager* ResourceManager::getInstance()
{
	if (instance == nullptr)
	{
		instance = new ResourceManager();
	}

	return instance;
}

Shader ResourceManager::loadShader(const char* vShaderFile, const char* fShaderFile, const char* gShaderFile, std::string name)
{
	mShaders[name] = loadShaderFromFile(vShaderFile, fShaderFile, gShaderFile);
	return mShaders[name];
}

Shader& ResourceManager::getShader(std::string name)
{
	return mShaders[name];
}

Texture2D ResourceManager::loadTexture(const char* file, bool alpha, std::string name)
{
	mTextures[name] = loadTextureFromFile(file, alpha);
	return mTextures[name];
}

Texture2D& ResourceManager::getTexture(std::string name)
{
	return mTextures[name];
}

void ResourceManager::clear()
{
	for(auto iter : mShaders)
	{
		glDeleteProgram(iter.second.mID);
	}

	for (auto iter : mTextures)
	{
		glDeleteTextures(1, &iter.second.mID);
	}
}

//private functions
ResourceManager::ResourceManager()
{

}


Texture2D ResourceManager::loadTextureFromFile(const char* file, bool alpha)
{
	Texture2D texture;
	if (alpha)
	{
		texture.mImageFormat = GL_RGBA;
		texture.mInternalFormat = GL_RGBA;
	}

	int width, height, nrChannels;
	unsigned char* data = stbi_load(file, &width, &height, &nrChannels , 0);

	texture.generate(width, height, data);

	stbi_image_free(data);

	return texture;
}

Shader ResourceManager::loadShaderFromFile(const char* vShaderFile, const char* fShaderFile, const char* gShaderFile)
{
	std::string vertexCode, fragmentCode, geometryCode;
	try
	{
		std::ifstream vertexShaderFile(vShaderFile);
		std::ifstream fragmentShaderFile(fShaderFile);

		std::stringstream vertexStream, fragmentStream;

		vertexStream << vertexShaderFile.rdbuf();
		fragmentStream << fragmentShaderFile.rdbuf();

		vertexShaderFile.close();
		fragmentShaderFile.close();

		vertexCode = vertexStream.str();
		fragmentCode = fragmentStream.str();

		if (gShaderFile != nullptr)
		{
			std::ifstream geometryShaderFile(gShaderFile);
			std::stringstream geometryStream;
			geometryStream << geometryShaderFile.rdbuf();

			geometryCode = geometryStream.str();
		}
	}
	catch (std::exception e)
	{
		std::cout << "ERROR::SHADER: Failed to read shader files" << std::endl;
	}
	const char* vShaderCode = vertexCode.c_str();
	const char* fShaderCode = fragmentCode.c_str();
	const char* gShaderCode = gShaderFile == nullptr ? nullptr : geometryCode.c_str();

	Shader shader;
	shader.compile(vShaderCode, fShaderCode, gShaderCode);
	return shader;
}

