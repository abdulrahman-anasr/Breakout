#include "Game.h"

Game::Game(unsigned int width, unsigned int height) : mState(GAME_ACTIVE), mKeys() , mWidth(width) , mHeight(height)
{

}

Game::~Game()
{

}

PostProcessor* effects;
float shakeTime = 0.0f;


SpriteRenderer* renderer;

GameObject* player;

ParticleGenerator* generator;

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


void Game::init()
{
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
		resetLevel();
		resetPlayer();
	}
}

void Game::processInput(float deltaTime)
{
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
}

void Game::render()
{
	ResourceManager* instance = ResourceManager::getInstance();
	if (mState == GAME_ACTIVE)
	{
		effects->beginRender();
		renderer->drawSprite(instance->getTexture("background"), glm::vec2(0.0f, 0.0f), glm::vec2(mWidth, mHeight), 0.0f);
		player->draw(*renderer);
		mLevels[mLevel].draw(*renderer);

		generator->draw();

		ball->draw(*renderer);
		effects->endRender();
		effects->render(glfwGetTime());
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
					box.mDestroyed = true;
				}
				else
				{
					effects->mShake = true;
					shakeTime = 0.5f;
				}

				Direction dir = std::get<1>(collision);
				glm::vec2 diffVector = std::get<2>(collision);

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

	Collision result = checkCollision(*ball, *player);
	if (!ball->mStuck && std::get<0>(result))
	{
		float centerBoard = player->mPosition.x + player->mSize.x / 2.0f;
		float distance = (ball->mPosition.x + ball->mRadius) - centerBoard;
		float percentage = distance / (player->mSize.x / 2.0f);

		float strength = 2.0f;
		glm::vec2 oldVelocity = ball->mVelocity;
		ball->mVelocity.x = INITIAL_BALL_VELOCITY.x * percentage * strength;
		ball->mVelocity.y = -1.0f * std::abs(ball->mVelocity.y);
		ball->mVelocity = glm::normalize(ball->mVelocity) * glm::length(oldVelocity);
	}
}

void Game::resetLevel()
{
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