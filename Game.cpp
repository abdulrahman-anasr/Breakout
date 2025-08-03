#include "Game.h"


Game::Game(unsigned int width, unsigned int height) : mState(GAME_MENU), mKeys() , mKeysProcessed(), mWidth(width), mHeight(height), mLives(3)
{

}

Game::~Game()
{

}

PostProcessor* effects;
float shakeTime = 0.0f;

ISoundEngine* SoundEngine = createIrrKlangDevice();

SpriteRenderer* renderer;

GameObject* player;

ParticleGenerator* generator;

TextRenderer* textRenderer;

const glm::vec2 PLAYER_SIZE(100.0f, 20.0f);
const float PLAYER_VELOCITY(500.0f);

BallObject* ball;
const glm::vec2 INITIAL_BALL_VELOCITY(100.0f, -350.0f);
const float BALL_RADIUS = 12.5f;


Direction vectorDirection(glm::vec2 target)
{
	glm::vec2 directions[] = {
		glm::vec2(0.0f , 1.0f), //up
		glm::vec2(1.0f , 0.0f), //right
		glm::vec2(0.0f , -1.0f), //down
		glm::vec2(-1.0f , 0.0f) //left
	};

	unsigned int direction = -1;
	float max_angle = 0.0f;
	for (unsigned int i = 0; i < 4; i++)
	{
		float angle = glm::dot(glm::normalize(target), directions[i]);
		if (angle > max_angle)
		{
			direction = i;
			max_angle = angle;
		}
	}

	return (Direction)direction;
}

bool checkCollision(GameObject& one, GameObject& two)
{
	bool collisionX = one.mPosition.x + one.mSize.x >= two.mPosition.x && two.mPosition.x + two.mSize.x >= one.mPosition.x;
	bool collisionY = one.mPosition.y + one.mSize.y >= two.mPosition.y && two.mPosition.y + two.mSize.y >= one.mPosition.y;
	return collisionX && collisionY;
}

Collision checkCollision(BallObject& one, GameObject& two)
{
	glm::vec2 center(one.mPosition + one.mRadius);

	glm::vec2 aabb_half_extends(two.mSize.x / 2.0f, two.mSize.y / 2.0f);
	glm::vec2 aabb_center(two.mPosition.x + aabb_half_extends.x, two.mPosition.y + aabb_half_extends.y);

	glm::vec2 difference = center - aabb_center;
	glm::vec2 clamped = glm::clamp(difference, -aabb_half_extends, aabb_half_extends);

	glm::vec2 closest = aabb_center + clamped;

	difference = closest - center;

	if (glm::length(difference) < one.mRadius)
	{
		return std::make_tuple(true, vectorDirection(difference), difference);
	}
	else
	{
		return std::make_tuple(false, UP, glm::vec2(0.0f, 0.0f));
	}
}

bool shouldSpawn(unsigned int chance)
{
	unsigned int random = rand() % chance;
	return random == 0;

}

bool isOtherPowerUpActive(std::vector<PowerUp> powerUps, std::string type)
{
	for (const PowerUp& powerUp : powerUps)
	{
		if (powerUp.mActivated)
		{
			if (powerUp.mType == type)
				return true;
		}
	}

	return false;
}

void activatePowerUp(PowerUp& powerUp)
{
	if (powerUp.mType == "speed")
	{
		ball->mVelocity *= 1.2;
	}
	else if(powerUp.mType == "sticky")
	{
		ball->mSticky = true;
		player->mColor = glm::vec3(1.0f, 0.5f, 1.0f);
	}
	else if (powerUp.mType == "pass-through")
	{
		ball->mPassthrough = true;
		ball->mColor = glm::vec3(1.0f, 0.5f, 0.5f);
	}
	else if (powerUp.mType == "pad_size_increase")
	{
		player->mSize.x += 50;
	}
	else if (powerUp.mType == "confuse")
	{
		if (!effects->mChaos)
		{
			effects->mConfuse = true;
		}
	}
	else if (powerUp.mType == "chaos")
	{
		if (!effects->mConfuse)
		{
			effects->mChaos = true;
		}
	}
}

void Game::init()
{


	SoundEngine->play2D("audio/main.mp3", true);
	ResourceManager* instance = ResourceManager::getInstance();

	instance->loadShader("spriteShader.vs", "spriteShader.fs", nullptr, "sprite");

	instance->loadShader("particleShader.vs", "particleShader.fs", nullptr, "particle");

	instance->loadShader("postprocessing.vs", "postprocessing.fs", nullptr, "effects");


	glm::mat4 projection = glm::ortho(0.0f, static_cast<float>(this->mWidth), static_cast<float>(this->mHeight), 0.0f, -1.0f, 1.0f);

	instance->getShader("sprite").use().setInteger("image", 0);
	instance->getShader("sprite").setMat4("projection", projection);

	instance->getShader("particle").use().setInteger("sprite", 0);
	instance->getShader("particle").use().setMat4("projection", projection);

	
	renderer = new SpriteRenderer(instance->getShader("sprite"));

	instance->loadTexture("textures/awesomeface.png", true, "face");

	instance->loadTexture("textures/ball.png", true, "ball");

	instance->loadTexture("textures/background.jpg", false, "background");

	instance->loadTexture("textures/block.png", false, "block");

	instance->loadTexture("textures/block_solid.png", false, "block_solid");

	instance->loadTexture("textures/paddle.png", true, "paddle");

	instance->loadTexture("textures/particle.png", true, "particle");

	instance->loadTexture("textures/powerup_sticky.png", true, "tex_sticky");
	instance->loadTexture("textures/powerup_chaos.png", true, "tex_chaos");
	instance->loadTexture("textures/powerup_confuse.png", true, "tex_confuse");
	instance->loadTexture("textures/powerup_speed.png", true, "tex_speed");
	instance->loadTexture("textures/powerup_passthrough.png", true, "tex_passthrough");
	instance->loadTexture("textures/powerup_increase.png", true, "tex_increase");

	textRenderer = new TextRenderer(mWidth, mHeight);
	textRenderer->load("fonts/breakout.ttf", 24);

	glm::vec2 playerPos = glm::vec2(mWidth / 2.0f - PLAYER_SIZE.x / 2.0f, mHeight - PLAYER_SIZE.y);
	player = new GameObject(playerPos, PLAYER_SIZE, instance->getTexture("paddle"));

	glm::vec2 ballPos = playerPos + glm::vec2(PLAYER_SIZE.x / 2.0f - BALL_RADIUS, -BALL_RADIUS * 2.0f);

	ball = new BallObject(ballPos, BALL_RADIUS, INITIAL_BALL_VELOCITY, instance->getTexture("ball"));

	generator = new ParticleGenerator(instance->getShader("particle"), instance->getTexture("particle"), 1000);

	effects = new PostProcessor(instance->getShader("effects"), mWidth, mHeight);

	GameLevel one; one.load("levels/one.level", mWidth, mHeight / 2);
	GameLevel two; two.load("levels/two.level", mWidth, mHeight / 2);
	GameLevel three; three.load("levels/three.level", mWidth, mHeight / 2);
	GameLevel four; four.load("levels/four.level", mWidth, mHeight / 2);

	mLevels.push_back(one);
	mLevels.push_back(two);
	mLevels.push_back(three);
	mLevels.push_back(four);

	mLevel = 0;
}

void Game::update(float deltaTime)
{
	ball->move(deltaTime, mWidth);

	this->doCollisions();

	this->updatePowerups(deltaTime);

	generator->update(deltaTime, *ball, 2, glm::vec2(ball->mRadius / 2.0f));

	if (shakeTime > 0.0f)
	{
		shakeTime -= deltaTime;
		if (shakeTime <= 0.0f)
		{
			effects->mShake = false;
		}
	}

	if (ball->mPosition.y >= mHeight)
	{
		--mLives;

		if (mLives == 0)
		{
			resetLevel();
			mState = GAME_MENU;
		}
		resetPlayer();
	}

	if (mState == GAME_ACTIVE && mLevels[mLevel].isCompleted())
	{
		resetLevel();
		resetPlayer();
		effects->mChaos = true;
		mState = GAME_WIN;
	}
}

void Game::processInput(float deltaTime)
{
	if (mState == GAME_MENU)
	{
		if (mKeys[GLFW_KEY_ENTER] && !mKeysProcessed[GLFW_KEY_ENTER] )
		{
			mState = GAME_ACTIVE;
			mKeysProcessed[GLFW_KEY_ENTER] = true;
		}
		if (mKeys[GLFW_KEY_W] && !mKeysProcessed[GLFW_KEY_W])
		{
			mLevel = (mLevel + 1) % 4;
			mKeysProcessed[GLFW_KEY_W] = true;
		}
		if (mKeys[GLFW_KEY_S] && !mKeysProcessed[GLFW_KEY_S])
		{
			if (mLevel > 0)
				mLevel--;
			else
				mLevel = 3;
			mKeysProcessed[GLFW_KEY_S] = true;
		}
	}
	if (mState == GAME_ACTIVE)
	{
		float velocity = PLAYER_VELOCITY * deltaTime;

		if (mKeys[GLFW_KEY_A])
		{
			if (player->mPosition.x >= 0.0f)
			{
				player->mPosition.x -= velocity;
				if (ball->mStuck)
				{
					ball->mPosition.x -= velocity;
				}
			}
		}

		if (mKeys[GLFW_KEY_D])
		{
			if (player->mPosition.x <= mWidth - player->mSize.x)
			{
				player->mPosition.x += velocity;
				if (ball->mStuck)
				{
					ball->mPosition.x += velocity;
				}
			}
		}

		if (mKeys[GLFW_KEY_SPACE])
		{
			ball->mStuck = false;
		}
	}
	if (mState == GAME_WIN)
	{
		if (mKeys[GLFW_KEY_ENTER])
		{
			mKeysProcessed[GLFW_KEY_ENTER] = true;
			effects->mChaos = false;
			mState = GAME_MENU;
		}
	}
}

void Game::render()
{
	ResourceManager* instance = ResourceManager::getInstance();


	if (mState == GAME_ACTIVE || mState == GAME_MENU || mState == GAME_WIN)
	{
		effects->beginRender();
		renderer->drawSprite(instance->getTexture("background"), glm::vec2(0.0f, 0.0f), glm::vec2(mWidth, mHeight), 0.0f);
		player->draw(*renderer);
		mLevels[mLevel].draw(*renderer);

		generator->draw();

		for (PowerUp& powerUp : mPowerups)
		{
			if (!powerUp.mDestroyed)
			{
				powerUp.draw(*renderer);
			}
		}

		ball->draw(*renderer);


		effects->endRender();
		effects->render(glfwGetTime());

		std::stringstream ss; ss << mLives;
		textRenderer->renderText("Lives: " + ss.str(), 5.0f, 5.0f, 2.0f);

	}
	if(mState == GAME_MENU)
	{
		textRenderer->renderText("Press ENTER To Start", 250.0f, mHeight / 2, 1.0f);
		textRenderer->renderText("Press W or S to select Level", 245.0f, mHeight / 2 + 20.0f, 0.75f);
	}
	if (mState == GAME_WIN)
	{
		textRenderer->renderText("YOU WON!!!", mWidth / 2 - 150, mHeight / 2 - 20, 1.0, glm::vec3(0.0, 1.0, 0.0));
		textRenderer->renderText("Press ENTER to retry or ESC to quit", 130.0, mHeight / 2.0f + 20, 1.0,
			glm::vec3(1.0, 1.0, 0.0));
	}
}


void Game::doCollisions()
{
	for (GameObject& box : mLevels[mLevel].mBricks)
	{
		if (!box.mDestroyed)
		{
			Collision collision = checkCollision(*ball, box);
			if (std::get<0>(collision))
			{
				if (!box.mSolid)
				{
					SoundEngine->play2D("audio/bleep.mp3", false);
					spawnPowerups(box);
					box.mDestroyed = true;
				}
				else
				{
					SoundEngine->play2D("audio/solid.wav", false);
					effects->mShake = true;
					shakeTime = 0.5f;
				}

				Direction dir = std::get<1>(collision);
				glm::vec2 diffVector = std::get<2>(collision);

				if (!(ball->mPassthrough && !box.mSolid))
				{
					if (dir == LEFT || dir == RIGHT)
					{
						ball->mVelocity.x = -ball->mVelocity.x;

						float penetration = ball->mRadius - std::abs(diffVector.x);

						if (dir == LEFT)
						{
							ball->mPosition.x += penetration;
						}
						else
						{
							ball->mPosition.x -= penetration;
						}
					}
					else
					{
						ball->mVelocity.y = -ball->mVelocity.y;

						float penetration = ball->mRadius - std::abs(diffVector.y);
						if (dir == UP)
						{
							ball->mPosition.y -= penetration;
						}
						else
						{
							ball->mPosition.y += penetration;
						}
					}
				}
			}
		}
	}

	Collision result = checkCollision(*ball, *player);
	if (!ball->mStuck && std::get<0>(result))
	{

		ball->mStuck = ball->mSticky;

		float centerBoard = player->mPosition.x + player->mSize.x / 2.0f;
		float distance = (ball->mPosition.x + ball->mRadius) - centerBoard;
		float percentage = distance / (player->mSize.x / 2.0f);

		float strength = 2.0f;
		glm::vec2 oldVelocity = ball->mVelocity;
		ball->mVelocity.x = INITIAL_BALL_VELOCITY.x * percentage * strength;
		ball->mVelocity.y = -1.0f * std::abs(ball->mVelocity.y);
		ball->mVelocity = glm::normalize(ball->mVelocity) * glm::length(oldVelocity);
	}

	for (PowerUp& powerUp : mPowerups)
	{
		if (!powerUp.mDestroyed)
		{
			if (powerUp.mPosition.y >= mHeight)
			{
				powerUp.mDestroyed = true;
			}
			if (checkCollision(*player, powerUp))
			{
				SoundEngine->play2D("audio/powerup.wav", false);
				activatePowerUp(powerUp);
				powerUp.mDestroyed = true;
				powerUp.mActivated = true;
			}
		}
	}
}

void Game::resetLevel()
{
	mLives = 3;
	if (this->mLevel == 0)
	{
		this->mLevels[0].load("levels/one.level", this->mWidth, this->mHeight / 2);
	}
	else if (this->mLevel == 1)
	{
		this->mLevels[1].load("levels/two.level", this->mWidth, this->mHeight / 2);
	}
	else if (this->mLevel == 2)
	{
		this->mLevels[2].load("levels/three.level", this->mWidth, this->mHeight / 2);
	}
	else if (this->mLevel == 3)
	{
		this->mLevels[3].load("levels/four.level", this->mWidth, this->mHeight / 2);
	}
}

void Game::resetPlayer()
{
	player->mSize = PLAYER_SIZE;
	player->mPosition = glm::vec2(this->mWidth / 2.0f - PLAYER_SIZE.x / 2.0f, this->mHeight - PLAYER_SIZE.y);
	ball->reset(player->mPosition + glm::vec2(PLAYER_SIZE.x / 2.0f - BALL_RADIUS, -(BALL_RADIUS * 2.0f)), INITIAL_BALL_VELOCITY);

}

void Game::spawnPowerups(GameObject& block)
{
	ResourceManager* instance = ResourceManager::getInstance();
	if (shouldSpawn(75))
	{
		std::cout << "Spawned powerup" << std::endl;
		mPowerups.push_back(
			PowerUp("speed", glm::vec3(0.5f, 0.5f, 1.0f), 0.0f, block.mPosition,
				instance->getTexture("tex_speed")));
	}

	if (shouldSpawn(75))
	{
		std::cout << "Spawned powerup" << std::endl;
		mPowerups.push_back(PowerUp("sticky" , glm::vec3(1.0f , 0.5f , 1.0f) , 20.0f , block.mPosition , 
			instance->getTexture("tex_sticky")));
	}

	if (shouldSpawn(75))
	{
		std::cout << "Spawned powerup" << std::endl;
		mPowerups.push_back(PowerUp("pass-through", glm::vec3(0.5f, 1.0f, 0.5f), 10.0f, block.mPosition,
			instance->getTexture("tex_passthrough")));
	}

	if (shouldSpawn(75))
	{
		std::cout << "Spawned powerup" << std::endl;
		mPowerups.push_back(PowerUp("pad_size_increase", glm::vec3(1.0f, 0.6f, 0.4f), 0.0f, block.mPosition,
			instance->getTexture("tex_increase")));
	}

	if (shouldSpawn(15))
	{
		std::cout << "Spawned powerup" << std::endl;
		mPowerups.push_back(PowerUp("confuse", glm::vec3(1.0f, 0.3f, 0.3f), 15.0f, block.mPosition,
			instance->getTexture("tex_confuse")));
	}

	if (shouldSpawn(15))
	{
		std::cout << "Spawned powerup" << std::endl;
		mPowerups.push_back(PowerUp("chaos", glm::vec3(0.9f, 0.25f, 0.25f), 15.0f, block.mPosition,
			instance->getTexture("tex_chaos")));
	}
}

void Game::updatePowerups(float deltaTime)
{
	for (PowerUp& powerUp : mPowerups)
	{
		powerUp.mPosition += powerUp.mVelocity * deltaTime;
		if (powerUp.mActivated)
		{
			powerUp.mDuration -= deltaTime;

			if (powerUp.mDuration <= 0.0f)
			{
				powerUp.mActivated = false;

				if (powerUp.mType == "sticky")
				{
					if (!isOtherPowerUpActive(mPowerups, "sticky"))
					{
						ball->mSticky = false;
						player->mColor = glm::vec3(1.0f);
					}
				}
				else if (powerUp.mType == "pass-through")
				{
					if (!isOtherPowerUpActive(mPowerups, "pass-through"))
					{
						ball->mPassthrough = false;
						ball->mColor = glm::vec3(1.0f);
					}
				}
				else if (powerUp.mType == "confuse")
				{
					if (!isOtherPowerUpActive(mPowerups, "confuse"))
					{
						effects->mConfuse = false;
					}
				}
				else if (powerUp.mType == "chaos")
				{
					if (!isOtherPowerUpActive(mPowerups, "chaos"))
					{
						effects->mChaos = false;
					}
				}
			}
		}
	}

	this->mPowerups.erase(std::remove_if(this->mPowerups.begin(), this->mPowerups.end(),
		[](const PowerUp& powerUp) { return powerUp.mDestroyed && !powerUp.mActivated; }), this->mPowerups.end());
}