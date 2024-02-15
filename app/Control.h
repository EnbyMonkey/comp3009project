#pragma once
#ifndef CONTROL_HEADER
#define CONTROL_HEADER

#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include "GL/glew.h"
#include <GLUT/glut.h>
#else
#include "GL/glew.h"
#include "GL/glut.h"
#endif

#include "UI.h"
#include <vector>
#include "GL/nuss_math.h"


class Control {
public:
    Control();
    ~Control();
    
    //init functions
    static void setControl(Control * _control); //for static fns
    int initOpenGL(int argc, char** argv, int posX, int posY, int winWidth, int winHeight);
    int init(); //init geoms
    
    //static callbacks
    static void renderCB();
    static void resizeWindowCB(int width, int height);
    static void timerCB(int operation);

private:
    static Control* control;
    //models & camera go here

    void render();
    void resizeWindow(int width, int height);

    int timer(int operation);
};


#endif
