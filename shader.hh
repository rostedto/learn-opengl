#ifndef SHADER_HH
#define SHADER_HH

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include <fstream>
#include <iostream>
#include <sstream>

namespace shader
{

//reads file into a std::string
inline std::string readFile(std::string fileName)
{
	std::ifstream file(fileName);
	if (!file) {
		std::cout << "Error reading file: " << fileName << '\n';
		return "";
	} else {
		std::string shaderSource;
		std::string line;
		while (getline(file, line)) {
			shaderSource += line;
			shaderSource += '\n';
		}
		file.close();
		return shaderSource;
	}
}

inline unsigned int build(std::string vShaderFileName,
								std::string fShaderFileName)
{
	unsigned int vertex;
	unsigned int fragment;
	int success;
	char infoLog[512];

	//Lue shaderien tiedostot
	std::string tmpVShaderSource = shader::readFile(vShaderFileName);
	std::string tmpFShaderSource = shader::readFile(fShaderFileName);
	//muunna std::string -> const c string
	const char* vShaderSource = tmpVShaderSource.c_str();
	const char* fShaderSource = tmpFShaderSource.c_str();

	vertex = glCreateShader(GL_VERTEX_SHADER);
	fragment = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(vertex, 1, &vShaderSource, NULL);
	glShaderSource(fragment, 1, &fShaderSource, NULL);

	//Compilaa shaderit ja tarkista errorit
	glCompileShader(vertex);
	glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(vertex, 512, NULL, infoLog);
		std::cout << "vertex shader compilation failed " << infoLog << '\n';
	}
	glCompileShader(fragment);
	glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(fragment, 512, NULL, infoLog);
		std::cout << "fragment shader compilation failed " << infoLog << '\n';
	}
	//Linkitä shaderit ja tarkista errorit
	unsigned int ID = glCreateProgram();
	glAttachShader(ID, vertex);
	glAttachShader(ID, fragment);
	glLinkProgram(ID);
	glGetProgramiv(ID, GL_LINK_STATUS, &success);
	if (!success) {
		glGetProgramInfoLog(ID, 512, NULL, infoLog);
		std::cout << "shader program linking failed " << infoLog << '\n';
	}

	glDeleteShader(vertex);
	glDeleteShader(fragment);
	return ID;
}

void setMat4(unsigned int shaderProgram, const char* uniformName, glm::mat4 value)
{
	unsigned int loc = glGetUniformLocation(shaderProgram, uniformName);
	glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(value));
}

void setVec4(unsigned int shaderProgram, const char* uniformName, glm::vec4 value)
{
	unsigned int loc = glGetUniformLocation(shaderProgram, uniformName);
	glUniform4fv(loc, 1, glm::value_ptr(value));
}

void setVec3(unsigned int shaderProgram, const char* uniformName, glm::vec3 value)
{
	unsigned int loc = glGetUniformLocation(shaderProgram, uniformName);
	glUniform3fv(loc, 1, glm::value_ptr(value));
}

void setFloat(unsigned int shaderProgram, const char* uniformName, float value)
{
	unsigned int loc = glGetUniformLocation(shaderProgram, uniformName);
	glUniform1f(loc, value);
}

void setInt(unsigned int shaderProgram, const char* uniformName, int value)
{
	unsigned int loc = glGetUniformLocation(shaderProgram, uniformName);
	glUniform1i(loc, value);
}

void setBool(unsigned int shaderProgram, const char* uniformName, bool value)
{
	unsigned int loc = glGetUniformLocation(shaderProgram, uniformName);
	glUniform1i(loc, value);
}

void setUint(unsigned int shaderProgram, const char* uniformName, unsigned int value)
{
	unsigned int loc = glGetUniformLocation(shaderProgram, uniformName);
	glUniform1ui(loc, value);
}

}
#endif
