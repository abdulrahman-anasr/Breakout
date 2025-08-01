#include "GameObject.h"

GameObject::GameObject() : mPosition(0.0f, 0.0f), mSize(1.0f, 1.0f), mVelocity(0.0f), mColor(1.0f), mRotation(0.0f), 
mSprite(), mSolid(false), mDestroyed(false) {}

GameObject::GameObject(glm::vec2 pos, glm::vec2 size, Texture2D sprite,
	glm::vec3 color, glm::vec2 velocity) :
	mPosition(pos) , mSize(size) , mSprite(sprite) , mColor(color) , mVelocity(velocity) , mRotation(0.0f),
	mSolid(false) , mDestroyed(false)
{

}

void GameObject::draw(SpriteRenderer& renderer)
{
	renderer.drawSprite(mSprite, mPosition, mSize, mRotation, mColor);
}