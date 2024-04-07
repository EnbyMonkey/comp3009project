#pragma once
#ifndef CONTROL_HEADER
#define CONTROL_HEADER

#include "defs.h"
#include "Camera.h"
#include "Light.h"
#include "Cube.h"
#include "Plane.h"
#include "PalmTree.h"
#include "Shader.h"
#include "Texture.h"


class Control {
public:
    Control();
    ~Control(); // need to implement to free memory allocation
    
    //init functions
    static void setControl(Control * _control); //for static fns
    int initOpenGL(int argc, char** argv);
    int init(); //init geoms
    
    //static callbacks
    static void renderCB();
    static void resizeWindowCB(int width, int height);
    static void timerCB(int operation);
    
    static void keyboardCB(unsigned char key, int x, int y);
    static void specialKeyboardCB(int key, int x, int y);
    static void mouseCB(int x, int y);
    static void passiveMouseCB(int x, int y);

private:
    static Control* control;
    float windowWidth = WINDOW_WIDTH;
    float windowHeight = WINDOW_HEIGHT;
    int renderMode = CAMERA_POV;
    bool showShadow = true;
    bool showLight = true;
    bool showAliasing = false;
    bool showDepth = false;
    bool twoLights = false;
    
    Camera* cam;
    std::vector<Light*> lights;
    Shader* lightShader;
    Shader* depthShader;
    Shader* debugShader;

    // models
    std::vector<Model*> models;

    void render();
    void resizeWindow(int width, int height);
    
    void keyboard(unsigned char key, int x, int y); //ASCII keys
    void specialKeyboard(int key, int x, int y); //other keys
    void mouse(int x, int y); //movement while button pressed
    void passiveMouse(int x, int y); //movement when none

    int timer(int operation);
    
    void renderObjects(Shader *shader, int type);
    void loadLights();
    void loadMaterial(Model *model);
    void updateLightProjMat();
};


#endif
