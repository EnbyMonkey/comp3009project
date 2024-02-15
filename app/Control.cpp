#include "Control.h"



//Defines


//Globals
Control *Control::control = NULL;


/************************************************************/
/** Constructor **/
Control::Control()

{
}

/** Deconstructor **/
Control::~Control()
{

}


/************************************************************/
/** Initialization functions **/

/** Init window & OpenGL functions **/
int Control::initOpenGL(int argc, char **argv, int posX, int posY, int winWidth, int winHeight)
{
    int windowId;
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
    glutKeyboardFunc(Control::keyboardCB);
    glutSpecialFunc(Control::specialKeyboardCB);
    glutMotionFunc(Control::mouseCB);
    glutPassiveMotionFunc(Control::passiveMouseCB);
    glutTimerFunc(FRAME_TIME, Control::timerCB, UPDATE_RENDERRED_OBJECTS);
    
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


/** Mouse input callback (mouse buttons pressed) **/
void Control::mouseCB(int x, int y) { control->mouse(x, y); }


/** Mouse input callback (no mouse buttons pressed) **/
void Control::passiveMouseCB(int x, int y) { control->passiveMouse(x, y); }


/** Keyboard callback (regular keys) **/
void Control::keyboardCB(unsigned char key, int x, int y) { control->keyboard(key, x, y); }


/** Keyboard callback (special keys) **/
void Control::specialKeyboardCB(int key, int x, int y) { control->specialKeyboard(key, x, y); }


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
    
    //Clear screen
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    
    //Set the view matrix
    /*glMatrixMode(GL_MODELVIEW);
    viewMat = cam.getViewMatrix(NULL);
    viewMat = Matrix4f::transpose(viewMat);
    glLoadMatrixf((GLfloat*)viewMat.data());*/


    //Set the projection matrix
    /*projMat = cam.getProjectionMatrix(NULL);
    glMatrixMode(GL_PROJECTION);
    projMat = Matrix4f::transpose(projMat);
    glLoadMatrixf((GLfloat*)projMat.data());*/


    //Render objects
    //obj.render();
    
    glutSwapBuffers();
}


/** Mouse movement handler **/
void Control::mouse(int x, int y) {
}

/** Passive mouse movement handler **/
void Control::passiveMouse(int x, int y) {
}


/** Keyboard input handler **/
void Control::keyboard(unsigned char key, int x, int y)
{
    //switch(key)

    //glutPostRedisplay();
}


/** Special keyboard input handler **/
void Control::specialKeyboard(int key, int x, int y) {
    //switch(key)

    //glutPostRedisplay();
}


/** Window resize handler **/
void Control::resizeWindow(int width, int height) {
}
