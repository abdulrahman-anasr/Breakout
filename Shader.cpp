#include "Shader.h"

Shader::Shader()
{

}

Shader& Shader::use()
{
	glUseProgram(this->mID);
	return *this;
}

void Shader::compile(const char* vertexSource, const char* fragmentSource, const char* geometrySource)
{
	unsigned sVertex, sFragment, sGeometry;
	sVertex = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(sVertex, 1, &vertexSource, NULL);
	glCompileShader(sVertex);
	checkCompileErrors(sVertex, "VERTEX");

	sFragment = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(sFragment, 1, &fragmentSource, NULL);
	glCompileShader(sFragment);
	checkCompileErrors(sFragment, "FRAGMENT");

	if (geometrySource != nullptr)
	{
		sGeometry = glCreateShader(GL_GEOMETRY_SHADER);
		glShaderSource(sGeometry, 1, &geometrySource, NULL);
		glCompileShader(sGeometry);
		checkCompileErrors(sGeometry, "GEOMETRY");
	}

	this->mID = glCreateProgram();
	glAttachShader(this->mID, sVertex);
	glAttachShader(this->mID, sFragment);
	if (geometrySource != nullptr)
	{
		glAttachShader(this->mID, sGeometry);
	}
	glLinkProgram(this->mID);
	checkCompileErrors(this->mID, "PROGRAM");
	glDeleteShader(sVertex);
	glDeleteShader(sFragment);
	if (geometrySource != nullptr)
	{
		glDeleteShader(sGeometry);
	}
}

void Shader::checkCompileErrors(unsigned int object, std::string type)
{
	int success;
	char infoLog[1024];
	if (type != "PROGRAM")
	{
		glGetShaderiv(object, GL_COMPILE_STATUS, &success);
		if (!success)
		{
			glGetShaderInfoLog(object, 1024, NULL, infoLog);
			std::cout << "| ERROR::SHADER: Compile-time error: Type: " << type << "\n" << infoLog 
				<< "\n -- --------------------------------------------------- -- " << std::endl;
		}
	}
	else
	{
		glGetProgramiv(object, GL_LINK_STATUS, &success);
		if (!success)
		{
			glGetShaderInfoLog(object, 1024, NULL, infoLog);
			std::cout << " | ERROR::SHADER: Link-time error: Type: " << type << "\n" << infoLog
				<< "\n -- --------------------------------------------------- -- " << std::endl;
		}
	}
}

GLint Shader::getUniformLocation(const char* name)
{
	return glGetUniformLocation(this->mID, name);
}

void Shader::setFloat(const char* name, float value, bool useShader)
{
	if (useShader)
		this->use();
	
	glUniform1f(getUniformLocation(name), value);
}

void Shader::setInteger(const char* name, int value, bool useShader)
{
	if (useShader)
		this->use();

	glUniform1i(getUniformLocation(name), value);
}

void Shader::setVec2(const char* name, const glm::vec2& vec, bool useShader)
{
	if (useShader)
		this->use();

	glUniform2fv(getUniformLocation(name), 1, glm::value_ptr(vec));
}

void Shader::setVec2(const char* name, float x, float y, bool useShader)
{
	if (useShader)
		this->use();
	glUniform2f(glGetUniformLocation(this->mID, name), x, y);
}

void Shader::setVec3(const char* name, float x, float y, float z, bool useShader)
{
	if (useShader)
		this->use();
	glUniform3f(glGetUniformLocation(this->mID, name), x, y, z);
}

void Shader::setVec3(const char* name, const glm::vec3& value, bool useShader)
{
	if (useShader)
		this->use();
	glUniform3f(glGetUniformLocation(this->mID, name), value.x, value.y, value.z);
}

void Shader::setVec4(const char* name, float x, float y, float z, float w, bool useShader)
{
	if (useShader)
		this->use();
	glUniform4f(glGetUniformLocation(this->mID, name), x, y, z, w);
}

void Shader::setVec4(const char* name, const glm::vec4& value, bool useShader)
{
	if (useShader)
		this->use();
	glUniform4f(glGetUniformLocation(this->mID, name), value.x, value.y, value.z, value.w);
}

void Shader::setMat4(const char* name, const glm::mat4& matrix, bool useShader)
{
	if (useShader)
		this->use();
	glUniformMatrix4fv(glGetUniformLocation(this->mID, name), 1, false, glm::value_ptr(matrix));
}