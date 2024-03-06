#pragma once

#ifndef SHADER_H
#define SHADER_H

#include <GL/glew.h>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class Shader {
public:
	Shader(std::string vertexShaderFilePath, std::string fragmentShaderFilePath);
	
	void use(); // glUseProgram(shaderProgramID);
	// TODO: create setters for uniforms, to avoid needing to reference ID outside of Shader class
	// eg void setLight()
	// the opengl example uses setBool, setInt, setFloat, with input params std::string name, value
	// So you put in the name of the uniform you want to set, and the value
	

	GLuint shaderProgramID;


};

#endif // !SHADER_H
