#include "Light.h"

/** Constructor **/
Light::Light(glm::vec3 position, float ambient, float specular) {
    lightData.position = position;
    lightData.ambient = ambient;
    lightData.specular = specular;
    on = true;
}

/** Deconstructor **/
Light::~Light() {}


/**
 * Set the light's current position
 *
 * @params
 *    pos  point to set light as a vector
 */
void Light::setPosition(glm::vec3 pos) {
    lightData.position = pos;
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
