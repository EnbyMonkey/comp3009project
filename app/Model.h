#pragma once
#ifndef MODEL
#define MODEL

// this header is the intellectual property of me.

#include "defs.h"
#include "Texture.h"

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
    Vertex(const glm::vec4 pos, const glm::vec3 normal, const glm::vec4 colour, const glm::vec2 uv) {
        this->pos = pos;
        this->colour = colour;
        this->normal = normal;
        this->uv = uv;
    }

    glm::vec4 pos;
    glm::vec3 normal;
    glm::vec4 colour;
    glm::vec2 uv;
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

	glm::mat4 getModelMat();
    struct material getMaterial();
	
    void setTexture(Texture *texture);

protected:
	glm::mat4 modelMat;
    struct material material;

	GLuint VAO;
	GLuint vtxVBO;
    GLuint indVBO;

	Vertices vertices;
	Indices indices;
    
    Texture *texture;
};


#endif // !MODEL
