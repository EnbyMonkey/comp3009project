#include "shader.h"

Shader::Shader() {}

Shader::~Shader() {}

// read and build shader in the constructor
Shader::Shader(std::string vertexShaderFilePath, std::string fragmentShaderFilePath) {
	
	/* Read shader code from file */

	// to store the shader code
	std::string vertexShaderCode;
	std::string fragmentShaderCode;

	// file stream object for reading the code from file
	std::ifstream vertexShaderFile;
	std::ifstream fragmentShaderFile;

	// TODO: implement error checking for file stream objects

	//open files
	vertexShaderFile.open(vertexShaderFilePath);
	fragmentShaderFile.open(fragmentShaderFilePath);

	std::stringstream vertexShaderStream, fragmentShaderStream;

	// read file buffer content into stream
	vertexShaderStream << vertexShaderFile.rdbuf();
	fragmentShaderStream << fragmentShaderFile.rdbuf();

	// close files
	vertexShaderFile.close();
	fragmentShaderFile.close();

	// stream -> string
	vertexShaderCode = vertexShaderStream.str();
	fragmentShaderCode = fragmentShaderStream.str();

	// string -> const char* (required for glShaderSource)
	const char* vertexCode = vertexShaderCode.c_str();
	const char* fragmentCode = fragmentShaderCode.c_str();


	/* Create shader program */
	GLuint vertexShaderID, fragmentShaderID;
	int success;
	char errorMessage[512];

	// Create the vertex shader
	vertexShaderID = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShaderID, 1, &vertexCode, NULL);
	glCompileShader(vertexShaderID);

	// check for compile errors
	glGetShaderiv(vertexShaderID, GL_COMPILE_STATUS, &success);

	// if there are errors, print them to the terminal
	if (!success) {
		glGetShaderInfoLog(vertexShaderID, 512, NULL, errorMessage);
		std::cout << "Error: Vertex compilation failed\n" << errorMessage << std::endl;
	}

	// Create the fragment shader
	fragmentShaderID = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShaderID, 1, &fragmentCode, NULL);
	glCompileShader(fragmentShaderID);

	// check for compile errors
	glGetShaderiv(fragmentShaderID, GL_COMPILE_STATUS, &success);

	// if there are errors, print them to the terminal
	if (!success) {
		glGetShaderInfoLog(fragmentShaderID, 512, NULL, errorMessage);
		std::cout << "Error: Fragment compilation failed\n" << errorMessage << std::endl;
	}

	// attach and link vertex and fragment shaders
	shaderProgramID = glCreateProgram();
	glAttachShader(shaderProgramID, vertexShaderID);
	glAttachShader(shaderProgramID, fragmentShaderID);
	glLinkProgram(shaderProgramID);

	// check for linking errors
	glGetProgramiv(shaderProgramID, GL_LINK_STATUS, &success);

	// if there are errors, print them to the terminal
	if (!success) {
		glGetProgramInfoLog(shaderProgramID, 512, NULL, errorMessage);
		std::cout << "Error: Shader linking failed\n" << errorMessage << std::endl;
	}

	// delete vertex and fragment shaders (they are linked into openGL so we don't need them anymore)
	glDeleteShader(vertexShaderID);
	glDeleteShader(fragmentShaderID);
}

void Shader::use() {
	glUseProgram(shaderProgramID);
}

std::map<std::string, GLuint> Shader::getAttribLocations() {
	GLint i, count, size;
	GLenum type; // type of the variable (float, vec3 or mat4, etc)

	const GLsizei bufSize = 16; // maximum name length
	GLchar name[bufSize]; // variable name in GLSL
	GLsizei length; // name length
	std::map<std::string, GLuint> attribs;

	glGetProgramiv(shaderProgramID, GL_ACTIVE_ATTRIBUTES, &count);

	for (int i = 0; i < count; i++) {
		glGetActiveAttrib(shaderProgramID, (GLuint)i, bufSize, &length, &size, &type, name);
		attribs[name] = i;
	}
	
	return attribs;
}

void Shader::setMat4(const std::string& name, const glm::mat4& mat) {
	glUniformMatrix4fv(glGetUniformLocation(shaderProgramID, name.c_str()), 1, GL_FALSE, &mat[0][0]);
}

void Shader::setVec3(const std::string& name, const glm::vec3& vec) {
    glUniform3fv(glGetUniformLocation(shaderProgramID, name.c_str()), 1, (float*)&vec);
}

void Shader::setFloat(const std::string& name, const float num) {
    glUniform1fv(glGetUniformLocation(shaderProgramID, name.c_str()), 1, (float*)&num);
}

void Shader::setInt(const std::string& name, const int num) {
    glUniform1i(glGetUniformLocation(shaderProgramID, name.c_str()), num);
}
