#include "Texture2D.h"


Texture2D::Texture2D() : mWidth(0) , mHeight(0) , mInternalFormat(GL_RGB) , mImageFormat(GL_RGB) 
, mWrap_S(GL_REPEAT) , mWrap_T(GL_REPEAT) , mFilterMin(GL_LINEAR) , mFilterMag(GL_LINEAR)
{
	glGenTextures(1, &this->mID);
}

void Texture2D::generate(unsigned int width, unsigned int height, unsigned char* data)
{
	this->mWidth = width;
	this->mHeight = height;

	glBindTexture(GL_TEXTURE_2D, this->mID);
	glTexImage2D(GL_TEXTURE_2D, 0, this->mInternalFormat, width, height, 0, this->mImageFormat, GL_UNSIGNED_BYTE, data);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, this->mWrap_S);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, this->mWrap_T);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, this->mFilterMin);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, this->mFilterMag);

	glBindTexture(GL_TEXTURE_2D, 0);

}

void Texture2D::bind() const
{
	glBindTexture(GL_TEXTURE_2D, this->mID);
}

void Texture2D::unbind()
{
	glBindTexture(GL_TEXTURE_2D, 0);
}
