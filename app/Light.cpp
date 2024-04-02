#include "Light.h"

/** Constructor **/
Light::Light(glm::vec3 position, float ambient, float specular) {
    //test values for these to see what works best
    viewMat = glm::lookAt((float)500 * position, glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));
    //projMat = glm::ortho(-(float)WINDOW_WIDTH/2, (float)WINDOW_WIDTH/2, -(float)WINDOW_HEIGHT/2, (float)WINDOW_HEIGHT/2, 0.1f, 1000.0f);
    projMat = glm::ortho(-200.0f, 200.0f, -200.0f, 200.0f, -0.1f, 1000.0f);
    
    lightData.position = position;
    lightData.direction = -position;
    lightData.ambient = ambient;
    lightData.specular = specular;
    on = true;
    
    setShadowBuffer();
}

/** Deconstructor **/
Light::~Light() {}



void Light::setShadowBuffer() {
    glGenFramebuffers(1, &shadowMapFBO);
    
    // generate the texture
    glGenTextures(1, &shadowMap);
    glBindTexture(GL_TEXTURE_2D, shadowMap);
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, 1024, 1024, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    
/*
    //define texture min & max properties
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    
    
    //define texture wrap propery
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    
    float borderColour[] = { 1, 1, 1, 1 };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColour); //white border
    
    
    //create buffer handle & bind it
    glGenFramebuffers(1, &shadowMapFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, shadowMapFBO);

*/
    // set the repeat behaviour
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set the sampling behaviour
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    //set frame buffer to texture created
    glBindFramebuffer(GL_FRAMEBUFFER, shadowMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, shadowMap, 0);
    
    //check buffer for errors
    if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        printf("Frame buffer error: %d \n", glCheckFramebufferStatus(GL_FRAMEBUFFER));
    }
    
    
    //not rendering colour
    glReadBuffer(GL_NONE);
    glDrawBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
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
struct DirectionalLight Light::getLightInfo() {
    //if off
    return lightData;
}


/**
 * Get the handle to the shadow map buffer
 *
 * @return
 *    the handle to the shadow map buffer
 */
unsigned int Light::getShadowBuffer() {
    return shadowMapFBO;
}

/*
 * Get the handle to the shadow texture
 *
 * @return
 *    the handle to the shadow map texture
 */
unsigned int Light::getShadowTexture() {
    return shadowMap;
}



/**
 * Get the light's point of view matrix
 *
 * @return
 *    a matrix of the light pov
 */
glm::mat4 Light::getLightPOV() {
    return projMat * viewMat;
}
