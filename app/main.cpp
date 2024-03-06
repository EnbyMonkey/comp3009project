#include "Control.h"


int main(int argc, char** argv)
{
    Control control;

    control.initOpenGL(argc, argv);
    control.init();
    Control::setControl(&control);

    glutMainLoop();
    return 0;
}
