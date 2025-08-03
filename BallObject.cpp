#include "BallObject.h"


BallObject::BallObject(): GameObject(), mRadius(12.5f), mStuck(true)
{

}

BallObject::BallObject(glm::vec2 pos, float radius, glm::vec2 velocity, Texture2D sprite) :
	GameObject(pos, glm::vec2(radius * 2.0f, radius * 2.0f), sprite, glm::vec3(1.0f), velocity),
	mRadius(radius), mStuck(true), mPassthrough(false), mSticky(false)
{

}



glm::vec2 BallObject::move(float deltaTime, unsigned int window_width)
{
	if (!mStuck)
	{
		mPosition += mVelocity * deltaTime;

		if (mPosition.x <= 0.0f)
		{
			mVelocity.x = -mVelocity.x;
			mPosition.x = 0.0f;
		}
		else if (mPosition.x + mSize.x >= window_width)
		{
			mVelocity.x = -mVelocity.x;
			mPosition.x = window_width - mSize.x;
		}
		if (mPosition.y <= 0.0f)
		{
			mVelocity.y = -mVelocity.y;
			mPosition.y = 0.0f;
		}
	}

	return mPosition;
}

void BallObject::reset(glm::vec2 position, glm::vec2 velocity)
{
	this->mPosition = position;
	this->mVelocity = velocity;
	mStuck = true;
}