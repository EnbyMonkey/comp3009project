#pragma once

#ifndef GEOMETRY
#define GEOMETRY

// intellectual of me

#include "GL/glew.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include "GL/glut.h"
#endif

#include <vector>
#include "nuss_math.h"

struct Vertex {
	Vector4f position;
	Vector4f color;
};

typedef struct Vertex Vertex;

typedef std::vector<Vertex>			Vertices;
typedef std::vector<unsigned int>	Indices;

#endif // !GEOMETRY
