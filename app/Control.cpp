#include "Control.h"



//Defines


//Globals
Control *Control::control = NULL;


/************************************************************/
/** Constructor **/
Control::Control() {}

/** Deconstructor **/
Control::~Control() {}


/************************************************************/
/** Initialization functions **/

/** Init window & OpenGL functions **/
int Control::initOpenGL(int argc, char **argv) {
    //setup ui
    UI ui;
    UI::setUI(&ui);
    
    //set window position & size
    int windowId;
    int posX = 100, posY = 10;
    int winWidth = 300, winHeight = 300;
    
    glutInit(&argc, argv);
    

    //initialize OpenGLwindow
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowPosition(posX, posY);
    glutInitWindowSize(winWidth, winHeight);
    windowId = glutCreateWindow("Object in Box with Shadow");

    glClearColor(1.0, 1.0, 1.0, 1.0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glDisable(GL_CULL_FACE);
    
    //setup callbacks
    glutDisplayFunc(Control::renderCB);
    glutReshapeFunc(Control::resizeWindowCB);
    glutKeyboardFunc(UI::keyboardCB);
    glutSpecialFunc(UI::specialKeyboardCB);
    glutMotionFunc(UI::mouseCB);
    glutPassiveMotionFunc(UI::passiveMouseCB);
    //glutTimerFunc(FRAME_TIME, Control::timerCB, UPDATE_RENDERRED_OBJECTS);
    
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    //create menu

    GLenum res = glewInit();
    if (res != GLEW_OK) {
        printf("Error - %s \n", glewGetErrorString(res));
        return(-1);
    }

    return 0;
}


/** Initialize geometry **/
int Control::init() {
    //init geoms of all models
    //set the camera initial position
    
    return 0;
}


void Control::setControl(Control * _control) {
    Control::control = _control;
}



/************************************************************/
/** CALLBACK FUNCTIONS **/

/** Render callback **/
void Control::renderCB() { control->render(); }


/** Window resize callback **/
void Control::resizeWindowCB(int width, int height) { control->resizeWindow(width, height); }


/** Timer callback **/
void Control::timerCB(int operation) {
    //glutTimerFunc(FRAME_TIME, Control::timerCB, UPDATE_RENDERRED_OBJECTS);
    //control->timer(operation);
}



/************************************************************/

/** Render function **/
void Control::render() {
    Matrix4f viewMat, projMat;
    
    //clear screen
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    
    //set the view matrix
    /*glMatrixMode(GL_MODELVIEW);
    viewMat = cam.getViewMatrix(NULL);
    viewMat = Matrix4f::transpose(viewMat);
    glLoadMatrixf((GLfloat*)viewMat.data());*/


    //set the projection matrix
    /*projMat = cam.getProjectionMatrix(NULL);
    glMatrixMode(GL_PROJECTION);
    projMat = Matrix4f::transpose(projMat);
    glLoadMatrixf((GLfloat*)projMat.data());*/


    //render objects
    //obj.render();
    
    glutSwapBuffers();
}


/** Window resize handler **/
void Control::resizeWindow(int width, int height) {
}
