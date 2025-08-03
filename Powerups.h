#pragma once
#include <iostream>
#include <string>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include "Texture2D.h"
#include "SpriteRenderer.h"
#include "Shader.h"
#include "GameObject.h"

constexpr glm::vec2 SIZE(60.0f, 20.0f);
constexpr glm::vec2 VELOCITY(0.0f, 150.0f);

class PowerUp : public GameObject {
public:
	std::string mType;
	float mDuration;
	bool mActivated;

	PowerUp(std::string type, glm::vec3 color, float duration, glm::vec2 position, Texture2D texture) :
		GameObject(position, SIZE, texture, color, VELOCITY), mType(type), mDuration(duration), mActivated()
	{ }
};