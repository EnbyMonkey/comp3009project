#include "Control.h"


int main(int argc, char** argv)
{
    Control control;
    
    //set window position & size
    int posX = 100, posY = 10;
    int winWidth = 300, winHeight = 300;

    control.initOpenGL(argc, argv, posX, posY, winWidth, winHeight);
    control.init();
    Control::setControl(&control);

    glutMainLoop();
    return 0;
}
