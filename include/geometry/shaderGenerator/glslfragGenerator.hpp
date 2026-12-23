#pragma once

#include <string>


class glslfragGenerator
{
public:
	static bool generate3DFragShader(std::string name);
	bool generate2DFragShader(std::string name);

};