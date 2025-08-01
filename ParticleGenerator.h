#pragma once
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"
#include <vector>
#include <map>
#include <string>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Texture2D.h"
#include "Shader.h"
#include "SpriteRenderer.h"
#include "GameObject.h"


struct Particle {
	glm::vec2 mPosition, mVelocity;
	glm::vec4 mColor;
	float mLife;

	Particle() : mPosition(0.0f) , mVelocity(0.0f) , mColor(1.0f) , mLife(0.0f) {}
};

class ParticleGenerator {
public:
	ParticleGenerator(Shader shader, Texture2D texture, unsigned int amount);

	void update(float deltaTime, GameObject& object, unsigned int newParticles, glm::vec2 offset = glm::vec2(0.0f, 0.0f));

	void draw();
private:

	std::vector<Particle> mParticles;
	unsigned int mAmount;

	Shader mShader;
	Texture2D mTexture;
	unsigned int VAO;

	void init();

	unsigned int firstUnusedParticle();

	void respawnParticle(Particle& particle, GameObject& object, glm::vec2 offset = glm::vec2(0.0f, 0.0f));
};