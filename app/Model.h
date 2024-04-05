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
    //posiiton & colour
    Vertex(const glm::vec4 pos, const glm::vec4 colour) {
        this->pos = pos;
        this->colour = colour;
        this->normal = glm::vec3(0, 0, 0);
        this->uv = glm::vec2(0, 0);
    }
    //posiiton, colour, & normal
    Vertex(const glm::vec4 pos, const glm::vec4 colour, const glm::vec3 normal) {
        this->pos = pos;
        this->colour = colour;
        this->normal = normal;
        this->uv = glm::vec2(0, 0);
    }
    //posiiton, colour, & uv
    Vertex(const glm::vec4 pos, const glm::vec4 colour, const glm::vec2 uv) {
        this->pos = pos;
        this->colour = colour;
        this->normal = glm::vec3(0, 0, 0);
        this->uv = uv;
    }
    //posiiton, colour, normal, & uv
    Vertex(const glm::vec4 pos, const glm::vec4 colour, const glm::vec3 normal, const glm::vec2 uv) {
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

typedef std::vector<glm::vec4> ColourList;


class Model {
public:
	Model();
	~Model();

	// methods
	virtual void render();
    void initBuffers();
    void loadObj(std::string filePath, ColourList colours);

	glm::mat4 getModelMat();
    struct material getMaterial();
	
    void setTexture(Texture *texture, int repeats = 1);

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
