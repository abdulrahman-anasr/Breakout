#pragma once
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Texture2D {
public:
	unsigned int mID;

	unsigned int mWidth, mHeight;

	unsigned int mInternalFormat;
	unsigned int mImageFormat;

	unsigned int mWrap_S;
	unsigned int mWrap_T;
	unsigned int mFilterMin;
	unsigned int mFilterMag;

	Texture2D();

	void generate(unsigned int width, unsigned int height, unsigned char* data);

	void bind() const;

	static void unbind();


};