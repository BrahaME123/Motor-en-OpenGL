#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "shader.h"
#include <glm/gtc/type_ptr.hpp>
shader::shader(const char* vertexPath, const char* fragmentPath) {
	std::string vertexCode;
	std::string fragmentCode;
	std::ifstream vShaderFile;
	std::ifstream fShaderFile;
	vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try
	{

		vShaderFile.open(vertexPath);
		fShaderFile.open(fragmentPath);
		std::stringstream vShaderStream, fShaderStream;
		vShaderStream << vShaderFile.rdbuf();
		fShaderStream << fShaderFile.rdbuf();

		vShaderStream.clear();
		fShaderStream.clear();

		vertexCode = vShaderStream.str();
		fragmentCode = fShaderStream.str();
	}
	catch (std::ifstream::failure e)
	{
		std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ\n" << std::endl;
	}
	const char* vShaderCode = vertexCode.c_str();
	const char* fShaderCode = fragmentCode.c_str();
	
	
	//COMPILINIG

	unsigned int vertex, fragment;

	int success;
	char infoLog[512];
	

	//vertex shader

	vertex = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertex, 1, &vShaderCode, NULL);
	glCompileShader(vertex);
	glGetShaderiv(vertex,GL_LINK_STATUS,&success);
	if (!success)
	{
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << std::endl;
	}

	//fragment shader

	fragment = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragment, 1, &fShaderCode, NULL);
	glCompileShader(fragment);
	glGetShaderiv(fragment,GL_COMPILE_STATUS,&success);
	if (!success)
	{
		std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << std::endl;
	}

	//SHADER PROGRAM

	ID = glCreateProgram();
	glAttachShader(ID, vertex);
	glAttachShader(ID, fragment);
	glLinkProgram(ID);

	glGetProgramiv(ID, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(ID,512,NULL,infoLog);
		std::cout << "ERROR::LINKING::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
	}

	glDeleteShader(vertex);
	glDeleteShader(fragment);
}

void shader::use() {
	glUseProgram(ID);
}

void shader::setBool(const std::string &name, bool value) const{
	glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value);
}
void shader::setInt(const std::string &name, int value) const{
	glUniform1i(glGetUniformLocation(ID,name.c_str()), value);
}
void shader::setFloat(const std::string& name, float value) const {
	glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
}


void shader::setVec4(const std::string &name, const glm::vec4& vector) const{
	glUniform4fv(glGetUniformLocation(ID,name.c_str()), 1 , glm::value_ptr(vector));
}
void shader::setVec2(const std::string &name, const glm::vec2& value) const{
	glUniform2fv(glGetUniformLocation(ID, name.c_str()),1, &value[0]);
}
void shader::setVec2(const std::string &name, float x, float y) const {
	glUniform2f(glGetUniformLocation(ID, name.c_str()), x,y);
}
void shader::setVec3(const std::string &name, const glm::vec3& vector) const{
	glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1 , &vector[0]);
	//SIN CONST , ourShader.setvec3 x y z NO EMPILA
}
void shader::setVec3(const std::string& name, float x, float y, float z) const {
	glUniform3f(glGetUniformLocation(ID, name.c_str()), x, y,z);
}

void shader::setMat4(const std::string& name, const glm::mat4 &var)const {
	glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, glm::value_ptr(var));
}
