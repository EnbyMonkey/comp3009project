#pragma once

#ifndef SHADER_H
#define SHADER_H

#include <GL/glew.h>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

#include <GL/glm/glm.hpp>
#include <GL/glm/gtc/matrix_transform.hpp>

#include "defs.h"

class Shader {
public:
	// constructor
	Shader();
	Shader(std::string vertexShaderFilePath, std::string fragmentShaderFilePath);

	~Shader();
	
	// methods
	void use(); // glUseProgram(shaderProgramID);
	std::map<std::string, GLuint> getAttribLocations(); // return the location id associated to the given name
	// TODO: create setters for uniforms, to avoid needing to reference ID outside of Shader class
	// eg void setLight()
	// the opengl example uses setBool, setInt, setFloat, with input params std::string name, value
	// So you put in the name of the uniform you want to set, and the value
	void setMat4(const std::string& name, const glm::mat4& mat);
	
	// attributes
	GLuint shaderProgramID;

};

#endif // !SHADER_H
