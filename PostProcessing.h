#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include "Texture2D.h"
#include "SpriteRenderer.h"
#include "Shader.h"

class PostProcessor
{
public:
	Shader mPostProcessingShader;
	Texture2D mTexture;
	unsigned int mWidth, mHeight;

	bool mConfuse, mChaos, mShake;

	PostProcessor(Shader shader, unsigned int width, unsigned int height);

	void beginRender();

	void endRender();

	void render(float time);
private:
	unsigned int MSFBO, FBO;
	unsigned int RBO;
	unsigned int VAO;

	void initRenderData();
};