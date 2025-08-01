#include "PostProcessing.h"

PostProcessor::PostProcessor(Shader shader, unsigned int width, unsigned int height):
	mPostProcessingShader(shader) , mWidth(width) , mHeight(height) , mChaos(false) , mShake(false) , mConfuse(false)
{
	glGenFramebuffers(1, &MSFBO);
	glGenFramebuffers(1, &FBO);
	glGenRenderbuffers(1, &RBO);

	glBindFramebuffer(GL_FRAMEBUFFER, this->MSFBO);
	glBindRenderbuffer(GL_RENDERBUFFER, this->RBO);
	glRenderbufferStorageMultisample(GL_RENDERBUFFER, 4, GL_RGB, mWidth, mHeight);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, this->RBO);
	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
	{
		std::cout << "ERROR::POSTPROCESSOR: Failed to initialize MSFBO" << std::endl;
	}
	glBindFramebuffer(GL_FRAMEBUFFER, FBO);
	this->mTexture.generate(mWidth, mHeight, NULL);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, this->mTexture.mID, 0);
	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
	{
		std::cout << "ERROR::POSTPROCESSOR: Failed to initialize FBO" << std::endl;
	}

	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	this->initRenderData();

	this->mPostProcessingShader.setInteger("scene", 0, true);

	float offset = 1.0f / 300.0f;
	
	float offsets[9][2] = {
		{-offset , offset},
		{0.0f , offset},
		{offset , offset},
		{-offset , 0.0f},
		{0.0f , 0.0f},
		{offset , 0.0f},
		{-offset , -offset},
		{0.0f , -offset},
		{offset , -offset}
	
	};
	glUniform2fv(glGetUniformLocation(this->mPostProcessingShader.mID, "offsets"), 9, (float*)offsets);

	int edge_kernel[9] = {
		-1, -1, -1,
		-1 , 8, -1,
		-1 , -1, -1
	};
	glUniform1iv(glGetUniformLocation(this->mPostProcessingShader.mID, "edge_kernel"), 9, edge_kernel);

	float blur_kernel[9] = {
		1.0f / 16.0f , 2.0f / 16.0f , 1.0f / 16.0f,
		2.0f / 16.0f , 4.0f / 16.0f , 2.0f / 16.0f,
		1.0f / 16.0f , 2.0f / 16.0f , 1.0f / 16.0f
	};
	glUniform1fv(glGetUniformLocation(this->mPostProcessingShader.mID, "blur_kernel"), 9, blur_kernel);

}

void PostProcessor::beginRender()
{
	glBindFramebuffer(GL_FRAMEBUFFER, this->MSFBO);
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);
}

void PostProcessor::endRender()
{
	glBindFramebuffer(GL_READ_FRAMEBUFFER, this->MSFBO);
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, this->FBO);
	glBlitFramebuffer(0, 0, mWidth, mHeight, 0, 0, mWidth, mHeight, GL_COLOR_BUFFER_BIT, GL_LINEAR);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void PostProcessor::render(float time)
{
	this->mPostProcessingShader.use();
	this->mPostProcessingShader.setFloat("time", time);
	this->mPostProcessingShader.setInteger("confuse", this->mConfuse);
	this->mPostProcessingShader.setInteger("chaos", this->mChaos);
	this->mPostProcessingShader.setInteger("shake", this->mShake);

	glActiveTexture(GL_TEXTURE0);
	this->mTexture.bind();
	glBindVertexArray(VAO);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glBindVertexArray(0);
}

void PostProcessor::initRenderData()
{
	unsigned int VBO;
	float vertices[] = {
		// pos        // tex
		-1.0f, -1.0f, 0.0f, 0.0f,
		 1.0f,  1.0f, 1.0f, 1.0f,
		-1.0f,  1.0f, 0.0f, 1.0f,

		-1.0f, -1.0f, 0.0f, 0.0f,
		 1.0f, -1.0f, 1.0f, 0.0f,
		 1.0f,  1.0f, 1.0f, 1.0f
	};
	glGenVertexArrays(1, &this->VAO);
	glGenBuffers(1, &VBO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindVertexArray(this->VAO);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}