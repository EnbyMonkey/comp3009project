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
