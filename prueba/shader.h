#pragma once
#include <glad/glad.h>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <glm/glm.hpp>

class shader
{
public:
	unsigned int ID;

	shader(const char* vertexPath, const char* FragmentPath);
	void use();

	void setBool(const std::string &name, bool value) const;
	void setInt(const std:: string &name, int value)  const;
	void setFloat(const std::string &name, float value) const;
	void setVec4(const std::string &name, const glm::vec4& vector) const;
	void setMat4(const std::string &name, const glm::mat4& var)const;
	void setVec2(const std::string &name, const glm::vec2& vector)const;
	void setVec2(const std::string& name, float x, float y)const;
	void setVec3(const std::string& name, const glm::vec3& vector)const;
	void setVec3(const std::string& name, float x, float y, float z)const;
};

