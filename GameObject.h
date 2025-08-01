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
#include "SpriteRenderer.h"
class GameObject {
public:
	glm::vec2 mPosition, mSize, mVelocity;
	glm::vec3 mColor;
	float mRotation;
	bool mSolid;
	bool mDestroyed;

	Texture2D mSprite;

	GameObject();
	GameObject(glm::vec2 pos, glm::vec2 size, Texture2D sprite, glm::vec3 color = glm::vec3(1.0f), glm::vec2 velocity = glm::vec2(0.0f));

	virtual void draw(SpriteRenderer& renderer);
};