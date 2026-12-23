#pragma once

#include <iostream>
#include <string>

class glslvertGenerator
{
public:
	static bool generate3DVertShader(std::string name);
	bool generate2DVertShader(std::string name);

};