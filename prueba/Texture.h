#pragma once
#include <string>
#include <glad/glad.h>

class Texture
{
	public:
		unsigned int ID;
		int width, height, nrChannels;

		Texture(const std::string& path);
		void bind(unsigned int unit = 0)const;
};

