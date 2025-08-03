#pragma once
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <irrKlang.h>
#include <ft2build.h>
#include FT_FREETYPE_H

#include "stb_image.h"
#include <tuple>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Powerups.h"
#include "ResourceManager.h"
#include "SpriteRenderer.h"
#include "GameLevel.h"
#include "BallObject.h"
#include "ParticleGenerator.h"
#include "PostProcessing.h"
#include "TextRenderer.h"

using namespace irrklang;

enum Direction {
	UP,
	RIGHT,
	DOWN,
	LEFT
};

enum GameState {
	GAME_ACTIVE,
	GAME_MENU,
	GAME_WIN
};

typedef std::tuple<bool, Direction, glm::vec2> Collision;

bool checkCollision(GameObject& one, GameObject& two);
Collision checkCollision(BallObject& one, GameObject& two);
Direction vectorDirection(glm::vec2 target);

class Game {
public:
	GameState mState;
	bool mKeys[1024];
	bool mKeysProcessed[1024];
	unsigned int mWidth, mHeight;

	std::vector<PowerUp> mPowerups;


	std::vector<GameLevel> mLevels;
	unsigned int mLevel;

	unsigned int mLives;

	Game(unsigned int width, unsigned int height);
	
	~Game();

	void init();

	void processInput(float deltaTime);

	void doCollisions();

	void update(float deltaTime);

	void render();

	void resetLevel();

	void resetPlayer();

	void spawnPowerups(GameObject& block);

	void updatePowerups(float deltaTime);

};