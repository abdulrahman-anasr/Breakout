#pragma once
#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <iostream>
#include <vector>
#include "GameObject.h"
#include "SpriteRenderer.h"
#include "ResourceManager.h"
class GameLevel {
public:
	std::vector<GameObject> mBricks;

	GameLevel() = default;

	void load(const char* file, unsigned int levelWidth, unsigned int levelHeight);

	void draw(SpriteRenderer& renderer);

	bool isCompleted();
private:
	void init(std::vector<std::vector<unsigned int>> tileData, unsigned int levelWidth, unsigned int levelHeight);
};

