#pragma once
#ifndef UI_HEADER
#define UI_HEADER

#include "GL/glew.h"
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#else
#include "GL/glut.h"
#endif


class UI {
public:
    UI();
    ~UI();
    static void setUI(UI * ui); //for static fns
    
    //static callbacks
    static void keyboardCB(unsigned char key, int x, int y);
    static void specialKeyboardCB(int key, int x, int y);
    static void mouseCB(int x, int y);
    static void passiveMouseCB(int x, int y);
    
private:
    static UI* ui;
    void keyboard(unsigned char key, int x, int y);
    void specialKeyboard(int key, int x, int y);

    void mouse(int x, int y); //movement while button pressed
    void passiveMouse(int x, int y); //movement when none pressed
};

#endif
