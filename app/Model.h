#pragma once
#ifndef MODEL
#define MODEL

// this header is the intellectual property of me.

#include "GL/glew.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include "GL/glut.h"
#endif

#include <string>
#include <vector>

#include <GL/glm/glm.hpp>
#include <GL/glm/gtc/matrix_transform.hpp>

#include "shader.h"


class Model {
public:
	Model(std::string vertexShaderFilePath,
		std::string fragmentShaderFilePath,
		std::vector<glm::vec3> vertices,
		std::vector<glm::vec2> uvs,
		std::vector<glm::vec3> normals,
		std::vector<unsigned short> indices,
		std::vector<glm::vec3> indexed_vertices,
		std::vector<glm::vec2> indexed_uvs,
		std::vector<glm::vec3> indexed_normals);
	~Model();

	// methods
	virtual void render(glm::mat4 MVP); // model-view-projection matrix
	virtual void initGeom();
	void initGeom(std::string vertex_shader, std::string fragment_shader);


	

protected:
	Shader shader;
	GLuint cubeVAO; // move to child
	GLuint cubeVBO; // move to child

	std::vector<glm::vec3> vertices;
	std::vector<glm::vec2> uvs;
	std::vector<glm::vec3> normals;
	//bool res = loadOBJ("suzanne.obj", vertices, uvs, normals);

	std::vector<unsigned short> indices;
	std::vector<glm::vec3> indexed_vertices;
	std::vector<glm::vec2> indexed_uvs;
	std::vector<glm::vec3> indexed_normals;
	//indexVBO(vertices, uvs, normals, indices, indexed_vertices, indexed_uvs, indexed_normals);
};


#endif // !MODEL
