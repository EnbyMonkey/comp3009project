#include "Control.h"


int main(int argc, char** argv)
{
    Control control;

    control.initOpenGL(argc, argv);
    control.init();
    Control::setControl(&control); // what does this line do?

    glutMainLoop();
    return 0;
}
