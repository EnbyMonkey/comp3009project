#pragma once
#ifndef defs_h
#define defs_h

#ifdef __APPLE__
    #define UPGRADE_GL GLUT_3_2_CORE_PROFILE
    #define GL_SILENCE_DEPRECATION
    #include "GL/glew.h"
    #include <GLUT/glut.h>
#else
    #define UPGRADE_GL 0
    #include "GL/glew.h"
    #include "GL/glut.h"
#endif

#include <iostream>
#include <stdio.h>
#include <string>
#include <map>
#include <vector>

#include "GL/glm/glm.hpp"
#include "GL/glm/gtc/matrix_transform.hpp"
#include "GL/glm/gtx/rotate_vector.hpp"
#include "GL/glm/gtx/string_cast.hpp"



//window properties
#define WINDOW_WIDTH 400
#define WINDOW_HEIGHT 400
#define WINDOW_POS_X 100
#define WINDOW_POS_Y 100

#define NEAR_PLANE 1.0
#define FAR_PLANE 1000.0

//render modes
#define CAMERA_POV 0
#define LIGHT_POV 1

//shadow map texture resolution
#define MAP_WIDTH 2048
#define MAP_HEIGHT 2048

#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3
#define FORWARDS 4
#define BACKWARDS 5

#define ROLL 1
#define PITCH 2
#define YAW 3

//render types
#define DEPTH 0
#define LIGHT 1

//texture ids
#define MODEL_TEX_LOC 0
#define SHADOW_TEX_LOC 1

#endif
