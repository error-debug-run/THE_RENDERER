#pragma once

#include <string>


class shaderGenerator
{
public:
	static bool generate3DShader(std::string name);
	bool generate2DShader(std::string name);
};