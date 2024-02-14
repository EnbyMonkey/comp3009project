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

#include "Geometry.h"

class Model {
public:
	Model();
	Model(Vertices, Indices);
	~Model();

	// methods
	virtual int render();
	void setInitialRotation(float angleX, float angleY, float angleZ);
	void setInitialPosition(Vector3f position);
	void rotate(float angleX, float angleY, float angleZ);

	

protected:
	// use .obj file instead?
	Vertices vertices; // vertex coordinates
	Indices indices; // vertex indices

	float x_axis_rotation; // the angle of rotation in the x-axis
	float y_axis_rotation; // the angle of rotation in the y-axis
	float z_axis_rotation; // the angle of rotation in the z-axis

	Vector3f position; // the position of the object in space. usually a vertex in the object. useful to make note of which one
	Vector3f scale; // a scaling factor in each axis: scale.x, scale.y, scale.z
};


#endif // !MODEL
