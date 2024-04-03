#pragma once
#ifndef MODEL
#define MODEL

// this header is the intellectual property of me.

#include "defs.h"

#include <vector>


struct material {
    float ambient;
    float diffuse;
    float specular;
    float radiation;
};
typedef struct material material;


struct Vertex {
    Vertex() {}
    Vertex(const glm::vec4 pos, const glm::vec4 colour) {
        this->pos = pos;
        this->colour = colour;
        this->normal = glm::vec3(0, 0, 0);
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
    void initBuffers();
	//void initBuffers(std::map<std::string, unsigned int> attribs);
    void loadObj(std::string filePath);

	glm::mat4 getModelMat();
    struct material getMaterial();
	

protected:
	glm::mat4 modelMat;
    struct material material;

	GLuint VAO;
	GLuint vtxVBO;
    GLuint indVBO;

	Vertices vertices;
	Indices indices;
	//impliment uvs later
    
    //add material here
};


#endif // !MODEL
