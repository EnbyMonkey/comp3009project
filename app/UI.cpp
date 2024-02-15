#include "UI.h"


//Globals
UI *UI::ui = NULL;



/** Constructor **/
UI::UI() {}

/** Deconstructor **/
UI::~UI() {}

void UI::setUI(UI * _ui) {  UI::ui = _ui; }



/************************************************************/
/** CALLBACK FUNCTIONS **/

/** Mouse input callback (mouse buttons pressed) **/
void UI::mouseCB(int x, int y) { ui->mouse(x, y); }


/** Mouse input callback (no mouse buttons pressed) **/
void UI::passiveMouseCB(int x, int y) { ui->passiveMouse(x, y); }


/** Keyboard callback (regular keys) **/
void UI::keyboardCB(unsigned char key, int x, int y) { ui->keyboard(key, x, y); }


/** Keyboard callback (special keys) **/
void UI::specialKeyboardCB(int key, int x, int y) { ui->specialKeyboard(key, x, y); }



/************************************************************/
/** Mouse movement handler **/
void UI::mouse(int x, int y) {
}

/** Passive mouse movement handler **/
void UI::passiveMouse(int x, int y) {
}


/** Keyboard input handler **/
void UI::keyboard(unsigned char key, int x, int y)
{
    //switch(key)

    //glutPostRedisplay();
}


/** Special keyboard input handler **/
void UI::specialKeyboard(int key, int x, int y) {
    //switch(key)

    //glutPostRedisplay();
}
