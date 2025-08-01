#include "ParticleGenerator.h"

ParticleGenerator::ParticleGenerator(Shader shader, Texture2D texture, unsigned int amount) :
	mShader(shader), mTexture(texture), mAmount(amount)
{
	this->init();
}

void ParticleGenerator::init()
{
	unsigned int VBO;
    float particle_quad[] = {
        0.0f, 1.0f, 0.0f, 1.0f,
        1.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.0f,

        0.0f, 1.0f, 0.0f, 1.0f,
        1.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 0.0f, 1.0f, 0.0f
    };
    glGenVertexArrays(1, &this->VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(this->VAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(particle_quad) , particle_quad , GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glBindVertexArray(0);

    for (unsigned int i = 0; i < this->mAmount; i++)
    {
        this->mParticles.push_back(Particle());
    }
}

void ParticleGenerator::draw()
{
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    this->mShader.use();
    int count = 0;
    for (Particle& particle : this->mParticles)
    {
        
        if (particle.mLife > 0.0f)
        {
            this->mShader.setVec2("offset", particle.mPosition);
            this->mShader.setVec4("color", particle.mColor);
            this->mTexture.bind();
            glBindVertexArray(this->VAO);
            glDrawArrays(GL_TRIANGLES, 0, 6);
            glBindVertexArray(0);
        }
    }

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

unsigned int lastUsedParticle = 0;
unsigned int ParticleGenerator::firstUnusedParticle()
{
    for (unsigned int i = lastUsedParticle; i < mAmount; i++)
    {
        if (mParticles[i].mLife <= 0.0f)
        {
            lastUsedParticle = i;
            return i;
        }
    }

    for (unsigned int i = 0; i < lastUsedParticle; i++)
    {
        if (mParticles[i].mLife <= 0.0f)
        {
            lastUsedParticle = i;
            return i;
        }
    }

    lastUsedParticle = 0;
    return lastUsedParticle;
}

void ParticleGenerator::update(float deltaTime, GameObject& object, unsigned int newParticles, glm::vec2 offset)
{
    for (unsigned int i = 0; i < newParticles; i++)
    {
        int unusedParticle = firstUnusedParticle();
        respawnParticle(mParticles[unusedParticle], object, offset);
    }

    for (unsigned int i = 0; i < mAmount; i++)
    {
        Particle& particle = this->mParticles[i];
        particle.mLife -= deltaTime;
        if (particle.mLife > 0.0f)
        {
            particle.mPosition -= particle.mVelocity * deltaTime;
            particle.mColor.a -= deltaTime * 2.5f;
        }
    }
}

void ParticleGenerator::respawnParticle(Particle& particle, GameObject& object, glm::vec2 offset)
{
    float random = ((rand() % 100) - 50) / 10.0f;
    float rColor = 0.5f + ((rand() % 100) / 100.0f);

    particle.mPosition = object.mPosition + random + offset;
    particle.mColor = glm::vec4(rColor, rColor, rColor, 1.0f);
    particle.mLife = 1.0f;
    particle.mVelocity = object.mVelocity * 0.1f;
}