#include "Light.h"

/** Constructor **/
Light::Light(glm::vec3 position, float ambient, float specular) {
    //test values for these to see what works best
    viewMat = glm::lookAt((float)500 * position, glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));
    projMat = glm::ortho(-(float)WINDOW_WIDTH/2, (float)WINDOW_WIDTH/2, -(float)WINDOW_HEIGHT/2, (float)WINDOW_HEIGHT/2, 0.1f, 1000.0f);
    
    lightData.position = position;
    lightData.direction = -position;
    lightData.ambient = ambient;
    lightData.specular = specular;
    on = true;
    
    shadowMap = new Texture();
    shadowMap->createDepthMap();
}

/** Deconstructor **/
Light::~Light() {}


/**
 * Set the light's current direction
 *
 * @params
 *    dir  the light's new directionn as a vector
 */
void Light::setDirection(glm::vec3 dir) {
    lightData.direction = dir;
}


/**
 * Bind the shadow map buffer
 */
void Light::bindShadowBuffer() {
    shadowMap->bindBuffer();
}


/**
 * Bind the shadow map texture
 */
void Light::bindShadowTexture() {
    shadowMap->bind(SHADOW_TEX_LOC);
}



/**
 * Get the light's current data
 *
 * @return
 *    a struct containing the light's attributes
 */
struct DirectionalLight Light::getLightInfo() {
    //if off
    return lightData;
}


/**
 * Get the handle to the shadow map buffer
 *
 * @return
 *    the handle to the shadow map buffer
 *
unsigned int Light::getShadowBuffer() {
    return shadowMapFBO;
}

/*
 * Get the handle to the shadow texture
 *
 * @return
 *    the handle to the shadow map texture
 *
unsigned int Light::getShadowTexture() {
    return shadowMap;
}
*/


/**
 * Get the light's point of view matrix
 *
 * @return
 *    a matrix of the light pov
 */
glm::mat4 Light::getLightPOV() {
    return projMat * viewMat;
}
