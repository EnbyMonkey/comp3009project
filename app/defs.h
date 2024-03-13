#ifndef defs_h
#define defs_h

#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include "GL/glew.h"
#include <GLUT/glut.h>
#else
#include "GL/glew.h"
#include "GL/glut.h"
#endif

#include <stdio.h>
#include <string>
#include <map>


// should also define window size here
// perspective here
// speeds

#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3
#define FORWARDS 4
#define BACKWARDS 5

#define ROLL 1
#define PITCH 2
#define YAW 3


#endif
