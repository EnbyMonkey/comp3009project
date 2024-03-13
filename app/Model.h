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

//#include "shader.h"

struct Vertex {
    Vertex() {
        pos = glm::vec4(0, 0, 0, 1);
        colour = glm::vec4(0, 0, 0, 0);
        normal = glm::vec3(0, 1, 0);
    }
    Vertex(const glm::vec4& _pos);
    Vertex(const glm::vec4 _pos, const glm::vec4 _colour) {
        pos = _pos;
        colour = _colour;
        normal = glm::vec3(0, 1, 0);
    }

    Vertex(const glm::vec4 _pos, const glm::vec3 _normal, const glm::vec4 _colour) {
        pos = _pos;
        colour = _colour;
        normal = _normal;
    }


    glm::vec4 pos;
    glm::vec3 normal;
    glm::vec4 colour;
};

typedef struct Vertex Vertex;

typedef std::vector<Vertex> Vertices;
typedef std::vector<unsigned int> Indices;


class Model {
public:
//	Model(std::string vertexShaderFilePath,
//		std::string fragmentShaderFilePath,
//		std::vector<glm::vec3> vertices,
//		std::vector<glm::vec2> uvs,
//		std::vector<glm::vec3> normals,
//		std::vector<unsigned short> indices,
//		std::vector<glm::vec3> indexed_vertices,
//		std::vector<glm::vec2> indexed_uvs,
//		std::vector<glm::vec3> indexed_normals);
	Model();
	~Model();

	// methods
	//virtual void render();
	//virtual void initGeom();
	void render(); // return to virtual once we implement child class
	void initGeom();

	// I copied this from the learn openGL example but I'm not sure we need it, and it's not implemented
	//void initGeom(std::string vertex_shader, std::string fragment_shader);

	glm::mat4 getModelMat();
	

protected:
	glm::mat4 modelMat;

	GLuint cubeVAO; // move to child
	GLuint cubeVBO; // move to child

	Vertices vertices;
	//std::vector<glm::vec2> uvs; //impliment uvs later
	//bool res = loadOBJ("suzanne.obj", vertices, uvs, normals);

	Indices indices;
	//td::vector<glm::vec2> indexed_uvs; //impliment uvs later
	//indexVBO(vertices, uvs, normals, indices, indexed_vertices, indexed_uvs, indexed_normals);
};


#endif // !MODEL
