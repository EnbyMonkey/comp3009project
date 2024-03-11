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

#include <stdio.h>

#include "defs.h"
#include "UI.h"
#include "Camera.h"
#include "Model.h"
#include "Shader.h"


class Control {
public:
    Control();
    ~Control();
    
    //init functions
    static void setControl(Control * _control); //for static fns
    int initOpenGL(int argc, char** argv);
    int init(); //init geoms
    
    //static callbacks
    static void renderCB();
    static void resizeWindowCB(int width, int height);
    static void timerCB(int operation);

private:
    static Control* control;
    
    Camera cam;
    Model testObj;
    Shader testShader;

    void render();
    void resizeWindow(int width, int height);

    int timer(int operation);
};


#endif
