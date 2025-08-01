#pragma once
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


class Shader {
public:
	unsigned int mID;

	Shader();

	Shader& use();

	void compile(const char* vertexSource, const char* fragmentSource, const char* geometrySource = nullptr);

	GLint getUniformLocation(const char* name);

	void setFloat(const char* name , float value , bool useShader = false);
	void setInteger(const char* name , int value , bool useShader = false);
	void setVec2(const char* name, float x, float y, bool useShader = false);
	void setVec2(const char* name, const glm::vec2& vec, bool useShader = false);
	void setVec3(const char* name, float x, float y, float z, bool useShader = false);
	void setVec3(const char* name, const glm::vec3& vec, bool useShader = false);
	void setVec4(const char* name, float x, float y, float z, float w, bool useShader = false);
	void setVec4(const char* name, const glm::vec4& vec, bool useShader = false);
	void setMat4(const char* name, const glm::mat4& mat, bool useShader = false);

	void checkCompileErrors(unsigned int object, std::string type);
};