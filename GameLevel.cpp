#include "GameLevel.h"

void GameLevel::load(const char* file, unsigned int levelWidth, unsigned int levelHeight)
{
	mBricks.clear();

	unsigned int tileCode;
	GameLevel level;
	std::string line;
	std::ifstream fstream(file);
	std::vector<std::vector<unsigned int>> tileData;
	if (fstream)
	{
		while (std::getline(fstream, line))
		{
			std::istringstream sstream(line);
			std::vector<unsigned int> row;
			while (sstream >> tileCode)
			{
				row.push_back(tileCode);
			}
			tileData.push_back(row);
		}
		if (tileData.size() > 0)
		{
			this->init(tileData, levelWidth, levelHeight);
		}
	}
}

void GameLevel::init(std::vector<std::vector<unsigned int>> tileData, unsigned int levelWidth, unsigned int levelHeight)
{

	ResourceManager* instance = ResourceManager::getInstance();

	unsigned int height = tileData.size();
	unsigned int width = tileData[0].size();
	float unit_width = levelWidth / width;
	float unit_height = levelHeight / height;

	for (unsigned int y = 0; y < height; y++)
	{
		for (unsigned int x = 0; x < width; x++)
		{
			if (tileData[y][x] == 1)
			{
				glm::vec2 pos(unit_width * x, unit_height * y);
				glm::vec2 size(unit_width, unit_height);
				GameObject obj(pos, size, instance->getTexture("block_solid"), glm::vec3(0.8f, 0.8f, 0.7f));
				obj.mSolid = true;
				mBricks.push_back(obj);
			}
			else if (tileData[y][x] > 1)
			{
				glm::vec3 color = glm::vec3(1.0f);
				if (tileData[y][x] == 2)
				{
					color = glm::vec3(0.5f, 0.9f, 0.0f);
				}
				else if (tileData[y][x] == 3)
				{
					color = glm::vec3(0.3 , 0.3 , 0.9);
				}
				else if (tileData[y][x] == 4)
				{
					color = glm::vec3(0.8, 0.0, 0.0);
				}
				else if (tileData[y][x] == 5)
				{
					color = glm::vec3(0.2, 1.0, 0.7);
				}

				glm::vec2 pos(unit_width * x, unit_height * y);
				glm::vec2 size(unit_width, unit_height);
				mBricks.push_back(GameObject(pos, size, instance->getTexture("block"), color));
			}
		}
	}
}

void GameLevel::draw(SpriteRenderer& renderer)
{
	for (GameObject& tile : this->mBricks)
	{
		if (!tile.mDestroyed)
		{
			tile.draw(renderer);
		}
	}
}

bool GameLevel::isCompleted()
{
	for (GameObject& tile : this->mBricks)
	{
		if (!tile.mSolid && !tile.mDestroyed)
		{
			return false;
		}
	}
	return true;
}