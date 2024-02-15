#pragma once
#ifndef CONTROL_HEADER
#define CONTROL_HEADER

#include "GL/glew.h"
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#else
#include "GL/glut.h"
#endif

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
    static void keyboardCB(unsigned char key, int x, int y);
    static void specialKeyboardCB(int key, int x, int y);
    static void mouseCB(int x, int y);
    static void passiveMouseCB(int x, int y);
    static void resizeWindowCB(int width, int height);
    static void timerCB(int operation);
}

private:
    static Control* control;
    //models & camera go here

    void render();
    void resizeWindow(int width, int height);

    void keyboard(unsigned char key, int x, int y);
    void specialKeyboard(int key, int x, int y);

    void mouse(int x, int y); //movement while button pressed
    void passiveMouse(int x, int y); //movement when none pressed

    int timer(int operation);
};


#endif
