#include "Light.h"

/** Constructor **/
Light::Light(glm::vec3 direction, float ambient, float specular) {
    //test values for these to see what works best
    lightMat = glm::lookAt((float)20 * direction, glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));
    projMat = glm::ortho(-35.0, 35.0, -35.0, 35.0, 0.1, 75.0);
    
    lightData.direction = direction;
    lightData.ambient = ambient;
    lightData.specular = specular;
    on = true;
    
    setShadowBuffer();
}

/** Deconstructor **/
Light::~Light() {}



void Light::setShadowBuffer() {
    unsigned int mapWidth = 2048, mapHeight = 2048; //check if these vals are correct
    
    //create texture handle, bind & load it
    glGenTextures(1, &shadowMap);
    glBindTexture(GL_TEXTURE_2D, shadowMap);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, mapWidth, mapHeight, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    
    
    //define texture wrap propery
    float borderColour[] = { 1, 1, 1, 1 };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColour); //white border
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    
    
    //define texture min & max properties
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    
    
    //create buffer hanndle & bind it
    glGenFramebuffers(1, &shadowMapFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, shadowMapFBO);
    
    //set frame buffer to texture created
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, shadowMap, 0);
}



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
 * Get the light's current data
 *
 * @return
 *    a struct containing the light's attributes
 */
struct pointLight Light::getLightInfo() {
    //if off
    return lightData;
}


/**
 * Get the light's point of view matrix
 *
 * @return
 *    a matrix of the light pov
 */
glm::mat4 Light::getLightPOV() {
    return lightMat * projMat;
}
