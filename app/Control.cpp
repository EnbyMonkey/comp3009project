#include "Control.h"


//Globals
Control *Control::control = NULL;


/** Constructor **/
Control::Control() {}

/** Deconstructor **/
Control::~Control() {} // need to implement



/************************ INITIALIZATION ************************/

/**
 * Init window & OpenGL functions
 *
 * @params
 *   argc    command line argumennt count
 *   argv    command line argumennt vector
 */
int Control::initOpenGL(int argc, char **argv) {
    //set window position & size
    int windowId;
    
    glutInit(&argc, argv);
    
    //initialize OpenGLwindow
    glutInitDisplayMode(UPGRADE_GL | GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH); 
    glutInitWindowPosition(WINDOW_POS_X, WINDOW_POS_Y);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    windowId = glutCreateWindow("Object in Box with Shadow");

    glClearColor(1.0, 1.0, 1.0, 1.0);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_CULL_FACE);
    glFrontFace(GL_CCW);
    glCullFace(GL_BACK);
    
    //setup callbacks
    glutDisplayFunc(Control::renderCB);
    glutReshapeFunc(Control::resizeWindowCB);
    glutKeyboardFunc(Control::keyboardCB);
    glutSpecialFunc(Control::specialKeyboardCB);
    glutMotionFunc(Control::mouseCB);
    glutPassiveMotionFunc(Control::passiveMouseCB);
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


/**
 * Initialize shaders, objects, and camera
 */
int Control::init() {
    //create shader
    lightShader = new Shader("light.vs", "light.fs");
    depthShader = new Shader("depth.vs", "depth.fs");
    debugShader = new Shader("debug.vs", "debug.fs");
    
    //create lights
    Light *light1 = new Light(glm::vec3(0.2, 1, -1), 0.25, 40);
    Light *light2 = new Light(glm::vec3(0.9, 1, -1), 0.25, 40);
    lights.push_back(light1);
    lights.push_back(light2);
    
    //set the camera initial position
    cam = new Camera(glm::vec3(0, 200, 300), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));
    
    // set the lights orthogonal projection
    updateLightProjMat();

    //create all models
    models.push_back(new PalmTree());
    models.push_back(new Plane());
    
    //set model textures
    //models without a proper texture use this placeholder
    Texture *defaultTexture = new Texture();
    defaultTexture->createDefaultTexture();
    models[0]->setTexture(defaultTexture);
    
    Texture *sandTexture = new Texture();
    sandTexture->loadImage("sand.jpg");
    models[1]->setTexture(sandTexture, 10);
    
    //set material here?
    
    //now that models are set up, init VAOs
    for(int i = 0; i < models.size(); i++) {
        models[i]->initBuffers();
    }

    
    //set shader uniforms that do not change
    //set shadow maps
    for(int i = 0; i < lights.size(); i++) {
        lightShader->use();
        lightShader->setInt("shadowMap" + std::to_string(i + 1), SHADOW_TEX_LOC + i);
    }
    
    lightShader->setInt("showShadow", showShadow);
    lightShader->setInt("showLight", showLight);
    lightShader->setInt("showAliasing", showAliasing);
    lightShader->setInt("twoLights", twoLights);
    lightShader->setInt("modelTexture", MODEL_TEX_LOC);
    
    debugShader->use();
    debugShader->setMat4("lightPOVMat", lights[0]->getLightPOV());
    debugShader->setInt("showDepth", showDepth);
    debugShader->setInt("modelTexture", MODEL_TEX_LOC);
    
    loadLights(); //send light attributes
    
    
    //shader debug
    //lightShader->printShaderStatus();
    //depthShader->printShaderStatus();
    // debugShader->printShaderStatus();
    
    return 0;
}


/**
 * Set the static control variable for OpenGL callbacks
 */
void Control::setControl(Control * _control) {
    Control::control = _control;
}



/************************ CALLBACKS ************************/
/**
 * Callback for when the window needs to be redisplayed
 */
void Control::renderCB() { control->render(); }


/**
 * Callback for window reshape events
 *
 * @params
 *   width    the new window width in pixels
 *   height   the new window height in pixels
 */
void Control::resizeWindowCB(int width, int height) { control->resizeWindow(width, height); }



/**
 * Callback for timer triggered after a certain amount of milliseconds
 *
 * @params
 *   operation   previously set arbitrary data passed to callback?
 */
void Control::timerCB(int operation) {
    //glutTimerFunc(FRAME_TIME, Control::timerCB, UPDATE_RENDERRED_OBJECTS);
    //control->timer(operation);
}


/**
 * Callback for mouse movement while a mouse button is pressed
 *
 * @params
 *   x   the mouse x position in window relative coordinates
 *   y   the mouse x position in window relative coordinates
 */
void Control::mouseCB(int x, int y) { control->mouse(x, y); }


/**
 * Callback for mouse movement when no mouse buttons are pressed
 *
 * @params
 *   x   the mouse x position in window relative coordinates
 *   y   the mouse x position in window relative coordinates
 */
void Control::passiveMouseCB(int x, int y) { control->passiveMouse(x, y); }


/**
 * Callback for input of key presses that generate an ASCII
 * character
 *
 * @params
 *   key    the ASCII character generated by the key
 *   x      mouse x position when key was pressed
 *   y      mouse y position when key was pressed
 */
void Control::keyboardCB(unsigned char key, int x, int y) { control->keyboard(key, x, y); }


/**
 * Callback for input of key presses that generate an ASCII
 * character
 *
 * @params
 *   key    the ASCII character generated by the key
 *   x      mouse x position when key was pressed
 *   y      mouse y position when key was pressed
 */
void Control::specialKeyboardCB(int key, int x, int y) { control->specialKeyboard(key, x, y); }



/************************************************************/

/**
 * Display the current window
 */
void Control::render() {
    glm::mat4 viewMat, projMat, vpMat;
    glm::vec3 viewPos;
    
    //show light pov view
    if(renderMode == LIGHT_POV) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
         
         debugShader->use();
         renderObjects(debugShader, DEPTH);
         checkError();
    }
    //show normal camera view
    else if (renderMode == CAMERA_POV){
        //first pass: light povs
        depthShader->use();
        //glCullFace(GL_FRONT); //help prevent peter panning (shadow gaps)
   
        //create shadow map for each light
        for(int i = 0; i < lights.size(); i++) {
            //bind shadow buffer & clear
            lights[i]->bindShadowBuffer();
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            
            depthShader->setMat4("lightPOVMat", lights[i]->getLightPOV());
            
            //render the objects
            renderObjects(depthShader, DEPTH);
            checkError();
        }
        
        
        
        
        //reset to defaults for colour buffer
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glViewport(0, 0, windowWidth, windowHeight);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glCullFace(GL_BACK);
        
        
        
        //second pass: camera pov
        lightShader->use();
        
        //bind shadow map texture
        for(int i = 0; i < lights.size(); i++) {
            lights[i]->bindShadowTexture(SHADOW_TEX_LOC + i);
        }
        
        //get the view and projection matrices
        viewPos = cam->getPosition();
        projMat = cam->getProjectionMatrix(NULL);
        viewMat = cam->getViewMatrix(NULL);
        vpMat = projMat * viewMat;
        
        // comment out when displaying from light POV
        lightShader->setVec3("viewPos", viewPos);
        lightShader->setMat4("vpMat", vpMat);
        
        //render the objects
        renderObjects(lightShader, LIGHT);
        checkError();
    }
    
    glutSwapBuffers();
}


/**
 * Render all models using the specified shader
 *
 * @params
 *   shader   the shader to render objects with
 *   type     what type of render to complete (light rendering uses material)
 */
void Control::renderObjects(Shader *shader, int type) {
    for(int i = 0; i < models.size(); i++) {
        glm::mat4 modelMat;
        
        modelMat = models[i]->getModelMat();
        shader->setMat4("modelMat", modelMat);
        
        if(type == LIGHT) loadMaterial(models[i]);
        
        models[i]->render();
    }
}


/**
 * Send light attributes to light shader
 */
void Control::loadLights() {
    lightShader->use();
    
    for(int i = 0; i < lights.size(); i++) {
        struct DirectionalLight lightData;
        lightData = lights[i]->getLightInfo();
        
        std::string lightNum = "light" + std::to_string(i + 1);
        
        lightShader->setVec3((lightNum + ".direction"), lightData.direction);
        lightShader->setFloat((lightNum + ".ambient"), lightData.ambient);
        lightShader->setFloat((lightNum + ".specular"), lightData.specular);
    }
}


/**
 * Send object material attributes to light shader
 */
void Control::loadMaterial(Model *model) {
    struct material material;
    material = model->getMaterial();
    
    lightShader->setFloat("material.ambient", material.ambient);
    lightShader->setFloat("material.diffuse", material.diffuse);
    lightShader->setFloat("material.specular", material.specular);
    lightShader->setFloat("material.radiation", material.radiation);
}

void Control::updateLightProjMat() {
    // get frustum vertices from camera
    std::vector<glm::vec3> fc = cam->getFrustumVertices();
    
    for(int i = 0; i < lights.size(); i++) {
        lights[i]->setOrthoProj(fc);
        
        lightShader->use();
        lightShader->setMat4("lightPOVMat" + std::to_string(i + 1), lights[i]->getLightPOV());
    }
}

/**
 * React to window reshape events
 *
 * @params
 *   width    the new window width in pixels
 *   height   the new window height in pixels
 */
void Control::resizeWindow(int width, int height) {
    windowWidth = width;
    windowHeight = height;
    cam->setAspectRatio((float)width/height);
}



/************************ USER INPUT ************************/
/**
 * React to mouse movement while a mouse button is pressed
 *
 * @params
 *   x   the mouse x position in window relative coordinates
 *   y   the mouse x position in window relative coordinates
 */
void Control::mouse(int x, int y) {}


/**
 * React to mouse movement when no mouse buttons are pressed
 *
 * @params
 *   x   the mouse x position in window relative coordinates
 *   y   the mouse x position in window relative coordinates
 */
void Control::passiveMouse(int x, int y) {}


/**
 * React to the input of key presses that generate an ASCII character
 *
 * @params
 *   key    the ASCII character generated by the key
 *   x      mouse x position when key was pressed
 *   y      mouse y position when key was pressed
 */
void Control::keyboard(unsigned char key, int x, int y) {
    int winId;

    switch (key) {
    case 033:
    case 'Q':
    case 'q':
        winId = glutGetWindow();
        glutDestroyWindow(winId);
        exit(0);
        break;
    case '1': //one light
        twoLights = false;
        lightShader->use();
        lightShader->setInt("twoLights", twoLights);
        break;
    case '2': //two lights
        twoLights = true;
        lightShader->use();
        lightShader->setInt("twoLights", twoLights);
        break;
    case 'w':
        cam->move(FORWARDS, 5);
        break;
    case 'a': //turn on/off light
        showLight = !showLight;
        lightShader->use();
        lightShader->setInt("showLight", showLight);
        break;
    case 's': //turn on/off shadow
        showShadow = !showShadow;
        lightShader->use();
        lightShader->setInt("showShadow", showShadow);
        break;
    case 'd': //turn on/off depth for light POV
        showDepth = !showDepth;
            debugShader->use();
        debugShader->setInt("showDepth", showDepth);
        break;
    case 'f': //turn on/off anti-aliasing
        showAliasing = !showAliasing;
        lightShader->use();
        lightShader->setInt("showAliasing", showAliasing);
        break;
    case 'r': //set camera to a position that shows aliasing better
        cam->setCamera(glm::vec3(-56.574120, 135.0, -2.148535), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));
        break;
    case 'g':
        cam->move(RIGHT, 5);
        break;
    case 'G':
        cam->move(LEFT, 5);
        break;
    case 'h':
        cam->move(UP, 5);
        break;
    case 'H':
        cam->move(DOWN, 5);
        break;
    case 'z':
        cam->zoomIn(); //change these to gen
        break;
    case 'Z':
        cam->zoomOut();
        break;
            
    case 'l':
        renderMode = LIGHT_POV;
        break;
    case 'k':
        renderMode = CAMERA_POV;
        break;
    default:

        break;
    }
    glutPostRedisplay();
}


/**
 * React to the input of key presses that do not generate an
 * ASCII character (modifiers, arrow keys, etc.)
 *
 * @params
 *   key    the ASCII character generated by the key
 *   x      mouse x position when key was pressed
 *   y      mouse y position when key was pressed
 */
void Control::specialKeyboard(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_LEFT:
            cam->rotate(YAW, 1.); // rotation around look-at axis
            break;
        case GLUT_KEY_RIGHT:
            cam->rotate(YAW, -1);
            break;
//        case GLUT_KEY_UP:
//            cam->rotate(ROLL, 1);
//            break;
//        case GLUT_KEY_DOWN:
//            cam->rotate(ROLL, -1);
//            break;
    }
    glutPostRedisplay();
}
