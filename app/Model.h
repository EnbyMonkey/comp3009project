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

#include <GL/glm/vec3.hpp>

class Model {
public:
	Model();
	Model(glm::vec3* v, glm::vec3* c);
	~Model();

	// methods
	virtual int render();
	void setInitialOrientation(glm::vec3 orientation);
	void setInitialOrientation(float angleX, float angleY, float angleZ);
	void setInitialPosition(glm::vec3 position);
	void setInitialPosition(int posX, int posY, int posZ);
	//void rotate(float angleX, float angleY, float angleZ);

	

protected:
	glm::vec3 position; // the position of the object in space. usually a vertex in the object. useful to make note of which one
	glm::vec3 scale; // a scaling factor in each axis: scale.x, scale.y, scale.z

	glm::vec3 orientation; // the angle of rotation in the x,y,z-axes

	glm::vec3* vertices;
	glm::vec3* colors;
};


#endif // !MODEL
