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

#include "defs.h"

#include <string>
#include <vector>

#include <GL/glm/glm.hpp>
#include <GL/glm/gtc/matrix_transform.hpp>


struct Vertex {
    Vertex() {}
    Vertex(const glm::vec4 pos, const glm::vec4 colour) {
        this->pos = pos;
        this->colour = colour;
        this->normal = glm::vec3(0, 1, 0);
    }
    Vertex(const glm::vec4 pos, const glm::vec3 normal, const glm::vec4 colour) {
        this->pos = pos;
        this->colour = colour;
        this->normal = normal;
    }

    glm::vec4 pos;
    glm::vec3 normal; //implement these later
    glm::vec4 colour;
    //texture here probably
};
typedef struct Vertex Vertex;

typedef std::vector<Vertex> Vertices;
typedef std::vector<unsigned int> Indices;


class Model {
public:
	Model();
	~Model();

	// methods
	virtual void render();
	void initBuffers(std::map<std::string, unsigned int> attribs);

	glm::mat4 getModelMat();
	

protected:
	glm::mat4 modelMat;

	GLuint VAO;
	GLuint vtxVBO;
    GLuint indVBO;

	Vertices vertices;
	Indices indices;
	//impliment uvs later
};


#endif // !MODEL
